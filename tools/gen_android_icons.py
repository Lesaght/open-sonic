#!/usr/bin/env python3
"""Regenerate the Android launcher icons (mipmap-*/ic_launcher_<name>.png).

The game can switch the launcher icon at runtime through activity-alias
entries, so each selectable icon needs its own mipmap resources at every
density. Feed `NAME=path` pairs; NAME is the alias suffix used in the manifest
(icon_sonic, icon_pixel, ...). Requires Pillow.
"""
import sys
from pathlib import Path

from PIL import Image

DENSITIES = {"mdpi": 48, "hdpi": 72, "xhdpi": 96, "xxhdpi": 144, "xxxhdpi": 192}
RES = Path(__file__).resolve().parent.parent / "android/app/src/main/res"


def main(argv):
    if not argv:
        print(__doc__)
        return 1
    for arg in argv:
        name, path = arg.split("=", 1)
        name = name.lower()
        src = Image.open(path).convert("RGBA")
        for density, size in DENSITIES.items():
            out_dir = RES / f"mipmap-{density}"
            out_dir.mkdir(parents=True, exist_ok=True)
            icon = src.resize((size, size), Image.LANCZOS)
            out = out_dir / f"ic_launcher_{name}.png"
            icon.save(out)
            print(f"wrote {out.relative_to(RES.parent.parent.parent.parent)} ({size}x{size})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
