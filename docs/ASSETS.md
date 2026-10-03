# Asset provenance — v1.2.2

The following project-authored assets are included under the root MIT LICENSE, as authorized for this public release. No downloaded stock sound, sample recording, character graphic, poster background or font binary is incorporated.

| Asset | Origin / construction | Source |
|---|---|---|
| `src/LockIndicator/Assets/SoftChime-ON.wav` | Procedurally synthesized mono PCM, 48 kHz / 16 bit, 0.32 s, 1046.50 Hz struck tone with decaying partials | `design/audio/generate.ps1` |
| `src/LockIndicator/Assets/SoftChime-OFF.wav` | Same synthesis, 783.99 Hz | `design/audio/generate.ps1` |
| `src/LockIndicator/Assets/LockIndicator.ico` | Original vector circle, gradient ring, A letterform, dot/grid/lines; eight optical sizes | `design/icon/generate.cjs`, `LockIndicator-master.svg` |
| `design/icon/*.svg`, `*.png`, `*.ico` | Exports of those original vector shapes; size preview is locally composed from the icon exports | `design/icon/generate.cjs`, `preview.py` |
| OSD graphics | Programmatic GDI+ rendering; no external raster asset | `src/LockIndicator/Rendering/` |

The icon was developed from a supplied concept direction; pixels from that concept sheet are not copied into the shipped assets. The concept sheet and other reference images are not included in this repository. The A is a hand-authored vector letterform; UI font files are not distributed.

SHA256 of the approved shipped WAV files:

```text
A22D307113F5B7213AEF67AB60790C5D362078FFC1F1F8A4901834C8962387B7  SoftChime-ON.wav
5F043DC4CC1147410A48222D9EA2B3F6280BEFE51F550ED19198DE531776E32B  SoftChime-OFF.wav
```

These hashes were checked against the original synthesis outputs. The icon generator and master SVG document its independent construction. This provenance record covers the included files, not unrelated third-party reference material.

## Regeneration (optional)

From `design/icon/`, run `npm install`, then `npm run generate`. This writes the size-specific vector/PNG files and updates the runtime ICO. Use the checked-in ICO for normal builds; the generator is not a build dependency.

For the icon contact sheet: `python -m pip install -r requirements.txt`, then `python preview.py`. The default font is supplied by Pillow. Optionally set `PREVIEW_FONT` to a locally licensed font file; no font file is copied into the app.

Run `design/audio/generate.ps1` in PowerShell to regenerate the two WAV files in that folder. Copy them to `src/LockIndicator/Assets/` only if intentionally changing/recreating the runtime assets. No regeneration is required for building v1.2.2.
