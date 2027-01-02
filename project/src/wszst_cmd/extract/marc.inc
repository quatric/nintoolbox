// "MAR" archives (Bokura wa Kaseki Holder): {"MAR\0", u32 count, {u32 offset, u32 size}[count]}. An entry may be packed as "MCM":
// {"MCM\0", u32 size, u32 block size, u32 blocks, u32 methods, u32 offset[blocks + 1], blocks}. The non zero bytes of "methods", lowest
// first, name the stages to undo (1 = RLE, 2 = LZ, 3 = Huffman); every stage carries its usual Nintendo header.

static bool mcm_block (u8 **out, uint *out_size, const u8 *src, uint size, u32 methods)
{
	u8 *cur = MEMDUP (src, size);
	uint len = size;
	for (; methods; methods >>= 8)
	{
		u8 *next = 0;
		uint nlen = 0;
		enumError err = ERR_ERROR;
		if (len > 4 && (cur[0] & 0xf0) == 0x20)
			err = DecodeNintendoHuff (&next, &nlen, cur, len);
		else if (len > 4 && cur[0] == 0x30)
			err = DecodeNintendoRL (&next, &nlen, cur, len);
		else if (len > 4 && (cur[0] == 0x10 || cur[0] == 0x11))
			err = DecodeLZ10LZ11 (&next, &nlen, cur, len);
		FREE (cur);
		if (err || !next)
		{
			FREE (next);
			return false;
		}
		cur = next;
		len = nlen;
	}
	*out = cur;
	*out_size = len;
	return true;
}

static enumError extract_marc_file (ccp arg, ccp basedir, uint depth)
{
	struct stat st;
	if (stat (arg, &st) || st.st_size < 16 || st.st_size > 0x4000000)
		return ERR_NOTHING_TO_DO;
	u8 head[8] = { 0 };
	FILE *f = fopen (arg, "rb");
	if (!f)
		return ERR_NOTHING_TO_DO;
	const size_t got = fread (head, 1, sizeof (head), f);
	fclose (f);
	const u32 n = rd_le32 (head + 4);
	if (got != sizeof (head) || memcmp (head, "MAR\0", 4) || !n || n > 4096 || 8 + 8ull * n > (u64)st.st_size)
		return ERR_NOTHING_TO_DO;

	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;

	static const struct
	{
		char magic[5], ext[6];
	} map[] = { { "RGCN", "ncgr" }, { "RLCN", "nclr" }, { "RCSN", "nscr" }, { "RECN", "ncer" }, { "RNAN", "nanr" }, { "BMD0", "nsbmd" }, { "BTX0", "nsbtx" },
		{ "SDAT", "sdat" } };

	nintendo_sarc_entry_t *e = CALLOC (n, sizeof (*e));
	uint used = 0;
	for (u32 i = 0; i < n; i++)
	{
		const u32 off = rd_le32 (raw + 8 + 8 * i), usize = rd_le32 (raw + 12 + 8 * i);
		// an entry runs up to the next one
		const u32 end = i + 1 < n ? rd_le32 (raw + 16 + 8 * i) : sz;
		if (off < 8 + 8 * n || off >= end || end > sz)
			continue;
		const u8 *m = raw + off;
		const uint msize = end - off;
		u8 *data = 0;
		uint dsize = 0;
		if (msize > 24 && !memcmp (m, "MCM\0", 4))
		{
			const u32 total = rd_le32 (m + 4), block = rd_le32 (m + 8), blocks = rd_le32 (m + 12), methods = rd_le32 (m + 16);
			if (!total || total > 0x1000000 || !block || !blocks || blocks > 0x1000 || 20 + 4ull * (blocks + 1) > msize)
				continue;
			data = MALLOC (total);
			for (u32 b = 0; b < blocks && dsize < total; b++)
			{
				const u32 from = rd_le32 (m + 20 + 4 * b), to = rd_le32 (m + 24 + 4 * b);
				u8 *part = 0;
				uint plen = 0;
				if (from >= to || to > msize || !mcm_block (&part, &plen, m + from, to - from, methods))
					break;
				if (plen > total - dsize)
					plen = total - dsize;
				memcpy (data + dsize, part, plen);
				dsize += plen;
				FREE (part);
			}
			if (dsize != total)
			{
				FREE (data);
				continue;
			}
		}
		else
		{
			dsize = usize && usize <= msize ? usize : msize;
			data = MEMDUP (m, dsize);
		}
		ccp ext = "bin";
		for (uint k = 0; dsize > 4 && k < sizeof (map) / sizeof (*map); k++)
			if (!memcmp (data, map[k].magic, 4))
				ext = map[k].ext;
		char name[32];
		snprintf (name, sizeof (name), "%04u.%s", i, ext);
		if (OwnedEntryAdd (e, used, name, data, dsize))
			used++;
		FREE (data);
	}
	FREE (raw);
	if (used)
		return write_owned_entries (arg, basedir, depth, "MAR", e, used);
	ResetOwnedEntries (e, n);
	return ERR_NOTHING_TO_DO;
}

