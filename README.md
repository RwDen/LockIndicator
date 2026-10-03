# Lock Indicator v1.2.2

**English | [한국어](README.ko.md)**

Lock Indicator is a small Windows desktop utility that briefly shows the current state of **Caps Lock, Num Lock, and Scroll Lock** when their lock state changes.

![Behavior Preview](docs/behavior-preview.png)

## Run

On Windows 10/11 x64, download and extract `LockIndicator-v1.2.2-win-x64.zip` from the Release, then run `LockIndicator.exe`.

No separate .NET installation is required. Use **Exit** from the tray menu to close the application.

The application itself only needs the EXE to run. If you redistribute the release, keep the included `LICENSE`, `THIRD-PARTY-NOTICES.md`, and `licenses` directory together with it. The project's MIT License and the licenses for the bundled .NET runtime components are separate.

To update, exit the running application first and replace the files with the newer release. A second launch exits immediately because Lock Indicator uses single-instance protection. Existing settings are preserved. If startup is enabled, the application updates the startup registration to the current EXE path when it runs.

## Features and Settings

- Shows a notification only when a lock state actually changes. General character input is not recorded.
- The OSD does not take focus, and mouse clicks pass through it to the window underneath.
- OSD placement uses the work area and DPI of the monitor containing the active window.
- ON states use filled tiles, while OFF states use lighter tiles. The dot and footer text indicate the key whose state most recently changed.
- Theme-change previews show the current key states and the selected theme name.
- Disabled keys are removed from the card layout. If all keys are disabled, neither the OSD nor the sound is shown.

| Tray item | Description |
|---|---|
| Theme | Cloud Mint / Sunny Pudding / Cherry Cream / Midnight Berry |
| Display Time | 1.0 / 1.5 / 2.0 seconds |
| Keys | Choose which lock keys to display |
| Soft Chime | Approx. 0.32 s high tone for ON / low tone for OFF; disabled by default |
| Start with Windows | Launch at sign-in for the current user |
| Exit | Close Lock Indicator |

Soft Chime plays through the default audio output device. Theme and settings changes are silent, and rapid input replaces the previous sound with the new one. There is no Test Notification menu.

Settings are stored at `%LocalAppData%\LockIndicator\settings.json`.

Windows startup is registered under `HKCU\Software\Microsoft\Windows\CurrentVersion\Run` using the value name `LockIndicator`.

Before deleting the application, disable **Start with Windows** and exit the running instance.

The tray icon selects an icon size for the taskbar DPI when the application starts. Restart Lock Indicator after changing taskbar DPI.

## Build from Source

Requirements: Windows, .NET 10 SDK, and PowerShell. Validation used SDK 10.0.401.

```powershell
./build.ps1
./publish.ps1
```

The published executable is created at `dist/win-x64/LockIndicator.exe`, and the required license files are copied to the same directory.

The v1.2.2 Release uses the following publish options:

```text
-c Release -r win-x64 --self-contained true
-p:PublishSingleFile=true
-p:EnableCompressionInSingleFile=true
-p:PublishReadyToRun=false
-p:IncludeNativeLibrariesForSelfExtract=true
-p:PublishTrimmed=false
-p:DebugType=None -p:DebugSymbols=false
-p:CopyOutputSymbolsToPublishDirectory=false
```

The v1.2.2 distribution EXE is approximately **49.4 MiB**.

At runtime, some native runtime components are extracted into the .NET bundle cache, so the EXE file size is not identical to the total disk footprint after execution.

## Repository Structure

```text
src/LockIndicator/    Application source and runtime ICO/WAV assets
design/icon/          Original icon SVG/PNG assets and regeneration tools
design/audio/         Soft Chime synthesis tool
docs/                 Architecture, theme, asset provenance and validation records
licenses/             Bundled runtime licenses and third-party notices
build.ps1             Release build script
publish.ps1           Self-contained single-file publish script
```

Asset regeneration tools are not required to build the application.

See [asset provenance](docs/ASSETS.md) and [validation notes](docs/VALIDATION.md) for details.

Optional local diagnostic logging:

```powershell
./LockIndicator.exe --diagnostic-log ./events.jsonl
```

Diagnostic logs may contain lock-key states, window handles, and monitor placement information. Review the contents before attaching a log to a public issue. Normal execution does not create a diagnostic log.

## License

Project-authored code, icons, and synthesized chimes are provided under the [MIT License](LICENSE). Bundled .NET runtime components and other third-party components remain subject to the licenses described in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

Font binaries, copyrighted character artwork, poster artwork, and reference/concept images are not included in the distributed project.
