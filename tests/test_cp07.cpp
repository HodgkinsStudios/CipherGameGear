#include "ciphergg/core/video_vdp.hpp"
#include "ciphergg/core/system.hpp"
#include "ciphergg/api.h"
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
static void reg(VideoVdp& v,unsigned r,unsigned n){v.writeControl(n);v.writeControl(0x80|r);}
static void vram(VideoVdp& v,unsigned address,unsigned n){v.writeControl(address&255);v.writeControl(0x40|((address>>8)&63));v.writeData(n);}
static void cram(VideoVdp& v,unsigned address,unsigned n){v.writeControl(address);v.writeControl(0xc0);v.writeData(n);}
int main(){
    // The LCD begins at physical pixel 48. With horizontal scroll 0,
    // tile column 6 (even=red) is displayed. With scroll 8, column 5
    // (odd=green) is displayed instead.
    VideoVdp v;v.reset();reg(v,1,0x40);reg(v,2,0x0e);
    for(unsigned row=0;row<8;row++){
        vram(v,row*4,0xff);vram(v,32+row*4+1,0xff);
    }
    cram(v,2,0x0f);cram(v,3,0);cram(v,4,0xf0);cram(v,5,0);
    for(unsigned y=0;y<28;y++)for(unsigned x=0;x<32;x++){
        const unsigned addr=0x3800+(y*32+x)*2;
        vram(v,addr,x&1);vram(v,addr+1,0);
    }
    v.clock(228*24);    // just before visible scanline 24
    v.clock(96);        // already inside scanline 24
    reg(v,8,8);         // update horizontal scroll mid-scanline
    v.clock(228-96);   // complete line 24
    assert(v.framebuffer()[0]==0xffff0000u); // old scroll used for line 24
    v.clock(228);      // complete line 25
    assert(v.framebuffer()[160]==0xff00ff00u); // new scroll applied to line 25
    // Game Gear-specific I/O mirroring regression using a synthetic Z80 ROM.
    std::vector<std::uint8_t> rom(0x8000);
    const std::uint8_t program[]={0xdb,0xc0,0x32,0x00,0xc0,
                                  0xdb,0xc2,0x32,0x01,0xc0,
                                  0xdb,0xdc,0x32,0x02,0xc0,0x76};
    std::copy(std::begin(program),std::end(program),rom.begin());
    System sys;assert(sys.loadRomBytes(rom.data(),rom.size()).ok);
    Controls buttons{};buttons.button1=true;sys.ports().setControls(buttons);
    sys.runFrame();
    const auto c0=sys.bus().read(0xc000),c2=sys.bus().read(0xc001),dc=sys.bus().read(0xc002);
    assert((c0&0x10)==0 && c2==0xff && dc==c0);
    // New debug interface permits deterministic test-ROM verdict extraction.
    // It is strictly read-only, and status inspection cannot clear VDP IRQ.
    auto* api=ciphergg_create();assert(api);
    std::vector<std::uint8_t> diagnostic(0x8000);
    const std::uint8_t prog[]={0x3e,0x01,0xd3,0xbf,0x3e,0x40,0xd3,0xbf,
                               0x3e,0xa5,0xd3,0xbe,0x3e,0x02,0xd3,0xbf,
                               0x3e,0xc0,0xd3,0xbf,0x3e,0xf0,0xd3,0xbe,0x3e,0x00,0xd3,0xbe,0x76};
    std::copy(std::begin(prog),std::end(prog),diagnostic.begin());
    assert(ciphergg_load_rom_bytes(api,diagnostic.data(),diagnostic.size()));
    assert(ciphergg_run_frame(api));
    assert(ciphergg_debug_vdp_vram(api,1)==0xa5);
    assert(ciphergg_debug_vdp_cram(api,2)==0xf0);
    assert(ciphergg_debug_vdp_status(api)&0x80);
    assert(ciphergg_debug_vdp_status(api)&0x80); // read does NOT clear status
    assert(ciphergg_debug_vdp_vram(api,16384)==0xff);
    assert(ciphergg_debug_vdp_cram(api,64)==0xff);
    ciphergg_destroy(api);
    // Region bit 6 of Game Gear I/O port 0 is a hardware property,
    // unrelated to Start bit 7 and persistent across console Reset.
    System exportConsole;
    std::vector<std::uint8_t> regionRom(16384);
    const std::uint8_t regionProgram[]={0xdb,0x00,0x32,0x04,0xc0,0x76};
    std::copy(std::begin(regionProgram),std::end(regionProgram),regionRom.begin());
    assert(exportConsole.loadRomBytes(regionRom.data(),regionRom.size()).ok);
    exportConsole.runFrame();
    assert((exportConsole.bus().read(0xc004)&0x40)!=0);
    exportConsole.ports().setJapaneseRegion(true);
    exportConsole.reset();
    exportConsole.runFrame();
    assert((exportConsole.bus().read(0xc004)&0x40)==0);
    auto* regionApi=ciphergg_create();assert(regionApi);
    assert(ciphergg_get_region(regionApi)==CIPHERGG_REGION_EXPORT);
    assert(ciphergg_set_region(regionApi,CIPHERGG_REGION_JAPAN));
    assert(!ciphergg_set_region(regionApi,7));
    assert(ciphergg_get_region(regionApi)==CIPHERGG_REGION_JAPAN);
    ciphergg_destroy(regionApi);
    std::cout<<"CP07 scanline H-scroll, GG I/O decode, read-only VDP diagnostics: PASS\n";
}