// "PSRT" / "POBJ" sets (Cooking Mama World, Craft Mama): {magic, u32 count, {u24 packed size, u8 kind}[count], chunks}; every chunk is a
// Nintendo RLE (0x30) stream. Written out as "<index>_<kind>.<ext>".
static enumError extract_psrt_file (ccp arg, ccp basedir, uint depth)
{
	ccp ext = strrchr (arg, '.');
	struct stat st;
	if (!ext || (strcasecmp (ext, ".psrt") && strcasecmp (ext, ".pobj")) || stat (arg, &st) || st.st_size < 16 || st.st_size > 0x1000000)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	const u32 n = rd_le32 (raw + 4);
	if ((memcmp (raw, "PSRT", 4) && memcmp (raw, "POBJ", 4)) || !n || n > 64 || 8 + 4ull * n > sz)
	{
		FREE (raw);
		return ERR_NOTHING_TO_DO;
	}
	nintendo_sarc_entry_t *e = CALLOC (n, sizeof (*e));
	uint used = 0;
	size_t off = 8 + 4 * (size_t)n;
	for (u32 i = 0; i < n; i++)
	{
		const u32 desc = rd_le32 (raw + 8 + 4 * i), len = desc & 0xffffff;
		if (len < 5 || len > sz - off)
			break;
		u8 *dec = 0;
		uint dsz = 0;
		if (raw[off] == 0x30 && !DecodeNintendoRL (&dec, &dsz, raw + off, len) && dec && dsz > 4)
		{
			ccp type = !memcmp (dec, "RGCN", 4) ? "ncgr" : !memcmp (dec, "RLCN", 4) ? "nclr" : !memcmp (dec, "RECN", 4) ? "ncer"
				: !memcmp (dec, "RNAN", 4)                                       ? "nanr"
				: !memcmp (dec, "RCSN", 4)                                       ? "nscr"
																				 : "bin";
			// the first of each type takes the set's name, so that cells, tiles and palette pair up
			ccp slash = strrchr (arg, '/');
			ccp base = slash ? slash + 1 : arg;
			uint seen = 0;
			const uint tl = strlen (type);
			for (uint k = 0; k < used; k++)
			{
				const size_t l = strlen (e[k].name);
				if (l > tl && !strcmp (e[k].name + l - tl, type))
					seen++;
			}
			char name[NAME_MAX + 1];
			if (seen)
				snprintf (name, sizeof (name), "%.*s_%u.%s", (int)(ext - base), base, seen, type);
			else
				snprintf (name, sizeof (name), "%.*s.%s", (int)(ext - base), base, type);
			if (OwnedEntryAdd (e, used, name, dec, dsz))
				used++;
		}
		FREE (dec);
		off += len;
	}
	FREE (raw);
	if (used)
		return write_owned_entries (arg, basedir, depth, "PSRT", e, used);
	ResetOwnedEntries (e, n);
	return ERR_NOTHING_TO_DO;
}

// "XapA" (Mario & Sonic at the Olympic Games): {"XapA", u16 count, u16, u32, u32, {char tag[4], u32 packed, u32 size, u32 offset}[count]}.
// A member is {u32 packed, LZ10 stream without its header}, or the plain bytes when both sizes agree. Members often hold another "XapA".
static enumError extract_xap_file (ccp arg, ccp basedir, uint depth);

