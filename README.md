<p align="center">
  <img src="assets/branding/CipherGameGear_Logo.png" width="520" alt="CipherGameGear — HodgkinsStudios Sega Game Gear emulator badge">
</p>

<h1 align="center">CipherGameGear</h1>
<p align="center"><strong>A C++17 Sega Game Gear emulator for Linux</strong><br>
By <strong>HodgkinsStudios</strong> · Standalone emulation core · Native desktop frontend</p>
<p align="center">
  <img alt="Release" src="https://img.shields.io/badge/release-v0.3.1-blue">
  <img alt="Language" src="https://img.shields.io/badge/language-C%2B%2B17-00599C">
  <img alt="Platform" src="https://img.shields.io/badge/platform-Ubuntu%20Linux-6f42c1">
  <img alt="Core ABI" src="https://img.shields.io/badge/core%20ABI-v1-157a5c">
</p>

---

CipherGameGear is an **experimental, accuracy-focused Sega Game Gear emulator** with a standalone shared-library core (`libCipherGameGearCore.so`) and a custom SDL2 desktop application based on CipherNES v1.3. It targets Ubuntu Linux and exposes a C-compatible **ABI v1** for alternate frontends and headless testing.

> **v0.3.1 — Desktop and storage update:** CipherNES-style desktop, six menus, preferences, System/Light/Dark appearance, and non-destructive migration to `~/.local/share/HodgkinsStudios/CipherGG/`. Existing Game Gear functionality and core ABI v1 are preserved. Compatibility results below remain the historical v0.2 survey. See [release notes](docs/RELEASE_NOTES_v0.3.1.md).

## Highlights

| Area | Implementation | Important caveat |
|---|---|---|
| CPU and memory | Z80 execution, bus-phase scheduling, corrected interrupt/DAA/block-repeat behavior | Exact pin-level timing remains incomplete |
| Video | Mode 4, 192/224-line rasters, 160 × 144 LCD output, scrolling, sprite pipeline, palette and control-latch fixes | Fetch slots, interrupt timing, and LCD calibration remain approximate |
| SMS compatibility | SMS-format Game Gear cartridges, 6-bit CRAM, mode-aware input/Pause and scaling | Legacy video modes and full SMS adapter behavior are incomplete |
| Audio | SN76489-family PSG, timed sample integration and Game Gear stereo | Analog waveform fidelity is not hardware-certified |
| Cartridges | Sega, Codemasters, Korean, Korean dual-16K and 93C46 EEPROM, automatic known-board identification | Unknown boards use Sega; manual overrides available |
| Loading | Raw `.gg`, `.bin`, `.rom`, `.sms` and supported `.zip`; optional external BIOS | ZIP64, encryption and unsupported compression excluded |
| Persistence | SRAM, 93C46 EEPROM, remapping and five save-state slots | Legacy battery-save names/formats preserved and paths migrated; physical acceptance pending |
| Input | Single built-in controller, keyboard remapping and SDL2 gamepad auto-detection | Real-device hotplug testing pending |
| Link cable | Two-instance Gear-to-Gear core API | Experimental; no multiplayer GUI |

## Build on Ubuntu

**Requirements:** C++17 compiler, Make and zlib development headers. SDL2, GTK3 and optional Cairo are runtime-loaded for the desktop app; no wxWidgets, SDL2 development headers or GTK3 development headers are required.

