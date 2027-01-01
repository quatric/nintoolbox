// Headerless BGR555 palettes (".nbfp", ".ntfp", ".plt", ".pal", also LZ10/LZ11 packed), written as a swatch PNG "<name>.png": 16 colours per row, 8 pixels per colour.
static enumError extract_rawpal_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	if (!ext || (strcasecmp (ext, ".nbfp") && strcasecmp (ext, ".ntfp") && strcasecmp (ext, ".pltt") && strcasecmp (ext, ".plt") && strcasecmp (ext, ".pal")))
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *dec = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	const u8 *d = raw;
	uint n = sz, ds = 0;
	if (sz > 8 && (raw[0] == 0x10 || raw[0] == 0x11) && !DecodeLZ10LZ11 (&dec, &ds, raw, sz) && dec && ds == rd_le32 (raw) >> 8)
		d = dec, n = ds;
	enumError err = ERR_NOTHING_TO_DO;
	// a palette is an even number of colours with the unused bit 15 clear
	bool ok = n >= 8 && n <= 8192 && !(n & 1) && memcmp (d, "RIFF", 4);
	for (uint i = 1; ok && i < n; i += 2)
		ok = !(d[i] & 0x80);
	if (ok)
	{
		const uint nc = n / 2, w = 16 * 8, h = (nc + 15) / 16 * 8;
		u8 *rgba = CALLOC ((size_t)w * h, 4);
		for (uint y = 0; y < h; y++)
			for (uint x = 0; x < w; x++)
			{
				const uint i = y / 8 * 16 + x / 8;
				if (i < nc)
					level5_colour (rgba + 4 * (y * w + x), rd_le16 (d + 2 * i), false);
			}
		if (level5_png (arg, ".png", rgba, w, h))
			err = ERR_OK;
	}
	FREE (dec);
	FREE (raw);
	return err;
}
