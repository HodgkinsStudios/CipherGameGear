#include "ciphergg/core/cpu_z80.hpp"
#include <array>
#include <cassert>
#include <vector>
#include <iostream>
using namespace ciphergg::core;
struct Rig {
 CpuZ80 cpu; std::array<uint8_t,65536> m{}; unsigned t=0;
 struct Event {char kind; unsigned addr,cycle,value;}; std::vector<Event> events;
 unsigned step(){t=0;events.clear();auto n=cpu.step([&](auto a){events.push_back({'r',a,t,m[a]});return m[a];},[&](auto a,auto v){events.push_back({'w',a,t,v});m[a]=v;},[](auto){assert(false);return uint8_t(0);},[](auto,auto){assert(false);},[&](auto n){t+=n;});assert(n==t);return n;}
 void nmi(){auto s=cpu.registers();cpu.requestNmi();assert(step()==11);assert(events.size()==3);assert(events[0].kind=='r'&&events[0].addr==s.pc&&events[0].cycle==3);assert(events[1].kind=='w'&&events[1].addr==uint16_t(s.sp-1)&&events[1].cycle==8&&events[1].value==(s.pc>>8));assert(events[2].kind=='w'&&events[2].addr==uint16_t(s.sp-2)&&events[2].cycle==11&&events[2].value==(s.pc&255));auto a=cpu.registers();assert(a.pc==0x66&&a.sp==uint16_t(s.sp-2)&&a.af==s.af&&a.iff2==s.iff2&&!a.iff1&&!a.halted&&a.r==((s.r&128)|((s.r+1)&127)));}
};
int main(){
 for(unsigned sp:{0u,1u,0xffu,0x1234u,0xffffu})for(unsigned pc:{0u,0x1234u,0xffffu}){
  Rig x; x.m[0]=0xc3;x.m[1]=pc&255;x.m[2]=pc>>8;assert(x.step()==10);x.cpu.initializeCartridgeStack(sp);x.m[pc]=0xd3;x.nmi();x.m[0x66]=0xed;x.m[0x67]=0x45;assert(x.step()==14);assert(x.cpu.registers().pc==pc&&x.cpu.registers().sp==sp);
 }
 {Rig x;x.m[0]=0xfb;x.m[1]=0x76;x.m[2]=0xd3;x.step();x.step();x.cpu.requestInterrupt(true);x.nmi();assert(x.cpu.registers().iff2);x.nmi();assert(x.cpu.registers().iff2);}
 for(unsigned r:{0x7fu,0xffu}){Rig x;x.m[0]=0x3e;x.m[1]=r-0;x.m[2]=0xed;x.m[3]=0x4f;x.step();x.step();assert(x.cpu.registers().r==r);x.nmi();assert(x.cpu.registers().r==(r&128));}
 {Rig x;x.m[0]=0xed;x.m[1]=0x56;x.m[2]=0xfb;x.m[3]=0;x.step();x.step();x.step();x.cpu.requestInterrupt(true);assert(x.step()==13);assert(x.events.size()==2&&x.events[0].kind=='w'&&x.events[0].cycle==10&&x.events[1].cycle==13);}
 std::cout<<"CP041 NMI discarded opcode read, stack order, wrap, RETN, HALT and IRQ priority PASS\n";
}
