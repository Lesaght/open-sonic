"""Unit tests for the pure helper in tools/sprite_mapping.py.

Only the module-level ``assemble`` function is public; its ``number``/``name``/
``emit`` helpers are nested, so they are covered through small synthetic
mapping sources here.  No game assets are needed.
"""
import sys
import tempfile
import unittest
from pathlib import Path

# Make "import sprite_mapping" work under both `python -m unittest discover`
# and direct execution, without touching the tool itself.
TOOLS_DIR = Path(__file__).resolve().parent.parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

# Avoid leaving a __pycache__ next to the tool when tests import it.
sys.dont_write_bytecode = True

import sprite_mapping  # noqa: E402


class AssembleTests(unittest.TestCase):
    def test_empty_and_comment_only_sources(self):
        self.assertEqual(sprite_mapping.assemble(""), b"")
        self.assertEqual(sprite_mapping.assemble("; hello\n\n  ; world\n"), b"")

    def test_sprite_header_and_single_piece(self):
        src = "Sprite:\n\tspriteHeader\n\tspritePiece 0,0,1,1,0,0,0,0,0\nSprite_End\n"
        self.assertEqual(sprite_mapping.assemble(src), bytes([1, 0, 0, 0, 0, 0]))

    def test_piece_attributes_and_header_count(self):
        src = ("spriteHeader\n"
               "spritePiece $10,$20,2,3,$123,1,1,2,1\n"
               "spritePiece 0,0,4,4,0,0,0,0,0\n"
               "_End\n")
        expected = bytes([2, 0x20, 6, 0xD9, 0x23, 0x10, 0, 15, 0, 0, 0])
        self.assertEqual(sprite_mapping.assemble(src), expected)

    def test_piece_fields_are_masked_to_single_bytes(self):
        src = "spriteHeader\nspritePiece $1ff,$100,1,1,$1ffff,0,0,0,0\n_End\n"
        self.assertEqual(sprite_mapping.assemble(src), bytes([1, 0, 0, 0xFF, 0xFF, 0xFF]))

    def test_rejects_invalid_piece_dimensions(self):
        for width, height in ((0, 1), (5, 1), (1, 0), (1, 5)):
            with self.subTest(width=width, height=height):
                src = f"spritePiece 0,0,{width},{height},0,0,0,0,0\n"
                with self.assertRaisesRegex(ValueError, "Invalid sprite piece"):
                    sprite_mapping.assemble(src)

    def test_dc_b_constants_hex_and_or(self):
        src = "dc.b aniXFlip|aniYFlip, afEnd, $2A, 7|af2ndRoutine\n"
        self.assertEqual(sprite_mapping.assemble(src), bytes([0x60, 0xFF, 0x2A, 0xFF]))

    def test_even_pads_only_odd_lengths(self):
        self.assertEqual(sprite_mapping.assemble("dc.b 1\neven\n"), b"\x01\x00")
        self.assertEqual(sprite_mapping.assemble("dc.b 1,2\neven\n"), b"\x01\x02")

    def test_dc_w_patches_with_deltas_and_scope(self):
        src = ("Base:\n\tdc.b 0,0\n"
               "\tdc.w Target, Target+$2, Target-Base\n"
               "Target:\n\tdc.b 0\n")
        self.assertEqual(sprite_mapping.assemble(src), bytes([0, 0, 0, 8, 0, 10, 0, 8, 0]))

    def test_local_labels_and_equ_aliases(self):
        src = ("Obj:\n\tdc.b 1\n.Loc:\n\tdc.b 2\n"
               "Alias: equ .Loc\n\tdc.w .Loc, Alias\n")
        self.assertEqual(sprite_mapping.assemble(src), bytes([1, 2, 0, 1, 0, 1]))

    def test_mappings_table_entry_w_behaves_like_dc_w(self):
        src = "A:\n\tmappingsTableEntry.w End\nEnd:\n"
        self.assertEqual(sprite_mapping.assemble(src), bytes([0, 2]))

    def test_negative_patch_delta_wraps_to_16_bits(self):
        src = "Base:\n\tdc.b 0,0,0,0\n\tdc.w Base-Target\nTarget:\n\tdc.b 0\n"
        self.assertEqual(sprite_mapping.assemble(src), bytes([0, 0, 0, 0, 0xFF, 0xFA, 0]))

    def test_zonewarning_and_mappings_table_are_ignored(self):
        src = "zonewarning 1\nmappingsTable SomeTable\ndc.b 7\n"
        self.assertEqual(sprite_mapping.assemble(src), b"\x07")

    def test_include_reads_source_from_root(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "part.asm").write_text(
                "spriteHeader\nspritePiece 1,2,1,1,3,0,0,0,0\nPart_End\n"
            )
            data = sprite_mapping.assemble('include "part.asm"\n', root)
        self.assertEqual(data, bytes([1, 2, 0, 0, 3, 1]))

    def test_unsupported_directive_raises(self):
        with self.assertRaisesRegex(ValueError, "Unsupported mapping directive"):
            sprite_mapping.assemble("frobnicate 1\n")

    def test_unknown_dc_b_constant_raises(self):
        with self.assertRaises(ValueError):
            sprite_mapping.assemble("dc.b definitelyNotAConstant\n")


if __name__ == "__main__":
    unittest.main()
