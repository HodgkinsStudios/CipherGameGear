<p align="center">
  <img src="assets/branding/CipherGameGear_Logo.png" width="320" alt="CipherGameGear logo" />
</p>
<h1 align="center">CipherGameGear</h1>
<p align="center"><strong>Sega Game Gear emulation for Linux</strong><br />Independent C++17 core · SDL2 desktop frontend · Reproducible hardware testing</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherGameGear/releases/tag/v0.3.1"><img alt="Source version v0.3.1" src="https://img.shields.io/badge/version-v0.3.1-2563eb?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="docs/VALIDATION_v0.3.1.md"><img alt="Native regression tests 40 of 40" src="https://img.shields.io/badge/regressions-40%2F40-16803c?style=flat-square" /></a>
  <a href="docs/CORE_API.md"><img alt="Core ABI v1" src="https://img.shields.io/badge/core%20ABI-v1-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherGameGear/releases/tag/v0.3.1"><strong>Download</strong></a> ·
  <a href="docs/FRONTEND.md">User guide</a> ·
  <a href="docs/BUILDING.md">Build from source</a> ·
  <a href="#documentation">Documentation</a> ·
  <a href="docs/CHANGELOG.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## Overview

CipherGameGear is an independent, experimental Sega Game Gear emulator for Linux, developed by **HodgkinsStudios**. It combines a C++17 hardware core with an SDL2 desktop interface and emphasizes accurate hardware behavior, reproducible testing and cartridge compatibility.

The standalone shared library (`libCipherGameGearCore.so`) exposes a C-compatible ABI v1 for alternate frontends and headless testing.

| Native regressions (v0.3.1) | Startup compatibility (v0.2) | External BIOS checks (v0.3.1) |
| :---: | :---: | :---: |
| **40 / 40** | **99.26%** (1,072 / 1,080) | **28 / 28** |

## What's new in 0.3.1

- CipherNES-inspired desktop interface with six compact menus, unified preferences and System, Light and Dark appearance.
- Redesigned controller configuration, hardware settings, cheats, Game Genie and About panels.
- Consolidated user data under `~/.local/share/HodgkinsStudios/CipherGG/`, with non-destructive migration of recognized legacy data.
- Preserved Game Gear emulation, public core ABI v1, save-state and TAS movie formats.
- Expanded build and sanitizer verification, with Linux x86-64 pre-release packaging.

[Release notes](docs/RELEASE_NOTES_v0.3.1.md) · [Verification results](docs/VALIDATION_v0.3.1.md)

## Desktop experience

Six compact menus, keyboard and gamepad configuration, aspect-preserving fullscreen, five save-state slots, rewind, screenshots, stereo AVI capture, TAS movies and integrated cheat tools.

<p align="center"><img src="assets/screenshots/desktop-game.png" width="700" alt="CipherGameGear desktop interface" /></p>

[Controller configuration](assets/screenshots/desktop-controller.png) · [Preferences](assets/screenshots/desktop-preferences.png) · [Dark appearance](assets/screenshots/desktop-dark.png)

## Compatibility

| Startup configuration | PASS | Tested | PASS share |
|---|---:|---:|---:|
| Without BIOS | 537 | 540 | 99.44% |
| With BIOS | 535 | 540 | 99.07% |
| **Combined** | **1,072** | **1,080** | **99.26%** |

### Boot result breakdown

| Status | Without BIOS | With BIOS | Total |
|---|---:|---:|---:|
| PASS | 537 | 535 | 1,072 |
| Expected BIOS rejection | 0 | 3 | 3 |
| Prototype RAM dependency | 1 | 0 | 1 |
| Unresolved — corruption | 1 | 0 | 1 |
| Unresolved — stuck | 0 | 1 | 1 |
| Unresolved — logo loop | 1 | 1 | 2 |
| Execution issue | 0 | 0 | 0 |
| **Total** | **540** | **540** | **1,080** |

The v0.2 survey covered 540 distinct cartridge images, including revisions, prototypes, demos and unlicensed images, in two BIOS configurations. All 1,080 initial 900-frame runs completed without reported execution errors or unsupported opcodes. Positive results were visually confirmed or matched previously reviewed positive frame hashes exactly.

