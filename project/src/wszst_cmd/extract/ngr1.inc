// "NGR1" sprites (".ngr" of about a dozen DS hidden object games, for example Mystery Quest: Curse of the Ancient Spirits), little endian: {"NGR1", u32 pixel offset, u32 pixel size, u32 ?, u32 0, u32 palette offset, u32 palette size, u32 piece table offset, u32 piece table size, u16 width, u16 height}, 8 bit pixels, BGR555 palette, then one 12 byte {s16 x, s16 y, u16 width, u16 height, u32 pixel offset} per hardware sprite, each stored as 8x8 tiles. Colour 0 is transparent. Written as "<name>.png".
static enumError extract_ngr1_file (ccp arg)
{
	u8 head[40];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 40, f) == 40 && !memcmp (head, "NGR1", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 po = rd_le32 (raw + 4), ps = rd_le32 (raw + 8), co = rd_le32 (raw + 20), cs = rd_le32 (raw + 24), oo = rd_le32 (raw + 28),
		os = rd_le32 (raw + 32);
	const uint w = rd_le16 (raw + 36), h = rd_le16 (raw + 38);
	u8 *rgba = 0;
	if (!w || !h || w > 4096 || h > 4096 || (u64)po + ps > sz || (u64)co + cs > sz || cs > 512 || (cs & 1) || (u64)oo + os > sz || !os
		|| os % 12 || !(rgba = CALLOC (w * h, 4)))
		goto done;
	for (u32 o = oo; o < oo + os; o += 12)
	{
		const int x0 = (s16)rd_le16 (raw + o), y0 = (s16)rd_le16 (raw + o + 2);
		const uint ow = rd_le16 (raw + o + 4), oh = rd_le16 (raw + o + 6);
		const u32 off = rd_le32 (raw + o + 8);
		if (!ow || !oh || ow % 8 || oh % 8 || ow > 64 || oh > 64 || (u64)off + ow * oh > ps)
			goto done;
		for (uint i = 0; i < ow * oh; i++)
		{
			const uint v = raw[po + off + i], t = i / 64;
			const int x = x0 + (int)(t % (ow / 8) * 8 + i % 8), y = y0 + (int)(t / (ow / 8) * 8 + i % 64 / 8);
			if (!v || 2 * v >= cs || x < 0 || y < 0 || x >= (int)w || y >= (int)h)
				continue;
			const u16 c = rd_le16 (raw + co + 2 * v);
			u8 *d = rgba + ((size_t)y * w + x) * 4;
			for (uint k = 0; k < 3; k++)
				d[k] = ((c >> (5 * k)) & 31) * 255 / 31;
			d[3] = 255;
		}
	}
	{
		char png[PATH_MAX];
		if (opt_dest)
			SubstDest (png, sizeof (png), arg, opt_dest, 0, ".png", false);
		else
			snprintf (png, sizeof (png), "%s.png", arg);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT NGR1 sprite:%s -> %s\n", testmode ? "WOULD " : "", arg, png);
		err = ERR_OK;
		if (!testmode && (opt_overwrite || access (png, F_OK)))
		{
			err = SaveDecodedRGBAToPNG (rgba, w, h, &le_func, png, 0, opt_overwrite); // takes ownership of rgba
			rgba = 0;
		}
	}
done:
	FREE (rgba);
	FREE (raw);
	return err;
}
