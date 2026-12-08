#pragma once
#include "builds.hpp"
namespace runtime {
uintptr_t image=0;
bool verified=false;
template<class T> bool read(uintptr_t address,T& value){SIZE_T bytes=0;return address&&ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<void*>(address),&value,sizeof(value),&bytes)&&bytes==sizeof(value);}
std::string language(){
    if(!verified||!builds::active)return "en";
    // Same read path as the game's language refresh routine at RVA 0x4250f0.
    const uintptr_t lang_object=builds::active->language;
    std::array<char,8> name{};
    if(!read(image+lang_object+8,name)||strcmp(name.data(),"g_lang"))return "en";
    uintptr_t object=image+lang_object,head=0;
    if(!read(image+lang_object+0x120,head))return "en";
    for(unsigned n=0;head&&n<16;++n){object=head;if(!read(object+0x120,head))return "en";}
    if(head)return "en";
    unsigned char use_default=0;std::array<char,101> value{};
    if(!read(object+0xa1,use_default)||!read(object+(use_default?0x28:0xb1),value))return "en";
    value.back()='\0';std::string code=value.data();
    if(code.empty()||code.size()>16)return "en";
    for(char c:code)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='_'||c=='-'))return "en";
    return code;
}
struct PauseLease {uintptr_t game=0;unsigned before=0;bool active=false;} pause_lease;

bool change_pause(uintptr_t game,bool add){
    std::array<unsigned char,11> actual{};
    if(!verified||!builds::active||!read(image+builds::active->pause,actual)||actual!=builds::pause_signature)return false;
    using Pause=void(*)(void*,bool);
    reinterpret_cast<Pause>(image+builds::active->pause)(reinterpret_cast<void*>(game),add);return true;
}
bool acquire_pause(){
    if(pause_lease.active)return true;
    uintptr_t game=0;unsigned count=0;
    if(!verified||!builds::active||!read(image+builds::active->pause_owner,game)||!read(game+0xac0,count)||count>1000)return false;
    if(!change_pause(game,true))return false;
    pause_lease={game,count,true};unsigned after=0;
    return read(game+0xac0,after)&&after==count+1;
}
void release_pause(){
    if(!pause_lease.active||!builds::active)return;
    uintptr_t game=0;unsigned count=0;
    if(read(image+builds::active->pause_owner,game)&&game==pause_lease.game&&read(game+0xac0,count)&&count>0&&count<=1001)
        change_pause(game,false);
    pause_lease={};
}
bool owns_pause(){
    uintptr_t game=0;unsigned count=0;
    return builds::active&&pause_lease.active&&read(image+builds::active->pause_owner,game)&&game==pause_lease.game&&read(game+0xac0,count)&&count>0;
}
}
