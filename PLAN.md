# Plan

Open work: the binaries that still link part of their code as asm generated from the firmware file
(`out/build/<name>/asm` shows what is left) or as parked bodies. Each `make <name>` rebuilds its file byte for byte at
every step; a converted object is one commit, with its line in `layout/<name>.cobjects` (or the `object` lines of
`layout/<name>.link`) and the build identical. `WHOLE-BINARY.md` is the procedure, `<name>.md` the working notes and
parked functions.

## Toolchain facts

- Harman built the media binaries with QNX's GCC 3.3.5: the unstripped 3G+ `efs-system/sbin/io-media-nvidia` has 358
  objects tagged `GCC: (GNU) 3.3.5 (qnx-nto)` and 20 tagged `2.95.3` (runtime). Across both firmwares the `.comment`
  tags are 3.3.5 (qnx-nto) (1017), 3.4.4 (483, the 3G+ BT stack), 2.95.3 (442 + 244), 4.2.1 (376), 3.3.1 (21).
- The 3G High ifs-root binaries (`MMI3GApplication`, `mme-becker`, `io-media-nvidia`, `PSSBSSProcess`) are stripped
  by mkifs, so their compiler is inferred from the 3G+ copies and the libraries next to them.
- ABI: ELF32 SH-4 little endian, `-m4 -ml`, QNX 6.3.

## MMI3GApplication

