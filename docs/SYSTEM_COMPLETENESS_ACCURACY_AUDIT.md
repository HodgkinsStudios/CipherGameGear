# CipherGameGear — System Completeness & Accuracy Audit

**HodgkinsStudios · v0.1 release preparation · 15 November 2026**  
**Source baseline:** authenticated, SHA-256-verified CipherGameGear CP19 (15 Nov 2026)  
**Audit type:** source inspection, regression review, and local clean-build validation; **not** independent original-hardware certification.  
**v0.1 packaging note:** The GitHub preparation pass changes project documents and artwork only; it does not alter the emulator implementation or upgrade any hardware-accuracy rating.

> **Executive conclusion.** CipherGameGear is a substantive, independently usable C++17 Game Gear emulation core with a versioned C interface and wxWidgets/SDL2 desktop frontend source. CPU, memory/banking, Mode 4 graphics, programmable sound, buttons, SRAM/EEPROM, ROM archives, and experimental serial link have implementations and targeted regression coverage. Its most important accuracy gaps are *sub-instruction CPU/bus timing, VDP fetch-slot and counter/interrupt phase precision, analog/audio fidelity, and verified compatibility*. No defensible global percentage of Game Gear completeness, accuracy, or playable games can currently be assigned.

## 1. Audit methodology and interpretation

- Examined `include/ciphergg/`, `src/core/`, `src/api/`, `src/frontend/`, `src/platform/`, tests and the CP19 evidence documents **before** release cleanup.
- Rebuilt and executed the unchanged CP19 `make -j4 core check-core` baseline successfully in the current Linux environment. A new clean-source regression result for the release-prep copy is recorded in `VALIDATION.md`.
- Historical CP19 evidence is treated as *previously documented evidence*, not a new reproduction of commercial-ROM compatibility or original-hardware measurement. Its original Drive folder remains the audit evidence archive.
- Ratings below describe **implementation and confidence** rather than percentages. **Implemented** means source exists and is integrated; **synthetic tested** means tests exercise selected behavior; **unverified** means external hardware/real-game confirmation is absent. A synthetic pass is not interchangeable with hardware correctness.

## 2. Subsystem review

