# v0.1 Publication Checklist

Use this checklist before creating a GitHub v0.1 tag or release. **Checked** items reflect the existing verified source/evidence; unchecked items are outstanding actions. A prepared workflow is not evidence of its successful first remote run.

## Source and documentation

- [x] Preserve CP20 emulator implementation, standalone C++17 core, ABI v1 and wxWidgets/SDL2 frontend.
- [x] Keep `build.sh` and `build_emulator.sh` with distinct developer/runtime roles.
- [x] Add README with approved logo, build instructions, legal-ROM note and honest limitations.
- [x] Add release notes, changelog, technical docs, issue templates and a proposed Linux CI workflow.
- [x] Exclude build products, ROMs and BIOS assets from source archives.
- [x] Retain automated synthetic regression suite and Code::Blocks projects.

## Verification

- [x] CP20 source integrity verified; fresh GitHub-ready source core, C ABI, dlopen and CP19-focused sanitizer tests passed.
- [ ] Verify `./build_emulator.sh` and `./build.sh` on an actual supported Ubuntu desktop with wxWidgets/SDL2.
- [ ] Launch GUI; test ROM/ZIP picker, BIOS handling, screen, audio, keyboard remap and gamepad plug/unplug.
- [ ] Verify SRAM and 93C46 EEPROM persistence across quit/restart using authorized test software.
- [ ] Check the first GitHub Actions CI run when the repository is published.
- [ ] Decide and record how to label unresolved compatibility issues and screenshots (never infer PASS from a nonblack capture).

## Distribution and publication

- [ ] Select and add a source-code `LICENSE` approved by HodgkinsStudios; decide visual-asset permissions.
- [ ] Confirm no copyrighted commercial ROMs, BIOS images or unauthorized assets are present.
- [ ] Review generated badge and its Sega/Game Gear trademark disclaimer.
- [ ] Create the GitHub repository or update its working tree **only when explicitly authorized**.
- [ ] Create v0.1 tag/release only after the publisher approves the final scope and pending validation disclosures.

**Current disposition:** GitHub-ready source structure and documentation; **desktop release approval is pending**. Hardware accuracy is incomplete by design; see [the audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).
