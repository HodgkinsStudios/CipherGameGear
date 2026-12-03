# Public C ABI v1

The public interface is `include/ciphergg/api.h`. Link with `-Lbuild -lCipherGameGearCore` or load `libCipherGameGearCore.so` using `dlopen()`. The core API is C-compatible and owns its internal state; a frontend can have multiple independent handles but must not access one handle concurrently without external synchronization.

```c
#include "ciphergg/api.h"

int main(void) {
    if (ciphergg_abi_version() != CIPHERGG_ABI_VERSION) return 1;
    ciphergg_handle *gg = ciphergg_create();
    if (!gg) return 2;
    /* Call ciphergg_load_rom(gg, path) or ciphergg_load_rom_bytes(...). */
    /* Call ciphergg_set_input(), ciphergg_run_frame() and read framebuffer. */
    /* Call ciphergg_read_audio(gg, stereoBuffer, maxStereoFrames). */
    ciphergg_destroy(gg);
    return 0;
}
```

**ROM loading:** `ciphergg_load_rom` accepts raw `.gg`, `.bin`, `.rom`, `.sms` files and ZIP containing a supported ROM, selecting `.gg > .bin > .rom > .sms` deterministically. The ZIP reader supports stored and Deflate entries, checks CRC-32, enforces a maximum 8 MiB decompressed ROM and rejects encrypted, ZIP64 and multi-volume inputs. `ciphergg_load_rom_bytes` accepts a **raw ROM image**, not ZIP container bytes. Failed loads preserve the existing ROM. `ciphergg_load_bios_bytes` requires exactly 1,024 bytes.

**Frames and audio:** `ciphergg_framebuffer()` is a borrowed 160×144 `uint32_t` array in `0xFFRRGGBB` format. It must be copied before subsequent mutation/reset. `ciphergg_read_audio()` drains interleaved 48,000 Hz signed-16 stereo frames; the return value counts stereo *frames*, not individual samples.

**Persistent saves:** The optional SRAM methods (`ciphergg_sram_*`) expose 32,768 bytes. Optional 93C46 methods (`ciphergg_eeprom_*`) expose 128 bytes as 64 big-endian 16-bit words. The caller handles save files; reset does not clear cartridge battery backing. The frontend uses XDG app data, writing per-ROM saves atomically.

**Mapper/region:** `ciphergg_set_mapper()` accepts Sega, Codemasters, Korean, 93C46 or Korean dual-16K (5). Automatic (4) is the default and matches a normalized image CRC32 and size against known cartridge boards, falling back to Sega. Explicit mapper selections persist across loads until Automatic is selected. `ciphergg_get_mapper()` reports effective hardware; `ciphergg_get_mapper_selection()` reports the selected mode. Existing numeric values 0–4 and ABI version are unchanged. Region configuration selects the Japanese/overseas port signal.

**Link:** `ciphergg_link_connect(left,right)`, `ciphergg_link_disconnect(handle)`, `ciphergg_link_connected(handle)` and `ciphergg_run_linked_frame_pair(left,right)` are additive ABI v1 functions. Use the paired-frame scheduler for two linked cores, not unrelated single-instance frame calls. Link cable timing is experimental.

Read the header for each function's exact contract; `test_abi.c` and `test_dlopen.c` form the executable interoperability smoke checks. The Linux `.so` uses a version-script export map and a stable C ABI version **1**. Breaking public changes require an ABI bump.

## v0.3 additive host interfaces (ABI v1)

- `ciphergg_state_size`, `ciphergg_save_state`, `ciphergg_load_state`: opaque `GGS1` little-endian snapshots with checksum and cartridge CRC/size, BIOS CRC/size, effective/selected mapper identity. No host pointers, filesystem paths, or ROM/BIOS contents are serialized. The CPU/VDP/PSG/serial/EEPROM and audio FIFO are restored. Empty/linked handles and corrupt/mismatched states are rejected. Loading restores battery backing and marks it dirty. Use only with single disconnected handles. The frontend manages slot names and compressed rewind.
- `ciphergg_set_rom_patches`: at most 256 CPU-address ROM patches with optional compare (`-1` unconditional). Only mapped cartridge ROM reads are patched, not BIOS, RAM or EEPROM; original ROM bytes are unchanged. Patch configuration is host-owned and not in state blobs; new ROM loads clear patches.
- `ciphergg_write_memory`: direct internal work RAM write for PAR codes in `$C000–$FFF7`, without mapper-register side effects.
- `ciphergg_get_audio_mask`, `ciphergg_set_audio_mask`: four low bits select PSG tone 1/2/3 and noise; default `15`. Masking affects mix, not oscillator clocks or software stereo routing.

The state format is versioned independently of the C ABI. CipherSMS state/TAS files cannot be loaded by CipherGameGear.
