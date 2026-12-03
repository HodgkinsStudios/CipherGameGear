#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace ciphergg::core {
// 93C46-compatible Microwire EEPROM in 64 x 16-bit organization (128 bytes).
// The cartridge adapter uses $FFFC bit 3 to enable memory-mapped access,
// and $8000 bit 2 (active-high select), bit 1 (clock), bit 0 (bidirectional
// data). The EEPROM state machine is independent of the rest of the bus.
class Eeprom93c46 {
public:
    static constexpr std::size_t kBytes=128;
    Eeprom93c46(){words_.fill(0xffff);resetProtocol();}
    void eraseContents(){words_.fill(0xffff);dirty_=false;resetProtocol();}
    void resetProtocol(){phase_=Phase::Command;select_=false;clock_=false;data_=false;output_=true;
        command_=0;count_=0;address_=0;bitsLeft_=0;writeEnable_=false;}
    void setLines(std::uint8_t value){
        const bool selected=(value&4)!=0,clock=(value&2)!=0,di=(value&1)!=0;
        if(!selected){select_=false;clock_=clock;data_=di;phase_=Phase::Command;
            count_=0;command_=0;output_=true;justDecoded_=false;return;}
        if(!select_){select_=true;phase_=Phase::Command;count_=0;command_=0;output_=true;justDecoded_=false;}
        if(!clock_ && clock){
            if(phase_==Phase::Command){
                if(count_==0 && !di){ /* start bit has not arrived */ }
                else {
                    command_=(command_<<1)|(di?1u:0u);
                    if(++count_==9){decode();}
                }
            }else if(phase_==Phase::Input){
                word_=(std::uint16_t)((word_<<1)|(di?1u:0u));
                if(--bitsLeft_==0){commit();phase_=Phase::Done;output_=true;}
            }
        }
        // EEPROM shifts read data on CLK rising edges, matching the cartridge wiring.
        if(!clock_ && clock && phase_==Phase::Output && !justDecoded_){
            if(bitsLeft_==0){address_=(address_+1)&63;word_=words_[address_];bitsLeft_=16;}
            output_=(word_ & (std::uint16_t(1u)<<(bitsLeft_-1)))!=0;
            --bitsLeft_;
        }
        justDecoded_=false;
        clock_=clock;data_=di;
    }
    std::uint8_t readPin()const {return std::uint8_t((select_?4:0) | 2 | (output_?1:0));}
    bool dirty()const{return dirty_;}
    void clearDirty(){dirty_=false;}
    bool load(const std::uint8_t* data,std::size_t len){
        if(!data||len!=kBytes)return false;
        for(unsigned i=0;i<64;i++)words_[i]=std::uint16_t((unsigned(data[i*2])<<8)|data[i*2+1]);
        dirty_=false;resetProtocol();return true;
    }
    std::size_t save(std::uint8_t* out,std::size_t capacity)const {
        if(!out||capacity<kBytes)return kBytes;
        for(unsigned i=0;i<64;i++){out[i*2]=words_[i]>>8;out[i*2+1]=words_[i]&255;}
        return kBytes;
    }
    std::uint16_t word(unsigned addr)const{return words_[addr&63];}
private:
    friend struct StateCodec;
    friend class System;
    enum class Phase : std::uint8_t {Command,Input,Output,Done};
    void decode(){
        justDecoded_=true;
        const unsigned opcode=(command_>>6)&3,addr=command_&63;
        address_=addr;
        if(opcode==2){ // READ: dummy 0 followed by data bits
            word_=words_[address_];bitsLeft_=16;output_=false;phase_=Phase::Output;
        }else if(opcode==1){ // WRITE word
            word_=0;bitsLeft_=16;phase_=Phase::Input;inputMode_=1;
        }else if(opcode==3){ // ERASE word
            if(writeEnable_ && words_[address_]!=0xffff){words_[address_]=0xffff;dirty_=true;}
            phase_=Phase::Done;
        }else { // EWDS, WRAL, ERAL, EWEN: subcode in address bits 5..4
            switch(addr>>4){
                case 0:writeEnable_=false;phase_=Phase::Done;break;
                case 1:word_=0;bitsLeft_=16;phase_=Phase::Input;inputMode_=2;break;
                case 2:
                    if(writeEnable_)for(auto& w:words_)if(w!=0xffff){w=0xffff;dirty_=true;}
                    phase_=Phase::Done;break;
                case 3:writeEnable_=true;phase_=Phase::Done;break;
            }
        }
    }
    void commit(){
        if(!writeEnable_)return;
        if(inputMode_==1){if(words_[address_]!=word_){words_[address_]=word_;dirty_=true;}}
        else if(inputMode_==2){for(auto& w:words_)if(w!=word_){w=word_;dirty_=true;}}
    }
    std::array<std::uint16_t,64> words_{};
    Phase phase_=Phase::Command;
    std::uint32_t command_=0;
    unsigned count_=0,address_=0,bitsLeft_=0,inputMode_=0;
    std::uint16_t word_=0;
    bool select_=false,clock_=false,data_=false,output_=true,writeEnable_=false,dirty_=false,justDecoded_=false;
};
} // namespace ciphergg::core
