#include "gamepad.hpp"
#include <cstdlib>

namespace ciphergg::frontend {
Gamepad::Gamepad() {
    initialized_ = SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS)==0;
    if (initialized_) {
        SDL_GameControllerEventState(SDL_ENABLE);
        discover();
    }
}
Gamepad::~Gamepad() {
    if (controller_) SDL_GameControllerClose(controller_);
    if (initialized_) SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER | SDL_INIT_JOYSTICK | SDL_INIT_EVENTS);
}
void Gamepad::discover() {
    if (!initialized_ || controller_) return;
    for (int i=0;i<SDL_NumJoysticks();++i) {
        if (!SDL_IsGameController(i)) continue;
        controller_=SDL_GameControllerOpen(i);
        if (controller_) {
            instanceId_=SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controller_));
            break;
        }
    }
}
std::vector<platform::PadBinding> Gamepad::poll() {
    std::vector<platform::PadBinding> events;
    if (!initialized_) return events;
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type==SDL_CONTROLLERDEVICEADDED) {
            discover();
        } else if (e.type==SDL_CONTROLLERDEVICEREMOVED && e.cdevice.which==instanceId_) {
            SDL_GameControllerClose(controller_);
            controller_=nullptr; instanceId_=-1;
            discover();
        } else if (e.type==SDL_CONTROLLERBUTTONDOWN && controller_ && e.cbutton.which==instanceId_) {
            events.push_back({platform::PadKind::Button,static_cast<int>(e.cbutton.button)});
        } else if (e.type==SDL_CONTROLLERAXISMOTION && controller_ && e.caxis.which==instanceId_) {
            if (e.caxis.value>22000) events.push_back({platform::PadKind::AxisPositive,e.caxis.axis});
            else if (e.caxis.value< -22000) events.push_back({platform::PadKind::AxisNegative,e.caxis.axis});
        }
    }
    // Detect controllers plugged in before startup or missed device events.
    if (!controller_) discover();
    return events;
}
bool Gamepad::pressed(platform::PadBinding b) const {
    if (!controller_ || !SDL_GameControllerGetAttached(controller_)) return false;
    if (b.kind==platform::PadKind::Button) {
        if (b.index<0 || b.index>=SDL_CONTROLLER_BUTTON_MAX) return false;
        return SDL_GameControllerGetButton(controller_,static_cast<SDL_GameControllerButton>(b.index))!=0;
    }
    if (b.index<0 || b.index>=SDL_CONTROLLER_AXIS_MAX) return false;
    int value=SDL_GameControllerGetAxis(controller_,static_cast<SDL_GameControllerAxis>(b.index));
    return b.kind==platform::PadKind::AxisPositive ? value>16000 : value< -16000;
}
}
