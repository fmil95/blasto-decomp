#!/usr/bin/env python3
"""Compare built executables against the originals and report clearly.

    tools/check.py NAME=BUILT:SHA1FILE:ORIGINAL [...]

Exits 1 if any executable does not match.
"""

from __future__ import annotations

import hashlib
import os
import struct
import sys
from pathlib import Path

HEADER = 0x800

color = sys.stdout.isatty() and "NO_COLOR" not in os.environ


def paint(code: str, s: str) -> str:
    return f"\033[{code}m{s}\033[0m" if color else s


def green(s: str) -> str:
    return paint("1;32", s)


def red(s: str) -> str:
    return paint("1;31", s)


def bold(s: str) -> str:
    return paint("1", s)


def check(name: str, built: Path, sha1_file: Path, original: Path) -> tuple[bool, list[str]]:
    expected = sha1_file.read_text().split()[0].lower()
    label = f"{name:<13}"
    if not built.is_file():
        return False, [f"  {red('FAIL')}  {label} not built ({built} missing)"]

    data = built.read_bytes()
    actual = hashlib.sha1(data).hexdigest()
    if actual == expected:
        return True, [f"  {green('OK')}    {label} matches the original  (sha1 {actual})"]

    lines = [
        f"  {red('FAIL')}  {label} does NOT match the original",
        f"        expected sha1 {expected}",
        f"        built    sha1 {actual}",
    ]
    if original.is_file():
        orig = original.read_bytes()
        if len(orig) != len(data):
            lines.append(f"        size: original {len(orig):#x}, built {len(data):#x}")
        n = min(len(orig), len(data))
        diffs = [i for i in range(n) if orig[i] != data[i]]
        if diffs:
            first = diffs[0]
            where = f"file offset {first:#x}"
            if first >= HEADER and len(orig) >= 0x20:
                vram, = struct.unpack_from("<I", orig, 0x18)
                where += f" (vram {first - HEADER + vram:#010x})"
            lines.append(f"        first difference at {where}; {len(diffs)} byte(s) differ")
    return False, lines


def main() -> None:
    specs = sys.argv[1:]
    if not specs:
        sys.exit(__doc__)
    results = []
    names = []
    out = [bold("Comparing build output with the original executables:")]
    for spec in specs:
        name, rest = spec.split("=", 1)
        built, sha1_file, original = rest.split(":")
        ok, lines = check(name, Path(built), Path(sha1_file), Path(original))
        results.append(ok)
        names.append(name)
        out += lines

    good, total = sum(results), len(results)
    if good == total:
        out.append(green(f"MATCH: all {total} executables match the originals byte-for-byte." if total > 1
                         else f"MATCH: {names[0]} matches the original byte-for-byte."))
    else:
        out.append(red(f"MISMATCH: {total - good} of {total} executable(s) do NOT match the originals."))
    print("\n".join(out), flush=True)
    sys.exit(0 if good == total else 1)


if __name__ == "__main__":
    main()
