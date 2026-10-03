namespace LockIndicator;

internal enum LockKeyType
{
    CapsLock,
    NumLock,
    ScrollLock
}

internal static class LockKeyTypeExtensions
{
    public static string DisplayName(this LockKeyType key) => key switch
    {
        LockKeyType.CapsLock => "Caps Lock",
        LockKeyType.NumLock => "Num Lock",
        LockKeyType.ScrollLock => "Scroll Lock",
        _ => key.ToString()
    };
}
