# FujiPrint
Native print from x100vi to canon SELPHY

**Experimental community research — not a working firmware modification.**

FujiPrint aims to enable native wireless photo printing from the Fujifilm X100VI to the Canon SELPHY QX20, without a phone or external bridge in the final workflow. Initial target: owner-reported camera firmware 1.32 (exact firmware image and interfaces not yet verified).

## Proposed workflow

Select a JPEG in camera playback → connect to printer Wi-Fi → establish printer session → transfer image in validated printer-requested chunks → monitor print status.

## Roadmap

- [ ] Verify camera firmware version and investigate available application, networking, JPEG and UI interfaces.
- [ ] Document QX20 discovery, session negotiation, status and image preparation requirements.
- [ ] Build a portable C protocol core with mock transport and bounded transfer handling.
- [ ] Validate on a host with synthetic or sanitized fixtures before printer testing.
- [ ] Establish a reversible and independently verified camera-side execution path.
- [ ] Test end-to-end on owned hardware with a recovery plan before releasing any installable firmware.

## Related research

- [loveletter-qx20](https://github.com/Neige-Neige/loveletter-qx20): community QX20 client; review its license before reusing code.
- [Transfer-size concern](https://github.com/Neige-Neige/loveletter-qx20/issues/1): community-reported concern about large transfers; validate all requested offsets and lengths.

## Contributors wanted

Experience with embedded C, camera firmware research, wireless printer protocols, JPEG processing or mock-based protocol testing is welcome. Open an issue with observations, references or reproducible test results. Do not post credentials, personal photos, proprietary firmware images or unredacted captures.

## Safety and status

No camera exploit, firmware patch, verified camera execution method or working print driver is provided. Do not flash your camera or send unverified commands to a printer. This is an independent project, not endorsed by Fujifilm or Canon.
