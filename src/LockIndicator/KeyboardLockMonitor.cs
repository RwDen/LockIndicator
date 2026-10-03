using System.ComponentModel;
using System.Runtime.InteropServices;
using LockIndicator.Native;

namespace LockIndicator;

internal sealed class LockStateChangedEventArgs(LockKeyType key, bool isOn) : EventArgs
{
    public LockKeyType Key { get; } = key;
    public bool IsOn { get; } = isOn;
}

internal sealed class KeyboardLockMonitor : IDisposable
{
    private readonly NativeMethods.LowLevelKeyboardProc _hookProc;
    private readonly Dictionary<LockKeyType, bool> _states = new();
    private readonly Dictionary<LockKeyType, long> _pendingChecks = new();
    private readonly System.Windows.Forms.Timer _settleTimer;
    private IntPtr _hookHandle;
    private bool _disposed;

    public event EventHandler<LockStateChangedEventArgs>? StateChanged;

    public KeyboardLockMonitor()
    {
        _hookProc = HookCallback;
        _settleTimer = new System.Windows.Forms.Timer { Interval = 10 };
        _settleTimer.Tick += (_, _) => ProcessPendingChecks();
    }

    public void Start()
    {
        if (_hookHandle != IntPtr.Zero)
            return;

        SnapshotCurrentStates();

        var module = NativeMethods.GetModuleHandle(null);
        _hookHandle = NativeMethods.SetWindowsHookEx(
            NativeMethods.WH_KEYBOARD_LL,
            _hookProc,
            module,
            0);

        if (_hookHandle == IntPtr.Zero)
            throw new Win32Exception(Marshal.GetLastWin32Error(), "Unable to install keyboard hook.");
    }

    private void SnapshotCurrentStates()
    {
        _states[LockKeyType.CapsLock] = ReadToggleState(NativeMethods.VK_CAPITAL);
        _states[LockKeyType.NumLock] = ReadToggleState(NativeMethods.VK_NUMLOCK);
        _states[LockKeyType.ScrollLock] = ReadToggleState(NativeMethods.VK_SCROLL);
    }

    private IntPtr HookCallback(int nCode, IntPtr wParam, IntPtr lParam)
    {
        if (nCode >= 0 &&
            (wParam == (IntPtr)0x100 || wParam == (IntPtr)0x104 || wParam == (IntPtr)NativeMethods.WM_KEYUP || wParam == (IntPtr)NativeMethods.WM_SYSKEYUP))
        {
            var data = Marshal.PtrToStructure<NativeMethods.KbdLlHookStruct>(lParam);
            var key = data.vkCode switch
            {
                NativeMethods.VK_CAPITAL => LockKeyType.CapsLock,
                NativeMethods.VK_NUMLOCK => LockKeyType.NumLock,
                NativeMethods.VK_SCROLL => LockKeyType.ScrollLock,
                _ => (LockKeyType?)null
            };

            if (key is not null)
            {
                _pendingChecks[key.Value] = Environment.TickCount64;
                _settleTimer.Start();
            }
        }

        return NativeMethods.CallNextHookEx(_hookHandle, nCode, wParam, lParam);
    }

    private void ProcessPendingChecks()
    {
        if (_disposed)
            return;

        var now = Environment.TickCount64;
        var ready = _pendingChecks
            .Where(pair => pair.Value <= now)
            .Select(pair => pair.Key)
            .ToArray();

        foreach (var key in ready)
        {
            _pendingChecks.Remove(key);
            CheckState(key);
        }

        if (_pendingChecks.Count == 0)
            _settleTimer.Stop();
    }

    private void CheckState(LockKeyType key)
    {
        var vk = key switch
        {
            LockKeyType.CapsLock => NativeMethods.VK_CAPITAL,
            LockKeyType.NumLock => NativeMethods.VK_NUMLOCK,
            LockKeyType.ScrollLock => NativeMethods.VK_SCROLL,
            _ => throw new ArgumentOutOfRangeException(nameof(key))
        };

        var current = ReadToggleState(vk);
        if (_states.TryGetValue(key, out var previous) && previous == current)
            return;

        _states[key] = current;
        StateChanged?.Invoke(this, new LockStateChangedEventArgs(key, current));
    }

    internal static Dictionary<LockKeyType, bool> ReadStates() => new() { [LockKeyType.CapsLock] = ReadToggleState(0x14), [LockKeyType.NumLock] = ReadToggleState(0x90), [LockKeyType.ScrollLock] = ReadToggleState(0x91) };
    private static bool ReadToggleState(int vk) => (NativeMethods.GetKeyState(vk) & 0x0001) != 0;

    public void Dispose()
    {
        if (_disposed)
            return;

        _disposed = true;
        _settleTimer.Stop();
        _settleTimer.Dispose();

        if (_hookHandle != IntPtr.Zero)
        {
            NativeMethods.UnhookWindowsHookEx(_hookHandle);
            _hookHandle = IntPtr.Zero;
        }
    }
}

