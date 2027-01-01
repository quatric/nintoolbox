// "0GSM" string tables (".msg", about 100 DS games, for example Princess Isabella: A Witch's Curse): {"0GSM", u32 rows, u32 ?, u32 ?, u32 cells[rows], u32 offset[sum of cells] (from the start of the file), NUL terminated strings}. Written as "<name>.tsv", one row per line with tab separated cells; tab, newline and backslash are escaped.
static enumError extract_gsm0_file (ccp arg)
{
	u8 head[16];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 16, f) == 16 && !memcmp (head, "0GSM", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 rows = sz >= 16 ? rd_le32 (raw + 4) : 0;
	bool ok = rows && rows <= (sz - 16) / 4;
	u64 cells = 0;
	for (u32 i = 0; ok && i < rows; i++)
		cells += rd_le32 (raw + 16 + 4 * i);
	const u64 tab = 16 + 4 * (u64)rows;
	ok = ok && cells && cells <= (sz - tab) / 4;
	for (u64 i = 0; ok && i < cells; i++)
	{
		const u32 o = rd_le32 (raw + tab + 4 * i);
		ok = o >= tab + 4 * cells && o < sz;
	}
	if (ok)
	{
		char path[PATH_MAX];
		if (opt_dest)
			SubstDest (path, sizeof (path), arg, opt_dest, 0, ".tsv", false);
		else
			snprintf (path, sizeof (path), "%s.tsv", arg);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT 0GSM strings:%s -> %s\n", testmode ? "WOULD " : "", arg, path);
		err = ERR_OK;
		if (!testmode)
		{
			File_t F;
			err = CreateFileOpt (&F, true, path, false, arg);
			if (F.f)
			{
				u64 c = 0;
				for (u32 r = 0; r < rows; r++)
				{
					const u32 n = rd_le32 (raw + 16 + 4 * r);
					for (u32 i = 0; i < n; i++, c++)
					{
						if (i)
							fputc ('\t', F.f);
						for (size_t p = rd_le32 (raw + tab + 4 * c); p < sz && raw[p]; p++)
							if (raw[p] == '\n')
								fputs ("\\n", F.f);
							else if (raw[p] == '\r')
								fputs ("\\r", F.f);
							else if (raw[p] == '\t')
								fputs ("\\t", F.f);
							else if (raw[p] == '\\')
								fputs ("\\\\", F.f);
							else
								fputc (raw[p], F.f);
					}
					fputc ('\n', F.f);
				}
				ResetFile (&F, 0);
			}
		}
	}
	FREE (raw);
	return err;
}
