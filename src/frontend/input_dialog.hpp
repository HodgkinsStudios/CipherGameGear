#pragma once
#include "ciphergg/platform/bindings.hpp"
#include "gamepad.hpp"
#include <array>
#include <wx/dialog.h>
#include <wx/timer.h>
#include <wx/button.h>
#include <wx/stattext.h>

namespace ciphergg::frontend {
class InputDialog final : public wxDialog {
public:
    InputDialog(wxWindow* parent, platform::Bindings& runtime, Gamepad& gamepad);
    ~InputDialog() override;
private:
    void onCapture(platform::Action action, bool gamepad);
    void onKey(wxKeyEvent& event);
    void onTick(wxTimerEvent& event);
    void refreshLabels();
    void onSave(wxCommandEvent&);
    void onReset(wxCommandEvent&);
    void onReturn(wxCommandEvent&);
    platform::Bindings& runtime_;
    platform::Bindings working_;
    Gamepad& gamepad_;
    wxTimer timer_;
    std::array<wxButton*, platform::kActionCount> keyboardButtons_{};
    std::array<wxButton*, platform::kActionCount> padButtons_{};
    wxStaticText* deviceLabel_=nullptr;
    int captureIndex_=-1;
    bool capturePad_=false;
};
}
