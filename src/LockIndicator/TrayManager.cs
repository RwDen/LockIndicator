using LockIndicator.Rendering;
using LockIndicator.Settings;
using LockIndicator.Themes;

namespace LockIndicator;

internal sealed class TrayManager : IDisposable
{
    private readonly NotifyIcon _notifyIcon;
    private readonly ContextMenuStrip _menu;
    private readonly ToolStripMenuItem _themeMenu;
    private readonly ToolStripMenuItem _durationMenu;
    private readonly ToolStripMenuItem _keysMenu;
    private readonly ToolStripMenuItem _soundItem;
    private readonly ToolStripMenuItem _startupItem;
    private readonly Dictionary<string, ToolStripMenuItem> _themeItems = new();
    private readonly Dictionary<int, ToolStripMenuItem> _durationItems = new();
    private readonly Dictionary<LockKeyType, ToolStripMenuItem> _keyItems = new();
    private readonly Icon _icon;

    public event Action<string>? ThemeSelected;
    public event Action<int>? DurationSelected;
    public event Action<LockKeyType, bool>? KeyEnabledChanged;
    public event Action<bool>? SoundChanged;
    public event Action<bool>? StartupChanged;
    public event Action? ExitRequested;
    internal ContextMenuStrip Menu => _menu;

    public TrayManager(AppSettings settings)
    {
        _menu = new ContextMenuStrip();

        var header = new ToolStripMenuItem("Lock Indicator") { Enabled = false };
        _menu.Items.Add(header);
        _menu.Items.Add(new ToolStripSeparator());

        _themeMenu = new ToolStripMenuItem("Theme");
        foreach (var theme in ThemeCatalog.All)
        {
            var item = new ToolStripMenuItem(theme.DisplayName)
            {
                Tag = theme.Id,
                CheckOnClick = false
            };
            item.Click += (_, _) => ThemeSelected?.Invoke(theme.Id);
            _themeItems[theme.Id] = item;
            _themeMenu.DropDownItems.Add(item);
        }
        _menu.Items.Add(_themeMenu);

        _durationMenu = new ToolStripMenuItem("Display Time");
        AddDurationItem(1000, "1.0 sec");
        AddDurationItem(1500, "1.5 sec");
        AddDurationItem(2000, "2.0 sec");
        _menu.Items.Add(_durationMenu);

        _keysMenu = new ToolStripMenuItem("Keys");
        AddKeyItem(LockKeyType.CapsLock);
        AddKeyItem(LockKeyType.NumLock);
        AddKeyItem(LockKeyType.ScrollLock);
        _menu.Items.Add(_keysMenu);

        _soundItem = new ToolStripMenuItem("Soft Chime")
        {
            CheckOnClick = true
        };
        _soundItem.Click += (_, _) => SoundChanged?.Invoke(_soundItem.Checked);
        _menu.Items.Add(_soundItem);

        _startupItem = new ToolStripMenuItem("Start with Windows")
        {
            CheckOnClick = true
        };
        _startupItem.Click += (_, _) => StartupChanged?.Invoke(_startupItem.Checked);
        _menu.Items.Add(_startupItem);

        _menu.Items.Add(new ToolStripSeparator());

        var exit = new ToolStripMenuItem("Exit");
        exit.Click += (_, _) => ExitRequested?.Invoke();
        _menu.Items.Add(exit);

        _icon = TrayIconFactory.Create();
        _notifyIcon = new NotifyIcon
        {
            Text = "Lock Indicator",
            Icon = _icon,
            ContextMenuStrip = _menu,
            Visible = true
        };

        ApplySettings(settings);
    }

    private void AddDurationItem(int durationMs, string label)
    {
        var item = new ToolStripMenuItem(label)
        {
            Tag = durationMs,
            CheckOnClick = false
        };
        item.Click += (_, _) => DurationSelected?.Invoke(durationMs);
        _durationItems[durationMs] = item;
        _durationMenu.DropDownItems.Add(item);
    }

    private void AddKeyItem(LockKeyType key)
    {
        var item = new ToolStripMenuItem(key.DisplayName())
        {
            CheckOnClick = true
        };
        item.Click += (_, _) => KeyEnabledChanged?.Invoke(key, item.Checked);
        _keyItems[key] = item;
        _keysMenu.DropDownItems.Add(item);
    }

    public void ApplySettings(AppSettings settings)
    {
        foreach (var pair in _themeItems)
            pair.Value.Checked = string.Equals(pair.Key, settings.Theme, StringComparison.OrdinalIgnoreCase);

        foreach (var pair in _durationItems)
            pair.Value.Checked = pair.Key == settings.DisplayDurationMs;

        _keyItems[LockKeyType.CapsLock].Checked = settings.CapsLockEnabled;
        _keyItems[LockKeyType.NumLock].Checked = settings.NumLockEnabled;
        _keyItems[LockKeyType.ScrollLock].Checked = settings.ScrollLockEnabled;
        _soundItem.Checked = settings.SoundEnabled;
        _startupItem.Checked = settings.StartWithWindows;
    }

    public void Dispose()
    {
        _notifyIcon.Visible = false;
        _notifyIcon.Dispose();
        _menu.Dispose();
        _icon.Dispose();
    }
}


