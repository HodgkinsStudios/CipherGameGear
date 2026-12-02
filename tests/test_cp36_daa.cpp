#include "ciphergg/core/cpu_z80.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
using namespace ciphergg::core;
struct Runner {
    CpuZ80 cpu;
    std::array<uint8_t,65536> m{};
    unsigned step(){return cpu.step([&](uint16_t a){return m[a];},[&](uint16_t a,uint8_t x){m[a]=x;},[](uint16_t){return uint8_t(255);},[](uint16_t,uint8_t){});}
    void init(unsigned a,unsigned f){cpu.reset();m[0]=0x31;m[1]=0;m[2]=0x80;m[3]=0xf1;m[0x8000]=f;m[0x8001]=a;assert(step()==10);assert(step()==10);}
};
static unsigned bcd(unsigned n){return ((n/10)<<4)|(n%10);}
static unsigned parity(unsigned x){unsigned count=0;for(unsigned i=0;i<8;i++)count+=(x>>i)&1;return (count&1)?0:4;}
int main(){
    Runner r;unsigned cases=0;
    // Independent digit-range selection (World of Spectrum Z80A DAA reference).
    for(unsigned a=0;a<256;++a)for(unsigned f=0;f<256;++f){
        r.init(a,f);r.m[4]=0x27;assert(r.step()==4);
        const unsigned hi=a/16,lo=a%16;
        const bool tens=(f&1)||hi>=10||(hi==9&&lo>=10);
        const bool ones=(f&16)||lo>=10;
        const int delta=(tens?96:0)+(ones?6:0);
        const unsigned v=unsigned(int(a)+((f&2)?-delta:delta))&255;
        const unsigned flags=(f&2)|(tens?1:0)|((a^v)&16)|(v&0xa8)|(v?0:64)|parity(v);
        assert(r.cpu.registers().af==(v<<8|flags));assert(r.cpu.registers().pc==5);++cases;
    }
    assert(cases==65536);
    // Arithmetic-domain check independent of the correction formula: all
    // valid packed decimal operands, ADC/SBC, both input carry states.
    unsigned arithmetic=0;
    for(int a=0;a<100;a++)for(int b=0;b<100;b++)for(int c=0;c<2;c++)for(bool sub:{false,true}){
        r.init(bcd(a),c);r.m[4]=sub?0xde:0xce;r.m[5]=bcd(b);r.m[6]=0x27;
        assert(r.step()==7);assert(r.step()==4);
        const int decimal=sub?a-b-c:a+b+c;
        const unsigned value=bcd((decimal+100)%100);
        const bool carry=decimal<0||decimal>=100;
        const auto af=r.cpu.registers().af;
        assert((af>>8)==value);assert(bool(af&1)==carry);assert(bool(af&2)==sub);assert(bool(af&64)==(value==0));
        assert((af&0xa8)==(value&0xa8));assert((af&4)==parity(value));++arithmetic;
    }
    assert(arithmetic==40000);
    std::cout<<"CP036 DAA 65,536 A/F inputs and 40,000 valid packed-decimal arithmetic cases PASS\n";
}
