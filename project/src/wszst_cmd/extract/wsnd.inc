// "WSND" sound effects (".wsnd", 17 DS titles, for example Monster Buster Club): {"WSND", u32 sample rate, u32 channels, u32 data size, signed 8 bit PCM}. Written as "<name>.wav" (unsigned 8 bit).
static enumError extract_wsnd_file (ccp arg)
{
	u8 head[16];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 16, f) == 16 && !memcmp (head, "WSND", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	const u32 rate = rd_le32 (head + 4), ch = rd_le32 (head + 8), n = rd_le32 (head + 12);
	if (rate < 1000 || rate > 96000 || ch < 1 || ch > 2 || !n || n > 0x4000000)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	if (sz == 16 + (size_t)n)
	{
		char wav[PATH_MAX];
		if (opt_dest)
			SubstDest (wav, sizeof (wav), arg, opt_dest, 0, ".wav", false);
		else
			snprintf (wav, sizeof (wav), "%s.wav", arg);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT WSND sound:%s -> %s\n", testmode ? "WOULD " : "", arg, wav);
		err = ERR_OK;
		if (!testmode && (opt_overwrite || access (wav, F_OK)))
		{
			u8 h[44] = "RIFF....WAVEfmt ";
			wr_le32 (h + 4, 36 + n);
			wr_le32 (h + 16, 16);
			wr_le16 (h + 20, 1);
			wr_le16 (h + 22, (u16)ch);
			wr_le32 (h + 24, rate);
			wr_le32 (h + 28, rate * ch);
			wr_le16 (h + 32, (u16)ch);
			wr_le16 (h + 34, 8);
			memcpy (h + 36, "data", 4);
			wr_le32 (h + 40, n);
			File_t F;
			err = CreateFileOpt (&F, true, wav, false, arg);
			if (F.f)
			{
				for (u32 i = 0; i < n; i++)
					raw[16 + i] ^= 0x80;
				fwrite (h, 1, 44, F.f);
				fwrite (raw + 16, 1, n, F.f);
				ResetFile (&F, 0);
			}
		}
	}
	FREE (raw);
	return err;
}
