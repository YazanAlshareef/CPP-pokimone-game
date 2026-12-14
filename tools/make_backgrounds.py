"""Draws the five screen backgrounds in assets/ from scratch.

Everything is generated from gradients, shapes and the game's own creature
images, so no outside artwork is used. Run from the repository folder:

    python3 tools/make_backgrounds.py

Needs Pillow and numpy.
"""
import math
import random
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

W, H = 1200, 900
ASSETS = Path("assets")
FONT = str(ASSETS / "LiberationSans-Regular.ttf")
TYPES = ["fire", "water", "earth", "electric", "air", "cyberpunk",
         "shadow", "magic", "ice", "scorpion", "tsunami", "lava"]
TYPE_COLORS = [(255, 120, 40), (60, 160, 255), (150, 110, 60), (255, 220, 60),
               (190, 230, 240), (255, 60, 200), (150, 80, 220), (230, 200, 90),
               (140, 220, 255), (200, 80, 60), (40, 110, 200), (255, 70, 30)]


def gradient(top, bottom, w=W, h=H):
    t = np.linspace(0, 1, h)[:, None, None]
    a = np.array(top, float)[None, None, :]
    b = np.array(bottom, float)[None, None, :]
    img = a + (b - a) * t
    return Image.fromarray(np.repeat(img, w, axis=1).astype(np.uint8), "RGB")


