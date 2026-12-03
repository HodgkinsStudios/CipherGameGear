# CipherGameGear v0.3 — UI / Frontend Update

Local source candidate, December 2, 2026. This release focuses on the frontend rather than another hardware accuracy pass. It ports the supplied CipherSMS desktop interface to Game Gear and retains the standalone shared-library core and ABI v1.

## Changes

- Dark pixel-font custom SDL2 desktop with matching menus, configuration panels, status strip, toasts, native GTK3 file/folder chooser and CipherGameGear branding.
- Single Game Gear controller and Start, persistent keyboard and gamepad remapping, native 160×144 display, 48 kHz stereo, fullscreen modes and speed controls.
- Five-slot save states, compressed rewind, screenshots, stereo AVI capture, TAS input movie recording/playback, Game Genie/PAR codes and PSG channel controls.
- Existing BIOS import, battery SRAM/EEPROM and all mapper options retained. Old save paths unchanged; compatible legacy input settings migrate automatically.
- Core additions are limited to state snapshots, ROM patches/work RAM writes and per-channel mixer masking. Default hardware behavior, existing API functions and link support remain intact.
- Removed wxWidgets and GUI development-header requirements; updated build scripts, Code::Blocks project definitions, local CI files, README and documentation.

See [frontend guide](FRONTEND.md), [validation](VALIDATION.md), [core API](CORE_API.md) and [build guide](BUILDING.md). The 540-ROM, dual-BIOS-mode compatibility survey remains historical v0.2 evidence, not a new v0.3 sweep. SMS-only peripherals/settings are excluded. Physical controller/audio acceptance and Gear-to-Gear GUI support are not claimed. No remote GitHub operation was performed.
