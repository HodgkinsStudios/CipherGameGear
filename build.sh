#!/usr/bin/env bash
# Full developer build: core + core regression test binaries, then desktop emulator.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"
JOBS="${JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || printf '2')}"
if [[ ! "$JOBS" =~ ^[1-9][0-9]*$ ]]; then echo "JOBS must be a positive integer" >&2; exit 2; fi
command -v make >/dev/null || { echo 'make is required.' >&2; exit 1; }
echo '[1/2] Build core and run full CP02–CP19 core/ABI regressions'
make -j"$JOBS" core check-core
echo '[2/2] Build wxWidgets/SDL2 emulator (needs libwxgtk3.2-dev and libsdl2-dev)'
if ! command -v wx-config >/dev/null || ! command -v sdl2-config >/dev/null; then
 echo 'Missing wx-config/sdl2-config. Core tests passed; install libwxgtk3.2-dev and libsdl2-dev to build GUI.' >&2
 exit 1
fi
make -j"$JOBS" frontend
echo 'Full developer build complete: build/CipherGameGear and build/libCipherGameGearCore.so'
