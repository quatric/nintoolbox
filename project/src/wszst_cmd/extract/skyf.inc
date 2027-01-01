// "SKYF" bitmap fonts (".sft", 39 DS titles, for example Wiffle Ball): {"SKYF", u32 glyphs, u32 glyph offset[glyphs], u32 ?, u16 colours, u16 ?, BGR555 palette}, then per glyph 40 bytes {u32 character, u32 advance, s32 -1, u32 ?, u16 storage width, u16 storage height, u16 ?, u16 ?, u32 size, u32 0, u16 width, u16 height, u16 ?, u16 ?} followed by 8 bit pixels. Colour 0 is transparent. All glyphs are drawn into "<name>.png", 16 per row.
static enumError extract_skyf_file (ccp arg)
{
	u8 head[8];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 8, f) == 8 && !memcmp (head, "SKYF", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 n = sz >= 8 ? rd_le32 (raw + 4) : 0;
	const size_t pp = 8 + (size_t)n * 4;
	const uint nc = n && n <= 0x2000 && pp + 8 <= sz ? rd_le16 (raw + pp + 4) : 0;
	if (nc && nc <= 256 && pp + 8 + nc * 2 <= sz)
	{
		uint cw = 0, ch = 0;
		bool ok = true;
		for (u32 i = 0; ok && i < n; i++)
		{
			const u32 o = rd_le32 (raw + 8 + 4 * i);
			ok = (size_t)o + 40 <= sz;
			if (ok)
			{
				const uint w = rd_le16 (raw + o + 16), h = rd_le16 (raw + o + 18);
				ok = w <= 128 && h <= 128 && (size_t)o + 40 + w * h <= sz;
				cw = w > cw ? w : cw;
				ch = h > ch ? h : ch;
			}
		}
		const uint cols = n < 16 ? n : 16, rows = (n + cols - 1) / cols;
		const u64 W = (u64)cols * (cw + 1), H = (u64)rows * (ch + 1);
		if (ok && cw && ch && W * H <= 4096 * 4096)
		{
			char png[PATH_MAX];
			if (opt_dest)
				SubstDest (png, sizeof (png), arg, opt_dest, 0, ".png", false);
			else
				snprintf (png, sizeof (png), "%s.png", arg);
			if (verbose >= 0 || testmode)
				fprintf (stdlog, "%sEXTRACT SKYF font:%s -> %s\n", testmode ? "WOULD " : "", arg, png);
			err = ERR_OK;
			u8 *rgba = !testmode && (opt_overwrite || access (png, F_OK)) ? CALLOC (W * H, 4) : 0;
			if (rgba)
			{
				const u8 *pal = raw + pp + 8;
				for (u32 i = 0; i < n; i++)
				{
					const u8 *g = raw + rd_le32 (raw + 8 + 4 * i);
					const uint w = rd_le16 (g + 16), h = rd_le16 (g + 18);
					for (uint y = 0; y < h; y++)
						for (uint x = 0; x < w; x++)
						{
							const uint v = g[40 + y * w + x];
							if (!v || v >= nc)
								continue;
							const u16 c = rd_le16 (pal + 2 * v);
							u8 *d = rgba + ((size_t)(i / cols * (ch + 1) + y) * W + i % cols * (cw + 1) + x) * 4;
							for (uint k = 0; k < 3; k++)
								d[k] = ((c >> (5 * k)) & 31) * 255 / 31;
							d[3] = 255;
						}
				}
				err = SaveDecodedRGBAToPNG (rgba, W, H, &le_func, png, 0, opt_overwrite); // takes ownership of rgba
			}
		}
	}
	FREE (raw);
	return err;
}
