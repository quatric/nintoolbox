// NITRO raw graphics triple (".nbfc" characters, ".nbfp" palette, ".nbfs" screen) of about 1,800 DS games: headerless dumps of the tile data (4 or 8 bit, 8x8 tiles), a little endian BGR555 palette and
// a little endian u16 tile map (tile 0-9, h flip 10, v flip 11, palette bank 12-15, 32 tiles wide). The three files share one base name, so a ".nbfc" is rendered together with its ".nbfp" (required) and ".nbfs" (optional) (other games name the same raw triple ".char", ".til", ".chr" or ".cg" with a ".pal", ".plt", ".pltt", ".ntfp" or ".col" palette and a ".scr" map, handled the same way);
// without a map the tiles are shown as a 32 tiles wide sheet. Bit depth: 4 bit for palettes of 16 colors or maps that use palette banks, else 8 bit; a bank beyond the palette falls back to bank 0.
// Written as "<name>.png".
static u8 *nbfraw_load (ccp arg, ccp ext, size_t *sz)
{
	char path[PATH_MAX];
	u8 *d = 0;
	ccp dot = strrchr (arg, '.');
	if (!dot || (size_t)(dot - arg) + strlen (ext) >= sizeof (path))
		return 0;
	for (uint up = 0; up < 2; up++)
	{
		snprintf (path, sizeof (path), "%.*s", (int)(dot - arg), arg);
		char *q = path + strlen (path);
		for (ccp e = ext; *e; e++)
			*q++ = up ? toupper ((u8)*e) : *e;
		*q = 0;
		if (!access (path, F_OK) && !LoadFileAlloc (path, 0, 0, &d, sz, 0, 0, 0, false) && d)
			return d;
		FREE (d);
		d = 0;
	}
	return 0;
}

