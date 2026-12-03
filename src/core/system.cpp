#include "ciphergg/core/system.hpp"
namespace ciphergg::core {
System::System(){bus_.attach(&cart_);reset();}
Result System::loadRom(const std::filesystem::path& path){auto r=cart_.load(path);if(r.ok){bus_.setPatches({});bus_.attach(&cart_);selectMapper();std::vector<std::uint8_t> blank(Bus::sramSize(),0);bus_.loadSram(blank.data(),blank.size());bus_.eeprom().eraseContents();reset();}return r;}
Result System::loadRomBytes(const std::uint8_t* p,std::size_t n){auto r=cart_.loadBytes(p,n);if(r.ok){bus_.setPatches({});bus_.attach(&cart_);selectMapper();std::vector<std::uint8_t> blank(Bus::sramSize(),0);bus_.loadSram(blank.data(),blank.size());bus_.eeprom().eraseContents();reset();}return r;}
Result System::loadBiosImage(const std::vector<std::uint8_t>& image){if(image.size()!=kBiosBytes)return Result::failure("BIOS must be 1,024 bytes.");bios_=image;reset();return Result::success();}
void System::reset(){bus_.attach(&cart_);bus_.setBios(bios_);bus_.reset();cpu_.reset();
    // The official 1 KiB GG boot firmware clears RAM and initializes SP to
    // $DFF0 before entering the game. In the BIOS-less launch path we already
    // provide cleared RAM; reproduce its stack handoff for games that call
    // subroutines before installing their own SP. With real firmware loaded,
    // leave CPU reset registers untouched and let BIOS execute normally.
    if(bios_.empty())cpu_.initializeCartridgeStack(0xdff0);
    video_.setSmsMode(cart_.smsMode());video_.reset();audio_.reset();ports_.reset();pauseHeld_=false;
    if(bios_.empty())video_.initializeCartridgeRegisters();
    paused_=false;}
void System::pause(){if(cart_.loaded())paused_=true;}
void System::resume(){paused_=false;}
RunState System::state()const{return !cart_.loaded()?RunState::NoCartridge:paused_?RunState::Paused:RunState::Ready;}
std::uint8_t System::input(std::uint16_t p){const auto port=std::uint8_t(p);
    if(cart_.smsMode() && port<0x40)return 0xff;
    if(cart_.smsMode() && port>=0xc0){
        if(ports_.memoryControl()&4)return 0xff;
        return (port&1)?ports_.extSecondPort():ports_.joy();
    }
    if(port==0)return ports_.start();
    if(port>=1&&port<=5)return ports_.serial(port);
    if(port==6)return audio_.stereo();
    if(port<0x40)return 0xff;
    if(port<0x80)return (port&1)?video_.hcounterPort():video_.vcounter();
    if(port<0xc0)return (port&1)?video_.readControl():video_.readData();
    // Native GG mode: $C0/$DC mirror joypad+EXT PC1/PC0, while
    // $C1/$DD expose EXT TH/TR/TL/D3/D2. No other $C0-$FF mirrors.
    // The GG does not implement the SMS I/O-chip-disable bit in $3E.
    if(port==0xc0 || port==0xdc)return ports_.joy();
    if(port==0xc1 || port==0xdd)return ports_.extSecondPort();
    return 0xff;
}
void System::output(std::uint16_t p,std::uint8_t value){const auto port=std::uint8_t(p);
    // The BIOS deliberately writes F5/FA/FF to port 02 during its mode
    // probe. In SMS mode the low GG-specific registers do not behave as
    // memory control aliases: treating FF as a $3E write kills the real BIOS.
    // Keep the low register block inactive, with native $3E/$3F control.
    if(cart_.smsMode() && port<=6)return;
    if(!cart_.smsMode() && port<=6){if(port==6)audio_.setStereo(value);else if(port>=1)ports_.setSerial(port,value);return;}
    if(port<0x40){if(port&1){
        // $3F P1 TH output (direction b1=0, level b5). The rising
        // edge freezes the horizontal position seen at $7F.
        const auto old=ports_.ioControl();
        const bool oldHigh=(old&0x02)!=0 || (old&0x20)!=0;
        const bool newHigh=(value&0x02)!=0 || (value&0x20)!=0;
        if(!oldHigh && newHigh)video_.latchHCounter();
        ports_.setIoControl(value);
    }else {ports_.setMemoryControl(value);bus_.setMemoryControl(value);}return;}
    if(port<0x80){audio_.write(value);return;}
    if(port<0xc0){if(port&1)video_.writeControl(value);else video_.writeData(value);}
}
unsigned System::stepInstruction(){
    cpu_.requestInterrupt(video_.interrupt());
    if(cart_.smsMode()){
        const bool pressed=ports_.controls().start;
        if(pressed&&!pauseHeld_)cpu_.requestNmi();
        pauseHeld_=pressed;
        (void)ports_.takeNmi();
    }else if(ports_.takeNmi())cpu_.requestNmi();
    unsigned cycles=cpu_.step([this](std::uint16_t a){return bus_.read(a);},[this](std::uint16_t a,std::uint8_t b){bus_.write(a,b);},
        [this](std::uint16_t p){return input(p);},[this](std::uint16_t p,std::uint8_t b){output(p,b);},
        [this](unsigned elapsed){video_.clock(elapsed);audio_.clock(elapsed);ports_.clock(elapsed);});
    return cycles;
}
bool System::runFrame(){
    if(!cart_.loaded()||paused_)return false;
    // Frame boundaries follow VDP scanline rollover; no long-term 1-instruction drift.
    const std::uint64_t nextFrame=video_.frameNumber()+1;
    unsigned count=0;
    while(video_.frameNumber()<nextFrame && ++count<100000)stepInstruction();
    return video_.frameNumber()>=nextFrame;
}
}

namespace ciphergg::core {
bool System::runLinkedFramePair(System& left,System& right){
    if(&left==&right || !left.romLoaded() || !right.romLoaded() ||
       left.paused_ || right.paused_ || !left.ports_.connected() ||
       !right.ports_.connected() || !left.ports_.connectedTo(right.ports_))return false;
    const std::uint64_t nextLeft=left.video_.frameNumber()+1;
    const std::uint64_t nextRight=right.video_.frameNumber()+1;
    unsigned steps=0;
    while(steps++ < 200000){
        const bool unfinishedLeft=left.video_.frameNumber()<nextLeft;
        const bool unfinishedRight=right.video_.frameNumber()<nextRight;
        if(!unfinishedLeft && !unfinishedRight)return true;
        if(unfinishedLeft && (!unfinishedRight || left.cpu_.cycles()<=right.cpu_.cycles()))
            left.stepInstruction();
        else right.stepInstruction();
    }
    return false;
}
}
