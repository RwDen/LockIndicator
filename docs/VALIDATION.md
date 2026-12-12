# Validation · v1.3.0

## Release build

Windows 11 x64, MSVC 19.44, static runtime. The native EXE is 292,864 bytes (286 KiB), compared with 51,797,752 bytes in the published v1.2.2 ZIP. The Windows packages are 183,948 and 46,183,923 bytes respectively. The old ZIP was matched to its GitHub SHA-256 digest. Direct imports are Windows system libraries.

- The final EXE started silently with a v1.2.2 profile, refreshed the enabled startup value with the quoted EXE path, rejected a second instance and exited normally. The original settings hash and startup values were verified after restoration.
- [Regression suite](../tests/regression.cpp) passed migration, sound on/off, malformed JSON, failed save, mapping repeat and failure handling, PCM sample and clipping checks, 288 rendered frames, 160 menu state changes and 100 menu lifecycles. The last two groups of 50 had identical GDI and USER counts.
- [Theme sheet](themes-v1.3.png) uses the release renderer. The [menu reference](tray-v1.3.png) shows separately captured Windows popups.

## Same-PC performance comparison

Measurements from the native pre-release build and public v1.2.2 on one Windows 11 PC. These are indicative measurements. File sizes above are from the actual release.

| Metric | v1.2.2 | Native v1.3 build |
|---|---:|---:|
| Idle private working set | 47.59 MiB | 1.74 MiB |
| Idle private bytes | 50.36 MiB | 2.36 MiB |
| First response | 253.2 ms | 43.5 ms |
| First visible OSD | 279.9 ms | 77.1 ms |

Startup medians cover three warm-cache launches from process creation to message response and input idle, then the first Caps notification. Both builds handled 24/24 matched Caps and Num transitions.

## Interactive tests before packaging

The approved tray implementation was tested at 96 DPI. Consecutive theme and volume changes preserved both popup handles and positions. Four level clicks including a repeated High generated four successful playback calls, followed by one stop for Off. Keyboard selection, Esc, outside click, app switching, startup toggling, capture release and Exit passed. The OSD preserved focus and avoided the menus. Synthetic Korean IME tests exercised conversion mode and opening a Hanja candidate list.

Actual mixed-scale hardware, a clean Windows 10 installation, a new Windows sign-in, elevated applications, physical AltGr layouts and long-duration reliability were not verified. Tests at 125%, 150% and 200% used renderer and menu inputs.
