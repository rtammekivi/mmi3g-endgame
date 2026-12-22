# Hardware: MMI 3G High and MMI 3G Basic

The main units behind HNav_EU_K0257_6_D1 (MU9308) and BNav_EU_K0260_1_D1 (MU9304). The values come from the two
firmwares' drivers and configuration; the High's are also checked against serial logs from a car. No BNav unit was
opened or logged, so what its firmware does not state is marked unknown.

## What differs

| | 3G High (MU9308) | 3G Basic (MU9304) |
|---|---|---|
| Screen | 800x480, 60 Hz, ARGB8888 | 400x240, 60 Hz, ARGB8888 |
| FPGA | PCI 10EE:9308, 128 MB register window | PCI 10EE:9304, 256 MB register window, with the display controller inside |
| Graphics chip | NVIDIA NV18, PCI 10DE:0187, 3D (OpenGL ES) | none: the FPGA's blitter does 2D fill, copy and blend |
| Video memory | 128 MB, on the NV18 | 8 MB, behind the FPGA |
| Display driver | `devg-nv.so` | `devg-fpga.so` |
| Media DSP | TI DM642 at 500 MHz | none |
| Audio and video decoding | on the DM642 (`io-media-nvidia`) | on the main processor (`io-media-generic`) |
| Music output | DSP mixer, `DSPOUT_TDM1_51_SAD` | FPGA sound device, `/dev/snd/pcmC0D0p` |
| Sound inputs | 1: `MicINRefBTNad` | 2: `MicINRefBTNad`, `BTHePho` |
| Hard disk | 40 GB ATA, on the FPGA's second IDE channel | none, one IDE channel |
| Speech data | hard disk, `/mnt/nav` | flash, `/mnt/efs-extended/sss` |
| Video input | ADV7180 on the NV18's I2C bus, captured by the NV18; the DM642 is its second input | ADV7180 on the FPGA's I2C bus, captured by the FPGA; one input |
| I2C controllers in the FPGA | not used by this firmware | 2, at 0x400000 and 0x490000 |
| RAM | 512 MB | unknown |
| Processor clock | 792 MHz | unknown |
| Java memory limit | 18 MB (16 MB of it long-lived objects) | 8 MB (6 MB of it long-lived objects) |

## Flash layout

Both units have 128 MB of NOR flash. Sizes are the partitions' own; the FPGA and IFS partitions run up to the next
start.

| Partition | 3G High | 3G Basic |
|---|---|---|
| ipl | 0x00000000 | 0x00000000 |
| fpga | 0x00040000 | 0x00040000 |
| fpga-emg | 0x00100000 | 0x00100000 |
| ifs-emg | 0x001C0000 | 0x001C0000 |
| ifs-root | 0x00780000, room for 48.5 MB | 0x00580000, room for 44.5 MB |
| efs-extended | 0x03800000, 22 MB | 0x03200000, 36 MB |
| efs-system | 0x04E00000, 20 MB | 0x05600000, 20 MB |
| efs-persist | 0x06200000, 29 MB | 0x06A00000, 21 MB |

## What both have

| | 3G High (MU9308) | 3G Basic (MU9304) |
|---|---|---|
| Processor | Renesas SH7785 (SH-4A) | Renesas SH7785 (SH-4A) |
| Bluetooth | CSR BlueCore on `/dev/serfpga1` | driven by an equal `PSSBSSProcess` on `/dev/serfpga1` |
| MOST bus | INIC behind the FPGA at 0x80000 | INIC behind the FPGA at 0x80000 |
| SD card slots | 2, at 0x420000 and 0x440000 | 2, at 0x420000 and 0x440000 |
| Optical drive | ATAPI on the FPGA's IDE channel at 0x60000 | ATAPI on the FPGA's IDE channel at 0x60000 |
| USB | EHCI and OHCI host | EHCI and OHCI host |
| iPod | serial, `/dev/serfpga3` | serial, `/dev/serfpga3` |
| GPS | `vdev-flexgps` on `/dev/ser2` | `vdev-flexgps` on `/dev/ser2` |
| Phone module (NAD) | reset, enable and status lines in the FPGA | reset, enable and status lines in the FPGA |
| WLAN | reset line in the FPGA | reset line in the FPGA |
| Car I/O controller (IOC) | `dev-ipc` on the FPGA at 0xB0000 | `dev-ipc` on the FPGA at 0xB0000 |

A reset line shows that the board design provides for the module, not that every unit has it fitted.

## Where the values are

- Screen and display driver: `etc/system/config/display.conf`. The High's entry that states both sizes is 800x480.
- FPGA, IDE, SD, serial ports, sound, I2C: the driver arguments in `etc/mmi3g-srv-starter.cfg`.
- Reset lines: `etc/sysregs-mmi3g-9308.cfg` and `etc/sysregs-mmi3g-9304.cfg`.
- Video input: `etc/videoctrl-Audi3G.cfg`. Music output: `mme/db/mme_data.sql`. Java heap: `lsd/lsd.sh`.
- Flash layout: `metainfo2.txt` in each update.
- FPGA windows, video memory, RAM and clock of the High, and the Basic's graphics core: `research/EMULATOR.md`.
