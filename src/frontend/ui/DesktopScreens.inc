// Desktop preference screens, using the CipherNES palette and shared command dispatcher.
void drawPreferences(){
    heading("Preferences","Configure CipherGameGear. Changes apply immediately.");
    const char* tabs[]={"General","Video","Audio","Input","Emulation","Recording","Advanced"};
    int left=24,top=112,nav=170,x=left+nav+18,pw=w-x-24;
    box({left,top,nav,h-top-Status-65},20,20,20);
    for(int i=0;i<7;++i){SDL_Rect r{left+6,top+6+i*38,nav-12,34};fill(s,ren,r,i==prefTab?theme().selected:pointInRect(mx,my,r)?theme().hover:theme().field);txt(r.x+12,r.y+8,tabs[i]);hits.push_back({r,Tab0+i});}
    txt(x,top,tabs[prefTab],3);std::vector<std::pair<int,std::string>> rows;
    switch(prefTab){
        case 0:rows={{ThemeSystem,"System appearance"},{ThemeLight,"Light appearance"},{ThemeDark,"Dark appearance"},{ToggleStatus,"Show status bar"}};break;
        case 1:rows={{Window,"Windowed"},{Full,"Fullscreen (aspect ratio)"},{Stretch,"Fullscreen (stretched)"}};break;
        case 2:rows={{Mute,"Mute audio"},{Audio1,"PSG Tone 1"},{Audio2,"PSG Tone 2"},{Audio3,"PSG Tone 3"},{AudioNoise,"PSG Noise"}};break;
        case 3:rows={{Input,"Configure controller bindings..."},{Device,"Controller: "+(assigned<0?std::string("Keyboard / automatic"):pads[assigned].name)}};break;
        case 4:rows={{Speed100,"100% speed"},{Speed50,"50% speed"},{Speed25,"25% speed"},{TasReset,"Reset before TAS recording"}};break;
        case 5:rows={{RecordToast,"Include recording notification"},{RecordTimer,"Include recording timer"},{CustomAVI,"Choose output folder..."},{DefaultAVI,"Restore default output folder"}};break;
        case 6:rows={{Bios,"Import Game Gear BIOS..."},{AutoRegion,"Automatic region by filename"},{Export,"Export region"},{Japan,"Japan region"},{MapperAuto,"Mapper: Auto"},{Mapper0,"Mapper: Sega"},{Mapper1,"Mapper: Codemasters"},{Mapper2,"Mapper: Korean"},{Mapper3,"Mapper: 93C46 EEPROM"},{Mapper5,"Mapper: Korean dual 16K"}};break;
    }
    int rh=34,visible=std::max(1,(h-Status-75-(top+36))/rh);scroll=std::clamp(scroll,0,std::max(0,int(rows.size())-visible));
    for(int i=0;i<visible&&i+scroll<int(rows.size());++i){auto& row=rows[i+scroll];SDL_Rect r{x,top+36+i*rh,pw,rh-3};fill(s,ren,r,pointInRect(mx,my,r)?theme().hover:theme().panel);outline(s,ren,r,theme().border);txt(r.x+10,r.y+7,row.second,2,232,239,245,pw-80);bool action=row.first==Bios||row.first==Input||row.first==Device||row.first==CustomAVI;txt(r.x+r.w-40,r.y+7,action?">":checked(row.first)?"[x]":"[ ]",2);if(enabled(row.first))hits.push_back({r,row.first});}
    if(int(rows.size())>visible)txt(x,h-Status-65,"Scroll for more settings",1);
    if(prefTab==5)txt(x,h-Status-88,fitText((aviDirectory.empty()?root/"Videos":aviDirectory).string(),2,pw),2);
    bottom({{Back,"Close"}});
}
void drawShortcuts(){heading("Keyboard shortcuts","Current bindings and desktop commands");int x=36,y=112;const char* names[]={"Open ROM","Reset","Toggle fullscreen","Cycle display / close panel","Navigate menus"};const char* keys[]={"Ctrl+O","Ctrl+R","F11","Escape","Ctrl+F1, arrows, Enter"};for(int i=0;i<5;++i){txt(x,y+i*27,names[i]);txt(x+w/2,y+i*27,keys[i]);}y+=150;for(int i=7;i<Actions;++i){txt(x,y+(i-7)*24,labelCase(actionNames[i]));txt(x+w/2,y+(i-7)*24,scancodeName(binds[i].key));}bottom({{Back,"Close"}});}
