// Tengai Makyou II: ".cobj" LZ10 packed 4 bit tiles, ".cplt" BGR555 palettes, ".cscr" tile map (32 wide, tile 0-9, flips 10-11, palette 12-15).
// A screen "name_0a.cscr" uses the tiles of "name_a.cobj", or has its own "name_0a.lcobj"; tiles without a screen are shown as a sheet. A 256 colour palette and no palette numbers in the map mean 8 bit tiles.
static enumError extract_tengai_file (ccp arg)
{
	ccp dot = strrchr (arg, '.');
	const bool screen = dot && !strcasecmp (dot, ".cscr");
	if (!screen && (!dot || strcasecmp (dot, ".cobj")))
		return ERR_NOTHING_TO_DO;
	char stem[PATH_MAX], path[PATH_MAX];
	snprintf (stem, sizeof (stem), "%.*s", (int)(dot - arg), arg);
	const size_t n = strlen (stem);
	struct stat st;
	// screens with tiles of their own
	snprintf (path, sizeof (path), "%s.lcobj", stem);
	const bool own = screen && !stat (path, &st);
	if (own)
		goto have_stem;
	if (screen && n > 3 && isdigit ((u8)stem[n - 2]) && stem[n - 3] == '_')
		memmove (stem + n - 2, stem + n - 1, 2);
have_stem:;
	u8 *obj = 0, *plt = 0, *map = 0, *tiles = 0;
	size_t osz = 0, psz = 0, msz = 0;
	uint tsz = 0;
	enumError err = ERR_NOTHING_TO_DO;
	snprintf (path, sizeof (path), "%s.%s", stem, own ? "lcobj" : "cobj");
	if (stat (path, &st) || LoadFileAlloc (path, 0, 0, &obj, &osz, 0, 0, 0, false) || !obj || osz < 8 || obj[0] != 0x10)
		goto done;
	snprintf (path, sizeof (path), "%s.cplt", stem);
	if (own && stat (path, &st) && strrchr (stem, '_'))
		// a set of screens shares the palette of its first one
		snprintf (path, sizeof (path), "%.*s_a0.cplt", (int)(strrchr (stem, '_') - stem), stem);
	if (stat (path, &st) || LoadFileAlloc (path, 0, 0, &plt, &psz, 0, 0, 0, false) || !plt || psz < 32 || psz > 512)
		goto done;
	if (screen && (LoadFileAlloc (arg, 0, 0, &map, &msz, 0, 0, 0, false) || !map || msz < 64 || msz > 0x2000))
		goto done;
	if (DecodeLZ10LZ11 (&tiles, &tsz, obj, osz) || !tiles || tsz < 32)
		goto done;
	uint maxt = 0, banks = 0;
	for (uint i = 0; screen && i < msz / 2; i++)
	{
		const uint e = rd_le16 (map + 2 * i);
		if ((e & 0x3ff) > maxt)
			maxt = e & 0x3ff;
		banks |= e >> 12;
	}
	const uint tb = screen && psz == 512 && !banks && 64 * (maxt + 1) <= tsz ? 64 : 32;
	const uint nent = screen ? msz / 2 : tsz / 32, wt = screen || nent > 32 ? 32 : nent, ht = (nent + wt - 1) / wt;
	if (!ht || ht > 256)
		goto done;
	u8 *rgba = CALLOC ((size_t)wt * ht * 64, 4);
	for (uint i = 0; i < nent; i++)
	{
		const uint e = screen ? rd_le16 (map + 2 * i) : i, t = screen ? e & 0x3ff : i;
		if (tb * (t + 1) <= tsz)
			ntbgx_tile (rgba, 8 * wt, 8 * (i % wt), 8 * (i / wt), tiles + tb * t, tb / 8, screen ? e >> 10 & 1 : 0, screen ? e >> 11 & 1 : 0, screen ? e >> 12 : 0, plt, psz / 2);
	}
	if (level5_png (arg, ".png", rgba, 8 * wt, 8 * ht))
		err = ERR_OK;
done:
	FREE (obj);
	FREE (plt);
	FREE (map);
	FREE (tiles);
	return err;
}
