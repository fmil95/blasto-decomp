# Blasto (PS1) decompilation

A matching decompilation of *Blasto* (PlayStation, NTSC-U, 1998).

All six executables on the disc rebuild byte-identical:

| Target     | File           | SHA-1                                      | Load addr    | Entry        | Funcs |
|------------|----------------|--------------------------------------------|--------------|--------------|-------|
| `scus`     | `SCUS_944.12`  | `0ca5692932da0e10526a0dd7b45a711a84cf712a` | `0x80014000` | `0x8001D934` | 201   |
| `bootup`   | `BOOTUP.EXE`   | `e11b3c62ae2110a87fde5d7f884e6be665e02456` | `0x80014000` | `0x8001D830` | 201   |
| `init2`    | `INIT2.EXE`    | `f9f069d9b139489ee5eb706c42dce7f38a4ad1de` | `0x80034800` | `0x80066770` | 387   |
| `frontend` | `FRONTEND.EXE` | `ebbc721aae331ea46bd6731e1e0a403010e4f4ee` | `0x80034800` | `0x8006A7D4` | 983   |
| `blasto`   | `BLASTO.EXE`   | `9963ac0d4bc92324a068706cfe84c4ff272a5955` | `0x80034800` | `0x800A6840` | 2094  |
| `babes`    | `BABES.EXE`    | `cd5f62861c57b47af5e40c4a269a6db81845ca1c` | `0x80034800` | `0x800A6758` | 2094  |

`SCUS_944.12` is the boot executable. It chain-loads `\%s.EXE;1`, starting with `FRONTEND`.

### Shared code

Comparing opcode sequences (ignoring addresses) shows how much code the executables share:

| Pair                  | Functions with identical opcodes |
|-----------------------|----------------------------------|
| `bootup` → `scus`     | 198 / 201  |
| `babes` → `blasto`    | 2082 / 2094 |
| `frontend` → `blasto` | 876 / 983  |
| `init2` → `blasto`    | 187 / 387  |
| `scus` → `blasto`     | 124 / 201 (mostly PsyQ libraries) |

So most C only needs writing once. Keep shared code in a common source tree. Use the `VERSION_<TARGET>` define (for example `VERSION_BABES`) for the few places where the executables differ.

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

## Decompilation status

| Target | Game code | Decompiled |
|--------|-----------|------------|
| `scus` | 6 functions, `0x80014AB8`–`0x80015014` | **6 / 6, all matching.** Code and data are in [`src/boot/main.c`](src/boot/main.c). |
| `bootup` | 6 functions, `0x80014AAC`–`0x80014F40` | **6 / 6, all matching.** Same file, built with `VERSION_BOOTUP`. |
| `init2` | 87 functions, `0x80055C50`–`0x8005AC60` | **80 / 87 matching** on `master`. The objects are `init2/{main,card,gfx,dongle,ascii}.c` plus the shared `boot/main.c`. card, gfx, dongle and ascii are complete, with their data in C. |
| others | still `asm` | — |

`SCUS_944.12` and `BOOTUP.EXE` were built from one source file, [`src/boot/main.c`](src/boot/main.c). Their five helper functions are identical; only `main` differs. `BOOTUP`'s `main` just runs the executable named in the boot parameter block, and the file selects it with `#if defined(VERSION_SCUS)` / `VERSION_BOOTUP`.

`SCUS_944.12`'s game code is that one object.

`INIT2.EXE` is a dongle checker. It reads `[DONGLE]` records from a PC-side text file and writes or verifies a dongle save file on the memory card. It also has a file browser and a hex viewer. It links the boot loader (`boot/main.c`, `VERSION_INIT2`) for starting the next program.

Branch `wip/init2-main-complete` has all of main's 32 functions in C, with its rodata, `.data` and `.sdata` in their original form. A single `case` of `func_80057664` is still 19 bytes off: the original sets up a call's arguments before storing `atoi()`'s result. On `master`, the 7 functions that depend on that conversion stay as asm. It initialises the system, clears the boot parameter block at `0x80010000` ([`include/boot.h`](include/boot.h)) and fills it with defaults. It then loads `\FRONTEND.EXE;1` from the disc using a retrying CD loader, and runs it with `Exec`. Everything else in the executable is PsyQ library code, which stays as assembly.

### Tracking progress

```bash
ninja progress                                  # per-target table
.venv/bin/python tools/progress.py --files      # per source file
.venv/bin/python tools/progress.py --json       # machine readable
.venv/bin/python tools/progress.py --report build/progress.json
.venv/bin/python tools/progress_site.py site build/progress.json build/site   # badges + page, locally
```

