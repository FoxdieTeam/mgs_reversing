#!/usr/bin/env python3
"""Find built .text functions in a PS-X EXE whose layout is not known yet.

Uses compare.py's map/object reader to include static functions. MASKED means
instruction shape only: selected immediates (including constants, not just
relocations) are ignored. It is not proof of equivalent code or a matching EXE.
TSV columns remain compatible with the original external fnmatch.py script.
"""

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import struct

from compare import LINK_INCLUDE_RE, function_extent, linked_objects, load_layout
from objlib import get_obj_symbols


IMM_OPS = {0x08, 0x09, 0x0c, 0x0d, 0x0f, 0x20, 0x21, 0x23, 0x24,
           0x25, 0x28, 0x29, 0x2b, 0x32, 0x3a}


def load_exe(path):
    data = Path(path).read_bytes()
    if len(data) < 0x800 or data[:8] != b'PS-X EXE':
        raise ValueError('{} is not a PS-X EXE'.format(path))
    base, size = struct.unpack_from('<II', data, 0x18)
    if size % 4 or len(data) < 0x800 + size:
        raise ValueError('{} has an invalid payload size'.format(path))
    return data, base, data[0x800:0x800 + size]


def mask(data):
    result = bytearray(data)
    for offset in range(0, len(data) - 3, 4):
        word = struct.unpack_from('<I', data, offset)[0]
        op = word >> 26
        if op in (2, 3):
            word &= 0xfc000000
        elif op in IMM_OPS:
            word &= 0xffff0000
        struct.pack_into('<I', result, offset, word)
    return bytes(result)


def aligned_hits(data, pattern, limit=3):
    hits = []
    offset = data.find(pattern)
    while offset >= 0:
        if offset % 4 == 0:
            hits.append(offset)
            if len(hits) == limit:
                break
        # An unaligned hit must not hide a subsequent aligned occurrence.
        offset = data.find(pattern, offset + 1)
    return hits


def validate_objects(link_file):
    """compare.py tolerates absent/unreadable objects; measurement must not."""
    for line in link_file.read_text().splitlines():
        if re.match(r'^\s*include\b', line, re.I) and not LINK_INCLUDE_RE.match(line):
            raise ValueError('Malformed linker include: {}'.format(line.strip()))
    objects = linked_objects(str(link_file))
    for path in objects:
        get_obj_symbols(path)
    return len(objects)


def match_functions(layout, built, target_base, target):
    masked_built, masked_target = mask(built), mask(target)
    rows = []
    for index, (addr, name) in enumerate(layout.funcs):
        section = layout.section_at(addr)
        start, end = function_extent(layout, index, section)
        size = end - start
        offset = layout.off(start) - layout.header
        if size <= 0 or size % 4 or offset < 0 or offset + size > len(built):
            raise ValueError('Invalid function extent: {}'.format(name))
        hits = aligned_hits(masked_target, masked_built[offset:offset + size])
        if not hits:
            status, found = 'MISS', None
        elif len(hits) > 1:
            status, found = 'MULTI', target_base + hits[0]
        else:
            found = target_base + hits[0]
            same = built[offset:offset + size] == target[hits[0]:hits[0] + size]
            status = 'EXACT' if same else 'MASKED'
        rows.append((status, name, addr, size, found))
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('map', type=Path)
    parser.add_argument('built', type=Path)
    parser.add_argument('target', type=Path)
    parser.add_argument('output', type=Path, help='Five-column TSV (no header)')
    parser.add_argument('--link-file', type=Path,
                        help='Defaults to linker_command_file.txt beside the map')
    parser.add_argument('--exports-only', action='store_true',
                        help='Ignore object locals, for a same-section baseline')
    args = parser.parse_args()
    built_data, _, built = load_exe(args.built)
    target_data, target_base, target = load_exe(args.target)
    link_file = args.link_file or args.map.parent / 'linker_command_file.txt'
    if not args.exports_only and not link_file.is_file():
        parser.error('Link file not found: {}'.format(link_file))
    objects = 0 if args.exports_only else validate_objects(link_file)
    layout = load_layout(str(args.map), built_data, True,
                         None if args.exports_only else str(link_file))
    if layout is None or not layout.funcs:
        parser.error('Map does not describe executable code in the built EXE')
    rows = match_functions(layout, built, target_base, target)
    counts = Counter(row[0] for row in rows)
    sizes = Counter()
    for status, _, _, size, _ in rows:
        sizes[status] += size
    code_size = sum(s.size for s in layout.sections if s.kind == 'text')
    measured = sum(sizes.values())
    matched = sizes['EXACT'] + sizes['MASKED']
    summary = {
        'built': str(args.built.resolve()),
        'built_sha256': hashlib.sha256(built_data).hexdigest(),
        'target': str(args.target.resolve()),
        'target_sha256': hashlib.sha256(target_data).hexdigest(),
        'map_sha256': hashlib.sha256(args.map.read_bytes()).hexdigest(),
        'exports_only': args.exports_only,
        'linked_objects': objects,
        'unplaced_locals': layout.unplaced,
        'functions': len(rows), 'counts': dict(counts), 'bytes': dict(sizes),
        'text_bytes': code_size, 'measured_bytes': measured,
        'unmeasured_text_bytes': code_size - measured,
        'unique_matched_percent': 100 * matched / measured,
        'note': 'MASKED ignores selected constants and addresses; MULTI is ambiguous. '
                'Function extents include padding up to the next symbol. '
                'Target search covers the entire EXE payload; target .text is not known.',
    }
    with args.output.open('w') as out:
        for status, name, addr, size, found in rows:
            out.write('{}\t{}\t{:08X}\t{}\t{}\n'.format(
                status, name, addr, size, '' if found is None else '{:08X}'.format(found)))
    args.output.with_suffix('.json').write_text(json.dumps(summary, indent=2) + '\n')
    print('Code: {} functions, {} / {} .text bytes measured; {} unplaced locals'.format(
        len(rows), measured, code_size, layout.unplaced))
    for status in ('EXACT', 'MASKED', 'MULTI', 'MISS'):
        print('{:6}: {:4} functions, {:6} bytes'.format(status, counts[status], sizes[status]))
    print('Unique EXACT + MASKED: {:.2f}% (instruction-shape search, not binary equality)'.format(
        summary['unique_matched_percent']))


if __name__ == '__main__':
    main()
