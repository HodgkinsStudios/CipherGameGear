#pragma once
#include "ciphergg/core/hardware.hpp"
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>
namespace ciphergg::core {
class Cartridge {
public:
    Result load(const std::filesystem::path& path);
    Result loadBytes(const std::uint8_t* bytes, std::size_t count);
    void unload();
    bool smsMode() const{return smsMode_;}
    bool loaded() const { return !rom_.empty(); }
    std::uint8_t atBank(std::uint8_t bank, std::uint16_t offset) const;
    std::uint8_t atFixed(std::uint16_t offset) const;
    const std::filesystem::path& path() const { return path_; }
    std::size_t size() const { return rom_.size(); }
    std::uint32_t romCrc32() const { return crc_; }
private:
    bool smsMode_=false;
    std::uint32_t crc_ = 0;
    std::vector<std::uint8_t> rom_;
    std::filesystem::path path_;
};
}
