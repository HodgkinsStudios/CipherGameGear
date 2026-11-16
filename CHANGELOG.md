# Changelog

Significant user-facing and architecture changes to **CipherGameGear** are recorded here. Dates and release tags should be finalized when an actual GitHub release is published.

## [v0.1] — Release candidate (unpublished)

### Included

- Standalone C++17 Sega Game Gear core compiled as `libCipherGameGearCore.so`, with C ABI v1 and two Code::Blocks project files.
- wxWidgets/SDL2 desktop application source with ROM/ZIP loading, optional BIOS import, reset, input remapping and supported cartridge mapper selection.
- Z80, Mode 4 VDP and PSG implementation; Sega/Codemasters/Korean cartridge banking; SRAM and 93C46 EEPROM persistence; experimental two-console link API.
- Core, ABI, loading, EEPROM, raster, and link regression tests retained from CP02–CP19.
- Separate emulator-only and developer build scripts, the v0.1 README/branding, documentation, issue templates and proposed GitHub Actions build.

### Verification status

- CP20 clean-source core regressions passed, including ABI and dynamic-load tests. CP19-focused sanitizer regression passed.
- Native wxWidgets/SDL2 GUI compilation and manual play remain **unverified** in the original audit environment; candidate does **not** assert full compatibility or exact hardware timing.

### Outstanding

- VDP fetch-slot and interrupt timing, Z80 bus phases, analog PSG verification, real-hardware diagnostic scoring and compatibility triage.
- **Monster Truck Wars** black-screen issue remains unresolved.
- Select a code/branding licensing policy and complete a GUI acceptance pass before publication.

For technical detail see [the audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md), [validation](docs/VALIDATION.md) and [release checklist](docs/RELEASE_CHECKLIST.md).
