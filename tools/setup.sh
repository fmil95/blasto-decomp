#!/usr/bin/env bash
# One-time setup: Python venv, maspsx submodule, PsyQ gcc builds.
set -euo pipefail
cd "$(dirname "$0")/.."

OLD_GCC=0.17   # https://github.com/decompals/old-gcc/releases

python3 -m venv .venv
.venv/bin/pip install -q --upgrade pip
.venv/bin/pip install -q -r requirements.txt

git submodule update --init --recursive

for v in 2.7.2 2.8.1; do
    if [ ! -x "tools/gcc-$v/cc1" ]; then
        mkdir -p "tools/gcc-$v"
        curl -sSfL "https://github.com/decompals/old-gcc/releases/download/$OLD_GCC/gcc-$v-psx.tar.gz" \
            | tar xz -C "tools/gcc-$v"
    fi
done

# PsyQ library signatures (only needed to re-run tools/psyq_split.py)
if [ -z "${SKIP_SIGNATURES:-}" ] && [ ! -d tools/psyq_signatures ]; then
    mkdir -p tools/psyq_signatures
    curl -sSfL https://github.com/lab313ru/psx_psyq_signatures/archive/refs/heads/main.tar.gz \
        | tar xz -C tools/psyq_signatures --strip-components=1
fi

for tool in mipsel-linux-gnu-as mipsel-linux-gnu-ld mipsel-linux-gnu-objcopy mipsel-linux-gnu-cpp ninja; do
    command -v "$tool" >/dev/null || echo "missing: $tool (apt install binutils-mipsel-linux-gnu cpp-mipsel-linux-gnu ninja-build)"
done
if [ ! -f include/psyq/PSX/INCLUDE/LIBGPU.H ]; then
    echo "missing: the PsyQ 4.1 SDK. Copy your own installation to include/psyq/"
    echo "         (include/psyq/PSX/INCLUDE/LIBGPU.H must exist); it is required to build."
fi
echo "setup done"
