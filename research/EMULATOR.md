# Emulator

`emu/` is a QEMU machine for the 3G High (`-M mmi3g`): the SH7785 with its on-chip devices, and in time the board's
chips as models of their registers and wire protocols, so the firmware runs unchanged. `emu/run.sh [ifs]` boots an
IFS (default: the built card's `ifs-root.ifs`, else the stock one) with the console on SCIF1 at stdio; Ctrl-A x quits.
The NOR flash is `out/emu/flash.bin`, which `emu/mkflash.py` builds from the stock partitions on first run; it keeps
what the firmware writes to it, so delete it for a fresh unit.
The package is `.#qemu-mmi3g`: nixpkgs' QEMU (sh4 only) with `emu/qemu/mmi3g.patch` and the files under `emu/qemu/`.

It boots to the boot script's `fesh -i` shell, and srv-starter brings up pci-sh7785, devf-generic with the efs
partitions, io-net, devg-NVMEM and the Java HMI, which gets as far as its storage (`DSIStorageProvider` throws a
NullPointerException: no persistence yet).

A serial log from the car (`out/a2dp/serial-card1096-*.log` in the main checkout, not in git) shows the same boot on
real hardware and is the reference for what each step should print.

## The board

- RAM: 512 MB of DDR at 0x40000000; 0x48000000-0x4fffffff also shows at 0x08000000, where the IFS loads. The IPL
  hands startup 128 MB @0x08000000, 128 MB @0x40000000 and 256 MB @0x50000000, the last 31 MB of which `-n31M`
  keeps as NVRAM (0x5e100000), the same lines and total (504365056) as the car.
- Startup sets PASCR.SE, 32-bit physical addressing: TLB entries keep all 32 bits of the PPN. P1/P2 still drop the
  top 3 bits instead of going through the PMB the IPL set up.
- Flash: 128 MB at 0, a CFI AMD-command-set part with 256 KB sectors and a 16-bit command interface, which is how
  devf-generic ends up driving it (16-bit program cycles at 0xaaa/0x554; the car has two interleaved x16
  chips). As on the car, devf-generic mounts the efs partitions read-only (`-R`) and MMI3GApplication runs
  `mount_efs_rw.sh` (`mount -u`) to make efs-persist and efs-extended writable. The efs partitions use 256 KB units. efs-persist is the factory image the
  update package carries outside metainfo (`0257_6 - 5th/3/MU9308/efs-persist`, `fw/efs-persist.efs`):
  `/HBpersistence` with the `Splashscreen.png` link layermanager draws. Erased efs-extended gets an empty filesystem
  from mkefs, as `checkPersistence` would otherwise format it with a `flashctl` the IFS lacks.
- PCI: the SH7785 PCIC with config access through PAR/PDR (master abort in the status register) and the local
  windows 0xfd000000 (PCIMBR0), 0xc0000000 (PCIMBR2, 512 MB) and I/O at 0xfe200000. pci-sh7785 uses the 32-bit map,
  so devices sit at PCI 0xc0000000.
- PCI devices as on the car: FPGA in slot 0, the NV18 graphics chip (10DE:0187: 16 MB registers, 128 MB VRAM
  prefetchable) in 1, the Philips ISP1561 USB host (two OHCI 1131:1561, one EHCI 1131:1562: QEMU's controllers
  with the car's IDs; their BARs are QEMU's sizes, 256 bytes and 4 KB, the other way round from the car) in 2, the
  TI DM642 DSP (104C:9065) in 4.
- DM642, the media DSP behind io-media-nvidia (`/dev/nvdsprm0` is devg-NVTS, its driver; the NV18's own media
  engine at BAR0 +0x200000 is only initialised by NVRM). The PCI interface as in TI's C6000 PCI guide: BAR0 a 4 MB
  window into DSP memory paged by DSPP (bits 31-22 of the DSP address), BAR1 the DSP's 8 MB register space at
  0x01800000 with the host registers HSR (+0x41fff0: bit 0 interrupt pending, write 1 to clear; bit 2 masks),
  HDCR (+0x41fff4: bit 0 warm reset, bit 1 DSPINT) and DSPP (+0x41fff8); BAR2 the same three in I/O space. Memory
  is 256 KB L2 at 0 and 32 MB SDRAM at 0x80000000 (EMIF CE0). NvElfLoader runs once and exits, as on the car: warm
  reset, EMIF setup, then the `{addr, size, data}` records of `NvDspCodecs.elf`'s `.nvidia.dspcode` (C64x code)
  into L2 and SDRAM with the CPU held in reset; devg-NVTS memtests 0x80001000. No DSP code runs; the model answers
  as the firmware would:
  - Boot: devg-NVTS writes 0xc0c0 to 0x80000000 and sets DSPINT, then polls +4 for `0xbabX` and reads the
    0x80-byte boot block: +0x0c the queue count, from +0x10 16-byte entries `{u8 dir, u8 prio, u16 len, msgs,
    write index, read index}` (DSP addresses in the first 4 MB page), dir 0 host to DSP, 1 DSP to host. +0x78
    points at a 0x48c-byte status block that io-media maps: +0x464 a counter the DSP keeps moving, +0x468 set
    while io-media's watchdog is on (with it set and the counter still for 2 s, io-media restarts the DSP).
  - Messages are 48 bytes: u16 id, u16 sequence, then data; devg-NVTS puts the client's OCB at +0x10 and every
    message on the dir 0 prio 0 ring, then DSPINT. Ids with 0x4000 want a reply, `(id & 0x3fff) | 0x80` (`| 0x40`
    is a failure), on the dir 1 prio 0 ring with +0x10 echoed and the PCI interrupt raised; the 0x3000 group
    (devg-NVTS's own) answers on prio 1 instead. io-media's init: 0x1700 start watchdog (+8 period in ms), 0x26
    API version (reply +8 = 1005), 0x800 open mixer (reply +4 handle), 0x802 mixer info (reply +8 its DSP
    address, +0xc u16 size), 0xfd stop watchdog. Other ids are answered with their data unchanged.
- NV18: PMC_BOOT_0 0x018000a2 (NVRM wants architecture + implementation, bits 24-28 and 20-23, to make 0x18),
  PTIMER counting virtual nanoseconds, PFB 0x10020c the VRAM size (32 MB, a guess), the VGA sequencer, graphics
  and both CRTC index/data pairs as indexed registers. NVRM runs its own POST (memory training) with no VBIOS.
  Everything else keeps what is written and logs under `-d unimp`. That is enough for devg-NVMiniRM, GPIOSet and
  devg-NVTS; NVRM waits out 200000 polls of an idle PFIFO.
- NV18 FIFO: a PUT write to a channel's USER block (0x800000 + chid * 0x10000) walks its pushbuffer (the ctxdma
  in CACHE1 for the active channel, else RAMFC) up to PUT, with jump, call and return. Methods are logged, not
  executed, except OBJECT (RAMHT lookup), SET_REF, SET_DMA_NOTIFY (into the object's word 1, bits 16-31, as the
  chip does) and NOTIFY. A pending NOTIFY writes the notifier at the next method; with awaken (1) it also traps that
  next method for the RM: NSOURCE 1, PGRAPH_NOTIFY (0x400718) 0x110000, TRAPPED_ADDR/DATA the next method (the RM
  drops traps on 0x104 and 0x180), CTX_SWITCH1-4 and CTX_USER from the object, and PGRAPH FIFO access (0x400720)
  off until the RM sets it again, which stalls every channel. The RM then signals the client's event.
- NV18 interrupts: PGRAPH and both PCRTC heads through PMC_INTR_0, a 60 Hz vblank, the raster position and VGA
  status. QEMU's SH4A `fldi0`/`fldi1` no longer fault with FPSCR.PR set (devg-nv.so runs `fldi1` in double mode).
- FPGA (Xilinx 10EE:9308, class 0x0780) in slot 0, BAR0 128 MB at 0xc0000000 as the IPL leaves it, which PCIMBR0 also shows at
  0xfd000000 for startup and the kernel. It gathers interrupts 0-14 (its blocks, and the PCI slots per
  `pci-3g_9308.cfg`) and drives the CPU's IRL lines with the lowest unmasked one; +0x18 masks them. QNX's
  interrupt group 1 is these IRL levels: id reads INTEVT (0x200 + 0x20 * n), masks via INTMSK2 and FPGA +0x18.
  +0x24 is the version dev-sysregs matches (0x000400xx, the 09324A configuration the car runs). Blocks not
  modelled keep what is written and log every access under `-d unimp`.
- FPGA IPC core (+0xb0000, interrupt 10), the link to the IOC: +0x40 data (32-bit FIFO, bytes little-endian),
  +0x44 commands (0x01 rewind RX, 0x02 clear TX, 0x10 send, 0x40 RX done, 0x20/0x80 acknowledge), +0x48 status
  (0x80 frame received, 0x20 sent), +0x4c enables, +0x50 index/ID ('V' 0x02: the newer core, picked because +0x34
  reads 0). Frames are `[len][ch | seq][len bytes]`; dev-ipc runs protocol 1.0 (0x10). Channel 0 is link control:
  `[0x10][n]` and n entries `{ch, prio, state, 0}`, where for ch 0 state 1/0 is ACK/NACK of the last data frame and
  for others XON/XOFF. Channel 1 is the IOC's alive message, which restarts dev-ipc's watchdog; the model sends one
  every 200 ms. IOC data frames toggle bit 7 of the channel byte (one sequence bit for all channels). The model
  ACKs every data frame and passes channels 2+ to `-chardev ...,id=ioc` as `[ch][len][data]`, both ways.
- FPGA eide channels (+0x60000 CD-ROM master, +0x800000 HDD slave, interrupt 12), the XSYS ATAPI core around a
  QEMU IDE bus: taskfile at +0x40 (16-bit registers 4 bytes apart), device control at +0x78, core version at +0x14
  (0x08072501 as on the car) and from 0x2000 the table of decrypt modules (CPPM at 0x4000 and CSS at 0x8000 on the
  CD channel, ended by 0xffffffff). +0x0c bit 0 latches INTRQ's rising edge and is write-1-to-clear: the driver
  checks it before it reads status, so a level would storm. +0x10 bit 0 gates the interrupt. DMA (+0x70000,
  +0x810000) is not modelled; the driver falls back to PIO. `-drive if=ide,bus=0,unit=0,media=cdrom` and
  `-drive if=ide,bus=1,unit=1,file=...` give `/dev/cd0` and `/dev/hd0`; `emu/run.sh` adds both. `emu/mkhdd.py` builds
  the sparse 40 GB `out/emu/hdd.img` as the car's disk: primaries of type 79 (`/mnt/sss`), 77 (`/mnt/nav`) and 187
  (`/mnt/gracenode`), logicals 78 (`/mnt/mediadisk`), 187 (`/mnt/mmebackup1`) and 187 (`/mnt/persistence`), in
  srv-hddmgr's order. The sizes are guesses. It boots the emulator once and formats them with the firmware's
  `mkqnx6fs`, as `format-hdd` does.
- FPGA MLB core (+0x80000, interrupt 8), dev-mlb's link to the MOST INIC. +0x00 control (bit 0 holds the INIC in
  reset, bit 1 the core), +0x1c an index register whose bytes 0-3 are the core version (0x5701xxxx: dev-mlb accepts
  0x5501, 0x5502 and 0x5701; the last two swap the FIFO words, so data is big-endian on the bus). Modules follow
  every 0x20 bytes from +0x20 until one whose +0x0c top byte is 0: +0x00 data FIFO, +0x04 tag, +0x08 MLB channel,
  +0x0c type << 24 | buffers << 16 | size in words (types 1-3 control, async, sync receiver, 5-7 transmitters),
  +0x18 interrupt source (bit 0, write 1 to clear) and +0x1c enable. A tag is bit 18 start, bit 17 data, bit 16
  end, bit 19 error and the word count; the driver writes the words, then the tag, and waits for the interrupt.
  The model has four modules as dev-mlb's clients expect: control rx/tx (mod0/1), async rx/tx (mod2/3, devn-mlb's
  MOST packet channel). `-chardev ...,id=mlb` carries `[mod][len16 LE][bytes]` both ways, and `[0xff][0][0]` when
  the INIC leaves reset.
