# Changelog

## v0.2 — source candidate

- Added automatic board detection, Korean dual-16K mapping and SMS-format cartridge hardware mode.
- Improved Z80 bus scheduling, arithmetic and undocumented flags, interrupt acknowledgement and HALT behavior.
- Corrected native memory control, BIOS-less VDP defaults, sprite and scroll logic, palette-zero display and VDP address latch.
- Added extended 224-line Mode 4 display behavior; improved PSG sample integration.
- Expanded the native regression suite and documented per-ROM boot compatibility in both firmware modes.
- Cleaned development-only artifacts and refreshed GitHub documentation. No change to public ABI version 1.

## v0.1 — initial experimental source release

- Standalone C++17 Game Gear core, wxWidgets/SDL2 Linux frontend, raw/ZIP cartridge loading, optional BIOS, Mode 4 video, stereo PSG, save backing and core link interface.
- Initial C ABI v1 and synthetic regression suite.
