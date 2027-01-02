# DS game-specific format notes

Layouts worked out from retail samples. All values are little endian.

## NTTX (`.5tx`)

Seen in *Moto eXtreme* (114 files); the magic occurs in 38 titles.

```
0x00 char[4] "NTTX"
0x04 u16     0xFEFF byte order mark (bytes FF FE)
0x06 u16     version 0x0100
0x08 u32     file size
0x0C u16     header size 0x10
0x0E u16     block count (2)
```

Blocks are `char[4] tag, u32 size` (the size includes these 8 bytes).

`PALT`: `u32 count`, then `count` BGR555 colours.

`IMGE`:

| offset | type | meaning |
| --- | --- | --- |
| 0 | u8 | DS texture format: 1 A3I5, 2 4 colour, 3 16 colour, 4 256 colour, 5 4x4 compressed, 6 A5I3, 7 direct |
| 1 | u8 | log2(storage width) - 3 |
| 2 | u8 | log2(storage height) - 3 |
| 3 | u8 | colour 0 is transparent |
| 4 | u16 | visible width |
| 6 | u16 | visible height (can be less than the storage height) |
| 8 | u32 | texel data size |
| 12 | | texels, one storage width per row |

Not seen: format 5, whose palette index data has no known place in this layout.

## TXTB (`.textbin`)

String tables in 31 titles, for example *99 Bullets* (`strings_EN.textbin`).

```
0x00 char[4] "TXTB"
0x04 u32     size of the string blob
0x08 u8[]    NUL terminated UTF-8 strings (may be padded with extra NULs)
     char[4] "OFFT"
     u32     size of the offset table
     u32[]   blob offsets of strings 1, 2, ... (string 0 starts at offset 0)
```

## NCOB cells (`.nce`)

NITRO-CHARACTER cell files, in 82 titles (for example *10 Second Run*). Same header and block layout as NTTX, magic `NCOB`. Blocks: `CELL CNUM CHAR GRP  ANIM ACTL MODE LABL CMNT CCMT ECMT FCMT CLBL EXTR LINK`.

`CELL`: `u32 cells`, then for each cell `u32 objects` followed by 20 bytes per object:

| offset | type | meaning |
| --- | --- | --- |
| 0 | s16, s16 | x, y of the top left corner |
| 4 | u8[4] | 0, 0, horizontal flip, vertical flip |
| 8 | u32 | 0 |
| 12 | u8 | OBJ shape (0 square, 1 wide, 2 tall) |
| 13 | u8 | OBJ size (0..3, as in OAM) |
| 14 | u8 | 0 |
| 15 | u8 | palette bank |
| 16 | u32 | first tile, 32 byte units |

`CHAR`: `u32 1, u32 size`, 4 bit tiles, 1D mapping. The palette is the sibling `.ncl`; `LINK` names the source `.ncg`. `wszst xx` draws all cells into `<name>.nce.png`, eight per row. The horizontal/vertical flip order is inferred from OAM order. `ANIM` is not decoded.

## VTIX (`.tix`)

Textures in 20 titles, for example *Imagine: Fashion Model* and *Ener-G: Horse Riders*.

| offset | type | meaning |
| --- | --- | --- |
| 0x00 | char[4] | "VTIX" |
| 0x04 | u8[4] | version, `01 01` or `02 01` |
| 0x08 | u32, u32 | width, height |
| 0x10 | u32 | bits per pixel: 4, 8 or 32 |
| 0x14 | u32 | format: 1 direct, 2 paletted |
| 0x18 | u32 | texel data size |
| 0x1C | u32 | palette size (0 for direct) |
| 0x20 | u32[2] | runtime pointers |
| 0x28 | | texels, then the BGR555 palette |

4 bit texels are low nibble first; 32 bit texels are R, G, B, A (alpha is often 0 everywhere and is then ignored). Hair and similar textures use palette colour 0 as a key, but the file has no flag for it.

## NTPL (`.5pl`)

Palettes in 38 titles, for example *Mario vs. Donkey Kong: Minis March Again!*. NTTX header with magic `NTPL` and one `PALT` block: `u32 count` followed by `count` BGR555 colours. Written as NCLR.

## WSND (`.wsnd`)

Sound effects in 17 titles, for example *Monster Buster Club*.

| offset | type | meaning |
| --- | --- | --- |
| 0x00 | char[4] | "WSND" |
| 0x04 | u32 | sample rate |
| 0x08 | u32 | channels |
| 0x0C | u32 | data size |
| 0x10 | s8[] | signed 8 bit PCM |

