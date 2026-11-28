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
`db_*`), the WMA parser (`prv*`) and the DVD-IFO metadata library (`dvdMetaData*`, `dvdA*`). Left to convert: QNX MME
(`mme_*`, `mmpl_*`, `mss_*`, `plss_*`, `trk_*`, the media library, sync and playback logic), the qdb client and AOI,
and the linked libraries with public source, rebuilt from upstream: libupnp ixml, Gracenote's zlib 1.1.3, LibTomMath
and LibTomCrypt's DH, GSM, the g++ 2.95 runtime and libgcc, QNX libc's regex, `random` and slog, SQLite's printf in
the qdb client and tea128. Links with ld 2.15 `-E`. MME code is QNX GCC 2.95 `-O1 -fno-function-cse
-fno-delayed-branch`; each cobjects line carries its data section addresses.

## io-media-nvidia

QNX's io-media with Harman's nVidia graph and filter code, C++. libgcc's unwinder and QNX libc's static slog stay asm.
Links with ld 2.15. Graph code (`nv-audio.cc`) is GCC 3.3.5 `-O0 -fomit-frame-pointer`, `wms_control` 3.3.5 `-O2`
(`WHOLE-BINARY.md` section 3).

## PSSBSSProcess

The Harman code in C; SQLite 3.3.7 is built from its source. The Harman code is GCC 3.4.4 `-Os -fno-gcse`.

## srv-drvflsh

Harman's disc drive update resource manager, C++ with SjLj exceptions (`$GCC_3_4_4_SJLJ`), linked with ld 2.17 `-E`.
crtstuff, slog, the Dinkumware objects (`src/libcpp`) and the first Harman units are built from source; left in asm: the
other Harman units and libsupc++, `cp-demangle` and `unwind-sjlj`, to build from `$GCC_3_4_4_SRC` as PIC `-O2`.

## devn-mlb

Harman's io-net driver for MOST over the MediaLB low-level driver. All driver code is in C units (`tools/linkso.py`,
ld 2.16.1 `-Bsymbolic`). Left: the bodies spliced from `layout/devn-mlb.park` (`mlb_tx_thread`, `mlb_init`), libc's
`__hwi_base` and `__hwi_find_string`, which don't match from openQNX, and libdrvr's `nic_*`.

## iofs-pfs

The MTP "Play for Sure" io-fs driver. All code is in C units; the generated asm is only the ELF headers and dynamic
tables. Left: the parked bodies in `layout/iofs-pfs.park`. The code is QNX GCC 2.95 `-O -fPIC -fno-delayed-branch`.

## libhybrid

Hybrid Graphics' JNI library (`lsd/libhybrid.so`), about 1200 functions. The JNI wrappers are C; left are the
array/string callbacks after them, the a2dg/hwg engine (`0xc070`-`0x46bbc`) and the non-PIC object at the end,
plus the parked wrappers in `layout/libhybrid.park`. GCC 3.4.4 `-O -fno-delayed-branch -fPIC` (`libhybrid.md`).

## Parked functions in otherwise finished binaries

- `libpdiparser`: the bodies in `layout/libpdiparser.park`.
- `libthirdparty_qdb_icu`: two collation functions in `layout/libthirdparty_qdb_icu.park` (near-miss C in
  `collation.c`).
- `deva-ctrl-hbfab`: `find_version`, from QNX 6.3.2's shipped 2.95 `cc1`, which no source shape reproduces on the
  branch compiler.
