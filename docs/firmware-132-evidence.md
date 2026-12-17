# Firmware 1.32 evidence update — 2026-12-17

An independent project, [omarchy-fujifilm-recipes](https://github.com/ctl0v0/omarchy-fujifilm-recipes), reports reading C1–C7 custom slots on an X100VI running 1.32 in USB RAW CONV./BACKUP RESTORE mode. This is third-party evidence that the version exists and responds to host-side PTP, not verification of our owner's unit or native code execution. Do not run its write operations for FujiPrint.

[Fujihack's model list](https://wiki.fujihack.org/supported/) explicitly lists X100VI as using the relevant RTOS, but explicitly distinguishes this from working hack support. [Its project site](https://fujihack.org/) lists X-A2 and XF1 as hacked camera models, not X100VI. Do not transfer model-specific addresses or patches.

A [December 15 report](https://www.theverge.com/gadgets/1056214/fujifilm-warning-vibe-code-camera-software) describes Fujifilm's warning about unofficial modifications, including potential permanent damage and loss of warranty. The [official firmware page](https://www.fujifilm-x.com/global/support/download/firmware/cameras/x100vi/) still lists 1.31 and restricts reverse engineering in its download agreement.

Decision: keep native execution gate unresolved; no firmware downloads, patches, downgrades or device writes. Future read-only identification should record model and reported firmware without serial numbers or personal images. Host PTP access cannot establish native Wi-Fi client/socket availability. Continue independent printer-side work while seeking authorized extension interfaces. No code copied, no executable tests or hardware interactions performed for this note.
