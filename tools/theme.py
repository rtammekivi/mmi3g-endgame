#!/usr/bin/env python3
"""The files of an HMI theme (research/THEME.md) from its directory, src/theme/<id>.

  theme.py files THEME STOCK FONT OUT   theme.properties and the images that differ from the stock ones in STOCK
                                        (lsd/images of efs-system), lettered in FONT, into OUT
  theme.py font THEME OUT               the theme's font.ttf with the HMI's private characters and line metrics
"""
import glob
import math
import os
import re
import shutil
import struct
import sys
import unicodedata
import zlib

import numpy as np
from PIL import Image, ImageDraw, ImageFont

ACCENT_KEYS = ("media", "car", "navigation", "phone")
ACCENTS = []


def properties(theme):
    """theme.properties, checked: the HMI skips a theme it cannot read."""
    path = os.path.join(theme, "theme.properties")
    name = os.path.basename(os.path.normpath(theme))
    if not re.fullmatch("[a-z0-9_-]{1,32}", name) or name == "original":
        sys.exit("%s: a theme's directory has a name of a-z, 0-9, _ and -, other than original" % theme)
    p = {}
    with open(path, encoding="ascii") as f:
        for line in f:
            line = line.strip()
            if line and line[0] != "#":
                key, eq, value = line.partition("=")
                if not eq or "\\" in value:
                    sys.exit("%s: %r is not key=value" % (path, line))
                p[key.strip()] = value.strip()
    if not 0 < len(p.get("name", "")) <= 20:
        sys.exit("%s: name has 1 to 20 characters" % path)
    for key in ACCENT_KEYS:
        if not re.fullmatch("[0-9A-Fa-f]{6}", p.get(key, "")):
            sys.exit("%s: %s is a colour, RRGGBB" % (path, key))
    if os.path.exists(os.path.join(theme, "font.ttf")) and not p.get("font"):
        sys.exit("%s: font is the family name of font.ttf" % path)
    ACCENTS[:] = [tuple(bytes.fromhex(p[key])) for key in ACCENT_KEYS]
    return p


# the stock accents and the hue range (degrees) their pixels lie in
STOCK = [((255, 110, 0), 13, 45), ((255, 0, 0), -14, 13), ((47, 155, 255), 196, 226), ((60, 252, 12), 84, 126)]
WHITE, TEXT, SECONDARY, DISABLED = (255, 255, 255), (0xD3, 0xD8, 0xE0), (0x98, 0xA1, 0xAE), (0x62, 0x6A, 0x76)
BASE, PANEL = (7, 8, 11), (14, 17, 22)
SS = 4
RAIL = 72
KEY_H = 86

# colours that mean something by themselves: road signs, photos, test pictures, tyre and fluid warnings
KEEP = {28188, 38009, 68271, 48018, 48019, 48020, 48090, 48091, 48092, 48101, 48102, 48103, 48104, 68137, 118002, 118003}

# control panel keys in the order of Theme.KEYS, with their Lucide outlines (ISC licence, theme/LICENSE-lucide)
KEYS = [
    ("NAV", 2, ["M10.03 15.76a3 3 0 0 0-1.8-1.8l-5.71-2.08a1 1 0 0 1 .1-1.8l17-7a1 1 0 0 1 1.3 1.3l-7 17a1 1 0 0 1-1.86-.04z"]),
    ("INFO", 2, ["M2 12a10 10 0 1 0 20 0a10 10 0 1 0-20 0", "M12 16v-4", "M12 8h.01"]),
    ("CAR", 1, ["m21 8-2 2-1.5-3.7A2 2 0 0 0 15.646 5H8.4a2 2 0 0 0-1.903 1.257L5 10 3 8", "M7 14h.01", "M17 14h.01",
                "M5 10H19a2 2 0 0 1 2 2V16a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V12a2 2 0 0 1 2-2z", "M5 18v2", "M19 18v2"]),
    ("SETUP", 1, ["M10 8h4", "M12 21v-9", "M12 8V3", "M17 16h4", "M19 12V3", "M19 21v-5", "M3 14h4", "M5 10V3", "M5 21v-7"]),
    ("RADIO", 0, ["M4.9 16.1C1 12.2 1 5.8 4.9 1.9", "M7.8 4.7a6.14 6.14 0 0 0-.8 7.5", "M10 9a2 2 0 1 0 4 0a2 2 0 1 0-4 0",
                  "M16.2 4.8c2 2 2.26 5.11.8 7.47", "M19.1 1.9a9.96 9.96 0 0 1 0 14.1", "M9.5 18h5", "m8 22 4-11 4 11"]),
    ("MEDIA", 0, ["M4 18a4 4 0 1 0 8 0a4 4 0 1 0-8 0", "M12 18V2l7 4"]),
    ("NAME", 3, ["M15 13a3 3 0 1 0-6 0", "M4 19.5v-15A2.5 2.5 0 0 1 6.5 2H19a1 1 0 0 1 1 1v18a1 1 0 0 1-1 1H6.5a1 1 0 0 1 0-5H20",
                 "M10 8a2 2 0 1 0 4 0a2 2 0 1 0-4 0"]),
    ("TEL", 3, ["M13.832 16.568a1 1 0 0 0 1.213-.303l.355-.465A2 2 0 0 1 17 15h3a2 2 0 0 1 2 2v3a2 2 0 0 1-2 2A18 18 0 0 1 2 4a2 2 0 0 1 2-2h3"
                "a2 2 0 0 1 2 2v3a2 2 0 0 1-.8 1.6l-.468.351a1 1 0 0 0-.292 1.233 14 14 0 0 0 6.392 6.384"]),
]


