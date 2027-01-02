// "ARCH" (Time Hollow ".arc"): {"ARCH", u32 files, u32 name block, u32 entry table, u32, u32 data, u32, u32}, entries {u32 stored size, u32 size, u32 offset from data, u16 name offset from the name block, u16 packed}.
// Packed members use Philip Gage's byte pair encoding: blocks of {pair table, u16 big endian byte count, bytes}.
static bool arch_bpe (const u8 *s, size_t sz, u8 *out, size_t outsz)
{
	size_t i = 0, o = 0;
	while (i < sz && o < outsz)
	{
		u8 left[256], right[256];
		for (uint c = 0; c < 256; c++)
			left[c] = c, right[c] = 0;
		uint c = 0, count = s[i++];
		for (;;)
		{
			if (count > 127)
				c += count - 127, count = 0;
			if (c >= 256)
				break;
			for (uint j = 0; j <= count && c < 256; j++, c++)
			{
				if (i >= sz)
					return false;
				left[c] = s[i++];
				if (left[c] != c)
				{
					if (i >= sz)
						return false;
					right[c] = s[i++];
				}
			}
			if (c >= 256)
				break;
			if (i >= sz)
				return false;
			count = s[i++];
		}
		if (i + 2 > sz)
			return false;
		uint n = s[i] << 8 | s[i + 1];
		i += 2;
		if (n > sz - i)
			return false;
		while (n--)
		{
			u8 stack[512];
			uint sp = 0, steps = 0;
			stack[sp++] = s[i++];
			while (sp)
			{
				const u8 x = stack[--sp];
				if (left[x] == x)
				{
					if (o >= outsz)
						return false;
					out[o++] = x;
					continue;
				}
				if (sp + 2 > sizeof (stack) || ++steps > 0x10000)
					return false;
				stack[sp++] = right[x];
				stack[sp++] = left[x];
			}
		}
	}
	return o == outsz;
}

static enumError extract_arch_file (ccp arg, ccp basedir, uint depth)
{
	u8 *raw = 0;
	size_t sz = 0;
	struct stat st;
	if (depth > 6 || stat (arg, &st) || st.st_size < 48 || st.st_size > 0x2000000 || LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 n = rd_le32 (raw + 4), names = rd_le32 (raw + 8), tab = rd_le32 (raw + 12), data = rd_le32 (raw + 20);
	if (!memcmp (raw, "ARCH", 4) && n && n <= 4096 && names < sz && (u64)tab + 16ull * n <= sz && data < sz)
	{
		nintendo_sarc_entry_t *e = CALLOC (n, sizeof (*e));
		uint used = 0;
		for (uint i = 0; i < n; i++)
		{
			const u8 *t = raw + tab + 16 * i;
			const u32 csize = rd_le32 (t), usize = rd_le32 (t + 4), off = rd_le32 (t + 8), no = rd_le16 (t + 12), packed = rd_le16 (t + 14);
			if (!usize || usize > 0x1000000 || (u64)data + off + csize > sz || (u64)names + no >= sz || !memchr (raw + names + no, 0, sz - names - no))
				break;
			u8 *out = MALLOC (usize);
			const u8 *src = raw + data + off;
			const bool ok = packed ? arch_bpe (src, csize, out, usize) : csize == usize && memcpy (out, src, usize);
			if (ok && OwnedEntryAdd (e, used, (ccp)raw + names + no, out, usize))
				used++;
			FREE (out);
			if (!ok)
				break;
		}
		if (used == n)
			err = write_owned_entries (arg, basedir, depth, "ARCH", e, used);
		else
			ResetOwnedEntries (e, n);
	}
	FREE (raw);
	return err;
}
