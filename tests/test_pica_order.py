#!/usr/bin/env python3
# Channel order of the 3DS texture formats: test_pica_order.py BINDIR
import os, struct, subprocess, sys, tempfile, zlib

B = sys.argv[1]


def read_png(path):
    d = open(path, "rb").read()
    pos, idat = 8, b""
    while pos < len(d):
        n, tag = struct.unpack_from(">I4s", d, pos)
        body = d[pos + 8 : pos + 8 + n]
        if tag == b"IHDR":
            w, h, _, ctype = struct.unpack_from(">IIBB", body)
        elif tag == b"IDAT":
            idat += body
        pos += 12 + n
    bpp = {0: 1, 2: 3, 4: 2, 6: 4}[ctype]
    raw = zlib.decompress(idat)
    # first pixel: every PNG filter is the identity on it
    p = list(raw[1 : 1 + bpp])
    if ctype in (0, 4):
        p = [p[0]] * 3 + p[1:]
    return (p + [255])[:4]


# format, stored texel, expected RGBA
CASES = [
    (0, [40, 30, 20, 10], [10, 20, 30, 40]),  # RGBA8 is A,B,G,R
    (1, [30, 20, 10], [10, 20, 30, 255]),  # RGB8 is B,G,R
    (5, [40, 200], [200, 200, 200, 40]),  # LA8 is A,L
    (6, [20, 10], [10, 20, 0, 255]),  # HILO8 is G,R
    (9, [0xC3], [204, 204, 204, 51]),  # LA4 is L high, A low
]

bad = 0
with tempfile.TemporaryDirectory() as tmp:
    for fmt, texel, want in CASES:
        src = os.path.join(tmp, f"f{fmt}.t3x")
        out = os.path.join(tmp, f"f{fmt}.png")
        data = bytes(texel) * 64
        with open(src, "wb") as f:
            f.write(struct.pack("<HBBB6H", 1, 0, fmt, 0, 8, 8, 0, 1024, 1024, 0))
            f.write(struct.pack("<I", len(data) << 8) + data)
        subprocess.run([f"{B}/wszst", "XX", src], capture_output=True)
        got = read_png(out) if os.path.exists(out) else None
        if got != want:
            print(f"format {fmt}: got {got}, want {want}")
            bad += 1

    # encode then decode must give the same picture for every writer
    png = os.path.join(tmp, "f0.png")
    for ext in ("ctpk", "ctxb", "stex", "btga", "dmpbm"):
        enc = os.path.join(tmp, f"e_{ext}.{ext}")
        dec = os.path.join(tmp, f"d_{ext}.png")
        subprocess.run([f"{B}/wimgt", "ENCODE", png, "-d", enc], capture_output=True)
        subprocess.run([f"{B}/wimgt", "DECODE", enc, "-d", dec], capture_output=True)
        got = read_png(dec) if os.path.exists(dec) else None
        if got != CASES[0][2]:
            print(f"{ext} round trip: got {got}, want {CASES[0][2]}")
            bad += 1
sys.exit(1 if bad else 0)
