#include "ciphergg/core/cpu_z80.hpp"
#include <array>
#include <vector>
#include <cassert>
#include <iostream>
using namespace ciphergg::core;
struct Rig {
    CpuZ80 cpu;std::array<std::uint8_t,65536> m{};unsigned time=0;
    struct Event {char kind;unsigned address,cycle;};std::vector<Event> ev;
    unsigned step(){time=0;ev.clear();auto n=cpu.step([&](auto a){ev.push_back({'r',a,time});return m[a];},[&](auto a,auto v){ev.push_back({'w',a,time});m[a]=v;},[](auto){return std::uint8_t(0xff);},[](auto,auto){assert(false);},[&](auto n){time+=n;});assert(n==time);return n;}
};
int main(){
    { Rig x;x.m[0]=0x76;x.m[1]=0xd3;assert(x.step()==4 && x.cpu.registers().pc==1 && x.cpu.registers().halted);
      for(unsigned i=0;i<257;++i){auto r=x.cpu.registers().r;assert(x.step()==4);assert(x.ev.size()==1 && x.ev[0].kind=='r' && x.ev[0].address==1 && x.ev[0].cycle==3);assert(x.cpu.registers().pc==1 && x.cpu.registers().halted);assert(x.cpu.registers().r==((r&128)|((r+1)&127)));}
      x.cpu.requestNmi();assert(x.step()==11);assert(!x.cpu.registers().halted && x.cpu.registers().pc==0x66);assert(x.m[0xfffd]==1 && x.m[0xfffe]==0);
    }
    for(unsigned op:{0x57u,0x5fu})for(unsigned mode:{0u,1u,2u})for(unsigned delay:{0u,1u}){
      Rig x;x.m[0]=0xed;x.m[1]=mode==0?0x46:mode==1?0x56:0x5e;x.m[2]=0xfb;x.m[3]=0xed;x.m[4]=op;x.m[5]=0;x.m[0xff]=0x34;x.m[0x100]=0x12;
      assert(x.step()==8);assert(x.step()==4);assert(x.step()==9);const auto af=x.cpu.registers().af;assert(af&4);
      if(delay)assert(x.step()==4);
      x.cpu.requestInterrupt(true);assert(x.step()==(mode==2?19:13));assert(x.cpu.registers().af==(delay?af:(af&~4u)));assert(!x.cpu.registers().iff1 && !x.cpu.registers().iff2);
    }
    // An NMI leaves IFF2 intact, unlike a maskable interrupt.
    {Rig x;x.m[0]=0xfb;x.m[1]=0xed;x.m[2]=0x57;x.step();x.step();assert(x.cpu.registers().af&4);x.cpu.requestNmi();x.step();assert(x.cpu.registers().af&4);assert(x.cpu.registers().iff2);}
    // Disabled INT must not alter P/V; NOP consumes the previous-instruction marker.
    {Rig x;x.m[0]=0xed;x.m[1]=0x57;x.step();assert(!(x.cpu.registers().af&4));x.cpu.requestInterrupt(true);assert(x.step()==4);assert(x.cpu.registers().pc==3);}
    // Reset clears the pending LD A,I/R history.
    {Rig x;x.m[0]=0xfb;x.m[1]=0xed;x.m[2]=0x5f;x.step();x.step();x.cpu.reset();assert(!x.cpu.registers().iff2 && x.cpu.cycles()==0);}
    std::cout<<"CP038 HALT dummy fetch/refresh and NMOS LD A,I/R INT parity race PASS\n";
}
