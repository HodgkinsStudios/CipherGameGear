#include "ciphergg/api.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
int main(void){
    assert(ciphergg_debug_frame_number(NULL)==0);
    assert(ciphergg_debug_unsupported_opcodes(NULL)==0);
    assert(ciphergg_abi_version()==1u);
    ciphergg_handle* h=ciphergg_create();assert(h);
    assert(ciphergg_state(h)==CIPHERGG_STATE_EMPTY);
    assert(!ciphergg_run_frame(h));
    assert(!ciphergg_load_rom_bytes(h,NULL,0));assert(strlen(ciphergg_last_error(h)));
    uint8_t rom[0x4000]={0};
    // LD A,0x42; LD (0xC000),A; JR -2.
    rom[0]=0x3e;rom[1]=0x42;rom[2]=0x32;rom[3]=0;rom[4]=0xc0;rom[5]=0x18;rom[6]=0xfe;
    assert(ciphergg_load_rom_bytes(h,rom,sizeof(rom)));
    assert(ciphergg_debug_pc(h)==0);
    ciphergg_set_input(h,CIPHERGG_BUTTON_START|CIPHERGG_BUTTON_1);
    ciphergg_set_paused(h,1);assert(ciphergg_state(h)==CIPHERGG_STATE_PAUSED);
    assert(!ciphergg_run_frame(h));
    ciphergg_set_paused(h,0);
    assert(ciphergg_run_frame(h));
    assert(ciphergg_debug_read(h,0xc000)==0x42);
    assert(ciphergg_cpu_cycles(h)>=59736);
    assert(ciphergg_framebuffer(h));
    int16_t audio[4096];assert(ciphergg_read_audio(h,audio,2048)>0);
    ciphergg_reset(h);assert(ciphergg_debug_pc(h)==0);
    ciphergg_destroy(h);puts("C ABI smoke: PASS");return 0;
}
