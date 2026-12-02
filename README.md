<p align="center">
  <img src="assets/branding/CipherGameGear_Logo.png" width="520" alt="CipherGameGear — HodgkinsStudios Sega Game Gear emulator badge">
</p>

<h1 align="center">CipherGameGear</h1>
<p align="center"><strong>A C++17 Sega Game Gear emulator for Linux</strong><br>
By <strong>HodgkinsStudios</strong> · Standalone emulation core · Native desktop frontend</p>
<p align="center">
  <img alt="Release" src="https://img.shields.io/badge/release-v0.2-blue">
  <img alt="Language" src="https://img.shields.io/badge/language-C%2B%2B17-00599C">
  <img alt="Platform" src="https://img.shields.io/badge/platform-Ubuntu%20Linux-6f42c1">
  <img alt="Core ABI" src="https://img.shields.io/badge/core%20ABI-v1-157a5c">
</p>

---

CipherGameGear is an **experimental, accuracy-focused Sega Game Gear emulator** with a standalone shared-library core (`libCipherGameGearCore.so`) and a wxWidgets/SDL2 desktop application. It targets Ubuntu Linux and exposes a C-compatible **ABI v1** for alternate frontends and headless testing.

> **v0.2:** A source release focused on cartridge compatibility and hardware accuracy. It is not cycle-perfect or a guarantee of full gameplay compatibility. See the [compatibility list](docs/COMPATIBILITY.md), [validation](docs/VALIDATION.md) and [accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) for the precise scope. The current desktop build and interactive acceptance remain unverified in the local validation environment.

## Highlights

| Area | Implementation | Important caveat |
|---|---|---|
| CPU and memory | Z80 execution, bus-phase scheduling, corrected interrupt/DAA/block-repeat behavior | Exact pin-level timing remains incomplete |
| Video | Mode 4, 192/224-line rasters, 160 × 144 LCD output, scrolling, sprite pipeline, palette and control-latch fixes | Fetch slots, interrupt timing, and LCD calibration remain approximate |
| SMS compatibility | SMS-format Game Gear cartridges, 6-bit CRAM, mode-aware input/Pause and scaling | Legacy video modes and full SMS adapter behavior are incomplete |
| Audio | SN76489-family PSG, timed sample integration and Game Gear stereo | Analog waveform fidelity is not hardware-certified |
| Cartridges | Sega, Codemasters, Korean, Korean dual-16K and 93C46 EEPROM, automatic known-board identification | Unknown boards use Sega; manual overrides available |
| Loading | Raw `.gg`, `.bin`, `.rom`, `.sms` and supported `.zip`; optional external BIOS | ZIP64, encryption and unsupported compression excluded |
| Persistence | SRAM, 93C46 EEPROM and remappable input settings | Desktop persistence needs hands-on acceptance |
| Input | Keyboard remapping and SDL2 gamepad integration | Real-device hotplug testing pending |
| Link cable | Two-instance Gear-to-Gear core API | Experimental; no multiplayer GUI |

## Build on Ubuntu

**Requirements:** C++17 compiler, Make, zlib, wxWidgets 3.2/GTK3 and SDL2 development packages.

```bash
sudo apt update
sudo apt install build-essential zlib1g-dev libwxgtk3.2-dev libsdl2-dev
```

Build only the emulator (no test executables):

```bash
./build_emulator.sh
./build/CipherGameGear
```

Or build the **core, regression suite and desktop frontend**:

```bash
./build.sh
```

A headless core build does not require wxWidgets or SDL2:

```bash
make -j4 core check-core
```

Outputs are created under `build/`. Set `JOBS=2` before either build script to control parallelism. Code::Blocks projects are included. See the [complete build guide](docs/BUILDING.md).

## Running and controls

1. Launch `./build/CipherGameGear` after a successful desktop build.
2. Choose **File → Load Sega GameGear ROM/ZIP**. The BIOS is optional; use **File → Load GameGear BIOS** to select an authorized 1,024-byte image.
3. Use **Config → Input** to remap controls. **Save** persists bindings; **Return** applies session changes. The input dialog pauses emulation.
4. **Config → Cartridge Mapper** defaults to Automatic. Choose a manual board only if needed.

