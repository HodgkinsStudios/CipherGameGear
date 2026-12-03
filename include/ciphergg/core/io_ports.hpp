#pragma once
#include <cstdint>
#include <array>
#include <algorithm>

namespace ciphergg::core {
struct Controls { bool up=false,down=false,left=false,right=false,button1=false,button2=false,start=false; };

// Game Gear EXT connector. A link is a physically crossed 7-wire connection,
// not a packet queue. Both peers must use the same CPU-cycle timebase and
// should be advanced in interleaved instruction order (see runLinkedFramePair).
class IoPorts {
public:
    IoPorts()=default;
    IoPorts(const IoPorts&)=delete;
    IoPorts& operator=(const IoPorts&)=delete;
    ~IoPorts(){ disconnect(); }

    void reset(){
        controls_={}; memoryControl_=0; ioControl_=0xff;
        extData_=0; extDirection_=0xff; txLatch_=0; rxLatch_=0xff;
        serialControl_=0; txBusy_=rxReady_=frameError_=false;
        // Keep the software event generation monotonic across one-console
        // resets, so a connected receiver never mistakes a new byte for
        // an old transmission with a recycled sequence number.
        cycles_=0; txStart_=0; txByte_=0;txBitCycles_=bitCycles(0);txValid_=false;
        observedPeerSequence_=peer_?peer_->txSequence_:0;
        rxEnabledAt_=0; nmiPending_=false; lastTH_=true;
        lastTH_=(extPins()&0x40)!=0;
        if(peer_)peer_->syncTH();
    }
    void setControls(const Controls& controls){controls_=controls;}
    Controls controls() const{return controls_;}
    void setJapaneseRegion(bool japanese){japaneseRegion_=japanese;}
    bool japaneseRegion()const{return japaneseRegion_;}
    std::uint8_t start() const {return static_cast<std::uint8_t>((japaneseRegion_?0x3f:0x7f)|(controls_.start?0:0x80));}
    std::uint8_t joy() const {return static_cast<std::uint8_t>(((extPins()&0x03)<<6) |
        (controls_.up?0:1) | (controls_.down?0:2) | (controls_.left?0:4) |
        (controls_.right?0:8) | (controls_.button1?0:16) | (controls_.button2?0:32));}
    std::uint8_t extSecondPort() const {
        const unsigned pins=extPins();
        return static_cast<std::uint8_t>(0x70 | ((pins&0x40)<<1) |
            ((pins&0x20)>>2) | ((pins&0x10)>>2) |
            ((pins&0x08)>>2) | ((pins&0x04)>>2));
    }
    std::uint8_t memoryControl()const{return memoryControl_;}
    void setMemoryControl(std::uint8_t n){memoryControl_=n;}
    void setIoControl(std::uint8_t n){ioControl_=n;}
    std::uint8_t ioControl() const{return ioControl_;}

