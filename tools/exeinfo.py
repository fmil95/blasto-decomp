#!/usr/bin/env python3
"""Analyse a PsyQ-linked PS-X EXE and print the values a splat config needs.

Reads the standard PsyQ startup code (__SN_ENTRY_POINT) to get the bss range
and $gp, then estimates where .text starts and ends inside the image:

    rodata | text | data (.data/.sdata) | bss (.sbss/.bss, not in file)

Usage: tools/exeinfo.py disks/us/FRONTEND.EXE [--yaml NAME]
"""

from __future__ import annotations

import argparse
import hashlib
import struct
import sys
from pathlib import Path

import rabbitizer

JR_RA = 0x03E00008
HEADER = 0x800


class Exe:
    def __init__(self, path: Path):
        self.path = path
        self.data = path.read_bytes()
        if self.data[:8] != b"PS-X EXE":
            sys.exit(f"{path}: not a PS-X EXE")
        self.entry, = struct.unpack_from("<I", self.data, 0x10)
        self.vram, self.text_size = struct.unpack_from("<II", self.data, 0x18)

    def off(self, addr: int) -> int:
        return addr - self.vram + HEADER

    def addr(self, off: int) -> int:
        return off - HEADER + self.vram

    def word(self, off: int) -> int:
        return struct.unpack_from("<I", self.data, off)[0]

    def insn(self, off: int) -> rabbitizer.Instruction:
        return rabbitizer.Instruction(self.word(off), vram=self.addr(off))

    # -- startup code -------------------------------------------------------

    def startup(self) -> dict[str, int]:
        """Decode lui/addiu pairs of the PsyQ crt0: bss start/end and $gp."""
        regs: dict[str, int] = {}
        found: dict[str, int] = {}
        off = self.off(self.entry)
        for i in range(64):
            ins = self.insn(off + i * 4)
            name = ins.getOpcodeName()
            if name == "lui":
                regs[ins.rt.name] = ins.getProcessedImmediate() << 16
            elif name == "addiu" and ins.rs.name in regs:
                val = (regs[ins.rs.name] + ins.getProcessedImmediate()) & 0xFFFFFFFF
                regs[ins.rt.name] = val
                if ins.rt.name == "gp":
                    found["gp"] = val
                    break
                # first two pairs: v0 = bss start, v1 = bss end (clear loop)
                if ins.rt.name == "v0" and "bss_start" not in found:
                    found["bss_start"] = val
                elif ins.rt.name == "v1" and "bss_end" not in found:
                    found["bss_end"] = val
        missing = {"gp", "bss_start", "bss_end"} - found.keys()
        if missing:
            sys.exit(f"{self.path}: could not decode startup code ({missing})")
        return found

    # -- text range ---------------------------------------------------------

    def jal_targets(self, end_off: int) -> list[int]:
        tgts = set()
        lo, hi = self.vram, self.addr(end_off)
        for off in range(HEADER, end_off, 4):
            w = self.word(off)
            if w >> 26 == 3:  # jal
                t = (self.addr(off) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
                if lo <= t < hi:
                    tgts.add(t)
        return sorted(tgts)

    def text_end(self, data_end_off: int) -> int:
        last = max(
            off for off in range(HEADER, data_end_off, 4)
            if self.word(off) == JR_RA or self.word(off) in (0x01400008, 0x01200008)  # jr ra / jr t2 / jr t1 (BIOS stubs)
        )
        end = last + 8
        while end < data_end_off and self.word(end) == 0:
            end += 4
        return end

    def text_start(self, text_end_off: int) -> int:
        # Functions that are called form the bulk of .text; the lowest call
        # target is (almost always) at or right after the rodata/text border.
        start = self.off(self.jal_targets(text_end_off)[0])
        # Walk back over uncalled functions placed before it (e.g. empty
        # `jr ra; nop` stubs, or functions only reached via pointers).
        while self.word(start - 8) == JR_RA:
            body = start - 8
            p = body
            for _ in range(256):
                p -= 4
                w = self.word(p)
                if w == JR_RA or not self.insn(p).isValid():
                    p = None
                    break
                if (w >> 16) == 0x27BD and (w & 0x8000):  # addiu sp, sp, -N
                    break
            start = p if p is not None else body
        return start

    def invalid_words(self, start: int, end: int) -> list[tuple[int, int]]:
        """Words in .text that decode as MIPS II+ opcodes: GNU as (-march=r3000)
        rejects them, so they must be data. Declare them in symbol_addrs."""
        runs: list[tuple[int, int]] = []
        for off in range(start, end, 4):
            ins = self.insn(off)
            name = ins.getOpcodeName()
            bad = ins.isValid() and name in {
                "tltu", "tlt", "tge", "tgeu", "teq", "tne", "beql", "bnel", "blezl", "bgtzl",
                "ll", "sc", "ldc1", "sdc1", "lwc1", "swc1", "daddi", "daddiu", "ld", "sd",
                "ldl", "ldr", "sdl", "sdr", "dsll", "dsrl", "dsra", "dsubu", "daddu",
            }
            if bad:
                if runs and runs[-1][1] == off:
                    runs[-1] = (runs[-1][0], off + 4)
                else:
                    runs.append((off, off + 4))
        return runs


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("exe", type=Path)
    ap.add_argument("--yaml", metavar="NAME", help="print a splat config for target NAME")
    args = ap.parse_args()

    exe = Exe(args.exe)
    s = exe.startup()
    bss_off = exe.off(s["bss_start"])
    t_end = exe.text_end(bss_off)
    t_start = exe.text_start(t_end)
    bss_size = s["bss_end"] - s["bss_start"]

    if not args.yaml:
        print(f"file        {args.exe}  size {len(exe.data):#x}")
        print(f"sha1        {hashlib.sha1(exe.data).hexdigest()}")
        print(f"vram        {exe.vram:#010x}  entry {exe.entry:#010x}")
        print(f"gp          {s['gp']:#010x}")
        print(f"rodata      {HEADER:#x}")
        print(f"text        {t_start:#x} ({exe.addr(t_start):#010x})")
        print(f"data        {t_end:#x} ({exe.addr(t_end):#010x})")
        print(f"bss         {bss_off:#x} ({s['bss_start']:#010x}) size {bss_size:#x}")
        tail = exe.data[bss_off:]
        print(f"file tail   {len(tail):#x} bytes after bss start, all zero: {not any(tail)}")
        for a, b in exe.invalid_words(t_start, t_end):
            print(f"non-code    {a:#x}-{b:#x} ({exe.addr(a):#010x}, {b - a:#x} bytes)")
        return

    name = args.yaml
    print(f"""name: {args.exe.name}
sha1: {hashlib.sha1(exe.data).hexdigest()}
options:
  basename: {name}
  target_path: {args.exe.as_posix()}
  elf_path: build/{name}/{name}.elf
  base_path: ..
  platform: psx
  compiler: PSYQ

  asm_path: asm/{name}
  # shared sources: subsegment names are paths under src/ (e.g. boot/main)
  src_path: src
  build_path: build/{name}
  asset_path: assets/{name}

  ld_script_path: linker/{name}.ld
  ld_dependencies: False
  ld_bss_is_noload: True
  ld_align_segment_vram_end: False
  ld_align_section_vram_end: False

  symbol_addrs_path:
    - config/symbol_addrs.{name}.txt
  undefined_funcs_auto_path: linker/undefined_funcs_auto.{name}.txt
  undefined_syms_auto_path: linker/undefined_syms_auto.{name}.txt

  find_file_boundaries: False
  gp_value: {s['gp']:#010X}

  o_as_suffix: True
  use_legacy_include_asm: False
  # PsyQ gcc with -G>0 moves functions after top-level asm; see maspsx README
  include_asm_macro_style: maspsx_hack
  section_order: [".rodata", ".text", ".data", ".bss"]

  subalign: 2
  string_encoding: ASCII
  data_string_encoding: ASCII
  rodata_string_guesser_level: 2
  data_string_guesser_level: 2

segments:
  - name: header
    type: header
    start: 0x0

  - name: main
    type: code
    start: 0x800
    vram: {exe.vram:#010X}
    bss_size: {bss_size:#X}
    subsegments:
      - [0x800, rodata, rodata]
      - [{t_start:#X}, asm, text]
      - [{t_end:#X}, data, data]
      - {{ start: {bss_off:#X}, type: bss, vram: {s['bss_start']:#010X}, name: bss }}
  - [{len(exe.data):#X}]""".replace("0X", "0x"))


if __name__ == "__main__":
    main()
