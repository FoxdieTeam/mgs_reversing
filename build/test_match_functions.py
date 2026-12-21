"""Regression checks for function boundaries and the PAL instruction search."""

from pathlib import Path
import struct
import tempfile
import unittest

from compare import load_layout
from match_functions import aligned_hits, load_exe, mask, match_functions, validate_objects


class FunctionMatchingTests(unittest.TestCase):
    def test_static_symbol_splits_a_false_missing_block_and_excludes_data(self):
        # A tiny real PsyQ LNK object: exported/static/exported functions.
        def name(value):
            value = value.encode()
            return bytes([len(value)]) + value

        code = struct.pack('<6I', 0x00851021, 0x00861021, 0x00871021,
                           0x00881021, 0x00891021, 0x008a1021)
        obj = b'LNK\x02'
        obj += b'\x10' + struct.pack('<HHB', 1, 0, 4) + name('.text')
        obj += b'\x06' + struct.pack('<H', 1)
        obj += b'\x02' + struct.pack('<H', len(code)) + code
        for symbol, offset, number in [('first', 0, 1), ('last', 16, 2)]:
            obj += b'\x0c' + struct.pack('<HHI', number, 1, offset) + name(symbol)
        obj += b'\x12' + struct.pack('<HI', 1, 8) + name('helper') + b'\x00'
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'sample.obj').write_bytes(obj)
            link = root / 'link.txt'
            link.write_text('include "{}"\n'.format(root / 'sample.obj'))
            self.assertEqual(validate_objects(link), 1)
            map_file = root / 'asm.map'
            map_file.write_text(
                '80010000 8001000F 00000010 80010000 text .rdata\n'
                '80010010 80010027 00000018 80010010 text .text\n'
                '80010028 8001002F 00000008 80010028 text .data\n'
                'Names in address order\n'
                '80010000 strings\n80010010 first\n80010010 alias\n'
                '80010020 last\n80010028 variable\n')
            payload = b'R' * 16 + code + b'D' * 8
            header = bytearray(0x800)
            header[:8] = b'PS-X EXE'
            struct.pack_into('<II', header, 0x18, 0x80010000, len(payload))
            data = bytes(header) + payload
            target = bytearray(payload)
            target[24:28] = struct.pack('<I', 0x00871023)
            exports = load_layout(str(map_file), data, True)
            full = load_layout(str(map_file), data, True, str(link))
            self.assertEqual(full.funcs, [(0x80010010, 'first'),
                                         (0x80010018, 'helper'), (0x80010020, 'last')])
            before = match_functions(exports, payload, 0x80010000, target)
            after = match_functions(full, payload, 0x80010000, target)
            self.assertEqual([r[0] for r in before], ['MISS', 'EXACT'])
            self.assertEqual([r[0] for r in after], ['EXACT', 'MISS', 'EXACT'])
            self.assertEqual(sum(r[3] for r in after), len(code))
            self.assertEqual(full.unplaced, 0)

    def test_unaligned_hit_does_not_hide_aligned_hit(self):
        self.assertEqual(aligned_hits(b'xAAAAAAA', b'AAAA'), [4])
        self.assertEqual(aligned_hits(b'A' * 16, b'AAAA'), [0, 4, 8])

    def test_mask_preserves_branches_and_registers_but_ignores_constants(self):
        original = struct.pack('<3I', 0x24040001, 0x0c012345, 0x10850001)
        relocated = struct.pack('<3I', 0x24040002, 0x0c065432, 0x10850001)
        self.assertEqual(mask(original), mask(relocated))
        branch_changed = struct.pack('<3I', 0x24040001, 0x0c012345, 0x10850002)
        self.assertNotEqual(mask(original), mask(branch_changed))

    def test_rejects_truncated_exe(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'bad.exe'
            data = bytearray(0x800)
            data[:8] = b'PS-X EXE'
            struct.pack_into('<II', data, 0x18, 0x80010000, 4)
            path.write_bytes(data)
            with self.assertRaises(ValueError):
                load_exe(path)

    def test_rejects_omitted_object_symbols(self):
        with tempfile.TemporaryDirectory() as tmp:
            link = Path(tmp) / 'link.txt'
            link.write_text('include "missing.obj\n')
            with self.assertRaisesRegex(ValueError, 'Malformed linker include'):
                validate_objects(link)
            link.write_text('include "{}"\n'.format(Path(tmp) / 'missing.obj'))
            with self.assertRaises(FileNotFoundError):
                validate_objects(link)


if __name__ == '__main__':
    unittest.main()
