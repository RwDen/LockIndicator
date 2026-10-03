using System.Drawing.Drawing2D;
using LockIndicator.Themes;

namespace LockIndicator.Rendering;

internal static class LockIconRenderer
{
    public static void Draw(
        Graphics graphics,
        LockKeyType key,
        RectangleF bounds,
        ThemeDefinition theme,
        float scale)
    {
        using var path = RoundedGeometry.CreateRoundedRectangle(bounds, 11f * scale);
        using var background = new SolidBrush(theme.IconBackground);
        graphics.FillPath(background, path);

        switch (key)
        {
            case LockKeyType.CapsLock:
                DrawCaps(graphics, bounds, theme, scale);
                break;
            case LockKeyType.NumLock:
                DrawNum(graphics, bounds, theme, scale);
                break;
            case LockKeyType.ScrollLock:
                DrawScroll(graphics, bounds, theme, scale);
                break;
        }
    }

    private static void DrawCaps(Graphics g, RectangleF bounds, ThemeDefinition theme, float scale)
    {
        using var font = new Font("Segoe UI", 22f * scale, FontStyle.Bold, GraphicsUnit.Pixel);
        using var brush = new SolidBrush(theme.IconForeground);
        using var format = new StringFormat
        {
            Alignment = StringAlignment.Center,
            LineAlignment = StringAlignment.Center
        };
        g.DrawString("A", font, brush, bounds, format);
    }

    private static void DrawNum(Graphics g, RectangleF bounds, ThemeDefinition theme, float scale)
    {
        using var brush = new SolidBrush(theme.IconForeground);
        var cell = 5.3f * scale;
        var gap = 3.2f * scale;
        var total = cell * 3 + gap * 2;
        var startX = bounds.X + (bounds.Width - total) / 2f;
        var startY = bounds.Y + (bounds.Height - total) / 2f;

        for (var row = 0; row < 3; row++)
        {
            for (var col = 0; col < 3; col++)
            {
                var rect = new RectangleF(
                    startX + col * (cell + gap),
                    startY + row * (cell + gap),
                    cell,
                    cell);
                using var path = RoundedGeometry.CreateRoundedRectangle(rect, 1.4f * scale);
                g.FillPath(brush, path);
            }
        }
    }

    private static void DrawScroll(Graphics g, RectangleF bounds, ThemeDefinition theme, float scale)
    {
        using var pen = new Pen(theme.IconForeground, 3.2f * scale)
        {
            StartCap = LineCap.Round,
            EndCap = LineCap.Round
        };
        using var dotBrush = new SolidBrush(theme.IconForeground);

        var left = bounds.X + 16f * scale;
        var right = bounds.Right - 12f * scale;
        var centerY = bounds.Y + bounds.Height / 2f;

        for (var i = -1; i <= 1; i++)
        {
            var y = centerY + i * 8.5f * scale;
            g.FillEllipse(dotBrush, left - 6f * scale, y - 2.4f * scale, 4.8f * scale, 4.8f * scale);
            g.DrawLine(pen, left + 3f * scale, y, right, y);
        }
    }
}
