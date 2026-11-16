# Validation Procedure

For full core regression testing without proprietary ROM/BIOS files (reproduced on the GitHub-ready source):

```bash
make clean
make -j4 core check-core
make check-cp19-sanitized    # optional focused AddressSanitizer / UBSan
nm -D --defined-only build/libCipherGameGearCore.so
```

The preserved `tests/` directory contains synthetic core/hardware/CPU/mapper/VDP/PSG/ABI/dlopen/EEPROM/link/ZIP regressions and separate optional ROM-survey tooling. The unit tests compile test binaries under `build/`; these files must not enter the clean-source archive. Python tools referring to historical CP-era survey data are **not part of the default build** and may require explicitly supplied legal external ROMs.

The full `make check-core` target covers CP02–CP19 tests and C ABI/dlopen (21 test executables). It establishes regression preservation, not cycle-exact accuracy. See [VALIDATION.md](VALIDATION.md) for the current host execution result and [SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) for interpretation.

**Manual Ubuntu desktop acceptance:** Build `./build_emulator.sh` with installed wxWidgets and SDL2; launch the app; load raw and ZIP ROMs through native dialogs; check optional BIOS loading and reboot; verify display crop/frame pacing and audible stereo; exercise keyboard remap/Save/Return/reset, gamepad hotplug and disconnect; test ordinary SRAM and 93C46 EEPROM save persistence; inspect orderly shutdown. The app's link API is currently core-level and requires a suitable test client.

Do not grade diagnostic-ROM success from a nonblack screenshot or from frame-advance alone.
