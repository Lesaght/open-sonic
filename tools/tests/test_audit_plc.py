"""Unit tests for tools/audit_plc.py.

``tile`` is a nested helper inside ``audit_plc``; it is exercised indirectly
through tiny synthetic on-disk fixtures (a few lines of .asm/.c each), so no
game assets are required.  A stub resource callback records the pairs that
would have been compared.
"""
import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

# Make "import audit_plc" work under both `python -m unittest discover`
# and direct execution, without touching the tool itself.
TOOLS_DIR = Path(__file__).resolve().parent.parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

# Avoid leaving a __pycache__ next to the tool when tests import it.
sys.dont_write_bytecode = True

import audit_plc  # noqa: E402


ZONES = ("GHZ", "LZ", "MZ", "SLZ", "SYZ", "SBZ")

CONSTANTS = (
    "ArtTile_GHZ: equ $10\n"
    "ArtTile_Derived: equ ArtTile_GHZ+$8\n"
    "ArtTile_Five: equ 5\n"
)

ASM = (
    'Nem_GHZ: binclude "art/GHZ.bin"\n'
    'Nem_LZ: binclude "art/LZ.bin"\n'
)

ARRAYS = (
    'uint8_t art_ghz[] = { #include "Resource/Art/GHZ.h" };\n'
    'uint8_t art_lz[] = { #include "Resource/Art/LZ.h" };\n\n'
)


def _cue(name, plcms, extra=""):
    """Build a plcheader block plus its terminating label."""
    body = "".join(f"    plcm {entry}\n" for entry in plcms)
    return f"{name}:\n    plcheader\n{body}{extra}{name}_end:\n"


def _animal_cues(entries=None):
    """Cue blocks for the six animal tables; empty by default."""
    blocks = []
    for index, zone in enumerate(ZONES):
        body = "" if entries is None else entries[index]
        blocks.append(f"PLC_{zone}Animals:\n    plcheader\n{body}PLC_{zone}Animals_end:\n")
    return "".join(blocks)


def _table(name, count, entries):
    body = "".join(f"    {{{entry}}},\n" for entry in entries)
    return f"static const PLCList {name} = {{\n    {count},\n{body}}};\n"


def _code(tables, animal_lines=None):
    if animal_lines is None:
        # The tool strips the leading "{", then expects "<count>," first.
        animal_lines = ["    {0, 0},"] * len(ZONES)
    animals = "static const PLCList animals[6] = {\n" + "\n".join(animal_lines) + "\n};\n\n"
    return ARRAYS + animals + tables


class Fixture:
    """Temporary root/upstream trees with just the files audit_plc reads."""

    def __init__(self, asm, cues, code, constants=CONSTANTS):
        self._tmp = tempfile.TemporaryDirectory()
        base = Path(self._tmp.name)
        self.root = base / "port"
        self.upstream = base / "upstream"
        (self.root / "src").mkdir(parents=True)
        (self.upstream / "_inc").mkdir(parents=True)
        (self.upstream / "_Constants.asm").write_text(constants)
        (self.upstream / "sonic.asm").write_text(asm)
        (self.upstream / "_inc" / "Pattern Load Cues.asm").write_text(cues)
        (self.root / "src" / "PLC.c").write_text(code)
        self.calls = []

    def resource(self, *args):
        self.calls.append(args)

    def run(self):
        with contextlib.redirect_stdout(io.StringIO()):
            return audit_plc.audit_plc(self.root, self.upstream, self.resource)

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self._tmp.cleanup()


