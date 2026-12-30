// SPDX-License-Identifier: GPL-2.0+
#ifndef SZS_LIB_ZARCHIVE_H
#define SZS_LIB_ZARCHIVE_H 1

#include "lib-std.h"

// ZArchive (Exzap's archive format; ".wua" Wii U Archive files of Cemu, ".zar"). All numbers are big-endian.
//
//   file = compressed data | offset records | name table | file tree | meta directory | meta data | footer
//   footer (144 bytes): 6 x {u64 offset, u64 size} (the sections in the order above), u8 hash[32], u64 file size,
//                       u32 version 0x61BF3A01, u32 magic 0x169F52D6
//   data: 64 KiB blocks, each a zstd frame of exactly 64 KiB or, when it did not shrink, stored (compressed size 64 KiB).
//         offset record = {u64 base offset, u16 size - 1 [16]} covers 16 blocks.
//   names: {u8 length (+ u8 when bit 7 is set: length = (b0 & 0x7F) | b1 << 7), chars}
//   tree: 16 byte entries, entry 0 is the root directory. {u32 name offset | bit 31 = file, ...}: a file has
//         {u32 offset low, u32 size low, u32 (size >> 32) << 16 | offset >> 32}, a directory {u32 first entry, u32 count, u32 0}.

// The footer says this is a ZArchive.
bool IsZArchive (const char *path);

// Writes the files below <dest> (created as needed); *files gets their number.
enumError ExtractZArchive (const char *path, const char *dest, uint *files);

#endif // SZS_LIB_ZARCHIVE_H
