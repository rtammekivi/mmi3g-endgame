# MMI 3G High endgame

Rebuilding Audi MMI 3G High (MU9308, QNX 6.3.2 on SH-4) firmware components from source we control: first
byte-identical rebuilds of single functions, then patched variants, eventually an upgraded OS image.

The firmware is the K0257_6 update (HNav_EU_K0257_6_D1) for the B8-platform cars with MMI 3G High: Audi A4 B8,
A5 and Q5 (head units 8R0 906 961). The 3G High units of the A6 C6, A8 D3 and Q7 run other firmware.

Android Auto lives in `../mmi3g-aa`.

## Setup

```sh
nix develop                   # toolchains from nix/toolchains.nix: $GCC_3_3_5, $GCC_3_4_4, $BINUTILS_2_16_1, ... and mkifs/mkefs
tools/match.py <binary> <addr> <file.c> <function> [name=0xaddr...] [--flags=...]   # compile, link at addr, compare bytes
make -j12                     # every whole-binary component, each into out/build/<name>/ (make list: all targets)
make -k -j12 verify           # every component checked against its pinned firmware sha256
make io-media-nvidia.ref DIS=1   # orig and ref tree builds with per-function comparisons
make fw                       # the firmware update from source (out/build/fw/card/), needs the stock update in fw/
tools/pool.py <binary> <gendir> <start> <end>   # literal pool words with tree names (for writing reference C)
tools/disasm.py <binary> <start> <end>          # raw disassembly of an address range
```