## SKYF (`.sft`)

Bitmap fonts in 9 titles, for example *Wiffle Ball*.

```
0x00 char[4] "SKYF"
0x04 u32     glyph count n
0x08 u32[n]  glyph offsets
     u32     unknown
     u16     palette size, u16 unknown
     u16[]   BGR555 palette (colour 0 transparent)
```

Glyph: 40 byte header, then 8 bit pixels. Header: `u32` character, `u32` advance, `s32` -1, `u32` unknown, `u16` storage width and height, `u16[2]` unknown, `u32` pixel size, `u32` 0, `u16` width, `u16` height, `u16[2]` unknown.

## FARC (`.bin`)

Archives in *Motto! Shunkan Jump Kentei* and other titles.

| offset | type | meaning |
| --- | --- | --- |
| 0x00 | char[4] | "FARC" |
| 0x04 | u32 | version 2 |
| 0x08 | u16, u16 | 1, file count |
| 0x0C | u32 | unpacked data size |
| 0x10 | u32 | 0x20 |
| 0x14 | u32 | data offset |
| 0x18 | u32 | name table size (the table ends at the data offset) |
| 0x1C | 12 bytes per file | offset and size in the unpacked data, name offset |

The data is one LZ10/LZ11 stream when it starts with that header and the size matches; files are aligned to 0x20.

## ST10 (`.bin`)

String tables in *Mario vs. Donkey Kong: Minis March Again!*: `"ST10"`, `u32` hash, `u32` string count, the encoding name (`Unicode (UTF-8)`) and a language code, then from 0x20 one 16 byte entry per string (`u32` key hash, `u32` offset, `u32` offset again, `u16` length, `u16` length again) and the text.

## NGR1 (`.ngr`)

Sprites in *Mystery Quest: Curse of the Ancient Spirits* and other titles (51 in all) (the other `.ngr` files, `LMPK`/`LMP2`, are a different format).

| offset | type | meaning |
| --- | --- | --- |
| 0x00 | char[4] | "NGR1" |
| 0x04 | u32, u32 | pixel data offset and size |
| 0x0C | u32, u32 | unknown, 0 |
| 0x14 | u32, u32 | palette offset and size (BGR555) |
| 0x1C | u32, u32 | piece table offset and size |
| 0x24 | u16, u16 | image width and height |

The piece table has one 12 byte entry per hardware sprite: `s16` x, `s16` y, `u16` width, `u16` height, `u32` offset into the pixel data. Each piece is 8 bit 8x8 tiles, row by row; colour 0 is transparent.

## D2FP (`.apl`)

Playfields of the engine behind *Combat of Giants*, *Surf's Up* and others (the older form of `VNFP`).

`"D2FP"`, `u32` flags, `u32` path length, path of the `.atk` (TKLT) tile set (backslashes or slashes), then records. Each record has a 17 byte head `{u8 1, u16 width, u16 height (tiles), u8[3] 0, u8 0x10, u8 0, u8 1, u8 1, u8 0, u32 stream size}` followed by the stream: Nintendo 8 bit Huffman (`0x28`) around an LZ10 stream of `width * height` `u16` map entries (tile | 0x400 h-flip | 0x800 v-flip | palette << 12; tile 0 blank, tile n is tile set entry n - 1).

## TNOF fonts (`.font` or no extension)

| offset | type | meaning |
| --- | --- | --- |
| 0x00 | char[4] | "TNOF" |
| 0x04 | u32 | bits per pixel, 1 or 4 |
| 0x08 | u16 | height (up to 16) |
| 0x0A | u16 | glyph data size |
| 0x0C | u8[256] | glyph widths |
| 0x10C | u16[256] | glyph offsets into the data |
| 0x30C | | glyphs |

A glyph is `width` columns from the left, each `2 * bpp` bytes (16 pixels), top pixel in the low bits; value 0 is transparent.

## 0GSM (`.msg`)

String tables in 11 titles, for example *Princess Isabella: A Witch's Curse*.

`"0GSM"`, `u32` row count, two `u32` of unknown meaning, `u32` cell count for each row, one `u32` file offset per cell (all rows in order), then NUL terminated strings.

## SAF0 (`.saf`) and LZP2

Archives of Nitro 2D graphics in the *Cooking Mama* / *Gardening Mama* series.

