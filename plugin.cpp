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

namespace {
uintptr_t image=0;HMODULE module=nullptr;FILE* journal=nullptr;
using Update=void(*)(void*);
Update original=nullptr;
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
    if(!(next==config)||invalid){note("INI configuration applied");config=next;}
    invalid=false;
}
bool verify(){
    image=reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    wchar_t path[32768];DWORD n=GetModuleFileNameW(nullptr,path,32768);if(!n||n>=32768)return false;
    HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr);
    if(file==INVALID_HANDLE_VALUE)return false;
    BCRYPT_ALG_HANDLE algorithm=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;
    std::array<unsigned char,32> digest{};std::array<unsigned char,65536> buffer{};
    bool ok=BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0;
    if(ok)ok=BCryptCreateHash(algorithm,&hash,nullptr,0,nullptr,0,0)>=0;
    DWORD bytes=0;
    while(ok){if(!ReadFile(file,buffer.data(),DWORD(buffer.size()),&bytes,nullptr)){ok=false;break;}if(!bytes)break;ok=BCryptHashData(hash,buffer.data(),bytes,0)>=0;}
    if(ok)ok=BCryptFinishHash(hash,digest.data(),DWORD(digest.size()),0)>=0;
    if(hash)BCryptDestroyHash(hash);if(algorithm)BCryptCloseAlgorithmProvider(algorithm,0);CloseHandle(file);
    char hex[65]{};for(unsigned i=0;i<32;++i)snprintf(hex+i*2,3,"%02x",digest[i]);
    const std::array<unsigned char,16> expected={0x40,0x53,0x48,0x81,0xec,0x80,0,0,0,0x80,0xb9,0x89,0x1d,0,0,0};
    std::array<unsigned char,16> actual{};
    return ok&&!strcmp(hex,"055ec5343d53bd427de54b06eca74937f0d348dbb0c5d71862edddcf45e2db66")&&read(image+0x95d9d0,actual)&&actual==expected;
}
bool curve_value(float& curve){
    uintptr_t vtable=0,method=0;
    if(!read(image+0x279c0c0,vtable)||!read(vtable+0x48,method)||method<image||method>=image+0x2000000)return false;
    using Lookup=uintptr_t(*)(void*,const void*);
    auto result=reinterpret_cast<Lookup>(method)(reinterpret_cast<void*>(image+0x279c0c0),reinterpret_cast<void*>(image+0x2df3648));
    uintptr_t object=0;
    return read(result,object)&&read(object+0x50,curve)&&std::isfinite(curve)&&curve>=0&&curve<=20;
}
bool game_button(uint64_t token,bool& pressed){
    // Resolve afresh: profile switches and in-game rebinding can replace mix objects.
    struct Name {uint64_t token,zero1,zero2;};
    const Name name{token,0,0};
    uintptr_t vtable=0,method=0,object=0,actual_name=0,type=0;
    const uintptr_t storage=image+0x279ba30;
    if(!read(storage,vtable)||!read(vtable+0x48,method)||method<image||method>=image+0x2000000)return false;
    using Lookup=uintptr_t(*)(void*,const void*);
    auto result=reinterpret_cast<Lookup>(method)(reinterpret_cast<void*>(storage),&name);
    if(!read(result,object)||!read(object+8,actual_name)||actual_name!=token||!read(object,type))return false;
    if(type==image+0x2246228){
        float value=0;
        if(!read(object+0x178,value)||!std::isfinite(value)||value<0||value>1.001f)return false;
        pressed=value>=0.5f;return true;
    }
    if(type==image+0x22453f0){
        unsigned state=0;if(!read(object+0xf8,state)||state>2)return false;
        pressed=state==2;return true;
    }
    return false;
}
void update(void* self){
    ++calls;
    const auto address=reinterpret_cast<uintptr_t>(self);
    LARGE_INTEGER now{};QueryPerformanceCounter(&now);
    double dt=previous.QuadPart&&frequency.QuadPart?double(now.QuadPart-previous.QuadPart)/double(frequency.QuadPart):0;
    previous=now;
    if(last_self!=address){dt=0;last_self=address;previous_look=false;}
    uintptr_t camera=0,mouse=0;uint64_t camera_name=0,mouse_name=0;unsigned char mouse_mode=0;
    bool structure=read(address+0x1e6d8,camera)&&read(camera+8,camera_name)&&camera_name==0x3e77f31a2b9bULL&&
        read(address+0x1ec40,mouse)&&read(mouse+8,mouse_name)&&mouse_name==0x45c6471bfaf5ULL&&
        read(address+0x1d89,mouse_mode)&&read(camera+0xf8,camera_state)&&
        read(address+0x1da8,accumulator)&&read(address+0x1da4,target);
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
    bool allowed=enabled&&config.active&&look&&direction&&running&&speed_valid&&std::isfinite(speed.load())&&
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
SCSAPI_VOID event(const scs_event_t id,const void*,const scs_context_t){
    if(id==SCS_TELEMETRY_EVENT_started)running=true;
    if(id==SCS_TELEMETRY_EVENT_paused)running=false;
    if(id!=SCS_TELEMETRY_EVENT_frame_end)return;
    auto tick=GetTickCount64();last_frame=tick;
    static ULONGLONG checked=0;if(tick-checked>=1000){checked=tick;reload_config();}
    static ULONGLONG logged=0;bool keys=binding_left||binding_right;
    if(tick-logged<(keys?100u:1000u))return;logged=tick;
    note("sample");
    if(journal){fprintf(journal,"  calls=%llu changes=%llu self=%p cam=%u rmb=%d left=%d right=%d sim=%d focus=%d speed=%.4f valid=%d%d%d acc=%.6f target=%.6f raw=%.6f effective=%.6f\n",
        calls,changes,reinterpret_cast<void*>(last_self),camera_state,down(VK_RBUTTON),binding_left,binding_right,int(running.load()),focused(),speed.load(),int(speed_valid.load()),raw_valid,effective_valid,accumulator,target,raw,effective);
        fprintf(journal,"  input_source=%s bindings_ready=%d\n",config.game_bindings?"game":"ini",bindings_ready);
        fprintf(journal,"  structure=%d enabled=%d curve=%.6f handoffs=%u last_handoff_acc=%.6f last_handoff_target=%.6f frame_ms=%.2f\n",last_structure,config.active,last_curve,handoffs,handoff_acc,handoff_target,handoff_ms);fflush(journal);}
}
}
SCSAPI_RESULT scs_telemetry_init(const scs_u32_t version,const scs_telemetry_init_params_t* params){
    if(version!=SCS_TELEMETRY_VERSION_1_00&&version!=SCS_TELEMETRY_VERSION_1_01)return SCS_RESULT_unsupported;
    const auto* p=static_cast<const scs_telemetry_init_params_v100_t*>(params);
    if(!p->common.game_id||strcmp(p->common.game_id,"eut2"))return SCS_RESULT_unsupported;
    running=false;speed_valid=false;last_frame=0;reload_config();
    if(!original){
        if(!verify()){note("EXE verification FAILED; no hook");return SCS_RESULT_unsupported;}
        QueryPerformanceFrequency(&frequency);
        auto status=MH_Initialize();if(status!=MH_OK&&status!=MH_ERROR_ALREADY_INITIALIZED)return SCS_RESULT_generic_error;
        if(MH_CreateHook(reinterpret_cast<void*>(image+0x95d9d0),reinterpret_cast<void*>(&update),reinterpret_cast<void**>(&original))!=MH_OK)return SCS_RESULT_generic_error;
        HMODULE pinned=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,reinterpret_cast<LPCWSTR>(&update),&pinned))return SCS_RESULT_generic_error;
        if(MH_EnableHook(reinterpret_cast<void*>(image+0x95d9d0))!=MH_OK)return SCS_RESULT_generic_error;
        note("EXE verified; Cab Steering Assist v0.5.0 hook installed; default input source: game bindings");
    }
    const char* names[]={"truck.speed","truck.input.steering","truck.effective.steering"};bool ok=true;
    for(uintptr_t i=0;i<3;++i)if(p->register_for_channel(names[i],SCS_U32_NIL,SCS_VALUE_TYPE_float,SCS_TELEMETRY_CHANNEL_FLAG_no_value,channel,reinterpret_cast<void*>(i))!=SCS_RESULT_ok)ok=false;
    for(auto id:{SCS_TELEMETRY_EVENT_started,SCS_TELEMETRY_EVENT_paused,SCS_TELEMETRY_EVENT_frame_end})if(p->register_for_event(id,event,nullptr)!=SCS_RESULT_ok)ok=false;
    enabled=ok;note(ok?"TELEMETRY ready; active look + configured keys; no F8 required":"TELEMETRY incomplete; writes disabled");return SCS_RESULT_ok;
}
SCSAPI_VOID scs_telemetry_shutdown(){enabled=false;running=false;speed_valid=false;note("Shutdown; native hook remains passive, DLL pinned");if(journal){fclose(journal);journal=nullptr;}}
BOOL WINAPI DllMain(HINSTANCE instance,DWORD reason,LPVOID){if(reason==DLL_PROCESS_ATTACH)module=instance;return TRUE;}
