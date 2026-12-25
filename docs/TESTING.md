# CipherGameGear — Testing and reproduction

[Documentation index](README.md) · [Project README](../README.md)

## Native regression suite

No proprietary ROM or BIOS is required for the default core regression suite:

```bash
make clean
make -j4 core check-core
make -j4 check-all-sanitized  # all native regressions + sanitized frontend
make check-cp19-sanitized    # optional focused ASan/UBSan
nm -D --defined-only build/libCipherGameGearCore.so
```

The active `tests/` sources exercise CPU, hardware, VDP, PSG, mapper, EEPROM, ZIP loading, core API, link and dynamic linking. Their historical target names are retained so existing build commands continue to work. Binaries are produced under `build/` and excluded from source distribution. `make check-external-bios BIOS=/absolute/path/to/bios.gg` is optional and uses an externally supplied authorized Majesco BIOS for synthetic header-validation checks. No BIOS data is embedded.

The [compatibility table](COMPATIBILITY.md) documents the release boot review and test protocol. Temporary ROM survey scripts, raw captures and historical sweep logs are not part of the release tree. A successful `run_frame` or nonblack capture alone does not establish a title-screen pass.

For desktop acceptance, install the dependencies in [BUILDING.md](BUILDING.md), build with `./build_emulator.sh` and check raw/ZIP loading, optional BIOS boot, audio, display timing, input remapping, gamepad connect/disconnect, SRAM/EEPROM persistence and clean shutdown. The link interface requires a suitable core client. See [v0.3.1 release verification](VALIDATION_v0.3.1.md) and [historical validation](VALIDATION.md) for recorded results.

## v0.3.1 frontend smoke

The default `make check-core` also runs `test_v03_frontend` (no desktop required). The optional desktop test uses Xvfb, Python Xlib and the SDL dummy audio driver; no commercial ROM or BIOS is needed. Install `xvfb xauth python3-xlib` and optionally `ffmpeg` for AVI stream inspection, then run:

```bash
./build_emulator.sh
xvfb-run -a -s '-screen 0 1400x1000x24' python3 scripts/frontend_smoke.py
```

The expanded script tests actual native ROM selection and complete TAS playback as well as cancellation. `CGG_EXECUTABLE` can point to an alternate executable, for example the sanitized binary. An optional first argument selects an external authorized test ROM instead of the synthetic fixture. The script creates isolated temporary XDG storage and retains generated files/logs for inspection. Do not run this XTest automation on a live user desktop. The smoke does not certify physical audio, gamepad behavior, every menu command or full commercial game compatibility.

Legacy state compatibility (requires a separately compiled v0.3 binary):

```bash
xvfb-run -a -s '-screen 0 1400x1000x24' python3 scripts/legacy_state_smoke.py /path/to/v0.3/CipherGameGear build/CipherGameGear
```

Sanitized desktop smoke (native sanitizer suite retains leak detection; desktop external-library leaks are not assessed in this run):

```bash
ASAN_OPTIONS=detect_leaks=0:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 CGG_EXECUTABLE="$PWD/build/sanitized/CipherGameGear" xvfb-run -a -s '-screen 0 1400x1000x24' python3 scripts/frontend_smoke.py
```
