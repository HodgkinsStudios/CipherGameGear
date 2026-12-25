# CipherGameGear — Build and installation

[Documentation index](README.md) · [Project README](../README.md)

## Dependencies

Install the standard C/C++17 toolchain, zlib development headers, SDL2 and GTK3 runtime packages:

```bash
sudo apt update
sudo apt install build-essential zlib1g-dev libsdl2-2.0-0 libgtk-3-0t64 libcairo2
# Optional graphical IDE:
sudo apt install codeblocks
```

## Build targets

| Command | Builds | Runs regression tests? |
|---|---|---|
| `./build.sh` | Emulator core + frontend **and** all native core/ABI regression test executables | **Yes** (entire `make check-core` suite) |
| `./build_emulator.sh` | Only `libCipherGameGearCore.so` and `CipherGameGear` desktop executable | **No** |

Both scripts use `make` and compile the SDL2 frontend. `build.sh` tests the core first, then builds the desktop app. SDL2, optional Cairo and GTK3 are runtime-loaded, so GUI development headers are not required to compile. GTK3 is needed for native file/folder dialogs; SDL2 is required at launch. Older Ubuntu releases may use `libgtk-3-0` instead of `libgtk-3-0t64`. Build outputs are generated inside `build/` (not distributed in the clean-source ZIP). Run:

```bash
./build_emulator.sh
./build/CipherGameGear
```

For headless SDK/core development without SDL2/GTK3:

```bash
make -j4 core
make -j4 check-core
make check-all-sanitized  # full native suite and sanitized frontend
make check-cp19-sanitized  # optional ASan/UBSan focused test
```

Run `make clean` to remove generated binaries and dependency files. Code::Blocks projects `CipherGameGear_Frontend.cbp` and `CipherGameGear_Core.cbp` use the same authoritative Makefile targets. v0.3.1 native GUI compilation and virtual-display acceptance are recorded in `VALIDATION_v0.3.1.md`.

Build scripts can use a custom `JOBS` environment variable, e.g. `JOBS=2 ./build.sh`.

## Pre-release packages

After a successful `./build.sh`, run `scripts/package_prerelease.sh` (optional output directory argument, default `dist/`). The ZIP includes the binary, shared library, run instructions, documentation, branding and third-party notices; it contains no firmware, ROMs, user data or private checkpoint logs. The workflow `.github/workflows/prerelease.yml` builds on Ubuntu 24.04, runs the complete native suite and Xvfb smoke, and packages checksummed artifacts. It defaults to build-only; publishing must be separately authorized. Local Debian-container binaries may require newer runtime versions than older Ubuntu releases; rebuild from source if required.
