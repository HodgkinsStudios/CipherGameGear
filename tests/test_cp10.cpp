// CP10 independent, synthetic-only hardware regression tests; no distributed BIOS/ROMs.
#include "ciphergg/core/video_vdp.hpp"
#include "ciphergg/core/audio_psg.hpp"
#include "ciphergg/core/cpu_z80.hpp"
#include <array>
#include <cassert>
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
namespace {
void cram(VideoVdp& v, unsigned addr, unsigned data){
    v.writeControl(std::uint8_t(addr));v.writeControl(0xc0);v.writeData(std::uint8_t(data));
}
struct CpuRunner {
    CpuZ80 cpu; std::array<std::uint8_t,65536> mem{};
    void program(std::initializer_list<std::uint8_t> code){cpu.reset();mem.fill(0);std::copy(code.begin(),code.end(),mem.begin());}
    unsigned step(){return cpu.step([&](std::uint16_t a){return mem[a];},
        [&](std::uint16_t a,std::uint8_t n){mem[a]=n;},
        [](std::uint16_t){return std::uint8_t(0xff);},[](std::uint16_t,std::uint8_t){});}
};
unsigned parity(unsigned n){unsigned odd=0;for(unsigned i=0;i<8;i++)odd^=(n>>i)&1;return !odd;}
unsigned expectedDaa(unsigned value,unsigned before){
    constexpr unsigned S=0x80,Z=0x40,H=0x10,P=0x04,N=0x02,C=0x01;
    bool negative=(before&N)!=0,carry=(before&C)!=0;
    unsigned correction=0;
    if((before&H) || (!negative && (value&15)>9))correction|=6;
    if(carry || (!negative && value>0x99)){correction|=0x60;carry=true;}
    unsigned result=(value+(negative?-int(correction):int(correction)))&255;
    return (negative?N:0)|(carry?C:0)|((value^result)&H)|(result&(S|0x28))|
        (result?0:Z)|(parity(result)?P:0);
}
void testDaa(){
    CpuRunner m; unsigned cases=0;
    for(unsigned v=0;v<256;++v)for(unsigned flags=0;flags<8;++flags){
        unsigned f=((flags&1)?0x10:0)|((flags&2)?2:0)|((flags&4)?1:0);
        // Create A,F directly using POP AF, then execute DAA (0x27).
        m.program({0x31,0x00,0x80,0xf1,0x27});
        m.mem[0x8000]=std::uint8_t(f);m.mem[0x8001]=std::uint8_t(v);
        assert(m.step()==10);assert(m.step()==10);assert(m.step()==4);
        const unsigned actual=m.cpu.registers().af;
        unsigned before=expectedDaa(v,f);
        assert((actual&255)==before);
        ++cases;
    }
    assert(cases==2048);
    std::cout<<"DAA reference cases: "<<cases<<" PASS\n";
}
void testEdAliases(){
    CpuRunner m;unsigned cases=0;
    for(unsigned op=0;op<256;op++){
        const unsigned x=op>>6,y=(op>>3)&7,z=op&7;
        if(x==1 || (x==2 && y>=4 && z<=3))continue; // meaningful ED instructions
        m.program({0xed,std::uint8_t(op),0x76});
        assert(m.step()==8);
        assert(m.cpu.registers().pc==2);
        assert(m.cpu.registers().r==2);
        assert(m.cpu.unsupported()==0);
        assert(m.step()==4 && m.cpu.registers().halted);
        ++cases;
    }
    assert(cases==176); // 256 - 64 ED x=1 - 16 block operations
    std::cout<<"ED unused/alias NOP codes: "<<cases<<" PASS\n";
}
void testCramCommit(){
    VideoVdp v;v.reset();
    cram(v,0,0xf3);assert(v.peekCram(0)==0 && v.peekCram(1)==0);
    cram(v,2,0xa5);assert(v.peekCram(0)==0 && v.peekCram(2)==0);
    cram(v,1,0xff); // odd address commits most recently latched even byte, masking blue high bits
    assert(v.peekCram(0)==0xa5 && v.peekCram(1)==0x0f);
    cram(v,3,0x02);assert(v.peekCram(2)==0xa5 && v.peekCram(3)==2);
    cram(v,0x40,0x2e);assert(v.peekCram(0)==0xa5);
    cram(v,0x7f,0x04);assert(v.peekCram(62)==0x2e && v.peekCram(63)==4);
    // Clearing a pending VRAM register command does not clear the GG CRAM latch.
    cram(v,8,0x91);v.readControl();cram(v,9,0x03);
    assert(v.peekCram(8)==0x91 && v.peekCram(9)==3);
    v.reset();assert(v.peekCram(0)==0 && v.peekCram(8)==0);
    std::cout<<"CRAM even/odd latch commit, alias and reset: PASS\n";
}
void testPsgTone(){
    // The integrated SN76489 treats periods 0 and 1 as a constant output.
    // Period 2 still alternates, proving that ordinary square waves work.
    for(unsigned period:{0u,1u,2u,10u}){
        AudioPsg p;p.reset();p.write(std::uint8_t(0x80|(period&15)));p.write(std::uint8_t((period>>4)&63));
        p.write(0x90);p.setStereo(0x10);
        p.clock(3579545/20);
        std::vector<std::int16_t> audio(48000*2);
        std::size_t n=p.read(audio.data(),48000);assert(n>=2399 && n<=2401);
        bool positive=false,negative=false;
        for(unsigned i=64;i<n;i++){
            positive|=audio[i*2]>0;negative|=audio[i*2]<0;
            assert(audio[i*2+1]==0);
        }
        if(period<=1){assert(positive && !negative);}else assert(positive && negative);
    }
    std::cout<<"PSG constant-output and square-wave/stereo PCM: PASS\n";
}
}
int main(){testCramCommit();testPsgTone();testEdAliases();testDaa();std::cout<<"CP10 focused regressions: PASS\n";}
