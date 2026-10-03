# Third-party notices

The project-authored application code, vector icon, and synthesized chimes are covered by the root MIT LICENSE. This does not relicense bundled third-party components.

## Self-contained Windows release

The Windows executable includes Microsoft .NET 10 / Windows Desktop runtime components. Preserve the accompanying notices when redistributing the release, including when distributing the EXE separately.

- `licenses/dotnet-LICENSE.txt`: Microsoft .NET Library license terms from the .NET SDK 10.0.401 Windows distribution.
- `licenses/dotnet-THIRD-PARTY-NOTICES.txt`: third-party notices from the same distribution (a broad notice set; not every listed SDK component is shipped by this application).
- `licenses/windowsdesktop-LICENSE.txt`: .NET Foundation / contributors MIT notice supplied by the Windows Desktop SDK.
- `licenses/windowsdesktop-THIRD-PARTY-NOTICES.txt`: Windows Desktop SDK third-party notices.

Official licensing explanation: https://github.com/dotnet/core/blob/main/license-information.md

Windows product/runtime packs can carry the Microsoft .NET Library license even though .NET source repositories use MIT. The application MIT license applies to project-authored portions only; third-party components remain subject to their own terms, including the distribution requirements in their accompanying license.

## Optional development tools

The icon generator uses `sharp` (Apache-2.0; https://github.com/lovell/sharp) and its installed native dependencies under their respective licenses. The preview tool uses Pillow (HPND; https://github.com/python-pillow/Pillow). Neither package nor its native dependencies is vendored or included in the EXE. Install them separately only if regenerating development assets.

Installed Windows UI fonts are used by the running app through system font APIs; no font file is bundled. The icon letterform is an original SVG path and does not depend on a font.
