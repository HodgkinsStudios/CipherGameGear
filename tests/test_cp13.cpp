// CP13 synthetic Z80 bus-vector/Q-latch and VDP raster regressions.
#include "ciphergg/core/cpu_z80.hpp"
#include "ciphergg/core/video_vdp.hpp"
#include <array>
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <initializer_list>
using namespace ciphergg::core;
namespace {
struct Machine {
    CpuZ80 cpu;
    std::array<std::uint8_t,65536> mem{};
    void program(std::initializer_list<std::uint8_t> p){cpu.reset();mem.fill(0);std::copy(p.begin(),p.end(),mem.begin());}
    unsigned step(){return cpu.step([&](std::uint16_t a){return mem[a];},
        [&](std::uint16_t a,std::uint8_t v){mem[a]=v;},
        [](std::uint16_t){return std::uint8_t(0xff);},
        [](std::uint16_t,std::uint8_t){});}
    unsigned f()const{return cpu.registers().af&255;}
};
}
int main(){
    Machine x;
    // NMOS Q: a flag-changing operation immediately before SCF supplies
    // X/Y only from A, not from the flags set by the preceding BIT.
    x.program({0x06,0x28,0x3e,0x00,0xcb,0x40,0x37});
    assert(x.step()==7 && x.step()==7 && x.step()==8);
    assert((x.f()&0x28)==0x28 && (x.cpu.flagLatchQ()&0x28)==0x28);
    assert(x.step()==4 && (x.f()&0x28)==0 && (x.f()&1));
    // A flag-preserving instruction clears Q; SCF then ORs A and old X/Y.
    x.program({0x06,0x28,0x3e,0x00,0xcb,0x40,0x00,0x37});
    assert(x.step()==7 && x.step()==7 && x.step()==8);
    assert(x.step()==4 && x.cpu.flagLatchQ()==0);
    assert(x.step()==4 && (x.f()&0x28)==0x28);
    // A DD prefix before SCF itself acts as a flag-preserving instruction.
    x.program({0x06,0x28,0x3e,0,0xcb,0x40,0xdd,0x37});
    assert(x.step()==7 && x.step()==7 && x.step()==8);
    assert(x.step()==8 && (x.f()&0x28)==0x28);
    // POP AF changes F without setting the Q latch; documented X/Y then
    // propagate through SCF/CCF even if A==0.
    x.program({0x31,0x00,0x80,0xf1,0x37,0x3f});
    x.mem[0x8000]=0x28;x.mem[0x8001]=0;
    assert(x.step()==10 && x.step()==10);
    assert((x.f()&0x28)==0x28 && x.cpu.flagLatchQ()==0);
    assert(x.step()==4 && (x.f()&0x29)==0x29);
    assert(x.step()==4 && (x.f()&0x11)==0x10); // CCF old C -> H, new C=0
    // IM0 external opcode RST $10: PC is not fetched/advanced, ack adds 2T.
    x.program({0xfb,0x00,0x00});x.cpu.setInterruptDataBus(0xd7);
    assert(x.step()==4 && x.step()==4);
    x.cpu.requestInterrupt(true);
    assert(x.step()==13 && x.cpu.registers().pc==0x10);
    assert(x.cpu.registers().sp==0xfffd && x.mem[0xfffd]==2 && x.mem[0xfffe]==0);
    // IM0 NOP from the data bus: PC and stack unchanged (6T total).
    x.program({0xfb,0x00,0x76});x.cpu.setInterruptDataBus(0x00);
    assert(x.step()==4 && x.step()==4);
    x.cpu.requestInterrupt(true);
    assert(x.step()==6 && x.cpu.registers().pc==2 && x.cpu.registers().sp==0xffff);
    // IM0 multi-byte opcode: first byte injected, immediate bytes in memory.
    x.program({0xfb,0x00,0x34,0x12});x.cpu.setInterruptDataBus(0xc3);
    assert(x.step()==4 && x.step()==4);
    x.cpu.requestInterrupt(true);
    assert(x.step()==12 && x.cpu.registers().pc==0x1234);
    // IM2 data-bus-supplied vector, including 16-bit vector-table wrap.
    x.program({0x3e,0x20,0xed,0x47,0xed,0x5e,0xfb,0x00});
    x.cpu.setInterruptDataBus(0x5e);
    assert(x.step()==7 && x.step()==9 && x.step()==8 && x.step()==4 && x.step()==4);
    x.mem[0x205e]=0x9a;x.mem[0x205f]=0x87;
    x.cpu.requestInterrupt(true);
    assert(x.step()==19 && x.cpu.registers().pc==0x879a);
    x.program({0x3e,0xff,0xed,0x47,0xed,0x5e,0xfb,0x00});
    assert(x.step()==7 && x.step()==9 && x.step()==8 && x.step()==4 && x.step()==4);
    x.mem[0xffff]=0x56;x.mem[0]=0x34;
    x.cpu.requestInterrupt(true);
    assert(x.step()==19 && x.cpu.registers().pc==0x3456);
    // CP13 probes the approximate CP12 frame IRQ boundary but intentionally
    // does not move it to an unverified HBlank offset: that caused a
    // reproducible long-boot regression in the full ROM corpus.
    VideoVdp v;
    v.reset();v.writeControl(0x60);v.writeControl(0x81);
    v.clock(191u*228u+VideoVdp::kRasterEventCycle-1);
    assert(v.scanline()==191 && (v.peekStatus()&0x80)==0);
    v.clock(1);
    assert(v.scanline()==191 && (v.peekStatus()&0x80)==0);
    v.clock(228u-VideoVdp::kRasterEventCycle);
    assert(v.scanline()==192 && (v.peekStatus()&0x80) && v.interrupt());
    assert(v.readControl()&0x80);
    assert(!v.interrupt() && v.consumeFrame());
    // The same scanline must not reassert VBlank after status is cleared.
    v.clock(228u);
    assert(!(v.peekStatus()&0x80));
    VideoVdp coarse,fine;
    coarse.reset();fine.reset();
    coarse.clock(228u*193u);
    for(unsigned j=0;j<228u*193u;++j)fine.clock(1);
    assert(coarse.peekStatus()==fine.peekStatus());
    assert(coarse.scanline()==fine.scanline());
    assert(coarse.consumeFrame()==fine.consumeFrame());
    // The CPU is not fully bus-cycle accurate; these tests validate the
    // interrupt data-bus contract and internal flag state, not real devices.
    std::cout<<"CP13 NMOS Q, SCF/CCF, IM0/IM2, VDP phase safeguard: PASS\n";
}
