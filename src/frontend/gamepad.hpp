#pragma once
#include "ciphergg/platform/bindings.hpp"
#include <SDL.h>
#include <vector>

namespace ciphergg::frontend {
// Owns SDL game controller subsystem. wxWidgets owns the application window.
class Gamepad {
public:
    Gamepad();
    ~Gamepad();
    Gamepad(const Gamepad&)=delete;
    Gamepad& operator=(const Gamepad&)=delete;
    bool available() const { return controller_ != nullptr; }
    bool initialized() const { return initialized_; }
    std::vector<platform::PadBinding> poll();
    bool pressed(platform::PadBinding b) const;
private:
    void discover();
    bool initialized_=false;
    SDL_GameController* controller_=nullptr;
    SDL_JoystickID instanceId_=-1;
};
}
