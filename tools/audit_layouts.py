"""Compare playable REV01 level inputs with a checkout of sonicretro/s1disasm."""
from collections import Counter
from pathlib import Path
from struct import unpack_from
import re
from audit_plc import audit_plc
from sprite_mapping import assemble
import argparse
import sys


def decode_enigma(data):
    width, flags, incremental, common = unpack_from(">BBHH", data)
    bits = "".join(f"{v:08b}" for v in data[6:])
    pos = 0

    def read(n):
        nonlocal pos
        if pos + n > len(bits):
            raise ValueError("Truncated Enigma stream")
        pos += n
        return int(bits[pos-n:pos], 2) if n else 0

    def inline():
        attr = sum(read(1) << (11+i) for i in reversed(range(5)) if flags & (1 << i))
        return attr | read(width)

    result = bytearray()
    while True:
        op = read(2)
        if op >= 2:
            op = op * 2 + read(1)
        count = read(4) + 1
        if op == 7 and count == 16:
            return bytes(result)
        value = incremental if op == 0 else common if op == 1 else inline() if op < 7 else 0
        for _ in range(count):
            result.extend(((inline() if op == 7 else value) & 65535).to_bytes(2, "big"))
            value += 1 if op in (0, 5) else -1 if op == 6 else 0
        if op == 0:
            incremental = value


ZONES = ("GHZ", "MZ", "SYZ", "LZ", "SLZ", "SBZ")
REVISED_OBJECTS = {"GHZ3", "MZ1", "SYZ3", "LZ1", "LZ3", "SBZ1"}


def placements(data):
    ids = Counter()
    for i in range(0, len(data), 6):
        if data[i:i+2] == b"\xff\xff":
            return ids
        if i + 6 > len(data):
            break
        ids[data[i+4] & 0x7f] += 1
    raise ValueError("unterminated object layout")


def main(reference):
    root = Path(__file__).resolve().parents[1]
    source = (root / "src/Object.c").read_text()
    table = source.split("static void (*object_func[])", 1)[1].split("};", 1)[0]
    handlers = re.findall(r"/\* (ObjId_\w+)\s*\*/\s*(\w+)", table)
    enum = re.findall(r"/\*[0-9A-F]{2}\*/\s+(ObjId_\w+)", (root / "src/Object.h").read_text())
    if [name for name, _ in handlers] != enum:
        raise ValueError("object dispatch table and ObjectId enum disagree")

    errors = []
    checked = 0

    def compare(path, data):
        nonlocal checked
        checked += 1
        actual = (root / path).read_bytes()
        if path.startswith("src/Resource/"):
            actual = bytes(int(x, 0) for x in actual.decode().replace("\n", "").split(",") if x.strip())
        if actual != data:
            pos = next((i for i, pair in enumerate(zip(actual, data)) if pair[0] != pair[1]),
                       min(len(actual), len(data)))
            errors.append(f"{path} at 0x{pos:X} (local {len(actual)}, upstream {len(data)} bytes)")

    def resource(name, upstream, *, local=False, enigma=False):
        data = (reference / upstream).read_bytes()
        if local:
            compare(upstream, data)
        if enigma:
            data = decode_enigma(data)
        compare("res/" + name, data)
        compare("src/Resource/" + name + ".h", data)
        return data

    totals = Counter()
    for zone in ZONES:
        resource("Map16/" + zone, f"map16/{zone}.eni", local=True, enigma=True)
        for rev in (("00", "01") if zone in ("MZ", "SBZ") else (None,)):
            name = zone + ("REV" + rev if rev else "")
            suffix = f" (REV{rev})" if rev else ""
            resource("Map256/" + name, f"map256/{zone}{suffix}.kos", local=True)
        resource("CollisionIndex/" + zone, f"collide/{zone}.bin", local=True)
        for act in range(1, 4):
            name = zone + str(act)
            resource("Layout/" + name, "levels/" + name.lower() + ".bin", local=True)
            revised = name in REVISED_OBJECTS
            data = resource("ObjectLayout/" + name + ("REV01" if revised else ""),
                            "objpos/" + name.lower() + (" (REV01)" if revised else "") + ".bin")
            ids = placements(data)
            totals.update(ids)
            nulls = [f"{i:02X}" for i in sorted(ids) if handlers[i][1] == "Obj_Null"]
            print(f"{name}: {sum(ids.values())} placements; Obj_Null: {' '.join(nulls) or '-'}")

    for name in ("GHZBG", "MZ1BG", "MZ2BG", "MZ3BG", "LZBG", "SLZBG", "SBZ1BG", "SBZ2BG",
                 "SYZBG (REV01)", "SYZBG (REV00)", "Ending"):
        original = name.lower().replace("rev", "REV")
        resource("Layout/" + name.replace(" (", "").replace(")", ""), f"levels/{original}.bin", local=True)
    for name, original in (("AngleMap", "Angle Map"), ("HeightMap", "Collision Array (Normal)"),
                           ("WidthMap", "Collision Array (Rotated)")):
        resource("Collision/" + name, f"collide/{original}.bin", local=True)
    for zone, act, count in (("LZ", 1, 2), ("LZ", 2, 2), ("LZ", 3, 2), ("SBZ", 1, 6)):
        for i in range(1, count+1):
            name = f"{zone}{act}PF{i}"
            resource("ObjectLayout/" + name, "objpos/platforms/" + name.lower() + ".bin")
    for name in ("FZ", "Ending"):
        data = resource("ObjectLayout/" + name, "objpos/" + name.lower() + ".bin")
        if name == "FZ":
            totals.update(placements(data))
    for n in range(1, 7):
        rev = " (REV01)" if n > 4 else ""
        resource(f"SSLayout/{n}" + ("REV01" if rev else ""), f"sslayout/{n}{rev}.eni", enigma=True)

    missing = [i for i in sorted(totals) if handlers[i][1] == "Obj_Null"]
    print(f"Placed Obj_Null IDs ({len(missing)}): " + ", ".join(f"0x{i:02X}" for i in missing))
    for row in (root / "tools/object_art.tsv").read_text().splitlines():
        if not row:
            continue
        name, source = row.split("\t")
        expected = assemble((reference / source).read_text(), reference)
        if source.startswith("_maps/"):
            compare(source, (reference / source).read_bytes())
        compare("res/" + name, expected)
        compare("src/Resource/" + name + ".h", expected)
    audit_plc(root, reference, resource)
    if errors:
        sys.exit("Content mismatches:\n" + "\n".join(errors))
    print(f"Matched {checked} inputs, resources and embedded headers against upstream REV01.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("upstream", type=Path, help="sonicretro/s1disasm asm68k checkout")
    try:
        main(parser.parse_args().upstream)
    except (OSError, ValueError, IndexError) as error:
        sys.exit(f"Audit failed: {error}")
