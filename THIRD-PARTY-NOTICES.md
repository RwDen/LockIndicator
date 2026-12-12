# Third-party notices

The project-authored application code, vector icon, and synthesized chimes are covered by the root MIT LICENSE. This does not relicense bundled third-party components.

## Windows x64 release

The executable embeds the project's icon and two PCM sounds. It is compiled with Visual C++ using the static release runtime (/MT). Microsoft runtime code remains subject to the applicable Visual Studio license terms. See the [Visual Studio 2022 distribution list](https://learn.microsoft.com/visualstudio/releases/2022/redistribution). No separate VC redistributable installer, Windows SDK files or .NET runtime are included.

GDI+, WinMM, Windows Runtime JSON and other Windows APIs are supplied by the operating system. Keep this notice and LICENSE with the distribution archive.

## Optional development tools

The icon generator uses `sharp` (Apache-2.0; https://github.com/lovell/sharp) and its installed native dependencies under their respective licenses. The preview tool uses Pillow (HPND; https://github.com/python-pillow/Pillow). Neither package nor its native dependencies is vendored or included in the EXE. Install them separately only if regenerating development assets.

Installed Windows UI fonts are used by the running app through system font APIs; no font file is bundled. The icon letterform is an original SVG path and does not depend on a font.
