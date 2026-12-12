#pragma once
#include <windows.h>
#include <array>
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

struct Theme {
    const wchar_t *id, *name;
    bool dark;
    // Surface, border, primary, secondary, accent, inactive dot, active glyph (RGB).
    DWORD surface, border, primary, secondary, accent, off, ink;
};
constexpr Theme themes[] = {
    {L"CloudMint", L"Cloud Mint", false, 0xDDF4FF,0x7FDDF0,0x153C60,0x547B97,0x139FF0,0x728898,0xFFFFFF},
    {L"SunnyPudding", L"Sunny Pudding", false, 0xFFF0CB,0xF5C65A,0x684016,0x947038,0xEFA509,0x958264,0xFFFFFF},
    {L"CherryCream", L"Cherry Cream", false, 0xFFE1EB,0xF59EBB,0x792D49,0xA65C76,0xEC467E,0xAC7C8F,0xFFFFFF},
    {L"LimeSorbet", L"Lime Sorbet", false, 0xE8F7D3,0xADCF78,0x345521,0x607B44,0x7DAD39,0x778B5F,0x192F0B},
    {L"SilverMist", L"Silver Mist", false, 0xE9EBEE,0xB4BAC3,0x383E47,0x535F70,0x778391,0x778395,0x0B1723},
    {L"MidnightBerry", L"Midnight Berry", true, 0x211B37,0x9A78DD,0xF3E9FF,0xC4B5E1,0x9870F4,0xA59AB9,0x1E0F3A},
    {L"OliveDusk", L"Olive Dusk", true, 0x292E20,0x879565,0xE8EDD9,0xB2BC9C,0xA8BC68,0x96A47E,0x222E10},
    {L"GlacierNight", L"Glacier Night", true, 0x142638,0x507DA5,0xDFEEFF,0xA8C8E6,0x65ADE8,0x8AA9C4,0x092642}
};
constexpr const wchar_t *volumes[]={L"Off",L"Low",L"Normal",L"High"};
constexpr const wchar_t *keys[]={L"Caps Lock",L"Num Lock",L"Scroll Lock"};
constexpr int lockVK[]={VK_CAPITAL,VK_NUMLOCK,VK_SCROLL};
using Locks=std::array<bool,3>;
struct Settings {
    int theme=0, duration=1500, volume=0;
    bool startup=false, hangul=false, hanja=false;
    Locks enabled={true,true,true};
};
inline Locks snapshot(){
    return {bool(GetKeyState(VK_CAPITAL)&1),bool(GetKeyState(VK_NUMLOCK)&1),bool(GetKeyState(VK_SCROLL)&1)};
}
inline int scaled(float x){return static_cast<int>(std::nearbyint(x));}
