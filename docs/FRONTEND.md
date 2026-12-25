# CipherGameGear — User guide

[Documentation index](README.md) · [Project README](../README.md)

The v0.3.1 SDL2 desktop supports optional Cairo text rendering with a bitmap fallback. System, Light and Dark appearance, six menus, a toggleable status strip, idle Open ROM button, seven Preferences categories, and keyboard menu navigation are available. The existing core's SMS-format cartridge compatibility and Gear-to-Gear link API remain intact; no link-session GUI is added.

## Media and hardware

Load `.gg`, `.bin`, `.rom`, `.sms`, or `.zip` with File → Open ROM or Ctrl+O. Drag/drop and CLI paths are supported. BIOS import requires a 1,024-byte image, copied to `bios/gamegear_bios.bin` under the existing app data directory. The core's mapper choices (Auto, Sega, Codemasters, Korean, 93C46 EEPROM and Korean dual 16K) are exposed in Settings → Game Gear hardware. The region setting controls the Game Gear I/O region bit, not PAL timing. Automatic region by filename is optional and checks `(Japan)`. Mapper changes reset the console. Emulation → Reset or Ctrl+R resets without discarding battery backing.

## Input and display

Settings → Controller configuration opens a paused full-window panel. Select the key or gamepad cell, then press the desired control; axes and hats are supported. Escape cancels capture. Use Unassign while a cell is selected, Reset Defaults to restore defaults, Save to persist immediately, and Return to apply and leave. Changes are also saved on clean exit. A recognized device is detected automatically; click the Device row to cycle available devices or keyboard. The selected controller handles gameplay exclusively, with keyboard host shortcuts still available. Without a controller the keyboard handles gameplay. Legacy `config/input.cfg` bindings are migrated on first launch when recognized; unsupported old wxWidgets keys fall back to defaults.

Default controls: arrows, Z, X, Enter (Start); F5 save, F8 load, F6 next slot, F9 screenshot, F10 record, F12 stop capture, hold R rewind, hold T 150% speed. Emulation provides 100%, 50%, 25% speed. Escape cycles windowed → aspect-preserving fullscreen → stretched fullscreen → windowed (unless a panel/capture/menu is active); F11 toggles aspect-preserving fullscreen. Windowed/aspect fullscreen use integer scaling when possible. Stretch fills the window. The menu bar hides during fullscreen gameplay and reappears on moving the pointer to the top.

Menus, configuration panels, focus loss and the native chooser suspend gameplay and flush host audio; Pause Emulation toggles a manual pause. Settings → Mute silences host output, while PSG Channels selects the three tone channels and noise. Audio remains interleaved stereo at 48 kHz; channel masks do not change the hardware stereo register.

## State, recording and cheats

- Five state slots per ROM, selected via Emulation or F6. The GGS1 core snapshot includes hardware state, SRAM and EEPROM. It rejects incompatible ROM, BIOS, mapper or linked handles. State loading can roll back battery backing; restored backing is persisted like gameplay.
- Rewind stores up to 600 frames or 64 MiB of compressed state and stereo audio. It is cleared on hardware/media changes or cheat configuration changes, and disabled during AVI capture. Actual duration varies with compression.
- PNG screenshots use the raw 160×144 LCD framebuffer without menu overlays. AVI records uncompressed 160×144 video and PCM stereo 48 kHz, at native frame timing. It supports timer/toast and configurable output folder, and closes at an approximate 1.9 GB safety threshold. Speed is fixed at 100% during recording.
- TAS movies store an initial GGS1 snapshot plus one 7-bit input mask per frame. Under Tools → TAS recording / playback, select Record inputs, Stop input recording, Play input recording... or Stop playback. Reset-before-record is optional. Cheats must be off and all PSG channels enabled. During playback, battery save writes are suppressed; stopping or completing playback restores pre-play hardware state and pauses on completion. Movie and state formats are Game Gear-specific and not interchangeable with CipherSMS files.
- Cheat codes are saved per ROM. The Game Genie encoder/decoder accepts 6- or 9-digit hex codes with optional compare. PAR accepts work-RAM addresses `$C000–$FFF7`; mapper registers are deliberately excluded. A master enable switch controls application; ROM patches are applied only to mapped cartridge ROM. Cheats are off on every ROM load.

## Storage

All data remains under `$XDG_DATA_HOME/HodgkinsStudios/CipherGG/` or `~/.local/share/HodgkinsStudios/CipherGG/`. Existing lower-case `saves/` FNV-1a content-hash names for `.sav` and `.eeprom`, and `bios/` are unchanged. `config/desktop.ini` holds new preferences and bindings; `config/input.cfg` is retained for migration. `SaveState/`, `Screenshots/`, `Videos/`, `TAS/` and `Cheats/` are existing host-managed directories moved to the new data root. Video output may be redirected via Tools → Video recording or Preferences → Recording. Raw/ZIP identity is based on input file content; repacking an archive can change its save identity (same behavior as v0.2 battery saves).

On first launch, recognized runtime data is copied from the legacy `CipherGameGear` folder. Existing destination files win; originals are never deleted. Migration failures prevent startup rather than silently using an incomplete set. An absolute `XDG_DATA_HOME` and explicitly selected video/diagnostic destinations remain supported. Ctrl+F1 opens menu navigation; arrow keys and Enter select commands.

## Diagnostics

`./build/CipherGameGear --help` lists diagnostic CLI options. `--frames N --unpaced --preview output.png` with a ROM path runs a finite frame test. `--preview output.png --view controller|hardware|about|genie|preferences|shortcuts|cheats|game` captures the respective desktop panel. Use an isolated XDG data directory for tests.