The HMI, C++, ~142,000 functions. Statically linked upstream or public libraries go first, built from their published
source. Links with ld 2.16.1. Harman's code is GCC 3.4.4 `-Os -fdelayed-branch -fno-crossjumping -fno-exceptions
-fno-rtti -fno-strict-aliasing` (`WHOLE-BINARY.md` section 3).

## mme-becker

All in-scope MME code is built from source; only proprietary third-party code with no source stays in asm: Gracenote
(`gn*`, `_dbi_*`, `uXML*`, `db_*`), the WMA decoder/parser (`prv*`, `audec*`, `msaudio*`) and the DVD-IFO metadata
library (`dvdMetaData*`, `dvdA*`). Links with ld 2.15 `-E`. MME code is QNX GCC 2.95 `-O1 -fno-function-cse
-fno-delayed-branch`; each cobjects line carries its data section addresses.

## io-media-nvidia

QNX's io-media with Harman's nVidia graph and filter code, C++.
Links with ld 2.15. Graph code (`nv-audio.cc`) is GCC 3.3.5 `-O0 -fomit-frame-pointer`, `wms_control` 3.3.5 `-O2`
(`WHOLE-BINARY.md` section 3).

## PSSBSSProcess

The Harman code in C; SQLite 3.3.7 is built from its source. The Harman code is GCC 3.4.4 `-Os -fno-gcse`.

## SSSProcess

The speech services process (`usr/bin/SSSProcess`), C, about 2270 functions: GCF services, audio matrix, memo
recorder, uni audio reader. It links from firmware asm with `tools/linkasm.py` (`hashorder split`); C objects go into
`layout/SSSProcess.cobjects` one function at a time. Looks like PSSBSSProcess's GCC 3.4.4 `-Os -fno-gcse` and shares
its `main.c` skeleton (`SSSProcess.md`).

## libhybrid

Hybrid Graphics' JNI library (`lsd/libhybrid.so`), about 1200 functions. The JNI wrappers are C; left are the
array/string callbacks after them, the a2dg/hwg engine (`0xc070`-`0x46bbc`) and the non-PIC object at the end.
GCC 3.4.4 `-O -fno-delayed-branch -fPIC` (`libhybrid.md`).

## libsse

Harman's StarRec speech signal enhancement library (`SSE (float) 2.6.7.10004`), about 410 functions of float DSP
code behind the `sse*` API. Built with `tools/linkso.py` from the firmware asm, C objects by `object` lines in
`layout/libsse.link`. GCC 3.4.4 with libpdiparser's flags (`libsse.md`).

## libscp_core

The speech control core (`usr/lib/libscp_core.so`), about 600 functions. It links from firmware asm with C objects
unit by unit (GCF router, config, channels, MsgQueue, Tracer, PaCo, the IS* services, SysCallMgr, Rmss); the router
unit needs to be in C as a whole. GCC 3.4.4 `-Os -fPIC` as libpdiparser (`libscp_core.md`).

## libtools

StarRec support library (`usr/lib/libtools.so`), about 800 functions, linked by `tools/linkso.py` (ld 2.16.1).
zlib 1.2.2 is built from its source; Harman's code is GCC 3.4.4 `-Os -fPIC -ffunction-sections -fno-gcse`
with the frame pointer, as libpal_core (`libtools.md`).

## ndr

Navigation dead reckoning (`usr/bin/ndr`, NavLibs Sensors 4.2.0), C++ against libecpp-ne, about 1700 functions.
Links with ld 2.16.1 from firmware asm; one object (`main`) sits before `libsocket`/`libm` on the link line,
libsupc++'s `pure.cc` (QNX GCC 3.3.5 `-O2 -fPIC`) and libgcc between `libecpp-ne` and `libc`, libc.a objects after
`libc` (`ndr.md`).

## Parked functions in otherwise finished binaries

- `libpdiparser`: the bodies in `layout/libpdiparser.park`.
- `srv-starter-ClientQNX`: `main` in `layout/srv-starter-ClientQNX.park` (`srv-starter-ClientQNX.md`).
- `showtimes`: `main` in `layout/showtimes.park` (`showtimes.md`).
- `rdhex`: `main` in `layout/rdhex.park` (`rdhex.md`).
- `flashit`: `etfs_write`, `etfs_verify`, `main` in `layout/flashit.park` (`flashit.md`).

## vdev-flexgps

The u-blox GPS driver, a static executable: Harman C (GCC 3.4.4 PSP3 `-O3 -fno-regmove -fno-crossjumping`), NavLibs
C++, libstdc++/libsupc++, QNX libc. Harman functions go to C one file each; then the C++ adapters and NavLibs
(`vdev-flexgps.md`).

## srv-hddmgr

The HDD resource manager, C, about 220 functions. Links from firmware asm with C objects by address in
`layout/srv-hddmgr.cobjects`; GCC 3.4.4 `-Os -fno-omit-frame-pointer -fno-strict-aliasing -fno-crossjumping
-fno-rerun-cse-after-loop` (`srv-hddmgr.md`).

## pci-sh7785

The SH7785 PCI server (`usr/bin/pci-sh7785`, `PL_qnx_pci-sh7785`), GCC 3.4.4 `-m4a -O2 -fomit-frame-pointer`, behind
the asm-first link (ld 2.16.1, `hashorder split`); QNX's static slog object (`slog-1.17-nopic.s`) is linked behind
`libc.so.2`. The PCI server unit from `0x08042980` to `main` (one translation unit: literals shared up to `main`)
goes to C next; the parked config-file loader is in `pci-sh7785.md`.

## devc-ser8250hb

Harman's 8250 serial driver on io-char (`usr/bin/devc-ser8250hb`), GCC 3.4.4 `-m4a`, 151 functions behind the
asm-first link (ld 2.16.1, `hashorder split`, `.data` 8-aligned by `units/align.o`). The code from `0x08050120` (the
`_Salloc_*` allocator helpers) and QNX's static slog are linked behind `libc.so.2`.

## vdev-logvolmgr

Harman's logical volume manager (`usr/bin/vdev-logvolmgr`), GCC 3.4.4 `-m4`, 297 functions behind the asm-first
link (ld 2.16.1, `hashorder split`). libgcc's objects sit between `libsocket.so.2` and `libc.so.2` on the link line
(`@SOCKET`, `@LIBC`), QNX's static slog behind `libc.so.2`.

## multicored

Harman's multicore logging daemon (`usr/bin/multicored`, QNX 6.3.0 SP2 PSP10 runtime: crt objects without
`SHARED`), GCC 3.4.4 `-m4a`, 225 functions behind the asm-first link (ld 2.16.1, `hashorder split`). libgcc sits
between `libsocket.so.2` and `libc.so.2` (`@SOCKET`, `@LIBC`); the slog object behind `libc.so.2` builds from
`$QNX_SLOG/slog.c` (2.95 `-O2 -msmallpools`, no `-fPIC`, no delay slots).

## devb-sdc-hbfpga

Harman's SD card block driver on io-blk/CAM (`usr/bin/devb-sdc-hbfpga`), GCC 3.4.4 `-m4a`, 174 functions behind the
asm-first link (ld 2.16.1, `hashorder split`, `linkasm.py --pic`). Its PCI DMA code (`pciDma_alloc_opts`,
`_pcidma_conf`) is PIC with `.data.rel.ro` tables, likely deva-ctrl-hbfab's `pcidma*.c`; the PIC code from
`0x08056280` (the `getenv` user) is linked between `libcam.so.2` and `libc.so.2` (`@CAM`, `@LIBC`).

## srv_drivehandler

The CAM disc drive handler, HB framework C++ (`HBOperatingSystemQNX`, `CSGDriveHandlerStub`, `CSPLoaderControl*`),
about 2300 functions behind the asm-first link (ndr's layout); C++ goes to source unit by unit as `split` lines
(`srv_drivehandler.md`). MMI3GApplication's HB classes (`CHBTrace`) are the reference for shared code.

## dev-irc

The InfotainmentRecorder (slog filter into buffer, log files and clients), HB framework C++, about 1800 functions
behind the asm-first link (ndr's layout); C++ goes to source unit by unit (`dev-irc.md`).

## srv-starter-QNX

Harman's process launch manager, C (GCC 3.4.4 `-O2`, srv-starter-ClientQNX's flags), 93 functions behind the
asm-first link; functions go to C one file each (`srv-starter-QNX.md`).

## mme-update

Harman's MME database updater; its Harman code is C. Left: QNX's statically linked qdb client (SQLite's
`printf.c` among it, QNX 2.95 `-O2` style), libgcc and slog, then the `.bss` commons as C definitions
(`mme-update.md`).

## vdev-medialaunch

Harman's USB media device launcher, GCC 3.4.4 `-m4a`, 98 functions behind the asm-first link; functions go to C one
file each (`vdev-medialaunch.md`).

## dev-mv2trace

Harman's MV2 trace resource manager, C++ (libecpp-ne), 601 functions behind the asm-first link; functions go to C++
one file each (`dev-mv2trace.md`).

## dev-inic-flasher

Harman's INIC flash resource manager, GCC 2.95.3 C, 58 functions behind the asm-first link; functions go to C one
file each (`dev-inic-flasher.md`).

## dev-ipc

Harman's IPC resource manager, GCC 3.4.4 `-m4a` C, 173 functions behind the asm-first link; functions go to C one
file each (`dev-ipc.md`).

## dev-mlb

Harman's MLB resource manager, GCC 3.4.4 `-m4a` C, 133 functions behind the asm-first link; functions go to C one
file each (`dev-mlb.md`).

## layermanager

Harman's display layer manager, 139 functions behind the asm-first link; functions go to C one file each
(`layermanager.md`).

## dev-nvram

Harman's NVRAM resource manager, GCC 3.4.4 `-m4a` C, 30 functions behind the asm-first link (ld 2.15, old
layout); functions go to C one file each (`dev-nvram.md`).

## dev-i2c-hbfpga

Harman's FPGA I2C resource manager, GCC 3.4.4 `-m4a` C, 71 functions behind the asm-first link (multicored's
layout); functions go to C one file each (`dev-i2c-hbfpga.md`).

## dev-adjmanager

Harman's adjust data resource manager, GCC 3.4.4 `-m4` C, 24 functions behind the asm-first link (dev-ipc's
layout); functions go to C one file each (`dev-adjmanager.md`).

## dev-sysregs

Harman's FPGA register set resource manager, GCC 3.4.4 `-m4a` C, 93 functions behind the asm-first link
(dev-ipc's layout plus devb-sdc-hbfpga's PIC DMA code); functions go to C one file each (`dev-sysregs.md`).

## videotest

Harman's dev-videoctrl test tool against libgf.so.1, GCC 3.4.4 C, 15 functions behind the asm-first link;
functions go to C one file each (`videotest.md`).

## dev-videoctrl

Harman's video input resource manager against libgf.so.1, GCC 3.4.4 `-m4a` C, 24 functions behind the asm-first
link; functions go to C one file each (`dev-videoctrl.md`).

## snoopy

The SPOT filesystem activity monitor, GCC 3.4.4 C++ against libecpp-ne behind the asm-first link; functions go to C++ one file
each (`snoopy.md`).

## thogs

The SPOT top CPU thread monitor, GCC 3.4.4 C++ against libecpp-ne behind the asm-first link; functions go to C++ one file
each (`thogs.md`).

## proc_tracker

The thread tracker over direct serial output, GCC 3.4.4 `-O2` with the frame pointer, against libecpp-ne,
behind the asm-first link; functions go to C one file each (`proc_tracker.md`).

## PrintTime

The boot-time stamp printer, a static executable with QNX's libc linked in, behind the asm-first link; its own
functions go to C one file each, the static libc stays in asm (`PrintTime.md`).

## if-test

The conditional command runner (board, PCI device, file tests; `$IP`/`$SERVER` substitution), GCC 3.4.4 against
libsocket and libc, behind the asm-first link; functions go to C one file each (`if-test.md`).

## Harman ifs-root binaries still copied from stock

`make fw` packs these from the firmware file. Each one becomes its own component under `src/<name>/`, built and
verified as the finished small binaries were (`WHOLE-BINARY.md`); a large one first links from firmware asm and goes
to C unit by unit, with a `<name>.md` for its notes.

- Harman resource managers and drivers: `eject-cd` (`usr/sbin`).

Out of scope: NVIDIA's driver and GL builds (`devg-NVMiniRM`, `devg-NVMEM`, `devg-NVTS`, `NvElfLoader`, `GPIOSet`,
`libGLES_CM`, `libEGL`, `libned`), QNX builds (`USER=pspbuild`/`toolsbuild`/`oscomp`/`osbuild`: `devb-eide-hbfpga`,
`devf-generic`, `devf-ram`, `netstat`, `devc-sersci`; openQNX's `showmem`), IBM J9 and third-party libraries.
