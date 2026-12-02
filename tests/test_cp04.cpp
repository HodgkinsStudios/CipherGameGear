#include "ciphergg/core/video_vdp.hpp"
#include "ciphergg/core/audio_psg.hpp"
#include "ciphergg/core/cpu_z80.hpp"
#include "ciphergg/core/system.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
static void reg(VideoVdp& v,unsigned r,unsigned value){v.writeControl(value);v.writeControl(0x80|r);}
static void vram(VideoVdp& v,unsigned address,unsigned value){
    v.writeControl(address&255);v.writeControl(0x40|((address>>8)&0x3f));v.writeData(value);
}
int main(){
    {
        VideoVdp v;v.reset();reg(v,1,0x40);reg(v,5,0x7e);
        // Two opaque sprites collide at x=3 on hidden top scanline zero.
        vram(v,0,255); // pattern bitplane0
        vram(v,0x3f00,255);vram(v,0x3f01,255);vram(v,0x3f02,0xd0);
        vram(v,0x3f80,3);vram(v,0x3f81,0);vram(v,0x3f82,3);vram(v,0x3f83,0);
        v.clock(228);
        assert((v.readControl()&0x20)!=0);
        assert((v.readControl()&0x20)==0); // read-to-clear
    }
    {
        VideoVdp v;v.reset();reg(v,1,0x40);reg(v,5,0x7e);
        for(unsigned s=0;s<9;s++){vram(v,0x3f00+s,255);vram(v,0x3f80+s*2,s*9);vram(v,0x3f81+s*2,0);}
        vram(v,0x3f09,0xd0);v.clock(228);assert((v.readControl()&0x40)!=0);
    }
    {
        AudioPsg a;a.reset();
        // Tone channel 0, 10 PSG clocks per half-wave. Stereo left only.
        a.write(0x8a);a.write(0x00);a.write(0x90);a.setStereo(0x10);
        a.clock(3579545/30);
        std::vector<std::int16_t> pcm(48000*2);
        auto frames=a.read(pcm.data(),pcm.size()/2);
        assert(frames>=1599 && frames<=1601);
        bool positive=false,negative=false;
        for(unsigned i=0;i<frames;i++){
            assert(pcm[i*2+1]==0);
            positive|=pcm[i*2]>0;negative|=pcm[i*2]<0;
        }
        assert(positive&&negative);
        a.setStereo(0x00);a.clock(3579545/100);
        frames=a.read(pcm.data(),pcm.size()/2);
        // The first sample can contain a fractional pre-mute interval.
        // All samples after that must be silent; right was already muted.
        assert(frames>1 && pcm[1]==0);
        for(unsigned i=2;i<frames*2;i++)assert(pcm[i]==0);
    }
    {
        // Block transfer must source F5 from sum bit 1, not bit 5.
        std::array<std::uint8_t,65536> ram{};
        std::uint8_t op[]={0x3e,0x00,0x21,0x00,0x20,0x11,0x00,0x30,0x01,0x01,0x00,0xed,0xa0};
        for(unsigned i=0;i<sizeof(op);i++)ram[i]=op[i];ram[0x2000]=0x02;
        CpuZ80 cpu;
        auto tick=[&](){return cpu.step([&](std::uint16_t adr){return ram[adr];},
            [&](std::uint16_t adr,std::uint8_t v){ram[adr]=v;},
            [](std::uint16_t){return std::uint8_t(0);},[](std::uint16_t,std::uint8_t){});};
        for(int i=0;i<4;i++)tick();assert(tick()==16);
        assert(ram[0x3000]==2 && (cpu.registers().af&0x20)!=0);
    }
    {
        // Refresh register advances during HALT M1 refresh cycles and IRQ ACK.
        std::array<std::uint8_t,65536> mem{};
        mem[0]=0xfb;mem[1]=0x76; // EI / HALT
        CpuZ80 cpu;
        auto run=[&](){return cpu.step([&](std::uint16_t a){return mem[a];},
              [&](std::uint16_t a,std::uint8_t v){mem[a]=v;},
              [](std::uint16_t){return std::uint8_t(255);},[](std::uint16_t,std::uint8_t){});};
        assert(run()==4);assert(run()==4);
        const auto r=cpu.registers().r;
        assert(run()==4 && cpu.registers().r==((r+1)&127));
        cpu.requestInterrupt(true);
        assert(run()==13 && cpu.registers().pc==0x38);
    }
    {
        // IM2 interrupt acknowledge requires 19 T-states and an 8-bit bus vector.
        std::array<std::uint8_t,65536> mem{};
        mem[0]=0xed;mem[1]=0x5e; // IM 2
        mem[2]=0xfb;mem[3]=0x00; // EI / NOP
        mem[0xff]=0x34;mem[0x100]=0x12;
        CpuZ80 cpu;
        auto run=[&](){return cpu.step([&](std::uint16_t a){return mem[a];},
              [&](std::uint16_t a,std::uint8_t v){mem[a]=v;},
              [](std::uint16_t){return std::uint8_t(255);},[](std::uint16_t,std::uint8_t){});};
        assert(run()==8);assert(run()==4);assert(run()==4);
        cpu.requestInterrupt(true);
        assert(run()==19 && cpu.registers().pc==0x1234);
    }
    std::cout<<"CP04 VDP-hidden-status, PSG-clock/stereo, block-flag, IRQ/HALT tests: PASS\n";
}
