// Blood Bowl ".tex": {"FTEX", u32 32, u32 packed size, u32 size, u32 size, u8, u8, u8, u8 DS texture format, u16 width, u16 height, u32}, zlib stream at 32.
// The palette is the ".pal" (team colours) of the same folder; "team0.pal" is used when there are several.
static enumError extract_bbftex_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	if (!ext || strcasecmp (ext, ".tex"))
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *tex = 0, *pal = 0;
	size_t sz = 0, psz = 0;
	struct stat st;
	if (stat (arg, &st) || st.st_size < 40 || st.st_size > 0x400000 || LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	static const u8 bits[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
	const u32 csize = rd_le32 (raw + 8), usize = rd_le32 (raw + 12);
	const uint fmt = raw[23], w = rd_le16 (raw + 24), h = rd_le16 (raw + 26);
	if (!memcmp (raw, "FTEX", 4) && rd_le32 (raw + 4) == 32 && fmt < 8 && bits[fmt] && w && h && w <= 1024 && h <= 1024 && usize <= 0x400000 && 32ull + csize <= sz
		&& (u64)w * h * bits[fmt] / 8 <= usize)
	{
		uLongf got = usize;
		tex = MALLOC (usize);
		if (uncompress (tex, &got, raw + 32, csize) == Z_OK && got == usize)
		{
			char path[PATH_MAX];
			ccp slash = strrchr (arg, '/');
			snprintf (path, sizeof (path), "%.*s/team0.pal", slash ? (int)(slash - arg) : 1, slash ? arg : ".");
			if (stat (path, &st) || st.st_size > 512 || LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false))
				pal = 0, psz = 0;
			u8 grey[512];
			const uint nc = fmt == 1 ? 32 : fmt == 6 ? 8 : 1u << bits[fmt];
			for (uint i = 0; fmt != 7 && i < 256; i++)
			{
				const uint g = nc >= 32 ? i >> 3 : (i % nc) * 31 / (nc - 1), c = g * 0x421;
				grey[2 * i] = c, grey[2 * i + 1] = c >> 8;
			}
			if (dstex_png (arg, fmt, tex, w, h, pal && psz >= 4 ? pal : grey, pal && psz >= 4 ? psz / 2 : 256, true))
				err = ERR_OK;
		}
	}
	FREE (raw);
	FREE (tex);
	FREE (pal);
	return err;
}
