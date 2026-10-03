using System.Drawing;
namespace LockIndicator.Themes;
internal static class ThemeCatalog
{
    private static Color C(string hex)=>ColorTranslator.FromHtml(hex);
    public static readonly ThemeDefinition CloudMint=new("CloudMint","Cloud Mint",C("#DDF4FF"),C("#7FDDF0"),C("#153C60"),C("#547B97"),C("#BFE8FF"),Color.White,C("#139FF0"),C("#728898"));
    public static readonly ThemeDefinition SunnyPudding=new("SunnyPudding","Sunny Pudding",C("#FFF0CB"),C("#F5C65A"),C("#684016"),C("#947038"),C("#FFE29A"),Color.White,C("#EFA509"),C("#958264"));
    public static readonly ThemeDefinition CherryCream=new("CherryCream","Cherry Cream",C("#FFE1EB"),C("#F59EBB"),C("#792D49"),C("#A65C76"),C("#FFC7DE"),Color.White,C("#EC467E"),C("#AC7C8F"));
    public static readonly ThemeDefinition MidnightBerry=new("MidnightBerry","Midnight Berry",C("#211B37"),C("#9A78DD"),C("#F3E9FF"),C("#C4B5E1"),C("#3B2568"),C("#211337"),C("#9870F4"),C("#A59AB9"));
    public static IReadOnlyList<ThemeDefinition> All {get;}=[CloudMint,SunnyPudding,CherryCream,MidnightBerry];
    public static ThemeDefinition Get(string? id)=>All.FirstOrDefault(t=>string.Equals(t.Id,id,StringComparison.OrdinalIgnoreCase))??CloudMint;
}
