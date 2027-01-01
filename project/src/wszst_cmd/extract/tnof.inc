// "TNOF" bitmap fonts (149 DS titles, for example Surf's Up; no extension or ".font"): {"TNOF", u32 version, u16 height (up to 16), u16 data size}, u8 width[256], u16 offset[256] into the data, then per glyph the columns from the left, each 2 x version bytes: version is the bits per pixel (1 or 4), top pixel in the low bits; colour 0 is transparent. Drawn into "<name>.png" as a 16 x 16 character grid.
static enumError extract_tnof_file (ccp arg)
{
	u8 head[12];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 12, f) == 12 && !memcmp (head, "TNOF", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	const uint bpp = rd_le32 (head + 4), h = rd_le16 (head + 8), ds = rd_le16 (head + 10);
	if (!h || h > 16 || (bpp != 1 && bpp != 4))
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	if (sz >= 780 + (size_t)ds)
	{
		uint cw = 1;
		for (uint c = 0; c < 256; c++)
			cw = raw[12 + c] > cw ? raw[12 + c] : cw;
		const uint W = 16 * (cw + 1), H = 16 * (h + 1);
		char png[PATH_MAX];
		if (opt_dest)
			SubstDest (png, sizeof (png), arg, opt_dest, 0, ".png", false);
		else
			snprintf (png, sizeof (png), "%s.png", arg);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT TNOF font:%s -> %s\n", testmode ? "WOULD " : "", arg, png);
		err = ERR_OK;
		u8 *rgba = !testmode && (opt_overwrite || access (png, F_OK)) ? CALLOC (W * H, 4) : 0;
		if (rgba)
		{
			for (uint c = 0; c < 256; c++)
			{
				const uint w = raw[12 + c], o = rd_le16 (raw + 268 + 2 * c);
				if (o + 2 * bpp * w > ds)
					continue;
				for (uint x = 0; x < w; x++)
					for (uint y = 0; y < h; y++)
					{
						const uint v = raw[780 + o + 2 * bpp * x + y * bpp / 8] >> (y * bpp % 8) & ((1 << bpp) - 1);
						if (v)
						{
							u8 *d = rgba + ((size_t)(c / 16 * (h + 1) + y) * W + c % 16 * (cw + 1) + x) * 4;
							memset (d, 255 - (v - 1) * 16, 3);
							d[3] = 255;
						}
					}
			}
			err = SaveDecodedRGBAToPNG (rgba, W, H, &le_func, png, 0, opt_overwrite); // takes ownership of rgba
		}
	}
	FREE (raw);
	return err;
}