// flag bits are read LSB first, 1 = copy {u8 low, u8 length << 4 | high}: distance = high:low, length + 2, or next byte + 18 if zero
static uint xap_unpack (u8 *dest, uint size, const u8 *src, uint len)
{
	uint i = 0, o = 0;
	while (o < size && i < len)
	{
		const uint flags = src[i++];
		for (uint bit = 0; bit < 8 && o < size && i < len; bit++)
		{
			if (!(flags >> bit & 1))
			{
				dest[o++] = src[i++];
				continue;
			}
			if (i + 2 > len)
				return o;
			const uint dist = src[i] | (src[i + 1] & 15) << 8;
			uint n = src[i + 1] >> 4;
			i += 2;
			if (n)
				n += 2;
			else if (i < len)
				n = src[i++] + 18;
			if (!dist || dist > o)
				return o;
			for (; n && o < size; n--, o++)
				dest[o] = dest[o - dist];
		}
	}
	return o;
}

static enumError extract_xap_file (ccp arg, ccp basedir, uint depth)
{
	struct stat st;
	u8 head[8] = { 0 };
	FILE *f;
	if (stat (arg, &st) || st.st_size < 36 || st.st_size > 0x4000000 || !(f = fopen (arg, "rb")))
		return ERR_NOTHING_TO_DO;
	const size_t got = fread (head, 1, sizeof (head), f);
	fclose (f);
	const uint n = rd_le16 (head + 4);
	if (got != sizeof (head) || memcmp (head, "XapA", 4) || !n || n > 512 || 16 + 16ull * n > (u64)st.st_size)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;

	static const struct
	{
		char magic[5], ext[6];
	} map[] = { { "RGCN", "ncgr" }, { "RLCN", "nclr" }, { "RCSN", "nscr" }, { "RECN", "ncer" }, { "RNAN", "nanr" }, { "BMD0", "nsbmd" }, { "BTX0", "nsbtx" },
		{ "BCA0", "nsbca" }, { "SDAT", "sdat" }, { "XapA", "xap" } };

	nintendo_sarc_entry_t *e = CALLOC (n, sizeof (*e));
	uint used = 0;
	for (uint i = 0; i < n; i++)
	{
		const u8 *r = raw + 16 + 16 * i;
		const u32 csize = rd_le32 (r + 4), usize = rd_le32 (r + 8), off = rd_le32 (r + 12);
		if (!usize || usize > 0x1000000 || off > sz || !csize || csize > sz - off)
			continue;
		u8 *data = 0;
		uint dsize = 0;
		if (csize > 4 && rd_le32 (raw + off) == csize)
		{
			data = MALLOC (usize);
			dsize = xap_unpack (data, usize, raw + off + 4, csize - 4);
			if (dsize != usize)
				FREE (data), data = 0;
		}
		else if (csize == usize)
			data = MEMDUP (raw + off, usize), dsize = usize;
		if (!data)
			continue;
		ccp type = "bin";
		for (uint k = 0; dsize > 4 && k < sizeof (map) / sizeof (*map); k++)
			if (!memcmp (data, map[k].magic, 4))
				type = map[k].ext;
		ccp slash = strrchr (arg, '/');
		ccp base = slash ? slash + 1 : arg;
		ccp dot = strrchr (base, '.');
		const int bl = dot ? (int)(dot - base) : (int)strlen (base);
		uint seen = 0;
		const uint tl = strlen (type);
		for (uint k = 0; k < used; k++)
		{
			const size_t l = strlen (e[k].name);
			if (l > tl && !strcmp (e[k].name + l - tl, type))
				seen++;
		}
		char name[NAME_MAX + 1];
		if (seen)
			snprintf (name, sizeof (name), "%.*s_%u.%s", bl, base, seen, type);
		else
			snprintf (name, sizeof (name), "%.*s.%s", bl, base, type);
		if (OwnedEntryAdd (e, used, name, data, dsize))
			used++;
		FREE (data);
	}
	FREE (raw);
	if (used)
		return write_owned_entries (arg, basedir, depth, "XAP", e, used);
	ResetOwnedEntries (e, n);
	return ERR_NOTHING_TO_DO;
}
