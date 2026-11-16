#include "ciphergg/api.h"
#include "ciphergg/core/system.hpp"
#include "ciphergg/core/video_vdp.hpp"
#include "ciphergg/platform/storage.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
static void setReg(VideoVdp& v,unsigned reg,unsigned value){v.writeControl(value);v.writeControl(0x80|reg);}
static void setVram(VideoVdp& v,unsigned addr,unsigned value){v.writeControl(addr&0xff);v.writeControl(0x40|(addr>>8));v.writeData(value);}
int main(){
    std::vector<std::uint8_t> rom(4*16384,0);
    // HALT prevents accidental changes to RAM during core frame execution.
    rom[0]=0x76;
    System sys;
    assert(sys.loadRomBytes(rom.data(),rom.size()).ok);
    assert(sys.bus().sramSize()==32768);
    sys.bus().write(0xfffc,0x08);sys.bus().write(0x8000,0xa5);
    assert(sys.bus().sramDirty() && sys.bus().read(0x8000)==0xa5);
    sys.reset(); // Cartridge SRAM survives console reset.
    sys.bus().write(0xfffc,0x08);
    assert(sys.bus().read(0x8000)==0xa5);
    sys.bus().write(0xfffc,0x0c);sys.bus().write(0x8000,0x5a);
    assert(sys.bus().read(0x8000)==0x5a);
    std::array<std::uint8_t,32768> snapshot{};
    std::copy(sys.bus().sramData(),sys.bus().sramData()+snapshot.size(),snapshot.begin());
    assert(snapshot[0]==0xa5 && snapshot[16384]==0x5a);
    assert(!sys.bus().loadSram(snapshot.data(),123));
    sys.bus().clearSramDirty();assert(!sys.bus().sramDirty());
    sys.bus().write(0x8000,0x5a);assert(!sys.bus().sramDirty());
    assert(sys.loadRomBytes(rom.data(),rom.size()).ok);
    sys.bus().write(0xfffc,0x08);
    assert(sys.bus().read(0x8000)==0 && !sys.bus().sramDirty());
    assert(sys.bus().loadSram(snapshot.data(),snapshot.size()));
    assert(sys.bus().read(0x8000)==0xa5);
    sys.bus().write(0xfffc,0x0c);assert(sys.bus().read(0x8000)==0x5a);

    // A full WRAM clear must NOT accidentally alter the ROM bank mapper.
    sys.bus().write(0xfffd,0x02);
    for(unsigned addr=0xc000;addr<=0xdfff;addr++)sys.bus().write(addr,0x71);
    assert(sys.bus().bank(0)==2);
    assert(sys.bus().read(0xfffd)==0x71); // WRAM mirror only
    // Direct C API SRAM export/import round trip and version remains ABI v1.
    assert(ciphergg_abi_version()==1);
    auto* api=ciphergg_create();assert(api);
    assert(ciphergg_sram_size(api)==0);
    assert(ciphergg_load_rom_bytes(api,rom.data(),rom.size()));
    assert(ciphergg_sram_size(api)==32768);
    assert(ciphergg_sram_import(api,snapshot.data(),snapshot.size()));
    std::array<std::uint8_t,32768> output{};
    assert(ciphergg_sram_export(api,nullptr,0)==32768);
    assert(ciphergg_sram_export(api,output.data(),output.size())==32768);
    assert(output==snapshot);
    assert(!ciphergg_sram_import(api,snapshot.data(),7));
    ciphergg_reset(api);
    assert(ciphergg_sram_export(api,output.data(),output.size())==32768);
    assert(output==snapshot);
    ciphergg_destroy(api);

    // Validate platform storage with a temp XDG directory, no copyrighted data.
    const auto temp=std::filesystem::temp_directory_path()/"ciphergg_cp05_sram_test";
    std::filesystem::remove_all(temp);std::filesystem::create_directories(temp);
    setenv("XDG_DATA_HOME",temp.c_str(),1);
    const auto testRom=temp/"fixture.gg";
    {std::ofstream out(testRom,std::ios::binary);out.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
    auto dest=ciphergg::platform::saveFileForRom(testRom);
    assert(!dest.empty());
    assert(ciphergg::platform::writeSramFile(dest,snapshot.data(),snapshot.size()).ok);
    std::vector<std::uint8_t> recovered;
    assert(ciphergg::platform::readSramFile(dest,recovered).ok);
    assert(std::equal(recovered.begin(),recovered.end(),snapshot.begin()));
    assert(ciphergg::platform::saveFileForRom(testRom)==dest);
    assert(!ciphergg::platform::writeSramFile(dest,snapshot.data(),10).ok);
    assert(!std::filesystem::exists(std::filesystem::path(dest.string()+".tmp")));
    std::filesystem::remove_all(temp);

    // VBlank status must remain pending at frame rollover (before status read).
    VideoVdp v;v.reset();setReg(v,1,0x20);
    v.clock(228*262);
    assert(v.frameNumber()==1 && v.interrupt());
    assert((v.readControl()&0x80)!=0);
    assert(!v.interrupt());
    assert((v.readControl()&0x80)==0);
    // Line IRQ should assert when counter expires and only acknowledge on status read.
    v.reset();setReg(v,0,0x10);setReg(v,10,0);
    v.clock(228);
    assert(v.interrupt());
    v.clock(228*262);
    assert(v.interrupt());
    v.readControl();assert(!v.interrupt());
    // LCD raster row 24 uses name table row 3; with 8-pixel vertical scroll
    // the next frame should use row 4. Mid-frame writes must not affect row 25.
    VideoVdp scroll;scroll.reset();setReg(scroll,1,0x40);setReg(scroll,2,0x0e);
    for(unsigned row=0;row<8;row++) {
        setVram(scroll,row*4,0xff);     // tile 0 = palette index 1
        setVram(scroll,32+row*4+1,0xff); // tile 1 = palette index 2
    }
    // Palette #1 red; palette #2 green (Game Gear 12-bit CRAM).
    auto setCram=[&](unsigned addr,unsigned val){
        scroll.writeControl(addr&255);scroll.writeControl(0xc0);
        scroll.writeData(val);
    };
    setCram(2,0x0f);setCram(3,0);setCram(4,0xf0);setCram(5,0);
    for(unsigned col=0;col<32;col++) {
        setVram(scroll,0x3800+4*64+col*2,1);
    }
    setReg(scroll,9,0);
    scroll.clock(228*25);
    const auto initial=scroll.framebuffer()[0];
    assert(initial==0xffff0000);
    setReg(scroll,9,8);
    scroll.clock(228);
    const auto sameFrame=scroll.framebuffer()[160];
    assert(sameFrame==initial);
    scroll.clock(228*(262-26+25));
    assert(scroll.frameNumber()==1);
    const auto nextFrame=scroll.framebuffer()[0];
    assert(nextFrame==0xff00ff00);
    std::cout << "CP05 SRAM/API/filesystem, VDP IRQ and V-scroll tests: PASS\n";
}