- FPGA UARTs (+0x10000, +0x500000, +0x520000, interrupt 11): QEMU 16550s with registers 4 bytes apart and a 66 MHz
  clock; with LCR.DLAB set the scratch register is an indexed ID (Mod 0E, 08511A, 2.2.1 as on the car).
  `-chardev ...,id=serfpga1` (to 3) connects them.
- SH7785: PRR 0x240 (5th cut) and CPG FRQMR1 0x133735fa (clk_mode 20), which dev-nvram checks; CCN and MMU registers, the cache and TLB arrays (PMB entries are stored, not used), INTC, TMU0-5 at a
  50 MHz Pck, SCIF0-5 (SCIF2-5 on one vector each).
- INTC: INT2PRI fields are 5 bits and give level `field >> 1`; INT2MSKR/INT2MSKCR mask per module; IRQ0-7 are level
  inputs with INTPRI and INTMSK0; IRL3-0 is a 4-bit input at level 15 - n, masked by INTMSK1 bit 31 and INTMSK2.
- Everything else reads 0 and shows under `-d unimp`: area 4-7 and the rest of P4 (CPG, WDT, DMAC, DBSC).

## What the IPL hands startup

Harman's startup (`startup-sh7785`, built-in args `-n31M -v -C910,0`) reads records from startup header + 0x40, each
`{u16 type, u16 size}` followed by its data, until a size of 0. The loader writes them as the IPL would:

