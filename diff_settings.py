"""Settings for asm-differ (tools/asm-differ/diff.py), run from the repo root:

    python3 tools/asm-differ/diff.py func_8005D1B8           # executable found from the .map files
    python3 tools/asm-differ/diff.py -t blasto func_800A67A4 # or named with -t
    python3 tools/asm-differ/diff.py -mw func_8005D1B8       # rebuild (ninja) and watch the sources

It compares the built executable in build/<target>/ with the original one in
disks/us/. A function still in INCLUDE_ASM (or in the #else of a
NON_MATCHING block) always matches, since the build uses the original asm.
"""

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
TARGETS = ["scus", "bootup", "init2", "frontend", "blasto", "babes"]


def add_custom_arguments(parser):
    parser.add_argument(
        "-t",
        "--target",
        choices=TARGETS,
        help="executable to diff in (default: the one whose .map has the function)",
    )


def find_target(name):
    hits = []
    for t in TARGETS:
        m = ROOT / "build" / t / f"{t}.map"
        if m.is_file() and re.search(rf"\s{re.escape(name)}\s*$", m.read_text(errors="replace"), re.M):
            hits.append(t)
    if len(hits) == 1:
        return hits[0]
    if not hits:
        raise SystemExit(f"diff_settings: {name} is in no build/*/*.map; build first or pass -t")
    raise SystemExit(f"diff_settings: {name} is in {', '.join(hits)}; pick one with -t")


def apply(config, args):
    target = getattr(args, "target", None) or find_target(args.start)
    yml = (ROOT / "config" / f"{target}.yaml").read_text()
    exe = re.search(r"^name:\s*(\S+)", yml, re.M).group(1)

    config["arch"] = "mipsel"
    config["baseimg"] = f"disks/us/{exe}"
    config["myimg"] = f"build/{target}/{exe}"
    config["mapfile"] = f"build/{target}/{target}.map"
    config["map_format"] = "gnu"
    config["source_directories"] = ["src", "include"]
    config["objdump_executable"] = "mipsel-linux-gnu-objdump"
    config["build_system"] = "ninja"
    config["make_command"] = ["ninja"]
    config["makeflags"] = []
