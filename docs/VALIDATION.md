# v0.3.1 validation

See [CP002 v0.3.1 verification](VALIDATION_v0.3.1.md) for this update. The following records are historical.

---

# v0.3 frontend verification

**Validation date:** 2 December 2026  
**Scope:** local C++17 shared library and SDL2 desktop frontend, Linux x86-64 virtual-display environment. No GitHub operations or physical-controller tests were performed.

| Check | Outcome |
|---|---|
| Core and frontend compilation | PASS (GCC, Make, zlib; SDL2/GTK3 runtime-loaded) |
| Existing `make check-core` regression executables | 38/38 PASS |
| New `test_v03_frontend` | PASS: state round-trip, deterministic CPU/framebuffer/stereo replay, bad/mismatched state rejection, linked-handle rejection, bounded rewind and stereo ordering, TAS format, ROM patches/RAM writes, PSG mask and chooser protocol |
| Final combined `make -j6 check-core` | 39/39 PASS; exit 0 |
| Xvfb synthetic desktop smoke | PASS: keyboard save/load, screenshot, AVI capture, controller remap/save, region selection, TAS record/stop, native chooser cancel, fullscreen cycling, clean quit |
| Supplied ButtonTest.gg desktop smoke | PASS: GUI operations and native chooser selection/TAS replay verified in separate Xvfb runs |
| TAS playback via actual GTK chooser | PASS: recorded input movie opened and played to completion; pre-play state restoration implemented |
| Native ROM chooser selection | PASS: selected GGTestSuite.gg from running desktop and confirmed new window title |
| Recorded AVI stream inspection | PASS: 160×144 raw video, PCM signed 16-bit 48,000 Hz, 2 channels |
| Supplied ButtonTest.gg and GGTestSuite.gg, 300 frontend frames each with and without supplied BIOS | 4/4 finite runs completed, exit 0; boot/frame execution only, not individual ROM assertions |
| UI preview panels | Generated and visually inspected main, controller, hardware and About; Genie preview also rendered |
| Physical controller, audio fidelity, target Ubuntu machine | Not verified: virtual display and dummy audio only |
| Full 540-ROM compatibility review | Not repeated in v0.3; v0.2 historical evidence below |
| Remote GitHub/CI/publication | Not performed |

The unpaced test discards excess host audio intentionally; it is a frame-execution test, not a measured real-time audio quality result. Existing test-source and imported frontend style warnings remain nonfatal. The initial Xvfb chooser test needed explicit GTK window focus because the bare virtual display has no window manager; the corrected focus-aware test completed successfully.

Reproduce the default suite with `make -j4 core check-core`; see [TESTING.md](TESTING.md) for the optional GUI smoke command and [FRONTEND.md](FRONTEND.md) for feature limitations.

---

# Historical v0.2 verification

**Validation date:** 2 December 2026  
**Scope:** local source release candidate, Linux headless core. The emulator implementation and headers are unchanged from the validated development baseline.

| Check | Outcome |
|---|---|
| Baseline archive integrity | SHA-256 and all 273 internal file hashes verified |
| Production source/header preservation | 29/29 files byte-identical |
| Clean shared-library compilation | PASS |
| `make check-core` | 38/38 regression executables passed |
| Optional real Majesco BIOS validation | 28/28 synthetic header tests passed |
| Fresh full ROM boot review | 540 ROMs × 2 BIOS modes; 1,080/1,080 initial runs completed, zero reported execution errors or unsupported opcodes |
| Initial framebuffer and CPU PC comparisons | 1,080/1,080 matched the prior full survey |
| Fresh title/menu/equivalent evidence | 1,072/1,080 (99.26%); 312 directly reviewed and 760 exact positive-image hash matches; no historical-only passes |
| Remaining prototype/demo cases | 8 configurations across 6 images; three expected BIOS rejections. See [compatibility](COMPATIBILITY.md) for each ROM and hash |
| Current native desktop compile and GUI acceptance | Not tested; wxWidgets and SDL2 development packages unavailable in the local environment |
| Remote CI / GitHub publication | Not run; no remote changes |

The clean headless build used GCC with the Makefile's C++17 optimization and warning settings. Existing test-source warnings are not failures. The optional BIOS test validates three accepted header positions and 25 missing/mismatched signatures. No full physical-console accuracy, complete game playthrough, audio fidelity or desktop acceptance is implied.

Run `make -j4 core check-core` to reproduce self-contained tests and see [TESTING.md](TESTING.md) for the optional BIOS check and desktop verification procedure.
