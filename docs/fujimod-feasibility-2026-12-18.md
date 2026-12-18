# Fujimod feasibility checkpoint — 2026-12-18

[Fujimod 0.3.0, dated December 16](https://fujimod.com/) publishes an X100VI 1.31 progress matrix. The project reports static-analysis milestones, a first emulator screen, and camera identification in service mode. It does not report successful RAM code execution, SD boot, or FujiMod running on the physical X100VI; no SD download is offered for this model. These are upstream self-reports, not FujiPrint tests. The owner's 1.32 is a different, unverified build. Do not apply 1.31 addresses or binaries to it.

## Acceptance gates for a future authorized native adapter

1. Independently identify exact camera build without modifying device state.
2. Establish a documented, authorized, reversible execution mechanism for that exact build, with recovery evidence. No flashing or experimental device writes in this project phase.
3. Establish JPEG access and Wi-Fi station/client socket capabilities; service-mode identification and an emulator screen establish neither.
4. Validate the independent QX20 host implementation against owned hardware, including discovery, status, transfer and completion.
5. Only after the above, design a camera adapter with bounded memory, timeouts, cancellation and UI integration. No native printing claim until end-to-end hardware verification.

The public [Fujifilm firmware page](https://www.fujifilm-x.com/en-us/support/download/firmware/cameras/x100vi/) still lists 1.31. The [official 1.30 feature guide](https://app.fujifilm-dsc.com/en-int/manual/x100vi/x100vi_nfg_en_s_f.pdf) documents removal of the instax print menu and connection settings. Do not assume those interfaces remain callable.

This checkpoint is documentation only. No code, firmware, or hardware was tested or modified. Continue host-side printer work independently; do not install Fujimod on the owner's camera based on this evidence.
