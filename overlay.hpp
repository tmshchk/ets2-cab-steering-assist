#pragma once
#include <atomic>
#include <mutex>
#include <string>
#include "i18n.hpp"

namespace ui {
enum class Screen {hidden,menu};
constexpr unsigned Toggle=1,Confirm=2,Cancel=4;
constexpr int Width=960,Height=590;
struct Model {Screen screen=Screen::hidden;HWND game=nullptr;bool mouse_mode=true;std::wstring status;};
std::mutex mutex;
Model current;
std::atomic<unsigned> commands{0},choice{0};
std::atomic<Screen> key_screen{Screen::hidden};
std::atomic<float> cursor_x{480},cursor_y{295},panel_x{0},panel_y{0},panel_scale{1};
std::atomic<unsigned> canvas_width{960},canvas_height{590};
std::atomic<bool> hook_ready{false};
HANDLE thread_handle=nullptr,ready_event=nullptr;
HHOOK keyboard_hook=nullptr,mouse_hook=nullptr;
HMODULE module=nullptr;
DWORD thread_id=0;
bool pressed[256]{},suppressed[256]{};
double scale=1;
void publish(const Model& m){std::lock_guard<std::mutex> guard(mutex);current=m;key_screen=m.screen;}
Model model(){std::lock_guard<std::mutex> guard(mutex);return current;}
bool foreground(){DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);return pid==GetCurrentProcessId();}
bool inside(int x,int y,int rx,int ry,int w,int h){return x>=rx&&x<rx+w&&y>=ry&&y<ry+h;}
void click(int x,int y){
    if(inside(x,y,28,112,440,326))choice=0;
    else if(inside(x,y,492,112,440,326))choice=1;
    else if(inside(x,y,330,514,300,46))commands.fetch_or(Confirm);
}
RECT rect(int x,int y,int w,int h){return {int(x*scale),int(y*scale),int((x+w)*scale),int((y+h)*scale)};}
void fill(HDC dc,RECT r,COLORREF color,int radius=0){
    auto b=CreateSolidBrush(color);auto old=SelectObject(dc,b);auto pen=SelectObject(dc,GetStockObject(NULL_PEN));
    if(radius)RoundRect(dc,r.left,r.top,r.right,r.bottom,int(radius*scale),int(radius*scale));else FillRect(dc,&r,b);
    SelectObject(dc,old);SelectObject(dc,pen);DeleteObject(b);
}
void text(HDC dc,const std::wstring& value,int x,int y,int w,int h,int size,COLORREF color,int weight=FW_NORMAL,UINT format=DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS){
    auto font=CreateFontW(-int(size*scale),0,0,0,weight,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    auto old=SelectObject(dc,font);SetTextColor(dc,color);SetBkMode(dc,TRANSPARENT);auto r=rect(x,y,w,h);DrawTextW(dc,value.c_str(),-1,&r,format);SelectObject(dc,old);DeleteObject(font);
}
void mouse_icon(HDC dc,int x,int y,COLORREF color){
    fill(dc,rect(x,y,50,72),color,30);fill(dc,rect(x+3,y+3,44,66),RGB(30,36,46),27);
    fill(dc,rect(x+24,y+3,2,28),color);fill(dc,rect(x+4,y+29,42,2),color);fill(dc,rect(x+22,y+10,6,12),color,3);
}
void keyboard_icon(HDC dc,int x,int y,COLORREF color){
    fill(dc,rect(x,y,110,62),color,9);fill(dc,rect(x+3,y+3,104,56),RGB(30,36,46),7);
    for(int row=0;row<3;++row)for(int col=0;col<6;++col)fill(dc,rect(x+10+col*15,y+10+row*14,10,9),color,2);
}
void paint(HDC dc){
    auto m=model();unsigned selected=choice.load();
    const auto white=RGB(240,243,248),muted=RGB(158,169,186),amber=RGB(244,182,92);
    fill(dc,rect(0,0,Width,Height),RGB(20,24,31),22);
    text(dc,L"Cab Steering Assist · 1.0 dev",28,20,840,40,28,white,FW_SEMIBOLD);
    text(dc,i18n::tr(L"Выберите способ руления · F8 / Esc — закрыть",L"Choose your steering mode · F8 / Esc to close"),28,65,880,28,16,muted);
    for(int card=0;card<2;++card){
        int x=card?492:28;
        fill(dc,rect(x,112,440,326),selected==unsigned(card)?amber:RGB(54,63,78),15);
        fill(dc,rect(x+2,114,436,322),RGB(30,36,46),13);
        mouse_icon(dc,x+105,139,card?muted:amber);keyboard_icon(dc,x+225,145,card?amber:muted);
        text(dc,L"↔",x+170,150,45,38,28,white,FW_SEMIBOLD,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        text(dc,card?i18n::tr(L"Руль — клавиатура",L"Keyboard steering"):i18n::tr(L"Руль — мышь",L"Mouse steering"),x+22,227,396,35,24,white,FW_SEMIBOLD);
        text(dc,card?i18n::tr(L"Без кнопки: мышь осматривает кабину.\nУдерживайте кнопку обзора, чтобы рулить мышью.\nОтпустите — штатное автоцентрирование.",L"Mouse looks around by default.\nHold the cab-look action to steer with the mouse.\nRelease for native keyboard auto-centering."):i18n::tr(L"Мышь рулит по умолчанию.\nУдерживайте кнопку обзора, чтобы осмотреться и подруливать клавишами.",L"Mouse steers by default.\nHold the cab-look action to look around and make keyboard steering corrections."),x+22,271,396,92,17,muted,FW_NORMAL,DT_LEFT|DT_WORDBREAK);
        text(dc,card?i18n::tr(L"В игре: управление клавиатурой",L"In game: keyboard control mode"):i18n::tr(L"В игре: управление мышью",L"In game: mouse steering mode"),x+22,389,396,27,15,selected==unsigned(card)?amber:muted);
    }
    text(dc,i18n::tr(L"Кнопка: «Обзор в кабине» из настроек игры; название пока недоступно.",L"Button: the game's cab-look binding; its key label is not available yet."),28,448,904,24,15,muted);
    text(dc,m.status,28,477,904,24,15,amber,FW_NORMAL,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
    fill(dc,rect(330,514,300,46),amber,12);
    text(dc,i18n::tr(L"Применить",L"Apply"),330,514,300,46,18,RGB(20,24,31),FW_SEMIBOLD,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}
LRESULT CALLBACK hook(int code,WPARAM wp,LPARAM lp){
    if(code==HC_ACTION){
        auto k=reinterpret_cast<KBDLLHOOKSTRUCT*>(lp);unsigned vk=k->vkCode;
        if(vk<256){
            bool isdown=wp==WM_KEYDOWN||wp==WM_SYSKEYDOWN,repeat=pressed[vk];pressed[vk]=isdown;
            if(!isdown&&suppressed[vk]){suppressed[vk]=false;return 1;}
            if(foreground()){
                if(isdown&&vk==VK_F8&&!(GetAsyncKeyState(VK_CONTROL)&0x8000)&&!(GetAsyncKeyState(VK_MENU)&0x8000)&&!(GetAsyncKeyState(VK_SHIFT)&0x8000)){
                    if(!repeat)commands.fetch_or(Toggle);suppressed[vk]=true;return 1;
                }
                if(key_screen==Screen::menu&&isdown){
                    if(vk==VK_ESCAPE){if(!repeat)commands.fetch_or(Cancel);}
                    else if(vk==VK_RETURN){if(!repeat)commands.fetch_or(Confirm);}
                    else if(vk==VK_LEFT)choice=0;
                    else if(vk==VK_RIGHT)choice=1;
                    if(vk!=VK_LWIN&&vk!=VK_RWIN&&vk!=VK_MENU&&vk!=VK_LMENU&&vk!=VK_RMENU&&vk!=VK_CONTROL&&vk!=VK_LCONTROL&&vk!=VK_RCONTROL&&vk!=VK_SHIFT&&vk!=VK_LSHIFT&&vk!=VK_RSHIFT&&vk!=VK_F12&&!(GetAsyncKeyState(VK_MENU)&0x8000&&(vk==VK_TAB||vk==VK_F4))){suppressed[vk]=true;return 1;}
                }
            }
        }
    }return CallNextHookEx(keyboard_hook,code,wp,lp);
}
LRESULT CALLBACK mouse(int code,WPARAM wp,LPARAM lp){
    if(code==HC_ACTION&&key_screen==Screen::menu&&foreground()){
        auto info=reinterpret_cast<MSLLHOOKSTRUCT*>(lp);
        if(!(info->flags&LLMHF_INJECTED)){
            if(wp==WM_MOUSEMOVE){POINT actual{};GetCursorPos(&actual);cursor_x=std::clamp(cursor_x.load()+float(info->pt.x-actual.x),0.f,float(canvas_width.load()-1));cursor_y=std::clamp(cursor_y.load()+float(info->pt.y-actual.y),0.f,float(canvas_height.load()-1));}
            if(wp==WM_LBUTTONUP){float factor=std::max(0.01f,panel_scale.load());click(int((cursor_x.load()-panel_x.load())/factor),int((cursor_y.load()-panel_y.load())/factor));}
            return 1;
        }
    }return CallNextHookEx(mouse_hook,code,wp,lp);
}
DWORD WINAPI run(void*){
    MSG msg;PeekMessageW(&msg,nullptr,WM_USER,WM_USER,PM_NOREMOVE);
    keyboard_hook=SetWindowsHookExW(WH_KEYBOARD_LL,hook,module,0);
    mouse_hook=SetWindowsHookExW(WH_MOUSE_LL,mouse,module,0);
    hook_ready=keyboard_hook&&mouse_hook;SetEvent(ready_event);
    while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
    if(keyboard_hook)UnhookWindowsHookEx(keyboard_hook);if(mouse_hook)UnhookWindowsHookEx(mouse_hook);
    keyboard_hook=nullptr;mouse_hook=nullptr;hook_ready=false;return 0;
}
bool start(){
    if(thread_handle)return hook_ready;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&run),&module))return false;
    ready_event=CreateEventW(nullptr,TRUE,FALSE,nullptr);if(!ready_event)return false;
    thread_handle=CreateThread(nullptr,0,run,nullptr,0,&thread_id);
    if(!thread_handle)return false;
    return WaitForSingleObject(ready_event,5000)==WAIT_OBJECT_0&&hook_ready;
}
void stop(){
    key_screen=Screen::hidden;
    if(thread_handle){PostThreadMessageW(thread_id,WM_QUIT,0,0);WaitForSingleObject(thread_handle,5000);CloseHandle(thread_handle);thread_handle=nullptr;}
    if(ready_event){CloseHandle(ready_event);ready_event=nullptr;}
    publish({});commands=0;
}
}