| Subsystem | Verified implementation in source | Validation evidence | Unresolved accuracy / completeness issues | Assessment |
|---|---|---|---|---|
| Z80 CPU | Opcode decode, index and alternate register handling, flags, interrupt modes/NMI/HALT, cycle totals, WZ/Q behaviors (`cpu_z80.cpp`) | CPU smoke and CP03/09/12/13 regressions, including many flag/reference cases | CPU step executes a whole instruction before peripherals advance; not machine-cycle/pin/bus-granular; complete ZEXALL/Fuse grading absent | **Broad, timing-limited** |
| Memory & system bus | 8 KiB mirrored RAM, ROM banking, optional 1 KiB BIOS mapping, $3E memory controls (`bus.cpp`, `system.cpp`) | Core/mapper tests CP02–CP08, CPU and BIOS-less boot tests | Open-bus and electrical effects approximate, mapper board variants incomplete, bus reads/writes not individually timed | **Implemented, partially verified** |
| Mode 4 VDP background | 16 KiB VRAM, tilemap/pattern/palette/priority/scroll, 256×192 active raster with 160×144 GG crop (`video_vdp.cpp`) | VDP tests CP04–CP14, CP19 incremental raster cases | No authentic per-dot fetch slots, latches, VRAM contention or complete display-mode behavior; raster changes modeled at CPU T-state granularity | **Functional, non-dot-exact** |
| VDP sprites & status | 64-entry sprite table traversal, eight-sprite selection/overflow, collision, tall/zoom/shift, priority | CP09/11/12 tests and later regressions | Sprite X/pattern values and collision map largely captured at line boundaries, rather than fetched at real VDP slots; exact latch phases not proven | **Implemented, phase-limited** |
| VDP clocks / interrupts | Frame/line interrupts, status clearing, R10 counter, H/V counters, H latch, R8 preceding-line HBlank latch | CP07–CP09, CP12–CP14, CP19 timing-relative tests | 228 CPU T-states/scanline and `kRasterEventCycle` are approximations; exact IRQ edge, V/H counter jumps, and CPU-VDP phase are ungraded | **Approximated** |
| Game Gear color RAM | 32×12-bit palette, 2-byte CRAM write latch, RGB888 framebuffer mapping | CP10 and CP19 palette/write tests | Exact write-phase, hardware LCD response, persistence/display chemistry not emulated | **Functional, non-physical** |
| PSG / stereo | SN76489-family three tone channels plus noise, LFSR, GG stereo mask, 48 kHz signed-stereo output (`audio_psg.cpp`) | CP04/10/11 audio/stereo/timing tests | No validated original-device analog transfer, aliasing/noise and timing trace comparison; mixed rectangular samples approximate output | **Functional, audio fidelity ungraded** |
| Input / native ports | D-pad, buttons, Start/NMI, region bit, $00–$06 controls, $C0/$C1/$DC/$DD aliases, EXT pins | Hardware/core, CP14 input/EXT regressions | Port rise/fall and line NMI happen at instruction step granularity; physical accessory breadth incomplete | **Implemented, peripheral timing-limited** |
| Cartridge mappers & saves | Sega, Codemasters, Korean banks, cartridge SRAM 32 KiB, 93C46 EEPROM (64×16), explicit selector | CP05/06/18 tests, including EEPROM command/persistence tests | Manual nonstandard mapper selection, no comprehensive PCB database or all commercial board variants, electrical timing ungraded | **Implemented for named boards** |
| ROM / BIOS loading | Raw `.gg/.bin/.rom/.sms`, ZIP stored/Deflate with CRC and size limits, optional exact 1024-byte GG BIOS (`cartridge.cpp`, `rom_archive.cpp`) | CP16 ZIP tests, earlier BIOS load smoke | ZIP64/encryption and nonstandard archive methods intentionally unsupported; BIOS boot/full reset verified only in limited scenarios | **Implemented with documented bounds** |
| Gear-to-Gear link | Paired instances, crossed EXT pins, serial TX/RX simulation, basic UART framing/NMI; additive C API (`io_ports.hpp`, `system.cpp`) | CP15 pin/UART/paired-frame synthetic regressions | Real dual-console timing, edge sampling, multiplayer title support not certified; frontend does not offer a complete multiplayer-link UI | **Experimental** |
| C ABI / shared library | `libCipherGameGearCore.so`, opaque handle, stable version **1**, export version script, framebuffer/audio and persistence API | `test_abi`, `test_dlopen`, all core regressions | Individual handles are not thread-safe; Linux build only; ABI version must change on breaking changes | **Strongest verified integration boundary** |
| wxWidgets/SDL2 frontend | ROM/BIOS file pickers, reset, mapper selection, input remap, hotplug gamepad, SDL audio, save persistence, LCD display | Source inspection; previous CP19 build evidence did **not** compile native GUI | wxWidgets/SDL2 development tools absent in this audit environment; GUI, real audio device, controller and display behavior require Ubuntu desktop testing | **Source present; runtime unverified** |

## 3. Measured evidence and what it does not prove

