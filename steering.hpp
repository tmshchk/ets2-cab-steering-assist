#pragma once
#include <cmath>
#include <algorithm>
namespace steering_math {
struct Result {float accumulator,target;bool valid;};
inline Result from_target(float target,float curve){
    if(!std::isfinite(target)||std::fabs(target)>1.001f||!std::isfinite(curve)||curve<0||curve>20)return {0,0,false};
    target=std::clamp(target,-1.f,1.f);
    return {std::copysign(std::pow(std::fabs(target),1.f/(1.f+curve*0.5f)),target),target,true};
}
inline float rate_for_speed(float speed_mps,float low_rate,float high_rate,float high_speed_kmh){
    float factor=std::clamp(std::fabs(speed_mps)*3.6f/high_speed_kmh,0.0f,1.0f);
    return low_rate+(high_rate-low_rate)*factor;
}
inline Result advance(float accumulator,int direction,double seconds,float curve,float rate=0.5f){
    if(!std::isfinite(accumulator)||std::fabs(accumulator)>1.001f||
       !std::isfinite(curve)||curve<0||curve>20||!std::isfinite(seconds)||seconds<0||seconds>0.1||direction<-1||direction>1||!std::isfinite(rate)||rate<=0||rate>3)
        return {0,0,false};
    float next=std::clamp(accumulator+float(direction*seconds*rate),-1.0f,1.0f);
    float target=std::copysign(std::pow(std::fabs(next),1.0f+curve*0.5f),next);
    return {next,target,true};
}
}
