#!/usr/bin/env python3
"""First-pass decompilation of one function with m2c.

    .venv/bin/python tools/decompile.py init2 func_80055E4C
    .venv/bin/python tools/decompile.py init2 func_80055E4C --no-context

Finds the function in asm/<target>/nonmatchings/, gives m2c the project
headers (common.h, psyq.h, ...) as context, and prints the C. The output is
a starting point: fix types, names and control flow until tools/asm-differ/diff.py
reports a match, then format with `ninja format`.
"""

from __future__ import annotations

import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
M2C = ROOT / "tools" / "m2c" / "m2c.py"
CONTEXT_HEADERS = ["common.h", "psyq.h", "boot.h"]


def find_asm(target: str, func: str) -> Path:
    hits = list((ROOT / "asm" / target / "nonmatchings").rglob(f"{func}.s"))
    if hits:
        return hits[0]
    # Not yet decompiled: cut the function out of the .s file splat produced
    # (from its `nonmatching` line to the next one) into a temporary file.
    for s in sorted((ROOT / "asm" / target).rglob("*.s")):
        lines = s.read_text().splitlines(keepends=True)
        start = next((i for i, l in enumerate(lines) if l.startswith(f"nonmatching {func},")), None)
        if start is None:
            continue
        end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith("nonmatching ")), len(lines))
        out = Path(tempfile.mkstemp(suffix=".s", prefix=f"{func}_")[1])
        out.write_text(".include \"macro.inc\"\n" + "".join(lines[start:end]))
        return out
    sys.exit(f"{func} not found under asm/{target} (neither in nonmatchings nor as a glabel)")


def context_file(extra: list[str]) -> Path:
    src = "".join(f'#include "{h}"\n' for h in CONTEXT_HEADERS + extra)
    out = subprocess.run(
        ["mipsel-linux-gnu-cpp", "-P", "-undef", "-Wno-endif-labels", "-Iinclude", "-Isrc", "-Ibuild/psyq/include", "-DM2CTX",
         "-D__GNUC__=2", "-D_LANGUAGE_C", "-DLANGUAGE_C", "-D_MIPSEL", "-Dmips", "-D__mips__"],
        input=src, capture_output=True, text=True, cwd=ROOT, check=True,
    ).stdout
    tmp = Path(tempfile.mkstemp(suffix=".ctx.c")[1])
    tmp.write_text(out)
    return tmp


def main() -> None:
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    flags = [a for a in sys.argv[1:] if a.startswith("--")]
    if len(args) < 2:
        sys.exit(__doc__)
    target, func, *extra = args
    asm = find_asm(target, func)
    cmd = [sys.executable, str(M2C), "-t", "mips-gcc-c", "--pointer-style", "right"]
    if "--no-context" not in flags:
        cmd += ["--context", str(context_file(extra))]
    cmd.append(str(asm))
    sys.exit(subprocess.run(cmd, cwd=ROOT).returncode)


if __name__ == "__main__":
    main()
