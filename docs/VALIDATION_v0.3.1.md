# CipherGameGear v0.3.1 verification — CP002

Date: 2026-12-13. Linux x86-64 Debian 13 container, GCC 14, Xvfb and dummy audio. Local pre-release verification only.

| Check | Result |
|---|---|
| CP001 source and binary archive SHA-256; internal source manifest | PASS |
| Clean `JOBS=4 ./build.sh` on the updated source | PASS, 40/40 native regression executables; frontend linked; exit 0 |
| `make -j3 check-all-sanitized` | PASS, 40/40 native regression executables under ASan/UBSan, leak detection enabled; sanitized frontend built; exit 0 |
| `make check-external-bios BIOS=...` | PASS, 28/28 synthetic signature checks using supplied 1 KiB BIOS |
| Core and API source + public ABI header | Byte-identical to v0.3 |
| Compiled core ELF `.text` | Byte-identical, SHA-256 `a2a1f545c148def85fb47fe0c2e2067712bb90b124aa855d1fc1f8fd0fe3c447` |
| C ABI and dynamic library symbol tests | PASS, included in both native suites |
| Normal updated frontend smoke on Xvfb | PASS: keyboard state save/load, screenshot, rewind/fast-forward input, recording, remap and persistence, hardware selection, theme, TAS record and complete playback, native chooser cancel and ROM selection, fullscreen cycle, quit |
| Sanitized frontend smoke on Xvfb | PASS, ASan/UBSan halt on error, GUI leak detection disabled (external libraries not assessed for leaks) |
| Actual v0.3 legacy state migration | PASS: original executable generated GGS1 state, updated executable migrated and loaded it, both copies byte-identical |
| Storage migration regression | PASS: recognized paths, no overwrite, fallback root, source symlink skipped, idempotence, absent HOME/XDG |
| Recorded AVI stream | PASS: 160×144 raw video, signed 16-bit PCM, stereo 48 kHz |
| CP001 diagnostic frame evidence (historical for this cycle) | ButtonTest.gg, GGTestSuite.gg, VDPTEST_GG.zip each ran 120 frames on original and updated; all six finite runs succeeded. Two LCD crops exact, one matched excluding six bottom enlarged pixels overlapped by toast. Not individual ROM diagnostic assertion results. |

Native counts refer to test executables, not individual assertions. A normal build was initially interrupted deliberately to optimize test object reuse; a subsequent clean build completed successfully. The native and sanitizer suites build and link the existing test sources against shared core objects rather than recompiling the same source for each test. Some nonfatal historical compiler style/sign warnings remain. No core emulation behavior has been altered.

Reproduction: see [testing](TESTING.md). The new packaging workflow has not run remotely. No full commercial ROM survey was repeated and v0.2 compatibility data remains historical. The target Ubuntu machine, physical gamepad/hotplug/audio/high-DPI/display, long sessions, all individual menu actions and hardware accuracy are not certified. The virtual display tests use dummy audio, not actual listening. System appearance follows startup preference. Explicit XDG and user-selected recording/diagnostic paths remain supported. No GitHub edits were performed.
