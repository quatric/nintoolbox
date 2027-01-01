// "VPAL", "VCHR" and "VSCR" 2D graphics. VPAL: {"VPAL", u8[6], BGR555 colours at 10}. VCHR and VSCR: {"VCHR"/"VSCR", u16, path[128] of the palette (VCHR) or of the tiles (VSCR), u16 width, u16 height (in tiles, at 0x86), u16 8 bit flag, data at 0x8c: tiles, or a 16 bit text background map}. Written as PNG.
static u8 *vgfx_load (ccp arg, const u8 *raw, ccp magic, size_t *sz)
{
	// the referenced path is relative to the folder of the file or one of its parents
	char path[PATH_MAX];
	const size_t len = strnlen ((ccp)raw + 6, 128);
	u8 *d = 0;
	if (len && len < 128 && !strstr ((ccp)raw + 6, "..") && raw[6] != '/' && xfxt_up (path, sizeof (path), arg, raw + 6, len)
		&& !LoadFileAlloc (path, 0, 0, &d, sz, 0, 0, 0, false) && d && *sz >= 12 && !memcmp (d, magic, 4))
		return d;
	FREE (d);
	return 0;
}

static enumError extract_vgfx_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && (!memcmp (head, "VPAL", 4) || !memcmp (head, "VCHR", 4) || !memcmp (head, "VSCR", 4));
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *chr = 0, *pal = 0;
	size_t sz = 0, csz = 0, psz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	if (!memcmp (raw, "VPAL", 4))
	{
		const uint n = sz >= 12 ? (sz - 10) / 2 : 0;
		if (n && n <= 4096)
		{
			const uint h = (n + 15) / 16 * 8;
			u8 *rgba = CALLOC ((size_t)128 * h, 4);
			for (uint y = 0; y < h; y++)
				for (uint x = 0; x < 128; x++)
					if (y / 8 * 16 + x / 8 < n)
						level5_colour (rgba + 4 * (y * 128 + x), rd_le16 (raw + 10 + 2 * (y / 8 * 16 + x / 8)), false);
			if (level5_png (arg, ".png", rgba, 128, h))
				err = ERR_OK;
		}
		goto done;
	}
	const bool scr = raw[1] == 'S';
	if (sz < 0x8e)
		goto done;
	const uint w = rd_le16 (raw + 0x86), h = rd_le16 (raw + 0x88);
	if (!w || !h || w > 128 || h > 128)
		goto done;
	const u8 *tiles = raw, *map = 0;
	size_t tsz = sz;
	if (scr)
	{
		if (0x8c + 2 * (size_t)w * h > sz || !(chr = vgfx_load (arg, raw, "VCHR", &csz)) || csz < 0x8e)
			goto done;
		map = raw + 0x8c;
		tiles = chr;
		tsz = csz;
	}
	const uint bpp = rd_le16 (tiles + 0x8a) ? 8 : 4, tb = bpp * 8;
	const uint nt = (tsz - 0x8c) / tb;
	if (!nt || (!scr && (size_t)w * h > nt) || !(pal = vgfx_load (arg, tiles, "VPAL", &psz)))
		goto done;
	const uint nc = (psz - 10) / 2;
	u8 *rgba = CALLOC ((size_t)w * h * 64, 4);
	for (uint i = 0; i < w * h; i++)
	{
		// 64 tile wide maps are two 32 x 32 screen blocks
		const uint x = i % w, y = i / w;
		const uint j = w == 64 ? ((y / 32) * 2 + x / 32) * 1024 + y % 32 * 32 + x % 32 : i;
		const uint e = map ? rd_le16 (map + 2 * j) : i, t = map ? e & 0x3ff : i;
		if (t < nt)
			ntbgx_tile (rgba, w * 8, x * 8, y * 8, tiles + 0x8c + (size_t)t * tb, bpp, map ? e >> 10 & 1 : 0, map ? e >> 11 & 1 : 0, map && bpp == 4 ? e >> 12 : 0, pal + 10, nc);
	}
	if (level5_png (arg, ".png", rgba, w * 8, h * 8))
		err = ERR_OK;
done:
	FREE (pal);
	FREE (chr);
	FREE (raw);
	return err;
}

