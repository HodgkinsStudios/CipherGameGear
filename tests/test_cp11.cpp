#include "ciphergg/core/video_vdp.hpp"
#include "ciphergg/core/audio_psg.hpp"
#include "ciphergg/core/cpu_z80.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
namespace {
void reg(VideoVdp& v,unsigned r,unsigned x){v.writeControl(x);v.writeControl(0x80|r);}
void vram(VideoVdp& v,unsigned addr,unsigned x){v.writeControl(addr&255);v.writeControl(0x40|(addr>>8));v.writeData(x);}
std::vector<std::int16_t> audio(AudioPsg& p){std::vector<std::int16_t> v(p.queued()*2);assert(p.read(v.data(),v.size()/2)==v.size()/2);return v;}
struct Z80 {
 std::array<std::uint8_t,65536> mem{}; CpuZ80 cpu;
 unsigned step(){return cpu.step([&](std::uint16_t a){return mem[a];},[&](std::uint16_t a,std::uint8_t n){mem[a]=n;},
     [](std::uint16_t){return std::uint8_t(255);},[](std::uint16_t,std::uint8_t){});}
 void load(std::initializer_list<std::uint8_t> op){mem.fill(0);cpu.reset();std::copy(op.begin(),op.end(),mem.begin());}
};
}
int main(){
 // The video cache is prepared at the preceding scanline's HBlank.
 // SAT Y writes after that event must not delete sprites already selected
 // for the next line (the X and pixel-fetch phases remain approximate).
 {
    VideoVdp v;v.reset();reg(v,1,0x40);reg(v,5,0x7e);
    vram(v,0x3f00,0);vram(v,0x3f01,0);vram(v,0x3f02,0xd0);
    vram(v,0x3f80,48);vram(v,0x3f81,0);
    vram(v,0x3f82,48);vram(v,0x3f83,0);
    vram(v,0,0xff);
    v.clock(VideoVdp::kRasterEventCycle);
    assert(v.scanline()==0);
    vram(v,0x3f00,200);vram(v,0x3f01,200); // outside line 1 now
    v.clock(228*2-VideoVdp::kRasterEventCycle);
    assert((v.peekStatus()&0x20)!=0); // selected sprites still collide
    assert((v.readControl()&0x20)!=0 && !(v.readControl()&0x20));
 }
 // Nine sprite Y entries are detected before their output line starts,
 // regardless of LCD crop, transparent patterns or clipping.
 {
    VideoVdp v;v.reset();reg(v,1,0x40);reg(v,5,0x7e);
    for(unsigned s=0;s<9;s++)vram(v,0x3f00+s,0);
    vram(v,0x3f09,0xd0);
    v.clock(VideoVdp::kRasterEventCycle-1);
    assert(!(v.peekStatus()&0x40));
    v.clock(1);
    assert(v.scanline()==0 && (v.peekStatus()&0x40));
 }
 // Stateful audio must produce identical samples regardless of whether
 // clock() receives a large instruction chunk or a succession of small ones.
 {
    AudioPsg batch,fine;batch.reset();fine.reset();
    for(auto* p:{&batch,&fine}){
        p->write(0x84);p->write(0x06);p->write(0x90);
        p->write(0xc8);p->write(0x02);p->write(0xd3);
        p->write(0xe7);p->write(0xf2);p->setStereo(0x9f);
    }
    batch.clock(3579545/24);
    for(unsigned k=0;k<3579545u/24u;k+=7)fine.clock(std::min(7u,3579545u/24u-k));
    const auto b=audio(batch),f=audio(fine);
    assert(!b.empty() && b==f);
    std::cout<<"CP11 audio chunk invariance: "<<b.size()/2<<" stereo frames PASS\n";
 }
 // Prefix/interrupt timing, including R register M1 refresh behavior.
 {
    Z80 m;
    m.load({0xdd,0xcb,0x02,0x46,0xed,0x4f,0xed,0x57});
    m.mem[2]=0x02; // DDCB displacement is encoded at 2; no opcode corruption
    m.mem[3]=0x46;
    m.mem[0x0002]=0x02;
    m.mem[0x0003]=0x46;
    // Reset IX=0000; indexed BIT reads from the displacement itself.
    assert(m.step()==20 && m.cpu.registers().r==2);
    assert(m.cpu.registers().pc==4 && (m.cpu.registers().af&0x10));
    // ED 4F (LD R,A) consumes 9 T; ED 57 (LD A,I) consumes 9 T.
    assert(m.step()==9 && m.cpu.registers().pc==6);
    assert(m.step()==9 && m.cpu.registers().pc==8);
    assert(m.cpu.unsupported()==0);
 }
 // RETN must restore IFF1 saved by NMI, unlike RETI's external daisy chain
 // side effect, which the Game Gear hardware does not implement.
 {
    Z80 m;m.load({0xfb,0x00,0x76}); // EI, NOP, HALT
    m.mem[0x66]=0xed;m.mem[0x67]=0x45;
    assert(m.step()==4);assert(m.step()==4);assert(m.step()==4);
    m.cpu.requestNmi();
    assert(m.step()==11 && !m.cpu.registers().iff1 && m.cpu.registers().iff2);
    assert(m.step()==14 && m.cpu.registers().iff1 && m.cpu.registers().pc==3);
 }
 std::cout<<"CP11 previous-line SAT buffer, sprite overflow, CPU M1/interrupt: PASS\n";
}
