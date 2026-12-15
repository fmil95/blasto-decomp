#!/usr/bin/env python3
"""Extract a block of the original executable as a C initialiser list.

usage: bin2inc.py <exe> <offset> <size> <out.inc>

Game assets embedded in the executables (images and the like) are not kept in
the repository: the build extracts them from the user's own copy of the game
into build/assets/, and the C source #includes the result, one 32-bit word per
item (little-endian, as the PlayStation reads it).
"""

import sys
from pathlib import Path


def main() -> None:
    exe, offset, size, out = sys.argv[1], int(sys.argv[2], 0), int(sys.argv[3], 0), Path(sys.argv[4])
    data = Path(exe).read_bytes()[offset:offset + size]
    if len(data) != size or size % 4:
        sys.exit(f"bin2inc: can't take {size:#x} bytes at {offset:#x} of {exe}")
    words = [int.from_bytes(data[i:i + 4], "little") for i in range(0, size, 4)]
    lines = [", ".join(f"0x{w:08X}" for w in words[i:i + 8]) + "," for i in range(0, len(words), 8)]
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