```bash
sudo apt update
sudo apt install build-essential zlib1g-dev libsdl2-2.0-0 libgtk-3-0 libcairo2
# Ubuntu 24.04: use libgtk-3-0t64 if required.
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

A headless core build does not require SDL2 or GTK3:

```bash
make -j4 core check-core
```

Outputs are created under `build/`. Set `JOBS=2` before either build script to control parallelism. Code::Blocks projects are included. See the [complete build guide](docs/BUILDING.md).

## Running and controls

Launch `./build/CipherGameGear` or pass a ROM path on the command line. The desktop follows CipherNES's modern light/dark desktop style, with the existing CipherGameGear branding.

| Menu | Features |
|---|---|
| File | Open ROM/ZIP, BIOS import, quit |
| Emulation | Pause, reset, save/load, five slots, speed |
| View | Windowed, fullscreen, stretched, status bar, PNG screenshot |
| Settings | Preferences, remapping, controller selection, mute, PSG, hardware |
| Tools | AVI capture, TAS, cheats, Game Genie encoder/decoder |
| Help | Keyboard shortcuts, About |

| Default keyboard | Action |
|---|---|
| Arrow keys, Z, X, Enter | D-pad, Button 1, Button 2, Start |
| Ctrl+F1 / arrows / Enter | Navigate menus |
| Ctrl+O / Ctrl+R | Load ROM / reset |
| Esc / F11 | Cycle windowed, fullscreen, stretched / toggle fullscreen |
| F5 / F8 / F6 | Save / load / next state slot |
| F9 / F10 / F12 | Screenshot / start recording / stop recording |
| Hold R / T | Rewind / 150% fast-forward |

Input configuration and menus suspend emulation. Gamepad detection and raw joystick remapping support buttons, axes and hats. The built-in handheld controls replace SMS's external controller ports and peripherals. Fullscreen preserves the LCD aspect ratio unless stretched mode is explicitly selected. See [frontend guide](docs/FRONTEND.md) for detailed behavior and persistence.

**ROMs and BIOS images are not included.** Use only files you have the right to use. ZIP loading supports stored/Deflate entries, checks CRC and enforces an 8 MiB decompressed ROM limit.

## Desktop previews

| Light desktop | Dark desktop |
|---|---|
| ![Light desktop](assets/screenshots/desktop-game.png) | ![Dark desktop](assets/screenshots/desktop-dark.png) |
| ![Controller configuration](assets/screenshots/desktop-controller.png) | ![Preferences](assets/screenshots/desktop-dark-preferences.png) |

## Compatibility

| Boot configuration | Confirmed title/menu/equivalent | Tested |
|---|---:|---:|
| Without BIOS | 537 | 540 |
| With BIOS | 535 | 540 |
| Combined | **1,072 (99.26%)** | **1,080** |

In the v0.2 compatibility survey, all 540 distinct ROM images were tested in both modes. The 8 unsuccessful configurations involve six prototype/demo images, including three expected BIOS rejections. All initial 900-frame runs completed without reported unsupported opcodes or execution errors. The positive results are based on fresh visual review or exact matches to previously reviewed positive frames, not just nonblack output.

See [the per-ROM compatibility table](docs/COMPATIBILITY.md) for the tested ROM identities, both BIOS modes, status definitions and known prototype/demo exceptions. A title, menu or equivalent gameplay screen is a boot milestone, not a completed-game test. A nonblack frame alone is never a pass.

## v0.3.1 verification

| Verification | Result |
|---|---:|
| Clean native regression suite | **40/40 passed** |
| Full native ASan/UBSan regression suite | **40/40 passed** |
| Optional external BIOS validation | **28/28 passed** |
| Virtual-display desktop smoke (normal and sanitized) | Passed |
| Real v0.3 state migration and load | Passed |
| Original core/API source and ELF `.text` | Identical |

These are native test-executable counts, not individual hardware assertions or commercial game results. Native sanitizer runs used leak detection; GUI sanitizer smoke disabled leak detection for desktop libraries. No new full ROM survey or physical-hardware verification is claimed. See [v0.3.1 validation](docs/VALIDATION_v0.3.1.md) for scope and reproducible commands.

## Pre-release packaging

Run `./build.sh` and `scripts/package_prerelease.sh` to create the Linux x86-64 archive and SHA-256 in `dist/`. See `RUN.txt` inside the binary archive. The manual GitHub Actions pre-release workflow defaults to build-only; an explicitly authorized run with publishing enabled creates a pre-release after build and desktop smoke succeed. It has not yet been executed on GitHub.

## Known limitations

- The Z80 bus and VDP are not fully pin-, cycle- or fetch-slot accurate; several VDP interrupt and sprite diagnostics remain unresolved.
- Physical LCD scaling and PSG output fidelity have not been measured against hardware. Legacy video modes and invalid 240-line behavior remain incomplete.
- v0.3.1 normal and sanitized virtual-display GUI smoke passed; physical audio, gamepad hotplug, high-DPI and real-device gameplay acceptance remain pending.
- Gear-to-Gear serial timing is experimental, and no end-user link-session UI exists.
- Windows/macOS builds, full game completion and 100% hardware accuracy are not claimed.

## Project layout

```text
assets/branding/      Project logo and icon assets
include/ciphergg/     Public C ABI and internal C++ interfaces
src/core/             CPU, bus, VDP, PSG, mapper and system
src/api/              Shared-library ABI wrapper and exports
src/frontend/         Custom SDL2 desktop UI, chooser and host features
src/platform/         Input bindings and user-data persistence
tests/                Active core, timing, cartridge, ZIP, ABI and link tests
docs/                 Build, API, compatibility, accuracy and release docs
.github/              Linux build CI and issue/PR templates
```

## Documentation

| Topic | Document |
|---|---|
| Installation and build modes | [Building](docs/BUILDING.md) |
| Desktop operation | [Frontend guide](docs/FRONTEND.md) |
| Core/desktop separation | [Architecture](docs/ARCHITECTURE.md) |
| Embedding and public ABI v1 | [Core API](docs/CORE_API.md) |
| Per-ROM boot results and hashes | [Compatibility](docs/COMPATIBILITY.md) |
| Cartridge hardware | [Board database](docs/CARTRIDGE_DATABASE.md) |
| Test procedure and actual results | [Testing](docs/TESTING.md) · [Validation](docs/VALIDATION.md) · [v0.3.1 verification](docs/VALIDATION_v0.3.1.md) |
| Hardware accuracy and limitations | [Accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) · [References](docs/HARDWARE_REFERENCES.md) |
| Release changes and remaining gates | [v0.3.1 release notes](docs/RELEASE_NOTES_v0.3.1.md) · [v0.3 history](docs/RELEASE_NOTES_v0.3.md) · [v0.2 history](docs/RELEASE_NOTES_v0.2.md) · [Changelog](docs/CHANGELOG.md) · [Release checklist](docs/RELEASE_CHECKLIST.md) |
| Contributions | [Contributing](CONTRIBUTING.md) |

## Project status and rights

CipherGameGear is developed by **HodgkinsStudios**. v0.3.1 is an experimental, locally verified pre-release candidate. No redistribution license has been selected for the original CipherGameGear core; imported MIT frontend code retains its license notices. See [licensing and asset notes](docs/LICENSING.md).

CipherGameGear is an independent emulator project and is **not affiliated with, endorsed by, or sponsored by Sega**. Sega and Game Gear names and logos belong to their respective owners. Project branding is an unofficial fan-project illustration.
