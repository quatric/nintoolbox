#include "lib-t3x.h"
#include "lib-ctpk.h"
#include "lib-lz10.h"
#include "lib-huff.h"

///////////////////////////////////////////////////////////////////////////////

static uint t3x_bits (uint format)
{
	static const u8 bits[] = { 32, 24, 16, 16, 16, 16, 16, 8, 8, 8, 4, 4, 4, 8 };
	return format < sizeof (bits) ? bits[format] : 0;
}

enumError ScanT3X (t3x_t *t3x, const u8 *data, uint size)
{
	memset (t3x, 0, sizeof (*t3x));
	if (!data || size < 5 + 12 + 4)
		return ERR_INVALID_DATA;

	t3x->n_sub = rd_le16 (data);
	const u8 param = data[2];
	t3x->width = 8u << (param & 7);
	t3x->height = 8u << (param >> 3 & 7);
	t3x->is_cube = (param & 0x40) != 0;
	t3x->format = data[3];
	t3x->mipmaps = data[4];

	const uint bits = t3x_bits (t3x->format);
	if (!t3x->n_sub || t3x->n_sub > T3X_MAX_SUB || (param & 0x80) || !bits || t3x->width > 1024
		|| t3x->height > 1024)
		return ERR_INVALID_DATA;

	const uint head = 5 + 12 * t3x->n_sub;
	if (head + 4 > size)
		return ERR_INVALID_DATA;
	t3x->sub_data = data + 5;
	t3x->comp = data + head;
	t3x->comp_size = size - head;

	for (uint i = 0; i < t3x->n_sub; i++)
	{
		t3x_sub_t s;
		GetT3XSub (t3x, i, &s);
		if (!s.width || !s.height || s.width > 1024 || s.height > 1024 || s.left > 1024
			|| s.top > 1024 || s.right > 1024 || s.bottom > 1024)
			return ERR_INVALID_DATA;
	}

	uint w = t3x->width, h = t3x->height;
	for (uint level = 0; level <= t3x->mipmaps; level++, w >>= 1, h >>= 1)
	{
		if (w < 8 || h < 8)
			return ERR_INVALID_DATA;
		t3x->face_size += w * h * bits / 8;
	}
	t3x->raw_size = t3x->face_size * (t3x->is_cube ? 6 : 1);

	const u8 type = t3x->comp[0];
	const uint len = t3x->comp[1] | t3x->comp[2] << 8 | t3x->comp[3] << 16;
	if (len != t3x->raw_size)
		return ERR_INVALID_DATA;
	if (type != 0x00 && type != 0x10 && type != 0x11 && type != 0x24 && type != 0x28
		&& type != 0x30)
		return ERR_INVALID_DATA;
	if (type == 0x00 && t3x->comp_size - 4 < len)
		return ERR_INVALID_DATA;
	return ERR_OK;
}

void GetT3XSub (const t3x_t *t3x, uint index, t3x_sub_t *sub)
{
	const u8 *p = t3x->sub_data + 12 * index;
	sub->width = rd_le16 (p);
	sub->height = rd_le16 (p + 2);
	sub->left = rd_le16 (p + 4);
	sub->top = rd_le16 (p + 6);
	sub->right = rd_le16 (p + 8);
	sub->bottom = rd_le16 (p + 10);
}

///////////////////////////////////////////////////////////////////////////////

// GBA/NDS BIOS style run length encoding.
static enumError t3x_unrle (u8 *dest, uint dest_size, const u8 *src, uint src_size)
{
	uint in = 4, out = 0;
	while (out < dest_size)
	{
		if (in >= src_size)
			return ERR_INVALID_DATA;
		const u8 flag = src[in++];
		uint len = flag & 0x7f;
		if (flag & 0x80)
		{
			len += 3;
			if (in >= src_size || len > dest_size - out)
				return ERR_INVALID_DATA;
			memset (dest + out, src[in++], len);
		}
		else
		{
			len += 1;
			if (len > src_size - in || len > dest_size - out)
				return ERR_INVALID_DATA;
			memcpy (dest + out, src + in, len);
			in += len;
		}
		out += len;
	}
	return ERR_OK;
}

