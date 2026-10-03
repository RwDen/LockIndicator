using LockIndicator.Settings;
using LockIndicator.Themes;

namespace LockIndicator;

internal sealed class NotificationManager(OsdForm osd, AppSettings settings) : IDisposable
{
    private readonly SoftChimePlayer _sound = new();

    public void ShowChange(LockKeyType key, bool isOn)
    {
        var keys = settings.EnabledKeys();
        if (!keys.Contains(key)) return;
        osd.ShowNotification(key, isOn, ThemeCatalog.Get(settings.Theme), settings.DisplayDurationMs, keys);
        if (settings.SoundEnabled) _sound.Play(isOn);
    }

    public void ShowThemePreview()
    {
        var keys = settings.EnabledKeys();
        if (keys.Count == 0) { osd.Hide(); return; }
        osd.ShowThemePreview(ThemeCatalog.Get(settings.Theme), settings.DisplayDurationMs, keys);
    }

    public void RefreshVisible()
    {
        if (osd.Visible) ShowThemePreview();
    }

    public void Dispose() => _sound.Dispose();
}
