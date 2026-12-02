#include "ciphergg/core/system.hpp"
#include <cassert>
#include <cstdio>
#include <vector>
using namespace ciphergg::core;
int main(){
    // Raw hardware reset does not pretend the firmware has executed.
    VideoVdp v;v.reset();for(unsigned i=0;i<16;++i)assert(v.reg(i)==0);
    std::vector<uint8_t> rom(0x8000,0);
    // Enable interrupts and HALT before initializing the VDP frame IRQ;
    // a firmware-compatible entry must retain R1 frame IRQ enable.
    rom[0]=0xf3;rom[1]=0xed;rom[2]=0x56;rom[3]=0xfb;rom[4]=0x76;
    rom[5]=0x18;rom[6]=0xfd;
    const uint8_t isr[]={0xdb,0xbf,0x32,0x00,0xc1,0xfb,0xed,0x4d};
    for(unsigned i=0;i<sizeof isr;++i)rom[0x38+i]=isr[i];
    System s;assert(s.loadRomBytes(rom.data(),rom.size()).ok);
    const uint8_t expected[]={0x16,0xa0,0xff,0xff,0xff,0xff,0xff,0,0,0,0xff};
    for(unsigned i=0;i<sizeof expected;++i)assert(s.video().reg(i)==expected[i]);
    assert(s.video().peekIrqState()==0); // no synthetic pending IRQ
    assert(s.cpu().registers().sp==0xdff0 && !s.bus().biosEnabled());
    assert(s.runFrame());assert(s.bus().read(0xc100)&0x80); // real frame IRQ
    s.reset();for(unsigned i=0;i<sizeof expected;++i)assert(s.video().reg(i)==expected[i]);
    assert(s.loadBiosImage(std::vector<uint8_t>(1024,0)).ok);
    for(unsigned i=0;i<16;++i)assert(s.video().reg(i)==0);
    assert(s.bus().biosEnabled() && s.cpu().registers().sp==0xffff);
    std::puts("CP030 cartridge-entry VDP profile, raw BIOS reset, actual frame interrupt PASS");
}
