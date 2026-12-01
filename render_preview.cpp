#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <string>
#include <algorithm>
#include <cstdio>
#include "overlay.hpp"
bool save(const wchar_t* path){
    BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=ui::Width;info.bmiHeader.biHeight=-ui::Height;
    info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;
    void* pixels=nullptr;HDC dc=CreateCompatibleDC(nullptr);auto bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&pixels,nullptr,0);auto old=SelectObject(dc,bitmap);
    ui::paint(dc);GdiFlush();FILE* file=_wfopen(path,L"wb");bool ok=file!=nullptr;
    if(file){BITMAPFILEHEADER header{};header.bfType=0x4d42;header.bfOffBits=sizeof(header)+sizeof(info.bmiHeader);header.bfSize=header.bfOffBits+ui::Width*ui::Height*4;
        fwrite(&header,sizeof(header),1,file);fwrite(&info.bmiHeader,sizeof(info.bmiHeader),1,file);fwrite(pixels,ui::Width*ui::Height*4,1,file);fclose(file);}
    SelectObject(dc,old);DeleteObject(bitmap);DeleteDC(dc);return ok;
}
int main(){
    ui::Model m;m.screen=ui::Screen::menu;ui::publish(m);
    i18n::russian=true;ui::choice=0;if(!save(L"menu-ru-preview.bmp"))return 1;
    i18n::russian=false;ui::choice=1;if(!save(L"menu-en-preview.bmp"))return 1;
    m.screen=ui::Screen::notice;m.status=L"Could not pause the game. Stop the truck and press F8 again.";ui::publish(m);
    if(!save(L"notice-preview.bmp"))return 1;
    puts("Rendered both language previews.");return 0;
}