The tool counts only **game code**: the `c`/`asm` subsegments that aren't `psyq/` libraries. A function counts as done when it compiles from C. Every function still in asm has a `.NON_MATCHING` symbol in the linker map, so nothing is guessed. Sizes come from the map of a build that matches the original. A target whose build doesn't match is shown as such and left out of the totals.

### Continuous integration

Two workflows in `.github/workflows/` mirror the soul-re setup:

- **`progress_report.yml`** runs on every push. It builds, checks that all six executables match, checks formatting, writes the progress report and adds a summary table (with deltas) to the run. On `master` it then publishes the badges, `progress.json`, `history.json` and the progress page to GitHub Pages.
- **`verify.yml`** runs on pull requests: build, match check and format check.

Both run inside `ghcr.io/fmil95/blasto-decomp:latest`, a **private** image with the toolchain, the six executables and the PsyQ 4.1 headers, because CI can't build without them. One-time setup:

1. On a machine with the executables in `disks/us/` and the SDK in `include/psyq/`, run `tools/build_image.sh`.
2. Run `docker login ghcr.io` with a token that has `write:packages`, then `docker push ghcr.io/fmil95/blasto-decomp:latest`.
3. On GitHub, open Packages, then `blasto-decomp`, then Package settings. Keep the visibility **Private**, and under "Manage Actions access" add the `blasto-decomp` repository with read access.
4. Go to repository Settings, then Pages, then Build and deployment, and set Source to **GitHub Actions**.

Rebuild and push the image whenever `requirements.txt` changes.

### Saved work in progress

| Branch | What | Open issue |
|--------|------|------------|
| `wip/init2-main-complete` | INIT2's whole main object in C, with its rodata, `.data` and `.sdata` in original form, which would take INIT2 to 87/87 | `func_80057664` case 10 (start key) is 19 bytes off. The original sets up `func_80059C18`'s arguments before storing `atoi()`'s result into `D_800691C0`: the store uses `$a2`, and `$a0 = 0` sits in the delay slot. Every C form tried, with gcc 2.7.2 and 2.8.1, stores first. |

To pick it up again: `git checkout wip/init2-main-complete && .venv/bin/python configure.py init2 && ninja init2`. Then work on that `case` with `tools/fdiff.py init2 func_80057664`.

## Toolchain

The executables were built with the PsyQ SDK, version 4.1. Their library code matches the 4.1 signatures best (103 KB matched in BLASTO.EXE, against 88 KB for 4.2), and every target's library block matches them with no gaps.

```
.c → mipsel-linux-gnu-cpp → PsyQ cc1 (gcc 2.7.2/2.8.1) → maspsx (ASPSX emulation) → mipsel-linux-gnu-as
.s ───────────────────────────────────────────────────────────────────────────────→ mipsel-linux-gnu-as
                                    → mipsel-linux-gnu-ld (splat linker script) → objcopy → PS-X EXE
```

