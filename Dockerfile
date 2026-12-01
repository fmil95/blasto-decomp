# Build environment for CI. The image contains the original executables and
# the PsyQ SDK headers, so it must only ever be pushed as a PRIVATE package
# (see tools/build_image.sh).
FROM python:3.12-slim-bookworm

# Links the package to the repository on ghcr.io (it then shows on the repo
# page and inherits the repository's access permissions).
LABEL org.opencontainers.image.source=https://github.com/fmil95/blasto-decomp

RUN apt-get -o Acquire::Retries=5 update && apt-get -o Acquire::Retries=5 install -y --no-install-recommends \
    git \
    curl \
    ca-certificates \
    ninja-build \
    binutils-mipsel-linux-gnu \
    cpp-mipsel-linux-gnu \
    && apt-get autoremove -y \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# The game's executables, copied from disks/us/ of the machine building the image.
RUN mkdir -p /game
COPY disks/us/SCUS_944.12 disks/us/BOOTUP.EXE disks/us/INIT2.EXE disks/us/FRONTEND.EXE disks/us/BLASTO.EXE disks/us/BABES.EXE /game/

# The PsyQ 4.1 SDK headers (copyrighted, user-provided, like the executables).
COPY include/psyq/PSX/INCLUDE /psyq/PSX/INCLUDE

COPY requirements.txt /tmp/requirements.txt
RUN pip install --no-cache-dir -r /tmp/requirements.txt && rm -f /tmp/requirements.txt

WORKDIR /app
