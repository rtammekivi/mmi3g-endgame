# MMI 3G High endgame: rebuilding the firmware from source

Firmware for the Audi MMI 3G High (MU9308, QNX 6.3.2 on SH-4) rebuilt from source: native binaries in C and C++ that
compile to the firmware's files byte for byte, the Java HMI compiled back into the same bytecode, and the firmware
update packed again from those builds. Once a component rebuilds exactly, it can be changed and flashed like any other
program.

The firmware is the K0257_6 update (HNav_EU_K0257_6_D1) for the B8-platform cars with MMI 3G High: Audi A4 B8, A5 and
Q5 (head units 8R0 906 961). The same update also serves the 3G High of the A6 C6, A8 D3 and Q7 (main units
MU9307 and MU9308 share one set of images; the discs carry their BO_D3, DSP_G3_C6 and BO_Q7 parts).

## Status

- 54 native components (40 in ifs-root, 14 in efs-system) build byte identical to the firmware; `src/README.md` lists
  the libraries and tools among them.
- Five binaries link byte for byte from C/C++ plus asm generated from the firmware file for what is not converted yet:
  `MMI3GApplication`, `mme-becker`, `io-media-nvidia`, `PSSBSSProcess` and `libpdiparser`.
  `PLAN.md` has the goal for each, `research/<binary>.md` the working notes.
- The Java HMI (`de.audi`, `com.harmanbecker`, `org.dsi`) compiles from source to identical or provably equivalent
  bytecode. `DSITracer.jar` is byte identical; `lsd.jxe` is romized by IBM's own tool and differs only in bytes the
  romizer leaves unwritten.
- `make fw hnav` packs every build into the stock update; every file except `ifs-root.ifs` (because of `lsd.jxe`) and
  `metainfo2.txt` comes out identical to the stock package.

## Setup

