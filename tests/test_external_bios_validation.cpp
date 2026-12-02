// Optional integration test with the user's own 1 KiB Majesco GG BIOS.
// Synthetic carts only; no firmware or commercial cartridge data bundled.
#include "ciphergg/core/system.hpp"
#include <array>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
using namespace ciphergg::core;
int main(int argc,char**argv){
    if(argc!=2){std::fprintf(stderr,"usage: %s external-bios.gg\n",argv[0]);return 2;}
    std::ifstream f(argv[1],std::ios::binary);std::vector<uint8_t> bios((std::istreambuf_iterator<char>(f)),{});
    if(bios.size()!=1024||bios[0xa6]!=0x28||bios[0xa7]!=0xfe||bios[0x118]!=0xc0){std::fprintf(stderr,"not the expected Majesco firmware layout\n");return 3;}
    const std::array<unsigned,3> headers{{0x7ff0,0x3ff0,0x1ff0}};
    constexpr std::array<uint8_t,8> magic{{'T','M','R',' ','S','E','G','A'}};
    unsigned good=0,bad=0;
    auto run=[&](unsigned address,int mismatch){
        std::vector<uint8_t> rom(0x8000,0);rom[0]=0x18;rom[1]=0xfe; // harmless endless JR at entry
        if(address){for(unsigned i=0;i<magic.size();++i)rom[address+i]=magic[i];if(mismatch>=0)rom[address+unsigned(mismatch)]^=1;}
        System s;assert(s.loadRomBytes(rom.data(),rom.size()).ok);assert(s.loadBiosImage(bios).ok);
        unsigned attempts=0,reject=0,compares=0;bool entered=false;
        while(s.cpu().cycles()<40000000){auto&r=s.cpu().registers();
            if(s.bus().biosEnabled()){
                if(r.pc==0x111)++attempts;
                if(r.pc==0x118)++compares;
                if(r.pc==0xa6&&(r.af&0x40))++reject;else reject=0;
            }
            s.stepInstruction();
            if(!s.bus().biosEnabled()&&s.cpu().registers().pc==0){entered=true;break;}
            if(reject>=4096)break;
        }
        const bool expected=address&&mismatch<0;assert(entered==expected);assert(!s.cpu().unsupported());
        if(expected){assert(s.bus().read(0xc700)==0x41);assert(!s.bus().biosEnabled());assert(attempts==(address==0x7ff0?1:address==0x3ff0?2:3));++good;}
        else{assert(s.bus().read(0xc700)==0);assert(s.bus().biosEnabled());assert(s.cpu().registers().pc==0xa6);assert(reject>=4096);assert(attempts==3);++bad;}
        std::printf("header=%04x mismatch=%d accepted=%d attempts=%u comparisons=%u reject_ticks=%u PASS\n",address,mismatch,entered,attempts,compares,reject);
    };
    for(unsigned address:headers){run(address,-1);for(int i=0;i<8;++i)run(address,i);}
    run(0,-1);
    std::printf("external BIOS integration: %u valid signatures accepted, %u invalid/missing signatures rejected; %u/%u PASS\n",good,bad,good+bad,good+bad);
}