| Game Gear control | Keyboard |
|---|---|
| D-pad | Arrow keys |
| Button 1 | `Z` |
| Button 2 | `X` |
| Start | `Enter` |

The File menu also provides **Reset** and **Exit**. Saves, imported BIOS and bindings are stored under `~/.local/share/HodgkinsStudios/CipherGameGear/`, or `$XDG_DATA_HOME/HodgkinsStudios/CipherGameGear/` when configured.

**ROMs and BIOS images are not included.** Use only files you have the right to use. ZIP loading supports stored/Deflate entries, checks CRC and enforces an 8 MiB decompressed ROM limit.

## Compatibility

| Boot configuration | Confirmed title/menu/equivalent | Tested |
|---|---:|---:|
| Without BIOS | 537 | 540 |
| With BIOS | 535 | 540 |
| Combined | **1,072 (99.26%)** | **1,080** |

All 540 distinct ROM images were freshly tested in both modes. The 8 unsuccessful configurations involve six prototype/demo images, including three expected BIOS rejections. All initial 900-frame runs completed without reported unsupported opcodes or execution errors. The positive results are based on fresh visual review or exact matches to previously reviewed positive frames, not just nonblack output.

See [the per-ROM compatibility table](docs/COMPATIBILITY.md) for the tested ROM identities, both BIOS modes, status definitions and known prototype/demo exceptions. A title, menu or equivalent gameplay screen is a boot milestone, not a completed-game test. A nonblack frame alone is never a pass.

## Known limitations

- The Z80 bus and VDP are not fully pin-, cycle- or fetch-slot accurate; several VDP interrupt and sprite diagnostics remain unresolved.
- Physical LCD scaling and PSG output fidelity have not been measured against hardware. Legacy video modes and invalid 240-line behavior remain incomplete.
- Desktop gameplay, audio, controller hotplug and save persistence need real-device acceptance testing.
- Gear-to-Gear serial timing is experimental, and no end-user link-session UI exists.
- Windows/macOS builds, full game completion and 100% hardware accuracy are not claimed.

## Project layout

```text
assets/branding/      Project logo and icon assets
include/ciphergg/     Public C ABI and internal C++ interfaces
src/core/             CPU, bus, VDP, PSG, mapper and system
src/api/              Shared-library ABI wrapper and exports
src/frontend/         wxWidgets/SDL2 desktop frontend
src/platform/         Input bindings and user-data persistence
tests/                Active core, timing, cartridge, ZIP, ABI and link tests
docs/                 Build, API, compatibility, accuracy and release docs
.github/              Linux build CI and issue/PR templates
```

## Documentation

| Topic | Document |
|---|---|
| Installation and build modes | [Building](docs/BUILDING.md) |
| Core/desktop separation | [Architecture](docs/ARCHITECTURE.md) |
| Embedding and public ABI v1 | [Core API](docs/CORE_API.md) |
| Per-ROM boot results and hashes | [Compatibility](docs/COMPATIBILITY.md) |
| Cartridge hardware | [Board database](docs/CARTRIDGE_DATABASE.md) |
| Test procedure and actual results | [Testing](docs/TESTING.md) · [Validation](docs/VALIDATION.md) |
| Hardware accuracy and limitations | [Accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) · [References](docs/HARDWARE_REFERENCES.md) |
| Release changes and remaining gates | [v0.2 release notes](docs/RELEASE_NOTES_v0.2.md) · [Changelog](docs/CHANGELOG.md) · [Release checklist](docs/RELEASE_CHECKLIST.md) |
| Contributions | [Contributing](CONTRIBUTING.md) |

## Project status and rights

CipherGameGear is developed by **HodgkinsStudios**. v0.2 is an experimental source release candidate. No source-code redistribution license has been selected; code is not licensed for reuse by implication. See [licensing and asset notes](docs/LICENSING.md).

CipherGameGear is an independent emulator project and is **not affiliated with, endorsed by, or sponsored by Sega**. Sega and Game Gear names and logos belong to their respective owners. Project branding is an unofficial fan-project illustration.
