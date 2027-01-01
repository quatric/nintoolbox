// "HSMS" meshes of the later LXET engine games: {"HSMS", u32 vertices, u32 words per vertex (2 or 3), u32 bones}, vertices {u32 texcoord (s, t in 1/16 texels), [u32 colour,] u32 DS VTX_10 position}, then {u32 1, u16 strips, u16 triangles[strips], u16 indices (triangles + 2 each), u16 index[]}, u32 length, texture path, material and bone data (not converted). Written as a static textured "<name>.glb". The rare meshes with more than one group only get their first.
// Resolve a "TXET" or "LXET" texture file to a PNG, returning its size.
static bool hsms_texture (ccp arg, ccp tp, ccp png, uint *w, uint *h, bool *key)
{
	u8 *tex = 0, *texel = 0, *pal = 0;
	size_t tsz = 0, xsz = 0, psz = 0;
	bool ok = false;
	if (LoadFileAlloc (tp, 0, 0, &tex, &tsz, 0, 0, 0, false) || !tex || tsz < 16)
		goto done;
	const u8 *x = tex;
	size_t xn = tsz;
	const u8 *pp_rel = 0;
	u32 pl = 0;
	*key = false;
	if (!memcmp (tex, "TXET", 4))
	{
		const u32 n = rd_le32 (tex + 4);
		char xp[PATH_MAX];
		if (!n || (u64)n + 16 > tsz || (u64)n + rd_le32 (tex + 8 + n) + 16 > tsz || !lxet_txet_size (tsz, tex, n, rd_le32 (tex + 8 + n)) || !lxet_path (xp, sizeof (xp), arg, tex + 8, n)
			|| LoadFileAlloc (xp, 0, 0, &texel, &xsz, 0, 0, 0, false) || !texel || xsz < 16)
			goto done;
		pl = rd_le32 (tex + 8 + n);
		pp_rel = tex + 12 + n;
		*key = tex[tsz - 1] & 0x20;
		x = texel;
		xn = xsz;
	}
	if (memcmp (x, "LXET", 4) || (u64)rd_le32 (x + 4) + 16 > xn)
		goto done;
	const u32 ts = rd_le32 (x + 4);
	const u8 *tr = x + 8 + ts;
	if (x == tex && (u64)ts + 20 <= xn && (pl = rd_le32 (tr + 8)) == xn - 20 - ts)
		pp_rel = tr + 12;
	char pp[PATH_MAX];
	if (pp_rel && pl && lxet_path (pp, sizeof (pp), arg, pp_rel, pl))
		LoadFileAlloc (pp, 0, 0, &pal, &psz, 0, 0, 0, false);
	*w = rd_le16 (tr + 4);
	*h = rd_le16 (tr + 6);
	ok = !testmode && !lxet_write_png_to (png, x + 8, ts, tr[0], *w, *h, *key, pal, psz);
done:
	FREE (pal);
	FREE (texel);
	FREE (tex);
	return ok;
}

static enumError extract_hsms_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && !memcmp (head, "HSMS", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0, *dl = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	model_t *model = 0;
	const u32 nv = sz >= 16 ? rd_le32 (raw + 4) : 0, nw = sz >= 16 ? rd_le32 (raw + 8) : 0;
	size_t o = 16 + (size_t)nv * nw * 4;
	if (!nv || nv > 0xffff || (nw != 2 && nw != 3) || o + 8 > sz || !rd_le32 (raw + o))
		goto done;
	o += 4;
	const uint ns = rd_le16 (raw + o);
	const u8 *tris = raw + o + 2;
	o += 2 + 2 * (size_t)ns;
	if (!ns || o + 2 > sz)
		goto done;
	const uint ni = rd_le16 (raw + o);
	o += 2;
	uint total = 0;
	for (uint i = 0; i < ns; i++)
		total += rd_le16 (tris + 2 * i);
	if (!total || total > 0x10000 || ni != total + 2 * ns || o + 2 * (size_t)ni > sz)
		goto done;
	const u8 *idx = raw + o;
	o += 2 * (size_t)ni;

	// a display list for the shared interpreter: BEGIN triangles, then per corner TEXCOORD and VTX_10
	const size_t dlsz = 8 + (size_t)total * 3 * 16;
	dl = CALLOC (dlsz, 1);
	wr_le32 (dl, 0x40);
	size_t d = 8;
	uint k = 0;
	for (uint s = 0; s < ns; s++)
	{
		const uint nt = rd_le16 (tris + 2 * s);
		for (uint t = 0; t < nt; t++)
			for (uint c = 0; c < 3; c++)
			{
				// every second strip triangle is wound the other way
				const uint v = rd_le16 (idx + 2 * (k + t + (t & 1 && c < 2 ? 1 - c : c)));
				if (v >= nv)
					goto done;
				const u8 *vp = raw + 16 + (size_t)v * nw * 4;
				wr_le32 (dl + d, 0x22);
				wr_le32 (dl + d + 4, rd_le32 (vp));
				wr_le32 (dl + d + 8, 0x24);
				wr_le32 (dl + d + 12, rd_le32 (vp + 4 * (nw - 1)));
				d += 16;
			}
		k += nt + 2;
	}

	char glb[PATH_MAX], dir[PATH_MAX];
	if (opt_dest)
		SubstDest (glb, sizeof (glb), arg, opt_dest, 0, ".glb", false);
	else
		snprintf (glb, sizeof (glb), "%s.glb", arg);
	snprintf (dir, sizeof (dir), "%s", glb);
	char *slash = strrchr (dir, '/');
	if (slash)
		*slash = 0;
	else
		snprintf (dir, sizeof (dir), ".");

	model = CALLOC (1, sizeof (*model));
	model->materials = CALLOC (1, sizeof (*model->materials));
	material_t *mt = model->materials;
	snprintf (mt->name, sizeof (mt->name), "material0");
	mt->diffuse[0] = mt->diffuse[1] = mt->diffuse[2] = 0.8f;
	mt->diffuse[3] = 1.0f;
	uint tw = 0, th = 0;
	const u32 tl = o + 4 <= sz ? rd_le32 (raw + o) : 0;
	char tp[PATH_MAX];
	if (tl > 11 && tl <= 300 && o + 4 + tl <= sz && !memcmp (raw + o + 4, "3d/texture/", 11) && lxet_path (tp, sizeof (tp), arg, raw + o + 4, tl))
	{
		ccp tn = strrchr (tp, '/');
		char png[PATH_MAX];
		snprintf (png, sizeof (png), "%s/%.120s.png", dir, tn ? tn + 1 : tp);
		bool key = false;
		if (hsms_texture (arg, tp, png, &tw, &th, &key))
		{
			snprintf (mt->textures[0], sizeof (mt->textures[0]), "%.120s.png", tn ? tn + 1 : tp);
			mt->num_textures = 1;
			mt->has_alpha = key;
			mt->diffuse[0] = mt->diffuse[1] = mt->diffuse[2] = 1.0f;
		}
	}
	model->num_materials = 1;
	const int mesh = AppendDSGXMesh (model, dl, d, "mesh", tw, th);
	if (mesh >= 0)
	{
		model->meshes[mesh].material_idx = 0;
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT HSMS mesh:%s -> %s\n", testmode ? "WOULD " : "", arg, glb);
		err = ERR_OK;
		if (!testmode && (opt_overwrite || access (glb, F_OK)))
			err = ExportModelToGLB (model, glb) ? ERR_CANT_CREATE : ERR_OK;
	}
done:
	if (model)
		FreeModel (model);
	FREE (dl);
	FREE (raw);
	return err;
}
