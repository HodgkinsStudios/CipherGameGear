#!/usr/bin/env bash
# Runtime-only build: core shared library + wxWidgets/SDL2 executable; no tests.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"
JOBS="${JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || printf '2')}"
if [[ ! "$JOBS" =~ ^[1-9][0-9]*$ ]]; then echo "JOBS must be a positive integer" >&2; exit 2; fi
if ! command -v wx-config >/dev/null || ! command -v sdl2-config >/dev/null; then
 echo 'Missing wx-config/sdl2-config. Install libwxgtk3.2-dev and libsdl2-dev on Ubuntu.' >&2
 exit 1
fi
make -j"$JOBS" frontend
echo 'Emulator-only build complete: build/CipherGameGear and build/libCipherGameGearCore.so'
