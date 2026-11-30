#!/usr/bin/env python3
"""Diff one function of a built executable against the original.

    tools/fdiff.py scus func_80014D10     # by name (looked up in the .map)
    tools/fdiff.py scus 0x80014D10 0x1B0  # by address and size
    tools/fdiff.py scus main --loose      # ignore call targets and %hi parts
    tools/fdiff.py scus main --shape      # opcodes and registers only (data moved)

Prints the two disassemblies side by side and marks differing lines.
Build first (`ninja`); the check failing is fine.
"""

from __future__ import annotations

import re
import struct
import sys
from pathlib import Path

import rabbitizer

ROOT = Path(__file__).resolve().parent.parent
HEADER = 0x800


def target_files(target: str) -> tuple[Path, Path, Path]:
    yml = (ROOT / "config" / f"{target}.yaml").read_text()
    exe = re.search(r"^name:\s*(\S+)", yml, re.M).group(1)
    orig = ROOT / re.search(r"target_path:\s*(\S+)", yml).group(1)
    return orig, ROOT / "build" / target / exe, ROOT / "build" / target / f"{target}.map"


def lookup(map_path: Path, name: str) -> tuple[int, int]:
    """Address of `name` and distance to the next symbol in the map."""
    syms = []
    for m in re.finditer(r"^\s+0x([0-9a-f]{8})\s+([A-Za-z_.$][\w.$]*)\s*$", map_path.read_text(), re.M):
        if not m.group(2).endswith(".NON_MATCHING"):
            syms.append((int(m.group(1), 16), m.group(2)))
    syms.sort()
    for i, (a, n) in enumerate(syms):
        if n == name:
            nxt = next(b for b, _ in syms[i + 1:] if b > a)
            return a, nxt - a
    sys.exit(f"{name} not found in {map_path}")


def lookup_original(target: str, name: str, map_path: Path) -> tuple[int, int] | None:
    """Original address/size of `name`: func_XXXXXXXX names encode it, other
    names come from config/symbol_addrs; the size runs to the next function
    known to exist in the original."""
    syms = (ROOT / "config" / f"symbol_addrs.{target}.txt").read_text()
    known = {n: int(a, 16) for n, a in re.findall(r"^(\w+)\s*=\s*(0x[0-9A-Fa-f]+);\s*// type:func", syms, re.M)}
    def orig_addr(n: str) -> int | None:
        if m := re.fullmatch(r"func_([0-9A-F]{8})", n):
            return int(m.group(1), 16)
        return known.get(n)
    addr = orig_addr(name)
    if addr is None:
        return None
    names = re.findall(r"^\s+0x[0-9a-f]{8}\s+([A-Za-z_]\w*)\s*$", map_path.read_text(), re.M)
    starts = sorted({a for a in (orig_addr(n) for n in names) if a is not None} | set(known.values()))
    nxt = next((a for a in starts if a > addr), None)
    return (addr, nxt - addr) if nxt else None


def disasm(data: bytes, vram: int, addr: int, size: int, loose: bool = False, shape: bool = False) -> list[str]:
    off = addr - vram + HEADER
    out = []
    for i in range(0, size, 4):
        w, = struct.unpack_from("<I", data, off + i)
        ins = rabbitizer.Instruction(w, vram=addr + i)
        text = ins.disassemble()
        if loose:
            # ignore operands that only encode addresses (calls, %hi/%lo pairs)
            name = ins.getOpcodeName()
            if name in ("jal", "j"):
                text = name + " <addr>"
            elif name == "lui" or (name in ("addiu", "ori", "lw", "sw", "lh", "sh", "lb", "sb", "lhu", "lbu")
                                   and ins.rs.name not in ("sp", "zero", "gp")):
                text = re.sub(r"-?0x[0-9A-Fa-f]+", "<imm>", text) if name in ("lui",) else text
        if shape:
            # registers and opcodes only: every immediate / offset / target masked
            text = re.sub(r"-?0x[0-9A-Fa-f]+|\b\d+\b", "N", text)
            text = re.sub(r"\. \+ N \+ \(N << N\)|func_[0-9A-F]+", "L", text)
        out.append(text)
    return out


def main() -> None:
    loose = "--loose" in sys.argv
    shape = "--shape" in sys.argv
    argv = [a for a in sys.argv if a not in ("--loose", "--shape")]
    if len(argv) < 3:
        sys.exit(__doc__)
    target, what = argv[1], argv[2]
    orig_p, built_p, map_p = target_files(target)
    if what.startswith("0x"):
        addr, size = int(what, 16), int(argv[3], 16)
        baddr, bsize = addr, size
    else:
        baddr, bsize = lookup(map_p, what)
        addr, size = lookup_original(target, what, map_p) or (baddr, bsize)
    orig, built = orig_p.read_bytes(), built_p.read_bytes()
    vram, = struct.unpack_from("<I", orig, 0x18)
    a = disasm(orig, vram, addr, size, loose, shape)
    b = disasm(built, vram, baddr, bsize, loose, shape)
    ndiff = abs(len(a) - len(b))
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else ""
        y = b[i] if i < len(b) else ""
        mark = "  " if x == y else "!!"
        ndiff += x != y and i < min(len(a), len(b))
        print(f"{addr + i * 4:08X} {mark} {x:<44} {y if x != y else ''}")
    sizes = f"{size:#x} bytes" if size == bsize else f"original {size:#x} bytes, built {bsize:#x}"
    print(f"{what}: {'MATCH' if ndiff == 0 else f'{ndiff} differing instruction(s)'} ({sizes})")


if __name__ == "__main__":
    main()
