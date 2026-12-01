#!/usr/bin/env python3
"""Decompilation progress of the game code (PsyQ libraries excluded).

    .venv/bin/python tools/progress.py            # table for every target
    .venv/bin/python tools/progress.py --json     # machine readable
    .venv/bin/python tools/progress.py --report build/progress.json
                                                  # objdiff-style report for tools/progress_site.py
    .venv/bin/python tools/progress.py scus init2

How it is measured:

* Game code = the `c` and `asm` subsegments of config/<target>.yaml whose
  names don't start with `psyq/` (those are the SDK libraries, which are
  not meant to be decompiled).
* A function counts as decompiled when it is compiled from C. Functions that
  are still assembly carry a `<name>.NON_MATCHING` symbol in the linker map
  (splat's `nonmatching` macro, used by INCLUDE_ASM and asm files alike).
* Sizes come from the map of a build that matches the original, so every
  address is the original's. A target whose build doesn't match is reported
  as such and left out of the totals - its numbers would not mean anything.

Run `ninja` first.
"""

from __future__ import annotations

import hashlib
import json
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HEADER = 0x800


@dataclass
class Result:
    target: str
    exe: str
    matching: bool
    funcs_total: int = 0
    funcs_done: int = 0
    bytes_total: int = 0
    bytes_done: int = 0
    files: dict[str, list[int]] = field(default_factory=dict)  # name -> [done, total] bytes


def game_ranges(yml: str) -> list[tuple[str, int, int]]:
    """(subsegment name, vram start, vram end) of the game code."""
    vram = int(re.search(r"^\s+vram:\s*(0x[0-9A-Fa-f]+)", yml, re.M).group(1), 16)
    subs = []
    for m in re.finditer(r"^\s*- \[(0x[0-9A-Fa-f]+), (\.?\w+)(?:, ([^\]]+))?\]"
                         r"|^\s*- \{ start: (0x[0-9A-Fa-f]+), type: (\w+)", yml, re.M):
        if m.group(1):
            subs.append((int(m.group(1), 16), m.group(2), (m.group(3) or "").strip()))
        else:
            subs.append((int(m.group(4), 16), m.group(5), ""))
    subs.sort(key=lambda s: s[0])
    out = []
    for i, (off, kind, name) in enumerate(subs):
        if kind not in ("c", "asm") or name.startswith("psyq/") or i + 1 == len(subs):
            continue
        end = subs[i + 1][0]
        out.append((name, off - HEADER + vram, end - HEADER + vram))
    return out


def measure(target: str) -> Result:
    yml = (ROOT / "config" / f"{target}.yaml").read_text()
    exe = re.search(r"^name:\s*(\S+)", yml, re.M).group(1)
    sha1 = re.search(r"^sha1:\s*([0-9a-f]{40})", yml, re.M).group(1)
    built = ROOT / "build" / target / exe
    mapf = ROOT / "build" / target / f"{target}.map"
    matching = built.is_file() and hashlib.sha1(built.read_bytes()).hexdigest() == sha1
    res = Result(target, exe, matching)
    if not matching or not mapf.is_file():
        return res

    syms: dict[int, set[str]] = {}
    for a, name in re.findall(r"^\s+0x([0-9a-f]{8})\s+([A-Za-z_][\w.]*)\s*$", mapf.read_text(), re.M):
        syms.setdefault(int(a, 16), set()).add(name)

    for name, lo, hi in game_ranges(yml):
        starts = []
        for a in sorted(x for x in syms if lo <= x < hi):
            funcs = [n for n in syms[a] if not n.endswith(".NON_MATCHING")
                     and not n.startswith(("D_", "jtbl_", "__maspsx"))]
            if funcs:
                asm = any(f"{n}.NON_MATCHING" in syms[a] for n in funcs)
                starts.append((a, not asm))
        done = total = 0
        for i, (a, is_c) in enumerate(starts):
            size = (starts[i + 1][0] if i + 1 < len(starts) else hi) - a
            total += size
            done += size if is_c else 0
            res.funcs_total += 1
            res.funcs_done += is_c
        res.bytes_total += total
        res.bytes_done += done
        res.files[name] = [done, total]
    return res


def pct(a: int, b: int) -> str:
    return f"{100 * a / b:5.1f}%" if b else "   - "


def main() -> None:
    argv = sys.argv[1:]
    if "--report" in argv:
        del argv[argv.index("--report") + 1]
    args = [a for a in argv if not a.startswith("--")]
    targets = args or [p.stem for p in sorted((ROOT / "config").glob("*.yaml"))]
    order = ["scus", "bootup", "init2", "frontend", "blasto", "babes"]
    targets.sort(key=lambda t: order.index(t) if t in order else len(order))
    results = [measure(t) for t in targets]

    if "--json" in sys.argv:
        print(json.dumps([r.__dict__ for r in results], indent=1))
        return

    if "--report" in sys.argv:
        out = Path(sys.argv[sys.argv.index("--report") + 1])
        bad = [r.exe for r in results if not r.matching]
        if bad:
            sys.exit(f"progress: not writing a report, these builds don't match: {', '.join(bad)}")
        def measures(rs: list[Result]) -> dict:
            return {
                "total_code": sum(r.bytes_total for r in rs),
                "matched_code": sum(r.bytes_done for r in rs),
                "total_functions": sum(r.funcs_total for r in rs),
                "matched_functions": sum(r.funcs_done for r in rs),
            }
        report = {
            "measures": measures(results),
            "categories": [{"id": r.target, "name": r.exe, "measures": measures([r])} for r in results],
        }
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(json.dumps(report, indent=1) + "\n")
        print(f"progress: wrote {out}")
        return

    print(f"{'target':<10} {'file':<13} {'functions':>16} {'game code bytes':>24}")
    tf = tfd = tb = tbd = 0
    for r in results:
        if not r.matching:
            print(f"{r.target:<10} {r.exe:<13} {'build does not match the original - run ninja':>41}")
            continue
        print(f"{r.target:<10} {r.exe:<13} {r.funcs_done:>5} / {r.funcs_total:<5} {pct(r.funcs_done, r.funcs_total)}"
              f" {r.bytes_done:>#9x} / {r.bytes_total:<#9x} {pct(r.bytes_done, r.bytes_total)}")
        if "--files" in sys.argv:
            for name, (d, t) in r.files.items():
                print(f"{'':<10} {name:<24} {d:>#9x} / {t:<#9x} {pct(d, t)}")
        tf += r.funcs_total
        tfd += r.funcs_done
        tb += r.bytes_total
        tbd += r.bytes_done
    print(f"{'total':<24} {tfd:>5} / {tf:<5} {pct(tfd, tf)} {tbd:>#9x} / {tb:<#9x} {pct(tbd, tb)}")


if __name__ == "__main__":
    main()
