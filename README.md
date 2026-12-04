# Blasto Decompile 

![image](https://i.imgur.com/kvp435W.png)

A matching decompilation of *Blasto* (PlayStation, NTSC-U, 1998).

## Progress

[![Build Status]][actions] [![Code Progress]][progress] [![Functions Progress]][progress]

[Build Status]: https://github.com/fmil95/blasto-decomp/actions/workflows/progress_report.yml/badge.svg
[actions]: https://github.com/fmil95/blasto-decomp/actions/workflows/progress_report.yml
[Code Progress]: https://fmil95.github.io/blasto-decomp/badges/all_code.svg
[Functions Progress]: https://fmil95.github.io/blasto-decomp/badges/all_functions.svg
[progress]: https://fmil95.github.io/blasto-decomp/

| Executable | Purpose | Status |
|------------|---------|--------|
| SCUS_944.12 | Boot loader (first program on the disc) | ![code](https://fmil95.github.io/blasto-decomp/badges/scus_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/scus_functions.svg) |
| BOOTUP.EXE | Boot loader that runs the next program | ![code](https://fmil95.github.io/blasto-decomp/badges/bootup_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/bootup_functions.svg) |
| INIT2.EXE | Dongle checker | ![code](https://fmil95.github.io/blasto-decomp/badges/init2_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/init2_functions.svg) |
| FRONTEND.EXE | Front end / menus | ![code](https://fmil95.github.io/blasto-decomp/badges/frontend_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/frontend_functions.svg) |
| BLASTO.EXE | Main game | ![code](https://fmil95.github.io/blasto-decomp/badges/blasto_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/blasto_functions.svg) |
| BABES.EXE | Main game variant | ![code](https://fmil95.github.io/blasto-decomp/badges/babes_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/babes_functions.svg) |

Only **game code** is counted, never the PsyQ libraries. The badges and the [progress page](https://fmil95.github.io/blasto-decomp/), which has a history chart, are rebuilt by CI on every push to `master`.

## Setup

You need Linux or WSL, Python 3.10+, `binutils-mipsel-linux-gnu`, `cpp-mipsel-linux-gnu` and `ninja-build`.

```bash
tools/setup.sh
```

Copy the six executables from your own disc into `disks/us/`.

You also need **the PsyQ 4.1 SDK** (Sony's "Run-time Library Release 4.1", the one the game was built with). Copy your own installation to `include/psyq/`, so that `include/psyq/PSX/INCLUDE/LIBGPU.H` exists. Like the game files, it isn't part of the repository and is gitignored. `configure.py` won't run without it, and it generates the lower-case, LF copy of the headers the compiler uses (`build/psyq/include/`).

## Building

```bash
.venv/bin/python configure.py     # run splat for every target, then write build.ninja
ninja                             # build everything and check the SHA-1s
ninja scus                        # or build one target
```

Run `configure.py` again whenever you change `config/*.yaml` or `config/symbol_addrs.*.txt`. If only C files changed, `ninja` is enough.

Outputs are `build/<target>/<FILE>` plus a `.map` and an `.elf`.

Every `ninja` run ends by comparing the built executables with the originals (`tools/check.py`):

```
Comparing build output with the original executables:
  OK    SCUS_944.12   matches the original  (sha1 0ca5692932da0e10526a0dd7b45a711a84cf712a)
  ...
MATCH: all 6 executables match the originals byte-for-byte.
```

If something differs, the line says `FAIL`, shows the expected and built SHA-1, and gives the first differing file offset with its RAM address. The build then exits with an error.

## Contact

<img src="https://i.imgur.com/TDIwKMA.png"/> 

For more discussion, join my Discord server which has a dedicated **#blasto-decomp** channel to talk exclusively about this project:

[![Join the Discord](https://dcbadge.limes.pink/api/server/https://discord.gg/NBFRhENhhj)](https://discord.gg/NBFRhENhhj)
