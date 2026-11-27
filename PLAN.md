# Plan

## Facts

- Harman built the media binaries with QNX's GCC 3.3.5: the unstripped 3G+ `efs-system/sbin/io-media-nvidia` has 358
  objects tagged `GCC: (GNU) 3.3.5 (qnx-nto)` and 20 tagged `2.95.3` (runtime). Across both firmwares the `.comment`
  tags are 3.3.5 (qnx-nto) (1017), 3.4.4 (483, the 3G+ BT stack), 2.95.3 (442 + 244), 4.2.1 (376), 3.3.1 (21).
- The 3G High ifs-root binaries (`MMI3GApplication`, `mme-becker`, `io-media-nvidia`, `PSSBSSProcess`) are stripped
  by mkifs, so their compiler is inferred from the 3G+ copies and the libraries next to them.
- ABI: ELF32 SH-4 little endian, `-m4` (`-ml`), QNX 6.3 (`../mmi3g-aa/RESEARCH.md` "Toolchain").

## PSSBSSProcess whole link (2026-11-19)

- Goal: the Harman code of PSSBSSProcess in C. `make PSSBSSProcess` rebuilds the file byte for byte from
  SQLite 3.3.7 source, the C objects in `layout/PSSBSSProcess.cobjects` and the asm generated from the
  firmware file, which is what is left to convert. The Harman code is GCC 3.4.4 `-Os -fno-gcse`.
  `PSSBSSProcess.md` has the build facts and the parked functions with what was tried.

## mme-becker whole link (2026-11-19)

- Goal: mme-becker fully built from source. Proprietary code with no source stays as asm: Gracenote (`gn*`,
  `_dbi_*`, `uXML*`, `db_*`), the WMA parser (`prv*`) and the DVD-IFO metadata library (`dvdMetaData*`, `dvdA*`). The
  work: QNX MME (`mme_*`, `mmpl_*`, `mss_*`, `plss_*`, `trk_*`, the media library, sync and playback logic), the qdb
  client and AOI, and the linked libraries with public source, rebuilt from upstream: libupnp ixml, Gracenote's zlib
  1.1.3, LibTomMath and LibTomCrypt's DH, GSM, the g++ 2.95 runtime and libgcc, QNX libc's regex, `random` and slog,
  SQLite's printf in the qdb client and tea128.
- `make mme-becker` rebuilds the file byte for byte (ld 2.15 `-E`) from the C objects in
  `layout/mme-becker.cobjects` and the asm generated from the firmware file, which is what is left to convert.
  One object per commit: cobjects line with its data section addresses, build identical. MME code
  is QNX GCC 2.95 `-gcc=2.95 -O1 -fno-function-cse -fno-delayed-branch`. `mme-becker.md` has the gotchas
  and the parked functions with what was tried.

## iofs-pfs whole link (2026-11-21)

- Goal: iofs-pfs.so (the MTP "Play for Sure" io-fs driver) in C. `make iofs-pfs` rebuilds the file byte
  for byte from the C objects on the `object` lines of `layout/iofs-pfs.link`, the asm generated from
  the firmware file (`tools/linkso.py`) and QNX libc's slog. All code is in the C units; that asm is only the
  ELF headers and dynamic tables. What is left are the parked bodies in `layout/iofs-pfs.park`, whose near-miss C
  stays in the units. The code is QNX GCC 2.95 `-O -fPIC -fno-delayed-branch`. `iofs-pfs.md` has the working
  notes.

## io-media-nvidia whole link (2026-11-22)

- Goal: io-media-nvidia (QNX's io-media with Harman's nVidia graph and filter code, C++) in C/C++. libgcc's
  unwinder and QNX libc's static slog stay asm. `make io-media-nvidia` rebuilds the file byte for byte (ld 2.15) from
  the C objects in `layout/io-media-nvidia.cobjects` and the asm generated from the firmware file, which is
  what is left to convert. Graph code (`nv-audio.cc`) is GCC 3.3.5 `-O0 -fomit-frame-pointer`, `wms_control` 3.3.5
  `-O2` (`WHOLE-BINARY.md` section 3). `io-media-nvidia.md` has the link facts.

## MMI3GApplication whole link (2026-11-22)

- Goal: MMI3GApplication (the HMI, C++, ~142,000 functions) in C++. Statically linked upstream or public libraries
  go first, built from their published source. `make MMI3GApplication` rebuilds the file byte for byte (ld 2.16.1)
  from the C++ objects in `layout/MMI3GApplication.cobjects` and the asm generated from the firmware file,
  which is what is left to convert. Harman's code is GCC 3.4.4 `-Os -fdelayed-branch -fno-crossjumping
  -fno-exceptions -fno-rtti -fno-strict-aliasing` (`WHOLE-BINARY.md` section 3). `MMI3GApplication.md` has the link
  facts.

## devn-mlb whole link (2026-11-22)

- Goal: devn-mlb.so (Harman's io-net driver for MOST over the MediaLB low-level driver) in C. `make devn-mlb`
  rebuilds the file byte for byte from the C objects on the `object` lines of `layout/devn-mlb.link` and the
  asm generated from the firmware file (`tools/linkso.py`, new link layout, ld 2.16.1 `-Bsymbolic`); all driver code
  is in C units. Left: the bodies spliced from `layout/devn-mlb.park` (`mlb_tx_thread`, `mlb_init`), and libc's `__hwi_base` and `__hwi_find_string`,
  which don't match from `../openqnx`. libdrvr `nic_*` is firmware asm (`libdrvr/nic` in `layout/devn-mlb.park`). `devn-mlb.md` has the working notes.

## Public repo (2026-11-26)

- Goal: publish the sources and tooling as a single-commit branch, not this history. It must carry nothing
  proprietary beyond the comment-free interface declarations in `qnx/include`.
