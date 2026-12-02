#include "ciphergg/core/video_vdp.hpp"
#include "ciphergg/core/system.hpp"
#include "ciphergg/api.h"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
static void reg(VideoVdp& v, unsigned r, unsigned value) {
    v.writeControl(std::uint8_t(value));
    v.writeControl(std::uint8_t(0x80|r));
}
static void vram(VideoVdp& v, unsigned a, unsigned value) {
    v.writeControl(std::uint8_t(a));
    v.writeControl(std::uint8_t(0x40|((a>>8)&63)));
    v.writeData(std::uint8_t(value));
}
static void cram(VideoVdp& v, unsigned a, unsigned value) {
    v.writeControl(std::uint8_t(a));v.writeControl(0xc0);v.writeData(std::uint8_t(value));
}
int main() {
    // Blank mode paints palette backdrop; it must not force black.
    {
        VideoVdp v; v.reset();reg(v,7,5);reg(v,1,0); // display disabled
        cram(v,(16+5)*2,0x0f);cram(v,(16+5)*2+1,0x00); // red
        v.clock(228*26);
        assert(v.framebuffer()[0]==0xffff0000u);
        assert(v.framebuffer()[159]==0xffff0000u);
        assert(v.framebuffer()[160]==0xffff0000u);
    }
    // VDP R10 reload/interrupt cadence: 2 -> interrupt every third line.
    {
        VideoVdp v;v.reset();reg(v,0,0x10);reg(v,10,2);
        v.clock(228);assert(v.peekLineCounter()==1 && !(v.peekIrqState()&2));
        v.clock(228);assert(v.peekLineCounter()==0 && !(v.peekIrqState()&2));
        v.clock(228);assert(v.peekLineCounter()==2 && (v.peekIrqState()&6)==6);
        const auto before=v.peekStatus();v.peekIrqState();assert(v.peekStatus()==before);
        v.readControl();assert((v.peekIrqState()&6)==0);
        v.clock(228*3);assert(v.peekLineCounter()==2 && (v.peekIrqState()&2));
    }
    // The scanline *after* the 192 active lines is still counted (line 192).
    {
        VideoVdp v;v.reset();reg(v,0,0x10);reg(v,10,192);
        for(unsigned i=0;i<192;++i)v.clock(228);
        assert((v.peekIrqState()&2)==0 && v.peekLineCounter()==0);
        v.clock(228);
        assert(v.peekIrqState()&2);
        v.readControl();
        v.clock(228*69);  // lines 193..261 reload the counter
        assert(v.scanline()==0);
        assert(v.peekLineCounter()==192 && !(v.peekIrqState()&2));
        v.clock(228);assert(v.peekLineCounter()==191);
    }
    // VRAM prefetch, control-register write, read buffer, wrap and CRAM alias.
    {
        VideoVdp v;v.reset();vram(v,0x3fff,0x78);vram(v,0,0x56);
        v.writeControl(0xff);v.writeControl(0x3f);
        assert(v.readData()==0x78);
        assert(v.readData()==0x56);
        // Writing data in VRAM read mode also populates the read buffer.
        v.writeControl(0x02);v.writeControl(0x40);v.writeData(0xa5);
        assert(v.readData()==0xa5);
        assert(v.peekVram(2)==0xa5);
        // Register writes do not silently corrupt VRAM.
        reg(v,8,0x55);assert(v.reg(8)==0x55);
        // CRAM addresses wrap within 64-byte GG palette RAM.
        cram(v,0x42,0xc3);assert(v.peekCram(2)==0); // even write only latches
        cram(v,0x43,0xf7);assert(v.peekCram(2)==0xc3 && v.peekCram(3)==7);
    }
    // Validate counter-wrap values that diagnostic ROMs can read on ports 7E/7F.
    {
        VideoVdp v;v.reset();assert(v.hcounter()==0);
        v.clock(196);assert(v.hcounter()==0x93);
        v.clock(2);assert(v.hcounter()==0xe9);
        v.clock(30);assert(v.hcounter()==0x00);
        v.clock(228*217);assert(v.vcounter()==218);
        v.clock(228);assert(v.vcounter()==213); // 0xDA -> 0xD5
    }
    // Exported read-only ABI additions must return sentinels for null handles.
    {
        assert(ciphergg_abi_version()==1);
        assert(ciphergg_debug_vdp_line_counter(nullptr)==0xff);
        assert(ciphergg_debug_vdp_irq_state(nullptr)==0xff);
        ciphergg_handle* p=ciphergg_create();assert(p);
        assert(ciphergg_debug_vdp_irq_state(p)==0);
        std::vector<std::uint8_t> rom(0x4000);
        // Explicitly program R10=0 rather than rely on pre-firmware
        // power-on register values in the skip-BIOS cartridge path.
        const std::uint8_t setup[]={0xaf,0xd3,0xbf,0x3e,0x8a,0xd3,0xbf,0x76};
        std::copy(std::begin(setup),std::end(setup),rom.begin());
        assert(ciphergg_load_rom_bytes(p,rom.data(),rom.size()));
        assert(ciphergg_run_frame(p));
        assert(ciphergg_debug_vdp_line_counter(p)==0);
        assert(ciphergg_debug_vdp_irq_state(p)&1);
        assert(ciphergg_debug_vdp_irq_state(p)&1);
        ciphergg_destroy(p);
    }
    std::cout << "CP08 VDP R10, blank backdrop, buffered ports, counter boundaries, ABI: PASS\n";
}
