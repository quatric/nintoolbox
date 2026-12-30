// Flipnote Studio (DSi) ".ppm" and Flipnote Studio 3D (3DS) ".kwz": the thumbnail of the note (the same preview rom-properties shows).
//   PPM: "PARA", the 64x48 preview is 4 bit NDS tiles at 0xa0 (32 bytes per 8x8 tile, low nibble first) with the fixed 16 color palette of
//        the preview (dsibrew "Flipnote Files/PPM"; index 0 is white) -> "<file>.d/<name>.png"
//   KWZ: chunks {magic, u32 size without the 8 byte head, u32 crc32}; the "KFH" chunk is followed by the "KTN" chunk, whose payload (after the
//        12 byte head) is an 80x64 JPEG, stored as it is -> "<file>.d/<name>.jpg"
// The animation (frames, sound) is not decoded.
static enumError extract_flipnote_file (ccp arg, ccp basedir, uint depth)
{
	static const u8 pal[16][3] = {
		{ 31, 31, 31 }, { 10, 10, 10 }, { 31, 31, 31 }, { 20, 20, 20 }, { 31, 0, 0 }, { 15, 0, 0 }, { 31, 15, 15 }, { 0, 31, 0 },
		{ 0, 0, 31 }, { 0, 0, 15 }, { 15, 15, 31 }, { 0, 31, 0 }, { 31, 0, 31 }, { 0, 31, 0 }, { 0, 31, 0 }, { 0, 31, 0 },
	};
	(void)depth;
	const bool ppm = is_ext (arg, ".ppm"), kwz = is_ext (arg, ".kwz");
	if (!ppm && !kwz)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
	{
		FREE (raw);
		return ERR_NOTHING_TO_DO;
	}
	enumError err = ERR_NOTHING_TO_DO;
	char base[PATH_MAX];
	snprintf (base, sizeof (base), "%s", FindFilename (arg, 0));
	char *dot = strrchr (base, '.');
	if (dot)
		*dot = 0;
	if (ppm && sz >= 0x6a0 && !memcmp (raw, "PARA", 4))
	{
		u8 rgba[64 * 48 * 4];
		for (uint y = 0; y < 48; y++)
			for (uint x = 0; x < 64; x++)
			{
				const uint v = raw[0xa0 + ((y / 8) * 8 + x / 8) * 32 + (y % 8) * 4 + (x % 8) / 2] >> (4 * (x & 1)) & 15;
				u8 *q = rgba + 4 * (y * 64 + x);
				q[0] = pal[v][0] * 255 / 31, q[1] = pal[v][1] * 255 / 31, q[2] = pal[v][2] * 255 / 31, q[3] = 255;
			}
		err = kyl_write_rgba_png (arg, basedir, base, (uint)-1, 64, 48, rgba);
	}
	else if (kwz && sz >= 0x100 && !memcmp (raw, "KFH", 3))
	{
		const size_t ktn = (size_t)rd_le32 (raw + 4) + 8;
		if (ktn + 12 + 4 <= sz && !memcmp (raw + ktn, "KTN", 3))
		{
			size_t n = rd_le32 (raw + ktn + 4);
			n = n > 4 ? n - 4 : 0;
			if (n > sz - ktn - 12)
				n = sz - ktn - 12;
			const u8 *jpg = raw + ktn + 12;
			while (n >= 2 && !(jpg[n - 2] == 0xff && jpg[n - 1] == 0xd9))
				n--; // cut the chunk padding after the JPEG end marker
			if (n >= 4 && jpg[0] == 0xff && jpg[1] == 0xd8)
			{
				char dest[PATH_MAX], name[PATH_MAX];
				beside_source_dest (dest, sizeof (dest), arg);
				snprintf (name, sizeof (name), "%s.jpg", base);
				if (verbose >= 0 || testmode)
					fprintf (stdlog, "%s%sDECODE FLIPNOTE-KWZ:%s -> %s/%s\n", verbose > 0 ? "\n" : "", testmode ? "WOULD " : "", arg, dest, name);
				err = testmode ? ERR_OK : shade_write (arg, dest, basedir, name, jpg, (uint)n);
			}
		}
	}
	FREE (raw);
	return err;
}