class AuditPlcTests(unittest.TestCase):
    def test_tile_arithmetic_and_unique_resource_checks(self):
        cues = _cue("PLC_Test", [
            "Nem_GHZ, ArtTile_GHZ",
            "Nem_LZ, $20",
            "Nem_GHZ, ArtTile_GHZ+$1",
            "Nem_LZ, ArtTile_Five-1",
            "Nem_GHZ, ArtTile_Derived",
            "Nem_LZ, 10",
        ]) + _animal_cues()
        code = _code(_table("PLC_Test", 6, [
            "art_ghz, 0x200", "art_lz, 0x400", "art_ghz, 0x220",
            "art_lz, 0x80", "art_ghz, 0x300", "art_lz, 0x140",
        ]))
        with Fixture(ASM, cues, code) as fixture:
            fixture.run()
            # Repeated pairs are only checked once.
            self.assertEqual(fixture.calls, [
                ("Art/GHZ", "art/GHZ.bin"),
                ("Art/LZ", "art/LZ.bin"),
            ])

    def test_direct_hex_literal_destination(self):
        cues = _cue("PLC_Test", ["Nem_GHZ, 0x10"]) + _animal_cues()
        code = _code(_table("PLC_Test", 1, ["art_ghz, 0x200"]))
        with Fixture(ASM, cues, code) as fixture:
            fixture.run()
            self.assertEqual(fixture.calls, [("Art/GHZ", "art/GHZ.bin")])

    def test_wrong_vram_is_reported(self):
        cues = _cue("PLC_Test", ["Nem_GHZ, ArtTile_GHZ"]) + _animal_cues()
        code = _code(_table("PLC_Test", 1, ["art_ghz, 0x201"]))
        with Fixture(ASM, cues, code) as fixture:
            with self.assertRaises(ValueError) as caught:
                fixture.run()
        self.assertIn("VRAM 0x201, expected 0x0200", str(caught.exception))

    def test_entry_count_mismatch_is_reported(self):
        cues = _cue("PLC_Test", ["Nem_GHZ, ArtTile_GHZ", "Nem_LZ, $20"]) + _animal_cues()
        code = _code(_table("PLC_Test", 1, ["art_ghz, 0x200", "art_lz, 0x400"]))
        with Fixture(ASM, cues, code) as fixture:
            with self.assertRaisesRegex(ValueError, "PLC_Test: expected 2 entries, got 1"):
                fixture.run()

    def test_missing_upstream_cue_is_reported(self):
        cues = _animal_cues()
        code = _code(_table("PLC_Missing", 0, []))
        with Fixture(ASM, cues, code) as fixture:
            with self.assertRaisesRegex(ValueError, "PLC_Missing: missing upstream cue"):
                fixture.run()

    def test_revision_zero_block_is_stripped(self):
        cues = _cue(
            "PLC_Test",
            ["Nem_GHZ, ArtTile_GHZ"],
            extra="    if Revision=0\n    plcm Nem_LZ, $20\n    endif\n",
        ) + _animal_cues()
        code = _code(_table("PLC_Test", 1, ["art_ghz, 0x200"]))
        with Fixture(ASM, cues, code) as fixture:
            fixture.run()
            self.assertEqual(fixture.calls, [("Art/GHZ", "art/GHZ.bin")])

    def test_animal_tables_are_parsed_and_audited(self):
        entry = "    plcm Nem_GHZ, ArtTile_GHZ\n"
        cues = _animal_cues([entry] * len(ZONES))
        code = _code("", animal_lines=["    {1, {art_ghz, 0x200}},"] * len(ZONES))
        with Fixture(ASM, cues, code) as fixture:
            fixture.run()
            self.assertEqual(fixture.calls, [("Art/GHZ", "art/GHZ.bin")])

    def test_binclude_matching_is_case_insensitive(self):
        asm = 'nem_GHZ: BINCLUDE "art/GHZ.bin"\n'
        cues = _cue("PLC_Test", ["nem_GHZ, ArtTile_GHZ"]) + _animal_cues()
        code = _code(_table("PLC_Test", 1, ["art_ghz, 0x200"]))
        with Fixture(asm, cues, code) as fixture:
            fixture.run()
            self.assertEqual(fixture.calls, [("Art/GHZ", "art/GHZ.bin")])


if __name__ == "__main__":
    unittest.main()
