"""Packs SOL/src/web and the original art into one file: SOL/build/Solitaire.html"""
import base64, json, os, struct, zlib
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'SOL')
RES, WEB = os.path.join(ROOT, 'src', 'res'), os.path.join(ROOT, 'src', 'web')
DX, DY = 71, 96

def bmp(path):
    b = open(path, 'rb').read()
    off, = struct.unpack_from('<I', b, 10)
    w, h, _, bpp = struct.unpack_from('<iiHH', b, 18)
    pal = [(b[54 + 4 * i + 2], b[54 + 4 * i + 1], b[54 + 4 * i], 255) for i in range(1 << bpp)]
    stride, mask = (w * bpp + 31) // 32 * 4, (1 << bpp) - 1
    return w, h, [[pal[b[off + (h - 1 - y) * stride + x * bpp // 8] >> (8 - bpp - x * bpp % 8) & mask]
                   for x in range(w)] for y in range(h)]

def png(w, h, rows):
    raw = b''.join(b'\0' + bytes(v for px in r for v in px) for r in rows)
    ch = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
    return (b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
            + ch(b'IDAT', zlib.compress(raw, 9)) + ch(b'IEND', b''))

CORNERS = [(x, y) for cx in (0, 1) for cy in (0, 1) for x, y in
           [(abs(cx * (DX - 1) - a), abs(cy * (DY - 1) - b)) for a, b in ((0, 0), (0, 1), (1, 0))]]

def card(i):
    """One picture the way the original puts it on the table."""
    w, h, px = bmp(os.path.join(RES, 'bm%03d.bmp' % i))
    if (w, h) != (DX, DY): return w, h, px
    black = (0, 0, 0, 255)
    if i <= 52 and (i - 1) % 13 < 10 and (i - 1) // 13 in (1, 2):        # red cards get a black outline
        for x in range(2, w - 2): px[0][x] = px[h - 1][x] = black
        for y in range(2, h - 2): px[y][0] = px[y][w - 1] = black
        for x, y in ((1, 1), (w - 2, 1), (1, h - 2), (w - 2, h - 2)): px[y][x] = black
    if i == 53:                                                          # AND-ed with the background
        px = [[c if c[:3] == (0, 0, 0) else (0, 0, 0, 0) for c in r] for r in px]
    for x, y in CORNERS: px[y][x] = (0, 0, 0, 0)
    return w, h, px

def icon_px():
    """The 16-color 32x32 icon with its mask."""
    b = open(os.path.join(RES, 'sol.ico'), 'rb').read()
    for k in range(struct.unpack_from('<H', b, 4)[0]):
        o = struct.unpack_from('<I', b, 6 + 16 * k + 12)[0]
        if struct.unpack_from('<H', b, o + 14)[0] == 4: break
    pal = [(b[o + 40 + 4 * i + 2], b[o + 41 + 4 * i], b[o + 40 + 4 * i], 255) for i in range(16)]
    x0, a0 = o + 104, o + 104 + 512
    return [[(0, 0, 0, 0) if b[a0 + (31 - y) * 4 + x // 8] >> (7 - x % 8) & 1
             else pal[b[x0 + (31 - y) * 16 + x // 2] >> (0 if x & 1 else 4) & 15] for x in range(32)] for y in range(32)]

def main():
    ids = [i for i in range(1, 69) if i != 66] + list(range(678, 685))
    cols, pos = 13, {}
    H = 6 * DY
    sheet = [[(0, 0, 0, 0)] * (cols * DX) for _ in range(H)]
    for n, i in enumerate(ids):
        w, h, px = card(i)
        x, y = n % cols * DX, n // cols * DY
        for r in range(h): sheet[y + r][x:x + w] = px[r]
        pos[i] = [x, y, w, h]
    b64 = lambda d: base64.b64encode(d).decode()
    read = lambda n: open(os.path.join(WEB, n), encoding='utf-8').read()
    text = open(os.path.join(RES, 'help.txt'), 'rb').read().rstrip(b'\0').decode('cp1252').replace('\r', '')
    page = read('page.html')
    for key, val in (('ICON', b64(png(32, 32, icon_px()))), ('ATLAS', b64(png(cols * DX, H, sheet))),
                     ('POS', json.dumps(pos, separators=(',', ':'))), ('HELP', json.dumps(text.split('\f')).replace('</', '<\\/')),
                     ('GAME', read('game.js')), ('UI', read('ui.js'))):
        page = page.replace('@' + key + '@', val, 1)
    os.makedirs(os.path.join(ROOT, 'build'), exist_ok=True)
    out = os.path.join(ROOT, 'build', 'Solitaire.html')
    open(out, 'w', encoding='utf-8', newline='\n').write(page)
    print(os.path.getsize(out) // 1024, 'kB')

if __name__ == '__main__': main()
