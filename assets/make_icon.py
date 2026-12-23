"""Draws apswa.ico, a round icon with the flag of Abkhazia. Needs Pillow; run after editing."""
import math
from pathlib import Path
from PIL import Image, ImageDraw

S = 1024
GREEN, WHITE, RED = (0, 146, 70), (255, 255, 255), (212, 17, 34)

img = Image.new('RGB', (S, S), WHITE)
d = ImageDraw.Draw(img)

# Seven stripes, green outermost.
for i in range(0, 7, 2):
    d.rectangle([0, i * S / 7, S, (i + 1) * S / 7], fill=GREEN)

# Red canton over the top three stripes, wide enough to stay readable inside the circle.
d.rectangle([0, 0, 0.66 * S, 4 * S / 7], fill=RED)

def star(cx, cy, r):
    pts = []
    for k in range(10):
        a = -math.pi / 2 + k * math.pi / 5
        q = r if k % 2 == 0 else r * 0.42
        pts.append((cx + q * math.cos(a), cy + q * math.sin(a)))
    d.polygon(pts, fill=WHITE)

# Arc of seven stars.
cx, cy = 0.385 * S, 0.385 * S
for k in range(7):
    a = math.radians(180 + k * 30)
    star(cx + 0.205 * S * math.cos(a), cy + 0.205 * S * math.sin(a), 0.036 * S)

# Open right hand, palm forward.
def finger(x0, y0, x1, y1, w):
    d.line([x0 * S, y0 * S, x1 * S, y1 * S], fill=WHITE, width=int(w * S))
    for x, y in ((x0, y0), (x1, y1)):
        d.ellipse([(x - w / 2) * S, (y - w / 2) * S, (x + w / 2) * S, (y + w / 2) * S], fill=WHITE)

finger(0.335, 0.435, 0.323, 0.300, 0.034)
finger(0.375, 0.430, 0.375, 0.270, 0.035)
finger(0.415, 0.432, 0.424, 0.290, 0.034)
finger(0.450, 0.445, 0.470, 0.345, 0.031)
finger(0.335, 0.480, 0.275, 0.400, 0.038)   # thumb
d.rounded_rectangle([0.318 * S, 0.400 * S, 0.466 * S, 0.525 * S], radius=0.045 * S, fill=WHITE)

mask = Image.new('L', (S, S), 0)
ImageDraw.Draw(mask).ellipse([8, 8, S - 8, S - 8], fill=255)
icon = img.convert('RGBA')
# A thin ring keeps the white stripes visible on light backgrounds.
ImageDraw.Draw(icon).ellipse([8, 8, S - 8, S - 8], outline=(0, 90, 45, 255), width=16)
icon.putalpha(mask)

sizes = [(n, n) for n in (16, 24, 32, 48, 64, 128, 256)]
icon = icon.resize((256, 256), Image.LANCZOS)
icon.save(Path(__file__).with_name('apswa.ico'), sizes=sizes)
