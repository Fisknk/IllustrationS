#!/usr/bin/env python3
from PIL import Image, ImageDraw
import os

sizes = {
    "mipmap-mdpi": 48,
    "mipmap-hdpi": 72,
    "mipmap-xhdpi": 96,
    "mipmap-xxhdpi": 144,
    "mipmap-xxxhdpi": 192,
}

base = os.path.dirname(os.path.abspath(__file__))
res = os.path.join(base, "..", "..", "res")

for folder, px in sizes.items():
    outdir = os.path.join(res, folder)
    os.makedirs(outdir, exist_ok=True)
    for filename in ("ic_launcher.png", "ic_launcher_round.png"):
        img = Image.new("RGBA", (px, px), (232, 241, 238, 255))
        draw = ImageDraw.Draw(img)
        # teal brush stroke
        stroke = max(2, px // 12)
        draw.arc((px // 6, px // 4, px * 5 // 6, px * 3 // 4), 180, 360, fill=(47, 127, 122, 255), width=stroke)
        # coral dot
        r = px // 10
        cx, cy = px // 2, px // 3
        draw.ellipse((cx - r, cy - r, cx + r, cy + r), fill=(255, 111, 97, 255))
        img.save(os.path.join(outdir, filename))
        print("wrote", os.path.join(outdir, filename), px)