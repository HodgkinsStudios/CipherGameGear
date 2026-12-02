#include "ciphergg/core/video_vdp.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
using namespace ciphergg::core;
static void reg(VideoVdp& v,unsigned r,unsigned x){v.writeControl(x);v.writeControl(0x80|r);}
static void addr(VideoVdp& v,unsigned a,unsigned code=1){v.writeControl(a&255);v.writeControl((code<<6)|((a>>8)&63));}
static void palette(VideoVdp& v,unsigned idx,unsigned word){addr(v,idx*2,3);v.writeData(word&255);v.writeData(word>>8);}
static constexpr unsigned color(unsigned n){return 0xff000000u|(n*17u<<16);}
int main(){
    unsigned cases=0;
    // Use unique tile indices for each row+column mod 15, so a wrong
    // horizontal map, vertical row, fine scroll boundary or wrap is visible.
    for(unsigned scrollX=0;scrollX<256;++scrollX)for(unsigned lock=0;lock<2;++lock){
        VideoVdp v;v.reset();reg(v,0,lock?0x84:0x04);reg(v,1,0x40);reg(v,2,0x0e);reg(v,5,0x7e);reg(v,8,scrollX);
        const unsigned scrollY=(scrollX&1)?232:8;reg(v,9,scrollY);
        for(unsigned idx=1;idx<16;++idx){
            palette(v,idx,idx);
            addr(v,idx*32);
            for(unsigned row=0;row<8;++row)for(unsigned plane=0;plane<4;++plane)v.writeData((idx&(1u<<plane))?255:0);
        }
        addr(v,0x3800);
        for(unsigned row=0;row<28;++row)for(unsigned col=0;col<32;++col){v.writeData(1+(row+col*3)%15);v.writeData(0);}
        addr(v,0x3f00);v.writeData(0xd0);
        v.clock(25*228);
        for(unsigned x=0;x<160;++x){
            const unsigned px=x+48;
            const unsigned sourceCol=((px+256-scrollX)&255)/8;
            const unsigned screenRow=24;
            const unsigned sourceRow=(lock&&px>=192+(scrollX&7)?screenRow:(screenRow+scrollY)%224)/8;
            assert(v.framebuffer()[x]==color(1+(sourceRow+sourceCol*3)%15));
            ++cases;
        }
    }
    assert(cases==81920);
    // R9 remains latched throughout the current frame, including the lock
    // area. R8 coarse and fine parts must not be confused.
    puts("CP026 81,920 LCD pixel references across every R8 value and both R0 lock states PASS");
}
