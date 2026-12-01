#pragma once
#include <cstdint>

namespace native_input {
class MouseDeltaScope {
    uintptr_t& input;
    const uintptr_t saved;
public:
    explicit MouseDeltaScope(uintptr_t self):input(*reinterpret_cast<uintptr_t*>(self+0x1ec40)),saved(input){input=0;}
    ~MouseDeltaScope(){input=saved;}
    MouseDeltaScope(const MouseDeltaScope&)=delete;
    MouseDeltaScope& operator=(const MouseDeltaScope&)=delete;
};
// Stack lifetime only: never leave the controller in a borrowed input mode.
// The caller must validate the executable and controller layout first.
class MouseScope {
    unsigned char& mode;
    unsigned char& relative;
    uintptr_t& look;
    uintptr_t& mouse;
    const unsigned char old_mode,old_relative;
    const uintptr_t old_look,old_mouse;
public:
    MouseScope(uintptr_t self,bool discard_first_delta):
        mode(*reinterpret_cast<unsigned char*>(self+0x1d89)),
        relative(*reinterpret_cast<unsigned char*>(self+0x1d88)),
        look(*reinterpret_cast<uintptr_t*>(self+0x1e6d8)),
        mouse(*reinterpret_cast<uintptr_t*>(self+0x1ec40)),
        old_mode(mode),old_relative(relative),old_look(look),old_mouse(mouse){
        mode=1;relative=0;look=0;if(discard_first_delta)mouse=0;
    }
    ~MouseScope(){mouse=old_mouse;look=old_look;mode=old_mode;relative=old_relative;}
    MouseScope(const MouseScope&)=delete;
    MouseScope& operator=(const MouseScope&)=delete;
};
}
