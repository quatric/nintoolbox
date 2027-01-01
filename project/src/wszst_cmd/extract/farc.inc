// DS "FARC" packs (".bin" of Motto! Shunkan Jump Kentei and others): {"FARC", u32 version 2, u16 1, u16 files, u32 unpacked size, u32 0x20, u32 data offset, u32 name table size}, then at 0x1c one {u32 offset, u32 size, u32 name offset} per file, the names just before the data offset and the data, LZ10/LZ11 compressed when it starts with that header. Offsets are relative to the unpacked data.
static enumError extract_farc_file (ccp arg, ccp basedir, uint depth)
{
	u8 head[32];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 32, f) == 32 && !memcmp (head, "FARC", 4) && rd_le32 (head + 4) == 2 && rd_le16 (head + 8) == 1;
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *dec = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 n = rd_le16 (raw + 10), total = rd_le32 (raw + 12), data = rd_le32 (raw + 20), names = rd_le32 (raw + 24);
	if (!n || data >= sz || names > data || 0x1c + (u64)n * 12 > data - names || total > 0x4000000)
		goto done;
	const u8 *body = raw + data;
	size_t body_sz = sz - data;
	if (body_sz > 4 && (body[0] == 0x10 || body[0] == 0x11) && (rd_le32 (body) >> 8) == total)
	{
		uint ds = 0;
		if (DecodeLZ10LZ11 (&dec, &ds, body, body_sz) || !dec)
			goto done;
		body = dec;
		body_sz = ds;
	}
	nintendo_sarc_entry_t *entries = CALLOC (n, sizeof (*entries));
	if (!entries)
	{
		err = ERR_OUT_OF_MEMORY;
		goto done;
	}
	uint used = 0;
	for (u32 i = 0; i < n; i++)
	{
		const u8 *e = raw + 0x1c + 12 * i;
		const u32 off = rd_le32 (e), len = rd_le32 (e + 4), no = rd_le32 (e + 8);
		if (no >= names || (u64)off + len > body_sz || !memchr (raw + data - names + no, 0, names - no))
			break;
		ccp name = (ccp)raw + data - names + no;
		if (!*name || strchr (name, '/') || strchr (name, '\\') || !strcmp (name, "..") || !strcmp (name, "."))
			break;
		if (!OwnedEntryAdd (entries, used, name, body + off, len))
			break;
		used++;
	}
	if (used == n)
		err = write_owned_entries (arg, basedir, depth, "FARC", entries, used);
	else
		ResetOwnedEntries (entries, n);
done:
	FREE (dec);
	FREE (raw);
	return err;
}
