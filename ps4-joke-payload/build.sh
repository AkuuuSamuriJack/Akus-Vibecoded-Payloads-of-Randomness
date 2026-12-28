#!/usr/bin/env bash
# Download the ps4-payload-sdk (release binaries + current source) and build
# "ps4 to ps5 converter (WORKING).elf" with gcc. Needs: gcc, ld, make, unzip, git, curl.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WORK="${WORK:-$HERE/../.ps4-sdk}"
SRC="$WORK/ps4-payload-sdk-src"
BIN="$WORK/sdk-bin/ps4-payload-sdk"

mkdir -p "$WORK"

if [ ! -f "$BIN/target/lib/crt1.o" ]; then
  echo "[*] downloading ps4-payload-sdk release..."
  curl -L -o "$WORK/sdk.zip" \
    https://github.com/ps4-payload-dev/sdk/releases/download/v0.9/ps4-payload-sdk.zip
  rm -rf "$WORK/sdk-bin"
  unzip -q -o "$WORK/sdk.zip" -d "$WORK/sdk-bin"
fi

if [ ! -d "$SRC/.git" ]; then
  echo "[*] cloning ps4-payload-sdk source (for the 14.x CRT offsets)..."
  git clone -q --depth 1 https://github.com/ps4-payload-dev/sdk.git "$SRC"
fi

make -C "$HERE" SDK_SRC="$SRC" SDK_BIN="$BIN" "$@"
ls -l "$HERE/ps4 to ps5 converter (WORKING).elf"
