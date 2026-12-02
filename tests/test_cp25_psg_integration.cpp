#include "ciphergg/core/audio_psg.hpp"
#include "ciphergg/core/hardware.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace ciphergg::core;
static std::vector<std::int16_t> read(AudioPsg& a){
    std::vector<std::int16_t> out(a.queued()*2);assert(a.read(out.data(),out.size()/2)==out.size()/2);return out;
}
static int rounded(std::int64_t area){return int(std::llround(double(area)/kZ80ClockHz));}
static void tone(AudioPsg& a,unsigned period){a.reset();a.write(0x80|(period&15));a.write((period>>4)&63);a.write(0x90);a.setStereo(0x10);}
int main(){
    // First output sample is 74.57 CPU cycles. A volume change at T=37
    // contributes only the active fraction, not a whole sample or nothing.
    AudioPsg a;tone(a,1);a.clock(37);a.write(0x9f);a.clock(38);
    auto out=read(a);assert(out.size()==2 && out[0]==rounded(2048ll*37*48000) && out[1]==0);
    // Partial sample survives chunking, FIFO reads and stereo register writes.
    tone(a,1);a.clock(25);a.setStereo(1);a.clock(50);out=read(a);
    assert(out.size()==2 && out[0]==rounded(2048ll*25*48000) && out[1]==rounded(2048ll*(kZ80ClockHz-25*48000)));
    // Independent piecewise analytic waveform: period=2, first edge at 16,
    // subsequent edges at 48,80,...; integrate overlap with each PCM interval.
    tone(a,2);a.clock(200000);out=read(a);
    assert(out.size()/2==200000ull*48000/kZ80ClockHz);
    std::int64_t edge=16ll*48000;int level=2048;
    double rms=0;
    for(std::size_t i=0;i<out.size()/2;i++){
        std::int64_t p=i*std::int64_t(kZ80ClockHz),end=p+kZ80ClockHz,area=0;
        while(p<end){const auto stop=std::min(end,edge);area+=(stop-p)*level;p=stop;if(p==edge){level=-level;edge+=32ll*48000;}}
        assert(out[2*i]==rounded(area) && out[2*i+1]==0);rms+=double(out[2*i])*out[2*i];
    }
    // An ultrasonic square wave no longer aliases at full channel amplitude.
    assert(std::sqrt(rms/(out.size()/2))<1000.0);
    // Exercise two sample streams with identical timed writes but unequal chunks.
    AudioPsg b;tone(a,23);tone(b,23);
    for(unsigned i=0;i<250;i++){
        const unsigned n=1+(i*179)%3900;
        a.clock(n);for(unsigned t=0;t<n;){const unsigned chunk=std::min(7u,n-t);b.clock(chunk);t+=chunk;}
        if(i%3==0){a.write(0x90|(i%16));b.write(0x90|(i%16));}
        if(i%5==0){a.setStereo(i&255);b.setStereo(i&255);}
        if(i%7==0){a.write(0xe4|(i&3));b.write(0xe4|(i&3));a.write(0xf3);b.write(0xf3);}
    }
    assert(read(a)==read(b));
    // Reset discards partial accumulated energy as well as queued PCM.
    tone(a,1);a.clock(37);a.reset();a.clock(75);out=read(a);assert(out.size()==2 && out[0]==0 && out[1]==0);
    puts("CP025 exact PCM integration, timed writes, analytic square wave, chunking and reset PASS");
}
