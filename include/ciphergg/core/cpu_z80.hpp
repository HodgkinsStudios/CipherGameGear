#pragma once
#include <cstdint>
#include <functional>
namespace ciphergg::core {
struct Z80Registers {
    std::uint16_t af=0, bc=0, de=0, hl=0, ix=0, iy=0, sp=0xffff, pc=0;
    std::uint16_t af2=0, bc2=0, de2=0, hl2=0;
    std::uint8_t i=0, r=0;
    bool iff1=false, iff2=false, halted=false;
    std::uint8_t interruptMode=0;
};
class CpuZ80 {
public:
    using Reader=std::function<std::uint8_t(std::uint16_t)>;
    using Writer=std::function<void(std::uint16_t,std::uint8_t)>;
    using Clock=std::function<void(unsigned)>;
    void reset() { r_={}; cycles_=0; irq_=false; nmi_=false; lastLdAIR_=false; unsupported_=0; eiDelay_=0; memptr_=0; q_=0; interruptDataBus_=0xff; }
    const Z80Registers& registers() const {return r_;}
    // BIOS-less compatibility entry: firmware normally provides a valid stack
    // before handing control to cartridges. Do not alter raw CPU reset behavior.
    void initializeCartridgeStack(std::uint16_t sp) { r_.sp=sp; }
    std::uint64_t cycles() const {return cycles_;}
    // Internal Z80 WZ/MEMPTR state; exposed only to diagnostic C++ tests.
    std::uint16_t memptr() const {return memptr_;}
    // The Q latch is internal to the NMOS Z80; diagnostics can inspect it.
    std::uint8_t flagLatchQ() const {return q_;}
    // The peripheral-supplied byte for IM0 opcode / IM2 vector acknowledge.
    // A disconnected Game Gear data bus reads all ones (RST $38 in IM0).
    void setInterruptDataBus(std::uint8_t value){interruptDataBus_=value;}
    void requestInterrupt(bool state){irq_=state;}
    void requestNmi(){nmi_=true;}
    // Optional clock sink receives elapsed T-states before each bus transfer completes.
    // Internal phases are explicitly scheduled for bus-sensitive instructions; pin-level timing is still pending.
    unsigned step(const Reader& mem, const Writer& write, const Reader& in, const Writer& out, const Clock& clock={});
    unsigned unsupported() const {return unsupported_;}
private:
    friend struct StateCodec;
    Z80Registers r_{};
    std::uint64_t cycles_=0;
    bool irq_=false,nmi_=false,lastLdAIR_=false;
    unsigned unsupported_=0, eiDelay_=0;
    std::uint16_t memptr_=0;
    std::uint8_t q_=0,interruptDataBus_=0xff;
};
}
