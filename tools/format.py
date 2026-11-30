#!/usr/bin/env python3
"""Format (or check) all project C sources and headers with clang-format.

    .venv/bin/python tools/format.py           # rewrite files in place
    .venv/bin/python tools/format.py --check   # list badly formatted files, exit 1 if any

Style lives in .clang-format (Allman braces). Generated headers from splat
(include/include_asm.h) are skipped.
"""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SKIP = {ROOT / "include" / "include_asm.h"}


def clang_format() -> str:
    venv = ROOT / ".venv" / "bin" / "clang-format"
    if venv.exists():
        return str(venv)
    found = shutil.which("clang-format")
    if not found:
        sys.exit("clang-format not found: run tools/setup.sh")
    return found


def main() -> None:
    check = "--check" in sys.argv
    files = sorted(p for d in ("src", "include") for p in (ROOT / d).rglob("*.[ch]") if p not in SKIP)
    cf = clang_format()
    bad = []
    for f in files:
        if check:
            r = subprocess.run([cf, "--dry-run", "--Werror", str(f)], capture_output=True, text=True)
            if r.returncode:
                bad.append(f)
        else:
            subprocess.run([cf, "-i", str(f)], check=True)
    if check:
        for f in bad:
            print(f"needs formatting: {f.relative_to(ROOT)}")
        if bad:
            print("run: .venv/bin/python tools/format.py")
        else:
            print(f"format OK ({len(files)} files)")
        sys.exit(1 if bad else 0)
    print(f"formatted {len(files)} files")


if __name__ == "__main__":
    main()
