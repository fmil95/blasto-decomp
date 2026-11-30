#!/usr/bin/env bash
# PsyQ-style compile: cpp -> cc1 (PsyQ gcc) -> maspsx (ASPSX emulation) -> GNU as
# usage: cc.sh <in.c> <out.o> <cc1> <aspsx-version> <G> <defines> -- <cflags...>
set -euo pipefail
in=$1 out=$2 cc1=$3 aspsx=$4 g=$5 defs=$6; shift 6; [[ ${1-} == -- ]] && shift
here=$(cd "$(dirname "$0")" && pwd)
python=${PYTHON:-python3}

mipsel-linux-gnu-cpp -Iinclude -Iinclude/psyq -undef -Wall -lang-c -fno-builtin \
    -D__GNUC__=2 -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx \
    -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C -DLANGUAGE_C -DINCLUDE_ASM_USE_MACRO_INC=1 \
    $defs -MMD -MF "$out.d" -MT "$out" "$in" \
  | "$cc1" -quiet -mcpu=3000 -mgas -msoft-float -fgnu-linker -G"$g" "$@" \
  | awk -v g="$g" '
        # ASPSX addresses small externs via $gp; maspsx only does that for
        # symbols it has seen allocated. Re-declare small externs as COMMON so
        # it knows their size; ld resolves them to the real definition.
        /^[ \t]*\.extern[ \t]/ {
            line = $0; sub(/^[ \t]*\.extern[ \t]+/, "", line); gsub(/[ \t]/, "", line)
            n = split(line, a, ",")
            if (n == 2 && a[2] + 0 > 0 && a[2] + 0 <= g + 0) { print "\t.comm\t" a[1] "," a[2]; next }
        }
        { print }' \
  | "$python" "$here/maspsx/maspsx.py" --aspsx-version="$aspsx" --expand-div --use-comm-section -G"$g" \
  | mipsel-linux-gnu-as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0 -o "$out"