- 0x8004, memory: 8-byte entries `{addr | tag, size}`, tag 0 RAM, tag 1 NVRAM. Without it startup stops at
  `No memory configured!`.
- 0x8001, environment: a pointer to NUL-separated `KEY=value` strings that end with an empty one.
  `DBG_IF=scif.0xffeb0000.115200.1843200.16` gives startup and the kernel their debug output on SCIF1. The built-in
  default device, `0xFFE00000.115200.1843200.16`, is no SH7785 SCIF. `PLABEL`, `DATE`, `USER` and `HOST` are printed
  after `Startup:`.
- 3, time: not passed yet.

The header's `imagefs_paddr` (+0x28) has to point at the compressed imagefs. With 0, startup copies the compressed
imagefs into a new allocation, which does not fit next to the 82 MB unpacked image in 97 MB, and unpacks to
0x1fffffff. The loader keeps a second copy of the IFS at the top of RAM, over the NVRAM area, which a cold boot does
not read.

Startup checks PVR/PRR against a table at 0x8801a9f0 and spins for revisions with limitation #48 unless the IPL set
up the watchdog workaround. QEMU's 0x10300700/0x200 is not one of them.

## QEMU fixes

- `increment_urc` let URC reach URB, so `ldtlb` overwrote the first wired UTLB entry. QNX wires the cpupage there
  (user 0x7bff0000), and every process died with SIGSEGV in libc.
