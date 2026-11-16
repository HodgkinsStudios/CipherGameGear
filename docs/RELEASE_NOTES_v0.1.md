# CipherGameGear v0.1 — Draft release notes

**Status:** Source release candidate; **not published**. Maintainer: **HodgkinsStudios**. Primary target: **Ubuntu Linux / C++17 / Code::Blocks**.

CipherGameGear v0.1 introduces an experimental Sega Game Gear emulator with a separated Linux shared core and a wxWidgets/SDL2 desktop frontend. It is designed for ongoing hardware-accuracy development, not for a universal compatibility claim.

## Included in v0.1

- `libCipherGameGearCore.so` with public C ABI version 1 and externally accessible frame/audio APIs.
- Z80 execution, RAM/memory-banking, Mode 4 VDP backgrounds/sprites/palette and incremental raster scanout.
- PSG stereo audio, controller/region input, raw ROM and supported ZIP loading, optional 1 KiB BIOS.
- Sega, Codemasters, Korean and 93C46 EEPROM cartridge modes; persistent SRAM/EEPROM handled by the frontend.
- Experimental Gear-to-Gear link interface, Code::Blocks projects and synthetic regression suite.
- Separate developer and emulator-only build scripts; README, technical documentation and GitHub templates.

## Validation available

CP20 clean-source `make -j4 core check-core` passed (CP02–CP19 core, ABI and dynamic-link regressions); focused CP19 AddressSanitizer/UndefinedBehaviorSanitizer passed. The GitHub-ready source was also rebuilt and tested successfully without changes to the implementation. Consult [VALIDATION.md](VALIDATION.md) for the exact scope.

## Known limitations

- VDP fetch-slot, interrupt and sprite latching precision and bus phase accuracy remain incomplete.
- No comprehensive original-hardware or per-title compatibility rating has been established.
- *Monster Truck Wars* is known to reach a black screen in existing evidence.
- wxWidgets/SDL2 desktop build, controller hotplug, speaker output and saves require full Ubuntu end-user verification.
- The link API is experimental, without a complete desktop multiplayer interface.

## Install from source

```bash
sudo apt update
sudo apt install build-essential zlib1g-dev libwxgtk3.2-dev libsdl2-dev
./build_emulator.sh
./build/CipherGameGear
```

**No commercial ROMs or BIOS images are included.** This source release should not be described as 100% hardware accurate or fully compatible.

## Before pressing Publish

Complete the [release checklist](RELEASE_CHECKLIST.md), select the source/branding licensing policy, build and run the native frontend on Ubuntu, and confirm the chosen release tag and artifacts.
