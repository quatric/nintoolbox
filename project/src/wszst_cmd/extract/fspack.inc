// Nintendo DS "FileSystemPacked" archive (data/FileSystem.pak; American Girl - Julie Finds a Way). Layout and
// decoder are described in lib-fspack.h. Members are written as "<index>_<path hash>.bin": the hash is the
// CRC-32 of the lower-case path, so a name can be matched once the path list is known. Members whose banks do
// not decode cleanly are skipped and reported in the log.
static enumError extract_fspack_file (ccp arg, ccp basedir, uint depth)
{
	if (!is_ext (arg, ".pak"))
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
	{
		FREE (raw);
		return ERR_NOTHING_TO_DO;
	}
	if (!IsFsPack (raw, (uint)sz, (u64)sz))
	{
		FREE (raw);
		return ERR_NOTHING_TO_DO;
	}

	const uint count = rd_le32 (raw);
	nintendo_sarc_entry_t *entries = CALLOC (count, sizeof (*entries));
	bool good = entries != 0;
	uint n = 0;
	uint skipped = 0;
	for (uint i = 0; good && i < count; i++)
	{
		const u8 *rec = raw + 4 + 16 * (size_t)i;
		const u32 hash = rd_le32 (rec);
		const size_t off = rd_le32 (rec + 4);
		const uint size = rd_le32 (rec + 8);
		const uint nbanks = rd_le32 (rec + 12);

		u8 *buf = MALLOC (size + 1);
		if (!buf)
		{
			good = false;
			break;
		}
		bool ok = true;
		size_t pos = 0;
		size_t sstart = off + 4 * (size_t)nbanks;
		for (uint b = 0; ok && b < nbanks; b++)
		{
			const size_t end = rd_le32 (raw + off + 4 * (size_t)b);
			if (end < sstart + 8 || end > sz)
			{
				ok = false;
				break;
			}
			const u32 mode = rd_le32 (raw + sstart);
			const uint len = rd_le32 (raw + sstart + 4);
			const u8 *data = raw + sstart + 8;
			const size_t dlen = end - (sstart + 8);
			if (len > size - pos)
				ok = false;
			else if (mode == 0)
			{
				// stored banks are padded to 4 bytes
				if (dlen < len || dlen - len > 3)
					ok = false;
				else
					memcpy (buf + pos, data, len);
			}
			else if (mode == 1)
				ok = FsPackDecodeBank (data, (uint)dlen, buf + pos, len);
			else
				ok = false;
			if (ok)
				pos += len;
			sstart = end;
		}
		ok = ok && pos == size;

		if (ok)
		{
			char name[64];
			snprintf (name, sizeof (name), "%04u_%08x.bin", i, hash);
			good = OwnedEntryAdd (entries, n, name, buf, size);
			if (good)
				n++;
		}
		else
			skipped++;
		FREE (buf);
	}

	if (skipped && (verbose >= 0 || testmode))
		fprintf (stdlog, "FSPACK: %u of %u members did not decode, skipped\n", skipped, count);

	enumError err = ERR_NOTHING_TO_DO;
	if (good && n)
		err = write_owned_entries (arg, basedir, depth, "FSPACK", entries, n);
	else
	{
		if (entries)
			ResetOwnedEntries (entries, n);
		FREE (entries);
	}
	FREE (raw);
	return err;
}