- **splat** splits the executables into assembly and data, and writes the linker scripts.
- **maspsx** (`tools/maspsx`, a git submodule) copies ASPSX's quirks so that plain GNU `as` produces the same bytes: delay-slot filling, `div` checks (`--expand-div`), `$gp`-relative addressing (`-G`).
- **cc1** comes from [decompals/old-gcc](https://github.com/decompals/old-gcc).

Per-target compiler settings are in `TARGETS` in `configure.py`. These are the current guesses, and they get tuned once real functions start matching:

| Setting  | Default | Notes |
|----------|---------|-------|
| `gcc`    | `2.7.2` | Try `2.8.1` if prologues or scheduling don't match. |
| `aspsx`  | `2.56`  | See the version table in the maspsx README. |
| `g`      | `8`     | `BLASTO.EXE` uses `$gp` heavily. Confirm this from the largest `$gp`-addressed variable. |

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

## Code style

C sources and headers use **Allman braces** with a 4-space indent, as defined in [`.clang-format`](.clang-format). clang-format is pinned in `requirements.txt`.

```bash
ninja format          # reformat src/ and include/
ninja format-check    # fail if anything isn't formatted (run before committing)
```

Don't use `register` or `volatile` to force a match. Look for the natural C construct instead (variable reuse, loop shape, declaration order). If a function doesn't match without such a hack, leave it as `INCLUDE_ASM`.

## Layout

```
config/<target>.yaml             splat config (segments, gp value, bss)
config/symbol_addrs.<target>.txt known symbols: names, types, sizes
config/<target>.sha1             checksum of the original file
src/<dir>/                       C source; files used by several targets live in a shared dir (src/boot/)
include/                         shared headers; splat writes include_asm.h and *.inc
asm/<target>/                    generated by splat (gitignored, cleared on each split)
linker/                          generated linker scripts and undefined syms (gitignored)
tools/cc.sh                      the cpp | cc1 | maspsx | as pipeline
```

## Decompiling workflow

1. **Find file boundaries.** Each object file in the original link is one subsegment. Start with the PsyQ libraries (libapi, libc, libgpu, libgte, libcd, libspu, libetc, libsn), which can be found from their `$Id` strings and from signatures. Leave them as `asm`, or as `lib` subsegments once the `.OBJ`s can be extracted.
2. **Carve a C file out of the big `text` block** in `config/<target>.yaml`:
   ```yaml
   - [0x800,  rodata, rodata]
   - [0x12B8, c, boot/main]   # → src/boot/main.c
   - [0x12C0, asm, text]
   ```
   A function's data must end up in the same file as the function. That covers jump tables and string literals in `.rodata`, initialised arrays in `.data`, and small globals in `.sdata`. To do that, give each piece its own subsegment named after the C file, placed in section order: `[0xNNNN, .rodata, main]`, `[0xNNNN, .data, main]`, `[0xNNNN, .sdata, main]`. `config/scus.yaml` is a worked example.
   Every config sets `src_path: src`, so a subsegment name is a path under `src/`. Two targets that share code point at the same file, for example `boot/main` in both `scus.yaml` and `bootup.yaml`. Each target then compiles it with its own `-DVERSION_<TARGET>`.
3. **Rerun `configure.py`.** splat writes `src/<dir>/<file>.c` full of `INCLUDE_ASM(...)` stubs that point into `asm/<target>/nonmatchings/`. Replace them with C one function at a time, and keep `ninja` matching after each change.
4. **Tune functions** with [decomp.me](https://decomp.me) (preset "PSYQ4.1"-ish: gcc 2.7.2 + `-O2 -G8`), [objdiff](https://github.com/encounter/objdiff), m2c and decomp-permuter.

Use `tools/fdiff.py` to compare one function with the original. It takes the original's address from the `func_XXXXXXXX` name or from `config/symbol_addrs`, and the built address from the map:

```bash
ninja; .venv/bin/python tools/fdiff.py scus ReadSectors           # exact diff
.venv/bin/python tools/fdiff.py scus ReadSectors --loose           # ignore call targets and %hi parts
```

The `--loose` mode helps while an earlier function still has the wrong size, because every address after it shifts.

PsyQ gcc 2.7.2 quirks found while matching SCUS:

- **Commons:** uninitialised globals are COMMON symbols, and psylink allocates them in `.sbss`/`.bss`, interleaved across objects. Define them without `extern` (for example `struct XF_HDR *ptr;`). Then maspsx knows their size and emits `$gp`-relative accesses. `tools/cc.sh` passes `--use-comm-section` so they stay real COMMONs.
- **Small arrays:** `la` of a small-data array (such as `char name[] = "BOOTUP";` in `.sdata`) stays `lui`/`addiu`. Only loads and stores become `$gp`-relative.
- **Merged error paths:** several identical `{ f(); return 0; }` blocks get merged into one by gcc. Writing a single `goto fail` label inside a loop instead changes the loop shape.
- **Constants in registers:** a constant passed to several calls (`mode = CdlModeSpeed`) is a local variable when the original keeps it in an `$s` register.
- **Count-down loops:** a counter compared with `-1` comes from `while (--n != -1)`.

More from INIT2:

- **SDK prototypes:** the code is compiled against the real PsyQ 4.1 headers (`include/psyq.h` includes them), so argument types and macros (`setXYWH`, `setSemiTrans`, …) are the original ones. Where the original called something *without* a prototype in scope, the source declares it unprototyped. For example, `dongle.c` calls `PCopen` with two arguments, while `libsn.h` declares three.
- **`$gp` addressing:** ASPSX makes a small variable `$gp`-relative only in a file that *defines* it, either as a COMMON (no `extern`) or initialised. An `extern` declaration gives absolute `lui`/`lw` addressing. This shows which object owns each small variable.
- **Small literals:** string literals of 8 bytes or less go to `.sdata`, not `.rodata`. Main's `.sdata` interleaves globals, literals (in function order) and `static` locals.
- **Static tables in headers:** a `static` table in a header, such as `card.h`'s message strings, gives every file that includes it its own copy of the strings and the table.
- **Unused locals:** the stack frame size reveals unused local buffers, which gcc 2.7 still reserves. Examples are `u8 unused[16]` in `main()` and a 0x2000-byte buffer in `func_800569BC`.
- **Jump tables:** jump tables are `.align 3` relative to the object's section start. INIT2's sprite sheet TIM is a separate data object linked before main, so main's tables sit at addresses ≡ 4 (mod 8).
- **Constants in loops:** `fill = 0xFF;` before a loop, `u8 code` results, `y0 + 2 + sel * 8` and similar each changed register allocation. The fix was always the natural C that compiles that way, never `register` or `volatile`.

### PsyQ libraries

psylink puts the SDK libraries in one contiguous block at the end of `.text`. `tools/psyq_split.py` finds that block using [lab313ru's PsyQ signatures](https://github.com/lab313ru/psx_psyq_signatures), which `tools/setup.sh` downloads. It then writes the block between the `psyq:begin`/`psyq:end` markers in two files:

- `config/<target>.yaml` gets one subsegment per library object, for example `[0x40a64, asm, psyq/libspu/s_i]`. The disassembly lands in `asm/<target>/psyq/<lib>/<obj>.s`.
- `config/symbol_addrs.<target>.txt` gets library function names (`printf`, `RotTrans`, `SsSeqOpen`, and so on).

```bash
.venv/bin/python tools/psyq_match.py disks/us/BLASTO.EXE --versions   # score SDK versions
.venv/bin/python tools/psyq_split.py --all                            # rewrite the generated blocks
.venv/bin/python configure.py && ninja
```

| Target     | Game text                 | Libraries                 | Objects | Library funcs named |
|------------|---------------------------|---------------------------|---------|---------------------|
| `scus`     | `0x80014AB8` (0x55C)      | `0x80015014` (0x8AB0)     | 52      | 201 / 203 |
| `bootup`   | `0x80014AAC` (0x494)      | `0x80014F40` (0x8A80)     | 51      | 200 / 202 |
| `init2`    | `0x80055C50` (0x5010)     | `0x8005AC60` (0xBD84)     | 95      | 304 / 309 |
| `frontend` | `0x80036980` (0x281E4)    | `0x8005EB64` (0x1A0F0)    | 265     | 559 / 571 |
| `blasto`   | `0x80037C1C` (0x6EC1C)    | `0x800A6838` (0x192F4)    | 265     | 555 / 566 |
| `babes`    | `0x80037BD4` (0x6EB7C)    | `0x800A6750` (0x192F4)    | 265     | 555 / 566 |

The library code doesn't need decompiling. Leave it as `asm`, so that only the game code gets decompiled.

Some objects have byte-identical signatures, such as LIBSND `DE_15`–`DE_19`, and LIBSND `UT_ROFF` vs LIBSPU `S_I`. Since each object is linked at most once, in archive order, the matcher gives each such spot the next unused object in its neighbours' library. `_OP_DELE.OBJ` (`if (p) free(p)`) also matches inside game code, but it's left as game code.

Not split yet: each library's rodata, data and bss still sit inside the big `rodata`/`data`/`bss` subsegments.

### Adding an executable

`tools/exeinfo.py` reads the PsyQ startup code (`__SN_ENTRY_POINT`) to get `$gp` and the bss range. It then estimates where text starts and ends, and lists any words in text that only MIPS II could decode (these are data, and GNU as rejects them):

```bash
.venv/bin/python tools/exeinfo.py disks/us/FOO.EXE                       # report
.venv/bin/python tools/exeinfo.py disks/us/FOO.EXE --yaml foo > config/foo.yaml
```

Then add `config/foo.sha1`, `config/symbol_addrs.foo.txt` (at least `__SN_ENTRY_POINT`, plus the flagged data words) and an entry in `TARGETS` in `configure.py`.

### Notes

- `scus` uses `subalign: 4`. psylink aligns each object's sections to 4 bytes, which matters as soon as a C object's rodata (here 0x15 bytes) isn't a multiple of 4.
- `include_asm_macro_style: maspsx_hack` is on. PsyQ gcc with `-G>0` moves functions after top-level `asm()`, which would break `INCLUDE_ASM` ordering.
- `configure.py` pins each `*_bss` section right after its segment. GNU as gives `.bss` 16-byte alignment, but psylink packs bss directly after data.
- Some words inside `.text` are data, not code, and are declared in `config/symbol_addrs.*.txt`:
  - The 8-byte stamps `19007350 00415bb3` and `19097350 004162b3` are PsyQ library version markers, which are useful for finding where library modules start.
  - In `blasto` and `babes`, the entry point reads a 16-byte stack-top table that sits right after it.
- `init2`'s 133 KB rodata begins with embedded TIM images. It isn't missed code.
