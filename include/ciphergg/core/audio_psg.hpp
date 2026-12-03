#pragma once
#include <array>
#include <cstdint>
#include <deque>
#include <utility>
namespace ciphergg::core {
class AudioPsg {
public:
    void reset();
    void setMask(unsigned m){mask_=m&15;updateMix();}
    unsigned mask() const{return mask_;}
    void write(std::uint8_t v);
    void setStereo(std::uint8_t v){stereo_=v;updateMix();}
    std::uint8_t stereo()const{return stereo_;}
    void clock(unsigned cpuCycles);
    std::size_t read(std::int16_t* buffer, std::size_t maxFrames);
    std::size_t queued() const{return fifo_.size();}
private:
    friend struct StateCodec;
    void updateMix();
    void integrate(unsigned cycles);
    void tickPsg();
    unsigned mask_=15;
    int leftMix_=0,rightMix_=0;
    std::int64_t leftArea_=0,rightArea_=0;
    std::array<std::uint16_t,3> tone_{{1,1,1}};
    std::array<std::uint8_t,4> volume_{{15,15,15,15}};
    std::array<unsigned,4> counters_{{1,1,1,1}};
    unsigned psgDivider_=0;
    bool noiseFlip_=false;
    std::array<bool,4> polar_{{true,true,true,true}};
    std::uint8_t noise_=0,stereo_=0xff,latch_=0;
    std::uint16_t lfsr_=0x8000;
    std::uint64_t sampleClock_=0;
    std::deque<std::pair<std::int16_t,std::int16_t>> fifo_;
};
}
