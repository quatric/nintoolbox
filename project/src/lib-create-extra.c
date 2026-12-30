// CREATE glue for flat archives that EXTRACT writes as one file per member.

#include "lib-std.h"
#include <sys/stat.h>
#include "lib-archive-util.h"
#include "lib-create-extra.h"
#include "lib-gen5text.h"
#include "lib-gen4text.h"
#include "lib-aal.h"
#include "lib-ctrres.h"
#include "lib-rstb.h"

typedef enumError (*pack_func) (u8 **out, u64 *out_size, const nintendo_sarc_entry_t *e, uint n);

// AFS: "AFS\0", count, {offset,size}*count, {meta_offset,meta_size}, data on 0x800
// boundaries, then 48-byte {name[32], date[6], reserved} records. EXTRACT names members
// "<NNNN>_<name>" or "<NNNN>.bin"; the name is restored and the timestamps are zeroed.
static enumError pack_afs (u8 **out, u64 *out_size, const nintendo_sarc_entry_t *e, uint n)
{
	u64 pos = align_up (12 + (u64)n * 8, 0x800), total = pos;
	for (uint i = 0; i < n; i++)
		total = align_up (total + e[i].size, 0x800);
	const u64 meta = total, file_size = total + (u64)n * 48;
	if (file_size > UINT_MAX)
		return ERR_FILE_TOO_BIG;
	u8 *d = CALLOC (1, file_size);
	if (!d)
		return ERR_CANT_CREATE;
	memcpy (d, "AFS", 3);
	wr_le32 (d + 4, n);
	for (uint i = 0; i < n; i++)
	{
		wr_le32 (d + 8 + 8 * i, (u32)pos);
		wr_le32 (d + 12 + 8 * i, e[i].size);
		memcpy (d + pos, e[i].data, e[i].size);
		pos = align_up (pos + e[i].size, 0x800);
		ccp name = leaf_name (e[i].name);
		if (strlen (name) > 5 && isdigit ((u8)name[0]) && name[4] == '_')
			strncpy ((char *)d + meta + 48 * i, name + 5, 31);
	}
	wr_le32 (d + 8 + 8 * n, (u32)meta);
	wr_le32 (d + 12 + 8 * n, n * 48);
	*out = d, *out_size = file_size;
	return ERR_OK;
}

// 3DS Camera PACK: 0x40-byte {name[0x38], u32 offset, u32 size} records, one all-zero
// terminator record, then the members on 16-byte boundaries.
static enumError pack_ctrpack (u8 **out, u64 *out_size, const nintendo_sarc_entry_t *e, uint n)
{
	if (n > 4096)
		return ERR_INVALID_DATA;
	u64 pos = align_up ((u64)(n + 1) * 0x40, 16), total = pos;
	for (uint i = 0; i < n; i++)
	{
		if (!e[i].size || strchr (e[i].name, '/') || strlen (e[i].name) >= 0x38)
			return ERR_INVALID_DATA;
		total = align_up (total + e[i].size, 16);
	}
	if (total > UINT_MAX)
		return ERR_FILE_TOO_BIG;
	u8 *d = CALLOC (1, total);
	if (!d)
		return ERR_CANT_CREATE;
	for (uint i = 0; i < n; i++)
	{
		strcpy ((char *)d + 0x40 * i, e[i].name);
		wr_le32 (d + 0x40 * i + 0x38, (u32)pos);
		wr_le32 (d + 0x40 * i + 0x3c, e[i].size);
		memcpy (d + pos, e[i].data, e[i].size);
		pos = align_up (pos + e[i].size, 16);
	}
	*out = d, *out_size = total;
	return ERR_OK;
}

// JUPITER-PCK: u32 header length (8 + 4n), u32 count, u32 sizes[n], payloads back to back.
// Members are packed in name order (EXTRACT writes file_NNN<ext>).
static enumError pack_jupiter (u8 **out, u64 *out_size, const nintendo_sarc_entry_t *e, uint n)
{
	if (!n || n > 1024)
		return ERR_INVALID_DATA;
	const u64 hdr = 8 + 4 * (u64)n;
	u64 total = hdr;
	for (uint i = 0; i < n; i++)
	{
		if (!e[i].size)
			return ERR_INVALID_DATA;
		total += e[i].size;
	}
	if (total > UINT_MAX)
		return ERR_FILE_TOO_BIG;
	u8 *d = MALLOC (total);
	if (!d)
		return ERR_CANT_CREATE;
	wr_le32 (d, (u32)hdr);
	wr_le32 (d + 4, n);
	u64 pos = hdr;
	for (uint i = 0; i < n; i++)
	{
		wr_le32 (d + 8 + 4 * i, e[i].size);
		memcpy (d + pos, e[i].data, e[i].size);
		pos += e[i].size;
	}
	*out = d, *out_size = total;
	return ERR_OK;
}

