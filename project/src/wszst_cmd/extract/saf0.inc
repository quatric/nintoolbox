// Office Create's "LZP2" stream (Cooking Mama and Gardening Mama series): {"LZP2", u8 flags, u8 n, u16 ?, u32 packed size, u32 size}, 16 bytes more when flags & 1 and 4 more when flags & 2, a table of n distances, then control words (u16, bits used from 0x8000 down; 0 = literal byte). A match starts with byte b: below 0x80 it is distance table[b & 31], length (b >> 5) + 2; below 0xF0 the distance is ((b & 15) << 8 | next) + 1, length ((b >> 4) & 7) + 3; else with the next byte c, distance table[c & 31], length (c >> 5 | (b & 15) << 3) + 10; FF FF ends the stream. Returns false on any inconsistency.
static bool lzp2_unpack (const u8 *s, size_t len, u8 *out, size_t size)
{
	if (len < 16 || memcmp (s, "LZP2", 4) || rd_le32 (s + 12) != size)
		return false;
	const uint n = s[5];
	size_t p = 16 + (s[4] & 1 ? 16 : 0) + (s[4] & 2 ? 4 : 0), o = 0;
	const u8 *tab = s + p;
	p += 2 * n;
	if (!n || p > len)
		return false; // a count of 0 selects a table built into the game: not seen
	uint mask = 0, ctl = 0;
	while (o < size)
	{
		if (!(mask >>= 1))
		{
			if (p + 2 > len)
				return false;
			ctl = rd_le16 (s + p);
			p += 2;
			mask = 0x8000;
		}
		if (p >= len)
			return false;
		const uint b = s[p++];
		if (!(ctl & mask))
		{
			out[o++] = b;
			continue;
		}
		uint dist, num;
		if (b < 0x80)
		{
			if ((b & 31) >= n)
				return false;
			dist = rd_le16 (tab + 2 * (b & 31));
			num = (b >> 5) + 2;
		}
		else
		{
			if (p >= len)
				return false;
			const uint c = s[p++];
			if (b < 0xf0)
			{
				dist = ((b & 15) << 8 | c) + 1;
				num = ((b >> 4) & 7) + 3;
			}
			else if ((b == 0xff && c == 0xff) || (c & 31) >= n)
				return false;
			else
			{
				dist = rd_le16 (tab + 2 * (c & 31));
				num = (c >> 5 | (b & 15) << 3) + 10;
			}
		}
		if (!dist || dist > o || num > size - o)
			return false;
		for (; num; num--, o++)
			out[o] = out[o - dist];
	}
	return true;
}

// "SAF0" archives (".saf", Cooking Mama and Gardening Mama series): {"SAF0", u32 version 4, u32 size, u32 files}, then 32 bytes per file {u32 name hash, u32 offset, u32 stored size, u32 size, u32 name offset, u32[3] junk}, the NUL terminated names and the data, each entry usually an "LZP2" stream.
static enumError extract_saf0_file (ccp arg, ccp basedir, uint depth)
{
	u8 head[16];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 16, f) == 16 && !memcmp (head, "SAF0", 4) && rd_le32 (head + 4) == 4;
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 n = rd_le32 (raw + 12);
	const u64 names = 16 + 32 * (u64)n;
	nintendo_sarc_entry_t *entries = 0;
	uint used = 0;
	if (!n || n > 0x4000 || names >= sz || !(entries = CALLOC (n, sizeof (*entries))))
		goto done;
	for (u32 i = 0; i < n; i++)
	{
		const u8 *e = raw + 16 + 32 * i;
		const u32 off = rd_le32 (e + 4), csize = rd_le32 (e + 8), size = rd_le32 (e + 12);
		const u64 no = names + rd_le32 (e + 16);
		if ((u64)off + csize > sz || size > 0x4000000 || no >= sz || !memchr (raw + no, 0, sz - no))
			break;
		ccp name = (ccp)raw + no;
		if (!*name || strchr (name, '/') || strchr (name, '\\') || !strcmp (name, "..") || !strcmp (name, "."))
			break;
		bool ok;
		if (csize >= 4 && !memcmp (raw + off, "LZP2", 4))
		{
			u8 *dec = MALLOC (size ? size : 1);
			ok = dec && lzp2_unpack (raw + off, csize, dec, size) && OwnedEntryAdd (entries, used, name, dec, size);
			FREE (dec);
		}
		else
			ok = OwnedEntryAdd (entries, used, name, raw + off, csize);
		if (!ok)
			break;
		used++;
	}
	if (used == n)
	{
		err = write_owned_entries (arg, basedir, depth, "SAF0", entries, used);
		entries = 0;
	}
done:
	if (entries)
		ResetOwnedEntries (entries, n);
	FREE (raw);
	return err;
}