# function keys: the bitmaps of each in its states (normal, disabled, highlighted, pressed; None where a screen has none),
# with a Lucide outline or lettering
GLYPHS = {
    "pause": ["M15 3H18a1 1 0 0 1 1 1V20a1 1 0 0 1-1 1H15a1 1 0 0 1-1-1V4a1 1 0 0 1 1-1z", "M6 3H9a1 1 0 0 1 1 1V20a1 1 0 0 1-1 1H6a1 1 0 0 1-1-1V4a1 1 0 0 1 1-1z"],
    "next": ["M21 4v16", "M6.029 4.285A2 2 0 0 0 3 6v12a2 2 0 0 0 3.029 1.715l9.997-5.998a2 2 0 0 0 .003-3.432z"],
    "forward": ["M12 6a2 2 0 0 1 3.414-1.414l6 6a2 2 0 0 1 0 2.828l-6 6A2 2 0 0 1 12 18z", "M2 6a2 2 0 0 1 3.414-1.414l6 6a2 2 0 0 1 0 2.828l-6 6A2 2 0 0 1 2 18z"],
    "prev": ["M17.971 4.285A2 2 0 0 1 21 6v12a2 2 0 0 1-3.029 1.715l-9.997-5.998a2 2 0 0 1-.003-3.432z", "M3 20V4"],
    "rewind": ["M12 6a2 2 0 0 0-3.414-1.414l-6 6a2 2 0 0 0 0 2.828l6 6A2 2 0 0 0 12 18z", "M22 6a2 2 0 0 0-3.414-1.414l-6 6a2 2 0 0 0 0 2.828l6 6A2 2 0 0 0 22 18z"],
    "repeat": ["m17 2 4 4-4 4", "M3 11v-1a4 4 0 0 1 4-4h14", "m7 22-4-4 4-4", "M21 13v1a4 4 0 0 1-4 4H3"],
    "shuffle": ["m18 14 4 4-4 4", "m18 2 4 4-4 4", "M2 18h1.973a4 4 0 0 0 3.3-1.7l5.454-8.6a4 4 0 0 1 3.3-1.7H22", "M2 6h1.972a4 4 0 0 1 3.6 2.2",
                "M22 18h-6.041a4 4 0 0 1-3.3-1.8l-.359-.45"],
    "return": ["M9 14 4 9l5-5", "M4 9h10.5a5.5 5.5 0 0 1 5.5 5.5 5.5 5.5 0 0 1-5.5 5.5H11"],
}
FUNCTION_KEYS = [
    ("next", 18004, 18005, 18006, 18007), ("TEXT", 18008, 18009, 18010, 18011), ("SCAN", 18012, 18013, 18014, 18015), ("", 18016, None, 18017, 18018),
    ("prev", 18019, 18020, 18021, 18022), ("", 18023, 18024, 18025, 18026), ("next", 18027, 18028, 18029, 18030), ("TEXT", 18031, 18032, 18033, 18034),
    ("SCAN", 18035, 18036, 18037, 18038), ("INFO", 18039, 18040, 18041, 18042), ("", 18043, 18044, 18045, 18046), ("prev", 18047, 18048, 18049, 18050),
    ("", 18051, None, 18052, 18053), ("CH", 18061, 18062, 18063, 18064), ("next", 18065, 18066, 18067, 18068), ("", 18069, None, 18071, 18072),
    ("SCAN", 18073, 18074, 18075, 18076), ("INFO", 18077, 18078, 18079, 18080), ("TUNE", 18086, 18087, 18088, 18089),
    ("pause", 28007, 28008, 28009, 28010), ("forward", 28011, None, 28012, 28013), ("next", 28014, None, 28015, 28016), ("shuffle", 28017, None, 28018, 28019),
    ("", 28020, None, 28021, 28022), ("repeat", 28023, 28024, 28025, 28026), ("prev", 28027, None, 28028, 28029), ("rewind", 28030, None, 28031, 28032),
    ("CH", 28048, 28049, 28050, 28051), ("next", 28052, 28053, 28054, 28055), ("", 28056, 28057, 28058, 28059), ("EPG", 28060, 28061, 28062, 28063),
    ("TT", 28064, None, 28066, 28067), ("", None, 28065, None, None), ("prev", 28068, 28069, 28070, 28071), ("forward", 28097, 28098, 28099, 28100),
    ("next", 28101, 28102, 28103, 28104), ("", 28105, 28106, 28107, 28108), ("MENU", 28109, 28110, 28111, 28112), ("return", 28113, 28114, 28115, 28116),
    ("prev", 28117, 28118, 28119, 28120), ("rewind", 28121, 28122, 28123, 28124), ("forward", 28130, 28170, 28131, 28132), ("next", 28133, 28134, 28135, 28136),
    ("shuffle", 28137, 28138, 28139, 28140), ("INFO", 28141, 28142, 28143, 28144), ("repeat", 28145, 28146, 28147, 28148), ("prev", 28149, 28150, 28151, 28152),
    ("rewind", 28153, 28169, 28154, 28155), ("MENU", 28157, 28158, 28159, 28160), ("forward", None, 28164, None, None), ("next", None, 28165, None, None),
    ("shuffle", None, 28166, None, None), ("", None, 28167, None, None), ("prev", None, 28168, None, None), ("d", 28192, 28193, 28194, 28195),
]
FUNCTION_KEY = 72
FAN = ["M10.827 16.379a6.082 6.082 0 0 1-8.618-7.002l5.412 1.45a6.082 6.082 0 0 1 7.002-8.618l-1.45 5.412a6.082 6.082 0 0 1 8.618 7.002l-5.412-1.45a6.082 6.082 0 0 1-7.002 8.618l1.45-5.412Z", "M12 12v.01"]


