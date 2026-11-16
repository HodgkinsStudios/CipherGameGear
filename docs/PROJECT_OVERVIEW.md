# Project Overview

**CipherGameGear** is HodgkinsStudios' experimental Sega Game Gear emulator written in C++17 for Ubuntu Linux and Code::Blocks. Its architecture separates the Linux shared emulation library `libCipherGameGearCore.so` (public **C ABI v1**) from the native wxWidgets/SDL2 desktop frontend.

## Implemented components

The project contains Z80 CPU emulation, Mode 4 video with incremental raster scanout, Game Gear PSG stereo, buttons/region I/O, raw ROM and supported ZIP loading, optional 1 KiB BIOS handling, Sega/Codemasters/Korean/93C46 EEPROM cartridge modes, battery SRAM/EEPROM persistence and experimental two-instance link emulation. A remappable keyboard/gamepad interface is present in frontend source.

## Verification status

The Linux core and synthetic regression tests are build-verified. **Native wxWidgets/SDL2 GUI execution, original-hardware timing and comprehensive game compatibility are not verified.** The full subsystem audit explains each known timing limitation and lists outstanding validation.

Begin with the [repository README](../README.md), [build guide](BUILDING.md), [architecture](ARCHITECTURE.md), [public core API](CORE_API.md), [accuracy audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) and [validation](VALIDATION.md). No copyrighted commercial ROMs or BIOS images are included.
