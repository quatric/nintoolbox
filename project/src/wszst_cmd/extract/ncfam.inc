// "NCCL" / "NCCG" / "NCSC" / "NCOB" files (".ncl" / ".ncg" / ".nsc" of about 100 DS games, for example 10 Second Run, Prinzessin Lillifee, A Ressha de Ikou DS): the intermediate NITRO-CHARACTER source files from which NCLR/NCGR/NSCR are built. Little endian: {char magic[4], u16 0xfffe, u16 version, u32 size, u16 0x10, u16 nblocks}, then blocks {char tag[4], u32 size incl. 8 byte header, ...}. "PALT" {u32 a, u32 b, a*b u16 BGR555 colors}, "CHAR" {u32 tiles wide, u32 tiles high, tile data (4 or 8 bit, from the size), ATTR block}, "SCRN" {u32 tiles wide, u32 tiles high, u32, u32, u16 map entries}. Written as the standard "<name>.nclr" / ".ncgr" / ".nscr" (without their ancillary blocks), which the rest of the tool already converts.
// "NCOB" cell files (".nce"): same block layout; only the embedded "CHAR" block {u32 1, u32 size, 4 bit tiles} is exported, as "<name>.ncgr" 16 tiles wide (padded with empty tiles). The CELL block is drawn by render_ncob_cells(); the ANIM blocks are not decoded.
// The CELL block of an NCOB file is {u32 cells, then per cell u32 objects and 20 bytes per object: s16 x, s16 y, u8[4] {0, 0, hflip, vflip}, u32 0, u8 shape, u8 size, u8 0, u8 palette, u32 tile}. The cells are drawn with the embedded 4 bit tiles (1D mapping) and the palette of the sibling "<name>.ncl" into "<name>.nce.png", eight cells per row.
static void render_ncob_cells (ccp arg, const u8 *raw, size_t sz)
{
	const u8 *cell = 0, *chr = 0;
	u32 cell_sz = 0, chr_sz = 0;
	for (size_t o = 16; o + 8 <= sz;)
	{
		const u32 s = rd_le32 (raw + o + 4);
		if (s < 8 || s > sz - o)
			break;
		if (!memcmp (raw + o, "CELL", 4))
			cell = raw + o + 8, cell_sz = s - 8;
		else if (!memcmp (raw + o, "CHAR", 4) && s >= 16)
			chr = raw + o + 16, chr_sz = s - 16;
		o += s;
	}
	const u32 ncell = cell && chr && cell_sz >= 4 ? rd_le32 (cell) : 0;
	if (!ncell || ncell > 1024)
		return;

	static const u8 dim[3][4][2] = { { { 8, 8 }, { 16, 16 }, { 32, 32 }, { 64, 64 } }, { { 16, 8 }, { 32, 8 }, { 32, 16 }, { 64, 32 } }, { { 8, 16 }, { 8, 32 }, { 16, 32 }, { 32, 64 } } };
	int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
	bool have = false;
	u32 p = 4;
	for (u32 c = 0; c < ncell; c++)
	{
		if (p + 4 > cell_sz)
			return;
		const u32 no = rd_le32 (cell + p);
		p += 4;
		if (no > (cell_sz - p) / 20)
			return;
		for (u32 i = 0; i < no; i++, p += 20)
		{
			const u8 *ob = cell + p;
			if (ob[12] > 2 || ob[13] > 3)
				return;
			const int x = (s16)rd_le16 (ob), y = (s16)rd_le16 (ob + 2), w = dim[ob[12]][ob[13]][0], h = dim[ob[12]][ob[13]][1];
			if (x < -1024 || x > 1024 || y < -1024 || y > 1024)
				return;
			if (!have || x < x0)
				x0 = x;
			if (!have || y < y0)
				y0 = y;
			if (!have || x + w > x1)
				x1 = x + w;
			if (!have || y + h > y1)
				y1 = y + h;
			have = true;
		}
	}
	if (!have)
		return;
	const uint cw = x1 - x0, ch = y1 - y0, cols = ncell < 8 ? ncell : 8, rows = (ncell + cols - 1) / cols;
	const u64 W = (u64)cols * (cw + 1), H = (u64)rows * (ch + 1);
	if (W * H > 4096 * 4096)
		return;

	u16 pal[256];
	for (uint i = 0; i < 256; i++)
		pal[i] = (i & 15) * 0x421 * 2; // grey ramp without a palette file
	char sib[PATH_MAX];
	snprintf (sib, sizeof (sib), "%.*s.ncl", (int)(strlen (arg) - 4), arg);
	u8 *pr = 0;
	size_t psz = 0;
	if (!LoadFileAlloc (sib, 0, 0, &pr, &psz, 0, 0, 0, false) && pr && psz >= 32 && !memcmp (pr, "NCCL", 4) && !memcmp (pr + 16, "PALT", 4))
	{
		const u64 n = (u64)rd_le32 (pr + 24) * rd_le32 (pr + 28);
		for (uint i = 0; i < 256 && i < n && 32 + 2 * i + 2 <= psz; i++)
			pal[i] = rd_le16 (pr + 32 + 2 * i);
	}
	FREE (pr);

	u8 *rgba = CALLOC (1, W * H * 4);
	if (!rgba)
		return;
	p = 4;
	for (u32 c = 0; c < ncell; c++)
	{
		const u32 no = rd_le32 (cell + p);
		const uint ox = c % cols * (cw + 1), oy = c / cols * (ch + 1);
		p += 4 + 20 * no;
		// the first object has the highest priority, so draw from the last one
		for (u32 i = no; i--;)
		{
			const u8 *ob = cell + p - 20 * no + 20 * i;
			const int x = (s16)rd_le16 (ob) - x0, y = (s16)rd_le16 (ob + 2) - y0;
			const uint w = dim[ob[12]][ob[13]][0], h = dim[ob[12]][ob[13]][1], bank = ob[15] & 15;
			const u32 tile = rd_le32 (ob + 16);
			for (uint py = 0; py < h; py++)
				for (uint px = 0; px < w; px++)
				{
					const u64 off = ((u64)tile + py / 8 * (w / 8) + px / 8) * 32 + py % 8 * 4 + px % 8 / 2;
					if (off >= chr_sz)
						continue;
					const uint v = chr[off] >> (px & 1) * 4 & 15;
					if (!v)
						continue;
					const uint dx = ox + x + (ob[6] ? w - 1 - px : px), dy = oy + y + (ob[7] ? h - 1 - py : py);
					const u16 col = pal[bank * 16 + v];
					u8 *d = rgba + ((size_t)dy * W + dx) * 4;
					for (uint k = 0; k < 3; k++)
						d[k] = ((col >> (5 * k)) & 31) * 255 / 31;
					d[3] = 255;
				}
		}
	}
	char png[PATH_MAX];
	if (opt_dest)
		SubstDest (png, sizeof (png), arg, opt_dest, 0, ".png", false);
	else
		snprintf (png, sizeof (png), "%s.png", arg);
	if (!testmode && (opt_overwrite || access (png, F_OK)))
		SaveDecodedRGBAToPNG (rgba, W, H, &le_func, png, 0, opt_overwrite); // takes ownership of rgba
	else
		FREE (rgba);
}

