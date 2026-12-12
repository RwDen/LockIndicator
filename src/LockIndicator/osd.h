#pragma once
#include "render.h"

class Overlay {
    HWND window=nullptr;
    HDC memory=nullptr;
    HBITMAP frame=nullptr;
    HGDIOBJ previous=nullptr;
    POINT pos{};
    SIZE size{};
    ULONGLONG started=0;
    int duration=0,lastAlpha=-1;
    bool instant=false;
    static constexpr UINT_PTR animation=1;
    static LRESULT CALLBACK procedure(HWND h,UINT m,WPARAM w,LPARAM l){
        if(m==WM_MOUSEACTIVATE)return MA_NOACTIVATE;
        if(m==WM_NCHITTEST)return HTTRANSPARENT;
        if(m==WM_CLOSE){ShowWindow(h,SW_HIDE);return 0;}
        if(m==WM_TIMER&&w==animation){
            auto self=reinterpret_cast<Overlay*>(GetWindowLongPtrW(h,GWLP_USERDATA));
            if(self)self->animate();
            return 0;
        }
        return DefWindowProcW(h,m,w,l);
    }
    void release(){
        if(previous){SelectObject(memory,previous);previous=nullptr;}
        if(frame){DeleteObject(frame);frame=nullptr;}
    }
    void animate(){
        const double elapsed=double(GetTickCount64()-started);
        if(elapsed>=duration){hide();return;}
        double a=1;
        if(!instant&&elapsed<120){
            double u=1-elapsed/120;
            a=1-u*u*u;
        }else if(elapsed>duration-200){
            double u=(duration-elapsed)/200;
            a=u*u;
        }
        if(!present(BYTE(a*255)))hide();
    }
    bool present(BYTE opacity){
        if(lastAlpha==opacity)return true;
        lastAlpha=opacity;
        POINT origin{};
        BLENDFUNCTION blend{AC_SRC_OVER,0,opacity,AC_SRC_ALPHA};
        return UpdateLayeredWindow(window,nullptr,&pos,&size,memory,&origin,0,&blend,ULW_ALPHA)!=0;
    }
public:
    bool create(){
        WNDCLASSW wc{};
        wc.hInstance=GetModuleHandleW(nullptr);
        wc.lpfnWndProc=procedure;
        wc.lpszClassName=L"LockIndicator.Overlay";
        if(!RegisterClassW(&wc))return false;
        window=CreateWindowExW(WS_EX_LAYERED|WS_EX_TOPMOST|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT,
            wc.lpszClassName,L"Lock Indicator OSD",WS_POPUP,0,0,314,160,nullptr,nullptr,wc.hInstance,nullptr);
        if(!window)return false;
        SetWindowLongPtrW(window,GWLP_USERDATA,LONG_PTR(this));
        memory=CreateCompatibleDC(nullptr);
        return memory!=nullptr;
    }
    bool visible() const{return window&&IsWindowVisible(window);}
    void hide(){
        if(window){KillTimer(window,animation);ShowWindow(window,SW_HIDE);}
        release();
    }
    void show(const Settings& s,Locks states,int key=-1,RECT avoid={}){
        if(!s.enabled[0]&&!s.enabled[1]&&!s.enabled[2]){hide();return;}
        HWND foreground=GetForegroundWindow();
        POINT cursor{};
        GetCursorPos(&cursor);
        HMONITOR screen=foreground?MonitorFromWindow(foreground,MONITOR_DEFAULTTONEAREST):
                                   MonitorFromPoint(cursor,MONITOR_DEFAULTTONEAREST);
        MONITORINFO info{};
        info.cbSize=sizeof(info);
        if(!GetMonitorInfoW(screen,&info))return;
        auto work=info.rcWork;
        instant=visible();
        if(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST)!=screen){
            hide();
            SetWindowPos(window,HWND_TOPMOST,work.left+20,work.top+20,0,0,SWP_NOSIZE|SWP_NOACTIVATE);
        }
        UINT dpi=GetDpiForWindow(window);
        float scale=(dpi?dpi:96)/96.f;
        auto bmp=drawing::render(s,states,key,scale);
        if(!bmp)return;
        size={LONG(bmp->GetWidth()),LONG(bmp->GetHeight())};
        LONG margin=scaled(8*scale);
        pos={(std::max)(work.left,work.right-size.cx-margin),(std::max)(work.top,work.bottom-size.cy-margin)};
        RECT card{pos.x,pos.y,pos.x+size.cx,pos.y+size.cy},overlap{};
        if(IntersectRect(&overlap,&card,&avoid)){
            if(avoid.top-size.cy-margin>=work.top)pos.y=avoid.top-size.cy-margin;
            else if(avoid.left-size.cx-margin>=work.left)pos.x=avoid.left-size.cx-margin;
            else if(avoid.bottom+margin+size.cy<=work.bottom)pos.y=avoid.bottom+margin;
            else if(avoid.right+margin+size.cx<=work.right)pos.x=avoid.right+margin;
        }
        release();
        if(bmp->GetHBITMAP(Gdiplus::Color(0),&frame)!=Gdiplus::Ok){hide();return;}
        previous=SelectObject(memory,frame);
        started=GetTickCount64();
        duration=s.duration;
        lastAlpha=-1;
        if(!previous||!present(instant?255:1)||!SetTimer(window,animation,15,nullptr)){hide();return;}
        if(!visible())ShowWindow(window,SW_SHOWNOACTIVATE);
    }
    ~Overlay(){
        hide();
        if(window)DestroyWindow(window);
        if(memory)DeleteDC(memory);
    }
};
