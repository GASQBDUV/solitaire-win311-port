"""Extract bitmaps and icons from Microsoft Solitaire 3.10 (NE file) to SOL/src/res."""
import os, re, struct, sys


def lz77(b):
    out = bytearray(); i = 0
    while i < len(b):
        flags = b[i]; i += 1
        for k in range(8):
            if i >= len(b): break
            if flags >> k & 1:
                if i + 1 >= len(b): return bytes(out)
                v = b[i] | b[i + 1] << 8; i += 2
                for _ in range((v >> 12) + 3): out.append(out[-(v & 0xFFF) - 1])
            else:
                out.append(b[i]); i += 1
    return bytes(out)


def help_text(path):
    """Text of all topics of a Windows 3.1 help file (LZ77 + phrase table)."""
    d = open(path, 'rb').read()
    u16 = lambda b, o: struct.unpack_from('<H', b, o)[0]
    i32 = lambda b, o: struct.unpack_from('<i', b, o)[0]
    q = i32(d, 4) + 9 + 38
    files, cnt = {}, u16(d, q + 2); q += 8
    for _ in range(cnt):
        e = d.index(b'\0', q); files[d[q:e].decode()] = i32(d, e + 1); q = e + 5
    def f(name):
        o = files[name]; return d[o + 9:o + 9 + i32(d, o + 4)]
    ph = f('|Phrases'); num = u16(ph, 0)
    offs = [u16(ph, 8 + 2 * k) for k in range(num + 1)]
    text = lz77(ph[8 + 2 * (num + 1):])
    phrases = [text[offs[k] - offs[0]:offs[k + 1] - offs[0]] for k in range(num)]
    tp = f('|TOPIC')
    blocks = [lz77(tp[k + 12:k + 4096]) for k in range(0, len(tp), 4096)]
    def read(pos, size):
        out = b''; k, o = pos >> 14, (pos & 0x3FFF) - 12
        while size > 0 and k < len(blocks):
            part = blocks[k][o:o + size]; out += part; size -= len(part); k += 1; o = 0
        return out
    def expand(b):
        out = bytearray(); i = 0
        while i < len(b):
            if 0 < b[i] < 16:
                v = (b[i] - 1) << 8 | b[i + 1]; i += 2
                out += phrases[v >> 1]
                if v & 1: out += b' '
            else:
                out.append(b[i]); i += 1
        return bytes(out)
    def paragraph(cmd, strings):
        o = 4 if cmd[0] & 1 else 2                  # compressed long: topic size
        o += 2 if cmd[o] & 1 else 1                 # compressed word: length
        o += 4
        bits = u16(cmd, o); o += 2
        if bits & 1: o += 4
        for k in range(1, 7):
            if bits >> k & 1: o += 2 if cmd[o] & 1 else 1
        if bits & 0x100: o += 3
        if bits & 0x200:
            m = cmd[o] >> 1 if not cmd[o] & 1 else u16(cmd, o) >> 1
            o += 1 if not cmd[o] & 1 else 2
            m -= 0x40 if not cmd[o - 1] & 1 or m < 0x80 else 0x4000
            for _ in range(max(m, 0)):
                v = cmd[o] if not cmd[o] & 1 else u16(cmd, o); o += 1 if not cmd[o] & 1 else 2
                if v >> 1 & 0x4000: o += 1 if not cmd[o] & 1 else 2
        out = ''
        for s in strings:
            out += s
            if o >= len(cmd): continue
            c = cmd[o]; o += 1
            if c == 0xFF: o -= 1
            elif c == 0x80: o += 2
            elif c in (0x81, 0x82): out += '\n'
            elif c == 0x83: out += '\t'
            elif c in (0x86, 0x87, 0x88):
                o += 1; size = cmd[o] >> 1; o += 1 if not cmd[o] & 1 else 2; o += size
            elif c == 0x8B: out += ' '
            elif c == 0x8C: out += '-'
            elif c in (0xC8, 0xCC): o += 2 + u16(cmd, o)
            elif c in (0xE0, 0xE1, 0xE2, 0xE3, 0xE6, 0xE7): o += 4
            elif c in (0xEA, 0xEB, 0xEE, 0xEF): o += 2 + u16(cmd, o)
        return out
    pos, topics = 12, []
    while pos != -1 and pos >> 14 < len(blocks):
        h = read(pos, 21)
        if len(h) < 21: break
        size, len2, _, nxt, len1 = struct.unpack('<5i', h[:20])
        rec = read(pos, size)
        t2 = rec[len1:]
        if len2 > len(t2): t2 = expand(t2)
        strings = t2[:len2].decode('cp1252').split('\0')
        if h[20] == 2: topics.append([strings[0], ''])
        elif h[20] == 0x20: topics[-1][1] += paragraph(rec[21:len1], strings)
        pos = nxt
    pages = []
    for title, body in topics:
        if not body.strip(): continue
        body = re.sub(r'([.:]) \t', r'\1\n', body)
        body = re.sub(r'use the \n(TAB|LEFT)\t', r'use the \1', body)
        lines = [x.rstrip() for x in body.split('\n')]
        pages.append('\r\n'.join([lines[0], ''] + [x for x in lines[1:] if x.strip()]))
    return '\f'.join(pages)


