"""Flipnote Studio (.ppm) and Flipnote Studio 3D (.kwz) thumbnails."""
from pathlib import Path
import struct
import subprocess
import tempfile
import unittest

BIN = Path(__file__).resolve().parents[1] / 'project/bin/wszst'


def run(*args):
    r = subprocess.run([str(BIN), *args], capture_output=True, text=True, timeout=60)
    assert r.returncode == 0, r.stderr
    return r


def png_size_and_pixel(path, x, y):
    """Tiny PNG reader for 8 bit RGB / RGBA images without interlacing."""
    import zlib
    d = path.read_bytes()
    assert d[:8] == b'\x89PNG\r\n\x1a\n'
    pos, idat, w = 8, b'', None
    while pos < len(d):
        n, t = struct.unpack('>I4s', d[pos:pos + 8])
        body = d[pos + 8:pos + 8 + n]
        if t == b'IHDR':
            w, h, depth, ctype = struct.unpack('>IIBB', body[:10])
        elif t == b'IDAT':
            idat += body
        pos += 12 + n
    assert depth == 8 and ctype in (2, 6)
    bpp = 4 if ctype == 6 else 3
    raw = zlib.decompress(idat)
    rows, prev, o = [], bytearray(w * bpp), 0
    for _ in range(h):
        f, line = raw[o], bytearray(raw[o + 1:o + 1 + w * bpp])
        o += 1 + w * bpp
        for i in range(len(line)):
            a = line[i - bpp] if i >= bpp else 0
            b = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if f == 1:
                line[i] = (line[i] + a) & 255
            elif f == 2:
                line[i] = (line[i] + b) & 255
            elif f == 3:
                line[i] = (line[i] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(line)
        prev = line
    return (w, h), tuple(rows[y][x * bpp:x * bpp + 3])


class Flipnote(unittest.TestCase):
    def test_ppm_preview(self):
        hdr = bytearray(0xa0)
        hdr[0:4] = b'PARA'
        struct.pack_into('<I', hdr, 4, 0x100)
        tiles = bytearray(1536)
        # pixel (9, 3) is tile 1, row 3, column 1 -> high nibble of byte 3 * 4 + 0; palette index 4 = red
        tiles[32 * 1 + 3 * 4 + 0] = 0x40
        # pixel (0, 8) is tile 8 (second tile row), index 8 = blue
        tiles[32 * 8] = 0x08
        raw = bytes(hdr) + bytes(tiles) + b'\0' * 0x200
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp, 'note.ppm')
            f.write_bytes(raw)
            run('xx', str(f), '-o')
            png = Path(tmp, 'note.ppm.d', 'note.png')
            self.assertTrue(png.exists())
            size, px = png_size_and_pixel(png, 9, 3)
            self.assertEqual(size, (64, 48))
            self.assertEqual(px, (255, 0, 0))
            self.assertEqual(png_size_and_pixel(png, 0, 8)[1], (0, 0, 255))
            self.assertEqual(png_size_and_pixel(png, 5, 5)[1], (255, 255, 255))

    def test_kwz_thumbnail(self):
        jpeg = b'\xff\xd8\xff\xe0' + bytes(range(40)) + b'\xff\xd9'
        kfh = b'KFH\x00' + struct.pack('<II', 204, 0) + b'\0' * 200
        ktn = b'KTN\x00' + struct.pack('<II', len(jpeg) + 4 + 3, 0) + jpeg + b'\0\0\0'
        raw = kfh + ktn + b'KMC\x00' + struct.pack('<II', 8, 0) + b'\0' * 8
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp, 'note.kwz')
            f.write_bytes(raw)
            run('xx', str(f), '-o')
            self.assertEqual(Path(tmp, 'note.kwz.d', 'note.jpg').read_bytes(), jpeg)


if __name__ == '__main__':
    unittest.main()