| Evidence | Result | Interpretation |
|---|---|---|
| CP02–CP19 automated core/ABI/dlopen regression targets | **PASS** on verified CP19 baseline | Selected code paths remain functional on this host; no hardware accuracy score |
| CP19 focused ASan/UBSan suite | **PASS**, reported in authoritative CP19 documents | Scoped memory/undefined-behavior checks; not an exhaustive sanitizer audit of every frontend path |
| CP19 selected 13-ROM comparison with CP18 | **13/13 executed 300 frames**, image/PC checkpoints unchanged | Output preservation across *sampled* frames; **not** 13/13 games playable; two samples remained black |
| Earlier 540-entry survey | Entries were advanced to requested frame limits per historical CP17/18 records | Merely reaching frame N is not boot-screen accuracy, gameplay progression or a tested compatibility denominator |
| GGTestSuite / ButtonTest / VDPTEST | Ran and generated nonblack captures in historical CP19 evidence | **No** automated diagnostic accuracy grade or reference-hardware pass percentage established |
| Monster Truck Wars | **Known unresolved black-screen case** | A concrete compatibility blocker, not fixed by cleanup |
| GUI desktop launch / actual controller & audio | **Not run here** | v0.1 desktop usability cannot be endorsed without a wx/SDL-equipped Ubuntu smoke test |

## 4. Prioritized accuracy work remaining

1. **P0 — Emulation timing foundations.** Introduce bus transactions timed within Z80 instructions; align VDP/PSG/serial progress to bus phases. Add instruction/bus trace comparators and real-reference timing tests.
2. **P0 — VDP fetch pipeline.** Model tile/pattern/SAT fetch windows, sprites/collision latching, per-dot register/CRAM changes and exact H/V/IRQ phases. CP19 incremental scanout is a meaningful intermediary, not the final pipeline.
3. **P0 — Desktop acceptance testing.** Compile and run wxWidgets/SDL2 in a supported Ubuntu environment; exercise native file browser, ROM/BIOS loading, audio queue, full input remap, gamepad plug/unplug, saves, frame pacing and shutdown.
4. **P1 — Compatibility triage.** Reproduce and characterize the Monster Truck Wars black screen without title-specific hacks. Build a *graded* trace/screenshot/gameplay corpus from legally supplied test software, with explicit fail/pass/inconclusive criteria.
5. **P1 — PSG and link fidelity.** Compare channel/noise/stereo waveforms, serial pin transitions, baud and NMI behavior with physical hardware or authoritative traces.
6. **P2 — Board and peripheral breadth.** Add mapper/EEPROM variants only from reproducible hardware evidence; audit full BIOS bootstrap, unsupported Z80 edge cases and unexplored peripheral port conditions.

## 5. v0.1 release-readiness recommendation

**Engineering/source-preparation status: READY FOR CANDIDATE TESTING, NOT YET VALIDATED FOR A PUBLIC FULL-COMPATIBILITY CLAIM.**

Source structure, public ABI v1, test harnesses and Linux build targets are preserved. The source-only release-prep package excludes generated binaries, ROMs and BIOS files, historical checkpoint dumps and duplicated documents. A v0.1 release description should say **experimental Game Gear emulator** and state the supported operating system and known limitations. Do **not** market it as “100% accurate,” “all games supported,” “fully working desktop GUI,” or quote any unsupported compatibility percentage.

### Recommended acceptance gates before publishing

- Fresh Ubuntu desktop with `libwxgtk3.2-dev`, `libsdl2-dev` and zlib development files: `./build_emulator.sh` completes and actual GUI launches.
- Manual smoke including native file picker, BIOS optionality, ROM ZIP loading, at least two legal games, input remap and hotplug, audible stereo, SRAM and EEPROM roundtrip, and app exit/reopen.
- `./build.sh` all tests pass on the same target machine and checksums are reproducible for the intended release package.
- A source/asset/license review confirms that no commercial ROMs or proprietary BIOS images ship with the release; separately determine licensing obligations for original project code and dependencies.

## 6. Technical reference set

Source-observed behavior was compared against published Game Gear development documentation, particularly [Sega GG official manuals](https://www.smspower.org/Development/GGOfficialDocs), [SMS Power Game Gear I/O map](https://www.smspower.org/Development/IOPortMapGG), [VDP registers](https://www.smspower.org/Development/VDPRegisters), and [hardware research index](https://www.smspower.org/Development/Documents). These references inform **expected hardware**, not automatically verified implementation conformance. For source lineage/evidence see `VALIDATION.md` and the immutable CP19 Drive checkpoint.