A PASS indicates a recognizable title, menu or equivalent gameplay milestone, not complete gameplay. The eight unsuccessful configurations involve six prototype/demo images; three are expected rejections by the tested BIOS. All remain in the denominator. Unresolved prototypes are not automatically classified as defective dumps.

These are historical v0.2 compatibility results; the entire collection has not been retested for v0.3.1.

[Complete compatibility register](docs/COMPATIBILITY.md) · [ROM identities and results (CSV)](docs/COMPATIBILITY.csv)

## Hardware accuracy

| Verification (v0.3.1) | Result |
|---|---:|
| Native regression executables | **40 / 40 passed** |
| ASan/UBSan regression executables | **40 / 40 passed** |
| Optional external BIOS synthetic checks | **28 / 28 passed** |
| Normal and sanitized virtual-display desktop smoke | Passed |
| Original v0.3 save-state migration and load | Passed |
| Core/API source and compiled core ELF `.text` compared with v0.3 | Identical |

Native and sanitizer counts represent test executables, not individual hardware assertions. The external BIOS tests are synthetic signature checks. Native sanitizer runs used leak detection; GUI sanitizer smoke disabled leak detection for desktop libraries.

The Z80, VDP, PSG, cartridge hardware and serial link are implemented to varying degrees of fidelity. Exact electrical timing, several VDP diagnostics, physical LCD behavior and analog audio fidelity remain outstanding. These results do not establish a universal hardware accuracy percentage.

[Accuracy and system audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) · [Testing and reproduction](docs/TESTING.md) · [v0.3.1 verification](docs/VALIDATION_v0.3.1.md)

## Getting started

