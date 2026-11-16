# CipherGameGear — v0.1 GitHub Preparation Handoff

**Scope of this pass:** GitHub-facing README and documentation, logo/icon assets, issue/PR templates and a *proposed* Ubuntu CI workflow. No emulator accuracy, runtime behavior, public C ABI v1 or wxWidgets/SDL2 frontend changes.

## Authoritative lineage

- CP19 is the original verified VDP raster checkpoint.
- CP20 is the latest independently verified source baseline used for the v0.1 preparation: [CP20 Drive folder](https://drive.google.com/drive/folders/1NBBDXgQ4RlFDeKkc8qJCUaWoannJaW0k); source SHA-256 `252795dae8d3895aeb2dce7746f8b355971c2fd69c8505ed137e0298360b32a3`.
- This GitHub-ready packaging pass preserves the 29 implementation/header files exactly as CP20. The **external CP21 handoff and SHA-256 manifest**, once uploaded and independently read back, identify the next authoritative full-source archive. Do not guess its hash from this document.

## Preserved system and validation

`libCipherGameGearCore.so` with C ABI v1, wxWidgets/SDL2 frontend source, Sega/Codemasters/Korean/93C46 EEPROM mappers, ZIP ROM loading, persistence, experimental link and all core tests. Fresh build and CP02–CP19 regressions plus CP19 ASan/UBSan **PASS**. See [Validation](VALIDATION.md) and [Accuracy Audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) for precise limits.

## Release blockers and next authorized work

- Native wxWidgets/SDL2 desktop compilation and manual test on Ubuntu remains outstanding.
- Code/visual asset license must be selected by rights-holder; no license is invented.
- Real-hardware accuracy and game compatibility are **not certified**; *Monster Truck Wars* black-screen case persists.
- No online GitHub changes, tag or release were performed during this preparation.

**Permanent rule:** Continue exclusively from the latest independently verified Drive checkpoint, preserve architecture, maintain `docs/GOOGLE_DRIVE_CHECKPOINT_RULE.md`, split archives over 50,000,000 bytes and verify Drive readback. Never include commercial ROMs/BIOS images.
