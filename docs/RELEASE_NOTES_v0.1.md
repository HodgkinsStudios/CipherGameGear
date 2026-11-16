# CipherGameGear v0.1

**Initial stable-channel source release (experimental emulator)**  
**Developer:** HodgkinsStudios · **Platform:** Ubuntu Linux · **Language:** C++17

CipherGameGear is an experimental Sega Game Gear emulator with a standalone shared-library emulation core and a wxWidgets/SDL2 Linux desktop frontend. This first public version is intended as a development milestone, **not** a claim of cycle-perfect emulation or universal game compatibility.

## Included

- Standalone `libCipherGameGearCore.so` with public C ABI v1 and frame/audio access.
- Z80 CPU execution, memory and cartridge banking, Sega Mode 4 VDP background/sprite rendering and Game Gear 160 × 144 display crop.
- SN76489-family PSG output, including Game Gear stereo handling.
- Raw Game Gear ROM loading and supported ZIP archives; optional external 1 KiB BIOS.
- Sega, Codemasters, Korean and 93C46 EEPROM mapper modes; frontend SRAM/EEPROM persistence.
- Keyboard configuration, SDL2 gamepad integration and experimental Gear-to-Gear link core interface.
- Build scripts, Code::Blocks projects, technical documentation and regression test sources.

## Verification

- The repository's initial GitHub Actions **Linux build and core regressions** run completed successfully on Ubuntu 24.04, including compilation of the desktop frontend. This is a **build/test success**, not a GUI play-test.
- CP20 core, C ABI and dynamic-link tests passed; focused CP19 sanitizer tests were also recorded as passing. See [validation](docs/VALIDATION.md) and the [accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) in the source tree.

## Known limitations

- Z80 bus phases, VDP fetching, sprite behavior and some interrupt timing are not fully hardware-accurate.
- No comprehensive per-game or original-hardware compatibility certification has been completed; *Monster Truck Wars* is a documented black-screen case.
- Native on-device graphical gameplay, audio output, controller hotplug, and save persistence still need complete hands-on acceptance testing.
- Link-cable support is an experimental API, not a finished multiplayer user interface.
- No Windows or macOS release is provided.

## Build from source

On Ubuntu Linux:

```bash
sudo apt update
sudo apt install build-essential zlib1g-dev libwxgtk3.2-dev libsdl2-dev
./build_emulator.sh
./build/CipherGameGear
```

This release provides GitHub's automatic source archives rather than a tested precompiled desktop package. See [README.md](README.md) and [docs/BUILDING.md](docs/BUILDING.md) in the repository for the complete instructions.

**Legal and licensing:** Commercial game ROMs and Sega BIOS images are **not included**. No source-code redistribution license has yet been granted by the project owner; consult [docs/LICENSING.md](docs/LICENSING.md). This project is independent and is not affiliated with or endorsed by Sega.
