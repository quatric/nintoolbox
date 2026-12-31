#include "lib-std.h"
#include "lib-ctpk.h"
#include "lib-flim.h"
#include "lib-archive-util.h"
#include "lib-image.h"
#include <string.h>
#include <errno.h>
#include <stdio.h>

// A second, differently-ordered 8x8 Z-order swizzle used only by
// create_ctpk_dir()'s encoder below; kept distinct from morton8() (used by
// the decoders above) rather than assuming they're interchangeable.
static inline uint morton8_swz (uint x, uint y)
{
	return (x & 1) | ((y & 1) << 1) | ((x & 2) << 1) | ((y & 2) << 2) | ((x & 4) << 2)
		| ((y & 4) << 3);
}

enumError ScanCTPK (nintendo_ctpk_t *ctpk, const u8 *data, uint size)
{
	if (!ctpk || !data || size < 0x20 || memcmp (data, "CTPK", 4))
		return EINVAL;
	memset (ctpk, 0, sizeof (*ctpk));
	ctpk->data = data;
	ctpk->size = size;
	ctpk->version = rd_le16 (data + 4);
	ctpk->n_entries = rd_le16 (data + 6);
	ctpk->texture_offset = rd_le32 (data + 8);
	ctpk->texture_size = rd_le32 (data + 12);
	if (ctpk->texture_offset > size || ctpk->texture_size > size - ctpk->texture_offset)
		return EINVAL;
	if (0x20 + 0x20 * (u64)ctpk->n_entries > size)
		return EINVAL;
	return ERR_OK;
}

enumError GetCTPKEntry (const nintendo_ctpk_t *ctpk, uint index, nintendo_ctpk_entry_t *entry)
{
	if (!ctpk || !ctpk->data || index >= ctpk->n_entries || !entry)
		return EINVAL;
	memset (entry, 0, sizeof (*entry));
	const u8 *info = ctpk->data + 0x20 + 0x20 * index;
	const u32 path_off = rd_le32 (info);
	const u32 data_size = rd_le32 (info + 4);
	const u32 data_off = rd_le32 (info + 8);
	const u32 fmt = rd_le32 (info + 12);
	const u16 w = rd_le16 (info + 16);
	const u16 h = rd_le16 (info + 18);
	const u8 mip = info[20];
	const u8 type = info[21];

	if (path_off > 0 && path_off < ctpk->size)
	{
		const u8 *str = ctpk->data + path_off;
		const u8 *nul = memchr (str, 0, ctpk->size - path_off);
		if (nul)
		{
			size_t len = nul - str;
			if (len >= sizeof (entry->name))
				len = sizeof (entry->name) - 1;
			memcpy (entry->name, str, len);
			entry->name[len] = 0;
		}
	}

	const u64 abs_data_off = (u64)ctpk->texture_offset + data_off;
	if (abs_data_off > ctpk->size || data_size > ctpk->size - abs_data_off)
		return EINVAL;

	entry->width = w;
	entry->height = h;
	entry->format = fmt;
	entry->mip_level = mip ? mip : 1;
	entry->type = type;
	entry->data = ctpk->data + abs_data_off;
	entry->data_size = data_size;
	return ERR_OK;
}

