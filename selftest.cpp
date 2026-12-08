#include <windows.h>
#include "steering.hpp"
#include "builds.hpp"
#include "config.hpp"
#include "native_input.hpp"
#include <cstdio>
#include <limits>
#include <vector>
int main(){
    using steering_math::advance;
    int failures=0;
    auto check=[&](bool ok){if(!ok)++failures;};
    // A build must match an exact executable hash; no fallback to another layout.
    check(builds::select(nullptr)==nullptr);
    check(builds::select("")==nullptr);
    check(builds::select("ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff")==nullptr);
    for(const auto& profile:builds::profiles){
        check(builds::select(profile.sha256)==&profile);
        std::string changed=profile.sha256;changed[0]=changed[0]=='0'?'1':'0';
        check(builds::select(changed.c_str())==nullptr);
    }
    check(builds::profiles[0].steering==0x95d9d0&&builds::profiles[0].pause_owner==0x3714ff0);
    check(builds::profiles[1].steering==0x95d7a0&&builds::profiles[1].pause_owner==0x3714f90);
    for(int hz:{30,60,120,240}){
        float angle=0;for(int i=0;i<hz;++i){auto r=advance(angle,1,1.0/hz,0.7f);check(r.valid);angle=r.accumulator;}
        check(std::fabs(angle-0.5f)<0.00001f);
    }
    for(float a:{-1.f,-0.5f,0.f,0.5f,1.f}){
        auto r=advance(a,0,0.01,0.7f);check(r.valid&&r.accumulator==a);
        check(std::fabs(r.target-std::copysign(std::pow(std::fabs(a),1.35f),a))<0.00001f);
    }
    check(advance(1,1,0.04,0.7f).accumulator==1);
    check(advance(-1,-1,0.04,0.7f).accumulator==-1);
    check(!advance(0,1,0.2,0.7f).valid);
    check(!advance(std::numeric_limits<float>::quiet_NaN(),1,0.01,0.7f).valid);
    check(!advance(0,1,0.01,-1).valid);
    check(settings::key(L"OEM_4")==VK_OEM_4&&settings::key(L"]")==VK_OEM_6);
    check(settings::key(L"a")=='A'&&settings::key(L"F24")==VK_F24);
    check(settings::key(L"F25")==0&&settings::key(L"F1abc")==0&&settings::key(L"unknown")==0);
    float number=0.5f;
    check(!settings::number(L"nan",0.01f,3,number)&&number==0.5f);
    check(!settings::number(L"0.5junk",0.01f,3,number));
    check(!settings::number(L"0,5",0.01f,3,number));
    check(settings::number(L"0.25",0.01f,3,number)&&number==0.25f);
    check(std::fabs(steering_math::rate_for_speed(0,0.5f,0.15f,60)-0.5f)<1e-6f);
    check(std::fabs(steering_math::rate_for_speed(100,0.5f,0.15f,60)-0.15f)<1e-6f);
    check(steering_math::rate_for_speed(10,0.5f,0.15f,60)==steering_math::rate_for_speed(-10,0.5f,0.15f,60));
    check(advance(0,1,0.09,0.7f).valid);
    check(!advance(0,1,0.01,0.7f,0).valid);
    // Independently captured while real camrotate.state == 2.
    check(std::fabs(advance(-0.021038493141531944f,0,0.01,0.7f).target-(-0.005445900838822126f))<0.000001f);
    // Taking the wheel must preserve the present angle even with a non-linear curve.
    for(float curve:{0.f,0.7f,2.f,20.f})for(float target:{-1.f,-0.5f,-0.0054459f,0.f,0.25f,1.f}){
        auto seed=steering_math::from_target(target,curve);
        auto held=advance(seed.accumulator,0,0,curve);
        check(seed.valid&&held.valid&&std::fabs(held.target-target)<0.00001f);
    }
    check(!steering_math::from_target(std::numeric_limits<float>::quiet_NaN(),0.7f).valid);
    check(!steering_math::from_target(1.1f,0.7f).valid);
    check(!steering_math::from_target(0.f,-1.f).valid);
    wchar_t temporary[MAX_PATH],path[MAX_PATH];
    check(GetTempPathW(MAX_PATH,temporary)>0&&GetTempFileNameW(temporary,L"csa",0,path));
    settings::Config cfg;
    check(settings::load(path,cfg)&&cfg.mode==settings::Mode::mouse);
    check(WritePrivateProfileStringW(L"steering",L"mode",L"keyboard",path)&&settings::load(path,cfg)&&cfg.mode==settings::Mode::keyboard);
    check(WritePrivateProfileStringW(L"steering",L"mode",L"invalid",path)&&!settings::load(path,cfg));
    check(cfg.mode==settings::Mode::keyboard); // Failed reload preserves the last valid choice.
    DeleteFileW(path);
    // A borrowed steering mode must unwind without changing pedals or shared mixes.
    std::vector<uint64_t> controller((0x1ec48+7)/8,0);
    auto address=reinterpret_cast<uintptr_t>(controller.data());
    auto byte=[&](size_t offset)->unsigned char&{return *reinterpret_cast<unsigned char*>(address+offset);};
    auto ptr=[&](size_t offset)->uintptr_t&{return *reinterpret_cast<uintptr_t*>(address+offset);};
    byte(0x1d88)=1;byte(0x1d89)=0;byte(0x1d8a)=17;ptr(0x1e6d8)=123;ptr(0x1ec40)=456;
    const auto untouched=controller;
    {native_input::MouseScope grab(address,true);check(byte(0x1d88)==0&&byte(0x1d89)==1&&ptr(0x1e6d8)==0&&ptr(0x1ec40)==0);}
    check(controller==untouched);
    try {native_input::MouseScope grab(address,false);check(ptr(0x1ec40)==456);throw 1;}catch(int){}
    check(controller==untouched);
    printf("native math: %d failures\n",failures);return failures?1:0;
}
