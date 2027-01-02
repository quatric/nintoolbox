// "TEX." textures (Miss Spider's Sunny Patch Friends): {"TEX.", u32 DS texture format, u32 log2(width / 8), u32 log2(height / 8), u32, u32 width, u32 height, u32 palette offset, u32 palette size, u32, u32, u32 texel offset, u32 texel size}.
// Palette and texels are each an LZ10 stream or {u8 0, u24 size} followed by the plain data.
static bool texdot_block (u8 **out, uint *len, const u8 *src, uint sz)
{
	if (sz > 4 && src[0] == 0x10)
		return !DecodeLZ10LZ11 (out, len, src, sz) && *out;
	if (sz <= 4 || src[0])
		return false;
	*len = sz - 4;
	*out = MEMDUP (src + 4, *len);
	return true;
}

static enumError extract_texdot_file (ccp arg)
{
	u8 *raw = 0, *tex = 0, *pal = 0;
	size_t sz = 0;
	uint tlen = 0, plen = 0;
	struct stat st;
	if (stat (arg, &st) || st.st_size < 64 || st.st_size > 0x400000 || LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	if (!memcmp (raw, "TEX.", 4))
	{
		static const u8 bits[8] = { 0, 8, 2, 4, 8, 0, 8, 16 };
		const u32 fmt = rd_le32 (raw + 4), w = rd_le32 (raw + 20), h = rd_le32 (raw + 24), po = rd_le32 (raw + 28), ps = rd_le32 (raw + 32), to = rd_le32 (raw + 44), ts = rd_le32 (raw + 48);
		if (fmt < 8 && bits[fmt] && w >= 8 && h >= 8 && w <= 1024 && h <= 1024 && (u64)po + ps <= sz && (u64)to + ts <= sz && texdot_block (&tex, &tlen, raw + to, ts)
			&& (u64)w * h * bits[fmt] / 8 <= tlen && (fmt == 7 || texdot_block (&pal, &plen, raw + po, ps)) && dstex_png (arg, fmt, tex, w, h, pal, plen / 2, false))
			err = ERR_OK;
	}
	FREE (raw);
	FREE (tex);
	FREE (pal);
	return err;
}
