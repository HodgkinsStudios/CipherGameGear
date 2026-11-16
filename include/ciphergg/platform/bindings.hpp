#pragma once
#include "ciphergg/core/hardware.hpp"
#include <array>
#include <filesystem>
#include <string>

namespace ciphergg::platform {
enum class Action : unsigned { Up, Down, Left, Right, Button1, Button2, Start, Count };
constexpr unsigned kActionCount = static_cast<unsigned>(Action::Count);
const char* actionName(Action a);
enum class PadKind { Button, AxisPositive, AxisNegative };
struct PadBinding { PadKind kind=PadKind::Button; int index=0; };
struct Binding { int keyboard=0; PadBinding gamepad; };
class Bindings {
public:
    Bindings();
    static Bindings defaults();
    Binding& at(Action a) { return binds_[static_cast<unsigned>(a)]; }
    const Binding& at(Action a) const { return binds_[static_cast<unsigned>(a)]; }
    core::Result save(const std::filesystem::path& path) const;
    bool load(const std::filesystem::path& path);
private:
    explicit Bindings(bool) {}
    std::array<Binding, kActionCount> binds_{};
};
std::string keyLabel(int key);
std::string padLabel(PadBinding binding);
}
