// A few private tile and picture layouts:
//  - Mamechishiki quiz ".bpix": {u8 bits, u8 log2(width / 8) << 4 | log2(height / 8), ..., u16 size at 6, u32} + linear pixels at 12; ".btex": {u32 palette bytes, BGR555} followed by the same block;
//    ".bchr": {u32 size, 8 bit tiles} with ".bpal" {u32 bytes, BGR555}
//  - Dragon Ball Z - Attack of the Saiyans ".chr": {"dCHR", u8 2, u8 palettes, u16 tiles, palettes x 16 colours, 4 bit tiles, cell data}
//  - Kirby (Canvas Curse) ".cga": {"BCGA", u32, u32 DS format, u32, u32 size, 4 bit tiles at 20} with ".cla" {"BCLA", u32, u32 bytes / 2, colours at 12}
static bool sheet_png (ccp arg, const u8 *tiles, uint n, uint bpp, uint wide, const u8 *pal, uint nc)
{
	if (!n || n > 0x4000)
		return false;
	const uint wt = n < wide ? n : wide, ht = (n + wt - 1) / wt;
	u8 *rgba = CALLOC ((size_t)wt * ht * 64, 4);
	for (uint i = 0; i < n; i++)
		ntbgx_tile (rgba, 8 * wt, 8 * (i % wt), 8 * (i / wt), tiles + i * 8 * bpp, bpp, 0, 0, 0, pal, nc);
	return level5_png (arg, ".png", rgba, 8 * wt, 8 * ht);
}

static bool sheet_bpix (ccp arg, const u8 *d, size_t sz, const u8 *pal, uint nc)
{
	if (sz < 12 || (d[0] != 4 && d[0] != 8) || (d[1] >> 4) > 6 || (d[1] & 15) > 6)
		return false;
	const uint bpp = d[0], w = 8 << (d[1] >> 4), h = 8 << (d[1] & 15);
	if ((size_t)w * h * bpp / 8 + 12 != sz || rd_le16 (d + 6) != (u16)(sz - 12))
		return false;
	// without a palette (pictures of text) index 0 is paper and the rest ink
	u8 ramp[512];
	for (uint i = 0; i < 256; i++)
	{
		const uint g = bpp == 8 ? 31 - (i >> 3) : i == 0 ? 31 : i < 4 ? (i - 1) * 10 : (i & 15) * 2, c = g * 0x421;
		ramp[2 * i] = c, ramp[2 * i + 1] = c >> 8;
	}
	return dstex_png (arg, bpp == 4 ? 3 : 4, d + 12, w, h, pal ? pal : ramp, pal ? nc : 256, false);
}

// ".ucg" / ".bcg": {"UNCG" or "UBCG", u32 width, u32 height (tiles), u32, 4 or 8 bit tiles}; ".ucl": {"UNCL", u32 colours per row, u32 rows, u32, BGR555}; ".usc": {"UNSC", u32 width, u32 height, u32, map}.
// A screen uses the tiles of the same name; tiles and screens take the palette of the same name or the closest one.
static bool sheet_unc (ccp arg, ccp ext, const u8 *raw, size_t sz)
{
	const bool screen = !memcmp (raw, "UNSC", 4);
	const u32 mw = rd_le32 (raw + 4), mh = rd_le32 (raw + 8);
	if (!mw || !mh || mw > 128 || mh > 512 || (screen && 16 + 2ull * mw * mh > sz))
		return false;
	char path[PATH_MAX];
	u8 *cg = 0, *pal = 0;
	size_t csz = 0, psz = 0;
	struct stat st;
	const u8 *tiles = raw + 16;
	size_t tsz = sz - 16;
	if (screen)
	{
		for (uint i = 0; !cg && i < 2; i++)
		{
			snprintf (path, sizeof (path), "%.*s.%s", (int)(ext - arg), arg, i ? "bcg" : "ucg");
			if (!stat (path, &st) && st.st_size > 16 && st.st_size < 0x100000 && LoadFileAlloc (path, 0, 0, &cg, &csz, 0, 0, 0, false))
				cg = 0;
		}
		if (!cg && sdpc_nearest (path, sizeof (path), arg, "ucg") && !stat (path, &st) && st.st_size > 16 && st.st_size < 0x100000 && LoadFileAlloc (path, 0, 0, &cg, &csz, 0, 0, 0, false))
			cg = 0;
		if (!cg)
			return false;
		tiles = cg + 16, tsz = csz - 16;
	}
	snprintf (path, sizeof (path), "%.*s.ucl", (int)(ext - arg), arg);
	if (stat (path, &st) && !sdpc_nearest (path, sizeof (path), arg, "ucl"))
		*path = 0;
	if (!*path || stat (path, &st) || st.st_size < 48 || st.st_size > 0x1000 || LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) || !pal || memcmp (pal, "UNCL", 4))
	{
		// no palette in reach: shades of grey
		FREE (pal);
		psz = 16 + 512;
		pal = CALLOC (psz, 1);
		for (uint i = 0; i < 256; i++)
		{
			const uint g = (i & 15) * 2 * 0x421;
			pal[16 + 2 * i] = g, pal[17 + 2 * i] = g >> 8;
		}
	}
	const uint nc = (psz - 16) / 2;
	// 8 bit when the tile data is twice what the screen's highest tile needs with 32 byte tiles and no bank is named
	uint bpp = 4, n = tsz / 32;
	bool ok = false;
	if (!screen)
		ok = sheet_png (arg, tiles, n, 4, mw, pal + 16, nc);
	else
	{
		u8 *rgba = CALLOC ((size_t)mw * mh * 64, 4);
		for (uint i = 0; i < mw * mh; i++)
		{
			const uint e = rd_le16 (raw + 16 + 2 * i), t = e & 0x3ff;
			if (8 * bpp * (t + 1) <= tsz)
				ntbgx_tile (rgba, 8 * mw, 8 * (i % mw), 8 * (i / mw), tiles + 8 * bpp * t, bpp, e >> 10 & 1, e >> 11 & 1, e >> 12, pal + 16, nc);
		}
		ok = level5_png (arg, ".png", rgba, 8 * mw, 8 * mh);
	}
	FREE (cg);
	FREE (pal);
	return ok;
}

