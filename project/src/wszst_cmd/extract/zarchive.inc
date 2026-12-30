#include "lib-zarchive.h"
// Wii U Archive ".wua" / ZArchive ".zar" (Cemu, rom-properties 3.0): every file below "<file>.d/" (a .wua holds one folder per title,
// "<titleid>_v<version>/{code,content,meta}"); see lib-zarchive.h.
static enumError extract_zarchive_file (ccp arg, ccp basedir, uint depth)
{
	(void)depth;
	if ((!is_ext (arg, ".wua") && !is_ext (arg, ".zar")) || !IsZArchive (arg))
		return ERR_NOTHING_TO_DO;
	char dest[PATH_MAX], out[PATH_MAX];
	beside_source_dest (dest, sizeof (dest), arg);
	snprintf (out, sizeof (out), "%s/%s", dest, basedir ? basedir : "");
	size_t n = strlen (out);
	while (n > 1 && out[n - 1] == '/')
		out[--n] = 0;
	if (verbose >= 0 || testmode)
		fprintf (stdlog, "%s%sEXTRACT ZARCHIVE:%s -> %s\n", verbose > 0 ? "\n" : "", testmode ? "WOULD " : "", arg, out);
	if (testmode)
		return ERR_OK;
	uint files = 0;
	const enumError err = ExtractZArchive (arg, out, &files);
	if (verbose >= 0)
		fprintf (stdlog, "  %u files\n", files);
	return err;
}
