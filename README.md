# Lock Indicator v1.3.0

English · [한국어](README.ko.md)

See Caps Lock, Num Lock and Scroll Lock changes in the bottom right of the active monitor on Windows 10/11 x64. The overlay lets clicks through and leaves keyboard focus in your app. It does not record typed text.

![Eight themes rendered with identical lock states](docs/themes-v1.3.png)

**[Download Windows x64](https://github.com/RwDen/LockIndicator/releases/download/v1.3.0/LockIndicator-v1.3.0-win-x64.zip)** · [Release notes](RELEASE_NOTES.md) · [Rw Den](https://rw-den.vercel.app/#project)

The native C++ / Win32 EXE is 286 KiB, down 99.43% from v1.2.2. The 183,948-byte ZIP is 99.60% smaller. [See memory and startup measurements](docs/VALIDATION.md).

## Run or upgrade

Extract the Windows ZIP to its own folder. Choose Exit in the old tray menu, then run LockIndicator.exe. No separate .NET or VC++ runtime installation is required. Only one instance can run in a session. Startup is silent. Right-click the tray icon for settings or Exit. Select options repeatedly with clicks or Enter. Esc goes back one level. Click outside to close.

Settings are stored in `%LOCALAPPDATA%\LockIndicator\settings.json`. v1.2.2 settings carry over automatically. Chimes on becomes Low and off stays Off. When startup is enabled the app registers the path you run. Use a permanent folder. [Quick guide](docs/README.txt)

## Tray settings

![Native Windows menus, captured separately](docs/tray-v1.3.png)

- **Theme** previews the selected palette with live lock states. Filled tiles are on. A dot and caption identify the last change.
- **Display Time** offers 1.0, 1.5 (default) or 2.0 seconds. **Keys** removes hidden keys from the card. Disable all three to silence lock notifications.
- **Key Mapping** replaces Right Alt with Hangul and Right Ctrl with Hanja independently. Both default to off. Enabled keys no longer act as modifiers. Native Hangul and Hanja events pass through. Behavior depends on your keyboard layout, Korean IME and target application privileges.
- **Soft Chime** offers Off, Low (original), Normal and High. Selecting a level plays one ON sample, even on reselection. Off stops playback. System volume is unchanged.
- **Start with Windows** toggles automatic startup for the current user. Restart after changing taskbar scaling to refresh the tray icon size.

## Build

Use PowerShell with Visual Studio 2022 Desktop development with C++, MSVC x64 and the Windows SDK. See [Build instructions](docs/BUILD.md).

```powershell
./build.ps1
./build.ps1 -Test
./publish.ps1 -UseBuiltExe
```

Find the executable and ZIP under `dist/LockIndicator-v1.3.0-win-x64` and its parent. Packaging is local only.

[Changes](CHANGELOG.md) · [Architecture](docs/ARCHITECTURE.md) · [Assets](docs/ASSETS.md) · [Validation](docs/VALIDATION.md)

The code, icon and sounds authored for this project use the [MIT License](LICENSE). Keep the [third-party notices](THIRD-PARTY-NOTICES.md) with redistributions.
