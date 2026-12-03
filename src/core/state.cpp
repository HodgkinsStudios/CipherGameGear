#include "ciphergg/core/system.hpp"
#include <zlib.h>
#include <type_traits>
#include <limits>
#include <cstring>
namespace ciphergg::core {
namespace {
// Explicit little-endian fields, never object memory, pointers or padding.
struct Codec {
    std::vector<uint8_t> bytes; const uint8_t* data=nullptr; size_t size=0,pos=0; bool ok=true;
    template<class T> void field(T& x){
        if constexpr(std::is_same_v<T,bool>){uint8_t v=x;field(v);if(data){if(v>1)ok=false;x=v!=0;}}
        else if constexpr(std::is_enum_v<T>){std::underlying_type_t<T> v=static_cast<std::underlying_type_t<T>>(x);field(v);if(data)x=static_cast<T>(v);}
        else {using U=std::make_unsigned_t<T>;U v=static_cast<U>(x);if(!data){for(size_t i=0;i<sizeof(T);++i)bytes.push_back(uint8_t(v>>(8*i)));}else{if(!ok||sizeof(T)>size-pos){ok=false;return;}v=0;for(size_t i=0;i<sizeof(T);++i)v|=U(data[pos++])<<(8*i);std::memcpy(&x,&v,sizeof x);}}
    }
    template<class T,size_t N> void field(std::array<T,N>& a){for(auto& x:a)field(x);}
    template<class... T> void operator()(T&... x){(field(x),...);}
};
}
struct StateCodec {
    static void fields(Codec& a,System& s,bool fifo=true){
        a(s.cpu_.cycles_,s.cpu_.irq_,s.cpu_.nmi_,s.cpu_.lastLdAIR_,s.cpu_.unsupported_,s.cpu_.eiDelay_,s.cpu_.memptr_,s.cpu_.q_,s.cpu_.interruptDataBus_);
        a(s.cpu_.r_.af,s.cpu_.r_.bc,s.cpu_.r_.de,s.cpu_.r_.hl,s.cpu_.r_.ix,s.cpu_.r_.iy,s.cpu_.r_.sp,s.cpu_.r_.pc,s.cpu_.r_.af2,s.cpu_.r_.bc2,s.cpu_.r_.de2,s.cpu_.r_.hl2,s.cpu_.r_.i,s.cpu_.r_.r,s.cpu_.r_.iff1,s.cpu_.r_.iff2,s.cpu_.r_.halted,s.cpu_.r_.interruptMode);
        a(s.bus_.workRam_,s.bus_.cartRam_,s.bus_.page_,s.bus_.mapperControl_,s.bus_.rawPage_,s.bus_.codemastersRamEnabled_,s.bus_.cartRamDirty_,s.bus_.biosEnabled_,s.bus_.workRamDisabled_);
        a(s.bus_.eeprom_.words_,s.bus_.eeprom_.phase_,s.bus_.eeprom_.command_,s.bus_.eeprom_.count_,s.bus_.eeprom_.address_,s.bus_.eeprom_.bitsLeft_,s.bus_.eeprom_.inputMode_,s.bus_.eeprom_.word_,s.bus_.eeprom_.select_,s.bus_.eeprom_.clock_,s.bus_.eeprom_.data_,s.bus_.eeprom_.output_,s.bus_.eeprom_.writeEnable_,s.bus_.eeprom_.dirty_,s.bus_.eeprom_.justDecoded_);
        a(s.video_.smsMode_,s.video_.smsPixels_,s.video_.vram_,s.video_.cram_,s.video_.regs_,s.video_.pixels_,s.video_.address_,s.video_.code_,s.video_.readBuffer_,s.video_.status_,s.video_.firstControl_,s.video_.lineCounter_,s.video_.scrollYLatch_,s.video_.scrollXLatch_,s.video_.hcounterLatched_,s.video_.cramLatch_,s.video_.controlPending_,s.video_.frameIrq_,s.video_.lineIrq_,s.video_.frameComplete_,s.video_.lineCounterLoaded_,s.video_.scanline_,s.video_.lineCycle_,s.video_.frameNumber_,s.video_.spriteIndices_,s.video_.spriteRows_,s.video_.spriteCount_,s.video_.preparedSpriteLine_,s.video_.spritePixels_,s.video_.collisionDots_,s.video_.nextSpriteIndices_,s.video_.nextSpriteRows_,s.video_.nextSpriteCount_,s.video_.nextPreparedSpriteLine_);
        a(s.audio_.mask_,s.audio_.leftMix_,s.audio_.rightMix_,s.audio_.leftArea_,s.audio_.rightArea_,s.audio_.tone_,s.audio_.volume_,s.audio_.counters_,s.audio_.psgDivider_,s.audio_.noiseFlip_,s.audio_.polar_,s.audio_.noise_,s.audio_.stereo_,s.audio_.latch_,s.audio_.lfsr_,s.audio_.sampleClock_);
        a(s.ports_.japaneseRegion_,s.ports_.memoryControl_,s.ports_.ioControl_,s.ports_.extData_,s.ports_.extDirection_,s.ports_.txLatch_,s.ports_.rxLatch_,s.ports_.serialControl_,s.ports_.txBusy_,s.ports_.rxReady_,s.ports_.frameError_,s.ports_.nmiPending_,s.ports_.lastTH_,s.ports_.cycles_,s.ports_.txStart_,s.ports_.txSequence_,s.ports_.observedPeerSequence_,s.ports_.rxEnabledAt_,s.ports_.txByte_,s.ports_.txBitCycles_,s.ports_.txValid_);
        a(s.ports_.controls_.up,s.ports_.controls_.down,s.ports_.controls_.left,s.ports_.controls_.right,s.ports_.controls_.button1,s.ports_.controls_.button2,s.ports_.controls_.start);
        a(s.pauseHeld_,s.paused_);
        if(!fifo)return;
        uint32_t count=s.audio_.fifo_.size();a(count);if(count>9600){a.ok=false;return;}
        if(a.data){s.audio_.fifo_.clear();for(uint32_t i=0;i<count&&a.ok;++i){int16_t l=0,r=0;a(l,r);s.audio_.fifo_.emplace_back(l,r);}}
        else for(auto& p:s.audio_.fifo_)a(p.first,p.second);
    }
    static bool valid(const System& s){auto& v=s.video_;auto& p=s.audio_;auto& e=s.bus_.eeprom_;auto& io=s.ports_;
        if(s.cpu_.r_.interruptMode>2||s.cpu_.eiDelay_>2||v.scanline_>=262||v.lineCycle_>=228||v.address_>=16384||v.code_>3||v.spriteCount_>8||v.nextSpriteCount_>8||p.mask_>15||p.psgDivider_>=16||p.sampleClock_>=kZ80ClockHz||p.noise_>7||p.latch_>7||e.address_>=64||e.count_>9||e.bitsLeft_>16||e.inputMode_>2||unsigned(e.phase_)>3||!io.txBitCycles_)return false;
        if((unsigned(e.phase_)==1&&!e.bitsLeft_)||p.leftMix_<-8192||p.leftMix_>8192||p.rightMix_<-8192||p.rightMix_>8192||p.leftArea_<-int64_t(kZ80ClockHz)*8192||p.leftArea_>int64_t(kZ80ClockHz)*8192||p.rightArea_<-int64_t(kZ80ClockHz)*8192||p.rightArea_>int64_t(kZ80ClockHz)*8192)return false;
        for(auto x:p.volume_)if(x>15)return false;
        for(auto x:p.tone_)if(x>1023)return false;
        for(auto x:p.counters_)if(!x||x>1024)return false;
        for(auto x:v.spriteIndices_)if(x>=64)return false;
        for(auto x:v.nextSpriteIndices_)if(x>=64)return false;
        return true;
    }
    static void commitFifo(System& target,System& scratch){target.audio_.fifo_.swap(scratch.audio_.fifo_);}
    static void identity(Codec& a,const System& s){uint32_t magic=0x31534747,rom=s.cart_.romCrc32(),n=s.cart_.size(),bios=::crc32(0,s.bios_.data(),s.bios_.size()),bn=s.bios_.size(),mapper=unsigned(s.bus_.mapper()),automatic=s.autoMapper_;a(magic,rom,n,bios,bn,mapper,automatic);}
};
std::vector<uint8_t> System::saveState() const {
    if(!romLoaded()||ports_.connected())return {};
    Codec a;a.bytes.reserve(512*1024);StateCodec::identity(a,*this);StateCodec::fields(a,const_cast<System&>(*this));uint32_t crc=::crc32(0,a.bytes.data(),a.bytes.size());a(crc);return a.bytes;
}
bool System::loadState(const uint8_t* data,size_t size){
    if(!romLoaded()||ports_.connected()||!data||size<32||size>1024*1024)return false;
    Codec id;StateCodec::identity(id,*this);if(!std::equal(id.bytes.begin(),id.bytes.end(),data))return false;
    uint32_t crc=0;for(unsigned i=0;i<4;++i)crc|=uint32_t(data[size-4+i])<<(8*i);if(crc!=::crc32(0,data,size-4))return false;
    // Decode into detached scratch hardware first; reject corrupt data atomically.
    System scratch;Codec a;a.data=data;a.size=size-4;a.pos=id.bytes.size();StateCodec::fields(a,scratch);
    if(!a.ok||a.pos!=a.size||!StateCodec::valid(scratch)||scratch.video_.smsMode()!=cart_.smsMode()||(scratch.bus_.biosEnabled_&&bios_.empty()))return false;
    Codec b;b.data=data;b.size=size-4;b.pos=id.bytes.size();StateCodec::fields(b,*this,false);StateCodec::commitFifo(*this,scratch);
    // Restored battery RAM must be persisted even if the snapshot's dirty flag was clear.
    bus_.cartRamDirty_=true;bus_.eeprom_.dirty_=true;return true;
}
}
