# Validation — v1.2.2

The application logic and runtime assets in this public snapshot match the previously tested v1.2.2. Only licensing metadata, documentation, build/release packaging and optional development tools were prepared for publication.

## Existing runtime evidence

- Windows 11, 96 DPI; 70/70 current-spec regression checks passed.
- Tests cover silent startup, current-state theme preview, saved settings, OSD styles, foreground preservation, active work-area placement, timed hiding, selected-key layouts and rapid notification replacement.
- All four themes were rendered at 100/125/150/200% with ON/OFF states. Eight 200% outputs matched the earlier baseline byte for byte.
- The final compressed EXE was launched with a fresh bundle cache and an invalid DOTNET_ROOT path; it ran normally. This is not a test on a separate PC without any installed .NET.
- Twenty real Caps/Num/Scroll notification events preserved the foreground handle. This includes twelve rapid Caps toggles.
- A second EXE instance exited with code 0 while one instance remained running.
- Startup registration and removal were checked at the registry level; a new Windows login was not tested.
- Chime resources loaded and the playback path was exercised; audible quality was not separately assessed.
- The latest click-through coordinate check happened after the OSD had hidden, so it was not counted as a fresh live click-through success. Window-style checks passed; the implementation is unchanged.
- Real 125/150% display-setting transitions were not tested. The scale checks above refer to rendering.

## Resident-resource spot check

Working Set / Private Memory, MiB; CPU is normalized to all logical processors. GPU is the sampled busiest process GPU-engine utilization. The post-OSD sample was taken after the last OSD hid.

| Point | Working Set | Private | CPU | GPU | GDI / USER |
|---|---:|---:|---:|---:|---:|
| About 30 seconds after launch | 115.15 | 50.45 | 0.0% | 0.0% | 14 / 14 |
| After five further idle minutes | 114.86 | 50.38 | 0.0% | 0.0% | 14 / 14 |
| After 42 OSD notifications | 124.84 | 54.70 | 0.0% | 0.0% | 16 / 33 |

GDI/USER counts were also 16/33 after 21 notifications. No clear leak indication was observed in this short check; it is not a long-duration profiling claim.

Raw internal logs, personal settings backups, local machine identifiers and full-desktop screenshots are deliberately not part of the public source package.
