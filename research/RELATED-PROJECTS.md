# Related projects

Public projects on the same or similar hardware, and what they are good for here. Read on 2026-12-25; nothing of them
was run. Addresses in them are for other firmware versions. Where the licence column says "none", take facts only,
no code.

## Audi MMI 3G and 3G+

| Project | Licence | Unit | Useful for |
|---|---|---|---|
| [MMI3G-Toolkit](https://github.com/dspl1236/MMI3G-Toolkit) | MIT | 3G High, 3G+, RNS-850 | SD card modules and firmware notes: the IOC (V850), the cluster channel (`research/CLUSTER_NAV_DISPLAY.md`), per 3 addresses, engineering menu |
| [audi-MMI-tools](https://github.com/rivit98/audi-MMI-tools) | none | 3G+ | Native apps and wired Android Auto from the SD card, patches in RAM only. `docs/`: the DSP and its memory over PCI, IPC channels, vehicle data, power states |
| [MMI-3G-Plus-reloaded](https://github.com/Albatoruz/MMI-3G-Plus-reloaded) | PolyForm Noncommercial, parts under their own | 3G+ | Android Auto on the MMI, also over Bluetooth and Wi-Fi. Branch `carplay` (read on 2026-12-31): wired CarPlay in C for QNX 6.3.2 SH4 in `carplay/src`: USB role switch, usbmux, pairing, iAP2, network over USB (lwIP), AirPlay, and libavc for the DM642; how it works is in `docs/CARPLAY.md`. Picture and knob ran in one car; no sound, Siri or calls. Needs an Apple accessory identity, none included |
| [FIS-Writer-A6-A8-Q7](https://github.com/korni92/FIS-Writer-A6-A8-Q7) | GPL-3.0 | cluster | The cluster's display protocol on CAN (used in `CLUSTER.md`) |
| [audi-mmi3g-research](https://github.com/johnsonliu51/audi-mmi3g-research) | GPL-3.0 | 3G+ | Native wired CarPlay; one car showed a picture, with lag |
| [openmmi-3gplus](https://github.com/eeyrnt/openmmi-3gplus) | GPL-3.0 | 3G+ | CarPlay desk research; `docs/findings.md` compares the other projects |
| [mmi3gp-carplay](https://github.com/Ervins29/mmi3gp-carplay) | GPL-3.0 | 3G+ | CarPlay scaffold only |
| [mmi3g-wifi-sta](https://github.com/chundla/mmi3g-wifi-sta) | GPL-2.0 | 3G+ | Wi-Fi client driver for the 3G+'s Marvell 88W8688, which our unit does not have |
| [MMI3GP-LAN-Setup](https://github.com/DrGER2/MMI3GP-LAN-Setup) | none | 3G+ | USB Ethernet setup script |

## Similar units

| Project | Licence | Unit | Useful for |
|---|---|---|---|
| [bmw-cic-mmi](https://github.com/wdijahah/bmw-cic-mmi) | per directory: `cpl` and `com/c64avc` GPL-3.0, `aa` and `cpl/src/dsp` PolyForm Noncommercial | BMW CIC: QNX 6.3.2, SH4, DM642 | CarPlay and Android Auto. `com/c64avc`: an H.264 High decoder for the DM642, and pictures sent from the DSP over PCI (`shim/pcim.c`, `shim/rgbout.c`). The graphics chip is a Fujitsu Carmine, not an NV18. `cpl`'s protocol code runs in `src/cpd` (`CARPLAY.md`) |
| [bmw-cic-androidauto](https://github.com/josemalm32/bmw-cic-androidauto) | see repository | BMW CIC | What bmw-cic-mmi was forked from. Pull request 20: CarPlay through a Carlinkit dongle, black screen because the DSP's Main decoder rejects the High stream |

## Phone protocols

| Project | Licence | Useful for |
|---|---|---|
| [aasdk](https://github.com/f1xpl/aasdk) | see repository | Android Auto messages; pinned in `tools/aa_deps.sh` |
| [aa-proxy-rs](https://github.com/aa-proxy/aa-proxy-rs) | GPL-2.0 | Newer Android Auto protos, navigation status among them |
| [DiPlay](https://github.com/shihabal3amri/DiPlay) | GPL-3.0 | CarPlay receiver in Kotlin for Android head units, wired and wireless, based on [xcertplay](https://github.com/shilapi/xcertplay). Only the README was read, on 2027-01-01 |
| [node-CarPlay](https://github.com/rhysmorgan134/node-CarPlay) | MIT | The Carlinkit dongle's USB protocol |
| [CPC200-CCPA_resources](https://github.com/lvalen91/CPC200-CCPA_resources) | MIT, parts GPL-3.0 | Documentation of that dongle |
