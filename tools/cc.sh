#!/usr/bin/env bash
# PsyQ-style compile: cpp -> cc1 (PsyQ gcc) -> dmpsx (GTE placeholders) -> maspsx (ASPSX emulation) -> GNU as
# usage: cc.sh <in.c> <out.o> <cc1> <aspsx-version> <G> <defines> -- <cflags...>
set -euo pipefail
in=$1 out=$2 cc1=$3 aspsx=$4 g=$5 defs=$6; shift 6; [[ ${1-} == -- ]] && shift
here=$(cd "$(dirname "$0")" && pwd)
python=${PYTHON:-python3}

mipsel-linux-gnu-cpp -Iinclude -Ibuild/psyq/include -Ibuild/assets -undef -Wall -Wno-endif-labels -lang-c -fno-builtin \
    -D__GNUC__=2 -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx \
    -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C -DLANGUAGE_C -DINCLUDE_ASM_USE_MACRO_INC=1 \
    $defs -MMD -MF "$out.d" -MT "$out" "$in" \
  | "$cc1" -quiet -mcpu=3000 -mgas -msoft-float -fgnu-linker -G"$g" "$@" \
  | "$python" "$here/dmpsx.py" \
  | "$python" "$here/maspsx/maspsx.py" --aspsx-version="$aspsx" --expand-div ${MASPSX_COMM---use-comm-section} -G"$g" \
  | mipsel-linux-gnu-as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o "$out"