`"SAF0"`, `u32` version 4, `u32` size, `u32` file count, then 32 bytes per file: `u32` name hash, `u32` data offset, `u32` stored size, `u32` unpacked size, `u32` name offset (from the end of the entry table), 12 bytes of junk. Then the NUL terminated names and the data.

Data that starts with `LZP2` is compressed (worked out from the decompressor in the *Gardening Mama* ARM9 binary):

| offset | type | meaning |
| --- | --- | --- |
| 0 | char[4] | "LZP2" |
| 4 | u8 | flags: 1 adds 16 header bytes, 2 adds 4 |
| 5 | u8 | distance table entries n |
| 6 | u16 | unknown (1) |
| 8 | u32 | packed size |
| 12 | u32 | unpacked size |
| 16 | u16[n] | distance table |

The stream is a series of little endian `u16` control words used from bit 15 down; a 0 bit copies one literal byte. A 1 bit is a match starting with byte `b`:

| b | distance | length |
| --- | --- | --- |
| 0x00-0x7F | table[b & 31] | (b >> 5) + 2 |
| 0x80-0xEF, next byte c | ((b & 15) << 8 \| c) + 1 | ((b >> 4) & 7) + 3 |
| 0xF0-0xFF, next byte c | table[c & 31] | (c >> 5 \| (b & 15) << 3) + 10 |

`FF FF` ends the stream.

## LXET / TXET / TTLP textures

Artificial Mind & Movement's engine (*Surf's Up*, *BFF TV* and others, 66 titles with `TXET`). Files have no extension and paths are relative to the data folder.

`LXET`: `"LXET"`, `u32` size, texels, then `u8` DS texture format, `u8[3]` 0, `u16` width, `u16` height. The older games append `u32` length and the palette path.

`TXET` (later games): `"TXET"`, `u32` length, texel path, `u32` length, palette path, `u8[2]` 0, `u8` format, `u8` flags (0x20: colour 0 transparent).

`TTLP`: `"TTLP"`, `u32` size, BGR555 colours.

## SERQ (`.quo`) and SDRW (`.dic`)

Latin-1 text of the *Mi Experto en ...* series (30 titles).

`SERQ`: `"SERQ"`, `u16` text size, `u16` record count, then per record `u16` id and the NUL padded text.

`SDRW`: `"SDRW"`, `u16` unknown, then 680 byte records: flags at 0, word at 8 (16 bytes), texts at 24 (200 bytes), 224 (256) and 480 (200).

## `BMP ` bitmaps

Full screens of the same engine (bytes `20 50 4D 42`, 120 titles): `" PMB"`, `u32` stream size, an LZ10 stream of 256 x 192 8 bit pixels, `u32` length, `TTLP` palette path.

## HSEM and MOEG meshes

Meshes of the `LXET` engine (81 titles). `HSEM`: `"HSEM"`, `u8` part count, then per part `u32` length and `3d/geometry/...` path, `u32` length and `3d/texture/...` path (length 0 for none) and material bytes whose fourth byte has 0x20 set when texture colour 0 is transparent. `MOEG`: `"MOEG"`, `u32` size, then a standard DS GX display list (texture coordinates in texels). Written as GLB. Positions are not rescaled; the skinned `HSMS` meshes of the later games are not decoded.

## NNSG3d animations without a model

`BTP0` (`PAT0`) and `BVA0` (`VIS0`) files are written as JSON: texture/palette swap keys `{u16 frame, u8 texture, u8 palette}` per material, and one visibility bit per frame and node (bit `frame * nodes + node`). A `BCA0` joint animation is written as GLB with an unparented placeholder skeleton carrying its tracks.

## SPA particle textures

NITRO-System `SPL` archives (bytes `" APS"`): header `" APS"`, version, `u16` emitters, `u16` textures, `u32`, `u32` emitter bytes, `u32` texture bytes, `u32` texture offset. Texture: `" TPS"`, `u32` param (bits 0-3 format, 4-7 and 8-11 log2(size/8), 16 colour 0 transparent), `u32` texel bytes, `u32` palette offset, `u32` palette bytes, 2 x `u32`, `u32` record size; texels at +32. Emitter parameters are not converted.

## GNAL localisation tables

`"GNAL"`, `u32` entries, per entry `u32` id, `u32` string count, then `u32` length and text per string. Written as TSV.

## Level-5 wrapper and graphics

