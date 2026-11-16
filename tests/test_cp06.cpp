#include "ciphergg/core/system.hpp"
#include "ciphergg/api.h"
#include <cassert>
#include <cstdint>
#include <vector>
#include <iostream>
using namespace ciphergg::core;
int main(){
    // 16 distinct banks reveal wrong mapping without trusting game visuals.
    std::vector<std::uint8_t> rom(32*16384);
    for(unsigned b=0;b<32;b++)for(unsigned i=0;i<16384;i++)rom[b*16384+i]=static_cast<std::uint8_t>(b);
    System s;
    assert(s.loadRomBytes(rom.data(),rom.size()).ok);
    assert(s.bus().read(0x0000)==0 && s.bus().read(0x4000)==1 && s.bus().read(0x8000)==2);
    // Fixed 1KB of Sega mapper survives slot 0 changes.
    s.bus().write(0xfffd,7);
    assert(s.bus().read(0)==0 && s.bus().read(0x0400)==7);
    s.bus().write(0xfffc,1);  // sets bank-shift control, no immediate remap
    assert(s.bus().read(0x4000)==1);
    s.bus().write(0xffff,3); // reapply shift to all three slots: +24
    assert(s.bus().read(0x0400)==31 && s.bus().read(0x4000)==25 && s.bus().read(0x8000)==27);
    // SRAM overlay C000-FFFF is separate from conventional slot-2 SRAM.
    s.bus().write(0xfffc,0x10);
    s.bus().write(0xc001,0x45);s.bus().write(0xe000,0x73);
    assert(s.bus().read(0xc001)==0x45 && s.bus().read(0xe000)==0x73 && s.bus().sramDirty());
    s.bus().write(0xfffc,0x14);
    s.bus().write(0xc001,0x96);
    s.bus().write(0xfffc,0x10);
    assert(s.bus().read(0xc001)==0x45);
    s.bus().write(0xfffc,0x14);
    assert(s.bus().read(0xc001)==0x96);
    // CP05 default Sega behavior must remain the default.
    s.bus().setMapper(MapperKind::Codemasters);
    assert(s.bus().read(0x8000)==0); // documented Codemasters power-on mapping
    s.bus().write(0x0000,5);
    assert(s.bus().read(0x0000)==5); // no fixed first 1KB in this mapper
    s.bus().write(0x4000,0x83);
    assert(s.bus().read(0x4000)==3);
    s.bus().write(0x8000,9);
    assert(s.bus().read(0x8000)==9);
    s.bus().write(0xa000,0xab);
    s.bus().write(0xbfff,0xcd);
    assert(s.bus().read(0xa000)==0xab && s.bus().read(0xbfff)==0xcd);
    assert(s.bus().read(0x8000)==9);
    s.bus().setMapper(MapperKind::Korean);
    assert(s.bus().read(0x8000)==2);
    s.bus().write(0x8000,10);
    assert(s.bus().read(0x8000)==2);
    s.bus().write(0xa000,10);
    assert(s.bus().read(0x8000)==10);
    // ABI version preserved; extensions use explicit opt-in.
    assert(ciphergg_abi_version()==1);
    auto* p=ciphergg_create();assert(p);
    assert(ciphergg_get_mapper(p)==CIPHERGG_MAPPER_SEGA);
    assert(!ciphergg_set_mapper(p,17));
    assert(ciphergg_set_mapper(p,CIPHERGG_MAPPER_CODEMASTERS));
    assert(ciphergg_get_mapper(p)==CIPHERGG_MAPPER_CODEMASTERS);
    assert(ciphergg_load_rom_bytes(p,rom.data(),rom.size()));
    assert(ciphergg_debug_read(p,0x8000)==0);
    assert(ciphergg_set_mapper(p,CIPHERGG_MAPPER_KOREAN));
    assert(ciphergg_debug_read(p,0x8000)==2);
    ciphergg_destroy(p);
    std::cout<<"CP06 Sega shift/SRAM overlay, Codemasters/Korean banking and ABI: PASS\n";
}
