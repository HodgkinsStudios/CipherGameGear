# Google Drive Development Checkpoint Rules

**Project:** HodgkinsStudios CipherGameGear  
**Permanent root:** https://drive.google.com/drive/folders/1TFcSsv3EBw98kvj-l4sFk9PbH3eWIBDA

1. Continue only from the latest **SHA-256-verified authoritative full-source archive**. Verify ZIP CRC and all `SOURCE_SHA256SUMS.txt` entries before modifying source. Never substitute or mix earlier checkpoints.
2. On completion of an authorized development/release-preparation pass, create a new, timestamped **CP###** folder under the Drive root using **America/Toronto** local time.
3. Include a clean, buildable C++17 full-source ZIP preserving the shared core, ABI v1, existing wxWidgets/SDL2 frontend, Code::Blocks projects, tests, scripts, project documents and current branding. Package a built Linux core SDK and test evidence separately when available.
4. Store independent SHA-256 hashes of all archives in a **sibling external manifest**; include handoff/verification notes and a continuation prompt with exact folder/archive/hash details. Do not embed an archive's own hash within itself.
5. Split any archive **larger than 50,000,000 bytes** into parts **no greater than 50,000,000 bytes**. Include per-part and reconstructed-archive hashes plus exact reassembly instructions.
6. Read back the uploaded files, recompute hashes and ZIP CRCs, verify internal source manifest and only then declare the Drive checkpoint verified. A successful upload alone is not verification.
7. Never distribute commercial ROMs or BIOS images in checkpoints; do not change online GitHub files or publish a release without explicit authorization.
8. Each future handoff must carry forward this rule, include known defects/test coverage and identify the **single authoritative** next baseline. Report upload/readback failure instead of implying success.

**Last previously verified checkpoint before this preparation:** [CP20 — v0.1 cleanup/audit](https://drive.google.com/drive/folders/1NBBDXgQ4RlFDeKkc8qJCUaWoannJaW0k), archive `CipherGameGear_CP20_FULL_SOURCE.zip`, SHA-256 `252795dae8d3895aeb2dce7746f8b355971c2fd69c8505ed137e0298360b32a3`. Any subsequent CP21 checkpoint must be verified before being described as authoritative.
