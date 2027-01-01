// Level-5 DS wrapper (".arc" and others of the Professor Layton games): {u32 method 1..4 (RLE, LZ10, Huffman 4, Huffman 8), Nintendo compressed stream}. The two graphics layouts inside are written as PNG, anything else as "<name>.bin":
//  background: {u32 colors, u16 palette[], u32 tiles, tiles[64 bytes], u16 w, u16 h (tiles), u16 map[w*h]}
//  animation : {u16 images, u16 depth (3: 4 bit, 4: 8 bit), images x {u16 w, u16 h, u16 parts, u16 0, parts x {u16 x, u16 y, u16 log w, u16 log h (8 << n), pixels}}, u32 colors, u16 palette[]}
static void level5_colour (u8 *rgba, u16 c, bool clear)
{
	for (uint k = 0; k < 3; k++)
		rgba[k] = ((c >> (5 * k)) & 31) * 255 / 31;
	rgba[3] = clear ? 0 : 255;
}

static bool level5_png (ccp arg, ccp suffix, u8 *rgba, uint w, uint h)
{
	char png[PATH_MAX];
	if (opt_dest)
		SubstDest (png, sizeof (png), arg, opt_dest, 0, suffix, false);
	else
		snprintf (png, sizeof (png), "%s%s", arg, suffix);
	if (verbose >= 0 || testmode)
		fprintf (stdlog, "%sEXTRACT LEVEL5 image:%s -> %s\n", testmode ? "WOULD " : "", arg, png);
	if (testmode)
	{
		FREE (rgba);
		return true;
	}
	return !SaveDecodedRGBAToPNG (rgba, w, h, &le_func, png, 0, opt_overwrite);
}

static bool level5_bg (ccp arg, const u8 *d, size_t sz)
{
	const u32 nc = sz >= 4 ? rd_le32 (d) : 0;
	if (!nc || nc > 256 || 8 + 2 * (size_t)nc > sz)
		return false;
	const u8 *pal = d + 4;
	size_t o = 4 + 2 * (size_t)nc;
	const u32 nt = rd_le32 (d + o);
	o += 4;
	if (!nt || nt > 4096 || o + 64 * (size_t)nt + 4 > sz)
		return false;
	const u8 *tiles = d + o;
	o += 64 * (size_t)nt;
	const uint tw = rd_le16 (d + o), th = rd_le16 (d + o + 2);
	o += 4;
	if (!tw || !th || tw > 128 || th > 128 || o + 2 * (size_t)tw * th != sz)
		return false;
	u8 *rgba = CALLOC (64 * (size_t)tw * th, 4);
	for (uint y = 0; y < th * 8; y++)
		for (uint x = 0; x < tw * 8; x++)
		{
			const u16 e = rd_le16 (d + o + 2 * (y / 8 * tw + x / 8));
			const uint tx = e & 0x400 ? 7 - x % 8 : x % 8, ty = e & 0x800 ? 7 - y % 8 : y % 8;
			const u8 c = (e & 0x3ff) < nt ? tiles[64 * (e & 0x3ff) + 8 * ty + tx] : 0;
			if (c < nc)
				level5_colour (rgba + 4 * (y * tw * 8 + x), rd_le16 (pal + 2 * c), false);
		}
	return level5_png (arg, ".png", rgba, tw * 8, th * 8);
}

static bool level5_ani (ccp arg, const u8 *d, size_t sz)
{
	if (sz < 8)
		return false;
	const uint ni = rd_le16 (d), depth = rd_le16 (d + 2);
	if (!ni || ni > 512 || (depth != 3 && depth != 4))
		return false;
	// first pass: validate and locate the palette
	size_t o = 4;
	for (uint i = 0; i < ni; i++)
	{
		if (o + 8 > sz)
			return false;
		const uint w = rd_le16 (d + o), h = rd_le16 (d + o + 2), np = rd_le16 (d + o + 4);
		if (w > 1024 || h > 1024 || np > 512)
			return false;
		o += 8;
		for (uint p = 0; p < np; p++)
		{
			if (o + 8 > sz || rd_le16 (d + o + 4) > 3 || rd_le16 (d + o + 6) > 3)
				return false;
			const size_t px = (size_t)(8u << rd_le16 (d + o + 4)) * (8u << rd_le16 (d + o + 6));
			o += 8 + (depth == 3 ? px / 2 : px);
		}
	}
	if (o + 4 > sz)
		return false;
	const u32 nc = rd_le32 (d + o);
	const u8 *pal = d + o + 4;
	if (!nc || nc > 256 || o + 4 + 2 * (size_t)nc > sz)
		return false;
	bool ok = false;
	o = 4;
	for (uint i = 0; i < ni; i++)
	{
		const uint w = rd_le16 (d + o), h = rd_le16 (d + o + 2), np = rd_le16 (d + o + 4);
		o += 8;
		u8 *rgba = w && h ? CALLOC ((size_t)w * h, 4) : 0;
		for (uint p = 0; p < np; p++)
		{
			const uint x0 = rd_le16 (d + o), y0 = rd_le16 (d + o + 2), pw = 8u << rd_le16 (d + o + 4), ph = 8u << rd_le16 (d + o + 6);
			o += 8;
			for (uint k = 0; k < pw * ph; k++)
			{
				const u8 c = depth == 3 ? d[o + k / 2] >> (4 * (k & 1)) & 15 : d[o + k];
				const uint x = x0 + k % pw, y = y0 + k / pw;
				if (rgba && c && c < nc && x < w && y < h)
					level5_colour (rgba + 4 * ((size_t)y * w + x), rd_le16 (pal + 2 * c), false);
			}
			o += depth == 3 ? pw * ph / 2 : pw * ph;
		}
		if (rgba)
		{
			char suffix[24];
			snprintf (suffix, sizeof (suffix), "_%u.png", i);
			ok |= level5_png (arg, suffix, rgba, w, h);
		}
	}
	return ok;
}