// Standard Windows BMP (uncompressed 1/4/8/16/24/32 bit) and Truevision TGA (types 1, 2, 3 and their RLE forms 9, 10, 11) images to "<name>.png".
static enumError extract_bmptga_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	const bool tga = ext && !strcasecmp (ext, ".tga");
	u8 head[2] = { 0 };
	FILE *f = fopen (arg, "rb");
	const bool got = f && fread (head, 1, 2, f) == 2;
	if (f)
		fclose (f);
	if (!got || (!tga && memcmp (head, "BM", 2)))
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *rgba = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	uint w = 0, h = 0;
	if (!tga)
	{
		if (sz < 54 || rd_le32 (raw + 14) < 40 || rd_le32 (raw + 30) > 3)
			goto done;
		const u32 off = rd_le32 (raw + 10), hs = rd_le32 (raw + 14), comp = rd_le32 (raw + 30);
		const s32 sh = (s32)rd_le32 (raw + 22);
		const uint bpp = rd_le16 (raw + 28);
		w = rd_le32 (raw + 18);
		h = sh < 0 ? -sh : sh;
		if (!w || !h || w > 4096 || h > 4096 || (comp && comp != 3) || (bpp != 1 && bpp != 4 && bpp != 8 && bpp != 16 && bpp != 24 && bpp != 32))
			goto done;
		const size_t stride = ((size_t)w * bpp + 31) / 32 * 4;
		uint nc = rd_le32 (raw + 46);
		if (bpp <= 8 && (!nc || nc > 1u << bpp))
			nc = 1u << bpp;
		if (off + stride * h > sz || (bpp <= 8 && 14 + (size_t)hs + 4 * nc > sz))
			goto done;
		// 16 bit: 5-6-5 only when the bit field says so, else 1-5-5-5
		const bool r565 = bpp == 16 && comp == 3 && 14 + 40 + 8 <= sz && rd_le32 (raw + 58) == 0x7e0;
		rgba = MALLOC ((size_t)w * h * 4);
		for (uint y = 0; y < h; y++)
		{
			const u8 *s = raw + off + stride * (sh < 0 ? y : h - 1 - y);
			for (uint x = 0; x < w; x++)
			{
				u8 *q = rgba + 4 * ((size_t)y * w + x);
				q[3] = 255;
				if (bpp <= 8)
				{
					const uint v = s[x * bpp / 8] >> (8 - bpp - x * bpp % 8) & ((1u << bpp) - 1);
					const u8 *c = raw + 14 + hs + 4 * (v < nc ? v : 0);
					q[0] = c[2], q[1] = c[1], q[2] = c[0];
				}
				else if (bpp == 16)
				{
					const u16 c = rd_le16 (s + 2 * x);
					q[0] = (c >> (r565 ? 11 : 10) & 31) * 255 / 31;
					q[1] = r565 ? (c >> 5 & 63) * 255 / 63 : (c >> 5 & 31) * 255 / 31;
					q[2] = (c & 31) * 255 / 31;
				}
				else
				{
					const u8 *c = s + x * (bpp / 8);
					q[0] = c[2], q[1] = c[1], q[2] = c[0];
				}
			}
		}
	}
	else
	{
		if (sz < 19)
			goto done;
		const uint idl = raw[0], cmt = raw[1], type = raw[2], cml = rd_le16 (raw + 5), cmb = raw[7], bpp = raw[16];
		w = rd_le16 (raw + 12);
		h = rd_le16 (raw + 14);
		const uint base = type & ~8u, pb = (bpp + 7) / 8, cb = (cmb + 7) / 8;
		if (!w || !h || w > 4096 || h > 4096 || cmt > 1 || base < 1 || base > 3 || (type & ~11u)
			|| (base == 1 ? !cmt || bpp != 8 || cb < 2 || cb > 4 : base == 2 ? bpp != 15 && bpp != 16 && bpp != 24 && bpp != 32 : bpp != 8))
			goto done;
		const u8 *cm = raw + 18 + idl;
		size_t i = 18 + idl + (cmt ? (size_t)cml * cb : 0);
		if (i >= sz)
			goto done;
		rgba = MALLOC ((size_t)w * h * 4);
		u8 px[4] = { 0 };
		uint run = 0, lit = 0;
		for (size_t n = 0; n < (size_t)w * h; n++)
		{
			bool read = true;
			if (type & 8)
			{
				if (!run && !lit)
				{
					if (i >= sz)
						goto done;
					const u8 c = raw[i++];
					if (c & 128)
						run = (c & 127) + 1;
					else
						lit = c + 1;
				}
				if (lit)
					lit--;
				else
				{
					read = run == (raw[i - 1] & 127) + 1u && (raw[i - 1] & 128);
					run--;
				}
			}
			if (read)
			{
				if (i + pb > sz)
					goto done;
				memcpy (px, raw + i, pb);
				i += pb;
			}
			u8 c[4] = { 0, 0, 0, 255 };
			const u8 *src = px;
			uint nb = pb;
			if (base == 1)
			{
				const uint v = px[0] - rd_le16 (raw + 3);
				if (v >= cml)
					goto done;
				src = cm + v * cb;
				nb = cb;
			}
			if (base == 3)
				c[0] = c[1] = c[2] = src[0];
			else if (nb == 2)
			{
				const u16 v = rd_le16 (src);
				c[0] = (v >> 10 & 31) * 255 / 31, c[1] = (v >> 5 & 31) * 255 / 31, c[2] = (v & 31) * 255 / 31;
			}
			else
			{
				c[0] = src[2], c[1] = src[1], c[2] = src[0];
				if (nb == 4)
					c[3] = src[3];
			}
			const uint x = n % w, y = n / w;
			memcpy (rgba + 4 * ((size_t)(raw[17] & 32 ? y : h - 1 - y) * w + (raw[17] & 16 ? w - 1 - x : x)), c, 4);
		}
	}
	if (level5_png (arg, ".png", rgba, w, h))
		err = ERR_OK;
	rgba = 0;
done:
	FREE (rgba);
	FREE (raw);
	return err;
}
