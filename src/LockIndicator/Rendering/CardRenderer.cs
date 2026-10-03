using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using LockIndicator.Themes;

namespace LockIndicator.Rendering;

internal static class CardRenderer
{
    public const int Width = 314, Height = 160;
    public static Bitmap Render(ThemeDefinition theme, IReadOnlyDictionary<LockKeyType, bool> states, LockKeyType? changed, float scale, IReadOnlyList<LockKeyType>? visibleKeys = null)
    {
        visibleKeys ??= Enum.GetValues<LockKeyType>();
        if (visibleKeys.Count == 0) throw new ArgumentException("A card requires at least one visible key.", nameof(visibleKeys));
        float cardWidth = Math.Max(148, 27 + visibleKeys.Count * 85);
        float frameWidth = cardWidth + 32;
        var bitmap = new Bitmap((int)Math.Round(frameWidth * scale), (int)Math.Round(Height * scale), PixelFormat.Format32bppPArgb);
        using var g = Graphics.FromImage(bitmap);
        g.ScaleTransform(scale, scale);
        g.SmoothingMode = SmoothingMode.AntiAlias;
        g.TextRenderingHint = System.Drawing.Text.TextRenderingHint.AntiAliasGridFit;
        bool dark = theme.Id == "MidnightBerry";
        for (int i = 14; i >= 1; i--)
        {
            using var shadow = new SolidBrush(Color.FromArgb(3, 15, 22, 40));
            using var p = RoundedGeometry.CreateRoundedRectangle(new RectangleF(16-i*.7f, 20-i*.6f, cardWidth+i*1.4f, 124+i*1.2f), 24+i*.6f);
            g.FillPath(shadow, p);
        }
        for (int i = 7; i >= 1; i--)
        {
            using var glow = new Pen(Color.FromArgb(dark ? 12 : 8, theme.Accent), i*1.5f);
            using var p = RoundedGeometry.CreateRoundedRectangle(new RectangleF(16,16,cardWidth,128), 23);
            g.DrawPath(glow,p);
        }
        using (var p = RoundedGeometry.CreateRoundedRectangle(new RectangleF(16,16,cardWidth,128),23))
        using (var fill = new LinearGradientBrush(new RectangleF(16,16,cardWidth,128), Mix(theme.Surface, Color.White, dark ? .035f : .6f), theme.Surface, 90))
        using (var border = new Pen(Color.FromArgb(dark ? 180 : 235, theme.Border),1.2f))
        { g.FillPath(fill,p); g.DrawPath(border,p); }
        using (var p = RoundedGeometry.CreateRoundedRectangle(new RectangleF(18,18,cardWidth-4,124),21))
        using (var highlight = new Pen(Color.FromArgb(dark ? 30 : 220,Color.White),1)) g.DrawPath(highlight,p);
        for(int i=0;i<visibleKeys.Count;i++)
        {
            var key=visibleKeys[i];
            bool on=states.TryGetValue(key,out var value)&&value;
            float x=16 + (cardWidth - (visibleKeys.Count-1)*85 - 48)/2 + i*85;
            var rect=new RectangleF(x,34,48,48);
            if(on)
            {
                using var halo=new SolidBrush(Color.FromArgb(dark ? 36 : 23,theme.Accent));
                using var hp=RoundedGeometry.CreateRoundedRectangle(new RectangleF(x-3,32,54,54),15);
                g.FillPath(halo,hp);
            }
            using(var p=RoundedGeometry.CreateRoundedRectangle(rect,12))
            using(var b=new LinearGradientBrush(rect,
                on ? Mix(theme.Accent,Color.White,.20f) : Mix(theme.Surface,Color.White,dark ? .045f : .55f),
                on ? theme.Accent : Mix(theme.Surface,theme.Border,.14f),90))
            using(var edge=new Pen(on ? Color.FromArgb(155,Color.White) : Color.FromArgb(dark?70:180,theme.Border),1))
            {g.FillPath(b,p);g.DrawPath(edge,p);}
            var ink=on ? (dark?Color.FromArgb(30,15,58):Color.White) : theme.SecondaryText;
            DrawGlyph(g,key,rect,ink);
            Text(g, key switch { LockKeyType.CapsLock=>"Caps",LockKeyType.NumLock=>"Num",_=>"Scroll" },13,FontStyle.Regular,theme.PrimaryText,new RectangleF(x-12,87,72,21));
            if(key==changed)
            {
                using var dot=new SolidBrush(on?theme.Accent:theme.OffText);
                g.FillEllipse(dot,x+22,111,4,4);
            }
        }
        var current=changed is LockKeyType selected && states.TryGetValue(selected,out var active)&&active;
        var caption=changed is LockKeyType changedKey ? changedKey.DisplayName()+"  ·  "+(current?"ON":"OFF") : theme.DisplayName;
        Text(g,caption,11,FontStyle.Bold,current?theme.PrimaryText:theme.SecondaryText,new RectangleF(26,120,cardWidth-20,18));
        return bitmap;
    }
    private static void DrawGlyph(Graphics g,LockKeyType key,RectangleF r,Color color)
    {
        if(key==LockKeyType.CapsLock) { Text(g,"A",27,FontStyle.Regular,color,new RectangleF(r.X,r.Y-1,r.Width,r.Height)); return; }
        using var pen=new Pen(color,2){StartCap=LineCap.Round,EndCap=LineCap.Round,LineJoin=LineJoin.Round};
        if(key==LockKeyType.NumLock)
        {
            for(int y=0;y<2;y++) for(int x=0;x<2;x++) g.DrawRectangle(pen,r.X+14+x*12,r.Y+14+y*12,8,8);
        }
        else
        {
            using var dot=new SolidBrush(color);
            for(int y=0;y<3;y++) {float cy=r.Y+15+y*9;g.FillEllipse(dot,r.X+12,cy-1.5f,3,3);g.DrawLine(pen,r.X+20,cy,r.X+35,cy);}
        }
    }
    private static void Text(Graphics g,string text,float size,FontStyle style,Color color,RectangleF rect)
    {
        using var font=new Font("Segoe UI",size,style,GraphicsUnit.Pixel);
        using var brush=new SolidBrush(color);
        using var format=new StringFormat { Alignment=StringAlignment.Center,LineAlignment=StringAlignment.Center,FormatFlags=StringFormatFlags.NoWrap };
        g.DrawString(text,font,brush,rect,format);
    }
    private static Color Mix(Color a,Color b,float t)=>Color.FromArgb((int)(a.R+(b.R-a.R)*t),(int)(a.G+(b.G-a.G)*t),(int)(a.B+(b.B-a.B)*t));
}

