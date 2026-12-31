
///////////////////////////////////////////////////////////////////////////////
///////////////			command carve			///////////////
///////////////////////////////////////////////////////////////////////////////

#include "lib-nds-arm9.h"

// wszst CARVE <arm9.bin>...
// Cuts the embedded Nitro assets out of a DS ARM9 binary. With -d DIR the
// assets go to DIR/<stem>.assets/, otherwise next to each input file.
static enumError cmd_carve ()
{
	CheckOptDest ("-", false);

	StringField_t plist = { 0 };
	CollectExpandParam (&plist, first_param, -1, WM__DEFAULT);

	enumError max_err = ERR_OK;
	for (int argi = 0; argi < plist.used; argi++)
	{
		ccp arg = plist.field[argi];

		ccp base = strrchr(arg, '/');
		base = base ? base + 1 : arg;
		char stem[PATH_MAX];
		snprintf(stem, sizeof(stem), "%s", base);
		char *dot = strrchr(stem, '.');
		if (dot)
			*dot = 0;

		char dest[PATH_MAX];
		if (strcmp(opt_dest, "-"))
			snprintf(dest, sizeof(dest), "%s/%s.assets", opt_dest, stem);
		else
		{
			snprintf(dest, sizeof(dest), "%s", arg);
			char *sl = strrchr(dest, '/');
			if (sl)
				sl[1] = 0;
			else
				snprintf(dest, sizeof(dest), "./");
			snprintf(dest + strlen(dest), sizeof(dest) - strlen(dest), "%s.assets", stem);
		}

		uint n = 0;
		enumError err = CarveNDSArm9Assets(arg, dest, &n);
		if (!err)
			printf("carved %u asset(s) from %s into %s\n", n, arg, dest);
		if (err > max_err)
			max_err = err;
	}
	return max_err;
}
