# Build environment for CI. The image contains the original executables, so it
# must only ever be pushed as a PRIVATE package (see tools/build_image.sh).
FROM python:3.12-slim-bookworm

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

COPY requirements.txt /tmp/requirements.txt
RUN pip install --no-cache-dir -r /tmp/requirements.txt && rm -f /tmp/requirements.txt

WORKDIR /app
