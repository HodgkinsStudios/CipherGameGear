#include "ciphergg/platform/storage.hpp"
#include <cstdlib>
#include <fstream>
#include <string>
#include <system_error>
#include <cstdint>
#include <iomanip>
#include <sstream>

namespace ciphergg::platform {
namespace fs = std::filesystem;
fs::path dataDirectory() {
    const char* xdg = std::getenv("XDG_DATA_HOME");
    if (xdg && *xdg && fs::path(xdg).is_absolute())
        return fs::path(xdg) / "HodgkinsStudios" / "CipherGameGear";
    const char* home = std::getenv("HOME");
    if (home && *home) return fs::path(home) / ".local" / "share" / "HodgkinsStudios" / "CipherGameGear";
    return {}; // caller checks; never accidentally save relative to working directory
}
fs::path biosFile() { auto dir=dataDirectory(); return dir.empty() ? fs::path{} : dir / "bios" / "gamegear_bios.bin"; }
fs::path bindingsFile() { auto dir=dataDirectory(); return dir.empty() ? fs::path{} : dir / "config" / "input.cfg"; }
fs::path saveFileForRom(const fs::path& rom) {
    const auto data=dataDirectory();
    if(data.empty())return {};
    std::ifstream file(rom, std::ios::binary);
    if(!file)return {};
    std::uint64_t hash=14695981039346656037ULL;
    char buffer[8192];
    while(file.read(buffer,sizeof(buffer)) || file.gcount()>0){
        const auto n=file.gcount();
        for(std::streamsize i=0;i<n;i++) {
            hash^=static_cast<unsigned char>(buffer[i]);
            hash*=1099511628211ULL;
        }
    }
    if(file.bad())return {};
    std::ostringstream name;
    name << std::hex << std::setfill('0') << std::setw(16) << hash << ".sav";
    return data / "saves" / name.str();
}
core::Result readSramFile(const fs::path& source, std::vector<std::uint8_t>& bytes) {
    if(source.empty())return core::Result::failure("No SRAM storage path.");
    std::error_code ec;
    if(!fs::is_regular_file(source,ec) || fs::file_size(source,ec)!=core::kCartBankBytes*2 || ec)
        return core::Result::failure("SRAM save missing or wrong size (32768 bytes).");
    std::ifstream file(source,std::ios::binary);
    if(!file)return core::Result::failure("Cannot open SRAM save.");
    std::vector<std::uint8_t> tmp(core::kCartBankBytes*2);
    if(!file.read(reinterpret_cast<char*>(tmp.data()),static_cast<std::streamsize>(tmp.size())))
        return core::Result::failure("Cannot read full SRAM save.");
    bytes=std::move(tmp);
    return core::Result::success();
}
core::Result writeSramFile(const fs::path& dest,const std::uint8_t* data,std::size_t size) {
    if(dest.empty() || !data || size!=core::kCartBankBytes*2)
        return core::Result::failure("Invalid SRAM save destination/size.");
    std::error_code ec;
    fs::create_directories(dest.parent_path(),ec);
    if(ec)return core::Result::failure("Cannot create SRAM save directory.");
    const fs::path staged=fs::path(dest.string()+".tmp");
    {
        std::ofstream out(staged,std::ios::binary|std::ios::trunc);
        if(!out || !out.write(reinterpret_cast<const char*>(data),static_cast<std::streamsize>(size)) || !out.flush()){
            fs::remove(staged,ec);
            return core::Result::failure("SRAM save write failed.");
        }
    }
    fs::permissions(staged,fs::perms::owner_read|fs::perms::owner_write,fs::perm_options::replace,ec);
    ec.clear();fs::rename(staged,dest,ec);
    if(ec){fs::remove(staged,ec);return core::Result::failure("Cannot commit SRAM save.");}
    return core::Result::success();
}
core::Result readEepromFile(const fs::path& source, std::vector<std::uint8_t>& bytes) {
    if(source.empty())return core::Result::failure("No EEPROM storage path.");
    std::error_code ec;
    if(!fs::is_regular_file(source,ec) || fs::file_size(source,ec)!=128 || ec)
        return core::Result::failure("EEPROM save missing or wrong size (128 bytes).");
    std::ifstream in(source,std::ios::binary);
    if(!in)return core::Result::failure("Cannot open EEPROM save.");
    std::vector<std::uint8_t> temp(128);
    if(!in.read(reinterpret_cast<char*>(temp.data()),128))return core::Result::failure("Cannot read EEPROM save.");
    bytes=std::move(temp);return core::Result::success();
}
core::Result writeEepromFile(const fs::path& dest,const std::uint8_t* data,std::size_t size) {
    if(dest.empty()||!data||size!=128)return core::Result::failure("Invalid EEPROM save size.");
    std::error_code ec;fs::create_directories(dest.parent_path(),ec);
    if(ec)return core::Result::failure("Cannot create EEPROM save directory.");
    const auto temp=fs::path(dest.string()+".tmp");
    {
        std::ofstream out(temp,std::ios::binary|std::ios::trunc);
        if(!out || !out.write(reinterpret_cast<const char*>(data),128) || !out.flush()){
            fs::remove(temp,ec);return core::Result::failure("Cannot write EEPROM save.");
        }
    }
    fs::permissions(temp,fs::perms::owner_read|fs::perms::owner_write,fs::perm_options::replace,ec);
    ec.clear();fs::rename(temp,dest,ec);
    if(ec){fs::remove(temp,ec);return core::Result::failure("Cannot commit EEPROM save.");}
    return core::Result::success();
}
core::Result readBios(const fs::path& source, std::vector<std::uint8_t>& bytes) {
    std::error_code ec;
    if (!fs::is_regular_file(source, ec) || fs::file_size(source, ec) != core::kBiosBytes || ec)
        return core::Result::failure("Game Gear BIOS must be an existing 1,024-byte file.");
    std::ifstream in(source, std::ios::binary);
    if (!in) return core::Result::failure("Could not open BIOS file.");
    std::vector<std::uint8_t> temp(core::kBiosBytes);
    if (!in.read(reinterpret_cast<char*>(temp.data()), static_cast<std::streamsize>(temp.size())))
        return core::Result::failure("Could not read the entire BIOS.");
    bytes = std::move(temp);
    return core::Result::success();
}
core::Result importBios(const fs::path& source) {
    std::vector<std::uint8_t> bytes;
    auto result = readBios(source, bytes);
    if (!result.ok) return result;
    const auto target = biosFile();
    if (target.empty()) return core::Result::failure("Cannot resolve user data directory (HOME/XDG_DATA_HOME).");
    std::error_code ec;
    fs::create_directories(target.parent_path(), ec);
    if (ec) return core::Result::failure("Cannot create BIOS storage directory.");
    // Stage before replacing any previously imported BIOS; no ROM/BIOS bytes in the release.
    const auto temp = fs::path(target.string() + ".tmp");
    {
        std::ofstream out(temp, std::ios::binary | std::ios::trunc);
        if (!out || !out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size())) || !out.flush()) {
            fs::remove(temp, ec);
            return core::Result::failure("Cannot write BIOS to the application data directory.");
        }
    }
    fs::permissions(temp, fs::perms::owner_read | fs::perms::owner_write, fs::perm_options::replace, ec);
    ec.clear();
    fs::rename(temp, target, ec);
    if (ec) {
        fs::remove(temp, ec);
        return core::Result::failure("Cannot commit BIOS to the application data directory.");
    }
    return core::Result::success();
}
}
