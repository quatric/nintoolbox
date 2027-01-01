// "GNAL" localisation tables: {"GNAL", u32 entries}, per entry {u32 id, u32 strings, strings x {u32 length, text}}. Written as "<name>.tsv" (one entry per line, strings tab separated).
static enumError extract_gnal_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && !memcmp (head, "GNAL", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	// check that the table is consumed exactly before writing anything
	const u32 n = sz >= 8 ? rd_le32 (raw + 4) : 0;
	size_t o = 8;
	u32 done = 0;
	for (; done < n && o + 8 <= sz; done++)
	{
		u32 k = rd_le32 (raw + o + 4);
		o += 8;
		for (; k && o + 4 <= sz && rd_le32 (raw + o) <= sz - o - 4; k--)
			o += 4 + rd_le32 (raw + o);
		if (k)
			break;
	}
	enumError err = ERR_NOTHING_TO_DO;
	if (n && done == n && o == sz)
	{
		char path[PATH_MAX];
		if (opt_dest)
			SubstDest (path, sizeof (path), arg, opt_dest, 0, ".tsv", false);
		else
			snprintf (path, sizeof (path), "%s.tsv", arg);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT GNAL text:%s -> %s\n", testmode ? "WOULD " : "", arg, path);
		err = ERR_OK;
		if (!testmode)
		{
			File_t F;
			err = CreateFileOpt (&F, true, path, false, arg);
			if (F.f)
			{
				o = 8;
				for (u32 i = 0; i < n; i++)
				{
					u32 k = rd_le32 (raw + o + 4);
					fprintf (F.f, "%u", rd_le32 (raw + o));
					for (o += 8; k; k--)
					{
						const u32 len = rd_le32 (raw + o);
						fputc ('\t', F.f);
						for (u32 c = 0; c < len && raw[o + 4 + c]; c++)
							if (raw[o + 4 + c] == '\n')
								fputs ("\\n", F.f);
							else if (raw[o + 4 + c] == '\t')
								fputs ("\\t", F.f);
							else
								fputc (raw[o + 4 + c], F.f);
						o += 4 + len;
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