def strokes(d):
    """An SVG path as polylines."""
    from fontTools.pens.recordingPen import RecordingPen
    from fontTools.svgLib.path import parse_path
    pen = RecordingPen()
    parse_path(d, pen)
    out = []
    for op, a in pen.value:
        if op == "moveTo":
            out.append([a[0]])
        elif op == "lineTo":
            out[-1].append(a[0])
        elif op in ("curveTo", "qCurveTo"):
            p = [out[-1][-1], *a]
            if len(p) == 3:
                p = [p[0], tuple((p[0][i] + 2 * p[1][i]) / 3 for i in (0, 1)), tuple((p[2][i] + 2 * p[1][i]) / 3 for i in (0, 1)), p[2]]
            for k in range(1, 17):
                t = k / 16
                out[-1].append(tuple((1 - t) ** 3 * p[0][i] + 3 * (1 - t) ** 2 * t * p[1][i] + 3 * (1 - t) * t * t * p[2][i] + t ** 3 * p[3][i]
                                     for i in (0, 1)))
        elif op == "closePath":
            out[-1].append(out[-1][0])
    return out


def icon(paths, size, width=1.7):
    """Coverage mask of a 24-unit outline icon."""
    n = size * 8
    m = Image.new("L", (n, n))
    d = ImageDraw.Draw(m)
    k, r = n / 24, width * n / 48
    for path in paths:
        for line in strokes(path):
            p = [(x * k, y * k) for x, y in line]
            if len(p) > 1:
                d.line(p, fill=255, width=round(2 * r))
            for x, y in p:
                d.ellipse((x - r, y - r, x + r, y + r), fill=255)
    return m.resize((size, size), Image.LANCZOS)


class Canvas:
    """RGBA drawing with antialiased shapes."""

    def __init__(self, w, h):
        self.w, self.h = w, h
        self.im = Image.new("RGBA", (w, h))

    def put(self, mask, color, alpha=1.0):
        layer = Image.new("RGBA", (self.w, self.h), color + (0,))
        layer.putalpha(mask.point(lambda v: round(v * alpha)))
        self.im = Image.alpha_composite(self.im, layer)

    def shape(self, draw, color, alpha=1.0):
        m = Image.new("L", (self.w * SS, self.h * SS))
        draw(ImageDraw.Draw(m))
        self.put(m.resize((self.w, self.h), Image.BOX), color, alpha)

    def rect(self, x0, y0, x1, y1, color, alpha=1.0, r=0.0):
        self.shape(lambda d: d.rounded_rectangle((x0 * SS, y0 * SS, x1 * SS - 1, y1 * SS - 1), r * SS, fill=255), color, alpha)

    def frame(self, x0, y0, x1, y1, color, alpha=1.0, r=0.0, width=1):
        self.shape(lambda d: d.rounded_rectangle((x0 * SS, y0 * SS, x1 * SS - 1, y1 * SS - 1), r * SS, outline=255, width=width * SS), color, alpha)

    def ring(self, cx, cy, r, width, color, alpha=1.0):
        self.shape(lambda d: d.ellipse(((cx - r) * SS, (cy - r) * SS, (cx + r) * SS, (cy + r) * SS), outline=255, width=round(width * SS)), color, alpha)

    def disc(self, cx, cy, r, color, alpha=1.0):
        self.shape(lambda d: d.ellipse(((cx - r) * SS, (cy - r) * SS, (cx + r) * SS, (cy + r) * SS), fill=255), color, alpha)

    def line(self, pts, width, color, alpha=1.0):
        def draw(d):
            p = [(x * SS, y * SS) for x, y in pts]
            d.line(p, fill=255, width=round(width * SS), joint="curve")
            for x, y in (p[0], p[-1]):
                d.ellipse((x - width * SS / 2, y - width * SS / 2, x + width * SS / 2, y + width * SS / 2), fill=255)
        self.shape(draw, color, alpha)

    def mask_at(self, mask, x, y, color, alpha=1.0):
        m = Image.new("L", (self.w, self.h))
        m.paste(mask, (x, y))
        self.put(m, color, alpha)

    def gradient(self, color, alpha, x0=0, x1=None):
        """Horizontal fade: alpha(t) for t from 0 to 1 over x0..x1."""
        x1 = self.w if x1 is None else x1
        a = np.zeros((self.h, self.w))
        a[:, x0:x1] = [255 * alpha(t) for t in np.linspace(0, 1, x1 - x0)]
        self.put(Image.fromarray(a.round().astype("uint8")), color)


def hue(r, g, b):
    h = np.degrees(np.arctan2(math.sqrt(3) * (g - b), 2 * r - g - b)) % 360
    return np.where(h > 340, h - 360, h)


