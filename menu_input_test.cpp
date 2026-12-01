// Regression checks exercise the actual hook entry points without a running game.
#include "plugin.cpp"
#include <cassert>
#include <vector>

namespace {
unsigned steering_callbacks=0,camera_callbacks=0;
void fake_steering(void* self){
    ++steering_callbacks;
    assert(*reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(self)+0x1ec40)==0);
}
void fake_camera(void*,float){++camera_callbacks;}
}
int main(){
    std::vector<uint64_t> controller((0x1ec48+7)/8,0),look(64,0),mouse(64,0);
    const auto at=reinterpret_cast<uintptr_t>(controller.data());
    look[1]=0x3e77f31a2b9bULL;mouse[1]=0x45c6471bfaf5ULL;
    *reinterpret_cast<uintptr_t*>(at+0x1e6d8)=reinterpret_cast<uintptr_t>(look.data());
    *reinterpret_cast<uintptr_t*>(at+0x1ec40)=reinterpret_cast<uintptr_t>(mouse.data());
    const auto before=controller;
    original=fake_steering;original_camera=fake_camera;
    view.screen=ui::Screen::menu;
    for(unsigned n=0;n<3;++n){update(controller.data());camera_update(look.data(),0.016f);}
    assert(steering_callbacks==0&&camera_callbacks==0&&controller==before);
    view.screen=ui::Screen::hidden;
    update(controller.data());
    assert(steering_callbacks==1&&controller==before); // First resumed delta is muted and restored.
    camera_update(look.data(),0.016f);assert(camera_callbacks==0);
    camera_update(look.data(),0.016f);assert(camera_callbacks==1);
    puts("PASS: menu blocks native steering/camera and discards the first resumed mouse sample");
}
