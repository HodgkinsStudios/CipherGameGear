# CipherGameGear — Game compatibility

[Documentation index](README.md) · [Project README](../README.md)

**Validation date:** December 2, 2026  
**Scope:** 540 exact cartridge images, each tested with and without the supplied Majesco Game Gear BIOS. Revisions, prototypes, demos and unlicensed images are included individually. This is a title/menu/equivalent boot assessment, not full-gameplay certification.

The collection is not exhaustive. The combined denominator counts ROM/BIOS configurations, not unique games. These results apply to v0.2; the full collection has not been retested for v0.3.1.

## Summary

| Result | Without BIOS (540) | With BIOS (540) | Total (1,080) |
|---|---:|---:|---:|
| PASS (fresh) | 537 | 535 | 1072 |
| PASS (historical) | 0 | 0 | 0 |
| EXPECTED BIOS REJECTION | 0 | 3 | 3 |
| PROTOTYPE RAM DEPENDENCY | 1 | 0 | 1 |
| UNRESOLVED — CORRUPTION | 1 | 0 | 1 |
| UNRESOLVED — STUCK | 0 | 1 | 1 |
| UNRESOLVED — LOGO LOOP | 1 | 1 | 2 |
| EXECUTION ISSUE | 0 | 0 | 0 |

**1,072/1,080 (99.26%)** configurations reached a title, menu or gameplay-equivalent screen in the fresh v0.2 review. Of these, 312 were directly visually reviewed on this release and 760 were reconfirmed by exact RGB SHA-256 matches to previously reviewed positive captures of the same ROM and BIOS mode. No positive result relies solely on historical evidence. No failures are excluded from the denominator.

| Fresh release sweep measurement | Result |
|---|---:|
| Completed independent 900-frame runs | 1,080/1,080 |
| Fresh initial sample records (240, 420, 600, 780, 900) | 5,400 |
| 900-frame RGB hashes matching prior full survey | 1,080/1,080 |
| 900-frame CPU PC values matching prior full survey | 1,080/1,080 |
| Configurations with additional targeted capture runs | 667 |
| Total fresh capture records, including follow-ups | 8,224 |
| Reported execution errors or unsupported opcode cases | 0 |

## Status legend and evidence rules

- **PASS (fresh):** A new release capture directly reviewed as a recognizable title screen, menu, attract/gameplay or equivalent, or an exact RGB SHA-256 match to such a previously visually reviewed capture for the same ROM and BIOS mode. A game-specific logo may be a title milestone; a generic publisher/licensing splash is not.
- **PASS (historical):** A prior title/equivalent pass with matching fresh 900-frame CPU PC and RGB framebuffer hash; no new positive title capture was independently confirmed. This is not a fresh title-screen pass.
- **EXPECTED BIOS REJECTION:** Actual Majesco firmware rejects a missing signature; counted as an unsuccessful raw boot configuration, not treated as an emulator defect.
- **PROTOTYPE RAM DEPENDENCY:** The prototype calls uninitialized work RAM and depends on firmware residue to return into cartridge code.
- **UNRESOLVED:** The prototype did not demonstrate a successful boot; the evidence does not prove a defective dump or rule out every emulator issue.
- **UNCONFIRMED:** Neither a fresh positive grade nor a supported historical confirmation; not a pass.
- **EXECUTION ISSUE:** A load/run error or reported unsupported opcode.

## Test method

Every cartridge was extracted from its individual archive and loaded through the ordinary file API with its original extension. Each mode starts in a new core instance, without imported persistent saves, using automatic board selection. For BIOS-enabled runs the exact 1,024-byte image was loaded through the public BIOS API. The initial 900-frame pass used no controller input. Targeted follow-ups used either no input or ordinary button pulses after frame 900 (Start only for native mode); input profile and evidence frames are recorded in the CSV. A frame count is an emulated time window, not wall time. The source runtime is unchanged from the verified development baseline; the 900-frame comparison is against its earlier complete extended-mode survey. A nonblack frame, a CPU PC sample or a successful frame advance alone does not establish a title pass.

- ROM pack SHA-256: `e6f2c32e85f06e0a1551ee1aa30373a0d79fd6abd0cf4ce747b4f94af980049d`
- Majesco BIOS SHA-256: `8c8a21335038285cfa03dc076100c1f0bfadf3e4ff70796f11f3dfaaab60eee2`
- ROM hashes below identify the exact extracted bytes (not the enclosing ZIP, nor a header-normalized cartridge). All 540 image SHA-256 values are unique. The companion CSV includes SHA-1, CRC32, byte count, fresh 900-frame comparison, proof frame/RGB hash, historical grade and status notes for both modes.
- No ROMs, BIOS images, game screenshots, raw sweep logs or test-run tooling are included.

## Known prototype/demo exceptions

| ROM | Without BIOS | With BIOS | Assessment |
|---|---|---|---|
| Ax Battler - A Legend of Golden Axe (USA, Europe, Brazil) (Beta) (1991-08-10).gg | PASS (fresh) | EXPECTED BIOS REJECTION | Majesco firmware rejects missing TMR SEGA signature; PC 00A6. |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-13).gg | UNRESOLVED — LOGO LOOP | UNRESOLVED — LOGO LOOP | August 13 prototype looped during previous extended tests. |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-21).gg | PROTOTYPE RAM DEPENDENCY | PASS (fresh) | Prototype calls uninitialized RAM at entry; boots with residual real-BIOS memory. No firmware residue is injected. |
| David Robinson's Supreme Court (USA) (Auto Demo).gg | PASS (fresh) | EXPECTED BIOS REJECTION | Majesco firmware rejects missing TMR SEGA signature; PC 00A6. |
| Ecco the Dolphin (USA, Europe, Brazil) (Beta 1) (1993-06-14).gg | PASS (fresh) | EXPECTED BIOS REJECTION | Majesco firmware rejects missing TMR SEGA signature; PC 00A6. |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-27).gg | UNRESOLVED — CORRUPTION | UNRESOLVED — STUCK | April 27 prototype produced corrupted output in previous extended and reference tests. |

Three firmware rejections were traced to the supplied firmware’s three header checks and permanent rejection loop. The Chicago prototype’s RAM dependence was isolated by development-only ablations, without altering the production emulator or ROM. Sonic Spinball and Berenstain Bears prototype failures were also observed in independent BIOS-less reference-emulator testing; the reference BIOS path was unreliable on some retail controls. Physical hardware behavior is not fully established.

## Complete compatibility table — all 540 ROM images

Sorted by extracted ROM name. Both statuses are independently graded. For machine-readable data, see [COMPATIBILITY.csv](COMPATIBILITY.csv).

