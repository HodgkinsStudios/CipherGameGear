#include "input_dialog.hpp"
#include "ciphergg/platform/storage.hpp"
#include <wx/sizer.h>
#include <wx/msgdlg.h>
#include <wx/statline.h>

namespace ciphergg::frontend {
using platform::Action;
InputDialog::InputDialog(wxWindow* parent, platform::Bindings& runtime, Gamepad& gamepad)
    : wxDialog(parent, wxID_ANY, "CipherGameGear - Input Configuration",
               wxDefaultPosition, wxSize(675,555),wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),
      runtime_(runtime),working_(runtime),gamepad_(gamepad),timer_(this) {
    SetMinSize(wxSize(600,510));
    auto* outer=new wxBoxSizer(wxVERTICAL);
    auto* heading=new wxStaticText(this,wxID_ANY,"Input mappings");
    wxFont font=heading->GetFont(); font.SetPointSize(16); font.SetWeight(wxFONTWEIGHT_BOLD);
    heading->SetFont(font);
    outer->Add(heading,0,wxALL,16);
    outer->Add(new wxStaticText(this,wxID_ANY,"Click a mapping, then press a keyboard key or a controller button/axis."),0,wxLEFT|wxRIGHT|wxBOTTOM,16);
    auto* grid=new wxFlexGridSizer(3,9,10);
    grid->AddGrowableCol(1,1); grid->AddGrowableCol(2,1);
    grid->Add(new wxStaticText(this,wxID_ANY,"Game Gear"),0,wxALIGN_CENTER_VERTICAL);
    grid->Add(new wxStaticText(this,wxID_ANY,"Keyboard"),0,wxALIGN_CENTER_VERTICAL);
    grid->Add(new wxStaticText(this,wxID_ANY,"Gamepad"),0,wxALIGN_CENTER_VERTICAL);
    for (unsigned i=0;i<platform::kActionCount;++i) {
        const auto action=static_cast<Action>(i);
        grid->Add(new wxStaticText(this,wxID_ANY,platform::actionName(action)),0,wxALIGN_CENTER_VERTICAL|wxLEFT,3);
        auto* key=new wxButton(this,wxID_ANY,"",wxDefaultPosition,wxSize(210,38));
        auto* pad=new wxButton(this,wxID_ANY,"",wxDefaultPosition,wxSize(210,38));
        keyboardButtons_[i]=key; padButtons_[i]=pad;
        key->Bind(wxEVT_BUTTON,[this,action](wxCommandEvent&){onCapture(action,false);});
        pad->Bind(wxEVT_BUTTON,[this,action](wxCommandEvent&){onCapture(action,true);});
        grid->Add(key,1,wxEXPAND); grid->Add(pad,1,wxEXPAND);
    }
    outer->Add(grid,1,wxEXPAND|wxLEFT|wxRIGHT,16);
    deviceLabel_=new wxStaticText(this,wxID_ANY,"");
    outer->Add(deviceLabel_,0,wxLEFT|wxRIGHT|wxTOP,16);
    outer->Add(new wxStaticLine(this),0,wxEXPAND|wxALL,14);
    auto* footer=new wxBoxSizer(wxHORIZONTAL);
    auto* reset=new wxButton(this,wxID_ANY,"Reset",wxDefaultPosition,wxSize(115,40));
    auto* save=new wxButton(this,wxID_ANY,"Save",wxDefaultPosition,wxSize(115,40));
    auto* back=new wxButton(this,wxID_ANY,"Return",wxDefaultPosition,wxSize(115,40));
    footer->Add(reset,0,wxRIGHT,12); footer->AddStretchSpacer(1);
    footer->Add(save,0,wxRIGHT,12); footer->Add(back,0);
    outer->Add(footer,0,wxEXPAND|wxLEFT|wxRIGHT|wxBOTTOM,16);
    SetSizer(outer);
    reset->Bind(wxEVT_BUTTON,&InputDialog::onReset,this);
    save->Bind(wxEVT_BUTTON,&InputDialog::onSave,this);
    back->Bind(wxEVT_BUTTON,&InputDialog::onReturn,this);
    Bind(wxEVT_CHAR_HOOK,&InputDialog::onKey,this);
    Bind(wxEVT_TIMER,&InputDialog::onTick,this);
    refreshLabels(); timer_.Start(16);
}
InputDialog::~InputDialog() { timer_.Stop(); }
void InputDialog::onCapture(Action action,bool isPad) {
    captureIndex_=static_cast<int>(action); capturePad_=isPad;
    refreshLabels();
    if (!isPad) keyboardButtons_[captureIndex_]->SetFocus();
}
void InputDialog::onKey(wxKeyEvent& e) {
    if (captureIndex_>=0 && !capturePad_) {
        int code=e.GetKeyCode();
        if (code==WXK_ESCAPE) { captureIndex_=-1; refreshLabels(); return; }
        if (code>0) {
            working_.at(static_cast<Action>(captureIndex_)).keyboard=code;
            captureIndex_=-1;
            refreshLabels();
        }
        return;
    }
    // Do not let Escape accidentally dismiss dialog without Return applying bindings.
    if (e.GetKeyCode()==WXK_ESCAPE) return;
    e.Skip();
}
void InputDialog::onTick(wxTimerEvent&) {
    auto events=gamepad_.poll();
    if (captureIndex_>=0 && capturePad_ && !events.empty()) {
        working_.at(static_cast<Action>(captureIndex_)).gamepad=events.front();
        captureIndex_=-1;refreshLabels();
    }
    deviceLabel_->SetLabel(gamepad_.available() ? "Gamepad detected - keyboard and gamepad both active" :
                           "No gamepad detected - keyboard input active");
}
void InputDialog::refreshLabels() {
    for (unsigned i=0;i<platform::kActionCount;++i) {
        const auto& b=working_.at(static_cast<Action>(i));
        keyboardButtons_[i]->SetLabel((captureIndex_==static_cast<int>(i)&&!capturePad_)
             ? "Press a key (Esc cancels)" : platform::keyLabel(b.keyboard));
        padButtons_[i]->SetLabel((captureIndex_==static_cast<int>(i)&&capturePad_)
             ? "Press gamepad control..." : platform::padLabel(b.gamepad));
    }
}
void InputDialog::onReset(wxCommandEvent&) {
    working_=platform::Bindings::defaults(); captureIndex_=-1;refreshLabels();
}
void InputDialog::onSave(wxCommandEvent&) {
    auto result=working_.save(platform::bindingsFile());
    if (!result.ok) { wxMessageBox(result.message,"Could not save input",wxOK|wxICON_ERROR,this);return; }
    runtime_=working_;
    wxMessageBox("Input bindings saved.","CipherGameGear",wxOK|wxICON_INFORMATION,this);
}
void InputDialog::onReturn(wxCommandEvent&) {
    runtime_=working_; // Apply even if Save was not clicked; persistence only on Save.
    EndModal(wxID_OK);
}
}