// Genki XMD bank (see lib-xmd.c): "xmd-header.bin" (everything before the first member, its offset table is rewritten) + the members
// in name order; a member (other than the last) whose size is no multiple of 0x10 is padded to 0x20 (members keep the alignment they came with).
static enumError pack_xmd (u8 **out, u64 *out_size, const nintendo_sarc_entry_t *e, uint n)
{
	const nintendo_sarc_entry_t *hdr = 0;
	uint nm = 0;
	for (uint i = 0; i < n; i++)
		if (!strcmp (leaf_name (e[i].name), "xmd-header.bin"))
		{
			if (hdr)
				return ERR_INVALID_DATA;
			hdr = e + i;
		}
		else
			nm++;
	if (!hdr || !nm || nm > 4096 || hdr->size < 16 + 4 * (u64)nm)
		return ERR_INVALID_DATA;
	u64 total = hdr->size;
	uint seen = 0;
	for (uint i = 0; i < n; i++)
		if (e + i != hdr)
			total += ++seen < nm && e[i].size % 0x10 ? align_up (e[i].size, 0x20) : e[i].size;
	if (total > UINT_MAX)
		return ERR_FILE_TOO_BIG;
	u8 *d = CALLOC (1, total);
	if (!d)
		return ERR_CANT_CREATE;
	memcpy (d, hdr->data, hdr->size);
	wr_be32 (d + 12, nm);
	u64 pos = hdr->size;
	uint k = 0;
	for (uint i = 0; i < n; i++)
	{
		if (e + i == hdr)
			continue;
		wr_be32 (d + 16 + 4 * k, (u32)pos);
		memcpy (d + pos, e[i].data, e[i].size);
		pos += ++k < nm && e[i].size % 0x10 ? align_up (e[i].size, 0x20) : e[i].size;
	}
	*out = d, *out_size = total;
	return ERR_OK;
}

static const struct
{
	ccp ext, label;
	pack_func pack;
	bool needs_xmd_header; // only sources holding xmd-header.bin (shared extensions)
} extra_formats[] = {
	{ ".afs", "AFS", pack_afs },
	{ ".pack", "CTR-PACK", pack_ctrpack },
	{ ".pck", "JUPITER-PCK", pack_jupiter },
	{ ".mdl", "XMD", pack_xmd, true },
	{ ".gsf", "XMD", pack_xmd, true },
	{ ".xmd", "XMD", pack_xmd, true },
	{ ".dat", "XMD", pack_xmd, true },
	{ ".new", "XMD", pack_xmd, true },
	{ 0 },
};

ccp create_extra_name (ccp ext)
{
	for (uint i = 0; ext && extra_formats[i].ext; i++)
		if (!strcasecmp (ext, extra_formats[i].ext))
			return extra_formats[i].label;
	return 0;
}

// Like create_extra_name(), but formats that share their extension with others only match a source folder that holds their marker file.
ccp create_extra_match (ccp ext, ccp source)
{
	for (uint i = 0; ext && extra_formats[i].ext; i++)
		if (!strcasecmp (ext, extra_formats[i].ext))
		{
			if (extra_formats[i].needs_xmd_header)
			{
				char marker[PATH_MAX];
				snprintf (marker, sizeof (marker), "%s/xmd-header.bin", source);
				struct stat st;
				if (stat (marker, &st))
					return 0;
			}
			return extra_formats[i].label;
		}
	return 0;
}

bool create_extra_dir (ccp ext, ccp source, ccp dest, enumError *err)
{
	pack_func pack = 0;
	if (!create_extra_match (ext, source))
		return false;
	for (uint i = 0; ext && extra_formats[i].ext; i++)
		if (!strcasecmp (ext, extra_formats[i].ext))
			pack = extra_formats[i].pack;
	if (!pack)
		return false;
	sarc_build_list_t list = { 0 };
	*err = collect_sarc_dir (&list, source, "");
	if (!*err && !list.used)
		*err = ERR_NOTHING_TO_DO;
	if (!*err && !testmode)
	{
		u8 *data = 0;
		u64 size = 0;
		*err = pack (&data, &size, list.entry, list.used);
		if (!*err)
		{
			File_t F;
			*err = CreateFileOpt (&F, true, dest, false, dest);
			if (F.f && fwrite (data, 1, size, F.f) != size)
				*err = FILEERROR1 (&F, ERR_WRITE_FAILED, "Writing %llu bytes failed: %s\n",
					(unsigned long long)size, dest);
			ResetFile (&F, opt_preserve);
		}
		FREE (data);
	}
	reset_sarc_build_list (&list);
	return true;
}

