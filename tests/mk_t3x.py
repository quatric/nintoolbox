#!/usr/bin/env python3
# Writes .t3x (tex3ds) fixtures: mk_t3x.py OUTDIR
import struct, sys, os

out = sys.argv[1]
head = struct.pack("<HBBB", 1, 0, 0, 0) + struct.pack("<6H", 8, 8, 0, 1024, 1024, 0)
# solid RGBA8 texel, stored A,B,G,R
px = bytes([255, 30, 20, 10]) * 64


def lz10(d):
    s = bytearray()
    for i in range(0, len(d), 8):
        s += b"\0" + d[i : i + 8]
    return bytes(s)


def rle(d):
    s = bytearray()
    for i in range(0, len(d), 128):
        c = d[i : i + 128]
        s += bytes([len(c) - 1]) + c
    return bytes(s)


for name, kind, body in (("raw", 0x00, px), ("lz10", 0x10, lz10(px)), ("rle", 0x30, rle(px))):
    with open(os.path.join(out, name + ".t3x"), "wb") as f:
        f.write(head + struct.pack("<I", kind | len(px) << 8) + body)
