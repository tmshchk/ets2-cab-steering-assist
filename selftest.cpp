#include <windows.h>
#include "steering.hpp"
#include "config.hpp"
#include <cstdio>
#include <limits>
int main(){
    using steering_math::advance;
    int failures=0;
    auto check=[&](bool ok){if(!ok)++failures;};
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
    printf("native math: %d failures\n",failures);return failures?1:0;
}
