// "XFXT" fonts of the LXET engine: {"XFXT", u16 height, u16 format, u32 length, palette path, u16 glyphs, glyphs x {u16 code, u32 offset (-1: none), u16 width}, pixels (width * height bytes per glyph)}. Glyphs are linear 8 bit indexes (format 0: A3I5) or, when the width field has its high byte set, 8x8 tiles (offset in tiles; format 0: 4 bit, 1: 8 bit). Written as a sheet "<name>.png", 16 glyphs per row.
// resolve "rel" against the folder of "file" or one of its parents (the data root)
static bool xfxt_up (char *out, size_t outsz, ccp file, const u8 *rel, size_t len)
{
	char dir[PATH_MAX];
	snprintf (dir, sizeof (dir), "%s", file);
	for (uint up = 0; up < 8; up++)
	{
		char *sl = strrchr (dir, '/');
		if (sl)
			*sl = 0;
		snprintf (out, outsz, "%s%.*s", sl ? "" : "./", (int)len, (ccp)rel);
		if (sl)
			snprintf (out, outsz, "%s/%.*s", dir, (int)len, (ccp)rel);
		if (!access (out, F_OK))
			return true;
		if (!sl)
			break;
	}
	return false;
}

// Second layout: 256 x {u32 tile (-1: none), u8 width, u8 GX OBJ shape (bits 6-7) and size (bits 4-5)}, u32 tile bytes, 4 bit tiles; the record index is the character code.
static enumError xfxt_obj (ccp arg, const u8 *raw, size_t sz, size_t o, u32 pl)
{
	static const u8 ow[3][4] = { { 1, 2, 4, 8 }, { 2, 4, 4, 8 }, { 1, 1, 2, 4 } }, oh[3][4] = { { 1, 2, 4, 8 }, { 1, 1, 2, 4 }, { 2, 4, 4, 8 } };
	const size_t data = o + 256 * 6 + 4;
	if (data > sz || rd_le32 (raw + data - 4) > sz - data)
		return ERR_NOTHING_TO_DO;
	const u32 tb = rd_le32 (raw + data - 4);
	uint cw = 0, ch = 0;
	for (uint i = 0; i < 256; i++)
	{
		const u8 *r = raw + o + 6 * i;
		const u32 off = rd_le32 (r);
		if (off == 0xffffffffu)
			continue;
		const uint sh = r[5] >> 6, n = r[5] >> 4 & 3;
		if (sh > 2 || ((u64)off + ow[sh][n] * oh[sh][n]) * 32 > tb)
			return ERR_NOTHING_TO_DO;
		if (ow[sh][n] * 8u > cw)
			cw = ow[sh][n] * 8;
		if (oh[sh][n] * 8u > ch)
			ch = oh[sh][n] * 8;
	}
	char pp[PATH_MAX];
	u8 *pal = 0;
	size_t psz = 0;
	if (!cw || !xfxt_up (pp, sizeof (pp), arg, raw + 12, pl) || LoadFileAlloc (pp, 0, 0, &pal, &psz, 0, 0, 0, false) || !pal || psz < 10 || memcmp (pal, "TTLP", 4))
	{
		FREE (pal);
		return ERR_NOTHING_TO_DO;
	}
	const uint nc = (psz - 8) / 2, W = 16 * (cw + 1), H = 16 * (ch + 1);
	u8 *rgba = CALLOC ((size_t)W * H, 4);
	for (uint i = 0; i < 256; i++)
	{
		const u8 *r = raw + o + 6 * i;
		const u32 off = rd_le32 (r);
		if (off == 0xffffffffu)
			continue;
		const uint sh = r[5] >> 6, n = r[5] >> 4 & 3, tw = ow[sh][n], th = oh[sh][n];
		for (uint y = 0; y < th * 8; y++)
			for (uint x = 0; x < tw * 8; x++)
			{
				const u8 *t = raw + data + ((size_t)off + y / 8 * tw + x / 8) * 32;
				const uint ci = t[y % 8 * 4 + x % 8 / 2] >> (4 * (x & 1)) & 15;
				if (ci && ci < nc)
					level5_colour (rgba + 4 * ((size_t)(i / 16 * (ch + 1) + y) * W + i % 16 * (cw + 1) + x), rd_le16 (pal + 8 + 2 * ci), false);
			}
	}
	FREE (pal);
	return level5_png (arg, ".png", rgba, W, H) ? ERR_OK : ERR_NOTHING_TO_DO;
}