`make fw` packs into the stock K0257_6 update (HNav_EU_K0257_6_D1), which is not in the repo. Download "B8 firmware
package to 0257_6.rar" from the
[A5OC firmware thread](https://www.a5oc.com/threads/mmi-3g-3gp-navigation-6-36-0-and-firmware-updates-currently-2023-europe.176144/)
and add it to the Nix store once:

```sh
nix store add --mode flat --name b8-0257_6.rar "B8 firmware package to 0257_6.rar"
```

When `fw/` is missing, the build links it to `nix build .#fw-k0257` (the archive's `0257_6 - 5th` metainfo2.txt,
`MU9307/` and `MU9308/`, checked against `layout/fw.sha256`); `FW_PKG=<dir>` points at an unpacked copy instead. The builds read the original binaries from its unpacked images: `make
firmware` unpacks ifs-root, ifs-emg and efs-system into `firmware/` (ignored) and checks every file against
`layout/firmware.sha256`; builds run it when `firmware/` is missing. Everything else (toolchains, openQNX,
upstream sources) is fetched by nix and the build scripts, so a new machine needs only the archive in its store.

Whole builds (`make <name>`, `WHOLE-BINARY.md`): `io-media-nvidia`, `MMI3GApplication`, `mme-becker`, `PSSBSSProcess`.

## Building a binary from source

`tools/asmtree.py gen` turns a firmware binary into an assembly tree (`out/<binary>/gen/`, ~28 MB for mme-becker):
every function is an assembly section with its name as a global label and each instruction as its exact 16-bit word
with the disassembly as a comment; data is `.byte`, strings are `.ascii` with `s_<addr>` labels. Function extents come
from Ghidra (`layout/<binary>.bodies`, written by `tools/ghidra/FuncBodies.java`). Binaries over 16 MB
(MMI3GApplication) get a compact tree (`gen --incbin`): the same per-function sections, but untouched code is an
`.incbin` slice of the original; `extract` disassembles from the binary for those. `asmtree.py build` assembles it,
places every section at its original address with a generated linker script, and writes the file back from the
segments; without overrides the result is byte-identical.

Two builds per binary (`make <binary>.ref`, run by `tools/treebuild.sh`, output in `out/build/<binary>.tree/`):

| Build | Contents | Compared with |
|---|---|---|
| `<binary>.orig` | generated tree only | the firmware (must be identical) |
| `<binary>.ref` | tree + `src/<binary>/` (reference sources, unpatched) | `orig`: what recompiling from source changes |

`tools/fdiff.py` reports the differing functions and strings (`DIS=1`: changed instructions with context).
`tools/asmtree.py extract <gendir> <name>` writes a function or string of the tree as a reference source
(byte-identical by construction, long strings split over lines so patches stay readable); C reference sources are
reconstructions and are byte-identical only once matched.

Overrides are C, C++ (`.cc`) or assembly files that each define one function, string (`s_<addr>`) or data block
(`d_<addr>`) of the tree; a C file may define extra functions (they share the slot) but the replaced one must come
first so it keeps its address. `/* asmtree-cflags: ... */` in a C file adds compiler flags (e.g. `-Os` when the slot
is tight), `/* asmtree-syms: name=addr ... */` defines symbols for the link (mangled ctor/dtor clones, data the
compact tree has no label for).
Extracted data blocks show words as `.long <symbol>` where the value is a known function or string. The original section is left
out, the generated label becomes weak, and the override is linked into the same slot (function: up to the next
function, string: its length incl. NUL); the build fails if it does not fit. C overrides call firmware functions and
use firmware strings by their tree names and are compiled with GCC 3.3.5.

A2DP reference sources (all byte-identical to the firmware in the `ref` build):

| Binary | Reference (`src/<binary>/`) |
|---|---|
| io-media-nvidia | a2dp SETDEVICE, status thread, `nVAudio_send_command`, `nVAudio_set_file`, IOM_EV_STATUS, gapless auto-play, `/dev/wms` connection, nvaudio OnPtm; graph-type table |
| MMI3GApplication | media list builder `media_list.cc` |

Sources use readable names (from the binary's log strings, PLT names, or what they do) bound to the original symbols
with asm labels (`int _msgnext(...) __asm__("FUN_081b4740");`), so code and literal pools are unchanged.
`tools/matchsrc.sh` compares a source against the firmware and follows the labels. Sources that are not
byte-identical carry `/* asmtree-near: <how far off>: <difference> */`; those under `src/<binary>/near/` are not built.

`make qnx-<name>` (`qnx/build.sh`) builds `qnx/<name>/*.c` into a dynamic QNX executable (`qnx/start.S` mirrors the stock
crt1, `qnx/libc.S` is a link stub for `libc.so.2`); `mmipoke` patches a running process through `/proc/<pid>/as`.

`firmware/` holds the unpacked images (`make firmware`); `tools/ghidra.sh export <binary> out/ghidra/<name>.c` writes
Ghidra's decompile of a whole binary, `tools/ghidra.sh decompile <binary> <addr>...` single functions.

## Build

`make` (inside `nix develop`, or `nix develop -c make ...`) drives every build. Each component has its recipe in
`src/<dir>/build.sh` and its target in `src/<dir>/build.mk` (name, output file, extra source dirs, `.orig`:
the firmware file it rebuilds, which also places it in `make fw`); the root `Makefile` only includes those. Every target builds
into its own `out/build/<target>/` and reruns only when its sources, `layout/<name>.*`, the tools its script uses or
the toolchain change. `<name>-verify` builds and checks the output against the firmware file's sha256 in
`layout/firmware.sha256` (every file of the unpacked K0257 images), so it needs no firmware copy and fails when the
build is not byte for byte (`-k` keeps going).

| Target | Builds |
|---|---|
| `all` (default) | every whole-binary component (`WHOLE-BINARY.md`) |
| `<name>` | one component, e.g. `make libmmap` |
| `<name>-verify`, `verify` | one or every component, checked against `layout/firmware.sha256` (a component with `.differs`, `lsd`, reports a difference without failing) |
| `<binary>.ref`, `trees` | the asmtree builds (Building a binary from source) |
| `qnx-<name>` | a program from `qnx/<name>/` |
| `fw` | the firmware update (below) |
| `fw-verify` | `verify`, then `fw` checked against the stock package's sha256s in `layout/fw.sha256` |
| `list`, `clean` | the targets; remove `out/build/` |

## Firmware from source

`make fw [FW_PKG=<dir>]` builds every component that rebuilds byte for byte (the whole-binary builds of
`WHOLE-BINARY.md`), puts them into the stock
K0257_6 update (`fw/`, see Setup) with `tools/pack_fw.sh` and writes it to `out/build/fw/card/`;
everything else stays the original. `version.txt` sets `metainfo2.txt`'s `release` and the ifs-root and efs-system
`Version`; it holds the stock values (`HNav_EU_K0257_6_D1`, 1076, 1076) until an image changes. `make fw-verify`
runs every component's `-verify`, then checks every file of `out/build/fw/card/` against the stock package's sha256s
(`layout/fw.sha256`). `lsd.jxe` cannot be byte identical (Java HMI below), so `ifs-root.ifs` and `metainfo2.txt` are
reported as differing without failing; everything else is identical.

Both images are packed by QNX's own `mkifs`/`mkefs`: openQNX `utils/m/mkxfs` (6.4.0) built for the host with the
QNX 6.3.2 headers and `patches/mkxfs/`. The flake builds it (`nix build .#mkxfs`, i686 like QNX's host tool, with
`$QNX_INCLUDE` and `qnx/boot`) and `nix develop` puts `mkifs` and `mkefs` on
`PATH`. Files can change size.

| Image | Unpack to staging tree + buildfile | Pack |
|---|---|---|
| ifs-root | `tools/ifs_tree.py <image.ifs> <dir>` | `tools/mkifs.sh <dir> <out.ifs>` |
| efs-system | `tools/efs_tree.py <image.efs> <dir>` | `tools/mkefs.sh <dir> <out.efs>` |

Unpacking the stock image and packing it again gives the stock image byte for byte. The buildfile lists every entry
in image order with its stock uid, gid, permissions and mtime; `SOURCE_DATE_EPOCH` sets the root's mtime (mkxfs's
`time(NULL)`).

ifs-root specifics:
- The startup program is only in the image as bytes; `ifs_tree.py` wraps them in a one-segment ELF linked where
  they run, and procnto is passed as the processed ELF from the image. Both are bootstrap files whose "linker" is
  `cp`, since they are already linked in place.
- The boot script is decompiled to buildfile syntax (every environment variable written on its command).
- Data files are `+page_align`; executables are `data=copy` unless the image marks them run-once (`data=uip`).
  Shared-library soname links are left to mkifs's autolink.
- The executables and libraries are mkifs's own output, so mkifs runs on them a second time; only `p_paddr` (the
  file's place in the image) changes when a file moves.
- `ifs.fixups` restores bytes mkifs does not produce: the startup header's `zero[1]` (`0x10000000`, set after mkifs
  in the firmware) and uninitialised padding after the mountpoint and the root's empty name; `tools/ifs_fixup.py`
  applies them and recomputes the checksums.

