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

static enumError extract_sheets_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	struct stat st;
	if (!ext || (strcasecmp (ext, ".bpix") && strcasecmp (ext, ".btex") && strcasecmp (ext, ".bchr") && strcasecmp (ext, ".chr") && strcasecmp (ext, ".cga"))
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
