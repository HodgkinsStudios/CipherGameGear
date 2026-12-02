# v0.2 verification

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
