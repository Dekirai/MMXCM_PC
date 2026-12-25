#!/usr/bin/env python3
"""Draws the program's icon, res/mmxcm.ico (needs numpy and Pillow).

    py -3 scripts/make_icon.py [--png FILE [SIZE]]

The picture is our own work, made of the shapes below: a blue hexagon, an X with chiselled edges and a red
gem. Nothing comes from the game. Every size is drawn on its own, the small ones with fewer details.
"""
import io
import pathlib
import struct
import sys

import numpy as np
from PIL import Image

SIZES = (16, 20, 24, 32, 40, 48, 64, 96, 128, 256)


def rgb(h):
    return np.array([int(h[i:i + 2], 16) / 255 for i in (1, 3, 5)])


class Canvas:
    """n x n pixels over 256 x 256 units. Shapes are distances to their edge, negative inside."""

    def __init__(self, n):
        a = (np.arange(n) + .5) * 256 / n
        self.n, self.px = n, 256 / n
        self.x, self.y = np.meshgrid(a, a)
        self.rgb, self.a = np.zeros((n, n, 3)), np.zeros((n, n))

    def poly(self, points):
        d, inside = np.full(self.x.shape, 1e18), np.zeros(self.x.shape, bool)
        for (ax, ay), (bx, by) in zip(points, points[1:] + points[:1]):
            ex, ey, wx, wy = bx - ax, by - ay, self.x - ax, self.y - ay
            t = np.clip((wx * ex + wy * ey) / (ex * ex + ey * ey), 0, 1)
            d = np.minimum(d, (wx - ex * t) ** 2 + (wy - ey * t) ** 2)
            if ay != by:
                inside ^= ((ay > self.y) != (by > self.y)) & (self.x < ex * (self.y - ay) / ey + ax)
        return np.where(inside, -np.sqrt(d), np.sqrt(d))

    def cover(self, d):
        return np.clip(.5 - d / self.px, 0, 1)

    def fade(self, c0, c1, p0, p1):
        vx, vy = p1[0] - p0[0], p1[1] - p0[1]
        t = np.clip(((self.x - p0[0]) * vx + (self.y - p0[1]) * vy) / (vx * vx + vy * vy), 0, 1)[..., None]
        return rgb(c0) * (1 - t) + rgb(c1) * t

    def put(self, colour, mask):
        colour = np.broadcast_to(rgb(colour) if isinstance(colour, str) else colour, self.rgb.shape)
        a = mask + self.a * (1 - mask)
        m, old = mask[..., None], self.a[..., None]
        self.rgb = np.where(a[..., None] > 1e-6, (colour * m + self.rgb * old * (1 - m)) / np.maximum(a[..., None], 1e-6), 0)
        self.a = a

    def glow(self, colour, mask):
        self.rgb = np.clip(self.rgb + rgb(colour) * np.clip(mask, 0, 1)[..., None], 0, 1)

    def chisel(self, d, colour, width, ambient, strength):
        """`colour` with a slope of `width` units along the edge of `d`, lit from the upper left."""
        gy, gx = np.gradient(d, self.px)
        light = (ambient + strength * np.where(-d < width, -.55 * gx - .83 * gy, .18))[..., None]
        return np.clip(np.where(light <= 1, colour * light, 1 - (1 - colour) * np.clip(2 - light, 0, 1)), 0, 1)

    def image(self, size):
        data = (np.dstack([self.rgb * self.a[..., None], self.a]) * 255).round().astype(np.uint8)
        return Image.fromarray(data, "RGBa").resize((size, size), Image.LANCZOS).convert("RGBA")


def hexagon(r):
    return [(128 + r * np.cos(a), 128 + r * np.sin(a)) for a in np.radians(np.arange(6) * 60 + 30)]