// ".pimg" (Bibi Blocksberg): {u32 1, u16 width, u16 height, u8 8 bit flag, u8 bank, u16 1, 8x8 tiles}. The ".ppal" (u32, BGR555) lives in the
// matching "pal/" folder; the closest name wins.
static bool sheet_pimg (ccp arg, const u8 *raw, size_t sz)
{
	const uint w = rd_le16 (raw + 4), h = rd_le16 (raw + 6), bpp = raw[8] ? 8 : 4;
	if (rd_le32 (raw) != 1 || !w || !h || w > 512 || h > 512 || w % 8 || h % 8 || 12 + (size_t)w * h * bpp / 8 != sz)
		return false;
	char like[PATH_MAX], path[PATH_MAX];
	snprintf (like, sizeof (like), "%s", arg);
	char *dir = strstr (like, "/image/");
	if (dir && strlen (like) + 1 < sizeof (like) - 2)
	{
		memmove (dir + 5, dir + 7, strlen (dir + 7) + 1);
		memcpy (dir, "/pal/", 5);
	}
	u8 *pal = 0;
	size_t psz = 0;
	struct stat st;
	if (!sdpc_nearest (path, sizeof (path), like, "ppal") || stat (path, &st) || st.st_size < 36 || st.st_size > 516
		|| LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false))
		FREE (pal), pal = 0, psz = 0;
	if (!pal)
	{
		psz = 4 + 512;
		pal = CALLOC (psz, 1);
		for (uint i = 0; i < 256; i++)
		{
			const uint g = (bpp == 4 ? (i & 15) * 2 : i >> 3) * 0x421;
			pal[4 + 2 * i] = g, pal[5 + 2 * i] = g >> 8;
		}
	}
	const uint nc = (psz - 4) / 2;
	const uint bank = bpp == 4 && 16u * (raw[9] + 1) <= nc ? raw[9] : 0;
	u8 *rgba = CALLOC ((size_t)w * h, 4);
	for (uint i = 0; i < w / 8 * (h / 8); i++)
		ntbgx_tile (rgba, w, 8 * (i % (w / 8)), 8 * (i / (w / 8)), raw + 12 + 8 * bpp * i, bpp, 0, 0, bank, pal + 4, nc);
	const bool ok = level5_png (arg, ".png", rgba, w, h);
	FREE (pal);
	return ok;
}

// "<folder>/name<suffix>" in the first folder above `arg` that has it
static bool ds_root_path (char *path, size_t size, ccp arg, ccp name, ccp suffix)
{
	char dir[PATH_MAX];
	snprintf (dir, sizeof (dir), "%s", arg);
	for (uint up = 0; *name && up < 8; up++)
	{
		char *slash = strrchr (dir, '/');
		if (slash)
			*slash = 0;
		else if (up)
			break;
		else
			snprintf (dir, sizeof (dir), ".");
		struct stat st;
		snprintf (path, size, "%s/%s%s", dir, name, suffix);
		if (!stat (path, &st) && S_ISREG (st.st_mode))
			return true;
	}
	return false;
}

// any of the BIOS compressions: LZ10/11, Huffman or run length
static enumError ds_unbios (u8 **dest, uint *dsz, const u8 *src, uint size)
{
	if (size < 5)
		return ERR_NOTHING_TO_DO;
	return (*src & 0xf0) == 0x20 ? DecodeNintendoHuff (dest, dsz, src, size) : *src == 0x30 ? DecodeNintendoRL (dest, dsz, src, size)
		: DecodeLZ10LZ11 (dest, dsz, src, size);
}

