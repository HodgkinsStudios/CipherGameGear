#include "ciphergg/core/system.hpp"
#include "ciphergg/api.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
using namespace ciphergg::core;
int main(){
    const std::uint32_t e[]={0x3d8d0dd6,0xbb38cfd7,0x36ebcd6d,0x2da8e943};
    for(auto c:e){assert(detectMapper(c,262144)==MapperKind::Eeprom93c46);assert(detectMapper(c,262145)==MapperKind::Sega);}
    assert(detectMapper(0x578a8a38,524288)==MapperKind::Eeprom93c46);
    const std::uint32_t beta[]={0x4190ad97,0x410f1ca0,0x6073cd59,0x496515a6,0x5f7cca5f,0xf1987de6};
    for(auto c:beta){assert(detectMapper(c,524288)==MapperKind::Eeprom93c46);assert(detectMapper(c,262144)==MapperKind::Sega);assert(detectMapper(c,524289)==MapperKind::Sega);}
    const std::uint32_t cm[]={0x3ace6335,0xc1756bee,0xf7c524f6,0x72981057,0xc21e6cd0,0x6caa625b};
    for(auto c:cm){assert(detectMapper(c,262144)==MapperKind::Codemasters);assert(detectMapper(c,524288)==MapperKind::Sega);}
    assert(detectMapper(0,262144)==MapperKind::Sega);
    // Entirely synthetic zero image with four-byte CRC correction, no game data.
    std::vector<std::uint8_t> rom(262144,0);
    const std::uint8_t suffix[]={0x22,0x6b,0xa2,0x5a};
    std::copy(suffix,suffix+4,rom.end()-4);
    System s; assert(s.mapperAuto());assert(s.loadRomBytes(rom.data(),rom.size()).ok);
    assert(s.cartridge().romCrc32()==0xbb38cfd7);assert(s.bus().mapper()==MapperKind::Eeprom93c46);
    s.setMapper(MapperKind::Korean);assert(s.loadRomBytes(rom.data(),rom.size()).ok);assert(s.bus().mapper()==MapperKind::Korean);
    s.setMapperAuto();assert(s.bus().mapper()==MapperKind::Eeprom93c46);
    std::vector<std::uint8_t> header(512,0xaa);header.insert(header.end(),rom.begin(),rom.end());
    assert(s.loadRomBytes(header.data(),header.size()).ok);assert(s.cartridge().size()==rom.size());assert(s.bus().mapper()==MapperKind::Eeprom93c46);
    assert(!s.loadRomBytes(nullptr,0).ok);assert(s.bus().mapper()==MapperKind::Eeprom93c46);
    rom[0]=1;assert(s.loadRomBytes(rom.data(),rom.size()).ok);assert(s.bus().mapper()==MapperKind::Sega);
    auto *h=ciphergg_create();assert(h);assert(ciphergg_get_mapper_selection(h)==CIPHERGG_MAPPER_AUTO);
    rom[0]=0;assert(ciphergg_load_rom_bytes(h,rom.data(),rom.size()));assert(ciphergg_get_mapper(h)==CIPHERGG_MAPPER_EEPROM93C46);assert(ciphergg_eeprom_size(h)==128);
    assert(ciphergg_set_mapper(h,CIPHERGG_MAPPER_SEGA));assert(ciphergg_get_mapper_selection(h)==CIPHERGG_MAPPER_SEGA);assert(ciphergg_eeprom_size(h)==0);
    assert(ciphergg_set_mapper(h,CIPHERGG_MAPPER_AUTO));assert(ciphergg_get_mapper(h)==CIPHERGG_MAPPER_EEPROM93C46);
    assert(!ciphergg_set_mapper(h,6));ciphergg_destroy(h);puts("CP024 mapper identity, normalization and overrides PASS");
}
