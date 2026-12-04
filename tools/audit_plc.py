"""Compare the port's active pattern load cues with the REV01 disassembly."""
import re


def audit_plc(root, upstream, resource):
    defines = dict(re.findall(r"^(ArtTile_\w+):\s*equ\s+([^;\s]+)",
                              (upstream / "_Constants.asm").read_text(), re.M))

    def tile(expr):
        parts = re.fullmatch(r"(\w+)(?:([+-])(\$?[\dA-Fa-f]+))?", expr)
        if not parts:
            return int(expr[1:], 16)
        symbol, op, literal = parts.groups()
        value = tile(defines[symbol]) if symbol in defines else int(symbol, 0)
        if op:
            delta = int(literal[1:], 16) if literal.startswith("$") else int(literal)
            value += delta if op == "+" else -delta
        return value

    asm = (upstream / "sonic.asm").read_text()
    files = dict(re.findall(r'^(Nem_\w+):\s*binclude\s+"([^"]+)"', asm, re.M | re.I))
    cues = (upstream / "_inc/Pattern Load Cues.asm").read_text()
    cues = re.sub(r"\bif Revision=0\b.*?\bendif\b", "", cues, flags=re.S)
    code = (root / "src/PLC.c").read_text()
    arrays = dict(re.findall(r'uint8_t (\w+)\[\] = \{\s*#include "Resource/(Art/\w+).h"', code))
    tables = dict(re.findall(r"static const PLCList (PLC_\w+) = \{(.*?)\n};", code, re.S))
    animals = re.search(r"static const PLCList animals\[6\] = \{(.*?)\n};", code, re.S)[1]
    for zone, line in zip(("GHZ", "LZ", "MZ", "SLZ", "SYZ", "SBZ"), animals.strip().splitlines()):
        tables["PLC_" + zone + "Animals"] = line.strip().lstrip("{")
    verified = set()
    errors = []
    total = 0
    for name, body in tables.items():
        match = re.search(r"^" + name + r":\s*plcheader(.*?)^" + name + r"_end:", cues, re.M | re.S)
        if not match:
            raise ValueError(f"{name}: missing upstream cue")
        expected = re.findall(r"^\s*plcm\s+(\w+),\s*([^\s;]+)", match[1], re.M)
        count = int(re.match(r"\s*(\d+),", body)[1])
        entries = re.findall(r"\{(art_\w+),\s*(0x[0-9A-Fa-f]+)\}", body)[:count]
        if len(entries) != count or len(expected) != count:
            errors.append(f"{name}: expected {len(expected)} entries, got {len(entries)}")
        for (symbol, addr), (original, dest) in zip(entries, expected):
            total += 1
            if int(addr, 16) != tile(dest) * 32:
                errors.append(f"{name}/{symbol}: VRAM {addr}, expected 0x{tile(dest)*32:04X}")
            pair = arrays[symbol], files[original]
            if pair not in verified:
                resource(*pair)
                verified.add(pair)
    if errors:
        raise ValueError("\n".join(errors))
    print(f"{len(tables)} pattern load cues, {total} VRAM destinations, {len(verified)} art resources checked.")
