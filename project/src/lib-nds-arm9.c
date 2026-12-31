#include "lib-nds-arm9.h"
#include "lib-narc.h"

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

//-----------------------------------------------------------------------------

typedef struct nds_arm9_sig_t
{
	char magic[4];
	char ext[8];
} nds_arm9_sig_t;

static const nds_arm9_sig_t nds_arm9_sigs[] =
{
	{ "NARC", "narc" }, { "RLCN", "rlcn" }, { "RGCN", "rgcn" }, { "RAHC", "rahc" },
	{ "NCLR", "nclr" }, { "NCGR", "ncgr" }, { "NCER", "ncer" }, { "NANR", "nanr" },
	{ "NSCR", "nscr" }, { "SDAT", "sdat" }, { "SWAV", "swav" }, { "SBNK", "sbnk" },
	{ "SSEQ", "sseq" }, { "SMAP", "smap" },
};

#define NDS_ARM9_HEADER_SIZE 16

//-----------------------------------------------------------------------------

static ccp magic_ext ( const u8 *p )
{
	for (uint i = 0; i < sizeof(nds_arm9_sigs) / sizeof(*nds_arm9_sigs); i++)
		if (!memcmp(p, nds_arm9_sigs[i].magic, 4))
			return nds_arm9_sigs[i].ext;
	return 0;
}

// Nitro common header: magic[4], BOM[2], version[2], u32 size at +8.
static bool valid_nitro_header ( const u8 *data, size_t size, size_t off, u32 *csize )
{
	if (size - off < NDS_ARM9_HEADER_SIZE)
		return false;
	const u8 *h = data + off;
	const bool bom_le = h[4] == 0xFF && h[5] == 0xFE;
	const bool bom_be = h[4] == 0xFE && h[5] == 0xFF;
	if (!bom_le && !bom_be)
		return false;
	const u32 sz = rd_le32(h + 8);
	if (sz < NDS_ARM9_HEADER_SIZE || sz > size - off)
		return false;
	*csize = sz;
	return true;
}

static enumError write_blob ( ccp path, const u8 *data, size_t len )
{
	FILE *f = fopen(path, "wb");
	if (!f)
	{
		fprintf(stderr, "error: cannot create %s\n", path);
		return ERR_WRITE_FAILED;
	}
	const size_t n = fwrite(data, 1, len, f);
	if (fclose(f) != 0 || n != len)
	{
		fprintf(stderr, "error: cannot write %s\n", path);
		return ERR_WRITE_FAILED;
	}
	return ERR_OK;
}

static void extract_narc_members ( ccp dir, const u8 *narc_data, u32 narc_size, size_t off )
{
	narc_t narc;
	const enumError serr = ScanNARC(&narc, narc_data, narc_size);
	if (serr)
	{
		fprintf(stderr, "warning: 0x%08x NARC is not readable; kept as a raw file\n", (uint)off);
		ResetNARC(&narc);
		return;
	}

	char sub[PATH_MAX];
	snprintf(sub, sizeof(sub), "%s/%08x_NARC.d", dir, (uint)off);
	CreatePath(sub, true);
	for (uint i = 0; i < narc.n_entries; i++)
	{
		const narc_entry_t *e = &narc.entries[i];
		char name[PATH_MAX];
		snprintf(name, sizeof(name), "%s/%04u.bin", sub, i);
		write_blob(name, narc.fimg_data + e->offset, e->size);
	}
	ResetNARC(&narc);
}

//-----------------------------------------------------------------------------

enumError CarveNDSArm9Assets ( ccp src, ccp dest_dir, uint *n_assets )
{
	if (n_assets)
		*n_assets = 0;

	FILE *f = fopen(src, "rb");
	if (!f)
	{
		fprintf(stderr, "error: cannot open %s\n", src);
		return ERR_NO_SOURCE_FOUND;
	}
	fseek(f, 0, SEEK_END);
	const long len = ftell(f);
	fseek(f, 0, SEEK_SET);
	if (len < 0)
	{
		fclose(f);
		return ERR_NO_SOURCE_FOUND;
	}
	const size_t size = (size_t)len;
	u8 *data = CALLOC(size ? size : 1, 1);
	const bool read_ok = !size || fread(data, 1, size, f) == size;
	fclose(f);
	if (!read_ok)
	{
		FREE(data);
		fprintf(stderr, "error: cannot read %s\n", src);
		return ERR_NO_SOURCE_FOUND;
	}

	CreatePath(dest_dir, true);

	enumError err = ERR_OK;
	uint count = 0;
	size_t covered = 0;
	for (size_t off = 0; off + NDS_ARM9_HEADER_SIZE <= size; off++)
	{
		if (off < covered)
			continue; // nested inside an asset that was already written

		ccp ext = magic_ext(data + off);
		u32 csize = 0;
		if (!ext || !valid_nitro_header(data, size, off, &csize))
			continue;

		char path[PATH_MAX];
		snprintf(path, sizeof(path), "%s/%08x_%.4s.%s", dest_dir, (uint)off, (ccp)(data + off), ext);
		const enumError werr = write_blob(path, data + off, csize);
		if (werr > err)
			err = werr;
		count++;
		covered = off + csize;

		if (!memcmp(data + off, "NARC", 4))
			extract_narc_members(dest_dir, data + off, csize, off);
	}

	FREE(data);
	if (n_assets)
		*n_assets = count;
	return err;
}
