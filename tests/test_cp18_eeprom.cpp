// CP18 independent Microwire 93C46 protocol, Sega mapper and persistence tests.
#include "ciphergg/core/eeprom_93c46.hpp"
#include "ciphergg/core/system.hpp"
#include "ciphergg/api.h"
#include "ciphergg/platform/storage.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
static void csDown(Eeprom93c46& e){e.setLines(0);}
static void bit(Eeprom93c46& e,bool v){ e.setLines(std::uint8_t(4|(v?1:0)));e.setLines(std::uint8_t(6|(v?1:0))); }
static void command(Eeprom93c46& e,unsigned x){csDown(e);for(int i=8;i>=0;--i)bit(e,(x>>i)&1);}
static void write16(Eeprom93c46& e,unsigned x){for(int i=15;i>=0;--i)bit(e,(x>>i)&1);csDown(e);}
static unsigned read16(Eeprom93c46& e){unsigned x=0;for(int i=0;i<16;i++){bit(e,0);x=(x<<1)|(e.readPin()&1);}csDown(e);return x;}
static unsigned readWord(Eeprom93c46& e,unsigned a){command(e,0x180|(a&63));assert((e.readPin()&1)==0);return read16(e);}
static void enable(Eeprom93c46& e){command(e,0x130);csDown(e);}
static void disable(Eeprom93c46& e){command(e,0x100);csDown(e);}
static void store(Eeprom93c46& e,unsigned a,unsigned w){command(e,0x140|(a&63));write16(e,w);}
int main(){
    Eeprom93c46 e;
    for(unsigned i=0;i<64;i++)assert(readWord(e,i)==0xffff);
    assert((e.readPin()&7)==3); // CS low, serial pull-up & read-only CLK high
    store(e,7,0x1234); assert(e.word(7)==0xffff && !e.dirty());
    enable(e);store(e,7,0x1234);assert(e.word(7)==0x1234 && e.dirty());
    assert(readWord(e,7)==0x1234);
    // Sequential read wraps the EEPROM address without a new command.
    e.clearDirty();
    store(e,63,0x8001);store(e,0,0x3999);
    command(e,0x180|63);assert(read16(e)==0x8001);
    // WREN and storage survive bus reset and change only on actual write.
    assert(e.dirty()); e.clearDirty();e.resetProtocol();assert(readWord(e,0)==0x3999&&!e.dirty());
    disable(e);store(e,7,0x5678);assert(e.word(7)==0x1234);
    enable(e);command(e,0x1c0|7);csDown(e);assert(e.word(7)==0xffff);
    command(e,0x110);write16(e,0x55aa); // WRAL
    for(unsigned i=0;i<64;i++)assert(e.word(i)==0x55aa);
    command(e,0x120);csDown(e); // ERAL
    for(unsigned i=0;i<64;i++)assert(e.word(i)==0xffff);
    std::array<std::uint8_t,128> backup{};assert(e.save(backup.data(),backup.size())==128);
    store(e,7,0xaabb);assert(e.word(7)==0xaabb);
    assert(!e.load(backup.data(),127));assert(e.word(7)==0xaabb);
    assert(e.load(backup.data(),128));assert(e.word(7)==0xffff&&!e.dirty());
    // The Sega cartridge control bit enables chip reads, not the 32KiB SRAM overlay.
    std::vector<std::uint8_t> rom(32768,0);
    System s;s.setMapper(MapperKind::Eeprom93c46);
    assert(s.loadRomBytes(rom.data(),rom.size()).ok);
    assert(s.bus().eeprom().word(7)==0xffff);
    s.bus().write(0xfffc,8);assert(s.bus().read(0x8000)==3);
    s.bus().write(0x8000,4);assert((s.bus().read(0x8000)&7)==7);
    s.bus().write(0x8000,0);assert(s.bus().read(0x8000)==3);
    assert(s.bus().read(0x8001)==0); // ROM is still visible
    enable(s.bus().eeprom());store(s.bus().eeprom(),7,0xcafe);
    s.reset();assert(s.bus().eeprom().word(7)==0xcafe);
    assert(s.loadRomBytes(rom.data(),rom.size()).ok);
    assert(s.bus().eeprom().word(7)==0xffff); // not leaked to a new cartridge
    // Additive C ABI, including error validation and reset safety.
    auto* h=ciphergg_create();assert(h);
    assert(ciphergg_abi_version()==1u);
    assert(ciphergg_set_mapper(h,CIPHERGG_MAPPER_EEPROM93C46));
    assert(ciphergg_load_rom_bytes(h,rom.data(),rom.size()));
    assert(ciphergg_eeprom_size(h)==128 && !ciphergg_eeprom_dirty(h));
    std::array<std::uint8_t,128> save{};
    for(std::size_t i=0;i<save.size();i++)save[i]=std::uint8_t(i*23);
    assert(!ciphergg_eeprom_import(h,save.data(),127));
    assert(ciphergg_eeprom_import(h,save.data(),save.size()));
    std::array<std::uint8_t,128> after{};
    assert(ciphergg_eeprom_export(h,after.data(),after.size())==128 && after==save);
    ciphergg_reset(h);
    assert(ciphergg_eeprom_export(h,after.data(),after.size())==128 && after==save);
    assert(ciphergg_set_mapper(h,CIPHERGG_MAPPER_SEGA));
    assert(ciphergg_eeprom_size(h)==0 && !ciphergg_eeprom_import(h,save.data(),save.size()));
    assert(ciphergg_eeprom_export(h,after.data(),after.size())==0);
    ciphergg_destroy(h);
    // Real disk persistence: exact 128-byte .eeprom file, atomic staged write,
    // and rejection of damaged sizes without modifying the caller buffer.
    const auto dir=std::filesystem::temp_directory_path()/"ciphergg_cp18_eeprom_regression";
    const auto path=dir/"profile.eeprom";
    std::error_code ec;std::filesystem::remove_all(dir,ec);
    assert(!ciphergg::platform::writeEepromFile(path,save.data(),127).ok);
    assert(ciphergg::platform::writeEepromFile(path,save.data(),128).ok);
    std::vector<std::uint8_t> fromDisk;
    assert(ciphergg::platform::readEepromFile(path,fromDisk).ok);
    assert(fromDisk==std::vector<std::uint8_t>(save.begin(),save.end()));
    assert(!ciphergg::platform::readEepromFile(dir/"missing.eeprom",fromDisk).ok);
    assert(fromDisk==std::vector<std::uint8_t>(save.begin(),save.end()));
    std::filesystem::remove_all(dir,ec);
    std::cout<<"CP18 93C46 EEPROM Microwire, battery backing, mapper, C ABI PASS\n";
}