    // Non-owning connection: both ends disconnect automatically if either
    // endpoint is destroyed. No separate cable allocation or ABI object.
    void connect(IoPorts& other){
        if(&other==this)return;
        disconnect(); other.disconnect();
        peer_=&other;other.peer_=this;
        observedPeerSequence_=other.txSequence_;
        other.observedPeerSequence_=txSequence_;
        syncTH();other.syncTH();
    }
    void disconnect(){
        if(!peer_)return;
        IoPorts* other=peer_;peer_=nullptr;
        if(other->peer_==this){other->peer_=nullptr;other->syncTH();}
        syncTH();
    }
    bool connected() const{return peer_!=nullptr;}
    bool connectedTo(const IoPorts& other)const{return peer_==&other;}
    std::uint64_t cycles()const{return cycles_;}
    static std::uint32_t bitCycles(unsigned speed){
        // NTSC master clock / 3 = 3,579,545 Hz. Baud 4800/2400/1200/300.
        constexpr std::array<std::uint32_t,4> baud{{4800,2400,1200,300}};
        const auto rate=baud[speed&3];
        return (3579545u+rate/2)/rate;
    }
    std::uint8_t extPins() const {
        unsigned pins=0;
        for(unsigned pin=0;pin<7;pin++){
            unsigned remotePin=(pin<4)?((pin+2)&3):(pin==4?5:pin==5?4:6);
            const bool level=pinOutput(pin)?outputLevel(pin):
                (peer_ && peer_->pinOutput(remotePin)?peer_->outputLevel(remotePin):true);
            if(level)pins|=1u<<pin;
        }
        return static_cast<std::uint8_t>(pins);
    }
    std::uint8_t serial(unsigned port){
        switch(port){
            case 1:return static_cast<std::uint8_t>((extData_&0x80)|extPins());
            case 2:return extDirection_;
            case 3:return txLatch_;
            case 4:{const auto value=rxLatch_;rxReady_=false;return value;}
            case 5:return static_cast<std::uint8_t>(serialControl_ |
                (txBusy_?1:0)|(rxReady_?2:0)|(frameError_?4:0));
            default:return 0xff;
        }
    }
    void setSerial(unsigned port,std::uint8_t v){
        switch(port){
            case 1:extData_=v;notifyPeer();break;
            case 2:extDirection_=v;syncTH();notifyPeer();break;
            case 3:
                txLatch_=v;
                if((serialControl_&0x10) && !txBusy_){
                    txBusy_=true;txStart_=cycles_;txByte_=v;txBitCycles_=bitCycles(serialControl_>>6);txValid_=true;++txSequence_;
                    notifyPeer();
                }
                break;
            case 5:{
                const bool wasReceiving=(serialControl_&0x20)!=0;
                serialControl_=v&0xf8;
                if(!wasReceiving && (serialControl_&0x20)){
                    rxEnabledAt_=cycles_;
                    observedPeerSequence_=peer_?peer_->txSequence_:0;
                }
                if(!(serialControl_&0x10)){txBusy_=false;txValid_=false;}
                notifyPeer();
                break;
            }
            default:break; // $04 RX is read-only
        }
    }
    // CPU clock periods, advanced *after* each Z80 instruction. This is a
    // byte-accurate scheduled UART model, not a per-T-state Z80 bus model.
    void clock(unsigned tstates){
        cycles_+=tstates;
        if(txBusy_ && cycles_>=txStart_+10ull*txBitCycles_){
            txBusy_=false;notifyPeer();
        }
        if(peer_ && (serialControl_&0x20) && peer_->txValid_ &&
           peer_->txSequence_!=observedPeerSequence_){
            if(peer_->txStart_>=rxEnabledAt_){
                const std::uint64_t bit=bitCycles(serialControl_>>6);
                const std::uint64_t receiveEnd=peer_->txStart_+(19*bit+1)/2;
                if(cycles_>=receiveEnd){
                    std::uint8_t result=0;
                    const bool start=peer_->txPinAt(peer_->txStart_+bit/2);
                    for(unsigned i=0;i<8;++i)
                        if(peer_->txPinAt(peer_->txStart_+(3+2*i)*bit/2))result|=1u<<i;
                    const bool stop=peer_->txPinAt(receiveEnd);
                    frameError_=start || !stop;
                    rxLatch_=result;rxReady_=true;
                    observedPeerSequence_=peer_->txSequence_;
                    if(serialControl_&0x08)nmiPending_=true;
                }
            }else observedPeerSequence_=peer_->txSequence_;
        }
        syncTH();
    }
    bool takeNmi(){bool result=nmiPending_;nmiPending_=false;return result;}
    bool serialTransmitBusy()const{return txBusy_;}

private:
    friend struct StateCodec;
    bool pinOutput(unsigned pin)const{
        if(pin==4&&(serialControl_&0x10))return true;
        if(pin==5&&(serialControl_&0x20))return false;
        return (extDirection_&(1u<<pin))==0;
    }
    bool txPinAt(std::uint64_t when) const{
        if(!txValid_ || txSequence_==0 || when<txStart_)return true;
        const std::uint64_t span=txBitCycles_;
        const unsigned pos=unsigned(std::min<std::uint64_t>((when-txStart_)/span,10));
        if(pos==0)return false;
        if(pos<=8)return ((txByte_>>(pos-1))&1)!=0;
        return true;
    }
    bool outputLevel(unsigned pin)const{
        if(pin==4 && (serialControl_&0x10) && txSequence_!=0)return txPinAt(cycles_);
        return (extData_&(1u<<pin))!=0;
    }
    void notifyPeer(){if(peer_)peer_->syncTH();}
    void syncTH(){
        const bool high=(extPins()&0x40)!=0;
        if(lastTH_ && !high && (extDirection_&0xc0)==0x40)nmiPending_=true;
        lastTH_=high;
    }
    Controls controls_{};
    bool japaneseRegion_=false;
    std::uint8_t memoryControl_=0,ioControl_=0xff;
    std::uint8_t extData_=0,extDirection_=0xff,txLatch_=0,rxLatch_=0xff,serialControl_=0;
    bool txBusy_=false,rxReady_=false,frameError_=false,nmiPending_=false,lastTH_=true;
    std::uint64_t cycles_=0,txStart_=0,txSequence_=0,observedPeerSequence_=0,rxEnabledAt_=0;
    std::uint8_t txByte_=0;
    std::uint32_t txBitCycles_=bitCycles(0);
    bool txValid_=false;
    IoPorts* peer_=nullptr;
};
}
