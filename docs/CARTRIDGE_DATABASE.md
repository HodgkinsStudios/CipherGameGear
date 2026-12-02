# Cartridge hardware identification

Automatic is the default. A normalized image's CRC32 and byte count identify known board types; unknown ROMs use ordinary Sega banking. This table selects hardware only, not game-specific emulation behavior. Manual choices remain authoritative until Automatic is explicitly selected. Copier headers are stripped before matching; ZIP extraction follows the same path. CRC32 is a practical catalog key, not cryptographic authenticity.

| CRC32 | Bytes | Board | Catalog entry |
|---|---:|---|---|
| 3d8d0dd6 | 262144 | Sega + 93C46 | World Series Baseball |
| bb38cfd7 | 262144 | Sega + 93C46 | World Series Baseball Rev 1 |
| 578a8a38 | 524288 | Sega + 93C46 | World Series Baseball '95 |
| 4190ad97 | 524288 | Sega + 93C46 | World Series Baseball '95 beta 1994-07-28 |
| 410f1ca0 | 524288 | Sega + 93C46 | World Series Baseball '95 beta 1994-07-09 |
| 6073cd59 | 524288 | Sega + 93C46 | World Series Baseball '95 beta 1994-07-22 |
| 496515a6 | 524288 | Sega + 93C46 | World Series Baseball '95 beta 1994-06-29 |
| 5f7cca5f | 524288 | Sega + 93C46 | World Series Baseball '95 beta 1994-07-19 |
| f1987de6 | 524288 | Sega + 93C46 | World Series Baseball '95 beta 1994-07-29 |
| 36ebcd6d | 262144 | Sega + 93C46 | The Majors Pro Baseball |
| 2da8e943 | 262144 | Sega + 93C46 | Pro Yakyuu GG League |
| 3ace6335 | 262144 | Codemasters | CJ Elephant beta |
| c1756bee | 262144 | Codemasters | Pete Sampras Tennis |
| f7c524f6 | 262144 | Codemasters | Micro Machines |
| 72981057 | 262144 | Codemasters | CJ Elephant Fugitive |
| c21e6cd0 | 262144 | Codemasters | Micro Machines beta |
| 6caa625b | 262144 | Codemasters | Cosmic Spacehead |

References: MAME software-list records at https://data.spludlow.co.uk/mame/software/gamegear/wsb , /wsb1, /wsb95, /majors, /proyakgg; Genesis Plus GX cartridge hardware database https://sources.debian.org/src/genesisplusgx/1.7.4%2Bgit20221128-2/core/cart_hw/sms_cart.c/ (board identity records only). This initial table is deliberately incomplete; future entries need corroborating board evidence. The implementation includes a separate Korean dual-16K board, not a replacement for the existing Korean mapper.

EEPROM beta identity evidence: exact 128-byte windows around the production dump's `LD A,($8000)` access instructions at ROM offsets 0x60763, 0x61823, 0x628e3, 0x65223 (window starts 16 bytes before each instruction) are present in all six local beta images. The production board is independently documented as 93C46. All six prototypes reach the title screen in both BIOS modes with that board manually selected. The core selects the board using only normalized CRC32/length, not runtime heuristics or game-specific execution behavior. No ROM bytes distributed.

## Additional board identities
| CRC32 | Bytes | Board | Catalog entry |
|---|---:|---|---|
| c888222b | 262144 | Codemasters | Fantastic Dizzy (SMS mode) |
| 01a2d595 | 524288 | Korean dual 16 KiB | Street Battle (SMS mode) |
| 9fa727a0 | 524288 | Korean dual 16 KiB | Street Hero prototype 1 (SMS mode) |
| fb481971 | 524288 | Korean dual 16 KiB | Street Hero prototype 2 (SMS mode) |

Board references: Genesis Plus GX database and Korean16K handler (same Debian source link above); Street Hero cartridge mode also catalogued in MAME software lists. The dual mapper supports writes at 4000/8000 and the standard FFFC–FFFF registers; no Codemasters RAM enable. Exact byte identities resolve mislabeled .gg files. All eight board-change configurations reached recognizable titles and gameplay; no ROM modifications.
