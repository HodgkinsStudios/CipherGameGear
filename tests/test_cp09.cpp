#include "ciphergg/core/video_vdp.hpp"
#include "ciphergg/core/cpu_z80.hpp"
#include "ciphergg/core/system.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
namespace {
void reg(VideoVdp& v,unsigned r,unsigned data){v.writeControl(std::uint8_t(data));v.writeControl(std::uint8_t(0x80|r));}
struct Machine {
    std::array<std::uint8_t,65536> mem{};
    CpuZ80 cpu;
    unsigned tick(){return cpu.step([&](std::uint16_t a){return mem[a];},[&](std::uint16_t a,std::uint8_t d){mem[a]=d;},
        [](std::uint16_t){return std::uint8_t(0xff);},[](std::uint16_t,std::uint8_t){});}
    void program(std::initializer_list<std::uint8_t> code){mem.fill(0);cpu.reset();std::copy(code.begin(),code.end(),mem.begin());}
};
constexpr unsigned S=0x80,Z=0x40,Y=0x20,H=0x10,X=0x08,P=0x04,N=0x02,C=0x01;
unsigned arithmetic8(unsigned lhs,unsigned rhs,unsigned carry,unsigned opcode){
    const bool sub=opcode==0x90||opcode==0x98||opcode==0xb8;
    const unsigned actualCarry=(opcode==0x88||opcode==0x98)?carry:0;
    const int full=sub?int(lhs)-int(rhs)-int(actualCarry):int(lhs)+int(rhs)+int(actualCarry);
    const unsigned result=unsigned(full)&255;
    const unsigned xy=opcode==0xb8?rhs:result;
    unsigned f=(result&0x80?S:0)|(result?0:Z)|(xy&(X|Y))|(sub?N:0);
    if(((lhs&15) + (sub ? 0u : (rhs&15)) + (sub ? 0u : actualCarry))>15 && !sub)f|=H;
    if(sub && int(lhs&15)-int(rhs&15)-int(actualCarry)<0)f|=H;
    const bool overflow=sub?((int(lhs^rhs)&int(lhs^result)&128)!=0):((int(~(lhs^rhs))&int(lhs^result)&128)!=0);
    if(overflow)f|=P;
    if(full<0 || full>255)f|=C;
    return f;
}
unsigned arithmetic16(unsigned lhs,unsigned rhs,unsigned cy,bool sub){
    const int full=sub?int(lhs)-int(rhs)-int(cy):int(lhs)+int(rhs)+int(cy);
    const unsigned res=unsigned(full)&0xffff;
    unsigned f=((res>>8)&(S|X|Y))|(res?0:Z)|(sub?N:0);
    if(sub?int(lhs&4095)-int(rhs&4095)-int(cy)<0:((lhs&4095)+(rhs&4095)+cy)>4095)f|=H;
    if(sub?((lhs^rhs)&(lhs^res)&0x8000):((~(lhs^rhs))&(lhs^res)&0x8000))f|=P;
    if(full<0||full>65535)f|=C;
    return f;
}
}
int main(){
    // Counter changes before the scanline boundary; reading the status port
    // clears the pending IRQ but does not alter R10's downcounter.
    {
        VideoVdp v;v.reset();reg(v,0,0x10);reg(v,10,0);
        v.clock(VideoVdp::kRasterEventCycle-1);
        assert(v.scanline()==0 && (v.peekIrqState()&2)==0 && v.vcounter()==0);
        v.clock(1);assert(v.scanline()==0 && (v.peekIrqState()&6)==6 && v.vcounter()==1);
        const unsigned latched=v.peekLineCounter();
        v.readControl();assert(v.peekLineCounter()==latched && (v.peekIrqState()&6)==0);
        v.clock(228-VideoVdp::kRasterEventCycle);
        assert(v.scanline()==1);
        v.clock(VideoVdp::kRasterEventCycle-1);assert(!(v.peekIrqState()&2));
        v.clock(1);assert(v.scanline()==1 && (v.peekIrqState()&2));
        // Crossing several raster events in one call must equal fine stepping.
        VideoVdp coarse,fine;coarse.reset();fine.reset();reg(coarse,10,3);reg(fine,10,3);
        coarse.clock(228*270+53);
        for(unsigned i=0;i<228*270+53;++i)fine.clock(1);
        assert(coarse.scanline()==fine.scanline());
        assert(coarse.peekLineCounter()==fine.peekLineCounter());
        assert(coarse.peekIrqState()==fine.peekIrqState());
        assert(coarse.frameNumber()==fine.frameNumber());
    }
    // The GG/SMS $7F port returns a held H counter captured by TH rising.
    // Exercise the real CPU->IO decode with a synthetic, local ROM.
    {
        System sys;
        std::array<std::uint8_t,0x4000> rom{};
        const std::vector<std::uint8_t> code={
            0x3e,0x00, 0xd3,0x3f, // TH low
            0x3e,0x20, 0xd3,0x3f, // TH high: latch
            0xdb,0x7f, 0x32,0x00,0xc0, // record first H
            0xdb,0x7f, 0x32,0x01,0xc0, // still held
            0x3e,0x00, 0xd3,0x3f, // TH low
            0x3e,0x20, 0xd3,0x3f, // TH high: re-latch
            0xdb,0x7f, 0x76 // read and HALT
        };
        std::copy(code.begin(),code.end(),rom.begin());
        assert(sys.loadRomBytes(rom.data(),rom.size()).ok);
        for(unsigned i=0;i<4;i++)sys.stepInstruction();
        const auto held=sys.video().hcounterPort();
        for(unsigned i=0;i<4;i++)sys.stepInstruction();
        assert(sys.bus().read(0xc000)==held && sys.bus().read(0xc001)==held);
        for(unsigned i=0;i<4;i++)sys.stepInstruction();
        assert(sys.video().hcounterPort()!=held);
        sys.stepInstruction();
        assert((sys.cpu().registers().af>>8)==sys.video().hcounterPort());
    }
    // With display off a pair of overlapping sprite pixels cannot set the
    // collision flag, even if their SAT entries are still present.
    {
        VideoVdp v;v.reset();reg(v,5,0x7e);reg(v,1,0);
        auto wr=[&](unsigned address,unsigned value){v.writeControl(address&255);v.writeControl(0x40|((address>>8)&63));v.writeData(value);};
        const unsigned sat=(0x7e&0x7e)<<7;
        wr(sat,24);wr(sat+1,24);wr(sat+2,0xd0);
        wr(sat+0x80,48);wr(sat+0x81,0);
        wr(sat+0x82,48);wr(sat+0x83,0);
        wr(0,0xff);
        v.clock(228*26);
        assert((v.peekStatus()&0x20)==0);
        reg(v,1,0x40);v.clock(228*262);
        assert((v.peekStatus()&0x20)!=0);
    }
    // Independently computed S Z H PV N C, undocumented X/Y flags, and
    // opcodes ADD/ADC/SUB/SBC/CP across carry and boundary values.
    {
        Machine m;
        const std::array<unsigned,14> values={0,1,2,7,15,16,39,63,127,128,129,143,254,255};
        unsigned cases=0;
        for(unsigned op:{0x80u,0x88u,0x90u,0x98u,0xb8u})
          for(auto lhs:values)for(auto rhs:values)for(unsigned cy=0;cy<=1;cy++){
            m.program({0x3e,std::uint8_t(lhs),0x06,std::uint8_t(rhs),std::uint8_t(cy?0x37:0xb7),std::uint8_t(op)});
            assert(m.tick()==7 && m.tick()==7 && m.tick()==4);
            assert(m.tick()==4);
            assert((m.cpu.registers().af&255)==arithmetic8(lhs,rhs,cy,op));
            const auto actual=m.cpu.registers().af>>8;
            assert(actual==(op==0xb8?lhs:unsigned((op==0x90||op==0x98)?
                   (lhs-rhs-((op==0x98)?cy:0)):(lhs+rhs+((op==0x88)?cy:0)))&255));
            assert(m.cpu.unsupported()==0);
            ++cases;
          }
        assert(cases==1960);
        // ED 42 and ED 4A 16-bit SBC/ADC HL,BC flag + T-state checks.
        for(unsigned lhs:{0u,1u,0x7fffu,0x8000u,0xffffu})
          for(unsigned rhs:{0u,1u,0x7fffu,0x8000u,0xffffu})
            for(unsigned carry=0;carry<2;carry++)for(bool sub:{false,true}){
              m.program({0x21,std::uint8_t(lhs),std::uint8_t(lhs>>8),0x01,
                         std::uint8_t(rhs),std::uint8_t(rhs>>8),std::uint8_t(carry?0x37:0xb7),
                         0xed,std::uint8_t(sub?0x42:0x4a)});
              assert(m.tick()==10 && m.tick()==10 && m.tick()==4 && m.tick()==15);
              if(m.cpu.registers().hl!=std::uint16_t(sub?(lhs-rhs-carry):(lhs+rhs+carry))) {
                std::cerr<<"16-bit mismatch lhs="<<lhs<<" rhs="<<rhs<<" carry="<<carry<<" sub="<<sub<<" actual="<<m.cpu.registers().hl<<" expected="<<std::uint16_t(sub?(lhs-rhs-carry):(lhs+rhs+carry))<<"\n";std::abort();}
              assert((m.cpu.registers().af&255)==arithmetic16(lhs,rhs,carry,sub));
            }
        // BIT n,(HL): undocumented XY come from high address byte.
        // Populate MEMPTR = 0x2800 using LD A,(0x27ff).  The XY
        // flags of BIT (HL) come from WZ, NOT directly from HL.
        m.program({0x21,0x00,0x28,0x36,0x00,0x3a,0xff,0x27,0x37,0xcb,0x46});
        assert(m.tick()==10 && m.tick()==10 && m.tick()==13 && m.tick()==4 && m.tick()==12);
        assert((m.cpu.registers().af&255)==(H|Z|P|C|X|Y));
        // Base and indexed 16-bit absolute memory transfer T states.
        m.program({0x21,0x34,0x12,0x22,0x00,0x40,0xdd,0x21,0x00,0x30,
                   0xdd,0x22,0x02,0x40,0xdd,0x2a,0x00,0x40});
        assert(m.tick()==10);
        assert(m.tick()==16 && m.mem[0x4000]==0x34 && m.mem[0x4001]==0x12);
        assert(m.tick()==14);
        assert(m.tick()==20 && m.mem[0x4002]==0 && m.mem[0x4003]==0x30);
        assert(m.tick()==20 && m.cpu.registers().ix==0x1234);
        std::cout<<"CP09 CPU reference cases: "<<cases<<" 8-bit and 100 16-bit: PASS\n";
    }
    std::cout<<"CP09 raster HINT phase, TH H-counter latch, sprite blanking: PASS\n";
}
