#include "ciphergg/core/cpu_z80.hpp"
#include "ciphergg/core/system.hpp"
#include <array>
#include <cassert>
#include <iostream>
using namespace ciphergg::core;
int main(){
    std::array<std::uint8_t,65536> mem{};
    CpuZ80 cpu;
    auto rd=[&](std::uint16_t a){return mem[a];};
    auto wr=[&](std::uint16_t a,std::uint8_t b){mem[a]=b;};
    auto ip=[](std::uint16_t){return std::uint8_t(0xa5);};
    auto op=[](std::uint16_t,std::uint8_t){};
    // LD B,3 ; INC A ; DJNZ loop (should execute 3 increments)
    const std::uint8_t program[]={0x06,0x03,0x3e,0x00,0x3c,0x10,0xfd,0x76};
    std::copy(std::begin(program),std::end(program),mem.begin());
    for(int i=0;i<9;i++)cpu.step(rd,wr,ip,op);
    assert((cpu.registers().af>>8)==3);
    assert((cpu.registers().bc>>8)==0);
    assert(cpu.registers().halted);
    // CB bit and rotate behavior
    cpu.reset();mem.fill(0);const unsigned char rotate[]={0x3e,0x81,0xcb,0x07,0x76};
    std::copy(std::begin(rotate),std::end(rotate),mem.begin());
    cpu.step(rd,wr,ip,op);cpu.step(rd,wr,ip,op);
    assert((cpu.registers().af>>8)==3);
    assert(cpu.registers().af&1);
    // Call, return and stack.
    cpu.reset();mem.fill(0);mem[0]=0xcd;mem[1]=0x10;mem[2]=0;mem[0x10]=0x3e;mem[0x11]=0x5a;mem[0x12]=0xc9;
    assert(cpu.step(rd,wr,ip,op)==17);
    assert(cpu.registers().pc==0x10);
    cpu.step(rd,wr,ip,op);cpu.step(rd,wr,ip,op);
    assert(cpu.registers().pc==3);assert((cpu.registers().af>>8)==0x5a);
    // EI, IRQ response and IM1 vector; EI defers one instruction.
    cpu.reset();mem.fill(0);mem[0]=0xfb;mem[1]=0;mem[2]=0;cpu.requestInterrupt(true);
    cpu.step(rd,wr,ip,op);cpu.step(rd,wr,ip,op);cpu.step(rd,wr,ip,op);
    assert(cpu.registers().pc==0x38);
    assert(cpu.registers().sp==0xfffd);
    // IX load/store and indexed CB rotate.
    cpu.reset();mem.fill(0);
    const unsigned char idx[]={0xdd,0x21,0x00,0x20,0xdd,0x36,0x01,0x80,0xdd,0xcb,0x01,0x06};
    std::copy(std::begin(idx),std::end(idx),mem.begin());
    for(int i=0;i<3;i++)cpu.step(rd,wr,ip,op);
    assert(mem[0x2001]==1);
    assert(cpu.unsupported()==0);
    // Port system: start/joypad active low, VRAM registers, palette and frame counter.
    System system;
    auto rom=std::vector<std::uint8_t>(32768,0);rom[0]=0x18;rom[1]=0xfe;
    assert(system.loadRomBytes(rom.data(),rom.size()).ok);
    Controls buttons;buttons.start=true;buttons.button1=true;system.ports().setControls(buttons);
    assert(system.ports().start()==0x7f);
    assert(!(system.ports().joy()&0x10));
    VideoVdp v;v.reset();
    v.writeControl(0x12);v.writeControl(0x40);v.writeData(0x5a);
    assert(v.peekVram(0x12)==0x5a);
    v.writeControl(0x40);v.writeControl(0x81); // reg 1 = 0x40 (enable display)
    assert(v.reg(1)==0x40);
    v.clock(228*192);assert(v.scanline()==192);
    assert(v.interrupt()==false); // frame IRQ disabled by register 1 bit 5
    assert(v.readControl()&0x80);
    AudioPsg p;p.reset();p.write(0x90);p.write(0x80);p.write(0x08);p.clock(35795);
    assert(p.queued()>0);
    std::array<std::int16_t,2048> audio{};assert(p.read(audio.data(),1024)>0);
    std::cout<<"Hardware and instruction smoke tests: PASS\n";
}
