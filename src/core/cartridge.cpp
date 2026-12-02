#include "ciphergg/core/cartridge.hpp"
#include "ciphergg/core/rom_archive.hpp"
#include <fstream>
#include <zlib.h>
#include <system_error>
namespace ciphergg::core {
Result Cartridge::loadBytes(const std::uint8_t* data, std::size_t n) {
    if (!data || !n || n>kMaximumRomBytes) return Result::failure("ROM must contain 1 to 8 MiB of valid data.");
    // Game Gear ROM dumps sometimes carry a 512-byte copier header.
    const std::size_t header = ((n & 0x3fff) == 512 && n>512) ? 512 : 0;
    rom_.assign(data+header,data+n);
    crc_=static_cast<std::uint32_t>(::crc32(0,rom_.data(),static_cast<uInt>(rom_.size())));
    smsMode_=false;
    // The byte-only API has no filename: exact normalized cartridge identities.
    static constexpr std::uint32_t sms256[]={0x56201996,0x311d2863,0xda8e95a9,0xe5f789b9,0x45f058d6,0xc888222b,0xf037ec00,0x59840fd6,0xcc521975,0xa2f9c7af};
    if(rom_.size()==262144)for(auto crc:sms256)if(crc_==crc)smsMode_=true;
    if(rom_.size()==524288 && (crc_==0x01a2d595||crc_==0x9fa727a0||crc_==0xfb481971))smsMode_=true;
    path_.clear();
    return Result::success();
}
Result Cartridge::load(const std::filesystem::path& path) {
    std::error_code ec;
    if(!std::filesystem::is_regular_file(path,ec)) return Result::failure("ROM file does not exist.");
    auto len=std::filesystem::file_size(path,ec);
    if(ec || !len) return Result::failure("ROM file is empty or unreadable.");
    const auto extension = path.extension().string();
    std::string lowercaseExtension = extension;
    for(char& c : lowercaseExtension) if(c>='A' && c<='Z') c = char(c-'A'+'a');
    if(lowercaseExtension == ".zip") {
        std::vector<std::uint8_t> bytes;
        bool sms=false;
        auto result = readRomFromZip(path,bytes,&sms);
        if (!result.ok) return result;
        result = loadBytes(bytes.data(),bytes.size());
        if(result.ok){path_=path;smsMode_=smsMode_||sms;}
        return result;
    }
    if(len>kMaximumRomBytes) return Result::failure("ROM must be a nonempty file up to 8 MiB.");
    std::ifstream in(path,std::ios::binary);
    if(!in) return Result::failure("Cannot open ROM for reading.");
    std::vector<std::uint8_t> bytes(static_cast<std::size_t>(len));
    if(!in.read(reinterpret_cast<char*>(bytes.data()),bytes.size())) return Result::failure("Cannot read ROM fully.");
    auto status=loadBytes(bytes.data(),bytes.size());
    if(status.ok){path_=path;smsMode_=smsMode_||lowercaseExtension==".sms";}
    return status;
}
void Cartridge::unload(){ rom_.clear();path_.clear();crc_=0;smsMode_=false; }
std::uint8_t Cartridge::atFixed(std::uint16_t off) const {return rom_.empty()?0xff:rom_[std::size_t(off)%rom_.size()];}
std::uint8_t Cartridge::atBank(std::uint8_t bank,std::uint16_t off) const {return rom_.empty()?0xff:rom_[(std::size_t(bank)*kCartBankBytes+(off%kCartBankBytes))%rom_.size()];}
}
