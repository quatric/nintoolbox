#ifndef LIB_FSPACK_H
#define LIB_FSPACK_H

#include "file-type.h"
#include "dclib-types.h"

// Nintendo DS "FileSystemPacked" archive (data/FileSystem.pak; American Girl -
// Julie Finds a Way). No magic. All fields are little-endian:
//
//   u32 count;
//   struct { u32 path_hash; u32 offset; u32 size; u32 bank_count; } [count];
//
// path_hash is the CRC-32 of the lower-case path with '\' separators (for
// example "scripts\main.lua"). A block at 'offset' starts with bank_count
// absolute end offsets, followed by the banks. Each bank is
//
//   u32 mode; u32 len; u8 data[];   // data ends at the bank's end offset
//
// mode 0 stores len bytes (padded to 4); mode 1 holds a compressed stream
// that decodes to exactly len bytes (FsPackDecodeBank). Every bank except the
// last one decodes to 0x2000 bytes, so bank_count == ceil(size / 0x2000).

// Magic-less structural check: the header table, the block sizes and the
// first bank header must all be consistent with the file.
bool IsFsPack (const u8 *data, uint data_size, u64 file_size);

// Decodes one mode-1 bank. Returns true when the stream ends cleanly and
// produces exactly dst_size bytes.
bool FsPackDecodeBank (const u8 *src, uint src_size, u8 *dst, uint dst_size);

#endif // LIB_FSPACK_H
