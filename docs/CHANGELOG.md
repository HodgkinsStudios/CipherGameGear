# Changelog

## v0.3.1 — Desktop and storage update (pre-release candidate)

- CipherNES-inspired six-menu desktop and optional Cairo typography.
- Persistent appearance, status bar, speed and TAS reset preference.
- Non-destructive migration to CipherGG data directory.
- No core or ABI changes.
- Reuse native test build objects, add full-suite ASan/UBSan target and expanded desktop/migration checks.
- Prepare Linux x86-64 packaging and manual pre-release workflow (build-only by default).

## v0.3 — frontend update (local candidate)

- Replaced wxWidgets with the CipherSMS-style custom SDL2 interface and runtime GTK3 chooser. Retained Game Gear logo, 160×144 output, optional BIOS and existing battery-save paths.
- Added fullscreen modes, paused controller editor, joystick support, speed controls, save-state slots, bounded rewind, screenshot/AVI capture, TAS input movies, cheat manager and per-channel PSG controls.
- Added ABI-v1 state, cheat and audio-mask interfaces only where hardware access was necessary. Existing emulation and link interface retained.
- Updated Linux build scripts, Code::Blocks projects, local CI configuration, API docs and release documentation.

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
