// Last resort, tried only after every specific decoder has declined a file. Three structures that many DS games build their own containers from, each accepted only when it accounts for the file exactly; the parts go to "<name>.d/" and are decoded like any other member:
//  - a 4..20 byte private header followed by one Nintendo LZ10/LZ11 stream that ends at the end of the file
//  - an offset table: {u32 n, n x {u32 offset, u32 size}}, {u32 n, n x u32 offset} or {n x u32 offset} with the data starting right after it
//  - complete NITRO-System resources (header with byte order mark, size and block count) embedded anywhere inside the file, plain or as LZ10/LZ11 streams
static bool generic_lz_fits (const u8 *d, size_t sz)
{
	const u8 type = d[0];
	const u32 total = rd_le32 (d) >> 8;
	size_t i = 4, out = 0;
	while (out < total)
	{
		if (i >= sz)
			return false;
		const u8 flags = d[i++];
		for (uint b = 0; b < 8 && out < total; b++)
		{
			if (!(flags & 0x80 >> b))
			{
				if (i++ >= sz)
					return false;
				out++;
				continue;
			}
			if (i + 2 > sz)
				return false;
			uint len = (d[i] >> 4) + 3;
			if (type == 0x11)
			{
				const uint k = d[i] >> 4;
				if (k > 1)
					len = k + 1;
				else if (!k)
					len = ((d[i] & 15) << 4 | d[i + 1] >> 4) + 0x11, i++;
				else
				{
					if (i + 3 > sz)
						return false;
					len = ((d[i] & 15) << 12 | d[i + 1] << 4 | d[i + 2] >> 4) + 0x111, i += 2;
				}
				if (i + 2 > sz)
					return false;
			}
			const uint dist = ((d[i] & 15) << 8 | d[i + 1]) + 1;
			i += 2;
			if (dist > out)
				return false;
			out += len;
		}
	}
	return sz - i < 4;
}

static ccp generic_ext (const u8 *d, size_t len, char *buf)
{
	static const struct { char magic[5], ext[6]; } map[] = { { "RGCN", "ncgr" }, { "RLCN", "nclr" }, { "RCSN", "nscr" }, { "RECN", "ncer" }, { "RNAN", "nanr" },
		{ "RTFN", "nftr" }, { "BMD0", "nsbmd" }, { "BTX0", "nsbtx" }, { "BCA0", "nsbca" }, { "SDAT", "sdat" }, { "NARC", "narc" }, { "SWAV", "swav" }, { "STRM", "strm" } };
	for (uint i = 0; len >= 4 && i < sizeof (map) / sizeof (*map); i++)
		if (!memcmp (d, map[i].magic, 4))
			return map[i].ext;
	if (len < 4 || !isalnum (d[0]) || !isalnum (d[1]) || !isalnum (d[2]) || !isalnum (d[3]))
		return "bin";
	for (uint i = 0; i < 4; i++)
		buf[i] = tolower (d[i]);
	buf[4] = 0;
	return buf;
}

typedef struct
{
	u32 off, len;
} generic_part_t;

// returns the number of parts of an offset table, 0 if the file is none
static uint generic_table (const u8 *d, size_t sz, generic_part_t *part, uint max)
{
	if (sz < 32 || sz > 0x7fffffff)
		return 0;
	const u32 n = rd_le32 (d);
	// {n, n x {offset, size}}
	if (n >= 2 && n <= max && 4 + 8 * (u64)n < sz)
	{
		size_t end = 4 + 8 * (size_t)n;
		uint i = 0, used = 0;
		for (; i < n; i++)
		{
			const u32 o = rd_le32 (d + 4 + 8 * i), l = rd_le32 (d + 8 + 8 * i);
			if (o < end || o - end >= 512 || (u64)o + l > sz)
				break;
			end = (size_t)o + l;
			if (l)
				part[used++] = (generic_part_t){ o, l };
		}
		if (i == n && used >= 2 && sz - end < 512)
			return used;
	}
	// {n, n x offset} (optionally followed by the end offset) or {offset...}
	for (uint form = 0; form < 2; form++)
	{
		const u32 first = form ? n : n >= 2 && n <= max && 8 + 4 * (u64)n < sz ? rd_le32 (d + 4) : 0;
		const u32 count = form ? n / 4 : n, base = form ? 0 : 4;
		if (form ? first % 4 || count < 4 || count > max || first >= sz : first < 4 + 4 * n || first > 4 + 4 * (n + 1) + 32 || first >= sz)
			continue;
		uint i = 0, used = 0;
		u32 prev = first;
		for (; i < count; i++)
		{
			const u32 o = rd_le32 (d + base + 4 * i);
			const u32 next = i + 1 < count ? rd_le32 (d + base + 4 * (i + 1)) : (u32)sz;
			if (o < prev || o > sz || next < o || next > sz)
				break;
			prev = o;
			if (next > o)
				part[used++] = (generic_part_t){ o, next - o };
		}
		if (i == count && used >= 3 && used * 2 > count)
			return used;
	}
	return 0;
}

