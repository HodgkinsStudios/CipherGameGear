#include "ciphergg/core/audio_psg.hpp"
#include "ciphergg/core/hardware.hpp"
#include <algorithm>
namespace ciphergg::core {
void AudioPsg::reset(){
    tone_={0,0,0};volume_={15,15,15,15};counters_={1,1,1,1};
    polar_={true,true,true,true};noise_=latch_=0;stereo_=0xff;lfsr_=0x8000;
    psgDivider_=0;noiseFlip_=false;sampleClock_=0;leftArea_=rightArea_=0;fifo_.clear();updateMix();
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
    updateMix();
}
void AudioPsg::updateMix(){
    static constexpr int amp[16]={8192,6510,5172,4108,3263,2592,2059,1635,1299,1032,820,651,517,411,326,0};
    leftMix_=rightMix_=0;
    for(unsigned c=0;c<4;c++){
        if(!(mask_&(1u<<c)))continue;
        const bool on=c==3?((lfsr_&1)!=0):polar_[c];
        const int sample=(on?amp[volume_[c]]:-amp[volume_[c]])/4;
        if(stereo_&(1u<<(c+4)))leftMix_+=sample;
        if(stereo_&(1u<<c))rightMix_+=sample;
    }
}
void AudioPsg::integrate(unsigned cycles){
    // Units: one CPU cycle = 48000 phase units, one PCM sample = kZ80ClockHz
    // units. Retain the area of partial intervals across calls and writes.
    std::uint64_t remaining=std::uint64_t(cycles)*48000;
    while(remaining){
        const auto span=std::min(remaining,std::uint64_t(kZ80ClockHz)-sampleClock_);
        leftArea_+=std::int64_t(span)*leftMix_;
        rightArea_+=std::int64_t(span)*rightMix_;
        sampleClock_+=span;remaining-=span;
        if(sampleClock_==kZ80ClockHz){
            auto pcm=[](std::int64_t area){
                // Round to nearest, symmetrically for negative values.
                const auto half=std::int64_t(kZ80ClockHz)/2;
                const auto value=(area+(area<0?-half:half))/std::int64_t(kZ80ClockHz);
                return std::int16_t(std::clamp<std::int64_t>(value,-32768,32767));
            };
            if(fifo_.size()<9600)fifo_.push_back({pcm(leftArea_),pcm(rightArea_)});
            sampleClock_=0;leftArea_=rightArea_=0;
        }
    }
}
void AudioPsg::tickPsg(){
    bool tone2Edge=false;
    for(unsigned c=0;c<3;c++){
        if(--counters_[c]==0){
            counters_[c]=std::max(1u,unsigned(tone_[c]));
            // Sega integrated PSG period 0/1: constant high output.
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
            const unsigned feedback=(noise_&4)?((lfsr_^(lfsr_>>3))&1u):(lfsr_&1u);
            lfsr_=std::uint16_t((lfsr_>>1)|(feedback<<15));
        }
    }
    updateMix();
}
void AudioPsg::clock(unsigned cycles){
    // Integrate the current level up to each divider edge. The edge takes
    // effect at the end of its 16th CPU T-state, not before that interval.
    while(cycles){
        const unsigned span=std::min(cycles,16-psgDivider_);
        integrate(span);psgDivider_+=span;cycles-=span;
        if(psgDivider_==16){psgDivider_=0;tickPsg();}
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
