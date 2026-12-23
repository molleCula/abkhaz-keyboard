"""Draws docs/keyboard.png from the built layout, so the picture cannot drift from it.

Run after build.sh. Needs pefile, Pillow and the DejaVu fonts.
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from windows_tables import DEAD, NONE, XKB_KEYS, load

keys, _ = load(ROOT / 'dist/amd64/kbdapswa.dll')
by_name = {name: keys[vk] for vk, name in XKB_KEYS.items()}
latin = {name: chr(vk) for vk, name in XKB_KEYS.items() if 0x41 <= vk <= 0x5A}

U, GAP, PAD = 112, 8, 28
ABKHAZ = set('ҞҾҼҨЏӘҬҶԤҴҚҲӠӶ')
BG, KEY, SIDE, INK, GREY = '#eef0f2', '#ffffff', '#d5d9de', '#1b1f24', '#8a929c'
GREEN, GREEN_FILL, RED, ORANGE_FILL = '#00843f', '#e3f4ea', '#c8102e', '#ffe2b8'


def font(size, bold=False):
    return ImageFont.truetype(f'DejaVuSans{"-Bold" if bold else ""}.ttf', size)


img = Image.new('RGB', (PAD * 2 + 15 * U - GAP, PAD * 2 + 5 * U - GAP), BG)
d = ImageDraw.Draw(img)


def cap(x, y, width, fill=KEY):
    box = [PAD + x * U, PAD + y * U, PAD + (x + width) * U - GAP, PAD + (y + 1) * U - GAP]
    d.rounded_rectangle(box, radius=12, fill=fill, outline='#c3c8ce', width=2)
    return box


def modifier(x, y, width, label, colour=INK, fill=SIDE):
    l, t, r, b = cap(x, y, width, fill)
    d.text(((l + r) / 2, (t + b) / 2), label, font=font(22), fill=colour, anchor='mm')


def key(x, y, name, width=1):
    attributes, chars = by_name[name]
    plain, shift, alt = chars[0], chars[1], chars[3]
    dead = plain == DEAD
    letter = attributes & 1
    abkhaz = letter and chr(shift) in ABKHAZ
    l, t, r, b = cap(x, y, width, ORANGE_FILL if dead else GREEN_FILL if abkhaz else KEY)
    if letter:
        d.text((l + 40, t + 46), chr(shift), font=font(48), fill=GREEN if abkhaz else INK, anchor='mm')
    elif dead:  # Shift on top, the dead key itself below
        d.text((l + 38, t + 30), chr(shift), font=font(28), fill=INK, anchor='mm')
        d.text((l + 38, t + 74), '`' if name == 'TLDE' else '\\', font=font(36, True), fill=INK, anchor='mm')
    else:
        d.text((l + 34, t + 30), chr(shift), font=font(28), fill=INK, anchor='mm')
        d.text((l + 34, t + 74), chr(plain), font=font(32), fill=INK, anchor='mm')
    if name in latin:
        d.text((r - 14, t + 18), latin[name], font=font(18), fill=GREY, anchor='mm')
    if alt != NONE:  # typed with AltGr
        shown = chr(chars[4]) if letter or alt == 0x451 else chr(alt)
        d.text((r - 26, b - 28), shown, font=font(34, True), fill=RED, anchor='mm')


def row(y, names, x):
    for name in names:
        key(x, y, name)
        x += 1
    return x


x = row(0, ['TLDE'] + [f'AE{i:02}' for i in range(1, 13)], 0)
modifier(x, 0, 2, 'Backspace')
modifier(0, 1, 1.5, 'Tab')
x = row(1, [f'AD{i:02}' for i in range(1, 13)], 1.5)
key(x, 1, 'BKSL', 1.5)
modifier(0, 2, 1.75, 'Caps Lock')
x = row(2, [f'AC{i:02}' for i in range(1, 12)], 1.75)
modifier(x, 2, 2.25, 'Enter')
modifier(0, 3, 2.25, 'Shift')
x = row(3, [f'AB{i:02}' for i in range(1, 11)], 2.25)
modifier(x, 3, 2.75, 'Shift')
modifier(0, 4, 1.5, 'Ctrl')
modifier(1.5, 4, 1.25, 'Win')
modifier(2.75, 4, 1.25, 'Alt')
modifier(4, 4, 7, '')
modifier(11, 4, 1.5, 'AltGr', '#ffffff', RED)
modifier(12.5, 4, 1.25, 'Win')
modifier(13.75, 4, 1.25, 'Ctrl')

img.save(Path(__file__).with_name('keyboard.png'))
