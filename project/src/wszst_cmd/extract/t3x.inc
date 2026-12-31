// Extract a Tex3DS texture (.t3x) to a sibling PNG of the whole sheet. Atlases
// additionally get one PNG per sub texture, and cubemaps one per extra face.
static enumError save_t3x_png (ccp dest, u8 *rgba, uint w, uint h)
{
	// takes ownership of 'rgba'
	Image_t img;
	InitializeIMG (&img);
	const uint xw = EXPAND8 (w), xh = EXPAND8 (h);
	u8 *padded = xw == w && xh == h ? rgba : CALLOC (1, (size_t)xw * xh * 4);
	if (padded != rgba)
	{
		for (uint y = 0; y < h; y++)
			memcpy (padded + (size_t)y * xw * 4, rgba + (size_t)y * w * 4, w * 4);
		FREE (rgba);
	}
	img.data = padded;
	img.data_alloced = true;
	img.data_size = xw * xh * 4;
	img.width = w;
	img.xwidth = xw;
	img.height = h;
	img.xheight = xh;
	img.iform = img.info_iform = IMG_X_RGB;
	img.info_fform = FF_PNG;
	img.info_n_image = 1;
	img.endian = &le_func;

	const enumError err = SavePNG (&img, false, 0, dest, 0, 0, opt_overwrite, 0);
	ResetIMG (&img);
	return err;
}

static enumError extract_t3x_file (ccp arg, ccp basedir, uint depth)
{
	if (!is_ext (arg, ".t3x"))
		return ERR_NOTHING_TO_DO;

	u8 *data = 0, *raw = 0;
	size_t size = 0;
	if (LoadFileAlloc (arg, 0, 0, &data, &size, 0, 0, 0, false))
		return ERR_NOTHING_TO_DO;

	t3x_t t3x;
	if (size > UINT_MAX || ScanT3X (&t3x, data, size) || DecompressT3X (&raw, &t3x))
	{
		FREE (data);
		return ERR_NOTHING_TO_DO;
	}

	char dest[PATH_MAX], stem[PATH_MAX], path[PATH_MAX];
	beside_source_image_dest (dest, sizeof (dest), arg);
	if (verbose >= 0 || testmode)
		fprintf (stdlog, "%s%sEXTRACT T3X:%s (%ux%u, %u sub textures%s) -> PNG:%s\n",
			verbose > 0 ? "\n" : "", testmode ? "WOULD " : "", arg, t3x.width, t3x.height,
			t3x.n_sub, t3x.is_cube ? ", cubemap" : "", dest);

	snprintf (stem, sizeof (stem), "%s", dest);
	char *dot = strrchr (stem, '.');
	if (dot && !strcasecmp (dot, ".png"))
		*dot = 0;

	enumError err = ERR_OK;
	const uint n_face = t3x.is_cube ? 6 : 1;
	for (uint face = 0; face < n_face && !testmode && !err; face++)
	{
		u8 *rgba = 0;
		err = DecodeT3XFace_RGBA (&rgba, &t3x, raw, face);
		if (err)
			break;

		const bool is_atlas = !t3x.is_cube && t3x.n_sub > 1;
		for (uint i = 0; is_atlas && i < t3x.n_sub && !err; i++)
		{
			t3x_sub_t sub;
			GetT3XSub (&t3x, i, &sub);
			snprintf (path, sizeof (path), "%.*s_%03u.png", (int)sizeof (path) - 16, stem, i);
			err = save_t3x_png (path, CropT3XSub_RGBA (&t3x, rgba, &sub), sub.width, sub.height);
		}

		if (face)
			snprintf (path, sizeof (path), "%.*s_face%u.png", (int)sizeof (path) - 16, stem, face);
		if (err)
			FREE (rgba);
		else
			err = save_t3x_png (face ? path : dest, rgba, t3x.width, t3x.height);
	}

	FREE (raw);
	FREE (data);
	return err;
}
