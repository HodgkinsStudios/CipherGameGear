#include "ciphergg/api.h"
#include "ciphergg/core/system.hpp"
#include <new>
#include <cstring>
#include <string>
#include <vector>
struct ciphergg_handle {ciphergg::core::System system;std::string error;};
extern "C" {
uint32_t ciphergg_abi_version(void){return CIPHERGG_ABI_VERSION;}
ciphergg_handle* ciphergg_create(void){return new(std::nothrow)ciphergg_handle;}
void ciphergg_destroy(ciphergg_handle* p){delete p;}
int ciphergg_load_rom(ciphergg_handle* p,const char* path){
    if(!p)return 0;
    if(!path||!*path){p->error="ROM path is empty";return 0;}
    try{auto r=p->system.loadRom(std::filesystem::u8path(path));p->error=r.ok?"":r.message;return r.ok?1:0;}
    catch(...){p->error="Cannot open ROM path";return 0;}
}
int ciphergg_load_rom_bytes(ciphergg_handle* p,const uint8_t* bytes,size_t count){
    if(!p)return 0;
    try{auto r=p->system.loadRomBytes(bytes,count);p->error=r.ok?"":r.message;return r.ok?1:0;}
    catch(...){p->error="Cannot load ROM (allocation failed)";return 0;}
}
int ciphergg_load_bios_bytes(ciphergg_handle* p,const uint8_t* b,size_t n){
    if(!p)return 0;
    if(!b||n!=1024){p->error="Game Gear BIOS must be 1,024 bytes";return 0;}
    try{auto r=p->system.loadBiosImage(std::vector<uint8_t>(b,b+n));p->error=r.ok?"":r.message;return r.ok?1:0;}
    catch(...){p->error="Cannot load BIOS";return 0;}
}
const char* ciphergg_last_error(const ciphergg_handle* p){return p?p->error.c_str():"Invalid handle";}
int ciphergg_set_mapper(ciphergg_handle* p,uint32_t m){if(!p||m>CIPHERGG_MAPPER_KOREAN_16K)return 0; if(m==CIPHERGG_MAPPER_AUTO)p->system.setMapperAuto();else p->system.setMapper(static_cast<ciphergg::core::MapperKind>(m));return 1;}
uint32_t ciphergg_get_mapper_selection(const ciphergg_handle* p){return p&&p->system.mapperAuto()?CIPHERGG_MAPPER_AUTO:ciphergg_get_mapper(p);}
uint32_t ciphergg_get_mapper(const ciphergg_handle* p){return p?static_cast<uint32_t>(p->system.bus().mapper()):UINT32_MAX;}
int ciphergg_set_region(ciphergg_handle* p,uint32_t region){if(!p||region>1)return 0;p->system.ports().setJapaneseRegion(region==1);return 1;}
uint32_t ciphergg_get_region(const ciphergg_handle* p){return p?(p->system.ports().japaneseRegion()?1u:0u):UINT32_MAX;}
void ciphergg_reset(ciphergg_handle* p){if(p)p->system.reset();}
void ciphergg_set_paused(ciphergg_handle* p,int v){if(p){if(v)p->system.pause();else p->system.resume();}}
void ciphergg_set_input(ciphergg_handle* p,uint32_t n){if(!p)return;ciphergg::core::Controls x;
    x.up=n&CIPHERGG_BUTTON_UP;x.down=n&CIPHERGG_BUTTON_DOWN;x.left=n&CIPHERGG_BUTTON_LEFT;x.right=n&CIPHERGG_BUTTON_RIGHT;
    x.button1=n&CIPHERGG_BUTTON_1;x.button2=n&CIPHERGG_BUTTON_2;x.start=n&CIPHERGG_BUTTON_START;
    p->system.ports().setControls(x);
}
int ciphergg_state(const ciphergg_handle* p){if(!p||!p->system.romLoaded())return CIPHERGG_STATE_EMPTY;
    return p->system.state()==ciphergg::core::RunState::Paused?CIPHERGG_STATE_PAUSED:CIPHERGG_STATE_READY;
}
int ciphergg_run_frame(ciphergg_handle* p){return p&&p->system.runFrame()?1:0;}
const uint32_t* ciphergg_framebuffer(const ciphergg_handle* p){return p?p->system.video().framebuffer():nullptr;}
size_t ciphergg_read_audio(ciphergg_handle* p,int16_t* dst,size_t count){return p?p->system.audio().read(dst,count):0;}
uint8_t ciphergg_debug_read(const ciphergg_handle* p,uint16_t a){return p?p->system.bus().read(a):0xff;}
uint16_t ciphergg_debug_pc(const ciphergg_handle* p){return p?p->system.cpu().registers().pc:0;}
uint64_t ciphergg_cpu_cycles(const ciphergg_handle* p){return p?p->system.cpu().cycles():0;}
size_t ciphergg_sram_size(const ciphergg_handle* p){return p && p->system.romLoaded() ? ciphergg::core::Bus::sramSize() : 0;}
size_t ciphergg_sram_export(const ciphergg_handle* p,uint8_t* output,size_t count){
    if(!p || !p->system.romLoaded())return 0;
    const size_t size=ciphergg::core::Bus::sramSize();
    if(output&&count>=size)std::memcpy(output,p->system.bus().sramData(),size);
    return size;
}
int ciphergg_sram_import(ciphergg_handle* p,const uint8_t* src,size_t n){
    return p && p->system.romLoaded() && p->system.bus().loadSram(src,n);
}
int ciphergg_sram_dirty(const ciphergg_handle* p){return p && p->system.bus().sramDirty();}
void ciphergg_sram_mark_clean(ciphergg_handle* p){if(p)p->system.bus().clearSramDirty();}
size_t ciphergg_eeprom_size(const ciphergg_handle* p){return p&&p->system.romLoaded()&&p->system.bus().mapper()==ciphergg::core::MapperKind::Eeprom93c46?128:0;}
size_t ciphergg_eeprom_export(const ciphergg_handle* p,uint8_t* dst,size_t n){return ciphergg_eeprom_size(p)?p->system.bus().eeprom().save(dst,n):0;}
int ciphergg_eeprom_import(ciphergg_handle* p,const uint8_t* src,size_t n){return p&&ciphergg_eeprom_size(p)&&p->system.bus().eeprom().load(src,n);}
int ciphergg_eeprom_dirty(const ciphergg_handle* p){return p&&ciphergg_eeprom_size(p)&&p->system.bus().eeprom().dirty();}
void ciphergg_eeprom_mark_clean(ciphergg_handle* p){if(p)p->system.bus().eeprom().clearDirty();}

uint32_t ciphergg_debug_unsupported_opcodes(const ciphergg_handle* p){return p?p->system.cpu().unsupported():0;}
uint64_t ciphergg_debug_frame_number(const ciphergg_handle* p){return p?p->system.video().frameNumber():0;}
uint8_t ciphergg_debug_vdp_reg(const ciphergg_handle* p,uint32_t n){return p && n<16?p->system.video().reg(n):0xff;}
uint8_t ciphergg_debug_vdp_scanline(const ciphergg_handle* p){return p?uint8_t(p->system.video().scanline()):0xff;}
uint8_t ciphergg_debug_vdp_status(const ciphergg_handle* p){return p?p->system.video().peekStatus():0xff;}
uint8_t ciphergg_debug_vdp_vram(const ciphergg_handle* p,uint32_t address){return p&&address<16384?p->system.video().peekVram(address):0xff;}
uint8_t ciphergg_debug_vdp_cram(const ciphergg_handle* p,uint32_t address){return p&&address<64?p->system.video().peekCram(address):0xff;}
uint8_t ciphergg_debug_vdp_hcounter(const ciphergg_handle* p){return p?p->system.video().hcounter():0xff;}
uint8_t ciphergg_debug_vdp_line_counter(const ciphergg_handle* p){return p?p->system.video().peekLineCounter():0xff;}
uint8_t ciphergg_debug_vdp_irq_state(const ciphergg_handle* p){return p?p->system.video().peekIrqState():0xff;}
int ciphergg_link_connect(ciphergg_handle* left,ciphergg_handle* right){
    if(!left || !right || left==right)return 0;
    left->system.ports().connect(right->system.ports());return 1;
}
void ciphergg_link_disconnect(ciphergg_handle* p){if(p)p->system.ports().disconnect();}
int ciphergg_link_connected(const ciphergg_handle* p){return p&&p->system.ports().connected();}
int ciphergg_run_linked_frame_pair(ciphergg_handle* left,ciphergg_handle* right){
    if(!left || !right || left==right)return 0;
    return ciphergg::core::System::runLinkedFramePair(left->system,right->system);
}

size_t ciphergg_state_size(ciphergg_handle* p){try{return p?p->system.saveState().size():0;}catch(...){return 0;}}
size_t ciphergg_save_state(ciphergg_handle* p,uint8_t* out,size_t n){try{if(!p)return 0;auto b=p->system.saveState();if(b.empty()||!out||n<b.size())return 0;std::memcpy(out,b.data(),b.size());return b.size();}catch(...){return 0;}}
int ciphergg_load_state(ciphergg_handle* p,const uint8_t* b,size_t n){try{return p&&p->system.loadState(b,n);}catch(...){return 0;}}
int ciphergg_set_rom_patches(ciphergg_handle* p,const ciphergg_rom_patch* b,size_t n){try{if(!p||n>256||(n&&!b))return 0;std::vector<ciphergg::core::RomPatch> v;for(size_t i=0;i<n;++i){if(b[i].address>=0xc000||b[i].compare< -1||b[i].compare>255)return 0;v.push_back({b[i].address,b[i].value,b[i].compare});}p->system.bus().setPatches(std::move(v));return 1;}catch(...){return 0;}}
void ciphergg_write_memory(ciphergg_handle* p,uint16_t a,uint8_t v){if(p)p->system.bus().cheatRam(a,v);}
unsigned ciphergg_get_audio_mask(ciphergg_handle* p){return p?p->system.audio().mask():0;}
void ciphergg_set_audio_mask(ciphergg_handle* p,unsigned m){if(p)p->system.audio().setMask(m);}
}
