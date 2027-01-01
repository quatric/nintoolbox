// Latin-1 text files of the "Mi Experto en ..." series (30 DS titles). "SERQ" (".quo"): {"SERQ", u16 text size, u16 records}, per record {u16 id, text}. "SDRW" (".dic" dictionaries): {"SDRW", u16 ?}, then 680 byte records with the word at 9 (15 bytes), and NUL padded texts at 24 (200), 224 (256) and 480 (200). Written as tab separated UTF-8 "<name>.tsv".
static void serq_put (FILE *f, const u8 *s, size_t n)
{
	for (size_t i = 0; i < n && s[i]; i++)
		if (s[i] == '\n')
			fputs ("\\n", f);
		else if (s[i] == '\r')
			fputs ("\\r", f);
		else if (s[i] == '\t')
			fputs ("\\t", f);
		else if (s[i] == '\\')
			fputs ("\\\\", f);
		else if (s[i] < 0x80)
			fputc (s[i], f);
		else
		{
			fputc (0xc0 | s[i] >> 6, f);
			fputc (0x80 | (s[i] & 0x3f), f);
		}
}

static enumError extract_serq_file (ccp arg)
{
	u8 head[8];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 8, f) == 8 && (!memcmp (head, "SERQ", 4) || !memcmp (head, "SDRW", 4));
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const bool quo = !memcmp (raw, "SERQ", 4);
	const uint tl = sz >= 8 ? rd_le16 (raw + 4) : 0, nq = sz >= 8 ? rd_le16 (raw + 6) : 0;
	if (quo ? tl && nq && sz == 8 + (size_t)nq * (tl + 2) : sz > 6 && !((sz - 6) % 680))
	{
		char path[PATH_MAX];
		if (opt_dest)
			SubstDest (path, sizeof (path), arg, opt_dest, 0, ".tsv", false);
		else
			snprintf (path, sizeof (path), "%s.tsv", arg);
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT %s text:%s -> %s\n", testmode ? "WOULD " : "", quo ? "SERQ" : "SDRW", arg, path);
		err = ERR_OK;
		if (!testmode)
		{
			File_t F;
			err = CreateFileOpt (&F, true, path, false, arg);
			if (F.f)
			{
				if (quo)
					for (uint i = 0; i < nq; i++)
					{
						const u8 *r = raw + 8 + (size_t)i * (tl + 2);
						fprintf (F.f, "%u\t", rd_le16 (r));
						serq_put (F.f, r + 2, tl);
						fputc ('\n', F.f);
					}
				else
					for (size_t o = 6; o + 680 <= sz; o += 680)
					{
						static const u16 at[4][2] = { { 9, 15 }, { 24, 200 }, { 224, 256 }, { 480, 200 } };
						for (uint k = 0; k < 4; k++)
						{
							if (k)
								fputc ('\t', F.f);
							serq_put (F.f, raw + o + at[k][0], at[k][1]);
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