| ROM image | SHA-256 (exact bytes) | Without BIOS | With BIOS |
|---|---|---|---|
| 5 in One FunPak (USA).gg | `342c93b229ac6b052830df66e2cb02b673cbe7d398b2f90e4ccefbb954741330` | PASS (fresh) | PASS (fresh) |
| Addams Family, The (World).gg | `bdd41313fdf2095ecbdbbf09c6d144634f860567cc0fd1d761acee13db75d665` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe) (Beta) (1995-04-27).gg | `949a1be7838742f51f69652a86909602458f1f2842bf0c7c877ddcb0d1cbb111` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe) (Beta) (1995-04-29).gg | `c746bde2975bde1f6e5c8207f231d03001956c758451190e13dbca85b945a51a` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe) (Beta) (1995-04-30).gg | `1e67246151d273f4204dbaa2fd4451283b17933998fbfa5e7bee1713868fa398` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe) (Beta) (1995-05-02).gg | `f494c2dbaa52814f4cd56df8b033b9cc80ec1d978829058325e83bde506c215e` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe) (Beta) (1995-05-04).gg | `31334d0291b9645e1b2164f2afcb7c602a710c9b70ef36b9ed36c0029ee87f9c` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe) (Beta) (1995-05-06) (Alt 1).gg | `f76fa5416dd12133688ea5eb94e48648be3bc67b2349d90ad9e249fa9e6ab3d6` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe) (Beta) (1995-05-06).gg | `40499c2babfa063deec617517321f44ecb784d75e9c22a3363922128369c41a2` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe) (Beta) (1995-05-07).gg | `331d7ea6959489d4485c348e1d84663f47c5272558ef03fe393cf7974a5c022d` | PASS (fresh) | PASS (fresh) |
| Adventures of Batman & Robin, The (USA, Europe).gg | `abd41b344ebe67717b912cd81df08b26d0e5d9f9a5b48531330f2bdd1ab94e60` | PASS (fresh) | PASS (fresh) |
| Aerial Assault (World) (Rev 1).gg | `81529fad238581184ae94f2ec1fa4a3c77cd232b679555f9742f05b5a3862fe4` | PASS (fresh) | PASS (fresh) |
| Aerial Assault (World).gg | `e81f63b81596d539d3f601a4796bec238a5788a843f7caba96c4db81d9c2cd73` | PASS (fresh) | PASS (fresh) |
| Aladdin (USA, Europe, Brazil) (Beta) (1993-12-28).gg | `b35b3137c84970ce903ee8c40d119a5b0d4885d6c03c300d9df5f57dfe549532` | PASS (fresh) | PASS (fresh) |
| Aladdin (USA, Europe, Brazil) (Beta) (1994-01-11).gg | `68973bec2f20d762eda3585b82621e76cd4865de31b371a081c8c12ea57684c4` | PASS (fresh) | PASS (fresh) |
| Aladdin (USA, Europe, Brazil) (Beta) (1994-01-13).gg | `b265fcde6dc23316be91473999378b26a3b98287cb0e4b795b26dd4f69b4f672` | PASS (fresh) | PASS (fresh) |
| Aladdin (USA, Europe, Brazil).gg | `367cc8991f473f0ada616f5e3732a9c3d5efbdbc14582f62a2f9c97384dd61e4` | PASS (fresh) | PASS (fresh) |
| Alien 3 (USA, Europe).gg | `464b0ae0a48d149bcf84194fb5128bda62db5a655749a3e035840e39fbd1732a` | PASS (fresh) | PASS (fresh) |
| Andre Agassi Tennis (USA) (Beta).gg | `d331961343bae9414406fddb7fefc9853749b2688d7217756feb91e335f8e5d0` | PASS (fresh) | PASS (fresh) |
| Andre Agassi Tennis (USA).gg | `d100b3f6b5a1bc66e84fd7b51811289c202c026fd21e4d3e024508921f627cf4` | PASS (fresh) | PASS (fresh) |
| Arcade Classics (USA).gg | `4eb032d05784390d8873d446212020ada837c46d68a1bbfff0bf4ee91ae22522` | PASS (fresh) | PASS (fresh) |
| Arch Rivals - The Arcade Game (USA).gg | `194ae1af3d8e4c3812046e42ac0d9056aecff9846d58eac52f8d62802abe2ff4` | PASS (fresh) | PASS (fresh) |
| Arena - Maze of Death ~ Arena (USA, Europe).gg | `a00c0066243c290d95b74b5dc4cc08724cb233bc775ca48f614738e2ed8be95f` | PASS (fresh) | PASS (fresh) |
| Ariel the Little Mermaid (USA, Europe, Brazil).gg | `1a4f8d7b649020987072cf02fda184287679ef905899d11f060e8685a76aa216` | PASS (fresh) | PASS (fresh) |
| Asterix and the Great Rescue (USA) (Beta) (1994-02-22).gg | `b5d32fe05324fc84ec18c219e411a1ba707f53240205f182c27d72894fd4bc06` | PASS (fresh) | PASS (fresh) |
| Asterix and the Great Rescue (USA) (Beta) (1994-03-03).gg | `98ff65deb2a14aff2eb5dd98505b9406108afbda2a062fd0184aa1da071d77f8` | PASS (fresh) | PASS (fresh) |
| Asterix and the Great Rescue (USA) (Beta) (1994-03-15).gg | `73891f21fdd4b7acdc1e58063fe689ac33b2c64e7a5b679050fa4156f9ff129c` | PASS (fresh) | PASS (fresh) |
| Asterix and the Great Rescue (USA) (En,Fr,De,Es,It) (Beta) (1994-01-25).gg | `0cd703babd699cbddddab6fc61b601bcb3c86f0f5a628642084e1505c9d8d890` | PASS (fresh) | PASS (fresh) |
| Asterix and the Great Rescue (USA) (En,Fr,De,Es,It) (Beta) (1994-02-16).gg | `999be2f72a14dc8e559f0af3e8f4faadaf54b0db7de16e391af0a90944150923` | PASS (fresh) | PASS (fresh) |
| Asterix and the Great Rescue (USA, Brazil).gg | `91b4ea618bd8fa758cbd2a2d5b0f47d571756220771f46f6b3b10eace8ab8adb` | PASS (fresh) | PASS (fresh) |
| Ax Battler - A Legend of Golden Axe (USA, Europe, Brazil) (Beta) (1991-08-10).gg | `ba218435e12f508bec780862193c9894eab4e20b42e0f1e04a74ae133182881b` | PASS (fresh) | EXPECTED BIOS REJECTION |
| Ax Battler - A Legend of Golden Axe ~ Golden Axe (USA, Europe, Brazil).gg | `3786c8b584f1db4ed598bbf91614ae462e64bdbdb45a2b4d4ab3748683b9ef53` | PASS (fresh) | PASS (fresh) |
| Ayrton Senna's Super Monaco GP II (USA, Europe, Brazil) (Beta).gg | `16e0af59e5d35104ef6666e5f404f2c19c764fc36df6a87762f4a74e60e9b369` | PASS (fresh) | PASS (fresh) |
| Ayrton Senna's Super Monaco GP II (USA, Europe, Brazil).gg | `65203b3673d6c26166cbfe5d1148df812b1f9a57f7a4cb12e165a85fa7309758` | PASS (fresh) | PASS (fresh) |
| Baku Baku (USA).gg | `d5d08aecf88d14bf95048c6ecd00985a5f1b40c9d981250297036fe1af633767` | PASS (fresh) | PASS (fresh) |
| Barbie Super Model (USA) (Proto).gg | `1e38a631ea57bc007c76d16544facc4aec7706fad7a10ddd0a6c9d94e05ec980` | PASS (fresh) | PASS (fresh) |
| Bare Knuckle II ~ Streets of Rage 2 ~ Streets of Rage II (World).gg | `43d27a0d5f823c0fc7390d5c18205a2f73add2645a482bc8fd6d495af503be1c` | PASS (fresh) | PASS (fresh) |
| Bare Knuckle ~ Streets of Rage (World).gg | `10e871fc673f4f54b53fd17d3f1117e68cdf5de41a5041aa474bacbe96686f79` | PASS (fresh) | PASS (fresh) |
| Batman Forever (World).gg | `f44d7181b86cff4f4b36087c75221d4989a1273fd44561f3631ae924707f99d7` | PASS (fresh) | PASS (fresh) |
| Batman Returns (World).gg | `81ca0bbb16d29aaf703fe7c152f9a04c7625966c9fde8ef4d543512705dbe0d3` | PASS (fresh) | PASS (fresh) |
| Batter Up (USA).gg | `1bd2dc06e59769951290ace5410ff67b9428fe4c7fc46fc2d359bfca9bd2d761` | PASS (fresh) | PASS (fresh) |
| Battleship - The Classic Naval Combat Game (USA).gg | `3698b2bfaaa9e7522e62892e84072e61a7b87504ca1f014fc9cf8ab67bda02f1` | PASS (fresh) | PASS (fresh) |
| Battletoads (USA).gg | `69bf24c680e1cd8c3efd2c02a08bc6a2d7b7e041bed4a4b0a0f6bab855fff793` | PASS (fresh) | PASS (fresh) |
| Beavis and Butt-Head (USA, Europe) (Beta).gg | `27c0b6aec0756a09f06a68e9167d86187ce6caa516371535f30bb969ab3dbeb3` | PASS (fresh) | PASS (fresh) |
| Beavis and Butt-Head (USA, Europe).gg | `cf20d35580a175c2ad9522eb5475e938280e8d3b6bdc5cea8c0bcaacfd97ee0a` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-06-28).gg | `2b931dc1c74f11b1e053c6600604af70aad10c26cd56a740602605a47b639862` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-07-15).gg | `4bc0a1b5c60a8444f058773b70ed884589b36f3a191b3a3d717955f5027b6f1b` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-07-21).gg | `a5054f6d7f3cbeab4ded09966879820b4d8d6b763473500938a238383b108578` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-07-22).gg | `30ccff1e0ec10964d00dd6c300961d9945d6709f93e039c58016aecc02a5c753` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-07-27).gg | `4487b6032fcf49e34f77d4c22dc8d8fd434cd8ad4bf8ebdbf2a10c5bbf643821` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-01).gg | `7096609c09f77d6c226ab99a2bd36ba2fa468c6c084035c4e55757786d328143` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-11) (Alt 1).gg | `be5c11a8176b4e68c95952eea8f4fcbc4cd859ad1099a12eba3f1f7c61482474` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-11).gg | `cce1a314f18eb923771ef2b57f91e72b8e000386ea35e942b4d4e53c0d2e444d` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-12).gg | `171b7830f6847863e1d609e956eb43951a2acc83b43bb72adca6293e98147ad0` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-13).gg | `6b6366dc6cdc3c940f6ee1cd1ca08def81c3b6baaad062e51fcb04a5d0fc3ba3` | UNRESOLVED — LOGO LOOP | UNRESOLVED — LOGO LOOP |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-14).gg | `95e5e01806a84fc07b89b587717265c50fd0e4b30b245a68900def5d9860ab8d` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-19).gg | `fd385ca69abd14933059c2ffcb771865121ab809eca0cf8aeea84d77685dc9a9` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-20).gg | `afca67bd8c40c2de24b52cdbc6848bbcb0469a4b2aeca439d64f17697ff9abdc` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-24).gg | `d8a2fffe43ab69854c00a49a30fb5d5721d1accb070706657151dc88e011c231` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-25).gg | `21a345269e7ccde2ffc7ee779e548f90deed97d9da4f7a987a31d9ba990b1959` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-26) (Alt 1).gg | `cf9f0550507a64a89972ddb4d5e2ad34db2b1bd819ee32118558ba1ebb950879` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA) (Beta) (1994-08-26).gg | `c56396a4455008e13d5c9667bd3e905dad2a5851a3d7a1efa721ea6f06187cb8` | PASS (fresh) | PASS (fresh) |
| Berenstain Bears' Camping Adventure, The (USA).gg | `fccd8b8fb5a410c5c3a905e4e4eae66dcefe911c79b59fc6f4b3cf44f759db92` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-10-31).gg | `c722ac732dd80e48e92ab55f399dbce20c3d90e503539c0f80a8b3810e1c8990` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-11-15).gg | `4cf6755df27ee7279a1a4d4bff226753986c093f25927a7b9041b9a101c8b7cd` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-11-21).gg | `2c9491dd10d074fa47c69cf234192d50e46f391a6b0c0743de31b4146660de3a` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-11-23).gg | `b3279e963596b6e5b8f9d24b5455ddec728261675c9d76ad0b255194c3d5bd7f` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-11-26).gg | `2016e490d19b340a8b8545d6cef9b88dc0e1fa51808d7bb8782a651d889ddbf0` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-11-29).gg | `4b364a3439844a2ed96a06e5d8c2173bbd5e2e97ba7c2968156dd99a9ee0e089` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-12-03).gg | `5b7caf5ef3af4c88570ebeaa0afe9d5c28ee44e0cb62eac9540dd2ea0a04fa80` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-12-05).gg | `268d9953739d1e89b2543736c6ad61d26edf98e69616e026b3700ae24d1c5e00` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-12-07).gg | `2fe51f72ce72314dd1233f9d7ec901bc46803e16cd8373a86acb80d18371c3c5` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-12-08) (Alt 1).gg | `abd81a1ad38f009dcdb7ef8a729139f9b8b3a95c355cbed45c2bb71aef3b5e58` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-12-08).gg | `eb74d718248d643313263f0b58f3e8f276474fc4076d98d578460db6d25a897f` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-12-11).gg | `1572e7528e159a1594ffc1f0fd8fae3fcf23f6142b35558e74f54654156f4657` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe) (Beta) (1994-12-12).gg | `56f9e05ab47a397e61154a625afa02be71ec1b88a14bd20795e68fc528f7e1b9` | PASS (fresh) | PASS (fresh) |
| Bonkers Wax Up! (USA, Europe).gg | `3d9b8b73d11061679843ddecdeb91b306bec762e4efed07ce49b6421cfae88c6` | PASS (fresh) | PASS (fresh) |
| Bram Stoker's Dracula (USA).gg | `5c42268e035eb8f7b348ae98b09fdd5ae0313b8bd3c3cf883848e5e8bf73482f` | PASS (fresh) | PASS (fresh) |
| Bubble Bobble (USA) (Beta).gg | `2998eba6ceb816288c0de5eef2f9b1797a99a11f9e0b35fe5a06047ad19e4bae` | PASS (fresh) | PASS (fresh) |
| Bubble Bobble (USA).gg | `faebc43b4219c14f34cbbd585f567e4b0e506fb43f2632117c2657e31741c77f` | PASS (fresh) | PASS (fresh) |
| Bugs Bunny in Double Trouble (USA, Europe).gg | `6a350d69fdd37121ff2e7a670a1cd67437ea4a26927f34ec60433b708ca65ee0` | PASS (fresh) | PASS (fresh) |
| Bust-A-Move (USA).gg | `873ec1b69159ac390fec4a15c454184e95db719202a330682f62b897b3f0dfcd` | PASS (fresh) | PASS (fresh) |
| Caesars Palace (USA).gg | `3c9443b882f24343b63cf474c7917b7815a4b5998a4ec46dec6f591e62648635` | PASS (fresh) | PASS (fresh) |
| Captain America and the Avengers (USA).gg | `cd23081e3742aa52a58d802368e2dec7beb0e324cffcc8dc02f22d49d6f74111` | PASS (fresh) | PASS (fresh) |
| Casino FunPak (USA).gg | `29a71fbb3fa4a03e17e5cdb17314bf7561fbf14cb3ce54441a43fdd5b18fc9ff` | PASS (fresh) | PASS (fresh) |
| Castle of Illusion Starring Mickey Mouse (USA, Europe, Brazil).sms | `068fc6eaf728b3cd17c6fc5320c955deb0cd3b36343810470fe30c5a3661d0d3` | PASS (fresh) | PASS (fresh) |
| Cave Dude (USA) (Proto).sms | `c5cbc7cd1f9ae81186142d978ceb21f60e0a7a60c4c497f1ee3b37b201546969` | PASS (fresh) | PASS (fresh) |
| Chakan (USA, Europe).gg | `685438bdec9594c2a26b763a2feed8b18d112b02c6fef2047257c5d7bff7d66c` | PASS (fresh) | PASS (fresh) |
| Chase H.Q. (USA).gg | `a77e272804f4c77272cbc912bf19c10dd033af61b742a258b9d7cb39b15bbd68` | PASS (fresh) | PASS (fresh) |
| Cheese Cat-Astrophe Starring Speedy Gonzales (USA, Europe, Brazil) (En,Fr,De,Es).gg | `907e1916b25bb323bfcb549e3637b85572ea05a7e68bf0fe252487dce32b8a3d` | PASS (fresh) | PASS (fresh) |
| Chessmaster, The (USA, Europe, Brazil).gg | `1a28ac881863b5aa3d5e4efbe26162b3f0354a70fae34f51b9de097230a751ea` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-05-05).gg | `8daea06d264cc8a13c76896c011272bd288e56e381c314e4ee2d49a5d3bc0bae` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-01).gg | `87e5b35d0065d386c9ac7c486e7af0be0655edd0fd274bbe0b8eae4e6f2a7304` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-05).gg | `73af6b665216ddaab316ba242443551c3f6d634069ae4bfbe290bec18e3466e3` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-07).gg | `e9863907c393503bf209a5074eaf57393e45bb89490551955867a4cf2900c60f` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-08).gg | `53c9d3de57c44f54d18fe4cbc9074b64e2a53da10ff71000483468371c89d34a` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-12).gg | `784c727d301b1e65dfe4082458fab8bcee30d4be4ab1a8a9f13b9d9f552643f4` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-14).gg | `be5abb14b1e031027d69f86c84991fdb5edc1a620ffc54a6c4c678051121feb0` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-19).gg | `63318eb0f246112037d372ba62a82b45b60db8272b88aea86ed538e76a5121fa` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-20).gg | `f88afe5fb78c43f92dca9d73a73f84886ed7ac43177928deb32bf6661fcfb9a3` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-22).gg | `9896e851e4e3bc07fb8045b8738b4dcdaffa73d5b4248b0f7383690fcc9f31d5` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-26).gg | `dbd162ae75843d950127d5d290e78e73597eecec2c501fdf7f06139ad0f519fc` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-28).gg | `f42f3f825536c4429274b21f7038c983073105e04b3f7d2ded5d253772c48bc2` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-29) (Alt 1).gg | `401f5ba638c64b68bc85421f593514921bc418e57320ae7b1bac949eab9879fe` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-29).gg | `0d37d2eda663045c9c4d70018419ec44245be57997bc9dc1682d89252ab43622` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-06-30).gg | `fa1db2ad5a29ed64a940565b3c5281acfc309469d2b18e35396affc53e9c8353` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-03).gg | `934f81016b45f3b11ef45658a20c5046c71775e28e0e78f5c9387d8628f55b4c` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-05).gg | `733e52bd666c349c5ef621b25a255307b5cb60d5360f34efb9584fd0d1631dc7` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-06).gg | `b4ab09cd8a72a3be7cb06e79cd84f365fde4af13722bfb32d4bb315361ed5da2` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-10).gg | `fa57b9bb67dedf32608322e936d2f44b93d39fab1610e612210d3b730f7d2f85` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-11).gg | `393d85b28c6b709fb4ea3cfef8e4303ea5052b06c4b80c7ddf8c156680248dc7` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-19).gg | `1140dda95a78024902eaed1600bcef2afa0f6152c34a8af804f68cac36c25ad2` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-20).gg | `e97241cf8194dc49b718e8afa9209916559106af23324e7ac81de1af1a2c0a7f` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-21) (Alt 1).gg | `4c9d7b857940a033e5a7b29a9bfc4bd565d64b39d7317d380d16695c4486c26c` | PASS (fresh) | PASS (fresh) |
| Chicago Syndicate (USA, Brazil) (Beta) (1995-07-21).gg | `09d101ec353df49f5a7fcadd3753b69fa74266bd52caec400fb08d2818e225d5` | PROTOTYPE RAM DEPENDENCY | PASS (fresh) |
| Chicago Syndicate (USA, Brazil).gg | `72c03baa14e3883dda7c471f77c6b9f125b8045f44effd79968cdc46d64b5579` | PASS (fresh) | PASS (fresh) |
| Choplifter III (USA).gg | `8d26b6d2e4e50d539875da5b7ca70b2c54f441378d13b8be29f8a6bcfc28a028` | PASS (fresh) | PASS (fresh) |
| Chuck Rock (World) (Beta).gg | `4393b752d5d9ae31a1dc2ffde533b2dcfa76c2118685beac7a49bfeaca5e91bf` | PASS (fresh) | PASS (fresh) |
| Chuck Rock (World).gg | `696849b3f726cbe892d7667da3f2a206ccc9a72834182be5a28c0b73c54e605a` | PASS (fresh) | PASS (fresh) |
| Chuck Rock II - Son of Chuck (USA).gg | `a5473fd959db8661b1f34c56af1fe91e7ed5d2bfddf6a0314fa3193a58266ccc` | PASS (fresh) | PASS (fresh) |
| CJ Elephant Fugitive (USA, Europe) (Beta) (1993-10-22).gg | `46d5a12021acc5c2d0bb2b3e2d1865b720ecfabc68ee3e77903d232700b68074` | PASS (fresh) | PASS (fresh) |
| CJ Elephant Fugitive (USA, Europe).gg | `bab8896529fdbab1d85c16048582e3639e2f85e12875862ce76e7f862706a52d` | PASS (fresh) | PASS (fresh) |
| Cliffhanger (USA).gg | `65706b3922a2d7730a97dec92121e65e3a4bbff6ce398146df71a175bee015c0` | PASS (fresh) | PASS (fresh) |
| Clutch Hitter (USA).gg | `3a0e6a202c0777c243bd53a3a69574b74f0199472463549d393a23a3d3679db8` | PASS (fresh) | PASS (fresh) |
| Columns (USA, Europe, Brazil) (Rev 2).gg | `2dbd96297a236b71de53ad49bf36e108264cc8ab686f31fc7abb6f74a2b82cc1` | PASS (fresh) | PASS (fresh) |
| Cool Spot (USA).gg | `bb4867530681fb025390d02098970098739de239d002158c28f6f60cc5f71217` | PASS (fresh) | PASS (fresh) |
| Cosmic Spacehead (USA, Europe).gg | `d5f16bf7a21fb6a6c1ebd6196aa6c1327275940613e877ccb4c1366eab66481e` | PASS (fresh) | PASS (fresh) |
| Crystal Warriors (USA, Europe).gg | `f51415105c68d6fc9b2ea43a0bf31ac86cd79051e837d9f9b8d1044261e1b857` | PASS (fresh) | PASS (fresh) |
| CutThroat Island (USA) (Beta).gg | `ca3dc277fb12feb49c44e56911b3d112553d1a3278d82d7b90f6e061bd4bde02` | PASS (fresh) | PASS (fresh) |
| CutThroat Island (USA).gg | `7bf0078a2d5fd8871c23d758d0d589f0fc550bd731f8fe40e88b32e4321ab607` | PASS (fresh) | PASS (fresh) |
| David Robinson's Supreme Court (USA) (Auto Demo).gg | `4b1ad1f3e8d4b67822b6e21f078b8612bcd0531ef7c83a722072c2682189ab00` | PASS (fresh) | EXPECTED BIOS REJECTION |
| Deep Duck Trouble Starring Donald Duck (USA, Europe).gg | `485c2fd67392f440fe0eb50729ed3d4c5c978c76bbbf40c314fbf9c0e8517b8e` | PASS (fresh) | PASS (fresh) |
| Defenders of Oasis (USA, Europe) (Beta).gg | `5314d62ac9d998c836096e75c752da7b64957d4b8efc37bef2c6164e9508e582` | PASS (fresh) | PASS (fresh) |
| Defenders of Oasis (USA, Europe).gg | `1f43d100ce2d9a7fa2cd9598e6cc1bb022b8ff887e77903de63591534d614d03` | PASS (fresh) | PASS (fresh) |
| Desert Speedtrap Starring Road Runner and Wile E. Coyote (USA, Brazil).gg | `9291ce01723f4383fce7e608533e307102f816b19cbdf28635dc54e04023b2b8` | PASS (fresh) | PASS (fresh) |
| Desert Strike - Return to the Gulf (USA).gg | `a16eb1789c3bcb61468bbcb459239bf64d26dd1edac391293a989a9bdce61e77` | PASS (fresh) | PASS (fresh) |
| Devilish (USA).gg | `1e80a211b30f050c60f381576b98a852032f21bb87011e4a769742ec9f4747ff` | PASS (fresh) | PASS (fresh) |
| Donald no Magical World (Japan) (En,Ja).gg | `849238c95be42519154889e21c3dbdbb815ae013c07f54d504129421288c3cb0` | PASS (fresh) | PASS (fresh) |
| Double Dragon (USA, Europe) (Beta).gg | `969e028af11b954d119a9bcbc3e14881525d7e4c1c4b2f5a63148baf6ee588d0` | PASS (fresh) | PASS (fresh) |
| Double Dragon (USA, Europe).gg | `72a40098ff09d023169b7e966482be0883ce603ffa75b24d78653a2461be4f6f` | PASS (fresh) | PASS (fresh) |
| Dr. Robotnik's Mean Bean Machine (USA, Europe).gg | `1faa4f192d7995627265feb66faa82fefe5efc2593d29f08f485d46b163eab1f` | PASS (fresh) | PASS (fresh) |
| Dragon - The Bruce Lee Story (USA).gg | `4286fb6f514af4e83df559e41762bcb46eeed4d4ee00985bf88bac71316101bc` | PASS (fresh) | PASS (fresh) |
| Dragon Crystal (USA, Europe).gg | `751837c798a7381b271c175ebac5aa4100cf578e16769904382c0e23221579d7` | PASS (fresh) | PASS (fresh) |
| Dynamite Headdy (USA, Europe) (Beta) (1994-06-15).gg | `64549d4dd643ad9d3256b91f744e7e87fdee113c0226a41b43ce85f0d3b6927f` | PASS (fresh) | PASS (fresh) |
| Dynamite Headdy (USA, Europe) (Beta) (1994-07-01).gg | `8e6154302df54657cdd5c1bdfe777e9d82f6a7c79e3b407cb4d896d45415bb44` | PASS (fresh) | PASS (fresh) |
| Dynamite Headdy (USA, Europe) (Beta) (1994-07-05).gg | `fe4c2ef9b29339b576755a408c75d04de511ba2aba168d19c25fcf27b90bab77` | PASS (fresh) | PASS (fresh) |
| Dynamite Headdy (USA, Europe).gg | `a895e690604223790afdfcff5965c202e98fd548f997c477d266252e6d208b91` | PASS (fresh) | PASS (fresh) |
| Earthworm Jim (USA).gg | `6d4c50f2b5042e990c4fb82e96fab2a782b19f1c5d35b15cb0c9c5a0e53bb44e` | PASS (fresh) | PASS (fresh) |
| Ecco - The Tides of Time (USA, Europe, Brazil).gg | `bcd4e29a16ef9b64a78100be8fde3022119e49a14c2cbfb9751e2dad77c2c1a1` | PASS (fresh) | PASS (fresh) |
| Ecco the Dolphin (USA, Europe, Brazil) (Beta 1) (1993-06-14).gg | `a9343ca0350fb0fce62d66084ce4284de28686073ab892fb31a04ab030375896` | PASS (fresh) | EXPECTED BIOS REJECTION |
| Ecco the Dolphin (USA, Europe, Brazil) (Beta 2).gg | `3a5d72a5cb8658c2c01cca20fdde7ff90624d419ab7a0bf218a3deb2d519213f` | PASS (fresh) | PASS (fresh) |
| Ecco the Dolphin (USA, Europe, Brazil).gg | `03181b198a6612f4778a167b09c1a124914729ba17f097d752efe2bf56269637` | PASS (fresh) | PASS (fresh) |
| Evander Holyfield's 'Real Deal' Boxing (USA, Europe).gg | `03d279ac034b269f1abdbb6986c6ff00a55aff8a5b90d769ddf3646755be8411` | PASS (fresh) | PASS (fresh) |
| F-15 Strike Eagle (USA, Europe).gg | `b31d097fd276c6f23892cfba872ab3a3168731cf96e3afd4c3d1ad3c73fcdcf2` | PASS (fresh) | PASS (fresh) |
| F1 - World Championship Edition (Europe).gg | `64d7f6b99d0e7118da5d1b6e350fc2b8753ae7bb66816386ce0a82ea385dbe81` | PASS (fresh) | PASS (fresh) |
| F1~ Formula One (USA, Europe).gg | `a9193af3602c69103e0dd256eb99240340690b90640aca7050ba0ec8a2b6b003` | PASS (fresh) | PASS (fresh) |
| Fantastic Dizzy (USA, Europe) (En,Fr,De,Es,It).sms | `cf9e92667b4d653996a8b678998211a31536410a39e4f64ca535feea5450ad0c` | PASS (fresh) | PASS (fresh) |
| Fantasy Zone (USA, Brazil).gg | `1997c71a8d5e0bd54f6f96d9fa8062febcfe4c0620095ba3b7222b1f744b2919` | PASS (fresh) | PASS (fresh) |
| Fatal Fury Special (USA).gg | `e7b53995690c55dbb1fbe95349a0dce5fe3ed6106d5610d1cd394f93dda43fea` | PASS (fresh) | PASS (fresh) |
| FIFA International Soccer (USA, Europe).gg | `c02f00f52cca1d0463ed1f2fec06ce992cec3c8c9b45967a311ed28d06b76990` | PASS (fresh) | PASS (fresh) |
| FIFA Soccer 96 (USA, Europe) (En,Fr,De,Es).gg | `853866dbded2032e81cd5dcdf7f5eb3b744717dbb710c99ee047798a501a1b5d` | PASS (fresh) | PASS (fresh) |
| Foreman for Real (Japan, USA).gg | `1570ad9b27eb54b282add000367b967f80643522a6c38cbcd042916b76e484a4` | PASS (fresh) | PASS (fresh) |
| Frank Thomas Big Hurt Baseball (USA).gg | `86681e751bc32b12e182449c144a6ae0acae953965ce9fdbacaad1550094e4ff` | PASS (fresh) | PASS (fresh) |
| Fred Couples Golf (USA).gg | `e993fee40639e870c00dfa28f92c5df452f31478e2ca7f2c9acc152cb453fce5` | PASS (fresh) | PASS (fresh) |
| Frogger (USA) (Proto).gg | `74e621282cc5f5782d4aba9448072ee840e15a75bbbd166915d8258d431b8156` | PASS (fresh) | PASS (fresh) |
| G-LOC - Air Battle (USA, Europe, Brazil).gg | `009d4221299e80ea8d3e016bbde7fa2aadf80a5e44e8404c1cab627221f36960` | PASS (fresh) | PASS (fresh) |
| G-Sonic ~ Sonic Blast (World).gg | `33aaa56db26ba21e5654d168d9d558239998ca9881229f76c926e6f9aa55e663` | PASS (fresh) | PASS (fresh) |
| Garfield - Caught in the Act (USA, Europe).gg | `86a97396090edc6526524fd4a7ece6c696dba1ac50080d997ffc2a5d227cb97e` | PASS (fresh) | PASS (fresh) |
| Gear Works (USA).gg | `15c15aa96965ee0705dc40c27264fcb2716b3fc0f15832c420b27f234c508b87` | PASS (fresh) | PASS (fresh) |
| George Foreman's KO Boxing (USA, Europe).gg | `cfe834c362ef85e1eae769db1fa151ac22ad6484c9ac03ffbad129299437397a` | PASS (fresh) | PASS (fresh) |
| GG Shinobi II, The ~ Shinobi II - The Silent Fury (World).gg | `1dee3c9a835fc33b4c5c3081adbc1359e6b551ee0b006eab100257806814e970` | PASS (fresh) | PASS (fresh) |
| GG Shinobi, The ~ Shinobi (World) (Rev 1).gg | `51923ac63dbe5347dc48345b39a69b4606d28030047dc749e31853651a3f7059` | PASS (fresh) | PASS (fresh) |
| GP Rider (World) (Beta) (1994-01-04).gg | `60f657b7f4aaca179a88b44dd829205a31a49f43cc6c7dc9db7b9dbb8c0cc618` | PASS (fresh) | PASS (fresh) |
| GP Rider (World).gg | `3279a283bd95e14d3c9e06b4d60747e9222b189bff8624bf4a20d755fa0e1539` | PASS (fresh) | PASS (fresh) |
| Greendog - The Beached Surfer Dude! (USA, Brazil).gg | `fe231c048de314f57a7d6a2872a9893e4c90a2482f5b8da89fd3c1101abb0414` | PASS (fresh) | PASS (fresh) |
| Halley Wars (USA, Europe, Brazil).gg | `07ae869d2dbeeecd852a4432c4f127138f2b4a991eac39f90d277a86f3112d57` | PASS (fresh) | PASS (fresh) |
| Home Alone (USA, Europe, Brazil).gg | `46224f06fd31c9d23307a80e53d28143dc59e22dffbfe95a249689df44c4ebf5` | PASS (fresh) | PASS (fresh) |
| Hook (USA).gg | `802b23be895329667bcb39426b8a481bbb031cb166d548856715d26810e21575` | PASS (fresh) | PASS (fresh) |
| Incredible Crash Dummies, The ~ Crash Dummy - Slick Bouya no Daichousen (World).gg | `8d2de4d7f58a6f32a746b485e7ff3672efc6ca0434ab18537074b8602727cb2a` | PASS (fresh) | PASS (fresh) |
| Incredible Hulk, The (USA, Europe).gg | `f0830e0dea65d7e0ffe49d1984264751f9e6d771265f075d1de4a8e1b140bf8d` | PASS (fresh) | PASS (fresh) |
| Indiana Jones and the Last Crusade (USA, Europe, Brazil).gg | `62c9932f64a606c22941f65170c1fe5ef3c407db726e7b09c476f29741fd4757` | PASS (fresh) | PASS (fresh) |
| Iron Man X-O Manowar in Heavy Metal (USA).gg | `7ca156ecf077a737041bea9bce21afdc77b5dbd2b10bcf194289f3d3acb1fe1f` | PASS (fresh) | PASS (fresh) |
| Itchy & Scratchy Game, The (USA, Europe).gg | `8840ddf6bd6700a071a6e33e9eaa8fdb3ff07ae17d4b4cac524f228d0bd8a017` | PASS (fresh) | PASS (fresh) |
| James Pond II - Codename RoboCod (USA).gg | `d78c5c6bc74ec14d18944e690b7c20a4612ee627857851b03ee54d59128cf7d7` | PASS (fresh) | PASS (fresh) |
| Jeopardy! (USA).gg | `b2dcacce59544d09ea0e86268ea6063629c71329db2d5e4d5244cfc526eb4a26` | PASS (fresh) | PASS (fresh) |
| Jeopardy! - Sports Edition (USA).gg | `95f086911756146604d61cc899c1f5362e6b8c92f76ad4b025895717b57b9c05` | PASS (fresh) | PASS (fresh) |
| Joe Montana Football (USA, Europe).gg | `8f6763135e7436cec9ffe8566fffd2a82c6f5b779b1704ad383cbbec9a586f13` | PASS (fresh) | PASS (fresh) |
| Journey from Darkness - Strider Returns (USA, Europe).gg | `4474feadc03672fe4c911660784b090f3f63df5964e3f46fb7594f306b639654` | PASS (fresh) | PASS (fresh) |
| Judge Dredd (USA, Europe).gg | `8663f95e23185473caa505992b3706c222ad3e0f2bd868f63c257d74629047ec` | PASS (fresh) | PASS (fresh) |
| Junction (USA).gg | `694497beead5ffde5d2f39476b5ee789bcb74c8629d9667fb7e8f3715ad9b60c` | PASS (fresh) | PASS (fresh) |
| Jungle Book, The (USA).gg | `e4d03badb977fbe936163449e9614be99cbb7ff88968f9a3aed7aeaea2f2c768` | PASS (fresh) | PASS (fresh) |
| Jungle Strike (USA).gg | `dae42ca0e9769856e8b42dd9840f0200e96081ed09fd57ea0e6789d044b0862e` | PASS (fresh) | PASS (fresh) |
| Jurassic Park (USA, Europe, Brazil).gg | `343045312706b80afa902899c650c01b0340ed07088baef58a36072a23715aae` | PASS (fresh) | PASS (fresh) |
| Kawasaki Superbike Challenge (USA).gg | `03d28dfa4c3d72f04fe97c54cf838b808a3176f0a2bbe591dc4896d4529290f6` | PASS (fresh) | PASS (fresh) |
| KLAX (USA, Europe).gg | `934c1f7ed25be7a85d1ef8ec925de330067daad700d4e22bce8810f70425bc93` | PASS (fresh) | PASS (fresh) |
| Krusty's Fun House (USA, Europe).gg | `3e37b9cfaeef15fcb1e85c3e6b3f5114e6a418bf8398ff2b09f4601f57d04615` | PASS (fresh) | PASS (fresh) |
| Land of Illusion Starring Mickey Mouse (USA, Europe, Brazil).gg | `516eb832f0b37edf65cd200d4adf624927bb3f552829b90264aedd51cc3d6790` | PASS (fresh) | PASS (fresh) |
| Last Action Hero (USA).gg | `0f3a4d900be149b057356ecb5e46d71094cf4f25d78cb57f13a0f1c70725c6b3` | PASS (fresh) | PASS (fresh) |
| Legend of Illusion Starring Mickey Mouse (USA, Europe) (Beta) (1994-09-22).gg | `df7aadc14d780992016a2b977e29b958bae24f1e9fb266f753a3db7dce76f5df` | PASS (fresh) | PASS (fresh) |
| Legend of Illusion Starring Mickey Mouse (USA, Europe) (Beta) (1994-09-30) (Alt 1).gg | `c10181a0bdccdec90b7e5851762efd3bdf0008d9238f97749d7d35c4f9ce8731` | PASS (fresh) | PASS (fresh) |
| Legend of Illusion Starring Mickey Mouse (USA, Europe) (Beta) (1994-09-30).gg | `d4d3ca0dc9425aac3b04ea4743897dcb6040803f2aae68cf09c0ed5cb7f63e33` | PASS (fresh) | PASS (fresh) |
| Legend of Illusion Starring Mickey Mouse (USA, Europe) (Beta) (1994-10-11).gg | `25faf087cd7cd07d72fcbcb0f37acdae7aad14f6c59b829964b089389b4f3c1e` | PASS (fresh) | PASS (fresh) |
| Legend of Illusion Starring Mickey Mouse (USA, Europe) (Beta) (1994-10-14).gg | `35b0bee73f2709b5fa508b42abb049dbf48d041fdf2ddf703e4c76cd676bb4c6` | PASS (fresh) | PASS (fresh) |
| Legend of Illusion Starring Mickey Mouse (USA, Europe) (Beta) (1994-10-17).gg | `28711761597e7458b9a2bd2f99b6c134588346590adb4d4fba5e0e17a5315306` | PASS (fresh) | PASS (fresh) |
| Legend of Illusion Starring Mickey Mouse (USA, Europe).gg | `0ef517be5c6c950c01885d36074ece64c43baf4a2445bcaa74f5ad6089b6ec59` | PASS (fresh) | PASS (fresh) |
| Lemmings (World) (Beta).gg | `a614c8fa8fd535e8d3bfbcc7a1a20f1fbffc95f635d653c7ff7ecb9bf0ddf63a` | PASS (fresh) | PASS (fresh) |
| Lemmings (World).gg | `5dcbc8bf537868f3c745fe12bb65d3e4e75b46db30f802f291358772c6cd2387` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-03).gg | `ff6e382bd440099d1a1564fef06941c4a9c00873c8a1b7cbc04cd000e664e386` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-11).gg | `9cbb4a4ff104186d052fac410e69e7e2c5240f671d512a6bbdec6085bf330f80` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-12).gg | `375d70ecafcc55595114589b9273725afeabffbdb8f1a3d559d62d6b19c179e6` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-13).gg | `51be1225d311cee359e72382c6256b85a48fde386aa0955dc49d94902bb0c392` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-14).gg | `90e7aa8a19656ff3d7dd9b7dbba5a251c4b8721beb816a6bd451845c04dfb308` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-16).gg | `874d73a07d30c37d16597c65d65362100bfa53a7f6db91ae3a1f2f8d88126b22` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-17) (Alt 1).gg | `16f8728dedd570c15db9b66593e51cacbcca7edcd560adfad0fc6c0a6bf5f49b` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-17).gg | `e0052f3cbc06225136bd2971579baeb38f1782e0fea29fc23ee044dc0e692a33` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA) (Beta) (1994-08-20).gg | `3e91e5ed89e8e8f05bb12744851dc93ff08f00765790972ce53509bd56e58746` | PASS (fresh) | PASS (fresh) |
| Lion King, The (USA).gg | `08ca91c03da960e398b4b984c610f57173d0b4d80518be8230ae4a392b31bd9a` | PASS (fresh) | PASS (fresh) |
| Lost World, The - Jurassic Park (USA).gg | `b2997080017c0cd7f61e24d71b2481f1f6ee576dba2a6072b91e571dcf347c35` | PASS (fresh) | PASS (fresh) |
| Lucky Dime Caper Starring Donald Duck, The (USA, Europe, Brazil).gg | `2653924b4ee1df3fa918220c345b082e1a3e675909cb5a7771186e2702aaaaae` | PASS (fresh) | PASS (fresh) |
| Madden 96 (USA, Europe).gg | `3c22ab382406e65e7e6ae93abba570df74ba36b4842dae401e4325963377defb` | PASS (fresh) | PASS (fresh) |
| Madden NFL 95 (USA).gg | `bba8eb9ef3786d4ec3192e44bc6aeec2bc68b4c39e252052f7e37155cd3d50f9` | PASS (fresh) | PASS (fresh) |
| Magical Puzzle Popils (World) (En,Ja).gg | `e4f21d777d7b5f3b42338544e1a1e855445f9997bd7af6b416322b39e1f5f619` | PASS (fresh) | PASS (fresh) |
| Majors, The - Pro Baseball (USA).gg | `c9711e0f4fb15cbec5ddc9c393544d55260abf231a1dd8a243ba5e57c3293d40` | PASS (fresh) | PASS (fresh) |
| Marble Madness (USA, Europe).gg | `159504b2f0e1b1528aaadeb45980ee7cb4bd341d858787ce40b62a8d57bd9cf1` | PASS (fresh) | PASS (fresh) |
| Mega Man (USA).gg | `b313e90469133da5d0d39f683cc098993c3b137458804dd0aafb173eb39cd98a` | PASS (fresh) | PASS (fresh) |
| Mickey's Ultimate Challenge (USA).gg | `bf2a772aba0d1fec74c20849668bd49f8d038af0aa3ed1ff8103c21eed6cde6e` | PASS (fresh) | PASS (fresh) |
| Micro Machines (USA, Europe) (Beta) (1993-10-22).gg | `f2c0340b60f579015d82dffe3fd83845083292365fbe01eb965df32ffb62a3f1` | PASS (fresh) | PASS (fresh) |
| Micro Machines (USA, Europe).gg | `d842c0408ef1b085bb0ac0aaed4f53f9dd5659a11a6e12df12adbe0fec5c46c8` | PASS (fresh) | PASS (fresh) |
| Mighty Morphin Power Rangers (USA, Europe) (Beta) (1994-07-16).gg | `6c7578cead7a9f78045a5427c805b7cfa4d29b89259558c496fe6dd5b28fdfab` | PASS (fresh) | PASS (fresh) |
| Mighty Morphin Power Rangers (USA, Europe).gg | `faf6fd6d30d1bde90dceac1fc71e11f7587c5dac7fd92500130062bf9b57d563` | PASS (fresh) | PASS (fresh) |
| Mighty Morphin Power Rangers - The Movie (USA, Europe).gg | `f9b2403df353136deea705b210bb0fe437cf433d562974f28cf02a8b17f82401` | PASS (fresh) | PASS (fresh) |
| MLBPA Baseball (USA).gg | `7eb4edef626831f1e8b35845faec8c6595a65ecbcc2af23f01a530e91b992cbb` | PASS (fresh) | PASS (fresh) |
| Monster Truck Wars (USA, Europe).gg | `26b7d7c6f28062e92ccbf68e4766151bae13f2dfcc1616a972f0703d921d05f0` | PASS (fresh) | PASS (fresh) |
| Mortal Kombat (USA, Europe).gg | `5d31f573e5a04ebf63a7f33ac8f5cbb5c635fb4fbe9bee2095ec1096e5a46c32` | PASS (fresh) | PASS (fresh) |
| Mortal Kombat II (World).gg | `2d84e268b620a46187dfbbf38fd88213412bc97af133426b827b68e4b0ae28af` | PASS (fresh) | PASS (fresh) |
| Ms. Pac-Man (USA).gg | `7a8c6451d4b4392be43456d345c0d0f933fdafb50f66620ea3b9a3cf0f93e78b` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1993-11-28).gg | `5fc44c281f1918b1f84bb42a299d2fec1bc37cf2f6d195a48aea2e1ccdea2041` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1993-12-01).gg | `a80059b03018cdf4ff744c0bfa300d43a1d0f2c06b8da19e3f42aeafc2df12e2` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-01-04).gg | `066df856216390c6cf12427a9d6b13633373d29039f9d3e7f13604fc5ff619a4` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-01-06).gg | `d304d1c1c38ff0d5e28711ee787374d0615a70278a81a637b1dda7585c982be4` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-01-10).gg | `57bb5b1dbb6b8172dce7054bd2ee2dc77542fb6a281ca25fcc873bf1f3740bdd` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-01-24).gg | `03d28c7ba50ad2fc16b80a1d4e155ee4732c772f971cb98d981f768147125a6a` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-01-29).gg | `69543533c0725577720de68d8a064a80a10c5ea72e8023a93e8668abdf0f4052` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-02).gg | `530154e4a8b30247841f15a9bf182eee102ddc825142c7c96a600b3d8387541c` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-03).gg | `f62f815d56d1a8e459c8ae030b7e3bceace18a74385626659497782b492f0626` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-06).gg | `9391dfa61261a114965ee7379930c816b35c197634fe68c7b5b701e0f5d46a88` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-08).gg | `b22f97eeaf4a7c4c440cb2ef732237a661ff23ae60d43a3ad6d6f3a78c0b43d9` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-12).gg | `ee5f6a00bdafbb715797fdf2b77bca8d36e9509520a0dff6ac6172fcce45cc2b` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-15).gg | `2c521b10d6dd710a29e756625b761dc2dc27a3287ab71c114452f231060424ac` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-17).gg | `ae2c15222aa9974ba6c6e19a7eb7e33855f7ca9e89283b40368052a377192236` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-20).gg | `f24ad4cef24c4ac981a0651ea42b2d5216568e2fa46786decdfed5a6c9555521` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-21).gg | `b626558fbcf95a38edf60571a677d25781c66b9cf7e9dee4e456e0b2214dc27b` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-24).gg | `0a124103210e8ff74217b17994c5b8018adebe4afc890ad9536120a94dc5b7ab` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-25) (Alt 1).gg | `99ef057f11a298f11b47696366b821beac9d2576c83ea445eca2d0803063a303` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-25).gg | `4f869d676e3d2e4977b5eac2fb6b6e9e0642ae04a2a95d50aa7074437cb172ce` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-26).gg | `9c4c7f9635bbc1332dc01ecf5c2bd45bf263b9381b6afaacbb94b47cd8bf2871` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-27).gg | `f1bb5588b890da55006084826a372bbc8a8966b21ebdf3b4feffc0d189dbb5de` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-28) (Alt 1).gg | `3622e07e30b577830b5910dd62a8721ad72e17a2c9215dc3134c1365e8f03b9a` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-02-28).gg | `31cb40d8e3c0e4e27b4b1d9f31f604d65fe734f9130055840cef59bb9818ca52` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-03-01).gg | `cf8f89bc704a0e048b6d53e96027239955e7c71402601041a1e51000b9c3f87c` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-03-02).gg | `d326d781e37cb05666765d9dc8804813e4e8a36e4b528dad1a688f3d495335b4` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-03-03).gg | `621fed7e8de124134571df52b73ce3f89986ce6a9c462c7ec08fa6d4b4208441` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-03-04) (Alt 1).gg | `0797f0e1585d31cb6c4de4b4b1cc2a9bba588caedb0d457807ff4f513ab27df6` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-03-04).gg | `7b821b636d2b9034542fbfdd40e970e545f375cdc2e303a8e643be67fac6fcea` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-03-05).gg | `dc1b421ba463f47d945933783f80eb1dc5fb30e5db88095eae2849e58ca8f55a` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil) (Beta) (1994-03-08).gg | `d4d7e2adaa6c777cd381e83b3ccc2a1bb6ba5b620f4dcc00dd5e9cccc44ab291` | PASS (fresh) | PASS (fresh) |
| NBA Action Starring David Robinson (USA, Brazil).gg | `68f9f207dbd57c087cbdd02c78716178e103fa66d613314017af5ab4db4a432f` | PASS (fresh) | PASS (fresh) |
| NBA Jam (USA) (Rev 1).gg | `a26e5d86af383b8e3989fdb502e7d2b85562fddf9a80fd2db1fee2bc3766bbee` | PASS (fresh) | PASS (fresh) |
| NBA Jam (USA, Europe).gg | `c9e066e340db67e89789a787c10f2e0b3fcaae6512a238525af40746361845bd` | PASS (fresh) | PASS (fresh) |
| NBA Jam - Tournament Edition (World).gg | `58f66967662930aee7949347324a75a0e0047483460747e8c0ca79375244e4fb` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-08-08).gg | `532e4da8f42dfaef370299387b2dd0ef8d3ac48e9fce89831b65386768a4430e` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-08-25) (Alt 1).gg | `dd9a6c578eee8db112512c4f3554357fcead862ad89d31f7895adbbec7ca5466` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-08-25).gg | `4714f3d346da50aa2af5a69fc10f8e2f49c392d1b6ae983034a437f2ec895b94` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-08-26).gg | `a627228c8a6d1910148c374581b391432f055c3708c7ce608f013ec03f2858d0` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-08-31).gg | `ed4ecaa0541e7a206c9a9f3dc1931d260168510bdb243d3ce1cf16171aba5124` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-09-02).gg | `87700885ebedbbcf15f2b832fd93318adb914d36e54817defa86fb9276a1ac7f` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-09-08).gg | `511a3697f806ad1e40c3733c4f8a61906f0aeeb71d8d5b0284a1a67c79eb6623` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-09-10).gg | `9b46b1e5e60c0d7a4fe05661384f30d1a064f930a5b48d96f774506038b7019e` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-09-11) (Alt 1).gg | `f9f5cd19ca9b3aea59e76676e50821e1ca305dd7ec6f9df1629a741d8d51bc33` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-09-11).gg | `ee61c211c0df202831c264012d6aa00368e79576594c174db2572a109c988158` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-09-12).gg | `5e8476c029011a48f471ddf1e46f1b3469b83dfa7cd75247ba249cf2f0f8fbf9` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-09-14) (Alt 1).gg | `d6d2904c1fc7b17012f05558bae39a5792078c197e9a23a16f91a975d7e50c0c` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA) (Beta) (1994-09-14).gg | `543093fd325c8805996118fc5b0e456641f7bbb8f27c68a17f88ea2b5a4c85b5` | PASS (fresh) | PASS (fresh) |
| NFL '95 (USA).gg | `b426ca9715000d0c7dce3c52606336673d3cd3f97d411ed96ceeb7ee1d64a1a8` | PASS (fresh) | PASS (fresh) |
| NFL Quarterback Club (World).gg | `d5f07e79e4c17933002dd4047d499ab08b556b6e89a9991edd7a88379fb60f72` | PASS (fresh) | PASS (fresh) |
| NFL Quarterback Club 96 (USA).gg | `b62572ed82269c9b498f6ee69fe4ea2457f68da15417b6a6f8b685c1a74e24a1` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1994-12-15).gg | `371727d4565f1460bd64b16d243fa7cd94727a302f9b3ddd0499a7dbc8dc60e1` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1994-12-22).gg | `f68f9d44927c5f724d4895f45c9bc3376ad7dae7cc5e1311deda791f293535fa` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1994-12-29).gg | `5c63da0a545d1d4094f29657d43a0431758b8442f85acd3aa2f3e966b67823d3` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1994-12-31).gg | `98d848e8d9a45205763b07c25bc0277ec33d8a0b14a91c64087bbf4194af43a3` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-02).gg | `83c1444c3f6415e6129f85a595c3fd8e50c3482ccbbff85a120ca9027d383438` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-03).gg | `185bf350a51350f93686739d238b482d4d415b247dd6df78579ea60a6460f73f` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-07).gg | `03685979587e4c2ccabb2d8ea42c0c171f826a9e480e6c9819df80b4b01ec4d7` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-11).gg | `506457bc283bbec9bf0cab70ec52ec6e5ad57d14e022135680d13eaf81161b9a` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-13).gg | `a558383a6b0c13f73b88fa3ebcdead6a764e736a7f4917593d8a1caf0142db77` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-16).gg | `bd13eb92b351e710c00ae74846134f4a807c21ea4fbc6ebc79f37ded3eaa6b3a` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-20).gg | `4ce1d5ba38b197fad2790604d22d57136ebdeb39efb94af47c40f8e9f5dab963` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-21).gg | `bc43370894e2a7c6d5baf67797644dc5e6e17bbbd9ffc60792dbc6fc07fd0a44` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-24) (Alt 1).gg | `37ceb8a292f62971582f81c66377a5c6f2260f3f0e306d27936ec72ab8b04e3c` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-24) (Alt 2).gg | `1c1e5e04eaf2929f0e65d55563cacc4b05f7dd08b1dcc6eecc7d080d7bbfd299` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-24) (Alt 3).gg | `d1261d50ed571f8701460cdd44bcf2d30ff0391d6383d7171df56368667053d7` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-24).gg | `094414e792ec0caf5e8059fb7751bbc298d6d4bdf470b51f17b69fbf40ae0a46` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA) (Beta) (1995-01-25).gg | `70401b5040cb885651a23f1effb06980c5105b135a1b67eb1ed8a3b97393f1a0` | PASS (fresh) | PASS (fresh) |
| NHL All-Star Hockey (USA).gg | `06c98270ccd36661e2c113bc8e6b3e003938fe3f7ceb7e5d916464f502a04205` | PASS (fresh) | PASS (fresh) |
| NHL Hockey (USA, Europe).gg | `7f80b3c8d77c10476fc89f2a72785ff9760d5da345d9d6b9805ed5b1368e312c` | PASS (fresh) | PASS (fresh) |
| Ninja Gaiden (USA, Europe, Brazil).gg | `6fce27e6852baa4f47fc26881f0e96d86d1f52f6f54e9bc4d532a337a8e0619d` | PASS (fresh) | PASS (fresh) |
| Off the Wall (USA) (Proto) (1992-06-28).gg | `52e43f922a728a8d44477b4831a356b00babd2f10342af70bdc2f336c52b0aa8` | PASS (fresh) | PASS (fresh) |
| Olympic Gold (Japan, USA, Brazil) (En,Fr,De,Es,It,Nl,Pt,Sv).sms | `8c591ccc49c7806aeeab67c4c82babec29ee49c9f5b179fe5f811a5c15f0b17e` | PASS (fresh) | PASS (fresh) |
| OutRun Europa (USA).sms | `a507760d4526e21056fcb97a981fb84da23ff371c11ffd5980f65d1db88953d6` | PASS (fresh) | PASS (fresh) |
| Pac-Attack (USA).gg | `e4217d26e10b04071b61ff39c7412f90da9631fcf7da6bfd9afdba2a5fcdf443` | PASS (fresh) | PASS (fresh) |
| Pac-in-Time (USA) (Proto).gg | `35b162764f0322115b0fe73a90fbdd0c713296e1d45a352f4b5429ef97a51f27` | PASS (fresh) | PASS (fresh) |
| Pac-Man (USA).gg | `de2295f530a969fa48fa2d2c694457c22bdd12ac8ab16f361bac46aca387b187` | PASS (fresh) | PASS (fresh) |
| Paperboy (USA, Europe).gg | `dfa3abfb4af0ee2baf2d5442a207329b4baae4465c948272ce01ac7701c2886c` | PASS (fresh) | PASS (fresh) |
| Paperboy 2 (USA) (Beta).gg | `3760dec14c13db727e9a4c6a7c576435093e8443bb55a5d9bd7a88d02cba9f14` | PASS (fresh) | PASS (fresh) |
| Paperboy 2 (USA).gg | `1d62770355102563e28d7a546b3cba7f7ddb8d61293f8bcefe83d0c9b80acd7b` | PASS (fresh) | PASS (fresh) |
| Pete Sampras Tennis (USA, Europe).gg | `3fa10454535274c67f702ddc9c47f587f6895996fa35dedaaad97b7ffe2e10bc` | PASS (fresh) | PASS (fresh) |
| PGA Tour 96 (USA, Europe).gg | `e76007b186d4db0727917cb0d995145c2b90af72114413a9808433a1893be12d` | PASS (fresh) | PASS (fresh) |
| PGA Tour Golf (USA) (Rev 1).gg | `3185e399398c6f3ec533aade3f3a8e90602841d8b3d454055bcf23c924020f1f` | PASS (fresh) | PASS (fresh) |
| PGA Tour Golf (USA, Europe).gg | `bce06e4fccf87e8017ec9e58bf793326b557820d0ed58d60c85ca25417447259` | PASS (fresh) | PASS (fresh) |
| PGA Tour Golf II (USA, Europe).gg | `ad0244fde4b00a7157605edb25a1f0ae03a2fac6c0c37b52fc5335f52357ebf4` | PASS (fresh) | PASS (fresh) |
| Phantom 2040 (USA, Europe).gg | `c2ae00496c6c44e2200cddd44bfd6752ae7986128e26c7c00304e7f53bf6c476` | PASS (fresh) | PASS (fresh) |
| Pinball Dreams (USA).gg | `230d87ca97840e37bab78230bd60ca7923974dcf2febaa9c02c5c61166fe9007` | PASS (fresh) | PASS (fresh) |
| Poker Face Paul's Blackjack (USA).gg | `09eb28b4deac2c5698a0e1ae6935ae2cc17a8d63d7ff117bb6bb6190ad52b65f` | PASS (fresh) | PASS (fresh) |
| Poker Face Paul's Gin (USA).gg | `c72872e3d5622c16b7bb23614edc771e864aa1e588dc9968a528a4427250041f` | PASS (fresh) | PASS (fresh) |
| Poker Face Paul's Poker (USA).gg | `b296b8798a8d78eed5aa39b29ec38d5f547ae714777702ce6e4f876914a92016` | PASS (fresh) | PASS (fresh) |
| Poker Face Paul's Solitaire (USA).gg | `18a56cec2fdb102ebb9fb96bd73680c1aba554f003b7640638754f31d479982b` | PASS (fresh) | PASS (fresh) |
| Predator 2 (USA, Europe).sms | `6ebae288656b12612ded3aceda7bd24844341cd536bdaf767b61e4e8911bb369` | PASS (fresh) | PASS (fresh) |
| Primal Rage (USA, Europe).gg | `08d0bd61596c5057817857464e2a973b26b2d5197e2e4154907a3a2b13ba8495` | PASS (fresh) | PASS (fresh) |
| Prince of Persia (USA, Europe) (Beta).sms | `3bd19b204eeb6f00d2fbb8ad31db1118f0c8ef8658246ad361ba9545481eee48` | PASS (fresh) | PASS (fresh) |
| Prince of Persia (USA, Europe).sms | `54a9657e6c489ce03b8e9ceb0096152c211b356398541b84c2480ea3297f7fc2` | PASS (fresh) | PASS (fresh) |
| Psychic World (USA, Europe, Brazil).gg | `2b5791d2ffb91d82cb43985ebaad9bf130a4ebd8ffce3e4bf897d070e5bf45ab` | PASS (fresh) | PASS (fresh) |
| Putt & Putter - Miniature Golf ~ Putt & Putter ~ Minigolf (USA, Europe, Brazil).gg | `8eae927e7889919fb1c8a1ec7a8420e762bada4533e12fffce799f51626f18f5` | PASS (fresh) | PASS (fresh) |
| Quest for the Shaven Yak Starring Ren Hoek & Stimpy (USA, Europe).gg | `9ed7abd6cd429a002f33e99f799d9f02ff1b136f921f05896cec3dc03eb57b87` | PASS (fresh) | PASS (fresh) |
| R.B.I. Baseball '94 (USA).gg | `08d40f69a8398042899adceaa992b6f6d3b95a219ee96d6aada0f6547247454e` | PASS (fresh) | PASS (fresh) |
| R.C. Grand Prix (USA).sms | `faee18f47f5ddffa3f741e40d5a1b5e94b6ea716c129824cd0fb4cf22d0bf669` | PASS (fresh) | PASS (fresh) |
| Revenge of Drancon (USA, Brazil).gg | `7e24a2df7193d122c1f088850a7dad176f4b4236115db4015f2176ae6318734f` | PASS (fresh) | PASS (fresh) |
| Riddick Bowe Boxing (USA).gg | `b1f72b9216b873af72b8b645587853231ee1546112eacdb68cfb300e6b677417` | PASS (fresh) | PASS (fresh) |
| Rise of the Robots (USA, Europe).gg | `7d43e89e70a7a2e0bc2552c834e32d3f46c3287e566930e5e4f1daf4091d600d` | PASS (fresh) | PASS (fresh) |
| Ristar (World) (Beta) (1994-09-09).gg | `f35498a02d643f8da7d8d8136892322f0e953c28233c7fa19d1016262f989d96` | PASS (fresh) | PASS (fresh) |
| Ristar (World) (Beta) (1994-10-19).gg | `68d029237e5839354adc3166bab1192121f77d4966bc87878569a32c5eb2ff55` | PASS (fresh) | PASS (fresh) |
| Ristar (World) (Beta) (1994-10-24).gg | `00c9543f61daa8fd3b9229a64c8b6ecf991da32c8ab370dc5946fa7c3ca404f3` | PASS (fresh) | PASS (fresh) |
| Ristar (World) (Beta) (1994-11-01).gg | `3e52323018bca29791ad32a6723b65af2497e2012a0ca3688c3c7119daceee40` | PASS (fresh) | PASS (fresh) |
| Ristar (World) (Beta) (1994-11-02).gg | `7bbc2c026f7709e6b2916db2955fd1108416ab4da0995279f9cb75cdf6b77ca9` | PASS (fresh) | PASS (fresh) |
| Ristar ~ Ristar - The Shooting Star (World).gg | `11fb379a516db0e15e0ddb97b84ca8cd066138733c37a51102a5e8fbebad141d` | PASS (fresh) | PASS (fresh) |
| Road Rash (USA).gg | `7e9e6ee602691f9cc91d080215bbe2752a7530ccb9fdb7ee5776bd59d670a9d0` | PASS (fresh) | PASS (fresh) |
| RoboCop 3 (World).gg | `9238a8dee1a8154900e30c69f989768584b012b1a58e3b2d096bf4059c73441a` | PASS (fresh) | PASS (fresh) |
| RoboCop versus The Terminator (USA, Europe).gg | `5f2163e308e0794c8946fa972c95bcc5dbe53c8facb70fbbd47c85f7c7248265` | PASS (fresh) | PASS (fresh) |
| Samurai Shodown (USA).gg | `44d3f07bf81eedf021c9a07ed267e9a84e82824f703081163ea47f9c310f0797` | PASS (fresh) | PASS (fresh) |
| Scratch Golf (USA).gg | `f54eab2a6a6753871bb536be4d29e6cef0d27dadc00c11556a4c7dda6b21ab6d` | PASS (fresh) | PASS (fresh) |
| Shaq Fu (USA).gg | `7d890e3cf0be2d9b6b0c6eea6b7c04152933ff7ffd4da480dd855f95fe88b154` | PASS (fresh) | PASS (fresh) |
| Shining Force - The Sword of Hajya (USA) (Beta) (1994-04-27).gg | `592176bddf7078c58cc16171bbf0fb3c638c18de1073e945dd246ba8bbb35642` | PASS (fresh) | PASS (fresh) |
| Shining Force - The Sword of Hajya (USA) (Beta) (1994-05-30).gg | `418494b8a6802ef293790315c7c919df4c9ec7ceb59b176798fbf999e93fe874` | PASS (fresh) | PASS (fresh) |
| Shining Force - The Sword of Hajya (USA) (Beta) (1994-06-27).gg | `9f930132f72d0b6b9dd77a664dd26c003d6daa92db2f2596e1a0ac63d08bf00c` | PASS (fresh) | PASS (fresh) |
| Shining Force - The Sword of Hajya (USA) (Beta) (1994-07-08).gg | `38df62eb3c3ee453ed372de44cdd97331082137baff9397c1396f916814f7447` | PASS (fresh) | PASS (fresh) |
| Shining Force - The Sword of Hajya (USA).gg | `6b01d9fa1ed91cef5cfd878156ce5755a1d00522a746155affa05e576dd795b4` | PASS (fresh) | PASS (fresh) |
| Side Pocket (USA).gg | `2d66dbaf979209a864fd3f3287a26a32529e90eb3c309542e11bd8613fd9f2f4` | PASS (fresh) | PASS (fresh) |
| Simpsons, The - Bart vs. the Space Mutants (USA, Europe).gg | `674b88568812f70b1860f4550e8e24cdefc0fe8aa6b86124b6214610c5cbc4ba` | PASS (fresh) | PASS (fresh) |
| Simpsons, The - Bart vs. the World ~ Bart World (World).gg | `5853018fef97c50b15e2ad4b793177dfb651794d3edde660f21476a2e2f2a0ea` | PASS (fresh) | PASS (fresh) |
| Simpsons, The - Bartman Meets Radioactive Man (USA).gg | `b4bde9a50ce14e92d081c59354fc8664e290a9d40742f0c5964817f6400701f2` | PASS (fresh) | PASS (fresh) |
| Slider (USA, Europe).gg | `45857b1384a1a5d5c20f17cc6599c12dd83cb89b0f8d9981f48e19b71cc5702c` | PASS (fresh) | PASS (fresh) |
| Solitaire FunPak (USA).gg | `7124d8f573fc85c5b916e4122b726e1c65da8664b24dce689ba39f962ecddce7` | PASS (fresh) | PASS (fresh) |
| Solitaire Poker (USA, Europe).gg | `55eb4e91d48c90eaef9da5af30eae176f747c906a765ef06ed117048e881ec89` | PASS (fresh) | PASS (fresh) |
| Sonic Blast (World) (Beta) (1996-05-31).gg | `e48d52d9dbdb03e2f1d8a42decd995c9fb1b63125fd0e06a2d9d1c1c9e1dd3c3` | PASS (fresh) | PASS (fresh) |
| Sonic Blast (World) (Beta) (1996-07-04).gg | `4e2c57a23ef92168c701352c311726046589b2230bb3043826e8be5eeb6ba1b2` | PASS (fresh) | PASS (fresh) |
| Sonic Blast (World) (Beta) (1996-08-06).gg | `763631390fec38b2d39d10981fb51c94478863745fef7ff7e25cd753f1012aef` | PASS (fresh) | PASS (fresh) |
| Sonic Blast (World) (Beta) (1996-08-21).gg | `523e451a0b80a4a7bbac42475c0707dcb9ea7a79216f2d35e0b9642bae8cbce3` | PASS (fresh) | PASS (fresh) |
| Sonic Blast (World) (Beta) (1996-08-27).gg | `89e2accedda824cde2877270988852b631325cff8fa29bec950083d72e2b7a7e` | PASS (fresh) | PASS (fresh) |
| Sonic Blast (World) (Beta) (1996-09-02).gg | `cacabf39328f10824913e19abe484373630cdece310989304cb5a26584cfe9e1` | PASS (fresh) | PASS (fresh) |
| Sonic Chaos (USA, Europe, Brazil) (Beta) (1993-05-17).gg | `e4175eb2397d985f91220cd1fdbc82f2ae403c34d4581b7fa96ee69c5c322473` | PASS (fresh) | PASS (fresh) |
| Sonic Chaos (USA, Europe, Brazil).gg | `2c553f98ace389b31404b3f420b8d2902c93c5e45f2ddc0ac62421905e3a93cb` | PASS (fresh) | PASS (fresh) |
| Sonic Drift Racing ~ Sonic Drift 2 (World).gg | `d50360c1fd8c0f504169d4d1dc780fed8732dd46dd7431931ab802ee0d05d6dd` | PASS (fresh) | PASS (fresh) |
| Sonic Labyrinth (World).gg | `e715b1377ea13ca1b9bbbdf7177b13b8ef4a3602d3a4ad8ae13102e803d09fc9` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-03-07).gg | `a7e641a5d730e5809185d5dcd774f7f31042f5f289384675fdcd61f8779c709a` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-03-10).gg | `1e9c0bc207c98d16a41afb0c8a9bf67af9195be9b7e235303acbbeaf673d80b8` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-03-11).gg | `3ee0f991fc66d02aea585dbb9020c75a1ecbb9928c074e1a27014fc032c2cbd0` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-03-21).gg | `00d3039dbbaa9b1da78bddaaa637b0d8afc773bc4ee484f554711053ee1e3263` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-03-28).gg | `7a02057ba5527883de1a8ec048a3c166c7a9abc7fd480d357d048d040539ff67` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-03-29).gg | `10167d2a6cb6fe8e0442e1266846fe96db5fe454f790cbab7c7ac03f482dbe3b` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-03-30).gg | `05c4c92608669362961c819106c4578f3ae3893cfde036061179f8a67c2830a4` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-05).gg | `e3c8a882a89bd48638faf72a61a2a08bf08badbe2c19e9a6f476888437f9abe9` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-12).gg | `4c01e298ddc2a8a21dfd42fd42fe880072ad283e6a07a2760d9f060f2c80ae8a` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-13).gg | `8125e3362cb877e4fd20f454a73699a6fc47a90c0276b20cf6b2ff8145be1f94` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-15).gg | `f2891e52b7f35ef55e16dc7a860438b4f613b59c5a875560b796cc1ff13f5621` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-21).gg | `de6022f37b37d1edcaad474a963720a9a9bdf84d65052a8571e5953d255f7d2f` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-27).gg | `2ed8e5092f4142e8360cc3b597685cd5707a94639d0a68ac1bb9c41c17879361` | UNRESOLVED — CORRUPTION | UNRESOLVED — STUCK |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-29) (Alt 1).gg | `2cc50b2059da583e55e776adcad57b21ae89cc23845ef08c66fd0af21151c0dc` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-04-29).gg | `53b3dbee66b833a601b72ed247c8ac1edbd44bda61d21cc0846ab16649f98c53` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-05-03).gg | `caec14cd3ba30f87e07c6637ee02dc2dfd6127b61785018ca8f7fb930720bbd0` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-05-05).gg | `36fae83990c581f6f4b8231ef5a3c41393da023c9e6e9f18f63d40ae02d53026` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-05-06).gg | `f59bee2591120bde43166d3e7662efad4d524cccbb5aba72b4561be1a14b2163` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-05-25).gg | `fc8bd5a80c5a051358f69fead9b31b826395152e8d8d29b27e70880dc52a3c94` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe) (Beta) (1994-05-30).gg | `df03d5fdf3705fb6969bc41744232a81a3534477d74a1d4d4647fef655588f96` | PASS (fresh) | PASS (fresh) |
| Sonic Spinball (USA, Europe).gg | `b19a326e2d19697f4fba02ab5cb0f1bba334d4b197d247a66d5dd609f9599540` | PASS (fresh) | PASS (fresh) |
| Sonic The Hedgehog (Japan, USA) (Beta).gg | `fc0042f091bdf38d371a1f9f499ac7b62912cb01a5779d3ec58127f40d203477` | PASS (fresh) | PASS (fresh) |
| Sonic The Hedgehog (Japan, USA).gg | `dd605c17c8d24b2db9928beff6d8294fd84184b31c2fa92760ae691db84fd569` | PASS (fresh) | PASS (fresh) |
| Sonic The Hedgehog - Triple Trouble (USA, Europe, Brazil) (Beta) (1994-08-08).gg | `4e4c6124e050d64043df2bc0ba209f624f7f96d5cc628ef22290ca1acd88e23f` | PASS (fresh) | PASS (fresh) |
| Sonic The Hedgehog - Triple Trouble (USA, Europe, Brazil).gg | `3e7d3da957f1012cbba02881c8090dceaab8d8abd2ee8bea87b57f8b902ad299` | PASS (fresh) | PASS (fresh) |
| Sonic The Hedgehog 2 (World) (Auto Demo).gg | `7f9a7efd5af78435f99f272f7246e864361f75c2035ad8080838d7924e85932b` | PASS (fresh) | PASS (fresh) |
| Sonic The Hedgehog 2 (World).gg | `2826d679932566411003334cd4b9d8b3618248b6693e98822f5b2425430623e0` | PASS (fresh) | PASS (fresh) |
| Space Harrier (World).gg | `0e62d1ffbf6b8397c88da14a7934f214b8146b801e4fc5e6fa94895eb44465be` | PASS (fresh) | PASS (fresh) |
| Spider-Man (USA, Europe).gg | `1af68ecadf6a44d5a6a58ebc5fdd4fcb7623ca2ca83d78f081b335b63dcd660d` | PASS (fresh) | PASS (fresh) |
| Spider-Man - Return of the Sinister Six (USA, Europe).gg | `1722544026a54f5e8e77008cc6484d5c2ad5ed836ca2054bef40bc15132ef57f` | PASS (fresh) | PASS (fresh) |
| Spider-Man - X-Men - Arcade's Revenge (USA).gg | `5aa48ff360124f882a0a06c03b473785ecb580bad083be04911af2011c4d90dc` | PASS (fresh) | PASS (fresh) |
| Sports Illustrated - Championship Football & Baseball (USA).gg | `2df67eff02574a22ff4cbf9156b54055a7a5633051fd9197dea744c985898db6` | PASS (fresh) | PASS (fresh) |
| Sports Trivia (USA) (Beta) (1995-03-08).gg | `8bc1077dface6e568ade69e2a520e845176d75c75b7512abcba400dc4b0edf34` | PASS (fresh) | PASS (fresh) |
| Sports Trivia (USA) (Beta) (1995-03-09).gg | `584d95bfb9fbe72387ea8bf205bb410d075db801d0ffe4e11e2426867d95e955` | PASS (fresh) | PASS (fresh) |
| Sports Trivia (USA) (Beta) (1995-03-16).gg | `a93928e0554d6c7aa77dac09d229d723d7aad81390605f574a1ff3cc25c37a46` | PASS (fresh) | PASS (fresh) |
| Sports Trivia (USA) (Beta) (1995-04-25) (Alt 1).gg | `3ef56d5fd11d3aba6787811638955ff26a06493b098e421ed6e2516612880bb3` | PASS (fresh) | PASS (fresh) |
| Sports Trivia (USA) (Beta) (1995-04-25).gg | `50ece25a9cc0dd435055489198ad975d40ad618bec50c25f0a7d2e784e75f14f` | PASS (fresh) | PASS (fresh) |
| Sports Trivia (USA) (Beta) (1995-04-27).gg | `db5a23a61d6cd3c08546fadb09044f560ee627ba62de6d4557720fd03c57c8f2` | PASS (fresh) | PASS (fresh) |
| Sports Trivia (USA) (Beta) (1995-05-04).gg | `17f44f6b3254546359b2e230a13aa3888a9dec234e223e8519bb080c0669d00e` | PASS (fresh) | PASS (fresh) |
| Sports Trivia (USA).gg | `1585a242a1a5a6d45a03ad3f921b77e88b1319ae009992379e3054a5462037b1` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-13).gg | `a0597c4af48a318c4132a8f447c1fc372c373cc7fa03708c380bb50c6118c5e9` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-16).gg | `fd46bcbc5d7a913310c2e21367fd8f95c238f9114b285b73d390a70b209eca01` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-17).gg | `b56780b899b1fa494608e12d562ee7521a4c61d4802d6479e905d1231732dd20` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-20) (Alt 1).gg | `1608b7376c9c80c47765459977b035e148d8d788c299e1f7249166ee4f5e1ba2` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-20).gg | `3b787ca904e8517ab628b0c468b2b0a685e2cac185af96cec03b9d0a0796e00b` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-21).gg | `e18750e1482e0e050f9a25f7bc0e0f77d1cb263c4842de8e08a5d01059396cd6` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-23) (Alt 1).gg | `c4233c3a2c0e209ed2c69f1f481e79b06750d6849f6e65c14cd01cd9287f178b` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-23) (Alt 2).gg | `f54aba8039e1280fa7c24e8f132fe2cb0a847e53ed05abc9bfec6b2c4d3b9ec4` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-23).gg | `27a143b0950b8f2e084b33af1aa74d9db3b9a890befd805887c0894285fa4224` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-27) (Alt 1).gg | `dcf13851548c62ba6c3d23fe72bc3be8678e5b99deada68ab1e995486525730d` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-27).gg | `457bd0e3d75dbcdf07e7d45b048d76df88b2a36cc278b51cc4bc0ff1c8f8a69a` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-29) (Alt 1).gg | `d155a3dba1564cb5f281e541c4e65fec9b9db192f863f0841f0bd371a9c98cc1` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-29) (Alt 2).gg | `1874118284da59b860022543e883e9d2131b882d1c80a61c80f46be0ff27ee59` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-29).gg | `7ee1fbed06585f890e8fc533803dbe43c5fa55ebe616ba1efa392a51bff6ac9a` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-30) (Alt 1).gg | `64888c149e024c40c5c0950f7d4799be8fa7811063facfaea3ad24a5f9db1509` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-03-30).gg | `9dccd7d16d2c1f6f9dc1d7a20c6ba7c80ce557fb96e85abd8efb4a42fc0b7f27` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-03).gg | `408c9cdfea4783b4629a7bc0e30fda6bfa9aa900647ba4849b5be732612a2bea` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-04) (Alt 1).gg | `e61d111f3de8190315e2b08970c049563539996ab5f8d6882cb4a8bd23d4a9ec` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-04).gg | `502b1a2919f7e90e5a19cd60f500820b6e4851638dd95938dba575affaa2d205` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-05) (Alt 1).gg | `d31ad2a5b5ffb2541d1a599ae6332e5ff87cc4708f261d27768078dc2e18b0ed` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-05) (Alt 2).gg | `926d038aeea97d82a5a5007b691c4e4e8d098267830619b4440cdab5c4ba939a` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-05).gg | `797c7dcf6c2f6a1116fb9554a54e48debd07edb9721186cda886ecacfc3a717d` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-06).gg | `d6b3a6a2e60339cd44ee41de0a336654b15e8f3995315d31721d3fb616d40f15` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-07) (Alt 1).gg | `5ad20c6f034249c9d434daa5034e70015bac0ecb1108767b5fb668fa0a807f63` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-07).gg | `8a03486a2fa368e3e8b2b42265007e481513396d13e2e9ddc2ac9ebeeca4c351` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-11).gg | `ef042fa4cc34b7059ef2137d0514f9a3b6f61b011f41b73934b918c2d03d93e5` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-12).gg | `7be6e768454e1bca035f020ff4c29e6b58ef3444314082491a0c170cb6ec0abf` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-13).gg | `2320fbb35da364313daca464024be5780930280b7c7c663b57b7555bc89e51fe` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA) (Beta) (1995-04-28).gg | `cb058c6e56d1c09386f4e4e2dbbc7bb181cfa058114d3c92f3e41dce33d85e94` | PASS (fresh) | PASS (fresh) |
| Sports Trivia - Championship Edition (USA).gg | `15fa2083d05e42c8e385eb89aa1eaa5c354f2834022e0e5c6ba1e572b79c333f` | PASS (fresh) | PASS (fresh) |
| Star Trek - The Next Generation - The Advanced Holodeck Tutorial (USA).gg | `55b230dd354229693163aced9436bd1d4f95939a318841e39a607825084cc974` | PASS (fresh) | PASS (fresh) |
| Star Trek Generations - Beyond the Nexus (USA).gg | `65b824c5ce5a69f03b98d9439b101f1216643e35223a8a7250ecd0b1729c5992` | PASS (fresh) | PASS (fresh) |
| Star Wars (USA, Europe).gg | `973b106a0232f337efcc843c3ba54300e22b48b98bb459272ebeb0650c338fa5` | PASS (fresh) | PASS (fresh) |
| Stargate (World).gg | `fc8006c2fd43dd3fad39afd3544a75555baf63395f22e38039fb5cac2bfbaf83` | PASS (fresh) | PASS (fresh) |
| Street Battle (USA) (Proto) (Unl).sms | `4a62651dd4ff26a493abd4f1d2de9176d4badff4b7ff11582912c28ab562f9e0` | PASS (fresh) | PASS (fresh) |
| Street Hero (USA) (Proto 1).gg | `ca16eb3a748ad5139fa591db3d52ecac782c7e0b043af5522858c03df169c6bd` | PASS (fresh) | PASS (fresh) |
| Street Hero (USA) (Proto 2).gg | `ee84e6a87df1a668e5501deeb619a03172795b468fd5b34ec902b62e73dd5459` | PASS (fresh) | PASS (fresh) |
| Super Battletank (USA).gg | `d43810eadcdf2c0fc18d5a3d3cd2b305f2bb9ff2d5798156176659c9281614dc` | PASS (fresh) | PASS (fresh) |
| Super Columns (USA, Europe) (Beta) (1994-11-11).gg | `e99f7d24b0b7e2a35280c984c6c21355c2439ad168ef2e23a1ea8f9259a14eeb` | PASS (fresh) | PASS (fresh) |
| Super Columns (USA, Europe) (Beta) (1994-12-01).gg | `4cc31ab870719751287c8f27578115f716b87ba73db12a4bfa9ac92865ebd9a4` | PASS (fresh) | PASS (fresh) |
| Super Columns (USA, Europe) (Beta) (1994-12-15).gg | `92767d701918de5f4dbc48901951f1da0ce5a4a5fc6d2562a6f3ec0b68d9c652` | PASS (fresh) | PASS (fresh) |
| Super Columns (USA, Europe) (Beta) (1994-12-21).gg | `2bb52bf293a313478caaa5960daf1ff7f51d8b94ea8b34a9ff7be7c4a0d06a9f` | PASS (fresh) | PASS (fresh) |
| Super Columns (USA, Europe) (Beta) (1994-12-26).gg | `56fa03a9d9efb4994708138c7cf3781e4ac87e78387a857fd4997ea3d6cc92a8` | PASS (fresh) | PASS (fresh) |
| Super Columns (USA, Europe) (Beta) (1994-12-28).gg | `c0f6f138f9921e94fce1d56f4fc9c2909334f38f17f8d0f36701ec5ea4f5e22d` | PASS (fresh) | PASS (fresh) |
| Super Columns (USA, Europe) (Beta) (1995-01-06).gg | `2a4df6e792758e6dcb36dbf9f15700d6d3bc6628f311b2b41a649a8c7a3535c6` | PASS (fresh) | PASS (fresh) |
| Super Columns (USA, Europe).gg | `fe0587f6e22f87a0a79b690cdc2664878a9c55c75cd22f67818d43d04c54cea2` | PASS (fresh) | PASS (fresh) |
| Super Golf (USA).gg | `a6d5b5c4b1b4c7a754ee7fb1bf86223176c8c95a9fc0f78ad0c4ce5079152946` | PASS (fresh) | PASS (fresh) |
| Super Monaco GP (USA, Europe, Brazil).gg | `afa17b3562fd1d36801fa083f0fa74494c486bee186a343e0b79ea6bcd0d00cb` | PASS (fresh) | PASS (fresh) |
| Super Off Road (USA, Europe) (Beta).gg | `ae1b2ce361126938a6f4e91410ba9baf6a11f9ce32140466f72fc152817b0aca` | PASS (fresh) | PASS (fresh) |
| Super Off Road (USA, Europe).gg | `6f34eb6933feedd9bbce71650b2c7384bf2fd1fe51e1c94edd2e304e4336e5db` | PASS (fresh) | PASS (fresh) |
| Super Smash T.V. (World).gg | `e04da0d8018aacc3c560509a5203885b41ca8e5b7c5b8a87972471b1043d347d` | PASS (fresh) | PASS (fresh) |
| Super Space Invaders (USA, Europe).gg | `475398d332f0d00650eebd0cea8dc180bc707360daf3a7297e8baf8183d0dd58` | PASS (fresh) | PASS (fresh) |
| Super Star Wars - Return of the Jedi (USA, Europe).gg | `7596cd7b1281db57cf3c4bb7dfdf2c605ea86c13240dcbcbf98c4a0249a8af9e` | PASS (fresh) | PASS (fresh) |
| Surf Ninjas (USA, Europe, Brazil).gg | `10dcb99b4880feb92999b8f11676a2921ec39e59126913bdf1263f5376617c75` | PASS (fresh) | PASS (fresh) |
| Swabby (USA) (Unl) (1.11).gg | `961fdd3d29a8e1f68f297133b1a7cf6a32ac680ae07c41627382201f76450daa` | PASS (fresh) | PASS (fresh) |
| T2 - The Arcade Game (USA, Europe).gg | `c1e9a061bf6848d8485ff7226c637e3c08e9de4bdce1a94e082d366df63954dc` | PASS (fresh) | PASS (fresh) |
| Tails Adventure ~ Tails Adventures (World) (En,Ja).gg | `92a9985333df0ee46e9a44b97bda37c565de831bbcbc9b740cd43637b0f5072a` | PASS (fresh) | PASS (fresh) |
| TaleSpin (USA, Europe, Brazil).gg | `b91b04c541c3b842ea4a22b562d979c8bf2c4d48a5deeaded4850a67e52e28b6` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-05-11).gg | `7d93970b1df8f81e6b9016761363d353e9d3abcab4f6316fe687eced57b3032a` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-08-10).gg | `a878ed72de5e3177cbc19528379183a5de80378e22c7d2d8d3a891f7a670d31d` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-08-12).gg | `de7a1d4a2165f066a889280b664fea06ed932a1c07850ef09432abca1271520e` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-08-14).gg | `d9f4d90e1081ecdfc2269d69fc45d84c1a655858a4926e64710edd8badd71574` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-08-19).gg | `f9b83cf4de8a30fda60d77e8d8ceace1a2933ce87c10d10ea810b8d0b42478a7` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-08-23).gg | `bc65029fec5be05c2ff299eef346105c6bc4ea1888e0a383116c7a5d20bc5186` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-08-29).gg | `d38cc98258c6d95c1bb3d1bce537f742962209524245a9d5ee152c99b7d8caae` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-08-30).gg | `09280aff56a404d0e8ad18aef2afe60dce3682c18f8388315376b906f98d10cb` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-09-02).gg | `ca73468448d06ab0a21e71a8a2790d74946bf090d7665d106589c59f9b67e1d0` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-09-05) (Alt 1).gg | `94832ac7cebaea2959f75ffda92d807eb5deff4d30513756d563bbdcb657e524` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-09-05).gg | `1a6d2b706bc870e07da57b2391d2fc171e11eccb7d384960a38eff310804bb6c` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-09-06).gg | `86a1bdbb8c51c43224df5b00502047e84ec76a239f7f4f88b93c7d2b89a72e49` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-09-09).gg | `a41e638c01689d92a956ba7053c35e3bd3b63cb4d8f5cd78a84612657b9274ac` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe) (Beta) (1994-09-10).gg | `8d634dd6d170f485aa15f64c1e4dec4e92c103f5ec995195814c8332d6195302` | PASS (fresh) | PASS (fresh) |
| Taz in Escape from Mars (USA, Europe).gg | `0495be34d90060733df6bd6a7126e85a36b41bbd461b8e749d7eb34520b94dc2` | PASS (fresh) | PASS (fresh) |
| Taz-Mania (USA, Europe, Brazil).gg | `55774b044a7768ebcde66637a11b8b60d58603c486551f44264819f3af8c75b8` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1994-11-28).gg | `e5e97870661668b66b18936c3d5743ea788aa88d0f7aeb7477361ca6313d3cfa` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1994-12-05).gg | `e417bde2a640ecb73185337c7d33f7ac6d2978b8ac0f4ff03c921f415b8352e0` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1994-12-12).gg | `cb9bb06ccb5b44f804be0e93e038a497eb1f3ee59682edd5f292d2699de11574` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1994-12-26).gg | `b42ded893a26bd3ed35902350e861e45a601748d2ca3360e6f7686062d909b87` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1995-01-17).gg | `416ea289e0b1be3348d6f7872bf886842116b790760ee442296263310edec84b` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1995-01-20).gg | `d1ed97cc9463f44aeec4c589f12d210c0dd3413a5ae234d0891cf50b30d6ac0f` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1995-01-31).gg | `9102c6aef118384836a8b48cdf25b26f29aa95d23b0a2a07a6a5372da5be03b5` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1995-02-06).gg | `6c30e5520345752f6ae69acf66ee15c1fafe93ab05b114ead2fa629c1d7dcc89` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World) (Beta) (1995-02-15).gg | `65ebdf7700c38fe8756cbfe7afa53bfd2e3d6a2c9cd0cb17ae7d41633476064d` | PASS (fresh) | PASS (fresh) |
| Tempo Jr. (World).gg | `8721b4ffca9006471583dacdad4e2ba2d8019116ce881aa98139505aa289c797` | PASS (fresh) | PASS (fresh) |
| Tengen World Cup Soccer (USA, Europe).gg | `73b388e00bb14aaa21bc20e7c7c6d2ee3ca8d24798acae18bcb96d35b93b5625` | PASS (fresh) | PASS (fresh) |
| Terminator, The (USA, Europe).gg | `af16ed2d723f65fd6c8a709197b845453becb146631b1098fd50c28196285f86` | PASS (fresh) | PASS (fresh) |
| Tesserae (USA).gg | `e351720d9adcdc0c0cf4960dad45a00832832dd1ad76dc0d91935a4c73e13418` | PASS (fresh) | PASS (fresh) |
| Tom and Jerry - The Movie (USA, Europe).gg | `7b0c81cfced846d057be73cd3805c0fa3e160e241531d16e862f37dedf130204` | PASS (fresh) | PASS (fresh) |
| True Lies (World).gg | `e1eac3676f3e5a0afc0442d7e6fb3f5249441da97fe5c7921f19f2f5c151512b` | PASS (fresh) | PASS (fresh) |
| Urban Strike (USA).gg | `343d3fe6428b824723257335cb3621e6e52307808827de7e004acf26a02c2355` | PASS (fresh) | PASS (fresh) |
| Vampire - Master of Darkness (USA).gg | `52c40e547c174c608278b405fb045abd229314ac93ab3f8b3b9716f167b7d890` | PASS (fresh) | PASS (fresh) |
| Virtua Fighter Animation (USA, Europe).gg | `7d10f04f3eb429ac2309ff1be835a6752b4d3c13f61697a9d0143eda400dbe9f` | PASS (fresh) | PASS (fresh) |
| VR Troopers (USA, Europe, Brazil).gg | `b8209d95bb4739743f54148a10ebd1d43939f1492f9bfba05455496ae96d0aeb` | PASS (fresh) | PASS (fresh) |
| Wheel of Fortune (USA).gg | `eb0082489a44fcd482d30f60e932992183457f469e974ee67c2f8d82709d7a11` | PASS (fresh) | PASS (fresh) |
| WildSnake (USA) (Proto).gg | `800bd02f20cc267b0eae9460271330a670978bba055963077beb2eefcf514456` | PASS (fresh) | PASS (fresh) |
| Wimbledon (World).gg | `d0435ba5247ca2c0e40ba03f7846e376b20266e36ed19a1ee0088fed3c7bae75` | PASS (fresh) | PASS (fresh) |
| Wing Warriors (USA) (Unl).gg | `662ad2d7f821fb0e9cb99f66195eae41de42d5f1635d5ea111781bfa653e444c` | PASS (fresh) | PASS (fresh) |
| Winter Olympic Games ~ Winter Olympics (USA, Europe) (En,Fr,De,Es,It,Pt,Sv,No).gg | `fccdda8d6e766e92be88f1cb703bd896b44586a7cb091c8eb53452a0373c9891` | PASS (fresh) | PASS (fresh) |
| Woody Pop (USA, Europe, Brazil).gg | `e2696256a32bdf1fc285c92434c98d0a12d81cc411fbcee2bf4b2ebcdbf085a7` | PASS (fresh) | PASS (fresh) |
| World Class Leaderboard Golf ~ World Class Leader Board (USA, Europe).gg | `70b0617ce123cefaf37fbf0ebe875c5163cc23424a16e2276f1b59fd27b35037` | PASS (fresh) | PASS (fresh) |
| World Cup USA 94 (USA, Europe) (En,Fr,De,Es,It,Nl,Pt,Sv).gg | `3e1763c0e8605afc6ab3b8a06ee12198cdb7e2d7bcd4e3d1bb80dba78c074a70` | PASS (fresh) | PASS (fresh) |
| World Series Baseball '95 (USA) (Beta) (1994-06-29).gg | `8f0bbd052d20036a330e216f45b37a0950df8ebd2c5b2427a4a2a49698758e2c` | PASS (fresh) | PASS (fresh) |
| World Series Baseball '95 (USA) (Beta) (1994-07-09).gg | `30a73e6de5b2f22c5502c7a8e27686b443c3be088d8300c16373f94cd2e824fa` | PASS (fresh) | PASS (fresh) |
| World Series Baseball '95 (USA) (Beta) (1994-07-19).gg | `3292a6fe4b93f648ae268a999c174085c3d3779fb7d4f65f6939b831430830df` | PASS (fresh) | PASS (fresh) |
| World Series Baseball '95 (USA) (Beta) (1994-07-22).gg | `5017ae50258a0518559ef6b78f10a32d577ee46cddba10a08a35701f936b5553` | PASS (fresh) | PASS (fresh) |
| World Series Baseball '95 (USA) (Beta) (1994-07-28).gg | `1c179dd83ce161875e8ab4ea08509a8cb9bafdc648d6577a276f2382b26f6849` | PASS (fresh) | PASS (fresh) |
| World Series Baseball '95 (USA) (Beta) (1994-07-29).gg | `0796f2ac10649a47b5406ad4ff2a8e029c6e11721958b880237f575a34cbbd64` | PASS (fresh) | PASS (fresh) |
| World Series Baseball '95 (USA).gg | `e42930c5938c63c9ea1f03bdda6361f4eced09d2a544d62c1d2c9c7fdd7db88d` | PASS (fresh) | PASS (fresh) |
| World Series Baseball (USA) (Rev 1).gg | `8eb6eeafbb41623e1cd887f411388f073213d5fbc9e8d3d88272e9760c7ba769` | PASS (fresh) | PASS (fresh) |
| World Series Baseball (USA).gg | `9415f3a256756af63f221b44ae7190d50df7710d2eb369109ae665ee5cf5b987` | PASS (fresh) | PASS (fresh) |
| WWF Raw (USA, Europe).gg | `7c355c8e2f45f37053b93c8ddbb4d06e520a6fff4a72467abdbcebe7517af9ab` | PASS (fresh) | PASS (fresh) |
| WWF Wrestlemania - Steel Cage Challenge (USA, Europe).sms | `71d8d0769bf9c7d9339ead0319062d85a0e19411a17a938f58678b0b8efa7132` | PASS (fresh) | PASS (fresh) |
| X-Men (USA).gg | `34f97b4990d013c098455adb8af9cdf9bcea42a5e46b2b705202e68f5f8fb9a0` | PASS (fresh) | PASS (fresh) |
| X-Men - GameMaster's Legacy (USA, Europe) (Beta) (1994-08-10).gg | `fd4a71c09fa2923d6f776cd78bfe9eb92667444df1fec398c7633b0b2e91b977` | PASS (fresh) | PASS (fresh) |
| X-Men - GameMaster's Legacy (USA, Europe) (Beta) (1994-08-31).gg | `a7a15336b0b124ce0456542d37a5f3a829a4f5ee1a8dc114c9ff49e8fa472f0c` | PASS (fresh) | PASS (fresh) |
| X-Men - GameMaster's Legacy (USA, Europe) (Beta) (1994-09-06).gg | `afbd821ad1519364a047aa3f94e565e04b25bbf2a12cd4a57ec59a9379f19380` | PASS (fresh) | PASS (fresh) |
| X-Men - Gamemaster's Legacy (USA, Europe).gg | `32ebee00ce86f4b6e753d24f7b0919ed136a22e7ba5e60220a8850daf451f844` | PASS (fresh) | PASS (fresh) |
| X-Men - Mojo World (USA) (Beta) (1996-06-05).gg | `87ff1b332a3c97ee1a512cbeb6f38dfa316041178f7be6b66401bdcc9276a0b3` | PASS (fresh) | PASS (fresh) |
| X-Men - Mojo World (USA) (Beta) (1996-06-13).gg | `94818f793072c9eaddc0c69b6549c5cd428b9fb96c90e9a5b562f6c1e16ffd95` | PASS (fresh) | PASS (fresh) |
| X-Men - Mojo World (USA) (Beta) (1996-06-24).gg | `5570ad7ba2515e7a7f501055228f23a768f1913c2ca49501c99f15eae048ae17` | PASS (fresh) | PASS (fresh) |
| X-Men - Mojo World (USA) (Beta) (1996-06-25).gg | `78a643d513573a96044df5abc9ba7efed9f20d19ee25900c60157c171ecfda2b` | PASS (fresh) | PASS (fresh) |
| X-Men - Mojo World (USA) (Beta) (1996-06-27).gg | `9415d18e0741bac6bab7e26365852e4ba563824bcf760d7794843579ea96a59f` | PASS (fresh) | PASS (fresh) |
| X-Men - Mojo World (USA) (Beta) (1996-06-28).gg | `7a14f4312e059dc6ab4404a3c4833b04fdc0e1b7fd781e1f6bd83d9c7ef823c4` | PASS (fresh) | PASS (fresh) |
| X-Men - Mojo World (USA) (Beta) (1996-06-29).gg | `fc6a0317931cef68490a9abfb5f7c0844b489925ef5692f1c244a0092871673b` | PASS (fresh) | PASS (fresh) |
| X-Men - Mojo World (USA).gg | `3bc8ef7d95e0f13f8175fc5075250c048c63a1a8b3dcf86e787fae02ef358745` | PASS (fresh) | PASS (fresh) |
| Zool - Ninja of the 'Nth' Dimension (USA).gg | `1cd9cf147c6aea064db135b7b368c6caa9ab11c58e768e92a2a7da24ba860f9c` | PASS (fresh) | PASS (fresh) |
| Zoop (USA) (Beta).gg | `39f45245391cbde087cfa355656744c16361b038fb7cfba9022e4177ce25d965` | PASS (fresh) | PASS (fresh) |
| Zoop (USA).gg | `b498c92375738042937a409219e4084224e183cf37548ce7046c18369f8eea0a` | PASS (fresh) | PASS (fresh) |
