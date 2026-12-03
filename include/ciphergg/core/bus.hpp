#pragma once
#include "ciphergg/core/cartridge.hpp"
#include "ciphergg/core/eeprom_93c46.hpp"
#include <array>
#include <vector>

namespace ciphergg::core {
enum class MapperKind : std::uint8_t { Sega=0, Codemasters=1, Korean=2, Eeprom93c46=3, Korean16k=5 };
// Exact normalized image identity; unknown images use standard Sega banking.
MapperKind detectMapper(std::uint32_t crc, std::size_t size);
struct RomPatch { std::uint16_t address; std::uint8_t value; std::int16_t compare; };
class Bus {
public:
    void attach(const Cartridge* cartridge) { cartridge_ = cartridge; }
    void reset();
    void setPatches(std::vector<RomPatch> p){patches_=std::move(p);}
    void cheatRam(std::uint16_t a,std::uint8_t v){if(a>=0xc000 && a<0xfff8)workRam_[a&0x1fff]=v;}
    void setMapper(MapperKind kind) { mapper_ = kind; reset(); }
    MapperKind mapper() const { return mapper_; }
    void setBios(const std::vector<std::uint8_t>& bytes);
    std::uint8_t read(std::uint16_t address) const;
    void write(std::uint16_t address, std::uint8_t value);
    void disableBios() { biosEnabled_ = false; }
    void setMemoryControl(std::uint8_t v) {
        biosEnabled_ = bios_.size() == kBiosBytes && !(v & 0x08);
        workRamDisabled_ = (v & 0x10) != 0;
        // Native Game Gear cannot disable its cartridge via bit 6.
        // Only the real 1 KiB BIOS overlay and work RAM gates apply here.
    }
    bool biosEnabled() const { return biosEnabled_; }
    // Battery-backed mapper RAM (32 KiB). Core never touches the filesystem.
    static constexpr std::size_t sramSize() { return kCartBankBytes * 2; }
    const std::uint8_t* sramData() const { return cartRam_.data(); }
    bool sramDirty() const { return cartRamDirty_; }
    void clearSramDirty() { cartRamDirty_ = false; }
    bool loadSram(const std::uint8_t* src, std::size_t bytes);
    Eeprom93c46& eeprom(){return eeprom_;}
    const Eeprom93c46& eeprom()const{return eeprom_;}

    std::uint8_t bank(unsigned slot) const { return page_[slot % 3]; }
    std::uint8_t mapperControl() const { return mapperControl_; }
private:
    friend struct StateCodec;
    friend class System;
    std::vector<RomPatch> patches_;
    std::uint8_t patched(std::uint16_t address,std::uint8_t value) const;
    const Cartridge* cartridge_ = nullptr;
    Eeprom93c46 eeprom_{};
    std::array<std::uint8_t, kRamBytes> workRam_{};
    std::array<std::uint8_t, kCartBankBytes * 2> cartRam_{};
    std::vector<std::uint8_t> bios_;
    std::array<std::uint8_t, 3> page_{{0, 1, 2}};
    std::uint8_t mapperControl_ = 0;
    std::array<std::uint8_t,3> rawPage_{{0,1,2}};
    MapperKind mapper_ = MapperKind::Sega;
    bool codemastersRamEnabled_ = false;
    bool cartRamDirty_ = false;
    bool biosEnabled_ = false;
    bool workRamDisabled_ = false;
};
}
