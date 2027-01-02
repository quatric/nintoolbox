// Hannah Montana - Music Jam backgrounds: ".bgmap" {u16 0, u16 1, u32, u32, u16 width, u16 height (tiles), map}, ".bgtile" {u16 1, u16 1, u32, 8 bit tiles}, ".bgpal" {u16 BGR555[256]}. Map and tiles are Nintendo LZ or run length streams.
// The picture is written next to the ".bgmap".
static bool hmbg_sibling (ccp arg, ccp ext, u8 **data, size_t *sz)
{
	ccp dot = strrchr (arg, '.');
	char path[PATH_MAX];
	snprintf (path, sizeof (path), "%.*s%s", (int)(dot - arg), arg, ext);
	struct stat st;
	return !stat (path, &st) && st.st_size < 0x100000 && !LoadFileAlloc (path, 0, 0, data, sz, 0, 0, 0, false) && *data;
}

// Nintendo compression type 0x10 / 0x11 (LZ) or 0x30 (run length)
static bool hmbg_unpack (u8 **out, uint *len, const u8 *src, size_t sz)
{
	if (sz < 5 || src[0] != 0x30)
		return sz >= 5 && (src[0] == 0x10 || src[0] == 0x11) && !DecodeLZ10LZ11 (out, len, src, sz) && *out;
	const u32 total = rd_le32 (src) >> 8;
	if (!total || total > 0x100000)
		return false;
	u8 *d = MALLOC (total);
	size_t i = 4, o = 0;
	while (o < total && i < sz)
	{
		const u8 c = src[i++];
		const uint n = c & 0x80 ? (c & 0x7f) + 3 : (c & 0x7f) + 1;
		if (o + n > total || i + (c & 0x80 ? 1 : n) > sz)
			break;
		if (c & 0x80)
			memset (d + o, src[i++], n);
		else
			memcpy (d + o, src + i, n), i += n;
		o += n;
	}
	if (o != total)
	{
		FREE (d);
		return false;
	}
	*out = d;
	*len = total;
	return true;
}

static enumError extract_hmbg_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	if (!ext || strcasecmp (ext, ".bgmap"))
		return ERR_NOTHING_TO_DO;
	u8 *map = 0, *til = 0, *pal = 0, *dmap = 0, *dtil = 0;
	size_t msz = 0, tsz = 0, psz = 0;
	uint mlen = 0, tlen = 0;
	enumError err = ERR_NOTHING_TO_DO;
	if (hmbg_sibling (arg, ".bgmap", &map, &msz) && hmbg_sibling (arg, ".bgtile", &til, &tsz) && hmbg_sibling (arg, ".bgpal", &pal, &psz) && msz > 20 && tsz > 12
		&& psz >= 512 && (rd_le16 (map + 2) ? hmbg_unpack (&dmap, &mlen, map + 16, msz - 16) : (dmap = MEMDUP (map + 16, msz - 16), mlen = msz - 16, dmap != 0)) && hmbg_unpack (&dtil, &tlen, til + 8, tsz - 8))
	{
		const uint w = rd_le16 (map + 12), h = rd_le16 (map + 14);
		if (w && h && w <= 256 && h <= 256 && 2ull * w * h <= mlen)
		{
			u8 *rgba = CALLOC ((size_t)w * h * 64, 4);
			for (uint i = 0; i < w * h; i++)
			{
				const uint e = rd_le16 (dmap + 2 * i), t = e & 0x3ff;
				if (64ull * (t + 1) <= tlen)
					ntbgx_tile (rgba, 8 * w, 8 * (i % w), 8 * (i / w), dtil + 64 * t, 8, e >> 10 & 1, e >> 11 & 1, 0, pal, 256);
			}
			if (level5_png (arg, ".png", rgba, 8 * w, 8 * h))
				err = ERR_OK;
		}
	}
	FREE (map);
	FREE (til);
	FREE (pal);
	FREE (dmap);
	FREE (dtil);
	return err;
}
