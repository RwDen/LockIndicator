# Minimal Lighting — concept 06

Independent vector construction based on the supplied design direction. No generated image or concept-sheet pixels are used in the shipped icon.

- LockIndicator.ico: 16, 20, 24, 32, 48, 64, 128, 256px, RGBA PNG frames.
- LockIndicator-master.svg: vector master at 256px.
- LockIndicator-{size}.svg / .png: individually generated optical sizes.
- icon-size-preview.png: native-size light/dark previews and 4x nearest-neighbor inspection.
- generate.cjs: build using Node + sharp (`npm install`, then `npm run generate` in this directory).
- preview.py: preview/ICO structural checks using Python + Pillow.

The A is a vector letterform, independent of installed fonts. Dark navy background, cyan-blue-purple ring, white A, cyan dot / blue 2x2 grid / muted magenta three-line mark. Small sizes omit glow and use pixel-aligned grid shapes. Transparent outer margins protect the circle from edge clipping.

The EXE ApplicationIcon and NotifyIcon share this same ICO. TrayIconFactory selects a frame using the primary taskbar's DPI at app launch. Restart the app after changing taskbar DPI to reselect the optical size. This change does not add an automatic DPI-change watcher.

Validation: all eight frames and alpha corners checked; native-size preview visually reviewed; Windows Release build completed. Live Windows taskbar captures at 100/125/150% were not obtained. The previews are not live tray screenshots. The new A remains identifiable in previews, while the three lower symbols are necessarily tiny at 16px. See ../../docs/ASSETS.md for asset provenance and licensing.
