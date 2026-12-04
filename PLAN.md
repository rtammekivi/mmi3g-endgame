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

Fully from source except proprietary code with no source, which stays asm: Gracenote (`gn*`, `_dbi_*`, `uXML*`,
`db_*`), the WMA parser (`prv*`) and the DVD-IFO metadata library (`dvdMetaData*`, `dvdA*`). Left to convert: the
parked functions in `mme-becker.md` (media framework parsers, mss/sync, pathmonitor, mediacopier). Links with ld 2.15 `-E`. MME code is QNX GCC 2.95 `-O1 -fno-function-cse -fno-delayed-branch`; each cobjects line
carries its data section addresses.

## io-media-nvidia

QNX's io-media with Harman's nVidia graph and filter code, C++. libgcc's `__set_fpscr` stays asm.
Links with ld 2.15. Graph code (`nv-audio.cc`) is GCC 3.3.5 `-O0 -fomit-frame-pointer`, `wms_control` 3.3.5 `-O2`
(`WHOLE-BINARY.md` section 3).

## PSSBSSProcess

The Harman code in C; SQLite 3.3.7 is built from its source. The Harman code is GCC 3.4.4 `-Os -fno-gcse`.

## srv-drvflsh

Harman's disc drive update resource manager, C++ with SjLj exceptions (`$GCC_3_4_4_SJLJ`), linked with ld 2.17 `-E`.
crtstuff, slog, the Dinkumware objects (`src/libcpp`), the C++ runtime and the Harman units are built from source; left
in asm: the functions spliced from `layout/srv-drvflsh.park`.

## devn-mlb

Harman's io-net driver for MOST over the MediaLB low-level driver. All driver code is in C units (`tools/linkso.py`,
ld 2.16.1 `-Bsymbolic`). Left: the bodies spliced from `layout/devn-mlb.park` (`mlb_tx_thread`).

## iofs-pfs

The MTP "Play for Sure" io-fs driver. All code is in C units; the generated asm is only the ELF headers and dynamic
tables. Left: the parked bodies in `layout/iofs-pfs.park`. The code is QNX GCC 2.95 `-O -fPIC -fno-delayed-branch`.

## iofs-mediabt (3G+)

The AVRCP io-fs-media module of the 3G+ firmware K0942, rebuilt so it can be adapted to the 3G High Bluetooth
stack; not part of the 3G High image and only built when its original is under `firmware/3gp-k0942/`. Links with
ld 2.18 through `tools/linkso.py`. Harman's code (`gcfstub.c`, the driver callbacks, `wms_log`) is GCC 3.4.4 `-O2
-fPIC -frename-registers -fno-gcse -fno-regmove -fno-strict-aliasing -fno-rerun-cse-after-loop
-fno-optimize-sibling-calls`, the mediafs template units the same with sibling calls. Convert a run of adjacent
functions per C object (`tools/unitext.py` for the statics and literals of the unit that are still asm), the
mediafs callbacks and the driver unit next, and join the objects of a unit into one file once the unit is
complete. `gcfstub.c` is in C but for three functions. `iofs-mediabt.md` has the unit map and what was tried.

## libhybrid

Hybrid Graphics' JNI library (`lsd/libhybrid.so`), about 1200 functions. The JNI wrappers are C; left are the
array/string callbacks after them, the a2dg/hwg engine (`0xc070`-`0x46bbc`) and the non-PIC object at the end,
plus the parked wrappers in `layout/libhybrid.park`. GCC 3.4.4 `-O -fno-delayed-branch -fPIC` (`libhybrid.md`).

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

## Parked functions in otherwise finished binaries

- `libpdiparser`: the bodies in `layout/libpdiparser.park`.
- `libthirdparty_qdb_icu`: two collation functions in `layout/libthirdparty_qdb_icu.park` (near-miss C in
  `collation.c`).
