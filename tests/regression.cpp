#include "../src/LockIndicator/settings.h"
#include "../src/LockIndicator/input.h"
#include "../src/LockIndicator/audio.h"
#include "../src/LockIndicator/tray.h"
#include <cassert>
#include <cstdio>

static int sends=0, releases=0;
static UINT response=2;
static WORD target=0;
static UINT fake(WORD vk,bool up){
    target=vk;
    if(up){++releases;return 1;}
    ++sends;
    return response;
}
void mapping(){
    keyboard::Mapper m;
    auto press=[&](DWORD vk,bool up,unsigned mask){
        KBDLLHOOKSTRUCT e{vk,0,DWORD(up?LLKHF_UP:0),0,0};
        return m.route(e,mask,fake);
    };
    for(int k:{VK_LCONTROL,VK_LMENU,VK_HANGUL,VK_HANJA,VK_CAPITAL}){
        assert(!press(k,false,3)&&!press(k,true,3));
    }
    assert(sends==0);
    assert(!press(VK_RCONTROL,false,1));
    assert(!press(VK_RCONTROL,false,3)&&!press(VK_RCONTROL,true,3));
    assert(press(VK_RMENU,false,1)&&target==VK_HANGUL);
    for(int i=0;i<30;i++)assert(press(VK_RMENU,false,0));
    assert(sends==1);
    assert(press(VK_RCONTROL,false,2)&&target==VK_HANJA);
    assert(press(VK_RMENU,true,0)&&press(VK_RCONTROL,true,0)&&sends==2);
    response=0;
    assert(!press(VK_RMENU,false,1)&&!press(VK_RMENU,true,1));
    response=1;
    assert(press(VK_RCONTROL,false,2)&&releases==1&&press(VK_RCONTROL,true,2));
    KBDLLHOOKSTRUCT injected{VK_RMENU,0,LLKHF_INJECTED,0,keyboard::marker};
    assert(!m.route(injected,3,fake)&&sends==4);
    puts("Input decisions, repeats, overlap, injected marker, full/partial failure OK");
}
void settings(){
    using namespace profile;
    Settings s=parse(L"{\"Theme\":\"midnightberry\",\"SoundEnabled\":true,\"DisplayDurationMs\":2000,\"StartWithWindows\":true,\"NumLockEnabled\":false}");
    assert(s.theme==5&&s.duration==2000&&!s.enabled[1]&&s.enabled[2]&&s.startup&&s.volume==1&&!s.hangul&&!s.hanja);
    assert(parse(L"{\"SoundEnabled\":false}").volume==0);
    assert(parse(L"{\"SoftChimeVolume\":\"Off\",\"SoundEnabled\":true}").volume==0);
    assert(parse(L"{\"SoftChimeVolume\":12,\"SoundEnabled\":true}").volume==0);
    assert(parse(L"{\"SoundEnabled\":true,").volume==0);
    assert(parse(L"{\"DisplayDurationMs\":45}").duration==1500);
    assert(parse(L"{\"soundenabled\":true}").volume==0);
    s.volume=3;s.hangul=true;s.hanja=true;s.theme=7;
    std::wstring file=L"artifacts\\roundtrip.json";
    assert(save(file,s));
    auto v=parse(readFile(file));
    assert(v.hangul&&v.hanja&&v.volume==3&&v.theme==7&&!v.enabled[1]);
    HANDLE block=CreateFileW(file.c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,0,nullptr);
    assert(block!=INVALID_HANDLE_VALUE&&!save(file,{}));
    CloseHandle(block);
    assert(parse(readFile(file)).volume==3);
    DeleteFileW(file.c_str());
    puts("Legacy migration, precedence, atomic save, parse failures OK");
}
void audio(){
    Audio a;
    assert(a.load());
    for(int on=0;on<2;++on){
        int peak=0;
        auto& low=a.data(1,on!=0);
        HANDLE h=CreateFileW(on?L"src\\LockIndicator\\Assets\\SoftChime-ON.wav":L"src\\LockIndicator\\Assets\\SoftChime-OFF.wav",GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
        DWORD n=0;
        std::vector<BYTE> original(low.size());
        assert(ReadFile(h,original.data(),DWORD(original.size()),&n,nullptr)&&n==low.size()&&original==low);
        CloseHandle(h);
        for(size_t i=44;i<low.size();i+=2){
            auto sample=[&](int v){short x;memcpy(&x,&a.data(v,on!=0)[i],2);return int(x);};
            peak=(std::max)(peak,abs(sample(1)));
            assert(sample(2)==2*sample(1)&&sample(3)==4*sample(1));
        }
        printf("PCM %d peak %d / %d / %d; original identical\n",on,peak,peak*2,peak*4);
    }
}
void render(){
    using namespace Gdiplus;
    CLSID png={0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
    Settings s;
    int count=0;
    for(int t=0;t<8;t++){
        s.theme=t;
        for(int dpi:{96,120,144,192}){
            for(int k=1;k<=3;k++){
                s.enabled={true,k>1,k>2};
                for(int state=0;state<3;++state){
                    float scale=dpi/96.f;
                    auto bmp=drawing::render(s,{state!=0,state!=0,state==1},state==0?k-1:0,scale);
                    assert(bmp&&bmp->GetWidth()==UINT(scaled((k==1?180:k==2?229:314)*scale)));
                    assert(bmp->GetHeight()==UINT(scaled(160*scale)));
                    Color p;
                    assert(bmp->GetPixel(0,0,&p)==Ok&&p.GetA()==0);
                    assert(bmp->GetPixel(bmp->GetWidth()/2,bmp->GetHeight()/2,&p)==Ok&&p.GetA()==255);
                    if(dpi==96){
                        wchar_t name[160];
                        swprintf_s(name,L"artifacts\\card-%d-%d-%d.png",t,k,state);
                        assert(bmp->Save(name,&png)==Ok);
                    }
                    ++count;
                }
            }
        }
    }
    s.enabled={false,false,false};
    assert(!drawing::render(s,{},-1,1));
    auto menuCycle=[&](){
        for(int i=0;i<50;++i){
            s.theme=i%8;
            tray::Menu m(s,96+(i%4)*24,false);
            auto sub=GetSubMenu(m.root,2);
            assert(sub&&GetMenuItemCount(sub)==9);
            MENUITEMINFOW item{};
            item.cbSize=sizeof(item);item.fMask=MIIM_BITMAP|MIIM_STATE;
            assert(GetMenuItemInfoW(sub,tray::ThemeId+s.theme,FALSE,&item)&&item.hbmpItem&&(item.fState&MFS_CHECKED));
        }
    };
    menuCycle();
    DWORD g=GetGuiResources(GetCurrentProcess(),0),u=GetGuiResources(GetCurrentProcess(),1);
    menuCycle();
    assert(g==GetGuiResources(GetCurrentProcess(),0)&&u==GetGuiResources(GetCurrentProcess(),1));
    printf("%d frames; menu 50+50 cycles GDI/USER stable %lu/%lu\n",count,g,u);
}
void menuChanges(){
    using namespace tray;
    auto selected=[](HMENU menu,UINT id){
        auto state=GetMenuState(menu,id,MF_BYCOMMAND);
        assert(state!=UINT(-1));
        return (state&MF_CHECKED)!=0;
    };
    for(UINT dpi:{96,120,144,192}){
        Settings s;
        Menu menu(s,dpi,false);
        const auto theme=GetSubMenu(menu.root,2);
        for(int i=0;i<40;i++){
            s.theme=(i*3)%8;
            s.volume=i%4;
            s.duration=1000+500*(i%3);
            s.enabled[1]=i%2==0;
            s.hangul=i%2!=0;
            s.hanja=i%3==1;
            menu.refresh(s,i%3==0);
            assert(GetSubMenu(menu.root,2)==theme);
            for(int t=0;t<8;t++){
                MENUITEMINFOW info{};
                info.cbSize=sizeof(info);
                info.fMask=MIIM_BITMAP|MIIM_CHECKMARKS;
                assert(GetMenuItemInfoW(theme,ThemeId+t,FALSE,&info));
                bool active=t==s.theme;
                assert(selected(theme,ThemeId+t)==active);
                assert(info.hbmpItem==(active?info.hbmpChecked:info.hbmpUnchecked));
                BITMAP bitmap{};
                assert(GetObject(info.hbmpItem,sizeof(bitmap),&bitmap));
                assert(bitmap.bmWidth==scaled(36*dpi/96.f)&&bitmap.bmHeight==scaled(16*dpi/96.f));
            }
            for(int j=0;j<3;j++){
                assert(selected(GetSubMenu(menu.root,3),TimeId+j)==(j==i%3));
                assert(selected(GetSubMenu(menu.root,4),KeyId+j)==s.enabled[j]);
            }
            assert(selected(GetSubMenu(menu.root,5),MapAlt)==s.hangul);
            assert(selected(GetSubMenu(menu.root,5),MapCtrl)==s.hanja);
            for(int v=0;v<4;v++)assert(selected(GetSubMenu(menu.root,6),VolumeId+v)==(s.volume==v));
            assert(selected(menu.root,Startup)==(i%3==0));
        }
    }
    puts("In-place popup selection and check bitmaps OK at 96/120/144/192 DPI");
}
int main(int argc,char** argv){
    assert(SUCCEEDED(RoInitialize(RO_INIT_SINGLETHREADED)));
    ULONG_PTR token=0;
    Gdiplus::GdiplusStartupInput input;
    assert(Gdiplus::GdiplusStartup(&token,&input,nullptr)==Gdiplus::Ok);
    menuChanges();
    if(argc!=2||strcmp(argv[1],"--menu-only")){settings();mapping();audio();render();}
    Gdiplus::GdiplusShutdown(token);
    RoUninitialize();
}