enumError DecodePicaTexture (
	u8 **dest, uint *width, uint *height, const u8 *src, uint w, uint h, uint format, uint src_size)
{
	if (!dest || !width || !height || !src)
		return EINVAL;
	const uint fmt = format;
	const uint data_size = src_size;

	if (!w || !h || w > 16384 || h > 16384)
		return EINVAL;
	if ((u64)w * h > NFMT_MAX_OUTPUT / 4)
		return EINVAL;

	if (fmt == 12 || fmt == 13)
	{
		u8 *rgba = MALLOC (w * h * 4);
		if (!rgba)
			return ERR_CANT_CREATE;
		enumError err = (fmt == 13) ? decode_etc1a4_tiled (rgba, src, w, h, data_size)
									: decode_etc1_tiled (rgba, src, w, h, data_size);
		if (err)
		{
			FREE (rgba);
			return err;
		}
		*dest = rgba;
		*width = w;
		*height = h;
		return ERR_OK;
	}

	const bool nibble_fmt = (fmt == 10 || fmt == 11);
	uint bpp = 0;
	switch (fmt)
	{
		case 0:
			bpp = 4;
			break;
		case 1:
			bpp = 3;
			break;
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			bpp = 2;
			break;
		case 7:
		case 8:
		case 9:
			bpp = 1;
			break;
		case 10:
		case 11:
			bpp = 0;
			break;
		default:
			return EINVAL;
	}

	const uint tw = (w + 7) & ~7u, th = (h + 7) & ~7u;
	const u64 need = nibble_fmt ? ((u64)tw * th + 1) / 2 : (u64)tw * th * bpp;
	if (need > data_size)
		return EINVAL;

	u8 *rgba = MALLOC (w * h * 4);
	if (!rgba)
		return ERR_CANT_CREATE;

	for (uint y = 0; y < h; y++)
		for (uint x = 0; x < w; x++)
		{
			const uint pos = ((y / 8) * (tw / 8) + (x / 8)) * 64 + morton8 (x & 7, y & 7);
			u8 *d = rgba + 4 * (y * w + x);
			if (nibble_fmt)
			{
				const u8 byte = src[pos >> 1];
				const u8 nib = (pos & 1) ? (byte >> 4) : (byte & 0xF);
				const u8 v = (u8)(nib * 17);
				if (fmt == 10)
				{
					d[0] = d[1] = d[2] = v;
					d[3] = 255;
				}
				else
				{
					d[0] = d[1] = d[2] = 255;
					d[3] = v;
				}
				continue;
			}

			// Multi byte texels are little endian: the first channel of the
			// format name is in the last byte.
			const u8 *p = src + pos * bpp;
			if (fmt == 0) // RGBA8888, stored A,B,G,R
			{
				d[0] = p[3];
				d[1] = p[2];
				d[2] = p[1];
				d[3] = p[0];
			}
			else if (fmt == 1) // RGB888, stored B,G,R
			{
				d[0] = p[2];
				d[1] = p[1];
				d[2] = p[0];
				d[3] = 255;
			}
			else if (fmt == 2) // RGBA5551
			{
				const u16 c = rd_le16 (p);
				d[0] = expand5 (c >> 11);
				d[1] = expand5 (c >> 6 & 31);
				d[2] = expand5 (c >> 1 & 31);
				d[3] = (c & 1) ? 255 : 0;
			}
			else if (fmt == 3) // RGB565
			{
				const u16 c = rd_le16 (p);
				d[0] = expand5 (c >> 11);
				d[1] = (u8)(((c >> 5) & 63) * 255 / 63);
				d[2] = expand5 (c & 31);
				d[3] = 255;
			}
			else if (fmt == 4) // RGBA4444
			{
				const u16 c = rd_le16 (p);
				d[0] = (u8)(((c >> 12) & 15) * 17);
				d[1] = (u8)(((c >> 8) & 15) * 17);
				d[2] = (u8)(((c >> 4) & 15) * 17);
				d[3] = (u8)((c & 15) * 17);
			}
			else if (fmt == 5) // LA88, stored A,L
			{
				d[0] = d[1] = d[2] = p[1];
				d[3] = p[0];
			}
			else if (fmt == 6) // HILO8, stored G,R
			{
				d[0] = p[1];
				d[1] = p[0];
				d[2] = 0;
				d[3] = 255;
			}
			else if (fmt == 7) // L8
			{
				d[0] = d[1] = d[2] = p[0];
				d[3] = 255;
			}
			else if (fmt == 8) // A8
			{
				d[0] = d[1] = d[2] = 255;
				d[3] = p[0];
			}
			else if (fmt == 9) // LA44, luminance in the high nibble
			{
				d[0] = d[1] = d[2] = (u8)((p[0] >> 4) * 17);
				d[3] = (u8)((p[0] & 0xF) * 17);
			}
		}

	*dest = rgba;
	*width = w;
	*height = h;
	return ERR_OK;
}

