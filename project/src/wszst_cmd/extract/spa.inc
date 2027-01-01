// "SPA " particle archives (NITRO-System SPL, stored as " APS"): header {" APS", version, u16 emitters, u16 textures, u32, u32 emitter bytes, u32 texture bytes, u32 texture offset}. Each texture: {" TPS", u32 param (format, 8 << s, 8 << t, bit 16: colour 0 transparent), u32 texel bytes, u32 palette offset, u32 palette bytes, u32, u32, u32 total}, texels at 32. The textures are written as "<name>_<n>.png"; emitter parameters are not converted.
static enumError extract_spa_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && !memcmp (head, " APS", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const uint nt = sz >= 32 ? rd_le16 (raw + 10) : 0;
	size_t o = sz >= 32 ? rd_le32 (raw + 24) : 0;
	for (uint i = 0; i < nt && o + 32 <= sz && !memcmp (raw + o, " TPS", 4); i++)
	{
		const u32 param = rd_le32 (raw + o + 4), tlen = rd_le32 (raw + o + 8), po = rd_le32 (raw + o + 12), pl = rd_le32 (raw + o + 16), total = rd_le32 (raw + o + 28);
		if ((u64)o + 32 + tlen > sz || (u64)o + po + pl > sz || pl > 512 || total < 32)
			break;
		u8 pal[8 + 512] = "TTLP";
		wr_le32 (pal + 4, pl);
		memcpy (pal + 8, raw + o + po, pl);
		char suffix[32], png[PATH_MAX];
		snprintf (suffix, sizeof (suffix), "_%u.png", i);
		if (opt_dest)
			SubstDest (png, sizeof (png), arg, opt_dest, 0, suffix, false);
		else
			snprintf (png, sizeof (png), "%s%s", arg, suffix);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT SPA texture:%s -> %s\n", testmode ? "WOULD " : "", arg, png);
		if (testmode || !lxet_write_png_to (png, raw + o + 32, tlen, param & 15, 8u << (param >> 4 & 15), 8u << (param >> 8 & 15), param >> 16 & 1, pal, 8 + pl))
			err = ERR_OK;
		o += total;
	}
	FREE (raw);
	return err;
}
