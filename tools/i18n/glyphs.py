import re, sys, os
from PIL import Image, ImageDraw, ImageFont
import tr

HERE = os.path.dirname(os.path.abspath(__file__))
INC = os.path.normpath(os.path.join(HERE, '..', '..', 'include'))
DEJAVU_MONO = '/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf'
CJK_TTC = '/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc'

def all_strings():
    for k, v in tr.T.items():
        for s in v:
            if not s.startswith('RAW:'): yield s
    for row in tr.PAGE2:
        for s in row: yield s
    for s in tr.LANG_NAMES: yield s

def ext_set(): return set(chr(c) for c in tr.EXT8_CP)

# ---- read existing cfont16 index set ----
src = open(f'{INC}/oledfont.h', encoding='utf-8', errors='replace').read()
cfont_start = src.index('cfont16[] =')
existing = set(re.findall(r'"([^"\\]+)"\s*,\s*/\*\s*\d+\s*\*/', src[cfont_start:]))
existing_cnt = len(re.findall(r'/\*\s*\d+\s*\*/', src[cfont_start:]))
print('existing cfont16 entries:', existing_cnt, 'parsed chars:', len(existing))

need_cjk = []
bad = set()
for s in all_strings():
    for ch in s:
        cp = ord(ch)
        if 32 <= cp <= 126: continue
        if ch in ext_set(): continue
        if ch in existing:
            continue
        if 0x3000 <= cp <= 0x9FFF or 0x30A0 <= cp <= 0x30FF:
            if ch not in need_cjk: need_cjk.append(ch)
        else:
            bad.add(ch)
print('unsupported chars:', bad or 'none')
print('new CJK glyphs needed:', len(need_cjk), ''.join(need_cjk))
if bad: sys.exit(1)

# ---- 8x16 ext glyphs (DejaVu Sans Mono, baseline row 12) ----
def pack8(img):
    px = img.load(); out = []
    for page in range(2):
        for col in range(8):
            b = 0
            for r in range(8):
                if px[col, page*8+r] > 127: b |= 1 << r
            out.append(b)
    return out

font8 = ImageFont.truetype(DEJAVU_MONO, 13)
ext_bytes = []
for cp in tr.EXT8_CP:
    ch = chr(cp)
    img = Image.new('L', (8, 16), 0)
    d = ImageDraw.Draw(img)
    adv = font8.getlength(ch)
    x0 = int(round((8 - adv) / 2))
    d.text((x0, 12), ch, font=font8, fill=255, anchor='ls')
    ext_bytes.append(pack8(img))

# ---- 16x16 CJK glyphs (Noto Sans CJK SC, index chosen by name) ----
def find_sc_index():
    for i in range(20):
        try:
            f = ImageFont.truetype(CJK_TTC, 16, index=i)
        except Exception:
            break
        fam, sty = f.getname()
        if 'SC' in fam and sty == 'Regular': return i
    raise SystemExit('Noto Sans CJK SC not found')
SC = find_sc_index()

def cjk_bytes(ch):
    size = 16
    while True:
        f = ImageFont.truetype(CJK_TTC, size, index=SC)
        l, t, r, b = f.getbbox(ch, anchor='la')
        w, h = r - l, b - t
        if (w <= 16 and h <= 16) or size <= 10: break
        size -= 1
    img = Image.new('L', (16, 16), 0)
    d = ImageDraw.Draw(img)
    x0 = (16 - w) // 2 - l
    y0 = (16 - h) // 2 - t
    d.text((x0, y0), ch, font=f, fill=255, anchor='la')
    px = img.load(); out = []
    for page in range(2):
        for col in range(16):
            b_ = 0
            for r in range(8):
                if px[col, page*8+r] > 110: b_ |= 1 << r
            out.append(b_)
    return out

cjk_new = [(ch, cjk_bytes(ch)) for ch in need_cjk]

# ---- write i18n_font8.h ----
lines = []
lines.append('#ifndef _I18N_FONT8_H_')
lines.append('#define _I18N_FONT8_H_')
lines.append('')
lines.append('// 自动生成（gen/glyphs.py）：8x16 拉丁字母(带重音)与西里尔字母字库，字节格式与 F8X16 相同')
lines.append('// 每个字符16字节：前8字节为上半页(第0-7行)的8列，后8字节为下半页(第8-15行)的8列，低位在上')
lines.append('#include <stdint.h>')
lines.append('')
lines.append('#define I18N_EXT8_COUNT %d' % len(tr.EXT8_CP))
lines.append('static const uint32_t ext8_cp[I18N_EXT8_COUNT] = {')
for i in range(0, len(tr.EXT8_CP), 8):
    lines.append('    ' + ', '.join('0x%04X' % c for c in tr.EXT8_CP[i:i+8]) + ',')
lines.append('};')
lines.append('')
lines.append('static const uint8_t F8X16_EXT[I18N_EXT8_COUNT][16] = {')
for cp, bts in zip(tr.EXT8_CP, ext_bytes):
    lines.append('    /* U+%04X */ {' % cp + ', '.join('0x%02X' % b for b in bts) + '},')
lines.append('};')
lines.append('')
lines.append('// 返回扩展字符在 F8X16_EXT 中的下标，未找到返回 -1')
lines.append('static inline int ext8_index(uint32_t cp)')
lines.append('{')
lines.append('    for (int i = 0; i < I18N_EXT8_COUNT; i++)')
lines.append('        if (ext8_cp[i] == cp) return i;')
lines.append('    return -1;')
lines.append('}')
lines.append('')
lines.append('#endif')
open('/home/claude/work/new/include/i18n_font8.h', 'w', encoding='utf-8').write('\n'.join(lines) + '\n')

# ---- append CJK glyphs to cfont16 in oledfont.h (CRLF file) ----
if cjk_new:
    idx0 = existing_cnt
    add = []
    for n, (ch, bts) in enumerate(cjk_new):
        add.append('        ' + ', '.join('0x%02X' % b for b in bts[:16]) + ',\r\n')
        add.append('        ' + ', '.join('0x%02X' % b for b in bts[16:]) + ', "%s", /*%d*/\r\n\r\n' % (ch, idx0 + n))
    end = src.index('};', cfont_start)
    src2 = src[:end] + ''.join(add) + src[end:]
    open(f'{INC}/oledfont.h', 'w', encoding='utf-8', newline='').write(src2)
print('cfont16 now has', existing_cnt + len(cjk_new), 'entries; ext8 glyphs:', len(ext_bytes))
