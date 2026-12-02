# CipherGameGear v0.2

**Experimental source release candidate**  
Developer: HodgkinsStudios · Platform: Ubuntu Linux · Language: C++17 · Core ABI v1

## What's new since v0.1

- Corrected CPU bus ordering and sub-instruction scheduling, DAA, HALT/NMI opcode reads and repeating-block/interrupt flags.
- Improved BIOS-less cartridge entry state, native memory control, VDP raster/sprite evaluation, vertical-scroll lock, background palette-zero behavior and VDP control-address latch.
- Added 224-line Mode 4, SMS compatibility raster/palette/scaling and Pause behavior while preserving 160×144 framebuffer output.
- Added automatic cartridge hardware detection and Korean dual-16K banking, with corrected EEPROM/Codemasters/SMS-mode board identities.
- Improved PSG sample integration and timed stereo/volume output.
- Expanded regression coverage and per-ROM boot evidence with and without BIOS. See [compatibility](COMPATIBILITY.md) and [validation](VALIDATION.md).

## Verification

The clean core passed all 38 native regression executables and 28 optional firmware-header validation cases. The supplied 540-image corpus was run both with and without BIOS: 1,080/1,080 initial runs completed without reported execution errors or unsupported opcodes. Fresh title/menu/equivalent evidence confirms 537/540 BIOS-less and 535/540 BIOS-enabled configurations (1,072/1,080, 99.26%). Eight configurations across six prototype/demo images remain unsuccessful, including three expected firmware rejections. See the [full compatibility list](COMPATIBILITY.md) for exact image hashes and evidence. This is not a full gameplay or hardware-accuracy certification.

## Distribution

This is a clean source package. No binaries, test output, ROMs, firmware or game captures are included. Install the Ubuntu dependencies in [BUILDING.md](BUILDING.md) and run `./build_emulator.sh` to build the desktop app, or `make -j4 core check-core` for headless core work.

The desktop frontend needs fresh native compilation and manual acceptance. Exact VDP timing, LCD/audio calibration and full-gameplay verification are ongoing. No license is granted by implication; see [LICENSING.md](LICENSING.md). Not affiliated with Sega.
