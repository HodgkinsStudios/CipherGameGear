// CP15: Game Gear physical EXT crossover, 8N1 UART, status and NMIs.
// References: Sega Game Gear Hardware Reference Manual (Rev.1),
// SMS Power Gear-to-Gear Cable and Charles MacDonald (2004) EXT observations.
#include "ciphergg/core/io_ports.hpp"
#include "ciphergg/core/system.hpp"
#include "ciphergg/api.h"
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace ciphergg::core;

static void advance(IoPorts& a,IoPorts& b,unsigned cycles,unsigned step=13){
    for(unsigned elapsed=0;elapsed<cycles;elapsed+=step){
        const unsigned n=std::min(step,cycles-elapsed);
        a.clock(n);b.clock(n);
    }
}
int main(){
    // Actual cable wiring PC0<->PC2, PC1<->PC3, TX<->RX, TH<->TH.
    {
        IoPorts a,b; a.reset();b.reset();a.connect(b);
        assert(a.connected() && b.connected());
        for(unsigned pin=0;pin<7;pin++){
            const unsigned remote=(pin<4)?((pin+2)&3):(pin==4?5:pin==5?4:6);
            a.reset();b.reset();
            a.setSerial(2,std::uint8_t(0xff & ~(1u<<pin)));
            a.setSerial(1,std::uint8_t(0x7f & ~(1u<<pin)));
            assert((b.serial(1)&(1u<<remote))==0);
            assert((a.serial(1)&(1u<<pin))==0);
            a.setSerial(1,0x7f);
            assert((b.serial(1)&(1u<<remote))!=0);
        }
        // TH NMI only when physical remote output falls and D7=0, D6 input.
        a.reset();b.reset();
        a.setSerial(2,0xbf); // TH output
        b.setSerial(2,0x40); // TH input with NMI enabled
        a.setSerial(1,0x40);assert(!b.takeNmi());
        a.setSerial(1,0x00);assert(b.takeNmi());assert(!b.takeNmi());
        a.setSerial(1,0x40);b.setSerial(2,0xc0); // suppress TH NMI
        a.setSerial(1,0);assert(!b.takeNmi());
        b.disconnect();assert(!a.connected() && !b.connected());
        assert((b.serial(1)&0x40)!=0); // disconnected TH pulled high
    }
    std::uint64_t checked=0;
    // All 256 UART payloads at each baud; 8N1 bit order & TX/RX status.
    for(unsigned speed=0;speed<4;speed++){
        for(unsigned value=0;value<256;value++){
            IoPorts a,b;a.reset();b.reset();a.connect(b);
            a.setSerial(5,std::uint8_t((speed<<6)|0x10));
            b.setSerial(5,std::uint8_t((speed<<6)|0x28));
            assert((b.serial(5)&7)==0);
            a.setSerial(3,std::uint8_t(value));
            assert((a.serial(5)&1)==1);
            assert((b.serial(1)&0x20)==0); // crossed start bit
            const auto bit=IoPorts::bitCycles(speed);
            advance(a,b,bit*9);
            assert((b.serial(5)&2)==0);
            advance(a,b,bit);
            assert((a.serial(5)&1)==0);
            assert((b.serial(5)&7)==2); // RX ready, no framing error
            assert(b.takeNmi());assert(!b.takeNmi());
            assert(b.serial(4)==value);
            assert((b.serial(5)&2)==0); // reading RX acknowledges RX-ready
            checked++;
        }
    }
    // Follow the actual TX pin throughout a frame: one low start, LSB first,
    // and one high stop at 4800bps. Verify the cross-wired receiver input.
    {
        IoPorts a,b;a.reset();b.reset();a.connect(b);
        a.setSerial(5,0x10); b.setSerial(5,0x20);
        a.setSerial(3,0xa6);
        const unsigned bit=IoPorts::bitCycles(0);
        const std::array<unsigned,10> expected{{0,0,1,1,0,0,1,0,1,1}};
        for(unsigned n=0;n<10;n++){
            advance(a,b,bit/2);
            assert(unsigned((b.serial(1)>>5)&1)==expected[n]);
            advance(a,b,bit-bit/2);
        }
        assert(b.serial(4)==0xa6);
        assert((a.serial(5)&1)==0);
    }
    // UART receive-enable edge and a baud-change mid-transfer must not
    // retime a byte already being transmitted.
    {
        IoPorts a,b;a.reset();b.reset();a.connect(b);
        a.setSerial(5,0x10); b.setSerial(5,0x00);
        a.setSerial(3,0x3c);advance(a,b,IoPorts::bitCycles(0)*2);
        b.setSerial(5,0x20); // already in progress: no phantom byte
        advance(a,b,IoPorts::bitCycles(0)*9);
        assert((b.serial(5)&2)==0);
        a.setSerial(3,0x53);
        // bit-rate selection changes after the new transmit starts;
        // the in-flight frame keeps its original baud clock.
        a.setSerial(5,0x50);
        advance(a,b,IoPorts::bitCycles(0)*11);
        assert((b.serial(5)&2)!=0 && b.serial(4)==0x53);
    }
    // An externally driven TH falling edge must reach the actual Z80 NMI
    // vector and return through RETN, rather than only setting a latch.
    {
        System a,b;
        std::vector<std::uint8_t> rom(32768,0x00);
        rom[0]=0x76; // HALT until NMI
        const std::array<std::uint8_t,7> routine{{0x3e,0x77,0x32,0x03,0xc0,0xed,0x45}};
        for(unsigned i=0;i<routine.size();i++)rom[0x66+i]=routine[i];
        assert(a.loadRomBytes(rom.data(),rom.size()).ok);
        assert(b.loadRomBytes(rom.data(),rom.size()).ok);
        a.ports().connect(b.ports());
        a.ports().setSerial(2,0xbf); // drive TH
        b.ports().setSerial(2,0x40); // input TH, NMI enabled
        a.ports().setSerial(1,0x40);
        a.ports().setSerial(1,0x00); // external TH falling edge
        for(unsigned i=0;i<12;i++)b.stepInstruction();
        assert(b.bus().read(0xc003)==0x77); // ran the NMI routine
    }
    // A receiver with the wrong baud rate samples a low data bit where its
    // stop bit belongs. The FRER status bit then exposes a framing error.
    {
        IoPorts a,b;a.reset();b.reset();a.connect(b);
        a.setSerial(5,0x50); // 2400 bps TX
        b.setSerial(5,0x20); // 4800 bps RX
        a.setSerial(3,0x00);
        advance(a,b,IoPorts::bitCycles(0)*10+20);
        assert((b.serial(5)&0x06)==0x06); // RXRD and FRER
        (void)b.serial(4);
        assert(!(b.serial(5)&0x02));
    }
    // No peer: transmitting has a finite busy interval, but cannot receive.
    {
        IoPorts a;a.reset();a.setSerial(5,0x10);
        a.setSerial(3,0xe3);assert((a.serial(5)&1)!=0);
        a.clock(IoPorts::bitCycles(0)*9);assert((a.serial(5)&1)!=0);
        a.clock(IoPorts::bitCycles(0));assert((a.serial(5)&7)==0);
        assert(a.serial(4)==0xff);
    }
    // Independent full-duplex transfers, receiver disabled, link disconnect.
    {
        IoPorts a,b;a.reset();b.reset();a.connect(b);
        a.setSerial(5,0x30);b.setSerial(5,0x30);
        a.setSerial(3,0x96);b.setSerial(3,0x39);
        advance(a,b,IoPorts::bitCycles(0)*10+25);
        assert(a.serial(4)==0x39 && b.serial(4)==0x96);
        assert((a.serial(5)&7)==0 && (b.serial(5)&7)==0);
        b.setSerial(5,0x10); // receiver disabled
        a.setSerial(3,0xa7);
        advance(a,b,IoPorts::bitCycles(0)*11);
        assert(!(b.serial(5)&2));
        a.disconnect();assert(!a.connected() && !b.connected());
        a.setSerial(3,0xa5);advance(a,b,IoPorts::bitCycles(0)*11);
        assert(!(b.serial(5)&2));
    }
    // Parallel (non-UART) link: sender drives PC0 low, which arrives on
    // receiver PC2. A real Z80 polling loop detects the externally driven bit.
    {
        System sender,receiver;
        std::vector<std::uint8_t> sendRom(32768,0),recvRom(32768,0);
        const std::array<std::uint8_t,9> sending{{0x3e,0xfe,0xd3,0x02,0x3e,0x00,0xd3,0x01,0x76}};
        const std::array<std::uint8_t,14> receiving{{0xdb,0x01,0xe6,0x04,0x20,0xfa,
            0x3e,0x5a,0x32,0x09,0xc0,0x76,0x00,0x00}};
        std::copy(sending.begin(),sending.end(),sendRom.begin());
        std::copy(receiving.begin(),receiving.end(),recvRom.begin());
        assert(sender.loadRomBytes(sendRom.data(),sendRom.size()).ok);
        assert(receiver.loadRomBytes(recvRom.data(),recvRom.size()).ok);
        sender.ports().connect(receiver.ports());
        assert(System::runLinkedFramePair(sender,receiver));
        assert(receiver.bus().read(0xc009)==0x5a);
    }
    // Two synthetic Game Gear Z80 programs really exchange a byte by OUT / IN
    // while both emulated systems advance together (not just direct port API).
    {
        System sender,receiver;
        std::vector<std::uint8_t> sendRom(32768,0);
        std::vector<std::uint8_t> recvRom(32768,0);
        const std::array<std::uint8_t,9> sending{{0x3e,0x10,0xd3,0x05,0x3e,0xc6,0xd3,0x03,0x76}};
        const std::array<std::uint8_t,16> receiving{{0x3e,0x20,0xd3,0x05,0xdb,0x05,0xe6,0x02,
            0x28,0xfa,0xdb,0x04,0x32,0x08,0xc0,0x76}};
        std::copy(sending.begin(),sending.end(),sendRom.begin());
        std::copy(receiving.begin(),receiving.end(),recvRom.begin());
        assert(sender.loadRomBytes(sendRom.data(),sendRom.size()).ok);
        assert(receiver.loadRomBytes(recvRom.data(),recvRom.size()).ok);
        sender.ports().connect(receiver.ports());
        assert(System::runLinkedFramePair(sender,receiver));
        assert(receiver.bus().read(0xc008)==0xc6);
        assert((receiver.ports().serial(5)&2)==0); // CPU consumed receive buffer
        assert(sender.cpu().unsupported()==0 && receiver.cpu().unsupported()==0);
    }
    // C ABI stays 1; additive pairing exports allow two genuine core handles.
    {
        assert(ciphergg_abi_version()==1);
        ciphergg_handle* a=ciphergg_create();ciphergg_handle* b=ciphergg_create();
        assert(a && b && ciphergg_link_connect(a,b));
        assert(ciphergg_link_connected(a) && ciphergg_link_connected(b));
        std::vector<std::uint8_t> rom(32768,0); // synthetic NOP cartridge
        assert(ciphergg_load_rom_bytes(a,rom.data(),rom.size()));
        assert(ciphergg_load_rom_bytes(b,rom.data(),rom.size()));
        assert(ciphergg_run_linked_frame_pair(a,b));
        assert(ciphergg_debug_frame_number(a)==1 && ciphergg_debug_frame_number(b)==1);
        assert(ciphergg_run_linked_frame_pair(a,b));
        assert(ciphergg_debug_frame_number(a)==2 && ciphergg_debug_frame_number(b)==2);
        assert(!ciphergg_link_connect(a,a));
        ciphergg_handle* c=ciphergg_create();
        assert(c);
        assert(!ciphergg_run_linked_frame_pair(a,c)); // not the correct peer
        ciphergg_destroy(c);
        ciphergg_destroy(a);assert(!ciphergg_link_connected(b));
        ciphergg_link_disconnect(b);ciphergg_destroy(b);
    }
    std::cout<<"CP15 link pin crossover, TH NMI, "<<checked<<" UART byte/baud cases, full duplex, disabled RX, disconnect, C ABI pairing: PASS\n";
}