- The UTLB/ITLB PPN is 32 bits on SH4A (PTEL and the mapped arrays), for 32-bit physical mode.
- `sh_intc_get_pending_vector` hands off to a board's `get_pending`, which the SH7785 INTC uses for priorities.

## Debugging

`-s -S` and gdb with `set architecture sh4`. A breakpoint on startup's kprintf (0x88015740) shows its messages
before any debug device exists. `-d unimp,guest_errors,int` lists the hardware a step touches.

## Open work

- The car's slog lists the 55 processes the starter launches and its console each driver's output; 42 of those
  processes do not run yet.
- The IOC's channel contents (power state for `COnOffPresCtrl`, keys, vehicle data) as a host-side script.
- The navigation, speech and Gracenote data on the HDD; eide DMA. FPGA blocks: SD (+0x420000), the INIC behind
  the MLB (a host-side script), audio, the UARTs' FIFO counter and 32-bit access the car reports.
- The display chain that MMI3GApplication waits for: srv-starter brings up io-display and layermanager
  (`/dev/io-display`, `/dev/layermanager`), with no drawing (2D/3D methods are only logged). dev-videoctrl stops
  at the ADV7180 video decoder (I2C 0x40 on the NV18's I2C bus): "Chip identification of VP 0 failed".
- The DM642's media messages beyond io-media's init (playback, decode, mixer routing) and its events on the prio 1
  ring; USB devices.
- CPG: the car reports 792 MHz, the emulator 594 MHz.
- Then the display (a devg driver of our own on a QEMU framebuffer, libffb drawing), keys through the IOC model, and
  Bluetooth over the FPGA UART (`/dev/serfpga1`) to a virtual controller.
