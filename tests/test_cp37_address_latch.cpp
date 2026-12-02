#include "ciphergg/core/video_vdp.hpp"
#include <cassert>
#include <iostream>
using namespace ciphergg::core;
static void addr(VideoVdp& v,unsigned a,unsigned code){v.writeControl(a&255);v.writeControl((code<<6)|(a>>8));}
static void wr(VideoVdp& v,unsigned a,unsigned n){addr(v,a,1);v.writeData(n);}
static unsigned rd(VideoVdp& v,unsigned a){addr(v,a,0);return v.readData();}
int main(){
 for(bool sms:{false,true}){
  VideoVdp v;v.setSmsMode(sms);v.reset();
  wr(v,0x1234,0x11);wr(v,0x12ab,0x22);wr(v,0x12ac,0x33);wr(v,0x12ad,0x44);
  addr(v,0x1234,1);v.writeControl(0xab);v.writeData(0x66);v.writeData(0x77);
  assert(rd(v,0x1234)==0x11);assert(rd(v,0x12ab)==0x66);assert(rd(v,0x12ac)==0x77);
  addr(v,0x1234,0);v.writeControl(0xab);assert(v.readData()==0x11);assert(v.readData()==0x66);assert(v.readData()==0x77);
  addr(v,0x1234,1);v.writeControl(0xad);v.readControl();v.writeData(0x88);assert(rd(v,0x12ad)==0x88);
  // Cancellation restarts two-byte command parsing; low-byte change survives.
  addr(v,0x3f10,1);v.writeControl(0xff);v.readControl();v.writeData(0x99);v.writeData(0x55);
  assert(rd(v,0x3fff)==0x99);assert(rd(v,0)==0x55);
  // Code remains CRAM, rather than prematurely selecting VRAM.
  wr(v,0x0010,0x42);addr(v,0,3);v.writeControl(0x10);v.writeData(0x12);v.writeData(0x03);assert(rd(v,0x0010)==0x42);
  // Read prefetch still requires the completed address command.
  addr(v,0x1234,0);v.writeControl(0xab);v.readControl();assert(v.readData()==0x11);assert(v.readData()==0x66);
 }
 std::cout<<"CP037 immediate low address latch, prefetch, cancellation, code retention, wrap (native/SMS) PASS\n";
}