Professor Layton games: `u32` method (1 RLE, 2 LZ10, 3 Huffman 4 bit, 4 Huffman 8 bit), then a Nintendo compressed stream. Background: `u32` colour count, BGR555 palette, `u32` tile count, 64 byte tiles, `u16` width and height in tiles, `u16` map (bits 10/11 flip). Animation: `u16` image count, `u16` depth (3 = 4 bit, 4 = 8 bit), per image `u16` width, height, part count, 0, and per part `u16` x, y, log2(w/8), log2(h/8) and linear pixels; then `u32` colour count and palette.

## NIMG images

`"NIMG"`, `u32` size, chunks `{tag, u32 size, data}`. `IHDR`: `u32` 0, width, height. `CPXL`: LZ10/LZ11 stream of BGR555 pixels, bit 15 = opaque. The rare indexed variant (`IPXL`) is not decoded.

## Headerless palettes

`.nbfp`, `.ntfp`, `.plt` and `.pal` files are BGR555 arrays, optionally LZ10/LZ11 packed; written as a swatch PNG, 16 colours per row.

## Headerless tile graphics under other names

`.nbfc`, `.char`, `.til`, `.chr`, `.cg` tiles are rendered with a same named palette (`.nbfp`, `.pal`, `.plt`, `.pltt`, `.ntfp`, `.col`) and optional `.nbfs`/`.scr` map. `"AGBC"` tiles (`.chr`): `"AGBC"`, `u32` 8 bit flag, `u32` width and height in tiles, tiles.

## XFXT fonts

`"XFXT"`, `u16` height, `u16` format, `u32` length, palette path, `u16` glyph count, glyphs `{u16 code, u32 offset (-1 = none), u16 width}`, one spare word, pixels. Linear 8 bit indexed glyphs (format 0: A3I5), or 8x8 tiled glyphs when the width field's high byte is set (width in the low byte, offset in tiles, format 0 = 4 bit, 1 = 8 bit). The second layout (the table starts right after the palette path, so its first record reads as 0xffff): 256 records `{u32 tile offset (-1 = none), u8 width, u8 shape << 6 | size << 4}` indexed by character code, `u32` tile bytes, 4 bit tiles. All 34 sampled fonts render.

## NTBG sprites and large maps

Beyond the 32 x 32 text backgrounds: 4 byte map entries `{u16 tile, u16 attributes}`, maps wider than 32 tiles, and `OBJD` sprite blocks: `u8` flags (bit 0 = 8 bit), `u8` size (low nibble, GX OBJ shapes with squares first), `u32` at 20 = tile bytes, tiles at 28; `DFPL` `{u32 tiles, u8 palette bank[]}`. Some non-square sprite sizes still render with stray lines.

## FUSE archives (`.fib`)

LEGO DS games. `"FUSE1.00"`, `u32` file count, `u32` 0, `u32` index offset, `u32`; index entries `{u32 name hash, u32 offset, u32 size | flags}`. Flag `0x40000000`: at the offset `u32` stored size | flags, then a RefPack stream without the usual `10 FB` header. Flag `0x80000000` entries are encrypted and skipped. Layout of the index and flags from Luigi Auriemma's `fuse_fib.bms` notes. Only some games use this RefPack form: a *Guinness World Records* archive extracts 9398 of 9611 entries, while *The Lord of the Rings* compresses its entries differently and only its 438 stored files come out.

## HSMS meshes

Later `LXET` engine games (47 titles). `"HSMS"`, `u32` vertex count, `u32` words per vertex (2 or 3), `u32` bones; vertices `{u32 texcoord, [u32 colour,] u32 DS VTX_10 position}`; `u32` 1, `u16` strip count, `u16` triangle count per strip, `u16` index count (triangles + 2 per strip), `u16` indices; then `u32` length, texture path, material and bone data. Written as a static GLB; vertex colours, bones and the layered skin colouring (magenta areas) are not applied, and a mesh with more than one group gets only its first.

Newer `TXET` files add `{u32 length, second palette path}` before the final 4 bytes.

## NITRO 2D fixes

- `NCLR`: when the declared colour data size is zero or overruns the block, the data actually present is used; extended palettes up to 4096 colours are accepted.
- `NCGR`/`NCBR`: a palette name block (`PNAM`) before the `CHAR` block is skipped.
- `NSCR`: without a same named tile or palette file, the only one in the folder, or the one with the longest common name prefix (2 or more characters), is used.

## Headerless screen maps (.nbfs, .map, .scr)

