# v0.3.1 pre-release checklist

- [x] Implement CipherNES-based desktop and persistent preferences.
- [x] Migrate legacy data without overwriting destination files.
- [x] Verify CP001 source and binary checksums; retain historical verification.
- [x] Clean updated-tree native build, 40/40 regression executables passed.
- [x] Full native ASan/UBSan suite, 40/40 passed with leak detection.
- [x] Normal and sanitized Xvfb desktop smoke, native chooser selection/cancel, TAS playback, recording inspection, input and fullscreen passed.
- [x] Actual v0.3 save-state migration and load; external BIOS validation 28/28.
- [x] Confirm original core/API source and executable code section are identical.
- [x] Update README, version, documentation, previews and handoff instructions.
- [x] Prepare locally executable packaging script and manual pre-release CI workflow, build-only by default.
- [ ] Physical target audio, controllers/hotplug, high-DPI display and extended gameplay acceptance; remaining exhaustive UI actions.
- [ ] Repeat full compatibility sweep only if claiming new compatibility totals.
- [ ] Rights-holder license/branding distribution decision.
- [ ] Explicit authorization to push and publish; remote CI and release not yet executed.
