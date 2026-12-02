# Build & Development (Ubuntu Linux)

## Dependencies

Install the standard C/C++17 toolchain, zlib development headers, wxWidgets/GTK3 development package and SDL2 development headers:

```bash
sudo apt update
sudo apt install build-essential zlib1g-dev libwxgtk3.2-dev libsdl2-dev
# Optional graphical IDE:
sudo apt install codeblocks
```

## Two intentionally separate build scripts

| Command | Builds | Runs regression tests? |
|---|---|---|
| `./build.sh` | Emulator core + frontend **and** all native core/ABI regression test executables | **Yes** (entire `make check-core` suite) |
| `./build_emulator.sh` | Only `libCipherGameGearCore.so` and `CipherGameGear` desktop executable | **No** |

Both scripts use `make` and retain the original wxWidgets/SDL2 frontend. `build.sh` tests the core first, then builds the desktop app. Both require the GUI dependencies to finish the full desktop target. Build outputs are generated inside `build/` (not distributed in the clean-source ZIP). Run:

```bash
./build_emulator.sh
./build/CipherGameGear
```

For headless SDK/core development without wxWidgets/SDL2:

```bash
make -j4 core
make -j4 check-core
make check-cp19-sanitized  # optional ASan/UBSan focused test
```

Run `make clean` to remove generated binaries and dependency files. Code::Blocks projects `CipherGameGear_Frontend.cbp` and `CipherGameGear_Core.cbp` use the same authoritative Makefile targets. Native GUI compilation is **not verified** in the v0.2 validation environment because `wx-config` and `sdl2-config` are absent; see `VALIDATION.md`.

Build scripts can use a custom `JOBS` environment variable, e.g. `JOBS=2 ./build.sh`.
