#include "ciphergg/core/system.hpp"
#include <array>
#include <cassert>
#include <algorithm>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
struct Trace {
    CpuZ80 cpu;std::array<std::uint8_t,65536> mem{};unsigned time=0;
    struct Event {char type;unsigned addr,time;};std::vector<Event> events;
    unsigned step(){time=0;events.clear();auto t=cpu.step([&](auto a){events.push_back({'r',a,time});return mem[a];},[&](auto a,auto v){events.push_back({'w',a,time});mem[a]=v;},[&](auto p){events.push_back({'i',p,time});return std::uint8_t(0x55);},[&](auto p,auto){events.push_back({'o',p,time});},[&](auto n){time+=n;});assert(t==time);return t;}
    void load(std::initializer_list<std::uint8_t> data){std::copy(data.begin(),data.end(),mem.begin());}
    void last(char type,unsigned addr,unsigned t){auto e=events.back();assert(e.type==type&&e.addr==addr&&e.time==t);}
};
int main(){
    {Trace x;x.load({0xd3,0xbe,0xdb,0x7e});assert(x.step()==11);x.last('o',0xbe,11);assert(x.events[0].time==3&&x.events[1].time==7);assert(x.step()==11);x.last('i',0x7e,11);}
    {Trace x;x.load({0x01,0xbe,0x02,0x21,0x00,0xc0,0xed,0xb3});x.step();x.step();assert(x.step()==21);x.last('o',0x1be,16);assert(x.events[2].time==12);}
    {Trace x;x.load({0x31,0x00,0xc0,0xcd,0x09,0x00});x.step();assert(x.step()==17);x.last('w',0xbffe,17);assert(x.events[3].time==14);}
    {Trace x;x.load({0xdd,0x21,0x00,0xc0,0xdd,0x36,0x02,0x42,0xdd,0x34,0x02,0xdd,0xcb,0x02,0x06});x.step();assert(x.step()==19);x.last('w',0xc002,19);assert(x.mem[0xc002]==0x42);assert(x.step()==23);x.last('w',0xc002,23);assert(x.mem[0xc002]==0x43);assert(x.step()==23);x.last('w',0xc002,23);assert(x.mem[0xc002]==0x86);}
    {Trace x;x.load({0xfb,0x00});x.step();x.step();x.cpu.requestNmi();assert(x.step()==11);x.last('w',0xfffd,11);assert(x.events.size()==3 && x.events[0].type=='r' && x.events[0].addr==2 && x.events[0].time==3 && x.events[1].time==8);}
    { // Input samples V-counter after the I/O phase crosses the line event.
        System s;std::vector<std::uint8_t> rom(0x4000,0);rom[52]=0xdb;rom[53]=0x7e;assert(s.loadRomBytes(rom.data(),rom.size()).ok);
        for(unsigned i=0;i<52;i++)assert(s.stepInstruction()==4);
        assert(s.cpu().cycles()==208&&s.video().vcounter()==0);
        assert(s.stepInstruction()==11);assert((s.cpu().registers().af>>8)==1);assert(s.ports().cycles()==s.cpu().cycles());
    }
    // Cover every base, CB, ED, DD, FD and DDCB opcode with clock accounting.
    unsigned cases=0;
    for(unsigned p:{0u,0xcbu,0xedu,0xddu,0xfdu,0xddcbu,0xfdcbu})for(unsigned op=0;op<256;op++){
        Trace x;unsigned n=0;if(p>255){x.mem[n++]=p>>8;x.mem[n++]=p&255;x.mem[n++]=0;}else if(p)x.mem[n++]=p;
        x.mem[n]=op;x.step();assert(x.cpu.cycles()==x.time);++cases;
    }
    std::cout<<"CP22 timed transfers, V-counter phase and "<<cases<<" opcode clock budgets PASS\n";
}
