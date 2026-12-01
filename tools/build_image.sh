#!/usr/bin/env bash
# Build the CI image (toolchain + the game's executables from disks/us/).
#
# The image contains copyrighted game files and SDK headers: push it ONLY as a
# private package.
#   tools/build_image.sh
#   echo "$GITHUB_TOKEN" | docker login ghcr.io -u fmil95 --password-stdin   # token with write:packages
#   docker push ghcr.io/fmil95/blasto-decomp:latest
# Then on GitHub: Packages > blasto-decomp > Package settings > make sure the
# visibility is Private and give the blasto-decomp repository read access.
set -euo pipefail
cd "$(dirname "$0")/.."

for f in SCUS_944.12 BOOTUP.EXE INIT2.EXE FRONTEND.EXE BLASTO.EXE BABES.EXE; do
    [ -f "disks/us/$f" ] || { echo "missing disks/us/$f"; exit 1; }
done
[ -f include/psyq/PSX/INCLUDE/LIBGPU.H ] || { echo "missing include/psyq (PsyQ 4.1 SDK)"; exit 1; }
docker build --platform linux/amd64 -f Dockerfile -t ghcr.io/fmil95/blasto-decomp:latest .
