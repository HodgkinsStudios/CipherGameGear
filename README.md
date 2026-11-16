<p align="center">
  <img src="assets/branding/CipherGameGear_Logo.png" width="520" alt="CipherGameGear — HodgkinsStudios Sega Game Gear emulator badge">
</p>

<h1 align="center">CipherGameGear</h1>
<p align="center"><strong>A C++17 Sega Game Gear emulator for Linux</strong><br>
By <strong>HodgkinsStudios</strong> · Standalone emulation core · Native desktop frontend</p>
<p align="center">
  <img alt="Release" src="https://img.shields.io/badge/release-v0.1-blue">
  <img alt="Language" src="https://img.shields.io/badge/language-C%2B%2B17-00599C">
  <img alt="Platform" src="https://img.shields.io/badge/platform-Ubuntu%20Linux-6f42c1">
  <img alt="Core ABI" src="https://img.shields.io/badge/core%20ABI-v1-157a5c">
</p>

---

CipherGameGear is an **experimental, accuracy-focused Sega Game Gear emulator** with a standalone shared-library core (`libCipherGameGearCore.so`) and a wxWidgets/SDL2 desktop application. It is designed for Ubuntu Linux, with a C-compatible **ABI v1** for alternate frontends and automated testing.

> **v0.1 status:** This is an **experimental source release**, not a claim of full game compatibility or cycle-perfect emulation. GitHub Actions successfully built the Linux frontend and ran core regressions; **hands-on Ubuntu GUI gameplay, audio, controller, and save-system acceptance testing is still incomplete**. See [validation](docs/VALIDATION.md) and [the accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).

## Highlights

| Area | Implementation | Important caveat |
|---|---|---|
| CPU and memory | Z80, memory/IO bus, cartridge banking | Bus transactions are not yet sub-instruction accurate |
| Video | Mode 4 background/sprites, scrolling, Game Gear 160 × 144 LCD crop, incremental raster scanout | VDP fetch slots and some interrupt phases remain approximate |
| Audio | SN76489-family PSG with Game Gear stereo output | Analog/audio fidelity is not hardware-graded |
| Cartridges | Sega, Codemasters, Korean and 93C46 EEPROM mapper modes | Nonstandard mapper selection may require manual configuration |
| Loading | Raw `.gg`, `.bin`, `.rom`, `.sms` ROMs and supported `.zip` files | ZIP64, encryption and unsupported methods are intentionally excluded |
| Persistence | Cartridge SRAM, 93C46 EEPROM and remappable input settings | Native GUI persistence needs on-device acceptance testing |
| Input | Keyboard remapping and SDL2 gamepad detection | Desktop hotplug behavior needs real-device testing |
| Link cable | Two-instance Gear-to-Gear core API | Experimental; no complete multiplayer GUI |

## Build on Ubuntu

**Requirements:** C++17 compiler, Make, zlib, wxWidgets 3.2/GTK3 development files and SDL2 development files.

```bash
sudo apt update
sudo apt install build-essential zlib1g-dev libwxgtk3.2-dev libsdl2-dev
```

Build only the emulator (no test executables):

```bash
./build_emulator.sh
./build/CipherGameGear
```

Or build the **core + full regression suite + desktop frontend**:

```bash
./build.sh
```

A headless Linux core build does not require wxWidgets or SDL2:

```bash
make -j4 core check-core
```

Both the emulator and shared library are created in `build/`. Set `JOBS=2` before either script to control parallel builds. Code::Blocks projects for the core and desktop frontend are also included. See the [complete build guide](docs/BUILDING.md).

## Running and controls

1. Start `./build/CipherGameGear` after a successful desktop build.
2. Choose **File → Load Sega GameGear ROM/ZIP** and select a legally obtained ROM. A BIOS is optional; if available, use **File → Load GameGear BIOS** with a **1,024-byte** BIOS image that you are authorized to use.
3. Use **Config → Input** to remap keyboard/gamepad controls. Choose **Save** to persist changes, or **Return** to use changes for the current session. The input dialog pauses emulation.
4. If a cartridge requires special banking, select a board under **Config → Cartridge Mapper**. The default is Sega.

Default keyboard layout:

| Game Gear control | Keyboard |
|---|---|
| D-pad | Arrow keys |
| Button 1 | `Z` |
| Button 2 | `X` |
| Start | `Enter` |

Menu items also provide **Reset** and **Exit**. Saved game data, the optional imported BIOS, and bindings are stored beneath `~/.local/share/HodgkinsStudios/CipherGameGear/` by default, or beneath `$XDG_DATA_HOME/HodgkinsStudios/CipherGameGear/` when configured.

**ROMs and BIOS images are not included.** Use only files you have the right to use. The ZIP loader accepts stored/Deflate archives with a supported ROM entry, validates CRC and enforces an 8 MiB decompressed ROM limit.

## Known limitations

- **Compatibility is not graded.** Advancing frames or drawing nonblack pixels does not prove gameplay compatibility. *Monster Truck Wars* is a documented unresolved black-screen case.
- The Z80 bus and VDP are not fully pin-, cycle- or fetch-slot accurate; sprites, counters and interrupt edges have outstanding timing work.
- The desktop UI compiled successfully in GitHub Actions, but has not passed a complete hands-on Ubuntu build-and-play acceptance run.
- Gear-to-Gear serial link timing is experimental, and an end-user link-session UI is not implemented.
- Windows/macOS builds, 100% accuracy, and comprehensive cartridge compatibility are **not claimed**.

Details and priorities are documented in the [system completeness and accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).

## Project layout

```text
assets/branding/      Logo and scalable application-icon assets
include/ciphergg/     Public C ABI and internal C++ interfaces
src/core/             CPU, bus, VDP, PSG, mapper, system implementation
src/api/              Shared-library C ABI wrapper and symbol exports
src/frontend/         wxWidgets/SDL2 desktop frontend
src/platform/         Input bindings and user-data persistence
tests/                Core, timing, cartridge, ZIP, ABI and link regressions
docs/                 Build guides, API, accuracy report and release status
.github/              Proposed CI and issue/PR templates
```

## Documentation

| Topic | Document |
|---|---|
| Installation, dependencies, build modes | [Building](docs/BUILDING.md) |
| Architecture and shared-library separation | [Architecture](docs/ARCHITECTURE.md) |
| C ABI v1, ROM loading and embedding | [Core API](docs/CORE_API.md) |
| Test instructions and recorded evidence | [Testing](docs/TESTING.md) · [Validation](docs/VALIDATION.md) |
| Hardware subsystem completeness and gaps | [Accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) |
| Current release notes and remaining acceptance gates | [v0.1 release notes](docs/RELEASE_NOTES_v0.1.md) · [Release checklist](docs/RELEASE_CHECKLIST.md) |
| Contribution guidelines | [Contributing](CONTRIBUTING.md) |

## Project status and rights

CipherGameGear is developed by **HodgkinsStudios**. **v0.1 is an experimental source release.** No source-code redistribution license has been selected; code is not licensed for reuse by implication. See [licensing and asset notes](docs/LICENSING.md) before redistributing or contributing.

CipherGameGear is an independent emulator project and is **not affiliated with, endorsed by, or sponsored by Sega**. Sega and Game Gear names and logos belong to their respective owners. The branding is an unofficial fan-project illustration, not an indication of Sega authorization.