static enumError extract_ncob_chars (ccp arg, ccp basedir, uint depth, const u8 *raw, size_t sz)
{
	if (sz < 0x30 || rd_le16 (raw + 4) != 0xfeff)
		return ERR_NOTHING_TO_DO;
	size_t o = 16;
	while (o + 16 <= sz && memcmp (raw + o, "CHAR", 4))
	{
		const u32 s = rd_le32 (raw + o + 4);
		if (s < 8 || s > sz - o)
			return ERR_NOTHING_TO_DO;
		o += s;
	}
	if (o + 16 > sz)
		return ERR_NOTHING_TO_DO;
	const u32 n = rd_le32 (raw + o + 12);
	if (!n || n % 32 || rd_le32 (raw + o + 4) != n + 16 || o + 16 + n > sz)
		return ERR_NOTHING_TO_DO;
	const u32 rows = (n / 32 + 15) / 16, pn = rows * 16 * 32, tot = 0x30 + pn;
	u8 *out = CALLOC (1, tot);
	nintendo_sarc_entry_t *entries = CALLOC (1, sizeof (*entries));
	enumError err = ERR_OUT_OF_MEMORY;
	if (out && entries)
	{
		memcpy (out, "RGCN", 4);
		wr_le16 (out + 4, 0xfeff);
		wr_le16 (out + 6, 0x0101);
		wr_le32 (out + 8, tot);
		wr_le16 (out + 12, 0x10);
		wr_le16 (out + 14, 1);
		memcpy (out + 16, "RAHC", 4);
		wr_le32 (out + 20, pn + 0x20);
		wr_le16 (out + 24, (u16)rows);
		wr_le16 (out + 26, 16);
		wr_le32 (out + 28, 3);
		wr_le32 (out + 40, pn);
		wr_le32 (out + 44, 0x18);
		memcpy (out + 48, raw + o + 16, n);
		const char *p = strrchr (arg, '/');
		char name[PATH_MAX];
		snprintf (name, sizeof (name), "%s", p ? p + 1 : arg);
		char *e = strrchr (name, '.');
		if (e)
			*e = 0;
		const size_t l = strlen (name);
		snprintf (name + l, sizeof (name) - l, ".ncgr");
		err = ERR_NOTHING_TO_DO;
		if (OwnedEntryAdd (entries, 0, name, out, tot))
		{
			out = 0;
			err = write_owned_entries (arg, basedir, depth, "NCOB", entries, 1);
			entries = 0;
		}
	}
	if (entries)
		ResetOwnedEntries (entries, 1);
	FREE (out);
	return err;
}

