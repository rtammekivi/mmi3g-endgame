# Emulator

`emu/` is a QEMU machine for the 3G High (`-M mmi3g`): the SH7785 with its on-chip devices, and in time the board's
chips as models of their registers and wire protocols, so the firmware runs unchanged. `emu/run.sh [ifs]` boots an
IFS (default: the built card's `ifs-root.ifs`, else the stock one) with the console on SCIF1 at stdio; Ctrl-A x quits.
The package is `.#qemu-mmi3g`: nixpkgs' QEMU (sh4 only) with `emu/qemu/mmi3g.patch` and the files under `emu/qemu/`.

It boots to the boot script's `fesh -i` shell: procnto, devc-sersci, slogger, srv-starter-QNX and srv-hddmgr run,
and the starter stops at `Unable to access /dev/hd0`.

## The board

- RAM: 128 MB at 0x08000000, the DDR area in 29-bit mode. Startup's `-n31M` keeps the top 31 MB as NVRAM
  (0x0e100000), so the OS gets 97 MB.
- SH7785: CCN and MMU registers, the cache and TLB arrays (PMB entries are stored, not used), INTC, TMU0-5 at a
  50 MHz Pck, SCIF0-5 (SCIF2-5 on one vector each).
- INTC: INT2PRI fields are 5 bits and give level `field >> 1`; INT2MSKR/INT2MSKCR mask per module; IRQ0-7 are level
  inputs with INTPRI and INTMSK0. IRL mode is not modelled.
- Everything else reads 0 and shows under `-d unimp`: area 0-1 (flash), area 4-6 (FPGA, GoForce) and the rest of P4
  (CPG, WDT, DMAC, DBSC, PCI).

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
- `sh_intc_get_pending_vector` hands off to a board's `get_pending`, which the SH7785 INTC uses for priorities.

## Debugging

`-s -S` and gdb with `set architecture sh4`. A breakpoint on startup's kprintf (0x88015740) shows its messages
before any debug device exists. `-d unimp,guest_errors,int` lists the hardware a step touches.

## Open work

- srv-hddmgr waits for `/dev/hd0`; floater reports `Failed to grow the shared object 89`.
- Next, so srv-starter can bring the system up: the IOC behind dev-ipc (power state, keys), dev-sysregs, dev-nvram
  and the SD host in the FPGA.
- Then the display (a devg driver of our own on a QEMU framebuffer, libffb drawing), keys through the IOC model, and
  Bluetooth over the FPGA UART (`/dev/serfpga1`) to a virtual controller.
