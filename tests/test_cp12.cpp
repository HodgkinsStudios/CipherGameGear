// CP12 targeted accuracy regressions, synthetic ROM/RAM only.
#include "ciphergg/core/video_vdp.hpp"
#include "ciphergg/core/cpu_z80.hpp"
#include <array>
#include <cstdint>
#include <cassert>
#include <algorithm>
#include <iostream>
using namespace ciphergg::core;
namespace {
struct CpuHarness{
    CpuZ80 cpu;
    std::array<std::uint8_t,65536> ram{};
    void load(std::initializer_list<std::uint8_t> code){cpu.reset();ram.fill(0);std::copy(code.begin(),code.end(),ram.begin());}
    unsigned step(){return cpu.step([&](std::uint16_t a){return ram[a];},
        [&](std::uint16_t a,std::uint8_t b){ram[a]=b;},
        [](std::uint16_t){return std::uint8_t(0xff);},
        [](std::uint16_t,std::uint8_t){});}
};
void reg(VideoVdp& v,unsigned n,unsigned val){v.writeControl(std::uint8_t(val));v.writeControl(std::uint8_t(0x80|n));}
void vr(VideoVdp& v,unsigned address,unsigned val){v.writeControl(std::uint8_t(address));v.writeControl(std::uint8_t(0x40|(address>>8)));v.writeData(std::uint8_t(val));}
void sprite(VideoVdp& v,unsigned slot,unsigned x){
    vr(v,0x3f00+slot,255); // Y=255 wraps to physical line 0
    vr(v,0x3f80+slot*2,x);
    vr(v,0x3f81+slot*2,0);
}
}
int main(){
    CpuHarness z;
    // LD HL,nn does NOT set WZ. BIT (HL) must not derive X/Y from HL.
    z.load({0x21,0x00,0x28,0x36,0x00,0x37,0xcb,0x46});
    assert(z.step()==10 && z.cpu.memptr()==0);
    assert(z.step()==10 && z.cpu.memptr()==0);
    assert(z.step()==4 && z.step()==12);
    assert((z.cpu.registers().af&0xff)==(0x10|0x40|0x04|0x01));
    // A prior unrelated memory read modifies WZ, and therefore BIT (HL) XY.
    z.load({0x21,0x00,0x01,0x3a,0xff,0x27,0x37,0xcb,0x46});
    z.ram[0x0100]=0;
    assert(z.step()==10);
    assert(z.step()==13 && z.cpu.memptr()==0x2800);
    assert(z.step()==4 && z.step()==12);
    assert((z.cpu.registers().af&0xff)==(0x10|0x40|0x04|0x01|0x28));
    // Indexed CB memory BIT takes its XY from the indexed address high byte.
    z.load({0xdd,0x21,0x00,0x28,0xdd,0xcb,0xfe,0x46});
    z.ram[0x27fe]=0;
    assert(z.step()==14);
    assert(z.step()==20 && z.cpu.memptr()==0x27fe);
    assert((z.cpu.registers().af&0x28)==0x20); // 0x27 high: bit 5 set, bit 3 reset
    // WZ on common unprefixed control-flow paths, including untaken JP.
    z.load({0x3e,0x01,0xb7,0xca,0x34,0x12,0x18,0x02,0x00,0x00});
    assert(z.step()==7 && z.step()==4);
    assert(z.step()==10 && z.cpu.registers().pc==6 && z.cpu.memptr()==0x1234);
    assert(z.step()==12 && z.cpu.registers().pc==10 && z.cpu.memptr()==10);
    // The byte in A (not the full 16-bit address) supplies high WZ in LD (BC),A.
    z.load({0x01,0xff,0x3a,0x3e,0x2a,0x02,0x0a});
    assert(z.step()==10 && z.step()==7);
    assert(z.step()==7 && z.ram[0x3aff]==0x2a && z.cpu.memptr()==0x2a00);
    assert(z.step()==7 && z.cpu.memptr()==0x3b00 && (z.cpu.registers().af>>8)==0x2a);
    // ED arithmetic WZ must use original HL, not the new sum.
    z.load({0x21,0xff,0x12,0x01,0x01,0x00,0xed,0x4a});
    assert(z.step()==10 && z.step()==10 && z.step()==15);
    assert(z.cpu.registers().hl==0x1300 && z.cpu.memptr()==0x1300);
    // INI WZ advances from the pre-decrement BC value; OUTI from the
    // post-decrement BC value (the two block I/O families differ).
    z.load({0x01,0xfe,0x20,0x21,0x00,0x40,0xed,0xa2});
    assert(z.step()==10 && z.step()==10 && z.step()==16);
    assert(z.cpu.registers().bc==0x1ffe && z.cpu.memptr()==0x20ff);
    z.load({0x01,0xfe,0x20,0x21,0x00,0x40,0xed,0xa3});
    z.ram[0x4000]=0x7f;
    assert(z.step()==10 && z.step()==10 && z.step()==16);
    assert(z.cpu.registers().bc==0x1ffe && z.cpu.memptr()==0x1fff);
    // Displayed sprite collision should assert as the raster reaches the
    // collision, not only after all 228 CPU cycles of the line have elapsed.
    VideoVdp v;v.reset();reg(v,1,0x40);reg(v,5,0x7e);
    vr(v,0,0xff);
    sprite(v,0,50);sprite(v,1,50);sprite(v,2,90);sprite(v,3,90);
    vr(v,0x3f04,0xd0);
    v.clock(30);
    assert((v.peekStatus()&0x20)==0);
    v.clock(10);
    assert((v.peekStatus()&0x20)!=0);
    assert((v.readControl()&0x20)!=0);
    v.clock(10);
    assert((v.peekStatus()&0x20)==0); // no fabricated repeat at render EOF
    v.clock(15);
    assert((v.peekStatus()&0x20)!=0); // new collision near x=90
    v.clock(10); // finish the eight-pixel overlap span before clearing
    v.readControl();v.clock(228-75);
    assert((v.peekStatus()&0x20)==0);
    // Left physical 8-column blanking prevents masked sprite collision.
    VideoVdp mask;mask.reset();reg(mask,1,0x40);reg(mask,0,0x20);reg(mask,5,0x7e);
    vr(mask,0,0xf8);sprite(mask,0,3);sprite(mask,1,3);vr(mask,0x3f02,0xd0);
    mask.clock(228);
    assert((mask.peekStatus()&0x20)==0);
    // Raster chunking must be invariant across fine vs coarse clock calls.
    VideoVdp fine,coarse;fine.reset();coarse.reset();
    for(auto* p:{&fine,&coarse}){
        reg(*p,1,0x40);reg(*p,5,0x7e);
        vr(*p,0,0xff);sprite(*p,0,50);sprite(*p,1,50);
        vr(*p,0x3f02,0xd0);
    }
    coarse.clock(228u*3u);
    for(unsigned t=0;t<228u*3u;++t)fine.clock(1);
    assert(coarse.peekStatus()==fine.peekStatus());
    assert(coarse.scanline()==fine.scanline());
    assert(coarse.peekIrqState()==fine.peekIrqState());
    std::cout << "CP12 WZ/MEMPTR, indexed BIT flags, phased sprite collision/masking and clock splitting: PASS\n";
}
