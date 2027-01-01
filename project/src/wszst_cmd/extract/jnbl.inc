// "JNBL" touch box lists (".bnbl" of Nintendo's uiStudio, for example New Super Mario Bros. and Nintendogs): {"JNBL", u16 0, u16 count}, then {u16 x, u16 y, u8 width, u8 height} per box; the top 4 bits of x and y are flags. Written as "<name>.tsv".
static enumError extract_jnbl_file (ccp arg)
{
	u8 raw[8 + 6 * 1024];
	FILE *f = fopen (arg, "rb");
	const size_t sz = f ? fread (raw, 1, sizeof (raw), f) : 0;
	const bool whole = f && sz < sizeof (raw);
	if (f)
		fclose (f);
	if (!whole || sz < 8 || memcmp (raw, "JNBL", 4))
		return ERR_NOTHING_TO_DO;
	const uint n = rd_le16 (raw + 6);
	if (!n || sz != 8 + 6 * (size_t)n)
		return ERR_NOTHING_TO_DO;
	char path[PATH_MAX];
	if (opt_dest)
		SubstDest (path, sizeof (path), arg, opt_dest, 0, ".tsv", false);
	else
		snprintf (path, sizeof (path), "%s.tsv", arg);
	if (verbose >= 0 || testmode)
		fprintf (stdlog, "%sEXTRACT JNBL boxes:%s -> %s\n", testmode ? "WOULD " : "", arg, path);
	if (testmode)
		return ERR_OK;
	File_t F;
	const enumError err = CreateFileOpt (&F, true, path, false, arg);
	if (F.f)
	{
		fputs ("x\ty\twidth\theight\tx_flags\ty_flags\n", F.f);
		for (uint i = 0; i < n; i++)
		{
			const u8 *e = raw + 8 + 6 * i;
			const uint x = rd_le16 (e), y = rd_le16 (e + 2);
			fprintf (F.f, "%u\t%u\t%u\t%u\t%u\t%u\n", x & 0xfff, y & 0xfff, e[4], e[5], x >> 12, y >> 12);
		}
		ResetFile (&F, 0);
	}
	return err;
}
