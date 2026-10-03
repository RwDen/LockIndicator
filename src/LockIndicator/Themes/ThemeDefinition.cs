using System.Drawing;

namespace LockIndicator.Themes;

internal sealed record ThemeDefinition(
    string Id,
    string DisplayName,
    Color Surface,
    Color Border,
    Color PrimaryText,
    Color SecondaryText,
    Color IconBackground,
    Color IconForeground,
    Color Accent,
    Color OffText);
