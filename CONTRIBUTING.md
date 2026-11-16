# Contributing to CipherGameGear

Thank you for your interest in CipherGameGear. The project prioritizes hardware-grounded behavior, understandable changes and repeatable regression evidence.

## Before proposing code

The v0.1 preparation archive **does not yet carry an open-source license**. A maintainer must select and publish a license and contribution policy before outside code contributions can be accepted. Until then, use GitHub issues for discussion and avoid submitting copyrighted code or assets.

## Reporting a problem

Search existing issues first. Use the bug report template to record the Ubuntu release, compiler, wxWidgets/SDL2 versions, exact commit, build commands, expected/observed behavior and any *legally shareable* test case. A text log, relevant register trace and a checksum of your own ROM (not the ROM itself) may help reproduce a problem. Mark unknown test results as **unverified** rather than PASS.

## Development conventions

- Work from the current authoritative source; keep the `ciphergg_*` C ABI v1 contract stable. Breaking API changes require a deliberate version bump and test updates.
- Keep `src/core/` independent of the wxWidgets/SDL2 frontend; maintain the separate Linux shared-library target.
- Prefer reusable, documented hardware behavior changes backed by diagnostic tests; do **not** introduce per-ROM accuracy hacks.
- Add a minimal regression test for each verified hardware fix, and document what the test proves and does **not** prove.
- Never add proprietary commercial ROMs, BIOS images, save dumps, or third-party source without permission.
- Keep pull requests focused. Describe motivation, implementation, commands run and compatibility risks. Do not claim 100% accuracy from a small smoke test.

## Local checks

```bash
make -j4 core check-core
make check-cp19-sanitized    # optional, supported by the original Makefile
./build_emulator.sh        # needs wxWidgets/SDL2 development packages
```

The automated GitHub workflow is provided as a *proposed* check and its first remote run has not yet been observed. See [Testing](docs/TESTING.md) and [Building](docs/BUILDING.md).