def draw(size):
    c = Canvas(min(1024, size * 8))
    small, tiny = size <= 32, size <= 20
    # the frame and the field in it
    r, edge = (126, 11 if tiny else 10) if small else (123, 14)
    frame, field = c.poly(hexagon(r)), c.poly(hexagon(r - edge * 1.155))
    c.put(c.chisel(frame, c.fade("#5db4ff", "#1a57c4", (70, 10), (186, 246)), edge, .84, .42), c.cover(frame))
    c.put(c.fade("#16356e", "#060d22", (128, 30), (128, 226)), c.cover(field))
    c.glow("#1f6fff", .6 * np.exp(-(np.hypot(c.x - 128, c.y - 128) / 66) ** 2) * c.cover(field))
    if not small:
        c.glow("#6fe3ff", .85 * np.exp(-((field + 3.5) / 1.6) ** 2) * c.cover(field))
    # the X: one long stroke over two short ones
    sx, sy = (1.02, 1.1) if tiny else (.96, 1.0) if small else (.88, .93)
    wide = 7 if tiny else 0
    strokes = (
        ([(212 + wide, 56), (162 - wide, 56), (136, 90), (161, 124)], "#7cc6ff", "#2f86ee"),
        ([(44 - wide, 200), (94 + wide, 200), (120, 166), (95, 132)], "#4ea2f6", "#1c62d2"),
        ([(44 - wide, 56), (98 + wide, 56), (212 + wide, 200), (158 - wide, 200)], "#ffffff", "#b9d9f7"),
    )
    for points, c0, c1 in strokes:
        d = c.poly([(128 + (x - 128) * sx, 128 + (y - 128) * sy) for x, y in points])
        c.put("#01040c", .8 * np.clip(.5 - (d - 4) / 6, 0, 1) * c.cover(field - 1))
        colour = c.fade(c0, c1, (128, 50), (128, 206))
        c.put(colour if small else c.chisel(d, colour, 6, .92, .34), c.cover(d) * c.cover(field - 2))
    # the gem
    w, h = (27, 31) if tiny else (30, 33) if small else (27, 30)
    top, right, bottom, left, mid = (128, 128 - h), (128 + w, 128), (128, 128 + h), (128 - w, 128), (128, 128)
    gem = c.poly([top, right, bottom, left])
    c.put("#050c22", c.cover(gem - (5 if small else 6)))
    c.put("#ec1830", c.cover(gem))
    c.put("#ff9484", c.cover(c.poly([top, left, mid])) * c.cover(gem))
    c.put("#93081f", c.cover(c.poly([bottom, right, mid])) * c.cover(gem))
    if not small:
        c.glow("#ff4a38", .42 * np.exp(-(np.maximum(gem, 0) / 8) ** 2) * (gem > 0) * c.cover(field))
        c.put("#ffffff", .92 * c.cover(c.poly([(117, 114), (125, 104), (123, 115), (116, 122)])))
    return c.image(size)


def dib(im):
    """A picture of an icon file: 32 bits per pixel, bottom row first, with the 1 bit mask for old readers."""
    px = np.asarray(im)[::-1]
    bits = np.packbits(px[..., 3] < 128, axis=1)
    mask = np.zeros((im.height, (im.width + 31) // 32 * 4), np.uint8)
    mask[:, :bits.shape[1]] = bits
    head = struct.pack("<IiiHHIIiiII", 40, im.width, im.height * 2, 1, 32, 0, 0, 0, 0, 0, 0)
    return head + px[..., [2, 1, 0, 3]].tobytes() + mask.tobytes()


def png(im):
    out = io.BytesIO()
    im.save(out, "PNG", optimize=True)
    return out.getvalue()


def main():
    if sys.argv[1:2] == ["--png"]:
        draw(int(sys.argv[3]) if len(sys.argv) > 3 else 1024).save(sys.argv[2])
        return
    parts = [(s, png(draw(s)) if s == 256 else dib(draw(s))) for s in SIZES]
    out, at = struct.pack("<HHH", 0, 1, len(parts)), 6 + 16 * len(parts)
    for s, data in parts:
        out += struct.pack("<BBBBHHII", s % 256, s % 256, 0, 0, 1, 32, len(data), at)
        at += len(data)
    path = pathlib.Path(__file__).resolve().parent.parent / "res" / "mmxcm.ico"
    path.parent.mkdir(exist_ok=True)
    path.write_bytes(out + b"".join(d for _, d in parts))
    print(path.name, at, "bytes,", len(parts), "sizes")


if __name__ == "__main__":
    main()
