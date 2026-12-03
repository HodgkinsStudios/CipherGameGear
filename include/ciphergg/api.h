#ifndef CIPHERGG_API_H
#define CIPHERGG_API_H
#include <stddef.h>
#include <stdint.h>
#ifdef _WIN32
  #ifdef CIPHERGG_BUILD
    #define CIPHERGG_API __declspec(dllexport)
  #else
    #define CIPHERGG_API __declspec(dllimport)
  #endif
#else
  #define CIPHERGG_API __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* Stable, C-compatible boundary. Version bump for breaking changes. All owned data stays in core. */
#define CIPHERGG_ABI_VERSION 1u
#define CIPHERGG_WIDTH 160u
#define CIPHERGG_HEIGHT 144u
#define CIPHERGG_SAMPLE_RATE 48000u
#define CIPHERGG_BUTTON_UP      (1u<<0)
#define CIPHERGG_BUTTON_DOWN    (1u<<1)
#define CIPHERGG_BUTTON_LEFT    (1u<<2)
#define CIPHERGG_BUTTON_RIGHT   (1u<<3)
#define CIPHERGG_BUTTON_1       (1u<<4)
#define CIPHERGG_BUTTON_2       (1u<<5)
#define CIPHERGG_BUTTON_START   (1u<<6)
#define CIPHERGG_REGION_EXPORT 0
#define CIPHERGG_REGION_JAPAN 1
#define CIPHERGG_MAPPER_SEGA 0
#define CIPHERGG_MAPPER_CODEMASTERS 1
#define CIPHERGG_MAPPER_KOREAN 2
#define CIPHERGG_MAPPER_EEPROM93C46 3
#define CIPHERGG_MAPPER_AUTO 4
#define CIPHERGG_MAPPER_KOREAN_16K 5
#define CIPHERGG_STATE_EMPTY   0
#define CIPHERGG_STATE_READY   1
#define CIPHERGG_STATE_PAUSED  2
#define CIPHERGG_STATE_RUNNING 3
typedef struct ciphergg_handle ciphergg_handle;
CIPHERGG_API uint32_t ciphergg_abi_version(void);
CIPHERGG_API ciphergg_handle* ciphergg_create(void);
CIPHERGG_API void ciphergg_destroy(ciphergg_handle* handle);
/* Returns 1 on success, 0 on failure. Error text remains owned by handle. */
/* Loads raw .gg/.bin/.rom/.sms files or .zip files containing one of them.
   For archives, favors .gg, then .bin, .rom and .sms; only Stored/Deflate ZIPs.
   No ROM bytes are extracted to disk. Failed loads preserve the active ROM. */
CIPHERGG_API int ciphergg_load_rom(ciphergg_handle*, const char* utf8_path);
/* Raw ROM image bytes only (not ZIP container bytes). */
CIPHERGG_API int ciphergg_load_rom_bytes(ciphergg_handle*, const uint8_t* data, size_t length);
CIPHERGG_API int ciphergg_load_bios_bytes(ciphergg_handle*, const uint8_t* data, size_t length);
CIPHERGG_API const char* ciphergg_last_error(const ciphergg_handle*);
/* Default AUTO uses exact CRC32 + size; unknown ROMs use Sega.
   Valid 0..4; manual selections persist across ROM loads. Resets hardware,
   preserves ROM and cartridge SRAM. get_mapper reports the effective mapper. */
CIPHERGG_API int ciphergg_set_mapper(ciphergg_handle*, uint32_t mapper);
CIPHERGG_API uint32_t ciphergg_get_mapper(const ciphergg_handle*);
/* Returns AUTO (4) or the explicit selection (0..3), UINT32_MAX for null. */
CIPHERGG_API uint32_t ciphergg_get_mapper_selection(const ciphergg_handle*);
/* Native GG region bit 6 on port $00. Configuration survives Reset. */
CIPHERGG_API int ciphergg_set_region(ciphergg_handle*, uint32_t region);
CIPHERGG_API uint32_t ciphergg_get_region(const ciphergg_handle*);
CIPHERGG_API void ciphergg_reset(ciphergg_handle*);
CIPHERGG_API void ciphergg_set_paused(ciphergg_handle*, int paused);
CIPHERGG_API void ciphergg_set_input(ciphergg_handle*, uint32_t buttons);
CIPHERGG_API int ciphergg_state(const ciphergg_handle*);
/* Executes ~one 60 Hz frame if cart exists and not paused; 1 if executed. */
CIPHERGG_API int ciphergg_run_frame(ciphergg_handle*);
/* 160x144 pixels in 0xFFRRGGBB layout, row major, borrowed until next run/reset. */
CIPHERGG_API const uint32_t* ciphergg_framebuffer(const ciphergg_handle*);
/* Interleaved stereo signed 16-bit samples; returns frames removed from core FIFO. */
CIPHERGG_API size_t ciphergg_read_audio(ciphergg_handle*, int16_t* interleaved_lr, size_t max_frames);
/* Optional debug / regression interface. */
CIPHERGG_API uint8_t ciphergg_debug_read(const ciphergg_handle*, uint16_t address);
CIPHERGG_API uint16_t ciphergg_debug_pc(const ciphergg_handle*);
CIPHERGG_API uint64_t ciphergg_cpu_cycles(const ciphergg_handle*);
/* Optional additive ABI-v1 battery-backed RAM interface, opaque to frontends.
   32 KiB RAM survives ciphergg_reset(); caller persists it on a per-ROM basis.
   read returns required byte count even if output pointer is NULL.
   write accepts only exactly 32768 bytes. A failed write does not mutate RAM. */