static enumError extract_xfxt_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && !memcmp (head, "XFXT", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *pal = 0;
	size_t sz = 0, psz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const uint h = sz >= 16 ? rd_le16 (raw + 4) : 0, fmt = sz >= 16 ? rd_le16 (raw + 6) : 9;
	const u32 pl = sz >= 16 ? rd_le32 (raw + 8) : 0;
	if (!h || h > 128 || fmt > 1 || !pl || pl > 300 || 14 + (size_t)pl > sz)
		goto done;
	const size_t o = 12 + pl;
	if (rd_le16 (raw + o) == 0xffff)
	{
		err = xfxt_obj (arg, raw, sz, o, pl);
		goto done;
	}
	const uint ng = rd_le16 (raw + o);
	const size_t table = o + 2, base = table + 8 * (size_t)ng + 4; // the table ends with one spare word
	if (!ng || ng > 4096 || base > sz)
		goto done;
	// two layouts: linear 8 bit glyphs (u16 width), or 8x8 tiles (width in the low byte, offset counted in tiles; format 0: 4 bit, 1: 8 bit)
	bool tiled = false;
	for (uint i = 0; i < ng; i++)
		tiled |= rd_le16 (raw + table + 8 * (size_t)i + 6) > 255;
	const uint tb = tiled ? fmt ? 64 : 32 : 1;
	uint mw = 0;
	for (uint i = 0; i < ng; i++)
	{
		const u8 *r = raw + table + 8 * (size_t)i;
		const u32 off = rd_le32 (r + 2);
		if (off == 0xffffffffu)
			continue;
		const uint w = tiled ? r[6] : rd_le16 (r + 6);
		const u64 need = tiled ? (u64)(off + (w + 7) / 8 * ((h + 7) / 8)) * tb : off + (u64)w * h;
		if (w > 128 || base + need > sz)
			goto done;
		if (w > mw)
			mw = w;
	}
	char pp[PATH_MAX];
	if (!mw || !xfxt_up (pp, sizeof (pp), arg, raw + 12, pl) || LoadFileAlloc (pp, 0, 0, &pal, &psz, 0, 0, 0, false) || !pal || psz < 10 || memcmp (pal, "TTLP", 4))
		goto done;
	uint nc = rd_le32 (pal + 4) / 2;
	if (nc > (psz - 8) / 2)
		nc = (psz - 8) / 2;
	const uint cw = mw + 1, W = 16 * cw, H = (ng + 15) / 16 * (h + 1);
	u8 *rgba = CALLOC ((size_t)W * H, 4);
	for (uint i = 0; i < ng; i++)
	{
		const u8 *r = raw + table + 8 * (size_t)i;
		const u32 off = rd_le32 (r + 2);
		const uint w = tiled ? r[6] : rd_le16 (r + 6);
		if (off == 0xffffffffu)
			continue;
		for (uint y = 0; y < h; y++)
			for (uint x = 0; x < w; x++)
			{
				uint v;
				if (!tiled)
					v = raw[base + off + y * w + x];
				else
				{
					const u8 *t = raw + base + (size_t)(off + y / 8 * ((w + 7) / 8) + x / 8) * tb;
					v = fmt ? t[y % 8 * 8 + x % 8] : t[y % 8 * 4 + x % 8 / 2] >> (4 * (x & 1)) & 15;
				}
				const uint ci = tiled || fmt ? v : v & 31, a = tiled || fmt ? (v ? 255 : 0) : (v >> 5) * 255 / 7;
				if (ci >= nc || !a)
					continue;
				u8 *q = rgba + 4 * ((size_t)(i / 16 * (h + 1) + y) * W + i % 16 * cw + x);
				level5_colour (q, rd_le16 (pal + 8 + 2 * ci), false);
				q[3] = a;
			}
	}
	if (level5_png (arg, ".png", rgba, W, H))
		err = ERR_OK;
done:
	FREE (pal);
	FREE (raw);
	return err;
}
