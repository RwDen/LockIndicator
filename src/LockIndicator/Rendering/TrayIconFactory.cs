using System.Reflection;
using System.Runtime.InteropServices;

namespace LockIndicator.Rendering;

internal static class TrayIconFactory
{
    public static Icon Create()
    {
        // Use the taskbar's actual DPI to select the native 16/20/24px ICO frame.
        var taskbar = FindWindow("Shell_TrayWnd", null);
        var dpi = taskbar != IntPtr.Zero ? GetDpiForWindow(taskbar) : GetDpiForSystem();
        var size = Math.Max(16, GetSystemMetricsForDpi(49 /* SM_CXSMICON */, dpi == 0 ? 96u : dpi));
        using var stream = Assembly.GetExecutingAssembly().GetManifestResourceStream("LockIndicator.Assets.LockIndicator.ico")
            ?? throw new InvalidOperationException("The application icon resource is missing.");
        using var icon = new Icon(stream, new Size(size, size));
        return (Icon)icon.Clone();
    }

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    private static extern IntPtr FindWindow(string className, string? windowName);
    [DllImport("user32.dll")]
    private static extern uint GetDpiForWindow(IntPtr hwnd);
    [DllImport("user32.dll")]
    private static extern uint GetDpiForSystem();
    [DllImport("user32.dll")]
    private static extern int GetSystemMetricsForDpi(int index, uint dpi);
}
