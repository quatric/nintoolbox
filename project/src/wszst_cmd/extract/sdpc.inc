// "SDPC" and "zlib": u32 magic, u32le unpacked size, then one plain LZO1X or zlib stream. Found around NCGR, NCLR, NFTR, NMCR, NSBMD and game-private files of many DS titles.
// The unpacked file goes to "<name>.d/" together with the same-named tile, palette, cell and screen files, so that they still pair up.
static bool sdpc_unpack (ccp path, u8 **dec, uint *dsz)
{
	u8 *raw = 0;
	size_t sz = 0;
	struct stat st;
	*dec = 0;
	*dsz = 0;
	if (stat (path, &st) || st.st_size < 12 || st.st_size > 0x4000000 || LoadFileAlloc (path, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return false;
	bool ok = false;
	const bool is_zlib = !memcmp (raw, "zlib", 4) && raw[8] == 0x78;
	ccp ext = strrchr (path, '.');
	if (ext && !strcasecmp (ext, ".acgr") && sz > 16 && (raw[0] == 0x10 || !memcmp (raw, "RGCA", 4)))
	{
		// Happy Cooking: an NCGR whose magic says "RGCA", plain or LZ10 packed
		if (raw[0] == 'R')
			*dec = MEMDUP (raw, sz), *dsz = sz, ok = *dsz > 0x30;
		else
			ok = !DecodeLZ10LZ11 (dec, dsz, raw, sz) && *dec && *dsz > 0x30 && !memcmp (*dec, "RGCA", 4);
		if (ok)
			(*dec)[3] = 'N';
		else
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	else if (ext && !strcasecmp (ext, ".ntftp") && sz > 8 && raw[4] == 0x78)
	{
		// {u32 size, zlib stream}: a packed ".ntft"
		const u32 total = rd_le32 (raw);
		if (total && total <= 0x400000)
		{
			uLongf got = total;
			*dec = MALLOC (total);
			ok = uncompress (*dec, &got, raw + 4, sz - 4) == Z_OK && got == total;
			*dsz = got;
			if (!ok)
			{
				FREE (*dec);
				*dec = 0;
			}
		}
	}
	else if (!memcmp (raw, "ZL", 2) && sz > 12)
	{
		// Pop Town: {"ZL", u32 size, raw deflate stream}
		const u32 total = rd_le32 (raw + 2);
		z_stream zs;
		memset (&zs, 0, sizeof (zs));
		if (total && total <= 0x1000000 && inflateInit2 (&zs, -15) == Z_OK)
		{
			*dec = MALLOC (total);
			zs.next_in = raw + 6, zs.avail_in = sz - 6, zs.next_out = *dec, zs.avail_out = total;
			ok = inflate (&zs, Z_FINISH) == Z_STREAM_END && zs.total_out == total;
			*dsz = zs.total_out;
			inflateEnd (&zs);
			if (!ok)
			{
				FREE (*dec);
				*dec = 0;
			}
		}
	}
	else if (ext && !strcasecmp (ext, ".ncgr_") && raw[0] == 0x10 && sz > 16)
	{
		ok = !DecodeLZ10LZ11 (dec, dsz, raw, sz) && *dec && *dsz > 0x30 && !memcmp (*dec, "RGCN", 4);
		if (!ok)
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	else if (!memcmp (raw, ".POO", 4) && sz > 9)
	{
		// Moto Racer DS: {".POO", u32 size}; byte c < 0x80: c + 1 literals, else with the next byte d a copy of (d & 15) + 3 bytes from 2048 - ((c & 0x7f) << 4 | d >> 4) back
		const u32 total = rd_le32 (raw + 4);
		if (total && total <= 0x1000000)
		{
			*dec = MALLOC (total);
			size_t i = 8, o = 0;
			while (i < sz && o < total)
			{
				const uint c = raw[i++];
				if (c < 0x80)
				{
					if (i + c + 1 > sz || o + c + 1 > total)
						break;
					memcpy (*dec + o, raw + i, c + 1);
					i += c + 1, o += c + 1;
					continue;
				}
				if (i >= sz)
					break;
				const uint v = (c & 0x7f) << 8 | raw[i++];
				const uint n = (v & 15) + 3, dist = 2048 - (v >> 4);
				if (dist > o || o + n > total)
					break;
				for (uint k = 0; k < n; k++, o++)
					(*dec)[o] = (*dec)[o - dist];
			}
			ok = o == total;
			*dsz = o;
			if (!ok)
			{
				FREE (*dec);
				*dec = 0;
			}
		}
	}
	else if (ext && !strcasecmp (ext, ".blz") && (raw[0] == 0x10 || raw[0] == 0x11) && sz > 16)
	{
		// Bikkuriman: an ordinary LZ10 / LZ11 stream under this name
		ok = !DecodeLZ10LZ11 (dec, dsz, raw, sz) && *dec && *dsz == rd_le32 (raw) >> 8;
		if (!ok)
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	else if (!memcmp (raw, "PMOC", 4) && sz > 24)
	{
		// LEGO Battles: {"PMOC", u32 size, u32 chunks, u32 largest chunk, u32 packed size[chunks]}, then one LZ10 / LZ11 stream per chunk
		const u32 total = rd_le32 (raw + 4), n = rd_le32 (raw + 8);
		if (total && total <= 0x1000000 && n && n <= 0x4000 && 16 + 4ull * n <= sz)
		{
			*dec = MALLOC (total);
			size_t i = 16 + 4 * (size_t)n, o = 0;
			for (u32 c = 0; c < n; c++)
			{
				const u32 len = rd_le32 (raw + 16 + 4 * c);
				u8 *part = 0;
				uint plen = 0;
				const bool good = len >= 4 && len <= sz - i && !DecodeLZ10LZ11 (&part, &plen, raw + i, len) && part && plen <= total - o;
				if (good)
					memcpy (*dec + o, part, plen), o += plen, i += len;
				FREE (part);
				if (!good)
					break;
			}
			ok = o == total;
			*dsz = o;
			if (!ok)
			{
				FREE (*dec);
				*dec = 0;
			}
		}
	}
	else if (!memcmp (raw, "RNC", 3) && (raw[3] == 1 || raw[3] == 2) && sz > 20)
		ok = !DecodeRNC (dec, dsz, raw, sz) && *dec && *dsz;
	else if (ext && !strcasecmp (ext, ".lz") && sz > 8 && rd_le32 (raw) && rd_le32 (raw) <= 0x400000)
	{
		// Youda Legend: {u32 size, LZSS (4096 byte ring starting at 0xfee, flag bits LSB first, 1 = literal)}
		const u32 total = rd_le32 (raw);
		u8 ring[4096] = { 0 };
		uint r = 0xfee, flags = 0;
		size_t i = 4, o = 0;
		*dec = MALLOC (total);
		while (o < total && i < sz)
		{
			flags >>= 1;
			if (!(flags & 0x100))
			{
				flags = raw[i++] | 0xff00;
				if (i >= sz)
					break;
			}
			if (flags & 1)
			{
				ring[r] = (*dec)[o++] = raw[i++];
				r = (r + 1) & 4095;
			}
			else
			{
				if (i + 2 > sz)
					break;
				const uint from = raw[i] | (raw[i + 1] & 0xf0) << 4, n = (raw[i + 1] & 15) + 3;
				i += 2;
				for (uint k = 0; k < n && o < total; k++, o++)
				{
					ring[r] = (*dec)[o] = ring[(from + k) & 4095];
					r = (r + 1) & 4095;
				}
			}
		}
		// both ends have to come out exactly, so that other ".lz" kinds are left alone
		ok = o == total && i == sz;
		*dsz = o;
		if (!ok)
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	else if (ext && !strcasecmp (ext, ".lzma") && sz > 13 && raw[0] < 225 && !rd_le32 (raw + 9) && rd_le32 (raw + 5) && rd_le32 (raw + 5) <= 0x1000000)
	{
		// a plain LZMA stream: 5 property bytes, u64 size, data
		const u32 total = rd_le32 (raw + 5);
		ok = !DecodeLZMAprops (dec, total, raw, raw + 13, sz - 13) && *dec;
		*dsz = total;
		if (!ok)
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	else if (ext && !strcasecmp (ext, ".nlz") && sz > 12 && (raw[8] == 0x10 || raw[8] == 0x11) && rd_le32 (raw + 8) >> 8 == rd_le32 (raw))
	{
		// TOEIC DS: {u32 size, u32 0, LZ10 / LZ11 stream}
		ok = !DecodeLZ10LZ11 (dec, dsz, raw + 8, sz - 8) && *dec && *dsz == rd_le32 (raw);
		if (!ok)
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	else if (!memcmp (raw, "1OZL", 4) && sz > 13 && rd_le32 (raw + 8) == sz - 12)
	{
		// Ouendan 2: {"1OZL" ("LZO1" stored backwards), u32 size, u32 packed size, LZO1X stream}
		const u32 total = rd_le32 (raw + 4);
		ok = total && total <= 0x4000000 && !DecodeLZO1XGrow (dec, dsz, raw + 12, sz - 12) && *dec && *dsz == total;
		if (!ok)
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	else if (is_zlib || !memcmp (raw, "SDPC", 4))
	{
		const u32 total = rd_le32 (raw + 4);
		if (is_zlib && total && total <= 0x4000000)
		{
			uLongf got = total;
			*dec = MALLOC (total);
			ok = uncompress (*dec, &got, raw + 8, sz - 8) == Z_OK && got == total;
			*dsz = got;
		}
		else
			ok = total && total <= 0x4000000 && !DecodeLZO1XGrow (dec, dsz, raw + 8, sz - 8) && *dec && *dsz == total;
		if (!ok)
		{
			FREE (*dec);
			*dec = 0;
		}
	}
	FREE (raw);
	return ok;
}

// Palettes are often shared under another name: "<dir>/<stem>.<ext>" with the longest common name prefix (2 characters or more).
static bool sdpc_nearest (char *out, size_t osize, ccp arg, ccp ext)
{
	ccp base = strrchr (arg, '/');
	char dir[PATH_MAX];
	snprintf (dir, sizeof (dir), "%.*s", base ? (int)(base - arg) : 1, base ? arg : ".");
	base = base ? base + 1 : arg;
	DIR *d = opendir (dir);
	if (!d)
		return false;
	char best[NAME_MAX + 1] = "";
	uint best_len = 1;
	struct dirent *de;
	while ((de = readdir (d)))
	{
		ccp dot = strrchr (de->d_name, '.');
		if (!dot || strcasecmp (dot + 1, ext))
			continue;
		uint n = 0;
		while (base[n] && de->d_name + n < dot && tolower ((u8)base[n]) == tolower ((u8)de->d_name[n]))
			n++;
		if (n > best_len || (n == best_len && *best && strcmp (de->d_name, best) < 0))
		{
			best_len = n;
			snprintf (best, sizeof (best), "%s", de->d_name);
		}
	}
	closedir (d);
	if (!*best)
		return false;
	snprintf (out, osize, "%s/%s", dir, best);
	return true;
}

static enumError extract_sdpc_file (ccp arg, ccp basedir, uint depth)
{
	u8 *dec = 0;
	uint dsz = 0;
	if (depth > 6 || !sdpc_unpack (arg, &dec, &dsz))
		return ERR_NOTHING_TO_DO;
	ccp base = strrchr (arg, '/');
	base = base ? base + 1 : arg;

	enum { MAXPART = 5 };
	nintendo_sarc_entry_t *e = CALLOC (MAXPART, sizeof (*e));
	uint used = 0;
	enumError err = ERR_NOTHING_TO_DO;
	char inner[NAME_MAX + 1];
	snprintf (inner, sizeof (inner), "%s", base);
	char *idot = strrchr (inner, '.');
	if (idot && !strcasecmp (idot, ".acgr"))
		idot[1] = 'n';
	if (idot && !strcasecmp (idot, ".ntftp"))
		idot[5] = 0;
	if (idot && (!strcasecmp (idot, ".lz") || !strcasecmp (idot, ".lzma") || !strcasecmp (idot, ".nlz")))
		*idot = 0, idot = strrchr (inner, '.');
	// "name.ncgr_" is the packed form of "name.ncgr"
	const uint il = strlen (inner);
	if (il && inner[il - 1] == '_')
		inner[il - 1] = 0, idot = strrchr (inner, '.');
	// a packed archive must not keep a name that says "still compressed"
	if (idot && !strcasecmp (idot, ".blz"))
		snprintf (idot, sizeof (inner) - (idot - inner), "%s", dsz > 4 && !memcmp (dec, "NARC", 4) ? ".narc" : ".bin");
	if (OwnedEntryAdd (e, used, inner, dec, dsz))
		used++;

	ccp dot = strrchr (base, '.');
	static const char comp[][5] = { "ncgr", "nclr", "ncer", "nanr" };
	// companions of a "*_" file carry the underscore as well
	const bool under = *base && base[strlen (base) - 1] == '_';
	char plain_ext[16] = "";
	if (dot)
		snprintf (plain_ext, sizeof (plain_ext), "%.*s", (int)(strlen (dot) - under), dot);
	bool is_screen_set = dot && (!strcasecmp (plain_ext, ".nscr") || !strcasecmp (plain_ext, ".ncgr") || !strcasecmp (plain_ext, ".acgr") || !strcasecmp (plain_ext, ".ncer") || !strcasecmp (plain_ext, ".nanr"));
	for (uint i = 0; is_screen_set && used && used < MAXPART && i < sizeof (comp) / sizeof (*comp); i++)
	{
		if (!strcasecmp (plain_ext + 1, comp[i]))
			continue;
		for (uint up = 0; up < 3; up++)
		{
			char path[PATH_MAX], ext[5];
			snprintf (ext, sizeof (ext), "%s", comp[i]);
			for (char *p = ext; up == 1 && *p; p++)
				*p = toupper ((u8)*p);
			snprintf (path, sizeof (path), "%.*s.%s%s", (int)(strrchr (arg, '.') - arg), arg, ext, under ? "_" : "");
			char like[8];
			snprintf (like, sizeof (like), "%s%s", ext, under ? "_" : "");
			if (up == 2 && (i > 1 || !sdpc_nearest (path, sizeof (path), arg, like)))
				break;
			u8 *c = 0;
			uint csz = 0;
			size_t plain = 0;
			if (!sdpc_unpack (path, &c, &csz))
			{
				struct stat st;
				if (stat (path, &st) || st.st_size > 0x4000000 || LoadFileAlloc (path, 0, 0, &c, &plain, 0, 0, 0, false) || !c)
					continue;
				csz = plain;
			}
			// a borrowed companion takes the file's own name so that it pairs up
			char cname[NAME_MAX + 1];
			snprintf (cname, sizeof (cname), "%.*s.%s", (int)(dot - base), base, ext);
			if (OwnedEntryAdd (e, used, cname, c, csz))
				used++;
			FREE (c);
			break;
		}
	}
	if (used && dot && !strcasecmp (dot, ".ntftp"))
	{
		char path[PATH_MAX], cname[NAME_MAX + 1];
		snprintf (path, sizeof (path), "%.*s.ntfp", (int)(dot - arg), arg);
		snprintf (cname, sizeof (cname), "%.*s.ntfp", (int)(dot - base), base);
		u8 *c = 0;
		size_t csz = 0;
		struct stat st;
		if (!stat (path, &st) && st.st_size < 0x10000 && !LoadFileAlloc (path, 0, 0, &c, &csz, 0, 0, 0, false) && c && OwnedEntryAdd (e, used, cname, c, csz))
			used++;
		FREE (c);
	}
	FREE (dec);
	if (used)
		err = write_owned_entries (arg, basedir, depth, "SDPC", e, used);
	else
		ResetOwnedEntries (e, MAXPART);
	return err;
}