def recolour(im):
    """Stock accent pixels in the theme's shade: each is a share of the accent plus grey, and keeps both shares."""
    a = np.asarray(im.convert("RGBA")).astype(float)
    rgb = a[..., :3]
    hi, lo = rgb.max(-1), rgb.min(-1)
    h = hue(*(rgb[..., i] for i in range(3)))
    for (stock, h0, h1), new in zip(STOCK, ACCENTS):
        pick = (hi - lo > 24) & (h >= h0) & (h < h1)
        if not pick.any():
            continue
        share = np.clip((hi - lo)[pick] / (max(stock) - min(stock)), 0, 1)
        grey = np.clip(lo[pick] - share * min(stock), 0, 255)
        rgb[pick] = np.clip(share[:, None] * np.array(new) + grey[:, None], 0, 255)
    return Image.fromarray(a.round().astype("uint8"), "RGBA")


def off_black(im):
    """An icon on a black square as the icon alone: brightness becomes opacity."""
    a = np.asarray(im.convert("RGBA")).astype(float)
    hi = a[..., :3].max(-1)
    a[..., :3] *= (255 / np.maximum(hi, 1))[..., None]
    a[..., 3] *= hi / 255
    return Image.fromarray(np.clip(a, 0, 255).round().astype("uint8"), "RGBA")


def untab(im):
    """A status icon drawn in black on a coloured tab as the icon alone, in the text colour."""
    a = np.asarray(im.convert("RGBA")).astype(float)
    tab = a[..., :3].max(-1)[a[..., 3] > 250].max()
    ink = np.clip(1 - a[..., :3].max(-1) / tab, 0, 1) * (a[..., 3] > 200)
    out = np.zeros(a.shape)
    out[..., :3] = TEXT
    out[..., 3] = 255 * ink
    return Image.fromarray(out.round().astype("uint8"), "RGBA")