static uint generic_embedded (const u8 *d, size_t sz, generic_part_t *part, uint max)
{
	static const char magic[][5] = { "RGCN", "RLCN", "RCSN", "RECN", "RNAN", "RTFN", "BMD0", "BTX0", "BCA0", "SDAT", "NARC", "SWAV", "STRM" };
	uint used = 0;
	for (size_t o = 1; o + 16 <= sz && used < max; o++)
	{
		if (d[o] != 'R' && d[o] != 'B' && d[o] != 'S' && d[o] != 'N')
			continue;
		if (!((d[o + 4] == 0xff && d[o + 5] == 0xfe) || (d[o + 4] == 0xfe && d[o + 5] == 0xff)))
			continue;
		const u32 len = rd_le32 (d + o + 8);
		const uint hs = rd_le16 (d + o + 12), blocks = rd_le16 (d + o + 14);
		if (len <= 16 || len > sz - o || hs != 16 || !blocks || blocks > 16)
			continue;
		for (uint i = 0; i < sizeof (magic) / sizeof (*magic); i++)
			if (!memcmp (d + o, magic[i], 4))
			{
				part[used++] = (generic_part_t){ (u32)o, len };
				o += len - 1;
				break;
			}
	}
	return used;
}

// LZ10/LZ11 streams anywhere in the file that start with a NITRO resource header (a literal byte run: flag 0, then the magic and byte order mark) and
// unpack to exactly the size that header states. The unpacked resources are collected in 'e'.
static uint generic_packed (const u8 *d, size_t sz, nintendo_sarc_entry_t *e, uint max)
{
	static const char magic[][5] = { "RGCN", "RLCN", "RCSN", "RECN", "RNAN", "BMD0", "BTX0", "BCA0" };
	uint used = 0;
	for (size_t o = 0; o + 16 <= sz && used < max; o++)
	{
		if ((d[o] != 0x10 && d[o] != 0x11) || d[o + 4] || (d[o + 9] != 0xff && d[o + 9] != 0xfe))
			continue;
		const u32 total = rd_le32 (d + o) >> 8;
		if (total <= 16 || total > 0x400000)
			continue;
		uint i = 0;
		while (i < sizeof (magic) / sizeof (*magic) && memcmp (d + o + 5, magic[i], 4))
			i++;
		if (i == sizeof (magic) / sizeof (*magic))
			continue;
		u8 *dec = 0;
		uint ds = 0;
		const size_t avail = sz - o < (size_t)total * 2 + 64 ? sz - o : (size_t)total * 2 + 64;
		if (!DecodeLZ10LZ11 (&dec, &ds, d + o, avail) && dec && ds == total && rd_le32 (dec + 8) == total)
		{
			char name[32], ext[8];
			snprintf (name, sizeof (name), "%04u.%s", used, generic_ext (dec, ds, ext));
			if (OwnedEntryAdd (e, used, name, dec, ds))
				used++;
		}
		FREE (dec);
	}
	return used;
}

static enumError extract_generic_file (ccp arg, ccp basedir, uint depth)
{
	u8 *raw = 0, *dec = 0;
	size_t sz = 0;
	struct stat st;
	if (depth > 6 || stat (arg, &st) || st.st_size < 32 || st.st_size > 0x4000000 || LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enum { MAXPART = 4096 };
	generic_part_t *part = CALLOC (MAXPART, sizeof (*part));
	enumError err = ERR_NOTHING_TO_DO;
	ccp base = strrchr (arg, '/');
	base = base ? base + 1 : arg;

	for (uint k = 4; k <= 20 && k + 8 < sz; k += 4)
	{
		const u8 *s = raw + k;
		const u32 total = rd_le32 (s) >> 8;
		if ((*s != 0x10 && *s != 0x11) || total <= sz - k || total < 48 || total > 0x2000000 || !generic_lz_fits (s, sz - k))
			continue;
		uint ds = 0;
		if (!DecodeLZ10LZ11 (&dec, &ds, s, sz - k) && dec && ds == total)
		{
			nintendo_sarc_entry_t *e = CALLOC (1, sizeof (*e));
			if (OwnedEntryAdd (e, 0, base, dec, ds))
				err = write_owned_entries (arg, basedir, depth, "wrapped LZ", e, 1);
			else
				ResetOwnedEntries (e, 1);
		}
		goto done;
	}

	ccp tag = "offset table";
	uint n = generic_table (raw, sz, part, MAXPART);
	if (!n)
		n = generic_embedded (raw, sz, part, MAXPART), tag = "embedded NITRO";
	if (n)
	{
		nintendo_sarc_entry_t *e = CALLOC (n, sizeof (*e));
		uint used = 0;
		for (uint i = 0; i < n; i++)
		{
			char name[32], ext[8];
			snprintf (name, sizeof (name), "%04u.%s", i, generic_ext (raw + part[i].off, part[i].len, ext));
			if (!OwnedEntryAdd (e, used, name, raw + part[i].off, part[i].len))
				break;
			used++;
		}
		if (used == n)
			err = write_owned_entries (arg, basedir, depth, tag, e, used);
		else
			ResetOwnedEntries (e, n);
	}
	else
	{
		enum { MAXPACK = 512 };
		nintendo_sarc_entry_t *e = CALLOC (MAXPACK, sizeof (*e));
		const uint used = generic_packed (raw, sz, e, MAXPACK);
		if (used)
			err = write_owned_entries (arg, basedir, depth, "packed NITRO", e, used);
		else
			ResetOwnedEntries (e, MAXPACK);
	}
done:
	FREE (part);
	FREE (dec);
	FREE (raw);
	return err;
}
