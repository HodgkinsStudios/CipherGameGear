#include "ciphergg/api.h"
#include "../src/frontend/HostFeatures.hpp"
#include "../src/frontend/DesktopUi.hpp"
#include "../src/frontend/NativeChooser.hpp"
#include <cassert>
#include <cstring>
#include <iostream>
using namespace ggui;
int main(){
    auto* h=ciphergg_create();auto* peer=ciphergg_create();assert(h&&peer);
    assert(snapshot(h).empty());
    Bytes rom(0x8000,0); // LD A,($C000); INC A; LD ($C000),A; JP 0
    const uint8_t program[]={0x3a,0,0xc0,0x3c,0x32,0,0xc0,0xc3,0,0};
    std::copy(std::begin(program),std::end(program),rom.begin());
    assert(ciphergg_load_rom_bytes(h,rom.data(),rom.size()));
    assert(ciphergg_load_rom_bytes(peer,rom.data(),rom.size()));
    ciphergg_set_input(h,17);assert(ciphergg_run_frame(h));
    auto a=snapshot(h);assert(!a.empty()&&a.size()==ciphergg_state_size(h));
    uint64_t cycle=ciphergg_cpu_cycles(h),frame=ciphergg_debug_frame_number(h);uint8_t ram=ciphergg_debug_read(h,0xc000);
    assert(ciphergg_run_frame(h));
    uint64_t expectedCycle=ciphergg_cpu_cycles(h);auto expectedRam=ciphergg_debug_read(h,0xc000);
    std::vector<uint32_t> pixels(ciphergg_framebuffer(h),ciphergg_framebuffer(h)+160*144);
    std::vector<int16_t> pcm(4096),pcm2(4096);auto samples=ciphergg_read_audio(h,pcm.data(),2048);
    std::string err;assert(restore(h,a,err));assert(ciphergg_cpu_cycles(h)==cycle&&ciphergg_debug_frame_number(h)==frame&&ciphergg_debug_read(h,0xc000)==ram);
    assert(ciphergg_run_frame(h));assert(ciphergg_cpu_cycles(h)==expectedCycle&&ciphergg_debug_read(h,0xc000)==expectedRam);
    assert(std::equal(pixels.begin(),pixels.end(),ciphergg_framebuffer(h)));assert(ciphergg_read_audio(h,pcm2.data(),2048)==samples);assert(std::equal(pcm.begin(),pcm.begin()+samples*2,pcm2.begin()));
    auto before=snapshot(h);auto bad=a;bad[40]^=1;assert(!restore(h,bad,err)&&snapshot(h)==before);assert(!ciphergg_load_state(h,a.data(),a.size()-1)&&snapshot(h)==before);
    // Wrong cartridge, BIOS, mapper selection and active link must reject.
    auto other=rom;other.back()=42;assert(ciphergg_load_rom_bytes(peer,other.data(),other.size()));assert(!restore(peer,a,err));
    assert(ciphergg_load_rom_bytes(peer,rom.data(),rom.size()));Bytes bios(1024,0);assert(ciphergg_load_bios_bytes(peer,bios.data(),bios.size()));assert(!restore(peer,a,err));
    assert(ciphergg_set_mapper(h,1));assert(!restore(h,a,err));assert(ciphergg_set_mapper(h,4));assert(restore(h,a,err));
    assert(ciphergg_link_connect(h,peer));assert(snapshot(h).empty()&&!restore(h,a,err));ciphergg_link_disconnect(h);
    // Conditional ROM patches affect mapped ROM only, not BIOS or RAM.
    ciphergg_rom_patch p{0,0x76,0x3a};assert(ciphergg_set_rom_patches(h,&p,1));assert(ciphergg_debug_read(h,0)==0x76);p.compare=0x99;assert(ciphergg_set_rom_patches(h,&p,1));assert(ciphergg_debug_read(h,0)==0x3a);assert(ciphergg_set_rom_patches(h,nullptr,0));
    ciphergg_write_memory(h,0xc001,0x55);assert(ciphergg_debug_read(h,0xc001)==0x55);auto bank=ciphergg_debug_read(h,0xfffe);ciphergg_write_memory(h,0xfffe,0x33);assert(ciphergg_debug_read(h,0xfffe)==bank);
    ciphergg_set_audio_mask(h,0);assert(ciphergg_get_audio_mask(h)==0);ciphergg_reset(h);assert(ciphergg_get_audio_mask(h)==0);ciphergg_set_audio_mask(h,15);
    // Bounded rewind retains stereo pairs and restores a prior frame.
    History hist;std::vector<int16_t> stereo{1,2,3,4,5,6};assert(ciphergg_run_frame(h));hist.push(h,stereo,1);auto prev=ciphergg_cpu_cycles(h);assert(ciphergg_run_frame(h));hist.push(h,stereo,2);size_t cursor=0;assert(hist.pop(h,cursor,pcm));assert(cursor==1&&ciphergg_cpu_cycles(h)==prev&&(pcm==std::vector<int16_t>{5,6,3,4,1,2}));
    Movie m{snapshot(h),{0,1,127}},n;auto encoded=encodeMovie(m);assert(decodeMovie(encoded,n)&&m.start==n.start&&m.frames==n.frames);encoded.back()^=1;assert(!decodeMovie(encoded,n));m.frames={128};assert(!decodeMovie(encodeMovie(m),n));
    Cheat code;assert(decodeGG(encodeGG({false,0x4321,0x76,0x3a}),code)&&code.address==0x4321&&code.value==0x76&&code.compare==0x3a);assert(decodePAR("C00155",code)&&code.ram&&code.address==0xc001);
    assert(decodeChooserReply("C",true).result==NativeChoice::Cancelled);assert(decodeChooserReply("S/tmp/a\nb.gg",true).path=="/tmp/a\nb.gg");assert(decodeChooserReply("S/tmp/x",false).result==NativeChoice::Unavailable);
    ciphergg_destroy(peer);ciphergg_destroy(h);
    std::cout<<"v0.3 state, stereo rewind, TAS, cheats, audio mask and chooser protocol PASS\n";
}
