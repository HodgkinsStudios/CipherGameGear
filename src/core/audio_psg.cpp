#include "ciphergg/core/audio_psg.hpp"
#include "ciphergg/core/hardware.hpp"
#include <algorithm>
namespace ciphergg::core {
void AudioPsg::reset(){
    tone_={0,0,0};volume_={15,15,15,15};counters_={1,1,1,1};
    polar_={true,true,true,true};noise_=latch_=0;stereo_=0xff;lfsr_=0x8000;
    psgDivider_=0;noiseFlip_=false;sampleClock_=0;fifo_.clear();
}
void AudioPsg::write(std::uint8_t v){
    if(v&0x80){
        latch_=(v>>4)&7;const unsigned channel=latch_/2;
        if(latch_&1)volume_[channel]=v&15;
        else if(channel==3){noise_=v&7;lfsr_=0x8000;counters_[3]=1;noiseFlip_=false;}
        else tone_[channel]=std::uint16_t((tone_[channel]&0x3f0)|(v&15));
    }else if(latch_&1)volume_[latch_/2]=v&15;
    else if(latch_/2<3)tone_[latch_/2]=std::uint16_t((tone_[latch_/2]&15)|((v&63)<<4));
    else {noise_=v&7;lfsr_=0x8000;counters_[3]=1;noiseFlip_=false;}
}
void AudioPsg::clock(unsigned cycles){
    // SN76489-like PSG input divider: one PSG counter clock per 16 CPU cycles.
    // This keeps tone and noise edges independent of audio output sample rate.
    static constexpr int amp[16]={8192,6510,5172,4108,3263,2592,2059,1635,1299,1032,820,651,517,411,326,0};
    for(unsigned cycle=0;cycle<cycles;++cycle){
        if(++psgDivider_==16){
            psgDivider_=0;
            bool tone2Edge=false;
            for(unsigned c=0;c<3;c++){
                if(--counters_[c]==0){
                    counters_[c]=std::max(1u,unsigned(tone_[c]));
                    // Sega's integrated PSG holds a constant high tone output
                    // for period 0 or 1; toggling every clock erroneously
                    // aliases high-frequency PCM into lower audio pitches.
                    if(tone_[c]>1)polar_[c]=!polar_[c];
                    else polar_[c]=true;
                    if(c==2)tone2Edge=true;
                }
            }
            const unsigned setting=noise_&3;
            const unsigned period=setting==0?16u:setting==1?32u:64u;
            const bool noiseTick=setting==3?tone2Edge:(--counters_[3]==0);
            if(noiseTick){
                if(setting!=3)counters_[3]=period;
                noiseFlip_=!noiseFlip_;
                if(noiseFlip_){
                    // Sega white noise uses taps at 0 and 3; periodic noise feeds bit 0.
                    const unsigned feedback=(noise_&4)?((lfsr_^(lfsr_>>3))&1u):(lfsr_&1u);
                    lfsr_=std::uint16_t((lfsr_>>1)|(feedback<<15));
                }
            }
        }
        sampleClock_+=48000;
        if(sampleClock_>=kZ80ClockHz){
            sampleClock_-=kZ80ClockHz;
            int left=0,right=0;
            for(unsigned c=0;c<4;c++){
                const bool on=c==3?((lfsr_&1)!=0):polar_[c];
                const int sample=(on?amp[volume_[c]]:-amp[volume_[c]])/4;
                if(stereo_&(1u<<(c+4)))left+=sample;
                if(stereo_&(1u<<c))right+=sample;
            }
            if(fifo_.size()<9600)fifo_.push_back({std::int16_t(std::clamp(left,-32768,32767)),std::int16_t(std::clamp(right,-32768,32767))});
        }
    }
}
std::size_t AudioPsg::read(std::int16_t* dst,std::size_t frames){
    if(!dst)return 0;
    const auto n=std::min(frames,fifo_.size());
    for(std::size_t i=0;i<n;i++){
        const auto p=fifo_.front();fifo_.pop_front();dst[i*2]=p.first;dst[i*2+1]=p.second;
    }
    return n;
}
}
