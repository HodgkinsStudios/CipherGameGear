# v0.2 publication checklist

## Local preparation

- [x] Verified development baseline; preserved C++17 runtime, public C ABI v1 and desktop frontend.
- [x] Retained supported build scripts, Code::Blocks projects and active core regression sources.
- [x] Removed outdated release documentation, historical reports, sweep/trace utilities and old auto-publish workflow; rebuilt v0.2 docs.
- [x] Fresh headless core build and regression tests passed; optional supplied-BIOS validation passed.
- [x] Documented per-ROM hash identities, tested BIOS configurations and limitations in [compatibility](COMPATIBILITY.md).
- [x] Prepared normal read-only Linux build CI. No automatic publishing workflow included.

## Publisher decisions and desktop acceptance

- [ ] Build on Ubuntu with wxWidgets/SDL2; launch the GUI and verify input, audio, display and save persistence.
- [ ] Review compatibility results and accept remaining diagnostic limitations.
- [ ] Decide source and branding license/permissions (see [LICENSING.md](LICENSING.md)).
- [x] Review clean source archive for proprietary binaries and generated artifacts.
- [ ] Authorize remote update explicitly, review CI result, and create the desired v0.2 tag and release with [release notes](RELEASE_NOTES_v0.2.md).

This is a local source candidate; GitHub publication and tag creation have not been performed.
