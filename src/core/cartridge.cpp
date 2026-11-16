#include "ciphergg/core/cartridge.hpp"
#include "ciphergg/core/rom_archive.hpp"
#include <fstream>
#include <system_error>
namespace ciphergg::core {
Result Cartridge::loadBytes(const std::uint8_t* data, std::size_t n) {
    if (!data || !n || n>kMaximumRomBytes) return Result::failure("ROM must contain 1 to 8 MiB of valid data.");
    // Game Gear ROM dumps sometimes carry a 512-byte copier header.
    const std::size_t header = ((n & 0x3fff) == 512 && n>512) ? 512 : 0;
    rom_.assign(data+header,data+n);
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
        auto result = readRomFromZip(path,bytes);
        if (!result.ok) return result;
        result = loadBytes(bytes.data(),bytes.size());
        if (result.ok) path_=path;
        return result;
    }
    if(len>kMaximumRomBytes) return Result::failure("ROM must be a nonempty file up to 8 MiB.");
    std::ifstream in(path,std::ios::binary);
    if(!in) return Result::failure("Cannot open ROM for reading.");
    std::vector<std::uint8_t> bytes(static_cast<std::size_t>(len));
    if(!in.read(reinterpret_cast<char*>(bytes.data()),bytes.size())) return Result::failure("Cannot read ROM fully.");
    auto status=loadBytes(bytes.data(),bytes.size());
    if(status.ok) path_=path;
    return status;
}
void Cartridge::unload(){ rom_.clear();path_.clear(); }
std::uint8_t Cartridge::atFixed(std::uint16_t off) const {return rom_.empty()?0xff:rom_[std::size_t(off)%rom_.size()];}
std::uint8_t Cartridge::atBank(std::uint8_t bank,std::uint16_t off) const {return rom_.empty()?0xff:rom_[(std::size_t(bank)*kCartBankBytes+(off%kCartBankBytes))%rom_.size()];}
}