enumError DecodeCTPKTexture_RGBA (
	u8 **dest, uint *width, uint *height, const nintendo_ctpk_entry_t *entry)
{
	if (!entry)
		return EINVAL;
	return DecodePicaTexture (dest, width, height, entry->data, entry->width, entry->height,
		entry->format, entry->data_size);
}

enumError EncodeCTPK (u8 **dest, uint *dest_size, const u8 *rgba, uint width, uint height, ccp name)
{
	if (!dest || !dest_size || !rgba || !width || !height || width > 16384 || height > 16384)
		return EINVAL;

	const uint tw = (width + 7) & ~7u;
	const uint th = (height + 7) & ~7u;
	const u64 pixels = (u64)tw * th;
	if (pixels > (NFMT_MAX_OUTPUT - 0x100) / 4)
		return EFBIG;

	const uint image_size = 4 * pixels;
	u8 *tex_data = CALLOC (1, image_size);
	if (!tex_data)
		return ERR_CANT_CREATE;

	for (uint y = 0; y < height; y++)
	{
		for (uint x = 0; x < width; x++)
		{
			const uint pos = ((y / 8) * (tw / 8) + (x / 8)) * 64 + morton8 (x & 7, y & 7);
			const u8 *s = rgba + 4 * (y * width + x);
			u8 *d = tex_data + 4 * pos;
			d[0] = s[3]; // RGBA8888, stored A,B,G,R
			d[1] = s[2];
			d[2] = s[1];
			d[3] = s[0];
		}
	}

	ccp base_name = name ? strrchr (name, '/') : 0;
	base_name = base_name ? base_name + 1 : (name ? name : "tex_0.png");
	const size_t name_len = strlen (base_name) + 1;
	const uint name_area_size = (name_len + 3) & ~3u;

	const uint header_size = 0x20;
	const uint entry_size = 0x20;
	const uint texture_offset = (header_size + entry_size + name_area_size + 0x7F) & ~0x7Fu;
	const uint total_size = texture_offset + image_size;

	u8 *out = CALLOC (1, total_size);
	if (!out)
	{
		FREE (tex_data);
		return ERR_CANT_CREATE;
	}

	memcpy (out, "CTPK", 4);
	wr_le16 (out + 4, 1);
	wr_le16 (out + 6, 1);
	wr_le32 (out + 8, texture_offset);
	wr_le32 (out + 12, image_size);

	u8 *e = out + 0x20;
	wr_le32 (e + 0, 0x40);
	wr_le32 (e + 4, image_size);
	wr_le32 (e + 8, 0);
	wr_le32 (e + 12, 0);
	wr_le16 (e + 16, (u16)width);
	wr_le16 (e + 18, (u16)height);
	e[20] = 1;
	e[21] = 0;

	memcpy (out + 0x40, base_name, strlen (base_name) + 1);
	memcpy (out + texture_offset, tex_data, image_size);
	FREE (tex_data);

	*dest = out;
	*dest_size = total_size;
	return ERR_OK;
}

