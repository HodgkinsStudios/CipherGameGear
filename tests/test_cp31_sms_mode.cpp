#include "ciphergg/core/system.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <filesystem>
using namespace ciphergg::core;
static void reg(VideoVdp& v,unsigned r,unsigned n){v.writeControl(n);v.writeControl(0x80|r);}
static void addr(VideoVdp& v,unsigned a,unsigned code){v.writeControl(a&255);v.writeControl((code<<6)|(a>>8));}
int main(){
    VideoVdp v;v.setSmsMode(true);v.reset();
    // SMS palette words expand each channel from two to four bits.
    for(unsigned i=0;i<64;i++){addr(v,7,3);v.writeData(i);assert(v.peekCram(14)==((i&3)*5|(((i>>2)&3)*5)<<4));assert(v.peekCram(15)==((i>>4)&3)*5);}
    addr(v,31,3);v.writeData(0x3f);v.writeData(0x03);assert(v.peekCram(62)==255&&v.peekCram(63)==15&&v.peekCram(0)==15);
    // Full active raster maps to the center 128 LCD rows. A tile of solid
    // red across the whole name table must appear even outside native crop.
    addr(v,1,3);v.writeData(3);reg(v,0,4);reg(v,1,0x40);reg(v,2,0x0e);reg(v,5,0x7e);
    addr(v,32,1);for(unsigned r=0;r<8;r++){v.writeData(255);for(unsigned p=0;p<3;p++)v.writeData(0);}
    addr(v,0x3800,1);for(unsigned j=0;j<32*28;j++){v.writeData(1);v.writeData(0);}
    addr(v,0x3f00,1);v.writeData(0xd0);v.clock(228*192);
    for(unsigned y=0;y<144;y++)for(unsigned x=0;x<160;x++)assert(v.framebuffer()[y*160+x]==(y>=8&&y<136?0xffff0000u:0xff000000u));
    v.setSmsMode(false);v.reset();addr(v,2,3);v.writeData(0x3f);assert(v.peekCram(2)==0);v.writeData(0x0a);assert(v.peekCram(2)==0x3f&&v.peekCram(3)==0x0a);
    // CPU observes fixed-low-port read, $02 write not altering BIOS map,
    // and Start triggers one NMI per edge, not one per held instruction.
    std::vector<uint8_t> rom(0x8000,0); const uint8_t program[]={0xf3,0x3e,0xff,0xd3,2,0xdb,2,0x32,0,0xc1,0x76,0x18,0xfd};
    for(unsigned i=0;i<sizeof program;i++)rom[i]=program[i];
    const uint8_t nmi[]={0x3a,1,0xc1,0x3c,0x32,1,0xc1,0xed,0x45};for(unsigned i=0;i<sizeof nmi;i++)rom[0x66+i]=nmi[i];
    auto path=std::filesystem::temp_directory_path()/"ciphergg_cp31_synthetic.sms";
    {std::ofstream f(path,std::ios::binary);f.write((char*)rom.data(),rom.size());}
    System s;assert(s.loadRom(path).ok);assert(s.cartridge().smsMode()&&s.video().smsMode());for(int i=0;i<20;i++)s.stepInstruction();assert(s.bus().read(0xc100)==255&&s.ports().memoryControl()==0);
    Controls c;c.start=true;s.ports().setControls(c);for(int i=0;i<40;i++)s.stepInstruction();assert(s.bus().read(0xc101)==1);c.start=false;s.ports().setControls(c);s.stepInstruction();c.start=true;s.ports().setControls(c);for(int i=0;i<40;i++)s.stepInstruction();assert(s.bus().read(0xc101)==2);
    assert(!s.loadRom(path.string()+".missing").ok&&s.cartridge().smsMode());assert(s.loadRomBytes(rom.data(),rom.size()).ok&&!s.cartridge().smsMode()&&!s.video().smsMode());std::filesystem::remove(path);
    puts("CP031 SMS CRAM 64 values, address wrap, 23,040 LCD pixels, native isolation, mode load and pause NMI PASS");
}
