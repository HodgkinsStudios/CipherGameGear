# Validation procedure

No proprietary ROM or BIOS is required for the default core regression suite:

```bash
make clean
make -j4 core check-core
make check-cp19-sanitized    # optional focused ASan/UBSan
nm -D --defined-only build/libCipherGameGearCore.so
```

The active `tests/` sources exercise CPU, hardware, VDP, PSG, mapper, EEPROM, ZIP loading, core API, link and dynamic linking. Their historical target names are retained so existing build commands continue to work. Binaries are produced under `build/` and excluded from source distribution. `make check-external-bios BIOS=/absolute/path/to/bios.gg` is optional and uses an externally supplied authorized Majesco BIOS for synthetic header-validation checks. No BIOS data is embedded.

The [compatibility table](COMPATIBILITY.md) documents the release boot review and test protocol. Temporary ROM survey scripts, raw captures and historical sweep logs are not part of the release tree. A successful `run_frame` or nonblack capture alone does not establish a title-screen pass.

For desktop acceptance, install the dependencies in [BUILDING.md](BUILDING.md), build with `./build_emulator.sh` and check raw/ZIP loading, optional BIOS boot, audio, display timing, input remapping, gamepad connect/disconnect, SRAM/EEPROM persistence and clean shutdown. The link interface requires a suitable core client. See [validation](VALIDATION.md) for actual release test results.
