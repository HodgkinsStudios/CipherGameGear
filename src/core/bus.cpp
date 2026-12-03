#include "ciphergg/core/bus.hpp"
#include <algorithm>

namespace ciphergg::core {
MapperKind detectMapper(std::uint32_t crc, std::size_t size) {
    // Hardware identity records, not behavior patches. See docs/CARTRIDGE_DATABASE.md.
    struct Board { std::uint32_t crc; std::size_t size; MapperKind mapper; };
    static constexpr Board boards[] = {
        {0x3d8d0dd6,262144,MapperKind::Eeprom93c46},
        {0xbb38cfd7,262144,MapperKind::Eeprom93c46},
        {0x578a8a38,524288,MapperKind::Eeprom93c46},
        // Prototype revisions share the production EEPROM access routine.
        {0x4190ad97,524288,MapperKind::Eeprom93c46},
        {0x410f1ca0,524288,MapperKind::Eeprom93c46},
        {0x6073cd59,524288,MapperKind::Eeprom93c46},
        {0x496515a6,524288,MapperKind::Eeprom93c46},
        {0x5f7cca5f,524288,MapperKind::Eeprom93c46},
        {0xf1987de6,524288,MapperKind::Eeprom93c46},
        {0x36ebcd6d,262144,MapperKind::Eeprom93c46},
        {0x2da8e943,262144,MapperKind::Eeprom93c46},
        {0x3ace6335,262144,MapperKind::Codemasters},
        {0xc1756bee,262144,MapperKind::Codemasters},
        {0xf7c524f6,262144,MapperKind::Codemasters},
        {0x72981057,262144,MapperKind::Codemasters},
        {0xc21e6cd0,262144,MapperKind::Codemasters},
        {0x6caa625b,262144,MapperKind::Codemasters},
        {0xc888222b,262144,MapperKind::Codemasters},
        // Korean dual 16 KiB window hardware, no Codemasters SRAM bit.
        {0x01a2d595,524288,MapperKind::Korean16k},
        {0x9fa727a0,524288,MapperKind::Korean16k},
        {0xfb481971,524288,MapperKind::Korean16k},
    };
    for (const auto& b:boards) if (b.crc==crc && b.size==size) return b.mapper;
    return MapperKind::Sega;
}

void Bus::reset() {
    workRam_.fill(0);
    eeprom_.resetProtocol();
    // SRAM persists across soft/hard reset; only a new ROM load clears it.
    page_ = mapper_ == MapperKind::Codemasters ? std::array<std::uint8_t,3>{{0,1,0}} : std::array<std::uint8_t,3>{{0,1,2}};
    rawPage_ = {{0,1,2}};
    codemastersRamEnabled_ = false;
    mapperControl_ = 0;
    biosEnabled_ = bios_.size() == kBiosBytes;
    workRamDisabled_ = false;
}
bool Bus::loadSram(const std::uint8_t* src, std::size_t bytes) {
    if(!src || bytes != cartRam_.size()) return false;
    std::copy(src, src + bytes, cartRam_.begin());
    cartRamDirty_ = false;
    return true;
}
void Bus::setBios(const std::vector<std::uint8_t>& bytes) {
    bios_ = bytes.size() == kBiosBytes ? bytes : std::vector<std::uint8_t>{};
    biosEnabled_ = !bios_.empty();
}
std::uint8_t Bus::patched(std::uint16_t a,std::uint8_t v) const {
    for(const auto& p:patches_)if(p.address==a&&(p.compare<0||p.compare==v))return p.value;
    return v;
}
std::uint8_t Bus::read(std::uint16_t address) const {
    if(address >= 0xc000) {
        // Rare Sega-mapper cartridge RAM overlay ($C000-$FFFF). This is a
        // distinct 16K+16K window from the conventional $8000 SRAM window.
        if(mapper_==MapperKind::Sega && (mapperControl_ & 0x10)) {
            const std::size_t base=(mapperControl_&4)?kCartBankBytes:0;
            return cartRam_[base+address-0xc000];
        }
        return workRamDisabled_ ? 0xff : workRam_[address & 0x1fff];
    }
    if (biosEnabled_ && address < bios_.size()) return bios_[address];
    if (!cartridge_ || !cartridge_->loaded()) return 0xff;
    if(mapper_ == MapperKind::Codemasters && codemastersRamEnabled_ && address>=0xa000)
        return cartRam_[address & 0x1fff];
    if(mapper_ == MapperKind::Eeprom93c46 && address==0x8000 && (mapperControl_&8))return eeprom_.readPin();
    if((mapper_ == MapperKind::Sega || mapper_ == MapperKind::Eeprom93c46) && address < 0x0400) return patched(address,cartridge_->atFixed(address));
    if(address<0x4000)return patched(address,cartridge_->atBank(page_[0],address));
    if(address<0x8000)return patched(address,cartridge_->atBank(page_[1],address-0x4000));
    if(mapper_ == MapperKind::Sega && (mapperControl_&0x08)) {
        const std::size_t base=(mapperControl_&4)?kCartBankBytes:0;
        return cartRam_[base+address-0x8000];
    }
    return patched(address,cartridge_->atBank(page_[2],address-0x8000));
}
void Bus::write(std::uint16_t address,std::uint8_t value) {
    auto sramWrite=[&](std::size_t offset) {
        if(cartRam_[offset]!=value){cartRam_[offset]=value;cartRamDirty_=true;}
    };
    if(address>=0xc000) {
        if(mapper_==MapperKind::Sega && (mapperControl_&0x10)) {
            const std::size_t base=(mapperControl_&4)?kCartBankBytes:0;
            sramWrite(base+address-0xc000);
        } else if(!workRamDisabled_)workRam_[address&0x1fff]=value;
        if(mapper_==MapperKind::Korean16k){
            // The hybrid board accepts standard bank writes as well as
            // the two cartridge-space writes. No Sega bank shift or SRAM.
            if(address>=0xfffd)page_[address-0xfffd]=value;
            else if(address==0xfffc)mapperControl_=value;
            return;
        }
        if(mapper_==MapperKind::Sega || mapper_==MapperKind::Eeprom93c46){
            switch(address){
            case 0xfffc:
                mapperControl_=value;
                if(mapper_==MapperKind::Eeprom93c46 && (value&0x80))eeprom_.resetProtocol();
                break;
            case 0xfffd:case 0xfffe:case 0xffff: {
                // Mapper bank shift applies to all three slots when any
                // paging register is written; control writes alone do not
                // immediately change the bank mapping.
                const unsigned shift=((4u-(mapperControl_&3u))&3u)*8u;
                rawPage_[address-0xfffd]=value;
                for(unsigned i=0;i<3;i++)page_[i]=std::uint8_t(rawPage_[i]+shift);
                break;
            }
            default:break;
            }
        }
        return;
    }
    if(mapper_==MapperKind::Korean16k){
        if(address==0x4000)page_[1]=value;
        else if(address==0x8000)page_[2]=value;
        return;
    }
    if(mapper_==MapperKind::Codemasters) {
        // The upper half of slot 2 is SRAM when enabled and must not
        // also change the paging register on ordinary save writes.
        if(codemastersRamEnabled_ && address>=0xa000){sramWrite(address&0x1fff);return;}
        const unsigned slot=address>>14;
        if(slot==1){codemastersRamEnabled_=(value&0x80)!=0;page_[1]=value&0x7f;}
        else page_[slot]=value;
        return;
    }
    if(mapper_==MapperKind::Korean){if(address==0xa000)page_[2]=value;return;}
    if(mapper_==MapperKind::Eeprom93c46 && address==0x8000){
        if(mapperControl_&8)eeprom_.setLines(value);
        return;
    }
    if(mapper_==MapperKind::Sega && (mapperControl_&0x08) && address>=0x8000){
        const std::size_t base=(mapperControl_&4)?kCartBankBytes:0;
        sramWrite(base+address-0x8000);
    }
}
}
