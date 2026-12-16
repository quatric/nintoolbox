# AJPG (ODH) — ActImagine Still-Image Format

AJPG (internally **ODH**) is a baseline-JPEG-derived still-image format written by ActImagine / Nintendo. It first appeared on the Game Boy Advance and was later reused for the photo attachments on the Wii Message Board. Files carry the extension `.ajpg` and start with the magic `AJPG`.

It is JPEG in spirit — 8×8 DCT blocks, a JPEG-style quality-scaled quantizer, YCbCr colour, Huffman-coded coefficients with DC delta coding — but it is **not** a JFIF/Exif stream: there are no markers, no segments, no embedded tables, and the Huffman trees are fixed by the format.

| | |
|---|---|
| Extension | `.ajpg` |
| Magic | `41 4A 50 47` (`"AJPG"`) |
| Byte order | Big-endian, on every host |
| Max size | 2047 × 2047 |
| Colour | Full-range YCbCr (ITU-R BT.601), 8 bits per component |
| nintoolbox | Decode ✅ · Encode ✅ (via `wimgt`) |

---

## 1. Header (16 bytes)

All fields are big-endian.

| Offset | Size | Field | Notes |
|---|---|---|---|
| `0x00` | 4 | Magic | `"AJPG"` |
| `0x04` | 4 | Packed info word | See below |
| `0x08` | 4 | File size | Total size of the file in bytes, header included (as written by the encoder) |
| `0x0C` | 4 | Reserved | Always `0` |

The word at `0x04` is packed as follows (bit 0 = least significant):

| Bits | Width | Field | Notes |
|---|---|---|---|
| 0–10 | 11 | `width` | 1–2047 |
| 11–21 | 11 | `height` | 1–2047 |
| 22 | 1 | Horizontal chroma ratio − 1 | `0` → 1 (no subsampling), `1` → 2 |
| 23 | 1 | Vertical chroma ratio − 1 | `0` → 1, `1` → 2 |
| 24–31 | 8 | `quality` | 0–100; `0` is treated as `1`. Values above 100 are invalid |

The two ratio bits give four sampling modes: 4:4:4, 4:2:2 (horizontal), 4:4:0 (vertical) and 4:2:0. Every reference encoder shipped 4:4:4; the decoder honours all four.

A decoder must reject: wrong magic, a buffer shorter than 16 bytes, a zero width or height, and `quality > 100`.

Entropy-coded data begins at `0x10` and runs to the end of the file.

---

## 2. Image model

1. The image is converted to full-range **YCbCr (BT.601)**:

   ```
   Y  =  0.299 R + 0.587 G + 0.114 B
   Cb = -0.169 R - 0.331 G + 0.500 B + 128
   Cr =  0.500 R - 0.419 G - 0.081 B + 128
   ```

   (The encoder uses 16-bit fixed point: `19595/38470/7471`, `-11056/-21712/32768`, `32768/-27440/-5328`.)
2. It is split into **MCUs** of `8·ratioX × 8·ratioY` luma pixels. The MCU grid is `ceil(width / (8·ratioX)) × ceil(height / (8·ratioY))`. Each MCU holds `ratioX·ratioY` Y blocks followed by one Cb and one Cr block.
3. Each 8×8 block is level-shifted by −128, run through a forward DCT (AAN fast DCT, integer), quantized, and Huffman-coded.

Alpha is not stored.

---

## 3. Quantization

The quantizer is the standard JPEG luminance / chrominance pair, scaled the same way libjpeg scales it. From the header `quality` `q` (clamped to a minimum of 1):

```
scale = (q < 50) ? 5000 / q : 200 - 2·q
step  = clamp((std_table[i] · scale + 50) / 100, 1, 255)
```

Two tables are used: table 0 for Y, table 1 for Cb and Cr. Because the tables are derived from `quality` alone, nothing else needs to be stored in the file. The encoder folds the AAN scale factors into its reciprocal table; the decoder does the equivalent when dequantizing.

---

## 4. Entropy coding

The bitstream is **byte-oriented and MSB-first**: bits are read from the top of each byte, with no byte stuffing and no restart markers. It is one continuous stream for the whole image, MCU after MCU, left-to-right and top-to-bottom.

Within each block:

