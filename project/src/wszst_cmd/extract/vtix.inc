// "VTIX" textures (".tix", 20 DS titles, for example Imagine: Fashion Model and Ener-G: Horse Riders): 40 byte header {"VTIX", u8[4] version, u32 width, u32 height, u32 bits per pixel (4, 8 or 32), u32 format (1 direct, 2 paletted), u32 texel bytes, u32 palette bytes, u32[2] unused}, texels, BGR555 palette. 32 bit texels are R,G,B,A. Written as "<name>.png"; colour 0 is kept opaque (the key is set by the game, not the file).
static enumError extract_vtix_file (ccp arg)
{
	u8 head[40];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 40, f) == 40 && !memcmp (head, "VTIX", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	const u32 w = rd_le32 (head + 8), h = rd_le32 (head + 12), bpp = rd_le32 (head + 16), ts = rd_le32 (head + 24), ps = rd_le32 (head + 28);
	if (!w || !h || w > 2048 || h > 2048 || (bpp != 4 && bpp != 8 && bpp != 32) || ts != w * h * bpp / 8 || ps > 512 || (ps & 1)
		|| (bpp < 32 && ps < 2))
		return ERR_NOTHING_TO_DO;

	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	if (sz >= 40 + (size_t)ts + ps)
	{
		char png[PATH_MAX];
		if (opt_dest)
			SubstDest (png, sizeof (png), arg, opt_dest, 0, ".png", false);
		else
			snprintf (png, sizeof (png), "%s.png", arg);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT VTIX texture:%s -> %s\n", testmode ? "WOULD " : "", arg, png);
		err = ERR_OK;
		if (!testmode && (opt_overwrite || access (png, F_OK)))
		{
			u8 *rgba = CALLOC (w * h, 4);
			if (!rgba)
				err = ERR_OUT_OF_MEMORY;
			else
			{
				const u8 *tex = raw + 40, *pal = tex + ts;
				bool any_alpha = false;
				for (u32 i = 0; i < w * h; i++)
				{
					u8 *d = rgba + 4 * i;
					if (bpp == 32)
					{
						memcpy (d, tex + 4 * i, 4);
						any_alpha |= d[3] != 0;
						continue;
					}
					const uint v = bpp == 8 ? tex[i] : tex[i / 2] >> (i & 1) * 4 & 15;
					const u16 c = 2 * v + 2 <= ps ? rd_le16 (pal + 2 * v) : 0;
					for (uint k = 0; k < 3; k++)
						d[k] = ((c >> (5 * k)) & 31) * 255 / 31;
					d[3] = 255;
				}
				if (bpp == 32 && !any_alpha)
					for (u32 i = 0; i < w * h; i++)
						rgba[4 * i + 3] = 255;
				err = SaveDecodedRGBAToPNG (rgba, w, h, &le_func, png, 0, opt_overwrite); // takes ownership of rgba
			}
		}
	}
	FREE (raw);
	return err;
}
