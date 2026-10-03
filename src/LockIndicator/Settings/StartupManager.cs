using Microsoft.Win32;

namespace LockIndicator.Settings;

internal static class StartupManager
{
    private const string RunKeyPath = @"Software\Microsoft\Windows\CurrentVersion\Run";
    private const string ValueName = "LockIndicator";

    public static bool TrySetEnabled(bool enabled)
    {
        try
        {
            using var key = Registry.CurrentUser.OpenSubKey(RunKeyPath, writable: true)
                ?? Registry.CurrentUser.CreateSubKey(RunKeyPath, writable: true);

            if (enabled)
            {
                var exe = ResolveExecutablePath();
                key.SetValue(ValueName, $"\"{exe}\"");
            }
            else
            {
                key.DeleteValue(ValueName, throwOnMissingValue: false);
            }

            return true;
        }
        catch
        {
            return false;
        }
    }

    private static string ResolveExecutablePath()
    {
        if (Environment.ProcessPath is string process && !string.Equals(Path.GetFileName(process), "dotnet.exe", StringComparison.OrdinalIgnoreCase)) return process;
        var appHost = Path.Combine(AppContext.BaseDirectory, "LockIndicator.exe");
        return File.Exists(appHost)
            ? appHost
            : Environment.ProcessPath ?? appHost;
    }
}

