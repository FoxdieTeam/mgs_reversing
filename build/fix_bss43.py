#!/usr/bin/env python3
"""Give cc 4.3 output the .sbss/.bss placement that cc 4.4 emits.

PsyQ 4.3's cc1 (GCC 2.7.2) ignores __attribute__((section(".sbss"/".bss"))) on
uninitialised variables and emits `.comm`/`.lcomm`, which psylink then lays
out in its own order. cc 4.4 (GCC 2.8.1) honours the attribute and defines the
variable in place, so the layout follows the declaration order.

Usage: fix_bss43.py CC43.asm CC44.asm OUT.asm

Every `.comm`/`.lcomm` of CC43.asm whose symbol CC44.asm defines inside an
explicit .sbss/.bss section is replaced by that definition. Everything else
(code, initialised data, plain commons) is copied from CC43.asm untouched,
except that `sym+N` operands of globals placed in .sbss become `sym__abs+N`
(see below); the linker script must declare `sym__abs alias sym` for those.
"""

import re
import sys

SECTION_RE = re.compile(r'^\s*(\.text|\.data|\.sdata|\.rdata|\.section\s+\S+.*)\s*$')
BSS_SECTION_RE = re.compile(r'^\s*\.section\s+(\.s?bss)\b')
LABEL_RE = re.compile(r'^([A-Za-z_.$][\w.$]*):\s*$')
SPACE_RE = re.compile(r'^\s*\.space\s+(\d+)\s*$')
GLOBL_RE = re.compile(r'^\s*\.globl\b')
HEAD_RE = re.compile(r'^\s*\.(globl|align)\b')
COMM_RE = re.compile(r'^\s*\.(l?)comm\s+([A-Za-z_.$][\w.$]*)\s*,\s*(\d+)\s*$')
ABS_SUFFIX = '__abs'
# Globals the PAL exe reads through $gp even with an offset (so not commons in the original
# source). Declaring them `static` instead changes the .sbss alignment of every object.
GP_WITH_OFFSET = {'flr_800ABBB8'}


def bss_definitions(lines):
    """name -> (section directive, definition lines, size) from cc 4.4 output."""
    defs = {}
    section = None
    head = []       # .globl/.align lines leading up to a label
    for index, line in enumerate(lines):
        if SECTION_RE.match(line):
            section = line if BSS_SECTION_RE.match(line) else None
            # cc 4.4 writes the .globl of a section's first object before the directive
            previous = lines[index - 1] if index else ''
            head = [previous] if GLOBL_RE.match(previous) else []
            continue
        if section is None:
            continue
        label = LABEL_RE.match(line)
        if not label:
            head = head + [line] if HEAD_RE.match(line) else []
            continue
        following = lines[index + 1] if index + 1 < len(lines) else ''
        space = SPACE_RE.match(following)
        if space:
            defs[label.group(1)] = (section, head + [line, following], int(space.group(1)))
        elif not following.strip() or HEAD_RE.match(following) or SECTION_RE.match(following):
            # zero-sized object: a bare label
            defs[label.group(1)] = (section, head + [line], 0)
        # otherwise initialised data, which cc 4.3 places itself
        head = []
    return defs


def main():
    src43, src44, out = sys.argv[1:4]
    with open(src44, encoding='latin-1', newline='') as f:
        defs = bss_definitions(f.read().split('\n'))
    with open(src43, encoding='latin-1', newline='') as f:
        lines = f.read().split('\n')

    result = []
    eol = '\r' if lines and lines[0].endswith('\r') else ''   # keep the compiler's line endings
    current = '\t.text' + eol     # the section cc 4.3 believes it is in
    emitted = None          # the bss section we switched to, if any
    used = set()
    small_commons = set()   # globals cc 4.3 emitted as .comm that end up in .sbss
    for line in lines:
        comm = COMM_RE.match(line)
        if comm and comm.group(2) in defs:
            name, size = comm.group(2), int(comm.group(3))
            section, body, size44 = defs[name]
            if (not comm.group(1) and name not in GP_WITH_OFFSET
                    and BSS_SECTION_RE.match(section).group(1) == '.sbss'):
                small_commons.add(name)
            if size != size44:
                sys.exit('{}: {} is {} bytes under cc 4.3 but {} under cc 4.4'.format(
                    src43, name, size, size44))
            if emitted != section:
                result.append(section)
                emitted = section
            result.extend(body)
            used.add(name)
            continue
        if emitted is not None and line.strip():
            # Back to where cc 4.3 thinks it is before anything else is emitted
            result.append(current)
            emitted = None
        if SECTION_RE.match(line):
            current = line
        result.append(line)

    if small_commons:
        # The PAL assembler reads a small common through $gp only when it is addressed
        # without an offset; `sym+N` goes through an absolute address. aspsx 2.77 uses $gp
        # for anything defined in .sbss, so address those through an alias it cannot
        # classify (the linker script maps `sym__abs` back with `alias`).
        offset_re = re.compile(r'(?<![\w.$])(' + '|'.join(
            re.escape(name) for name in sorted(small_commons, key=len, reverse=True)) + r')(?=\+\d)')
        result = [offset_re.sub(lambda m: m.group(1) + ABS_SUFFIX, line) for line in result]

    missing = sorted(set(defs) - used)
    if missing:
        sys.exit('{}: cc 4.4 places {} in .sbss/.bss but cc 4.3 has no matching .comm/.lcomm'.format(
            src43, ', '.join(missing)))
    with open(out, 'w', encoding='latin-1', newline='') as f:
        f.write('\n'.join(result))


if __name__ == '__main__':
    main()
