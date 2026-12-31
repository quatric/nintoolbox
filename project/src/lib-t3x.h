#ifndef SZS_LIB_T3X_H
#define SZS_LIB_T3X_H 1

#include "lib-std.h"

// Tex3DS texture (.t3x), as written by devkitPro's tex3ds and read by
// citro2d/citro3d. There is no magic number, so ScanT3X() validates the whole
// header and the compression stream size instead.

#define T3X_MAX_SUB 4096

typedef struct t3x_sub_t
{
	u16 width, height;
	u16 left, top, right, bottom; // UV coordinates, 1024 == 1.0
} t3x_sub_t;

typedef struct t3x_t
{
	uint n_sub;
	uint width, height; // full texture size
	uint format; // GPU_TEXCOLOR, 0..13
	uint mipmaps; // levels beyond the base level
	bool is_cube;

	const u8 *sub_data; // n_sub entries of 12 bytes
	const u8 *comp; // compression header + stream
	uint comp_size;
	uint face_size; // bytes of one face, all mip levels
	uint raw_size; // bytes of all faces
} t3x_t;

enumError ScanT3X (t3x_t *t3x, const u8 *data, uint size);
void GetT3XSub (const t3x_t *t3x, uint index, t3x_sub_t *sub);
enumError DecompressT3X (u8 **dest, const t3x_t *t3x); // t3x->raw_size bytes
enumError DecodeT3XFace_RGBA (u8 **dest, const t3x_t *t3x, const u8 *raw, uint face);
u8 *CropT3XSub_RGBA (const t3x_t *t3x, const u8 *rgba, const t3x_sub_t *sub);

#endif
