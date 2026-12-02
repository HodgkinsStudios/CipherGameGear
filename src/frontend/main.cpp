#include "ciphergg/api.h"
#include "ciphergg/platform/bindings.hpp"
#include "ciphergg/platform/storage.hpp"
#include "gamepad.hpp"
#include "input_dialog.hpp"
#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <wx/filedlg.h>
#include <wx/timer.h>
#include <SDL.h>
#include <chrono>
#include <array>
#include <set>
#include <vector>
#include <cstring>
#include <filesystem>

namespace ciphergg::frontend {
namespace {
enum MenuIds { ID_ROM=wxID_HIGHEST+1,ID_BIOS,ID_RESET,ID_INPUT,ID_MAPPER_SEGA,ID_MAPPER_CODEMASTERS,ID_MAPPER_KOREAN,ID_MAPPER_EEPROM,ID_MAPPER_AUTO,ID_MAPPER_KOREAN16K };
class LcdDisplay final : public wxPanel {
public:
    explicit LcdDisplay(wxWindow* parent):wxPanel(parent,wxID_ANY,wxDefaultPosition,wxDefaultSize,wxWANTS_CHARS){
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        Bind(wxEVT_PAINT,&LcdDisplay::onPaint,this);
    }
    void submit(const std::uint32_t* data){
        if(!data)return;
        std::memcpy(pixels_.data(),data,pixels_.size()*sizeof(std::uint32_t));ready_=true;Refresh(false);
    }
    void clear(){ready_=false;Refresh(false);}
private:
    void onPaint(wxPaintEvent&){
        wxAutoBufferedPaintDC dc(this);dc.SetBackground(*wxBLACK_BRUSH);dc.Clear();
        if(!ready_)return;
        wxImage image(CIPHERGG_WIDTH,CIPHERGG_HEIGHT);
        unsigned char* rgb=image.GetData();
        for(std::size_t i=0;i<pixels_.size();i++){
            auto p=pixels_[i];rgb[i*3]=(p>>16)&255;rgb[i*3+1]=(p>>8)&255;rgb[i*3+2]=p&255;
        }
        auto bounds=GetClientSize();
        int scale=std::max(1,std::min(bounds.x/int(CIPHERGG_WIDTH),bounds.y/int(CIPHERGG_HEIGHT)));
        int width=int(CIPHERGG_WIDTH)*scale,height=int(CIPHERGG_HEIGHT)*scale;
        if(width>bounds.x||height>bounds.y){
            double f=std::min(double(bounds.x)/CIPHERGG_WIDTH,double(bounds.y)/CIPHERGG_HEIGHT);
            width=std::max(1,int(CIPHERGG_WIDTH*f));height=std::max(1,int(CIPHERGG_HEIGHT*f));
        }
        if(bounds.x<=0||bounds.y<=0)return;
        dc.DrawBitmap(wxBitmap(image.Scale(width,height,wxIMAGE_QUALITY_NORMAL)),(bounds.x-width)/2,(bounds.y-height)/2,false);
    }
    std::array<std::uint32_t,CIPHERGG_WIDTH*CIPHERGG_HEIGHT> pixels_{};
    bool ready_=false;
};
}
class MainFrame final: public wxFrame {
public:
    MainFrame():wxFrame(nullptr,wxID_ANY,"CipherGameGear",wxDefaultPosition,wxSize(840,650)),timer_(this),core_(ciphergg_create()) {
        auto* menu=new wxMenuBar();auto* file=new wxMenu();
        file->Append(ID_ROM,"Load Sega GameGear ROM/ZIP...\tCtrl+O");
        file->Append(ID_BIOS,"Load GameGear BIOS...");file->AppendSeparator();
        file->Append(ID_RESET,"Reset\tCtrl+R");file->Append(wxID_EXIT,"Exit\tAlt+F4");
        auto* config=new wxMenu();config->Append(ID_INPUT,"Input...");
        auto* mapperMenu=new wxMenu();
        mapperMenu->AppendRadioItem(ID_MAPPER_AUTO,"Automatic (default)","Identify known cartridge boards by ROM checksum and size");
        mapperMenu->AppendRadioItem(ID_MAPPER_SEGA,"Sega (manual)","Standard Sega cartridge banking");
        mapperMenu->AppendRadioItem(ID_MAPPER_CODEMASTERS,"Codemasters","Codemasters cartridge banking");
        mapperMenu->AppendRadioItem(ID_MAPPER_KOREAN,"Korean","Korean cartridge banking");
        mapperMenu->AppendRadioItem(ID_MAPPER_KOREAN16K,"Korean dual 16 KiB","Two switchable 16 KiB windows with Sega-compatible bank writes");
        mapperMenu->AppendRadioItem(ID_MAPPER_EEPROM,"Sega + 93C46 EEPROM","Microwire EEPROM cartridge hardware (e.g. World Series Baseball)");
        mapperMenu->Check(ID_MAPPER_AUTO,true);
        config->AppendSubMenu(mapperMenu,"Cartridge Mapper","Choose cartridge hardware when a game fails to boot");
        menu->Append(file,"File");menu->Append(config,"Config");SetMenuBar(menu);
        display_=new LcdDisplay(this);SetMinClientSize(wxSize(420,300));display_->SetFocus();
        Bind(wxEVT_MENU,&MainFrame::onRom,this,ID_ROM);
        Bind(wxEVT_MENU,&MainFrame::onBios,this,ID_BIOS);
        Bind(wxEVT_MENU,&MainFrame::onReset,this,ID_RESET);
        Bind(wxEVT_MENU,&MainFrame::onInput,this,ID_INPUT);
        Bind(wxEVT_MENU,[this](wxCommandEvent&){onMapper(CIPHERGG_MAPPER_AUTO);},ID_MAPPER_AUTO);
        Bind(wxEVT_MENU,[this](wxCommandEvent&){onMapper(CIPHERGG_MAPPER_SEGA);},ID_MAPPER_SEGA);
        Bind(wxEVT_MENU,[this](wxCommandEvent&){onMapper(CIPHERGG_MAPPER_CODEMASTERS);},ID_MAPPER_CODEMASTERS);
        Bind(wxEVT_MENU,[this](wxCommandEvent&){onMapper(CIPHERGG_MAPPER_KOREAN);},ID_MAPPER_KOREAN);
        Bind(wxEVT_MENU,[this](wxCommandEvent&){onMapper(CIPHERGG_MAPPER_EEPROM93C46);},ID_MAPPER_EEPROM);
        Bind(wxEVT_MENU,[this](wxCommandEvent&){onMapper(CIPHERGG_MAPPER_KOREAN_16K);},ID_MAPPER_KOREAN16K);
        Bind(wxEVT_MENU,[this](wxCommandEvent&){Close(true);},wxID_EXIT);
        Bind(wxEVT_TIMER,&MainFrame::onTick,this);
        display_->Bind(wxEVT_KEY_DOWN,&MainFrame::onKeyDown,this);
        display_->Bind(wxEVT_KEY_UP,&MainFrame::onKeyUp,this);
        Bind(wxEVT_KEY_DOWN,&MainFrame::onKeyDown,this);
        Bind(wxEVT_KEY_UP,&MainFrame::onKeyUp,this);
        Bind(wxEVT_ACTIVATE,[this](wxActivateEvent& e){if(!e.GetActive())pressedKeys_.clear();e.Skip();});
        if(core_){auto path=platform::biosFile();std::vector<std::uint8_t> bytes;
            if(!path.empty()&&platform::readBios(path,bytes).ok)ciphergg_load_bios_bytes(core_,bytes.data(),bytes.size());
        }
        bindings_.load(platform::bindingsFile());
        if(SDL_InitSubSystem(SDL_INIT_AUDIO)==0){
            SDL_AudioSpec want{};want.freq=CIPHERGG_SAMPLE_RATE;want.format=AUDIO_S16SYS;want.channels=2;want.samples=1024;
            audioDevice_=SDL_OpenAudioDevice(nullptr,0,&want,nullptr,0);
            if(audioDevice_)SDL_PauseAudioDevice(audioDevice_,0);
        }
        lastTick_=std::chrono::steady_clock::now();timer_.Start(8);Centre();
    }
    ~MainFrame()override{
        timer_.Stop();if(audioDevice_)SDL_CloseAudioDevice(audioDevice_);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        flushSave();
        ciphergg_destroy(core_);
    }
private:
    void onRom(wxCommandEvent&){
        wxFileDialog dialog(this,"Open Game Gear ROM",wxEmptyString,wxEmptyString,
            "Game Gear ROM or ZIP (*.gg;*.bin;*.rom;*.sms;*.zip)|*.gg;*.bin;*.rom;*.sms;*.zip|All files (*.*)|*.*",wxFD_OPEN|wxFD_FILE_MUST_EXIST);
        if(dialog.ShowModal()!=wxID_OK){display_->SetFocus();return;}
        flushSave();
        auto path=std::string(dialog.GetPath().utf8_str());
        if(!ciphergg_load_rom(core_,path.c_str()))wxMessageBox(wxString::FromUTF8(ciphergg_last_error(core_)),"Cannot load ROM",wxOK|wxICON_ERROR,this);
        else{
            currentSaveFile_=platform::saveFileForRom(std::filesystem::u8path(path));
            std::vector<std::uint8_t> sram;
            if(platform::readSramFile(currentSaveFile_,sram).ok)
                ciphergg_sram_import(core_,sram.data(),sram.size());
            loadEepromSave();
            display_->clear();if(audioDevice_)SDL_ClearQueuedAudio(audioDevice_);accumulator_=0;
        }
        display_->SetFocus();
    }
    void onBios(wxCommandEvent&){
        wxFileDialog dialog(this,"Select Game Gear BIOS",wxEmptyString,wxEmptyString,
            "BIOS files (*.bin;*.rom;*.gg)|*.bin;*.rom;*.gg|All files (*.*)|*.*",wxFD_OPEN|wxFD_FILE_MUST_EXIST);
        if(dialog.ShowModal()!=wxID_OK){display_->SetFocus();return;}
        auto path=std::filesystem::u8path(std::string(dialog.GetPath().utf8_str()));
        auto r=platform::importBios(path);
        if(!r.ok)wxMessageBox(wxString::FromUTF8(r.message),"Cannot import BIOS",wxOK|wxICON_ERROR,this);
        else{std::vector<std::uint8_t> bytes;r=platform::readBios(platform::biosFile(),bytes);
            if(r.ok&&!ciphergg_load_bios_bytes(core_,bytes.data(),bytes.size()))
                wxMessageBox(wxString::FromUTF8(ciphergg_last_error(core_)),"Cannot activate BIOS",wxOK|wxICON_ERROR,this);
            else if(!r.ok)wxMessageBox(wxString::FromUTF8(r.message),"Cannot read copied BIOS",wxOK|wxICON_ERROR,this);
            else wxMessageBox("BIOS copied to:\n"+wxString::FromUTF8(platform::biosFile().string().c_str()),"BIOS imported",wxOK|wxICON_INFORMATION,this);
        }
        display_->SetFocus();
    }
    void onMapper(std::uint32_t mapper){
        if(!core_)return;
        flushSave();
        if(!ciphergg_set_mapper(core_,mapper)){
            wxMessageBox("Unable to switch cartridge mapper.","Mapper error",wxOK|wxICON_ERROR,this);
            return;
        }
        loadEepromSave();
        // Mapper selection resets hardware; do not leave stale pixels/audio.
        pressedKeys_.clear();display_->clear();
        if(audioDevice_)SDL_ClearQueuedAudio(audioDevice_);
        accumulator_=0.0;lastTick_=std::chrono::steady_clock::now();display_->SetFocus();
    }
    void onReset(wxCommandEvent&){flushSave();ciphergg_reset(core_);pressedKeys_.clear();display_->clear();if(audioDevice_)SDL_ClearQueuedAudio(audioDevice_);display_->SetFocus();}
    void onInput(wxCommandEvent&){
        ciphergg_set_paused(core_,1);dialogOpen_=true;pressedKeys_.clear();
        {InputDialog dialog(this,bindings_,gamepad_);dialog.ShowModal();}
        dialogOpen_=false;ciphergg_set_paused(core_,0);lastTick_=std::chrono::steady_clock::now();display_->SetFocus();
    }
    void onKeyDown(wxKeyEvent& e){pressedKeys_.insert(e.GetKeyCode());e.Skip();}
    void onKeyUp(wxKeyEvent& e){pressedKeys_.erase(e.GetKeyCode());e.Skip();}
    void onTick(wxTimerEvent&){
        if(dialogOpen_)return;
        if(std::chrono::steady_clock::now()-lastSave_ > std::chrono::seconds(5)) {
            flushSave();lastSave_=std::chrono::steady_clock::now();
        }
        gamepad_.poll();
        auto held=[this](platform::Action a){const auto& b=bindings_.at(a);
            return pressedKeys_.count(b.keyboard)>0 || (gamepad_.available() && gamepad_.pressed(b.gamepad));
        };
        unsigned buttons=(held(platform::Action::Up)?CIPHERGG_BUTTON_UP:0)
            |(held(platform::Action::Down)?CIPHERGG_BUTTON_DOWN:0)
            |(held(platform::Action::Left)?CIPHERGG_BUTTON_LEFT:0)
            |(held(platform::Action::Right)?CIPHERGG_BUTTON_RIGHT:0)
            |(held(platform::Action::Button1)?CIPHERGG_BUTTON_1:0)
            |(held(platform::Action::Button2)?CIPHERGG_BUTTON_2:0)
            |(held(platform::Action::Start)?CIPHERGG_BUTTON_START:0);
        ciphergg_set_input(core_,buttons);
        auto now=std::chrono::steady_clock::now();
        auto delta=std::chrono::duration<double>(now-lastTick_).count();lastTick_=now;
        accumulator_=std::min(0.10,accumulator_+delta);
        constexpr double frameSeconds=1.0/59.922743;
        unsigned processed=0;
        while(accumulator_>=frameSeconds&&processed++<3){
            accumulator_-=frameSeconds;
            if(ciphergg_run_frame(core_)){
                display_->submit(ciphergg_framebuffer(core_));
                std::array<std::int16_t,2048> samples{};
                auto n=ciphergg_read_audio(core_,samples.data(),samples.size()/2);
                if(audioDevice_&&n&&SDL_GetQueuedAudioSize(audioDevice_)<48000)
                    SDL_QueueAudio(audioDevice_,samples.data(),static_cast<Uint32>(n*4));
            }
        }
    }
    std::filesystem::path eepromPath()const {
        auto path=currentSaveFile_;
        if(!path.empty())path.replace_extension(".eeprom");
        return path;
    }
    void loadEepromSave(){
        if(!core_ || !ciphergg_eeprom_size(core_) || currentSaveFile_.empty())return;
        std::vector<std::uint8_t> bytes;
        if(platform::readEepromFile(eepromPath(),bytes).ok)
            ciphergg_eeprom_import(core_,bytes.data(),bytes.size());
    }
    void flushSave(){
        if(!core_ || currentSaveFile_.empty())return;
        if(ciphergg_sram_dirty(core_)){
            std::array<std::uint8_t,32768> bytes{};
            if(ciphergg_sram_export(core_,bytes.data(),bytes.size())==bytes.size() &&
                platform::writeSramFile(currentSaveFile_,bytes.data(),bytes.size()).ok)
                ciphergg_sram_mark_clean(core_);
        }
        if(ciphergg_eeprom_dirty(core_)){
            std::array<std::uint8_t,128> bytes{};
            if(ciphergg_eeprom_export(core_,bytes.data(),bytes.size())==bytes.size() &&
                platform::writeEepromFile(eepromPath(),bytes.data(),bytes.size()).ok)
                ciphergg_eeprom_mark_clean(core_);
        }
    }
    std::filesystem::path currentSaveFile_;
    std::chrono::steady_clock::time_point lastSave_=std::chrono::steady_clock::now();
    platform::Bindings bindings_;
    Gamepad gamepad_;
    wxTimer timer_;
    ciphergg_handle* core_=nullptr;
    LcdDisplay* display_=nullptr;
    SDL_AudioDeviceID audioDevice_=0;
    std::set<int> pressedKeys_;
    bool dialogOpen_=false;
    std::chrono::steady_clock::time_point lastTick_{};
    double accumulator_=0;
};
}
class CipherGameGearApp final:public wxApp{
public:
    bool OnInit()override{if(!wxApp::OnInit())return false;auto* frame=new ciphergg::frontend::MainFrame();frame->Show();return true;}
};
wxIMPLEMENT_APP(CipherGameGearApp);