enumError DecompressT3X (u8 **dest, const t3x_t *t3x)
{
	*dest = 0;
	const u8 type = t3x->comp[0];
	u8 *out = 0;
	uint out_size = 0;
	enumError err = ERR_OK;

	if (type == 0x00)
	{
		out = MEMDUP (t3x->comp + 4, t3x->raw_size);
		out_size = t3x->raw_size;
	}
	else if (type == 0x10 || type == 0x11)
		err = DecodeLZ10LZ11 (&out, &out_size, t3x->comp, t3x->comp_size);
	else if (type == 0x24 || type == 0x28)
		err = DecodeNintendoHuff (&out, &out_size, t3x->comp, t3x->comp_size);
	else
	{
		out = MALLOC (t3x->raw_size);
		out_size = t3x->raw_size;
		err = t3x_unrle (out, out_size, t3x->comp, t3x->comp_size);
	}

	if (!err && out_size != t3x->raw_size)
		err = ERR_INVALID_DATA;
	if (err)
	{
		FREE (out);
		return err;
	}
	*dest = out;
	return ERR_OK;
}

///////////////////////////////////////////////////////////////////////////////

enumError DecodeT3XFace_RGBA (u8 **dest, const t3x_t *t3x, const u8 *raw, uint face)
{
	if (face >= (t3x->is_cube ? 6u : 1u))
		return ERR_INVALID_DATA;
	uint w, h;
	enumError err = DecodePicaTexture (dest, &w, &h, raw + face * t3x->face_size, t3x->width,
		t3x->height, t3x->format, t3x->face_size);
	if (err)
		return err;

	// The GPU stores multi byte texels little endian (RGBA8 is A,B,G,R in
	// memory), while DecodePicaTexture() takes the bytes in file order.
	for (u8 *p = *dest, *end = p + (size_t)w * h * 4; p < end; p += 4)
	{
		u8 t;
		switch (t3x->format)
		{
			case 0: // RGBA8
				t = p[0], p[0] = p[3], p[3] = t;
				t = p[1], p[1] = p[2], p[2] = t;
				break;
			case 1: // RGB8
				t = p[0], p[0] = p[2], p[2] = t;
				break;
			case 5: // LA8
			case 9: // LA4
				t = p[0], p[0] = p[1] = p[2] = p[3], p[3] = t;
				break;
			case 6: // HILO8
				t = p[0], p[0] = p[1], p[1] = t;
				break;
		}
	}
	return ERR_OK;
}

// Copy one sub texture out of the sheet. UV v=1 is the first row. A sub texture
// with top < bottom is stored rotated, so its axes are swapped.
u8 *CropT3XSub_RGBA (const t3x_t *t3x, const u8 *rgba, const t3x_sub_t *sub)
{
	const bool rotated = sub->top < sub->bottom;
	const uint W = t3x->width, H = t3x->height;
	u8 *out = MALLOC ((size_t)sub->width * sub->height * 4);
	for (uint j = 0; j < sub->height; j++)
		for (uint i = 0; i < sub->width; i++)
		{
			const double fx = (i + 0.5) / sub->width, fy = (j + 0.5) / sub->height;
			const double u = rotated ? sub->bottom + (sub->top - sub->bottom) * fy
									 : sub->left + (sub->right - sub->left) * fx;
			const double v = rotated ? sub->left + (sub->right - sub->left) * fx
									 : sub->top + (sub->bottom - sub->top) * fy;
			int x = (int)(u * W / 1024), y = (int)((1024 - v) * H / 1024);
			x = x < 0 ? 0 : x >= (int)W ? (int)W - 1 : x;
			y = y < 0 ? 0 : y >= (int)H ? (int)H - 1 : y;
			memcpy (out + 4 * (j * sub->width + i), rgba + 4 * (y * W + x), 4);
		}
	return out;
}
