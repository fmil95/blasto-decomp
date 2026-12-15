#!/usr/bin/env python3
"""Replace the GTE placeholders of PsyQ's inline GTE macros with real
instructions (what Sony's DMPSX tool did after compiling).

    cc1 ... | tools/dmpsx.py | maspsx ...

The SDK's inline GTE macros (<inline_c.h>, used through <gtemac.h>) can't
spell GTE commands for the compiler, so they emit a placeholder word instead,
e.g. gte_dpcs() -> `.word 0x00000e3f`. This filter finds such words in .text
and replaces each with the instruction macro of the same name from
include/gte_macros.inc (gte_dpcs -> `dpcs`), which assembles to the real cop2
opcode. Everything else passes through unchanged.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INLINE_C = ROOT / "build" / "psyq" / "include" / "inline_c.h"
GTE_MACROS = ROOT / "include" / "gte_macros.inc"

# A placeholder is a small word with the low 6 bits set: (command index << 6) | 0x3F.
PLACEHOLDER_MASK = 0x3F
PLACEHOLDER_LIMIT = 0x10000

# inline_c.h macros whose gte_macros.inc instruction has a different name.
ALIASES = {"rtir": "rtir12"}

WORD = re.compile(r"\.word\s+(0x[0-9a-fA-F]+)")
SECTION = re.compile(r"^\s*(?:\.section\s+)?(\.\w+)")
DATA_SECTIONS = {".data", ".rdata", ".rodata", ".bss", ".sdata", ".sbss"}


def placeholder_table() -> dict[int, str]:
    """Placeholder word -> instruction macro name, for every gte_xxx() macro
    of inline_c.h that has a matching `.macro xxx` in gte_macros.inc."""
    known = set(re.findall(r"^\.macro\s+(\w+)", GTE_MACROS.read_text(), re.M))
    defs = re.findall(r"#define\s+gte_(\w+)\(\)[^#]*?\.word\s+(0x[0-9a-fA-F]+)", INLINE_C.read_text(), re.S)
    table = {}
    for name, word in defs:
        name = ALIASES.get(name, name)
        if name in known:
            table[int(word, 16)] = name
    return table


def expand(match: re.Match[str], table: dict[int, str]) -> str:
    word = int(match.group(1), 16)
    if word >= PLACEHOLDER_LIMIT or word & PLACEHOLDER_MASK != PLACEHOLDER_MASK:
        return match.group(0)
    if word not in table:
        sys.exit(f"dmpsx: unknown GTE placeholder {match.group(1)} (add its macro to include/gte_macros.inc)")
    # gte_macros.inc guards itself against being included twice.
    return f'\n\t.include "gte_macros.inc"\n\t{table[word]}'


def main() -> None:
    table = placeholder_table()
    in_text = True
    for line in sys.stdin:
        section = SECTION.match(line)
        if section and (section.group(1) == ".text" or section.group(1) in DATA_SECTIONS):
            in_text = section.group(1) == ".text"
        if in_text and ".word" in line:
            line = WORD.sub(lambda m: expand(m, table), line)
        sys.stdout.write(line)


if __name__ == "__main__":
    main()
