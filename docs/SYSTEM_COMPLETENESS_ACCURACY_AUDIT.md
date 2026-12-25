# CipherGameGear — Hardware completeness and accuracy — historical v0.2

[Documentation index](README.md) · [Project README](../README.md)

This historical v0.2 subsystem assessment is not a numerical hardware accuracy rating. For the later desktop and regression evidence, see [v0.3.1 release verification](VALIDATION_v0.3.1.md). The source and ABI retain the verified development core. Hardware references are listed separately; no physical-console timing certification is claimed.

| Subsystem | Implemented | Remaining work |
|---|---|---|
| Z80 | Base/prefixed execution, documented and selected undocumented flags, DAA, block repeat flags, bus ordering, HALT/NMI reads, IRQ race handling | Pin-level bus timing, undocumented corner cases and hardware-derived timing validation |
| Scheduling | Memory/I/O phase callbacks and raster-based frame boundaries | Full wait-state/fetch timing and exact interrupt phase |
| Memory / BIOS | Native control port, optional real 1 KiB firmware, direct cartridge initialization, mirrored work RAM | Further power-on and board-specific electrical validation |
| Cartridges | Sega, Codemasters, Korean, Korean dual-16K, 93C46; known-board auto selection | Additional uncommon boards, original hardware validation |
| VDP | Mode 4 192/224 lines; scroll lock, incremental scanout, sprite selection/collision, color-zero priority, control-port address latch | Exact VDP fetch slots, sprite/IRQ timing, counter phase, legacy video modes, 240-line invalid-mode behavior |
| LCD | Native 160×144 crop, SMS-compatible raster and approximate scaling | Physical subpixel/persistence/color calibration |
| PSG | Tone/noise, stereo routing, rational-time sample integration | Hardware waveform and analog response comparisons |
| Input / link | Native controls, SMS Pause edge NMI, two-instance serial interface | Electrical link behavior, GUI session support, device acceptance |
| Frontend / persistence | wxWidgets, SDL2, saved input settings, SRAM/EEPROM data | Current desktop compilation and hands-on GUI/audio/controller/save acceptance |

The supplied VDPTEST diagnostic's two single-byte address tests were corrected and the displayed data page reported OK in both BIOS modes during development. Later interrupt and sprite timing pages remain unresolved. This is not a full diagnostic-suite pass.

Three prototype/demo ROMs are rejected by the supplied Majesco BIOS because it cannot find the required cartridge signature. One prototype calls uninitialized RAM at startup and relies on residual firmware RAM to reach cartridge code. Two other prototypes fail in both configurations; independent reference testing did not establish successful boots where CipherGameGear failed. These observations are not proof that every remaining ROM is defective. Preserve actual firmware behavior rather than patching a ROM or injecting firmware residue. See [compatibility](COMPATIBILITY.md) for the per-image details.
