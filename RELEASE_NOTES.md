# Lock Indicator v1.2.2

**English | [한국어](RELEASE_NOTES.ko.md)**

Lock Indicator is a Caps Lock / Num Lock / Scroll Lock state indicator for Windows 10/11 x64.

- Single-file compression reduced the self-contained EXE from approximately **111 MiB to 49.4 MiB**, a reduction of about **55.5%**.
- Existing functionality and UI are preserved: four themes, per-key display selection, short ON/OFF Soft Chime, Windows startup, and single-instance protection.
- No separate .NET installation is required.
- The public source package includes the MIT License, provenance records for project-authored assets, and third-party license notices.

## Downloads

- `LockIndicator-v1.2.2-win-x64.zip`: ready-to-run Windows x64 build with redistribution license notices.
- `LockIndicator-v1.2.2-source.zip`: buildable public source package.
- `SHA256SUMS.txt`: SHA-256 checksums for both ZIP files and the EXE.

Extract the ZIP and run `LockIndicator.exe`.

Before updating, exit the currently running application using **Exit** from the tray menu. Existing settings are preserved.

When redistributing the release, keep `LICENSE`, `THIRD-PARTY-NOTICES.md`, and the `licenses` directory together with it. The repository's MIT License does not relicense bundled third-party runtime components.

## Validation Scope

v1.2.2 passed **70 current-spec regression checks**, and the final compressed EXE was also exercised as a real application build.

A short resident-resource spot check did not show a clear leak indication. Limitations involving real mixed-DPI transitions, startup behavior in a new Windows login session, and subjective audio verification are documented in `docs/VALIDATION.md`.
