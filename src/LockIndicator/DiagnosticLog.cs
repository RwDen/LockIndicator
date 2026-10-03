using System.Text.Json;
namespace LockIndicator;
internal static class DiagnosticLog
{
    internal static string? PathName { get; set; }
    internal static void Write(string kind,object data)
    {
        if(PathName==null)return;
        try { File.AppendAllText(PathName,JsonSerializer.Serialize(new {time=Environment.TickCount64,kind,data})+Environment.NewLine); } catch(IOException) { }
    }
}
