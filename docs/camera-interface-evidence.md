# Camera-side interface evidence — 2026-12-16

Target: X100VI, owner-reported firmware 1.32. No firmware acquired, modified or executed.

## Public references

- [FilmKit](https://github.com/eggricesoy/filmkit/blob/master/README.md) reports X100VI USB captures and camera-specific profile encoding. This is evidence of host-side communication, not on-camera execution.
- [X100VI PTP research](https://volodymyr.smirnov.im/writing/x100vi-skill/) reports USB RAW CONV./BACKUP RESTORE mode exposes vendor operations and uses macOS ImageCaptureCore. These observations are third-party reports, not FujiPrint hardware results. Do not write camera properties for this investigation.
- [libgphoto2 support list](https://gphoto.sourceforge.io/proj/libgphoto2/support.php) lists X100VI without capture/liveview/configuration flags. Do not infer tethered shooting support.
- [Fujihack](https://github.com/fujihack/fujihack) documents RTOS research for Fujifilm cameras; its GPL-3.0 code is not incorporated here. Compatibility with X100VI 1.32 is not established.
- [Older Fuji Wi-Fi research](https://github.com/hkr/fuji-cam-wifi-tool) demonstrates host-to-camera communication on X-T10; this does not establish camera-to-printer socket access on X100VI.

## Feasibility gates

| Capability | Evidence required | Status |
|---|---|---|
| Native execution | Manufacturer-authorized extension or verified reversible execution path for exact build | Unknown |
| JPEG access | Read-only access to selected playback JPEG from native code | Unknown |
| Wi-Fi client | Camera can join QX20 access point and open required sockets | Unknown |
| Printer protocol | Capture validated discovery/status and complete host print session | Pending |
| UI integration | Supported invocation and cancellation mechanism | Unknown |
| Recovery | Verified recovery procedure for exact build before any modification | Unknown |

Host-side PTP access is useful for diagnostics but is not a substitute for native execution. Keep the printer core independent of camera APIs. Next camera-side step: establish documented interface availability and exact build identification without writing properties or flashing. Next printer-side step: validate existing read-only probe against owned hardware. No third-party source code copied; no tests or hardware interactions performed for this documentation change.
