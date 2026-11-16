#include "ciphergg/platform/bindings.hpp"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <system_error>

namespace ciphergg::platform {
namespace fs = std::filesystem;
const char* actionName(Action a) {
    constexpr const char* names[]={"Up","Down","Left","Right","Button 1","Button 2","Start"};
    return static_cast<unsigned>(a)<kActionCount ? names[static_cast<unsigned>(a)] : "Unknown";
}
Bindings::Bindings() { *this = defaults(); }
Bindings Bindings::defaults() {
    // wxWidgets key codes: 314/315/316/317 = Left/Up/Right/Down.
    Bindings b(false);
    b.binds_ = {{{315,{PadKind::Button,11}}, {317,{PadKind::Button,12}},
                 {314,{PadKind::Button,13}}, {316,{PadKind::Button,14}},
                 {'Z',{PadKind::Button,0}}, {'X',{PadKind::Button,1}},
                 {13,{PadKind::Button,6}}}};
    return b;
}
core::Result Bindings::save(const fs::path& path) const {
    if (path.empty()) return core::Result::failure("Input configuration path is unavailable.");
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    if (ec) return core::Result::failure("Cannot create input configuration directory.");
    auto temp = fs::path(path.string()+".tmp");
    {
        std::ofstream out(temp, std::ios::trunc);
        if (!out) return core::Result::failure("Cannot open input configuration for writing.");
        out << "# CipherGameGear input configuration v1\n";
        for (const auto& b : binds_)
            out << b.keyboard << ' ' << static_cast<int>(b.gamepad.kind) << ' ' << b.gamepad.index << '\n';
        out.flush();
        if (!out) { fs::remove(temp,ec); return core::Result::failure("Cannot write input configuration."); }
    }
    fs::rename(temp,path,ec);
    if (ec) { fs::remove(temp,ec); return core::Result::failure("Cannot commit input configuration."); }
    return core::Result::success();
}
bool Bindings::load(const fs::path& path) {
    std::ifstream in(path);
    if (!in) return false;
    Bindings next=defaults();
    std::string line;
    if (!std::getline(in,line) || line != "# CipherGameGear input configuration v1") return false;
    for (unsigned i=0;i<kActionCount;++i) {
        if (!std::getline(in,line)) return false;
        std::istringstream parser(line);
        int key,kind,index;
        std::string extra;
        if (!(parser >> key >> kind >> index) || parser >> extra || key < 0 || key > 100000 || kind<0 || kind>2 || index<0 || index>255)
            return false;
        next.binds_[i]={key,{static_cast<PadKind>(kind),index}};
    }
    *this=next;
    return true;
}
std::string keyLabel(int key) {
    switch(key) { case 13:return "Enter"; case 27:return "Escape"; case 32:return "Space";
        case 314:return "Left"; case 315:return "Up"; case 316:return "Right"; case 317:return "Down";
        case 8:return "Backspace"; case 9:return "Tab"; default:break; }
    if (key>=33 && key<=126) return std::string(1,static_cast<char>(key));
    return "Key "+std::to_string(key);
}
std::string padLabel(PadBinding b) {
    static const char* names[]={"A","B","X","Y","Back","Guide","Start","L Stick","R Stick","L Shoulder","R Shoulder",
                                "D-Pad Up","D-Pad Down","D-Pad Left","D-Pad Right"};
    if (b.kind==PadKind::Button) return b.index>=0 && b.index<15 ? names[b.index] : "Button "+std::to_string(b.index);
    return "Axis "+std::to_string(b.index)+(b.kind==PadKind::AxisPositive?" +":" -");
}
}
