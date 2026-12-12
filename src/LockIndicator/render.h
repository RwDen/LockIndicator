#pragma once
#include "model.h"
#include <gdiplus.h>

namespace drawing {
using namespace Gdiplus;
inline Color rgb(DWORD v,BYTE a=255){return Color((DWORD(a)<<24)|v);}
inline Color mix(DWORD a,DWORD b,float t){
    auto channel=[=](int n){
        int x=(a>>n)&255, y=(b>>n)&255;
        return BYTE(x+(y-x)*t);
    };
    return Color(channel(16),channel(8),channel(0));
}
inline void rounded(GraphicsPath& p,RectF r,float radius){
    const float d=radius*2, x=r.X, y=r.Y, right=r.GetRight()-d, bottom=r.GetBottom()-d;
    p.AddArc(x,y,d,d,180,90);
    p.AddArc(right,y,d,d,270,90);
    p.AddArc(right,bottom,d,d,0,90);
    p.AddArc(x,bottom,d,d,90,90);
    p.CloseFigure();
}
inline void text(Graphics& g,const wchar_t* str,float size,DWORD color,RectF box,bool bold=false){
    Font font(L"Segoe UI",size,bold?FontStyleBold:FontStyleRegular,UnitPixel);
    SolidBrush brush(rgb(color));
    StringFormat f;
    f.SetAlignment(StringAlignmentCenter);
    f.SetLineAlignment(StringAlignmentCenter);
    f.SetFormatFlags(StringFormatFlagsNoWrap);
    g.DrawString(str,-1,&font,box,&f,&brush);
}
inline void glyph(Graphics& g,int key,float x,DWORD ink){
    if(!key){text(g,L"A",27,ink,{x,33,48,48});return;}
    Pen pen(rgb(ink),2);
    pen.SetStartCap(LineCapRound);
    pen.SetEndCap(LineCapRound);
    pen.SetLineJoin(LineJoinRound);
    if(key==1){
        for(int i=0;i<4;++i)g.DrawRectangle(&pen,x+14+(i%2)*12,48.f+(i/2)*12,8.f,8.f);
    }else{
        SolidBrush dot(rgb(ink));
        for(float cy:{49.f,58.f,67.f}){
            g.FillEllipse(&dot,x+12,cy-1.5f,3.f,3.f);
            g.DrawLine(&pen,x+20,cy,x+35,cy);
        }
    }
}
inline std::unique_ptr<Bitmap> render(const Settings& s,const Locks& state,int changed,float scale){
    int count=static_cast<int>(std::count(s.enabled.begin(),s.enabled.end(),true));
    if(!count)return {};
    const auto& t=themes[s.theme];
    const bool dark=t.dark;
    float w=float((std::max)(148,27+count*85));
    auto frame=std::make_unique<Bitmap>(scaled((w+32)*scale),scaled(160*scale),PixelFormat32bppPARGB);
    if(!frame||frame->GetLastStatus()!=Ok)return {};
    Graphics g(frame.get());
    g.ScaleTransform(scale,scale);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    SolidBrush shadow(rgb(0x0F1628,3));
    for(int i=14;i>0;--i){
        GraphicsPath p;
        rounded(p,{16-i*.7f,20-i*.6f,w+i*1.4f,124+i*1.2f},24+i*.6f);
        g.FillPath(&shadow,&p);
    }
    const RectF rect(16,16,w,128);
    GraphicsPath card,inner;
    rounded(card,rect,23);
    for(int i=7;i>0;--i){
        Pen glow(rgb(t.accent,dark?12:8),i*1.5f);
        g.DrawPath(&glow,&card);
    }
    LinearGradientBrush fill(rect,mix(t.surface,0xffffff,dark?.035f:.6f),rgb(t.surface),90.f);
    Pen edge(rgb(t.border,dark?180:235),1.2f), light(rgb(0xFFFFFF,dark?30:220));
    g.FillPath(&fill,&card);
    g.DrawPath(&edge,&card);
    rounded(inner,{18,18,w-4,124},21);
    g.DrawPath(&light,&inner);
    float x=16+(w-(count-1)*85-48)/2;
    constexpr const wchar_t* labels[]={L"Caps",L"Num",L"Scroll"};
    for(int i=0;i<3;++i){
        if(!s.enabled[i])continue;
        bool on=state[i];
        if(on){
            SolidBrush halo(rgb(t.accent,dark?36:23));
            GraphicsPath hp;
            rounded(hp,{x-3,32,54,54},15);
            g.FillPath(&halo,&hp);
        }
        RectF tile(x,34,48,48);
        GraphicsPath path;
        rounded(path,tile,12);
        LinearGradientBrush face(tile,
            on?mix(t.accent,0xffffff,.2f):mix(t.surface,0xffffff,dark?.045f:.55f),
            on?rgb(t.accent):mix(t.surface,t.border,.14f),90.f);
        Pen line(on?rgb(0xffffff,155):rgb(t.border,dark?70:180));
        g.FillPath(&face,&path);
        g.DrawPath(&line,&path);
        glyph(g,i,x,on?t.ink:t.secondary);
        text(g,labels[i],13,t.primary,{x-12,87,72,21});
        if(i==changed){
            SolidBrush dot(rgb(on?t.accent:t.off));
            g.FillEllipse(&dot,x+22,111.f,4.f,4.f);
        }
        x+=85;
    }
    bool active=changed>=0&&state[changed];
    std::wstring caption=changed<0?t.name:std::wstring(keys[changed])+(active?L"  ·  ON":L"  ·  OFF");
    text(g,caption.c_str(),11,active?t.primary:t.secondary,{26,120,w-20,18},true);
    return frame;
}
} // namespace drawing