static enumError extract_level5_file (ccp arg)
{
	u8 head[8];
	FILE *f = fopen (arg, "rb");
	static const u8 want[5] = { 0, 0x30, 0x10, 0x24, 0x28 };
	const bool hit = f && fread (head, 1, 8, f) == 8 && head[0] >= 1 && head[0] <= 4 && !head[1] && !head[2] && !head[3] && head[4] == want[head[0]];
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *dec = 0;
	size_t sz = 0;
	uint ds = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u32 expect = rd_le32 (raw + 4) >> 8;
	const enumError de = raw[0] == 1 ? DecodeNintendoRL (&dec, &ds, raw + 4, sz - 4)
		: raw[0] == 2 ? DecodeLZ10LZ11 (&dec, &ds, raw + 4, sz - 4)
		: DecodeNintendoHuff (&dec, &ds, raw + 4, sz - 4);
	if (!de && dec && ds == expect && ds)
	{
		if (level5_bg (arg, dec, ds) || level5_ani (arg, dec, ds))
			err = ERR_OK;
		else
		{
			char path[PATH_MAX];
			if (opt_dest)
				SubstDest (path, sizeof (path), arg, opt_dest, 0, ".bin", false);
			else
				snprintf (path, sizeof (path), "%s.bin", arg);
			if (verbose >= 0 || testmode)
				fprintf (stdlog, "%sEXTRACT LEVEL5 data:%s -> %s\n", testmode ? "WOULD " : "", arg, path);
			err = ERR_OK;
			if (!testmode)
			{
				File_t F;
				err = CreateFileOpt (&F, true, path, false, arg);
				if (F.f && fwrite (dec, 1, ds, F.f) != ds)
					err = ERR_WRITE_FAILED;
				ResetFile (&F, 0);
			}
		}
	}
	FREE (dec);
	FREE (raw);
	return err;
}

// "NIMG" images: chunks {tag, u32 size, data}; "IHDR" {u32 0, u32 w, u32 h}, "CPXL" an LZ10/LZ11 stream of w * h 16 bit BGR555 pixels (bit 15: opaque).
static enumError extract_nimg_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && !memcmp (head, "NIMG", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *dec = 0;
	size_t sz = 0;
	uint ds = 0, w = 0, h = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	for (size_t o = 8; o + 8 <= sz;)
	{
		const u32 n = rd_le32 (raw + o + 4);
		if (n > sz - o - 8)
			break;
		if (!memcmp (raw + o, "IHDR", 4) && n >= 12)
		{
			w = rd_le32 (raw + o + 12);
			h = rd_le32 (raw + o + 16);
		}
		else if (!memcmp (raw + o, "CPXL", 4) && w && h && w <= 2048 && h <= 2048 && !DecodeLZ10LZ11 (&dec, &ds, raw + o + 8, n) && ds == w * h * 2)
		{
			u8 *rgba = CALLOC ((size_t)w * h, 4);
			for (size_t i = 0; i < (size_t)w * h; i++)
				level5_colour (rgba + 4 * i, rd_le16 (dec + 2 * i), !(rd_le16 (dec + 2 * i) & 0x8000));
			if (level5_png (arg, ".png", rgba, w, h))
				err = ERR_OK;
			break;
		}
		o += 8 + n;
	}
	FREE (dec);
	FREE (raw);
	return err;
}