// "<name>.baroc|baacl|baadr.yml" -> binary (see EncodeAALYaml). `dest` is the output path.
enumError create_aal_yaml_file (ccp src, ccp dest)
{
	u8 *raw = 0;
	size_t size = 0;
	enumError err = LoadFileAlloc (src, 0, 0, &raw, &size, 0, 0, 0, false);
	if (err)
		return err;
	char *text = MALLOC (size + 1);
	if (!text)
	{
		FREE (raw);
		return ERR_OUT_OF_MEMORY;
	}
	memcpy (text, raw, size);
	text[size] = 0;
	FREE (raw);
	u8 *bin = 0;
	uint bin_size = 0;
	err = is_ext_match (src, ".csv")	 ? EncodeDAPGCsv (&bin, &bin_size, text)
		: strstr (text, "(GBIN)") ? EncodeCtrGbinYaml (&bin, &bin_size, text)
								  : EncodeAALYaml (&bin, &bin_size, text);
	FREE (text);
	if (!err && !testmode)
	{
		File_t F;
		err = CreateFileOpt (&F, true, dest, false, src);
		if (F.f && fwrite (bin, 1, bin_size, F.f) != bin_size)
			err = FILEERROR1 (&F, ERR_WRITE_FAILED, "Writing %u bytes failed: %s\n", bin_size, dest);
		ResetFile (&F, opt_preserve);
	}
	FREE (bin);
	return err;
}

// "<name>.rstb.txt" / "<name>.rsizetable.txt" -> binary (the listings written by `wszst xx`).
enumError create_rstb_text_file (ccp src, ccp dest)
{
	u8 *raw = 0, *bin = 0;
	size_t size = 0;
	uint bin_size = 0;
	enumError err = LoadFileAlloc (src, 0, 0, &raw, &size, 0, 0, 0, false);
	if (err)
		return err;
	err = size > UINT_MAX ? ERR_FILE_TOO_BIG
		: is_ext_match (src, ".rsizetable.txt") ? EncodeRESTBL_Text (&bin, &bin_size, (ccp)raw, (uint)size)
												 : EncodeRSTB_Text (&bin, &bin_size, (ccp)raw, (uint)size, true);
	FREE (raw);
	if (!err && !testmode)
	{
		File_t F;
		err = CreateFileOpt (&F, true, dest, false, src);
		if (F.f && fwrite (bin, 1, bin_size, F.f) != bin_size)
			err = FILEERROR1 (&F, ERR_WRITE_FAILED, "Writing %u bytes failed: %s\n", bin_size, dest);
		ResetFile (&F, opt_preserve);
	}
	FREE (bin);
	return err;
}

// "<name>.gen5.txt" -> Pokemon Gen 5 message archive
enumError create_gen5_text_file (ccp src, ccp dest)
{
	u8 *raw = 0, *bin = 0;
	size_t size = 0, bin_size = 0;
	enumError err = LoadFileAlloc (src, 0, 0, &raw, &size, 0, 0, 0, false);
	if (err)
		return err;
	err = EncodeGen5Text ((ccp)raw, size, &bin, &bin_size);
	FREE (raw);
	if (!err && !testmode)
	{
		File_t F;
		err = CreateFileOpt (&F, true, dest, false, src);
		if (F.f && fwrite (bin, 1, bin_size, F.f) != bin_size)
			err = FILEERROR1 (&F, ERR_WRITE_FAILED, "Writing %zu bytes failed: %s\n", bin_size, dest);
		ResetFile (&F, opt_preserve);
	}
	FREE (bin);
	return err;
}

// "<name>.gen4.txt" -> Pokemon Gen 4 message archive
enumError create_gen4_text_file (ccp src, ccp dest)
{
	u8 *raw = 0, *bin = 0;
	size_t size = 0, bin_size = 0;
	enumError err = LoadFileAlloc (src, 0, 0, &raw, &size, 0, 0, 0, false);
	if (err)
		return err;
	err = EncodeGen4Text ((ccp)raw, size, &bin, &bin_size);
	FREE (raw);
	if (!err && !testmode)
	{
		File_t F;
		err = CreateFileOpt (&F, true, dest, false, src);
		if (F.f && fwrite (bin, 1, bin_size, F.f) != bin_size)
			err = FILEERROR1 (&F, ERR_WRITE_FAILED, "Writing %zu bytes failed: %s\n", bin_size, dest);
		ResetFile (&F, opt_preserve);
	}
	FREE (bin);
	return err;
}

// "<name>.txt.decrypted.txt" -> Wii setting.txt (the text padded with NULs to 256 bytes, then encrypted)
enumError create_settingtxt_file (ccp src, ccp dest)
{
	u8 *raw = 0;
	size_t size = 0;
	enumError err = LoadFileAlloc (src, 0, 0, &raw, &size, 0, 0, 0, false);
	if (err)
		return err;
	u8 bin[256] = { 0 };
	if (size > sizeof (bin))
		err = ERROR0 (ERR_INVALID_DATA, "setting.txt text is %zu bytes, the file holds 256\n", size);
	else
	{
		memcpy (bin, raw, size);
		u32 key = 0x73b5dbfa;
		for (size_t i = 0; i < sizeof (bin); i++)
		{
			bin[i] ^= (u8)key;
			key = key << 1 | key >> 31;
		}
	}
	FREE (raw);
	if (!err && !testmode)
	{
		File_t F;
		err = CreateFileOpt (&F, true, dest, false, src);
		if (F.f && fwrite (bin, 1, sizeof (bin), F.f) != sizeof (bin))
			err = FILEERROR1 (&F, ERR_WRITE_FAILED, "Writing %zu bytes failed: %s\n", sizeof (bin), dest);
		ResetFile (&F, opt_preserve);
	}
	return err;
}
