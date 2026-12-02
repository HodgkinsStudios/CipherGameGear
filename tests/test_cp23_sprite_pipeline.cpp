#include "ciphergg/core/video_vdp.hpp"
#include <cassert>
#include <iostream>
using namespace ciphergg::core;
static void reg(VideoVdp& v,unsigned r,unsigned n){v.writeControl(n);v.writeControl(0x80|r);}
static void vr(VideoVdp& v,unsigned a,unsigned n){v.writeControl(a&255);v.writeControl(0x40|((a>>8)&63));v.writeData(n);}
static void cr(VideoVdp& v,unsigned a,unsigned n){v.writeControl(a&255);v.writeControl(0xc0);v.writeData(n);}
static void setup(VideoVdp& v,bool enabled=true){v.reset();reg(v,1,enabled?0x40:0);reg(v,2,0x0e);reg(v,5,0x7e);
    // Physical x=120, y=24; two overlapping solid sprites, different colors.
    vr(v,0x3f00,23);vr(v,0x3f01,23);vr(v,0x3f02,0xd0);
    vr(v,0x3f80,120);vr(v,0x3f81,1);vr(v,0x3f82,120);vr(v,0x3f83,2);
    for(unsigned i=0;i<8;i++){vr(v,32+4*i,0xff);vr(v,64+4*i+1,0xff);}
    cr(v,34,0x0f);cr(v,35,0);cr(v,36,0xf0);cr(v,37,0);
    v.clock(228*24);
}
int main(){
    { // Fetched pattern and position must agree with collision stream even
      // when CPU writes new VRAM after this line's fetch approximation.
        VideoVdp v;setup(v);v.clock(20);vr(v,0x3f80,180);vr(v,32,0);v.clock(208);
        assert(v.framebuffer()[72]==0xffff0000u);assert(v.framebuffer()[132]==0xff000000u);assert(v.peekStatus()&0x20);
        v.clock(228);assert(v.framebuffer()[160+72]==0xff00ff00u);assert(v.framebuffer()[160+132]==0xffff0000u);
    }
    { // Turning display off before overlap must not latch collision.
        VideoVdp v;setup(v);v.clock(50);reg(v,1,0);v.clock(178);assert(!(v.peekStatus()&0x20));assert(v.framebuffer()[72]==0xff000000u);
    }
    { // Turning display on before overlap exposes the same sprite pixels.
        VideoVdp v;setup(v,false);v.clock(50);reg(v,1,0x40);v.clock(178);assert(v.peekStatus()&0x20);assert(v.framebuffer()[72]==0xffff0000u);
    }
    { // Palette is live even though the sprite pattern was fetched.
        VideoVdp v;setup(v);v.clock(82);cr(v,34,0xf0);cr(v,35,0);v.clock(146);
        assert(v.framebuffer()[72]==0xffff0000u);assert(v.framebuffer()[79]==0xff00ff00u);
    }
    { // Clear collision mid-overlap; it can reassert on subsequent opaque dots.
        VideoVdp v;setup(v);v.clock(82);assert(v.readControl()&0x20);assert(!(v.peekStatus()&0x20));v.clock(4);assert(v.peekStatus()&0x20);
    }
    { // Clock chunking preserves identical output and status.
        VideoVdp a,b;setup(a);setup(b);a.clock(456);for(unsigned n=0;n<456;n++)b.clock(1);for(unsigned x=0;x<320;x++)assert(a.framebuffer()[x]==b.framebuffer()[x]);assert(a.peekStatus()==b.peekStatus());
    }
    std::cout<<"CP23 unified sprite pixels/overlap, live display/CRAM and clock chunking PASS\n";
}
