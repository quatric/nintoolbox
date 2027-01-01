// "TXTB" string tables (".textbin", 31 DS/DSiWare titles, for example 99 Bullets): {"TXTB", u32 size, <size> bytes of NUL terminated UTF-8 strings, "OFFT", u32 table size, u32 offset of string 1, 2, ...}. Written as "<name>.txt", one string per line with newlines and backslashes escaped.
static enumError extract_txtb_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && !memcmp (head, "TXTB", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;

	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;

	enumError err = ERR_NOTHING_TO_DO;
	const u32 bs = sz >= 16 ? rd_le32 (raw + 4) : 0;
	if (bs && bs <= sz - 16 && !memcmp (raw + 8 + bs, "OFFT", 4))
	{
		const u8 *blob = raw + 8, *tab = raw + 16 + bs;
		const u32 ts = rd_le32 (raw + 12 + bs);
		if (!(ts & 3) && ts <= sz - 16 - bs)
		{
			char path[PATH_MAX];
			if (opt_dest)
				SubstDest (path, sizeof (path), arg, opt_dest, 0, ".txt", false);
			else
				snprintf (path, sizeof (path), "%s.txt", arg);
			if (verbose >= 0 || testmode)
				fprintf (stdlog, "%sEXTRACT TXTB strings:%s -> %s\n", testmode ? "WOULD " : "", arg, path);
			err = ERR_OK;
			if (!testmode)
			{
				File_t F;
				err = CreateFileOpt (&F, true, path, false, arg);
				if (F.f)
				{
					for (u32 i = 0; i <= ts / 4; i++)
					{
						u32 p = i ? rd_le32 (tab + 4 * (i - 1)) : 0;
						if (p >= bs)
							break;
						for (; p < bs && blob[p]; p++)
							if (blob[p] == '\n')
								fputs ("\\n", F.f);
							else if (blob[p] == '\r')
								fputs ("\\r", F.f);
							else if (blob[p] == '\\')
								fputs ("\\\\", F.f);
							else
								fputc (blob[p], F.f);
						fputc ('\n', F.f);
					}
					ResetFile (&F, 0);
				}
			}
		}
	}
	FREE (raw);
	return err;
}