def function_key(glyph, state, accent, font_path):
    """A key of AbstractFunctionWheelWidget's row."""
    n = FUNCTION_KEY
    c = Canvas(n, n)
    if not glyph:
        return c.im
    (fc, fa), (rc, ra), color = [((WHITE, 0.065), (WHITE, 0.10), TEXT), ((WHITE, 0.03), (WHITE, 0.05), (0x46, 0x4C, 0x56)),
                                 ((accent, 0.26), (accent, 1.0), WHITE), ((accent, 1.0), (accent, 1.0), BASE)][state]
    c.rect(0, 0, n, n, fc, fa, r=10)
    c.frame(0, 0, n, n, rc, ra, r=10, width=2 if state == 2 else 1)
    if glyph in GLYPHS:
        c.mask_at(icon(GLYPHS[glyph], 32), (n - 32) // 2, (n - 32) // 2, color)
    elif glyph:
        m = Image.new("L", (n, n))
        ImageDraw.Draw(m).text((n / 2, n / 2), glyph, font=ImageFont.truetype(font_path, 21), fill=255, anchor="mm")
        c.put(m, color)
    return c.im


def band_scale(font_path):
    """The FM band for BandScaleWidget, 520 pixels for 87.5 to 108 MHz from x 20."""
    c = Canvas(560, 44)
    font = ImageFont.truetype(font_path, 16)
    c.rect(20, 21, 540, 22, WHITE, 0.28)
    for n in range(88, 109):
        x = 20 + round((n - 87.5) / 20.5 * 520)
        major = n % 4 == 0
        c.rect(x, 10 if major else 15, x + 1, 21, WHITE, 0.75 if major else 0.35)
        if major:
            m = Image.new("L", (560, 44))
            ImageDraw.Draw(m).text((x, 34), str(n), font=font, fill=255, anchor="mm")
            c.put(m, SECONDARY)
    return c.im


def band_pointer():
    c = Canvas(5, 26)
    c.rect(0, 0, 5, 26, ACCENTS[0], r=2.5)
    return c.im


def fade(t):
    return min(1, 4 * t, 4 * (1 - t))


def hairline(w, h, y, alpha=0.16, fade=fade):
    c = Canvas(w, 1)
    c.gradient(WHITE, lambda t: alpha * fade(t))
    out = Canvas(w, h)
    out.im.paste(c.im, (0, y))
    return out.im


def key_art(c, x, y, key, font, color, label):
    name, _, paths = KEYS[key]
    c.mask_at(icon(paths, 32), x + (RAIL - 32) // 2, y + 17, color)
    m = Image.new("L", (RAIL, 20))
    d = ImageDraw.Draw(m)
    d.text((RAIL / 2, 10), name, font=font, fill=255, anchor="mm")
    c.mask_at(m, x, y + 54, label)


def rail(corner, w, h, font, keys=True):
    """A corner's half of a side rail; the key positions are Theme.keyY's. The climate screens put their values on it, without keys."""
    c = Canvas(w, h)
    left, top = corner < 2, corner % 2 == 0
    x = 0 if left else w - RAIL
    y0, y1 = (21, h) if top else (0, 2 * KEY_H)
    c.rect(x, y0, x + RAIL, y1, PANEL)
    c.rect(x + RAIL - 1 if left else x, y0, x + RAIL if left else x + 1, y1, WHITE, 0.09)
    c.rect(x, y0 if top else y1 - 1, x + RAIL, y0 + 1 if top else y1, WHITE, 0.09)
    for i in range(2 if keys else 0):
        key_art(c, x, y0 + i * KEY_H, 2 * corner + i, font, DISABLED, DISABLED)
    return c.im


def lit_key(key, font):
    accent = ACCENTS[KEYS[key][1]]
    c = Canvas(RAIL, KEY_H)
    left = key < 4
    c.rect(0, 0, RAIL, KEY_H, PANEL)
    c.gradient(accent, lambda t: 0.30 * ((1 - t) if left else t) ** 1.6)
    c.rect(0 if left else RAIL - 3, 0, 3 if left else RAIL, KEY_H, accent)
    key_art(c, 0, 0, key, font, accent, WHITE)
    return c.im


INSET = 8  # Theme.SOFT_KEY_INSET


def lamp(corner, accent, lit):
    c = Canvas(82, 30)
    left, top = corner < 2, corner % 2 == 0
    x = 11 + INSET if left else 82 - 11 - INSET - 44 + (0 if top else 1)
    y = 4 if top else 15
    c.rect(x, y, x + 44, y + 3, accent, 1 if lit else 0.38, r=1.5)
    return c.im


def background(accent):
    """Near black, lit from below the frame in the section's colour as by the car's ambient light."""
    y, x = np.mgrid[0:480, 0:800].astype(float)
    glow = np.exp(-(((x - 400) / 330) ** 2 + ((y - 452) / 92) ** 2))
    top = np.exp(-(((x - 400) / 420) ** 2 + ((y - 190) / 190) ** 2))
    a = np.array(BASE) + top[..., None] * np.array((9, 11, 15)) + 0.17 * glow[..., None] * np.array(accent)
    bayer = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) / 16
    a += np.tile(bayer, (120, 200))[..., None]
    return Image.fromarray(np.clip(a, 0, 255).astype("uint8"), "RGB")


def row(accent):
    c = Canvas(624, 46)
    c.rect(0, 0, 624, 46, WHITE, 0.085, r=7)
    c.frame(0, 0, 624, 46, WHITE, 0.10, r=7)
    c.rect(0, 9, 4, 37, accent, r=2)
    return c.im


def field(w, h, accent, lit):
    c = Canvas(w, h)
    c.rect(0, 0, w, h, accent if lit else WHITE, 0.30 if lit else 0.07, r=6)
    c.frame(0, 0, w, h, accent if lit else WHITE, 0.95 if lit else 0.12, r=6)
    return c.im


def open_list(h, accent, lit):
    c = Canvas(450, h)
    c.rect(0, 0, 450, h, (24, 28, 35))
    if lit:
        c.rect(0, 0, 450, h, accent, 0.34)
    for y in range(49, h, 50):
        c.rect(0, y, 450, y + 1, WHITE, 0.10)
    return c.im


def dial(size, accent, k=1.0):
    """The face of a rotary control, its margin scaled by k; the HMI draws the pointer and scale around it."""
    c = Canvas(size, size)
    m, r, rim = size / 2, size / 2 - 1, 13 * k
    for i in range(24):
        t = i / 23
        c.disc(m, m, (r - rim) * (1 - 0.9 * t) + 1, tuple(round(18 + v * t) for v in (12, 14, 19)), 1 if i == 0 else 0.35)
    c.ring(m, m, r - rim + k, 2, accent, 0.85)
    c.ring(m, m, r, 2, WHITE, 0.55)
    return c.im


def tinted(mask, color):
    im = Image.new("RGBA", mask.size, color + (0,))
    im.putalpha(mask)
    return im


def popin(im):
    """The climate pop-ups' panel: the stock shape in the rails' colour with a quieter outline."""
    a = np.asarray(im.convert("RGBA")).astype(float)
    face = (a[..., 3] > 150) & (a[..., :3].max(-1) < 90)
    line = (a[..., 3] > 150) & ~face
    a[face, :3] = (20, 24, 31)
    a[line, :3] = a[line, :3] * 0.45
    return Image.fromarray(a.round().astype("uint8"), "RGBA")


def knob(face, rim):
    c = Canvas(32, 31)
    c.disc(16, 15.5, 14.5, face)
    c.ring(16, 15.5, 14.5, 1.5, rim, 0.8)
    return c.im


def chevron(w, h, pts, color, width=2.6):
    c = Canvas(w, h)
    c.line(pts, width, color)
    return c.im


def overlay(accent):
    """The traffic announcement bar: its text is black."""
    c = Canvas(512, 78)
    c.rect(1, 1, 507, 71, accent, r=9)
    return c.im


def per_accent(*ids):
    return [(i, accent) for group, accent in zip(ids, ACCENTS) for i in group]


def chrome(font_path):
    """The images drawn anew, by id. Accent order: media, car, navigation, phone."""
    font = ImageFont.truetype(font_path, 14)
    out = {}
    for i in (8010, 8121, 8124, 8267, 8290):
        out[i] = hairline(600, 18, 1)
    for i in (8011, 8122, 8125, 8268, 8291):
        out[i] = hairline(600, 17, 13)
    for i, accent in per_accent((8123,), (8126, 8269), (8292,), (8012,)):
        c = Canvas(600, 2)
        c.gradient(WHITE, lambda t: 0.13 * fade(t))
        c.rect(278, 0, 322, 2, accent)
        out[i] = c.im
    for i in (8078, 8371, 8438, 8486):
        out[i] = hairline(600, 49, 47, fade=lambda t: fade(max(0, (t - 0.44) / 0.56)))
    corners = [(8014, 8017, 8142, 8147, 8312), (8020, 8023, 8152, 8157, 8317), (8032, 8035, 8172, 8177, 8327), (8026, 8029, 8162, 8167, 8322)]
    big = [(68016, 68017), (68019, 68020), (68024, 68025), (68021, 68022)]
    for corner, ids in enumerate(corners):
        h = 195 if corner % 2 == 0 else 204
        im = rail(corner, 158 if corner % 2 == 0 else 157, h, font)
        for i in ids:
            out[i] = im
        for i, lit in zip(big[corner], (False, True)):
            w = 201 if corner % 2 == 0 else 200
            im2 = Image.new("RGBA", (w, 195 if corner % 2 == 0 else 205))
            im2.paste(rail(corner, im.width, h, font, False), (0 if corner < 2 else w - im.width, 0))
            bar = lamp(corner, ACCENTS[1], lit)
            im2.alpha_composite(bar, (0 if corner < 2 else w - 82, 9 if corner % 2 == 0 else 158))
            out[i] = im2
    lamps = [((8144, 8145), (8149, 8150), (8314, 8315), (8016, 8018)), ((8154, 8155), (8159, 8160), (8319, 8320), (8022, 8024)),
             ((8174, 8175), (8180, 8181), (8329, 8330), (8034, 8036)), ((8164, 8165), (8169, 8170), (8324, 8325), (8028, 8030))]
    for corner, groups in enumerate(lamps):
        for (dim, lit), accent in zip(groups, ACCENTS):
            out[dim], out[lit] = lamp(corner, accent, False), lamp(corner, accent, True)
    # the curved lamps of the cars with the keys around the knob; a few map screens have no others
    curved = [((8141, 8143), (8146, 8148), (8311, 8313), (8013, 8015)), ((8151, 8153), (8156, 8158), (8316, 8318), (8019, 8021)),
              ((8171, 8173), (8176, 8178, 8179), (8326, 8328), (8031, 8033)), ((8161, 8163), (8166, 8168), (8321, 8323), (8025, 8027))]
    for corner, groups in enumerate(curved):
        for ids, accent in zip(groups, ACCENTS):
            for i in ids:
                out[i] = Image.new("RGBA", (90, 120))
                out[i].paste(lamp(corner, accent, i == ids[-1]), (0, 0))
    for i, accent in per_accent((8182,), (8037, 8242), (8331,), (8038,)):
        out[i] = overlay(accent)
    for i, accent in per_accent((8127,), (8129,), (8293,), (8073,)):
        out[i] = chevron(30, 13, [(7, 9), (15, 3), (23, 9)], accent)
    for i, accent in per_accent((8128, 8373), (8130, 8489), (8294, 8441), (8074, 8081)):
        out[i] = chevron(30, 13, [(7, 4), (15, 10), (23, 4)], accent)
    # Stock draws a call as two handsets, each up or down, on a line. Here the line is one handset and the two are empty.
    for i, w, h, size in ((38010, 133, 42, 42), (38007, 242, 29, 29)):
        c = Canvas(w, h)
        c.mask_at(icon(KEYS[7][2], size), (w - size) // 2, (h - size) // 2, ACCENTS[3])
        out[i] = c.im
    for i, w, h in ((38005, 133, 42), (38006, 80, 125), (38008, 80, 125)):
        out[i] = Image.new("RGBA", (w, h))
    for i, x in ((68027, 0), (68028, 0), (68036, 4), (68037, 4)):  # the climate screens' left and right zone markers
        c = Canvas(80, 20)
        c.rect(x, 8, x + 76, 12, ACCENTS[1] if i in (68027, 68036) else WHITE, 1 if i in (68027, 68036) else 0.14, r=2)
        out[i] = c.im
    for i, size in ((68145, 86), (68178, 116), (68179, 116), (68180, 116), (68181, 116)):
        out[i] = dial(size, ACCENTS[1], 0.5)
    out[68179].alpha_composite(tinted(icon(FAN, 64), SECONDARY), (26, 26))
    for i, accent in ((8520, ACCENTS[1]), (8568, ACCENTS[2])):  # the wait and progress discs
        c = Canvas(140, 140)
        c.disc(70, 70, 69, accent, 0.28)
        c.ring(70, 70, 69, 2, accent)
        out[i] = c.im
    for i in (38000, 38001, 38020):
        out[i] = Image.new("RGBA", (61, 23))
    for i in (38002, 38003, 38018):
        out[i] = Image.new("RGBA", (41, 57))
    out[118014] = chevron(30, 13, [(7, 9), (15, 3), (23, 9)], ACCENTS[2])
    for ids, color in (((8096, 8102, 8139, 8140, 8361), SECONDARY), ((8097, 8103), DISABLED), ((8098, 8104), WHITE)):
        for i in ids:
            out[i] = chevron(25, 29, [(9, 6), (17, 14.5), (9, 23)], color)
    for i, accent in per_accent((8372, 18082, 28047, 108006), ( 8241, 8487, 68000, 68001, 68056, 118001), (8439, 8556), (8079, 38017)):
        out[i] = dial(210, accent)
    for i in (8240, 18081):
        out[i] = Image.new("RGBA", (225, 225))
    for ids, face, rim in (((8270, 8358, 8444, 8541, 8542, 18058, 28044, 68270, 108000, 108003), (44, 50, 60), SECONDARY),
                           ((8271, 8359, 18059, 28045, 108001, 108004), (26, 30, 37), DISABLED),
                           ((8272, 8360, 18060, 28046, 108002, 108005), TEXT, WHITE)):
        for i in ids:
            out[i] = knob(face, rim)
    for i, accent in per_accent((8370,), (8488, 118016), (8437, 8440), (8080, 8101)):
        out[i] = field(493, 45, accent, True)
    for i in (8099, 8100, 8118, 8120, 8133, 8137, 8435, 8436, 118015):
        out[i] = field(493, 45, WHITE, False)
    for i, accent in per_accent((), (), (8447,), (8475,)):
        out[i] = field(493, 95, accent, True)
    for i in (8445, 8446, 8473, 8474):
        out[i] = field(493, 95, WHITE, False)
    for i in (8116, 8131, 8135, 8355):
        out[i] = open_list(300, WHITE, False)
    for i in (8117, 8132, 8136, 8356):
        out[i] = open_list(50, WHITE, False)
    for i, accent in per_accent((8134,), (8138,), (8357,), (8119,)):
        out[i] = open_list(50, accent, True)
    for glyph, *ids in FUNCTION_KEYS:
        for state, i in enumerate(ids):
            if i:
                out[i] = function_key(glyph, state, ACCENTS[0], font_path)
    for i in (8554, 8555):
        out[i] = Image.new("RGBA", (290, 290))
    for n, accent in enumerate(ACCENTS):
        out[8640 + n] = background(accent)
        out[8644 + n] = row(accent)
    out[8656], out[8657] = band_scale(font_path), band_pointer()
    for n in range(len(KEYS)):
        out[8648 + n] = lit_key(n, font)
    return out


TABS = {*range(8048, 8060), *range(8061, 8064), *range(8191, 8203), *range(8204, 8207), *range(8251, 8263), *range(8264, 8267),
        *range(8338, 8350), *range(8351, 8354), 8442, 8443}
ON_BLACK = {*range(8067, 8073), *range(8075, 8078), *range(8105, 8116), *range(8448, 8454), *range(8470, 8473)}


def save(im, path):
    im.save(path, optimize=True)
    if im.mode == "RGB":
        # the dithered backgrounds pack better with every row filtered by its left neighbour, which Pillow does not try
        a = np.asarray(im).astype("int16")
        a[:, 1:] -= a[:, :-1].copy()
        rows = np.hstack([np.ones((im.height, 1), "uint8"), a.astype("uint8").reshape(im.height, -1)]).tobytes()
        chunks = ((b"IHDR", struct.pack(">IIBBBBB", *im.size, 8, 2, 0, 0, 0)), (b"IDAT", zlib.compress(rows, 9)), (b"IEND", b""))
        data = b"\x89PNG\r\n\x1a\n" + b"".join(struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d)) for t, d in chunks)
        if len(data) < os.path.getsize(path):
            with open(path, "wb") as f:
                f.write(data)


