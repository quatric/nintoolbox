// "ST10" string tables (".bin" of Mario vs. Donkey Kong: Minis March Again!): {"ST10", u32 hash, u32 strings, char encoding[] NUL, ...}, from 0x20 one {u32 key hash, u32 offset, u32 offset, u16 length, u16 length} per string, then the UTF-8 text. Written as "<name>.txt", one "<hash>\t<text>" line per string.
static enumError extract_st10_file (ccp arg)
{
	u8 head[12];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 12, f) == 12 && !memcmp (head, "ST10", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 n = sz >= 0x20 ? rd_le16 (raw + 8) : 0;
	bool ok = n && 0x20 + (size_t)n * 16 <= sz;
	for (u32 i = 0; ok && i < n; i++)
	{
		const u8 *e = raw + 0x20 + 16 * i;
		ok = (u64)rd_le32 (e + 4) + rd_le16 (e + 12) <= sz;
	}
	if (ok)
	{
		char path[PATH_MAX];
		if (opt_dest)
			SubstDest (path, sizeof (path), arg, opt_dest, 0, ".txt", false);
		else
			snprintf (path, sizeof (path), "%s.txt", arg);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT ST10 strings:%s -> %s\n", testmode ? "WOULD " : "", arg, path);
		err = ERR_OK;
		if (!testmode)
		{
			File_t F;
			err = CreateFileOpt (&F, true, path, false, arg);
			if (F.f)
			{
				for (u32 i = 0; i < n; i++)
				{
					const u8 *e = raw + 0x20 + 16 * i;
					const u8 *s = raw + rd_le32 (e + 4);
					fprintf (F.f, "%08x\t", rd_le32 (e));
					for (uint k = 0; k < rd_le16 (e + 12) && s[k]; k++)
						if (s[k] == '\n')
							fputs ("\\n", F.f);
						else if (s[k] == '\r')
							fputs ("\\r", F.f);
						else if (s[k] == '\\')
							fputs ("\\\\", F.f);
						else
							fputc (s[k], F.f);
					fputc ('\n', F.f);
				}
				ResetFile (&F, 0);
			}
		}
	}
	FREE (raw);
	return err;
}
