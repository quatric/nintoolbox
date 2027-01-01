// The "NTBG" files extract_ntbgx_file() declines (sprites, 4 byte map entries, maps larger than 32 x 32): {"NTBG", u16 bom, u16 version, u32 size, u16 16, u16 blocks} then blocks {tag, u32 size, data}. PALT: {u32 colours, BGR555[]}. BGDT (background): {u8 mode (0: 4 bit, 1/3: 8 bit), u8, u16 entry bytes (1, 2 or 4), u32 map bytes, u16 w, u16 h, u16, u16, u32 tile bytes, map (padded to 4), tiles}; 4 byte entries are {u16 tile, u16 attributes}. OBJD (sprites): {u8, u8 shape/size in the low nibble, u16, u32, u16, u16, u32, u16, u16, u32 tile bytes, u32, tiles}. DFPL: {u32 tiles, u8 palette bank[]}. Written as PNG.
static void ntbgx_tile (u8 *rgba, uint W, uint px, uint py, const u8 *t, uint bpp, uint hf, uint vf, uint bank, const u8 *pal, uint nc)
{
	for (uint y = 0; y < 8; y++)
		for (uint x = 0; x < 8; x++)
		{
			const uint sx = hf ? 7 - x : x, sy = vf ? 7 - y : y;
			const uint v = bpp == 4 ? t[sy * 4 + sx / 2] >> (4 * (sx & 1)) & 15 : t[sy * 8 + sx];
			const uint ci = bpp == 4 ? bank * 16 + v : v;
			if (v && ci < nc)
				level5_colour (rgba + 4 * ((size_t)(py + y) * W + px + x), rd_le16 (pal + 2 * ci), false);
		}
}

static enumError extract_ntbgx_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && !memcmp (head, "NTBG", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	const u8 *pal = 0, *bg = 0, *obj = 0, *dfpl = 0;
	u32 nc = 0, bgn = 0, objn = 0, ndf = 0;
	for (size_t o = 16; o + 8 <= sz;)
	{
		const u32 n = rd_le32 (raw + o + 4);
		if (n < 8 || n > sz - o)
			break;
		const u8 *d = raw + o + 8;
		if (!memcmp (raw + o, "PALT", 4) && n >= 12 && rd_le32 (d) <= (n - 12) / 2)
			nc = rd_le32 (d), pal = d + 4;
		else if (!memcmp (raw + o, "BGDT", 4) && n >= 28)
			bg = d, bgn = n - 8;
		else if (!memcmp (raw + o, "OBJD", 4) && n >= 36)
			obj = d, objn = n - 8;
		else if (!memcmp (raw + o, "DFPL", 4) && n >= 12 && rd_le32 (d) <= n - 12)
			ndf = rd_le32 (d), dfpl = d + 4;
		o += n;
	}
	if (pal && bg)
	{
		const uint bpp = bg[0] ? 8 : 4, es = rd_le16 (bg + 2), w = rd_le16 (bg + 8), h = rd_le16 (bg + 10);
		const u32 mb = rd_le32 (bg + 4), tb = rd_le32 (bg + 16);
		if ((es == 1 || es == 2 || es == 4) && w && h && w <= 256 && h <= 256 && mb == w * h * es && 20 + (u64)((mb + 3) & ~3u) + tb <= bgn)
		{
			const u8 *map = bg + 20, *tiles = map + ((mb + 3) & ~3u);
			u8 *rgba = CALLOC ((size_t)w * h * 64, 4);
			for (uint i = 0; i < w * h; i++)
			{
				// 16 bit text maps wider or taller than 32 are stored as 32 x 32 screen blocks
				const uint x = i % w, y = i / w;
				const uint j = es == 2 && !(w % 32) && !(h % 32) ? ((y / 32) * (w / 32) + x / 32) * 1024 + y % 32 * 32 + x % 32 : i;
				const u32 e = es == 1 ? map[j] : es == 2 ? rd_le16 (map + 2 * j) : rd_le32 (map + 4 * j);
				const uint t = es == 4 ? e & 0xffff : es == 2 ? e & 0x3ff : e, at = es == 4 ? e >> 16 : es == 2 ? e : 0;
				if (((u64)t + 1) * bpp * 8 <= tb)
					ntbgx_tile (rgba, w * 8, i % w * 8, i / w * 8, tiles + (size_t)t * bpp * 8, bpp, at >> 10 & 1, at >> 11 & 1, es == 1 ? 0 : at >> 12 & 15, pal, nc);
			}
			if (level5_png (arg, ".png", rgba, w * 8, h * 8))
				err = ERR_OK;
		}
	}
	else if (pal && obj)
	{
		// byte 0 low bit: 8 bit tiles; byte 1 low nibble: sprite size (GX OBJ shapes, squares first)
		static const u8 ow[12] = { 1, 2, 4, 8, 2, 4, 4, 8, 1, 1, 2, 4 }, oh[12] = { 1, 2, 4, 8, 1, 1, 2, 4, 2, 4, 4, 8 };
		const uint shape = obj[1] & 15, bpp = obj[0] & 1 ? 8 : 4;
		const u32 tb = rd_le32 (obj + 20);
		if (shape < 12 && tb && 28 + (u64)tb <= objn)
		{
			const uint tw = ow[shape], th = oh[shape], per = tw * th, nt = tb / (bpp * 8), ns = (nt + per - 1) / per, cols = ns < 8 ? ns : 8;
			if (ns && ns <= 4096)
			{
				const uint W = cols * tw * 8, H = (ns + cols - 1) / cols * th * 8;
				u8 *rgba = CALLOC ((size_t)W * H, 4);
				for (uint i = 0; i < nt; i++)
				{
					const uint s = i / per, k = i % per;
					ntbgx_tile (rgba, W, s % cols * tw * 8 + k % tw * 8, s / cols * th * 8 + k / tw * 8, obj + 28 + (size_t)i * bpp * 8, bpp, 0, 0, i < ndf ? dfpl[i] & 15 : 0, pal, nc);
				}
				if (level5_png (arg, ".png", rgba, W, H))
					err = ERR_OK;
			}
		}
	}
	FREE (raw);
	return err;
}
