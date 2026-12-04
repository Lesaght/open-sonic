#!/usr/bin/env python3
"""Regenerate src/Resource/**.h from res/ + levels/ using bin2h."""
import os
import re
import subprocess
import sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
bin2h = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
    root, "build", "bin2h-prefix", "install", "bin", "bin2h")

txt = open(os.path.join(root, "CMakeLists.txt")).read()
block = re.search(r"set\(RESOURCES(.*?)\n\)\n", txt, re.S).group(1)
resources = re.findall(r'"([^"]+)"', block)

out_dir = os.path.join(root, "src", "Resource")
for name in resources:
    directory = os.path.dirname(name)
    if name.startswith("Layout/"):
        base = os.path.basename(name)
        if base == "SYZBGREV00":
            src = os.path.join(root, "levels", "syzbg (REV00).bin")
        elif base == "SYZBGREV01":
            src = os.path.join(root, "levels", "syzbg (REV01).bin")
        else:
            src = os.path.join(root, "levels", base.lower() + ".bin")
    else:
        src = os.path.join(root, "res", name)

    dst = os.path.join(out_dir, name + ".h")
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.exists(dst) and os.path.getmtime(dst) >= os.path.getmtime(src):
        continue
    subprocess.run([bin2h, src, dst], check=True)

print("resources up to date")