static enumError extract_sheets_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	struct stat st;
	if (!ext || (strcasecmp (ext, ".bpix") && strcasecmp (ext, ".btex") && strcasecmp (ext, ".bchr") && strcasecmp (ext, ".chr") && strcasecmp (ext, ".cga") && strcasecmp (ext, ".ucg") && strcasecmp (ext, ".bcg") && strcasecmp (ext, ".usc") && strcasecmp (ext, ".sprite") && strcasecmp (ext, ".pimg") && strcasecmp (ext, ".dsb") && strcasecmp (ext, ".dsb3") && strcasecmp (ext, ".ds") && strcasecmp (ext, ".img") && strcasecmp (ext, ".png") && strcasecmp (ext, ".dsf") && strcasecmp (ext, ".rle") && strcasecmp (ext, ".nbm") && strcasecmp (ext, ".tex") && strcasecmp (ext, ".t") && strcasecmp (ext, ".ntft") && strcasecmp (ext, ".xbmp") && strcasecmp (ext, ".std") && strcasecmp (ext, ".tbmps") && strcasecmp (ext, ".tcbin") && strcasecmp (ext, ".atex") && strcasecmp (ext, ".ancg") && strcasecmp (ext, ".bmp") && strcasecmp (ext, ".scr") && strcasecmp (ext, ".chr") && strcasecmp (ext, ".nscr") && strcasecmp (ext, ".bgmap") && strcasecmp (ext, ".char") && strcasecmp (ext, ".IndexBitmap"))
		|| stat (arg, &st) || st.st_size < 12 || st.st_size > 0x400000)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *pal = 0;
	size_t sz = 0, psz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	bool ok = false;
	char path[PATH_MAX];
	if (!strcasecmp (ext, ".bpix"))
		ok = sheet_bpix (arg, raw, sz, 0, 0);
	else if (!strcasecmp (ext, ".btex"))
	{
		const u32 pb = rd_le32 (raw);
		if (pb >= 2 && pb <= 512 && 4ull + pb + 12 < sz)
			ok = sheet_bpix (arg, raw + 4 + pb, sz - 4 - pb, raw + 4, pb / 2);
	}
	else if (!memcmp (raw, "dCHR", 4))
	{
		const uint np = raw[5], n = rd_le16 (raw + 6);
		if (np && np <= 16 && 8ull + 32 * np + 32ull * n <= sz)
			ok = sheet_png (arg, raw + 8 + 32 * np, n, 4, 8, raw + 8, 16);
	}
	else if (sz > 16 && (!memcmp (raw, "UNCG", 4) || !memcmp (raw, "UBCG", 4) || !memcmp (raw, "UNSC", 4)))
		ok = sheet_unc (arg, ext, raw, sz);
	else if (sz > 16 && !memcmp (raw, "SPRT", 4))
	{
		// Cosmos X2 ".sprite": {"SPRT", u32 bits, u32 width, u32 height, 1 << bits colours, linear pixels}
		const u32 bits = rd_le32 (raw + 4), w = rd_le32 (raw + 8), h = rd_le32 (raw + 12);
		if ((bits == 4 || bits == 8) && w && h && w <= 512 && h <= 512 && 16 + (2ull << bits) + (u64)w * h * bits / 8 == sz)
			ok = dstex_png (arg, bits == 4 ? 3 : 4, raw + 16 + (2u << bits), w, h, raw + 16, 1u << bits, true);
	}
	else if (sz > 12 && !strcasecmp (ext, ".pimg"))
		ok = sheet_pimg (arg, raw, sz);
	else if (sz > 6 && (!strcasecmp (ext, ".dsb") || !strcasecmp (ext, ".dsb3")))
	{
		// Youda Legend: {u16 width, u16 height, u16 format, BGR555 pixels[, alpha bytes]}; format 6 has the alpha plane
		const uint w = rd_le16 (raw), h = rd_le16 (raw + 2), f = rd_le16 (raw + 4), bytes = f == 6 ? 3 : 2;
		if ((f == 6 || f == 2) && w && h && w <= 1024 && h <= 1024 && 6 + (size_t)w * h * bytes == sz)
		{
			u8 *rgba = MALLOC ((size_t)w * h * 4);
			for (uint i = 0; i < w * h; i++)
			{
				level5_colour (rgba + 4 * i, rd_le16 (raw + 6 + 2 * i), true);
				if (f == 6)
					rgba[4 * i + 3] = raw[6 + 2 * (size_t)w * h + i];
			}
			ok = level5_png (arg, ".png", rgba, w, h);
		}
	}
	else if (sz > 16 && !strcasecmp (ext, ".ds") && strcasecmp (ext, ".img") && strcasecmp (ext, ".png") && strcasecmp (ext, ".dsf") && strcasecmp (ext, ".rle") && strcasecmp (ext, ".nbm") && strcasecmp (ext, ".tex") && strcasecmp (ext, ".t") && strcasecmp (ext, ".ntft") && strcasecmp (ext, ".xbmp") && strcasecmp (ext, ".std") && strcasecmp (ext, ".tbmps") && strcasecmp (ext, ".tcbin") && strcasecmp (ext, ".atex") && strcasecmp (ext, ".ancg") && strcasecmp (ext, ".bmp") && strcasecmp (ext, ".scr") && strcasecmp (ext, ".chr"))
	{
		// Captain Morgane ".img.ds": {u32 width, u32 height, u32 DS texture format, u32 size, pixels (rows padded to a power of two), palette}
		const u32 w = rd_le32 (raw), h = rd_le32 (raw + 4), f = rd_le32 (raw + 8), len = rd_le32 (raw + 12);
		static const uint bits[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
		uint pw = 8;
		while (pw < w && pw < 1024)
			pw *= 2;
		if (w && w <= 1024 && h && h <= 1024 && f < 8 && bits[f] && len == pw * h * bits[f] / 8 && 16ull + len <= sz)
			ok = dstex_png (arg, f, raw + sz - len, pw, h, raw + 16, (sz - 16 - len) / 2, false);
	}
	else if (sz > 40 && !memcmp (raw, "NIMG", 4) && !memcmp (raw + 8, "IHDR", 4) && rd_le32 (raw + 12) == 12 && !memcmp (raw + 28, "IPXL", 4))
	{
		// "NIMG" chunks: IHDR {u32 format, u32 width, u32 height}, IPXL pixels; format 0 = BGR555, 1 = RGBA8888
		const u32 f = rd_le32 (raw + 16), w = rd_le32 (raw + 20), h = rd_le32 (raw + 24), len = rd_le32 (raw + 32);
		if (f <= 1 && w && h && w <= 1024 && h <= 1024 && len == w * h * (f ? 4 : 2) && 36ull + len <= sz)
		{
			u8 *rgba = MALLOC ((size_t)w * h * 4);
			if (f)
				memcpy (rgba, raw + 36, len);
			else
				for (uint i = 0; i < w * h; i++)
					level5_colour (rgba + 4 * i, rd_le16 (raw + 36 + 2 * i), false);
			ok = level5_png (arg, ".png", rgba, w, h);
		}
	}
	else if (sz > 18 && !memcmp (raw, "N2d_file", 8))
	{
		// 101 Shark Pets: {"N2d_file", u16 width, u16 height, u16 alpha flag, u16, u16, BGR555 pixels[, alpha bytes]}
		const uint w = rd_le16 (raw + 8), h = rd_le16 (raw + 10), alpha = rd_le16 (raw + 12) == 1;
		if (w && h && w <= 1024 && h <= 1024 && 18 + (size_t)w * h * (2 + alpha) == sz)
		{
			u8 *rgba = MALLOC ((size_t)w * h * 4);
			for (uint i = 0; i < w * h; i++)
			{
				level5_colour (rgba + 4 * i, rd_le16 (raw + 18 + 2 * i), false);
				if (alpha)
					rgba[4 * i + 3] = raw[18 + 2 * (size_t)w * h + i];
			}
			// the input itself is named ".png"
			ok = level5_png (arg, "_n2d.png", rgba, w, h);
		}
	}
	else if (sz > 32 && !memcmp (raw, "DSF0", 4))
	{
		// Puzzle Chronicles: {"DSF0", u16, u16, u32 hash, u16, u16 texture format, u32 pixel offset, u16 width, u16 height, u32 palette offset, u32 colours}; frames are stacked
		const u32 f = rd_le16 (raw + 14), off = rd_le32 (raw + 16), w = 4 * rd_le16 (raw + 20), h = rd_le16 (raw + 22), pof = rd_le32 (raw + 24), nc = rd_le32 (raw + 28);
		const uint bits = f == 2 ? 2 : f == 3 ? 4 : f == 4 ? 8 : 0;
		if (bits && w && h && w <= 1024 && off >= 32 && pof > off && pof + 2ull * nc <= sz && nc && nc <= 256)
		{
			const uint total = (pof - off) * 8 / bits / w;
			if (total >= h && total <= 16384)
				ok = dstex_png (arg, f, raw + off, w, total - total % h, raw + pof, nc, true);
		}
	}
	else if (sz > 8 && !strcasecmp (ext, ".rle") && !memcmp (raw, "RLE\x08", 4))
	{
		// Toudou Ryuunosuke: {"RLE\x08", u32 size}; 0xa5, u16 count, u8 value is a run, other bytes are literals. Linear texture, ".ntfp" palette.
		const u32 total = rd_le32 (raw + 4);
		snprintf (path, sizeof (path), "%.*s.ntfp", (int)(ext - arg), arg);
		if (total && !(total & (total - 1)) && total <= 0x40000 && !stat (path, &st) && (st.st_size == 32 || st.st_size == 512)
			&& !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal)
		{
			u8 *dec = CALLOC (total, 1);
			size_t i = 8, o = 0;
			while (i < sz && o < total)
			{
				if (raw[i] != 0xa5)
					dec[o++] = raw[i++];
				else if (i + 4 <= sz)
				{
					const uint k = rd_le16 (raw + i + 1), n = k < total - o ? k : total - o;
					memset (dec + o, raw[i + 3], n);
					o += n, i += 4;
				}
				else
					break;
			}
			const uint nc = psz / 2, fmt = nc == 16 ? 3 : 4, pixels = total * (nc == 16 ? 2 : 1);
			uint w = 8;
			while (w < 1024 && (u64)w * w < pixels)
				w *= 2;
			if (o == total && pixels / w)
				ok = dstex_png (arg, fmt, dec, w, pixels / w, pal, nc, true);
			FREE (dec);
		}
	}
	else if (sz > 40 && !strcasecmp (ext, ".nbm"))
	{
		// {u16 8 bit flag, u16 width, u16 height, u16 0, 16 or 256 colours, linear pixels}
		const uint d8 = rd_le16 (raw), w = rd_le16 (raw + 2), h = rd_le16 (raw + 4), nc = d8 ? 256 : 16;
		if (d8 <= 1 && !rd_le16 (raw + 6) && w && h && w <= 1024 && h <= 1024 && 8 + 2 * nc + (size_t)w * h / (d8 ? 1 : 2) == sz)
			ok = dstex_png (arg, d8 ? 4 : 3, raw + 8 + 2 * nc, w, h, raw + 8, nc, false);
	}
	else if (sz > 24 && !strcasecmp (ext, ".tex") && rd_le32 (raw) == 0x640002)
	{
		// International Athletics: {u32 0x640002, u32 type (0 = 4 bit, 2 = 8 bit), u32 size, u32 width, u32 height, u32 1, RGBA palette, pixels}
		const u32 type = rd_le32 (raw + 4), d8 = type == 2, len = rd_le32 (raw + 8), w = rd_le32 (raw + 12), h = rd_le32 (raw + 16), nc = d8 ? 256 : 16;
		if ((!type || d8) && w && h && w <= 1024 && h <= 1024 && len == sz - 24 && len == 4 * nc + w * h / (d8 ? 1 : 2))
		{
			u8 *rgba = MALLOC ((size_t)w * h * 4);
			const u8 *px = raw + 24 + 4 * nc;
			for (uint i = 0; i < w * h; i++)
			{
				const uint v = d8 ? px[i] : px[i / 2] >> 4 * !(i & 1) & 15;
				const u8 *c = raw + 24 + 4 * v;
				memcpy (rgba + 4 * i, c, 4);
				if (c[0] == 0xff && !c[1] && c[2] == 0xff)
					rgba[4 * i + 3] = 0;
			}
			ok = level5_png (arg, ".png", rgba, w, h);
		}
	}
	else if (!strcasecmp (ext, ".t") && sz >= 64 && sz <= 0x10000 && !(sz & (sz - 1)))
	{
		// Famista DS: ".t" holds the texture and ".p" the palette; its length gives the format (16 colours, A3I5, 256 colours)
		snprintf (path, sizeof (path), "%.*s.p", (int)(ext - arg), arg);
		if (!stat (path, &st) && st.st_size >= 8 && st.st_size <= 512 && !(st.st_size & 1) && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal)
		{
			const uint nc = psz / 2, fmt = nc <= 16 ? 3 : nc <= 32 ? 1 : 4, pixels = sz * (fmt == 3 ? 2 : 1);
			uint w = 8;
			while ((u64)w * w < pixels)
				w *= 2;
			ok = dstex_png (arg, fmt, raw, w, pixels / w, pal, nc, false);
		}
	}
	else if (sz > 20 && !strcasecmp (ext, ".ntft") && rd_le32 (raw) == 0x7ab7)
	{
		// Best Friends: {u32 0x7ab7, u32, u32 width, u32 height, u32 DS texture format, texels}; ".ntfp" = 12 byte header, BGR555
		const u32 w = rd_le32 (raw + 8), h = rd_le32 (raw + 12), f = rd_le32 (raw + 16);
		static const uint bits[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
		snprintf (path, sizeof (path), "%.*s.ntfp", (int)(ext - arg), arg);
		if (w && h && w <= 1024 && h <= 1024 && f < 8 && bits[f] && 20 + (size_t)w * h * bits[f] / 8 == sz && !stat (path, &st) && st.st_size > 12 && st.st_size <= 524
			&& !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal)
			ok = dstex_png (arg, f, raw + 20, w, h, pal + 12, (psz - 12) / 2, false);
	}
	else if (sz > 10 && !strcasecmp (ext, ".xbmp") && rd_le16 (raw) == 0x100)
	{
		// {u16 0x100, u16 type, u16 width, u16 height, 8 bit indices, BGR555 palette}
		const uint w = rd_le16 (raw + 4), h = rd_le16 (raw + 6);
		if (w && h && w <= 1024 && h <= 1024 && 8 + (size_t)w * h < sz && sz - 8 - (size_t)w * h <= 514)
			ok = dstex_png (arg, 4, raw + 8, w, h, raw + 8 + (size_t)w * h, (sz - 8 - (size_t)w * h) / 2, false);
	}
	else if (sz > 64 && !strcasecmp (ext, ".std") && !memcmp (raw, "STD ", 4) && rd_le32 (raw + 4) + 16ull <= sz && sz - rd_le32 (raw + 4) < 20)
	{
		// Pokemon Card Game DS: header of 16 bytes, {u16 colours used, u16 colours stored, palette, u16 block width, u16 block height (tiles),
		// u16 columns, u16 rows, u32, {u16 first tile, u16 attributes (flips, palette bank)}[columns * rows], tiles}
		const uint cap = rd_le16 (raw + 18);
		const size_t grid = 20 + 2 * (size_t)cap;
		if (cap && cap <= 1024 && grid + 12 < sz)
		{
			const uint bw = rd_le16 (raw + grid), bh = rd_le16 (raw + grid + 2), cols = rd_le16 (raw + grid + 4), rows = rd_le16 (raw + grid + 6);
			const size_t n = (size_t)cols * rows, tiles = grid + 12 + 4 * n;
			if (bw && bh && bw <= 8 && bh <= 8 && cols && rows && cols * bw <= 128 && rows * bh <= 128 && tiles < sz)
			{
				uint need = 0;
				for (size_t i = 0; i < n; i++)
				{
					const uint t = rd_le16 (raw + grid + 12 + 4 * i) + bw * bh;
					if (t > need)
						need = t;
				}
				const uint per = need ? (sz - tiles) / need : 0, bpp = per >= 64 ? 8 : per >= 32 ? 4 : 0;
				if (bpp)
				{
					const uint W = 8 * bw * cols, H = 8 * bh * rows;
					u8 *rgba = CALLOC ((size_t)W * H, 4);
					for (size_t i = 0; i < n; i++)
					{
						const uint first = rd_le16 (raw + grid + 12 + 4 * i), attr = rd_le16 (raw + grid + 14 + 4 * i);
						const bool hf = attr >> 10 & 1, vf = attr >> 11 & 1;
						// a block is one linear bitmap of (8 * bw) x (8 * bh) pixels
						const uint pw = 8 * bw, ph = 8 * bh;
						const size_t from = tiles + (size_t)first * 8 * bpp;
						if (from + pw * ph * bpp / 8 > sz)
							continue;
						for (uint y = 0; y < ph; y++)
							for (uint x = 0; x < pw; x++)
							{
								const uint at = y * pw + x;
								uint v = bpp == 8 ? raw[from + at] : raw[from + at / 2] >> 4 * (at & 1) & 15;
								if (!v)
									continue;
								if (bpp == 4)
									v += 16 * (attr >> 12);
								if (v < cap)
									level5_colour (rgba + 4 * ((size_t)W * (ph * (i / cols) + (vf ? ph - 1 - y : y)) + pw * (i % cols) + (hf ? pw - 1 - x : x)),
										rd_le16 (raw + 20 + 2 * v), false);
							}
					}
					ok = level5_png (arg, ".png", rgba, W, H);
				}
			}
		}
	}
	else if ((!strcasecmp (ext, ".tbmps") && sz == 384 * 384) || (!strcasecmp (ext, ".tcbin") && (sz == 301 * 64 || sz == 145 * 64)))
	{
		// Sunrise Anime Zuke: ".tbmps" 384 x 384 linear with ".tbmpp"; ".tcbin" 160 x 120 or 96 x 96 tiles (plus one spare) with ".tpbin"
		const bool tiled = ext[2] == 'c' || ext[2] == 'C';
		snprintf (path, sizeof (path), "%.*s.%s", (int)(ext - arg), arg, tiled ? "tpbin" : "tbmpp");
		if (!stat (path, &st) && st.st_size == 512 && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal)
		{
			if (!tiled)
				ok = dstex_png (arg, 4, raw, 384, 384, pal, 256, false);
			else
			{
				const uint W = sz == 301 * 64 ? 160 : 96, H = sz == 301 * 64 ? 120 : 96;
				u8 *rgba = CALLOC ((size_t)W * H, 4);
				for (uint i = 0; i < W / 8 * (H / 8); i++)
					ntbgx_tile (rgba, W, 8 * (i % (W / 8)), 8 * (i / (W / 8)), raw + 64 * i, 8, 0, 0, 0, pal, 256);
				ok = level5_png (arg, ".png", rgba, W, H);
			}
		}
	}
	else if (sz > 16 && (!memcmp (raw, "ATEX", 4) || !memcmp (raw, "ANCG", 4)))
	{
		// {"ATEX", u32 size, u16 width, u16 height, u16 bits, u16 0, linear texels} / {"ANCG", u32 size, tiles}; palette "ANCL" {u16 colours, u16 bits, BGR555}
		snprintf (path, sizeof (path), "%.*s.ancl", (int)(ext - arg), arg);
		// animation frames share the palette of the closest name
		if (stat (path, &st) && !sdpc_nearest (path, sizeof (path), arg, "ancl"))
			*path = 0;
		if (!stat (path, &st) && st.st_size >= 10 && st.st_size <= 520 && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal && !memcmp (pal, "ANCL", 4))
		{
			const uint nc = rd_le16 (pal + 4), pbits = rd_le16 (pal + 6);
			if (nc && 8 + 2 * (size_t)nc <= psz && raw[1] == 'T')
			{
				const uint size = rd_le32 (raw + 4), w = rd_le16 (raw + 8), h = rd_le16 (raw + 10), bits = rd_le16 (raw + 12);
				if ((bits == 4 || bits == 8) && w && h && w <= 1024 && h <= 1024 && size == w * h * bits / 8 && 16ull + size <= sz)
					ok = dstex_png (arg, bits == 4 ? 3 : 4, raw + 16, w, h, pal + 8, nc, false);
			}
			else if (nc && 8 + 2 * (size_t)nc <= psz && (pbits == 4 || pbits == 8) && 8ull + rd_le32 (raw + 4) == sz)
				ok = sheet_png (arg, raw + 8, (sz - 8) / (8 * pbits), pbits, 32, pal + 8, nc);
		}
	}
	else if (sz > 20 && !strcasecmp (ext, ".bmp") && raw[0] == 'T' && raw[1] == 'X' && (raw[10] == 4 || raw[10] == 8))
	{
		// {"TX", u16 width, u16 height, u16 frames, u16, u8 bits, u8 alpha bits, u32 palette id, u32, frames}; 3 alpha bits is A3I5,
		// 5 is A5I3. Rows with the width padded to a power of two, or else columns with the height padded. The palette is
		// "Palettes/<id>_<bits>.pal" in a folder further up
		const uint w = rd_le16 (raw + 2), h = rd_le16 (raw + 4), n = rd_le16 (raw + 6), bits = raw[10], alpha = raw[11];
		uint pw = 8, ph = 8;
		while (pw < w && pw < 1024)
			pw *= 2;
		while (ph < h && ph < 1024)
			ph *= 2;
		uint frame = 0, stride = 0;
		bool columns = false;
		if (w && h && n && w <= 1024 && h <= 1024 && n <= 256 && h * n <= 4096)
		{
			const uint rows[2] = { h, ph };
			for (uint k = 0; k < 2 && !frame; k++)
				if (20 + (u64)pw * rows[k] * n * bits / 8 == sz)
					frame = pw * rows[k], stride = pw;
			if (!frame && 20 + (u64)w * ph * n * bits / 8 == sz)
				frame = w * ph, stride = ph, columns = true;
		}
		if (frame)
		{
			char dir[PATH_MAX];
			snprintf (dir, sizeof (dir), "%s", arg);
			*path = 0;
			for (uint up = 0; up < 8 && !*path; up++)
			{
				char *slash = strrchr (dir, '/');
				if (slash)
					*slash = 0;
				else if (up)
					break;
				else
					snprintf (dir, sizeof (dir), ".");
				static const char *const sub[2] = { "Palettes", "CMN/Palettes" };
				for (uint k = 0; k < 2 && !*path; k++)
				{
					snprintf (path, sizeof (path), "%s/%s/%u_%u.pal", dir, sub[k], rd_le32 (raw + 12), bits);
					if (stat (path, &st))
						*path = 0;
				}
			}
			if (*path && st.st_size >= 32 && st.st_size <= 512 && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal)
				{
				u8 *tex = MALLOC ((size_t)w * h * n);
				for (uint f = 0; f < n; f++)
					for (uint y = 0; y < h; y++)
						for (uint x = 0; x < w; x++)
						{
							const uint i = f * frame + (columns ? x * stride + y : y * stride + x);
							tex[((size_t)f * h + y) * w + x] = bits == 8 ? raw[20 + i] : raw[20 + i / 2] >> (i & 1) * 4 & 15;
						}
				ok = dstex_png (arg, alpha == 3 ? 1 : alpha == 5 ? 6 : 4, tex, w, h * n, pal, psz / 2, true);
				FREE (tex);
			}
		}
	}
	else if (sz > 140 && (!memcmp (raw, "VSCR", 4) || !memcmp (raw, "VCHR", 4)))
	{
		// {"VSCR"/"VCHR", u16 1.0, char path[128], u16 tiles across, u16 tiles down}; VCHR has {u16 8 bpp, tiles} and names its "VPAL"
		// {"VPAL", u16 1.0, u16 colours, u16, BGR555}, VSCR has {u16 0, map} and names its VCHR; paths are from the data root
		const bool screen = raw[1] == 'S';
		u8 *chr = 0, *lz = 0;
		size_t csz = 0, lzsz = 0;
		uint dsz = 0;
		const u8 *tiles = raw;
		uint tsz = sz;
		char name[129];
		if (screen)
		{
			snprintf (name, sizeof (name), "%.128s", (const char *)raw + 6);
			if (ds_root_path (path, sizeof (path), arg, name, "")
				&& !LoadFileAlloc (path, 0, 0, &chr, &csz, 0, 0, 0, false) && chr)
				tiles = chr, tsz = csz;
			else if (ds_root_path (path, sizeof (path), arg, name, ".lz") && !LoadFileAlloc (path, 0, 0, &lz, &lzsz, 0, 0, 0, false) && lz
					 && !DecodeLZ10LZ11 (&chr, &dsz, lz, lzsz) && chr)
				tiles = chr, tsz = dsz;
			else
				tsz = 0;
		}
		if (tsz > 140 && !memcmp (tiles, "VCHR", 4))
		{
			snprintf (name, sizeof (name), "%.128s", (const char *)tiles + 6);
			const uint tw = rd_le16 (tiles + 134), th = rd_le16 (tiles + 136), bpp = rd_le16 (tiles + 138) ? 8 : 4;
			const uint ntiles = (tsz - 140) / (8 * bpp);
			const uint mw = screen ? rd_le16 (raw + 134) : tw, mh = screen ? rd_le16 (raw + 136) : th;
			if (mw && mh && mw <= 128 && mh <= 128 && ntiles && (!screen || 140 + 2ull * mw * mh <= sz)
				&& ds_root_path (path, sizeof (path), arg, name, "") && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal && psz > 12
				&& !memcmp (pal, "VPAL", 4))
			{
				const uint nc = (psz - 10) / 2;
				u8 *rgba = CALLOC ((size_t)64 * mw * mh, 4);
				for (uint i = 0; i < mw * mh; i++)
				{
					const uint e = screen ? rd_le16 (raw + 140 + 2 * i) : i, t = screen ? e & 1023 : i;
					if (t < ntiles)
						ntbgx_tile (rgba, 8 * mw, 8 * (i % mw), 8 * (i / mw), tiles + 140 + 8 * bpp * t, bpp, screen && e & 1024,
							screen && e & 2048, screen && bpp == 4 ? e >> 12 : 0, pal + 10, nc);
				}
				ok = level5_png (arg, ".png", rgba, 8 * mw, 8 * mh);
			}
		}
		FREE (chr);
		FREE (lz);
	}
	else if (sz > 17 && !strcasecmp (ext, ".scr") && !memcmp (raw, "LMP2", 4))
	{
		// Jewel Master: "LMP2" + LZMA {5 property bytes, u64 size, data}; ".scr" is a 32 wide map, ".raw" 8 bpp tiles, ".plt" BGR555
		u8 *map = 0, *tiles = 0, *lz = 0;
		size_t lzsz = 0;
		const u32 msize = rd_le32 (raw + 9);
		snprintf (path, sizeof (path), "%.*s.plt", (int)(ext - arg), arg);
		if (msize >= 64 && msize <= 0x100000 && !(msize % 64) && !DecodeLZMAprops (&map, msize, raw + 4, raw + 17, sz - 17) && map
			&& !stat (path, &st) && st.st_size >= 32 && st.st_size <= 512 && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal)
		{
			snprintf (path, sizeof (path), "%.*s.raw", (int)(ext - arg), arg);
			if (!stat (path, &st) && !LoadFileAlloc (path, 0, 0, &lz, &lzsz, 0, 0, 0, false) && lz && lzsz > 17 && !memcmp (lz, "LMP2", 4))
			{
				const u32 tsize = rd_le32 (lz + 9);
				if (tsize >= 64 && tsize <= 0x100000 && !DecodeLZMAprops (&tiles, tsize, lz + 4, lz + 17, lzsz - 17) && tiles)
				{
					const uint n = msize / 2, h = (n + 31) / 32;
					u8 *rgba = CALLOC ((size_t)256 * 8 * h, 4);
					for (uint i = 0; i < n; i++)
					{
						const uint e = rd_le16 (map + 2 * i), t = e & 1023;
						if (64 * (t + 1) <= tsize)
							ntbgx_tile (rgba, 256, 8 * (i % 32), 8 * (i / 32), tiles + 64 * t, 8, e & 1024, e & 2048, 0, pal, psz / 2);
					}
					ok = level5_png (arg, ".png", rgba, 256, 8 * h);
				}
			}
		}
		FREE (map);
		FREE (tiles);
		FREE (lz);
	}
	else if (!strcasecmp (ext, ".nscr") && sz == 4 + 2ull * rd_le16 (raw) * rd_le16 (raw + 2) && rd_le16 (raw) && rd_le16 (raw + 2)
			 && rd_le16 (raw) <= 128 && rd_le16 (raw + 2) <= 128)
	{
		// Dungeon Explorer: {u16 width, u16 height, map}, with "<prefix>_bg.NCGR"/".NCLR" or "<prefix>.NCGR" for a leading part of the name
		const uint mw = rd_le16 (raw), mh = rd_le16 (raw + 2);
		u8 *chr = 0;
		size_t csz = 0;
		char stem[PATH_MAX], found[PATH_MAX];
		snprintf (stem, sizeof (stem), "%.*s", (int)(ext - arg), arg);
		ccp base = strrchr (arg, '/');
		const size_t keep = base ? base - arg + 2 : 1;
		*found = 0;
		while (!*found && strlen (stem) > keep)
		{
			for (uint k = 0; k < 2 && !*found; k++)
			{
				snprintf (path, sizeof (path), "%s%s.NCGR", stem, k ? "_bg" : "");
				if (!stat (path, &st))
					snprintf (found, sizeof (found), "%s%s", stem, k ? "_bg" : "");
			}
			char *cut = strrchr (stem, '_');
			if (!cut || strchr (cut, '/'))
				break;
			*cut = 0;
		}
		// otherwise the "_bg" tiles whose name starts most alike, at least "xxx_yyy_"
		if (!*found && base && (size_t)(base - arg) < sizeof (stem))
		{
			char folder[PATH_MAX];
			snprintf (folder, sizeof (folder), "%.*s", (int)(base - arg), arg);
			ccp name = base + 1, first = strchr (name, '_'), second = first ? strchr (first + 1, '_') : 0;
			size_t best = second ? second - name : 0;
			DIR *dir = best ? opendir (folder) : 0;
			struct dirent *de;
			while (dir && (de = readdir (dir)) != 0)
			{
				const size_t len = strlen (de->d_name);
				if (len < 9 || strcasecmp (de->d_name + len - 8, "_bg.NCGR"))
					continue;
				size_t same = 0;
				while (name[same] && name[same] == de->d_name[same])
					same++;
				if (same > best)
				{
					best = same;
					snprintf (found, sizeof (found), "%s/%.*s", folder, (int)(len - 5), de->d_name);
				}
			}
			if (dir)
				closedir (dir);
		}
		if (*found)
		{
			snprintf (path, sizeof (path), "%s.NCGR", found);
			if (!LoadFileAlloc (path, 0, 0, &chr, &csz, 0, 0, 0, false) && chr && csz > 0x30 && !memcmp (chr, "RGCN", 4))
			{
				snprintf (path, sizeof (path), "%s.NCLR", found);
				if (!stat (path, &st) && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal && psz > 0x28 + 32
					&& !memcmp (pal, "RLCN", 4))
				{
					const uint bpp = rd_le32 (chr + 0x1c) == 4 ? 8 : 4, ntiles = (csz - 0x30) / (8 * bpp), nc = (psz - 0x28) / 2;
					u8 *rgba = CALLOC ((size_t)64 * mw * mh, 4);
					for (uint i = 0; i < mw * mh; i++)
					{
						const uint e = rd_le16 (raw + 4 + 2 * i), t = e & 1023;
						if (t < ntiles)
							ntbgx_tile (rgba, 8 * mw, 8 * (i % mw), 8 * (i / mw), chr + 0x30 + 8 * bpp * t, bpp, e & 1024, e & 2048,
								bpp == 4 ? e >> 12 : 0, pal + 0x28, nc);
					}
					ok = level5_png (arg, ".png", rgba, 8 * mw, 8 * mh);
				}
			}
		}
		FREE (chr);
	}
	else if (sz > 16 && !strcasecmp (ext, ".bgmap") && rd_le16 (raw + 12) && rd_le16 (raw + 14) && rd_le16 (raw + 12) <= 1024 && rd_le16 (raw + 14) <= 128)
	{
		// Clique: ".bgmap" {12 bytes, u16 width, u16 height, map}, ".bgtile" {8 bytes, 8 bpp tiles}; map and tiles may be BIOS compressed, ".bgpal" 256 colours
		const uint mw = rd_le16 (raw + 12), mh = rd_le16 (raw + 14);
		u8 *lz = 0, *tiles = 0;
		size_t lzsz = 0;
		uint tsz = 0;
		snprintf (path, sizeof (path), "%.*s.bgtile", (int)(ext - arg), arg);
		if (!stat (path, &st) && !LoadFileAlloc (path, 0, 0, &lz, &lzsz, 0, 0, 0, false) && lz && lzsz > 12
			&& !ds_unbios (&tiles, &tsz, lz + 8, lzsz - 8) && tiles)
		{
			snprintf (path, sizeof (path), "%.*s.bgpal", (int)(ext - arg), arg);
			if (!stat (path, &st) && st.st_size >= 32 && st.st_size <= 512 && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal)
			{
				u8 *unpacked = 0;
				uint msz = 0;
				const u8 *map = raw + 16;
				if (sz - 16 != 2ull * mw * mh)
					map = !ds_unbios (&unpacked, &msz, raw + 16, sz - 16) && msz >= 2 * mw * mh ? unpacked : 0;
				u8 *rgba = map ? CALLOC ((size_t)64 * mw * mh, 4) : 0;
				for (uint i = 0; map && i < mw * mh; i++)
				{
					const uint e = rd_le16 (map + 2 * i), t = e & 1023;
					if (64 * (t + 1) <= tsz)
						ntbgx_tile (rgba, 8 * mw, 8 * (i % mw), 8 * (i / mw), tiles + 64 * t, 8, e & 1024, e & 2048, 0, pal, psz / 2);
				}
				if (rgba)
					ok = level5_png (arg, ".png", rgba, 8 * mw, 8 * mh);
				FREE (unpacked);
			}
		}
		FREE (lz);
		FREE (tiles);
	}
	else if (sz > 36 && !strcasecmp (ext, ".tex") && (rd_le32 (raw + 24) == 3 || rd_le32 (raw + 24) == 4) && rd_le32 (raw + 28) == 1
			 && rd_le32 (raw + 8) && rd_le32 (raw + 12) && rd_le32 (raw + 8) <= 1024 && rd_le32 (raw + 12) <= 1024)
	{
		// Puzzle Time: 36 byte header {u32, u32, u32 width, u32 height, ..., u32 DS texture format at 24, u32 1}, pixels with both
		// sides padded to a power of two, then the palette
		const uint fmt = rd_le32 (raw + 24), bits = fmt == 3 ? 4 : 8, w = rd_le32 (raw + 8), h = rd_le32 (raw + 12);
		uint pw = 8, ph = 8;
		while (pw < w)
			pw *= 2;
		while (ph < h)
			ph *= 2;
		const size_t pix = (size_t)pw * ph * bits / 8;
		if (36 + pix + (2u << bits) == sz)
			ok = dstex_png (arg, fmt, raw + 36, pw, ph, raw + 36 + pix, 1u << bits, true);
	}
	else if ((!strcasecmp (ext, ".IndexBitmap") && sz == 256 * 192) || (!strcasecmp (ext, ".char") && !(sz % 32) && sz <= 0x8000))
	{
		// The Tower DS: ".Char" 4 bit tiles and 256 x 192 ".IndexBitmap" pictures, each with a ".Palette" of the same name
		const bool bitmap = ext[1] == 'I' || ext[1] == 'i';
		snprintf (path, sizeof (path), "%.*s.Palette", (int)(ext - arg), arg);
		if (!stat (path, &st) && st.st_size == (bitmap ? 512 : 32) && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal)
		{
			if (bitmap)
				ok = dstex_png (arg, 4, raw, 256, 192, pal, 256, false);
			else
			{
				// no sizes are stored: square or twice as wide as high for sprite sized files, otherwise 32 tiles across
				const uint n = sz / 32, across = n <= 2 ? n : n <= 4 ? 2 : n <= 16 ? 4 : n <= 64 ? 8 : 32;
				ok = sheet_png (arg, raw, n, 4, across, pal, 16);
			}
		}
	}
	else if (!memcmp (raw, "BCGA", 4))
	{
		const u32 size = sz > 20 ? rd_le32 (raw + 16) : 0;
		snprintf (path, sizeof (path), "%.*s.%s", (int)(ext - arg), arg, ext[1] == 'C' ? "CLA" : "cla");
		if (size && 20ull + size <= sz && !stat (path, &st) && st.st_size < 0x1000 && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal && psz >= 44
			&& !memcmp (pal, "BCLA", 4))
		{
			const uint nc = (psz - 12) / 2, bpp = rd_le32 (raw + 8) == 4 ? 8 : 4;
			ok = sheet_png (arg, raw + 20, size / (8 * bpp), bpp, 32, pal + 12, nc);
		}
	}
	else if (!strcasecmp (ext, ".bchr"))
	{
		const u32 size = rd_le32 (raw);
		snprintf (path, sizeof (path), "%.*s.%s", (int)(ext - arg), arg, ext[1] == 'B' ? "BPAL" : "bpal");
		// animation frames share one palette under a shorter name
		if (stat (path, &st) && !sdpc_nearest (path, sizeof (path), arg, "bpal"))
			*path = 0;
		if (size && !(size & 63) && 4ull + size <= sz && !stat (path, &st) && st.st_size < 0x1000 && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal && psz >= 8)
			ok = sheet_png (arg, raw + 4, size / 64, 8, 32, pal + 4, (psz - 4) / 2);
	}
	FREE (raw);
	FREE (pal);
	return ok ? ERR_OK : ERR_NOTHING_TO_DO;
}