enumError CreateCTPK (
	u8 **dest, uint *dest_size, const nintendo_sarc_entry_t *entries, uint n_entries)
{
	if (!dest || !dest_size || !entries || !n_entries || n_entries > 0xFFFF)
		return EINVAL;

	uint names_size = 0;
	for (uint i = 0; i < n_entries; i++)
	{
		ccp name = entries[i].name ? entries[i].name : "tex";
		ccp slash = strrchr (name, '/');
		if (slash)
			name = slash + 1;
		names_size += (uint)strlen (name) + 1;
	}
	const uint header_size = 0x20;
	const uint entries_size = 0x20 * n_entries;
	const uint string_table_size = (names_size + 3) & ~3u;
	const uint texture_offset = (header_size + entries_size + string_table_size + 0x7F) & ~0x7Fu;

	uint total_tex_size = 0;
	for (uint i = 0; i < n_entries; i++)
	{
		total_tex_size += entries[i].size;
		total_tex_size = (total_tex_size + 0x7F) & ~0x7Fu;
	}

	const uint total_size = texture_offset + total_tex_size;
	u8 *out = CALLOC (1, total_size);
	if (!out)
		return ERR_CANT_CREATE;

	memcpy (out, "CTPK", 4);
	wr_le16 (out + 4, 1);
	wr_le16 (out + 6, (u16)n_entries);
	wr_le32 (out + 8, texture_offset);
	wr_le32 (out + 12, total_tex_size);

	uint str_off = header_size + entries_size;
	uint data_off = 0;

	for (uint i = 0; i < n_entries; i++)
	{
		u8 *e = out + header_size + i * 0x20;
		ccp name = entries[i].name ? entries[i].name : "tex";
		ccp slash = strrchr (name, '/');
		if (slash)
			name = slash + 1;
		size_t nlen = strlen (name);

		wr_le32 (e + 0, str_off);
		wr_le32 (e + 4, entries[i].size);
		wr_le32 (e + 8, data_off);
		wr_le32 (e + 12, 0); // format = RGBA8
		wr_le16 (e + 16, 64);
		wr_le16 (e + 18, 64);
		e[20] = 1;
		e[21] = 0;

		memcpy (out + str_off, name, nlen + 1);
		str_off += (uint)nlen + 1;

		if (entries[i].size > 0 && entries[i].data)
			memcpy (out + texture_offset + data_off, entries[i].data, entries[i].size);

		data_off += entries[i].size;
		data_off = (data_off + 0x7F) & ~0x7Fu;
	}

	*dest = out;
	*dest_size = total_size;
	return ERR_OK;
}

// See lib-ctpk.h: a CTPK entry carries at least two fields with no known
// derivation -- a per-entry counter (0x18, 0x19, ... across a whole game's
// asset database, not restartable per archive) and what look like Unix
// build timestamps circa mid-2011 (consistent with Mario Kart 7's dev
// window) at +28. Both are almost certainly the original tool's own
// bookkeeping, not something derivable from the pixel data or the archive
// itself. Rather than guess at their meaning, the extractor captures the
// entire prefix -- header, entry table, and whatever else the format
// carries between them, verbatim -- and this function replays it unchanged,
// substituting only each entry's own (also-verbatim, when untouched) pixel
// payload at the offset the prefix itself already records. That is what
// makes an unmodified retail CTPK reproduce byte for byte without this
// code ever needing to know what those fields mean.
enumError RebuildCTPKFromPrefix (u8 **dest, uint *dest_size, const u8 *prefix, uint prefix_size,
	const nintendo_sarc_entry_t *payload_entries, uint n_payload_entries)
{
	if (!dest || !dest_size || !prefix || prefix_size < 0x20 || memcmp (prefix, "CTPK", 4))
		return ERR_INVALID_DATA;

	const u32 tex_off = rd_le32 (prefix + 8);
	const u32 tex_size = rd_le32 (prefix + 12);
	const u16 n_entries = rd_le16 (prefix + 6);
	if (tex_off != prefix_size || 0x20 + (u64)0x20 * n_entries > prefix_size)
		return ERR_INVALID_DATA;

	const u64 total = (u64)tex_off + tex_size;
	if (total > UINT_MAX)
		return ERR_FILE_TOO_BIG;

	u8 *buf = CALLOC ((uint)total, 1);
	if (!buf)
		return ERR_OUT_OF_MEMORY;
	memcpy (buf, prefix, prefix_size);

	for (uint i = 0; i < n_payload_entries; i++)
	{
		ccp name = payload_entries[i].name ? leaf_name (payload_entries[i].name) : "";
		const size_t nlen = strlen (name);
		uint idx;
		if (nlen < 8 || strcmp (name + nlen - 8, ".ctpktex") || sscanf (name, "%u_", &idx) != 1
			|| idx >= n_entries)
			continue;

		const u8 *einfo = prefix + 0x20 + 0x20 * idx;
		const u32 data_size = rd_le32 (einfo + 4);
		const u32 data_off = rd_le32 (einfo + 8);
		const u32 sz = payload_entries[i].size < data_size ? payload_entries[i].size : data_size;

		if (payload_entries[i].data && (u64)tex_off + data_off + sz <= total)
			memcpy (buf + tex_off + data_off, payload_entries[i].data, sz);
	}

	*dest = buf;
	*dest_size = (uint)total;
	return ERR_OK;
}

