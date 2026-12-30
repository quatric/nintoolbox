"""Wii U Archive (.wua) / ZArchive extraction."""
import os
from pathlib import Path
import struct
import subprocess
import tempfile
import unittest

try:
    from compression import zstd
    compress = zstd.compress
except ImportError:  # Python before 3.14
    import zstandard
    compress = zstandard.ZstdCompressor().compress

BIN = Path(__file__).resolve().parents[1] / 'project/bin/wszst'
BLOCK = 65536


def run(*args):
    r = subprocess.run([str(BIN), *args], capture_output=True, text=True, timeout=60)
    assert r.returncode == 0, r.stderr
    return r


def build_zarchive(files):
    """files: {'dir/name': bytes}; the layout of Exzap's writer (names in a table, breadth first tree)."""
    stream = b''.join(files.values())
    stream += b'\0' * (-len(stream) % BLOCK)
    blocks = []
    for i in range(0, len(stream), BLOCK):
        raw = stream[i:i + BLOCK]
        c = compress(raw)
        blocks.append(raw if len(c) >= BLOCK else c)
    data, recs, off = b'', b'', 0
    for r in range(0, len(blocks), 16):
        group = blocks[r:r + 16]
        sizes = [len(b) - 1 for b in group] + [0] * (16 - len(group))
        recs += struct.pack('>Q16H', off, *sizes)
        off += sum(len(b) for b in group)
        data += b''.join(group)
    names, name_off = b'', {}
    offsets, p = {}, 0
    for k in files:
        offsets[k] = (p, len(files[k]))
        p += len(files[k])
    root = {}
    for k in files:
        node = root
        parts = k.split('/')
        for d in parts[:-1]:
            node = node.setdefault(d, {})
        node[parts[-1]] = k
    # breadth first: the children of one directory are consecutive entries
    ent = [None]
    queue = [(root, 0)]
    while queue:
        node, at = queue.pop(0)
        first = len(ent)
        if at:
            ent[at] = (ent[at][0], False, first, len(node), 0)
        else:
            ent[0] = (None, False, first, len(node), 0)
        for n, child in node.items():
            if isinstance(child, dict):
                ent.append((n, False, 0, 0, 0))
                queue.append((child, len(ent) - 1))
            else:
                o, sz = offsets[child]
                ent.append((n, True, o & 0xffffffff, sz & 0xffffffff, ((sz >> 32) << 16) | (o >> 32)))
    tree_bytes = b''
    for n, isfile, a, b, c in ent:
        if n is None:
            nm = 0x7fffffff
        else:
            if n not in name_off:
                name_off[n] = len(names)
                raw = n.encode()
                names += (bytes([len(raw)]) if len(raw) < 0x80 else bytes([(len(raw) & 0x7f) | 0x80, len(raw) >> 7])) + raw
            nm = name_off[n] | (0x80000000 if isfile else 0)
        tree_bytes += struct.pack('>IIII', nm, a, b, c)
    out = data
    sec = [(0, len(data))]
    for part in (recs, names, tree_bytes):
        sec.append((len(out), len(part)))
        out += part
    sec += [(len(out), 0), (len(out), 0)]
    foot = b''.join(struct.pack('>QQ', *s) for s in sec) + b'\0' * 32
    total = len(out) + 144
    foot += struct.pack('>QII', total, 0x61bf3a01, 0x169f52d6)
    return out + foot


class ZArchive(unittest.TestCase):
    def test_extract(self):
        rnd = os.urandom(70000)
        files = {
            'title_v0/code/app.rpx': bytes(range(256)) * 700,      # compresses, spans 3 blocks
            'title_v0/meta/meta.xml': b'<menu><longname_en>Test</longname_en></menu>',
            'upd/random.bin': rnd,                                # stored blocks
            'upd/' + 'n' * 200 + '.txt': b'long name',            # two byte name length
        }
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp, 'games.wua')
            f.write_bytes(build_zarchive(files))
            run('xx', str(f), '-o')
            base = Path(tmp, 'games.wua.d')
            for k, v in files.items():
                self.assertEqual(Path(base, k).read_bytes(), v, k)


if __name__ == '__main__':
    unittest.main()
