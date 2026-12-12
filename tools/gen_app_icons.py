#!/usr/bin/env python3
"""Regenerate src/Backend/SDL2/AppIcons.h from source images.

The Settings menu lets the player pick the window icon, so each choice is a
128x128 RGBA image embedded in the binary. Feed this script `NAME=path` pairs;
the first one is the default icon.

    python3 tools/gen_app_icons.py \
        SONIC=assets/icon.png PIXEL=pixel.webp ART=art.jpg CLASSIC=classic.webp

Requires Pillow (`pip install pillow`).
"""
import sys
from pathlib import Path

from PIL import Image

SIZE = 128  # also written to the hicolor icon theme for the desktop entry
OUT = Path(__file__).resolve().parent.parent / "src/Backend/SDL2/AppIcons.h"


def format_rows(pixels):
    rows = []
    for y in range(SIZE):
        row = pixels[y * SIZE * 4:(y + 1) * SIZE * 4]
        rows.append("\t\t" + ",".join(str(b) for b in row) + ",")
    return "\n".join(rows)


def main(argv):
    if not argv:
        print(__doc__)
        return 1

    entries = []
    for arg in argv:
        if "=" not in arg:
            print(f"expected NAME=path, got {arg!r}")
            return 1
        name, path = arg.split("=", 1)
        image = Image.open(path).convert("RGBA").resize((SIZE, SIZE), Image.LANCZOS)
        entries.append((name.upper(), image))

    lines = [
        "#pragma once",
        "",
        "// Embedded 128x128 RGBA window icons, generated from the images shipped next to the builds.",
        "// Regenerate with tools/gen_app_icons.py (see its docstring).",
        f"#define APP_ICON_COUNT {len(entries)}",
        f"#define APP_ICON_W {SIZE}",
        f"#define APP_ICON_H {SIZE}",
        "",
        "static const unsigned char app_icon_pixels[APP_ICON_COUNT][APP_ICON_W*APP_ICON_H*4] = {",
    ]
    for name, image in entries:
        lines.append(f"\t// {name}")
        lines.append("\t{")
        lines.append(format_rows(image.tobytes()))
        lines.append("\t},")
    lines.append("};")
    lines.append("")
    names = ", ".join(f'"{name}"' for name, _ in entries)
    lines.append(f"static const char *const app_icon_names[APP_ICON_COUNT] = {{{names}}};")
    lines.append("")

    OUT.write_text("\n".join(lines))
    print(f"wrote {OUT} ({len(entries)} icons)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
