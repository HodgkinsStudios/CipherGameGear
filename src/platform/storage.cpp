#include "ciphergg/platform/storage.hpp"
#include <cstdlib>
#include <fstream>
#include <string>
#include <system_error>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <unistd.h>

namespace ciphergg::platform {
namespace fs = std::filesystem;
fs::path dataDirectory() {
    const char* xdg = std::getenv("XDG_DATA_HOME");
    if (xdg && *xdg && fs::path(xdg).is_absolute())
        return fs::path(xdg) / "HodgkinsStudios" / "CipherGG";
    const char* home = std::getenv("HOME");
    if (home && *home && fs::path(home).is_absolute()) return fs::path(home) / ".local" / "share" / "HodgkinsStudios" / "CipherGG";
    return {}; // caller checks; never accidentally save relative to working directory
}
// Copy only recognized runtime directories, without replacing existing files.
core::Result migrateLegacyData() {
    auto target=dataDirectory();
    if(target.empty()) return core::Result::failure("No absolute user data directory.");
    try {
        fs::create_directories(target);
        auto marker=target/"config"/"migration-v031.done";
        if(fs::is_regular_file(marker)) return core::Result::success();
        std::vector<fs::path> sources{target.parent_path()/"CipherGameGear"};
        const char* home=std::getenv("HOME");
        if(home && fs::path(home).is_absolute()) {
            auto old=fs::path(home)/".local/share/HodgkinsStudios/CipherGameGear";
            if(old!=sources.front()) sources.push_back(old);
        }
        for(const auto& source:sources) {
            if(!fs::is_directory(source) || fs::is_symlink(source)) continue;
            for(const char* name:{"bios","config","saves","SaveState","Screenshots","Videos","TAS","Cheats"}) {
                auto from=source/name;
                if(!fs::is_directory(from)||fs::is_symlink(from)) continue;
                for(auto const& entry:fs::recursive_directory_iterator(from)) {
                    if(entry.is_symlink()||!entry.is_regular_file()) continue;
                    auto dest=target/entry.path().lexically_relative(source);
                    auto relative=dest.lexically_relative(target); auto parent=target;
                    for(const auto& part:relative.parent_path()) {parent/=part;if(fs::is_symlink(parent)) throw std::runtime_error("Symlink in migration destination: "+parent.string());}
                    if(fs::exists(dest)||fs::is_symlink(dest)) {std::cerr<<"Migration kept existing: "<<dest<<'\n';continue;}
                    fs::create_directories(dest.parent_path());
                    auto tmp=dest;tmp += ".migration-"+std::to_string(getpid());
                    if(!fs::copy_file(entry.path(),tmp,fs::copy_options::none)) throw std::runtime_error("Migration copy failed");
                    try {
                        std::ifstream a(entry.path(),std::ios::binary),b(tmp,std::ios::binary);
                        if(!a||!b||!std::equal(std::istreambuf_iterator<char>(a),{},std::istreambuf_iterator<char>(b),{})) throw std::runtime_error("Migration verification failed");
                        // A hard link publishes atomically without overwriting a concurrent writer.
                        std::error_code ec;fs::create_hard_link(tmp,dest,ec);
                        if(ec&&!fs::exists(dest)) throw std::runtime_error(ec.message());
                        fs::remove(tmp);
                    } catch(...) {std::error_code ec;fs::remove(tmp,ec);throw;}
                }
            }
        }
        fs::create_directories(marker.parent_path());
        std::ofstream done(marker);done<<"Legacy data copied without overwrites\n";done.close();
        if(!done) return core::Result::failure("Cannot record migration completion.");
        return core::Result::success();
    } catch(const std::exception& e) {std::cerr<<e.what()<<"\n";return core::Result::failure("Data migration failed; original files retained.");}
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
