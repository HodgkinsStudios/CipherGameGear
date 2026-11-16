// CP14: disconnected native Game Gear EXT/link pins and input aliases.
// Reference: SMS Power's GG I/O measurements (Charles MacDonald, 2004).
#include "ciphergg/core/io_ports.hpp"
#include "ciphergg/core/system.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;

int main() {
    IoPorts ports;
    ports.reset();
    assert(ports.serial(1)==0x7f); // pins 0..6 pulled high, bit 7 data latch
    assert(ports.serial(2)==0xff); // all pins inputs, PC6 NMI disabled
    assert(ports.serial(3)==0x00); // TX latch
    assert(ports.serial(4)==0xff); // disconnected RX
    assert(ports.serial(5)==0x00); // control/status defaults
    assert(ports.extSecondPort()==0xff);
    assert((ports.joy()&0xc0)==0xc0);
    // Exhaustive PC0..PC6 direction and output levels without a link peer.
    for(unsigned direction=0;direction<128;++direction){
        ports.setSerial(2,std::uint8_t(direction|0x80));
        for(unsigned level=0;level<128;++level){
            ports.setSerial(1,std::uint8_t(level|0x80));
            const unsigned pins=(level|direction)&0x7f;
            assert(ports.serial(1)==(pins|0x80));
            assert((ports.joy()&0xc0)==((pins&3)<<6));
            const unsigned ext=0x70|((pins&0x40)<<1)|((pins&0x20)>>2)|
                ((pins&0x10)>>2)|((pins&0x08)>>2)|((pins&0x04)>>2);
            assert(ports.extSecondPort()==ext);
        }
    }
    ports.reset();
    ports.setSerial(1,0);
    ports.setSerial(2,0xff);
    ports.setSerial(5,0x3f); // only D7..D3 are writable
    assert(ports.serial(5)==0x38);
    // Serial TX forcibly drives PC4, and serial RX forcibly reads PC5.
    assert((ports.serial(1)&0x10)==0);
    assert((ports.serial(1)&0x20)!=0);
    ports.setSerial(5,0xff);
    assert(ports.serial(5)==0xf8); // do not fabricate a receive or TX-full
    ports.setSerial(3,0xa5);assert(ports.serial(3)==0xa5);
    ports.setSerial(4,0x55);assert(ports.serial(4)==0xff);
    ports.reset();assert(ports.serial(5)==0 && ports.serial(2)==0xff);

    // Exercise the port decoder through real Z80 IN/OUT instructions and RAM
    // stores, not just the IoPorts class.  All code comes from synthetic ROM.
    std::vector<std::uint8_t> rom(0x8000,0x00);
    std::vector<std::uint8_t> program;
    const auto ld=[&](unsigned value){program.push_back(0x3e);program.push_back(std::uint8_t(value));};
    const auto out=[&](unsigned port){program.push_back(0xd3);program.push_back(std::uint8_t(port));};
    const auto in_store=[&](unsigned port,unsigned address){
        program.push_back(0xdb);program.push_back(std::uint8_t(port));
        program.push_back(0x32);program.push_back(std::uint8_t(address));program.push_back(0xc0);
    };
    ld(0);out(2);         // all EXT pins outputs
    ld(0x05);out(1);      // PC0/PC2 driven high
    in_store(1,0);        // parallel EXT pins
    in_store(0xc0,1);     // main pad + PC0/PC1
    in_store(0xc1,2);     // EXT second-pad mapping
    in_store(0xdd,3);     // same second-pad mapping
    ld(0x04);out(0x3e);  // SMS I/O disable must be ignored in GG mode
    in_store(0xdc,4);
    ld(0xff);out(5);in_store(5,5); // high 5 control bits only
    ld(0x58);out(3);in_store(3,6);
    ld(0x22);out(4);in_store(4,7);
    program.push_back(0x76); // HALT
    assert(program.size()<=rom.size());
    std::copy(program.begin(),program.end(),rom.begin());
    System machine;
    assert(machine.loadRomBytes(rom.data(),rom.size()).ok);
    assert(machine.runFrame());
    const std::array<std::uint8_t,8> expected{{0x05,0x7f,0x71,0x71,0x7f,0xf8,0x58,0xff}};
    for(unsigned i=0;i<expected.size();++i) {
        if(machine.bus().read(std::uint16_t(0xc000+i))!=expected[i]){
            std::cerr<<"GG I/O readback mismatch at "<<i<<": observed "
                     <<int(machine.bus().read(std::uint16_t(0xc000+i)))<<" expected "<<int(expected[i])<<'\n';
            return 1;
        }
    }
    std::cout<<"CP14 EXT 16,384 direction/data states, input aliases, status masking and Z80 ports: PASS\n";
}