Everything is built inside the Nix flake: `nix develop` provides the reproduced QNX compilers (GCC 2.95.3, 3.3.5 and
3.4.4 with QNX's patches), binutils 2.13.2.1, 2.15 and 2.16.1, `mkifs`/`mkefs` and the JDKs. openQNX and the upstream
library sources are fetched by nix and the build scripts.

The firmware is not in the repo. Download "B8 firmware package to 0257_6.rar" from the
[A5OC firmware thread](https://www.a5oc.com/threads/mmi-3g-3gp-navigation-6-36-0-and-firmware-updates-currently-2023-europe.176144/)
and add it to the Nix store once:

```sh
nix store add --mode flat --name b8-0257_6.rar "B8 firmware package to 0257_6.rar"
```

The build links `fw/` to `nix build .#fw-k0257` (the archive's `0257_6 - 5th` metainfo2.txt, `MU9307/` and `MU9308/`,
checked against `layout/hnav.fw.sha256`); `FW_PKG=<dir>` points at an unpacked copy instead. `make firmware hnav` unpacks
ifs-root, ifs-emg and efs-system into `firmware/` and checks every file against `layout/hnav.firmware.sha256`; a build
that reads the firmware (a binary still partly in asm, the Java) runs it when `firmware/` is missing. Binaries fully
in source build and verify without it.

### MMI 3G Basic (BNav)

`make bnav` builds the same components against the BNav_EU_K0260_1_D1 update for the MMI 3G Basic (MU9304) instead.
Download "8R0906961DP (BNav_EU_K0260_1_D1).zip" from the
[A5OC firmware thread](https://www.a5oc.com/threads/mmi-3g-basic-navigation-5-35-2-and-firmware-updates-currently-2022-2023.113473/)
and add it to the Nix store once:

```sh
nix store add --mode flat --name bnav-k0260_1.zip "8R0906961DP (BNav_EU_K0260_1_D1).zip"
```

`fw-bnav/` links to `nix build .#fw-k0260`: the top-level `metainfo2.txt`, `MU9303/` and `MU9304/` of the archive's
rar (version 1079; the older base in its disc dirs `1/` and `2/` is not used), checked against
`layout/bnav.fw.sha256`. `make firmware bnav` unpacks it into `firmware/3gb-k0260/` and checks it against
`layout/bnav.firmware.sha256`; builds go to `out/build-bnav/`.

Each firmware is described by `layout/<fw>.fw` (`hnav` and `bnav`): its tree under `firmware/`, main
unit, package, sums files and build parameters. `layout/<fw>.place` holds where mkifs placed each ifs-root ELF file
(`tools/fw_place.py`), which the build scripts read through `tools/fw.sh` for `--paddr`/`--size`. Components a
firmware does not ship, that still differ on it or that are not set up for it yet (dsitracer) carry `<name>.fw := hnav`
in their `build.mk`; `io-media-generic`, which only the Basic ships, carries `bnav`. The BNav's `lsd.jxe` is built from
the High's Java outside the screen packages: `tools/lsd.py` leaves the other display's packages out (`basic`,
`evolution`) and keeps the basic screen classes without a source from the image. On `source` the BNav's other 87
components and `io-media-generic` verify, every class of its `lsd.jxe` equals the image's
(`LSD_FW=bnav tools/jxe_romcmp.py`), and only `ifs-root.ifs` (because of `lsd.jxe`) and `metainfo2.txt` differ from the
stock update in `make fw-verify bnav`; on `main` its card has the A2DP changes (`A2DP.md`, "3G Basic").

MMI3GApplication is the same source on both, linked at other addresses. The sources and `layout/MMI3GApplication.hnav.*`
name the High's addresses; `layout/MMI3GApplication.bnav.map` says where each address is on BNav, and the BNav build runs
on a translated copy of both (`tools/fwmap.py apply`, `out/build-bnav/MMI3GApplication.src/`). The High build reads no
map. The map's lines, all High addresses unless said otherwise:

| Line | Meaning |
|---|---|
| `run <start> <end> <shift>` | this range is at the same distance on BNav |
| `point <high> <bnav>` | a function that differs, but whose BNav address is known, so other C can call it |
| `asm <address>` | the C for this function is not used on BNav, which keeps its own code |
| `F`, `R` | BNav's own functions and code ranges (BNav addresses), as in a `.bodies` file |

Conversions go into the `hnav` layouts as before and reach BNav through the map without another step. When
`MMI3GApplication.hnav.bodies` or `.link` changes, remake the map:

```sh
app=mnt/ifs-root/usr/apps/MMI3GApplication l=layout/MMI3GApplication
python3 tools/fwmap.py derive firmware/3gh-k0257/*_ifs-root_41/$app firmware/3gb-k0260/*_ifs-root_41/$app \
  $l.hnav.bodies $l.hnav.link $l.bnav.map
```

`sdcard/` holds tools that run from the SD card and ship only with the 3G+ firmware (showScreen). Their originals
are not in the update and are not needed: `make <name>-verify` checks the build against `layout/sdcard.sha256`.

## Build

```sh
nix develop
make -j12 hnav         # every component, each into out/build-hnav/<name>/
make -k -j12 verify hnav  # every component checked against its firmware sha256
make fw hnav           # the firmware update, in out/build-hnav/fw/card/
```

| Target | Builds |
|---|---|
| `all` (default) | every component |
| `<name>` | one component, e.g. `make libmmap hnav` |
| `<name>-verify`, `verify` | one or every component, checked against `layout/hnav.firmware.sha256` |
| `fw` | the firmware update (Firmware update below) |
| `fw-verify` | `verify`, then every file of the update checked against `layout/hnav.fw.sha256` |
| `qnx-<name>` | a helper program from `qnx/<name>/` |
| `list`, `clean` | the targets; remove `out/build-hnav/` |

Every target needs a firmware name, `hnav` or `bnav`: `make fw hnav`, `make verify bnav` (or `FW=bnav`; MMI 3G Basic
(BNav) above).

Each component has its recipe in `src/<dir>/build.sh` and its target in `src/<dir>/build.mk` (name, output, extra
source dirs and `.orig`, the firmware file it rebuilds, which also places it in `make fw hnav`). A target reruns only when
its sources, `layout/<name>.*`, the tools its script uses or the toolchain change.

## Native binaries

`research/WHOLE-BINARY.md` is the procedure: reading the object structure from the symbol table, finding the compiler and
flags, the QNX runtime objects, writing the build script, the source shapes each compiler needs, and stock QNX code
from openQNX.

A binary still partly in asm is built by `tools/fwasm.sh`: `tools/asmtree.py` turns the firmware file into one
assembly section per function (extents from Ghidra, `layout/<name>.bodies`) and `tools/asmsrc.py` splits it into the
units of `layout/<name>.link`. The C objects listed in `layout/<name>.cobjects` replace their asm, and the link places
everything at its stock address, so the file is byte identical at every step. Functions that do not match yet are
spliced in as their original bytes from `layout/<name>.park`, with their near-miss C kept in the units.

Sources use readable names (from log strings, PLT names or what the code does) bound to the original symbols with asm
labels (`int _msgnext(...) __asm__("FUN_081b4740");`).

A changed function in a partly-asm binary cannot be relinked at the stock addresses; `layout/<name>.pinned` links the
changed objects below the stock image and jumps to them (`research/WHOLE-BINARY.md` section 9).

Tools for matching single functions:

```sh
tools/match.py <binary> <addr> <file.c> <function> [name=0xaddr...] [--flags=...]   # compile, link at addr, compare
tools/matchsrc.sh <file.c>                      # a source against the firmware, following its asm labels
tools/pool.py <binary> <gendir> <start> <end>   # literal pool words with tree names
tools/disasm.py <binary> <start> <end>          # disassembly of an address range
tools/ghidra.sh decompile <binary> <addr>...    # Ghidra's decompile (export: the whole binary)
```

## Java HMI (lsd.jxe)

`lsd.jxe` is a J9 2.3 ROM image (Foundation 1.0, startup class `de.dreisoft.lsd.LSD`) holding the HMI and the
libraries it runs on. `research/JAVA-BYTE-MATCH.md` is the procedure for matching it.

| Part | Packages | In lsd.jar |
|---|---|---|
| HMI | `de.audi` (`src/lsd/`) | compiled from source (Sun javac 1.4.2, `-source 1.2 -target 1.1 -g`) |
| HMI, Harman | `com.harmanbecker`, `org.dsi` (`src/lsd-harman/`) | compiled from source (Sun javac 1.5.0, `-source 1.2 -target 1.1 -g`) |
| Libraries | `java`, `javax`, `com.ibm` (IBM J9), `org.osgi`, `de.dreisoft` (3SOFT OSGi), `fi.hybrid` (Hybrid Graphics) | the original classes, unchanged |

```sh
tools/lsd.py gen       # out/lsd/orig.jar: the image as class files, plus CFR/Procyon output
tools/lsd.py ref       # out/lsd/ref: library classes, resources and orders from the image
tools/lsd.py build     # out/lsd/lsd.jar
tools/lsd.py jxe       # out/lsd/lsd.jxe: lsd.jar romized like the original image
tools/lsd.py compare   # every rebuilt class against the original (out/lsd/compare.txt)
tools/lsd.py check src/lsd/<File>.java    # single files, -d for the javap diff
```

`make lsd hnav` builds `out/build-hnav/lsd/lsd.jxe` for ifs-root and `make dsitracer hnav` builds `DSITracer.jar` for efs-system.
`compare` grades each class as identical code, identical control flow, equivalent statements (`tools/lsdsem.py`) or
different; `tools/lsdmut.py` checks the comparator by breaking equivalent methods and listing the breaks it misses.
The romizer is IBM's `jar2jxe` 2.3 (WEME 6.1, Windows CE ARM), run under a user-mode emulator by `tools/jar2jxe.py`.

`src/lib/` holds library sources for reference only (IBM's Harmony contribution where it compiles equivalent,
decompiled code elsewhere); `src/lsd-stubs/` declares two classes the HMI references but the image lacks.

## Firmware update

`make fw hnav` puts every component that rebuilds byte for byte into the stock K0257_6 update with `tools/pack_fw.sh`;
everything else stays the original. `version-hnav.txt` sets `metainfo2.txt`'s `release` and the ifs-root and efs-system
versions. `FLASHING.md` describes getting a card onto the car.

Both images are packed by QNX's own `mkifs`/`mkefs`: openQNX `utils/m/mkxfs` (6.4.0) built for the host with
`patches/mkxfs/`, which make it produce what the firmware's 6.3.2 mkifs did. Unpacking a stock image and packing it
again gives it back byte for byte:

| Image | Unpack to staging tree + buildfile | Pack |
|---|---|---|
| ifs-root | `tools/ifs_tree.py <image.ifs> <dir>` | `tools/mkifs.sh <dir> <out.ifs>` |
| efs-system | `tools/efs_tree.py <image.efs> <dir>` | `tools/mkefs.sh <dir> <out.efs>` |

The buildfile lists every entry in image order with its stock uid, gid, permissions and mtime; files may change
size. The ifs-root startup program and procnto go in as the bytes from the image, the boot script is decompiled to
buildfile syntax, and the staging tree's `ifs.fixups` restores the few bytes mkifs does not produce.

## Layout

| Path | Contents |
|---|---|
| `src/<name>/` | Sources and build script of each component |
| `src/lsd/`, `src/lsd-harman/`, `src/lib/` | Java HMI sources (Audi, Harman) and library reference sources |
| `layout/` | Per-binary link data (function extents, link order, objects, parked bodies) and firmware sha256s |
| `tools/` | Build, matching, image and Java tools |
| `nix/`, `patches/` | Toolchain builds and the patches that reproduce QNX's compilers, binutils and mkxfs |
| `qnx/` | QNX 6.3.2 interface headers, runtime stubs and helper programs |
| `research/WHOLE-BINARY.md`, `research/JAVA-BYTE-MATCH.md` | Procedures for rebuilding a native binary or Java code byte for byte |
| `PLAN.md`, `research/<binary>.md` | Open work, and notes on the binaries still partly in asm |
| `FLASHING.md` | Flashing a built card to the car |
| `sdcard/` | Tools run from the SD card (showScreen), built like `src/` |
| `fw/`, `firmware/`, `orig/`, `out/`, `.cache/` | Stock update, its unpacked images, SD-card originals, build output, fetched sources (ignored) |
