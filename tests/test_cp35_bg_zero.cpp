#include "ciphergg/core/video_vdp.hpp"
#include <cassert>
#include <iostream>
using namespace ciphergg::core;
static void reg(VideoVdp& v,unsigned r,unsigned n){v.writeControl(n);v.writeControl(0x80|r);}
static void addr(VideoVdp& v,unsigned a,unsigned code){v.writeControl(a&255);v.writeControl((code<<6)|(a>>8));}
static void vr(VideoVdp& v,unsigned a,unsigned n){addr(v,a,1);v.writeData(n);}
static void pal(VideoVdp& v,bool sms,unsigned idx,unsigned rgb,unsigned smsRGB){addr(v,sms?idx:idx*2,3);v.writeData(sms?smsRGB:rgb&255);if(!sms)v.writeData(rgb>>8);}
int main(){
  for(bool sms:{false,true}) for(bool priority:{false,true}) for(bool upper:{false,true}) {
    VideoVdp v;v.setSmsMode(sms);v.reset();reg(v,0,4);reg(v,1,0x40);reg(v,2,14);reg(v,5,126);reg(v,7,2);
    pal(v,sms,0,0x00f,3);pal(v,sms,16,0x0f0,12);pal(v,sms,18,0xf00,48);pal(v,sms,17,0xfff,63);
    // Background tile zero is entirely zero except its left half, color 2.
    pal(v,sms,2,0x00f,3);for(unsigned r=0;r<8;r++)vr(v,4*r+1,0xf0);
    for(unsigned i=0;i<32*28;i++)vr(v,0x3801+i*2,(upper?8:0)|(priority?16:0));
    // Sprite at physical x=96, y=48. Solid color 1.
    vr(v,0x3f00,47);vr(v,0x3f01,0xd0);vr(v,0x3f80,96);vr(v,0x3f81,1);
    for(unsigned r=0;r<8;r++)vr(v,32+r*4,255);
    v.clock(228*192);
    const auto* f=v.framebuffer();const auto zero=upper?0xff00ff00u:0xffff0000u;
    if(!sms){
       assert(f[(48-24)*160+52]==0xffffffffu); // transparent-priority zero lets sprite through
       assert(f[(48-24)*160+48]==(priority?(upper?0xff0000ffu:0xffff0000u):0xffffffffu));
       assert(f[(48-24)*160+60]==zero); // zero without sprite uses selected palette
       assert(f[0+60]==zero);
    }else {
       // Uniform zero region: rightmost source pair within zero half of a tile.
       assert(f[8*160+40]==zero); // source x=68,69 both zero
       assert(f[0]==0xff0000ffu); // SMS letterbox uses backdrop, not zero.
    }
    // Blanked display must still use backdrop regardless of tile attributes.
    reg(v,1,0);v.clock(228*262);assert(v.framebuffer()[80*160+80]==0xff0000ffu);
  }
  std::cout<<"CP035 Mode 4 background zero, palette select, sprite priority and blanking in both modes PASS\n";
}