Download the Linux x86-64 archive and its SHA-256 checksum from the [v0.3.1 pre-release](https://github.com/HodgkinsStudios/CipherGameGear/releases/tag/v0.3.1). Extract the archive and run `./CipherGameGear`, keeping the shared library beside it. See the included `RUN.txt`.

On Ubuntu 24.04, install the runtime dependencies:

```bash
sudo apt update
sudo apt install libsdl2-2.0-0 zlib1g libcairo2 libgtk-3-0t64
```

To build from source, also install the compiler, Make and zlib development headers:

```bash
sudo apt install build-essential zlib1g-dev
./build_emulator.sh
./build/CipherGameGear
```

Use `./build.sh` to build the core, regression suite and frontend, or `make -j4 core check-core` for headless core verification. Set `JOBS=2` before either build script to limit parallelism. Older Ubuntu versions may use `libgtk-3-0` instead of `libgtk-3-0t64`. SDL2, GTK3 and optional Cairo are runtime-loaded; their development headers are not required.

[Build guide](docs/BUILDING.md) includes Code::Blocks, headless testing and packaging instructions.

## Features

| Emulation | Desktop and tools |
|---|---|
| Z80 CPU, bus scheduling and Game Gear I/O | Keyboard/gamepad input, remapping and device auto-detection |
| Mode 4 VDP, 192/224-line rasters and 160 × 144 LCD output | Windowed, aspect-preserving fullscreen and stretched display modes |
| SN76489-family PSG and Game Gear stereo | Audio mute and individual PSG channel controls |
| Sega, Codemasters, Korean, Korean dual-16K and 93C46 EEPROM cartridge hardware | Automatic board identification and manual mapper overrides |
| Raw GG/BIN/ROM/SMS files, supported ZIP archives and optional external BIOS | File chooser, drag-and-drop and command-line ROM loading |
| SRAM and EEPROM persistence | Five save-state slots, rewind and fast-forward |
| SMS-format cartridge compatibility (partial) | PNG screenshots, stereo AVI capture and TAS record/playback |
| Experimental Gear-to-Gear serial link API | Game Genie and PAR cheats, Game Genie encoder/decoder |

ZIP loading supports stored and Deflate entries, CRC checking and an 8 MiB decompressed ROM limit. ZIP64, encryption and other compression formats are not supported.

## Controls

| Action | Default |
| :--- | :--- |
| D-pad | Arrow keys |
| Button 1 / Button 2 / Start | Z / X / Enter |
| Open ROM / reset | Ctrl+O / Ctrl+R |
| Display mode cycle / fullscreen toggle | Esc / F11 |
| Save / load / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind / fast-forward | Hold R / T |
| Keyboard menu navigation | Ctrl+F1, arrows, Enter |
| Configure keyboard or controller | Settings → Controller configuration |

Default runtime data is stored under `~/.local/share/HodgkinsStudios/CipherGG/`, including battery saves, states, BIOS, configuration, screenshots, videos, TAS movies and cheats. Recognized legacy files are copied without overwriting existing destination files or deleting originals. Absolute `XDG_DATA_HOME` and explicitly selected recording/diagnostic destinations remain supported.

See the [user guide](docs/FRONTEND.md) for menu functions, hardware settings, controller selection and persistence.

## Known limitations

- Z80 bus timing and VDP fetch slots, interrupts and sprite behavior are not fully hardware accurate. Legacy video modes and invalid 240-line behavior remain incomplete.
- SMS-format Game Gear cartridge support is partial; full SMS adapter behavior is not implemented.
- Physical LCD scaling, analog PSG fidelity, real-device audio, controller hotplug and high-DPI behavior have not been fully verified. Virtual-display smoke testing used dummy audio.
- Unknown cartridge boards default to Sega mapping unless manually overridden.
- Gear-to-Gear serial timing is experimental; there is no end-user link-session interface.
- Commercial compatibility is startup-based, not full-game playability. Windows and macOS support and 100% hardware accuracy are not claimed.
- Commercial game ROMs and BIOS images are not included.

## Documentation

| Getting started | Technical reference |
|---|---|
| [User guide](docs/FRONTEND.md) | [Core architecture](docs/ARCHITECTURE.md) |
| [Build and installation](docs/BUILDING.md) | [Core API and ABI v1](docs/CORE_API.md) |
| [Compatibility](docs/COMPATIBILITY.md) | [Accuracy and system audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) |
| [Release notes](docs/CHANGELOG.md) | [Cartridge board database](docs/CARTRIDGE_DATABASE.md) |
| [v0.3.1 release notes](docs/RELEASE_NOTES_v0.3.1.md) | [Hardware references](docs/HARDWARE_REFERENCES.md) |
| [Release checklist](docs/RELEASE_CHECKLIST.md) | [Testing](docs/TESTING.md) · [Validation](docs/VALIDATION.md) · [v0.3.1 verification](docs/VALIDATION_v0.3.1.md) |
| [Licensing and assets](docs/LICENSING.md) | [Contribution guidelines](CONTRIBUTING.md) |

## Reporting issues

Please include the CipherGameGear version, Linux distribution, ROM SHA-256, BIOS usage, selected cartridge mapper, expected and observed behavior, and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/CipherGameGear/issues) first. Do not attach copyrighted ROMs or firmware.

## Acknowledgements

CipherGameGear benefits from independent hardware research, public technical documentation and the Sega emulation and preservation community.

| Project or reference | Contribution |
| :--- | :--- |
| [SMS Power!](https://www.smspower.org/Development/Documents) | Game Gear and Master System technical documentation, VDP/PSG research, cartridge banking and diagnostic resources. |
| [Zilog Z80 CPU manual](https://www.zilog.com/docs/z80/um0080.pdf) | CPU instruction set and processor behavior reference. |
| [CipherNES](https://github.com/HodgkinsStudios/CipherNES) and [CipherSMS](https://github.com/HodgkinsStudios/CipherSMS) — HodgkinsStudios | Desktop interface design and shared MIT-licensed frontend components. |

Special thanks to the authors of independent Sega test ROMs and the wider emulation community for sharing their research.

[Hardware and verification references](docs/HARDWARE_REFERENCES.md) · [Imported UI license notices](third_party/ciphersms_ui/)

## License

CipherGameGear is developed by **HodgkinsStudios**. A redistribution license for the original CipherGameGear core has not yet been selected. Public source availability does not itself grant redistribution rights. Imported MIT-licensed frontend code retains its applicable notices. See [licensing and asset notes](docs/LICENSING.md).

Sega and Game Gear are trademarks of their respective owners. CipherGameGear is an independent project and is not affiliated with or endorsed by Sega. The project badge is an unofficial fan-project illustration.
