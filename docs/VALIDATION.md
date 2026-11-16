# Verification and Build Evidence

**Project:** HodgkinsStudios CipherGameGear  
**Release target:** v0.1 (source candidate, not yet published)  
**Verification date:** 15 November 2026  
**Authoritative input:** CP20 source ZIP SHA-256 `252795dae8d3895aeb2dce7746f8b355971c2fd69c8505ed137e0298360b32a3`.

## Fresh verification of the GitHub-ready source

| Check | Outcome | Exact scope |
|---|---|---|
| CP20 archive vs external manifest | **MATCH** | Full source ZIP verified before GitHub preparation |
| CP20 baseline emulator headers/implementation | **UNCHANGED** | 29 `src/` and `include/` files byte-for-byte identical |
| `make -j4 core` | **PASS** | Standalone ELF `libCipherGameGearCore.so` built successfully |
| `make -j4 check-core` | **PASS** | 21 executable targets: core, hardware, CPU CP03, CP04–CP19, C ABI and `dlopen` |
| `make check-cp19-sanitized` | **PASS** | CP19 VDP incremental-raster regression under ASan + UBSan with leak detection enabled |
| Desktop wxWidgets/SDL2 compile and interactive runtime | **NOT TESTED** | `wx-config` and `sdl2-config` unavailable in the audit environment |
| Remote GitHub Actions workflow | **NOT RUN** | Proposed workflow authored locally; repository untouched |
| Hardware/real-game compatibility certification | **NOT PERFORMED** | No all-ROM grading or exact physical-hardware comparison |

The CP04/CP09 regression builds emitted compiler warnings from test-source formatting/signedness, but **all tests completed successfully**. No emulator implementation edits were made to silence these warnings.

**How to reproduce core verification:**

```bash
make -j4 core check-core
make check-cp19-sanitized
nm -D --defined-only build/libCipherGameGearCore.so
```

**Native Ubuntu desktop acceptance pending:**

```bash
sudo apt install build-essential zlib1g-dev libwxgtk3.2-dev libsdl2-dev
./build_emulator.sh
./build/CipherGameGear
```

Exercising the GUI, controller, audio, saves and legally obtained ROMs is required before claims about a fully tested desktop release. Existing CP19/CP20 evidence and historical ROM surveys are explained in [the technical audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md). A passing core regression suite does **not** establish cycle-perfect emulation, playable-game counts or a pass percentage on diagnostic ROMs.
