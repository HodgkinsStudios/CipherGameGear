// CP19: tests real incremental framebuffer updates, not merely scanline-end composites.
#include "ciphergg/core/video_vdp.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
using namespace ciphergg::core;
static void reg(VideoVdp& v,unsigned r,unsigned n){v.writeControl(n);v.writeControl(0x80|r);}
static void vram(VideoVdp& v,unsigned address,unsigned n){v.writeControl(address&255);v.writeControl(0x40|((address>>8)&63));v.writeData(n);}
static void cram(VideoVdp& v,unsigned address,unsigned n){v.writeControl(address&255);v.writeControl(0xc0);v.writeData(n);}
static void color1(VideoVdp& v,unsigned lo,unsigned hi){cram(v,2,lo);cram(v,3,hi);}
static void basic(VideoVdp& v){v.reset();reg(v,1,0x40);reg(v,2,0x0e);reg(v,5,0x7e);
    // One solid palette-1 pixel for all eight rows of tile 0.
    for(unsigned y=0;y<8;y++)vram(v,y*4,0xff);
    // Halt SAT parsing, so empty sprite RAM cannot cause overflow.
    vram(v,0x3f00,0xd0);
    color1(v,0x0f,0);}
int main(){
    // A CRAM write mid-line affects ONLY later LCD pixels of that line.
    {
        VideoVdp v;basic(v);v.clock(228*24);v.clock(96);
        color1(v,0xf0,0); // red -> green during the visible line
        v.clock(228-96);
        assert(v.framebuffer()[20]==0xffff0000u);
        assert(v.framebuffer()[140]==0xff00ff00u);
        v.clock(228);
        assert(v.framebuffer()[160+20]==0xff00ff00u);
    }
    // A pattern write mid-line must not retroactively alter emitted pixels.
    {
        VideoVdp v;basic(v);v.clock(228*24);v.clock(96);
        for(unsigned y=0;y<8;y++)vram(v,y*4,0);
        v.clock(228-96);
        assert(v.framebuffer()[20]==0xffff0000u);
        assert(v.framebuffer()[140]==0xff000000u);
    }
    // Enabling/disabling display is not retroactive across the LCD crop.
    {
        VideoVdp v;basic(v);v.clock(228*24);v.clock(96);
        reg(v,1,0); // backdrop palette index 16 is black
        v.clock(228-96);
        assert(v.framebuffer()[20]==0xffff0000u);
        assert(v.framebuffer()[140]==0xff000000u);
    }
    // R8 horizontal scroll is captured at the PRECEDING line HBlank.
    // A late (post-latch) write must wait one additional line, rather
    // than altering a complete future scanline at its first cycle.
    {
        VideoVdp v;basic(v);
        // Tile 0 = palette 1 red, tile 1 = palette 2 green.
        for(unsigned y=0;y<8;++y){vram(v,32+y*4+0,0);vram(v,32+y*4+1,0xff);}
        cram(v,4,0xf0);cram(v,5,0);
        // All 32 name-table columns alternate tile 0/tile 1.
        for(unsigned y=0;y<28;++y)
            for(unsigned x=0;x<32;++x){const unsigned a=0x3800u+(y*32+x)*2;vram(v,a,x&1);vram(v,a+1,0);}
        v.clock(228*24); // physical scanline 24, first LCD row
        v.clock(VideoVdp::kRasterEventCycle+1);
        reg(v,8,8); // too late for line 25, on time for line 26
        v.clock(228-(VideoVdp::kRasterEventCycle+1));
        v.clock(228); // line 25 still uses the old scroll register
        assert(v.framebuffer()[1*160+0]==0xffff0000u);
        v.clock(228); // line 26 uses the captured scroll value
        assert(v.framebuffer()[2*160+0]==0xff00ff00u);
    }
    // One large clock() batch must match a sequence of single-cycle updates.
    {
        VideoVdp a,b;basic(a);basic(b);
        a.clock(228*27);
        for(unsigned i=0;i<228u*27u;++i)b.clock(1);
        for(unsigned i=0;i<160u*3u;i++)assert(a.framebuffer()[i]==b.framebuffer()[i]);
        assert(a.peekStatus()==b.peekStatus());
        assert(a.peekIrqState()==b.peekIrqState());
    }
    std::cout<<"CP19 incremental VDP raster/VRAM/CRAM/scroll-HBlank/display/clock chunking PASS\n";
}
