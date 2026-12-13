#include "ciphergg/platform/storage.hpp"
#include <cassert>
#include <fstream>
#include <cstdlib>
#include <iostream>
#include <unistd.h>
namespace fs=std::filesystem;
using namespace ciphergg::platform;
static void put(const fs::path& p,const std::string& v){fs::create_directories(p.parent_path());std::ofstream(p,std::ios::binary)<<v;}
static std::string get(const fs::path& p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
int main(){
    auto temp=fs::temp_directory_path()/("cgg-storage-test-"+std::to_string(getpid()));
    fs::create_directories(temp);setenv("HOME",(temp/"home").c_str(),1);setenv("XDG_DATA_HOME",(temp/"xdg").c_str(),1);
    auto root=dataDirectory(),old=root.parent_path()/"CipherGameGear";assert(root.filename()=="CipherGG");
    put(old/"saves/a.sav","old");put(old/"saves/b.eeprom","eeprom");put(old/"config/desktop.ini","settings");put(old/"SaveState/x.state","state");put(root/"saves/a.sav","new");
    auto fallback=temp/"home/.local/share/HodgkinsStudios/CipherGameGear";put(fallback/"Cheats/code.txt","code");
    fs::create_symlink(old/"saves/b.eeprom",old/"saves/link.eeprom");
    assert(migrateLegacyData().ok);assert(get(root/"saves/a.sav")=="new");assert(get(old/"saves/a.sav")=="old");assert(get(root/"saves/b.eeprom")=="eeprom");assert(get(root/"config/desktop.ini")=="settings");assert(get(root/"SaveState/x.state")=="state");assert(get(root/"Cheats/code.txt")=="code");assert(!fs::exists(root/"saves/link.eeprom"));
    fs::remove(root/"saves/b.eeprom");assert(migrateLegacyData().ok);assert(!fs::exists(root/"saves/b.eeprom"));
    unsetenv("XDG_DATA_HOME");assert(dataDirectory()==temp/"home/.local/share/HodgkinsStudios/CipherGG");unsetenv("HOME");assert(dataDirectory().empty());assert(!migrateLegacyData().ok);
    fs::remove_all(temp);std::cout<<"v0.3.1 storage migration PASS\n";
}
