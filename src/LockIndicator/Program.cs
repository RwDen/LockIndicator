using System.Threading;

namespace LockIndicator;

internal static class Program
{
    private const string MutexName = @"Local\LockIndicator.SingleInstance";

    [STAThread]
    private static void Main(string[] args)
    {
        if (args.Length == 2 && args[0] == "--diagnostic-log") DiagnosticLog.PathName = Path.GetFullPath(args[1]);
        using var mutex = new Mutex(initiallyOwned: true, MutexName, out var createdNew);
        if (!createdNew)
            return;

        Application.SetHighDpiMode(HighDpiMode.PerMonitorV2);
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);

        try
        {
            using var context = new LockIndicatorContext();
            Application.Run(context);
        }
        catch (Exception ex)
        {
            MessageBox.Show(
                $"Lock Indicator could not start.\n\n{ex.Message}",
                "Lock Indicator",
                MessageBoxButtons.OK,
                MessageBoxIcon.Error);
        }
    }
}

