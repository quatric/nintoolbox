// Textures of Artificial Mind & Movement's DS engine (Surf's Up, BFF TV and about 60 others). "LXET": {"LXET", u32 size, texels, u8 format (DS TEXIMAGE format), u8 0[3], u16 width, u16 height} and, in the older games, {u32 length, palette path}. The later games keep the paths in a "TXET" file: {"TXET", u32 length, texel path, u32 length, palette path, u8 0, u8 0, u8 format, u8 flags (0x20: colour 0 transparent)}. Palettes are {"TTLP", u32 size, BGR555 colours}. Paths are relative to the game's data folder. Written as "<name>.png".

// The same engine's " PMB" bitmaps: {" PMB", u32 size, LZ10 stream of 256 x 192 bytes, u32 length, palette path}.

// "rel" (for example "3d/palette/x") next to the "…/3d/…" file "base"
static bool lxet_path (char *out, size_t outsz, ccp base, const u8 *rel, size_t len)
{
	const u8 *sl = memchr (rel, '/', len);
	if (!sl || len > 300 || rel[0] == '/' || memchr (rel, 0, len))
		return false;
	for (size_t i = 0; i + 1 < len; i++)
		if (rel[i] == '.' && rel[i + 1] == '.')
			return false;
	const size_t cl = sl - rel + 1; // first folder including its slash
	ccp hit = 0;
	for (ccp p = base; *p; p++)
		if ((p == base || p[-1] == '/') && !strncmp (p, (ccp)rel, cl))
			hit = p;
	if (!hit)
		return false;
	snprintf (out, outsz, "%.*s%.*s", (int)(hit - base), base, (int)len, (ccp)rel);
	return true;
}

