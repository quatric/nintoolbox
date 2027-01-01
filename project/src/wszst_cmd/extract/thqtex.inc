// Writes "<name>.png" from texels in DS texture format 1 (A3I5), 2 (4 colour), 3 (16 colour), 4 (256 colour), 6 (A5I3) or 7 (direct) with "nc" BGR555 colours.
static bool dstex_png (ccp arg, uint fmt, const u8 *tex, uint w, uint h, const u8 *pal, uint nc, bool clear0)
{
	static const u8 bits[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
	u8 *rgba = CALLOC ((size_t)w * h, 4);
	for (size_t n = 0; n < (size_t)w * h; n++)
	{
		u8 *q = rgba + 4 * n;
		if (fmt == 7)
		{
			const u16 c = rd_le16 (tex + 2 * n);
			level5_colour (q, c, false);
			q[3] = c & 0x8000 ? 255 : 0;
			continue;
		}
		const uint v = tex[n * bits[fmt] / 8] >> (n * bits[fmt] % 8) & ((1u << bits[fmt]) - 1);
		const uint idx = fmt == 1 ? v & 31 : fmt == 6 ? v & 7 : v;
		if (idx < nc)
			level5_colour (q, rd_le16 (pal + 2 * idx), false);
		q[3] = fmt == 1 ? (v >> 5) * 255 / 7 : fmt == 6 ? (v >> 3) * 255 / 31 : clear0 && !v ? 0 : 255;
	}
	return level5_png (arg, ".png", rgba, w, h);
}

// THQ ".tex" textures with their same named ".pal" (Cars, Ratatouille, WALL-E): both start {u16 version 9 or 10, u16 DS texture format, u16 colour 0 transparent, u16 log2(width / 8), u16 log2(height / 8)}, data at 18 (version 9) or 20 (version 10). Formats: 1 A3I5, 2 4 colour, 3 16 colour, 4 256 colour, 6 A5I3, 7 direct. Written as PNG.
static enumError extract_thqtex_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	if (!ext || strcasecmp (ext, ".tex"))
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *pal = 0;
	size_t sz = 0, psz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	if (sz < 22 || (rd_le16 (raw) != 9 && rd_le16 (raw) != 10))
		goto done;
	const uint hs = rd_le16 (raw) == 9 ? 18 : 20, fmt = rd_le16 (raw + 2), clear0 = rd_le16 (raw + 4), lw = rd_le16 (raw + 6), lh = rd_le16 (raw + 8);
	static const u8 bits[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
	if (fmt > 7 || !bits[fmt] || clear0 > 1 || lw > 7 || lh > 7)
		goto done;
	const uint w = 8 << lw, h = 8 << lh;
	if (sz != hs + (size_t)w * h * bits[fmt] / 8)
		goto done;
	uint nc = 0;
	if (fmt != 7)
	{
		char path[PATH_MAX];
		snprintf (path, sizeof (path), "%.*s.pal", (int)(ext - arg), arg);
		if (access (path, F_OK) || LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) || !pal || psz < hs + 2 || rd_le16 (pal) != rd_le16 (raw))
			goto done;
		nc = (psz - hs) / 2;
	}
	if (dstex_png (arg, fmt, raw + hs, w, h, pal ? pal + hs : 0, nc, clear0))
		err = ERR_OK;
done:
	FREE (pal);
	FREE (raw);
	return err;
}

// Other single file ".tex" layouts. "NTEX": {"NTEX", u32 texel size, u16 palette size, u16 width, u16 height, u16, u16, u8 format at 18}, palette at 32, texels after it. "TextureObject": format at 32, log2(width / 8) at 36, texel size and offset at 48, palette size and offset at 56 (the stored height may be less than the declared one). Yamaha Supercross: {u32 1, u32 palette offset 0x34, u32 texel offset, u16 width, u16 height, u32 texel size, u32 palette size, u32 format}.
static enumError extract_onetex_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	if (!ext || strcasecmp (ext, ".tex"))
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	static const u8 bits[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
	uint fmt = 0, w = 0, h = 0;
	u32 toff = 0, tsize = 0, poff = 0, psize = 0;
	if (sz > 0x40 && !memcmp (raw, "NTEX", 4))
	{
		tsize = rd_le32 (raw + 4), psize = rd_le16 (raw + 8), w = rd_le16 (raw + 10), h = rd_le16 (raw + 12), fmt = raw[18];
		poff = 32, toff = 32 + psize;
	}
	else if (sz > 0x70 && !memcmp (raw, "TextureObject", 14))
	{
		fmt = rd_le32 (raw + 32);
		const uint lw = rd_le32 (raw + 36);
		tsize = rd_le32 (raw + 48), toff = rd_le32 (raw + 52), psize = rd_le32 (raw + 56), poff = rd_le32 (raw + 60);
		if (fmt < 8 && bits[fmt] && lw < 8)
			w = 8 << lw, h = (u64)tsize * 8 / bits[fmt] / w;
	}
	else if (sz > 0x34 && rd_le32 (raw) == 1 && rd_le32 (raw + 4) == 0x34)
	{
		poff = 0x34, toff = rd_le32 (raw + 8), w = rd_le16 (raw + 12), h = rd_le16 (raw + 14);
		tsize = rd_le32 (raw + 16), psize = rd_le32 (raw + 20), fmt = rd_le32 (raw + 24);
	}
	enumError err = ERR_NOTHING_TO_DO;
	if (fmt < 8 && bits[fmt] && w >= 8 && h >= 8 && w <= 1024 && h <= 1024 && (u64)w * h * bits[fmt] / 8 <= tsize && (u64)toff + tsize <= sz
		&& (u64)poff + psize <= sz && (fmt == 7 || psize >= 2)
		&& dstex_png (arg, fmt, raw + toff, w, h, raw + poff, psize / 2, false))
		err = ERR_OK;
	FREE (raw);
	return err;
}