def files(theme, top, font_path, out):
    p = properties(theme)
    os.makedirs(out, exist_ok=True)
    modules = {os.path.basename(d) for d in glob.glob(os.path.join(top, "*")) if os.path.isdir(d)}

    def target(module, i):
        os.makedirs(os.path.join(out, "images", module), exist_ok=True)
        return os.path.join(out, "images", module, "%d.png" % i)

    if p.get("style") != "light":
        drawn = chrome(font_path)
        seen = set()

        for path in sorted(glob.glob(os.path.join(top, "*", "*.png"))):
            name = os.path.basename(path)[:-4]
            if not name.isdigit() or int(name) in KEEP:
                continue
            i = int(name)
            with Image.open(path) as im:
                im.load()
            if i not in drawn and im.mode not in ("RGB", "RGBA"):
                continue  # a greyscale image may be loaded as a mask
            if i in drawn:
                new = drawn[i]
                if new.size != im.size and new.size != (FUNCTION_KEY, FUNCTION_KEY):
                    print("%s: %dx%d, the theme's is %dx%d; only recoloured" % (path, *im.size, *new.size), file=sys.stderr)
                    new = recolour(im)
            elif i in (68143, 68184):
                new = popin(im)
            elif i in TABS:
                new = untab(im)
            else:
                new = recolour(off_black(im) if i in ON_BLACK else im)
            seen.add(i)
            if new.convert("RGBA").tobytes() != im.convert("RGBA").tobytes():
                save(new, target(os.path.basename(os.path.dirname(path)), i))
        for i in sorted(set(drawn) - seen):
            if 8640 <= i < 8658:
                save(drawn[i], target("HMISystemEvolution", i))
            else:
                print("%d.png: no such stock image, not drawn" % i, file=sys.stderr)
    # images the theme brings itself replace the made ones
    for path in sorted(glob.glob(os.path.join(theme, "images", "**", "*"), recursive=True)):
        if os.path.isdir(path):
            continue
        module, name = os.path.split(os.path.relpath(path, os.path.join(theme, "images")))
        if module not in modules or not re.fullmatch("[0-9]+[.]png", name):
            sys.exit("%s: not images/<module>/<id>.png with a module of lsd/images" % path)
        shutil.copyfile(path, target(module, int(name[:-4])))
    with open(os.path.join(out, "theme.properties"), "w", encoding="ascii", newline="\n") as f:
        f.writelines("%s=%s\n" % (key, p[key]) for key in ("name", "style", *ACCENT_KEYS, "font") if key in p)


