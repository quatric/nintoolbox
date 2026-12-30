// Wii "setting.txt" (exactly 256 bytes, the first line "AREA=" encrypted to BB A6 AC 92): every byte is XORed with the low byte of a key
// that starts at 0x73B5DBFA and is rotated left by 1 after each byte (the same operation encrypts and decrypts). Padding after the text is
// either encrypted NULs or plain NULs; the text is decrypted up to the last non-zero byte and written as "<file>.decrypted.txt".
static enumError extract_settingtxt_file (ccp arg, ccp basedir, uint depth)
{
	(void)depth;
	if (!is_ext (arg, ".txt"))
		return ERR_NOTHING_TO_DO;
	struct stat st;
	if (stat (arg, &st) || st.st_size != 256)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
	{
		FREE (raw);
		return ERR_NOTHING_TO_DO;
	}
	enumError err = ERR_NOTHING_TO_DO;
	if (sz == 256 && raw[0] == 0xbb && raw[1] == 0xa6 && raw[2] == 0xac && raw[3] == 0x92)
	{
		size_t n = 256;
		while (n && !raw[n - 1])
			n--;
		u32 key = 0x73b5dbfa;
		for (size_t i = 0; i < n; i++)
		{
			raw[i] ^= (u8)key;
			key = key << 1 | key >> 31;
		}
		while (n && !raw[n - 1])
			n--;
		char dest[PATH_MAX], name[PATH_MAX];
		beside_source_dir (dest, sizeof (dest), arg);
		snprintf (name, sizeof (name), "%s.decrypted.txt", FindFilename (arg, 0));
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%s%sDECRYPT SETTING.TXT:%s -> %s/%s\n", verbose > 0 ? "\n" : "", testmode ? "WOULD " : "", arg, dest, name);
		err = testmode ? ERR_OK : shade_write (arg, dest, basedir, name, raw, (uint)n);
	}
	FREE (raw);
	return err;
}
