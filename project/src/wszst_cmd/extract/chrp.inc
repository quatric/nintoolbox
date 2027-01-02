// Zorro - Quest for Justice: "RHCP" (.PCHR) {magic, u16 width, u16 height (tiles), u32 DS texture format (4: 256 colour tiles, 7: direct), u32, u32, u32 size, u32, data at 28}, with the palette in the ".PPAL"
// of the same folder ("LAPP", colours at 20); "RCSP" (.PSCR) {magic, u16 width, u16 height (pixels), 8 bytes, u32 size, u32, BGR555 pixels at 20}.
static enumError extract_chrp_file (ccp arg)
{
	u8 *raw = 0, *pal = 0;
	size_t sz = 0, psz = 0;
	struct stat st;
	if (stat (arg, &st) || st.st_size < 28 || st.st_size > 0x400000)
		return ERR_NOTHING_TO_DO;
	ccp ext = strrchr (arg, '.');
	if (!ext || (strcasecmp (ext, ".pchr") && strcasecmp (ext, ".pscr")) || LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	if (!memcmp (raw, "RCSP", 4))
	{
		const uint w = rd_le16 (raw + 4), h = rd_le16 (raw + 6);
		if (w && h && w <= 1024 && h <= 1024 && 20 + 2ull * w * h <= sz)
		{
			u8 *rgba = CALLOC ((size_t)w * h, 4);
			for (uint i = 0; i < w * h; i++)
				level5_colour (rgba + 4 * i, rd_le16 (raw + 20 + 2 * i), false);
			if (level5_png (arg, ".png", rgba, w, h))
				err = ERR_OK;
		}
	}
	else if (!memcmp (raw, "RHCP", 4))
	{
		const uint w = rd_le16 (raw + 4), h = rd_le16 (raw + 6), fmt = rd_le32 (raw + 8);
		if (w && h && w <= 64 && h <= 64 && (fmt == 4 || fmt == 7) && 28 + 64ull * w * h * (fmt == 7 ? 2 : 1) <= sz)
		{
			char dir[PATH_MAX], path[PATH_MAX] = "";
			ccp slash = strrchr (arg, '/');
			snprintf (dir, sizeof (dir), "%.*s", slash ? (int)(slash - arg) : 1, slash ? arg : ".");
			DIR *d = fmt == 4 ? opendir (dir) : 0;
			struct dirent *de;
			while (d && (de = readdir (d)))
			{
				ccp dot = strrchr (de->d_name, '.');
				if (dot && !strcasecmp (dot, ".ppal") && (!*path || strcmp (de->d_name, strrchr (path, '/') + 1) < 0))
					snprintf (path, sizeof (path), "%s/%s", dir, de->d_name);
			}
			if (d)
				closedir (d);
			const bool have = *path && !LoadFileAlloc (path, 0, 0, &pal, &psz, 0, 0, 0, false) && pal && psz >= 532 && !memcmp (pal, "LAPP", 4);
			u8 *rgba = CALLOC ((size_t)w * h * 64, 4);
			for (uint t = 0; t < w * h; t++)
				for (uint i = 0; i < 64; i++)
				{
					u8 *q = rgba + 4 * (((size_t)(t / w) * 8 + i / 8) * w * 8 + (t % w) * 8 + i % 8);
					if (fmt == 7)
						level5_colour (q, rd_le16 (raw + 28 + 2 * (64 * t + i)), false);
					else
					{
						const u8 v = raw[28 + 64 * t + i];
						// without a palette the indices are shown as greys
						level5_colour (q, have ? rd_le16 (pal + 20 + 2 * v) : (v >> 3) * 0x421, false);
					}
				}
			if (level5_png (arg, ".png", rgba, 8 * w, 8 * h))
				err = ERR_OK;
		}
	}
	FREE (raw);
	FREE (pal);
	return err;
}
