# CipherGameGear — Core architecture

[Documentation index](README.md) · [Project README](../README.md)

```text
Custom SDL2 UI / input + audio              Headless/test clients
         |                                             |
         +--------- include/ciphergg/api.h ------------+
                                |
                     Public C ABI version 1
                                |
                  libCipherGameGearCore.so
                                |
                  system.cpp: frame scheduler
                     /       |        \
              Z80 + bus   Mode 4 VDP    PSG / stereo
                   |        |           |
               cartridge  VRAM/CRAM   audio FIFO
                   |
             SRAM, 93C46 EEPROM
              and optional BIOS
```

`make core` compiles only `src/core/*.cpp` and `src/api/*.cpp` into the shared library. It has no SDL2 or GTK3 dependency and exports the `ciphergg_*` ABI symbols through `src/api/exports.map`. `make frontend` compiles `src/frontend/*.cpp`, `src/platform/*.cpp` and links them to the core `.so`; the application is `build/CipherGameGear`.

- **Core isolation:** Instances are independently owned through opaque `ciphergg_handle` objects. The core has no GUI or file persistence beyond explicit ROM/BIOS file-loading APIs. SRAM and EEPROM bytes are exported by the C ABI and written to disk by the frontend's platform layer.
- **CPU system model:** `CpuZ80::step` executes one instruction; its elapsed-cycle callback advances the VDP, PSG and I/O/link devices during memory and I/O phases and at retirement. Several internal delays are modeled, but it is not a pin-level timing implementation.
- **VDP:** Incremental raster rendering records pixels as the simulated beam progresses; 192- and 224-line Mode 4 active rasters feed the native 160×144 LCD viewport. SMS-compatible cartridges use a 6-bit palette, full internal raster, approximate LCD scaling and Pause NMI. It is not fetch-slot exact; sprite precomputation and IRQ phases are approximations.
- **Serial link:** Two handles may be paired through additive C ABI v1 calls. `ciphergg_run_linked_frame_pair` interleaves instruction execution of both consoles; separate calls to `run_frame` cannot promise matching serial timing.
- **Cartridge storage:** Known cartridge boards are selected automatically by normalized CRC32 and size, with explicit manual overrides; battery SRAM exports 32 KiB and Microwire 93C46 exports 128 bytes. The frontend stores per-ROM persistence under its application data directory.

Any ABI-breaking change requires an explicit `CIPHERGG_ABI_VERSION` increase, a new exported-symbol contract and integration test updates. Independent handles cannot be called concurrently from multiple threads without external synchronization. Mac/Windows shared libraries are future adaptation goals, not shipped targets.

For accuracy constraints see [SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).

## v0.3 host/core boundary

The custom desktop draws panels, menus and overlays, owns controller bindings, window scaling, timing, queued stereo audio, filesystem policy, snapshots/rewind history, PNG/AVI recording, TAS movie files and cheat lists. GTK3 is loaded only by a short-lived chooser helper. The core supplies opaque versioned state blobs (including CPU, bus, VDP, PSG, serial I/O and battery RAM), validated ROM-patch/RAM-write hooks and PSG output masking. No GUI or capture policy enters the emulation core. Linked instances cannot be independently snapshotted. Existing ABI v1 functions and normal unpatched/unmasked emulation remain supported.

## v0.3.1 desktop boundary

`src/frontend/ui/DesktopStyle.h` owns the palette and bounded optional Cairo texture cache; `DesktopScreens.inc` owns Preferences and keyboard shortcuts. `main.cpp` routes existing host commands. `src/platform/storage.cpp` owns canonical CipherGG storage and non-destructive migration. Core and ABI unchanged.