`patches/mkxfs/` makes 6.4.0 mkxfs produce what the firmware's 6.3.2 mkifs did, plus two attributes for the round trip:

| Patch | Change |
|---|---|
| `mkxfs-mtime-attr` | `mtime=` file attribute (links and directories otherwise get `time(NULL)`) |
| `mkxfs-source-date-epoch` | `SOURCE_DATE_EPOCH` replaces `time(NULL)` |
| `mkxfs-keep-entry-order` | links and directories keep their list position (page aligned) instead of being sorted into holes |
| `mkxfs-keep-section-order` | kept sections (`QNX_info`, `QNX_usage`) keep their order instead of being reversed, so processed files pass through unchanged |
| `mkxfs-note-untouched` | `PT_NOTE` headers are left as they are and not copied, as 6.3.2's `copy_elf` does (its size still counts) |
| `mkxfs-startup-no-page-pad` | the startup program is not padded to a page |

## Java HMI (lsd.jxe)

`lsd.jxe` is a J9 2.3 ROM image (Foundation 1.0, startup class `de.dreisoft.lsd.LSD`) holding the HMI and the
libraries it runs on. `tools/lsd.py` rebuilds it as a jar:

```sh
tools/lsd.py gen       # out/lsd/orig.jar: the image as class files; CFR/Procyon output (--no-decompile: orig.jar only)
tools/lsd.py ref       # out/lsd/ref: library classes, resources and orders from the image
tools/lsd.py build     # out/lsd/lsd.jar and out/lsd/lsd-jar.sh
tools/lsd.py jxe       # out/lsd/lsd.jxe: lsd.jar romized like the original image
tools/lsd.py compare   # every rebuilt class against the original (out/lsd/compare.txt, methods.txt, locks.txt)
tools/lsd.py check src/lsd/<File>.java    # the same for single files (also src/lsd-harman/), -d for the javap diff
```

`make lsd` runs `ref`, `build` and `jxe --vendor` into `out/build/lsd/lsd.jxe`, which `make fw` packs into ifs-root;
`make dsitracer` builds `DSITracer.jar` (byte identical) against that build's `lsd.jar` for efs-system. What they take
from the original image `ref` extracts from the firmware's `lsd.jxe`: `out/lsd/ref/blobs/` holds the library classes
and the resources (string tables, `JXE.MF`) as they are in the image; `out/lsd/ref/lsd.entries` is orig.jar's entry
order and `out/lsd/ref/lsd.{classes,members,nas,strings,used,kinds}` are the orders `jxe --vendor` reproduces (ROM class order, member
classes, name-and-signature blocks, the string area and the strings each class uses, kind-run streams).
`compare`, `check` and the other matching tools still read `out/lsd/orig.jar` and the firmware image.

