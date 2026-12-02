#include "ciphergg/core/system.hpp"
#include "ciphergg/api.h"
#include <cassert>
#include <cstdio>
#include <algorithm>
using namespace ciphergg::core;
int main(){
    for(auto crc:{0x01a2d595u,0x9fa727a0u,0xfb481971u}){
        assert(detectMapper(crc,524288)==MapperKind::Korean16k);
        assert(detectMapper(crc,262144)==MapperKind::Sega);
    }
    assert(detectMapper(0xc888222b,262144)==MapperKind::Codemasters);
    assert(detectMapper(0xc888222b,524288)==MapperKind::Sega);
    std::vector<uint8_t> rom(32*16384);for(unsigned i=0;i<32;i++)std::fill_n(rom.begin()+i*16384,16384,i);
    System s;assert(s.loadRomBytes(rom.data(),rom.size()).ok);s.setMapper(MapperKind::Korean16k);
    auto& b=s.bus();assert(b.read(0)==0&&b.read(0x4000)==1&&b.read(0x8000)==2);
    for(unsigned i=0;i<256;i++){
        b.write(0x4000,i);b.write(0x8000,255-i);assert(b.read(0x7fff)==(i&31));assert(b.read(0xbfff)==((255-i)&31));
        // Address-exact decoding, no SRAM enable on bit 7.
        b.write(0x4001,i+1);b.write(0x8001,i+2);b.write(0xa000,0xff);b.write(0xbfff,0xaa);
        assert(b.read(0x4000)==(i&31)&&b.read(0xa000)==((255-i)&31));assert(!b.sramDirty());
        b.write(0xfffe,i+1);b.write(0xffff,i+2);assert(b.read(0x4000)==((i+1)&31)&&b.read(0x8000)==((i+2)&31));
    }
    b.write(0xfffd,7);assert(b.read(0)==7&&b.read(0x3fff)==7);b.write(0xfffc,3);assert(b.read(0)==7);b.write(0xc000,0xab);assert(b.read(0xe000)==0xab);
    s.reset();assert(b.read(0)==0&&b.read(0x4000)==1&&b.read(0x8000)==2);
    auto h=ciphergg_create();assert(h&&ciphergg_abi_version()==1);assert(ciphergg_load_rom_bytes(h,rom.data(),rom.size()));
    assert(ciphergg_set_mapper(h,CIPHERGG_MAPPER_KOREAN_16K));assert(ciphergg_get_mapper(h)==5&&ciphergg_get_mapper_selection(h)==5);
    assert(ciphergg_set_mapper(h,CIPHERGG_MAPPER_AUTO));assert(ciphergg_get_mapper(h)==0&&ciphergg_get_mapper_selection(h)==4);assert(!ciphergg_set_mapper(h,6));ciphergg_destroy(h);
    puts("CP032 four board identities, wrong-size rejects, 256 dual-window patterns, exact decode, reset and ABI PASS");
}