SRC, OUT = sys.argv[1], sys.argv[2]
d = open(SRC, 'rb').read()
n = struct.unpack_from('<I', d, 0x3C)[0]
w = lambda o: struct.unpack_from('<H', d, o)[0]
os.makedirs(OUT, exist_ok=True)
rt = n + w(n + 0x24); sh = w(rt); p = rt + 2
bitmaps, icons, group = {}, {}, None
while w(p):
    t, c = w(p), w(p + 2); p += 8
    for _ in range(c):
        o, l, _, r = struct.unpack_from('<4H', d, p); p += 12
        b = d[o << sh:(o + l) << sh]
        if t == 0x8002: bitmaps[r & 0x7FFF] = b
        if t == 0x8003: icons[r & 0x7FFF] = b
        if t == 0x800E: group = b
rc = []
for i, b in sorted(bitmaps.items()):
    # Old 12-byte header with RGB triples; rc.exe wants the 40-byte one.
    hs = struct.unpack_from('<I', b)[0]
    if hs == 12:
        W, H, planes, bpp = struct.unpack_from('<4H', b, 4)
        k = 1 << bpp
        pal = b''.join(b[12 + 3 * j:15 + 3 * j] + b'\0' for j in range(k))
        start = 12 + 3 * k
    else:
        W, H, planes, bpp, comp, _, _, _, used, _ = struct.unpack_from('<iiHHIIiiII', b, 4)
        assert hs == 40 and not comp, i
        start = 40 + 4 * (used or 1 << bpp)
        pal = b[40:start].ljust(4 << bpp, b'\0')
    size = (W * bpp + 31) // 32 * 4 * H
    bits = b[start:start + size]
    assert len(bits) == size, i
    head = struct.pack('<IiiHHIIiiII', 40, W, H, 1, bpp, 0, size, 0, 0, 0, 0) + pal
    open(f'{OUT}/bm{i:03d}.bmp', 'wb').write(
        b'BM' + struct.pack('<IHHI', 14 + len(head) + size, 0, 0, 14 + len(head)) + head + bits)
    rc.append(f'{i} BITMAP "res\\\\bm{i:03d}.bmp"')
cnt = struct.unpack_from('<H', group, 4)[0]
hdr, body, off = b'', b'', 6 + 16 * cnt
for k in range(cnt):
    e = struct.unpack_from('<BBBBHHIH', group, 6 + 14 * k)
    img = icons[e[7]][:e[6]]
    hdr += struct.pack('<BBBBHHII', *e[:6], len(img), off); off += len(img); body += img
open(f'{OUT}/sol.ico', 'wb').write(group[:6] + hdr + body)
open(f'{OUT}/help.txt', 'wb').write(help_text(sys.argv[3]).encode('cp1252') + b'\0')
rc.append('1 ICON "res\\\\sol.ico"')
rc.append('1 RCDATA "res\\\\help.txt"')
open(f'{OUT}/cards.rc', 'w').write('\n'.join(rc) + '\n')
print(len(bitmaps), 'bitmaps,', cnt, 'icons')
