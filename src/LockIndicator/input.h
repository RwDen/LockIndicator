#pragma once
#include "model.h"
#include <atomic>

namespace keyboard {
constexpr UINT observed=WM_APP+2;
constexpr ULONG_PTR marker=0x4C494D50;
inline UINT send(WORD key,bool releaseOnly){
    INPUT pair[2]{};
    for(auto& e:pair){
        e.type=INPUT_KEYBOARD;
        e.ki.wVk=key;
        e.ki.dwExtraInfo=marker;
    }
    pair[1].ki.dwFlags=KEYEVENTF_KEYUP;
    return releaseOnly?SendInput(1,pair+1,sizeof(INPUT)):SendInput(2,pair,sizeof(INPUT));
}
// Snapshot pass/suppress on the first down. A complete IME tap is sent together
// so changing focus, turning off a mapping or exiting cannot prolong a normal tap.
struct Press {
    enum State{idle,pass,suppress} state=idle;
    WORD target;
    bool owedUp=false;
    using Sender=UINT(*)(WORD,bool);
    void retry(Sender emit){
        if(owedUp&&emit(target,true)==1)owedUp=false;
    }
    bool handle(bool up,bool enabled,Sender emit){
        retry(emit);
        if(up){
            bool consumed=state==suppress;
            state=idle;
            return consumed;
        }
        if(state!=idle)return state==suppress;
        state=pass;
        if(!enabled||owedUp)return false;
        UINT n=emit(target,false);
        if(!n)return false; // fail open, e.g. focus moved to a higher integrity window
        state=suppress;
        owedUp=n==1;
        retry(emit);
        return true;
    }
};
struct Mapper {
    Press alt{Press::idle,VK_HANGUL}, ctrl{Press::idle,VK_HANJA};
    bool route(const KBDLLHOOKSTRUCT& e,unsigned options,Press::Sender emit){
        if(e.dwExtraInfo==marker&&(e.flags&LLKHF_INJECTED))return false;
        bool up=(e.flags&LLKHF_UP)!=0;
        if(e.vkCode==VK_RMENU)return alt.handle(up,options&1,emit);
        if(e.vkCode==VK_RCONTROL)return ctrl.handle(up,options&2,emit);
        return false;
    }
};
class Monitor {
    HWND target=nullptr;
    HANDLE thread=nullptr,ready=nullptr;
    DWORD tid=0;
    HHOOK hook=nullptr;
    Mapper mapper;
    std::atomic<unsigned> options{0};
    inline static thread_local Monitor* current=nullptr;
    static LRESULT CALLBACK callback(int code,WPARAM w,LPARAM l){
        if(code==HC_ACTION){
            auto& event=*reinterpret_cast<const KBDLLHOOKSTRUCT*>(l);
            auto& m=*current;
            if(m.mapper.route(event,m.options.load(),send))return 1;
            for(int i=0;i<3;++i)if(event.vkCode==DWORD(lockVK[i]))PostMessageW(m.target,observed,i,0);
        }
        return CallNextHookEx(nullptr,code,w,l);
    }
    static DWORD WINAPI listen(void* arg){
        auto& m=*static_cast<Monitor*>(arg);
        current=&m;
        MSG msg{};
        PeekMessageW(&msg,nullptr,0,0,PM_NOREMOVE);
        if(GetAsyncKeyState(VK_RMENU)&0x8000)m.mapper.alt.state=Press::pass;
        if(GetAsyncKeyState(VK_RCONTROL)&0x8000)m.mapper.ctrl.state=Press::pass;
        m.hook=SetWindowsHookExW(WH_KEYBOARD_LL,callback,GetModuleHandleW(nullptr),0);
        SetEvent(m.ready);
        if(!m.hook)return 1;
        while(GetMessageW(&msg,nullptr,0,0)>0)DispatchMessageW(&msg);
        UnhookWindowsHookEx(m.hook);
        m.mapper.alt.retry(send);
        m.mapper.ctrl.retry(send);
        return 0;
    }
public:
    void update(const Settings& s){options.store((s.hangul?1:0)|(s.hanja?2:0));}
    bool start(HWND hwnd,const Settings& s){
        target=hwnd;
        update(s);
        ready=CreateEventW(nullptr,TRUE,FALSE,nullptr);
        if(ready)thread=CreateThread(nullptr,0,listen,this,0,&tid);
        return thread&&WaitForSingleObject(ready,INFINITE)==WAIT_OBJECT_0&&hook;
    }
    void stop(){
        if(thread){
            PostThreadMessageW(tid,WM_QUIT,0,0);
            WaitForSingleObject(thread,INFINITE);
            CloseHandle(thread);
            thread=nullptr;
        }
        if(ready){CloseHandle(ready);ready=nullptr;}
    }
    ~Monitor(){stop();}
};
} // namespace keyboard
