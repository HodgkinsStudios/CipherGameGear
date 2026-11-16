#include "ciphergg/core/system.hpp"
#include <cassert>
#include <cstdint>
#include <vector>
#include <iostream>
using ciphergg::core::System;
int main(){
    // Firmware-less execution must inherit the firmware's cleared-RAM and
    // stack setup. A CALL before LD SP must not change Sega paging registers.
    std::vector<std::uint8_t> rom(0x8000,0x00);
    rom[0]=0xcd;rom[1]=0x06;rom[2]=0x00; // CALL 0006
    rom[3]=0x76; // HALT after return
    rom[6]=0xc9; // RET
    System h;
    assert(h.loadRomBytes(rom.data(),rom.size()).ok);
    assert(h.cpu().registers().sp==0xdff0);
    assert(h.bus().bank(0)==0 && h.bus().bank(1)==1 && h.bus().bank(2)==2);
    h.stepInstruction();
    assert(h.cpu().registers().pc==6 && h.cpu().registers().sp==0xdfee);
    assert(h.bus().read(0xdfee)==3 && h.bus().read(0xdfef)==0);
    h.stepInstruction();
    assert(h.cpu().registers().pc==3 && h.cpu().registers().sp==0xdff0);
    assert(h.bus().bank(0)==0 && h.bus().bank(1)==1 && h.bus().bank(2)==2);
    h.reset();assert(h.cpu().registers().sp==0xdff0);
    // With a real BIOS supplied, never force the HLE stack: firmware is in
    // charge of hardware initialization and owns the CPU reset sequence.
    assert(h.loadBiosImage(std::vector<std::uint8_t>(1024,0)).ok);
    assert(h.cpu().registers().sp==0xffff);
    assert(h.loadRomBytes(rom.data(),rom.size()).ok);
    assert(h.cpu().registers().sp==0xffff);
    assert(h.bus().biosEnabled());
    // Standalone Z80 reset must remain unmodified for hardware tests.
    ciphergg::core::CpuZ80 standalone;
    standalone.reset();assert(standalone.registers().sp==0xffff);
    std::cout<<"CP17 BIOS-less firmware stack handoff PASS\n";
}