static enumError lxet_write_png_to (ccp png, const u8 *texels, size_t texsz, uint fmt, uint w, uint h, bool col0, const u8 *pal, size_t palsz)
{
	static const u8 bpp[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
	if (fmt > 7 || !bpp[fmt] || !w || !h || w > 1024 || h > 1024 || (u64)w * h * bpp[fmt] / 8 != texsz)
		return ERR_NOTHING_TO_DO;
	u8 pal_rgba[256 * 4] = { 0 };
	uint nc = 0;
	if (fmt != 7)
	{
		if (!pal || palsz < 10 || memcmp (pal, "TTLP", 4))
			return ERR_NOTHING_TO_DO;
		size_t bytes = rd_le32 (pal + 4);
		if (bytes > palsz - 8)
			bytes = palsz - 8;
		nc = bytes / 2 > 256 ? 256 : (uint)(bytes / 2);
		for (uint i = 0; i < nc; i++)
		{
			const u16 c = rd_le16 (pal + 8 + 2 * i);
			for (uint k = 0; k < 3; k++)
				pal_rgba[4 * i + k] = ((c >> (5 * k)) & 31) * 255 / 31;
			pal_rgba[4 * i + 3] = 255;
		}
		if (!nc)
			return ERR_NOTHING_TO_DO;
	}
	if (!opt_overwrite && !access (png, F_OK))
		return ERR_OK;
	nitro_pltt_entry_t pe = { .n_colors = nc, .rgba = pal_rgba };
	nitro_tex_entry_t te = { .width = w, .height = h, .format = fmt, .col0_trans = col0, .texels = texels, .texels_size = (uint)texsz };
	nitro_tex0_t tex0 = { .textures = &te, .n_textures = 1, .palettes = &pe, .n_palettes = nc ? 1 : 0 };
	u8 *rgba = 0;
	uint rw = 0, rh = 0;
	const enumError err = DecodeNitroTexture_RGBA (&rgba, &rw, &rh, &tex0, 0, nc ? 0 : -1);
	if (err || !rgba)
		return err ? err : ERR_NOTHING_TO_DO;
	return SaveDecodedRGBAToPNG (rgba, rw, rh, &le_func, png, 0, opt_overwrite); // takes ownership of rgba
}

static enumError lxet_write_png (ccp arg, const u8 *texels, size_t texsz, uint fmt, uint w, uint h, bool col0, const u8 *pal, size_t palsz)
{
	char png[PATH_MAX];
	if (opt_dest)
		SubstDest (png, sizeof (png), arg, opt_dest, 0, ".png", false);
	else
		snprintf (png, sizeof (png), "%s.png", arg);
	if (verbose >= 0 || testmode)
		fprintf (stdlog, "%sEXTRACT LXET texture:%s -> %s\n", testmode ? "WOULD " : "", arg, png);
	return testmode ? ERR_OK : lxet_write_png_to (png, texels, texsz, fmt, w, h, col0, pal, palsz);
}

// {"TXET", u32 n, texel path, u32 m, palette path, [u32 k, second palette path,] u8[2], u8 format, u8 flags}
static bool lxet_txet_size (size_t sz, const u8 *raw, u32 n, u32 m)
{
	const u64 base = (u64)n + m + 16;
	return base == sz || (base + 4 <= sz && base + 4 + rd_le32 (raw + 12 + n + m) == sz);
}

static enumError extract_lxet_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && (!memcmp (head, "LXET", 4) || !memcmp (head, "TXET", 4) || !memcmp (head, " PMB", 4));
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *tex = 0, *pal = 0;
	size_t sz = 0, tsz = 0, psz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	char tp[PATH_MAX], pp[PATH_MAX];
	if (!memcmp (raw, " PMB", 4))
	{
		const u32 n = sz >= 16 ? rd_le32 (raw + 4) : 0;
		if (n < 8 || (u64)n + 12 > sz || raw[8] != 0x10 || (rd_le32 (raw + 8) >> 8) != 256 * 192)
			goto done;
		const u32 m = rd_le32 (raw + 8 + n);
		uint ds = 0;
		if ((u64)n + 12 + m != sz || !lxet_path (pp, sizeof (pp), arg, raw + 12 + n, m) || DecodeLZ10LZ11 (&tex, &ds, raw + 8, n))
			goto done;
		LoadFileAlloc (pp, 0, 0, &pal, &psz, 0, 0, 0, false);
		err = lxet_write_png (arg, tex, ds, 4, 256, 192, false, pal, psz);
	}
	else if (!memcmp (raw, "TXET", 4))
	{
		const u32 n = sz >= 12 ? rd_le32 (raw + 4) : 0;
		if (!n || (u64)n + 12 > sz)
			goto done;
		const u32 m = rd_le32 (raw + 8 + n);
		if (!lxet_txet_size (sz, raw, n, m) || !lxet_path (tp, sizeof (tp), arg, raw + 8, n))
			goto done;
		const u8 *tail = raw + sz - 4;
		if (LoadFileAlloc (tp, 0, 0, &tex, &tsz, 0, 0, 0, false) || !tex || tsz < 16 || memcmp (tex, "LXET", 4))
			goto done;
		const u32 ts = rd_le32 (tex + 4);
		if ((u64)ts + 16 != tsz)
			goto done;
		if (m && lxet_path (pp, sizeof (pp), arg, raw + 12 + n, m))
			LoadFileAlloc (pp, 0, 0, &pal, &psz, 0, 0, 0, false);
		const u8 *t = tex + 8 + ts;
		err = lxet_write_png (arg, tex + 8, ts, t[0], rd_le16 (t + 4), rd_le16 (t + 6), tail[3] & 0x20, pal, psz);
	}
	else
	{
		const u32 ts = sz >= 16 ? rd_le32 (raw + 4) : 0;
		if (!ts || (u64)ts + 16 > sz)
			goto done;
		const u8 *t = raw + 8 + ts;
		const size_t rest = sz - 8 - ts;
		u32 m = 0;
		if (rest > 8)
		{
			if (rest < 12 || (m = rd_le32 (t + 8)) != rest - 12)
				goto done;
			if (m && lxet_path (pp, sizeof (pp), arg, t + 12, m))
				LoadFileAlloc (pp, 0, 0, &pal, &psz, 0, 0, 0, false);
		}
		err = lxet_write_png (arg, raw + 8, ts, t[0], rd_le16 (t + 4), rd_le16 (t + 6), false, pal, psz);
	}
done:
	FREE (pal);
	FREE (tex);
	FREE (raw);
	return err;
}