def glow(img, xy, radius, color, strength=1.0):
    """Soft round glow, blurred at quarter size to stay cheap."""
    small = Image.new("RGB", (W // 4, H // 4), (0, 0, 0))
    d = ImageDraw.Draw(small)
    x, y = xy[0] / 4, xy[1] / 4
    r = radius / 4
    d.ellipse([x - r, y - r, x + r, y + r], fill=tuple(int(c * strength) for c in color))
    small = small.filter(ImageFilter.GaussianBlur(r * 0.6))
    big = small.resize((W, H), Image.BILINEAR)
    a = np.asarray(img, np.int16) + np.asarray(big, np.int16)
    return Image.fromarray(np.clip(a, 0, 255).astype(np.uint8), "RGB")


def stars(img, n, seed, ymax=None):
    rnd = random.Random(seed)
    d = ImageDraw.Draw(img)
    for _ in range(n):
        x, y = rnd.randrange(W), rnd.randrange(ymax or H)
        r = rnd.choice([1, 1, 1, 2, 2, 3])
        c = rnd.choice([(255, 255, 255), (200, 220, 255), (255, 230, 180)])
        d.ellipse([x - r, y - r, x + r, y + r], fill=c)
    return img


def ridge(img, base, amp, color, seed, step=40, freq=1.0):
    rnd = random.Random(seed)
    d = ImageDraw.Draw(img)
    ph = [rnd.random() * 6 for _ in range(3)]
    pts = []
    for x in range(0, W + step, step):
        y = base - amp * (0.5 * math.sin(x / 210 * freq + ph[0]) +
                          0.3 * math.sin(x / 97 * freq + ph[1]) +
                          0.2 * math.sin(x / 41 * freq + ph[2]))
        pts.append((x, y))
    d.polygon(pts + [(W, H), (0, H)], fill=color)
    return img


def thumb(name, size, ring):
    im = Image.open(ASSETS / f"{name}.png").convert("RGB")
    w, h = im.size
    box = int(w * 0.8)
    left = (w - box) // 2
    top = int(h * 0.04)
    im = im.crop((left, top, left + box, top + box)).resize((size, size), Image.LANCZOS)
    mask = Image.new("L", (size * 4, size * 4), 0)
    ImageDraw.Draw(mask).ellipse([0, 0, size * 4 - 1, size * 4 - 1], fill=255)
    mask = mask.resize((size, size), Image.LANCZOS)
    out = Image.new("RGBA", (size + 12, size + 12), (0, 0, 0, 0))
    big = Image.new("RGBA", (out.width * 4, out.height * 4), (0, 0, 0, 0))
    ImageDraw.Draw(big).ellipse([0, 0, big.width - 1, big.height - 1], fill=ring + (255,))
    out = big.resize(out.size, Image.LANCZOS)
    out.paste(im, (6, 6), mask)
    return out


def text_center(d, y, s, size, fill, shadow=True):
    f = ImageFont.truetype(FONT, size)
    w = d.textlength(s, font=f)
    x = (W - w) / 2
    if shadow:
        d.text((x + 3, y + 4), s, font=f, fill=(0, 0, 0), )
    d.text((x, y), s, font=f, fill=fill)


def welcome():
    img = gradient((18, 14, 48), (96, 40, 110))
    img = stars(img, 260, 1, 560)
    img = glow(img, (600, 400), 330, (120, 60, 200), 0.9)
    img = glow(img, (600, 400), 160, (255, 170, 90), 0.5)
    img = ridge(img, 660, 70, (30, 20, 70), 2)
    img = ridge(img, 730, 60, (20, 14, 52), 3)
    d = ImageDraw.Draw(img)
    # emblem: three rings and a diamond
    for r, wd in [(210, 6), (178, 3), (140, 8)]:
        d.ellipse([600 - r, 400 - r, 600 + r, 400 + r], outline=(255, 214, 140), width=wd)
    d.polygon([(600, 290), (690, 400), (600, 510), (510, 400)], fill=(255, 214, 140))
    d.polygon([(600, 320), (660, 400), (600, 480), (540, 400)], fill=(120, 50, 170))
    text_center(d, 40, "WELCOME, TRAINER", 78, (255, 240, 210))
    text_center(d, 130, "ELEMENT ARENA", 44, (255, 190, 120))
    # creature row
    size = 64
    gap = 14
    total = 12 * (size + 12) + 11 * gap
    x0 = (W - total) // 2
    for i, name in enumerate(TYPES):
        t = thumb(name, size, TYPE_COLORS[i])
        img.paste(t, (x0 + i * (size + 12 + gap), 690), t)
    d = ImageDraw.Draw(img)
    text_center(d, 810, "Algorithm Avengers", 30, (230, 210, 255))
    return img


def trainer():
    img = gradient((255, 196, 120), (255, 238, 205))
    img = glow(img, (900, 220), 260, (255, 160, 60), 0.5)
    img = ridge(img, 560, 90, (231, 168, 98), 4)
    img = ridge(img, 650, 80, (118, 160, 86), 5)
    img = ridge(img, 760, 70, (70, 128, 80), 6)
    d = ImageDraw.Draw(img)
    rnd = random.Random(7)
    for _ in range(40):
        x, y, r = rnd.randrange(W), rnd.randrange(60, 540), rnd.randrange(4, 12)
        c = rnd.choice(TYPE_COLORS)
        d.ellipse([x - r, y - r, x + r, y + r], fill=c)
    return img


def selection():
    img = gradient((14, 30, 52), (24, 70, 86))
    d = ImageDraw.Draw(img, "RGBA")
    r = 46
    for row in range(-1, 12):
        for col in range(-1, 14):
            cx = col * r * 1.73 + (r * 0.865 if row % 2 else 0)
            cy = row * r * 1.5
            pts = [(cx + r * 0.95 * math.cos(math.radians(60 * k + 30)),
                    cy + r * 0.95 * math.sin(math.radians(60 * k + 30))) for k in range(6)]
            d.polygon(pts, outline=(120, 220, 230, 46))
    img = glow(img, (600, 260), 380, (40, 150, 170), 0.5)
    return img


def nickname():
    img = gradient((52, 26, 84), (22, 16, 52))
    img = stars(img, 200, 8)
    img = glow(img, (950, 360), 300, (160, 80, 220), 0.7)
    d = ImageDraw.Draw(img, "RGBA")
    for i in range(12):
        a = i / 12 * math.tau
        x, y = 950 + math.cos(a) * 260, 360 + math.sin(a) * 260
        d.ellipse([x - 9, y - 9, x + 9, y + 9], fill=TYPE_COLORS[i] + (230,))
    d.ellipse([950 - 260, 360 - 260, 950 + 260, 360 + 260], outline=(255, 255, 255, 60), width=3)
    return img


def battle():
    top = gradient((26, 20, 70), (250, 150, 90), h=470)
    img = Image.new("RGB", (W, H), (20, 14, 40))
    img.paste(top, (0, 0))
    img = stars(img, 150, 9, 260)
    img = glow(img, (600, 440), 380, (255, 170, 100), 0.7)
    img = ridge(img, 420, 80, (62, 40, 100), 10, freq=1.4)
    img = ridge(img, 462, 50, (42, 28, 78), 11)
    floor = gradient((70, 52, 120), (28, 22, 56), h=H - 470)
    img.paste(floor, (0, 470))
    d = ImageDraw.Draw(img, "RGBA")
    # two pads where the creatures stand
    for cx, col in [(300, (90, 200, 255)), (900, (255, 120, 90))]:
        for rx, ry, al in [(200, 46, 60), (160, 36, 90), (110, 25, 140)]:
            d.ellipse([cx - rx, 600 - ry, cx + rx, 600 + ry], outline=col + (al + 40,), width=5, fill=col + (al // 3,))
    for i in range(1, 8):
        y = 470 + (i ** 1.7) * 8
        d.line([(0, y), (W, y)], fill=(255, 255, 255, 14), width=2)
    return img


if __name__ == "__main__":
    for name, fn in [("welcome_bg", welcome), ("trainer_bg", trainer),
                     ("selection_bg", selection), ("nickname_bg", nickname),
                     ("battle_bg", battle)]:
        fn().save(ASSETS / f"{name}.png")
        print("wrote", name)
