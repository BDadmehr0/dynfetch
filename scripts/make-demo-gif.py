#!/usr/bin/env python3
"""
Render ANSI frames dumped by `dynfetch --dump-frames` into an animated GIF.

Usage:
    ./dynfetch --dump-frames frames --dump-count 90
    python3 scripts/make-demo-gif.py frames docs/demo.gif

Requires Pillow (pip install pillow).
"""
import os
import re
import sys

from PIL import Image, ImageDraw, ImageFont

FONT_PATHS = [
    "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
    "/usr/share/fonts/dejavu/DejaVuSansMono.ttf",
    "/usr/share/fonts/TTF/DejaVuSansMono.ttf",
]

CELL_W = 10
CELL_H = 19
FONT_SIZE = 16
GLYPH_PAD = 2

SGR_RE = re.compile(r"\x1b\[([0-9;]*)m")

STD_COLORS = {
    30: (0, 0, 0),       31: (170, 0, 0),     32: (0, 170, 0),
    33: (170, 85, 0),    34: (0, 0, 170),     35: (170, 0, 170),
    36: (0, 170, 170),   37: (170, 170, 170),
}
BRIGHT_COLORS = {
    90: (85, 85, 85),    91: (255, 85, 85),   92: (85, 255, 85),
    93: (255, 255, 85),  94: (85, 85, 255),   95: (255, 85, 255),
    96: (85, 255, 255),  97: (255, 255, 255),
}
DEFAULT_FG = (200, 200, 200)
BOLD_DEFAULT_FG = (240, 240, 240)


def color_256(n):
    if n < 16:
        base = STD_COLORS.get(30 + (n % 8), (0, 0, 0))
        if n >= 8:
            base = BRIGHT_COLORS.get(90 + (n % 8), base)
        return base
    if n < 232:
        n -= 16
        r, g, b = n // 36, (n // 6) % 6, n % 6
        step = 0 if r == 0 else 55 + 40 * (r - 1)
        # classic xterm cube: 0, 95, 135, 175, 215, 255
        vals = [0, 95, 135, 175, 215, 255]
        return (vals[r], vals[g], vals[b])
    gray = 8 + 10 * (n - 232)
    return (gray, gray, gray)


class SGR:
    def __init__(self):
        self.fg = DEFAULT_FG
        self.bold = False

    def reset(self):
        self.fg = DEFAULT_FG
        self.bold = False

    def apply(self, params):
        codes = [int(p) if p else 0 for p in params.split(";")] if params else [0]
        i = 0
        while i < len(codes):
            c = codes[i]
            if c == 0:
                self.reset()
            elif c == 1:
                self.bold = True
            elif c == 22:
                self.bold = False
            elif 30 <= c <= 37:
                self.fg = BRIGHT_COLORS[c + 60] if self.bold else STD_COLORS[c]
            elif c == 39:
                self.fg = BOLD_DEFAULT_FG if self.bold else DEFAULT_FG
            elif 90 <= c <= 97:
                self.fg = BRIGHT_COLORS[c]
            elif c == 38 and i + 1 < len(codes):
                if codes[i + 1] == 5 and i + 2 < len(codes):
                    self.fg = color_256(codes[i + 2])
                    i += 2
                elif codes[i + 1] == 2 and i + 4 < len(codes):
                    self.fg = (codes[i + 2], codes[i + 3], codes[i + 4])
                    i += 4
            i += 1


def parse_line(text):
    """-> list of (text, rgb) runs"""
    sgr = SGR()
    runs = []
    pos = 0
    for m in SGR_RE.finditer(text):
        chunk = text[pos:m.start()]
        if chunk:
            runs.append((chunk, sgr.fg))
        sgr.apply(m.group(1))
        pos = m.end()
    tail = text[pos:]
    if tail:
        runs.append((tail, sgr.fg))
    return runs


def load_font():
    for p in FONT_PATHS:
        if os.path.exists(p):
            return ImageFont.truetype(p, FONT_SIZE)
    return ImageFont.load_default()


def render_frame(lines, font, width_cols):
    img = Image.new("RGB", (width_cols * CELL_W, len(lines) * CELL_H),
                    (0, 0, 0))
    for y, line in enumerate(lines):
        x = 0
        for text, fg in parse_line(line):
            for ch in text:
                if ch != " " and ch != "\t":
                    core, (dx, dy) = font.getmask2(ch, mode="L")
                    mask = Image.Image()._new(core)
                    mask = mask.point(lambda v: 255 if v > 110 else 0)
                    if mask.getbbox():
                        layer = Image.new("RGB", mask.size, fg)
                        img.paste(
                            layer,
                            (x * CELL_W + dx, y * CELL_H + GLYPH_PAD + dy),
                            mask,
                        )
                x += 1
    return img


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else "frames"
    dst = sys.argv[2] if len(sys.argv) > 2 else "docs/demo.gif"
    duration = int(sys.argv[3]) if len(sys.argv) > 3 else 66

    files = sorted(f for f in os.listdir(src) if f.endswith(".ans"))
    if not files:
        sys.exit(f"no .ans frames found in {src}/")

    font = load_font()
    raw_frames = []
    width_cols = 0
    for name in files:
        with open(os.path.join(src, name), encoding="utf-8",
                 errors="replace") as f:
            text = f.read()
        lines = text.split("\n")
        while lines and not lines[-1]:
            lines.pop()
        raw_frames.append(lines)
        for ln in lines:
            plain = SGR_RE.sub("", ln)
            w = len(plain)
            if w > width_cols:
                width_cols = w

    images = [render_frame(l, font, width_cols) for l in raw_frames]

    # one global palette: only exact fg/bg colors exist (masks are
    # thresholded), so a small handcrafted palette is enough
    colors = set()
    for img in images:
        colors.update(img.getdata())
    colors = sorted(colors)
    if len(colors) > 256:
        colors = colors[:256]
    palette = []
    for c in colors:
        palette.extend(c)
    palette.extend([0, 0, 0] * (256 - len(colors)))
    pal = Image.new("P", (1, 1))
    pal.putpalette(palette)

    pframes = [im.quantize(palette=pal, dither=Image.Dither.NONE)
               for im in images]

    os.makedirs(os.path.dirname(dst) or ".", exist_ok=True)
    pframes[0].save(
        dst,
        save_all=True,
        append_images=pframes[1:],
        duration=duration,
        loop=0,
        optimize=True,
        disposal=2,
    )
    size = os.path.getsize(dst)
    print(f"wrote {dst}: {len(pframes)} frames, "
          f"{width_cols}x{len(raw_frames[0])} cells, {size // 1024} KiB")


if __name__ == "__main__":
    main()
