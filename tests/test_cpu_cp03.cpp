#include "ciphergg/core/cpu_z80.hpp"
#include "ciphergg/core/cartridge.hpp"
#include "ciphergg/core/bus.hpp"
#include "ciphergg/core/system.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;
struct Machine {
    std::array<std::uint8_t,65536> mem{};
    CpuZ80 cpu;
    unsigned tick(){return cpu.step([&](std::uint16_t x){return mem[x];},
        [&](std::uint16_t x,std::uint8_t v){mem[x]=v;},
        [](std::uint16_t){return std::uint8_t(0);},
        [](std::uint16_t,std::uint8_t){});}
    void code(std::initializer_list<std::uint8_t> bytes){mem.fill(0);cpu.reset();std::copy(bytes.begin(),bytes.end(),mem.begin());}
};
int main(){
    Machine m;
    m.code({0xdd,0x21,0x00,0x20,0xdd,0x26,0x12,0xdd,0x2e,0x34,
            0xdd,0x36,0xfe,0x56,0xdd,0x46,0xfe,0xdd,0x70,0xff,
            0xdd,0xcb,0xfe,0x00,0xdd,0x76});
    assert(m.tick()==14 && m.cpu.registers().ix==0x2000);
    assert(m.tick()==11 && m.cpu.registers().ix==0x1200);
    assert(m.tick()==11 && m.cpu.registers().ix==0x1234);
    assert(m.tick()==19 && m.mem[0x1232]==0x56);
    assert(m.tick()==19 && (m.cpu.registers().bc>>8)==0x56);
    assert(m.tick()==19 && m.mem[0x1233]==0x56);
    assert(m.tick()==23 && m.mem[0x1232]==0xac && (m.cpu.registers().bc>>8)==0xac);
    assert(m.tick()==8 && m.cpu.registers().halted);
    assert(m.cpu.unsupported()==0);
    // Indexed H/L byte registers differ from real H/L when (IX+d) is involved.
    m.code({0x21,0x12,0x34,0xdd,0x21,0x00,0x20,0xdd,0x36,0xfe,0x44,
            0xdd,0x66,0xfe,0xdd,0x74,0xff,0x76});
    assert(m.tick()==10);assert(m.tick()==14);assert(m.tick()==19);
    assert(m.tick()==19 && m.cpu.registers().hl==0x4412 && m.cpu.registers().ix==0x2000);
    assert(m.tick()==19 && m.mem[0x1fff]==0x44);
    // Overriding prefixes: last prefix sets the effective index register.
    m.code({0xdd,0xfd,0x21,0x34,0x12,0x76});
    assert(m.tick()==18 && m.cpu.registers().iy==0x1234 && m.cpu.registers().ix==0);
    // ED following DD leaves HL operations unmodified.
    m.code({0x21,0x12,0x34,0x01,0x01,0x00,0xdd,0xed,0x4a,0x76});
    assert(m.tick()==10);assert(m.tick()==10);assert(m.tick()==19);
    assert(m.cpu.registers().hl==0x3413 && m.cpu.registers().ix==0);
    // 18-cycle nibble operations.
    m.code({0x21,0x00,0x20,0x3e,0x12,0xed,0x67,0xed,0x6f,0x76});
    m.tick();m.tick();m.mem[0x2000]=0xab;
    assert(m.tick()==18 && (m.cpu.registers().af>>8)==0x1b && m.mem[0x2000]==0x2a);
    assert(m.tick()==18 && (m.cpu.registers().af>>8)==0x12 && m.mem[0x2000]==0xab);
    // No Hang: a malformed prefix-only ROM cannot stall the entire process.
    m.mem.fill(0xdd);m.cpu.reset();const unsigned t=m.tick();assert(t<=264 && m.cpu.unsupported()==1);
    // Memory mapper registers alias at DFFC-DFFF / FFFC-FFFF.
    Cartridge cart;std::vector<std::uint8_t> rom(4*16384);
    for(unsigned b=0;b<4;b++)std::fill(rom.begin()+b*16384,rom.begin()+(b+1)*16384,std::uint8_t(0x10+b));
    assert(cart.loadBytes(rom.data(),rom.size()).ok);
    Bus bus;bus.attach(&cart);bus.reset();
    assert(bus.read(0x4000)==0x11);
    // CP03 previously and incorrectly expected DFFE to write the mapper.
    // Physical mapper decode is FFFC-FFFF only; DFFE is ordinary mirrored RAM.
    bus.write(0xdffe,3);assert(bus.read(0x4000)==0x11);
    assert(bus.read(0xfffe)==3);assert(bus.bank(1)==1);
    bus.write(0xfffe,3);assert(bus.read(0x4000)==0x13);
    assert(bus.read(0xdffe)==3);assert(bus.bank(1)==3);
    std::vector<std::uint8_t> bios(1024,0x42);bus.setBios(bios);assert(bus.read(0)==0x42);
    bus.setMemoryControl(0x08);assert(bus.read(0)==0x10);
    // Native GG bit 6 does not disable the cartridge (unlike SMS).
    bus.setMemoryControl(0x48);assert(bus.read(0)==0x10);
    bus.setMemoryControl(0x18);bus.write(0xc001,0x77);assert(bus.read(0xc001)==0xff);
    bus.setMemoryControl(0x08);assert(bus.read(0xc001)==0);
    // Video-boundary stepping doesn't slowly accumulate an entire extra scanline.
    System sys;std::vector<std::uint8_t> spin(32768,0);spin[0]=0x18;spin[1]=0xfe;
    assert(sys.loadRomBytes(spin.data(),spin.size()).ok);
    std::uint64_t last=0;
    for(int f=1;f<=20;f++){
        assert(sys.runFrame());assert(sys.video().frameNumber()==std::uint64_t(f));
        const auto cycles=sys.cpu().cycles();assert(cycles>last && cycles-last>=59730 && cycles-last<=59744);last=cycles;
    }
    std::cout<<"CP03 CPU/index, mapper, and timing regression tests: PASS\n";
}