- **DC coefficient** — a Huffman code gives the *size category*; that many additional bits give the magnitude. Values use JPEG's sign convention: if the leading magnitude bit is `0` the value is negative. The decoded value is a **delta** added to a running predictor, kept separately for Y, Cb and Cr and reset to 0 at the start of the image.
- **AC coefficients** — coded with a second Huffman tree (maximum code length 6 bits). One symbol value is the **end-of-block** marker, after which the remaining coefficients of the block are zero.

The Huffman trees are **fixed**. There are two DC trees (luma, chroma) — maximum code length 9 bits for luma and 11 bits for chroma — and no tables are stored in the file. A code that does not resolve within the maximum length is a corrupt-data error.

> The source carries two larger AC tables (`gArAc_luminance_huffTable`, `gArAc_chrominance_huffTable`) that are compiled in but marked unused; both luma and chroma AC data are decoded through the same short tree. If you are writing an independent decoder, treat `odh_core.c` as the normative description of the AC symbol layout.

---

## 5. Encoder behaviour in nintoolbox

`wimgt ENCODE` writes AJPG through `SaveAJPG()` ([`project/src/lib-ajpg.c`](../project/src/lib-ajpg.c)), which calls `AjpgEncodeRGBA()`:

| Behaviour | Value |
|---|---|
| Quality | Fixed at **80** |
| Chroma sampling | 4:4:4 only |
| Dimensions | Must be **even** and **≤ 2047 × 2047**; otherwise the save fails with `AJPG encode failed (requires even dimensions and max 2047x2047)` |
| Pixel input | Converted to RGB first; alpha is discarded |
| Size budget | `width × height × 2 + 16` bytes (the RGB565 source size). If the entropy coder overruns it, quality is lowered by 5 and the encode is retried, until quality reaches 0 (failure) |

If you need to hit a particular size or quality, resize or pad the source image to even dimensions before encoding.

---

## 6. Using it

```bash
# PNG → AJPG
wimgt ENCODE image.png --dest image.ajpg --overwrite

# AJPG → PNG
wimgt DECODE image.ajpg --dest image.png --overwrite
```

The `.ajpg` extension selects the format. A round-trip smoke test lives in `tests/regress.sh` (`t_ajpg_wimgt`).

### C API

The codec core is self-contained in [`project/src/ajpg/`](../project/src/ajpg/ajpg.h) and has no dependency on the rest of the project:

```c
int  AjpgGetInfo   (const void *src, size_t size, int *w, int *h);
int  AjpgDecodeRGBA(const void *src, size_t size, uint8_t **rgba, int *w, int *h);
int  AjpgEncodeRGBA(const uint8_t *rgba, int w, int h, int quality,
                    uint8_t **out, size_t *out_size);
void AjpgFree      (void *ptr);   /* use this, not free() */
```

All functions return `1` on success and `0` on failure. Buffers are tightly packed RGBA8. Free results with `AjpgFree()`: the codec is built outside `dclib`, which redefines `free()` for the rest of the project.

---

## 7. Provenance and fixes

The codec core is ported from the `mobipeg` FFmpeg fork (`libavcodec/odh.c`), itself derived from a reference implementation used by a Wii Message Board attachment-recovery tool. It was verified bit-exact against an oracle built from the unmodified reference decoder. Relative to the original it fixes:

- **Three big-endian traps.** The reference ran on a big-endian console and read the header through native `u32` loads; this port reads and writes through explicit big-endian helpers so the layout is identical on every host.
- **Two out-of-bounds accesses** in the entropy decoder.

The reference also emitted GameCube-tiled RGB565 / RGBA8 / Y8U8V8 surfaces. That tiling is console glue, not part of the file format, and is not implemented here.

The codec source is LGPL-2.1-or-later (inherited from FFmpeg).

---

## 8. Quick reference

```
+0x00  "AJPG"
+0x04  u32 BE:  bits 0-10  width
                bits 11-21 height
                bit  22    chroma ratio X - 1
                bit  23    chroma ratio Y - 1
                bits 24-31 quality (0-100)
+0x08  u32 BE:  file size
+0x0C  u32 BE:  0
+0x10  MSB-first Huffman stream: per MCU, [Y × (rx·ry)] Cb Cr
       each block = DC (delta, size-category + bits) + AC (to end-of-block)
```
