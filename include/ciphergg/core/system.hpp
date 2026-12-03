#pragma once
#include "ciphergg/core/audio_psg.hpp"
#include "ciphergg/core/bus.hpp"
#include "ciphergg/core/cpu_z80.hpp"
#include "ciphergg/core/io_ports.hpp"
#include "ciphergg/core/video_vdp.hpp"
#include <filesystem>
#include <vector>
namespace ciphergg::core {
class System {
public:
    System();
    System(const System&)=delete;
    System& operator=(const System&)=delete;
    Result loadRom(const std::filesystem::path& path);
    Result loadRomBytes(const std::uint8_t* bytes,std::size_t size);
    Result loadBiosImage(const std::vector<std::uint8_t>& data);
    void reset();
    void setMapper(MapperKind kind) { autoMapper_=false; bus_.setMapper(kind); reset(); }
    void setMapperAuto() { autoMapper_=true; selectMapper(); reset(); }
    bool mapperAuto() const { return autoMapper_; }
    void pause();
    void resume();
    RunState state() const;
    bool biosLoaded() const {return bios_.size()==kBiosBytes;}
    bool romLoaded() const {return cart_.loaded();}
    const Cartridge& cartridge() const {return cart_;}
    Bus& bus(){return bus_;}
    const Bus& bus()const{return bus_;}
    IoPorts& ports(){return ports_;}
    const IoPorts& ports()const{return ports_;}
    const CpuZ80& cpu()const{return cpu_;}
    const VideoVdp& video()const{return video_;}
    AudioPsg& audio(){return audio_;}
    bool runFrame();
    std::vector<std::uint8_t> saveState() const;
    bool loadState(const std::uint8_t*,std::size_t);
    // Interleave two linked systems on the same Z80 clock timeline. Both
    // finish a frame without running one whole console ahead of its peer.
    static bool runLinkedFramePair(System& left, System& right);
    unsigned stepInstruction();
private:
    friend struct StateCodec;
    void selectMapper() { if(autoMapper_) bus_.setMapper(detectMapper(cart_.romCrc32(),cart_.size())); }
    bool autoMapper_=true;
    bool pauseHeld_=false;
    std::uint8_t input(std::uint16_t port);
    void output(std::uint16_t port,std::uint8_t v);
    Cartridge cart_;
    Bus bus_;
    CpuZ80 cpu_;
    VideoVdp video_;
    AudioPsg audio_;
    IoPorts ports_;
    std::vector<std::uint8_t> bios_;
    bool paused_=false;
};
}
