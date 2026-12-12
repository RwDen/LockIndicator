#include "settings.h"
#include "audio.h"
#include "input.h"
#include "osd.h"
#include "tray.h"

class Application {
    HWND window=nullptr;
    profile::Store store;
    Settings s;
    Overlay osd;
    Audio audio;
    tray::Icon icon;
    keyboard::Monitor monitor;
    Locks last{},pending{};
    UINT explorer=RegisterWindowMessageW(L"TaskbarCreated");
    tray::Tracking* tracking=nullptr;
    tray::Menu* openMenu=nullptr;
    bool quitting=false;
    RECT menuArea() const {return tracking?tracking->bounds():RECT{};}
    static constexpr UINT settle=2;
    void command(UINT id){
        using namespace tray;
        bool preview=false;
        if(id>=ThemeId&&id<ThemeId+8){s.theme=id-ThemeId;preview=true;}
        else if(id>=TimeId&&id<TimeId+3)s.duration=1000+(id-TimeId)*500;
        else if(id>=KeyId&&id<KeyId+3){
            auto& enabled=s.enabled[id-KeyId];
            enabled=!enabled;
            preview=osd.visible();
        }else if(id==MapAlt||id==MapCtrl){
            auto& option=id==MapAlt?s.hangul:s.hanja;
            option=!option;
            monitor.update(s);
        }else if(id>=VolumeId&&id<VolumeId+4){
            s.volume=id-VolumeId;
            audio.play(s.volume,true);
        }else if(id==Startup){
            bool enable=!s.startup;
            if(!profile::startup(enable)){
                MessageBoxW(window,L"Could not update the startup entry.",L"Lock Indicator",MB_ICONWARNING);
                return;
            }
            s.startup=enable;
        }else if(id==Exit){PostMessageW(window,WM_CLOSE,0,0);return;}
        else return;
        if(openMenu)openMenu->refresh(s,s.startup);
        if(preview)osd.show(s,snapshot(),-1,menuArea());
        if(!profile::save(store.path,s))
            MessageBoxW(window,L"Your change applies for this session. Settings could not be saved.",L"Lock Indicator",MB_ICONWARNING);
    }
    void menu(){
        if(tracking)return;
        POINT pt{};
        GetCursorPos(&pt);
        SetWindowPos(window,nullptr,pt.x,pt.y,1,1,SWP_NOACTIVATE|SWP_NOZORDER);
        SetForegroundWindow(window);
        tray::Menu items(s,GetDpiForWindow(window),s.startup);
        UINT choice=0;
        {
            tray::Tracking active(window,items.root,this,[](void* app,UINT id){
                static_cast<Application*>(app)->command(id);
            });
            openMenu=&items;
            tracking=&active;
            choice=active.run(pt);
            tracking=nullptr;
            openMenu=nullptr;
        }
        PostMessageW(window,WM_NULL,0,0);
        if(!quitting&&choice)command(choice);
    }
    void check(){
        KillTimer(window,settle);
        auto states=snapshot();
        for(int i=0;i<3;++i){
            if(!pending[i])continue;
            pending[i]=false;
            if(states[i]==last[i])continue;
            last[i]=states[i];
            if(!s.enabled[i])continue;
            osd.show(s,states,i,menuArea());
            if(s.volume)audio.play(s.volume,states[i]);
        }
    }
    LRESULT handle(UINT msg,WPARAM w,LPARAM l){
        if(msg==explorer){icon.add(window);return 0;}
        if(tracking)tracking->notify(msg,w,l);
        switch(msg){
        case tray::event:
            if(l==WM_RBUTTONUP||l==WM_CONTEXTMENU)menu();
            return 0;
        case keyboard::observed:
            if(w<3){
                bool waiting=pending[0]||pending[1]||pending[2];
                pending[w]=true;
                if(!waiting&&!SetTimer(window,settle,10,nullptr))check();
            }
            return 0;
        case WM_TIMER: if(w==settle)check();return 0;
        case WM_CLOSE:
            quitting=true;
            if(tracking)EndMenu();
            PostQuitMessage(0);
            return 0;
        case WM_ENDSESSION: if(w)monitor.stop();return 0;
        }
        return DefWindowProcW(window,msg,w,l);
    }
    static LRESULT CALLBACK procedure(HWND h,UINT msg,WPARAM w,LPARAM l){
        auto self=reinterpret_cast<Application*>(GetWindowLongPtrW(h,GWLP_USERDATA));
        return self?self->handle(msg,w,l):DefWindowProcW(h,msg,w,l);
    }
public:
    bool run(){
        s=store.load();
        WNDCLASSW wc{};
        wc.hInstance=GetModuleHandleW(nullptr);
        wc.lpszClassName=L"LockIndicator.Tray";
        wc.lpfnWndProc=procedure;
        if(!RegisterClassW(&wc))return false;
        window=CreateWindowExW(WS_EX_TOOLWINDOW,wc.lpszClassName,L"Lock Indicator",WS_POPUP,
            0,0,1,1,nullptr,nullptr,wc.hInstance,nullptr);
        if(!window)return false;
        SetWindowLongPtrW(window,GWLP_USERDATA,LONG_PTR(this));
        if(!osd.create()||!audio.load()||!icon.add(window)||!monitor.start(window,s))return false;
        last=snapshot();
        if(s.startup&&!profile::startup(true))s.startup=false;
        MSG msg{};
        while(GetMessageW(&msg,nullptr,0,0)>0){
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        monitor.stop();
        KillTimer(window,settle);
        return true;
    }
    ~Application(){
        monitor.stop();
        icon.remove();
        if(window){
            SetWindowLongPtrW(window,GWLP_USERDATA,0);
            DestroyWindow(window);
        }
    }
};

int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int){
    HANDLE mutex=CreateMutexW(nullptr,TRUE,L"Local\\LockIndicator.SingleInstance");
    if(!mutex)return 1;
    if(GetLastError()==ERROR_ALREADY_EXISTS){CloseHandle(mutex);return 0;}
    ULONG_PTR token=0;
    Gdiplus::GdiplusStartupInput input;
    HRESULT init=RoInitialize(RO_INIT_SINGLETHREADED);
    bool ok=false;
    if(SUCCEEDED(init)&&Gdiplus::GdiplusStartup(&token,&input,nullptr)==Gdiplus::Ok){
        {
            Application app;
            ok=app.run();
        }
        Gdiplus::GdiplusShutdown(token);
    }
    if(SUCCEEDED(init))RoUninitialize();
    ReleaseMutex(mutex);
    CloseHandle(mutex);
    if(!ok)MessageBoxW(nullptr,L"Unable to initialize the tray, keyboard monitor or resources.",
                       L"Lock Indicator",MB_ICONERROR);
    return ok?0:1;
}
