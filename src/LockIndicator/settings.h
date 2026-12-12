#pragma once
#include "model.h"
#include <shlobj.h>
#include <wrl.h>
#include <windows.data.json.h>

namespace profile {
using Microsoft::WRL::ComPtr;
using Microsoft::WRL::Wrappers::HString;
using Microsoft::WRL::Wrappers::HStringReference;
using namespace ABI::Windows::Data::Json;
inline std::wstring readFile(const std::wstring& file){
    HANDLE h=CreateFileW(file.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,
                         OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(h==INVALID_HANDLE_VALUE)return {};
    DWORD size=GetFileSize(h,nullptr),n=0;
    std::vector<char> bytes(size<=65536?size:0);
    bool ok=!bytes.empty()&&ReadFile(h,bytes.data(),size,&n,nullptr)&&n==size;
    CloseHandle(h);
    if(!ok)return {};
    std::wstring str(size,0);
    int chars=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),size,str.data(),size);
    if(chars<=0)return {};
    str.resize(chars);
    if(str.front()==0xfeff)str.erase(0,1);
    return str;
}
inline Settings parse(const std::wstring& json){
    Settings s;
    if(json.empty())return s;
    ComPtr<IJsonObjectStatics> parser;
    ComPtr<IJsonObject> obj;
    if(FAILED(RoGetActivationFactory(HStringReference(RuntimeClass_Windows_Data_Json_JsonObject).Get(),IID_PPV_ARGS(&parser))))return s;
    boolean ok=false;
    if(FAILED(parser->TryParse(HStringReference(json.c_str(),UINT(json.size())).Get(),&obj,&ok))||!ok||!obj)return s;
    auto flag=[&](const wchar_t* name,bool fallback=false){
        boolean value=false;
        return SUCCEEDED(obj->GetNamedBoolean(HStringReference(name).Get(),&value))?bool(value):fallback;
    };
    HString theme;
    if(SUCCEEDED(obj->GetNamedString(HStringReference(L"Theme").Get(),theme.GetAddressOf()))&&theme.Get()){
        for(int i=0;i<8;++i)if(!_wcsicmp(theme.GetRawBuffer(nullptr),themes[i].id))s.theme=i;
    }
    double ms=0;
    if(SUCCEEDED(obj->GetNamedNumber(HStringReference(L"DisplayDurationMs").Get(),&ms))&&
       (ms==1000||ms==1500||ms==2000))s.duration=int(ms);
    s.enabled={flag(L"CapsLockEnabled",true),flag(L"NumLockEnabled",true),flag(L"ScrollLockEnabled",true)};
    s.hangul=flag(L"RightAltHangul");
    s.hanja=flag(L"RightCtrlHanja");
    s.startup=flag(L"StartWithWindows");
    HString level;
    ComPtr<IJsonValue> field;
    auto key=HStringReference(L"SoftChimeVolume");
    if(FAILED(obj->GetNamedValue(key.Get(),&field)))s.volume=flag(L"SoundEnabled")?1:0;
    else if(SUCCEEDED(field->GetString(level.GetAddressOf()))&&level.Get()){
        for(int i=0;i<4;++i)if(!_wcsicmp(level.GetRawBuffer(nullptr),volumes[i]))s.volume=i;
    }
    return s;
}
inline bool save(const std::wstring& path,const Settings& s){
    auto booleanText=[](bool v){return v?"true":"false";};
    char bytes[1024];
    int size=sprintf_s(bytes,
        "{\n  \"Theme\": \"%ls\",\n  \"DisplayDurationMs\": %d,\n  \"SoundEnabled\": %s,\n"
        "  \"StartWithWindows\": %s,\n  \"CapsLockEnabled\": %s,\n  \"NumLockEnabled\": %s,\n"
        "  \"ScrollLockEnabled\": %s,\n  \"SoftChimeVolume\": \"%ls\",\n"
        "  \"RightAltHangul\": %s,\n  \"RightCtrlHanja\": %s\n}\n",
        themes[s.theme].id,s.duration,booleanText(s.volume!=0),booleanText(s.startup),
        booleanText(s.enabled[0]),booleanText(s.enabled[1]),booleanText(s.enabled[2]),
        volumes[s.volume],booleanText(s.hangul),booleanText(s.hanja));
    if(size<=0||path.empty())return false;
    auto temp=path+L".tmp";
    HANDLE h=CreateFileW(temp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(h==INVALID_HANDLE_VALUE)return false;
    DWORD n=0;
    bool ok=WriteFile(h,bytes,DWORD(size),&n,nullptr)&&n==DWORD(size)&&FlushFileBuffers(h);
    CloseHandle(h);
    if(ok&&MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return true;
    DeleteFileW(temp.c_str());
    return false;
}
constexpr wchar_t runKey[]=L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
inline bool startup(bool enable){
    constexpr wchar_t value[]=L"LockIndicator";
    HKEY h;
    if(RegCreateKeyExW(HKEY_CURRENT_USER,runKey,0,nullptr,0,KEY_SET_VALUE,nullptr,&h,nullptr)!=ERROR_SUCCESS)return false;
    LONG result;
    if(enable){
        wchar_t exe[MAX_PATH+1]{};
        DWORD n=GetModuleFileNameW(nullptr,exe,MAX_PATH);
        std::wstring command=L"\""+std::wstring(exe)+L"\"";
        result=n&&n<MAX_PATH&&command.size()<260?
            RegSetValueExW(h,value,0,REG_SZ,reinterpret_cast<const BYTE*>(command.c_str()),DWORD((command.size()+1)*2)):ERROR_BAD_PATHNAME;
    }else result=RegDeleteValueW(h,value);
    RegCloseKey(h);
    return result==ERROR_SUCCESS||(!enable&&result==ERROR_FILE_NOT_FOUND);
}
struct Store {
    std::wstring path;
    Settings load(){
        PWSTR local=nullptr;
        if(FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData,0,nullptr,&local)))return {};
        std::wstring dir=std::wstring(local)+L"\\LockIndicator";
        CoTaskMemFree(local);
        CreateDirectoryW(dir.c_str(),nullptr);
        path=dir+L"\\settings.json";
        return parse(readFile(path));
    }
};
} // namespace profile
