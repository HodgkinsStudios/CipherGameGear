# Source, branding and third-party rights

**Action needed before public release:** HodgkinsStudios has not specified an open-source or proprietary redistribution license for CipherGameGear. This repository preparation package **does not grant a license by implication**. Choose a source-code license and add its complete `LICENSE` file before publishing or inviting external contributions. Do not insert an arbitrary license without the rights-holder's approval.

The C++17 source is separate from the proprietary game and firmware images it may load. No commercial Sega Game Gear ROMs or BIOS images are distributed here; users are responsible for obtaining files lawfully.

The badge in `assets/branding/` is a project-created unofficial illustration and includes Sega/Game Gear names and visual identifiers. It is **not** an official Sega product or endorsement. Sega and Game Gear trademarks remain with their respective owners. Decide whether the badge should be distributed under the same license as the code or under a separate visual-asset permission before publication.

Third-party build/runtime requirements include GTK3, SDL2 and zlib, each under its own license. This document is a publication checklist, not legal advice.

## Imported UI provenance

The v0.3 frontend ports the supplied CipherSMS source (MIT, Copyright 2026 Jacob Hodgkins), itself using CipherNES Ubuntu desktop primitives (MIT). Both notices are retained in `third_party/ciphersms_ui/`. The imported code remains under its applicable MIT terms; this does not designate a license for the original CipherGameGear core. Game Genie/PAR formats follow the supplied CipherSMS implementation and its SMS Power! technical references.

The v0.3.1 frontend additionally adapts `DesktopStyle.h` from the supplied CipherNES v1.3 source. The existing `third_party/ciphersms_ui/CipherNES-LICENSE` exactly matches the supplied MIT notice. Optional Cairo runtime text rendering uses the installed library.
