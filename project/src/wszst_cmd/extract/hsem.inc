// "HSEM" meshes of the same engine as the LXET textures: {"HSEM", u8 parts}, then per part {u32 length, "3d/geometry/..." path, u32 length, "3d/texture/..." path, material bytes}. The geometry files are {"MOEG", u32 size, DS GX display list}. Written as "<name>.glb" with the textures. The later "HSMS" meshes hold their vertex data themselves and are not handled here.
static enumError extract_hsem_file (ccp arg)
{
	u8 head[5];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 5, f) == 5 && !memcmp (head, "HSEM", 4) && head[4] && head[4] <= 64;
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;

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
	ccp base = strrchr (arg, '/');
	base = base ? base + 1 : arg;

	enumError err = ERR_NOTHING_TO_DO;
	model_t *model = CALLOC (1, sizeof (*model));
	const uint max_part = 64;
	if (!model || !(model->materials = CALLOC (max_part, sizeof (*model->materials))))
		goto done;

	for (size_t o = 5; o + 16 < sz && model->num_meshes < max_part; o++)
	{
		// each part starts with its length prefixed geometry path
		const u32 gl = rd_le32 (raw + o);
		if (gl < 12 || gl > 300 || o + 4 + gl + 4 > sz || memcmp (raw + o + 4, "3d/geometry/", 12))
			continue;
		char gp[PATH_MAX], tp[PATH_MAX];
		if (!lxet_path (gp, sizeof (gp), arg, raw + o + 4, gl))
			continue;
		const size_t t = o + 4 + gl;
		const u32 tl = rd_le32 (raw + t);
		const bool has_tex = tl > 11 && tl <= 300 && t + 4 + tl <= sz && !memcmp (raw + t + 4, "3d/texture/", 11)
			&& lxet_path (tp, sizeof (tp), arg, raw + t + 4, tl);

		u8 *geo = 0, *tex = 0, *pal = 0;
		size_t gsz = 0, tsz = 0, psz = 0;
		if (!LoadFileAlloc (gp, 0, 0, &geo, &gsz, 0, 0, 0, false) && geo && gsz > 8 && !memcmp (geo, "MOEG", 4)
			&& rd_le32 (geo + 4) <= gsz - 8)
		{
			uint tw = 0, th = 0, mat = model->num_materials;
			material_t *mt = model->materials + mat;
			snprintf (mt->name, sizeof (mt->name), "material%u", mat);
			mt->diffuse[0] = mt->diffuse[1] = mt->diffuse[2] = 0.8f;
			mt->diffuse[3] = 1.0f;
			if (has_tex && !LoadFileAlloc (tp, 0, 0, &tex, &tsz, 0, 0, 0, false) && tex && tsz >= 20 && !memcmp (tex, "LXET", 4)
				&& rd_le32 (tex + 4) <= tsz - 20)
			{
				const u32 n = rd_le32 (tex + 4);
				const u8 *tr = tex + 8 + n;
				tw = rd_le16 (tr + 4);
				th = rd_le16 (tr + 6);
				const u32 pl = tsz - 8 - n >= 12 ? rd_le32 (tr + 8) : 0;
				char pp[PATH_MAX];
				if (pl && pl == tsz - 20 - n && lxet_path (pp, sizeof (pp), arg, tr + 12, pl))
					LoadFileAlloc (pp, 0, 0, &pal, &psz, 0, 0, 0, false);
				ccp tn = strrchr (tp, '/');
				char png[PATH_MAX];
				snprintf (png, sizeof (png), "%s/%.120s.png", dir, tn ? tn + 1 : tp);
				// the fourth material byte after the texture path: 0x20 keys out colour 0
				const bool key = t + 4 + tl + 4 <= sz && raw[t + 4 + tl + 3] & 0x20;
				if (!testmode && !lxet_write_png_to (png, tex + 8, n, tr[0], tw, th, key, pal, psz))
				{
					snprintf (mt->textures[0], sizeof (mt->textures[0]), "%.120s.png", tn ? tn + 1 : tp);
					mt->num_textures = 1;
					mt->diffuse[0] = mt->diffuse[1] = mt->diffuse[2] = 1.0f;
				}
			}
			char name[64];
			snprintf (name, sizeof (name), "part%u", mat);
			const int idx = AppendDSGXMesh (model, geo + 8, rd_le32 (geo + 4), name, tw, th);
			if (idx >= 0)
			{
				model->meshes[idx].material_idx = (int)mat;
				mt->has_alpha = t + 4 + tl + 4 <= sz && has_tex && raw[t + 4 + tl + 3] & 0x20;
				model->num_materials = mat + 1;
			}
		}
		FREE (pal);
		FREE (tex);
		FREE (geo);
		o = t - 1;
	}
	if (model->num_meshes)
	{
		if (verbose >= 0 || testmode)
			fprintf (stdlog, "%sEXTRACT HSEM mesh:%s -> %s\n", testmode ? "WOULD " : "", base, glb);
		err = ERR_OK;
		if (!testmode && (opt_overwrite || access (glb, F_OK)))
			err = ExportModelToGLB (model, glb) ? ERR_CANT_CREATE : ERR_OK;
	}
done:
	if (model)
		FreeModel (model);
	FREE (raw);
	return err;
}
