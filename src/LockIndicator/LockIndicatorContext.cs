using LockIndicator.Settings;
using LockIndicator.Themes;

namespace LockIndicator;

internal sealed class LockIndicatorContext : ApplicationContext
{
    private readonly AppSettings _settings;
    private readonly OsdForm _osd;
    private readonly NotificationManager _notificationManager;
    private readonly KeyboardLockMonitor _keyboardMonitor;
    private readonly TrayManager _tray;
    private bool _disposed;
    internal OsdForm Osd => _osd;
    internal TrayManager Tray => _tray;
    internal AppSettings Settings => _settings;

    public LockIndicatorContext()
    {
        _settings = SettingsManager.Load();
        _settings.Theme = ThemeCatalog.Get(_settings.Theme).Id;

        if (_settings.StartWithWindows && !StartupManager.TrySetEnabled(true))
        {
            _settings.StartWithWindows = false;
            SettingsManager.Save(_settings);
        }

        _osd = new OsdForm();
        _notificationManager = new NotificationManager(_osd, _settings);
        _keyboardMonitor = new KeyboardLockMonitor();
        _tray = new TrayManager(_settings);

        _keyboardMonitor.StateChanged += (_, e) =>
            _notificationManager.ShowChange(e.Key, e.IsOn);

        _tray.ThemeSelected += themeId =>
        {
            _settings.Theme = ThemeCatalog.Get(themeId).Id;
            PersistAndRefreshTray();
            _notificationManager.ShowThemePreview();
        };

        _tray.DurationSelected += durationMs =>
        {
            _settings.DisplayDurationMs = durationMs;
            PersistAndRefreshTray();
        };

        _tray.KeyEnabledChanged += (key, enabled) =>
        {
            switch (key)
            {
                case LockKeyType.CapsLock:
                    _settings.CapsLockEnabled = enabled;
                    break;
                case LockKeyType.NumLock:
                    _settings.NumLockEnabled = enabled;
                    break;
                case LockKeyType.ScrollLock:
                    _settings.ScrollLockEnabled = enabled;
                    break;
            }
            PersistAndRefreshTray();
            _notificationManager.RefreshVisible();
        };

        _tray.SoundChanged += enabled =>
        {
            _settings.SoundEnabled = enabled;
            PersistAndRefreshTray();
        };

        _tray.StartupChanged += enabled =>
        {
            if (enabled)
            {
                _settings.StartWithWindows = StartupManager.TrySetEnabled(true);
            }
            else
            {
                if (StartupManager.TrySetEnabled(false)) _settings.StartWithWindows = false;
            }
            PersistAndRefreshTray();
        };
        _tray.ExitRequested += ExitThread;

        _keyboardMonitor.Start();
    }

    private void PersistAndRefreshTray()
    {
        _settings.Normalize();
        SettingsManager.Save(_settings);
        _tray.ApplySettings(_settings);
    }

    protected override void ExitThreadCore()
    {
        base.ExitThreadCore();
    }

    protected override void Dispose(bool disposing)
    {
        if (disposing && !_disposed)
        {
            _disposed = true;
            _keyboardMonitor.Dispose();
            _notificationManager.Dispose();
            _tray.Dispose();
            _osd.Dispose();
        }

        base.Dispose(disposing);
    }
}



