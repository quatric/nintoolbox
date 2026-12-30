// SPDX-License-Identifier: GPL-2.0+
#include "lib-zarchive.h"
#include "zstd.h"
#include <sys/stat.h>

#define ZA_BLOCK 65536u
#define ZA_FOOTER 144u
#define ZA_MAX_DEPTH 64

static u32 za_be32 (const u8 *p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
static u64 za_be64 (const u8 *p) { return (u64)za_be32 (p) << 32 | za_be32 (p + 4); }

typedef struct za_t
{
	FILE *f;
	const char *src, *dest;
	u64 data_off, data_size;
	u8 *recs, *names, *tree;
	u64 nrecs, nnames, ntree;
	u8 *blk, *cbuf;
	u64 cur; // the block in blk, ~0 = none
	uint files, budget;
	enumError err;
} za_t;

static bool za_read_at (FILE *f, u64 off, void *buf, size_t n)
{
	return !fseeko (f, (off_t)off, SEEK_SET) && fread (buf, 1, n, f) == n;
}

static bool za_footer (FILE *f, u8 *foot, u64 *size)
{
	if (fseeko (f, 0, SEEK_END))
		return false;
	const off_t end = ftello (f);
	if (end <= (off_t)ZA_FOOTER || !za_read_at (f, (u64)end - ZA_FOOTER, foot, ZA_FOOTER))
		return false;
	*size = (u64)end;
	return za_be32 (foot + 140) == 0x169f52d6 && za_be32 (foot + 136) == 0x61bf3a01 && za_be64 (foot + 128) == (u64)end;
}

bool IsZArchive (const char *path)
{
	FILE *f = fopen (path, "rb");
	if (!f)
		return false;
	u8 foot[ZA_FOOTER];
	u64 size;
	const bool ok = za_footer (f, foot, &size);
	fclose (f);
	return ok;
}

// the section at footer index i, read into a MALLOC buffer (size must be a multiple of unit)
static u8 *za_section (FILE *f, const u8 *foot, uint i, u64 total, u64 unit, u64 *count)
{
	const u64 off = za_be64 (foot + 16 * i), size = za_be64 (foot + 16 * i + 8);
	if (off > total || size > total - off || size > 0x7fffffffu || (unit && size % unit))
		return 0;
	u8 *buf = MALLOC (size ? size : 1);
	if (!buf)
		return 0;
	if (size && !za_read_at (f, off, buf, (size_t)size))
	{
		FREE (buf);
		return 0;
	}
	*count = unit ? size / unit : size;
	return buf;
}

static bool za_load_block (za_t *z, u64 idx)
{
	if (z->cur == idx)
		return true;
	z->cur = ~(u64)0;
	if (idx / 16 >= z->nrecs)
		return false;
	const u8 *rec = z->recs + 40 * (idx / 16);
	const uint sub = (uint)(idx % 16);
	u64 off = za_be64 (rec);
	for (uint i = 0; i < sub; i++)
		off += (u64)(rec[8 + 2 * i] << 8 | rec[9 + 2 * i]) + 1;
	const uint csize = (uint)(rec[8 + 2 * sub] << 8 | rec[9 + 2 * sub]) + 1;
	if (off > z->data_size || csize > z->data_size - off)
		return false;
	if (csize == ZA_BLOCK)
	{
		if (!za_read_at (z->f, z->data_off + off, z->blk, ZA_BLOCK))
			return false;
	}
	else
	{
		if (!za_read_at (z->f, z->data_off + off, z->cbuf, csize) || ZSTD_decompress (z->blk, ZA_BLOCK, z->cbuf, csize) != ZA_BLOCK)
			return false;
	}
	z->cur = idx;
	return true;
}

// name at the offset into the name table; false when it is not a plain file name
static bool za_name (const za_t *z, u32 off, char *out, size_t cap)
{
	if (off >= z->nnames)
		return false;
	u32 len = z->names[off] & 0x7f, p = off + 1;
	if (z->names[off] & 0x80)
	{
		if (off + 1 >= z->nnames)
			return false;
		len |= (u32)z->names[off + 1] << 7;
		p = off + 2;
	}
	if (!len || len >= cap || p + len > z->nnames)
		return false;
	memcpy (out, z->names + p, len);
	out[len] = 0;
	if (!strcmp (out, ".") || !strcmp (out, ".."))
		return false;
	for (u32 i = 0; i < len; i++)
		if (out[i] == '/' || out[i] == '\\' || out[i] == ':' || !(u8)out[i])
			return false;
	return true;
}

static enumError za_write_file (za_t *z, const char *rel, u64 off, u64 size)
{
	char path[PATH_MAX];
	snprintf (path, sizeof (path), "%s/%s", z->dest, rel);
	File_t F;
	enumError err = CreateFileOpt (&F, true, path, false, z->src);
	if (err)
		return err;
	while (size && !err)
	{
		const u64 idx = off / ZA_BLOCK;
		const uint bo = (uint)(off % ZA_BLOCK);
		const uint n = size < ZA_BLOCK - bo ? (uint)size : ZA_BLOCK - bo;
		if (!za_load_block (z, idx))
			err = ERROR0 (ERR_INVALID_DATA, "ZArchive: can't read block %llu of %s\n", (unsigned long long)idx, rel);
		else if (fwrite (z->blk + bo, 1, n, F.f) != n)
			err = FILEERROR1 (&F, ERR_WRITE_FAILED, "Writing %u bytes failed: %s\n", n, path);
		off += n;
		size -= n;
	}
	ResetFile (&F, opt_preserve);
	z->files++;
	return err;
}

static void za_dir (za_t *z, u64 dir, const char *rel, uint depth)
{
	const u8 *d = z->tree + 16 * dir;
	const u64 first = za_be32 (d + 4), count = za_be32 (d + 8);
	if (depth > ZA_MAX_DEPTH || first >= z->ntree || count > z->ntree - first)
	{
		if (!z->err)
			z->err = ERROR0 (ERR_INVALID_DATA, "ZArchive: bad directory entry at %s\n", rel);
		return;
	}
	for (u64 i = first; i < first + count && !z->err; i++)
	{
		const u8 *e = z->tree + 16 * i;
		const u32 nm = za_be32 (e);
		char name[256], path[PATH_MAX];
		if (!za_name (z, nm & 0x7fffffff, name, sizeof (name)) || !z->budget)
		{
			z->err = ERROR0 (ERR_INVALID_DATA, "ZArchive: bad name in %s\n", rel);
			return;
		}
		z->budget--;
		snprintf (path, sizeof (path), "%s%s%s", rel, *rel ? "/" : "", name);
		if (nm & 0x80000000)
		{
			const u32 hi = za_be32 (e + 12);
			const u64 off = (u64)za_be32 (e + 4) | (u64)(hi & 0xffff) << 32;
			const u64 size = (u64)za_be32 (e + 8) | (u64)(hi >> 16) << 32;
			if (size && (off > (z->nrecs * 16 * (u64)ZA_BLOCK) || size > z->nrecs * 16 * (u64)ZA_BLOCK - off))
				z->err = ERROR0 (ERR_INVALID_DATA, "ZArchive: %s lies outside the data\n", path);
			else
				z->err = za_write_file (z, path, off, size);
		}
		else
			za_dir (z, i, path, depth + 1);
	}
}

enumError ExtractZArchive (const char *path, const char *dest, uint *files)
{
	za_t z = { 0 };
	*files = 0;
	z.f = fopen (path, "rb");
	if (!z.f)
		return ERR_CANT_OPEN;
	u8 foot[ZA_FOOTER];
	u64 total, nr = 0, nn = 0, nt = 0;
	enumError err = ERR_INVALID_DATA;
	if (za_footer (z.f, foot, &total))
	{
		z.recs = za_section (z.f, foot, 1, total, 40, &nr);
		z.names = za_section (z.f, foot, 2, total, 0, &nn);
		z.tree = za_section (z.f, foot, 3, total, 16, &nt);
		z.data_off = za_be64 (foot), z.data_size = za_be64 (foot + 8);
		z.blk = MALLOC (ZA_BLOCK);
		z.cbuf = MALLOC (ZA_BLOCK);
		if (z.recs && z.names && z.tree && z.blk && z.cbuf && nr && nt && z.data_off <= total && z.data_size <= total - z.data_off
			&& !(za_be32 (z.tree) & 0x80000000))
		{
			z.src = path, z.dest = dest;
			z.nrecs = nr, z.nnames = nn, z.ntree = nt;
			z.cur = ~(u64)0;
			z.budget = 0x1000000;
			za_dir (&z, 0, "", 0);
			err = z.err;
			*files = z.files;
		}
		else
			err = ERROR0 (ERR_INVALID_DATA, "ZArchive: damaged tables\n");
	}
	FREE (z.recs);
	FREE (z.names);
	FREE (z.tree);
	FREE (z.blk);
	FREE (z.cbuf);
	fclose (z.f);
	return err;
}
