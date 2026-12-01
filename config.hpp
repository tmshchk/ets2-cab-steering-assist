#pragma once
#include <cwchar>
#include <cwctype>
#include <string>
#include <cstdlib>
#include <cmath>
namespace settings {
enum class Mode {mouse,keyboard};
struct Config {
    Mode mode=Mode::mouse;
    bool active=true;
    bool game_bindings=true;
    int left=VK_OEM_4,right=VK_OEM_6;
    float low_rate=0.5f,high_rate=0.15f,high_speed_kmh=60.f;
};
inline int key(std::wstring text){
    for(auto& c:text)c=static_cast<wchar_t>(towupper(c));
    if(text.size()==1&&((text[0]>=L'A'&&text[0]<=L'Z')||(text[0]>=L'0'&&text[0]<=L'9')))return int(text[0]);
    if(text==L"OEM_4"||text==L"[")return VK_OEM_4;
    if(text==L"OEM_6"||text==L"]")return VK_OEM_6;
    if(text==L"LEFT")return VK_LEFT;if(text==L"RIGHT")return VK_RIGHT;
    if(text.size()>=2&&text[0]==L'F'){
        wchar_t* end=nullptr;long n=wcstol(text.c_str()+1,&end,10);
        if(end&&*end==0&&n>=1&&n<=24)return VK_F1+int(n)-1;
    }
    return 0;
}
inline bool number(const wchar_t* text,float min,float max,float& out){
    wchar_t* end=nullptr;float value=wcstof(text,&end);
    if(end==text||!end||*end||!std::isfinite(value)||value<min||value>max)return false;
    out=value;return true;
}
inline bool operator==(const Config& a,const Config& b){return a.mode==b.mode&&a.active==b.active&&a.game_bindings==b.game_bindings&&a.left==b.left&&a.right==b.right&&a.low_rate==b.low_rate&&a.high_rate==b.high_rate&&a.high_speed_kmh==b.high_speed_kmh;}
inline bool load(const wchar_t* path,Config& out){
    Config c;wchar_t value[80];
    GetPrivateProfileStringW(L"steering",L"mode",L"mouse",value,80,path);
    if(!wcscmp(value,L"mouse"))c.mode=Mode::mouse;
    else if(!wcscmp(value,L"keyboard"))c.mode=Mode::keyboard;
    else return false;
    GetPrivateProfileStringW(L"steering",L"enabled",L"1",value,80,path);
    if(wcscmp(value,L"0")&&wcscmp(value,L"1"))return false;c.active=value[0]==L'1';
    GetPrivateProfileStringW(L"steering",L"input_source",L"game",value,80,path);
    if(!wcscmp(value,L"game"))c.game_bindings=true;
    else if(!wcscmp(value,L"ini"))c.game_bindings=false;
    else return false;
    GetPrivateProfileStringW(L"steering",L"left_key",L"OEM_4",value,80,path);c.left=key(value);
    GetPrivateProfileStringW(L"steering",L"right_key",L"OEM_6",value,80,path);c.right=key(value);
    if(!c.game_bindings&&(!c.left||!c.right||c.left==c.right))return false;
    GetPrivateProfileStringW(L"steering",L"low_speed_rate",L"0.50",value,80,path);if(!number(value,0.01f,3,c.low_rate))return false;
    GetPrivateProfileStringW(L"steering",L"high_speed_rate",L"0.15",value,80,path);if(!number(value,0.01f,3,c.high_rate))return false;
    GetPrivateProfileStringW(L"steering",L"high_speed_kmh",L"60",value,80,path);if(!number(value,1,200,c.high_speed_kmh))return false;
    if(c.high_rate>c.low_rate)return false;
    out=c;return true;
}
}
