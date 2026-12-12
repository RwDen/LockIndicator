#pragma once
#include "render.h"
#include <shellapi.h>

namespace tray {
constexpr UINT event=WM_APP+1;
enum Command:UINT { ThemeId=100,TimeId=200,KeyId=300,MapAlt=400,MapCtrl,VolumeId=500,Startup=600,Exit=700 };

inline HBITMAP circle(const Theme& t,UINT dpi,bool checked){
    float scale=dpi/96.f;
    int side=scaled(16*scale);
    Gdiplus::Bitmap bitmap(scaled(36*scale),side,PixelFormat32bppPARGB);
    {
        using namespace Gdiplus;
        Graphics g(&bitmap);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.ScaleTransform(scale,scale);
        // Windows 11 can merge MIIM_BITMAP and the native check gutter.
        // Reserve both slots in one bitmap, retaining MFS_CHECKED for accessibility.
        if(checked){
            COLORREF c=GetSysColor(COLOR_MENUTEXT);
            Pen tick(Color(GetRValue(c),GetGValue(c),GetBValue(c)),1.35f);
            tick.SetLineJoin(LineJoinRound);
            PointF pts[]={{3,8},{6,11},{13,4}};
            g.DrawLines(&tick,pts,3);
        }
        g.TranslateTransform(20,0);
        SolidBrush fill(drawing::rgb(t.surface));
        Pen pen(drawing::rgb(t.border),1.1f);
        g.FillEllipse(&fill,1.5f,1.5f,13.f,13.f);
        g.DrawEllipse(&pen,1.5f,1.5f,13.f,13.f);
    }
    HBITMAP handle=nullptr;
    bitmap.GetHBITMAP(Gdiplus::Color(0),&handle);
    return handle;
}
class Menu {
    HMENU swatches=nullptr;
    HBITMAP icons[8][2]{};
    HMENU times=nullptr,locks=nullptr,mapping=nullptr,sound=nullptr;
    static void check(HMENU menu,UINT id,bool enabled){
        UINT state=GetMenuState(menu,id,MF_BYCOMMAND);
        if(state!=UINT(-1)&&bool(state&MF_CHECKED)!=enabled)
            CheckMenuItem(menu,id,MF_BYCOMMAND|(enabled?MF_CHECKED:MF_UNCHECKED));
    }
    HMENU group(const wchar_t* name){
        HMENU item=CreatePopupMenu();
        if(!AppendMenuW(root,MF_POPUP,UINT_PTR(item),name)){
            if(item)DestroyMenu(item);
            return nullptr;
        }
        return item;
    }
    static void entry(HMENU menu,UINT id,const wchar_t* title,bool checked){
        AppendMenuW(menu,MF_STRING|(checked?MF_CHECKED:0),id,title);
    }
public:
    HMENU root=CreatePopupMenu();
    Menu(const Settings& s,UINT dpi,bool registered){
        AppendMenuW(root,MF_DISABLED|MF_GRAYED,0,L"Lock Indicator");
        AppendMenuW(root,MF_SEPARATOR,0,nullptr);
        swatches=group(L"Theme");
        MENUINFO style{};
        style.cbSize=sizeof(style);
        style.fMask=MIM_STYLE;
        style.dwStyle=MNS_CHECKORBMP;
        SetMenuInfo(swatches,&style);
        for(int i=0;i<8;++i){
            if(i==5)AppendMenuW(swatches,MF_SEPARATOR,0,nullptr);
            entry(swatches,ThemeId+i,themes[i].name,s.theme==i);
            MENUITEMINFOW info{};
            info.cbSize=sizeof(info);
            info.fMask=MIIM_BITMAP|MIIM_CHECKMARKS;
            icons[i][0]=circle(themes[i],dpi,false);
            icons[i][1]=circle(themes[i],dpi,true);
            info.hbmpItem=icons[i][s.theme==i];
            info.hbmpChecked=icons[i][1];
            info.hbmpUnchecked=icons[i][0];
            SetMenuItemInfoW(swatches,ThemeId+i,FALSE,&info);
        }
        times=group(L"Display Time");
        entry(times,TimeId,L"1.0 sec",s.duration==1000);
        entry(times,TimeId+1,L"1.5 sec",s.duration==1500);
        entry(times,TimeId+2,L"2.0 sec",s.duration==2000);
        locks=group(L"Keys");
        for(int i=0;i<3;++i)entry(locks,KeyId+i,keys[i],s.enabled[i]);
        mapping=group(L"Key Mapping");
        entry(mapping,MapAlt,L"Right Alt → Hangul",s.hangul);
        entry(mapping,MapCtrl,L"Right Ctrl → Hanja",s.hanja);
        sound=group(L"Soft Chime");
        for(int i=0;i<4;++i)entry(sound,VolumeId+i,volumes[i],s.volume==i);
        entry(root,Startup,L"Start with Windows",registered);
        AppendMenuW(root,MF_SEPARATOR,0,nullptr);
        entry(root,Exit,L"Exit",false);
    }
    void refresh(const Settings& s,bool registered){
        for(int i=0;i<8;++i){
            if(bool(GetMenuState(swatches,ThemeId+i,MF_BYCOMMAND)&MF_CHECKED)==(s.theme==i))continue;
            MENUITEMINFOW info{};
            info.cbSize=sizeof(info);
            info.fMask=MIIM_BITMAP;
            info.hbmpItem=icons[i][s.theme==i];
            SetMenuItemInfoW(swatches,ThemeId+i,FALSE,&info);
            check(swatches,ThemeId+i,s.theme==i);
        }
        for(int i=0;i<3;++i){
            check(times,TimeId+i,s.duration==1000+500*i);
            check(locks,KeyId+i,s.enabled[i]);
        }
        check(mapping,MapAlt,s.hangul);
        check(mapping,MapCtrl,s.hanja);
        for(int i=0;i<4;++i)check(sound,VolumeId+i,s.volume==i);
        check(root,Startup,registered);
    }
    ~Menu(){
        if(root)DestroyMenu(root);
        for(auto& pair:icons)for(auto icon:pair)if(icon)DeleteObject(icon);
    }
};
// Only the UI thread's native popup loop is filtered. Let Windows handle
// navigation, dismissal, pointer tracking, capture and the Exit command.
class Tracking {
    inline static thread_local Tracking* current=nullptr;
    HHOOK filter=nullptr;
    HMENU root,child=nullptr;
    UINT selected=0;
    HWND owner;
    bool applying=false;
    void (*apply)(void*,UINT);
    void* context;
    static bool option(UINT id){
        return (id>=ThemeId&&id<ThemeId+8)||(id>=TimeId&&id<TimeId+3)||
            (id>=KeyId&&id<KeyId+3)||id==MapAlt||id==MapCtrl||
            (id>=VolumeId&&id<VolumeId+4)||id==Startup;
    }
    static HWND popup(HMENU menu){
        RECT item{};
        if(!menu||!GetMenuItemRect(nullptr,menu,0,&item))return nullptr;
        HWND h=WindowFromPoint({item.left+3,item.top+3});
        wchar_t cls[32]{};
        if(GetWindowThreadProcessId(h,nullptr)!=GetCurrentThreadId()||
           !GetClassNameW(h,cls,32)||wcscmp(cls,L"#32768"))return nullptr;
        return h;
    }
    UINT at(POINT p)const{
        for(auto menu:{child,root}){
            if(!menu)continue;
            int i=MenuItemFromPoint(nullptr,menu,p);
            if(i>=0)return GetMenuItemID(menu,i);
        }
        return 0;
    }
    bool consume(const MSG& msg){
        if(applying)return false;
        UINT id=0;
        // Consume the matching press too. Leaving the menu loop in drag mode
        // after an intercepted release blocks native Esc and arrow navigation.
        if(msg.message==WM_LBUTTONDOWN||msg.message==WM_RBUTTONDOWN||
           msg.message==WM_LBUTTONDBLCLK||msg.message==WM_RBUTTONDBLCLK)
            return option(at(msg.pt));
        if(msg.message==WM_LBUTTONUP||msg.message==WM_RBUTTONUP){
            id=at(msg.pt);
        }else if(msg.message==WM_KEYDOWN&&msg.wParam==VK_RETURN){
            id=selected;
            if(option(id)&&(msg.lParam&(1LL<<30)))return true;
        }
        if(!option(id))return false;
        applying=true;
        apply(context,id);
        for(auto menu:{root,child})if(auto h=popup(menu))
            RedrawWindow(h,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW);
        applying=false;
        return true;
    }
    static LRESULT CALLBACK filterMessage(int code,WPARAM w,LPARAM l){
        if(code==MSGF_MENU&&current&&current->consume(*reinterpret_cast<MSG*>(l)))return 1;
        return CallNextHookEx(nullptr,code,w,l);
    }
public:
    Tracking(HWND h,HMENU menu,void* data,void (*fn)(void*,UINT)):
        root(menu),owner(h),apply(fn),context(data){
        current=this;
        filter=SetWindowsHookExW(WH_MSGFILTER,filterMessage,nullptr,GetCurrentThreadId());
    }
    Tracking(const Tracking&)=delete;
    ~Tracking(){
        if(filter)UnhookWindowsHookEx(filter);
        current=nullptr;
    }
    void notify(UINT msg,WPARAM w,LPARAM l){
        if(msg==WM_INITMENUPOPUP&&HMENU(w)!=root)child=HMENU(w);
        if(msg==WM_UNINITMENUPOPUP&&child==HMENU(w))child=nullptr;
        if(msg==WM_MENUSELECT)
            selected=(!l||(HIWORD(w)&(MF_POPUP|MF_SEPARATOR|MF_GRAYED|MF_DISABLED)))?0:LOWORD(w);
    }
    RECT bounds()const{
        RECT area{};
        for(auto menu:{root,child}){
            RECT r{};
            if(auto h=popup(menu);h&&GetWindowRect(h,&r))UnionRect(&area,&area,&r);
        }
        return area;
    }
    UINT run(POINT pt){
        return TrackPopupMenuEx(root,TPM_RETURNCMD|TPM_RIGHTBUTTON|TPM_LEFTALIGN,pt.x,pt.y,owner,nullptr);
    }
};
class Icon {
    NOTIFYICONDATAW ni{};
public:
    bool add(HWND window){
        if(!ni.hIcon){
            ni.cbSize=sizeof(ni);
            ni.hWnd=window;
            ni.uID=1;
            ni.uFlags=NIF_ICON|NIF_MESSAGE|NIF_TIP;
            ni.uCallbackMessage=event;
            wcscpy_s(ni.szTip,L"Lock Indicator");
            UINT dpi=GetDpiForWindow(FindWindowW(L"Shell_TrayWnd",nullptr));
            int px=GetSystemMetricsForDpi(SM_CXSMICON,dpi?dpi:96);
            ni.hIcon=static_cast<HICON>(LoadImageW(GetModuleHandleW(nullptr),MAKEINTRESOURCEW(101),
                IMAGE_ICON,px,px,LR_DEFAULTCOLOR));
        }
        return ni.hIcon&&Shell_NotifyIconW(NIM_ADD,&ni);
    }
    ~Icon(){remove();}
    void remove(){
        if(ni.hIcon){Shell_NotifyIconW(NIM_DELETE,&ni);DestroyIcon(ni.hIcon);ni.hIcon=nullptr;}
    }
};
} // namespace tray
