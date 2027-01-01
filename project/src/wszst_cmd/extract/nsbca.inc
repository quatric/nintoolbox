// A "BCA0" (".nsbca") joint animation without its model: exported as a GLB that holds an unparented placeholder skeleton (joint0..N, the joint indices of the animation) and the animation tracks.
static enumError extract_nsbca_file (ccp arg)
{
	u8 head[4];
	FILE *f = fopen (arg, "rb");
	const bool hit = f && fread (head, 1, 4, f) == 4 && !memcmp (head, "BCA0", 4);
	if (f)
		fclose (f);
	if (!hit)
		return ERR_NOTHING_TO_DO;
	u8 *raw = 0;
	size_t sz = 0;
	if (LoadFileAlloc (arg, 0, 0, &raw, &sz, 0, 0, 0, false) || !raw)
		return ERR_NOTHING_TO_DO;
	enumError err = ERR_NOTHING_TO_DO;
	model_t *model = CALLOC (1, sizeof (*model));
	// ParseNSBCAIntoModel binds tracks by joint index, so offer all 256 and trim afterwards
	model->joints = CALLOC (256, sizeof (*model->joints));
	model->num_joints = 256;
	for (uint i = 0; i < 256; i++)
	{
		joint_t *j = model->joints + i;
		snprintf (j->name, sizeof (j->name), "joint%u", i);
		j->parent_idx = -1;
		j->scale.x = j->scale.y = j->scale.z = 1.0f;
	}
	ccp base = strrchr (arg, '/');
	if (ParseNSBCAIntoModel (model, raw, sz, base ? base + 1 : arg) && model->num_animations)
	{
		uint used = 0;
		for (size_t c = 0; c < model->animations[0].num_channels; c++)
			if (model->animations[0].channels[c].node_idx >= (int)used)
				used = model->animations[0].channels[c].node_idx + 1;
		model->num_joints = used;
		model->skeleton_skin = 1;
		char glb[PATH_MAX];
		if (opt_dest)
			SubstDest (glb, sizeof (glb), arg, opt_dest, 0, ".glb", false);
		else
			snprintf (glb, sizeof (glb), "%s.glb", arg);
		if (used)
		{
			if (verbose >= 0 || testmode)
				fprintf (stdlog, "%sEXTRACT NSBCA animation:%s -> %s\n", testmode ? "WOULD " : "", arg, glb);
			err = ERR_OK;
			if (!testmode && (opt_overwrite || access (glb, F_OK)))
				err = ExportModelToGLB (model, glb) ? ERR_CANT_CREATE : ERR_OK;
		}
	}
	FreeModel (model);
	FREE (raw);
	return err;
}
