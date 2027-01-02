// "SDPC": u32 magic, u32le unpacked size, then one plain LZO1X stream. Found around NCGR, NCLR, NFTR, NMCR, NSBMD and game-private files of many DS titles.
// The unpacked file goes to "<name>.d/" together with the same-named tile, palette, cell and screen files, so that they still pair up.
static bool sdpc_unpack (ccp path, u8 **dec, uint *dsz)
{
	u8 *raw = 0;
	size_t sz = 0;
	struct stat st;
	*dec = 0;
	*dsz = 0;
	if (stat (path, &st) || st.st_size < 12 || st.st_size > 0x4000000 || LoadFileAlloc (path, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return false;
	bool ok = false;
	if (!memcmp (raw, "SDPC", 4))
	{
		const u32 total = rd_le32 (raw + 4);
		ok = total && total <= 0x4000000 && !DecodeLZO1XGrow (dec, dsz, raw + 8, sz - 8) && *dec && *dsz == total;
		if (!ok)
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	FREE (raw);
	return ok;
}

static enumError extract_sdpc_file (ccp arg, ccp basedir, uint depth)
{
	u8 *dec = 0;
	uint dsz = 0;
	if (depth > 6 || !sdpc_unpack (arg, &dec, &dsz))
		return ERR_NOTHING_TO_DO;
	ccp base = strrchr (arg, '/');
	base = base ? base + 1 : arg;

	enum { MAXPART = 5 };
	nintendo_sarc_entry_t *e = CALLOC (MAXPART, sizeof (*e));
	uint used = 0;
	enumError err = ERR_NOTHING_TO_DO;
	if (OwnedEntryAdd (e, used, base, dec, dsz))
		used++;

	ccp dot = strrchr (base, '.');
	static const char comp[][5] = { "ncgr", "nclr", "ncer", "nanr" };
	bool is_screen_set = dot && (!strcasecmp (dot, ".nscr") || !strcasecmp (dot, ".ncgr") || !strcasecmp (dot, ".ncer") || !strcasecmp (dot, ".nanr"));
	for (uint i = 0; is_screen_set && used && used < MAXPART && i < sizeof (comp) / sizeof (*comp); i++)
	{
		if (!strcasecmp (dot + 1, comp[i]))
			continue;
		for (uint up = 0; up < 2; up++)
		{
			char path[PATH_MAX], ext[5];
			snprintf (ext, sizeof (ext), "%s", comp[i]);
			for (char *p = ext; up && *p; p++)
				*p = toupper ((u8)*p);
			snprintf (path, sizeof (path), "%.*s.%s", (int)(dot - arg), arg, ext);
			u8 *c = 0;
			uint csz = 0;
			size_t plain = 0;
			if (!sdpc_unpack (path, &c, &csz))
			{
				struct stat st;
				if (stat (path, &st) || st.st_size > 0x4000000 || LoadFileAlloc (path, 0, 0, &c, &plain, 0, 0, 0, false) || !c)
					continue;
				csz = plain;
			}
			ccp cname = strrchr (path, '/');
			if (OwnedEntryAdd (e, used, cname ? cname + 1 : path, c, csz))
				used++;
			FREE (c);
			break;
		}
	}
	FREE (dec);
	if (used)
		err = write_owned_entries (arg, basedir, depth, "SDPC", e, used);
	else
		ResetOwnedEntries (e, MAXPART);
	return err;
}
