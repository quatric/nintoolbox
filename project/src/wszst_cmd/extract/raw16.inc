// Two headered layouts found by file size. ".raw": {u32 0, u16 width, u16 height, u16 BGR555[w*h]} (Discolight, Adventure in Vegas).
// ".tex" (ATV Wild Ride): {u32 TEXIMAGE_PARAM}, texels, palette.
// ".tex" (Infinite Space): {u32 format, u16 width, u16 height, u32 44, u32 texel size, zeros}, texels at 44, BGR555 palette behind them; formats 0 1 2 4 5 6 are the DS 2, 4 and 8 bit, A3I5, A5I3 and direct ones.
static enumError extract_raw16_file (ccp arg)
{
	ccp ext = strrchr (arg, '.');
	const bool is_raw = ext && !strcasecmp (ext, ".raw"), is_tex = ext && !strcasecmp (ext, ".tex");
	if (!is_raw && !is_tex)
		return ERR_NOTHING_TO_DO;
	u8 *data = 0;
	size_t sz = 0;
	struct stat st;
	if (stat (arg, &st) || st.st_size < 44 || st.st_size > 0x400000 || LoadFileAlloc (arg, 0, 0, &data, &sz, 0, 0, 0, false) || !data)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	if (is_raw)
	{
		const uint w = rd_le16 (data + 4), h = rd_le16 (data + 6);
		if (!rd_le32 (data) && w && h && w <= 1024 && h <= 1024 && 8 + 2ull * w * h == sz)
		{
			// pictures without a single alpha bit are opaque
			uint alpha = 0;
			for (uint i = 0; i < w * h; i++)
				alpha |= data[9 + 2 * i] & 0x80;
			for (uint i = 0; !alpha && i < w * h; i++)
				data[9 + 2 * i] |= 0x80;
			if (dstex_png (arg, 7, data + 8, w, h, 0, 0, false))
				err = ERR_OK;
		}
	}
	else if (!rd_le16 (data))
	{
		// ATV Wild Ride: one DS TEXIMAGE_PARAM word (size, format, colour 0 transparency), texels, palette
		const u32 par = rd_le32 (data);
		const uint w = 8 << (par >> 20 & 7), h = 8 << (par >> 23 & 7), f = par >> 26 & 7;
		static const u8 bits[8] = { 0, 8, 2, 4, 8, 0, 8, 16 }, cols[8] = { 0, 32, 0, 0, 0, 0, 8, 0 };
		const size_t tsize = (size_t)w * h * bits[f] / 8;
		const uint maxc = f == 4 ? 256 : f == 3 ? 16 : f == 2 ? 4 : cols[f];
		if (bits[f] && f != 7 && !(par & 0xc000ffff) && 4 + tsize < sz && sz - 4 - tsize <= 2 * maxc && !(sz - 4 - tsize & 1)
			&& dstex_png (arg, f, data + 4, w, h, data + 4 + tsize, (sz - 4 - tsize) / 2, par >> 29 & 1))
			err = ERR_OK;
	}
	else
	{
		static const u8 ds[7] = { 2, 3, 4, 0, 1, 6, 7 };
		const u32 f = rd_le32 (data), tsize = rd_le32 (data + 12);
		const uint w = rd_le16 (data + 4), h = rd_le16 (data + 6);
		if (f < 7 && ds[f] && rd_le32 (data + 8) == 44 && w >= 8 && h >= 8 && w <= 1024 && h <= 1024 && tsize && (u64)44 + tsize <= sz
			&& (u64)w * h * (ds[f] == 2 ? 2 : ds[f] == 3 ? 4 : ds[f] == 7 ? 16 : 8) == 8ull * tsize
			&& dstex_png (arg, ds[f], data + 44, w, h, data + 44 + tsize, (sz - 44 - tsize) / 2, false))
			err = ERR_OK;
	}
	FREE (data);
	return err;
}
