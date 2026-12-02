#include "ciphergg/core/system.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
using namespace ciphergg::core;
int main(){
    unsigned cases=0;
    for(bool firmware:{false,true}){
        System s;std::vector<std::uint8_t> rom(0xc000,0x12);
        std::fill(rom.begin()+0x4000,rom.begin()+0x8000,0x34);
        std::fill(rom.begin()+0x8000,rom.end(),0x56);
        assert(s.loadRomBytes(rom.data(),rom.size()).ok);
        if(firmware)assert(s.loadBiosImage(std::vector<std::uint8_t>(1024,0x78)).ok);
        for(unsigned v=0;v<256;++v){
            auto& b=s.bus();b.setMemoryControl(0);b.write(0xc123,0x9a);b.setMemoryControl(v);
            const bool bios=firmware&&!(v&8);
            assert(b.biosEnabled()==bios);
            assert(b.read(0)==(bios?0x78:0x12));assert(b.read(0x3ff)==(bios?0x78:0x12));
            assert(b.read(0x400)==0x12 && b.read(0x4000)==0x34 && b.read(0x8000)==0x56);
            assert(b.read(0xe123)==((v&16)?0xff:0x9a));
            b.write(0xe123,0x67);b.setMemoryControl(0);
            assert(b.read(0xc123)==((v&16)?0x9a:0x67));++cases;
        }
        // Real CPU port write from RAM, matching general BIOS probe behavior.
        // JP $C100 enters RAM; out($3E),A toggles BIOS overlay and requests
        // cartridge disable, reads 0 and 0x400, stores in work RAM.
        const std::uint8_t program[]={0x3e,0xe3,0xd3,0x3e,0x3a,0,1,0x32,0x00,0xc2,
            0x3a,0,4,0x32,0x01,0xc2,0x3e,0xeb,0xd3,0x3e,0x3a,0,1,0x32,0x02,0xc2,0x76};
        std::vector<std::uint8_t> boot(0xc000,0x12);boot[0]=0xc3;boot[1]=0;boot[2]=0xc1;
        assert(s.loadRomBytes(boot.data(),boot.size()).ok);
        if(firmware){std::vector<std::uint8_t> bios(1024,0x78);bios[0]=0xc3;bios[1]=0;bios[2]=0xc1;assert(s.loadBiosImage(bios).ok);}
        for(unsigned j=0;j<sizeof(program);++j)s.bus().write(0xc100+j,program[j]);
        for(unsigned j=0;j<20&&!s.cpu().registers().halted;++j)s.stepInstruction();
        assert(s.cpu().registers().halted);
        assert(s.bus().read(0xc200)==(firmware?0x78:0x12));
        assert(s.bus().read(0xc201)==0x12);
        assert(s.bus().read(0xc202)==0x12);
        assert(s.ports().memoryControl()==0xeb);
    }
    assert(cases==512);puts("CP027 native GG memory-control 512 state cases and CPU port probes PASS");
}
