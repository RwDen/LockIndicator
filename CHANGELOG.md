# Changelog

## v1.3.0 · 2026-12-12

- The app keeps the tray menu and its active submenu open when selecting settings by click or Enter. Checkmarks update immediately and previews stay clear of the open menu.
- Replaced the WinForms bundle with a native Windows x64 executable. Kept the original GDI+ card, tray icon, PCM sounds and single-instance mutex.
- Added Lime Sorbet, Silver Mist, Olive Dusk and Glacier Night. Native theme menus show the surface color and a separate selection check.
- Added independent Right Alt → Hangul and Right Ctrl → Hanja mappings, both disabled by default.
- Added Off, Low, Normal and High chime levels with a replay on every non-Off selection.
- Existing v1.2.2 settings and startup preferences carry over. The EXE shrank 99.43% to 286 KiB and the Windows ZIP shrank 99.60% to 183,948 bytes. [Performance measurements](docs/VALIDATION.md).

## v1.2.2

- Single-file compression reduces the Windows x64 self-contained EXE from 110.89 MiB to approximately 49.4 MiB.
- ReadyToRun is explicitly disabled; Release debug symbols and published PDB files are excluded.
- Application behavior, OSD design, themes, icon and chime assets are unchanged from v1.2.1.
- Current-spec regression checks passed (70 checks); the compressed EXE was also exercised with real lock-key input and single-instance checks.
- Public source preparation adds MIT licensing, asset provenance and third-party notices, portable asset tooling and current build/release documentation. Copyright metadata is added to the executable; no UI or runtime logic changes are made.

## v1.2.1

- Replaced the application and tray icon with the Minimal Lighting vector design.
- Added ICO frames at 16, 20, 24, 32, 48, 64, 128 and 256 pixels.
- Tray icon frame selection uses taskbar DPI at startup. Restart the app after changing that DPI.

## v1.2.0

- Theme previews use current key states and show the theme name.
- Disabled keys are omitted from the OSD, with layout adapting to one, two or three keys.
- Removed Test Notification and tray double-click test behavior.
- Replaced the system alert beep with two short, synthesized Soft Chime tones.
- Display-time changes no longer trigger a sample notification.

## v1.1.0

- Introduced the four-theme multi-key OSD with non-activating, click-through native-window presentation.
- Improved active-monitor placement, DPI handling, key-state monitoring, settings persistence and startup registration.
