#include <windows.h>
#include <bcrypt.h>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <array>
#include <atomic>
#include <initializer_list>
#include "scssdk_telemetry.h"
#include "vendor/minhook/include/MinHook.h"
#include "steering.hpp"
#include "config.hpp"
#include "overlay.hpp"
#include "renderer.hpp"
#include "builds.hpp"
#include "runtime.hpp"
#include "input_guard.hpp"
#include "native_input.hpp"

namespace {
uintptr_t image=0;HMODULE module=nullptr;FILE* journal=nullptr;
using Update=void(*)(void*);
Update original=nullptr;
using CameraUpdate=void(*)(void*,float);
CameraUpdate original_camera=nullptr;
std::atomic<ULONGLONG> last_cab_frame{0};
unsigned long long camera_calls=0,camera_blocked=0,mouse_frames=0;
bool mouse_grabbed=false;
bool camera_menu_latch=false,steering_menu_latch=false;
ULONGLONG notice_until=0;
unsigned char detected_mouse=255,detected_digital=255;
std::atomic_bool enabled{false},running{false},speed_valid{false};
std::atomic<float> speed{0};
std::atomic<ULONGLONG> last_frame{0};
unsigned long long calls=0,changes=0;
float raw=0,effective=0;bool raw_valid=false,effective_valid=false;
uintptr_t last_self=0;unsigned camera_state=99;float accumulator=0,target=0;
float last_curve=-1;bool last_structure=false;
bool binding_left=false,binding_right=false,bindings_ready=false;
settings::Config config;
wchar_t ini_path[MAX_PATH]{};
unsigned handoffs=0;bool previous_look=false;
float handoff_acc=0,handoff_target=0;double handoff_ms=0;
LARGE_INTEGER frequency{},previous{};
ui::Model view;

template<class T> bool read(uintptr_t address,T& out){SIZE_T n=0;return address&&ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<void*>(address),&out,sizeof(out),&n)&&n==sizeof(out);}
void note(const char* message){
    if(!journal){wchar_t path[MAX_PATH];if(!GetModuleFileNameW(module,path,MAX_PATH))return;
        wchar_t* slash=wcsrchr(path,L'\\');if(!slash)return;wcscpy(slash+1,L"cab_steering_assist.log");journal=_wfopen(path,L"a");}
    if(journal){fprintf(journal,"%llu %s\n",GetTickCount64(),message);fflush(journal);}
}
bool focused(){DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);return pid==GetCurrentProcessId();}
bool down(int key){return (GetAsyncKeyState(key)&0x8000)!=0;}
void reload_config(){
    if(!ini_path[0]){
        if(!GetModuleFileNameW(module,ini_path,MAX_PATH))return;
        wchar_t* slash=wcsrchr(ini_path,L'\\');if(!slash){ini_path[0]=0;return;}
        wcscpy(slash+1,L"cab_steering_assist.ini");
    }
    settings::Config next;
    static bool invalid=false;
    if(!settings::load(ini_path,next)){if(!invalid)note("INI invalid; keeping last valid settings");invalid=true;return;}
    if(GetFileAttributesW(ini_path)==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND){
        const wchar_t* keys[]={L"enabled",L"mode",L"input_source",L"low_speed_rate",L"high_speed_rate",L"high_speed_kmh"};
        const wchar_t* defaults[]={L"1",L"mouse",L"game",L"0.50",L"0.15",L"60"};
        bool saved=true;for(unsigned i=0;i<6;++i)if(!WritePrivateProfileStringW(L"steering",keys[i],defaults[i],ini_path))saved=false;
        if(!saved)note("Could not create default INI; defaults remain active in memory");
    }
    if(!(next==config)||invalid){note("INI configuration applied");config=next;}
    invalid=false;
}
bool verify(){
    image=reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    wchar_t path[32768];DWORD n=GetModuleFileNameW(nullptr,path,32768);if(!n||n>=32768){note("EXE verification: cannot resolve executable path");return false;}
    HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr);
    if(file==INVALID_HANDLE_VALUE){note("EXE verification: cannot open executable");return false;}
    BCRYPT_ALG_HANDLE algorithm=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;
    std::array<unsigned char,32> digest{};std::array<unsigned char,65536> buffer{};
    bool ok=BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0;
    if(ok)ok=BCryptCreateHash(algorithm,&hash,nullptr,0,nullptr,0,0)>=0;
    DWORD bytes=0;
    while(ok){if(!ReadFile(file,buffer.data(),DWORD(buffer.size()),&bytes,nullptr)){ok=false;break;}if(!bytes)break;ok=BCryptHashData(hash,buffer.data(),bytes,0)>=0;}
    if(ok)ok=BCryptFinishHash(hash,digest.data(),DWORD(digest.size()),0)>=0;
    if(hash)BCryptDestroyHash(hash);if(algorithm)BCryptCloseAlgorithmProvider(algorithm,0);CloseHandle(file);
    char hex[65]{};for(unsigned i=0;i<32;++i)snprintf(hex+i*2,3,"%02x",digest[i]);
    builds::active=nullptr;
    if(!ok){note("EXE verification: SHA-256 calculation failed");return false;}
    char message[192]{};
    snprintf(message,sizeof(message),"EXE SHA256: %s",hex);note(message);
    const auto* profile=builds::select(hex);
    if(!profile){note("EXE verification: unsupported executable SHA-256; no hooks installed");return false;}
    std::array<unsigned char,16> actual{};
    if(!read(image+profile->steering,actual)||actual!=builds::steering_signature){
        note("EXE verification: steering signature mismatch");return false;
    }
    if(!read(image+profile->camera,actual)||actual!=builds::camera_signature){
        note("EXE verification: camera signature mismatch");return false;
    }
    std::array<unsigned char,11> pause_actual{};
    if(!read(image+profile->pause,pause_actual)||pause_actual!=builds::pause_signature){
        note("EXE verification: pause signature mismatch");return false;
    }
    builds::active=profile;
    snprintf(message,sizeof(message),"EXE verified: %s",profile->version);note(message);
    return true;
}
bool curve_value(float& curve){
    if(!builds::active)return false;
    uintptr_t vtable=0,method=0;
    if(!read(image+builds::active->constants,vtable)||!read(vtable+0x48,method)||method<image||method>=image+0x2000000)return false;
    using Lookup=uintptr_t(*)(void*,const void*);
    auto result=reinterpret_cast<Lookup>(method)(reinterpret_cast<void*>(image+builds::active->constants),reinterpret_cast<void*>(image+builds::active->curve_name));
    uintptr_t object=0;
    return read(result,object)&&read(object+0x50,curve)&&std::isfinite(curve)&&curve>=0&&curve<=20;
}
bool game_button(uint64_t token,bool& pressed){
    if(!builds::active)return false;
    // Resolve afresh: profile switches and in-game rebinding can replace mix objects.
    struct Name {uint64_t token,zero1,zero2;};
    const Name name{token,0,0};
    uintptr_t vtable=0,method=0,object=0,actual_name=0,type=0;
    const uintptr_t storage=image+builds::active->mixes;
    if(!read(storage,vtable)||!read(vtable+0x48,method)||method<image||method>=image+0x2000000)return false;
    using Lookup=uintptr_t(*)(void*,const void*);
    auto result=reinterpret_cast<Lookup>(method)(reinterpret_cast<void*>(storage),&name);
    if(!read(result,object)||!read(object+8,actual_name)||actual_name!=token||!read(object,type))return false;
    if(type==image+builds::active->analog_mix){
        float value=0;
        if(!read(object+0x178,value)||!std::isfinite(value)||value<0||value>1.001f)return false;
        pressed=value>=0.5f;return true;
    }
    if(type==image+builds::active->button_mix){
        unsigned state=0;if(!read(object+0xf8,state)||state>2)return false;
        pressed=state==2;return true;
    }
    return false;
}
bool live_input(){
    return enabled&&config.active&&!ui::blocks_input(view.screen)&&running&&speed_valid&&std::isfinite(speed.load())&&
        GetTickCount64()-last_frame.load()<250&&focused();
}
void camera_update(void* self,float seconds){
    ++camera_calls;
    // The game polls camera input independently of its window messages.
    // Also discard the first camera sample after closing to avoid a cursor jump.
    if(ui::blocks_input(view.screen)){camera_menu_latch=true;++camera_blocked;return;}
    if(camera_menu_latch){camera_menu_latch=false;return;}
    const auto at=reinterpret_cast<uintptr_t>(self);
    uint64_t name=0;unsigned char active=0;
    const bool cabin=read(at+0x158,name)&&name==0x3e77f31a2b9bULL&&read(at+0x144,active)&&active==1;
    if(cabin)last_cab_frame=GetTickCount64();
    bool held=false;
    // This function handles interior-camera look input only. Suspension/head motion
    // remains in its caller. No shared mix or saved profile value is changed.
    if(cabin&&config.mode==settings::Mode::keyboard&&detected_mouse==0&&detected_digital==1&&
       live_input()&&game_button(0x3e77f31a2b9bULL,held)&&held){++camera_blocked;return;}
    original_camera(self,seconds);
}
void update(void* self){
    ++calls;
    if(ui::blocks_input(view.screen)){steering_menu_latch=true;previous={};mouse_grabbed=false;return;}
    const auto address=reinterpret_cast<uintptr_t>(self);
    LARGE_INTEGER now{};QueryPerformanceCounter(&now);
    double dt=previous.QuadPart&&frequency.QuadPart?double(now.QuadPart-previous.QuadPart)/double(frequency.QuadPart):0;
    previous=now;
    if(last_self!=address){dt=0;last_self=address;previous_look=false;mouse_grabbed=false;}
    uintptr_t camera=0,mouse=0;uint64_t camera_name=0,mouse_name=0;unsigned char mouse_mode=0;
    bool structure=read(address+0x1e6d8,camera)&&read(camera+8,camera_name)&&camera_name==0x3e77f31a2b9bULL&&
        read(address+0x1ec40,mouse)&&read(mouse+8,mouse_name)&&mouse_name==0x45c6471bfaf5ULL&&
        read(address+0x1d89,mouse_mode)&&read(camera+0xf8,camera_state)&&
        read(address+0x1da8,accumulator)&&read(address+0x1da4,target);
    last_structure=structure;
    detected_mouse=structure?mouse_mode:255;
    if(!read(address+0x1d88,detected_digital))detected_digital=255;
    if(steering_menu_latch){
        steering_menu_latch=false;
        if(structure){native_input::MouseDeltaScope discard(address);original(self);return;}
    }
    if(config.mode==settings::Mode::keyboard){
        const bool grab=structure&&mouse_mode==0&&detected_digital==1&&camera_state==2&&
            GetTickCount64()-last_cab_frame.load()<250&&live_input();
        if(grab){
            float curve=0;
            const bool entering=!mouse_grabbed;
            auto seed=steering_math::Result{0,0,false};
            // +0x1e2c is a steering correction term, not the current wheel angle.
            // Digital input/target is also unsuitable: it represents a direction.
            // SDK effective steering includes the native keyboard interpolation.
            if(curve_value(curve)&&effective_valid)seed=steering_math::from_target(effective,curve);
            if(seed.valid&&std::isfinite(dt)&&dt>=0&&dt<=0.1){
                last_curve=curve;
                if(entering)*reinterpret_cast<float*>(address+0x1da8)=seed.accumulator;
                // Borrow the game's actual mouse integrator for this call only.
                // Digital steering and the cab-look pointer are restored before
                // returning; native keyboard auto-centering stays in charge on release.
                {native_input::MouseScope borrowed(address,entering);original(self);}
                mouse_grabbed=true;++mouse_frames;
                read(address+0x1da8,accumulator);read(address+0x1da4,target);
                return;
            }
        }
        if(mouse_grabbed){++handoffs;note("Mouse released; returning to native keyboard steering");}
        mouse_grabbed=false;
        original(self);return;
    }
    mouse_grabbed=false;
    if(config.game_bindings){
        binding_left=false;binding_right=false;
        const bool left_ready=game_button(0x11dcc976685f2cULL,binding_left);
        const bool right_ready=game_button(0x2a7fa073d015bacULL,binding_right);
        bindings_ready=left_ready&&right_ready;
    }else{
        bindings_ready=true;binding_left=down(config.left);binding_right=down(config.right);
    }
    int direction=bindings_ready ? int(binding_left)-int(binding_right) : 0;
    last_structure=structure;
    bool look=structure&&mouse_mode==1&&camera_state==2;
    if(previous_look&&!look&&structure){
        ++handoffs;handoff_acc=accumulator;handoff_target=target;handoff_ms=dt*1000;
    }
    previous_look=look;
    const auto tick=GetTickCount64();
    bool allowed=enabled&&config.active&&!ui::blocks_input(view.screen)&&look&&direction&&running&&speed_valid&&std::isfinite(speed.load())&&
        tick-last_frame.load()<250&&focused();
    if(allowed){
        float curve=0;
        if(curve_value(curve)){
            last_curve=curve;
            float rate=steering_math::rate_for_speed(speed.load(),config.low_rate,config.high_rate,config.high_speed_kmh);
            auto result=steering_math::advance(accumulator,direction,dt,curve,rate);
            if(result.valid){
                // Only two owned controller values change. Camera and mix values stay intact.
                *reinterpret_cast<float*>(address+0x1da8)=result.accumulator;
                *reinterpret_cast<float*>(address+0x1da4)=result.target;
                accumulator=result.accumulator;target=result.target;++changes;
            }
        }
    }
    original(self);
}
SCSAPI_VOID channel(const scs_string_t,const scs_u32_t,const scs_value_t* value,const scs_context_t context){
    auto index=reinterpret_cast<uintptr_t>(context);
    if(index==0){speed_valid=value!=nullptr;if(value)speed=value->value_float.value;}
    if(index==1){raw_valid=value!=nullptr;if(value)raw=value->value_float.value;}
    if(index==2){effective_valid=value!=nullptr;if(value)effective=value->value_float.value;}
}
void menu_tick(){
    const unsigned actions=ui::commands.exchange(0);
    const auto now=GetTickCount64();
    if(view.screen==ui::Screen::notice&&now>=notice_until)view.screen=ui::Screen::hidden;
    auto notify=[&](const wchar_t* message){view.screen=ui::Screen::notice;view.game=GetForegroundWindow();view.status=message;notice_until=now+5000;};
    if((actions&ui::Cancel)||!focused()){
        view.screen=ui::Screen::hidden;
    }else if(actions&ui::Toggle){
        if(view.screen==ui::Screen::menu)view.screen=ui::Screen::hidden;
        else if(ui::hook_ready&&gfx::enabled&&running&&speed_valid&&std::isfinite(speed.load())){
            if(runtime::acquire_pause()){
                view.game=GetForegroundWindow();
                if(input_guard::attach(view.game)){
                    view.screen=ui::Screen::menu;view.status.clear();ui::choice=config.mode==settings::Mode::keyboard?1:0;
                    camera_menu_latch=true;steering_menu_latch=true;
                    ui::cursor_x=ui::canvas_width.load()/2.f;ui::cursor_y=ui::canvas_height.load()/2.f;
                }else{runtime::release_pause();notify(i18n::tr(L"Не удалось открыть меню настроек. Повторите F8.",L"Could not open settings. Press F8 to retry."));note("Menu input guard failed");}
            }else{notify(i18n::tr(L"Не удалось поставить игру на паузу. Остановите грузовик и повторите F8.",L"Could not pause the game. Stop the truck and press F8 again."));note("Menu pause could not be acquired");}
        }else{
            notify(i18n::tr(L"Настройки доступны во время поездки. Вернитесь в кабину и нажмите F8.",L"Settings are available during a drive. Return to the cab and press F8."));
            note("F8 menu requires active simulation and initialized input/rendering");
        }
    }
    if(view.screen==ui::Screen::menu){
        if(!runtime::owns_pause()){notify(i18n::tr(L"Меню закрыто: пауза игры недоступна.",L"Settings closed: the game pause is unavailable."));note("Menu closed: pause ownership lost");}
        else if(actions&ui::Confirm){
            const auto selected=ui::choice.load()==1?settings::Mode::keyboard:settings::Mode::mouse;
            if(WritePrivateProfileStringW(L"steering",L"mode",selected==settings::Mode::keyboard?L"keyboard":L"mouse",ini_path)){
                config.mode=selected;mouse_grabbed=false;previous={};
                const bool matches=selected==settings::Mode::keyboard?detected_mouse==0&&detected_digital==1:detected_mouse==1;
                if(matches)view.screen=ui::Screen::hidden;
                else view.status=i18n::tr(L"Сохранено. Закройте меню и выберите соответствующий тип управления в игре.",L"Saved. Close this menu and select the matching control mode in game settings.");
                note("Menu control mode saved to INI");
            }else view.status=i18n::tr(L"Не удалось записать INI. Выбор не применён.",L"Could not write the INI. Selection was not applied.");
        }
    }
    if(!ui::blocks_input(view.screen)){runtime::release_pause();input_guard::detach();}
    view.mouse_mode=detected_mouse==1;ui::publish(view);
}
SCSAPI_VOID event(const scs_event_t id,const void*,const scs_context_t){
    if(id==SCS_TELEMETRY_EVENT_started)running=true;
    if(id==SCS_TELEMETRY_EVENT_paused)running=false;
    if(id!=SCS_TELEMETRY_EVENT_frame_end)return;
    auto tick=GetTickCount64();last_frame=tick;
    static ULONGLONG checked=0;if(tick-checked>=1000){checked=tick;reload_config();i18n::russian=i18n::is_russian(runtime::language());}
    menu_tick();
    static ULONGLONG logged=0;bool keys=binding_left||binding_right||mouse_grabbed;
    if(tick-logged<(keys?100u:1000u))return;logged=tick;
    note("sample");
    if(journal){fprintf(journal,"  calls=%llu changes=%llu self=%p cam=%u rmb=%d left=%d right=%d sim=%d focus=%d speed=%.4f valid=%d%d%d acc=%.6f target=%.6f raw=%.6f effective=%.6f\n",
        calls,changes,reinterpret_cast<void*>(last_self),camera_state,down(VK_RBUTTON),binding_left,binding_right,int(running.load()),focused(),speed.load(),int(speed_valid.load()),raw_valid,effective_valid,accumulator,target,raw,effective);
        fprintf(journal,"  input_source=%s bindings_ready=%d\n",config.game_bindings?"game":"ini",bindings_ready);
        fprintf(journal,"  mode=%s native_mouse=%u native_digital=%u camera_calls=%llu camera_blocked=%llu mouse_frames=%llu grabbed=%d\n",
            config.mode==settings::Mode::keyboard?"keyboard":"mouse",detected_mouse,detected_digital,camera_calls,camera_blocked,mouse_frames,mouse_grabbed);
        fprintf(journal,"  structure=%d enabled=%d curve=%.6f handoffs=%u last_handoff_acc=%.6f last_handoff_target=%.6f frame_ms=%.2f\n",last_structure,config.active,last_curve,handoffs,handoff_acc,handoff_target,handoff_ms);fflush(journal);}
}
}
SCSAPI_RESULT scs_telemetry_init(const scs_u32_t version,const scs_telemetry_init_params_t* params){
    if(version!=SCS_TELEMETRY_VERSION_1_00&&version!=SCS_TELEMETRY_VERSION_1_01)return SCS_RESULT_unsupported;
    if(!params)return SCS_RESULT_generic_error;
    const auto* p=static_cast<const scs_telemetry_init_params_v100_t*>(params);
    if(!p->common.game_id||(strcmp(p->common.game_id,"eut2") && strcmp(p->common.game_id,"ats")))return SCS_RESULT_unsupported;
    running=false;speed_valid=false;last_frame=0;reload_config();
    if(!original){
        if(!verify()){note("EXE verification FAILED; no hook");return SCS_RESULT_unsupported;}
        runtime::image=image;runtime::verified=true;
        QueryPerformanceFrequency(&frequency);
        auto status=MH_Initialize();if(status!=MH_OK&&status!=MH_ERROR_ALREADY_INITIALIZED)return SCS_RESULT_generic_error;
        auto steering_address=reinterpret_cast<void*>(image+builds::active->steering);
        auto camera_address=reinterpret_cast<void*>(image+builds::active->camera);
        auto rollback=[&](){MH_RemoveHook(camera_address);MH_RemoveHook(steering_address);original=nullptr;original_camera=nullptr;runtime::verified=false;};
        if(MH_CreateHook(steering_address,reinterpret_cast<void*>(&update),reinterpret_cast<void**>(&original))!=MH_OK){rollback();return SCS_RESULT_generic_error;}
        if(MH_CreateHook(camera_address,reinterpret_cast<void*>(&camera_update),reinterpret_cast<void**>(&original_camera))!=MH_OK){rollback();return SCS_RESULT_generic_error;}
        HMODULE pinned=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,reinterpret_cast<LPCWSTR>(&update),&pinned)){rollback();return SCS_RESULT_generic_error;}
        if(MH_QueueEnableHook(steering_address)!=MH_OK||MH_QueueEnableHook(camera_address)!=MH_OK||MH_ApplyQueued()!=MH_OK){rollback();return SCS_RESULT_generic_error;}
        note("EXE verified; Mouse & Keyboard Steering v1.1.0 hooks installed; two control modes");
    }
    const char* names[]={"truck.speed","truck.input.steering","truck.effective.steering"};bool ok=true;
    for(uintptr_t i=0;i<3;++i)if(p->register_for_channel(names[i],SCS_U32_NIL,SCS_VALUE_TYPE_float,SCS_TELEMETRY_CHANNEL_FLAG_no_value,channel,reinterpret_cast<void*>(i))!=SCS_RESULT_ok)ok=false;
    for(auto id:{SCS_TELEMETRY_EVENT_started,SCS_TELEMETRY_EVENT_paused,SCS_TELEMETRY_EVENT_frame_end})if(p->register_for_event(id,event,nullptr)!=SCS_RESULT_ok)ok=false;
    if(ok){bool capture=ui::start(),render=gfx::start();note(capture&&render?"F8 menu initialized":"F8 menu unavailable; use INI configuration");}
    enabled=ok;note(ok?"TELEMETRY ready; Mouse & Keyboard Steering 1.1.0":"TELEMETRY incomplete; writes disabled");return SCS_RESULT_ok;
}
SCSAPI_VOID scs_telemetry_shutdown(){enabled=false;running=false;speed_valid=false;runtime::release_pause();input_guard::detach();gfx::stop();ui::stop();view={};note("Shutdown; native hooks remain passive, DLL pinned");if(journal){fclose(journal);journal=nullptr;}}
BOOL WINAPI DllMain(HINSTANCE instance,DWORD reason,LPVOID){if(reason==DLL_PROCESS_ATTACH)module=instance;return TRUE;}