// "NTTX" files (".5tx" of 27 DS games, for example Moto eXtreme): same block layout as the above with "PALT" {u32 count, count BGR555 colors} and "IMGE" {u8 format (the DS TEXIMAGE_PARAM format, 1..7), u8 log2(w)-3, u8 log2(h)-3, u8 color0_transparent, u16 width, u16 height, u32 size, texels}. The texels are stored 8 << log2(w)-3 wide; width x height is the visible part. Written as "<name>.png". Format 5 (4x4 compressed) keeps its index data elsewhere and was not seen, so it is rejected.
static enumError extract_nttx (ccp arg, const u8 *raw, size_t sz)
{
	if (sz < 0x30 || rd_le16 (raw + 4) != 0xfeff)
		return ERR_NOTHING_TO_DO;
	const u8 *pal = 0, *img = 0;
	u32 pal_sz = 0, img_sz = 0;
	for (size_t o = 16; o + 8 <= sz;)
	{
		const u32 s = rd_le32 (raw + o + 4);
		if (s < 8 || s > sz - o)
			return ERR_NOTHING_TO_DO;
		if (!memcmp (raw + o, "PALT", 4))
			pal = raw + o + 8, pal_sz = s - 8;
		else if (!memcmp (raw + o, "IMGE", 4))
			img = raw + o + 8, img_sz = s - 8;
		o += s;
	}
	if (!img || img_sz < 12)
		return ERR_NOTHING_TO_DO;
	const uint fmt = img[0], lw = img[1], lh = img[2], w = rd_le16 (img + 4), h = rd_le16 (img + 6);
	const u32 n = rd_le32 (img + 8);
	static const u8 bpp[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
	if (fmt > 7 || !bpp[fmt] || lw > 7 || lh > 7 || !w || !h || w > 8u << lw || h > 8u << lh || n > img_sz - 12)
		return ERR_NOTHING_TO_DO;
	const uint tw = 8u << lw;
	if ((u64)tw * h * bpp[fmt] / 8 > n)
		return ERR_NOTHING_TO_DO;

	u8 pal_rgba[256 * 4] = { 0 };
	uint nc = 0;
	if (pal && pal_sz >= 4)
	{
		nc = rd_le32 (pal);
		if (nc > 256 || nc * 2 > pal_sz - 4)
			return ERR_NOTHING_TO_DO;
		for (uint i = 0; i < nc; i++)
		{
			const u16 c = rd_le16 (pal + 4 + 2 * i);
			for (uint k = 0; k < 3; k++)
				pal_rgba[4 * i + k] = ((c >> (5 * k)) & 31) * 255 / 31;
			pal_rgba[4 * i + 3] = 255;
		}
	}
	if (!nc && fmt != 7)
		return ERR_NOTHING_TO_DO;

	char png[PATH_MAX];
	if (opt_dest)
		SubstDest (png, sizeof (png), arg, opt_dest, 0, ".png", false);
	else
		snprintf (png, sizeof (png), "%s.png", arg);
	if (!opt_overwrite && !access (png, F_OK))
		return ERR_OK;
	if (verbose >= 0 || testmode)
		fprintf (stdlog, "%sEXTRACT NTTX texture:%s -> %s\n", testmode ? "WOULD " : "", arg, png);
	if (testmode)
		return ERR_OK;

	nitro_pltt_entry_t pe = { .n_colors = nc, .rgba = pal_rgba };
	nitro_tex_entry_t te = { .width = tw, .height = h, .format = fmt, .col0_trans = img[3] != 0, .texels = img + 12, .texels_size = n };
	nitro_tex0_t tex0 = { .textures = &te, .n_textures = 1, .palettes = &pe, .n_palettes = nc ? 1 : 0 };
	u8 *rgba = 0;
	uint rw = 0, rh = 0;
	const enumError err = DecodeNitroTexture_RGBA (&rgba, &rw, &rh, &tex0, 0, nc ? 0 : -1);
	if (err || !rgba)
		return err ? err : ERR_NOTHING_TO_DO;
	if (w < rw)
		for (uint y = 1; y < rh; y++)
			memmove (rgba + (size_t)y * w * 4, rgba + (size_t)y * rw * 4, (size_t)w * 4);
	return SaveDecodedRGBAToPNG (rgba, w, rh, &le_func, png, 0, opt_overwrite); // takes ownership of rgba
}

// NCCL / NCCG / NCSC file -> standard NCLR / NCGR / NSCR bytes (CALLOC'ed, *ext = ".nclr" ...); false when it is not such a file
// "NTPL" palettes (".5pl", 39 titles, for example Mario vs. Donkey Kong: Minis March Again!): the NTTX container with one "PALT" {u32 count, count BGR555 colors}. Rewritten as an NCCL palette so that ncfam_convert() turns it into an NCLR. Returns false when it is not one.
static bool ntpl_to_nccl (u8 **raw, size_t *sz)
{
	const u8 *d = *raw;
	if (*sz < 0x20 || memcmp (d, "NTPL", 4) || memcmp (d + 16, "PALT", 4))
		return false;
	const u32 n = rd_le32 (d + 24);
	if (!n || (n > 256 && n % 256) || n > 0x1000 || *sz < 28 + (size_t)n * 2 || rd_le32 (d + 20) != n * 2 + 12)
		return false;
	const size_t tot = 32 + (size_t)n * 2;
	u8 *out = CALLOC (1, tot);
	if (!out)
		return false;
	memcpy (out, d, 16);
	memcpy (out, "NCCL", 4);
	memcpy (out + 16, "PALT", 4);
	wr_le32 (out + 20, n * 2 + 0x10);
	wr_le32 (out + 24, n > 256 ? 256 : n);
	wr_le32 (out + 28, n > 256 ? n / 256 : 1);
	memcpy (out + 32, d + 28, (size_t)n * 2);
	FREE (*raw);
	*raw = out;
	*sz = tot;
	return true;
}

static bool ncfam_convert (const u8 *raw, size_t sz, u8 **outp, uint *totp, const char **extp)
{
	if (sz < 0x30 || sz > 0x4000000 || rd_le16 (raw + 4) != 0xfeff || !memcmp (raw + 16, "CMNT", 4))
		return false;
	u8 *out = 0;
	const char *tag = !memcmp (raw, "NCCL", 4) ? "PALT" : !memcmp (raw, "NCCG", 4) ? "CHAR" : "SCRN";
	if (memcmp (raw + 16, tag, 4))
		return false;
	const u32 bsz = rd_le32 (raw + 20), a = rd_le32 (raw + 24), b = rd_le32 (raw + 28);
	if (bsz < 0x14 || bsz > sz - 16)
		return false;
	const u8 *src;
	u32 n, hdr;
	const char *ext;
	if (*tag == 'P')
	{
		n = a * b * 2;
		hdr = 0x10;
		ext = ".nclr";
		if (!n || bsz != n + 0x10 || a > 256 || b > 256)
			return false;
	}
	else if (*tag == 'C')
	{
		hdr = 0x10;
		n = bsz - 0x14;
		ext = ".ncgr";
		if (!a || !b || a > 0x1000 || b > 0x1000 || (n != a * b * 32 && n != a * b * 64))
			return false;
	}
	else
	{
		hdr = 0x18;
		n = a * b * 2;
		ext = ".nscr";
		if (!a || !b || a > 0x100 || b > 0x100 || bsz != n + 0x18)
			return false;
	}
	src = raw + 16 + hdr;
	if (16 + hdr + n > sz)
		return false;
	const uint tot = *tag == 'P' ? 0x10 + 0x18 + n : *tag == 'C' ? 0x10 + 0x20 + n : 0x10 + 0x14 + n;
	out = CALLOC (1, tot);
	if (!out)
		return false;
	wr_le16 (out + 4, 0xfeff);
	wr_le16 (out + 6, *tag == 'C' ? 0x0101 : 0x0100);
	wr_le32 (out + 8, tot);
	wr_le16 (out + 12, 0x10);
	wr_le16 (out + 14, 1);
	if (*tag == 'P')
	{
		memcpy (out, "RLCN", 4);
		memcpy (out + 16, "TTLP", 4);
		wr_le32 (out + 20, n + 0x18);
		wr_le32 (out + 24, a * b <= 16 ? 3 : 4);
		wr_le32 (out + 32, n);
		wr_le32 (out + 36, 0x10);
		memcpy (out + 40, src, n);
	}
	else if (*tag == 'C')
	{
		memcpy (out, "RGCN", 4);
		memcpy (out + 16, "RAHC", 4);
		wr_le32 (out + 20, n + 0x20);
		wr_le16 (out + 24, (u16)b);
		wr_le16 (out + 26, (u16)a);
		wr_le32 (out + 28, n == a * b * 32 ? 3 : 4);
		wr_le32 (out + 40, n);
		wr_le32 (out + 44, 0x18);
		memcpy (out + 48, src, n);
	}
	else
	{
		memcpy (out, "RCSN", 4);
		memcpy (out + 16, "NRCS", 4);
		wr_le32 (out + 20, n + 0x14);
		wr_le16 (out + 24, (u16)(a * 8));
		wr_le16 (out + 26, (u16)(b * 8));
		wr_le32 (out + 32, n);
		memcpy (out + 36, src, n);
	}
	*outp = out, *totp = tot, *extp = ext;
	return true;
}

// "*OZD" background files (".bgc" of the My Make-Up series): {"*OZD", u32 size}, then chunks {char tag[4], u32 size, payload}. The payloads of "*BGC", "*BGP" and "*BGS" are exactly the "CHAR", "PALT" and "SCRN" blocks of NCCG / NCCL / NCSC, so they are written as "<name>.ncgr", ".nclr" and ".nscr".
static enumError extract_ozd_bg (ccp arg, ccp basedir, uint depth, const u8 *raw, size_t sz)
{
	nintendo_sarc_entry_t *entries = CALLOC (3, sizeof (*entries));
	if (!entries)
		return ERR_OUT_OF_MEMORY;
	ccp p = strrchr (arg, '/');
	char stem[PATH_MAX];
	snprintf (stem, sizeof (stem), "%s", p ? p + 1 : arg);
	char *e = strrchr (stem, '.');
	if (e)
		*e = 0;
	uint n = 0, seen = 0;
	for (size_t o = 8; o + 8 <= sz;)
	{
		const u32 len = rd_le32 (raw + o + 4);
		if (raw[o] != '*' || len > sz - o - 8)
			break;
		const int k = !memcmp (raw + o, "*BGP", 4) ? 0 : !memcmp (raw + o, "*BGC", 4) ? 1 : !memcmp (raw + o, "*BGS", 4) ? 2 : -1;
		if (k >= 0 && !(seen & 1 << k) && len >= 0x14)
		{
			static const char magic[3][5] = { "NCCL", "NCCG", "NCSC" };
			const size_t tot = 16 + (size_t)len;
			u8 *tmp = CALLOC (1, tot), *out = 0;
			if (tmp)
			{
				memcpy (tmp, magic[k], 4);
				wr_le16 (tmp + 4, 0xfeff);
				memcpy (tmp + 16, raw + o + 8, len);
				if (k == 1) // a u32 sits between the size and the tiles here, unlike NCCG
					memmove (tmp + 32, tmp + 36, len - 20);
				uint out_sz = 0;
				ccp ext = 0;
				if (ncfam_convert (tmp, tot, &out, &out_sz, &ext))
				{
					char name[PATH_MAX];
					snprintf (name, sizeof (name), "%.*s%s", PATH_MAX - 8, stem, ext);
					if (OwnedEntryAdd (entries, n, name, out, out_sz))
						n++, seen |= 1 << k;
				}
				FREE (out);
				FREE (tmp);
			}
		}
		o += 8 + (size_t)len;
	}
	if (n)
		return write_owned_entries (arg, basedir, depth, "OZD", entries, n);
	ResetOwnedEntries (entries, 3);
	return ERR_NOTHING_TO_DO;
}

static enumError extract_ncfam_file (ccp arg, ccp basedir, uint depth)
{
	u8 *raw = 0, *out = 0;
	size_t sz = 0;
	enumError err = ERR_NOTHING_TO_DO;
	nintendo_sarc_entry_t *entries = 0;
	{
		u8 magic[4];
		FILE *f = fopen (arg, "rb");
		const bool hit = f && fread (magic, 1, 4, f) == 4
			&& (!memcmp (magic, "NCCL", 4) || !memcmp (magic, "NCCG", 4) || !memcmp (magic, "NCSC", 4) || !memcmp (magic, "NCOB", 4) || !memcmp (magic, "NTTX", 4) || !memcmp (magic, "NTPL", 4) || !memcmp (magic, "RPCN", 4) || !memcmp (magic, "*OZD", 4));
		if (f)
			fclose (f);
		if (!hit)
			return ERR_NOTHING_TO_DO;
	}
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		goto done;
	if (sz > 0x4000000 && !memcmp (raw, "NCOB", 4))
		goto done;
	if (!memcmp (raw, "NTTX", 4))
	{
		err = extract_nttx (arg, raw, sz);
		goto done;
	}
	if (!memcmp (raw, "NCOB", 4))
	{
		render_ncob_cells (arg, raw, sz);
		err = extract_ncob_chars (arg, basedir, depth, raw, sz);
		goto done;
	}
	if (!memcmp (raw, "*OZD", 4))
	{
		err = extract_ozd_bg (arg, basedir, depth, raw, sz);
		goto done;
	}
	// "RPCN" (the debug font palette of many Nintendo published games) is an NCLR under another magic
	if (!memcmp (raw, "RPCN", 4))
	{
		if (sz < 0x28 || memcmp (raw + 16, "TTLP", 4) || !(entries = CALLOC (1, sizeof (*entries))))
			goto done;
		ccp p = strrchr (arg, '/');
		char name[PATH_MAX];
		snprintf (name, sizeof (name), "%s", p ? p + 1 : arg);
		char *e = strrchr (name, '.');
		if (e)
			*e = 0;
		const size_t l = strlen (name);
		snprintf (name + l, sizeof (name) - l, ".nclr");
		memcpy (raw, "RLCN", 4);
		if (OwnedEntryAdd (entries, 0, name, raw, sz))
		{
			err = write_owned_entries (arg, basedir, depth, "NCFAM", entries, 1);
			entries = 0;
		}
		goto done;
	}
	if (!memcmp (raw, "NTPL", 4) && !ntpl_to_nccl (&raw, &sz))
		goto done;
	const char *ext = 0;
	uint tot = 0;
	if (!ncfam_convert (raw, sz, &out, &tot, &ext))
		goto done;
	const bool is_nsc = !memcmp (raw, "NCSC", 4);
	entries = CALLOC (3, sizeof (*entries));
	if (!entries)
	{
		err = ERR_OUT_OF_MEMORY;
		goto done;
	}
	{
		const char *p = strrchr (arg, '/');
		char name[PATH_MAX];
		snprintf (name, sizeof (name), "%s", p ? p + 1 : arg);
		char *e = strrchr (name, '.');
		if (e)
			*e = 0;
		const size_t l = strlen (name);
		uint n = 0;
		char nm[PATH_MAX];
		snprintf (nm, sizeof (nm), "%s%s", name, ext);
		if (OwnedEntryAdd (entries, n, nm, out, tot))
			n++;
		FREE (out);
		out = 0;
		// a map brings its tiles and palette along (same folder, same stem) so that the NSCR can be drawn: "a.nsc" + "a.ncg" + "a.ncl"
		if (is_nsc)
			for (uint k = 0; k < 2; k++)
			{
				char sib[PATH_MAX];
				snprintf (sib, sizeof (sib), "%.*s%s", (int)(strlen (arg) - 4), arg, k ? ".ncg" : ".ncl");
				u8 *sr = 0, *so = 0;
				size_t ssz = 0;
				uint st = 0;
				ccp se = 0;
				if (!LoadFileAlloc (sib, 0, 0, &sr, &ssz, 0, 0, 0, false) && sr && ncfam_convert (sr, ssz, &so, &st, &se))
				{
					snprintf (nm, sizeof (nm), "%s%s", name, se);
					if (OwnedEntryAdd (entries, n, nm, so, st))
						n++;
				}
				FREE (so);
				FREE (sr);
			}
		(void)l;
		if (n)
		{
			err = write_owned_entries (arg, basedir, depth, "NCFAM", entries, n);
			entries = 0;
		}
	}
done:
	if (entries)
		ResetOwnedEntries (entries, 3);
	FREE (out);
	FREE (raw);
	return err;
}
