#include "ciphergg/core/cpu_z80.hpp"
#include <array>
#include <cassert>
#include <algorithm>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
struct Fixture {
    CpuZ80 cpu; std::array<std::uint8_t,65536> ram{};
    std::vector<unsigned> reads,writes,ports; unsigned data=0;
    void load(std::initializer_list<std::uint8_t> code){std::copy(code.begin(),code.end(),ram.begin());}
    unsigned step(){reads.clear();writes.clear();ports.clear();return cpu.step([&](auto a){reads.push_back(a);return ram[a];},[&](auto a,auto v){writes.push_back(a);ram[a]=v;},[&](auto p){ports.push_back(p);return std::uint8_t(0x5a);},[&](auto p,auto v){ports.push_back(p);data=v;});}
};
int main(){
    for(unsigned op: {0xa3u,0xabu,0xb3u,0xbbu,0xa2u,0xaau,0xb2u,0xbau}){
        Fixture f;f.load({0x01,0xbe,0x02,0x21,0x00,0xc0,0xed,std::uint8_t(op)});f.ram[0xc000]=0x7e;f.step();f.step();
        assert(f.step()==(op>=0xb0?21:16));assert(f.ports.size()==1);
        assert(f.ports[0]==((op&1)?0x01be:0x02be));assert(f.cpu.registers().bc==0x01be);
        if(op&1)assert(f.data==0x7e);else assert(f.ram[0xc000]==0x5a);
    }
    for(auto prefix: {0u,0xddu,0xfdu}){
        Fixture f;f.load({0x31,0xff,0xff,0x21,0x34,0x12});unsigned pos=6;
        if(prefix){f.ram[pos++]=prefix;f.ram[pos++]=0x21;f.ram[pos++]=0x34;f.ram[pos++]=0x12;f.ram[pos++]=prefix;}
        f.ram[pos]=0xe3;f.step();f.step();if(prefix)f.step();
        f.ram[0xffff]=0x78;f.ram[0]=0x56;
        assert(f.step()==(prefix?23:19));assert(f.reads[f.reads.size()-2]==0xffff&&f.reads.back()==0);
        assert((f.writes==std::vector<unsigned>{0,0xffff}));assert(f.ram[0]==0x12&&f.ram[0xffff]==0x34);assert(f.cpu.registers().sp==0xffff);
        assert((prefix==0?f.cpu.registers().hl:prefix==0xdd?f.cpu.registers().ix:f.cpu.registers().iy)==0x5678);
    }
    {Fixture f;f.load({0xfb,0x00,0x00});f.ram[0x66]=0xed;f.ram[0x67]=0x45;f.step();f.step();f.cpu.requestNmi();assert(f.step()==11);assert(!f.cpu.registers().iff1&&f.cpu.registers().iff2);f.cpu.requestNmi();assert(f.step()==11);assert(f.cpu.registers().iff2);assert(f.step()==14);assert(f.cpu.registers().iff1);}
    {Fixture f;f.load({0x2a,0xff,0xff});f.ram[0xffff]=0x34;assert(f.step()==16);assert((f.reads==std::vector<unsigned>{0,1,2,0xffff,0}));assert(f.cpu.registers().hl==0x2a34);}
    std::cout<<"CP21 Z80 block I/O address, exchange bus order, nested NMI, wrapping word reads PASS\n";
}
