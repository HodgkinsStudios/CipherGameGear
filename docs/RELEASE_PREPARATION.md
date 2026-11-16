# v0.1 Source Preparation and Provenance

**Prepared by:** HodgkinsStudios · **Date:** 15 November 2026  
**Status:** GitHub-ready source candidate; **repository upload/tag not performed**.

## Authoritative lineage

- CP19 authoritative source was independently verified against SHA-256 `105404e5b18d951a46bc071f037ce82fcaa9433d27fe9a49ea082230c3168a45` at [the exact CP19 folder](https://drive.google.com/drive/folders/10-1jSk7xMC1PflTQMmRcIEVlnek4NFcs).
- CP20 cleaned source, audited and verified. CP20 SHA-256: `252795dae8d3895aeb2dce7746f8b355971c2fd69c8505ed137e0298360b32a3` at [the exact CP20 folder](https://drive.google.com/drive/folders/1NBBDXgQ4RlFDeKkc8qJCUaWoannJaW0k).
- This v0.1 GitHub preparation is based **exclusively on verified CP20**, without merging earlier branches or altering emulator implementation under `src/` and `include/`.

## What changed

CP20 removed 256 redundant/obsolete checkpoint-era files while preserving the original compiled system and test sources. The GitHub preparation pass adds the illustrated README, scalable logo assets, public changelog and contribution/security guidance, issue/PR templates, a proposed Linux build workflow, licensing guidance and publication checklist. Existing Makefile targets, Code::Blocks projects and core/frontend source remain intact.

The docs are maintained in `docs/`; test sources remain in `tests/`. No commercial ROM/BIOS, build output, compiled executable or SDK binary is bundled in the **clean full-source archive**. A Linux shared-core SDK may be uploaded separately as a checkpoint artifact.

## Publication guardrails

1. Re-run a clean Linux core build/regression suite from the finalized source and record exact evidence in [VALIDATION.md](VALIDATION.md).
2. Complete the native Ubuntu UI smoke test; a successful headless core build does not establish frontend quality.
3. Have the rights-holder select a source/visual-asset license; **none is silently invented by this preparation pass**.
4. Confirm the first CI run when publishing to GitHub. The YAML included here is proposed and may require environment-specific fixes.
5. Do not call the emulator fully accurate, fully compatible or hardware certified.

Source lineage and future Drive checkpoint rules are recorded in [GOOGLE_DRIVE_CHECKPOINT_RULE.md](GOOGLE_DRIVE_CHECKPOINT_RULE.md).