| Part | Packages | In lsd.jar |
|---|---|---|
| HMI | `de.audi` (`src/lsd/`) | compiled from source (Sun javac 1.4.2, `-source 1.2 -target 1.1 -g`) |
| HMI, Harman | `com.harmanbecker`, `org.dsi` (`src/lsd-harman/`) | compiled from source (Sun javac 1.5.0, `-source 1.2 -target 1.1 -g`) |
| Libraries | `java`, `javax`, `com.ibm` (IBM J9 class library), `org.osgi`, `de.dreisoft` (3SOFT OSGi framework), `fi.hybrid` (Hybrid Graphics) | the original classes, unchanged (`out/lsd/lib.jar`) |

`src/lib/` holds the library sources for reference only: IBM's Harmony contribution (HARMONY-14, the Java 1.4.2 library
J9 is built from) where it compiles equivalent to the firmware, decompiled code elsewhere. `src/lsd-stubs/` declares
two classes the HMI references but the image lacks; they are compile-time only.

`compare` grades each class: identical code, identical control flow (layout, local slots), equivalent statements
(`tools/lsdsem.py`: blocks rebuilt as expression statements, temporaries folded only where evaluation order is kept,
compiler idioms normalized, control flow compared by bisimulation), or differ. `locks.txt` lists calls, field writes,
`new` and `throw` whose lock, loop or exception handler context changed; it must stay empty. `compare --jxe` grades
`out/lsd/lsd.jxe` (from `jxe`) unpacked by jxe2jar instead of `lsd.jar`, so both sides went through the romizer and
jxe2jar.
`tools/lsdmut.py [N]` checks the comparator itself: it breaks N equivalent rebuilt methods (constants, calls, fields,
casts, branches, switch targets, handlers) and lists in `out/lsd/mutmissed.txt` the breaks still graded equal; those
must all be no-ops (casts of `null` or of an operand already of that type, dead stores, equivalent branch targets);
`tools/lsdmutcheck.py` proves each from the bytecode.

Every HMI method compiles identical, layout-equal or equivalent. `DSILog.java` alone is compiled with `-target 1.4`:
its inner classes store the outer instance before calling the superclass constructor, which javac does from 1.4 on;
the image keeps no class file version.

`lsd-jar.sh` is the firmware's `lsd.sh` starting `j9 -jcl:foun10 -Djava.ext.dirs= -Xbootclasspath:/lsd/lsd.jar ...
de.dreisoft.lsd.LSD` instead of `-jxe:/lsd/lsd.jxe`; classes then load from the jar into RAM instead of the ROM image.

`lsd.jxe` from `tools/lsd.py jxe` replaces the firmware's image as is (`lsd.sh` unchanged, classes mapped from the ROM
image). It is built by IBM's own romizer: `jar2jxe` 2.3 from WEME 6.1 for Windows CE ARM (in the jxe2jar checkout), run
by `tools/jar2jxe.py`, a user-mode emulator (unicorn) serving its COREDLL calls; it reproduces the jxe2jar test image
made on the WM5 emulator byte for byte. Constant pools are rebuilt first (`tools/JxeCompact.java`, javassist): the
pools jxe2jar reconstructs carry entries the original class files did not, which the romizer keeps. Classes go in in the
original image's order and member classes in its `InnerClasses` order (`out/lsd/ref/lsd.classes`,
`out/lsd/ref/lsd.members`), so unpacking the result with jxe2jar and building again gives the same image. This jar2jxe build
always writes `posIndependent 0`; the image has no absolute addresses (`-locate` changes no byte), so the manifest is set
to 1 as in the original. The step ends with a layout comparison against the original image when it is there.

## Layout

| Path | Contents |
|---|---|
| `PLAN.md` | Open work |
| `WHOLE-BINARY.md`, `JAVA-BYTE-MATCH.md` | Procedures for rebuilding a native binary or Java code byte for byte |
| `PSSBSSProcess.md`, `mme-becker.md`, `iofs-pfs.md`, ... | Working notes and parked functions of the binaries still partly in asm |
| `src/README.md` | What each rebuilt component does |
| `tools/` | Toolchain builds and matching tools |
| `src/<binary>/` | Reference sources: C reconstructions and extracted assembly/strings of the functions we touch |
| `src/lsd/`, `src/lsd-harman/`, `src/lib/` | Java HMI sources (Audi, Harman) and library reference sources (see Java HMI) |
| `patches/gcc/` | Changes to GCC that reproduce QNX's compiler (and host-build fixes) |
| `layout/` | Function extents per binary from Ghidra (input to the generated tree) |
| `fw/` | The stock K0257_6 update (link to `.#fw-k0257` or a copy, ignored) |
| `firmware/` | Its unpacked images, from `make firmware` (ignored) |
| `out/`, `.cache/` | Build output, fetched sources and toolchains (ignored) |