CIPHERGG_API size_t ciphergg_sram_size(const ciphergg_handle*);
CIPHERGG_API size_t ciphergg_sram_export(const ciphergg_handle*, uint8_t* destination, size_t capacity);
CIPHERGG_API int ciphergg_sram_import(ciphergg_handle*, const uint8_t* source, size_t length);
CIPHERGG_API int ciphergg_sram_dirty(const ciphergg_handle*);
CIPHERGG_API void ciphergg_sram_mark_clean(ciphergg_handle*);
/* 93C46 Microwire EEPROM (optional cartridge board): 64 x 16 bit words.
   Save-file byte layout is word MSB then LSB (128 bytes total). This is an
   additive ABI-v1 interface; old SRAM APIs continue unchanged. */
CIPHERGG_API size_t ciphergg_eeprom_size(const ciphergg_handle*);
CIPHERGG_API size_t ciphergg_eeprom_export(const ciphergg_handle*,uint8_t*,size_t);
CIPHERGG_API int ciphergg_eeprom_import(ciphergg_handle*,const uint8_t*,size_t);
CIPHERGG_API int ciphergg_eeprom_dirty(const ciphergg_handle*);
CIPHERGG_API void ciphergg_eeprom_mark_clean(ciphergg_handle*);
/* Additive ABI v1 diagnostics; can be used by headless test harnesses. */
CIPHERGG_API uint32_t ciphergg_debug_unsupported_opcodes(const ciphergg_handle*);
CIPHERGG_API uint64_t ciphergg_debug_frame_number(const ciphergg_handle*);
/* Live, read-only diagnostic view (no mutation, no extra C++ ABI dependencies). */
CIPHERGG_API uint8_t ciphergg_debug_vdp_reg(const ciphergg_handle*, uint32_t reg_index);
CIPHERGG_API uint8_t ciphergg_debug_vdp_scanline(const ciphergg_handle*);
/* Pure inspection: unlike status I/O reads, these calls never ACK an IRQ. */
CIPHERGG_API uint8_t ciphergg_debug_vdp_status(const ciphergg_handle*);
CIPHERGG_API uint8_t ciphergg_debug_vdp_vram(const ciphergg_handle*, uint32_t address);
CIPHERGG_API uint8_t ciphergg_debug_vdp_cram(const ciphergg_handle*, uint32_t address);
CIPHERGG_API uint8_t ciphergg_debug_vdp_hcounter(const ciphergg_handle*);
/* Read-only R10 downcounter and IRQ flags: bit0=frame pending,
   bit1=line pending, bit2=IRQ output currently asserted. */
CIPHERGG_API uint8_t ciphergg_debug_vdp_line_counter(const ciphergg_handle*);
CIPHERGG_API uint8_t ciphergg_debug_vdp_irq_state(const ciphergg_handle*);
/* Additive ABI v1 link cable interface. Connect two independent handles;
   peer is non-owning and automatically detached when either is destroyed.
   For serial timing, advance BOTH consoles using run_linked_frame_pair;
   two independent run_frame() calls do not keep their clocks aligned. */
CIPHERGG_API int ciphergg_link_connect(ciphergg_handle* left, ciphergg_handle* right);
CIPHERGG_API void ciphergg_link_disconnect(ciphergg_handle* handle);
CIPHERGG_API int ciphergg_link_connected(const ciphergg_handle* handle);
CIPHERGG_API int ciphergg_run_linked_frame_pair(ciphergg_handle* left, ciphergg_handle* right);
/* Additive ABI-v1 frontend hooks. State format GGS1, rejects mismatched ROM/BIOS/mapper and linked handles. */
CIPHERGG_API size_t ciphergg_state_size(ciphergg_handle*);
CIPHERGG_API size_t ciphergg_save_state(ciphergg_handle*,uint8_t*,size_t);
CIPHERGG_API int ciphergg_load_state(ciphergg_handle*,const uint8_t*,size_t);
typedef struct ciphergg_rom_patch {uint16_t address;uint8_t value;int16_t compare;} ciphergg_rom_patch;
CIPHERGG_API int ciphergg_set_rom_patches(ciphergg_handle*,const ciphergg_rom_patch*,size_t);
CIPHERGG_API void ciphergg_write_memory(ciphergg_handle*,uint16_t,uint8_t);
CIPHERGG_API unsigned ciphergg_get_audio_mask(ciphergg_handle*);
CIPHERGG_API void ciphergg_set_audio_mask(ciphergg_handle*,unsigned);
#ifdef __cplusplus
}
#endif
#endif
