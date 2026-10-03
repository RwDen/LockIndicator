using System.Runtime.InteropServices;

namespace LockIndicator;

// Keep the approved WAV samples in memory: no temporary files or Windows alert fallback.
internal sealed class SoftChimePlayer : IDisposable
{
    private GCHandle _on;
    private GCHandle _off;
    private bool _disposed;

    public SoftChimePlayer()
    {
        _on = Load("LockIndicator.Assets.SoftChime-ON.wav");
        try { _off = Load("LockIndicator.Assets.SoftChime-OFF.wav"); }
        catch { _on.Free(); throw; }
    }

    private static GCHandle Load(string name)
    {
        using var stream = typeof(SoftChimePlayer).Assembly.GetManifestResourceStream(name)
            ?? throw new InvalidOperationException($"Missing sound resource: {name}");
        using var memory = new MemoryStream();
        stream.CopyTo(memory);
        return GCHandle.Alloc(memory.ToArray(), GCHandleType.Pinned);
    }

    public void Play(bool isOn)
    {
        if (_disposed) return;
        // ASYNC | NODEFAULT | MEMORY. A new tone replaces the previous one, without queuing.
        PlaySound((isOn ? _on : _off).AddrOfPinnedObject(), IntPtr.Zero, 0x0007);
    }

    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        PlaySound(IntPtr.Zero, IntPtr.Zero, 0);
        if (_on.IsAllocated) _on.Free();
        if (_off.IsAllocated) _off.Free();
    }

    [DllImport("winmm.dll", EntryPoint = "PlaySoundW", SetLastError = true)]
    [return: MarshalAs(UnmanagedType.Bool)]
    private static extern bool PlaySound(IntPtr sound, IntPtr module, uint flags);
}
