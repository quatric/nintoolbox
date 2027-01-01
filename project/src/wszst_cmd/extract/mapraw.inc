// Headerless text background screens (".nbfs", ".map", ".scr") beside their same named tiles (".nbfc", ".chr", ".til", ".char") and palette (".nbfp", ".pal", ".col", ".nclr"): the usual output of grit style converters. A screen is 16 bit entries (tile:10, hflip, vflip, palette:4) in 32 x 32 blocks; files may be LZ10/LZ11 compressed. Written as "<name>.png".
static u8 *mapraw_load (ccp path, size_t *size)
{
	u8 *raw = 0;
	size_t sz = 0;
	if (access (path, F_OK) || LoadFileAlloc (path, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw || sz < 2)
	{
		FREE (raw);
		return 0;
	}
	if ((raw[0] == 0x10 || raw[0] == 0x11) && sz >= 8)
	{
		u8 *dec = 0;
		uint dsz = 0;
		const u32 want = rd_le32 (raw) >> 8;
		if (want && want <= 0x100000 && DecodeLZ10LZ11 (&dec, &dsz, raw, sz) == ERR_OK && dec && dsz == want)
		{
			FREE (raw);
			*size = dsz;
			return dec;
		}
		FREE (dec);
	}
	*size = sz;
	return raw;
}

static u8 *mapraw_sibling (ccp arg, ccp const *exts, size_t *size)
{
	ccp dot = strrchr (arg, '.');
	for (; *exts; exts++)
	{
		for (int upper = 0; upper < 2; upper++)
		{
			char ext[8], path[PATH_MAX];
			uint i = 0;
			for (; (*exts)[i] && i < sizeof (ext) - 1; i++)
				ext[i] = upper ? toupper ((u8)(*exts)[i]) : (*exts)[i];
			ext[i] = 0;
			snprintf (path, sizeof (path), "%.*s.%s", (int)(dot - arg), arg, ext);
			u8 *d = mapraw_load (path, size);
			if (d)
				return d;
		}
	}
	return 0;
}

static enumError extract_mapraw_file (ccp arg)
{
	static ccp const tile_ext[] = { "nbfc", "chr", "til", "char", 0 };
	static ccp const pal_ext[] = { "nbfp", "pal", "col", "nclr", 0 };
	ccp ext = strrchr (arg, '.');
	if (!ext || (strcasecmp (ext, ".nbfs") && strcasecmp (ext, ".map") && strcasecmp (ext, ".scr")))
		return ERR_NOTHING_TO_DO;
	size_t msz = 0, tsz = 0, psz = 0;
	u8 *map = mapraw_load (arg, &msz), *tiles = 0, *pal = 0;
	enumError err = ERR_NOTHING_TO_DO;
	if (!map || (msz != 1536 && msz != 2048 && msz != 4096 && msz != 8192) || !(tiles = mapraw_sibling (arg, tile_ext, &tsz)) || tsz < 32 || !(pal = mapraw_sibling (arg, pal_ext, &psz)))
		goto done;
	const u8 *colours = pal;
	if (psz >= 0x2a && !memcmp (pal, "RLCN", 4))
		colours += 0x28, psz -= 0x28;
	const uint nc = psz / 2;
	// "AGBC" tile files carry a 16 byte header; Nitro files are handled elsewhere
	const u8 *gfx = tiles;
	if (tsz > 16 && !memcmp (tiles, "AGBC", 4))
		gfx += 16, tsz -= 16;
	if (nc < 2 || nc > 4096 || psz & 1 || !memcmp (gfx, "RGCN", 4) || tsz % 32)
		goto done;

	const uint n = msz / 2;
	uint max_tile = 0;
	for (uint i = 0; i < n; i++)
		if ((rd_le16 (map + 2 * i) & 0x3ff) > max_tile)
			max_tile = rd_le16 (map + 2 * i) & 0x3ff;

	// the depth is stored nowhere: render every possible one and keep the smoothest picture
	const uint w = msz >= 4096 ? 64 : 32, h = n / w;
	u8 *rgba = 0;
	u64 best = ~(u64)0;
	for (uint bpp = 4; bpp <= 8; bpp += 4)
	{
		const uint tb = bpp * 8;
		if (max_tile >= tsz / tb || (bpp == 8 && (nc <= 16 || tsz % 64)))
			continue;
		u8 *img = CALLOC ((size_t)w * h * 64, 4);
		for (uint i = 0; i < w * h; i++)
		{
			const uint x = i % w, y = i / w;
			const uint j = w == 64 ? ((y / 32) * 2 + x / 32) * 1024 + y % 32 * 32 + x % 32 : i;
			const uint e = rd_le16 (map + 2 * j);
			ntbgx_tile (img, w * 8, x * 8, y * 8, gfx + (size_t)(e & 0x3ff) * tb, bpp, e >> 10 & 1, e >> 11 & 1, bpp == 4 ? e >> 12 : 0, colours, nc);
		}
		u64 rough = 0;
		for (uint y = 0; y < h * 8; y++)
			for (uint x = 1; x < w * 8; x++)
			{
				const u8 *q = img + 4 * ((size_t)y * w * 8 + x);
				for (uint c = 0; c < 4; c++)
					rough += abs (q[c] - q[(int)c - 4]);
			}
		if (rough < best)
		{
			FREE (rgba);
			rgba = img;
			best = rough;
		}
		else
			FREE (img);
	}
	if (!rgba)
		goto done;
	if (level5_png (arg, ".png", rgba, w * 8, h * 8))
		err = ERR_OK;
done:
	FREE (pal);
	FREE (tiles);
	FREE (map);
	return err;
}
