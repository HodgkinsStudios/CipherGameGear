#include "ciphergg/api.h"
#include "ciphergg/core/cartridge.hpp"
#include <zlib.h>
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;
static void u16(Bytes& b, std::uint16_t v) { b.push_back(std::uint8_t(v)); b.push_back(std::uint8_t(v >> 8)); }
static void u32(Bytes& b, std::uint32_t v) { u16(b, std::uint16_t(v)); u16(b, std::uint16_t(v >> 16)); }
static Bytes compressRaw(const Bytes& input) {
    z_stream z{};
    assert(deflateInit2(&z, Z_BEST_SPEED, Z_DEFLATED, -MAX_WBITS, 8, Z_DEFAULT_STRATEGY) == Z_OK);
    Bytes output(compressBound(static_cast<uLong>(input.size())));
    z.next_in = const_cast<Bytef*>(input.data());
    z.avail_in = static_cast<uInt>(input.size());
    z.next_out = output.data();
    z.avail_out = static_cast<uInt>(output.size());
    assert(deflate(&z, Z_FINISH) == Z_STREAM_END);
    output.resize(z.total_out);
    deflateEnd(&z);
    return output;
}
struct File {
    std::string name;
    Bytes rom;
    std::uint16_t compression = 8;
    std::uint16_t flags = 0;
    bool badCrc = false;
    std::uint32_t pretendSize = 0;
};
static Bytes zip(const std::vector<File>& files, bool zip64Marker = false) {
    Bytes bytes, directory;
    for(const File& f : files) {
        const auto offset = static_cast<std::uint32_t>(bytes.size());
        const Bytes packed = f.compression == 8 ? compressRaw(f.rom) : f.rom;
        const auto crc = crc32(crc32(0, Z_NULL, 0), f.rom.data(), static_cast<uInt>(f.rom.size()));
        u32(bytes, 0x04034b50); u16(bytes, 20); u16(bytes, f.flags);
        u16(bytes, f.compression); u16(bytes, 0); u16(bytes, 0);
        u32(bytes, crc); u32(bytes, static_cast<std::uint32_t>(packed.size()));
        u32(bytes, static_cast<std::uint32_t>(f.rom.size()));
        u16(bytes, static_cast<std::uint16_t>(f.name.size())); u16(bytes, 0);
        bytes.insert(bytes.end(), f.name.begin(), f.name.end());
        bytes.insert(bytes.end(), packed.begin(), packed.end());
        if (f.flags & 8) { // data descriptor format from common ZIP archivers
            u32(bytes, 0x08074b50); u32(bytes, crc);
            u32(bytes, static_cast<std::uint32_t>(packed.size()));
            u32(bytes, static_cast<std::uint32_t>(f.rom.size()));
        }
        u32(directory, 0x02014b50); u16(directory, 20); u16(directory, 20);
        u16(directory, f.flags); u16(directory, f.compression);
        u16(directory, 0); u16(directory, 0);
        u32(directory, crc ^ (f.badCrc ? 1 : 0));
        u32(directory, static_cast<std::uint32_t>(packed.size()));
        u32(directory, f.pretendSize ? f.pretendSize : static_cast<std::uint32_t>(f.rom.size()));
        u16(directory, static_cast<std::uint16_t>(f.name.size()));
        u16(directory, 0); u16(directory, 0); u16(directory, 0); u16(directory, 0);
        u32(directory, 0); u32(directory, offset);
        directory.insert(directory.end(), f.name.begin(), f.name.end());
    }
    const auto cdStart = static_cast<std::uint32_t>(bytes.size());
    bytes.insert(bytes.end(), directory.begin(), directory.end());
    u32(bytes, 0x06054b50); u16(bytes, 0); u16(bytes, 0);
    u16(bytes, static_cast<std::uint16_t>(files.size()));
    u16(bytes, zip64Marker ? 0xffffu : static_cast<std::uint16_t>(files.size()));
    u32(bytes, static_cast<std::uint32_t>(directory.size())); u32(bytes, cdStart); u16(bytes, 0);
    return bytes;
}
static void put(const fs::path& p, const Bytes& b) {
    std::ofstream out(p, std::ios::binary);
    if (!out || !out.write(reinterpret_cast<const char*>(b.data()), static_cast<std::streamsize>(b.size())))
        throw std::runtime_error("cannot create fixture");
}
static void success(const fs::path& file, const Bytes& expected) {
    ciphergg::core::Cartridge cart;
    const auto r = cart.load(file);
    if(!r.ok) { std::cerr << "Unexpected failure for " << file << ": " << r.message << '\n'; std::abort(); }
    assert(cart.size() == expected.size());
    for(std::size_t i : {0u, 1u, 43u, 0x4000u, 0x7fffu})
        assert(cart.atFixed(static_cast<std::uint16_t>(i)) == expected.at(i));
    assert(cart.path() == file);
}
static void failure(const fs::path& file, const std::string& contains) {
    ciphergg::core::Cartridge cart;
    const auto r = cart.load(file);
    if(r.ok || std::string(r.message).find(contains) == std::string::npos) {
        std::cerr << "Expected ZIP failure " << contains << " for " << file << ": " << r.message << '\n';
        std::abort();
    }
}
int main() {
    const auto base = fs::temp_directory_path() / "ciphergg_cp16_zip_test";
    fs::create_directories(base);
    Bytes rom(32768);
    for(std::size_t i=0;i<rom.size();++i) rom[i]=std::uint8_t((i*37u+11u)&0xffu);
    put(base/"basic.gg",rom);
    success(base/"basic.gg",rom);
    put(base/"deflated.zip",zip({{"ROM/Game.GG",rom,8,8}}));
    success(base/"deflated.zip",rom);
    put(base/"stored.ZIP",zip({{"game.BIN",rom,0}}));
    success(base/"stored.ZIP",rom);
    put(base/"sms.zip",zip({{"ROM/GGDiagnostic.SMS",rom,8}}));
    success(base/"sms.zip",rom);
    put(base/"pick.zip",zip({{"notes.txt",Bytes{'a','b'},0}, {"wrong.rom",Bytes(32768,22),0}, {"correct.GG",rom,8}}));
    success(base/"pick.zip",rom);
    // Game Gear ROMs with a 512-byte copier header must strip that header in both paths.
    Bytes copier(512,0x99); copier.insert(copier.end(),rom.begin(),rom.end());
    put(base/"copier.gg",copier);
    put(base/"copier.zip",zip({{"copier.gg",copier,8}}));
    success(base/"copier.zip",rom);
    put(base/"badcrc.zip",zip({{"game.gg",rom,8,0,true}}));
    failure(base/"badcrc.zip","CRC-32");
    put(base/"encrypted.zip",zip({{"game.gg",rom,8,1}}));
    failure(base/"encrypted.zip","Encrypted");
    put(base/"unsupported.zip",zip({{"game.gg",rom,12}}));
    failure(base/"unsupported.zip","Stored or Deflate");
    put(base/"bomb.zip",zip({{"game.gg",rom,8,0,false,9*1024*1024}}));
    failure(base/"bomb.zip","8 MiB");
    put(base/"missing.zip",zip({{"something.txt",rom,8}}));
    failure(base/"missing.zip","contains no");
    put(base/"zip64.zip",zip({{"game.gg",rom,8}},true));
    failure(base/"zip64.zip","ZIP64");
    auto damaged = zip({{"game.gg",rom,8}});
    damaged.resize(damaged.size()-12);
    put(base/"truncated.zip",damaged);
    failure(base/"truncated.zip","central directory");
    // API path handles both inputs transparently and a bad archive does not replace the ROM.
    ciphergg_handle* h = ciphergg_create(); assert(h);
    assert(ciphergg_load_rom(h,(base/"basic.gg").string().c_str()) == 1);
    const auto cpu0 = ciphergg_debug_read(h,0x002b);
    assert(ciphergg_load_rom(h,(base/"deflated.zip").string().c_str()) == 1);
    assert(ciphergg_debug_read(h,0x002b) == cpu0);
    assert(ciphergg_load_rom(h,(base/"badcrc.zip").string().c_str()) == 0);
    assert(std::string(ciphergg_last_error(h)).find("CRC-32") != std::string::npos);
    assert(ciphergg_debug_read(h,0x002b) == cpu0);
    assert(ciphergg_run_frame(h) == 1);
    ciphergg_destroy(h);
    fs::remove_all(base);
    std::cout << "CP16 ZIP ROM: stored/deflate, selection, copier header, integrity, caps, ABI and frame PASS\n";
}