static enumError extract_nbfraw_file (ccp arg, ccp basedir, uint depth)
{
	ccp dot = strrchr (arg, '.');
	// the same headerless triple goes by several extension sets
	static const char *const sets[10] = { ".nbfc", ".char", ".til", ".chr", ".cg", ".nbfcn", ".bgi", ".tile", ".acg", ".raw" };
	static const char *const pals[10] = { ".nbfp", ".pal", ".plt", ".pltt", ".ntfp", ".col", ".nbfpn", ".bgp", ".acl", ".pal" };
	int set = -1;
	for (int i = 0; dot && i < 10; i++)
		if (!strcasecmp (dot, sets[i]))
			set = i;
	if (set < 0)
		return ERR_NOTHING_TO_DO;
	u8 *tiles = 0, *pal = 0, *map = 0, *rgba = 0;
	size_t tsz = 0, psz = 0, msz = 0;
	enumError err = ERR_NOTHING_TO_DO;
	if (LoadFileAlloc (arg, 0, 0, &tiles, &tsz, 0, 0, 0, false) || !tiles || tsz < 32 || tsz > 0x400000)
		goto done;
	// Saiyuuki ".CHR": {u32 tile count, 12 bytes, 4 bit tiles}
	if (set == 3 && tsz > 16 && rd_le32 (tiles) && rd_le32 (tiles) <= 0x4000 && tsz == 16 + 32ull * rd_le32 (tiles))
	{
		tsz -= 16;
		memmove (tiles, tiles + 16, tsz);
	}
	// ".raw" is too common a name: only the full ".raw/.map/.pal" triple (Safecracker)
	if (set == 9)
	{
		size_t n = 0, m = 0;
		u8 *a = nbfraw_load (arg, ".map", &n), *b = nbfraw_load (arg, ".pal", &m);
		const bool all = a && b && n == 1536 && m == 512 && !(tsz % 64);
		FREE (a);
		FREE (b);
		if (!all)
			goto done;
	}
	// headerless only: a printable 4 letter start is some other container, and the other extension sets must be whole tiles
	if (set && ((tsz % 32 && memcmp (tiles, "AGBC", 4)) || !memcmp (tiles, "RGCN", 4) || !memcmp (tiles, "NCCG", 4)))
		goto done;
	for (int i = 0; !pal && i < 10; i++)
	{
		pal = nbfraw_load (arg, pals[(i + (set == 9 ? 1 : set == 8 ? 8 : set == 7 ? 1 : set >= 5 ? set + 1 : set ? 1 : 0)) % 10], &psz);
		// Drawn to Life keeps some palettes LZ10 packed
		if (pal && psz > 8 && pal[0] == 0x10 && !pal[3] && rd_le32 (pal) >> 8 >= 32 && rd_le32 (pal) >> 8 <= 512 && !(rd_le32 (pal) >> 8 & 31))
		{
			u8 *dec = 0;
			uint dsz = 0;
			if (!DecodeLZ10LZ11 (&dec, &dsz, pal, psz) && dec && dsz == rd_le32 (pal) >> 8)
			{
				FREE (pal);
				pal = dec;
				psz = dsz;
			}
			else
				FREE (dec);
		}
		if (pal && (psz < 2 || psz > 0x204 || (psz & 1) || (psz >= 4 && !memcmp (pal, "RIFF", 4))))
			pal = (FREE (pal), (u8 *)0);
	}
	// Saiyuuki: the ".SCR" starts with {u32 width, u32 height, u32 0, u32} and the text layers take their palette from code
	uint scr_w = 0;
	if (set == 3)
	{
		size_t n = 0;
		u8 *m = nbfraw_load (arg, ".scr", &n);
		if (m && n > 16)
		{
			const u32 w = rd_le32 (m), h = rd_le32 (m + 4);
			if (w && h && w <= 1024 && h <= 1024 && !(w % 8) && !(h % 8) && !rd_le32 (m + 8) && 16 + 2ull * (w / 8) * (h / 8) == n)
				scr_w = w / 8;
		}
		FREE (m);
		if (scr_w && !pal)
		{
			psz = 32;
			pal = MALLOC (psz);
			for (uint i = 0; i < 16; i++)
			{
				const uint g = i * 2 * 0x421;
				pal[2 * i] = g, pal[2 * i + 1] = g >> 8;
			}
		}
	}
	if (!pal)
		goto done;
	// Bouken-ou Beet: tiles and palette each start with their own u32 size
	if (tsz > 4 && psz > 4 && rd_le32 (tiles) == tsz - 4 && rd_le32 (pal) == psz - 4)
	{
		tsz -= 4, psz -= 4;
		memmove (tiles, tiles + 4, tsz);
		memmove (pal, pal + 4, psz);
	}
	map = nbfraw_load (arg, set == 9 ? ".map" : set == 8 ? ".asc" : set == 7 ? ".tmap" : set == 6 ? ".bgs" : set ? ".scr" : ".nbfs", &msz);
	if (map && msz >= 4 && !memcmp (map, "VSCR", 4))
		map = (FREE (map), (u8 *)0), msz = 0;
	// "AGBC" tiles (".chr" with a ".col" palette): {"AGBC", u32 8 bit flag, u32 width, u32 height (tiles), tiles}
	uint hdr_bpp = 0, hdr_w = 0;
	if (tsz > 16 && !memcmp (tiles, "AGBC", 4) && rd_le32 (tiles + 4) <= 1 && rd_le32 (tiles + 8) && rd_le32 (tiles + 8) <= 128)
	{
		hdr_bpp = rd_le32 (tiles + 4) ? 8 : 4;
		hdr_w = rd_le32 (tiles + 8);
		tsz -= 16;
		memmove (tiles, tiles + 16, tsz);
	}
	// some games put {u16 width, u16 height (tiles)} in front of the map
	uint map_w = 0;
	if (msz > 4 && rd_le16 (map) && rd_le16 (map + 2) && rd_le16 (map) <= 64 && 4 + 2ull * rd_le16 (map) * rd_le16 (map + 2) == msz)
	{
		map_w = rd_le16 (map);
		msz -= 4;
		memmove (map, map + 4, msz);
	}
	// Animal Planet: the ".tmap" starts with {u8 width, u8 height}
	if (set == 7 && msz > 2 && map[0] && map[1] && 2 + 2ull * map[0] * map[1] == msz)
	{
		map_w = map[0];
		msz -= 2;
		memmove (map, map + 2, msz);
	}
	if (scr_w && map && msz > 16)
	{
		map_w = scr_w;
		msz -= 16;
		memmove (map, map + 16, msz);
	}
	const uint ncol = (uint)psz / 2, nent = (uint)msz / 2;
	if (set == 6 && msz == 800) // Daisenryaku unit cards are 20 x 20 tiles
		map_w = 20;
	bool banks = false;
	for (uint i = 0; i < nent; i++)
		if (rd_le16 (map + 2 * i) >> 12)
			banks = true;
	const uint bpp = hdr_bpp ? hdr_bpp : ncol <= 16 || banks ? 4 : 8, tb = bpp * 8;
	uint wt, ht;
	if (map_w || (nent >= 16 && nent <= 4096))
	{
		wt = map_w ? map_w : nent % 32 == 0 ? 32 : (nent % 16 == 0 ? 16 : 0);
		if (!wt)
			goto done;
		ht = nent / wt;
	}
	else
	{
		FREE (map);
		map = 0;
		const uint nt = (uint)(tsz / tb);
		wt = hdr_w ? hdr_w : 32;
		ht = (nt + wt - 1) / wt;
	}
	if (!ht || ht > 128)
		goto done;
	rgba = CALLOC (4, (size_t)wt * 8 * ht * 8);
	if (!rgba)
	{
		err = ERR_OUT_OF_MEMORY;
		goto done;
	}
	for (uint i = 0; i < wt * ht; i++)
	{
		const uint e = map ? rd_le16 (map + 2 * i) : i, t = map ? e & 0x3ff : i, hf = map ? e >> 10 & 1 : 0, vf = map ? e >> 11 & 1 : 0, bk = map ? e >> 12 : 0;
		for (uint y = 0; y < 8; y++)
			for (uint x = 0; x < 8; x++)
			{
				const uint sy = vf ? 7 - y : y, sx = hf ? 7 - x : x;
				const size_t o = (size_t)t * tb + (bpp == 4 ? sy * 4 + sx / 2 : sy * 8 + sx);
				if (o >= tsz)
					continue;
				uint v = tiles[o];
				if (bpp == 4)
					v = sx & 1 ? v >> 4 : v & 15;
				uint ci = v + (bpp == 4 ? bk * 16 : 0);
				if (ci >= ncol)
					ci = v;
				if (ci >= ncol)
					continue;
				const uint c = rd_le16 (pal + 2 * ci);
				u8 *q = rgba + 4 * ((size_t)((i / wt) * 8 + y) * wt * 8 + (i % wt) * 8 + x);
				q[0] = (c & 31) * 255 / 31;
				q[1] = (c >> 5 & 31) * 255 / 31;
				q[2] = (c >> 10 & 31) * 255 / 31;
				q[3] = 255;
			}
	}
	{
		const char *sl = strrchr (arg, '/');
		char name[PATH_MAX];
		snprintf (name, sizeof (name), "%s", sl ? sl + 1 : arg);
		char *e = strrchr (name, '.');
		if (e)
			*e = 0;
		err = kyl_write_rgba_png (arg, basedir, name, (uint)-1, wt * 8, ht * 8, rgba);
	}
done:
	FREE (rgba);
	FREE (map);
	FREE (pal);
	FREE (tiles);
	return err;
}
