// "FUSE1.00" archives (".fib", LEGO DS games): {"FUSE1.00", u32 files, u32 0, u32 index offset, u32}, index of {u32 name hash, u32 offset, u32 size | flags}. Flag 0x40000000: at the offset {u32 stored size | flags, headerless RefPack stream}. Flag 0x80000000 (encrypted) is skipped. Names are only hashes, so entries are written as "<hash>.bin" ("<hash>.<magic>" for a plain 4 letter magic).
static bool fib_refpack (u8 *out, size_t outsz, const u8 *in, size_t insz)
{
	size_t i = 0, o = 0;
	while (i < insz && o < outsz)
	{
		const u8 c = in[i++];
		uint lit, len = 0, off = 0;
		if (c < 0x80)
		{
			if (i + 1 > insz)
				return false;
			lit = c & 3, len = (c >> 2 & 7) + 3, off = ((c & 0x60) << 3) + in[i] + 1;
			i++;
		}
		else if (c < 0xc0)
		{
			if (i + 2 > insz)
				return false;
			lit = in[i] >> 6, len = (c & 0x3f) + 4, off = ((in[i] & 0x3f) << 8) + in[i + 1] + 1;
			i += 2;
		}
		else if (c < 0xe0)
		{
			if (i + 3 > insz)
				return false;
			lit = c & 3, len = ((c & 0x0c) << 6) + in[i + 2] + 5, off = ((c & 0x10) << 12) + (in[i] << 8) + in[i + 1] + 1;
			i += 3;
		}
		else
			lit = c < 0xfc ? ((c & 0x1f) + 1) * 4 : c & 3;
		if (lit > insz - i || lit > outsz - o)
			return false;
		memcpy (out + o, in + i, lit);
		i += lit;
		o += lit;
		if (len)
		{
			if (off > o || len > outsz - o)
				return false;
			for (; len; len--, o++)
				out[o] = out[o - off];
		}
		if (c >= 0xfc)
			break;
	}
	return o == outsz;
}

static enumError extract_fib_file (ccp arg, ccp basedir, uint depth)
{
	u8 head[8];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 8, f) == 8 && !memcmp (head, "FUSE1.00", 8);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 n = sz >= 24 ? rd_le32 (raw + 8) : 0, io = sz >= 24 ? rd_le32 (raw + 16) : 0;
	if (!n || n > 0x40000 || io > sz || (u64)n * 12 > sz - io)
		goto done;
	nintendo_sarc_entry_t *entries = CALLOC (n, sizeof (*entries));
	uint used = 0, skipped = 0;
	for (u32 i = 0; i < n; i++)
	{
		const u8 *e = raw + io + 12 * (size_t)i;
		const u32 hash = rd_le32 (e), off = rd_le32 (e + 4), s = rd_le32 (e + 8), len = s & 0x0fffffff;
		if (!len)
			continue;
		u8 *dec = 0;
		const u8 *body = 0;
		if (s >> 28 == 0 && (u64)off + len <= sz)
			body = raw + off;
		else if (s >> 28 == 4 && (u64)off + 4 <= sz && len <= 0x2000000)
		{
			const u32 zs = rd_le32 (raw + off) & 0x0fffffff;
			if ((u64)off + 4 + zs <= sz && (dec = MALLOC (len)) && fib_refpack (dec, len, raw + off + 4, zs))
				body = dec;
		}
		char name[32], ext[5] = "bin";
		if (body && len >= 4 && isalnum (body[0]) && isalnum (body[1]) && isalnum (body[2]) && isalnum (body[3]))
			for (uint k = 0; k < 4; k++)
				ext[k] = tolower (body[k]);
		snprintf (name, sizeof (name), "%08x.%s", hash, ext);
		if (body && OwnedEntryAdd (entries, used, name, body, len))
			used++;
		else
			skipped++;
		FREE (dec);
	}
	if (skipped && verbose >= 0)
		fprintf (stdlog, "FUSE: %u of %u entries skipped (encrypted or unknown compression):%s\n", skipped, n, arg);
	if (used)
		err = write_owned_entries (arg, basedir, depth, "FUSE", entries, used);
	else
		ResetOwnedEntries (entries, n);
done:
	FREE (raw);
	return err;
}
