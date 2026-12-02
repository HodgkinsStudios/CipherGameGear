#include "ciphergg/core/video_vdp.hpp"
#include <cassert>
#include <iostream>
using namespace ciphergg::core;
static void reg(VideoVdp& v,unsigned r,unsigned n){v.writeControl(n);v.writeControl(0x80|r);}
static void addr(VideoVdp& v,unsigned a,unsigned code){v.writeControl(a&255);v.writeControl((code<<6)|(a>>8));}
static void vr(VideoVdp& v,unsigned a,unsigned n){addr(v,a,1);v.writeData(n);}
static void pal(VideoVdp& v,bool sms,unsigned idx,unsigned rgb,unsigned smsRGB){addr(v,sms?idx:idx*2,3);v.writeData(sms?smsRGB:rgb&255);if(!sms)v.writeData(rgb>>8);}
static void tile(VideoVdp& v,unsigned idx,unsigned color){addr(v,idx*32,1);for(unsigned y=0;y<8;y++)for(unsigned plane=0;plane<4;plane++)v.writeData(color&(1u<<plane)?255:0);}
int main(){
    for(bool sms:{false,true})for(unsigned r2:{0xcu,0xeu}){
        VideoVdp v;v.setSmsMode(sms);v.reset();assert(v.activeHeight()==192);
        reg(v,0,6);reg(v,1,0x70);reg(v,2,r2);reg(v,5,0x7e);reg(v,10,0);assert(v.activeHeight()==224);
        pal(v,sms,1,0x00f,3);pal(v,sms,2,0x0f0,12);pal(v,sms,3,0xf00,48);pal(v,sms,17,0xfff,63);
        tile(v,1,1);tile(v,2,2);tile(v,3,3);
        // Base ignores R2 bit 1; row 31 is present in the extended map.
        addr(v,0x3700,1);for(unsigned row=0;row<32;row++)for(unsigned col=0;col<32;col++){
            v.writeData(row==31?3:row==0?2:row==5?3:1);v.writeData(0);
        }
        // D0 is a valid sprite Y, rather than a terminator, in 224 mode.
        addr(v,0x3f00,1);for(unsigned i=0;i<64;i++)v.writeData(i<2?0xd0:0xe0);
        for(unsigned i=0;i<2;i++){vr(v,0x3f80+2*i,100);vr(v,0x3f81+2*i,1);}
        v.clock(228*192);assert(v.scanline()==192);assert(!(v.peekStatus()&128));assert(!v.consumeFrame());
        v.clock(228*17+80);assert(v.peekStatus()&32); // overlap on line 209, outside native LCD
        v.clock(228*15-80);assert(v.scanline()==224);assert(v.peekStatus()&128);assert(v.interrupt());assert(v.consumeFrame());
        if(!sms){assert(v.framebuffer()[0]==0xff0000ffu);assert(v.framebuffer()[8*160]==0xffff0000u);}
        else {assert(v.framebuffer()[0]==0xff00ff00u);assert(v.framebuffer()[143*160]==0xffff0000u);}
        v.readControl();assert(!v.interrupt());
        v.clock(228*38);assert(v.frameNumber()==1);assert(v.scanline()==0);
        for(unsigned i=0;i<262;i++){assert(v.vcounter()==uint8_t(i<235?i:i-6));v.clock(228);}
        assert(v.frameNumber()==2);
        // Row 31 then row zero via a 256-line vertical-scroll wrap.
        reg(v,9,sms?248:208);v.clock(228*224);
        if(!sms){assert(v.framebuffer()[0]==0xff0000ffu);assert(v.framebuffer()[8*160]==0xff00ff00u);}
        else {assert(v.framebuffer()[0]==0xff0000ffu);assert(v.framebuffer()[3*160]==0xff00ff00u);}
        v.clock(228*38);
        // Reset to ordinary height (no M1) retains original counter sequence.
        reg(v,1,0x60);assert(v.activeHeight()==192);
        for(unsigned i=0;i<262;i++){assert(v.vcounter()==uint8_t(i<219?i:i-6));v.clock(228);}
    }
    // Mode combination requires M4, M2 and M1 and no M3.
    for(unsigned r0=0;r0<8;r0++)for(unsigned r1=0;r1<32;r1++){
        VideoVdp v;v.reset();reg(v,0,r0);reg(v,1,r1);
        assert(v.activeHeight()==(((r0&6)==6 && (r1&24)==16)?224u:192u));
    }
    std::cout<<"CP040 224-line mode: mode decode, 2096 V-counter samples, VINT, extended map and sprites, crop/scale PASS\n";
}
