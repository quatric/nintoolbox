// SPDX-License-Identifier: GPL-2.0+
#ifndef SZS_LIB_GEN4TEXT_H
#define SZS_LIB_GEN4TEXT_H 1

#include "lib-std.h"

// Pokemon Diamond / Pearl / Platinum / HeartGold / SoulSilver message banks (the members of msg.narc, pl_msg.narc,
// the "msgdata" archives) - the format of the "thenewpoketext" / "poketext" tools.
//
//   u16 entries, u16 seed, entries x {u32 offset, u32 length in characters} (both XORed with
//   key2 = (key1 * (i + 1)) & 0xFFFF in both halves, key1 = (seed * 0x2FD) & 0xFFFF), then the strings back to back
//   (UTF-16 style codes of the Gen IV character set, each ends with 0xFFFF). String i is XORed with a key that starts
//   at (0x91BD3 * (i + 1)) & 0xFFFF and grows by 0x493D after every character.
//   A string that starts with 0xF100 is compressed: its words (without the first and the 0xFFFF) carry 15 bits each,
//   cut into 9 bit characters, the last word is padded with 1 bits.
//
// The text dump starts with "#gen4text seed=XXXX" and has one "<entry>[:c]<TAB><text>" line per string ("c" = stored
// compressed). Characters are written as UTF-8 (Gen IV table of the pret/pokediamond project), 0xE000 / 0x25BC /
// 0x25BD as \n / \r / \f, a variable (0xFFFE, command, argument count, arguments) as {@CCCC} or {@CCCC:AAAA,BBBB}, and
// any other code as \uXXXX (the backslash and '{' too, as \u005c and \u007b).

// A file that is a bank: the table is tight, every string ends in 0xFFFF and the file ends with the last string.
bool IsGen4Text (const u8 *data, size_t size);
enumError DecodeGen4Text (const u8 *data, size_t size, char **text, size_t *text_size);
enumError EncodeGen4Text (const char *text, size_t text_size, u8 **bin, size_t *bin_size);

#endif // SZS_LIB_GEN4TEXT_H