enumError create_ctpk_dir (ccp source, ccp dest)
{
	sarc_build_list_t list = { 0 };
	enumError err = collect_sarc_dir (&list, source, "");
	if (!err && !list.used)
		err = ERR_NOTHING_TO_DO;
	if (err)
	{
		reset_sarc_build_list (&list);
		return err;
	}

	// If this tree came straight from EXTRACT (see extract_ctpk_mem in
	// create_update.inc), it carries the original prefix bytes plus each
	// entry's untouched raw payload -- rebuild byte-exact from those
	// instead of re-encoding every PNG through the lossy RGBA8-only path
	// below (which cannot reproduce a block-compressed format like the
	// ETC1A4 real CTPK archives typically use).
	const nintendo_sarc_entry_t *prefix_ent = 0;
	for (uint i = 0; i < list.used; i++)
	{
		ccp name = list.entry[i].name ? list.entry[i].name : "";
		ccp slash = strrchr (name, '/');
		if (slash)
			name = slash + 1;
		size_t nlen = strlen (name);
		if (nlen >= 16 && !strcmp (name + nlen - 16, "_ctpk_prefix.bin"))
		{
			prefix_ent = list.entry + i;
			break;
		}
	}
	if (prefix_ent)
	{
		u8 *out = 0;
		uint total_size = 0;
		err = RebuildCTPKFromPrefix (
			&out, &total_size, prefix_ent->data, prefix_ent->size, list.entry, list.used);
		if (!err && !testmode)
		{
			File_t F;
			err = CreateFileOpt (&F, true, dest, false, dest);
			if (F.f && fwrite (out, 1, total_size, F.f) != total_size)
				err = FILEERROR1 (
					&F, ERR_WRITE_FAILED, "Writing %u bytes failed: %s\n", total_size, dest);
			ResetFile (&F, opt_preserve);
		}
		FREE (out);
		reset_sarc_build_list (&list);
		return err;
	}

	typedef struct
	{
		char name[PATH_MAX];
		u8 *tex_data;
		uint data_size;
		uint width;
		uint height;
	} ctpk_item_t;

	ctpk_item_t *items = CALLOC (list.used, sizeof (ctpk_item_t));
	if (!items)
	{
		reset_sarc_build_list (&list);
		return ERR_CANT_CREATE;
	}

	for (uint i = 0; i < list.used; i++)
	{
		ccp name = list.entry[i].name ? list.entry[i].name : "tex";
		ccp slash = strrchr (name, '/');
		if (slash)
			name = slash + 1;
		snprintf (items[i].name, sizeof (items[i].name), "%s", name);

		if (list.entry[i].size >= 8 && !memcmp (list.entry[i].data, "\x89PNG\r\n\x1a\n", 8))
		{
			char full_path[PATH_MAX];
			snprintf (full_path, sizeof (full_path), "%s/%s", source, list.entry[i].name);
			Image_t img;
			if (LoadPNG (&img, true, false, full_path, 0) == ERR_OK && img.data && img.width
				&& img.height)
			{
				uint w = img.width, h = img.height;
				uint tw = (w + 7) & ~7u, th = (h + 7) & ~7u;
				uint image_size = 4 * tw * th;
				u8 *tex_data = CALLOC (1, image_size);
				if (tex_data)
				{
					const u8 *rgba = img.data;
					for (uint y = 0; y < h; y++)
						for (uint x = 0; x < w; x++)
						{
							uint pos
								= ((y / 8) * (tw / 8) + (x / 8)) * 64 + morton8_swz (x & 7, y & 7);
							const u8 *s = rgba + 4 * (y * img.xwidth + x);
							u8 *d = tex_data + 4 * pos;
							d[0] = s[3]; // stored A,B,G,R
							d[1] = s[2];
							d[2] = s[1];
							d[3] = s[0];
						}
					items[i].tex_data = tex_data;
					items[i].data_size = image_size;
					items[i].width = w;
					items[i].height = h;
				}
				ResetIMG (&img);
			}
		}
		else
		{
			items[i].tex_data = MALLOC (list.entry[i].size);
			if (items[i].tex_data)
			{
				memcpy (items[i].tex_data, list.entry[i].data, list.entry[i].size);
				items[i].data_size = list.entry[i].size;
				items[i].width = 64;
				items[i].height = 64;
			}
		}
	}

	uint names_size = 0;
	for (uint i = 0; i < list.used; i++)
		names_size += (uint)strlen (items[i].name) + 1;

	uint header_size = 0x20;
	uint entries_size = 0x20 * list.used;
	uint string_table_size = (names_size + 3) & ~3u;
	uint texture_offset = (header_size + entries_size + string_table_size + 0x7F) & ~0x7Fu;

	uint total_tex_size = 0;
	for (uint i = 0; i < list.used; i++)
	{
		total_tex_size += items[i].data_size;
		total_tex_size = (total_tex_size + 0x7F) & ~0x7Fu;
	}

	uint total_size = texture_offset + total_tex_size;
	u8 *out = CALLOC (1, total_size);
	if (!out)
	{
		for (uint i = 0; i < list.used; i++)
			FREE (items[i].tex_data);
		FREE (items);
		reset_sarc_build_list (&list);
		return ERR_CANT_CREATE;
	}

	memcpy (out, "CTPK", 4);
	wr_le16 (out + 4, 1);
	wr_le16 (out + 6, (u16)list.used);
	wr_le32 (out + 8, texture_offset);
	wr_le32 (out + 12, total_tex_size);

	uint str_off = header_size + entries_size;
	uint data_off = 0;

	for (uint i = 0; i < list.used; i++)
	{
		u8 *e = out + header_size + i * 0x20;
		size_t nlen = strlen (items[i].name);

		wr_le32 (e + 0, str_off);
		wr_le32 (e + 4, items[i].data_size);
		wr_le32 (e + 8, data_off);
		wr_le32 (e + 12, 0); // format = RGBA8
		wr_le16 (e + 16, (u16)items[i].width);
		wr_le16 (e + 18, (u16)items[i].height);
		e[20] = 1;
		e[21] = 0;

		memcpy (out + str_off, items[i].name, nlen + 1);
		str_off += (uint)nlen + 1;

		if (items[i].data_size > 0 && items[i].tex_data)
			memcpy (out + texture_offset + data_off, items[i].tex_data, items[i].data_size);

		data_off += items[i].data_size;
		data_off = (data_off + 0x7F) & ~0x7Fu;

		FREE (items[i].tex_data);
	}
	FREE (items);
	reset_sarc_build_list (&list);

	if (!testmode)
	{
		File_t F;
		err = CreateFileOpt (&F, true, dest, false, dest);
		if (F.f && fwrite (out, 1, total_size, F.f) != total_size)
			err = FILEERROR1 (
				&F, ERR_WRITE_FAILED, "Writing %u bytes failed: %s\n", total_size, dest);
		ResetFile (&F, opt_preserve);
	}
	FREE (out);
	return err;
}