16 bit text background entries (tile 10 bits, hflip, vflip, palette 4 bits) in 32 x 32 blocks (1536, 2048, 4096 or 8192 bytes), possibly LZ10/LZ11 compressed, beside same named tiles (`.nbfc`, `.chr`, `.til`, `.char`, with an optional 16 byte `AGBC` header) and palette (`.nbfp`, `.pal`, `.col`, `.nclr`). The colour depth is stored nowhere: both are rendered and the smoother picture is kept.

## Other .tex textures

Texels use the DS texture formats above.

- `NTEX` (Oni Zero): magic, `u32` texel size, `u16` palette size, width, height, format byte at 18; palette at 32, texels after it. Tiled sprite sheets come out scrambled.
- `TextureObject` (Dragon Quest IV, Rikishi): format at 32, log2(width/8) at 36, texel size/offset at 48/52, palette size/offset at 56/60; height follows from the texel size.
- Yamaha Supercross: `u32` 1, palette offset 0x34, texel offset, `u16` width, height, `u32` texel size, palette size, format.

## SDPC (LZO1X wrapper)

`"SDPC"`, u32le unpacked size, then one plain LZO1X stream (ending `11 00 00`) from offset 8. Wraps NCGR, NCLR, NFTR, NMCR, NSBMD, NTFPACK, EMT, DSCOL and other files in many titles (e.g. Riding Academy 2, Shrek - Smash n' Crash Racing). Output goes to `<name>.d/` together with the same-named graphics companions.

## zlib wrapper

`"zlib"`, u32le unpacked size, then a zlib stream from offset 8 (NCGR, NCER, NANR, NSCR, NFTR, BMP in e.g. Johnny Bravo). Unpacked like SDPC.

## Headered 16-bit `.raw` and Infinite Space `.tex`

- `.raw` (Discolight, Adventure in Vegas): `u32 0, u16 width, u16 height, u16 BGR555[width*height]`; alpha is bit 15, pictures with no alpha bit at all are opaque.
- `.tex` (Infinite Space): `u32 format, u16 width, u16 height, u32 44, u32 texel size`, zeros, texels at 44, then a BGR555 palette. Formats 0/1/2 = 2/4/8 bpp, 4 = A3I5, 5 = A5I3, 6 = direct colour.

## Hannah Montana - Music Jam backgrounds

`.bgmap` = `u16 ?, u16 compressed, u32, u32, u16 width, u16 height` (tiles) + map, `.bgtile` = `u16, u16, u32` + 8 bpp tiles, `.bgpal` = 256 BGR555 colours. Compressed streams are Nintendo LZ (0x10/0x11) or run length (0x30).

## "TEX." textures (Miss Spider)

`"TEX.", u32 DS texture format, u32 log2(width/8), u32 log2(height/8), u32, u32 width, u32 height, u32 palette offset, u32 palette size, u32, u32, u32 texel offset, u32 texel size`. Palette and texel blocks are LZ10 streams or `u8 0, u24 size` + plain data.

## ATV Wild Ride `.tex`

One DS `TEXIMAGE_PARAM` word (size bits 20-25, format 26-28, colour 0 transparency 29), texels, BGR555 palette.

## `.acgr` (Happy Cooking)

An NCGR whose magic is `RGCA`, plain or LZ10 packed; decoded as NCGR. Screens with no palette anywhere near them are rendered in grey.

## Zorro - Quest for Justice, Tengai Makyou II, Squinkies

- `.PCHR` `"RHCP", u16 w, u16 h (tiles), u32 DS texture format, u32, u32, u32 size, u32`, data at 28; palette `.PPAL` (`"LAPP"`, colours at 20). `.PSCR` `"RCSP", u16 w, u16 h`, direct colour pixels at 20.
- Tengai: `.cobj`/`.lcobj` = LZ10 4 or 8 bpp tiles, `.cplt` palette, `.cscr` map. `name_0a.cscr` uses `name_a.cobj`.
- `.nbfcn` + `.nbfpn` are the `.nbfc` + `.nbfp` pair.

## Renamed SWAV and packed NTFT

- `.sfx`, `.snd`, `.adpcm`, `.adp` starting with `SWAV` decode like `.swav`.
- `.ntftp` (Shin Sengoku Tenka Touitsu): `u32 size` + zlib stream of an `.ntft`.

## "ARCH" (Time Hollow) and "FTEX" (Blood Bowl)

- `ARCH`: `u32 files, u32 name block, u32 entry table, u32, u32 data, u32, u32`; entries `u32 stored size, u32 size, u32 offset, u16 name offset, u16 packed`. Packed data is byte pair encoding (Philip Gage).
- `FTEX .tex`: `u32 32, u32 packed, u32 size, u32 size, u8 x3, u8 DS texture format, u16 w, u16 h, u32`, zlib stream at 32; palette in the folder's `team0.pal`.

## Flunkerne `.raw`

`u32 1|2, u32 colour 0 transparent, u32, u32 DS texture format, u32 log2(width/8), u32 log2(height/8)`, texels (linear for 1, 8x8 tiles for 2). Palette in `<name>_pl.raw`: `u32 colours`, BGR555.

## "TextureData" (Dragon Quest VI `.pack`)

`"TextureData"` padded to 16 bytes, `u32 n, u32 width, u32 height, u32`, `n × {u32 offset, u32 size}` (from the end of the table), `TextureObject` members.

## Mamechishiki, Dragon Ball Z and Canvas Curse pictures

- `.bpix`: `u8 bits, u8 log2(w/8) << 4 | log2(h/8), ..., u16 size at 6, u32` + linear pixels at 12. `.btex`: `u32 palette bytes`, palette, then a `.bpix` block. `.bchr` (`u32 size`, 8 bpp tiles) + `.bpal` (`u32 bytes`, colours).
- `.chr` `"dCHR", u8 2, u8 palettes, u16 tiles`, palettes of 16 colours, 4 bpp tiles, cell data.
- `.cga` `"BCGA", u32, u32 DS format, u32, u32 size`, tiles at 20; `.cla` `"BCLA", u32, u32 colours`, colours at 12.

## "ZL" wrapper (Pop Town)

`"ZL", u32 size`, raw deflate stream. Unpacked like SDPC; screens also find their tiles in `.acgr` and LZ packed `.ncgr_` files.

## ".POO" compression (Moto Racer DS)

`".POO", u32 size`, then tokens: `c < 0x80` = `c + 1` literals; otherwise with next byte `d`, `v = (c & 0x7f) << 8 | d`, copy `(v & 15) + 3` bytes from `2048 - (v >> 4)` back. Often one padding byte follows. Wraps NCGR, NSBMD, NSBTX, NSBCA and more.

## "UNCG" family (Chocoken, Mezase! Shoujo Manga Ka) and Cosmos X2 sprites

- `.ucg`/`.bcg` `"UNCG"|"UBCG", u32 w, u32 h (tiles), u32`, 4 bpp tiles. `.ucl` `"UNCL", u32, u32, u32`, BGR555. `.usc` `"UNSC", u32 w, u32 h, u32`, map.
- `.sprite` `"SPRT", u32 bits, u32 w, u32 h`, `1 << bits` colours, linear pixels.

## "PMOC" chunked compression (LEGO Battles) and `.blz`

`"PMOC", u32 size, u32 chunks, u32 largest chunk, u32 packed size[chunks]`, then one LZ10/LZ11 stream per chunk. Bikkuriman's `.blz` is a plain LZ10/LZ11 stream (holding a NARC).

Animal Planet names the triple `.tile/.tmap/.pal`, the map starting with `u8 width, u8 height`.

Saiyuuki starts `.SCR` with `u32 width, u32 height, u32 0, u32`; layers with no palette file are shown in grey.

Some games (Bouken-ou Beet) start `.nbfs` with `u16 width, u16 height` (tiles), and `.nbfc`/`.nbfp` with a `u32` size.

## ".pimg" (Bibi Blocksberg)

`u32 1, u16 w, u16 h, u8 is8bpp, u8 palette bank, u16 1`, then 8x8 tiles. Palettes (`.ppal`: `u32`, BGR555) sit in the matching `pal/` folder. Large pictures are split into several cells.

## Youda Legend `.lz` and `.dsb`

`.lz`: `u32 size`, then classic LZSS (4096 byte ring from 0xfee, LSB-first flags, 1 = literal, pair `lo, hi<<4 | len-3`). `.dsb`/`.dsb3`: `u16 w, u16 h, u16 format`, BGR555 pixels, and for format 6 a following 8-bit alpha plane.

## Daisenryaku `.bgi/.bgs/.bgp`, Captain Morgane `.lzma` / `.img.ds`

`.bgi` tiles, `.bgs` map, `.bgp` palette: the headerless screen triple. `.lzma` is a plain LZMA stream. `.img.ds`: `u32 w, h, DS texture format, size`, the palette, then pixels with rows padded to a power of two.

## "NIMG", "N2d_file" and "DSF0" images

- `.img` `"NIMG"` chunks (tag, u32 size): `IHDR` = `u32 format, w, h`; `IPXL` pixels; format 0 = BGR555, 1 = RGBA8888.
- `"N2d_file", u16 w, u16 h, u16 alpha, u16, u16`, BGR555 pixels, then an alpha plane if flagged (101 Shark Pets, named `.png`).
- `.dsf` `"DSF0", u16, u16, u32 hash, u16, u16 DS texture format, u32 pixel offset, u16 w, u16 h, u32 palette offset, u32 colours`; the stored width is a quarter of the real one, and frames follow each other.

## "RLE\x08" textures (Toudou Ryuunosuke)

`"RLE\x08", u32 size`; `a5, u16 count, u8 value` is a run, any other byte a literal. The result is a linear texture; the sibling `.ntfp` palette (32 or 512 bytes) gives the depth.

## Short NITRO extensions (Takeout! DS)

`.S`, `.G`, `.C` are ordinary NSCR, NCGR and NCLR files.

## "MAR" archives and "MCM" packing (Bokura wa Kaseki Holder)

`"MAR\0", u32 count, {u32 offset, u32 unpacked size}[count]`. Entries: `"MCM\0", u32 size, u32 block size, u32 blocks, u32 methods, u32 offset[blocks+1]`; the bytes of `methods`, lowest first, are the stages to undo (1 RLE, 2 LZ, 3 Huffman).

## ".nbm" images and International Athletics ".tex"

`.nbm`: `u16 is8bpp, u16 w, u16 h, u16 0`, BGR555 palette, linear pixels. `.tex`: `u32 0x640002, u32 type (0/2), u32 size, u32 w, u32 h, u32 1`, RGBA palette (magenta = transparent), pixels.

## Famista DS ".t" / ".p"

Headerless DS texture and palette: up to 16 colours = 4 bpp, up to 32 = A3I5, otherwise 8 bpp. The picture is square or twice as wide as high.

## Headered ".ntft" (Best Friends) and ".xbmp"

`.ntft`: `u32 0x7ab7, u32, u32 w, u32 h, u32 DS texture format`, texels; `.ntfp`: 12 byte header, palette. `.xbmp`: `u16 0x100, u16 type, u16 w, u16 h`, 8 bit indices, then the palette.

## "PSRT" / "POBJ" sets (Cooking Mama World, Craft Mama)

`magic, u32 count, {u24 packed size, u8 kind}[count]`, then the chunks, each a Nintendo RLE (0x30) stream holding NCER, NCGR, NCLR and the like.

## ".nlz" and stored "GFAC"

`.nlz`: `u32 size, u32 0`, then an LZ10/LZ11 stream. DS `GFAC` archives may have no `GFCP` block: the members sit at their offsets as they are.

## "STD " images (Pokemon Card Game DS)

`"STD ", u32 size - 16, u16, u16, u32 0x10`, then `u16 colours used, u16 colours stored`, palette, `u16 block w, u16 block h` (tiles), `u16 columns, u16 rows, u32`, one `{u16 first tile, u16 attributes}` per block, and the 4 or 8 bit pixels, each block a linear bitmap.

## "1OZL" (Ouendan 2)

`"1OZL", u32 size, u32 packed size`, then an LZO1X stream. Files are named with a trailing underscore (`.ncgr_`, `.nscr_`, ...).

## "XapA" (Mario & Sonic at the Olympic Games)

`"XapA", u16 count, u16, u32, u32`, then `{tag[4], u32 packed, u32 size, u32 offset}`. A member is `u32 packed` (counting itself) plus an LZSS stream: flags LSB first, 1 = copy `{low, len<<4 | high}` with distance `high:low` and length `len + 2` (`len` 0: next byte + 18). Members nest.

## Sunrise Anime Zuke bitmaps, Naruto `.acg/.acl/.asc`

`.tbmps` + `.tbmpp`: 384x384 8 bpp bitmap. `.tcbin` + `.tpbin`: 8 bpp tiles, 160x120 (19264 bytes) or 96x96 (9280), one tile spare. Naruto: Path of the Ninja stores the screen triple as `.acg/.acl/.asc`; Safecracker as `.raw/.pal/.map` (8 bpp).

## "ANCL" / "ATEX" / "ANCG" (Tsubasa Chronicle, Akko de Pon)

`.ancl`: `"ANCL", u16 colours, u16 bits`, BGR555. `.atex`: `"ATEX", u32 size, u16 w, u16 h, u16 bits, u16`, linear texels. `.ancg`: `"ANCG", u32 size`, tiles. Tsubasa's `.ancg` files are packed in an unknown way and are left alone.

## "TX" bitmap (Midnight Mysteries)

`.bmp` starting `"TX"`: `u16 width, height, frames, 0`, `u8 bits` (4/8), `u8 alpha bits` (0 = paletted, 3 = A3I5, 5 = A5I3), `u32 palette id`, `u32 0`, then the frames. Pixels are rows with the width padded to a power of two; otherwise they are columns with the height padded. The palette is `Palettes/<id>_<bits>.pal` further up the tree.

## "VSCR" / "VCHR" / "VPAL" (Imagine Fashion Designer, Girls Life)

All start `magic, u16 version`. `.scr`: `char chr_path[128], u16 w, u16 h, u16 0`, map of w*h entries. `.chr`: `char pal_path[128], u16 w, u16 h, u16 8bpp`, tiles. `.pal`: `u16 colours, u16`, BGR555. Paths are from the data root; `.chr` is often `.chr.lz`.

## "LMP2" screens (Jewel Master)

`"LMP2"`, then LZMA `{5 property bytes, u64 size, data}`. `.scr`: 32 wide map; `.raw`: 8 bpp tiles; `.plt` (stored plain): BGR555.

## Headerless `.nscr` (Dungeon Explorer)

`u16 width, u16 height`, then the map. Tiles and palette are the ordinary `.NCGR`/`.NCLR` named `<prefix>_bg` or `<prefix>`.

## `.bgmap/.bgtile/.bgpal` (Clique)

`.bgmap`: 12 bytes, `u16 width, u16 height`, map. `.bgtile`: 8 bytes, then 8 bpp tiles; tiles and map may be BIOS compressed (LZ10, Huffman or RLE). `.bgpal`: 256 BGR555. `.bg` only names the three.

## Language-suffixed NITRO (Gakken)

`.NSCR_D`, `.NCGR_D`, `.NCLR_D`, `.NCER_D` (also `_E`, `_I`): ordinary NITRO files. Pairing takes the same suffix first, then the plain name; pictures keep the suffix in their name.

## `.tex` (Puzzle Time)

36-byte header: `u32, u32, u32 width, u32 height, ...`, DS texture format (3 or 4) at 24, `u32 1` at 28. Pixels with both sides padded to a power of two, then the palette.

## The Tower DS `.Char/.IndexBitmap/.Palette`

`.Char`: 4 bpp tiles (no size stored), `.IndexBitmap`: 256x192 8 bpp linear, `.Palette`: BGR555 of the same name.

## Coverage

Measured on samples of the 898 format keys (magic number or extension) found in 15 or more titles, 872 of which had a sample. The tool writes something for 166 of them. Many of the rest are plain text, standard media, or companion files consumed while decoding another file (screen maps, `TTLP` palettes, `_texel` data); about 530 keys are binary with no output of their own, including those companions. Formats in fewer than 15 titles were not sampled. This is not complete coverage.

Largest known gaps: the `D3OG`/`D3VL`/`GMSP`/`D3XF`/`HSMS` engine data, `NUOS`, `XFXT` fonts, `NBSQ`, `NTBG` (`.5bg`), `FUSE` (`.fib`) archives, and the audio and video codecs.

## Still open

Title counts are from a scan of every DS and DSi cartridge and download title except prototypes and betas (9,881 readable), counting games whose filesystem holds a file with that magic.

| magic | extension | titles | state |
| --- | --- | ---: | --- |
| `NUOS` | `.sent` | 126 | sound entry lists |
| `D3OG`, `GMSP` and siblings | none | about 80 | one engine's model, animation and data files |
| `NBSQ` | `.nbsq` | 67 | record layout unknown |
| `HSMS`, `TCAM` | none | 47, 53 | meshes and materials of the `TXET` engine |
| `JNCD`, `JNLL` | `.bncd`, `.bnll` | 50, 37 | uiStudio layouts |
| `FMV!`, `KTUN`, `DSS0` | `.fmv`, `.urf`, `.dss` | 38, 37, 3 | video and audio, codecs unknown |
| `NS3D`, `TBB1`, `RPTI`, `G3NA`, `M3DF` | various | 15 to 20 | models, data tables and animation |
| `LAY!`, `NAF!` | `.lay`, `.naf` | 19 | Jigapix-engine layouts and animations |
| `TAMS`, `H19S` | `.sbin`, `.def` | 1 | single games |
