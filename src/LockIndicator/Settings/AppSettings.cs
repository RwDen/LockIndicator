namespace LockIndicator.Settings;

internal sealed class AppSettings
{
    public string Theme { get; set; } = "CloudMint";
    public int DisplayDurationMs { get; set; } = 1500;
    public bool SoundEnabled { get; set; }
    public bool StartWithWindows { get; set; }
    public bool CapsLockEnabled { get; set; } = true;
    public bool NumLockEnabled { get; set; } = true;
    public bool ScrollLockEnabled { get; set; } = true;

    public IReadOnlyList<LockKeyType> EnabledKeys()
    {
        var keys = new List<LockKeyType>(3);
        if (CapsLockEnabled) keys.Add(LockKeyType.CapsLock);
        if (NumLockEnabled) keys.Add(LockKeyType.NumLock);
        if (ScrollLockEnabled) keys.Add(LockKeyType.ScrollLock);
        return keys;
    }

    public void Normalize()
    {
        if (DisplayDurationMs is not (1000 or 1500 or 2000))
            DisplayDurationMs = 1500;
    }
}

