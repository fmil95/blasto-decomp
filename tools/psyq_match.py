#!/usr/bin/env python3
"""Find PsyQ library objects inside a PS-X EXE using lab313ru's signatures.

Signatures (tools/psyq_signatures/<ver>/<LIB>.json) hold, for every object in
a library, the bytes of its .text with relocated bytes wildcarded, plus the
function labels at their offsets.

    tools/psyq_match.py disks/us/BLASTO.EXE --versions       # score every SDK version
    tools/psyq_match.py disks/us/BLASTO.EXE -v 420           # list matched objects
    tools/psyq_match.py disks/us/BLASTO.EXE -v 420 --json out.json
"""

from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SIGS = ROOT / "tools" / "psyq_signatures"
HEADER = 0x800

# Tiny objects (e.g. a 3-instruction BIOS call stub) match all over the place;
# only accept those when their position is confirmed by a neighbour.
MIN_UNIQUE_LEN = 24


@dataclass
class Obj:
    lib: str
    name: str
    size: int
    pattern: re.Pattern
    labels: list[tuple[str, int]]
    fixed: int  # number of non-wildcard bytes
    index: int  # position in the library archive (= psylink pull order)


@dataclass
class Match:
    obj: Obj
    off: int  # file offset

    @property
    def end(self) -> int:
        return self.off + self.obj.size


def load_sigs(ver: str) -> list[Obj]:
    objs = []
    for path in sorted((SIGS / ver).glob("*.json")):
        lib = path.name.split(".")[0]
        for index, e in enumerate(json.loads(path.read_text())):
            toks = e.get("sig", "").split()
            if not toks:
                continue
            pat = b"".join(b"." if t == "??" else re.escape(bytes([int(t, 16)])) for t in toks)
            objs.append(Obj(
                lib=lib,
                name=e["name"],
                size=len(toks),
                pattern=re.compile(pat, re.S),
                labels=[(l["name"], l["offset"]) for l in e.get("labels", [])],
                fixed=sum(t != "??" for t in toks),
                index=index,
            ))
    return objs


def find_all(data: bytes, obj: Obj, lo: int, hi: int) -> list[int]:
    out = []
    pos = lo
    while True:
        m = obj.pattern.search(data, pos, hi)
        if not m:
            return out
        if m.start() % 4 == 0:
            out.append(m.start())
        pos = m.start() + 1


def match(data: bytes, ver: str, lo: int, hi: int) -> list[Match]:
    objs = load_sigs(ver)
    cands: list[Match] = []
    for o in objs:
        if o.fixed < 8:
            continue
        for off in find_all(data, o, lo, hi):
            cands.append(Match(o, off))

    # Prefer the most specific signature for each place: big objects first.
    cands.sort(key=lambda m: (-m.obj.fixed, m.off))
    taken: list[Match] = []
    occupied: list[tuple[int, int]] = []

    def free(a: int, b: int) -> bool:
        return all(b <= x or a >= y for x, y in occupied)

    counts: dict[int, int] = {}
    for m in cands:
        counts[id(m.obj)] = counts.get(id(m.obj), 0) + 1

    # pass 1: unique, reasonably long matches
    for m in cands:
        if m.obj.size >= MIN_UNIQUE_LEN and counts[id(m.obj)] == 1 and free(m.off, m.end):
            taken.append(m)
            occupied.append((m.off, m.end))
    # pass 2: anything (incl. tiny/ambiguous) that touches an accepted object
    changed = True
    while changed:
        changed = False
        edges = {x for x, _ in occupied} | {y for _, y in occupied}
        for m in cands:
            if not free(m.off, m.end):
                continue
            if m.off in edges or m.end in edges or _aligned_gap(m, edges):
                taken.append(m)
                occupied.append((m.off, m.end))
                changed = True
    taken.sort(key=lambda m: m.off)
    return resolve_identities(taken, objs)


def resolve_identities(taken: list[Match], objs: list[Obj]) -> list[Match]:
    """Several objects can share a signature byte-for-byte (e.g. LIBSND
    DE_15..DE_19). Each object is linked at most once and psylink pulls them
    in archive order, so give each spot the first unused equivalent object
    that continues the run of its neighbours."""
    groups: dict[bytes, list[Obj]] = {}
    for o in objs:
        groups.setdefault(o.pattern.pattern, []).append(o)
    used: set[int] = set()
    prev: Obj | None = None
    out = []
    for i, m in enumerate(taken):
        alts = groups[m.obj.pattern.pattern]
        if len(alts) > 1:
            nxt = taken[i + 1].obj if i + 1 < len(taken) else None
            def score(o: Obj) -> tuple:
                same_prev = prev is not None and o.lib == prev.lib
                same_next = nxt is not None and o.lib == nxt.lib
                after_prev = same_prev and o.index > prev.index
                return (id(o) in used, not after_prev, not (same_prev or same_next), o.index)
            best = min(alts, key=score)
            m = Match(best, m.off)
        used.add(id(m.obj))
        prev = m.obj
        out.append(m)
    return out


def _aligned_gap(m: Match, edges: set[int]) -> bool:
    # objects are padded to 4 bytes; allow up to 3 words of padding between them
    return any(m.off - g in edges or m.end + g in edges for g in (4, 8, 12))


def exe_info(path: Path) -> tuple[bytes, int, int]:
    data = path.read_bytes()
    vram, = struct.unpack_from("<I", data, 0x18)
    return data, vram, len(data)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("exe", type=Path)
    ap.add_argument("-v", "--version", default=None, help="SDK version dir, e.g. 420")
    ap.add_argument("--versions", action="store_true", help="score all versions")
    ap.add_argument("--json", type=Path, help="write matches as JSON")
    args = ap.parse_args()

    data, vram, size = exe_info(args.exe)
    lo, hi = HEADER, size

    if args.versions:
        for ver in sorted(p.name for p in SIGS.iterdir() if p.is_dir() and p.name.isdigit()):
            ms = match(data, ver, lo, hi)
            exact = sum(1 for m in ms if bytes(data[m.off:m.end]) and m.obj.size >= MIN_UNIQUE_LEN)
            print(f"{ver}: {len(ms):4} objects, {sum(m.obj.size for m in ms):#8x} bytes ({exact} long)")
        return

    if not args.version:
        sys.exit("pass -v VERSION or --versions")
    ms = match(data, args.version, lo, hi)
    for m in ms:
        a = m.off - HEADER + vram
        names = ", ".join(n for n, _ in m.obj.labels[:4])
        print(f"{m.off:#08x} {a:#010x} {m.obj.size:#06x} {m.obj.lib:9} {m.obj.name:14} {names}")
    print(f"{len(ms)} objects, {sum(m.obj.size for m in ms):#x} bytes")
    if args.json:
        args.json.write_text(json.dumps([
            {"lib": m.obj.lib, "obj": m.obj.name, "off": m.off, "vram": m.off - HEADER + vram,
             "size": m.obj.size, "labels": [{"name": n, "vram": m.off - HEADER + vram + o} for n, o in m.obj.labels]}
            for m in ms
        ], indent=1))


if __name__ == "__main__":
    main()
