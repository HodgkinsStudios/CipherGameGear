#include "ciphergg/core/cpu_z80.hpp"
#include <array>
#include <cassert>
#include <iostream>
using namespace ciphergg::core;
struct Rig {
    CpuZ80 cpu;std::array<uint8_t,65536> m{};unsigned input=0,port=0,output=0;
    unsigned step(){return cpu.step([&](uint16_t a){return m[a];},[&](uint16_t a,uint8_t v){m[a]=v;},[&](uint16_t p){port=p;return uint8_t(input);},[&](uint16_t p,uint8_t v){port=p;output=v;});}
    void setup(unsigned pc,unsigned bc,unsigned hl,unsigned de,unsigned a,unsigned flag){
        cpu.reset();const uint8_t seq[]={0x01,uint8_t(bc),uint8_t(bc>>8),0x21,uint8_t(hl),uint8_t(hl>>8),0x11,uint8_t(de),uint8_t(de>>8),0x3e,uint8_t(a),uint8_t(flag?0x37:0xb7),0xc3,uint8_t(pc),uint8_t(pc>>8)};
        for(unsigned i=0;i<sizeof seq;++i)m[i]=seq[i];
        for(int i=0;i<6;++i)step();
        assert(cpu.registers().pc==pc);
    }
};
static unsigned even(unsigned n){unsigned count=0;for(;n;n>>=1)count+=n&1;return (count%2)==0;}
int main(){
    Rig r;unsigned memoryCases=0,ioCases=0;
    // Pages include a boundary at which PC+1 would have different X/Y.
    for(unsigned pc:{0x2000u,0x0800u,0x3000u,0x07ffu,0x27ffu,0xffffu})
    for(unsigned op:{0xb0u,0xb8u,0xb1u,0xb9u,0xa0u,0xa8u,0xa1u,0xa9u})
    for(unsigned bc:{1u,2u,0u})for(unsigned v:{0u,0x12u,0x28u,0xffu}){
        // The wrapped opcode at zero overwrites setup only after setup executes.
        r.setup(pc,bc,0x4000,0x5000,0x12,1);r.m[pc]=0xed;r.m[uint16_t(pc+1)]=op;r.m[0x4000]=v;
        const bool compare=op&1,dec=op&8;const unsigned remaining=(bc-1)&65535;
        const bool repeats=(op&16)&&remaining&&(!compare||v!=0x12);
        const unsigned prior=r.cpu.registers().af&255;
        unsigned expected;
        if(compare){int diff=0x12-int(v);unsigned res=unsigned(diff)&255;bool half=(v&15)>2;unsigned adj=(res-half)&255;expected=1|2|(res&128)|(res?0:64)|(half?16:0)|(remaining?4:0)|(adj&8)|((adj&2)?32:0);}
        else{unsigned sum=(v+0x12)&255;expected=(prior&0xc1)|(remaining?4:0)|(sum&8)|((sum&2)?32:0);}
        if(repeats)expected=(expected&~40u)|((pc>>8)&40);
        assert(r.step()==(repeats?21u:16u));auto s=r.cpu.registers();assert((s.af&255)==expected);assert(s.pc==uint16_t(repeats?pc:pc+2));assert(s.bc==remaining);assert(s.hl==uint16_t(0x4000+(dec?-1:1)));if(!compare)assert(r.m[0x5000]==v);if(repeats)assert(r.cpu.memptr()==uint16_t(pc+1));++memoryCases;
    }
    // Exhaust all data and B values, both directions, repeat/nonrepeat, and
    // sum boundaries selected by adjusted port C or new L.
    for(unsigned op:{0xb2u,0xbau,0xb3u,0xbbu,0xa2u,0xaau,0xa3u,0xabu})
    for(unsigned b=0;b<256;++b)for(unsigned v=0;v<256;++v)for(unsigned add:{0u,1u,0x7fu,0xffu}){
        bool dec=op&8,isOut=op&1;int delta=dec?-1:1;
        unsigned pc=(v&3)==0?0x07ff:(v&3)==1?0x0800:(v&3)==2?0x2000:0x2800;
        unsigned c=(add-delta)&255,hl=0x4000|((add-delta)&255);
        r.setup(pc,(b<<8)|c,hl,0x5000,0,0);r.m[pc]=0xed;r.m[pc+1]=op;r.m[hl]=v;r.input=v;
        unsigned after=(b-1)&255;bool repeat=(op&16)&&after;bool carry=v+add>255;bool h=carry;
        unsigned p=even(((v+add)&7)^after);unsigned xy=after&40;
        if(repeat){xy=(pc>>8)&40;unsigned operand=after;if(carry){operand=(v&128)?after-1:after+1;h=(after%16)==((v&128)?0u:15u);}p=p==even(operand%8);}
        unsigned expected=(after&128)|(after?0:64)|xy|(h?16:0)|(p?4:0)|((v&128)?2:0)|(carry?1:0);
        assert(r.step()==(repeat?21u:16u));auto s=r.cpu.registers();assert((s.af&255)==expected);assert(s.pc==uint16_t(repeat?pc:pc+2));assert(s.bc==((after<<8)|c));assert(r.port==((isOut?after:b)<<8|c));if(isOut)assert(r.output==v);else assert(r.m[hl]==v);if(repeat)assert(r.cpu.memptr()==uint16_t(pc+1));++ioCases;
    }
    std::cout<<"CP039 repeat flags: "<<memoryCases<<" memory and "<<ioCases<<" block I/O cases PASS\n";
}
