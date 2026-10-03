using System.ComponentModel;
using LockIndicator.Native;
using LockIndicator.Rendering;
using LockIndicator.Themes;

namespace LockIndicator;

internal sealed class OsdForm : NativeWindow, IDisposable
{
    private readonly System.Windows.Forms.Timer _timer = new() { Interval = 15 };
    private Bitmap? _frame;
    private long _started;
    private int _duration;
    private bool _instant;
    public int NotificationCount { get; private set; }
    private Rectangle _bounds;
    public Rectangle Bounds => _bounds;
    public int Left => _bounds.Left;
    public int Top => _bounds.Top;
    public int Width => _bounds.Width;
    public int Height => _bounds.Height;
    public bool TopMost => true;
    public bool Visible => Handle != IntPtr.Zero && NativeMethods.IsWindowVisible(Handle);
    private Point Location { set { _bounds.Location=value; Move(); } }
    private Size Size { set { _bounds.Size=value; Move(); } }
    private void Move() { NativeMethods.SetWindowPos(Handle,new IntPtr(-1),Left,Top,Width,Height,0x10); }
    public void Hide() { _timer.Stop(); if (Handle != IntPtr.Zero) NativeMethods.ShowWindow(Handle,0); }
    public OsdForm()
    {
        _bounds=new Rectangle(0,0,314,160);
        CreateHandle(new CreateParams { Caption="Lock Indicator OSD",Style=unchecked((int)0x80000000),ExStyle=0x80000|0x8|NativeMethods.WS_EX_NOACTIVATE|NativeMethods.WS_EX_TOOLWINDOW|NativeMethods.WS_EX_TRANSPARENT,X=0,Y=0,Width=314,Height=160 });
        _timer.Tick+=(_,_)=>Animate();
    }
    protected override void WndProc(ref Message m)
    {
        if(m.Msg==NativeMethods.WM_MOUSEACTIVATE) {m.Result=(IntPtr)NativeMethods.MA_NOACTIVATE;return;}
        if(m.Msg==0x84) {m.Result=(IntPtr)(-1);return;}
        base.WndProc(ref m);
    }
    public void ShowNotification(LockKeyType key, bool isOn, ThemeDefinition theme, int totalDurationMs, IReadOnlyList<LockKeyType>? keys = null)
    {
        ShowCard(key, isOn, theme, totalDurationMs, keys ?? Enum.GetValues<LockKeyType>());
    }

    public void ShowThemePreview(ThemeDefinition theme, int totalDurationMs, IReadOnlyList<LockKeyType> keys)
    {
        ShowCard(null, null, theme, totalDurationMs, keys);
    }

    private void ShowCard(LockKeyType? key, bool? isOn, ThemeDefinition theme, int totalDurationMs, IReadOnlyList<LockKeyType> keys)
    {
        if (keys.Count == 0) { Hide(); return; }
        var foreground=NativeMethods.GetForegroundWindow();
        var screen=foreground!=IntPtr.Zero ? Screen.FromHandle(foreground) : Screen.FromPoint(Cursor.Position);
        // Read DPI from our own PerMonitorV2 HWND after moving it, never from an unaware foreground app.
        var wasVisible=Visible;
        if (Screen.FromHandle(Handle).DeviceName != screen.DeviceName)
        {
            Hide();
            Location=new Point(screen.WorkingArea.Left+20,screen.WorkingArea.Top+20);
        }
        var dpi=NativeMethods.GetDpiForWindow(Handle);
        float scale=(dpi==0?96:dpi)/96f;
        _frame?.Dispose();
        var states=KeyboardLockMonitor.ReadStates();
        if (key is LockKeyType changed && isOn is bool value) states[changed]=value;
        _frame=CardRenderer.Render(theme,states,key,scale,keys);
        Size=_frame.Size;
        var work=screen.WorkingArea;
        int margin=(int)Math.Round(8*scale); // 16 DIP transparent frame + 8 DIP = 24 DIP visible margin.
        Location=new Point(Math.Max(work.Left,work.Right-Width-margin),Math.Max(work.Top,work.Bottom-Height-margin));
        _instant=wasVisible;
        _duration=Math.Max(500,totalDurationMs);
        _started=Environment.TickCount64;
        Present(_instant?(byte)255:(byte)1);
        if(!Visible) NativeMethods.ShowWindow(Handle, 4);
        _timer.Start();
        NotificationCount++;
        DiagnosticLog.Write("notification",new {key=key.ToString(),isOn,theme=theme.Id,foreground=foreground.ToInt64(),after=NativeMethods.GetForegroundWindow().ToInt64(),dpi,bounds=Bounds.ToString(),screen=screen.DeviceName,count=NotificationCount});
    }
    private void Animate()
    {
        var elapsed=Environment.TickCount64-_started;
        if(elapsed>=_duration) {_timer.Stop();Hide();DiagnosticLog.Write("hidden",new { count=NotificationCount });return;}
        double alpha=1;
        if(!_instant&&elapsed<120) alpha=1-Math.Pow(1-elapsed/120d,3);
        else if(elapsed>_duration-200) alpha=Math.Pow((_duration-elapsed)/200d,2);
        Present((byte)Math.Clamp((int)(alpha*255),0,255));
    }
    private void Present(byte alpha)
    {
        if(_frame==null)return;
        var dc=NativeMethods.GetDC(IntPtr.Zero);
        var memory=NativeMethods.CreateCompatibleDC(dc);
        var bitmap=_frame.GetHbitmap(Color.FromArgb(0));
        var old=NativeMethods.SelectObject(memory,bitmap);
        try
        {
            var position=new NativeMethods.POINT(Left,Top);
            var origin=new NativeMethods.POINT(0,0);
            var size=new NativeMethods.SIZE(Width,Height);
            var blend=new NativeMethods.BLENDFUNCTION {Alpha=alpha,Format=1};
            if(!NativeMethods.UpdateLayeredWindow(Handle,dc,ref position,ref size,memory,ref origin,0,ref blend,2))
                throw new Win32Exception(System.Runtime.InteropServices.Marshal.GetLastWin32Error());
        }
        finally {NativeMethods.SelectObject(memory,old);NativeMethods.DeleteObject(bitmap);NativeMethods.DeleteDC(memory);NativeMethods.ReleaseDC(IntPtr.Zero,dc);}
    }
    public void Dispose() { _timer.Dispose(); _frame?.Dispose(); DestroyHandle(); }
}





