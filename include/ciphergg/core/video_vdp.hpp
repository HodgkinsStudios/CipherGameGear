#pragma once
#include "ciphergg/core/hardware.hpp"
#include <array>
#include <cstdint>
namespace ciphergg::core {
class VideoVdp {
public:
    void reset();
    void setSmsMode(bool v){smsMode_=v;}
    bool smsMode()const{return smsMode_;}
    // Deterministic skip-firmware cartridge-entry VDP register profile.
    // Raw VDP reset and the real BIOS path are intentionally unchanged.
    void initializeCartridgeRegisters();
    void writeControl(std::uint8_t v);
    void writeData(std::uint8_t v);
    std::uint8_t readControl();
    std::uint8_t readData();
    unsigned scanline()const{return scanline_;}
    unsigned activeHeight()const {
        // Mode 4 M4/M2/M1 set, M3 clear: later SMS/GG 224-line mode.
        return (regs_[0]&6)==6 && (regs_[1]&0x18)==0x10 ? 224u : kVdpHeight;
    }
    std::uint8_t vcounter()const {
        const unsigned line=(scanline_+(lineCycle_>=kRasterEventCycle?1u:0u))%262;
        const unsigned jump=activeHeight()==224?235u:219u;
        return static_cast<std::uint8_t>(line<jump?line:line-6);
    }
    std::uint8_t hcounter()const; // live position for test instrumentation
    std::uint8_t hcounterPort()const{return hcounterLatched_;} // TH-edge held port $7F
    void latchHCounter(){hcounterLatched_=hcounter();}
    static constexpr unsigned kRasterEventCycle=213; // near H=$F4; CPU instruction granularity
    std::uint64_t frameNumber()const{return frameNumber_;}
    void clock(unsigned cpuCycles);
    bool interrupt()const {return (frameIrq_ && (regs_[1]&0x20)) || (lineIrq_ && (regs_[0]&0x10));}
    bool consumeFrame(){bool n=frameComplete_;frameComplete_=false;return n;}
    const std::uint32_t* framebuffer() const{return pixels_.data();}
    std::uint8_t reg(unsigned n)const{return regs_[n&15];}
    std::uint8_t peekVram(unsigned n)const{return vram_[n&0x3fff];}
    std::uint8_t peekCram(unsigned n)const{return cram_[n&0x3f];}
    std::uint8_t peekStatus()const{return status_;}
    std::uint8_t peekLineCounter()const{return lineCounter_;}
    std::uint8_t peekIrqState()const{return std::uint8_t((frameIrq_?1:0) | (lineIrq_?2:0) | (interrupt()?4:0));}
private:
    friend struct StateCodec;
    void scaleSmsFrame();
    bool smsMode_=false;
    std::array<std::uint32_t,kVdpWidth*224> smsPixels_{};
    void renderLine(unsigned line,unsigned firstPixel,unsigned lastPixel);
    void evaluateSprites(unsigned targetLine);
    void prepareSpriteLine();
    void clockSpriteCollisions(unsigned prevCycle,unsigned nextCycle);
    std::uint32_t color(unsigned index) const;
    std::array<std::uint8_t,kVramBytes> vram_{};
    std::array<std::uint8_t,kCramBytes> cram_{};
    std::array<std::uint8_t,16> regs_{};
    std::array<std::uint32_t,kScreenWidth*kScreenHeight> pixels_{};
    std::uint16_t address_=0;
    std::uint8_t code_=0, readBuffer_=0,status_=0,firstControl_=0,lineCounter_=0,scrollYLatch_=0,scrollXLatch_=0,hcounterLatched_=0,cramLatch_=0;
    bool controlPending_=false,frameIrq_=false,lineIrq_=false,frameComplete_=false;
    bool lineCounterLoaded_=false; // First active line must see the programmed R10 preload.
    unsigned scanline_=0,lineCycle_=0;
    std::uint64_t frameNumber_=0;
    // SAT Y evaluation selects up to eight entries a line before display.
    // X coordinates / bitplanes are fetched later during rendering.
    std::array<std::uint8_t,8> spriteIndices_{};
    std::array<std::uint8_t,8> spriteRows_{};
    unsigned spriteCount_=0, preparedSpriteLine_=~0u;
    // Shared sprite fetch snapshot: first opaque sprite color and overlap
    // bits for every physical dot. Palette and display gating remain live.
    std::array<std::uint8_t,kVdpWidth> spritePixels_{};
    // Status becomes visible as the scanline advances, not at EOF.
    std::array<bool,kVdpWidth> collisionDots_{};
    std::array<std::uint8_t,8> nextSpriteIndices_{};
    std::array<std::uint8_t,8> nextSpriteRows_{};
    unsigned nextSpriteCount_=0, nextPreparedSpriteLine_=~0u;
};
}
