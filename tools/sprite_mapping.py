"""Assemble the sprite mapping and animation directives used by Sonic 1."""
from pathlib import Path
import re
import sys


def assemble(source, root=None):
    data = bytearray()
    labels = {}
    patches = []
    scope = ""
    header = None
    constants = dict(aniXFlip=0x20, aniYFlip=0x40, afEnd=0xff, afBack=0xfe,
                     afChange=0xfd, afRoutine=0xfc, afReset=0xfb, af2ndRoutine=0xfa)

    def number(token):
        token = token.strip()
        return int(token.replace("$", ""), 16 if "$" in token else 10)

    def name(token):
        return scope + token if token.startswith(".") else token

    def emit(text):
        nonlocal scope, header
        for line in text.splitlines():
            line = line.partition(";")[0].strip()
            if not line:
                continue
            if ":" in line:
                label, line = line.split(":", 1)
                line = line.strip()
                if line.startswith("equ "):
                    labels[name(label)] = labels[name(line.split()[1])]
                    continue
                labels[name(label)] = len(data)
                if not label.startswith("."):
                    scope = label
                if not line:
                    continue
            parts = line.split(None, 1)
            op = parts[0]
            args = parts[1] if len(parts) == 2 else ""
            if op == "include" and root is not None:
                emit((root / args.strip('"')).read_text())
            elif op == "zonewarning" or op == "mappingsTable":
                continue
            elif op == "spriteHeader":
                header = len(data)
                data.append(0)
            elif op == "spritePiece":
                x, y, w, h, tile, xf, yf, pal, pri = map(number, args.split(","))
                if not (1 <= w <= 4 and 1 <= h <= 4):
                    raise ValueError(f"Invalid sprite piece: {line}")
                attr = (tile + ((xf << 11) | (yf << 12) | (pal << 13) | (pri << 15))) & 0xFFFF
                if header is not None:
                    data[header] += 1
                data.extend((y & 255, (w-1)*4+h-1, attr >> 8, attr & 255, x & 255))
            elif op in ("mappingsTableEntry.w", "dc.w"):
                for entry in args.split(","):
                    target, _, base = entry.strip().partition("-")
                    target, _, delta = target.partition("+")
                    patches.append((len(data), name(target), name(base) if base else scope,
                                    number(delta) if delta else 0))
                    data.extend((0, 0))
            elif op == "dc.b":
                for expr in args.split(","):
                    value = 0
                    for term in expr.strip().split("|"):
                        term = term.strip()
                        value |= constants[term] if term in constants else number(term)
                    data.append(value & 255)
            elif line.endswith("_End"):
                header = None
            elif op == "even":
                if len(data) % 2:
                    data.append(0)
            else:
                raise ValueError(f"Unsupported mapping directive: {line}")
    emit(source)
    for pos, target, base, delta in patches:
        offset = labels[target] + delta - labels[base]
        data[pos:pos+2] = (offset & 65535).to_bytes(2, "big")
    return bytes(data)


if __name__ == "__main__":
    path = Path(sys.argv[1])
    data = assemble(path.read_text(), path.resolve().parents[1])
    for i in range(0, len(data), 16):
        print(", ".join(f"0x{v:02X}" for v in data[i:i+16]) + ",")
