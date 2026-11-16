#include "ciphergg/core/system.hpp"
#include "ciphergg/platform/storage.hpp"
#include "ciphergg/platform/bindings.hpp"
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace fs=std::filesystem;
int main() {
    // Hermetic filesystem test; no copyrighted ROM or BIOS is embedded.
    auto base=fs::temp_directory_path()/"ciphergg_cp02_test";
    fs::remove_all(base); fs::create_directories(base);
    setenv("XDG_DATA_HOME",base.c_str(),1);
    ciphergg::core::System system;
    assert(system.state()==ciphergg::core::RunState::NoCartridge);
    assert(!system.runFrame());
    auto rom=base/"dummy.gg";
    {
        std::ofstream out(rom,std::ios::binary);
        for (int bank=0;bank<4;bank++) for(int j=0;j<16384;j++) out.put(static_cast<char>(bank));
    }
    assert(system.loadRom(rom).ok);
    assert(system.romLoaded());
    assert(system.state()==ciphergg::core::RunState::Ready);
    assert(system.bus().read(0x0000)==0);
    assert(system.bus().read(0x4000)==1);
    assert(system.bus().read(0x8000)==2);
    system.bus().write(0xfffe,3);
    assert(system.bus().read(0x4000)==3);
    system.bus().write(0xc000,0x5a);
    assert(system.bus().read(0xe000)==0x5a);
    system.bus().write(0xfffc,0x08);
    system.bus().write(0x8000,0x7c);
    assert(system.bus().read(0x8000)==0x7c);
    system.pause(); assert(system.state()==ciphergg::core::RunState::Paused);
    system.resume(); assert(system.state()==ciphergg::core::RunState::Ready);
    const auto badBios=base/"bad.bin";
    { std::ofstream out(badBios,std::ios::binary); out.put(0); }
    assert(!ciphergg::platform::importBios(badBios).ok);
    const auto bios=base/"dummy_bios.bin";
    { std::ofstream out(bios,std::ios::binary); for(int i=0;i<1024;++i) out.put(static_cast<char>(0xab)); }
    assert(ciphergg::platform::importBios(bios).ok);
    assert(fs::exists(ciphergg::platform::biosFile()));
    std::vector<std::uint8_t> image;
    assert(ciphergg::platform::readBios(ciphergg::platform::biosFile(),image).ok);
    assert(system.loadBiosImage(image).ok);
    assert(system.bus().read(0)==0xab);
    system.bus().disableBios(); assert(system.bus().read(0)==0);
    ciphergg::platform::Bindings binds;
    assert(binds.at(ciphergg::platform::Action::Start).keyboard==13);
    const auto cfg=ciphergg::platform::bindingsFile();
    binds.at(ciphergg::platform::Action::Start).keyboard=32;
    assert(binds.save(cfg).ok);
    ciphergg::platform::Bindings reloaded;
    assert(reloaded.load(cfg));
    assert(reloaded.at(ciphergg::platform::Action::Start).keyboard==32);
    { std::ofstream out(cfg,std::ios::trunc); out << "BROKEN"; }
    assert(!reloaded.load(cfg));
    assert(reloaded.at(ciphergg::platform::Action::Start).keyboard==32);
    system.reset(); assert(system.runFrame());
    fs::remove_all(base);
    std::cout << "CipherGameGear CP02 core and storage tests: PASS\n";
}
