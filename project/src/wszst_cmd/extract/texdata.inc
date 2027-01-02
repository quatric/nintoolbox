// Dragon Quest VI ".pack": {"TextureData" padded to 16, u32 n, u32 width, u32 height, u32, n x {u32 offset, u32 size}}, the offsets counting from the end of that table. Members are "TextureObject" textures.
static enumError extract_texdata_file (ccp arg, ccp basedir, uint depth)
{
	u8 *raw = 0;
	size_t sz = 0;
	struct stat st;
	ccp ext = strrchr (arg, '.');
	if (depth > 6 || !ext || strcasecmp (ext, ".pack") || stat (arg, &st) || st.st_size < 48 || st.st_size > 0x1000000 || LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 n = rd_le32 (raw + 16);
	if (!memcmp (raw, "TextureData", 12) && n && n <= 1024 && 32 + 8ull * n <= sz)
	{
		const size_t base = 32 + 8 * (size_t)n;
		nintendo_sarc_entry_t *e = CALLOC (n, sizeof (*e));
		uint used = 0;
		for (uint i = 0; i < n; i++)
		{
			const u32 off = rd_le32 (raw + 32 + 8 * i), len = rd_le32 (raw + 36 + 8 * i);
			char name[16];
			snprintf (name, sizeof (name), "%04u.tex", i);
			if (!len || (u64)base + off + len > sz || !OwnedEntryAdd (e, used, name, raw + base + off, len))
				break;
			used++;
		}
		if (used == n)
			err = write_owned_entries (arg, basedir, depth, "TextureData", e, used);
		else
			ResetOwnedEntries (e, n);
	}
	FREE (raw);
	return err;
}