def font(theme, out):
    props = properties(theme)
    from fontTools.pens.ttGlyphPen import TTGlyphPen
    from fontTools.pens.transformPen import TransformPen
    from fontTools.ttLib import TTFont
    from fontTools.varLib.instancer import instantiateVariableFont
    f = TTFont(os.path.join(theme, "font.ttf"))
    if "glyf" not in f:
        sys.exit("%s: font.ttf has no TrueType outlines" % theme)
    if "fvar" in f:
        instantiateVariableFont(f, {**{a.axisTag: a.defaultValue for a in f["fvar"].axes}, "wght": float(props.get("font.weight", 450))}, inplace=True)
    if f["name"].getDebugName(1) != props["font"]:
        sys.exit("%s: font.ttf is the family %r, theme.properties has %r" % (theme, f["name"].getDebugName(1), props["font"]))
    for tag in ("GPOS", "GSUB", "GDEF", "STAT"):
        if tag in f:
            del f[tag]
    glyphs, cmap = f.getGlyphSet(), f.getBestCmap()
    codes = {}

    def add(code, name, parts, width=None):
        """parts: (glyph name, x, y, scale)"""
        pen = TTGlyphPen(glyphs)
        at = 0
        for g, x, y, s in parts:
            glyphs[g].draw(TransformPen(pen, (s, 0, 0, s, at + x, y)))
            at += x + glyphs[g].width * s
        put(code, name, pen.glyph(), round(width or at))

    def put(code, name, glyph, width):
        f["glyf"][name] = glyph
        glyph.recalcBounds(f["glyf"])
        f["hmtx"][name] = (width, getattr(glyph, "xMin", 0))
        codes[code] = name

    def polygon(code, name, points, width):
        pen = TTGlyphPen(None)
        for ring in points:
            pen.moveTo(ring[0])
            for p in ring[1:]:
                pen.lineTo(p)
            pen.closePath()
        put(code, name, pen.glyph(), width)

    # the stock font's private characters: climate digits and units, voice mail, the beep mark, ligatures
    digit = max(glyphs[cmap[ord(c)]].width for c in "0123456789")
    for c in "0123456789":
        g = cmap[ord(c)]
        add(0xE000 + ord(c), "hmi" + g, [(g, (digit - glyphs[g].width) / 2, 0, 1)], digit)
    for code, text in ((0xE02C, ","), (0xE02E, "."), (0xE03A, ":"), (0xE03B, "\u00b0C"), (0xE03C, "\u00b0F"), (0xE03D, "\u00b0"), (0xE03E, "HI"),
                       (0xE03F, "LO"), (0xF001, "fi"), (0xF002, "fl")):
        add(code, "hmi%04x" % code, [(cmap[ord(c)], 0, 0, 1) for c in text])
    add(0xF003, "hmif003", [(cmap[ord("4")], 0, 300, 0.6)])
    o = cmap[ord("o")]
    w = glyphs[cmap[ord("o")]].width
    bar = [[(w * 0.5, 50), (w * 0.5, 110), (w * 1.5 + 20, 110), (w * 1.5 + 20, 50)]]
    pen = TTGlyphPen(glyphs)
    for x in (0, w + 20):
        glyphs[o].draw(TransformPen(pen, (1, 0, 0, 1, x, 60)))
    for p in bar:
        pen.moveTo(p[0])
        for q in p[1:]:
            pen.lineTo(q)
        pen.closePath()
    put(0xE000, "hmie000", pen.glyph(), round(2 * w + 20))
    polygon(0xE002, "hmie002", [[(40, 240), (200, 400), (200, 300), (330, 300), (330, 180), (200, 180), (200, 80)],
                                [(390, 120), (390, 360), (440, 360), (440, 120)], [(500, 60), (500, 420), (550, 420), (550, 60)]], 620)
    polygon(0x25B2, "hmi25b2", [[(50, 40), (300, 480), (550, 40)]], 600)
    polygon(0x25BC, "hmi25bc", [[(50, 480), (550, 480), (300, 40)]], 600)
    polygon(0x25BA, "hmi25ba", [[(50, 20), (50, 500), (520, 260)]], 570)
    polygon(0x25C4, "hmi25c4", [[(520, 20), (50, 260), (520, 500)]], 570)
    for code in (*range(0x100, 0x180), *range(0x1FC, 0x200)):
        if code not in cmap:
            base = unicodedata.normalize("NFKD", chr(code))[0]
            if ord(base) in cmap:
                codes[code] = cmap[ord(base)]
    f.setGlyphOrder(f["glyf"].glyphOrder)
    for t in f["cmap"].tables:
        if t.isUnicode():
            t.cmap.update(codes)
    # the stock line metrics at the stock glyph size, so text sits where the screens expect it
    scale = float(props.get("font.scale", 1))
    upm = round(f["head"].unitsPerEm / scale)
    f["head"].unitsPerEm = upm
    f["hhea"].ascent, f["hhea"].descent, f["hhea"].lineGap = round(upm * 1927 / 2048), -round(upm * 483 / 2048), 0
    f.save(out)


if __name__ == "__main__":
    if len(sys.argv) == 6 and sys.argv[1] == "files":
        files(*sys.argv[2:])
    elif len(sys.argv) == 4 and sys.argv[1] == "font":
        font(*sys.argv[2:])
    else:
        sys.exit(__doc__)
