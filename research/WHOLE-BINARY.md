# Rebuilding a whole firmware binary from C

The procedure for turning a firmware binary into C sources that rebuild the file byte for byte (`make <name>`, checked by
`make <name>-verify`). A finished binary's recipe is its `src/<dir>/build.sh` and its sources, and `src/README.md` says what each
one does; this file holds only what helps with the next binary. The binaries still partly in asm are in `PLAN.md`;
each has a file of its own for build facts and parked functions (`PSSBSSProcess.md`, `mme-becker.md`, `libhybrid.md`).

## 1. Pick a binary

- Prefer `efs-system` executables: they keep section headers, often `.symtab`, and `.comment`. Check with
  `readelf -SW`, `readelf -p .comment`, `readelf -sW`.
- ifs-root files went through mkifs: no section headers, `p_paddr` relocated, file padded to pages.
  `tools/mkifs_strip.py` redoes that after the link (section 6). Without `.symtab`, names come only from `.dynsym`;
  section symbols in a shared library's `.dynsym` (ld 2.16.1 writes one per alloc PROGBITS/NOBITS section except
  `.got`/`.plt`) give the section indices, hence the section list (`.rela.data`/`.rela.got` = `-z nocombreloc`, an
  orphan empty `.note` after `.rodata`, `.sbss` between `.got` and `.bss`).
- Harman's ifs-root libraries (`libpal_*`, `libsac`): GCC 3.4.4 `-Os -fPIC -ffunction-sections -fno-gcse`, one
  translation unit (string literals shared between functions); `static inline` helpers are inlined without a
  standalone copy (3.3.5 at `-Os` does not inline them). `-ffunction-sections` shows as zero fill (ld) between a
  function without literal pool (2-byte aligned section) and the next one with a pool (4-byte aligned). Their
  `.data` starts with crtbegin's `p.3` and `__dso_handle` (self pointer) and ends with `__fpscr_values` and crtend's
  `p.3`: shared libraries get `__set_fpscr` from libgcc although nothing calls it, and a `-u __set_fpscr` would
  export it, so the shared crtbegin variant carries an undefined `__set_fpscr` instead. Their `.fini` is 0x8c bytes
  (executables 0x72): the shared crtbegin's `.fini` is 32-byte aligned (gas pads its end with `nop`s) and the shared
  crtn has no leading `nop` (`--defsym SHARED=1` on all four crt objects).
- A string literal twice in `.rodata` marks a translation-unit boundary: GCC 3.4 shares identical literals within a
  unit, and its plain `.rodata` (no `SHF_MERGE`) is not merged across objects by ld. The second copy belongs to the
  first unit after the boundary (libpal_core: `"timerThread"` in the thread-name table and again for the timer
  thread, so the timer code and everything after it are separate units). With `-ffunction-sections` the split only
  changes `.rodata`; pick names and boundaries by topic. QNX's 2.95 shares literals within a unit the same way
  (iofs-hbextdrive: a second `"changer"` and `""` split the device code from the driver unit). A function address
  taken `@GOTOFF` (`mov.l .L,r1; add r12,r1`) is a `static` function of the taker's own unit, so the taker sits in
  that unit even when no literal says so; a `@GOT` address is a global.
- 2.95 `-fPIC` sets up `r12` (and saves it) in a function that never uses it when the source had a dead reference
  such as `if (0) fs_log("", 5, "");`: expanding the call marks the PIC register used before jump optimization
  deletes it. Reuse a literal the unit already has so `.rodata` does not grow.
- Zero words in `.data` that no code references are unused initialized statics (`static int x = 0;` with
  `-fno-zero-initialized-in-bss`); GCC 3.4 emits them anyway, in definition order.
- Referenced globals of a GCC 3.4 `-Os` unit come out in reverse definition order (ejecthandler: define them
  last-first), zero ones in `.data` too with `-fno-zero-initialized-in-bss`. File-static `.bss` variables
  (`.local`/`.comm`) in a unit-at-a-time GCC 3.4 C++ object come out in reverse definition order as well; when a
  later unit's `.bss` word appears just ahead of the preceding unit's `.bss`, check whether the functions owning the
  preceding unit's `.bss` actually open the later unit (vdev-flexgps `GpsNormalizer`'s `setTxFunction`..`sendUbx` and
  `s_sensorsIdent`/`s_rx`/`s_tx`). A dead `if (0) (void)typeid(T);` (with `namespace std { class type_info {}; }`)
  emits only `T`'s linkonce `_ZTI`/`_ZTS` without adding any code or vtable.
- `linkso.py` opens each unit with `.global` for the late `.dynstr` names up to the last one the unit uses, so a
  name ld met through an asm unit's PC-relative call (devn-mlb's `__hwi_find_string` before `strcmp`, defined in
  a unit after slog) still comes first.
- An object linked after some shared libraries shows in `.dynstr`: its imports come after those libraries' sonames
  and before the later ones' (libpal_core: `shm_open`, `tzset` of the non-PIC hbsystime object between
  `libsocket.so.2` and `libasound.so.2`, so it goes after `libsocket.so.2` on the link line). Its `.text` still
  follows the other objects in link order.
- `.debug_*` sections (HDDSpinDown, libsysutil.so, ShowDisplayables) mean the DWARF must match too (paths, lines):
  harder. Without symtab (tagit, dloader, mmi3g-flashctl, hbhogs, dcheck) the link is easier but the C has no names.
- Statically linked SDK libraries (libgf in ShowVideoMemory) show up as extra FILE symbols with `gcc2_compiled.`
  and a `.comment` string per object; QNX's own libraries say `2.95.3qnx-nto.20030930`, Harman's 2.95 code `2.95.3`.
- Siblings built from one SDK library share
  its objects byte for byte (testapp-file and testapp-rip: `src/iomedia-client/`); compare function sizes in
  `.symtab` first and reuse the sources. Stripped binaries too: io-media-nvidia's MPEG audio parser is mme-becker's
  `mpega_*` code, recognisable by equal function sizes and log strings, and the becker sources matched as they are
  (only the names, data addresses and flags change) where independent drafts had been parked.
- `QNX_usage`/`QNX_info` sections, an unaligned `e_shoff`, `.shstrtab` last, `p_paddr` 0 outside `PT_LOAD` and a
  `PT_NULL` header where ld wrote the empty `PT_NOTE` mean a QNX usemsg post-link pass (testapp-*, see section 6).
  Its `.symtab` keeps ld's section indices, so section symbols 22-24 seem to name `.symtab .strtab QNX_usage`
  (ld wrote them for `.shstrtab .symtab .strtab`).
- Old-layout PIC shared libraries (libmmap.so.1) have Harman's 2.95 code shape: a frame pointer, `nop` delay
  slots, 32-byte function alignment (`.align 5` from `-m4`, padded with `nop`s), and call targets loaded into `r1` just
  before the call. Calls go `mov.l .L,r1; bsrf r1` with `.long f@PLT-(.LPCS+2-.)`, and `r12` is set up with
  `mova; mov.l; add r0,r12` between the register pushes and the frame. Their `e_flags` is SH2 (`bsrf`, and no libgcc
  object). The PLT has the QNX 12-byte shared entries (`mov.l 1f,r0; mov.l @(r0,r12),r0; jmp @r0; nop; .long
  gotoff`) behind a 28-byte PLT0 that holds one such entry with offset 0 and zeros. The relative relocs come
  unsorted (crtend's first) and there is no `RELACOUNT`: `-z nocombreloc`. `.data` starts with crtbegin's `p.3` and
  `__dso_handle`, but nothing imports `__set_fpscr`. With QNX's `slog.o` linked in (libjprof: `_slogfd` in `.data`
  between the two `p.3`, a 0x72-byte `.fini`), the runtime is libmamacfilter's: no `__dso_handle`, `crti crtbegin
  crtend` unpadded, `crtn` without `SHARED`, `slog.o` after `libc.so.2`.
- QNX's MME io-fs drivers in ifs-root (`QNX_info` with `HOST=ccbuild USER=builder`: `iofs-*.so`) are in scope like
  mme-becker; QNX's own `lib*.so` (libmmedia) are not (`CLAUDE.md`). iofs-usb-ipod.so is QNX's own 2.95 at `-O -fPIC -fno-delayed-branch` (frame pointer,
  32-byte label alignment after barriers, no body insns in the prologue; `-O2` schedules them in), old link layout
  with libmmap's runtime minus `__dso_handle` (libi2c-hbfpga's crt recipe), `e_flags` SH2 (assemble without
  `--isa`). Only `iofs_module` is in `.dynsym`, `_init`/`_fini` are missing and `_DYNAMIC`/`_GLOBAL_OFFSET_TABLE_`
  are local: an anonymous version script `{ global: iofs_module; local: *; };`. The first `PT_LOAD` ends at the
  empty `.note`'s 16-aligned address, as ld wrote it: `tools/qnx_info.py --no-trim`. iofs-ser-ipod.so adds 2.95's
  `__sdivsi3_i4`/`__udivsi3_i4` after the last function: `qnx/libgcc/lib1funcs-3.4.s` with `--isa=sh4 --defsym
  L_<name>=1` gives the same bytes, archived in address order before `libc.so.2`.
- A QNX MME library whose code is also statically linked into an MME binary (libaoi.so.1 and libmmfilter.so.1 against
  mme-becker's AOI and `src/mmf`) is the same objects compiled `-fPIC`, plus what that link left out. PIC can change
  register allocation where the non-PIC copy matched: pick a source shape that gives both (`mmf_mra.c`'s increments in
  the `for` header) and check the non-PIC `.s` is unchanged. PIC struct copies call libgcc's `__movstr_i4_*` through
  the PLT (they are exported): `_movstr_i4.s` goes in `libgcc.a`, assembled without `--isa` (SH2 `e_flags`) and with
  `--no-pad-sections`. The `.rela.plt` names which entry is called, `_even` or `_odd`, and so the copy size: `r6` is
  `bytes / 8 - 1`, plus 4 bytes for `_odd`.
- Two link layouts exist. New (getTime): `.rela.dyn`, `.ctors .dtors .dynamic .data .got`, 28-byte PLT entries,
  `crt1` locals first. Old (fileset; `.rela.bss` also in testapp-file, testapp-rip, ShowVideoMemory, fdisk, vi,
  qkcp, mmecli, dloader): `.rela.bss`, `.data .dynamic .ctors .dtors .got`, 12-byte PLT entries with zero GOT slots, `FLAGS_1 NOW` without `BIND_NOW`,
  `_GLOBAL_OFFSET_TABLE_` exported as `ABS` in `.dynsym`, locals in the order `crti crtn crtend crt1 crtbegin ...`.
  Old-layout binaries use the fileset recipe (section 3). `.rela.bss` alone is not the old layout: ld 2.16.1 with
  `-z nocombreloc` writes it into a new-layout link too (showScreen: 28-byte PLT, `BIND_NOW`, `.ctors .dtors
  .dynamic .data .got`); check the PLT entry size and section order.
- A third, older layout (eject-cd, built 2003): `.data .ctors .dtors .got .dynamic`, no `.sbss`, `_etext` exported ahead
  of `.fini`, `.dynamic` ending at its `DT_NULL` without `FLAGS_1`, no shared string tails in `.dynstr` and a PLT0 that
  loads both GOT words before its jump. ld 2.15 gives it with an edited copy of its own link script,
  `tools/ld_old_dynamic.py` and a `--poke` for PLT0. Its crti `.fini` has no alignment, crtbegin's is 32-byte aligned.
- C++ shows only indirectly in a stripped binary: a weak `isprint` in `.dynsym` (QNX's `<ctype.h>` defines it as an
  `inline extern "C"` function for C++, emitted out of line at `-O0`), small out-of-line inlines after `main`
  (`rindex` from `<strings.h>`), assignments in conditions that reload the stored value (C++ assignments are lvalues),
  and `const` objects behind the string literals in `.rodata` (emitted at the end of the file although the code uses
  them as immediates). A second `.comment` entry can be a libgcc object (`__floatdisf` for unsigned 64-bit to
  `float`).
- Signs of `-O0`: a frame pointer, every variable on the stack, 2-byte function alignment inside an object and a `nop`
  before the next object's 4-byte aligned `.text`. `-g` is invisible in an ifs-root file except as seven more section
  symbols in `.dynsym` (`.debug_*`).
- Harman's logging helpers (`hb_slog*`, `hb_error/warning/info`, process start/stop events, the `QNX_info` lookup;
  `src/readsmart/hblog.c`, GCC 2.95.3 `-O0 -g`) are shared by many 3G High binaries (dev-videoctrl, srv-hddmgr,
  vdev-flexgps, ...): compare the first functions of the next binary against it. The 3.4.4 `-O2` copy
  (`src/proc_scriptlauncher/hblog.c`) also sits in 2008 QNX 6.3.2 tools (wrhex), there with `-fno-regmove`,
  `-fno-gcse-lm` for `main`, QNX's later `slog-1.17-nopic.s`, `SHARED=1` crt objects and the firmware libc's
  own import sizes (`sdk2.sizes`).

## 2. Read the object structure from the symbol table

- `STT_FILE` symbols name the objects (`getTime.c`, `hbsystime_shm.c`, `libgcc1.S`, the QNX `crt*.S`); objects
  without a FILE symbol (QNX `crtbegin`/`crtend`) are recognisable by their locals.
- `gcc2_compiled.` marks a GCC 2.x object; `.comment` lists the compilers (`GCC: (GNU) 2.95.3`, `3.4.4`). Each
  object compiled by GCC contributes one `\0GCC: ...\0` string; the SDK objects contribute none.
- ld writes each input object's locals when it first meets one of the object's sections while walking the
  output sections in order (`.interp`, `.note`, ..., `.init`, `.plt`, `.text`, ...), not in link order. So the
  local symbol order tells which sections each object has (`crt1` and `crtn` have an empty `.note`, `crti` does not).
  The same walk orders the dynamic relocations of a `-z nocombreloc` link: crtend's `.data` word comes first
  (through its `.init`), then every object in link order, since gas gives each one an empty `.text`. Relocations of
  low `.data` listed after those of higher `.data` mean an object without any `.text` section linked first
  (devn-mlb: its `io_net_dll_entry` data after libdrvr's `nic_drvr_opts`); `objcopy --remove-section .text` makes one.
- A trailing local `*ABS*` symbol marks exactly the objects whose assembly has a `.long` of a plain constant
  (`crt1` `0xc0000`, `crtbegin` `-1`, `crtend` `0`, `libgcc1` `0x40000`, a GCC literal pool with `.long 32768`); objects
  with only `.short` constants or symbol `.long`s have none. Add it with `objcopy --add-symbol '*ABS*=0,local'`. gas
  2.12 still wrote it itself.
- The object owning `.interp` (ld's dynobj: the first input whose relocs need dynamic sections) has its locals
  written first.
- `name.N` locals are function-scope statics. GCC 2.95 numbers them with one counter that takes 3 per function
  definition (`__FUNCTION__`, `__PRETTY_FUNCTION__`, ...) and 1 per static, so `devio.27`/`parts.172` give the
  number of function definitions before them, including inline ones never emitted (testapp-file needed one extra:
  the unused inline `iom_event_size` in `iomedia.h`). Such arrays get no `.size` (symbol size 0).
- A non-alloc `.ident` section with `file.c $Rev: N $` strings and no symbol comes from QNX's `__SRCVERSION` macro
  (`asm(".section .ident ... .previous")`), one string per object in link order. In an ifs-root file the strings are
  lost and it shows only as a second zero-address section symbol in `.dynsym` next to `.comment`'s (ld 2.15 writes a
  section symbol for every output section). Three such symbols instead of one (`.comment`, `.stab`, `.stabstr`) mean
  the objects were compiled with `-g`.
- `.dtors`/`.ctors` entries between `-1` and `0` are `__attribute__((destructor/constructor))` functions.
- Code padding: gas pads the end of a section to its alignment with `nop` (`0x0009`); ld pads between input
  sections with the output section fill (zero). Zeros between functions mean an object boundary.
- Undefined dynsym entries carry the sizes of the SDK's link-time `libc.so`, which differ from the firmware's
  runtime libc (`munmap` 92 vs 44). `layout/so/sdk<N>.sizes` holds each SDK's sizes that differ from the firmware
  library (`sostub.py --sizes-from`); `sostub.py --imports <original>` prints a binary's own, to find its SDK.
- Check `iofunc_mount_t` and `iofunc_funcs_t` against the original's `.data`: 6.3.0's `iofunc_funcs_t` has two
  callbacks (`nfuncs` 2), our header's five. The extra words shift everything behind it.
- A program-defined symbol that the firmware libc also defines (`main`, `_btext`, `__set_fpscr`,
  `__fpscr_values`) is exported in `.dynsym`; so is anything reached through the GOT.
- A libgcc helper after the last function and in `.dynsym` that no program code calls (`__sdivsi3_i4` in motif) is
  pulled in by an earlier `DT_NEEDED` library that imports it: link `libgcc.a` after that library and before
  `libc.so.2` (the driver's `-lecpp-ne -lgcc -lc` order).
- `QNX_usage` is the `__USAGE` block byte for byte, including a leading empty line, tab indents, tab-only lines and
  trailing spaces: copy it from the original's section instead of retyping it.
- A C function or global with the name of something a linked library exports goes into the executable's
  `.dynsym` (ld exports a regular definition that a shared library also defines): mme-update's helper
  `pathmgr_link` clashed with libc's. Name such helpers something the libraries do not export.
- Every `DT_NEEDED` library counts, not only libc: `_init`/`_fini` in `.dynsym` come from a library that defines them,
  and `.dynstr` lists names in the order ld meets them, library by library (HDDSpinDown: `libgf.so.1`, then the
  libgf imports the program shares, ..., then `libc.so.2` and the rest). Link a `sostub.py` stub of each firmware
  library (`layout/so/<name>`, its dynamic symbol table written by `sostub.py --dump`) in the `DT_NEEDED` order; weak undefined symbols stay weak in the stub, so the link does not fail on them.
- Each `.dynstr` block after a `DT_NEEDED` string first lists, in that library's `.dynsym` order, the names it
  defines or imports that earlier inputs referenced, then the names that objects linked after it reference, in
  their order of first reference (`.text` order). So a run of names sorted by first reference shows an object range
  linked behind that library, and the blocks bound where objects and libraries interleave on the link line
  (io-media-nvidia: `A libasound B libsocket B2 libaoi libmmedia C libstdc++ libm libgcc libc slog`). A name
  missing from the block where the firmware library would put it means the link-time library was another
  version: give the firmware library's stub that version's symbols (`soshdr.py --undefine-from`, `--drop`, as
  io-media-nvidia's libasound).
- crtbegin's `.fini` is 68 bytes and its `.data` 4 in a 6.3.0 link (mme-update), 96 and 8 with `SHARED=1`; the
  `.rodata` start after `.fini` tells them apart.
- `-ffunction-sections` shows in the asm as two zero bytes before a function that has a literal pool (sections with a pool
  are 4-aligned, others 2), not as an object boundary. `-fdata-sections` puts a file's tables behind all its literals.
  Strings nothing refers to, or a `.dynsym` name without a relocation, are left from functions `--gc-sections` removed:
  write the function where its strings sit and discard its section (`-drop=`, `tools/drop_sections.py`), and place the
  name with a `namepos` in any asm unit, a pad included.
- To go from one object per function to one per source file, compile the file whole and look for its `.rodata` in the
  firmware: every break is a function out of order, a table to define, an included file or a missing constant. A shared
  string ahead of the function that uses it is a file-scope `static const char *const x = "...";`. Tables ahead of names
  in reverse order mean the file was built with `-funit-at-a-time`, which emits globals last definition first.
- `--gc-sections` (with `-ffunction-sections` objects): an empty `.text` range at address 0 in `.debug_aranges` (the
  relocation against a removed section), no `.note` output section although `crtn` has one, and an object's locals
  written before `crtbegin`'s although it comes later on the link line (its first kept section is `.text.<fn>`,
  `crtbegin`'s is `.fini`). With `-fdata-sections` only: the strings of a global table nothing uses sit in
  `.rodata` without the table (srv-starter-ClientQNX's state-name arrays).
- `_DYNAMIC` after the second library's soname instead of inside the first library's block: the link-time copy of
  the first library had no `_DYNAMIC` in `.dynsym`. ld 2.17 leaves it out of a stub (srv-starter-ClientQNX's
  libsocket).

## 3. Toolchain

- Every toolchain is a flake package (`nix/toolchains.nix`) with its `patches/` applied, and `nix develop` exports
  its path: `$BINUTILS_2_13_2_1`, `$BINUTILS_2_15`, `$BINUTILS_2_16_1` (`gas/as-new`, `ld/ld-new`, `binutils/ar`),
  `$GCC_2_95_3`, `$GCC_2_95_3_QNX_NTO`, `$GCC_3_3_5`, `$GCC_3_4_4` (`gcc/xgcc`, `gcc/cc1`, ...),
  `$GCC_3_3_QNX` and `$QNX_INCLUDE` (the QNX 6.3.2 headers, `.cache/qnx-target/usr/include`: `qnx/include` plus
  libstdc++ from the 3.3 branch per `qnx/libstdc++-headers.txt`). Changing a patch rebuilds the toolchain; `.#binutils-2_17` and `.#gcc-3_4_6` are there for comparisons.
  `tools/seed_sources.sh` adds the source archives in `.cache/src` to the Nix store so nothing is downloaded.
- `qnx/include` holds every QNX header a build reads: openqnx or BSP headers brought to the 6.3.2 code, each code
  line on its 6.3.2 line number (`-g` line info, `__LINE__`). A build that needs a header not there fails on it.
- binutils 2.16.1 (target `sh-unknown-nto-qnx6.3.0`, built with `-D__QNXTARGET__` for the 0x1000 page size). `patches/binutils/binutils-2.16.1-hide-got-symbol.patch` makes `_GLOBAL_OFFSET_TABLE_` a
  local hidden symbol like the firmware's linker. 2.17 was tried and rejected: it drops the empty `.note`/`.sbss`
  output sections and does not export `_btext`.
- Old link layout: ld 2.15 (`$BINUTILS_2_15`). 2.16 moved `.ctors`/`.dtors`/`.dynamic` ahead of
  `.data` (relro), so the old section order needs 2.15 or earlier; unpatched 2.14 gave the same layout as 2.15. `binutils-2.15-nto-now-plt.patch` reproduces the QNX linker: with `-z now` it sets only `DF_1_NOW` and
  writes 12-byte PLT entries (`mov.l 1f,r1; mov.l @r1,r1; jmp @r1; nop; .long got`) leaving the GOT slots zero.
  `-z nocombreloc` gives `.rela.bss`. Link the libc stub with ld 2.15 too: its export of `_GLOBAL_OFFSET_TABLE_`
  makes the executable export it (as `ABS`), as in the firmware. `binutils-2.15-host-relax-table.patch` only lets
  2.15 gas build with a modern host compiler; gas 2.16.1 is still used for assembling.
  `binutils-2.15-strtab-last4-merge.patch` puts back the 2.14 `elf-strtab.c`: the QNX linker shares string tails
  through a last-4-characters hash on strings sorted longest first (`printf` points into `snprintf`), 2.15
  sorts reversed strings instead (`printf` points into `fprintf`). Only visible when several symbols end in the
  same longer tail; fileset and getTime are unchanged.
- `binutils-2.15-sh-got-reference-order.patch`: the QNX linker gives global GOT entries their offsets in order of the
  first GOT reference (input order), as pre-refcount binutils did in `check_relocs`; 2.15 assigns them while walking
  the symbol hash table, which still decides the order of `.rela.got` and so is kept for that. Only visible with two
  or more global GOT entries (libmamacfilter); every other ld 2.15 binary is unchanged.
- `binutils-2.15-sh-got-undef-dynamic.patch`: the same `check_relocs` also made an undefined symbol dynamic at its
  first GOT reference, so GCC crtbegin's weak `__deregister_frame_info`/`__register_frame_info` open `.dynstr`,
  ahead of the first library. Shared links record every symbol earlier anyway; the other ld 2.15 binaries are
  unchanged.
- `binutils-2.15-sh-shared-func-plt.patch`: in a shared object the QNX linker gives every imported function it
  references a PLT entry, also one only reached through the GOT, as pre-refcount binutils did in
  `adjust_dynamic_symbol`. Shows as a `JMP_SLOT` next to the `GLOB_DAT` of a function passed as a pointer and never
  called (libqdb_cldr's `sqlite3_free` destructor); every other ld 2.15 binary is unchanged.
- `binutils-2.15-nto-now-plt.patch` also covers `-shared -z now`: 12-byte PIC entries through `r12` and a zeroed
  28-byte PLT0 whose first 12 bytes are the entry template, with zero GOT slots as in executables.
- `$GCC_2_95_3` is QNX's own GCC 2.95 branch, unpatched (`tools/gcc/branches/gcc_2_95_branch` r1818 of Foundry27's
  `core-dev-tools` SVN, rebuilt from FSF 2.95.3 with `patches/gcc/qnx-branch/`: identical to the export in all that
  is built or read, docs, tests, other languages and targets left out), configured `--target=ntosh`,
  `--enable-haifa` and `--enable-languages=c,c++` (QNX's build-hooks settings), on an i686 host: built on x86_64
  its float emulation writes every `.double` as 0. It is the compiler of Harman's 2.95 binaries: `.ident "GCC: (GNU) 2.95.3"`, no `__main`
  call in `main`, SH PIC (`-fPIC` fixes `r12` and implies `-fno-function-cse`, calls `bsrf` to `f@PLT`, the GOT
  loaded with `mova`/`mov.l`/`add`, string literals `@GOTOFF`), `divsi3_i4` clobbering `r0`-`r2`, `udivsi3_i4`
  `r0`-`r2`, `r4`, `r5`, and `long long` division through `sh.md` expanders calling `__divdi3_i4`/`__udivdi3_i4`
  (C routines in its `config/sh/divdi.c`). Its driver insists on `QNX_HOST` and `QNX_TARGET` and adds
  `-idirafter $QNX_TARGET/usr/include`, so the package's `xgcc` wrapper defaults both to an empty directory.
  The source tree keeps one timestamp for every file: GCC's generated files (`configure`, `c-parse.c`) then count as
  up to date and the build needs no autoconf or bison. The trees are `$GCC_2_95_QNX_SRC` and `.#gcc-3_3-qnx-src`.
- `$GCC_3_3_QNX` is QNX's GCC 3.3 branch (r1818, `3.3.6 (qnx-nto)`, FSF 3.3.6 with `patches/gcc/qnx-branch/`),
  `--target=sh-unknown-nto-qnx6.3.0`, C and C++, i686 host. Its export lacks the generated parsers, which current
  bison rejects: the package builds them with bison 1.875 (32-bit; 64-bit it crashes). Configure probes the
  assembler for features without caching them, so `--with-as` names gas 2.16.1: without it there is no
  `HAVE_GAS_SHF_MERGE` and string literals go to `.rodata` instead of `.rodata.str1.4`. It reproduces QNX's
  `3.3.1 (qnx-nto)` objects (6.3.2's Dinkumware `libcpp.a`, `src/libcpp`) byte for byte at `-O2` with qcc's C++
  defines and include order, `-fno-ident` plus the 3.3.1 `.ident`, and gas 2.13.2.1 without `--isa` (`e_flags` 1,
  the `*ABS*` symbol of an object with an exception table before `.comment`). With the version string `3.3.5
  (qnx-nto)` (`patches/gcc/qnx-nto/gcc-3.3.6-version-3.3.5.patch`) and `HAVE_AS_LEB128` undefined (LSDA lengths as
  `.byte`, not `.uleb128`) it also gives QNX 6.3.2's shipped 3.3.5 `cc1`/`cc1plus` code for all 1260 io-media-nvidia
  units, so it is the `-gcc=q3.3` compiler. The `3.3.1` objects had `HAVE_AS_LEB128`: their LSDA call-site format
  byte is `0x01`, which `tools/lsda_uleb128.py` sets in the `.s` (the entries are the same bytes).
  The same sources with `-fno-exceptions -D_NO_EX` give libcpp's no-exceptions build (vdev-flexgps): `_RAISE` calls
  `std::_Throw` (`throw.cpp`, which prints and aborts), `gccex.o` adds `exception::_Raise`/`_Doraise`, `operator
  delete` tail-jumps to `free`, and no LSDAs. A source shape has to suit both builds (`newop.cpp`'s `else`).
- `$GCC_3_4_4_SJLJ` is FSF 3.4.4 configured `--enable-sjlj-exceptions` with `HAVE_AS_LEB128` undefined and QNX's
  4-byte `bool` (`patches/gcc/psp3`), for C++ with exceptions from QNX 6.3.2 PSP3's 3.4.4 (srv-drvflsh): a `bool`
  member is a `mov.l` and a `bool` field passed on needs no `extu.b`; `__gxx_personality_sj0` and `_Unwind_SjLj_Register` calls,
  no `.eh_frame`, and every LSDA's call-site format byte `0x03` (`udata4`; with `.uleb128` it is `0x01`). Its
  `$GCC_3_4_4_SRC` tree has the runtime sources (`gcc/crtstuff.c`, `libstdc++-v3/libsupc++`, `gcc/unwind-sjlj.c`).
  Harman's C++ there takes the QNX C++ headers with `-nostdinc -nostdinc++ -I$inc/cpp/c -I$inc/cpp -I$inc`: as
  `-isystem` the sh-elf compiler wraps them in an implicit `extern "C"`, which breaks `<string.h>`'s C++ overloads.
  GCC 3.4's `crtbegin.o`/`crtend.o` (`.jcr`, `frame_dummy`, `__cxa_finalize` through the GOT, no frame registry)
  come from `crtstuff.c` with small shim headers (`src/srv-drvflsh/crtstuff`), `-O2 -fPIC -fno-delayed-branch
  -DCRTSTUFFS_O` plus libgcc's crtstuff flags and `-D_Bool=int`: QNX's compiler has a pointer-sized `bool`
  (`completed` is a `mov.l`).
- PSP3's C++ runtime builds from the same tree (`layout/srv-drvflsh.runtime`, shim headers in
  `src/srv-drvflsh/runtime`). libsupc++ and `cp-demangle.c` (`-DIN_GLIBCPP_V3`) are `-O2 -fPIC -fno-delayed-branch`
  with `_GLIBCXX_SJLJ_EXCEPTIONS` and weak gthreads (`SUPPORTS_WEAK`, `GTHREAD_USE_WEAK`: `__gthread_active_p` is a
  GOT load of `pthread_create`). Their LSDAs have the `.uleb128` format byte, unlike the Harman code
  (`lsda_uleb128.py`). Their `.data.rel`/`.data.rel.ro` data sits in `.data`; only cp-demangle's
  `.data.rel.ro.local` table is in `.data.rel.ro`. Their exports are weak. `unwind-sjlj.c` is non-PIC `-O2
  -fno-delayed-branch -fno-unit-at-a-time` with `HAVE_GTHR_DEFAULT` and without weak gthreads.
  `eh_exception.o`'s `std::exception` members are linked but unnamed, and every reference to them goes to the
  Dinkumware `gccex` copies.
- `$BINUTILS_2_17` links PSP3 executables (srv-drvflsh): no empty `.sbss` output section and no `_btext` export,
  unlike 2.16.1, with otherwise the same layout.
- gas 2.16.1 infers each object's ISA and can flag one `sh2a-nofpu-or-sh3-nommu` (code using `shld`/`shad`, output of
  `$GCC_2_95_3`), which ld 2.15 rejects as "File format not recognized": assemble with `--isa=sh3` (the merged
  `e_flags` stays SH3E from libgcc1) or, for `$GCC_2_95_3` output, `--isa=sh4`.
- QNX's own 2.95 (`$GCC_2_95_3_QNX_NTO`) differs from Harman's:
  leaf functions with a frame pointer do not save `pr` (the SVN branch saves it), the version is
  `2.95.3qnx-nto.20030930 20010315 (release)`, and `udivsi3_i4` clobbers `r2` (`patches/gcc/qnx-nto/`; both
  `__udivsi3_i4` calls in libgf load the address into `r3`). It is the compiler of QNX 6.3.0's own SH libraries
  (their objects carry that tag): the self-hosted 6.3.0 install's `ntosh/2.95.3/cc1`, run under QNX on the same
  `.i` files, gives the same code for all 34 nto2.95 objects, only with `.ident "GCC: (GNU) 2.95.3"`.
- A third 2.95 built mme-becker's static QNX libc objects and Gracenote's libraries: the branch's code without its
  `pr` save in leaves (the branch sets `regs_ever_live[PR_REG]` in `initial_elimination_offset`, FSF does not).
  Such a leaf is the branch's output with `-fcall-used-pr` (`pr` then counts as call-clobbered and is never saved;
  a non-leaf would lose its save too). A unit with both kinds lists its leaves in the cobjects flags as
  `-leaf=<function>,...`: the build compiles it again with `-fcall-used-pr` and
  `tools/ccsplice.py` puts those functions' bodies into the main compile's assembly, so the object, its statics,
  literals and data stay one unit (Gracenote's `deflate.c` and `trees.c`). The same splice gives one function
  another flag when only it differs from the unit's (deva-ctrl-hbfab's `find_version`, `-fno-strength-reduce`). An all-leaf object takes
  `-fcall-used-pr` among its flags. `$GCC_2_95_3_QNX_NTO` matches many of these leaves too, but not reliably: it
  has no haifa scheduler for `-O2` and differs in cse (`zcalloc` keeps `items * size` across a call).
- Zeros (not `nop`s) between objects in `.text` mean the objects' assembler did not pad the section end to its
  alignment; gas 2.16.1 does since 2.12. `binutils-2.16.1-no-pad-sections.patch` adds `--no-pad-sections` (as in
  later binutils). Objects of QNX's GCC 3.4 libgcc are
  `nop`-padded.
- `$GCC_2_95_3` has the SH PIC code generator and the
  haifa scheduler: use it for Harman PIC libraries built with QNX's 2.95 at `-O2` (libi2c-hbfpga). Signs: no frame pointer, register pushes
  interleaved with the first body insns and the `mova`/`mov.l`/`add r0,r12` GOT load, `bsrf` with `nop` slots
  (`-fno-delayed-branch`), statics as `mov.l .L,r0; mov.l @(r0,r12)` (`@GOTOFF`), globals through `@GOT`, labels after
  barriers 32-byte aligned. Flags: `-O2 -fPIC -fno-delayed-branch -fomit-frame-pointer`.
- QNX libc objects (`slog.o`) are `$GCC_2_95_3` at `-O2 -fPIC -fdelayed-branch -msmallpools`. The branch's
  `nto.h` adds `-fno-delayed-branch` to every compile, which a later `-fdelayed-branch` overrides; `-msmallpools`
  (QNX's own option) turns off the 32-byte alignment of labels after barriers. An object with filled delay slots and
  no `.align 5` after `bra`/`rts` came from this setting. libc.a's `popen.o` (mmelauncher, linked behind `libc.so.2`)
  builds from `$OPENQNX`'s `lib/c/1a/popen.c` at `-O2 -fno-delayed-branch -msmallpools`: `nop` delay slots, and its
  32-aligned `.text` aligns the executable's.
  The 6.3.2 libc.a linked into a static executable (vdev-flexgps) is the same recipe for most members. Put
  `$QNX_INCLUDE` ahead of openQNX's 6.4 `services/system/public` and `lib/m`/`lib/pm` headers (behind `lib/c/inc` and
  the source's own directory), or `malloc.c` and the resmgr sources pick up 6.4 structures. To find the members,
  compile every `lib/c` source that way and run `tools/objfind.py` on the lot; objects with identical code (`abs`/`labs`,
  `fseek`/`fseeko`, `printf`/`wprintf`) are told apart by the kernel call or name they reach. objfind matches
  whole sections, so a member with one changed function is missed: compile with `-ffunction-sections` as well, list
  every hit (not the first few) inside the asm gaps, and diff a whole member per function with `tools/objmatch.py
  --bodies layout/<name>.bodies -v`. Ghidra's mis-starts after a literal pool make a matching function show as
  differing there; check its neighbours' real starts.
  A member's COMMON variables (getopt's `optarg`, `optopt`) were placed in the original link's common area: an
  `export` line for each at its firmware address lets the definition in the asm win over the common.
  Kernel-call stubs are `mkkercalls`' output: the build runs `$OPENQNX`'s `lib/c/kercalls/mkkercalls` (with `mksh`)
  on openQNX's `kercalls.h` with the SH template, one object per stub (`kercall:<name>` in vdev-flexgps's list); the
  `_r` and plain forms differ only in the error path, so name a stub by its tail (`ClockTime_r` returns, `ClockTime`
  jumps to `__ker_err`).
  Members that fail to compile or differ often need only one of these 6.3.2 backports: 6.4 added a `__` prefix
  to the `sync_t`, `pthread_attr_t`, `sigset_t` and `_thread_local_storage` fields (`__owner`, `__count`, `__tid`,
  `__numkeys`, `__stackaddr`; the patch renames them back), and `__mutex_smp_cmpxchg`/`__mutex_smp_xchg` are 6.3.2's
  inline `_mutex_smp_*` (otherwise an implicit call); headers only openQNX's `lib/c/public` has (`sys/dcmd_all.h`)
  come from an `-idirafter` behind the 6.3.2 ones, and an include neither has (`sys/dcmd_ip.h` in `ioctl.c`) may
  define nothing the member uses: drop it in the patch first; a member `common.mk` builds at another level (`ioctl`
  at `-O1`) takes that flag on its cobjects line; `-DNDEBUG` drops `assert`s the original lacks (sleepon);
  `-D__INLINE_FUNCTIONS__`, which QNX's driver sets when optimising, inlines `pthread_self`/`pthread_equal` (xmtx);
  Dinkumware sources that include `xmtx.h` need `-D_HAS_POSIX_C_LIB=1`, which 6.3.2's `yvals.h` lacks. The rest are
  real 6.3.2 code changes (an older DST rule, no `EINTR` retry, a table entry fewer, another `errno`, a case or a
  6.4 feature such as a cache, chroot handling or the resmgr's cross-endian support (`resmgr_endian`, the
  `ENDIAN_SWAP*` calls) missing, or a statement moved out of both arms of an `if`); data that `objmatch` does not
  compare (a `.rodata` table one entry longer, the order of relocated jump-table words) shows only in the verify. A patch only changes the compiled source,
  not the headers it includes. A structure that 6.3.2 lays out differently goes into the patch: an internal header
  without an include guard (`inc/connect.h`) is included with the tag renamed (`#define _connect_ctrl
  _connect_ctrl_64`), then the 6.3.2 structure is declared; a field the 6.3.2 SDK header lacks is reached through a
  wrapper structure (`_syspage_time`'s `nsec_stable` after `qtime_entry`); a type that only 6.4's version of a
  header defines is declared after the 6.3.2 header (`__posix_typed_mem_info64` for `sys/memmsg.h`). A typedef
  used in a guarded header's prototypes (Dinkumware's `_Sft` in `xstdio.h`) is renamed with a `#define` of it and of
  the functions taking it before the include, then the 6.3.2 typedef and prototypes follow. A function whose body
  is a template header (`xxstod.h`, `xxxdtent.h`) gets the 6.3.2 body inlined in the patched `.c`. The SDK's
  `FD_SET`/`FD_ISSET` divide by an unsigned `sizeof`, while 6.3.2's libc was built with a signed bit count (`select`).
  6.3.2's Dinkumware C library is older than openQNX's V5.00 (no `%v`, secure-scanf or fixed-point paths, fewer
  error and rounding checks, digits packed straight into words in `_Stoflt`/`_Stoxflt`): read each function from the
  firmware asm rather than patching V5 line by line. The SDK headers have no `__NTO_va_copy`, so V5's `_Vacopy`
  compiles to an implicit call; the old code assigns the `va_list`. On SH `long double` is `double`, so a `D`/`LD`
  pair (`_Stodx`/`_Stoldx`, `_Dtentox`/`_LDtentox`) compiles alike: the callees (`_LDscale`, `_LInf`) tell which one
  the firmware links. `lib/c/string/sh` and `lib/c/atomic/sh` are
  the `.s` sources of `strcmp`, `strcpy`, `memset` and the atomics (6.3.2's atomics have no `mov.li` path).
  The firmware's `libc.so.2` symbol list (`layout/so/libc.so.2`) is the 6.3.2 libc: its exports keep each unit's
  function order and sizes, and a gap between two exports is that unit's static functions. A function it lacks is a
  static copy inside some unit, so a byte-identical member placed between one unit's functions belongs to that unit
  (6.3.2's `malloc.c` has its own `getpagesize`; `dlist.c`'s empty `_list_gc` has `__main`'s bytes) and the unit's
  line replaces it. Units 6.3.2 laid out differently (the thread pool's control functions in `thread_pool.c`,
  malloc's arena caches and older band layout) are rewritten in their patch from the firmware asm; a structure under
  a typedef that 6.4 changed (`Band`, `__BandArena`) is renamed with `#define` around the include, together with
  the prototypes that use it, and declared again.
  `.S` sources that include `asmoff.def` (`1/sh/sigstub.S`) need the offsets openQNX generates from `asmoff.c`:
  compile it with the libc recipe and `utils/m/mkasmoff/public` (6.3.2's TLS field names, `patches/openqnx/asmoff.patch`)
  and turn the `value<line>____<NAME>` words into `.set` lines with `tools/mkasmoff.py` (mkasmoff's gas format).
  `$QNX_HWI` builds libc's `hwi_find_item`, `hwi_find_tag` and `hwi_off2tag` the same way (devn-mlb), and the
  leaves `__hwi_base` and `__hwi_find_string`, which save no PR, with `-fcall-used-pr` added.
- 2.95's cse runs over label-free stretches, across conditional jumps: two calls of one function share an address
  register (and a repeated constant argument another) when the failure tests between them jump to one shared
  target (`if (!(a = f(...)) || !(b = f(...))) return -1;`, or `goto fail`); a `return` after each test puts a label
  between them and each call loads the address again (MMI3GApplication's libcache `confstr` calls).
- QNX's static driver library (`libdrvrS.a`) is not in openqnx; its 6.3.2 `nic.o` (devn-mlb, `src/devn-mlb/libdrvr`)
  is `$GCC_2_95_3` `-O -fPIC -fdelayed-branch` (labels after barriers 32-byte aligned, so no `-msmallpools`), its
  leaves `-fcall-used-pr` through `ccsplice.py`. The option strings of a global `char *[]` initializer come out in
  reverse order in `.rodata`, as in the firmware.
- QNX 6.3.2's shipped 2.95 `cc1` (built by Red Hat 8.0's GCC 3.2) and `$GCC_2_95_3` produce
  the same code for every Harman binary but one: deva-ctrl-hbfab's `find_version` (`pcidma_fpga.c`, `-O2`). The
  shipped `cc1` predates the branch's `loop.c` biv-chain fix: when a biv is folded into a giv of another, it copies
  the next list entry over it (`*bl = *bl->next`, as FSF 2.95.3) and so skips that biv's initial value, and
  `&tab->b[6]` stays unreduced. That function is the branch's output with `-fno-strength-reduce`, which the build
  splices in with `ccsplice.py` (the rest of the unit changes under that flag).
- GCC 3.4.4 (`$GCC_3_4_4`) is FSF; the QNX 3.3.5 scheduler patches make no difference here, and 3.4.6 gives
  the same code.
  It is configured with `gcc_cv_as_leb128=yes` (`HAVE_AS_LEB128`, `.uleb128` in debug and EH output, as in the
  firmware's `-g` objects). A `DW_CFA_advance_loc4` left in `.debug_frame` after a `DW_CFA_def_cfa_offset 4` means
  the object came from a GCC without it (HDDSpinDown, built on Cygwin): `tools/leb128_bytes.py` rewrites the `.s`
  the way that GCC writes it (`.byte` lists), and gas then leaves the same `advance_loc4`s unshortened.
- `movua.l @rN,r0` in GCC 3.4 code and `e_flags` sh4a mean an SH4A build (`-m4a`), which FSF 3.4 lacks:
  `gcc-3.4.4-sh4a-movua.patch` adds `-m4a` (SH4 code plus `__SH4A__`) and an `extv`/`extzv` expander that loads a
  32-bit field of alignment below 4 (a member of a packed struct such as `hw/pci.h`'s `pci_dev_info`) with `movua.l`.
  The insn is a `sign_extract` of a real memory operand (`unaligned_load_operand`, `"m>"`) typed `move`: an
  unspec of the address register or type `load` schedules the load and its consumers differently, and aliasing
  against earlier stores needs the MEM.
  Assemble every object of such a binary with `--isa=sh4a`: gas otherwise infers combinations (`sh4a-nofpu`,
  `sh2a-or-sh3e`) that ld rejects as "File format not recognized" or merges to other flags.
  A packed member read through its decayed array (`*pci_info.BaseAddressSize`) is a plain `mov.l`, since the
  pointer's target type is aligned; `pci_info.BaseAddressSize[0]` is a `movua.l`.
- ld 2.15 merges `e_flags` as a union of ISAs, so sh4a-nofpu plus any FPU object gives sh4a. The firmware's linker
  did not: deva-ctrl-hbfacb says sh4a-nofpu (0x11) although its own `__sdivsi3_i4` is FPU code and `-m4a-nofpu`
  compiles to the same assembly as `-m4a`. Assemble with `--isa=sh4a` and write the header word with
  `qnx_info.py --e-flags`.
- `e_flags` 0x17 (sh2a-or-sh4, layermanager) or 0xc (sh4a, vdev-medialaunch, dev-ipc, dev-mlb) on an asm-first
  build: assemble the units with that `--isa` (`--isa=sh2a-or-sh4` is accepted); the crt objects' SH1/SH2 do not
  change the merge. mkifs_strip.py has no `--e-flags`.
- A literal that several objects of a GCC 3.4 `-O2` library use but that `.rodata` holds only once, in the first
  of them, means the firmware's cc1 put literals in `.rodata.str1.4` (`"aMS"`), which ld merges across objects.
  The repo's cc1 has no assembler to detect, so it writes plain `.rodata`: `tools/mergestr.py <file.s>` moves the
  `.LC` strings into the merge section and keeps 8-byte pool constants (4-aligned, so not mergeable) in `.rodata`.
  ld keeps every string of a merge section, also those only gc'd functions use. A literal in the C objects that the
  firmware lacks there was merged into an earlier copy in code still in asm (`tools/extstr.py` points it at that
  copy); one the firmware lacks everywhere means its function was never compiled.
- An empty literal in such a merge section: cc1 writes `""` behind a `.subsection -1`, so it and the literals after it
  in the same block come ahead of the object's other strings. The QNX linker (2.13's `bfd/merge.c`) shares `""` between
  objects but never points it into another string's tail; ld 2.15 does. Give `""` a merge section of its own with a
  smaller alignment (`.rodata.str1.2`), declared first in the file (`src/if-test/build.sh`).
- A library can be linked twice from different builds (MMI3GApplication's zlib): check a library's external calls
  against the firmware words before linking them by name.
- A helper source whose functions and strings sit inside another unit's run, with no duplicated literal at its
  edges, was `#include`d into that unit (deva-ctrl-hbfacb's `hbslog.c`).
- Unit-at-a-time emits callees before their callers within a unit, so a function placed after one of its callers
  is in a later object (`signalHandler` and `endProcess` after `ctrl_init`).
- A `static const` that `.rodata` places after an earlier function's pool constant is local to the function that
  uses it: file-scope variables are emitted before the functions, a function-local static with its function.
- `-g` at GCC 3.4 `-O2` leaves the code alone and shows only as eight non-alloc section symbols in `.dynsym`
  (`.debug_aranges`, `pubnames`, `info`, `abbrev`, `line`, `frame`, `str`, `ranges`).
- Nonzero words in PLT0's last 16 bytes or in `-z now` jump-slot GOT words (`0x0a......`, such as `0x0a167870`)
  are memory the firmware's linker never wrote. ld 2.15 writes zeros there, and the loader fills the slots anyway.
  List them as `OFFSET HEX` lines for `qnx_info.py --poke <file>`.
- Cygwin builds with a backslash source path (`Q:\\project\...\HDDSpinDown.c`): `DW_AT_name` keeps the whole name,
  but the line table splits it into a directory and `HDDSpinDown.c`, which the Linux gas does not do at a backslash.
  Change the last `\\` of the `.file 1` directive to `/` before assembling. Compile in a temporary directory whose
  path has the length of `DW_AT_comp_dir` (`/cygdrive/q`) and replace it in the `.s`, with the `-I` directory
  recreated under its original relative name (`Q:/qnx/.../usr/include` as a symlink copy of `$QNX_INCLUDE`). A header whose DWARF declaration lines are off by a constant from the SDK copy gets an overlay with
  the lines added (`src/HDDSpinDown/include/sys/cpt.h`, 7 lines).
- Compilers of the 3G High binaries, from matching:
  - mme-becker: QNX's own GCC 2.95.3 (`-gcc=2.95`, `-O1 -fno-function-cse -fno-delayed-branch`).
  - PSSBSSProcess: the Harman code is FSF GCC 3.4.4 `-Os -fno-gcse` like every other Harman binary (`-gcc=3.4`),
    with strict aliasing on, SQLite too; the statically linked QNX code is 2.95
    (`PSSBSSProcess.md`).
  - MMI3GApplication (C++, no exceptions or RTTI): FSF GCC 3.4.4 (3.4.3/3.4.6 give the same code) at `-Os
    -fdelayed-branch -fno-crossjumping -fno-strict-aliasing`. Temp stack slots are combined (only without strict
    aliasing), register allocation needs `-Os`'s flat block frequencies, and far branches fill the cbranch's own delay
    slot, which 3.3.5 cannot. The QNX 3.3.5 scheduler changes make it worse, so it keeps FSF behaviour.
  - ejecthandler (C, frame pointer, HDDSpinDown's link and libraries): FSF GCC 3.4.4 `-Os
    -fno-zero-initialized-in-bss -fno-crossjumping -fno-rerun-cse-after-loop -fno-strict-aliasing`; its
    `QNX_usage` without `QNX_info` has alignment 0 (`qnx_info.py --usage-raw`).
  - io-media-nvidia graph code (`nv-audio.cc`): GCC 3.3.5 `-O0 -fomit-frame-pointer` (`-O0` with a frame pointer
    when the function uses `alloca`). `wms_control` is 3.3.5 `-O2` without block reordering, sibling calls or
    alignment, but QNX's scheduler puts pc-relative loads above the prologue pushes, which no FSF build does.
    SjLj functions are replaced one at a time: the cobjects line places the object's LSDA with
    `.gcc_except_table=<addr>` (see io-media-nvidia.md).
  - ndr (C++ and C, no exceptions or RTTI): FSF GCC 3.4.4 `-O2 -fno-gcse -frename-registers -fno-regmove
    -fno-align-jumps -fno-align-functions -fno-strict-aliasing`. Call addresses in `r2`-`r13` that change from call to call, loaded
    above earlier calls into callee-saved registers, are regrename followed by sched2, not sched1 (SH never runs
    it). Its libgcc is GCC 3.4's own, non-PIC: `lib1funcs-3.4.s` pieces, the QNX branch's `config/sh/divdi.c`
    and 3.4.4 `libgcc2.c` (`L_udivmoddi4`, `L_clz`) at 3.4.4 `-O2 -fno-delayed-branch -fno-regmove`, with the
    config headers of `src/ndr/libgcc`.
  - QNX's 2.95.3 and 3.3.5 save `pr` in every function that sets up a frame pointer, leaf or not
    (`patches/gcc/gcc-*-sh-save-pr-with-frame-pointer.patch`).
- `$GCC_3_3_5` is FSF GCC 3.3.5 with four QNX changes; it compiles the asmtree overrides (`SOURCE.md`, `tools/match.py`).
  The changes: `gcc-3.3.5-sh-qnx-bool-size.patch` (4-byte `bool`/`_Bool`, QNX's `config/sh/nto.h`),
  `gcc-3.3.5-sh4-store-data-bypass.patch` (latency 1 for a load feeding a store's data, except the last store before a
  call whose register is dead up to the call), `gcc-3.3.5-haifa-no-last-insn-class.patch` (no sched2 tie-break on the
  dependence to the last scheduled insn) and `gcc-3.3.5-haifa-sorted-new-ready.patch` (insns an issue makes ready are
  sorted by rank and merged under the ready ones, ties to the older). QNX's own 3.3.5 `cc1`
  is not this compiler: it lacks the store-data bypass.
- Telling 3.4.4 from 3.3.5: 3.4.4 turns `if (a == b) r = 0; else r = 1;` into `subc`/`add #1` (3.3.5 never emits
  that), and with an `int` flag `resp != 0 && fail == 1` becomes `mov #-1`/`negc`/`and` (3.3.5 needed `_Bool`).
- GCC 3.4.4 changes found through SQLite 3.3.7 (statically linked into PSSBSSProcess). A 64-bit `HOST_WIDE_INT`
  (x86_64 host) folds `(u64)0xff000000<<32` into the literal pool where the firmware keeps a `.rodata` constant, and
  an unsigned 64-bit `x > 0` into `x != 0` (`or`/`tst`) where the firmware compares the words with `cmp/hi` against
  two `mov #0` registers, so 3.4 is built on an i686 host (`.#gcc-3_4_4`, `.#gcc-3_4_6`). QNX's `__sdivsi3_i4` clobbers r0-r3
  (`gcc-3.4.4-sh-divsi3-i4-clobber-r0-r3.patch`); in `-m4a` code the call clobbers r0 and r1 only (`divsi3_i4_sh4a` in
  `gcc-3.4.4-sh4a-movua.patch`), so a value stays in r2/r3 across a signed division. 64-bit division calls
  `__udivdi3_i4`/`__divdi3_i4` as const library calls (`gcc-3.4.4-sh-divdi3-i4.patch`: a real call keeps the frame,
  `LCT_CONST` lets values loaded from memory live across it). Arrays of bytes or unsigned values are emitted word
  aligned without the code knowing (`gcc-3.4.4-varasm-array-align.patch`); the tables MMI3GApplication's zlib 1.2.3
  and jpeg-6b keep at their own alignment are wrapped in a struct there (`src/MMI3GApplication/*.patch`). The other GCC 3.4.4 binaries are unchanged
  by all three.
- `--gc-sections` with copy relocations needs `.dynbss` to be `SEC_LINKER_CREATED`
  (`binutils-2.16.1-sh-dynbss-linker-created.patch`); ld 2.17 would work but drops `_DYNAMIC` and gc'd-only imports
  from `.dynsym`. Code sections of `-ffunction-sections -fdata-sections` objects are nop-padded at their end, data
  sections are not: `--no-pad-data-sections`.
- Two binutils 2.16.1 patches are for speed and memory only; every output is unchanged. MMI3GApplication links
  about 178k objects (asm units plus split C functions), which took 6 minutes and 7.4 GB on devbox; with both it
  takes about 35 s and 1.7 GB. `binutils-2.16.1-ld-input-bfds-tail.patch`: ld appended each input to
  `link_info.input_bfds` by walking the whole list, quadratic in the input count (94% of the time).
  `binutils-2.16.1-bfd-preserve-hash-size.patch`: `bfd_preserve_save` gave every opened ELF object a section-name
  hash of the default 4051 buckets (32 KB each, 5.8 GB in all); it now gets the 251 of `_bfd_new_bfd`. The table
  is only looked up by name, never walked, so its size cannot change output.
- Assemble with the 2.16.1 gas, not the nixpkgs one: object symbol order and flags come from it. It emits
  `--defsym` symbols in reverse command-line order. `e_flags` is the merge of the objects' inferred ISAs; the QNX
  libgcc object needs `--isa=sh3e` to give the firmware's SH3E.

## 4. QNX runtime objects (`tools/qnxsdk.sh`)

Builds assemble the runtime objects from `$sdk`, the directory `tools/qnxsdk.sh` prints: the GCC runtime pieces of
`qnx/libgcc/`, QNX's `crt1`, `crti`, `crtn`, `crtbegin`, `crtend` from `qnx/crt/` and `slog-nopic` and
`slog-1.17-nopic` from `qnx/slog/` (gas orders local symbols by first reference, so labels stay where they are). The
objects must stay identical in every variant the builds use.

`crt1.s`, `crti.s`, `crtn.s`, `crtbegin.s`, `crtend.s`, `libgcc1.s` reproduce the QNX 6.3 SH objects, including their
symbol tables: `--defsym VARIANT_startup/le/a=1` (and `__PIC__=1` for the PIC ones), FILE symbols with the QNX build
paths, a trailing local `*ABS*` symbol (added with the nixpkgs `objcopy --add-symbol`, as gas 2.16 cannot name it).
Link order: `crt1 crti crtbegin <objects> libgcc.a libc.so.2 crtend crtn`.
Old-layout binaries come from an older SDK: `crt1` has no `.note` and `crti` owns `.interp`; linking
`crti crt1 crtbegin ...` with the `.note` lines stripped from `crt1.s` (`sdk_obj crt1 abs nonote` in
`make fileset hnav`) gives the same `.text` and the firmware's local symbol order. They should fit every 3G High
executable linked by the same SDK; compare the `crt*` locals of the next binary first.
FILE symbols under `/home/oscomp/cvs/` (HDDSpinDown, ircCtrl) are the QNX 6.3.2 SDK objects
(`crt*.o`): the shared variants with `__pic__` and
`__PIC__`, no `SHARED` symbol, a local `__dso_handle` and no `__set_fpscr` reference in crtbegin.
`src/HDDSpinDown/build.sh` derives them from these sources with `sed` and `objcopy --strip-symbol SHARED`.

QNX libc's shared-library `slog.o` (6.3, `-O2 -fPIC`) is built from C (`$QNX_SLOG/slog.s`, section 3) and
assembled with `--no-pad-sections`. `slog-nopic.s` is the same object from libc.a for executables
(readsmart), with absolute pool constants; `$QNX_SLOG/slog.c` without `-fPIC` and with `--no-pad-sections` gives
it from C (io-media-nvidia). Executables whose libc.a slog has `nop` delay slots and 32-byte aligned functions without
aligned labels after barriers take `-O2 -fno-delayed-branch -msmallpools` and `--no-pad-sections` (mme-update).

Executables built with GCC 3.3.5 take libgcc.a from QNX's 3.3 branch (`$GCC_3_3_QNX_SRC`, io-media-nvidia): the
`libgcc2.c` members (`-DL_<name>`) and `unwind-sjlj.c` (`-DHAVE_GTHR_DEFAULT`, the branch's `fc_key_dtor`, direct
pthread calls) build with `$GCC_3_3_QNX` at `-O2 -fno-delayed-branch` with frame pointer, `sh/t-nto`'s
`-fexceptions -Dinhibit_libc`, `-DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED` and the QNX headers. `tconfig.h`
must include `tm.h`, which lists `config.gcc`'s `sh*-*-nto-qnx*` `tm_file` and `defaults.h`
(`src/io-media-nvidia/libgcc`). A C object references a hidden C function by its own name, not a `FUN_` alias:
`tools/pss_alias.py` sees only the exported ones. `slog-1.17-nopic.s` is the later libc.a revision (`slogsend` 32 bytes
longer); objects with it are `nop`-padded to their alignment, so assemble it without `--no-pad-sections`. `nop`s
between the end of `vslogf` and `.fini` point to it. libmldr.so carries its PIC form with a local `__slog_mux`
in `.data` and no `.bss`: `slog-mux.s` (`patches/openqnx/slog-6.3-mux.patch`, the lock's error check kept), `-O2
-fPIC -msmallpools` without `-fdelayed-branch`, assembled with section padding (its `.rodata` span ends on a
4-byte boundary).

PSP3's libgcc.a (vdev-flexgps, a static GCC 3.4.4 link) takes `__divdi3_i4`/`__udivdi3_i4` from QNX's
`config/sh/divdi.c`, which only the 3.3 branch tree has: `$GCC_3_4_4_SJLJ` `-O2 -fno-delayed-branch` with the QNX
headers gives it byte for byte; `__udivmoddi4` and `__clz_tab` are GCC 3.4.4's own `libgcc2.c` with ndr's recipe.
`tools/libgcc34.sh` compiles any member of that libgcc: `<address> libgcc34:<member>` in the cobjects list (`movstr_i4`,
`sdivsi3_i4`, `udivsi3_i4`, `set_fpscr .data=<__fpscr_values>`, `divdi`, `udivmoddi4`, `clz .rodata=<__clz_tab>`). The block at
the end of the small GCC 3.4.4 binaries is these members; `movstr_i4` starts 8 bytes ahead of `__movstr_i4_even`.
Its libsupc++.a is PIC and lost the functions and variables nothing references in that link (`set_terminate`,
`uncaught_exception`, the unused `__gthread_active_ptr` words in `.data`): the `.cc` files are built with
`-ffunction-sections -fdata-sections` (libstdc++'s `SECTION_FLAGS`) and linked with `--gc-sections`, while
`cp-demangle.c` is plain C, so its tables stay in a `.data.rel.ro` output section ahead of `.data`.
`tools/drop_sections.py` removes what the gc removed, leaving the symbols undefined. A static link's GOT, once every
object that uses it (crtbegin too: `__dso_handle`, `__cxa_finalize`, `_Jv_RegisterClasses`) is built from source,
is ld's to lay out: its slot order (ld's hash-table traversal) came out as the original's.

Binaries whose `main` is GCC 3.4 get their libgcc from QNX's GCC 3.4 `lib1funcs.asm`: FILE symbols
`lib1funcs.asm, <command line>, <built-in>, gcc//, lib1funcs.asm` (gas puts each `.file` at the front, so
`lib1funcs-3.4.s` lists them in cpp order), one object per `L_<name>` (`--defsym`, the symbol removed with
`objcopy --strip-symbol`). Unlike FSF's, `__fpscr_values` is initialised in `.data`; `__set_fpscr` has `.size` 48
for 28 bytes of code (set explicitly, origin unknown).

A `__fpscr_values` in the executable's `.bss` (exported, no `R_SH_COPY`, `.data` 8 bytes shorter) is the 2.95
branch's own `L_set_fpscr` (`qnx/libgcc/_set_fpscr.s`: a `.comm`, `.size` 28). ld keeps a common against a shared
definition only when that one is weak or a function, so the build makes the libc stub's `__fpscr_values` `.weak`
(TimeLogger). That binary's imports also needed `layout/so/sdk7.sizes`, sdk1 with `malloc` 40 and `gettimeofday`
176.

2.95 executables converting `long long` to floating point link `__floatdidf`/`__floatdisf` (frame pointer, scheduled,
ahead of `__sdivsi3_i4`): the branch's `libgcc2.c` with `-DL_floatdidf`/`-DL_floatdisf` and mme-becker's libgcc
flags and `src/mme-becker/libgcc` headers (MMI3GPerfLoad).

Harman 2.95 `-O3` (if-start): static helpers inlined without a copy, a public one inlined and also emitted after the
last function, and `.rodata` in definition order of the functions, so strings of an inlined helper defined first
sit ahead of those of every out-of-line function.
A 2.95 `-O0` call that computes its address argument before the dead `mov r15,rN` (`mov r14,r1; mov r14,r3; add
#N,r3; mov r3,r2`) is `__builtin_memset`: the builtin wraps its arguments in `SAVE_EXPR`s before falling back to the
library call (mkprocsymlinks).

An old-layout executable can still carry QNX 6.3.2's crt objects: `.data` holds `__dso_handle` and `.fini` is 0x8c
bytes as in the shared libraries. Then all four of `crti crtn crtbegin crtend` take `SHARED=1` and only `crt1` stays
the old-SDK one (test-dev-nvram, ipc-test).

1. Disassemble (`objdump -d` of the original) and write the C, then let `tools/elfcmp.py` drive the iteration.
   Once the layout is right, every function compares at its original address, so literals compare too.
   Before chasing source shapes for a residual difference, and again before parking, check the declarations:
   - Callee return types: an address in `r1` before `jsr` is a `void` callee, `r0` one returning a value (item 3);
     a wrong one moves argument stores, scheduling and registers around the call. Read what the callee's asm
     leaves in `r0` (requestBthsAutopairing, SGBluetoothProcessEvent were parked on this). GCC 3.4 code
     may give no such hint in the address register, and an unused value still counts: the call then sets `r0` instead of
     clobbering it, which cuts the dependents of an earlier `r0` load and flips sched2's equal-priority order
     (`-fsched-verbose=6 -dR` prints priorities and dependents; `CPAudiMMEQueryCatalog`'s map `insert`).
   - Callee parameter and return widths: `bool`/`char`/`short` against `int` decides where `extu`/`exts` and
     `xor #1` land.
   - Extern labels: a second `extern` on an `__asm__` label already used keeps the first name, and a name reused for
     another address silently loads the wrong literal; grep both the address and the name before adding one.
   - Symbol maps: identical code that the compare still reports as differing is a mangled callee missing from
     `asmtree-syms` (`_Znaj`/`_ZdaPv` for the CHBList instances).
   - Member types: `char` padding in place of typed members changes aliasing and what gets constructed, copied or
     inlined; type the members a function touches.
2. Find flags before chasing source shapes; sweep `-fno-*` options and score by differing lines (a two-line loop
   around the build script). Clues used here:
   - no `.align 5` before functions or labels → `-falign-*=1`;
   - `mov r12,rX; add rY,rX` for GOT-relative addresses instead of `mov.l c,rX; add r12,rX` → `-fno-regmove`;
   - PLT call scratch registers that rotate and include already-saved callee-saved registers → `-frename-registers`;
   - `-frename-registers` in a GCC 3.4 unit may be `-O3` without `-finline-functions`: also try `-fweb` and
     `-funswitch-loops`. A loop-invariant flag tested once before two copies of a loop is unswitching; parked
     register swaps across a whole unit that no source shape moves can be `-fweb` (ndr's NavLibs DR block).
   - stack pop after a call scheduled ahead of the next store → `-fno-defer-pop`. When only some calls pop
     before the result move (`tst r0,r0; add #4,r15; mov r0,r9`), those calls sit inside a statement expression
     (`({ devctl(...); })`, a macro), which inhibits the deferred pop for that call alone.
   - A stack-argument pop in the delay slot of a local object's destructor call (`jsr @r1; add #4,r15` before the
     trace destructor, then the epilogue) means the object lived in an inner block (`{ CHBTrace trace(...); ... }
     return x;`): the block end flushes the pending adjust. At function scope the pop folds into the epilogue.
   - identical code but the line table gives two `return 1;` delay slots the line of the later one → drop
     cross-jumping (`-fno-crossjumping`); with `-g`, the line rows show merges the code does not;
   - `main` alone in `.text.main` (the aranges list an empty `.text` range) and no function alignment → Harman's
     `-Os -ffunction-sections`.
   - `strlen(name)` moving the argument before loading the function address → `-fno-builtin` (with builtins on, the
     address is loaded first); `exit` then needs QNX's `__attribute__((__noreturn__))` or every `exit` gets a dead
     `bra` behind it.
3. GCC 3.4.4 `-Os` (Harman code). Flag findings and source shapes; section 8 has more:
   - `return f();` becomes a sibling call through the GOT. A result variable assigned on several paths
     (`ret = -1` / `ret = f()`) keeps a normal call, as the original does.
   - An unfilled delay slot after a load or store means the object is `volatile` (a field in shared memory).
   - Statement order picks the delay-slot insn (`ret = -1; errno = EIO;` vs the reverse).
   - GCC 3.4 emits file-scope variables in reverse definition order.
   - A `const` global with an initializer is folded into compares (`cmp/eq #1`, `cmp/pz`).
   - A reload of a spilled parameter that the original schedules above stores through another pointer means a
     `T *const` parameter: a read-only `PARM_DECL`'s pseudo is unchanging, reload copies that to its spill slot, and
     `true_dependence` never orders an unchanging load after a store. This holds without strict aliasing too.
   - The same holds for by-value parameters: `const int b` in the definition (the mangled name is unchanged) makes
     its pseudo unchanging. Signs: a stack argument loaded ahead of a member store (`CHBDmsStatementData`,
     `CMmeApi` constructors), a parameter's spill store issued ahead of the trace constructor's `mov r14,r4` so
     that one stays in the delay slot (`setDeviceIsReadyForPlayback`), a stack argument copied into a local that
     gets its own frame slot at entry (`updateReconnectLists`). Try `const` on each parameter before reshaping.
   - Equal-priority insns in sched2 keep source order, so the declaration order of initialized locals in a block
     decides their stores' order (`long long time = 0;` before `String s1, s2;`).
   - Between equal priorities sched2 then prefers the insn with more dependents, and only then the lower LUID. A
     field load counts the later stores it may alias as anti-dependents, so its type decides the tie: an `id` load
     that ours issues before an equal-priority pool constant, where `int msg.type = 4;` follows, is moved after it
     by declaring the field `long` (different alias set, one dependent fewer; BssHfp_WT_CB_ConnectSCO). The
     reverse, keeping a load first, takes an `int` field that a following `int` store aliases: a buffer pointer
     copied into a message ahead of an `int` length store is an `int` field with a `(void *)` cast at the copy
     (BssSppcrd_WT_CB_Write; there `long id` also put the `self` load before `id`). A store's dependents count the
     same way: a `char *` message field that no later load aliases lets a reload copy go ahead of the constant
     for `msg.type` (BssHfp_WT_CB_Connect).
   - Call arguments from the pool that the original loads before a field load for another argument (`"?"` into r6
     ahead of `h->srv` into r4) take a short-range pin of the constant to its argument register: `{ register const
     char *u __asm__ ("r6") = s_unknown; f(h->srv, 1, u, 0, s_empty); }` (the `*_IndCallSetup` family). The same
     short-range pin settles a temporary that takes another free register than the original: a -1 field store
     (`register int m1 __asm__ ("r2") = -1`, fbusTransport_Deinit), a field update `{ register int n __asm__ ("r2")
     = h->len + ev->len; h->len = n; }` (smlp_ReadCb), a frame buffer base used for two calls (`register char *nm
     __asm__ ("r13") = name;` in the block, DD_DASetEventDestination_Call), a zero for an address-taken local
     (`{ register unsigned int z __asm__ ("r0") = 0; decLen = z; }`, VCardDyn_..._BssOppServerPushDataCB), an
     entry zero the original sets in an argument register (`register void *z __asm__ ("r4") = 0;`, BSS_DeInit),
     a call's callback argument (`({ register void *f __asm__ ("r2") = Ecall_InitStep; GPhoneJob_Start(...,
     f, h); })`, Ecall_Create) and a whole-function string local swapped with a constant base (`register const
     char *str __asm__ ("r10") = s_OK;`, DataAccess_Call_SelectModelCB). A parameter that the original copies
     to a call-saved register only after a field load and test (`mov.l @r4,r1; mov r4,r8; cmp/eq`) is a
     block-scoped pinned copy made before the test and used after it: `{ register struct smlp *s __asm__ ("r8")
     = h; if (h != h->self) return 3; MsgQ_DeInit(s->msgq); ... }` (smlp_Deinit, smlp_Close).
     A field loaded into an argument register for a null test and copied to a call-saved register only in the
     taken arm (`mov.l @r4,r4; tst r4,r4; ... mov r4,r9; mov.l @(44,r4),r4`) is a test temporary pinned to that
     register and a block-local copy: `register struct L *t __asm__ ("r4"); if (pp == 0 || (t = *pp) == 0) ...
     else { struct L *l = t; ... }` (DmlMgrDeviceList_Destroy).
     A parameter copied to a scratch register before its null test and used as a store base after it (`mov r4,r2`
     ... `mov.l r4,@r2`) is a pinned copy hidden by `__asm__ ("" : "+r" (p));`, which keeps cprop_hardreg from
     putting the parameter back. Reload registers the original takes around it (`r3` for a field address) need the
     copy still live there: put its store after theirs in the source and let sched2 move it up (rawlp_Init).
     A dead copy in the original (`mov r0,r2` whose only use cprop_hardreg moved back to `r0`) is a pinned copy
     kept alive by a non-volatile asm that ties its use to another value: `register struct P *q __asm__ ("r2") =
     vc->pdi; __asm__ ("" : "=r" (v) : "r" (q), "0" (str));` with `q->version = v` and `v` as the call argument.
     An input-only asm keeps the copy too, but is a barrier for sched2 and flushes cse's table, so constants and
     a shared zero are loaded again after it (sVCardDyn_ParserInit).
     A byte field address the original builds in another scratch register than ours (`mov r5,r2; add #21,r2`
     against ours `add #21,r5`) is a pinned address local: `{ register signed char *pb __asm__ ("r2") =
     &ev->ber; ber = *pb; }` (sPhone_AppendEvSignalQuality).
     Three variables rotated through three call-saved registers often settle with one of them pinned
     (`register struct dproto_node **list __asm__ ("r11");`): global allocation then hands out the rest in
     the original's order (dproto_Parse, after a pinned `r0` zero for its early-exit stores).
     A loop pointer the original keeps in a scratch register next to an address-taken copy (`mov r4,r1` at entry,
     `mov.l @r14,r1` after each call, `mov.b @r1,r1` at the head) is a pinned local reloaded from the copy at the
     end of the body: `register const char *q __asm__ ("r1") = s; while (*q) { f(&p); ...; q = p; }`; an
     unpinned `q` with a `"+r"` asm gets the same code but schedules the copy earlier (StarRec_UTF8_strlen).
     Entry copies of parameters to call-saved registers in another order than the parameters' (`mov r6,r10`
     before `mov r4,r11`, `mov r5,r9`) follow the order the copies are emitted in: a parameter read after the
     entry tests only through a local initialised at the top (`const char *s = src; register char *d __asm__ ("r9") = dst;`) is copied
     there, after the copies of the parameters used directly (ObjectAccessCore_OICmplx_NormalizeNumber).
   - A one-statement arm the original places out of line, after a later arm of the same `case` (`bt.s` to a
     `bra back; mov #2,r3` block), is written after that arm: `if (ret != 0) { if (ret != 11) break; } else {
     ...; break; } ret = 2; break;` (sml_Abort).
   - A frame local whose address goes to a callee and whose load ours schedules ahead of a pool constant takes an
     enum type (`enum VCardClass class_` with an enum pointer prototype): an enum has its own alias set, so the
     load loses its anti-dependents (sPhonebook_VCardNewPhoneookEntry_EvntCB). A frame store the original issues
     earlier takes a union with a `char` member (`union { char *p; char c; } resp`, DCtrl_SendData_Call).
   - A parameter copy (`mov r5,r9`) the original puts into a `bf.s` slot ahead of the arms is a local initialised
     from the parameter at the top of the function, before the null tests, not at the top of the arm (smlp_ReadCb).
   - A pointer load that the original issues only after some stores, where ours hoists it, gets the stored fields'
     pointer type: `void *slots` in the struct, `((struct Slot *)self->slots)[id - 1]` at the use, after `void *`
     msg stores (BssSppcrd_WT_CB_RemoteFeaturesGet). Different pointer types have different alias sets.
   - Zero-initialised address-taken locals get their frame slots in the order their addresses are first taken, not
     in declaration order, so the declaration order is free to set the order of their entry stores. Their stores
     have equal priority except where one aliases a later one: `void *` locals chain by output dependences, and a
     link of that chain wins over an unrelated store (a spilled `result`, an `int` local). A store that the
     original issues later than ours is taken out of the chain by giving the local its own pointer type
     (`struct GcfS *resp` with a matching callee prototype, or `long` for one of two `int` locals); the others
     then go by declaration order. A store that the original keeps ahead of loads of the retyped local writes
     through a union with a `char` member (`cmd.max.p`). Script the type choices together with all declaration
     orders (the sPhone_*Callback family: result, resp, respId, count, lists).
     The same goes for stores into a freshly allocated struct: a `0` field store sched2 issues later than the
     original is a `long` field (sPhone_EditPhonebookEntryCallback's `fd4`). Fix the declaration order of the
     zero-initialised locals first (one local moved at a time, then permutations of the same-typed ones), then
     the retypes.
   - Two calls that differ in one argument, `if (c) rc = f(a, x); else rc = f(a, y); if (rc != 0)`, written as
     `if ((c ? f(a, x) : f(a, y)) != 0)` give the same code with fewer insns and refs, which can flip a global
     allocation tie between two pseudos (`buf` against an `inst + 124` base, BssIrmc_WT_CB_Read). At -Os global's
     priority is floor_log2(refs) * refs / live insns, from the `.lreg` "used N times across M insns" lines.
     When no source form moves a user variable across the other pseudo, pin it: `register char *buf __asm__
     ("r11");` takes it out of global allocation and the base gets the register left (BssBths_WT_CB_Read). An
     asm use that lengthens its range adds two refs and is a sched2 barrier where it lands. A pinned register
     counts as already used, so a pseudo that could take a fresh call-saved register takes it instead where the
     pinned variable is dead: keep the variable live there with an asm use after a call
     (`({ int r_ = f(...); __asm__ ("" : : "r" (buf)); r_; })`, BssPbap_WT_CB_Read's `p`). Pinning `p` itself
     reshapes its `if`/`else` pick. A pinned `zero` local also takes every zero store the original makes from
     its register; a plain `= 0` there becomes a store of the r0 just tested (BssHfp_WT_CB_Reject).
   - A variable known to be 0 that is stored on a path entered by testing a call result (`if (f(x) != 0) {...}
     d->dialing = st;`) is replaced by cse with the tested result's register, which drops the variable's `= 0`
     and two refs, enough to lose a global allocation tie (the original keeps `st` in r13 and spills `req`).
     `__asm__ ("" : "+r" (st));` after the first call hides the 0. Other ties from the same function family: a
     short-range pin of a value used by only the first compares (`register char *code __asm__ ("r9") = number + 5`)
     gives a long-lived `d` the register the original has; a constant reused after a call (`sizeof msg` as an
     address offset and a length) is a pin assigned right after that call (Iphone_Dial, Mot_Dial).
   - Zero inits of spilled locals whose value or address registers differ from the original (reload's round robin
     one step off): store each from a pinned block-local (`{ register int z __asm__ ("r7") = 0; a = z; b = z; }`),
     and keep a pin alive with `__asm__ ("" : : "r" (z1));` past later stores to take its registers out of their
     reloads (_mss_bfsrecurse_sync_dir_1: res from r2, flags from r2:r3 kept live over sigdone/count from r7).
   - A global-alloc choice one register off (a pseudo in r10 against the original's r9) moves with a block that
     occupies a hard register without emitting code: `{ register int k __asm__ ("r9"); __asm__ ("" : "=r" (k));
     __asm__ ("" : : "r" (k)); }`, placed where it conflicts with the pseudos that should avoid that register or
     where it marks the register as used (gracenote_extractdata's `p`, mss_bfs_sync_pass2's `c`).
     The input-only asm is volatile, a barrier for the -O2 schedulers; where the original moves code across that
     point, give the use an output on the variable to push away: `{ register int k __asm__ ("r0"); __asm__ (""
     : "=r" (k)); __asm__ ("" : "+r" (si) : "r" (k)); }` keeps `si` off `r0` (the original's `mov #12,r3; and
     r0,r3` against ours `and #12,r0`) and leaves the `tst` free to move above it (mpega_frame_bitrate, which
     also pins the bitrate to r2). Search the position and register by script, one block at a time, and
     keep the best block before searching for the next.
     The same search settles parked near-misses whose notes say "declaration orders don't move it": two
     variables swapped between two call-saved registers (sPhone_PeikerWriteThread, Collation_KoreaMap), a
     pointer and its field address swapped (smlc_AddMapItem), and, as a pure barrier, a sched2 order of two
     independent loads (RcssMsgReceive_SignalQuality: `s->grc` before `*ber`). A bare `__asm__ ("" : : "r"
     (s));` after an early return gives `s` the refs to win its register from the other parameter
     (RcssMsgHandleEvent). Try all four forms (occupy with `"+r"`, occupy use only, bare use, bare `"+r"`) at
     every statement before reshaping the C. Repeat the search from the best variant (a second or third block
     settles what one does not), and add a bare use of a constant (`__asm__ ("" : : "r" (0));`), which takes a
     scratch register for one insn. Blocks that only bring a diff down are often a sign of a wrong source shape:
     sml_NextTransport and rawlp_Init came down this way and then matched with other forms and no blocks.
     Search the scratch registers `r0`-`r7` too when the diff is in short-lived values.
     A pinned variable that replaces a reload does not advance reload's round-robin, so the reload registers
     after it can shift (mediacopier_copy's `one`). The other way round, a call through a constant-initialised
     function-pointer local (`__typeof__(f) *g = f;`) becomes a reload of the address: one step more, with the
     same bytes where the reload lands on the register the call used anyway. Where the original calls one
     function twice through a call-saved register (`jsr @r8` both times), the same local keeps the address
     there (PB_GcfMsgMgr_FinishBgDlCB).
   - One field loaded twice where ours CSEs it (a range test on `len - 1`, then `len - 2` kept in a local): read
     the second use through `*(volatile unsigned int *)&d->len` (Psc_FrameRead).
   - Two pointer locals swapped between call-saved registers around one branch: declare the pointer block-local
     in that branch instead of sharing a function-scope variable (GPhoneSms_ParseRead).
   - Separate `mov #0` loads for call arguments where ours reuses another variable's zero: pass a block-local
     `register int z __asm__ ("r2") = 0;` for those arguments (Hfp10_UrcClip).
   - A failure path that the original jumps into from several arms, sharing the final call: write the call and
     `return` in each arm (`if (conv() != 0) { Dispatch(..., 4, 0); return; }`) and let crossjumping merge them
     (GPhoneSms_SetCenter).
   - An argument register the original never sets before a `jsr` carries a value the call really passes: a
     third argument left in `r6` from `add r2,r6` (the address the stores just went through) is
     `&grc->data.sms[mem]`, not the `0` the draft passed (RcssMsgReceive_SmsGetStorageProp, 11 to 4; a `*(long *)&`
     store for the field sched2 issued late settled the rest). Check each call's argument registers before
     treating a diff as scheduling.
     A conditional branch whose delay slot holds an argument copy that the fallthrough call repeats (`bt.s;
     mov r8,r5` then `jsr @r1; mov r8,r5`) took it from the branch target: the call there passes that argument
     too (sml_NextTransport's `sml_TransportEvent(s, r)`, where the draft had a one-argument prototype).
   - An -O2 value the original computes into a register of its own and copies (`sts macl,r1; mov r1,r5; mov
     r1,r4` for a `(long long)` operand, where ours computes into `r4`), and a return value it keeps outside `r0`
     until the end (`add #1,r1; shll2 r1; mov r1,r0`, freeing `r0` for an `and #2,r0` test), are pinned
     variables (`register int p __asm__ ("r1")`, also `n` on the same register once `p` is dead). An argument
     copy that sched2 hoists above the product (`mov r2,r6` before the `mul.l`) waits for it with a non-volatile
     dependency, `__asm__ ("" : "+r" (sr) : "r" (p));` right before the division. Keep such an asm out of
     if/else arms that should crossjump: the copies sit on different source lines and no longer compare equal
     (mpega_frame_bytes).
   - A length stored into a struct and passed on as `memcpy(..., it->len)` reads the stored register back:
     the original's `mov.w r0,@r10; extu.w r0,r6` (store, then zero-extend for the `unsigned short`
     argument) instead of ours `extu.w` first from a local (smlc_AddMapItem).
   - `if (ok) return 1; return 0;` that the original compiles to `tst r11; subc r0,r0; add #1,r0`, where ours
     returns `ok` as is because combine knows it is 0 or 1, takes `__asm__ ("" : "+r" (ok));` before the test.
     Entry zero stores of address-taken locals from a call-saved register (`mov #0,r8` then `mov.l r8,@(4,r14)`)
     come from a later-assigned local declared `= 0` first (`unsigned int len = 0;`): cse sources the other
     zeros from its pseudo (RcssMsgReceive_ReadFile).
   - A load the original issues after stores that ours moves ahead of them (a callee's argument load after a
     two-word struct copy, a parameter's field load after the parameter's spill store) reads or writes through a
     union with a `char` member: alias set 0 makes the load depend on the stores (Iphone_Dial's `dbg` copy and
     `req->arg`).
   - A zero the original sets in the prologue (`mov #0,r9`) and keeps across calls for a later argument and
     field store, where ours reuses the r0 a `tst` just proved zero, is `int sep = 0;` with `__asm__ ("" : "+r"
     (sep));` at the top and `sep` at both uses (the `*_UrcCscs` family). Use the hidden zero for every `= 0` it
     covers, also a field store in another arm (AppleIphone_UrcCscs's last `charset = 0`), and pin it
     (`register int sep __asm__ ("r12")`) when global allocation hands its register to another pseudo. A zero the
     original loads fresh inside one arm (`mov #0,r1`, often moved into a `bt.s` slot) is a pinned local in that
     arm without the asm: `register char sep __asm__ ("r1") = 0;` (Psc_UrcCscs, GsmSia_UrcCscs); cse does not
     replace a hard register's constant with the tested r0, and an added `"+r"` asm costs an `exts.b`.
     The hiding asm can take another pseudo as an input, `__asm__ ("" : "+r" (zero) : "r" (req));`: one more
     ref lifts `req` above the zero in global allocation without the scheduling barrier of a separate input-only
     (volatile) asm (AC75_CallForward). Where the original spills `req` anyway the input only adds a reload copy;
     drop it there (Mds_CallForward).
   - A pool load the original issues before the prologue's `sts.l pr` while ours waits behind it reads a `const`
     object: `extern const char empty[]` for a `cs[0] = empty[0]` copy. `char cs[10] = ""` gives the same code
     but a `.rodata` string the link would have to place.
   - A zero store to a `void *` field that the next call's `void *` argument load may alias gives the store's
     index constant (`mov.w 0xd8,r0`) a dependent, and it wins the tie against the call address; a `char *`
     message field drops the dependence and the address load goes first (BssBths_WT_CB_Read's `msg->data`).
   - Reload reuses a register's contents only up to the next label (`reload_as_needed`, postreload cselib), so a
     spilled value the original reloads from its slot right after a test marks a label there: an `else if` chain
     (`if (h == NULL) ...; else if (*h == NULL) ...`) has one before every condition, `a || b` has none.
   - A constant held in a long-lived register in our build (one pseudo set to 1 and reused for later `= 1` stores)
     while the original loads `mov #1` fresh means error-first nesting (`if (f() != 0) ret = E; else { ... }`);
     success-first nesting (`if (f() == 0) { ... } else ret = E;`) lets CSE carry the constant down.
   - Stack slots of spilled pseudos follow pseudo numbers: parameters first, then locals in declaration order (move a
     declaration up when the original's slot for it comes earlier). A local copy
     (`AudioOut *out = handle;`) puts its slot after the other parameters; typing the parameter itself
     (`AudioOut *out`) gives the original's order. A local whose slot comes after an inline's parameter slots is
     declared in an inner block, whose pseudos are made only when the block is expanded (a2dp_audioOpen's
     `dmode`).
   - `if (ok) return ok; return 0;` and `if (!ok) return 0; return ok;` invert the branch and delay slot of an
     inlined helper's result.
   - `ret = 1` in the delay slot of the first null test (the zero locals stored from `ret`'s register just before),
     no `ret = 1` in the arms before the first call but a fresh `mov #1` in the arms after each call: `int ret = 0;`
     with the other zeroed locals, then `ret = 1;` before the tests, and the calls written `(ret = f(...)) != 0` so
     the call result kills the known 1 (DA_vcExport_Key_*). A helper result tested but not stored still assigned to
     `ret` (`ret = f(); if (ret != 0)`) keeps `ret`'s register busy and moves a base address to another one.
   - A known-zero result reused for a later zero store (`mov.l r13,@r9` for `status->channel = 0`) shows that the
     original kept the call result in a variable (`(err = f()) != 0`), and CSE substituted it.
   - One variable reused for unrelated results joins their live ranges; when the original keeps one result in a
     callee-saved register only briefly and another lands in a different register, they were two variables
     (`err` for `CheckVersion`, `res` for the open calls in the `*_Open_Device` functions).
   - Two values whose registers are swapped in a loop body can be one variable reused where the original had one
     per statement: `writeBTDeviceListLog` (MMI3GApplication) gets the firmware's registers for the running length
     and the destination only with a block-scoped `char *dst` for each of its three strings.
   - A 64-bit zero that the original rematerializes as `mov #0` pairs after each call, while ours keeps it in two
     callee-saved registers, was a `long long zero = 0;` declared ahead of the first constructor call: its pseudo is
     born earlier, the longer life lowers its local-alloc priority and it is spilled (`CLastMode::makeEmpty`).
   - Reload picks the register of a PIC call: `call_value_pcrel`'s scratch is a reload register, and
     reload hands out spill registers round-robin (`allocate_reload_reg` starts after `last_spill_reg`), over the
     function-wide set of registers `find_reg` ever picked. A new spill register anywhere (for example one reload
     of a shift count that found `r3` free) shifts every `bsrf rN` before it. Fix the place that adds the register,
     not the calls.
     The same holds for a constant reload: a shift count `mov #20,r0` where ours has `r1` (`hbLogV`) came from a
     later `n = slogf(...); if (n == -1)`, whose compare with `cmp/eq #-1,r0` reloads `n` into r0 and so adds r0 to
     the spill set; tested directly, the call result is already in r0.
   - A register picked by local-alloc follows `QTY_CMP_PRI` (`floor_log2(refs) * refs / (death - birth)`); a
     base address that must lose to another (`out+0x37c` vs `out+0x3bc`) needs a longer life, for example its
     zero stores placed last. `sched2` moves those stores back up because they only depend on a callee-saved
     register.
   - In a run of field stores, the order in the asm is not the source order. When the odd ones out (`p->self = p`,
     a byte, a `1` among zeros) land in the wrong place, try every source position for just those one or two
     stores. That is a few dozen compiles (dconn_Open: `open = 1` last; dproto_Init: `self = h` first;
     Psc_ClearFrame: the byte store second).
   - A parameter's first copy is scheduled after the sets of locals declared before it. In `sss_close`, `mov #0,r9`
     (`int ret = SSS_OK;`) comes above `mov r4,r8` only with a `void *handle` parameter and a local
     `SSS *sss = handle;` declared after `ret`.
   - The declaration order of initialized locals also decides which of several equal registers CSE substitutes. In
     `sss_open`, `int ret = 0;` before `SSS *sss = NULL;` makes the stores of the cleared fields use the tested
     `mode` register, as the original does.
   - A loop guard comparing against a zero register that is not the counter (`mov #0,r9` in the prologue, `cmp/ge
     r1,r9`, counter in `r11`), with `r9` the next loop's counter, means that counter is a function-scope `int n = 0;`
     reassigned by its `for`: CSE substitutes it for the guard's constant. Loops whose counters share one register
     share one function-scope `int i`, and the merged pseudo outranks a parameter in global alloc
     (CBluetoothPresCtrl::responseGetConnectionHistory, requestRemoveAuthentication).
   - A string pointer loaded above the call that fetches a later trace argument is a local
     `const char *p = s.c_str();` written before that argument's statement.
   - A pointer assigned straight from a call (`sss = calloc(...)`) is copied in the delay slot of its NULL test. A
     temporary (`mem = calloc(...); if (mem != NULL) { sss = mem; ...`) puts the copy to the argument register first.
   - `if (e == A || e == B) x = 5; else x = 7;` becomes `movt`/`or` (SH4 `BRANCH_COST` 2), and a `switch` tests its
     cases in ascending order. Two `cmp/eq` with one shared `mov #5` come from `if (e == A) s->f = 5; else if
     (e == B) s->f = 5; else s->f = 7;`.
   - `a && b` as a value (`f(m_16 && i == 0)`) becomes `negc`/`movt`/`and` whenever `fold_truthop` finds the right
     comparison's operands simple (a non-addressable local, a constant). Branches (`mov #0,r5`, two tests, `mov #1`)
     need a non-simple right operand: `(0, i) == 0` keeps them without changing the code (CBTTasksManager::abort),
     and so does making the operand addressable (`(void)&press;` for `a != b || press != 0`, avctp_sendKey).
     An inline call keeps them too but is evaluated before the call's object; a `?:` with the tests swapped tests
     them in the wrong order. An inline getter returning a `const int &` is non-simple and CSE loads it once:
     `getBTState() == A || getBTState() == B` branches, and `int s = getBTState(); if (e && getBTState() == A)`
     loads the state before the `e` test (CBluetoothPresCtrl::onCallListUpdate, requestEnableBT). `((s == A) |
     (s == B)) != 0` after `&&` drops the `extu.b` behind `movt`/`movt`/`or`. `fold_truthop` also merges
     `s->n0 == 0 && s->n1 == 0` on two adjacent byte members into one word load masked to the pair
     (`mov.l @(28,r9),r1; extu.w r1,r10; tst`; avdtp_register).
   - Re-checking a field against a constant after a call (`sss->magic == SSS_MAGIC` twice) compares with the register
     of the first load: CSE records the equality from the first branch. No variable is needed for that.
     A raw `mov.w` kept for a `mulu.w` next to its `extu.w` copy for the compare and division is the member read
     again at the multiply (`len = p->len; ... k * p->len`); a `len` local feeds the extended copy to both.
     `p->chunk = n = a < b ? a : b;` computes the store address before the branch, `n = ...; p->chunk = n;` after
     the join (btp_txStart).
   - The written order of `==` operands gives `cmp/eq`'s operand order (`size == nread` is `cmp/eq r0,r11`).
   - A result variable initialized to 0 and returned once at a join (`return nread;`) returns its register on every
     path (`mov r10,r0`). Early `return 0;` statements load `mov #0,r0`. Two tests that each `return 0;` load it
     once, between the first test and its branch to the shared epilogue; `if (a || b) return 0;` and
     `if (!a && !b) { ...; return 1; } return 0;` put the `return 0` behind the code instead (libhybrid's
     `hgSetError`).
   - With `-fcse-follow-jumps`, a function whose labels each have one use is one CSE block from start to end. A local
     copy (`char *buf = data;`) only becomes CSE's preferred register if it lives past that block, so CSE replaces it
     with the parameter and deletes it, wherever the copy is placed.
   - `if (ret != OK) return ret; return ret;` at the end of a function: the threaded success path returns `ret`'s
     register instead of `mov #0`.
   - One `err` variable reused for all call results raises its priority, so it gets a callee-saved register ahead of a
     pointer used throughout.
   - A size operand computed in its own statement (`size = strlen(name); p->x = malloc(len + size + 1);`) loads `p`
     after the `strlen` call.
   - `if (path != NULL) { fd = open(...); if (fd >= 0) { ... } else err = 1; } else err = 1;` rather than `&&`: with
     `&&`, `ret` and `err` come out in swapped registers.
   - Two address constants loaded into registers before either of two adjacent `mov.l @rN` reads and a `sub`
     (`0x7bff8014`, `0x7bff8018`) are QNX's inline `ClockCycles()` (`<sh/neutrino.h>`, an `asm` with both addresses
     as inputs), not a hand-written register read: a C read gets `mov.l @r1+`. The value is used as
     `ClockCycles() >> CLOCKCYCLES_INCR_BIT`, the rate as `cycles_per_sec >> CLOCKCYCLES_INCR_BIT` (devn-mlb).
   - `__get_errno_ptr` is declared `__attribute__((__const__))` (as in QNX's `<errno.h>`): `errno == EAGAIN || errno
     == EINTR` then reads errno once and branches, where a local copy gives `movt`/`or`.
   - `if (value == 0) ret = OK; else ret = ERR;` gives `subc`/`add #1`; `ret = value != 0` (and its spellings) let
     combine use a known `-1` in a register for a `negc`.
   - QNX's `_Uint64t` is `__aligned__(8)`: it makes the object's `.bss` or `.rodata` 8-aligned (locals stay 4-aligned,
     the stack boundary caps them). `-mdalign` would do the same but makes GCC 3.4.4 abort in `output_stack_adjust`.
   - `-fno-rerun-cse-after-loop` can be the whole-binary flag that fixes several functions at once; a per-file
     `-fno-builtin-strlen` keeps `strlen` of a constant string a call.
   - With unit-at-a-time every `static` function called once is inlined; drop `static` when the binary has them
     out of line.
   - GCC 3.4 unit-at-a-time output order is the age of the call-graph nodes (oldest first, a callee before its
     callers, `cgraph_postorder`). A node is made when the function is finalized or when a call to it is first
     built, so a header's in-class inline function with a static local puts its `__tcf_0` first in every unit that
     uses it (`-dU` dumps the graph). Find unit boundaries from the users of each `__tcf_*` before deciding one is
     out of place. A function whose static locals' `__tcf_*` sit before functions it calls is defined before
     them: the cleanups come where it is parsed, its body after its callees (srv-drvflsh `attachAtaDrive`). A static
     helper inlined into a wrapper gives the same layout, but its parameter copies take the spill slots below
     the return value's. A function that calls one at a higher address cannot share its unit: appending
     bt_l2chEvent to bt_l2confSend.c moved its caller bt_l2secCb behind it, so bt_l2secCb is a unit of its own.
   - sched2 reorders stores through different base registers only when alias analysis can tell the `MEM_EXPR`s
     apart: stores written as `l->dl.next = ...` next to `l->q8c...` are hoisted above them, while the same stores
     through a pointer (`struct dl *d = &l->dl; d->next = d->prev = 0;`) keep source order, as the original has
     them (bt_lnkAlloc). Two pseudos holding the same loop index in the original are written as `for (;;)` with
     `j = i + 1; if (j > 6) return 0; i = j;` and a second counter used after a call.
   - A queue the original addresses as `base + 16`/`base + 24` in call delay slots is one array symbol, not
     `bt_glob.hq[k]` (which CSEs into separate literals); a queue the original loads as its own literal is a separate
     `extern` at its `d_` address (bt_lnkConnect's `&hq[1]`, bt_hciCmdSubmit). Two adjacent globals whose second
     address the original derives from the first (`add #8`) are one struct (bt_timerHwInit's `bt_ldevs`/free pair), and a
     per-list pointer chain `p->prev = p; q[k].next = p; p++` gives `prev` through the chain register and `next`
     through the base.
   - At `-Os` `REG_FREQ_FROM_BB` is constant, so global priority is `floor_log2(refs) * refs / live_length` and
     loop depth does not matter; count refs and `across N insns` in the `-dl` dump to predict the order.
   - A VLA saves `r15` into a pseudo; a `return` inside its scope adds a restore and raises that pseudo's priority
     (`get_tls_name` keeps it in a callee-saved register only with `return strdup(...)` in the early branch).
   - `if (c) r = f(a); else r = f(b);` keeps the call address load before the test; `r = f(c ? a : b)` loads it after.
   - `cmp/hs` with the constant in a register and `bf` is `limit >= len` with a non-const local `limit` declared in
     the loop body; a literal always becomes `cmp/hi` + `bt`.
   - `do { ... if (sp < end) continue; } ... } while (sp < end);` gives a flush block reached by both the length
     test and the end test without testing the length twice.
   - A value read once after a loop and kept across a call is a local copy (`p = sp; crc32(p, ...)`), not the
     addressable variable.
   - CSE follows a jump into a loop body whose label has one use, sharing a function-address pseudo with the block
     before it; the body then reloads the address only if that pseudo loses allocation.
   - `x / 4 + (x % 4 ? 1 : 0)` with `r = x % 4` in its own variable computes the `and` before the shift.
   - A callee-saved register pushed but never used, one extra frame slot, and a fresh `mov #0` per zero store
     where ours reuses one register is a reload spill. CSE put the zero-initialized variable into those stores,
     reload evicted it from the callee-saved register to the slot, and postreload turned each reload of the slot
     into `mov #0`. Reload spill regs are handed out round robin, so call addresses rotating through `r1`/`r2`/`r3`
     where ours always use `r1` come with it. Reload itself never picks `r13` when `r1` is free; trace it with gdb
     on cc1 (it has symbols): break on `count_spilled_pseudo`, read `spill_cost`/`bad_spill_regs`, or set
     `reg_renumber[pseudo]` at `build_insn_chain` to test a guessed allocation. A frame slot next to an
     address-taken local, with no address taken itself and r8-r13 all in use, is a plain variable that lost
     allocation, not a struct member: its last use loads into `r1` and copies to `r4` (a2dp_ioCallback's
     `features`). When no plain shape spills it,
     occupy the register with a local register variable that is live across the variable's whole range:
     `asm ("" : "=r" (busy));` at the top and `asm volatile ("" : : "r" (busy));` near the end (libpal_bt's
     `uartOpen`, `busy` in `r13`). The setting asm must not be volatile, or it blocks `sched2` like a barrier.
     The same `busy` fixes a callee-saved register pushed but never used with no extra frame slot (the MCtrl
     GCF compose/decompose callbacks); pin it with `register int busy asm ("r11");` when it lands one too high.
     Try a typed copy of the parameter first (`struct Resp *resp = pData;`, null test on `pData`, the rest on
     `resp`): the copy's pseudo takes the register and is folded away later (sPB_PhoneGetSimStateV2's decompose).
     A use at the join just before the epilogue is the first insn at the branch target, so `dbr` can't steal the
     epilogue's `add #N,r14` into a `bra` slot (a `nop` instead). Put the use inside the last condition instead:
     `else if (({ int r_ = f(...); asm volatile ("" : : "r" (busy)); r_; }) != 0)` or
     `else if (({ asm volatile ("" : : "r" (busy)); resp->result; }) == 0)`. Placed before a call's argument
     setup it blocks scheduling of those moves; place it after the call.
   - A pointer parameter overwritten in place (`add #124,r10; mov.l @(40,r10)`) where the original keeps it and
     builds the address in another register (`mov r10,r1; add #124,r1`) needs a later use, not a register pin:
     `asm volatile ("" : : "r" (p));` before the final `return` (RcCtrl `*SCO_Call`); the same use of a result that
     swaps call-saved registers with an address raises its global-alloc priority (btio_devResume). Two parameters
     swapped (`self` long-lived, `pData` dying halfway): read `used N times across M insns` from `-dl` and add uses
     at the end of the block where the winner must stay live until its priority passes the other's
     (DA_vcExport_Key_NAME needs two, ADR three); at the function's top they block `sched2`. Non-volatile
     `asm ("" : : "r" (x));` gives finer control without a `sched2` barrier: placed after a test it keeps a dying
     scalar live so `regmove` copies it instead of clobbering it in place (`GCFLexer_NextToken`), and placed on a
     loaded value in one arm of an `if`/`else` it stops `flow2` crossjumping from merging that arm's tail into the
     join block (`GCFString_VFormat`). Placed right after `s = &x[1];` it keeps a base live so reload chains
     the addresses; before the assignment it flushes CSE and `s` is reloaded as a constant (avrc_sdpAdd).
   - In a `static __inline__` helper, parameter order changes the birth order of inlined parameter pseudos and can
     remove a register conflict (`putInt`); writing a single `return` (`if (bad) {} else { ... } return p;`) avoids
     the extra return-value temp of an early `return p;` (`putString`); and duplicating a trailing update (`p--;`)
     into both arms of an `if`/`else` raises that variable's global-alloc priority while crossjumping back to the
     same code. Locals of inlined helpers get a frame slot each, block-scope locals of plain switch cases share
     one: a frame with one event struct per case, or parameter copies (`mov r10,r4`) at case entry, means one
     `static __inline__` per case (avctp_vendorRsp). Per-case addresses feeding one shared store are crossjumped
     tails: write the store in every case, not once through a pointer after the switch. A pointer local set in
     only some arms is live from entry and conflicts with everything; the original sets it to 0 (`mov #0` at
     case entry).
   - In a large function, list the frame offsets of the original against ours before tuning code: spill slots follow
     pseudo order, the lowest slot @(0) holds a local whose address is taken (a `&p` passed to an inline reader), and
     a parameter copied into a fresh callee-saved register at the start of each phase is an inlined helper's
     parameter copy. Splitting the body into one `static __inline__` per phase along those boundaries (sbc_decode:
     header, scale factors, bit reader, dequant, joint, synthesis) moved more code into place than any local edit.
   - The type of a frame-struct field decides whether its store may be scheduled across a load through another
     pointer (alias sets): `struct CDispatcher *owner` vs `void *owner`, `long` vs `int`, `void *` request fields
     before SysCallMgr_InitSysCallRespData. Try field types before reordering statements.
   - A `GCC: (GNU) 3.4.4` binary whose argument loads sit at their computation (`mov.l @(8,r4),r5` before the
     function pointer load, `sts macl,r5` right after the `mul.l`) where 3.4.4 moves them to the argument copy was
     built with 3.3's combine: 3.4 refuses to combine into a hard register only when its class is likely spilled.
     `$GCC_3_3_QNX` with `-fno-ident` and the `.comment` entries written by the build matches it (libhybrid);
     `$GCC_3_3_5` gives the same code but saves `pr` in leaf functions.
   - A parameter held in two callee-saved registers at once (`mov r6,r10; mov r6,r9`) is used under two names:
     a local copy (`ctx = (void *)h;`) for some uses, the parameter for the others (libhybrid's `Platform` wrappers
     lock with the copy and pass the parameter).
   - Several functions in one C file share one `.text`, so a function whose size is not a multiple of 4 leaves no gap
     before the next and ccmatch (which compares per symbol) still passes; the full build then has every later
     symbol 2 bytes early. End the file after that function and register the next one in its own file; when the
     original's 2-byte gap is zeros rather than a `nop`, the first file needs `-nopad`.
   - A parameter copied into a callee-saved register only after the null test (the first error path still uses
     `r4`): name the parameter `handle`, declare the typed pointer uninitialised and assign it in the next test,
     `else if (s = handle, msg == 0)`. `ok = 1` as `movt` on the null path: `if (handle == 0) ok = handle == 0;`.
   - Statics called once are inlined at `-Os` only when written `static __inline__`.
   - The register a callee's address is loaded into shows its return type: `mov.l X,r1; jsr @r1` is a void callee,
     `mov.l X,r0; jsr @r0` an int one, even when the result is unused (GCC 3.4 SH keeps r0 free for a used result
     otherwise; btio_close). Two calls cross-jumped that the original keeps apart can be the same mistake, and so
     can argument stores or moves scheduled around an `r1` address that the original issues after its `r0` load
     (CBluetoothPresCtrl::requestBthsAutopairing, SGBluetoothProcessEvent). The same
     callee can be declared differently in different units: obsrv_close is `int` where it is defined but `void` in
     obsrv_destroy's unit.
   - A call in return position that the original keeps as `jsr` plus epilogue instead of a sibcall: declare the callee
     with a narrower return type than the function (`unsigned char` for a 0/1 result, `char g()` under `int f(p) {
     return g(p); }`, obsrv_close), call through a local pointer initialised to the callee (SH only sibcalls a known
     callee decl, and CSE still loads its literal; MediaRm_io_close_ocb), or make the function `int` and let it fall
     off the end after the call (btmgr_scoDefaultPktType). When no return-position call in the whole function is a
     sibcall and every result reaches the shared epilogue in r0, a local's address held in a pointer (`int *p = &t;
     switch (*p)`) does it: the sibcall pass runs before CSE and sees the ADDRESSOF outside a MEM, which turns
     sibcalls off for the function, and purge_addressof later keeps `t` in a register (btvnd_stop). A void call at
     the very end that stays a `jsr` while its neighbours tail-call means the file was compiled with
     `-fno-optimize-sibling-calls` (sdap_sendRequest).
   - A constant hoisted into a callee-saved register before a loop (`mov #2,r11` feeding `*status = 2`) comes from
     the same store written in two separate branches inside the loop; a field pointer copied before a loop is
     loop.c hoisting an invariant load (`r->data[i]` read in the loop, not a local `p`; avctp_vendorRsp). `a | b` between two compares gives the
     `movt`/`or` pair in the original register order where `||` swaps them. A 5th parameter copied into a frame slot:
     declare it `const` in the definition.
   - A value set in one arm and used after a later `if (ret == 1)` (the ObjectAccessCore `table = res[1]`) is live
     from entry and spilled. When the original keeps it in the register that held the zero for the early zero
     stores, it was zeroed first (`table = 0;` before the other `x = 0;` statements), so CSE stores its register.
     If it still loses to a frame-address pseudo, add `asm ("" : : "r" (table));` uses: one at the end of the arm
     that never sets it also stops crossjumping from merging that arm's call with the other error arm's
     (ObjectAccessCore_OICmplx_*). A `ret` that loses its register to a loop counter by a few refs takes one
     `asm ("" : : "r" (ret));` before the `return`, or `register int ret asm ("r11")` when one use is not enough.
   - `char buf[N] = "";` emits an N-byte `.rodata` initializer, while the original loaded the first byte from a shared
     empty string and memset the rest. Write it as `buf[0] = empty[0]; memset(buf + 1, 0, N - 1);` with `empty` an
     extern at the original address (sPhone_AppendEvSmsDeliver). When the original stores the byte through the
     buffer address and adds 1 to it in the memset call's slot, go through a copy: `char *b = buf; *b = *empty;
     memset(b + 1, 0, N - 1);` (SieHfp_UrcSdbr).
   - An empty `asm` emits nothing but counts as an instruction when `sh_reorg` places a constant pool, so one inside
     a pool's range moves the pool (and the `bra` around it) earlier; move it past the pool.
   - A spilled variable reloaded for several stores shares one reload register by inheritance. A separate
     `mov #0` for a later group of stores, while an earlier group keeps its register, is a zero in a register
     variable of its own (`register int pz asm("r2")`).
   - combine substitutes a source register whose last value is a known constant set before the address insn; the
     result (a constant store) fails to match, so the GOT address stays in a register (`add r12,rN; mov.l rM,@rN`)
     instead of becoming `@(r0,r12)`. A zero set after the address computation folds.
   - A register variable is never CSE's canonical register, so zero stores that the original takes from it must
     name it (`rxRing->head = result;`, or pass it into an inlined helper as a parameter).
   - Zero stores to fields past offset 60 that the original makes through two reloaded bases (`@(60,rA)`,
     `@(0,rB)`, zero in r0) where ours indexes `@(r0,rN)` with the base in r0: the first store is to another field
     (`s->x4fc = 0; s->flush = 0;` with `flush` just below `x4fc`).
   - `a[1] << 8 | a[0]` loads the high byte first, and CSE derives `&a[0]` as `add #-1` from it. A temporary set
     before a call (`size = ...; f(p, handle, size)`) evaluates that argument ahead of the others; when postreload
     then derives one field address from another (`add #-3`), make the temporary `(unsigned short)(...)`.
   - A byte of a struct array field loaded above a store to another field of the same struct is a component ref
     (`s.a[2]`): alias analysis proves them apart and sched2 hoists it. Read through a pointer
     (`GET16(&s.a[2], 0)`) and it stays after the store.
   - A word store to one global that sched2 issues among byte stores to another global array, where the original
     keeps it after them, means the bytes go through a pointer assigned right before them (`b = buf; b[0] = ...`);
     the array itself lets MEM_EXPR prove them apart (btmgr_writeSupervisionTimeout).
   - A counted loop entered with a `bra` straight to its call, whose back edge goes to a counter test that sits above
     the call, with `i = 0` already in its register for the entry guard: the call is the `while` condition and the
     count test a `break` inside (`i = 0; if (p == 0 || n <= i) return -1; while (f(p++) != 0) { if (++i >= n)
     break; ... }`, bths_xmRecv).
   - A byte store into a frame array at `r14` with the index in `r0` (`mov rK,r0; mov.b r1,@(r0,r14)`) is
     `buf[k++] = c;`; `buf[k] = c; k++;` puts the frame pointer in `r0` (bths_parseImage).
   - A value built straight into `r5`/`r6` and never used locally is one more call argument than the prototype has. It
     may not show at all: a pseudo already in `r4` at an argument-less call (`bsrf; nop`) is an argument too, and its
     `r4` preference shifts the neighbours' registers (`bssSendDone(transport.txPacket)`). A local the original keeps
     in r5-r7 across code that ends in a call, where ours picks another register, is often the same: count how many
     argument registers the call's other callers set (bt_muxSendCtl, whose `bt_muxSend` takes the buffer in r6).
   - `p = base + off; tst; bf; mov #0,p` testing the byte through `@(r0,rN)` is a `static inline` getter
     (`if (t->s[0]) return t->s; return 0;`); the same test written in the caller as a statement or ternary
     compiles to other shapes.
   - Two address-taken `int`s at a frame offset over 60 reached as `mov.w #off,r0; @(r0,r14); add #4,r0` are
     separate locals; a struct of the two goes through `r14+124` and a displacement.
   - A string literal shared with a function that stays parked in the middle of a split file belongs to that
     function's `.rodata`: `cobj.py` reports `.rodata placements disagree`. Reference it as
     `extern const char msg[] __asm__("s_<addr>")`.
   - The literals of a `char *tab[] = { "a", "b", ... }` initializer land in `.rodata` in reverse element order.
     Pointers in `.data` whose strings run forward are separate `char *x = "a";` globals.
   - A `mov #0` into a callee-saved register for a few stores at the top, the same register later holding a
     loop-local variable, is that variable in the zeroing chain (`time = ret = pid = len = 0;`). Its two live segments
     lower its global priority, so it also lands in a later register than written with a separate zero.
   - Uninitialized statics (`.local`/`.comm`) go into `.bss` in definition order.
   - Callee-saved registers for parameters follow the order of their uses: swapped r11/r13 between two parameters
     stored into a struct means the stores are in a different order (`t->callback` before `t->interval`).
   - A zero kept in a callee-saved register from the prologue and stored as `*out = NULL` is a pointer local
     initialized to `NULL` (`Thread *t = NULL;`) that later takes the allocation.
   - `mov #-1,r0; negc; negc; tst r1,r2` over two parameters followed by a plain `tst`/`bt` on a third, all
     reaching an early `-1` in `r0`, is `int ret = -1; if (a != NULL && b != NULL && c != 0) { ... }`. The
     paired operands are the first two of the chain.
   - A 64-bit result computed in r8/r9 and copied to r0/r1 at the end is a result variable
     (`int64_t d; if (...) d = ...; else d = ...; return d;`). Two `return` expressions compute straight into r0/r1.
4. GCC 3.4 `-O`/`-O2` (devn-mlb, deva-ctrl-hbfacb). The order of a function's string literals in `.rodata` follows its
   pool words, so a literal out of place names the block bb-reorder put elsewhere.
   - GCC 3.4 `-O` locals: the first declared aggregate gets the lowest frame offset.
   - A conditional skip whose delay slot holds a copy of the target's first insn (`bt.s L+2` with `L: mov r10,r1`
     in the slot) was predicted taken; when the fall-through insn lands in the slot instead, the static heuristics
     (pointer, opcode) predicted it the other way. `__builtin_expect(h != 0, 0)` on the test reproduces it.
   - The same hint works at `-Os` when the slot of `bt.s` holds the target's first insn and ours falls through
     with a plain `bt` and a separate `bra`: `if (__builtin_expect(StarRec_PAL_strcmp(result, res_ok), 0) == 0)`
     (sPhone_SMS_WritePDUCallback, 50 halfwords to 0 together with `int f = statusVal > 1;` computed before the
     two `cmd` stores, which keeps both spilled locals in one reload register).
   - Stores and loads that sched2 orders the other way (`mov.w` pool constants in the wrong order, a store ahead of
     the `add` that forms a base) follow the alias sets of the fields: `long notOpen` against an `int diag` read
     (sPhone_CloseCallback), `void *len = (void *)outLen` ahead of the frame-address `add` of the `&resp` argument
     (sPhone_ModemWriteDataCallback). Sweep int/long/void */char * for every field the stores and loads touch.
   - A diagnostic `__asm__ volatile ("" : : "r" (err));` before the first of several `if (bands & N)` tests and
     one on `bands` after the last, put `err` and `bands` into the original's registers and keep `bands` live
     (`mov r10,r0; and #4,r0`, sPhone_SendGetRadioBandsResp).
   - A flag test whose value is materialised before the branch (`shld #-13; xor #1; and #1; tst r0,r0; bf`) is
     the plain `(flags & F) == 0`. `__builtin_expect(!(flags & F), 0)` gives the same insns and moves the arm, but
     it also changes the frequency of every block behind it, so other cold blocks change places (devn-mlb's
     `mlb_rx_process` matched only after both hints were removed).
   - GCC 3.4 `-O2` cold blocks (error logs behind the epilogue) in another order than the original, or one of
     them inline: block reordering builds traces in rounds with falling frequency thresholds, so the order follows
     the block frequencies. `-db` (`.bp`) lists the heuristic of every branch and `-dB` (`.bbro`) the round each
     block was taken in. A null test gets the pointer heuristic (81%) only on a pointer-typed variable; the same
     test on a loaded field or a `void *` expression counts 50% and halves everything behind it
     (`type = nb->net_iov->iov_base; if (type != NULL)`, devn-mlb's `mlb_rx_down`).
   - A setup sequence whose failures all `break` to one tail after `return 0` (devn-mlb's init) is a
     `do { ... return 0; } while (0);`: `goto fail` gets the goto predictor and moves the tail.
   - A `char[]` field filled from a merged string with word loads from the literal (`move_by_pieces`, the string kept
     in `.rodata.str1.4`) is `memcpy(f, s, sizeof(s))` of a function-static `const char s[]` placed in the merge
     section: `__attribute__((section(".rodata.str1.4,\"aMS\",@progbits,1!")))`, the `!` turning GCC's own flags
     into a comment. `strcpy`/`memcpy` of the literal give immediate stores, a local array costs frame space.
   - Default stores that sched2 hoists in ours (a constant store filling a load stall, one whose register is reused
     by a long chain) while the original keeps them behind the `memset` stores go through a local struct pointer
     (`nic_config_t *cfg = &dev->cfg; cfg->verbose = 3;`): a `cfg->` MEM_EXPR is not disambiguated from the
     `memset` stores or from stores off another base register, so the output dependences keep source order. SH
     has no sched1 (`flag_schedule_insns = 0`); only sched2 reorders.
   - A zero/`-1` constant and a flag variable that the original gives one callee-saved register (`mov.l
     r11,@(32,r10); mov #0,r11`) are written last-use first (`cfg->lan = -1;` before `err = 0;`): with the
     variable set earlier the two conflict, the variable takes the next register and shifts every allocation after
     it (here the `TRACE_DEFAULT@GOT` offset lost its register and was rematerialized at every log).
   - A chain of `cmp/eq #n` tests on one value that tests a case twice is an `if` chain
     (`if (v == 1 && w == 4) ...; if (v == 3 && w == 4) ...; if (v == 1 && w == 2) ...`), not a `switch`.
   - Operand order and form of a comparison change branch probabilities and so the order of cold blocks:
     `size % n != 0` and `size / n * n != size` compile alike but place their error block differently, and
     `a < b * 2` against `b * 2 > a` decides which arm of an `if` is the fall-through.
   - A `%` whose dividend and divisor sit in other scratch registers than ours (r7 and r2 before the division
     call) takes both as register locals pinned there in a block of their own: `register unsigned s __asm__ ("r7")
     = q->head + idx; register unsigned n __asm__ ("r2") = q->count; pos = s % n;` (MsgQ_Peek).
   - fold puts a plain variable second, so `n < p->count` is compiled as `p->count > n` (`cmp/hi`, `bt`). A
     `cmp/hs` with `bf` there means the variable is converted first: an `int` counter against an unsigned bound.
   - A search loop whose hit jumps straight to the outer `continue`, with no `j < n` test after the loop and a
     second `mov #0` beside the counter's, sets a flag (`used = 1; break;` ... `if (used) continue;`); GCSE
     bypasses the flag test on both edges.
   - The source order of `switch` cases decides which arm of the compare tree is out of line; try the cases in
     descending order when the tree matches and the placement does not. It also decides scratch registers inside
     the case bodies: devn-mlb's devctl had r1 and r2 swapped between its two `memcpy` calls until `GET_STATS`
     came before `GET_CONFIG`. The default counts too: a2dp_streamWrite's reason switches needed `case 14`
     before `case 1` (and `case 14, 1, 12, default` in one), all 24 body orders tried by script.
   - A `braf` jump table lays the case bodies out in source order, so its byte offsets give the body order, and
     entries equal to the default's offset are missing cases. An offset that repeats is a shared label: the table
     size gives the highest case even when its body is another's (DA_Append_PBCategory_ParamList: `case 2: case 9:`).
   - A fresh `mov #0` into a callee-saved register right after a `tst r0,r0` branch, reused for later zero
     arguments where CSE would have taken the known-zero `r0`, is a flag variable that outlives the block: the QNX
     DDK idiom `int error = 0; if (!error && (x = f()) == NULL) error++; ... if (!error) return 0; return -1;`.
     The tests vanish and each failure still jumps straight to the error return.
   - `if (x <= 0) n = 1; else n = x;` is `cmp/pl` and re-reads `x` after the join; `n = x > 0 ? x : 1` is
     `cmp/ge` on a kept register. The same holds for an `if`/`else` of two stores against a ternary. A call
     argument chosen as `if (s->dest) d = s->dest; else d = s->src;` is loaded into `r1` and copied to `r4`; the
     ternary loads it straight into `r4` (avrcpGcfCallback).
   - Arguments containing calls are not computed first on SH: register arguments are expanded in order before the
     nested calls and a memory operand stays a MEM until the call, so
     `f(a[i]->pcm, 1, hw->mixer, g(hw->mixer), h(hw->mixer))` loads `a[i]` and `hw->mixer` before `g`, reloads
     `hw->mixer` for `h` and reads `->pcm` last. Locals for these values give other registers. An addressable
     local passed with a nested call (`f(resp, k, g(x))`) is loaded before `g` into a callee-saved register; the
     original reloading it after `g` put the result in a local first (`st = g(x); f(resp, k, st)`, avrcpGcfCallback).
   - The order of the operands of a sum sets the order of their loads (`pci_info.CpuBaseAddress[0] + base[i]`).
   - A debug print of a field just stored (`ch->hostVirt`, not the value assigned to it) keeps that value's
     register busy; compare the pool constants of two tests that look alike before assuming they read the same
     field.
   - `x != 0 && x != 0xff` on a byte is the `mov #-1` / `negc` pair; the negated form loads `0xff` from the pool.
5. `-O0` (GCC 2.95 unless the bullet names another compiler):
   - Locals get ascending frame offsets in declaration order; variables of sibling blocks share a slot (a block-scoped
     `int n` and `char *buf` at the same offset). A freed slot is reused only by the same mode (`assign_stack_temp`):
     a pointer slot hosts a later pointer but never a struct, so struct-field offsets sharing a scalar's slot mean
     separate scalars. A block local whose address went to a call stays allocated past its block when an
     expression statement follows in the same block (`preserve_temp_slots`); the original then had it in an inner
     block. Locals in blocks that never `goto` out share nothing.
   - `errno` is `(*__get_errno_ptr())` with `__attribute__((__const__))`; without it the pointer is not copied to a
     register first (`mov.l @r0,r1` instead of `mov r0,r1; mov.l @r1,r2`).
   - A `nop` between a label and a loop comes from `emit_nop` in the parser: `while`/`for` started right after a
     label emits one, and for `for` it comes before the init (`label; nop; off = 0; nvec = 1; loop:`). If the
     original has no such `nop`s anywhere in an object, it was built with line notes: `-ftest-coverage` turns them on
     with no debug output (it only writes `.bb`/`.bbg` files next to the object) and drops every one of them. Without
     it, per loop, `i = 0; while (...)` hides the label.
   - SH constant pools are placed before far conditional branches are split, so a pool right after a `bf x; bra y`
     pair means the source had a real jump there (`if (!ok) continue;`, `break`, `goto`); a plain `if (ok) {...}`
     gives the same `bf; bra` with no barrier at pool time and the pool lands elsewhere. A `bt` to another `bra` is
     the relaxer reusing that jump. Code after a `for (;;)` with no `break` is still emitted (an unreachable
     `state = ...; unlock; return state;` tail), and `p->a[i]++` is not `p->a[i] = p->a[i] + 1` (the latter computes
     the address twice in source order).
   - An expression value reused without a reload means an assignment inside the expression: `Pattern[npat = 0]`,
     `switch (Cmd = tolower(...))`, `end = (p = buf) + len`.
   - `exit` must be `noreturn` (barrier, then a 32-byte aligned label). `= 0` globals go to `.data`, others are
     common. String literals are emitted per function; a file-scope `static const` table is emitted where it is
     defined, so define it just before its user to place it after the strings.
   - GCC 3.4 `-O0` too: unused locals still take frame slots (a gap before a struct means an unused local
     there); an unused `const` global goes to `.rodata` where it is defined, so one after the strings is defined at
     the end of the file; `x * 1024` and `x << 10` give the same `shld` but different reload registers around it.
   - GCC 3.4 `-O0`: a global's address loaded before the call that produces its value means the call result is
     converted on the way (the right side is a `NOP_EXPR`, not a `CALL_EXPR`): `const char *` for a `char *`
     result, `unsigned long` for `mmap_device_io`'s `_Uintptrt`, `*(uint32_t *)data = f()` for an `int`. A
     global set from `c ? f() : K` keeps its address in a stack temp across the call.
   - GCC 3.4 `-O0`: `n--; if (n == 0)` reloads `n`, `if (--n == 0)` tests the register; `if ((x = f()) == NULL)`
     tests the stored register, `x = f(); if (x == -1)` reloads it. A `switch` on a signed `int` needs
     `(unsigned)` for `cmp/hi`. A `strlen` result copied to `r1` before its store is a `size_t` local; an `int`
     is stored straight from `r0`.
   - A `static inline` header function (`in32`/`out32`) is emitted after its first caller in each object, so its
     copies mark the object boundaries; a `switch (f())` takes its own frame slot per `switch`.
   - Unused `static` functions are emitted at `-O0` (no unit-at-a-time), so a function nobody calls is one. `__func__`
     lands in `.rodata` between the function's other literals.
   - GCC 3.4 `-O0` `.bss` follows the object order, static locals first within an object (file-scope tentative
     definitions are emitted at the end of the file); a global is a common symbol behind all of them.
   - GCC 3.4 `-O0`: locals declared inside a block get stack slots that are freed at the end of the block and handed
     out again newest first, so the offsets show which branch declared what and in which order. A slot whose address
     went to a call stays taken until its block level is popped: a trailing `if (...) f(); else g();` after a loop
     kept a local alive, while braced arms let the next branch reuse it. Braces around a single statement change the
     frame layout.
   - GCC 3.4 `-O0` statement shapes: `pattern = SEED + i; i++;` (not `SEED + i++`); `for (;;) { ent = readdir(dir); if
     (ent == NULL) break;` (the `while ((ent = ...) != NULL)` value is not reloaded from the stack); `if (a == 0 || b
     == 0) continue;` (the first test branches straight back to the loop, the second goes through `bf`/`bra`); `last =
     list = p` stores `list` first; `cmp/eq r3,r1` for `pattern != *p++` needs `int pattern` against `unsigned int
     *p`; `for (i = 0; i < strlen(s); i++)` gives `cmp/hs r2,r1; bt` with `int i` and `cmp/hi r1,r2; bf` with
     `unsigned i`; `_SLOG_SETCODE(major, minor)` is `major | (minor << 20)` (the left operand's address is loaded
     first, the field read last); `len = prefixlen + len + 1` but `buf = buf + prefixlen + 1`.
   - GCC 3.4 `-O0` temporaries come after every declared local, the innermost first: a `switch` index nested in
     another `switch` gets a lower slot than the outer one's, and a call whose argument holds `?:` first stores
     all its arguments to fresh slots in order (mme-update's `sprintf(path, "/fs/sd%c", c == '1' ? '0' : '1')`).
     A `return x;` inside a `switch` case in a function with locals goes through a return slot above them all.
   - `char status[100] = { 0 };` as a declaration after statements clears through the `memset` libcall, which loads
     the size into a register before moving the arguments (`mov #100,r2 ... mov r2,r6`); an explicit `memset(status,
     0, 100)` puts `100` straight into `r6`.
   - g++ 3.4 `-O0`: `x = load <= 100.0f ? load : 0.0f` gives `bf; bra` with the `load` arm first (float conditions
     cannot be reversed); `if ((pid = atoi(...)) != 0) { ... }` around a loop body sends the false edge straight to
     the loop top through the loop-end jump, a `continue` adds `bf; bra`; a `void *` target for `malloc` (with `(int
     *)malloc(...)` the store address is computed before the call and kept in `r8`).
   - g++ 3.3 `-O0 -fomit-frame-pointer` (io-media-nvidia): a `return x;` in each branch stores to a return slot and
     the epilogue loads it into `r0` (`mov.l @(n,r15),r0`), one `return r;` at the end copies via `r1`; the slot
     follows the outer locals, block locals and temporaries come after it. `strcmp` loaded into `r3` before the
     argument moves, its result copied to `r1`, is `__builtin_strcmp` (an `extern "C"` declaration gives the plain
     call order); `memcpy` with its size loaded into `r3` first (`mov #4,r3 ... mov r3,r6`) is `__builtin_memcpy`, a
     plain call puts the size straight into `r6`. A `char` read through a `volatile` struct pointer passed as an
     argument gets an extra `exts.b`. `if ((p->fd = open(...)) < 0)` re-reads the member through a register kept
     across the call. A field assigned a `?:` goes through a compiler temporary holding the struct's address. `p[i -
     1]` on a pointer folds to `i * 4 - 4 + p` (index loaded first); an array member `m->tags[i - 1]` loads the base
     first. `(x & 4) != 0` as an argument gives `extu.w; mov r1,r0; shlr2 r0; and #1`, `(x >> 2) & 1` does not. A
     constant address cast to a struct pointer folds every member offset into its own literal; through an `extern`
     symbol the members share one literal with displacements. An out-of-range `bt` jumps to a nearby `bra` to the same
     target instead of growing a `bf`/`bra` pair. Two stores through one address register, the second `mov #0`, are an
     `unsigned long long` member assigned an `unsigned` value. An `int` parameter stored to a `char` member is read
     back with `mov.b` from its stack slot. `alloca` is QNX's `(((s) + 3) & ~3) < __stackavail() ? __builtin_alloca(s)
     : 0`; a `mov r0,r1; mov r1,r2` after the first `strlen` in it needs `__builtin_strlen`. `if (!(a && b)) {...}`
     written as `if (a && b) {} else {...}` keeps the `bt; bra` exit that the folded `||` form loses. An error ladder
     written with `goto` emits `bt; bra` at expand time, and those barriers move the literal pools; nested `if`s give
     far conditional branches that are split only after the pools are placed.
   - g++ 3.3 `-O0` (io-media-nvidia): `"TIT2"[3] << 24 | ...` is not folded and gives the `mov #c; shld/shll16/shll8;
     or` chain of a static initializer; a call whose result is returned as a reference (`return *(begin() + i)`)
     passes `r0` straight through, while `return strchr(s, c)` needs a local to copy via `r1`. Thunks and libstdc++
     inlines (`__exchange_and_add`, `__gthread_active_p`) match as plain functions with `__asm__` labels. An import
     marked `weak` in the link layout (`pthread_mutex_trylock`) must be declared `__attribute__((weak))`, or its
     `.dynsym` binding flips to global. A volatile store re-read straight after (`mov.l r1,@r2; mov.l @r2,r1`) is a
     value-used pre-decrement, as in the nMSDK `NV_ASSERT`: `(x) || (fprintf(...) && --*(volatile int *)0)`; an `if`
     around a plain `--`/`(void)--` statement drops the re-read.
   - QNX header facts that show at `-O0`: `getchar()` is the `getc` macro (`_Multi_threaded`,
     `_Files[0]->_Next`/`_Rend`, else `fgetc`); Dinkumware's ctype bits are `_UP 0x02 _SP 0x04 _PU 0x08 _LO 0x10 _DI
     0x20 _XA 0x200`.
   - 2.95 `-O0`: every `void` function that ends in an explicit `return;` gets a `bra` to the 32-byte aligned return
     label (the epilogue follows directly without it). Without `-g`, a `while` that directly follows a loop gets a
     `nop` (`emit_nop` when the last insn is the previous loop's exit label); `-g`'s line notes come in between. 2.95
     writes a function's literals when it compiles the function, so a file-scope array between two functions' strings
     is defined between them.
   - 2.95 `-O0`: `p[1] * 256 * 256` rather than `<<` gives an extra register copy before `shll8`/`shll16`, and `p[4] *
     256 * 256 * 256 * 256` folds to a constant 0 that is still added, where `<< 32` keeps a `shld`; `f(p) - f(p) / 60
     * 60` calls `f` twice where `%` would reuse one value.
   - 2.95 `-O0` far branches (`mov.l r13,@-r15; mov.w; braf r13; mov.l @r15+,r13`): a conditional branch split into
     an inverted short branch around one gets no barrier, so the label after it is not 32-byte aligned. An aligned
     label after a `braf` means a real jump plus barrier, such as the then-jump of an empty-then `if (a != b) { } else
     { ... }`; later conditional branches to the same far target reuse that `braf` (getOutputChannelsData).
   - 2.95 `-O0` local types from the code: `x = f()` with `x`'s address built before the call means a conversion
     (an `int` from a `MP4TrackId`, `int64_t` from `uint64_t`, `char *` from `calloc`'s `void *`); with the exact
     return type the call comes first, so one stack slot holding a `const char *` result and a counter is one
     pointer variable. `x++` as a statement builds `x`'s address three times (one dead), `x = x + 1` twice. A compare
     loads its left operand first, so the load order picks `a < b` against `b > a`. `if (p) {...}` whose skip is a
     `bf`/`bra` pair with the pool after the `bra` is `if (!p) { } else {...}`. `c == 0 ? f() : c` with `c` of
     another type than `f`'s result joins in `r0`; with equal types `c` is loaded first. `*(s.a + 1) = 0` copies the
     element base through a fresh register as `&s.a[0]` does, `s.a[1] = 0` adds in place (mp4_rate_input).
   - 2.95 `-O0`: a `getopt` switch ending `case 'q': quiet = 1; default: break;` sends the jump table's out-of-range
     branch to `q`'s `break` jump (unaligned, before the padding) and the other cases' `break`s to the aligned end of
     the switch. A trailing `default:` of its own, `continue`, or no default each move a label.
   - At `-O0`, `!(x & (1 << n))` folds into `(x >> n) & 1` (`neg`, `shad`, `xor #1`, `and #1`); a cast on the
     shift, `!(x & (unsigned)(1 << n))`, keeps the `shld` mask and `and`.
   - GCC 3.3 `-O0` (dspwatch): a `switch` index gets a frame slot after all the variables, inner switches before
     outer ones (in the order the switches end), and the return value a slot after those. `x = f()` where `f`'s
     return type differs from `x`'s (an `int` into an `unsigned`) computes `x`'s address before the call. File-scope
     statics in `.bss` follow declaration order.
   - GCC 3.3 `-O0`: a constant pool that lands 12 bytes off in a long function is a branch counted differently by
     `sh_reorg`'s `find_barrier`: a conditional branch counts 6 bytes, a jump over 990 bytes away 14. `if (err) goto
     fail; break; fail:` threads into one conditional branch that is later split as a far branch.
   - A large data blob in a C object (a DSP image in dspwatch) is read from the firmware at build time:
     `tools/symbytes.py <elf> <symbol> <out.inc>` writes the symbol's bytes as an initializer list for
     `#include` inside the array definition.
6. GCC 2.95 `-O`/`-O1` (testapp-*, QNX's MME code; section 8 has more). Flag clues: register allocation with a frame
   pointer and every delay slot a `nop` → `-O -fno-delayed-branch`; function address loaded right before each `jsr`
   but still hoisted out of loops → `-fno-function-cse`. Each `-O2` sub-flag broke other functions. Source shapes:
   - 2.95 loads pool constants for register arguments before the move of a parameter pseudo (`mov.l r5; mov.l r6;
     mov r9,r4`); the original moving the pointer first (`mov r9,r4; mov.l r5; mov.l r6`) means the calls sit in an
     inlined `static inline` helper that got the pointer as its own parameter (io-media-nvidia's errno switch).
   - `if ((err = f()) == EOK) return 0; errno = err; return -1;` keeps the error block after the test;
     `if (err != EOK) { ...; return -1; } return 0;` is laid out the other way round.
   - `while (a && b) { if (c) break; }` keeps the test at the top; `for (;;) { if (!a || !b) break; if (c) break; }`
     gets the entry jump to a bottom test.
   - A constant kept in a callee-saved register across a call is a local (`int dcmd = DCMD_...;`); an inline
     helper's parameter would be substituted.
   - `x + x / 4 + 64` keeps `x + x / 4` in its own register only inside a lexical loop (`preserve_subexpressions_p`).
     The retry in `iom_get_track_info` is a `for (;;)` around the rest of the function (`continue` to retry,
     `return` at the end): `goto again` or a `for (;;)` with `break` gave other allocations, invariant hoisting
     or the error block moved out of the loop by `loop.c`.
   - A parameter copied to a callee-saved register only later is assigned to a local there
     (`if ((info = reuse) == NULL)`).
   - Separate pointer variables per loop change both allocation and alias analysis: a pseudo assigned twice
     from `parts` has no known base, so a load through it is redone after a store.
   - The opposite also holds: a temporary in a callee-saved register inside a leaf loop (r9 for `tr`) that the same
     register also serves in an earlier loop (a swap temp) is one variable used in both loops. As a multi-block pseudo
     it goes to global alloc, where block-local temps would take r1–r7.
   - A giv whose init is computed from a register (`mov #0,r1; mov r1,r13; add r13,r13`) and not folded to a constant
     means loop.c did not see the biv's initial value: put `k = 0` before an `if` block or label ahead of the loop,
     not right before it.
   - `mov rB,r4; add #-4,r4` before a loop whose body begins `add #4,r4; mov.w/fmov @r4+; ...; @r4` is the
     pre-increment giv (`auto_inc_opt = -1`). It comes from an index incremented twice in the body (`buf[j++]`
     twice), with a separate `for (i = 0; i < n; i++)` counter for the `dt`. `buf[2 * i]` gives a copied pointer
     with post-increment and `add #8` instead, and a negative offset after the increment (`buf[2 * i - 2]`) is
     not folded into the giv.
   - The order of updates at the end of an outer loop body follows the source: `mmax = istep; step >>= 1; first++;`
     at the end of a `while (mmax < n)` body, with the inits written before the `while`, differs from
     `for (mmax = 2; mmax < n; mmax = istep)`, whose increment runs last.
   - A callee declared `void` against one declared `int` (even with no `return`) changes the sched2 tie between
     the argument copy and the stack pop before the call. A `call_value` writes r0, which removes the anti-dependence
     from `mov r0,r4` to the later `mov r8,r0`. That decides whether the copy or the `add #4,r15` lands in the call's
     delay slot.
   - A zero kept in r0 from the first delay slot and stored through several output pointers is `int ret = 0` in an
     if/else-if chain that returns `ret`: CSE substitutes `ret` for the NULL stores. Early `return`s and a
     `register ... __asm__("r0")` zero get the reload inheritance of a stack-passed pointer wrong.
   - `h->size = st.st_size; mmap(start, h->size, ...)` loads the field once into the argument register; passing
     `st.st_size` again loads it twice.
   - `mask & 1U << i` gives `shld` (logical); with `1 <<` it is `shad`.
   - `long long` is only 4-byte aligned; 8-byte aligned message layouts need explicit reserved fields.
   - A 4-byte char array initializer is copied with `memcpy` from an unaligned `.rodata` constant.
   - Frame layout: aggregates get slots at their declaration, address-taken scalars at their first `&` (so
     `&rate`, `&wspeed`, ... order them), spilled pseudos come last in ascending declaration order. Two swapped
     spill slots mean two swapped declarations, not two swapped initializations.
   - `if (p->f == NULL) ...; else use(p->f)` reloads the field; `if ((x = p->f) == NULL)` keeps it in a register.
   - `cmp/hi` on a signed counter comes from comparing it with a `sizeof` (`n >= sizeof e->size + sizeof e->type`).
   - A NULL test of `&e->u.status` is not folded away at `-O`.
   - Cross-jumping runs after CSE. An error tail written out in place (`_gf_dev_set_error(gdev, err); return err;`)
     is merged with the shared one later, but CSE never sees a jump-equivalence on the other path; with
     `goto fail` CSE reuses the register known to be zero for a following `= NULL` (libgf `gf_surface_create`).
   - `dst->surf = reply.surf` from a frame union computes the union base and adds the member offset;
     `memcpy(&dst->surf, &reply.surf, sizeof ...)` (expanded inline as `__movstr_i4_*`) folds it (`mov.w 0x220`).
   - Unsigned switch operands give `cmp/hs`/`cmp/hi` in the decision tree, signed ones `cmp/pl`/`cmp/gt`; a
     `case 1:` plus `case 2: case 3:` becomes `== 1`, `>= 1`, `> 3`, not one range test.
   - A `switch` that becomes a jump table puts a `mova` label reference into its enclosing loops, and loop.c skips
     those loops: nothing is hoisted (strings and call addresses reloaded at each use) while refs are still weighted
     by loop depth. Few cases plus a table in the firmware means empty `case`s in range (`case 1: break;`).
   - GCC 3.4 ce2 hoists a one-insn `default:` body (`state = 3;`) above the table's range branch, which puts it in
     the `bt.s` delay slot. A case label sharing the default (`case 3: default:`) gives the block a second
     predecessor and keeps it out of line; a label in the middle of the range keeps the table's size
     (sDeviceData_DownloadViaSyncMLMultiple).
   - Cases that each set up a full call and branch to one shared call in the last block end with `return` after the
     call; with `break` cross-jumping keeps the shared call in a middle case.
   - SH4 passes a `uint64_t` that no longer fits in r4-r7 on the stack and still gives the next `int` r7; entry code
     copies parameters in declaration order, so a stack `uint64_t` loaded before r7 is saved comes first.
   - `r == 0 || r == -1` folds into one range test (`add #1`, `cmp/hi`); a `tst` and a `cmp/eq #-1` sharing one
     return block are `r == 0 || (unsigned)r == ~0U`, which fold leaves alone. `*p == 0 || *p == 1` folds to
     `cmp/hi` the same way (so does `case 0: case 1:`); `extu.b r1,r0; tst r0,r0; bt.s; cmp/eq #1,r0` is a switch
     with separate `case 0:` and `case 1:` bodies that crossjumping merges. A byte tested as `extu.b r1,r0; tst
     r0,r0` to pick one of two strings is an inline `switch` with `case 0`, `case 1` and `default` (a2dp_ioCallback).
   - A case block that several compares jump to but that still uses registers known from before the switch (a
     constant held for a compare, `p + 0x43c`), and a `default` that does not, means separate identical case bodies
     that crossjumping merged: a shared `case 6: case 24:` label has several uses, so cse starts it fresh. GCC 3.4
     also turns six cases over three targets into a `shld` bit test, which separate bodies avoid (simap_handler).
     A `case 12: return;` that does nothing still counts for the compare tree's pivot, where `break` drops it.
   - Identical one-store case bodies of a spilled variable (`flag = 0; break;`, `mov #0,rN; mov.l rN,@(r0,r14)`)
     take their value register from reload's round robin, and the one that draws `r0` becomes the
     `@(60,r7)` form that crossjumping shares with another case's tail. When the original's registers are ours
     shifted one step along, a further identical group came before them that crossjumping then merged into
     `default`: jump table entries that point at `default` can be such a group
     (`case 2: case 3: case 4: isEntry = 0; break;`, DataAccess_VCardParser_Phonebook).
   - A `ret` in the last frame slot, after every address-taken local, is a pseudo that reload spilled; one that is
     taken by address (`int *ret` helper parameters too) gets its slot where it is declared. Zero stores into
     address-taken locals from a callee-saved register no zero was loaded into for anything else are cse reusing a
     variable known to be 0, typically an inline helper's own `int ret = 0;` declared just before them, and such a
     helper's extra long-lived pseudo can be what pushes the caller's `ret` out of the registers
     (sDataAccess_Common_RespCB).
   - A loop over `pe->numbers[i]` whose base register is copied from a pointer used just before the loop is a local
     pointer assigned before the preceding call (`pe = &parser->result.u.pb;`), and `i` keeps its own register;
     a walking `num++` pointer or `parser->result...` each time do not. A skip at the top of the body as an `if`
     around it fills the `bf.s` slot from the body, where `if (!x) continue;` leaves it after the branch.
   - `while (a[n].name) n++;` enters the loop by a `bra` to the bottom test and walks a strength-reduced pointer;
     `for (p = a; p->name; p++)` and `while ((p++)->name)` get the test copied to the top.
   - `if (a || b) return err;` returns `err` from `r0` on both paths; `if (!a && !b) {...} return err;` keeps `err` in
     a callee-saved register. `return c ? K : f()` puts `K` in the fall-through, `if (c) return K;` does not.
   - `n *= sizeof(int)` in place keeps the parameter copy at entry; `size = n * sizeof(int)` combines it away.
   - A pointer local (`disp_surface_t *surf = &s->surf`) shows as a second register copy of the same address;
     `return info;` from a setter keeps `info` in `r0` for the whole function.
   - Separate variables for the same job in two `case`s change allocation: a variable that lives in `r7` in one
     `case` and in a callee-saved register in another is two variables (`iod_surface_alloc`'s LOCAL `pad` is
     block-scoped, the SHARED case keeps `mask`); declaration order of scalars does not matter.
   - `err = f(); if (err) return err;` written once after an if/else whose arms both call `f` returns through the
     function's final `r0 = err`; with the test inside each arm, reload's CSE deletes the arm's copy (`r0` still
     holds the result) and the branch goes straight to the epilogue, after cross-jumping merges the two calls.
   - `while (n--)` is `add #-1; cmp/eq #-1`. A `for` whose body is a call with `x[i++]` increments before the call.
   - A 4-byte struct copy that stays a `memcpy` call, with the size hoisted into a call-saved register, has a
     source or destination of known alignment below 4: a pointer variable (`r = usb->reports; memcpy(tmp, r, 4)`)
     gives the type's alignment, while `&usb->reports[0]` folds to base plus offset and is copied inline with
     `mov.l`. An inline helper's constant size is substituted into the call (`mov #4,r6`), not hoisted (iofs-usb-ipod).
   - Two adjacent byte fields tested against constants in one `&&` chain load as one `mov.w` when the pointer's type
     is 2-aligned (`usbd_descriptors_t *`, a union with `_uint16` members). Separate `mov.b` tests mean a pointer to
     the byte-only struct (`usbd_interface_descriptor_t *`).
   - A value computed for a test that lands in `r7` instead of the dying source register is also the next call's
     fourth argument: `fs_log(MODULE, 3, "Too many HID report types %d", usb->ninput)` after `if (usb->ninput >= 64)`.
   - A local struct whose zero fields are cleared with alternating `r1`/`r2` and one of them then overwritten is
     `memset(&s, 0, sizeof s)` followed by assignments; the initializer `{ NULL, NULL, 0, 19200, 57600 }` stores only
     the zero fields, all from one register (iofs-ser-ipod `ser_mount`).
   - `r0 = 0` set before the first test, with every success path joining at `mov #1,r0`, is a result variable
     (`int changed = 0; ... changed = 1; return changed;`), not early `return 0`s.
   - `a->x = a->y = v` stores `a->y` first. A swap that keeps the first-loaded value in the lower register has a
     block-scoped temporary (`if (hi < lo) { int tmp = lo; lo = hi; hi = tmp; }`); a function-scope temporary takes
     the lower register.
   - The last test of a `switch` dispatch tree falls through into the first `case` body: a body sitting inside the
     tests is the first `case` in the source.
   - Message structs with 64-bit fields stored through a register pair (`mov r9,r1; mov.l r1,@(16,r14); mov.l
     r2,@(20,r14)`) are the real `<sys/memmsg.h>` types; plain 32-bit halves do not give that.
   - QNX's own 2.95 `-O -fno-delayed-branch` (io-char): `SETIOV` is a macro only with `<unistd.h>` (otherwise it
     compiles to a call and shifts all register allocation); a struct field of an iofunc attr read as 32 bits is
     `*(unsigned *)&attr.rcount`; the order of `case` bodies in the source is their layout order (the compare tree
     only depends on the values); `if (x) switch (x)` instead of `case 0:` puts the zero test first; a local copy
     (`TTYCTRL *tc = &ttyctrl`) turns a folded `symbol+off` literal into a base register; `x->f = y = ...` shapes and
     `if (v = expr)` decide whether a loaded value is reused; a no-op statement in an otherwise empty `case` keeps its
     dead compare; GCC copies a `while` exit test at -O unless the source enters a `do`/`while` by `goto`.
   - A `static const` 64-bit value that the code reads is still emitted next to GCC's own `.LC` copy, so the code
     matches but `.rodata` grows: write the constant inline.
   - A `while`/`for` whose body ends in `if (x) break;` is not rotated (`expand_end_loop` turns that break into the
     back jump). A rotated loop with a pre-test that skips a counter check means the check is in the condition with a
     known initial value (`for (n = 1; n != 4 && cc[i] != vd; n++)`; the pre-test folds `1 != 4`).
   - A loop whose first statement is `if (c) break;` is rotated together with that test; a declaration in the body
     (`unsigned char c = u.b[i];`) puts a `BLOCK_BEG` note there, which stops the scan at `-O`.
   - No pre-test before a pointer loop over a static table means `do ... while (++p != end)`.
   - An out-of-range field address (`mov rN,r1; add #64,r1`) built again for the store after a test of the loaded
     value means a label between them when CSE ran, with no loop left in the output:
     `for (p = s->head; p != NULL; p = NULL) { s->head = NULL; ... }`. CSE folds the back test against the constant,
     so the loop is gone before loop.c could hoist the address. A plain `if`, `while` or `do`/`while` either shares
     the address or keeps the back edge (iofs-ser-ipod `ser_unmount`).
   - `x = f();` evaluates the call before the address of a global `x`; the address first means a conversion between
     them (`unsigned evdelay = atoi(...)`). `a.x = a.y = 0` computes `a.x`'s address before storing `a.y`.
     `inputline.vdisable = v = v == -1 ? 0 : v` keeps one store after the join; the plain `?:` stores in each arm.
   - A value loaded in the loop test and passed straight to a call is a variable assigned there:
     `for (c = cmds; (name = c->name) != NULL; c++)`. A character loaded once and tested several times is a
     variable too (`while ((c = *p) != '\0' && !isspace(c))`); an `unsigned char` one shows as `extu.b` after the load.
     The opposite, a `movt`/`negc`/`and` loop test (`cb->msg != 0 && !fail`, folded to a non-short-circuit `&`) with
     `cb->msg` loaded again for the call in the body, is `if (cond) do { ... } while (cond);`: a `while` with that
     test lets CSE pass the test's load into the body (DataCtrl_RegisterCallbacks). The passing is
     `cse_around_loop`: the jump pass copies a `for`/`while` exit test to the loop entry and marks its temporaries
     `REG_LOOP_TEST_P`, and CSE then copies the entry value into them, so an equal load in the body before its first
     call or label becomes a register use. A flag tested by the loop (`go = c; while (go) { ...; go = c; }`) has no
     such temporaries and reloads too, but its entry copy is a separate expression that CSE simplifies on its own.
   - `% 256` on an unsigned index loads the full word and masks with `extu.b`; `(unsigned char)(x - 1)` narrows the load.
   - A function-scope `static` array is emitted where its block starts: one declared inside the `if` follows the
     strings of the statements before it. Among the locals, a `static const char x[] = "..."` declared after
     string-initialised locals follows their strings.
   - An error block (`evlog(...); return -1;`) inside a loop is moved after the function body; one reached by
     falling out of the loop's last test (`if (ok) { s = e + 1; continue; } evlog(...); return -1;`) stays in place.
   - Register choices follow `global.c` priorities: `floor_log2(refs) * refs / live_length`, refs weighted by loop
     depth; at `-Os` block frequencies are constant, so branch-prediction hints change nothing. `p = s = x` adds
     into `s` and copies to `p`; `s = p = x` the other way round, and the computed one gets the extra reference. A
     temporary that keeps the parameter's `r4` through `neg`/copy loses it when assigned to a variable that is also
     set elsewhere (`n > (int)(m = len - pos)` in `deletechars`).
   - A constant held in a callee-saved register for a single use (`mov.l L,r11; mov r11,r4; jsr`, with later uses
     reloading `mov.l L,r4`): the source used the constant again in a fall-through block with no label in between
     (`lock(&m); if (f() == -1) { unlock(&m); return 0; } ... unlock(&m); return 0;`). cse shares it in a register,
     and jump2 cross-jumps that copy into the later identical tail.
   - A global read through a cast constant address (`((char *)0x0823a620)[1]`) can take a different register
     from the original's (`mov.l L,r1; mov.b @r1,r1` where the original has `mov.l L,r4; mov.b @r4,r1`), and that
     shifts the reload temporaries elsewhere in the function. Declaring the real symbol instead
     (`extern char option_dynamic_columns[2];`, already exported by the link) matches.
   - A literal shared with another unit (`"/"` at its address) that the original copies inline
     (`mov.l L,r1; mov.w @r1,r1; mov.w r1,@r14` for `strcpy(buf, "/")`) is
     `*(short *)buf = *(const short *)ADDR;`.
   - A then-arm that sits out of line after an earlier `bra` (before a literal pool), reached by a backward
     `bf`, while the else-arm falls through and recomputes what the then-arm reuses: the `if (x) { A } else { B }` is
     the body of a `do { } while (0)` macro. jump1 redirects A's jump past the loop end, and loop.c
     (`find_and_verify_loops`) moves a block that ends in a jump out of the loop to the nearest barrier before the
     target. With `if (x) { A; break; } B;` jump1 swaps the arms instead.
   - Three exits where the last two blocks are swapped (`cmp/eq #1; bt last`, the error log inline, the `case 1`
     call falling into the epilogue): `if (m == 0) rc = a(); else if (m == 1) rc = b(); else { log; return -1; }
     return rc;`. jump1 swaps an else-arm that ends in an unconditional jump with the arm before it.
   - Array elements filled through a base register (`mov r14,r2; add #24,r2; mov.l r1,@(24,r14); mov.l r3,@(4,r2)`,
     the next element by `add #24,r2`) although the offsets fit a direct `@(disp,r14)`, with the constants of one
     element shared across the next: each element is set through its own block-local pointer (`{ struct sql_arg *a =
     &args[1]; a->idx = 2; a->type = 1; ... }`, a brace macro without `do/while`). CSE folds only the offset-0 store
     and derives the next pointer from the previous one. `do { } while (0)` around the same block stops the constant
     reuse, and one pointer reassigned for each element is a single pseudo that loop does not hoist.
   - jump2 crossjumps any two unconditional jumps to the same label whose preceding insns are equal after reload,
     so identical `log; goto fail;` tails that the original keeps separate must differ in RTL or jump to different
     labels. Labels count as one only if they are adjacent when `mark_all_labels` runs, which is before
     `delete_noop_moves`, and labels created during jump2 itself are skipped. An empty `__asm__("")` before one
     `goto` blocks the merge and helps to confirm that this is the only difference.
   - A validity check whose loaded value equals a variable used later (`e->h[p->type] == p`, then `p == e->owner`)
     must branch away on failure (`if (... || e->h[p->type] != p) { ret = 18; goto out; }`, `ret` uninitialised).
     Written as `if (ok) { ... } else ret = 18;` CSE carries the equality into the then-block and uses the loaded
     value in place of `p`.
   - local-alloc skips a pseudo whose preferred class is `R0_REGS` with an alternate class (`CLASS_LIKELY_SPILLED_P`),
     so an `rc` that is only set from a call and tested with `== -1` competes in global-alloc with 2 refs. When the
     original gives it a call-saved register ahead of longer-lived variables, the `if (rc == -1)` itself was inside
     the error macro's `do { } while (0)` (3 refs); the order of the `;; N regs to allocate:` line in the `-dg` dump
     shows which pseudo has to move.
   - A local struct array with non-constant initializers is built in a frame temporary and copied with
     `__movstr_i4_even`. Scalars stored before that build are initialized declarations placed before the array, in
     the order their constants are shared (`int pos = 0; int len = 0;` stores `len` from `pos`'s register).
   - Refs inside a `do { } while (0)` (a log macro) count double for allocation priority. A pointer used once in an
     error message's lookup (`err = qdb_geterrmsg(*db); MME_LOG(...)`) that outranks variables it loses to in ours
     had both the lookup and the log inside one macro's `do { } while (0)`.
   - The reverse: a variable logged twice in one message that outranks a pointer it loses to in the original was
     logged by a plain call, not the macro. If the original then pops the stack right after that call, the next
     statement (`errno = EINVAL;`) sat in its own `do { } while (0)`.
   - `*p = a == 1 ? a : b;` loads `b` into `r0`; `if (a == 1) *p = a; else *p = b;` keeps it in `r1`.
   - A store of zero right after `tst rN,rN; bf` that writes `rN` itself (`mov.w r1,@r8`) is the constant
     (`if (len == 0) info.year = 0;`): cse substitutes the register known to be zero. `info.year = len` reloads
     `len` through memory instead.
   - A counted loop entered with `tst n,n; bt` and closed with `cmp/hs n,i` is `if (n) do { ... } while (i < n);`.
     Neither `for` nor `while` folds the entry test `0 < n` to `n != 0`. An early `return -1` that the original
     places after the loop's `return 0` (`mov #0,r0; bra end; ... mov #-1,r0`) is a `goto fail;` to a label at
     the end.
   - An error block inside a loop that returns (`free(old); return -1;`) and that ours moves ahead of the loop start
     (loop.c relocates blocks that jump out of the loop) stays in place in the original when its log is the
     `do { } while (0)` macro: the inner loop notes stop the move.
   - In a loop, a hoisted comparison constant (`mov #2,r13; ... cmp/gt r13,r1`) with `verbose`'s address reloaded at
     every test means the tests are `MME_VLOG` (the `verbose > N` inside the macro's `do { } while (0)`). With plain
     `if (verbose > 2)` loop.c hoists the symbol address instead and reloads the constant; the choice also changes the
     weight of the `verbose` address and so which callee-saved register it gets (mss_nosync_init).
   - A call result kept in `r0:r1` across the following stores (instead of copied to `r1:r2`) is a variable referenced
     in more than one block, for example one `id` assigned in both branches, each with its own call: global alloc
     honours the copy preference for `r0`, local alloc does not. A nested call in an argument list gives the copy.
   - Global alloc's pass 0 only takes registers in `regs_used_so_far`, which holds the first register of every
     local-alloc pseudo (`global.c` in QNX's GCC branch). A pseudo in `r10` where the original has `r9`
     usually means a locally allocated DImode value sits at `r10:r11`.
   - A large constant operand (`mov.w #150,r1`) loaded inside a loop between the index arithmetic and the load it is
     added to was not hoisted: a `do { } while (0)` log macro anywhere in the loop body stops loop.c from moving it
     (ours hoists it into a pseudo and loads it right before the `add`).
   - An error return whose constant the original materializes (`cmp/eq #-1,r0; bf ok; ... mov #-1,r0`) where ours
     reuses the tested register (`mov r11,r0`) had the error's log inside a `do { } while (0)` macro; the loop
     note ends cse's knowledge that the variable is -1.
   - Duplicated code that cross-jumping merges still counts in `REG_N_REFS`: `case 'a': ...; output = NULL; break;
     case 'O': output = NULL; break;` assembles like a fall-through but raises `output`'s allocation priority.
     Two swapped callee-saved registers can come from such a merge: `case 4: <close s->io> break; case 7: <same>`
     written apart gave `s` its register ahead of `cp` (a2dp_ioCallback). The other way round, a `bra` tail whose
     delay slot sets one variable before jumping into a shared block that sets another is a real fall-through
     (`case 1: cmd = 5; case 3: skip = 1; break;`); writing `skip = 1` twice swapped `cmd` and `skip`
     (sMediaPlayer_ProcessKey).
   - A global array indexed by a loop counter is an `extern T name[];` symbol, not a `((T *)0x...)` cast: the
     cast folds the rotated loop's first test to `mov.l @r1`, the symbol keeps `mov.l @(r0,rN)` with the zero counter.
   - Neighbouring globals written as `((T *)0x...)` casts let CSE derive one from another (`add #48,r8`) and keep the
     first in a register; separate `extern` symbols load each from the pool like the original.
   - When such an array has no label in the data asm, `extern T name[]; __asm__("\t.set name, 0x08228080");`
     gives a symbol at that address (mmf_init).
   - A `uint64_t` table makes the object's `.rodata` 8-byte aligned. That moves the data segment, and the binary
     differs everywhere, even though the text matches. If the original's table is 4-aligned, declare the members
     `__attribute__((packed, aligned(4)))` (dvdifo_parental_level).
   - A FOURCC compare that the original builds partly at run time (`mov #84,r7; shll16; or`, or a `0x54585400`
     literal `or #49`) is a macro on a string literal, `(s)[0] << 24 | (s)[1] << 16 | ...`. 2.95 expands `"TXT2"[0]`
     itself, and CSE combines only some of the parts (getFileField, mmf_init).
   - A list append whose `tqh_last` is not reloaded and whose mutex address is reloaded from the pool around it,
     although a call-saved register is free in another function, is `TAILQ_INSERT_TAIL` from `<sys/queue.h>`: its
     `do { } while (0)` splits the block, so the mutex address is no longer a block-local pseudo.
   - An index chosen in two arms that join on one `table[i]` load, where only one arm reloads `table`, is the full
     store written in both arms (`if (!r) *p = t->tab[o].x; else *p = t->tab[t->tab[o].y].x;`); cross-jumping
     merges the tails. A join that sign-extends once (`shll`, `subc`) after both arms copied a value into r1 and r2
     is the same: `if (c) *p = a; else *p = b;`, not a ternary.
   - The decompiler drops argument registers a call passes on unchanged from the caller's own parameters (and may
     show a 0 there): check which of r4-r7 the call sequence sets before trusting its argument list.
   - `t->tab[i].f` written out at each use computes `i * size` into the destination and adds the base
     (`mov r1,r3; add r2,r3`); an element pointer local (`e = &tab[i]`) adds the other way round.
   - A jump table starting at case 0 whose out-of-range check branches past the error code means no `default`:
     the unsupported values are listed as explicit cases.
   - A `while` loop preceded by `off = 0;` kept its exit test at the top (`bt` back to it); `for (off = 0, ...; off <
     total;)` gives the rotated form with the test duplicated at the bottom.
   - In a large `switch`, one temporary reused by several cases is one long-lived pseudo that takes a call-saved
     register from a parameter; give each case its own variable.
   - An address-taken scalar local gets its frame slot after the arrays whatever the declaration order (its
     ADDRESSOF is purged late). A slot in front of an `iov_t` array is a struct with a `char data[0]` tail, which
     goes to memory at its declaration. `int n = 0;` declared before a VLA stores the zero before the `r15` adjust.
   - Per-branch error calls `seterr(h, -(err = EINVAL), -1);` cross-jump into one call with `r5` loaded in each
     branch, like `err = EINVAL; rc = -EINVAL; ... seterr(h, rc, -1);` but with other registers; try both.
   - A two-case `switch` whose cases each call a different function and fall into one shared `cmp/eq #-1`, with
     `bf` to a `return 0` after the `default` code, is `if (f(...) == -1) return -1; break;` per case and a final
     `return 0;`. The earlier case's call becomes a `bra` into the later one's `jsr` after loading `r1`.
   - A `mov #1,r7` the original reloads where ours copies a call-saved register that kept `arg.type = 1` across
     `sql_exec` means the result test was `if (sql_exec(...) == -1) return -1;`, not `if ((rc = sql_exec(...)) != -1)`.
   - A `switch` whose cases each make the same call with a different string cross-jumps into one call, except the
     last case, which keeps its own copy. A single call after a `switch` that only picks the string has none.
   - An error branch the original keeps out of the shared error-call tail (its own `jsr` and `bra` to the end) has
     `ret = 1;` after the error call where the merged branches have it before; the order decides which tails
     cross-jumping merges (DataAccess_BssOppPush_SendCall, DataAccess_GcfAppend_PbTypeList).
   - A parameter stored to the frame at entry is register pressure: a value derived from a parameter has its own
     variable (`bufsize = size ? size + 40 : 2048`), and a later value in the same register is assigned to it.
   - `t = old & ~mask; new = t | (flags & mask);` computes the `and` in a scratch register and copies it before the
     `or`; the one-expression form does the `and` in `new`'s register.
   - Cross-jumping matches `r4 = r8` against `r4 = #2` when both carry a `REG_EQUAL 2` note, so two log calls that
     differ only there still merge. An original that keeps both copies gives each error path its own
     `MsgError(...); return;`: the tails merge into one shared call first, and the log bodies are never compared.
     The same holds for `if (flags & 0x20) MsgError(...)` paths that each end in `qdb_freeresult(res); return;`.
   - A literal that appears twice in one 2.95 unit's `.rodata` marks a file boundary as in section 1, and the build
     reports `.rodata placements disagree`. Split where no other literal is used on both sides; the shared structs go
     into a header. A second `""` counts, and so does a literal two functions share across what looked like a
     boundary: that function belongs to the other file.
   - GCC 2.95 writes a literal to `.rodata` when it expands the statement, before a dead branch is deleted, so strings
     with no reference in the firmware come from dead code (`else if (0) printf(...)`, an always-false test such as
     `if (u64field < 0) { log; }`), with the neighbouring strings showing where it sat. Option tables that pair each
     name with its help text keep both in one literal, `"name\0?={value}"`.
   - `if (c) x = 1;` turns into a store-flag (`movt`) when jump.c sees an earlier constant set of `x` with no label
     in between. A branch around `mov #1,rN` for a flag that starts at 0 is `x |= 1;`: jump1 only converts plain
     constant sets, and CSE folds `0 | 1` later. A flag set with `or` elsewhere is the same `|= 1`.
   - Cross-jumping walks forward, so of two error blocks that both `goto fail`, the earlier one becomes a `bra` into
     the later one's log call. When the original instead branches back from the later block into the earlier one's
     log call, the later block ends in its own `cleanup(); return -1;`. That tail merges into the `fail` code first,
     and only then does the block's jump find the earlier copy.
     Two `switch` cases ending in the same call and `== -1 ? errno : X` test merge backwards into the earlier case
     when both are written `return f(...) == -1 ? errno : X;`; as `if (f(...) == -1) return errno; return X;` the
     earlier case jumps forward (libpm pmd_power, GCC 2.95).
   - Fields the original addresses from the struct base (`mov r8,r1; add #66,r1`) while their neighbours go through
     a member pointer (`ev = &pmd->event; ev->sigev_coid`) are named through the base in the same call
     (`pmd->event.sigev_priority`; libpm pmd_activate, GCC 2.95).
   - A result variable that lands one register higher than the original's (r3 for r2, r9 for r8) usually conflicts
     with temporaries in a success block: put `ret = 0;` after the counter updates or calls there, not before, so
     its live range starts where the original's does (avrcp_connGetElementAttrs).
   - CSE stops at a `NOTE_INSN_LOOP_END`, so an empty `do { } while (0);` (a compiled-out macro) between a field test
     and a loop over that field keeps the copied loop pre-test (`tst r1; bt; mov r1,r8; tst r8; bf`) and makes
     the loop init a reload that reload's CSE turns into a copy.
     The same holds for a field stored from a call result and read back as a later stack argument: a copy of the
     result register into another before the argument store (`mov r0,r1; mov.l r1,@(8,r15)`) is the field re-read
     across a CSE barrier (`s->graph = strdup(v); do { s->next = NULL; } while (0);`, mss_audiocd_init).
   - An address or constant that is hoisted for the first call in a loop and recomputed for a second call
     (`mov.w K,r7; add r14,r7`) means that the second call starts a new CSE block. Put an empty
     `do { } while (0);` before it: loop.c then sees two copies of the constant, which makes hoisting worth it.
     A fresh `mov #0,rN` in the next statement means a second barrier there.
   - Several `if (rc == -1) { cleanup(); return rc; }` blocks, each written inline after its test, fold `rc` to
     `mov #-1,r0` on the fall-through and cross-jump into one tail. This keeps `rc` live in `r8` up to each test.
     A shared `goto fail` label returns `mov r8,r0`.
   - Error paths whose tails are merged by a `bra` into another path's log call or `unlock; errno = EINVAL;
     return -1` sequence are written out in full at each site: 2.95 cross-jumps identical tails at `-O1` too, and a
     `goto` to one shared block gives a different layout.
   - Every `return -1` site keeping its own `mov #-1,r0; bra` although the last block before the epilogue also ends
     in `mov #-1,r0` means the function does not end in `return -1`: with a final `return -1;` jump.c merges every
     site into that block first (fall-through match, one insn is enough), while two jumps only merge on two or more
     insns. The original ends `else { log; rc = -1; } return rc;`, whose last insn is not the same return-value set.
   - A function ending in an inline failure block (`...; mov #0,r0; bra`) followed by the success path that falls
     into the epilogue is `if (p) { success; } else { fail; return NULL; } return p;`. jump.c's
     `if (foo) bar; else break;` swap turns that into the firmware's layout. Written `if (p == NULL) { fail; return
     NULL; } success; return p;`, the same swap moves the failure block last, and every `return NULL` merges into it.
   - An `if (rc != -1) rc = ...;` chain kept in a call-saved register, where each failed test lands on the next
     `mov rN,r0; cmp/eq #-1,r0`, ends `if (rc != -1) { commit; return 0; } rollback; log; return -1;`. Ending it
     with `if (rc == -1) { ...; return -1; }` lets jump threading send every failure straight to the error block.
   - A global loaded twice, address constant included, around a conditional jump (`mov.l L,r1; mov.l @r1,r1; tst;
     bt; ...; mov.l L,r1; mov.l @r1,r4`) means a CSE block ends between test and use. Without follow-jumps a 2.95
     block ends only at a label or a `NOTE_INSN_LOOP_END`; with no label there, it is an empty `do { } while (0);`
     (a disabled trace macro) after the test: `if (re != NULL) { do { } while (0); if (regexec(re, ...) == 0) ...`.
   - A function address or constant kept in a call-saved register across calls (`jsr @r12` twice for `memset`)
     although `-fno-function-cse` is on means no label lies between the uses: the early exits are `goto fail;`
     to a shared `fail: return -1;`. An inline `return -1;` leaves a label after it and every use reloads.
   - A stack-argument pop (`add #8,r15`) emitted before the `verbose` load of a following `if (verbose > N) log(...)`
     instead of after it means the test sits inside the log macro's `do { if (verbose > N) mme_log(...); } while
     (0)`: the loop start flushes the pending stack adjust. A bare `if` loads first and pops just before the branch.
   - A condition tested again after a block whose exits all skip the second test (`bra` past it to the shared
     `errno = EINVAL; return -1;`) is written twice in the source: `if (!msid || !path) { ...; errno = EINVAL;
     return -1; } if (!msid || !path) { errno = EINVAL; return -1; }`. Cross-jumping merges the tails only after
     allocation; the early return keeps the tested values dead inside the block, which changes their priority.
   - A stack argument loaded into a call-saved register at entry, while the other stack arguments are fetched from
     their slots at the call, means the body is a `do { ...; break; ... } while (0)` with `break` for the early
     exits. Inside a loop, local-alloc neither substitutes a once-used stack parameter by its slot nor moves its
     load to the use, so those parameters compete for the free registers and the one set last wins. The weighted
     refs also reorder the other allocations, so look for this shape before shuffling declarations.
   - A local array tested through the frame (`mov.w #off,r0; mov.b @(r0,r14)`) while the call after it takes
     `&s + off` from the struct pointer register is `if (*s.name) p = strdup(s.name);`; `s.name[0]` shares one
     address for test and argument.
   - A backward `bra` into the middle of straight-line code with nothing hoisted is `goto again;`, not a loop:
     `for (;;)` lets loop.c hoist the function addresses and constants into call-saved registers.
   - 2.95 emits the string literals of a pointer table's initializer in reverse, where the declaration is parsed:
     strings that ascend in `.rodata` while the table in `.data` points at them in descending order are one `const
     char *t[] = { ... }` written in the table's order, not named arrays. An array whose strings sit between two
     literals of one function is a block-local `static` inside it.
   - A function's own literals follow expansion order: a string that sits first in `.rodata` but whose call is
     laid out second is the `then` arm of an `if (x == 0) { A } else { B; return }` (pstore_restore_state).
   - CSE shares a `dev + 0x1fc` base through a fall-through test into the next block (`@(28,r8)` for a later
     `dev->power.pschar`); an early `if (!(flags & F)) return 0;` instead of `if (flags & F) { ... }` and a
     `(ps = dev->power.pschar) == NULL || (hdl = ps->hdl) == NULL` test give the `@(r0,rN)` loads the original has.
   - A `mov #1,rN` between a compare and its branch, followed by a `negc` store-flag on the fall-through, is
     `if (a == b && c == d) x = 0; else x = 1;` (tto_checkclients): jump.c turns the if/else into a set before
     the branch. `x = 1; if (a == b) x = c != d;` puts the `mov #1` before the loads.
   - A constant argument loaded before a CSE'd address argument (`mov #4,r5` ahead of the `&extra->flags` base
     the next call reuses) is a local assigned right before the call: `ev = EVENT_SIGHUP; atomic_set(&extra->flags,
     ev);` (io_close_ocb). The same local initialised at its declaration does not move it.
   - A large-offset base (`dev + 0x1fc`) that the first load already uses, kept in a callee-saved register across
     a call, needs the tests nested (`if ((ps = dev->x) != NULL && ps->hdl != NULL) { ... }`): an `||` early return
     leaves a label before the call block, CSE starts over there, and the first load goes through `@(r0,rN)`
     (pstore_save_state).
   - `return x;` inside a loop is moved out of the loop only when an earlier barrier exists: early `return`s
     before the loop give one. A found-return that stays inline (`bf next; ...; bra exit`) means the guard is
     `if (a && b && c) { loop }` with one `return` after it.
   - 2.95 only duplicates a loop's exit test at the loop entry when the test has no label in it, so a
     duplicated test with `||` or `&&` was written twice: `if ((n == 0 || --n) && *++p) do { ...; if (n != 0 &&
     --n == 0) break; } while (*++p);`.
   - A 20-byte block copied from the caller's frame to the outgoing stack before `vsnprintf` is a `va_list`
     parameter passed on by value (SH `va_list` is a five-word struct).
   - A call result copied to a call-saved register (`mov r0,r9; cmp/eq #-1,r0`) and never read again is
     `rc = f(); if (rc == -1) { cleanup(); return rc; }`: cse turns the return into `mov #-1,r0` but the pseudo
     stays live across the cleanup call. Two such checks sharing a register that a busier pointer should have lost
     to one variable are two block-scoped `int rc;`.
   - A `pthread_mutex_lock` result and the following loop counter in the same register, with the counter
     compared unsigned (`cmp/hs`), are one `unsigned i;`: `i = pthread_mutex_lock(...); if (i != 0) { log; return; }
     for (i = 0; ...)`. A separate `int rc` gets its own pseudo and shifts the allocation.
   - An argument reloaded from its call-saved copy (`mov r4,r9; tst r9,r9; bt; mov r9,r4`) although `r4` still
     holds it is `if (p == NULL) return NULL;` as its own statement: the skipped return leaves a label there until
     the cross-jump, and reload_cse forgets register values at a label. `if (p && ...)` drops the move.
   - `mov #32,r1; cmp/gt r1,r8; bt` followed by `mov r1,r8` for `c = ' '` has the `c <= ' '` branch as the
     fall-through: write `if (c <= ' ') { ... c = ' '; } else ...`, so cse still sees the constant in the register.
   - A loop's exit tail that sits before the loop, right behind a call that never returns, was written inside
     the loop (`if (done) { finish; break; }`): the block is moved out to the nearest earlier barrier, and a
     `noreturn` call gives one. The missing epilogue after such a call is the sign of the attribute.
   - A backward `bra` to the function's first statement that reloads the parameter registers
     (`mov r0,r12; mov r11,r10; add #1,r10; bra`) is tail recursion: `return f(n, end + 1, create);` becomes a jump
     at `-O1`, with nothing hoisted. A search loop inside it whose entry test is duplicated although the body ends
     in `break` has a block-local declaration in the body (see the `BLOCK_BEG` note under item 6).
   - A loop whose entry test copies its address pseudo into another register (`mov r1,r3`) that the body then
     uses, where the original recomputes `dir+64` at the loop top, is not a `for` with an `&&` condition:
     cse_around_loop reuses the duplicated exit test's registers. Write the guard and the loop apart,
     `if (d && d->a != x) do { ...; if (d == NULL) break; } while (d->a != x);`.
   - A pointer to a local struct kept from the setup into the loop (`mov r0,r10` of the frame offset) with the
     `return 0` shared with the loop exit is `while (c.next <= c.end) { ... }`, not `if (pos > end) return 0;
     do { } while (...)`.
   - A failing tail reached from several tests where the call's own `-1` is returned through the shared
     `return r0` (no `mov #-1,r0`) is a mix of exit forms: enumerate `return -1;`, `return var;`, `goto fail;`
     and the tail shape (`if (n <= 9) { errno = EIO; return -1; } ...; return caps;` against `if (n > 9) {...}`)
     per exit; the score moves in jumps, not gradually.
   - A short or int compared with an immediate and with another variable that lands in r6 in the original but
     r0 in ours (`mov r6,r0; cmp/eq #-1,r0` against `cmp/eq #-1,r0` directly) is written constant first:
     `if (-1 == l || len == l)`.
   - When locals keep the right code but the wrong registers or spill slots, brute-force merging each ordered pair of
     locals into one variable (rename one into the other, drop its declaration) and score each variant; a loop index
     shared with an unrelated count has fixed a function outright.
   - Stores of a constant to a spilled flag (`mov #1,rN; mov.l rN,@(4,r14); bra end`) are output reloads, and
     the reload register rotates round-robin (`last_spill_reg`) through the spill registers in insn order. The
     final jump pass then crossjumps the blocks that ended up with the same register, so each surviving block
     stands for a group of `flag = 1; break;` sites. List the surviving blocks with their registers and every
     branch target (table entries, out-of-range `bra`) that reaches each one, then assign each source site to a
     block. A site that jumps to a block whose register its rotation step can't produce is a `goto` to a shared
     label (`unknown: bad = 1; break;` just before `default:`). A rotation one step short means a site that got
     merged away: an explicit `case 0: case 2: case 7: bad = 1; break;` before an identical `default:` both
     consumes a step and widens the jump table to start at 0 (`mov #7,r1` instead of `mov #5; add #-1`).
   - A local that lands in the last spill slot in the original but an early one in ours was given a hard
     register by global alloc and only spilled during reload. Ours is spilled from the start because it is
     live across calls it never needs to survive. Declaring it in the block that uses it
     (`{ int c = ...; ... }`) shortens the range.
   - A loop whose entry test is gone in the original (cse folded it from an enclosing `if (str < len)`) needs
     the same comparison form as the enclosing test: `n < len`, not `len > n`.
   - A field value the original keeps in a register across a branch target (`tst r0,r0; bf L` and at `L` the
     value is used as `@(r0,rX)` or `mov r0,r4`) is a local variable (`if ((parent = dir->parent) == NULL)`).
     At `-O`, cse does not carry it across the jump. Re-reading the field also creates `dir+64` address
     temps that inherit `dir`'s argument-register preferences when `dir` dies there, and those push other
     locals out of r2.
   - `*ret = 0; ((char *)data)[*ret] = 0;` gives `mov.l r0,@rN; mov.b r0,@(r0,rD)` when r0 is known zero;
     `data[0]` gives `mov.b r1,@rD`.
   - A variable whose address is taken (`straddstr(..., &p, &len)`) gets its frame slot before reload spills.
     A flag that lands after a spilled pointer in the original is a separate, ordinary variable.
   - One countdown reused for a request timeout and a retry loop shares one hard register. Separate
     variables let each take the register of whatever is dead there.
   - A conditional exit whose far branch goes through the `bra` of the default's `return CONST` block, not
     the `bra` of a `break`, is `if (ok) { ...; return 0; } return CONST;` placed after the success block.
   - A pointer the original keeps in a callee-saved register across a call and never uses again
     (`mov r8,r9; add #12,r9; ...; mov r9,r4; bsrf`, then fields read as `@(16,r8)`) is kept live by a store
     that is deleted after reload. Little-endian conversions of 16-bit fields are that:
     `img->hdr.height = ENDIAN_LE16(img->hdr.height);` is a load and a self-store that cse keeps and reload cse
     drops. The same statements put the field address in r2 instead of r1. 32-bit self-assignments emit nothing.
   - A loop entry whose compare is gone but whose `bt` remains after an unrelated store
     (`cmp/hs r2,r9; bf; mov #1,r1; mov.l r1,@r14; bt exit`) has the bound in a local that is assigned again in
     the loop initialiser: `n = dir->n; if (pos < n) { flag = 1; for (n = dir->n; pos < dir->n; pos++)`. The
     second assignment gives the local a new cse quantity, so the entry test is not folded, and reload cse
     deletes the repeated compare.
   - A call whose PLT address is loaded before its arguments into a register other than r1 (`mov.l L,r2;
     mov r8,r4; ...; bsrf r2`) was hoisted by the loop pass; `-O` has no scheduler. With no backward branch
     in sight the source is `while ((err = f(...)) == 0) return err;`: the test holds a call, so the loop
     starts with a jump to it and is not phony, and the body vanishes once `err` lands in r0. A frame offset
     constant for an `&local` argument is hoisted with it. `do { } while (0)` and `for (;;) { ...; break; }`
     are phony loops and hoist nothing.
   - One variable reused for two unrelated values (a byte count, then an end pointer through casts) conflicts
     with everything live at either assignment. `expand_preferences` passes hard register preferences between
     a set's destination and the pseudos dying in that insn only when they do not conflict, so separate
     variables change which temp inherits a preference: `end = rx->data + size + 1;` hands `size`'s r0
     preference to the `rx->data` temp, which takes r0 and pushes `size` to r3.
   - A log call wrapped in `do { } while (0)` (an `MME_LOG(...)` macro) changes three things. It adds a loop
     depth, so flow counts each pseudo use twice. The constant register arguments (`mov.l fn,r5; mov.w line,r6`)
     are then loaded before the stack arguments and their `?:` branches, instead of being moved down to the call
     by local-alloc's single-use replacement. A `log; rc = -1; break;` block after it stays inline instead of
     being moved after the loop by `find_and_verify_loops`. And cse keeps the redundant `mov #-1,r11` there.
   - An argument the original loads before the call sequence (`mov.l @r0,r1; mov.l @(4,r0),r2; add #-8,r15`,
     then the register arguments) is a local assigned in its own statement (`child = *cell; f(db, msid, child);`).
   - A call result that is only tested still goes through the variable in the source (`rc = f(); if (rc == -1)`,
     not `if (f() == -1)`). The copy disappears, but flow has counted it: `rc` gains two refs per call, conflicts
     with everything live at the call, and the reload sequence after it shifts. Signs: a variable set late that owns
     the first callee-saved register, two variables with disjoint lives in different registers while a third is
     spilled, or `rc` outranking a busier 64-bit variable. Try this before anything else when registers are permuted.
   - Reload registers are handed out round-robin across insns (`r1 r2 r3 r7 .. r0`), but only among hard registers
     some insn picked for reloads, and reload avoids heavily used ones. Registers rotated against the original from
     the first spill on (`mov #0,r3` against `mov #0,r7` for the same store) mean the spill set differs: fix the
     global allocation first (which local sits in r2/r3), then the rotation follows. A run of reloads that is one
     register off from some point on means one reload more or less before that point, usually a loop-hoisted constant
     or call address that got no hard register and is rematerialized at each use (`mov.l L,r2; jsr @r2` next to `mov.l
     L,r1; jsr @r1` for the same function). Identical tails with different reload registers are not cross-jumped,
     which also shows which copies sit inside the loop.
   - loop.c hoists a constant or address when `threshold * savings * lifetime >= insns in the loop`. The threshold is
     `1 + non-fixed regs` with a call in the loop; on SH4 it starts at 33 and drops by 3 per hoisted value, in insn
     order (`-dL` lists savings and life per candidate). Near the limit, statements placed after the loop instead of
     before its final `break`, an error path with its own `close(fd); return -1;` instead of a `goto`, or `for (;;)`
     under an `if` instead of `while` decide it. A value the original recomputes or reloads inside the loop while
     other things were hoisted means its loop had more insns than ours: a dead `o = NULL;` after `free(o)` adds one,
     as does assigning the call result in the condition (`i < 5 && (err = usbd_detach(device)) == EBUSY`,
     ptp_attach_check). A hoisted value in a call-saved register conflicts with `rc` only if `rc` is set inside that
     loop.
   - A spilled local stored as `mov #1,r0; mov.w L,r3; add r14,r3; mov.l r0,@(44,r3)` instead of
     `mov #1,r3; mov.w L,r0; mov.l r3,@(r0,r14)`: reload always builds the base form and `reload_combine` turns
     it into the indexed one when `r0` is free, so the constant got `r0` from the round-robin.
   - A loop body laid out before its test, entered by a `bra` to the test and left by a `bra` at its end, where
     the source reads like an `if`: `while (cond) { ...; break; }` (purgeable_init, with the assignment in the
     condition). `expand_end_loop` rotates the test below the body.
   - `mov #0` arguments after `if (rc == -1) break;` where ours has `movt`: the test and the statements after it
     are one `do { if (rc == -1) break; ...; } while (0);`, whose loop notes end cse's knowledge of the T bit.
   - `if (p != NULL) changed = 1; else LOG;` shares one `changed = 1` block among the branches and leaves the log
     last; the test written the other way round, or with `goto out`, moves the blocks.
   - A local passed to a `char` parameter that the original reloads with `mov.l` is declared `char`; an `int`
     local is narrowed with `mov.b`.
   - A result `mov r11,r0; cmp/pz r0; bf end; mov.l count,r0` is `return rc >= 0 ? count : rc;`. An assignment
     `if (rc >= 0) rc = count;` goes through r11.
7. GCC 2.95 `-O2` (haifa scheduler; libi2c-hbfpga with `-fPIC`, deva-ctrl-hbfab). Dumps: `-da` with `TMPDIR` set
   inside `nix develop` keeps `.rtl`, `.lreg`, `.sched2` (the haifa trace lists each ready list and the issue order).
   Read `.sched2`'s insn dependences (`REG_DEP_ANTI` lists) before trying source orders; most near-misses are one tie
   or one extra dependence.
   - A logging macro written `do { ... } while (0)` leaves loop notes that stop CSE: the original reloads a GOT
     address in the next block and the shift count and operand of `major | minor << 20` trade registers. The
     macro is a bare `{ if (...) { ... } }` block.
   - A pool constant loaded into its argument register last, after the other argument moves and the stack
     store (`mov #4,r7; mov.l r13,@r15; mov.l .L,r5; bsrf`), is a function-scope local (`int cmd = DCMD_X;`).
     Written in the call, or as a block-scope local, the load is scheduled first.
   - `add #1,r9; add r9,r8; add #1,r10; add #-1,r9; add r9,r10` is `buf += n + 1; len++; len += n;` (regmove
     computes `n + 1` in place and undoes it); `len = n + len + 1` adds the 1 last, `len + 1 + n` shares the sum.
   - A `char buf[100] = "..."` whose `memcpy`/`memset` sits behind the first `if` is declared in that block.
   - `static const` scalars are emitted in `.rodata` in definition order even when nothing reads them, and reads
     fold to immediates: words at the start of `.rodata` that no code references are such constants.
   - `.dynstr` lists an object's globals in the order of their definitions in the file: a `const` array that
     lies first in `.rodata` can still be defined after the `.data` variables.
   - At `-O2` (scheduler) a two-insn order nit is usually statement form, not order: `i++, j += n` in the `for`
     increment against `j += n;` in the body, or `if (a) *p = a; else if (b) *p = b; else return E;` against
     an assignment inside the condition.
   - A `mov #0,rN` scheduled into the prologue before the argument checks is a local initialised at its declaration
     (`int i = 0;`, `p = NULL`, `uint32_t flags = 0;`); later stores of 0 reuse that register, the later variable that
     shares it names the local, and a loop whose counter was initialised that far away is not reversed into `dt`.
   - A stack argument read with `mov.w` and extended only at its use is a `short` parameter cast at the use; an
     `unsigned short` parameter is loaded as a long and extended at once.
   - A store to an outgoing stack argument held back until after every load in the block has anti-dependences on
     loads alias analysis cannot separate from `@r15`. If the original stores it earlier, the table read for
     another argument is `const` (`static const` table, still in `.data` under `-fPIC` when it holds pointers):
     unchanging loads have no anti-dependence.
   - Two stack-local stores the original keeps in source order but ours swaps (a `tmp = a; a = b; b = tmp;` swap
     of address-taken locals) are volatile stores: an inline `swap(volatile uint32_t *, volatile uint32_t *)`.
   - Address-taken locals re-read after the call that filled them (`next(arg, &src, &dst)`) get anti-dependences on
     later stores through pointers, which raises their priority. If the original loads them later, they are
     `volatile` locals; the order of the inline helper's parameters then sets the order of those loads.
   - An inline helper copies its arguments into pseudos before its body, so a value the original loads after the
     helper's first field load is copied there (`uint32_t s = src;`) in a hand-inlined block.
   - A store the original makes at the join of two branches, before the next load, is a store in each branch
     (`ch->done = -1;` / `ch->done = 1;`) that cross-jumping merges; one store of a `done` variable after the join
     is scheduled below the load. Reusing an earlier local for a new value (`ctrl = (ch->chcr | 0x40) & ~0x80;`)
     keeps the register the old value had, so it is not `r0` with `or #imm,r0`.
8. For register allocation questions, build a private `cc1` (a patched copy of the `.#gcc-3_4_4` build tree in
   `/tmp`: add the `fprintf`, compile it into `libbackend.a`, `make cc1`) and read the `-dg` dispositions. Print the
   allocno priorities after the allocation loop in `global.c` / `local-alloc.c` (refs, freq, live length; priority =
   log2(refs) * freq / length), or each `find_reg` decision (allocno, refs, live length, conflicting hard regs,
   `regs_used_so_far`): pass 0 only reuses registers already given out, so a pseudo skips a free lower register only
   if something allocated there conflicts with it.
   cse's paths can be traced without a patch, with gdb on a `-g` build of the i686 `cc1`. At `break
   *cse_basic_block`, `eax`/`edx`/`ecx` hold `from`, `to` and the `branch_path` array (regparm). Each 8-byte entry
   is the branch insn (`INSN_UID` at offset 4) and its status (0 taken, 1 not taken, 2 around), and the array
   ends at a null branch. This lists every path with its followed branches, so it shows which tests reach a
   block and how many entries that takes.
   `-dl`/`-dg` write `.lreg` (refs, live length per pseudo) and `.greg`. 2.95 multiplies the priority by the
   pseudo's size in words, so a `uint64_t` counts double.
9. When no plain source shape gives the original's allocation, mark the place in the source and use one of these.
   They are local to one function.
   - A GNU local register variable (`register int ret asm("r9");`) pins a value. It conflicts like a hard register
     with everything live across it, so it is only usable where the pinned range is short. `cse_insn` never deletes a
     redundant set of a hard register and never substitutes one for a pseudo, so a pinned variable also keeps a
     redundant `ret = 0`, and a copy of a parameter pinned this way stays a pseudo of its own. A zero that must then
     come from it has to name it (`out->error = ret;`). Declared without an initializer and assigned right before
     its use, the pinned range starts there, so an earlier constant can still take the same register
     (`register int m1 asm("r1"); p->a = 1; m1 = -1; p->b = 0; p->c = m1;` keeps both 1 and -1 in r1).
     A pin only holds where the value is computed straight into it: a copy from a pseudo (an inline getter's
     reference or return value, a sign-extended `short`) is copy-propagated by gcse and the dead pin set dropped, so
     read the member directly (a `friend` declaration where it is private). Jump bypassing does not see through a
     pinned flag: an arm that sets it to a constant only to test it at the join becomes a `goto` into the join's body
     (`handleReconnectIndicator`). A byte loaded into r0, extended there and copied (`extu.b r0,r0; mov r0,r12`) is
     `register unsigned int t asm("r0"); t = c->event; ev = t;` with an `unsigned int ev` (an `unsigned char ev`
     re-extends: `extu.b r0,r12`) and casts at the byte compares (`(unsigned char)ev <= 7`) (avrcp_connAvctpEvent).
     A loop pointer that global alloc puts one register off is `register struct dl *n asm("r3");` (bt_l2txNext).
     A base that dies at the load of the first list entry, which then reuses its register, is two locals pinned to
     the same register, with the head address formed from the base before the load (bt_lnkReqStart).
   - An empty `asm("" : : "r"(x));` makes `x` live at that point without emitting code, which keeps other values out
     of its register (an initializer would move the set, and `x = x` is deleted before flow). The `busy` variant for
     an unused callee-saved register is in item 3. An `asm` without outputs is volatile and cse flushes its whole
     table at it, losing equivalences such as a flag register reused for a later constant 0; `asm("" : "+r"(x))`
     is not volatile. sched2 also does not move insns across a volatile asm, so to keep hard registers busy without
     a barrier define pinned variables with `asm("" : "=r"(a), "=r"(b))` and use them in an asm whose output is
     used later (`asm("" : "=r"(i) : "0"(0), "r"(a), "r"(b), "r"(m->count))` for a loop index). Place the
     definition before the range of any pseudo whose priority must stay; a `"+r"(c)` output makes the asm's other
     outputs conflict with `c` (MCtrl_GcfMsgMgr_Event_AvrcpDisconnectedCB, ServiceDisconnectCB). A constant stored
     to a global whose address takes the constant's register (`g = 13` as `mov.l =g,r1; mov #13,r2` against the
     original's `r2`/`r1`) is `int v = 13; asm("" : "+r"(v)); g = v;` (bt_hciConnRequest). The same output asm on
     a pointer keeps regmove from adding in place (`h = &s.handle; asm("" : "+r"(h)); *h = K;`, bt_scoAlloc), moves
     a call's `mov r14,r4` after the stores before it (`e = &ev; asm("" : "+r"(e)); cb(e, ...)`, bt_runAction),
     and on two `char` temporaries lets both loads go before the first store (btmgr_nameRequest; a struct type
     shared by source and destination does the same).
   - A load that waits for a store through a byte pointer (`*p++ = x`) moves above it when that one store is a
     field (`g->f65 = x; p++;`, bt_hciInqStep). Two members of an anonymous union alias each other; two externs
     with the same `asm` label but separate struct types don't, so a load moves above the other member's store
     (bt_dlcClose). `long` fields in a stack message filled from `int` fields of a global let sched2 drop the
     stores' priority below an unrelated add, as no load depends on them (BssGap_ExecDeviceSearchS1). The other
     way, zero stores to two named fields that schedule too late are `((int *)&d->lnk)[1] = 0;`, which keeps them
     ordered with the struct's other stores (btio_devConnect).
   - Postreload replaces a reload of a spilled value with the register or constant it knows the frame word holds.
     A stack message declared as a union of a raw byte array and the field struct keeps those reloads, as the field
     stores no longer leave the frame words known (nvdsp_msg_write). Zero-filling a whole stack struct with
     `memset` before its field stores, instead of zero stores per field, leaves the zeros dead stores remove and
     gives the original's zero-pair registers (nvdsp_chan_open). A table of `{function, 0}` pairs filled in a
     constructor is an array of pointers to member functions (`ops[i] = &C::f;`, ddsp_c).
   - sched2 raises a store's priority when it may alias a later load on the critical path, so the store order of a
     stack message follows alias sets: a `void *` field aliases a `void **` table load, a store through a union
     member or `*(void **)&m.f = (void *)x` gets alias set 0 and ties to every load (dsp_shm_msg; `__may_alias__`
     did nothing in q3.3 C++).
   - An or-term and a widened byte both taken from r0 in the original are two `register unsigned int x asm("r0")`
     locals, the byte widened from a `signed char` temporary (`t = (unsigned char)b`; an `unsigned char b` is
     propagated and loses the pin) (bt_utf16ToUtf8).
   - Without a pin: an expression computed into a block-local temporary used twice goes to r7 by local alloc and
     blocks r7 for global alloc (`n = (c->ktail - c->khead + 15) % 15;` before `tail = c->ktail;`); a spilled `x`
     compared as `x != expr` gets r0 from reload (`cmp/eq` wants its first operand there); an array-member store
     `c->keys[i] = v` is not taken to alias a `char` field of the same struct, a store through `*p` is
     (avctp_sendKey). A flag re-tested after each call (`if (g) f(); if (g) h();`) loses the re-tests when the first
     jump pass threads the false edge; `if (int c = g)` gives each test a fresh pseudo, so threading waits until
     after gcse and the call blocks keep their own constant loads (an `asm("" : "+r"(g))` instead makes the test
     part of the call block, and cse/classic gcse share the callee address in a callee-saved register). A constant
     kept in a register across the function (`r13 = 0xffff`) is a local `int k = 0xffff;` compared against.
     Recompute the flag where the original does (cse paths end every 10 blocks): the hand-written static
     initializers of MMI3GApplication's `bt/` units (`staticInit`, labelled `__asm__("FUN_...")`, like
     io-media-nvidia's `mixer_static_init.cc`) match this way.
     A cse path holds at most 9 followed jumps (`--param max-cse-path-length`, diagnosis only), and classic gcse
     replaces a load only where exactly one computation of it reaches. So a callee address that every arm of an
     else-if chain calls through one register while the block after the join reloads it means cse did not reach
     some arm: that arm's own load reaches the join, gcse gives up there. Sweeping the parameter shows which arms
     the original's paths covered; known-constant tests (`int g = 1; if (g == 0) return;`) each add one followed
     jump. When the original's path is one jump shorter, a dead test with a store in its arm
     (`int ok = 1; if (ok == 0) { d->f40 = 1; return; }`) at the path's start uses up one slot; a bare `return`
     arm adds none (a2dp_srcInit). The CGMmePlaybackMainFSM triggers need none: their chain sits in a run-once loop (`bool done = false;
     do { ...; done = true; } while (!done);`). The loop's top label still has its back edge when cse walks the
     path from the function start, so that path ends there and no arm knows the register of the first call; cse
     then folds the bottom test inside its own block, and the loop is gone before gcse. A flag set only before
     the loop (`do { ... } while (again);`, or `if (again) goto top;`) is not folded until cprop alters jumps,
     after classic gcse: the arms' loads then reach each other through the back edge and no arm shares the
     register. Statements the original schedules into the first test's block (`m_inAction = 1`) are inside
     the loop. With two followed jumps before the chain, arm k is covered
     when k <= param - 2. A per-group `if (!processed)` after the arms' join does not do the same thing: classic gcse
     runs before jump bypassing, so the uncovered arms' loads reach the later groups' arms through the guard blocks,
     and those arms reload too. A test's load that starts a new cse path and is shared by a later test in another
     block gets reloaded there: gcse turns it into a copy of the earlier load, and the second cprop pass turns that
     copy back into the constant.
     A store that takes an outer zero register in cse1 while cse2 must not know that register is zero (a spilled
     loop counter `i = 0` stored from `ret`'s r12, the zero stores before it in the same block also from r12):
     write the copy (`for (i = ret; ...)`) and end cse2's path in front of it with a back edge that only cse2 can
     fold: `again: z = 0; if (*(char *)&z != 0) goto again;`. In cse1 `z` is still an addressof MEM and the narrower
     read is not the stored value; after the purge cse2 folds the jump inside the label's own block, so the label
     is gone and nothing is left in the output (a2dp_sinkProfileInit). An inline's parameter fed the outer `ret`
     becomes a constant pseudo in cse1 that reload rematerializes, so the code goes into the caller by hand (a
     block with the parameters as initialized locals). Put the label after any call in the block: a jump target
     block that loses its call to the label loses the call heuristic's prediction, and reorg then fills that
     jump's delay slot from the target.
   - A `while (!f) { ... break; }` cuts the cse path only while its rotated bottom test survives the first jump pass.
     When the body always breaks, that test is reached only from the entry jump, so cfgcleanup merges the block
     before the loop into it (`m_inAction = 1; bool f = false; while (!f) ...`) and the path runs on. `break`
     arms whose jump forwards out of the loop are moved by loop.c. They stay in place when they jump to real
     code still inside the loop, such as a trailing statement before the final `break`, or `f = true;` ahead of
     the bottom test, which cse then folds.
     The `.cse`/`.cse2` dumps (`-da`) print `;; Processing block from A to B` per path. cse re-runs every path from
     each start label and its replacements stick, so a register the original leaves unsubstituted was outside every
     path that knew its equivalence. A zero store written `clrt; movt rN` is cse putting in the T register for the
     constant: the test just taken left T known zero, and no pseudo was known zero on that path. A conditional
     jump to a label with several uses is not a path entry and does not count toward the 9; the path runs on
     through the fall-through. Within a path, of two pseudos holding one value the longer-lived one stays
     canonical (`make_regs_eqv`), so an inline's pointer parameter equal to an outer base (`f(c, (T *)((char *)c +
     0x1bc))`) folds into that base however it is passed (second parameter, `const`, nested inline). A pin
     (`register T *s asm("r10") = ...` at the inline's start, handed to a nested inline) keeps such a copy; read
     directly through the pin, the copy got folded back. "Longer-lived" is the last use
     (`REGNO_LAST_UID`) past the path end: a parameter copied to a local after its null test (`if (conn == 0)
     return; c = conn;`) gives the late `mov r4,rN` in a switch dispatch, and cse2 redoes the choice with new last
     uses, so a zero shared by two arms comes from whichever pseudo is used later (a2dp_avdtpEvent).
     The last uses cse2 sees are cse1's substitutions: an arm cse1 did not follow keeps its own zero pseudo, so the
     earlier zero stays short-lived and another register equal to zero there wins. cse1 does not follow a branch
     whose label has two uses; a second jump that cse1 itself folds away (a test jump1 cannot thread, e.g. on a
     value just stored to memory) leaves no trace by cse2. A loop end note also stops cse1 only, but the loop notes
     stay to the end and are sched2 barriers.
     An outer register in one part of a block and a copy of it (`mov r8,r10` at the block start) in the rest need not
     be a cse path break. The rnreg pass's hard-register copy propagation (`copyprop_hardreg_forward`, on at -O1)
     runs after the post-reload crossjump and replaces the copy by the original register only in blocks with a
     single predecessor: everything before a crossjumped tail (two arms merged at their Close `jsr`) shows the
     outer register, the merged tail the copy. It also stops where the original register is reused (a constant 0
     moved into r8 before the next call). Check `.30.rnreg` against `.26.postreload` before hunting for a path
     break; cse then only has to keep the copy pseudo canonical. A never-taken `while (!done) { ... return 0; }`
     around an inline's body does that for diagnosis (cse1 enters at the moved bottom block without the outer
     value), but it is invented code, not a match.
     A loop statement that compiles to nothing (`while (0) ;`, e.g. a trace macro; `for (;0;) ;` too, not
     `do { } while (0)`, which expands as a null loop) leaves LOOP_BEG/LOOP_END notes. cse1 ends its path at
     LOOP_END, cse2 does not: the code after it gets its own address pseudo in cse1, and cse2 turns that into a
     kept copy of the outer one because the outer pseudo's last use is now the earlier one. The notes are sched2
     barriers, so the order of an inline's parameter copy and the first constant load tells on which side of the
     copy they sit (a2dp_audioClose: before each `ret = a2dp_xxxClose(c);` in the caller).
     A path that skips around an `if` body forgets every pseudo set in that body.
     Call results checked as `if (f() != 0) ret = 1;` on a local that every branch overwrites before `return ret;`
     (`unsigned char ret;` without initializer, `ret = 0;` at each branch end) leave no code: life deletes the dead
     sets after cse2 and the jumps go with them. Both cse passes still see the jumps, and each is a followed jump
     of the path. Two signs. A zero stored from a fresh register (`mov #0,r8`) later in a block whose first store
     took the function's zero-initialized `ret`, while a test result from the function top (`isSink == 1` kept in
     r13) is still reused: the path from the function start ran out of its 9 jumps inside the block, and the rest
     was covered from the next start label, the first test's else label, which lies after `ret = 0` (the
     `.cse2` dump lists `from 2 to N` paths up to the last check's label and the block end only `from <else
     label>`; a2dp_audioClose's stream arm has 6 tests and 4 checked calls). An address recomputed after a
     one-test `if` body (`mov.w 0x1bc,r9; add r12,r9`): the body ends in such a check, its jump lands on the `if`'s
     join, and a label with two uses ends the path in both passes. The local needs its real use: with `return 0;`
     in the branches it is trivially dead and gone right after cse1. With an initializer cse deletes the
     branch-end `ret = 0` as a no-op, the local lives across the calls and reload loads the constant into r1
     where the original has `mov #0,r0; extu.b r0,rN`. The block-local zero takes r8 in local-alloc and so moves
     what global alloc puts in r8 to r10 elsewhere.
   - cse flushes its whole table after every 1000 insns of one block (`cse_basic_block`, notes not counted, the
     count restarts at each block start). In a straight block longer than that (an unrolled filter), an address
     the original computes again although an equal one is still in a register or slot (`mov.w` constant plus
     `add` where ours has a register copy, e.g. a loop invariant that loop.c hoisted to the block end) was past a
     flush. Count the insns from the last label in the dump before `.cse2` (`.ce1`): 968 against the needed 1001
     in sbc_encode's window8. Source forms that leave the code alone still change the count (a result local with
     `r += ...`, local copies of inline parameters, nested inlines), and so do the leftovers of cse1's own flushes;
     sbc_encode's `sbc_mul` needs all three to get there (1014), and what the original had instead is not known.
   - The reload round-robin (`last_spill_reg` over the spill set in register order) runs through the whole
     function, so one reload register off in several far-apart places (`r2` for `r3`, `r0` for `r1`) is one spill
     set member too many or too few, or one reload more or less earlier on. A register can enter the set through
     an address reload that inheritance later deletes, which leaves nothing in the output. In a2dp_avdtpEvent the
     cause was the liveness of the outer `ev`: the last case's inline takes it too and tests `if (ev == 0) return;`
     after its `c` test. The test leaves no code, but with it the reload registers of cases 1 and 17 came out right.
   - A null test of a pointer parameter as the first operand (`if (ev != 0 && c->cfg == 0)`) is deleted, yet in cse1
     the else label still has two uses, so cse1 does not follow into the else arm. As the second operand
     (`c->cfg == 0 && ev != 0`) or as an early return it gives other code.
   - At `-Os` global alloc ranks a pseudo by `floor_log2(refs) * refs / live_length`, and a constant that cse
     replaces with a register known to hold it counts as a ref of that register. Before reaching for these tools,
     check whether such a substitution lifts a pseudo over the one the original kept (`informationPairingComplete`:
     `m_selfConnectionStep = 0` in an `isEmpty()` arm used the comparison flag; `= ...length()` spills it).
   - A read through a `volatile` cast forces a reload that alias analysis would otherwise remove, without changing
     the rest of the function's allocation as a `volatile` field does.
   - `local-alloc` leaves a pseudo whose preferred class is `R0_REGS` to global allocation
     (`CLASS_LIKELY_SPILLED_P`), so a value the original has in a local-alloc pseudo of class R0 may need a pin.
   - Parking the function as asm (section 6) while its near-miss C stays compiled.
10. Unstripped binaries with DWARF (`-g` objects) have to match in `.debug_*` too:
    - gas 2.13.2.1 (`$BINUTILS_2_13_2_1`, gas only, target `sh-elf`) keeps `.file N "dir/name"` whole in the line
      table's file list (no directory table; 2.14 and later split it) and writes the local `*ABS*` symbol itself. The
      decoded line program is the same with 2.16.1; only the header differs.
    - A Windows or Cygwin build tree is recreated in a temporary directory whose path has the length of
      `DW_AT_comp_dir`, with backslash-named copies of the sources and the original relative `-I` directories (section
      3); afterwards `DW_AT_comp_dir` and the first `.file` are rewritten in the `.s`. GCC 3.4 writes the DWARF
      lengths and offsets as constants, so only a same-length string can be replaced.
    - Statement lines come from the line table; a function's `DW_AT_decl_line` is the line of its `{` and the
      parameters' the line of the declarator (equal when the `{` ends the declarator line). Struct member lines and
      the typedef line (the closing `}`) come from the DWARF.
    - GCC 3.4 `-g` with `-feliminate-unused-debug-types`: type DIEs are created in declaration order and unused ones
      pruned at the end, but base types are never pruned. The order of `long long`, `short`, `signed char`, `void *`,
      `double`, `long` ... between the used types therefore shows which typedefs the system headers had and where
      (`src/ShowDisplayables/include/` recreates it). Line-table file numbers go by the order the pruning walk reaches
      a used DIE (functions first, then the file-scope variables), not by include order. An `extern` variable gets a
      declaration DIE when an inline function in a header uses it.
    - `.debug_str` is written in hash-table slot order (`htab_traverse`), and every name of every DIE goes into the
      table, pruned ones too. To get the firmware's order, the table size and the set of names must fit (a 1021-slot
      table holds 382 to 765 distinct strings): a stand-in header with an enum of filler names does it. Use a `cc1`
      that logs `add_AT_string` and a Python model of libiberty's `htab` to pick names before compiling.
11. Repeat until `elfcmp.py` reports all functions identical, then fix the container (flags, symbol order, dynsym
    sizes) until `cmp` passes. More shapes from the large binaries are in section 8.

## 6. Writing the build script

Copy `src/getTime/build.sh` (new layout) or `src/fileset/build.sh` (old layout): paths of the original and its
libc, SDK objects, libc stub, one compile line per object with its compiler and flags, the link line, `cmp`. Keep
every flag in the script; nothing should depend on environment variables. The script takes its output directory and
the firmware (`hnav` when left out) as arguments and writes nothing outside it. A script that reads the firmware or
its placement sources `tools/fw.sh` with the firmware: `$root/firmware/${FW_TREE}ifs-root_41` is the unpacked
ifs-root, and `fw_place <path in ifs-root>` sets `$fw_paddr` and `$fw_size` from `layout/<fw>.place`. Next to it,
`src/<dir>/build.mk` declares the make target: `COMPONENTS += <name>`, `<name>.out` (the file in the output
directory), `<name>.deps` (other `src/` dirs it reads), `<name>.orig` (the file it rebuilds, relative to the
firmware's tree, e.g. `ifs-root_41/mnt/ifs-root/usr/bin/ndr`: `make <name>-verify` checks it against the firmware's
sums file, and `make fw hnav` packs it there when it is in ifs-root or efs-system) and `<name>.fw` (the firmwares it
applies to, when not all). `make <name>` builds into `out/build-hnav/<name>/` and reruns only when a file in those dirs,
`layout/<name>.*`, a `tools/` script it names or the toolchain changed. Only a build whose script or tools name
`firmware/` waits for `make firmware hnav`; the others build from the repo alone.

Shared libraries: `-shared -soname`, a version script for the exports (`local: *` hides everything else, including
libgcc's symbols), and one stub per `DT_NEEDED` built from the firmware copy (`sostub.py --sizes-from layout/so/sdk<N>.sizes layout/so/<library>`;
`--version-script` for libraries with `DT_VERDEF` such as libpal_core, whose stub must define `VERSION` so the
rebuilt library gets the same `DT_VERNEED`). Put libgcc.a before the libc stub: libc.so.2 also exports
`__set_fpscr`/`__udivsi3_i4`, and whatever is found first wins. A shared library's 64-bit division comes from the
`-fpic` libgcc objects (`qnx/libgcc/divdi-fpic.s`, `_udivmoddi4-fpic.s`, reaching `__clz_tab` through `@GOT`); the
plain ones leave a `TEXTREL`. `__clz_tab` has to be `.hidden` there for the GOT order to
match (deva-ctrl-hbfab). An exported `__clz_tab` and `__ashldi3`, `__divdi3_i4`, `__udivdi3_i4` and
`__udivmoddi4` in one 32-byte aligned run padded with `nop`s are GCC 3.4's own `libgcc2` object
(`qnx/libgcc/libgcc-3.4-fpic.s`, assembled without `--no-pad-sections`).

An undefined global `_start` in a shared library's `.symtab` (not in `.dynsym`) comes from `-u _start` on the link;
`-e _start` does not add it. Local `__pic__`/`__PIC__` symbols right after the C object's FILE symbol mean it was
assembled with `--defsym __PIC__=1 --defsym __pic__=1` like the crt objects (libsysutil.so).

Data layout of a one-object library: unit-at-a-time emits file-scope variables in reverse definition order,
`-fno-unit-at-a-time` in definition order. Zero-initialized statics in the firmware's `.data` need
`-fno-zero-initialized-in-bss`. GCC 3.4 puts initialized data with relocations into `.data.rel`/`.data.rel.local`,
which ld places after all of `.data`; a firmware `.data` in plain source order comes from a compiler without them,
so fold them back on the assembly (`sed 's/^\t\.section\t\.data\.rel.*/\t.data/'`). Uninitialized variables are
deferred to the end of the file, `-fno-common` globals ahead of the `.local`/`.comm` statics, while COMMON symbols
go after `.bss` in ld's hash order, the same walk that hands out GOT slots. So when the firmware's GOT order and
`.bss` order of the same globals disagree, they were not common and the statics come first: define the globals
in a second object linked after the first, both `-fno-common` (libpal_bt's `state.c`).

GOT slots of a `-shared` link go to global symbols in ld 2.16's hash-bucket order (4051 buckets, newest first
within a bucket), so with invented names they come out shuffled. Names hidden by the version script never reach
the output: list the firmware's GOT order in a file (`=name` for names that must stay, such as imports and
libgcc's `__fpscr_values`) and objcopy every object with the `--redefine-sym` arguments `tools/gotorder.py <file>`
prints, which give the names strictly ascending buckets. With `-Bsymbolic` (`DT_SYMBOLIC`) the slots of exported
symbols defined in the library are `R_SH_RELATIVE` too and keep their real names in that order; linkso takes
them from the `export` lines.

The common symbols of an executable get their `.bss` addresses in the same hash order, so the same order file and
`--redefine-sym` arguments place them (`=__progname` for a common that libc also exports). The walk takes one object's
commons at a time, in link order: a common sorted among another object's commons was defined in that object, whatever
its bucket (mme-update's `link_map` in `options.c`). A gap between commons
that no code references is an unused common of that size. ld 2.16.1 resolves such a common to the shared
definition, with an `R_SH_COPY`, unless that definition is in the library's bss. `sostub.py --bss` keeps objects in
the stub's `.bss` where the firmware library has them, so the program's common stays (`__progname` in the program's
`.bss` without a copy reloc).

A function that resists matching can be parked in such a build. `tools/parkfn.py <original> <start> <end> <rebuilt
elf> --rename <order file>` writes its bytes as an asm body: `.short` instructions, `@PLT` imports and `@GOT` slots
by symbol (taken from the rebuilt ELF once its PLT and GOT match, or with `--orig-got` from the original's own GOT
relocations once the layouts agree), everything else raw. A call is resolved through the original's own PLT entry
(the GOT offset at entry + 20, or + 8 in ld 2.15's 12-byte `mov.l 1f,r0; mov.l @(r0,r12),r0; jmp @r0` entries), so
only the slot order has to agree, not the addresses. Unreferenced zero words right after an exported object are
usually its own tail: the `.dynsym` `st_size` gives the real struct size.
Text relocations of non-PIC code are written by symbol too, `R_SH_RELATIVE` ones as the rebuilt ELF's symbol at
that address. Park those last, once the data layout agrees. Take `<end>` from the rebuilt ELF's `nm -S` size, but
check the bytes behind it: the original can have a final pool word past its symbol size (deva-ctrl-hbfab's 7751
`isr`), and that word has to be parked too. `tools/splicefn.py <file.s>
<dir>` swaps each `<dir>/<function>.s` into GCC's output in place of the C version's body (up to `.size` for GCC
3.4, up to the `.LfeN` label for 2.95), skipping functions the file does not define, so several units can share one
directory, and static functions of the same name in different units get one directory each. The C stays compiled,
so its strings and references keep `.rodata` and the relocations as they were. It can also still move register
choices in later functions of the unit (libpal_core's `UnmapFile` swapped r9/r10 depending on the `MapFile`
above it), so recheck the rest of the unit after editing a parked function's C. With `-g` it keeps the C body's
debug and CFI labels around the parked one.

The parked body's raw `@GOTOFF` words point at the original's string positions, but the C version emits the
literals it uses first in its own block order. `tools/strorder.py <file.s> <original> <dir>`, run after splicefn,
sorts the `.rodata.str1.4` run right before each parked function into the original's order. A C version close
enough to give that order by itself needs no sorting. Regenerate the bodies with `--orig-got` once the layouts
agree. Names from the rebuilt ELF follow the C version's GOT order, and slots go to symbols by first reference,
so a parked function that alone uses some GOT entries comes out with identical bytes but swapped relocations.
parkfn names only GOT offsets loaded as `@(r0,r12)`. A GOT offset kept in another register (`mov.l @(r0,r13)` with
r13 the hoisted offset of `_syspage_ptr`) stays a raw word, and when only parked functions use the symbol, ld then
drops its slot. Write `<symbol>@GOT` for that word by hand, along with any slot that parkfn names after an asm
unit's label (`A_<address>@GOT`). Take `<end>` from the original's `.dynsym` size: the alignment nops behind it
would change the symbol's `st_size`.
A C object that calls a libgcc routine not in its own objects (`__udivdi3_i4` from the link's `libgcc.a`) needs a
`provide <name>` line in the link description, or linkso takes the name for code still in asm.

ifs-root files: `tools/mkifs_strip.py --paddr $fw_paddr <linked> <out>` (the file's address in the IFS) keeps the file up to
the end of the last `PT_LOAD`'s data, zeroes `e_shoff`/`e_shentsize`/`e_shnum`/`e_shstrndx`, sets each `PT_LOAD`'s
`p_paddr` to paddr + `p_offset` (other headers keep `p_paddr = p_vaddr`) and zero-pads to `--size` (the distance
to the next file in the image) or, by default, to `max(p_vaddr + p_memsz)` rounded up to a page (right for 8 of
11 Harman libraries in ifs-root; libpal_bt, libpal_core and libtools need `--size`). The first `PT_LOAD`'s paddr is
the file's address in the IFS. `--fill-bss` raises each `PT_LOAD`'s `p_filesz` to `p_memsz` and pads with zeros,
for executables whose `.bss` mkifs stored in the file (checkPersistence).
`--zero-rw-paddr` leaves the writable `PT_LOAD`'s `p_paddr` 0 (lnAll, srv-starter-ClientQNX).
`--note-size <n>` points `PT_NOTE` at the first 4-byte boundary after the loaded data with `p_filesz` n, alignment 4
and everything else 0, as `qnx_info.py --note-size` does (PrintTime).

A 2.95 libgcc object linked although nothing calls it: lnAll has the old `__movstr`/`__movstrSI<n>` block copy
(`qnx/libgcc/_movstr.s`, 2.95's `lib1funcs.asm` `L_movstr`, zero fill after it) behind `__set_fpscr`, while its
struct copies all go to `__movstr_i4_even`. Archive it after `libgcc1.o` and link with `-u __movstr`.

ifs-root files with `QNX_info` (libmamacfilter, test-dev-nvram) use `tools/qnx_info.py` instead: it keeps the
loaded data, appends `QNX_info`, the optional `QNX_usage` (`--usage <source>`) and `.shstrtab` with their section
headers, trims each `PT_LOAD` to its last non-empty section, reduces the empty `PT_NOTE` to type and alignment, and
for executables zeroes `p_paddr` on `PT_PHDR` and the writable `PT_LOAD`. `--data-paddr` keeps the writable
`PT_LOAD`'s physical address (vdev-logvolmgr, whose data segment also carries its bss: `--fill-bss`).
A `PT_NOTE` with no address that points at the first 4-byte boundary after the loaded data, where the section headers
start (a note the final strip wrote over), is `--note-size <its p_filesz>`; with `--usemsg` the other headers lose
`p_paddr` (checkFreeMem, MMI3GPerfLoad). `--no-final-newline` is for a `QNX_usage` that ends without one (mme-update ends in three spaces); `--usage-raw`
would give the section alignment 0.
Such executables have a file size that is not page-rounded (`--size`). `--pack` moves every `PT_LOAD` after the first
up to the end of the data before it (readsmart: the data `PT_LOAD` 2 bytes up, to the end of `.rodata`) while
`PT_DYNAMIC` keeps ld's offset, so tools that read the dynamic section must go through its vaddr (`sostub.py
--imports` does).

For usemsg'd binaries add `tools/qnx_usemsg.py <ld output> <out> <file with #ifdef __USAGE> KEY=value...` after the
link. It packs the non-alloc sections unaligned starting 4 bytes past the loaded data, appends `QNX_usage` (the
`__USAGE` block, no NUL) and `QNX_info` (`KEY=value\n` lines), moves `.shstrtab` (ld's string table plus the two
names) and the section headers behind them, zeroes `p_paddr` outside `PT_LOAD`, zeroes the empty `PT_NOTE` and clears
`SHF_ALLOC` on `.note`. The usage text normally ends with a newline; testapp-rip's does not (`--no-final-newline`).
Without KEY=value arguments no `QNX_info` is added (hbhogs). `--note TYPE:DESC` writes a QNX ELF note (`QNX\0` name,
`DESC\0` padded to 4) right after the loaded data, in front of the 4 zero bytes, and points the `PT_NOTE` at it
(hbhogs: type 1, `shogs`). `--legacy` is the older post-link step (tagit): only `PT_PHDR` loses its `p_paddr`, the
empty `PT_NOTE` keeps its type and alignment with everything else zero, every section without `SHF_ALLOC` (`.note`
after clearing it, `.sbss`) moves behind the loaded part starting at the empty `.note`'s 16-byte alignment,
`QNX_usage`/`QNX_info` have `sh_addralign` 1 and the section headers start 4-aligned.

Large executables linked with `-E` (every global in `.dynsym`, mme-becker): `tools/linkdesc.py <binary>
name:start:end...` writes the link description for `tools/linkasm.py`, with every export and import in reverse
`.dynsym` order behind a `hashorder` line. ld numbers `.dynsym` by walking its symbol hash table (4051 buckets for
~4,900 names), newest symbol of a bucket first, so unit0 starts with a `.global`/`.weak` line per symbol in that
order and the rest falls out. Helper labels must not be exported: in hashorder mode the unit roots are local and
cross-unit `A_` labels and `need` names are `.hidden`, and the build script appends `.hidden` for globals of a C
object that are not exports. Symbols the original first saw after a library (static archive members linked behind
`-lm`) are flagged `late` (`--late`) and the link gets a zero-size `object @LIBM` marker that splits the units
there. Weak imports (`tolower` behind ctype macros) stay weak only when every reference is weak: linkasm marks them
`.weak` in every unit and keeps them in unit0 with `.set .Lweak_<name>, <name>` (gas drops an unreferenced
undefined `.weak`). `align .data 3` adds an empty aligned section when the output section is more aligned than any
unit. An 8-aligned `.rodata` start (dev-nvram, behind a `.fini` ending on a 4-byte boundary) takes `align
.rodata 3` with `units/align.o` linked ahead of the units (last, the empty section pads the end); linkasm gives it
flags `"a"`, so the text segment stays `R E`. A 32-aligned `.text` start behind the PLT (dev-videoctrl) takes
`align .text 5` with `units/align.o` linked ahead of `crt1.o`. `tools/qnx_info.py --usemsg` covers the ifs-root
usemsg'd form (paddr zeroed outside `PT_LOAD`, empty
`PT_NOTE` zeroed, `QNX_info` alignment 0).

Executables without `-E` whose objects interleave with libraries (io-media-nvidia) take `hashorder split`: each
unit declares only the names first referenced or defined in it, in order of first reference, so that `.dynstr`
records them where the original objects did (section 2) and `.dynsym` keeps their hash-table order. Zero-size
`object @<NAME>` lines with a span in every unit section put each library between the units, and data spans at
the section ends keep all data in the unit before them. libgcc names in `.dynstr` inside a library's block
(`__sdivsi3_i4` after `libecpp-ne.so.4`) mean libgcc.a was linked behind that library: end the units before its
code and data and link the archive there (srv-starter-QNX). `textalign <n>` caps the alignment a unit's `.text` takes from its start
address, as in linkso (SSSProcess: a library marker on a 32-byte boundary). Copy-relocated imports carry `size=N`, so words pointing
inside them (`_ZTVN10__cxxabiv117__class_type_infoE+8` in a typeinfo) stay symbolic. Ghidra body ranges that
swallow literal pool words hide those words from linkasm: `tools/bodies_pools.py <binary> <bodies>` cuts the
targets of PC-relative loads out of the code ranges.
The opposite case: a Ghidra range that ends 2 bytes short of a word boundary (a `mov.w` constant left out) starts
the pool after it as a data region at a halfword address, whose words asmsrc writes as `.ualong`, which linkasm
does not name; a PLT word there drops its import's first reference (devc-ser8250hb's `dispatch_block` moved in
`.dynstr`). Extend such a range by the halfword. Ghidra refuses a project path with a component starting with `.`
(a worktree under `~/.t3`): run `ghidra-analyzeHeadless` with a project directory elsewhere.
A name goes into `.dynstr` when a library defines or imports it after a regular object referenced it, and when a
regular object references it after a library defined or imported it. So a name sits right after the soname of the
first library that defines or imports it among those linked after its first reference, unless an object after that
library references it first: that object's names follow in its reference order. A run of names in text order that
an earlier library imports (MMI3GApplication: `pthread_self lseek getpid`, imported by libned) placed behind a later
library's soname therefore marks objects linked between libraries. Within a soname's block the names referenced
before that library come in its own `.dynsym` order (the soshdr stub's), the ones an object after it references
first follow at the end: dev-mv2trace's `fwrite` behind `free` was libsupc++'s PIC `__cxa_pure_virtual`, linked
right after libsocket (its `GLOB_DAT` for `_Stderr` gives the extra `.rela.got`).
A stub that sostub writes and ld links gets ld's own `.dynsym` order, which can swap two names of a block
(dev-inic-flasher's `iofunc_notify_remove`/`dispatch_context_alloc`), because it reverses each hash bucket: write the
stub from the spec back to front (`tac layout/so/libc.so.2`). soshdr keeps the library's table as it is.
A soshdr stub keeps the library's `.gnu.version_d`, so imports of its versioned names (libsocket's `getifaddrs`,
`freeifaddrs`, `inet_ntoa_r`) get their `.gnu.version_r` entry without more. A sostub stub needs `--version-script`,
and `.hidden _DYNAMIC` and `.hidden _GLOBAL_OFFSET_TABLE_` with a reference to each when the library keeps them local
(libsocket), or ld exports them from the stub and they move ahead in `.dynstr` (`src/if-test/build.sh`).
With `--gc-sections` and `-ffunction-sections` objects, an import whose only references were removed stays in
`.dynsym`, and a name can come before its first remaining reference in `.dynstr`. `gcname <name> <address> [n]`
gives such a name a position (the address of the reference to sort it behind, `n`/1000 to order several there) and
a reference in a `.text.gcref` section of the unit that owns the address, which the link removes. `align .data 3`
with `linkasm.py --align-units` aligns the unit section that starts on that boundary instead of adding a separate
section, which `--gc-sections` would drop. An executable needs `mkifs_strip.py --size`: the default size is meant
for libraries linked at 0. An import whose name is a suffix of another shares its string and is missing from a
`.dynstr` diff (dev-mv2trace's `wait` in `pthread_cond_wait`): compare `.dynsym` too. Units reach slog and libgcc
through raw addresses, so under `--gc-sections` their globals need `-u` roots. A `-u` root enters ld's symbol hash
first, so an exported name defined by a C object (`_Znaj`) must not be one: it moves ahead of an import in its
bucket and swaps two `.dynsym` entries (dev-mv2trace keeps exports out of the C objects' roots). Static constructors are
`.ctors`/`.dtors` unit sections between crtbegin's `-1` and crtend's `0`.
Commons follow every object's `.bss`: a slog `__slog_mux` below the end of `.bss` puts slog into the library span
(`object @LIBS ... .bss <mux> <mux+8>`, `@LIBS` expanding to `libc.so.2 slog.o`) with the commons as a unit after it.
A slog placed from `$QNX_SLOG/slog.c` by `cobjects` does the same with the library markers' `.bss` set to the mux
address (multicored).
An 8-aligned `.bss` above a 4-aligned `__bss_start` takes `align .bss 3`; linked first, `units/align.o` pads behind
`.dynbss`, so link it last when `.bss` ends on an 8-byte boundary (dev-ipc), else between units at an 8-aligned
address: `object @ALIGN .text <units' .text end> <same> .bss <a> <a>` ahead of `@LIBS` (link_order sorts objects by
`.text` start, stable) with `@ALIGN` expanding to `units/align.o` (dev-mlb).

An executable with PIC objects linked in (srv-drvflsh: libsupc++, the SjLj unwinder and crtstuff, next to non-PIC
Harman code) has `.rela.got` and PLT entries only those objects ask for. `linkasm.py --pic <original>` names their
pool words like linkso does (`sym@GOT` from the original's `GLOB_DAT` slots, `bsrf` targets as `sym@PLT`), and
`hashorder split` then counts those references for the name order. An ifs-root original has no `.plt` section header:
linkasm then finds each PLT entry by its GOT slot word 20 bytes in (devb-sdc-hbfpga). With ld 2.17 an import goes
into `.dynstr` when an object references it after `libc.so.2` was loaded, in the object's symbol order, and when the library is
loaded, in the library's order, for names seen before it: the PSP3 link has `libc.so.2` right after `crtbegin.o`
(`errno __cxa_finalize _init_libc main atexit __set_fpscr` open its `.dynstr`). `-E` exports go in by hash bucket,
newest entry first, so their order is the order in which ld first saw each name. `--object-refs` counts a word
pointing inside an exported object (a vtable's `+8`) as a reference to that object; a vtable or other weak
`.rodata` object first seen in an earlier unit than its own address says (an inherited virtual referenced from
another class's vtable, a `const` member only defined in `.rodata`) takes a `namepos <name> <address>` line in the
link description, which moves its first sighting there. A `namepos` must point into an asm unit: once its function
is C the line places nothing, so move it to the end of the nearest asm unit before it with no first sightings in
between. A `gcname` whose address went to C moves too: when the C function also makes a first sighting
at that address (a pool word naming `__movstrSI12_i4`, the `gcname` at the same address with `1`), the name goes to the
start of the next asm unit, after the C object (dev-mv2trace `pthread_attr_getschedparam`). A C++ object's vtables and other `.gnu.linkonce` copies are
kept only when the cobjects line gives their section an address (`.gnu.linkonce.r._ZTV...=ADDR`), the rest become
weak references (`drop_linkonce.py`). A unit that calls another unit's copy of a template (no copy of its own between
its functions) declares `extern template class T<...>;` so the compiler emits none, and maps the members it calls
to the other copy's addresses. Each object of the original has its `.comment` entry, so the build writes the
units' share of the original's `.comment` with `tools/comment_unit.py` minus the real objects' own entries.
`qnx_usemsg.py --psp3` is that release's usemsg: only `PT_PHDR` loses its `p_paddr`, the non-alloc sections start
right at the end of the loaded data, the QNX sections are 1-aligned and the section headers 4-aligned.

`splitfuncs.py` keeps only functions named `FUN_<addr>` and drops the others without a message: the unit stays asm and the
verify is identical all the same. Declare `main` with its address (`int main(int argc, char **argv) __asm__("FUN_080471a0");`,
the `export` line gives the name back) and check that the address is in `out/build-hnav/<name>/cplace.txt`.

A `split` C++ source whose functions read string literals (ndr) runs `splitfuncs.py --lits=FILE`: the `.rodata`
blocks go to FILE as global `__lit_` labels, `.gnu.linkonce.r`/`.d` blocks (template vtables) are dropped, and
`tools/litresolve.py <firmware> FILE.o <split objects>` renames each `__lit_` reference to the `s_` address the
firmware pool word at the same offset holds, after checking the literal's bytes there. Names a static libc object or
libgcc defines (`slogf`) go to `cplace.py --real` so the final link resolves them.

C objects in such a link go in `layout/<name>.cobjects`, one `address source flags` line each (flags from the
`cflags:` comment when the line has none): `-gcc=2.95|nto2.95`, `-qnx` (QNX 6.3.2 headers and defines),
`-I<dir>` and `-include=<file>` relative to the repo, `-redefine-sym=old=new` (objcopy after assembling),
`-leaf=<function>,...` (those bodies compiled with `-fcall-used-pr`). cobj.py
places data sections without code references through the exported symbol they define. Upstream libraries are
fetched into `.cache` with a sha256 check by the build script and compiled unmodified; renames go in a prefix
header (`-include`), patched functions in an own file under `src/<library>/`. Third-party code was often built
with a different compiler than the vendor's own: QNX's GCC 2.95 saves `pr` in every frame-pointer function, the
nto build does not, so a leaf function that keeps `pr` off the stack points to the nto compiler (Gracenote zlib).
A builtin `memcpy` that calls a renamed function means the object was renamed after compiling (`-redefine-sym`).
A static library one binary already has in C is often in another one byte for byte: compile its sources and slide each
object over the other binary's function starts with relocations masked (io-char and libpm from PSSBSSProcess are
50 objects of devc-ser8250hb). QNX's qdb client (`src/qdb`) is the same in mme-becker and mme-update: a
span of the same size is a first hint. Their cobjects lines name the first binary's files and `<name>.deps` its dirs. The
sources call still-asm code by the first binary's `FUN_`/`d_`/`s_` names: the second binary's relocated pool words
at each reloc site give the new address of every name (minus the in-place addend), and `layout/<name>.redefine`
(objcopy `--redefine-syms`, applied to every C object) maps old names to the new ones, to a static object's real name
(`slogf`) or, for a function the first binary has in C and the second still in asm, from its real name to `FUN_`.
An object that only differs in the zero fill after its last function wants `-nopad` there.
A library the vendor changed throughout goes in as a checked-in copy of the upstream files, edited to match
(mme-becker's mpeg4ip in `src/mme-becker/mp4v2`). Code the binary lacks against a release is usually an older
release, not a vendor deletion: date the base from the upstream history (CVS imports on GitHub keep per-file logs
when the tarballs are gone) before editing. Code the binary has beyond a release can be a distribution security patch of the era (libpng
1.2.5's 2004 `all-patches`). A struct size that matches says little: check the field offsets the code reads before
changing a header (libpng's `png_struct` size came out right with the wrong fields). `a == NULL && b == NULL` on two
pointer types folds to `(a | b) == 0` only when `NULL` is `((void *)0)`; QNX's is `0`. `-filepath=<dir>` preprocesses first and replaces the source
directory in the output with the original build directory, for the `__FILE__` in asserts (an expanded string by
then, so the linemarkers alone are not enough). `-linkonce=<a,b>` keeps only those `.gnu.linkonce` sections (inline
functions, vtables, typeinfo) and leaves the rest as undefined weak symbols, for the copies ld kept from an earlier
object; a kept vtable needs its address as `.gnu.linkonce.d._vt.<class>=ADDR`. An entry `<a>=<name>` keeps `a` under another symbol: a dead out-of-line ctype inline (`isalnum=FUN_<address>`) whose calls the original sends to the libc import, which stays weak. `-lsda=<function>=d_<address>,...` (io-media-nvidia) drops the object's
`.gcc_except_table` and binds those functions' LSDA words to tables left in the asm: linkonce functions compiled
before the unit's first `.text` function have their tables ahead of that object's, where ld cannot put a later
object's section. The same holds for any object whose table address is lower than that of an object at a lower
`.text` address (a constructor whose tables follow the destructors', placed elsewhere): ld lays out the tables in
object order, the image grows by the table size, and `.gcc_except_table=` addresses must rise in `.text` order.
SjLj tables hold no code addresses, so they need nothing from the object. A test of `__builtin_new`'s result
before the constructor runs is `-fcheck-new` (2.95); under 3.4 it is an `operator new` declared `throw()`
(`void *operator new(unsigned) throw();` at file scope). A `malloc` result stored straight from `r0` (no copy into another
register first) is `-fhonor-std -fno-builtin`: QNX's headers put the C library in `std`, and 2.95 only treats
`malloc` as an allocator at file scope; `-fno-builtin` avoids the clash of `using std::memcpy` with the builtins.
C++ (`.cc`) goes through `$GCC_2_95_3`'s `cc1plus`. Its
`__static_initialization_and_destruction_0` and `_GLOBAL_.I.`/`.D.` functions
come after the last function of the file, so they mark where a translation unit ends. cobj.py places `.ctors`,
`.dtors` and any other data section whose relocations all point into placed sections by finding its relocated bytes
in the firmware. A parked function in the middle of a file splits it into two objects around the asm unit: the helpers the second
half calls lose `static`, and a string literal both halves use becomes one `const char x[]` in the first (2.95
aligns it to 4 like the literal).
A literal from a `.data` table initializer that the other half needs means naming every string of that table
as a `const char x[]` before the table, in `.rodata` order (the reverse of the elements), and using the
names wherever the first half reused the literal (conf's `"enabled"`).

Start every new binary this way: no firmware-derived asm is checked in; `tools/fwasm.sh <firmware file> <name>
<link.txt> <outdir>` generates it at build time (copy `src/mme-becker/build.sh` or `src/PSSBSSProcess/build.sh`).
It runs `asmtree.py gen --incbin` on the firmware file with `layout/<name>.bodies`, then `tools/asmsrc.py split
<gendir> <bodies> layout/<name>.link <outdir>/asm`, which writes one `.S` per function, named like the function (instruction
words with the disassembly as comment, literal pool words naming the `FUN_`/`d_`/`s_` they point at), plus
`data_<address>.S` files for strings and data, leaving out what the link description's objects cover. The split is cached in `.cache/fwasm/<name>-<firmware file hash>-<hash>`
(firmware file, bodies, link description, asmtree.py and asmsrc.py); each build copies it and runs `asmsrc.py prune`
with its `link.txt`. Then `asmsrc.py gen` and `asmtree.py build` assemble them into an image of the firmware file with holes where C
objects go; linkasm and `soshdr.py --sizes-from` read that image. `tools/cplace.py` places the C objects by name
instead of reading their literal words from the firmware like cobj.py: `FUN_`/`d_`/`s_` names, the link
description's imports and exports, globals of the other C objects. So a C object's data sections need their address
after the source in the cobjects line (`.rodata=08385d18`, among the flags in mme-becker's form), and a call through
a second name for code another C object defines needs `__asm__("<defining name>")` on the declaration. A global or a
function still in asm that the C calls by a name of its own (not an export) needs `__asm__("d_<address>")` or
`__asm__("FUN_<address>")`. linkso lays `-ffunction-sections` pieces (`.text.<fn>`, `.rodata.str1.4`) out in
order inside their base section's span, so those names resolve too. C objects link in text order, so a placed `.rodata` lower than the `.rodata` of a C
object with lower text gets its bytes emitted twice and the build grows; keep that table in asm and declare it
`extern ... __asm__("d_<address>")` instead. When a build moves over from cobj.py, take the data addresses from the old build's
`c/*.place` files and list the `extern` names there that are neither link description names nor defined by another
C object; those are the ones to rename. After a function moves to C, the next build's prune drops the regions
now built from source; `<outdir>/asm` shows what is left.

PIC shared objects (ifs-root `lib/dll`) take `tools/linkso.py <image> <link.txt> <outdir>` in place of linkasm; copy
`src/libsse/build.sh`. Bodies without Ghidra ranges can be `F`/`R` pairs from each entry to the next. Everything
links at its original address, so code stays raw halfwords and GOTOFF, GOTPC and `bsrf` offsets keep their values.
Only the pool words ld needs to see are symbolic: `sym@PLT` calls (`mov.l L,rn; bsrf rn`, also hoisted out of a loop
with the `bsrf` above the load; and `mova L,r0; mov.l L,rn; add r0,rn; jsr @rn` for libgcc's `__udivsi3_i4`) and
`sym@GOT` loads (`mov.l @(r0,r12)`, also through a `mov rn,r0` copy). Data words with an `R_SH_RELATIVE` become
labels. GOT slots come out in first-reference order, but `.rela.got` is written in ld's hash-bucket order, so linkso
names the hidden symbols' slots in ascending buckets along the original's `.rela.got`. Hidden symbols and imports
are two separate walks (the forced-local symbols are output first), so their buckets ascend each on their own
(iofs-hbextdrive: `_slogfd` at 1249 ahead of `_Stdout` at 557). An import's `GLOB_DAT` slot between hidden
slots (libpdiparser's `StarRec_PAL_strncat`) means one walk over both: `gotwalk single` in the link description
keeps the hidden names after it above its bucket. An import with a default version (`StarRec_PAL_memset` from
libpal_core's `VERSION`) sits in ld's hash table as `name@@VERSION`, so its bucket is that string's; linkso takes the
version from `DT_VERNEED`. A GOT slot loaded through `r0` on the target of a conditional branch (a tail call through
the GOT after `bf`) is found by following the branch. A name `.dynstr` stores only as the tail of a longer one
(`strcpy` in `StarRec_PAL_strcpy`) has no position of its own: when `.dynsym` shows it on the wrong side of a
bucket mate, `strafter <name> <name>` in the link description moves its `.global` in unit0 (libtools).
A `-shared` link collects an input section's dynamic relocations in a dynobj section named after the input
reloc section (`.rela.data`, `.rela.data.rel.local`), created in `check_relocs` order and output in that order, so
`R_SH_RELATIVE`s group by input section name. A `.data` range whose relocations follow crtbegin's ahead of lower
`.data` was plain `.data` among `.data.rel.local` objects: zero-size `object @<name>` markers split the units there,
`datakeep <lo> <hi>` keeps that range `.data` and `dataname .data.rel.local` names every other unit's data; C
objects then keep GCC's `.data.rel*` under that one name (libtools' `@fixtypes`). A unit's `.text` is aligned
to its start address up to 32 bytes, so a unit at an 8-byte boundary raises the output `.text` alignment and moves
it off the original's start; `textalign 2` in the link description caps it. A unit built with other flags (a non-PIC tail, say) takes a
`cflags <object> <flags>` line, which build.sh appends to the default `-fPIC`; a later flag overrides an earlier one, and
`-gcc=3.4` there builds the object with GCC 3.4.4 (libhybrid's non-PIC client tail). A GOT symbol of a real
object, such as slog's `_slogfd`, needs a `got <address> =<name>` line. A `name <symbol> <address>` line gives the
address of a symbol still in asm, so one source serves two firmwares (libhybrid). `.dynstr` follows the order in which ld
first sees the names: unit0 starts with a `.global` per name the original's string table has before the first
`DT_NEEDED`. Names after the `DT_NEEDED` strings came from an object linked after the shared libraries, usually
libc's static slog (`$QNX_SLOG/slog.s`, an `object` line linked behind `libc.so.2`). The units also carry empty
`.comment` and `.ident` sections, whose section symbols the original's `.dynsym` has. `e_flags` 8 means the objects
were assembled as `--isa=sh3e`.
linkso also takes the new link layout (libmldr: ld 2.16.1, 28-byte PLT entries whose GOT offset sits 20 bytes in,
`R_SH_DIR32` data words against exported functions). A unit after a library declares the names the original's
`.dynstr` lists after the `DT_NEEDED` strings first, in that order, so code kept as asm behind `libc.so.2` (a slog
without a source object) records its names where the original object did. A zero-length span on an `object` line
(`.data 0000afd8 0000afd8`) ends the unit before it there, so its data does not slide into the last unit.
A C object gets an `object` line with its section spans, and links between the units in that order
(`--objects <dir>` with `<name>.o`). Functions still in asm that it calls by a name of its own are declared
`__asm__("FUN_<address>")`. `linkso.py --from-image` prints the addresses while the asm is still there. It reads
the firmware words under each relocation and keeps the most common address that lies in a unit, so near-miss
functions only outvote themselves. A stub for a function that gets parked still has to use that function's literals
in the original order (`__FUNCTION__` through the reason log, the wide strings as `wcscmp` arguments), because the
object's `.rodata` must match byte for byte and the parked body reaches it through raw GOTOFF words.
A data word still in asm that points at a C object's literal (a name table sharing `"UNKNOWN"` with the code) gets
an `A_<address>` global added to that object (`units/addsym-<name>.txt`, applied with objcopy like `redefine.txt`);
the version script keeps it out of `.dynsym`. A link without a version script (devn-mlb exports every global) adds
`.hidden A_<address>` to each unit that names it instead; ld takes the strictest visibility of all references. The
same goes for a static function a data table in asm points at (an io-net function table): `__attribute__((used))`
keeps the function while its caller is still asm. GCC 3.4 for QNX ignores `__attribute__((visibility))` ("not
supported in this configuration"), so a static function that a C object in another span calls becomes a global with
a file-scope `__asm__(".hidden <name>")` next to its definition.
`R_SH_PLT32` and the other SH relocations keep their addend in the section word, not in `r_addend`. GOT slots of
the object's globals get bucket-ordered names through `units/redefine.txt`, which the build applies to every C
object with objcopy. A near-miss function is parked: `--park <function>:<start>:<end>` writes its body under the
object's pre-rename names into `<outdir>/park/<function>.s`. Run it on freshly compiled objects, then
`tools/parkspec.py <original> park/<function> <body.s>` writes it as a section of `layout/<name>.park`, its raw
`.short`/`.long`/`.byte` runs as `@half`/`@word`/`@byte` file-offset ranges. The build expands the spec from the
firmware file with `tools/parkgen.py <original> layout/<name>.park fw` and splices from `fw/park`.
In a non-PIC executable that links at the original's addresses (srv-starter-ClientQNX), write the body from the
firmware: halfwords as `.short`, each `mov.l` pool word as `.long <name>` when the C build's unstripped link (`as -L`,
no `-s`) has a symbol there (`.LC` literals after `strorder.py`, imports at their PLT address, globals), so
`--gc-sections` keeps what only the body references; the rest stays raw. `tools/parkexe.py <original> <start> <end>
<unstripped elf>` writes that body for `parkspec.py`; the spec section is `== park/<function>`. When the C
function has another size, a first pass without the ELF names only the `.dynsym` symbols and, with `--literals
<file.s>`, the strings by their text; the spliced build then has the original's layout, and a second pass on its
unstripped link names the rest. `strorder.py` then needs every literal the body uses named: one
left raw is sorted wherever its text first occurs.
A PIC function that calls only functions of the binary through `bsrf` and reaches data through GOT-relative
words, with no GOT slot of its own, parks as one `@half <start> <end>` range: every word is position-relative and
comes out right once the layout matches (libhybrid's JNI wrappers).
If the parked function holds the only call to an import, a raw word drops its PLT entry: write that pool word as a
spec line `.long f@PLT-(<function>+<bsrf offset + 4>-(.))` between `@half` ranges (libhybrid's `hglTextureCreate`).
A parked body whose function starts after one ending on a `.short` pool word needs a `\t.p2align 2` line first: the
C body's `.align 2` before its pool set its section's alignment, the raw halfwords don't (libhybrid's `vgcontext`).
A GOT slot only the parked function uses (a global function's address loaded `mov.l @(r0,r12)`) is lost the
same way: write it as `.long f@GOT` (libhybrid's `A2DGGraphics2D_create`).
Each C object's `.ident` is one `.comment` entry; unit0 adds only the ones the original has beyond them. When the
original's `.rodata` is 8-aligned only at its start, raise the alignment in the first unit that has `.rodata`, not in
every unit, or a unit behind a C object's 4-aligned strings pads by 4.
Object boundaries in such a binary show in the fill before a function: zeros end an object, nops are alignment inside
one. A C object that ends where the original object ended adds `-nopad` to its cflags line (gas `--no-pad-sections`);
one that stops before the next function of the same original object keeps gas's nop padding. `ccmatch.sh` compares
`.text` only, the build checks the rest. For objects built from upstream source (SQLite), `tools/objmatch.py` compares
an object against the firmware from an address, skipping removed functions, `tools/objfind.py` finds where each
function is, and `tools/objplace.py` reads where an object's data sections went from the literal words of its matched
functions (SH gas stores the addend in place).

A static executable without section headers (vdev-flexgps, ifs-root) takes the same fwasm/linkasm route: the link
description's `section` lines give every output section from the layout (`.init`/`.fini` from the crt code,
`.gcc_except_table`, `.ctors`, `.dtors`, `.jcr`, `.data`, `.got` and `.bss` in the data segment, the GOT start from
the `.init`'s GOTPC word), linkasm writes `.init`/`.fini` units as code, and ld 2.17 `-static -e <entry>` links the
units with `units/align.o` first (an `align .bss 3` empty section linked last would grow `.bss`). libc functions the C
objects call by name get `export <name> <address> function 0` lines. `qnx_info.py --load-paddr --fill-bss --size`
gives the ifs-root form; its `--usage` takes the usage text as a `#ifdef __USAGE` file (alignment 1, as these
`QNX_usage` sections have). C objects that cut one original unit into functions need `--no-pad-data-sections`: the
unit's literals continue at 2-aligned addresses after a function's strings. A literal one C object emitted and another reaches as `s_<address>` (an
inlined copy of a function in the first object) is not in a unit: `tools/cobjsym.py placement.txt need.txt c`
defines such names in the owning object and drops them from `need.txt`.

HB binaries (srv_drivehandler, dev-irc, dev-mv2trace) share most of their framework code with MMI3GApplication.
Compare each asm function's code with the other binaries' `bodies` ranges, masking `mov.l`/`mov.w` pool
displacements, `mova` and `bsr` targets: a masked-identical twin that is already C there ports with its cflags
unchanged once its pool words (aligned by `mov.l`/`bsr` order) are mapped to ours. MMI3GApplication's lifted twins
(`leaf/*.cc`, `leaf/ns2/s34_*.c`) build without `-fno-rerun-cse-after-loop`; twins written for GCC 3.3
(`-gcc=3.3`, `g33*`/`s33*`) do not carry over to a GCC 3.4 binary. Masking hides `mov.w` constants, so a ported
field offset or `new` size can differ (check the first divergence). In srv_drivehandler 558 of 643 asm functions
had an MMI3GApplication twin, 136 of them already in C there. A twin can also settle a parked function: the drive
notify handler matched with the stub's `anyClient()` inline helpers building the temporaries.
Recheck the HB binaries against each other after one lands new C: dev-irc's and dev-mv2trace's debug allocator,
`hbListCopy`, clock and colour table ports settled four parked srv_drivehandler functions unchanged.
To port a whole twin source, pair each asm function with its twin and map the twin's pool words, `mova` and `bsr`
targets word by word to ours; every `FUN_`/`s_`/`d_` address in the source then translates, and a definition whose
address has no pair is dropped (its section is not `FUN_`), so trial-removing each top-level item while the kept
functions' assembly stays the same prunes the rest. Pitfalls: a mapped callee can already be C in our binary (two
definitions at one address), two sources can each hold a twin of one function, a twin's `asmtree-syms` names externals
as well as definitions, and identical C1/C2 or D1/D2 copies show as one twin matching two of our functions (name both).
A vtable seen in the pool is its address point: `_ZTV` is 8 below.
In a `split` build each function is its own object, so the 2 zero bytes that end an original object after a function
ending at 2 mod 4 stay an asm unit; an `objend <address>...` line in the cobjects list makes `splitfuncs.py` append them
to that function's object.
A C reference to code that sits in another function's literal-pool block (`d_<address>` in the asm, a function the
bodies missed) fails with `d_<address> is not in a unit` once the last asm function referencing it is C: the
pruned pool takes the label with it. Convert the hidden function too, or leave its callers in asm.

A small non-PIC stripped executable, whose library imports all show in `.dynsym` as PLT addresses, can go to
source one unit at a time with raw bytes instead of fwasm (showScreen, `tools/unitasm.py` and
`layout/showScreen.units`): a unit without its C file is written from address ranges, only words holding a PLT
entry or pointing into a copy-relocated object become `.long <import>`, labels are needed only for globals other
units call or `.dynsym` exports (with their size), and the unit's `.ident` bytes come by offset from the original's
`.ident` section. Link it `-s`, so crt local-symbol order doesn't matter. The merged `e_flags` follows every
object's ISA: gas 2.16.1 without `--isa` guesses per object and the merge misses SH3E; showScreen assembles every
object `--isa=sh3e`.

An executable with `.symtab` and debug info whose objects were built with `-ffunction-sections` can go to source file by
file (`ircCtrl`): `layout/<name>.units` lists the objects in link order with their section starts, `tools/symunit.py` writes
each object's assembly from GCC's output plus the functions and literals the source lacks, and ld links with
`--gc-sections` as the original did. `tools/elftail.py` appends the non-loaded sections.

## 7. Stock QNX binaries from openQNX source

Stock QNX binaries in the firmware (`touch`, `qkcp`, `vi` = elvis, `fdisk`, `dcheck`, `dloader`, ...) are not decompiled;
build them from openQNX (`$OPENQNX`, the flake's input) and patch the 6.4 source back to what the 6.3.2 binary does. Harman/Audi binaries come
first (section 1); MME tools (`mmecli`, `testapp-*`), `qconn`, io-media and libgcc have no source there.

1. Find the source: `trunk/utils/<letter>/<name>/` (e.g. `utils/t/touch`, `utils/q/qkcp`, `utils/e/elvis`). `common.mk`
   gives the libraries (`LIBS`), the `PINFO` text (→ `QNX_info` section) and `USEFILE` (→ `QNX_usage` section, text
   between `#ifdef __USAGE` and `#endif` in the source or the `.use` file).
2. Never copy openQNX source into this repo (QNX licence). The build script compiles straight from `$OPENQNX`;
   6.3.2 differences go into `patches/openqnx/<name>.patch`, applied to a copy under `.cache/`.
3. Build like a Harman binary (sections 2-6): identify the link layout (old ld 2.15 vs new ld 2.16.1) and
   the SDK runtime from the symbol table, compile with GCC 2.95.3 (start from QNX's own MME flags
   `-O -fno-delayed-branch -fno-function-cse`, `.ident` `$Rev$` strings via `__SRCVERSION`), link against stubs from
   the firmware libraries (`tools/sostub.py`), add the usage/info sections with `tools/qnx_usemsg.py`.
4. Compare with `tools/elfcmp.py`; where a function differs, diff the 6.4 source against what the 6.3.2 code does
   and put the backport in the patch. Script: `src/<name>/build.sh` with its `build.mk`, ending with `cmp`.
5. `trunk/lib/c/startup/sh/crt*.S` is the 6.4 source of the crt objects in `qnx/crt`; check it there first.

## 8. More source shapes

Shapes found while converting the large asm-backed binaries, each with the function that showed it. Items 3 to 7 of
section 5 hold the earlier ones.

C code standing in for C++ `new T[n + 1]` gets `(n + 1) * 2` folded to `n * 2 + 2` (`add r4,r4; add #2,r4`); the
original's `add #1,r4; add r4,r4` is `({ int k = n + 1; __asm__ ("" : "+r" (k)); _Znaj(k * 2); })`. A zero that cse
takes from a register it knows is 0 (a tested pointer field, then spilled) is a pinned `register int z __asm__
("rN") = 0` even under `-frename-registers` (libthirdparty_qdb_icu `unicode_compare`).

A value the original computes into a register of its own (`mov.l @(28,r11),r2; mov r2,r3; sub r1,r3`) where ours
reuses another variable's pseudo, or with a fresh variable lands elsewhere, is a pinned pair: `register int size
__asm__ ("r2") = ocb->size; register int left __asm__ ("r3") = size - ocb->hdr.offset;`. Ending the reuse also
freed the earlier variable's allocation elsewhere in the function (srv-drvflsh `io_read`).

Where locals live in frame slots (SjLj functions), their registers are reload's round-robin over r0-r3, and a
reload register one step off shifts every reload after it. Pin the values instead: a zero stored to two slots is
`register int z __asm__ ("r3") = 0;` and a loaded pointer that reload keeps in r0 (`mov.w N,r0; mov.l
@(r0,r15),r0`) is `register const T *p __asm__ ("r0") = &pages[i];`, with `__asm__ ("" : : "r" (p));` after its
last use so the field loads take another register than `p` (srv-drvflsh `checkFileCRCAndCalcDriveCRC`).

objdump's `! N` note after a `mov.w` pool load is hex without `0x`. An offset or frame size loaded with `mov.w`
where `add #imm` would fit is past 127: `! 104` is a 0x104-byte frame, `! 88` is `this + 0x88` (mediafs
`FUN_0807ed20`, a `char path[256]`).

### GCC 3.4.4 `-Os -fno-gcse` (Harman code, mostly PSSBSSProcess)

- `ccmatch.sh -g 3.4 ... -Os -fno-gcse` compares one function; with one function per section there is one C file per
  function. Strict aliasing is on. It does not check which symbol a literal-pool slot names: a wrong `s_` string or
  call target (081ee444 for 081ef444) passes it and only the full build catches it, so check pool symbols against the
  asm before pruning. That includes the libgcc divide: signed and unsigned `int` division both return in `fpul`, but
  `__sdivsi3_i4` clobbers r0-r3, so a register difference next to a division can be a wrong signedness (in
  PSSBSSProcess `__sdivsi3_i4` is 08046860, `__udivsi3_i4` 0804760c).
- Machine lifting (one C statement per instruction, registers as `int` variables) also reproduces frame-pointer
  functions: the locals frame becomes one `int fr[N/4]` (GCC puts it at `r14+0`, since SH pushes outgoing arguments
  per call), incoming stack arguments become extra parameters read through `&s0`, and a callee whose address is
  loaded into `r0` is declared returning `int` even when the result is unused.
- A call whose argument is a 0/1 choice made with branches (both arms load the same registers) is two calls in an
  if/else that crossjumping merged; a flag set at the start of a failure block is assigned first in the source, not
  after the calls; `if (p) { free(p); p = 0; } len = 0;` gives a fresh `mov #0` for `len` (CSE loses the zero across
  the join); a load the firmware does before a local's zero store is a local copy declared first (`void *mgr =
  self->codec;`) used by the first call only; a value kept in a stack slot although registers look free is a spill
  from higher register pressure in the original, not `volatile`. Declaration order of locals decides ties in register
  allocation and stack slot order; brute-forcing small permutations is cheap (`ccmatch.sh` per variant). An 8-byte
  struct whose address is taken is a DImode ADDRESSOF pseudo, not a slot at its declaration: its slot comes in the
  order of the field stores (the first store to the second word), so reorder the stores, not the declarations. An
  address-taken `int` also goes after the arrays and structs, an address-taken `unsigned short` keeps its slot in
  declaration order (a2dp_sbcEncThread's frame count at frame + 0).
- More 3.4.4 flag shapes: `if (x != 0) return 1; return 0;` gives `tst`/`subc r0,r0`/`add #1`, where
  `return x != 0;` gives `mov #-1`/`negc`; `(f & 0x80) ? 1 : (f & 4) ? 0 : 1` gives `mov #1` in a delay slot
  plus `tst`/`movt`, where `||` or a single ternary branches. `if (x == y) r = 0;` with `r` already 1 gives
  `subc`/`not`/`and #1` (`if (n + 6 >= max) ret = 0;` in opp_handleRx, where `ret = n + 6 < max` gives `movt`).
  The same holds for a compare against a constant: an if/else returning 0/1 (`if (f() == 2) return 0; return
  1;`, usually an inlined helper) gives `mov r1,rX; subc r1,rX; add #1`, while `f() != 2` gives `mov #-1`/`negc`.
- A copy of a parameter in a call-clobbered register (`mov r8,r5`, `mov r0,r6` in a delay slot) that only one
  block uses, next to the callee-saved copy the rest of the function uses, is the parameter of a `static`
  helper inlined there: smlc_ItemSend's overflow block is `return smlc_ItemSplit(item, size);`, and a
  callee-saved `ev + 4` set up in the prologue is `struct x *d = &ev->u;` handed to inlined helpers
  (opp_handleRx). A helper that returns a flag through one `ret` with if/else arms keeps `ret` in a register
  where early `return`s give constants.
- `char buf[N] = "";` emits its own `""` in `.rodata`; when the original loads the byte from a shared literal,
  write `buf[0] = empty[0]; memset(buf + 1, 0, N - 1);` with `empty` the firmware's `""` and assign the locals
  initialised in the same declaration list after the memset (GPhoneCops_Parse).
- After `if (x != p) fail;` cse may replace a later `p` with the register holding `x` (`cmp/eq r2,r1` for
  `y != p`). Writing `p != x` swaps the compare operands instead; an empty `__asm__ ("" : : "r" (p));` between
  the two tests keeps `p` (obex_srvAccept).
- A spilled variable reloaded where the source has a constant 0 (a call's zero argument, `rx->data = 0`, a
  string terminator) is cse replacing the constant with a variable known to be 0, not a use of that variable.
- A constant stored after `if (f() == true)` that the firmware loads fresh (`mov #1` for a guard byte) while ours
  reuses the call result is cse's jump equivalence (`f() == 1` on the fall-through, narrowed to `subreg:QI`) still
  live on the path. A ternary between them (`n = a > b ? b : a;`) ends the cse block at its join label, where
  `if (a <= n) n = a;` is a skipped block the path runs through (srv-drvflsh `loadFirmwareFile`).
- An error block placed right after the first of two tests, with the second test branching back into it, is two
  `else if` arms with identical bodies that crossjumping merged; `a != 0 || b != 0` in one arm puts the block after
  the second test (sRemoteCtrl_SendWriteCall).
- A compare tree whose first test after the pivot is `cmp/hs` against 1 is a `switch` on an unsigned value:
  `switch ((unsigned)r)` gave btio_status's `cmp/hs`, where `switch (r)` gives `cmp/gt`.
- Constant flags tested at run time (`mov #1,r2; tst r2,r2; mov #-1,r3; negc r3,r2`, a `neg r1,r2` for a 1) are locals
  set to 1 before a loop that is gone by the end: `int again = 0; do { ... } while (again);`. CSE walks the loop
  top as a join, so inside and after it the flags are unknown and `return ok && c && d && e && f;` keeps every
  test; flags assigned again inside the loop are folded there (obex_clientRemove). The base of a global kept in a
  callee-saved register across the loop is a pointer local set before it. The same loop explains a `while (div
  != 0)` entry test kept although `div = 100` was set just before; there the store pointer is a giv from
  `frame[19 + n++]` (set up after the entry test), and a `ret` that holds a callee-saved register from the
  prologue needs its references: an early `return ret;` and `ret = 0` in both arms of the last `if`
  (Sermux_SendVersion).
- A table search entered by `bra` to a bottom test, whose found block starts with `add #-8` undoing an `add #8`
  in the delay slot of the body's `bf.s`, is an indexed loop that loop.c rotates and strength-reduces:
  `for (i = 0; t[i].key; i++) if (key == t[i].key) return t[i].value;` (smlp_FindEntry); a pointer `for` keeps
  the test on top. A found block that stores before `return 0` needs `while (...) { if (...) {...} i++; }`; the
  `for` puts the increment into the bottom test's delay slot instead (smlp_SetMode).
- `cmp/ge` of the count against the id plus `add #-1` before the `mul.l` of a 1-based lookup is `id < 1 || count <
  id` and `id--; p = &list[id];`; `id > count` gives `cmp/gt`, and `&list[id - 1]` folds to `id * 20 - 20`
  (BssGap_GetServiceConnection).
- Two callee-saved copies of one incoming pointer (`mov r4,r8; mov r4,r9`), or a parameter copy scheduled after the
  copy of the next parameter, mean a `void *` parameter with a typed local: `struct X *p = pv;`. Test the
  parameter (`if (pv == 0) return;`) and use the local for the rest (VCardDyn_EvtObjectAccessOpenedCB,
  DataAccess_Handle_IrmcEvntCB). Without a call in between the copies coalesce anyway (nulldrv).
  A call-saved register pushed in the prologue but never used (`r10` beside the parameter's `r9`) is the same
  shape with the second copy gone: global allocation gave the typed local its own register, and reload's cse later
  replaced its uses with the parameter's register after the save set was fixed (AC75_ClearLastDialled).
- A pointer parameter tested in the entry block through its argument register and copied to a callee-saved
  register only after the tests (`tst r5; ...; mov.l @(8,r5),r1; ...; mov r5,r12`) is a `void *` parameter tested
  directly and assigned to the typed local after the early exits (`if (((struct X *)p)->used == 0) ...; inst = p;`).
  With the typed local initialised at its declaration the copy moves into the prologue (the BSS `*_Callback`s).
- Two switch cases sharing a cleanup tail through a crossjump although one computes a 0/1 string argument: the
  choice goes into a local before the call (`err = r == 19 ? a : b; f(self, inst->resp, s_error, err)`); written
  inside the argument list the base of `inst->resp` is computed before the branch and the tails get other registers
  (BssHfp_Callback).
- A two-case `switch` on 0 and 1 that dispatches as `cmp/eq #1; bt; cmp/hs #1; bt` and falls into case 0 has a
  third, empty `case 2: break;`; with only cases 0 and 1 the tree starts with `tst` (do_ipod_folder). When the
  `cmp/hs` branch goes to a `default:` body, `case 2:` needs a copy of that body or a `goto` to a label on it
  (GPhoneInfo_Done, GPhoneCpin_AtCheck); `case 2: default:` drops the node and gives `tst` again.
- An argument stored once, tested, then overwritten (`mov.l rX,@(4,r15); tst; bt; add #1; mov.l @(4,r15)`) is
  `c ? (unsigned)c + 1 : c`; `c ? c + 1 : c` and `c ? c + 1 : 0` give a `negc` flag or two stores instead.
- A pool that ends with a `mov.w` constant at 2 mod 4 followed by `0x0000` and a 4-aligned function is also an
  object end (`-nopad`); in `asmsrc.py`'s output it shows as one `.long 0x0000XXXX` word. A `.long` whose upper half
  is zero can also be a `mov.l` constant, so check which load reads it. ccmatch compares each function from its own
  address and misses a wrong split; the full build shows it as shifted symbols (PSSBSSProcess 08107594).
- Flags tested as `(f >> 1) % 2` and cleared with `&= ~2` can be bitfields in the original: bitfield stores keep a
  later load of the flags word behind unrelated field stores, where masks on an `unsigned int` let sched1 hoist it
  (GRemoteCtrl_Open). When the test is a plain `and #4` but the following owner load stays behind the flags store,
  set the bit through a bitfield in a union with the word and test the word (sPhonebook_PhoneCallList_EvntCB).
- sched2 hoists a global load above frame stores only when their alias sets differ: a `void *` field load that the
  original schedules before the zero stores of `void *` locals means the locals had another pointer type (`struct
  GcfList *` lists in BssGap_RespServiceListQuery). Spill slots get a fresh alias set each under strict aliasing, so a
  spilled local reload that the original keeps behind `int` stores (OPPCLIENT_callWriteCb's `more` after `msg.len`)
  points at a memory variable, or at `-fno-strict-aliasing` (new alias sets are 0 there).
- A run of error arms that each set `r4`/`r5` and branch to one shared call (`bra; mov.l @(r0,r14),r4`) is the same
  call written in every arm and merged by crossjumping, not a `name` local set in the arms
  (BssGap_RespServiceListQuery's string-list appends).
- After `if (g != &bssgap)`, cse may replace later `bssgap.` loads with `g`'s register for as far as its path
  reaches; a function whose `g`-based accesses stop at another block than ours wants `--param
  max-cse-path-length` (BssGap_CallServiceConnectCB 12).
- After an `ok` flag check, a `bf` with an empty delay slot followed by `bra <exit>; mov #0,r0`, where the next block
  starts with a call-address load, is the rest of the function wrapped in `if (ok != 0) { ... }`. `if (ok == 0) goto
  out;` gives the same code except that the first argument move gets hoisted into the `bf` slot, and `return 0`
  inlines the epilogue (RcssMsgReceive_SmsGetDetails).
- A block reached from two branches that still uses a base register cse'd before the branch (`@(4,r8)` where `r8 =
  s+0xbc`) was written twice in the source, once per branch, and crossjumping merged the copies; with `-fno-gcse`, a
  real join recomputes the base (RcssMsgReceive_GetMicMute). The same holds for a constant address kept in a
  callee-saved register over a call and moved into the argument of a merged call (`mov r13,r4` in one arm, `mov
  r9,r4` in the other, one shared `dl_insertTail`): the call is written in each arm (avdt_setConfigRsp).
- `add #32,rN` followed by `mov.w 0x1dc,r0; mov.l rX,@(r0,rN)`, where the field sits at 0x1fc from the struct, is a
  pointer local to a sub-struct (`struct Pb *q = &e->pb; q->entry[1].index`); `e->pb.entry[1].index` folds the
  offset into one constant (GetPhonebookEntryFromGCF).
- When only some error paths re-test `ok` (`tst; bt.s exit; mov #0,r0`) and the others share a `SendError; ok = 0`
  tail straight into the final test, the `if (ok != 0)` block sits inside the `else` of the early checks, after
  the lookups that fall into it (RcssMsgReceive_SmsSend). The nesting also decides which pseudo gets the lower
  call-saved register, and redundant `if (s != 0)` checks inside it survive (RcssMsgReceive_GetCLIR).
- Object boundaries in the Harman 3.4 code read the same way as in libpm: a zero halfword after a function's
  literal pool ends an object (the C file needs `-nopad`), a `0x0009` before a literal pool is padding inside one,
  and a function at an address that is only 2-aligned continues the previous function's object, so both go in one
  C file (cplace aligns each object to 4). A `0x0009` after a function that ends in code (no pool) is gas padding
  the section end, so the next function starts a new object; ccmatch compares function by function and reports
  such a merged file identical, only the full build catches it (sdpp_deSize).
- `asmsrc.py split` can start a function a halfword late, leaving its first instruction as a `.byte` line after the
  previous file's pool (a data table pointing at the address as a raw `.ualong 0x...`). Name the C function after
  the real address; ccmatch still compares from the split address, so check by hand and with the full build
  (PSSBSSProcess 08104194).
- One store at the end of two switch paths in the original (`mov #1,r1` / `mov #2,r1` then a shared
  `mov.l r1,@(off,base)`) is cross-jumping of two separate `p->st = 1` / `p->st = 2` statements; writing one shared
  store through a value variable makes GCC recompute the base address (obsrv_put, oppsrv_put).
- A repeated test the original does not thread (`ev == 1` checked again after the first `ev == 1 && ...` fails,
  with the next block's loads before it) comes from an early `return` in the first block and the second block's
  pointers loaded into locals before its `if` (btvnd_cmdDone2/3); an `else if` lets GCC fold the second test.
- A chain of `if (ret != 1) { ... }` steps where a failure jumps only to the test in front of a loop (not to the
  exit, which it would thread to) is a loop whose own condition carries the test, `for (i = 0; ret != 1 && i < n;
  i++)`, with no `if` around it: the `i = 0` in the test's block stops jump threading (DmlMgrDeviceList_WriteDevice).
- Parameter null checks in separate branches (`tst r4; bt.s; tst r5; bt.s ...`) are one `else if` per parameter,
  each with its own `ret = 3;`: `p == 0 || q == 0` on registers folds to `movt`/`or` (the Harman DmlMgr module).
- A `ret` preset at its declaration (`int ret = 4;`) is live from the entry and outranks the object pointer for
  the lowest callee-saved register; `int ret;` with `ret = 4` written in the first `else if` arms gives the
  original's order with the same code (ObjectAccessCore_DevProp_GetIDs, ObjectAccessCore_OICmplx_GetCount).
- `if (x) ret = K; else { ... }` and `ret = K; if (!x) { ... }` compile to the same branches but give `ret` a
  different allocation priority; when the original's `ret` sits in a lower callee-saved register than ours, try
  the `if`/`else` form (btp_write).
- At `-Os` every reference weighs the same, so global allocation ranks a pseudo by `floor_log2(refs) * refs /
  live length` (the `.lreg` dump of `-dl -dg` lists refs and lengths, `.greg` the resulting order). A `ret` that
  outranks loop variables in the original has more assignments than ours: one `ret = 0` per failing test in an
  `else if` chain instead of `||` or a shared `fail:` label; crossjumping merges them after reload, so the code is
  the same apart from the registers (a2dp_connBitrate: 7 `ret = 0` arms put `ret` between `out` and `min`).
- reorg fills a conditional branch's delay slot from the branch target first when the branch counts as taken, which
  an unpredicted branch does (probability 1/2). A slot filled from the fall-through although the target's first
  instruction would fit (`bt.s exit; mov r8,r1` with `mov r10,r0` at the exit) is a branch predicted not taken:
  `if (!x) goto out;` (the `goto` predictor; sbc_frameLen). A flag
  function whose first exit carries `mov #0,r0` in the delay slot and whose last test ends in `tst`/`movt r0` is
  `int ret = 0;` with `return ret;` after each failed test and `ret = 1; return ret;` at the end (sbc_cfgValid).
- A branch back to a loop's increment that takes the increment into its delay slot and undoes it on the
  fall-through (`bt.s next; add #1,r10` then `add #-1,r10`) is predicted very likely: the loop-exit predictor
  on `if (a != K || b != K) { flag = 1; break; }` as the last statement of the body. Written as `if (a == K && b
  == K) continue; flag = 1; break;` the `continue` predictor switches the loop predictors off for that block and
  the slot stays empty, which is what the earlier `continue` tests of the same loop show (a2dp_findByAddr).
- `(f() == 0) & (found ^ 1)` does not stay bitwise: fold pushes the `&` into the comparison and two branches come
  out. `(f() == 0) & !found` gives the original's `tst`/`xor #1`/`movt`/`and` (a2dp_findByAddr).
- The same rank decides which pseudo keeps an argument register: a `dst` that stays in r6 while the data
  pointers go to r8-r10 has more references than ours, e.g. `dst->len = ...` written at the end of each branch
  (crossjumped into one store). Lengths compared and shifted as `left->len` in place, not through locals, kept
  the bound out of the register of the dead argument, and `i * 4` shifted `i` in place where `i << 2` took a copy
  (a2dp_pcmJoin).
- A literal `sym + K` followed by `mov.l @(disp,Rn)` where `disp` is not the field's offset in a small object is
  GCC splitting a large offset `off` of one big global: for SImode `K = ((off + 4) & ~60) - 4`. In PSSBSSProcess
  this showed the SDP database (literal 0x83e5728, `@(12)`) is `bt_glob` member at 0xe9c0, not a separate
  object at 0x83e572c. Reading its list head as `(&bt_glob.sdp.recs)->next` keeps the plain `@r1` load.
- `(arr + i)->f` and `arr[i].f` expand differently: an element at the array's start read as `(bt_glob.mux + m)->x`
  loads `(&bt_glob + off)[m * size]` with its own literal, while `bt_glob.mux[m].x` is CSEd with the
  `&bt_glob + m * size` other fields of the same element already use.
- Strict aliasing is on, so declared types decide the scheduler's memory dependences and with them the order of
  loads and stores: a store and a later load of the same pointer type are kept in order, different types are free.
  Statement order then hardly matters; get the types right instead. In the a2dp callbacks the message is
  `struct { int type; struct gcf *resp; void *addr; }` next to a `void *pending` list: the `addr` store stays before
  the `s->pending` load, the `resp` store moves behind it. A store that sits in an odd place under
  `-fno-strict-aliasing` is the sign of a wrong type or the wrong flag, not of a statement to move.
  Members also never conflict with other members of the same struct type (`MEM_EXPR`, `nonoverlapping_memrefs_p`),
  even a `char` store: when the original keeps `c->flags = 0` behind the `c->rxq` stores, or the `c->sub.caps.next`
  load behind a `c->flags` store, one side went through a cast or another struct type
  (`((struct dl *)(void *)&c->rxq)->next`, `((struct avdt_sep *)&c->sub)->caps`; avdtp_register, btp_devEvent).
  The disambiguation needs a real member on both sides: a cast field (`*(T **)((char *)c + 0x18c)`) or an array
  element (`d[1].f4`) drops the chain and pins the store order; a union of per-case structs with nested structs
  (not arrays, not flat fields) lets sched2 move them (a2dp_avdtpEvent's event payload).
  The reverse also occurs: loads the original keeps behind a store with alias set 0 (a member of a union-holding
  struct) are array elements (`c->sep[0].delay`), which have no member chain to prove them disjoint; as flat fields
  sched2 issued a later load first. When another function then stores to the same elements and its earlier stores
  swap (the unprovable stores became dependents of an `int` store), give the element field another alias set
  (`long f12` for `int`): a2dp_connCreate and a2dp_avdtpEvent share `struct a2dp_connSep sep[2]` that way.
  A pointer the original reloads right after a narrow store through it (`d->data->len = n; d->data->type = 3;`
  with a second `mov.l @(4,r8)`) means the stored field has alias set 0: a one-member union (`union { unsigned short
  len; } u;`) gives the reload and leaves the other stores free. A store kept ahead of a later pointer load
  (`o->data = alloc(); ... *it->data`) needs both sides typed alike (`void *`), not a union (smlc_CmdSync).
- A string literal can only be placed from C (`.rodata=<address>`) when nothing addresses the padding after it:
  linkasm stops with `d_<address> is not in a unit` when another object uses that label as a base
  (`d_08390039+0x59`). Keep the string in asm and declare it `extern const char msg[] __asm__("s_<address>")`.
- A zero or error constant that the original keeps in r0 and reloads after r0 is clobbered by an indexed load comes
  from separate `return 22;` exits, not from one `ret`.
- A handler whose first argument's tail reads `@r4` while r8 holds a copy, and whose second argument is moved into
  r4 only right before its call, takes a `void *` handle and copies it into a typed local
  (`struct MediaRm *m = p;`). With the typed parameter, the move into r4 is hoisted into the entry block.
- `shlr r0; and #1,r0; tst r0,r0` on an unsigned value where `(x >> 1) & 1` folds to `and #2`: the source says
  `(x >> 1) % 2` (a2dp_pcmSplit).
- Other 3.4.4 shapes from the DUN module: `self->name = f(...); ret = 0;` and the reverse swap the registers of
  `ret` and `self`; a counter that runs `6 .. -1` beside a forward pointer is `for (i = 6; i != -1; i--) *p++ = 0;`
  (a plain `i < 7` loop becomes `dt`); a zero kept in a call-saved register across the whole function is a local
  (`int zero = 0`) the stores use; one `base+64` register that stays live across joins is a pointer local to an
  embedded struct (`struct dun_channel *ch = &self->ch`), direct `self->field` accesses recompute the base after
  each join.
- A byte read into a variable, tested for zero and later stored (`o->cb = busy`) stays in its register in the
  original, where ours stores the cse'd known-zero `ret`: assign `ret` in each branch after the work
  (`if (busy == 0) { if (close(o)) { o->cb = busy; ret = 0; } else ret = 1; } else ret = 11;`) instead of
  presetting `ret = 11; if (busy == 0) { ret = 1; ...`. The same swap fixed `ret`/`o` register choice
  (obex_stop, obex_serverPut). With several nested tests, repeat `else ret = 1;` on each level rather than
  folding them into one `&&` (obex_serverRespond).
- `a && b && x == K` with a parameter `x` folds the last two tests into a `negc`/`movt`/`tst`; the original's three
  separate branches are `if (a && b) { if (x == K) ... }` (smlc_AuthStatus).
- An `extu.w` into r0 near the end of a "void" function whose result only feeds byte stores means the function
  returns that value (obex_serverBody: `return len;`).
- A u16 copied to another field and then widened (`extu.w r2,r9`, store of `r2`) is `o->a = o->b; ...
  len = o->a + x;`; going through an `int` or `unsigned short` local stores the widened register instead.
- A `cmp/hi` that branches over a `bra` to the `+48` arm (`bt.s` to `+55`) is an if/else storing through the
  pointer in each arm (`if (c <= 9) *p = c + 48; else *p = c + 55; p++;`); `*p++ = c > 9 ? ... : ...` if-converts
  into `add #55; add #-7`. A terminator store that uses the spent `dt` counter register is `p[-1] = i` with `i`
  known zero after the loop (bt_addrToStr).
- A char re-read per use (`*s - 48` in each test and sum) keeps the loaded byte unextended in one register; a
  `char`/`int`/`unsigned char` copy adds `exts.b`/`extu.b` or computes in place (bt_strToAddr).
- A byte at a large offset stored as `mov.l #off,r0; mov.l base,rN; mov.b rX,@(r0,rN)` next to a neighbour
  reached through its own folded pool constant: both are fields of one struct at `base`; declare the neighbour as
  a field too (bt_stackStart). As separate globals or alone in the struct, the offset folds into the constant.
- A loop whose first test loads a folded constant (`mov.l =sym+off,r2; mov.l @r2,r1; cmp/eq r2,r1; bt`) and
  whose back edge re-tests through the body's base register before `bra` to that `bt` is
  `if (c) do { ... } while (c);` (bt_stackFail). A plain `while` jumps back to the loads. A neighbour reached
  as `add #-8` from that register is the same symbol minus an offset (`&bt_corePendQ - 1`); a struct or second
  global gives a second pool word, which the normalised diff hides, so confirm with a real section compare.
  When the first test goes through a base register already live from earlier code (`mov r8,r2; add #8,r2`),
  write the head as `q = &g.list; if (q->next != q)` with `q` block-scoped to that loop (bt_hciReset). A `while`
  over a list with a conditional call in its body lets loop.c hoist the body's base load in front of the loop,
  which the original does not.
- `g.cur = call(&g.list); p = g.cur;` loads the base symbol before the call and reaches both the argument and
  `cur` from it (`mov.l =g,r8; mov r8,r10; add #8,r10`), because the left side's address is expanded before
  the call. `p = call(&g.list); g.cur = p;` folds the argument into its own `=g+8` pool word (bt_hciReset).
- Two fields of one global, both reached from a base register loaded for them (`mov.l =g,r4; mov.w @(r0,r4),r5;
  add #99,r4`) with neither folded into its own pool word: take `struct G *p = &g;` and access both through it
  (bt_hciLinkPolicyStep).
  A single field over offset 60 read as `mov.w #off,r0; mov.l =g,r1; mov.l @(r0,r1)` takes that pointer at
  function scope; scoped to the inner block it folds to `=g+off-n; @(n,r1)` (bt_hciPinCmdDone).
- Call arguments loaded before a clamp of the length (`mov.l @(r0,r5),r5` before `cmp/hi`) mean the clamp is a
  ternary inside the argument list (`memcpy(d, s, n > 248 ? 248 : n)`), not an `if` before the call.
- A global `void *` re-read ahead of a store to another field in the original needs that field typed as
  something that cannot alias `void *` (a function pointer, not `void *`).
- Tail calls whose epilogues the original keeps apart, while ours cross-jumps them into one shared tail, are
  calls to functions defined earlier in the same original file. GCC knows those cannot throw and attaches
  `REG_EH_REGION 0` to the call, so the call no longer matches an external call with the same arguments.
  Declare such callees `__asm__("FUN_x") __attribute__((nothrow))` (the attribute goes after the asm label).
  Calls with different argument counts never merge; return type does not matter (bt_hciReqFail).
  The same attribute decides which of several sibcall epilogues merge at all: two calls to one callee that the
  original merges while ours merges one of them with another callee's epilogue are fixed the same way
  (bt_hciAuthEnStep, bt_hciEncStep, bt_chCtlEvent, bt_chDiscEvent, BssGap_BDMHCIEventCB). Try `nothrow` on the callees at lower addresses
  first; a script over every subset of the prototypes settles it in seconds. The callee need not be at a lower address: sdps_l2Event
  needed it on bt_l2Respond (08227d8c), btvnd_cmdDone1 on btvnd_setBaud.
  When the attribute does not separate them, append the function to the C file that already defines its callees:
  the inferred nothrow then differs from the attribute's (bt_l2chCfg, after bt_l2confReqSend/bt_l2confRspSend).
- A `f(c); return;` after a void callee in an `int` function is never a sibcall; a function whose cases end in
  such calls is `void`, even when its tails then crossjump in a draft compiled apart from its callees (bt_l2chCfg).
- A call result kept in a scratch register, copied to a callee-saved one right before a second call (`mov r3,r10`
  in the test's delay slot) and stored after it, where ours keeps one callee-saved register throughout: the value
  was saved in a second local before the test and the first variable reused for the second call's result (`one =
  sz; if (sz != 1) ...; sz = f(); s->type = sz; s->need = one;`). The reassignment takes the first variable out of
  cse's equivalence class, so the copy survives; a plain copy, a narrower type or an inline parameter are folded
  back (sdp_parse).
- When several case arms end in the same store and jump, cross-jumping keeps the copy in the arm whose last source
  statement is that store; the others branch into it with their constant in the delay slot. Which arm holds the
  shared `mov.b r1,@r2` gives the position of `st = N` in that arm (sdp_parse: `need`, `left`, then `st`).
- A constant loaded once into a scratch register and used for a compare and for a store of another width several
  blocks later (`mov #1,r7; cmp/hi r7,r2` ... `mov.w r7,@r1`) is a narrow local holding it (`unsigned short one =
  1; if (st <= one) ...; g.n = one;`); literal constants are reloaded per block without gcse (bt_l2disconnect).
- `bt.s end; mov #0,r0` for the first test and a `mov #0,r0; bra end; nop` block that the second test jumps over
  is one `return 0` under an `||`: `if (a == 0 || b != 5) return 0; else return x;`. reorg copied the zero into the
  first branch's slot and retargeted it past the block; separate returns or a `ret` variable thread the second
  branch instead (bt_l2chMtu).
- A list search that holds the cursor in one register and the node under test in another (`mov r1,r4` in the test
  slot, `mov.l @r1,r1` before the compare's branch) advances before it tests: `q = p; p = p->next; if (q == t) {
  dl_unlink(q); break; }` (bt_timerStop).
- A value set in each arm and stored after the join that sits in the second scratch register (r2) where ours takes
  the first: in the original its store comes after the next statement's address computation, which holds r1
  (`g.f50 |= 8; r->mode = mode;`); sched2 hides the order (bt_scanQueue).
- Two switch cases that differ only in a constant and share a tail with calls, where the original keeps `mov #40,rN;
  bra tail` as its own block and fills the dispatch branch's slot from the fall-through, while ours steals the
  `mov` into the slot: each case calls an inline helper with the constant (`case 0: done(e, 40); break; case 1:
  done(e, 41); break;`). The case blocks then hold calls when branches are predicted (call heuristic: not taken),
  and cross-jumping merges the bodies afterwards. One shared tail after `ev = 40; break;` predicts the other way
  (bt_lnkSecRun).
- A no-op the original keeps (`mov #0,r7` before a test, then `tst r5,r5; bf; mov r7,r5`: "if zero, use the
  default 0"), which ours deletes for any single initialisation: the default is assigned in both arms of the
  preceding if/else (`dw = 0; di = 0;` at the end of each). Two sets hide the constant from combine, the join hides
  it from cse, and cross-jumping merges the two tails into the join block afterwards (bt_hciScanAct).
- A status variable reused for a second loop's call result can cost the first use its ref-count rank (three
  callee-saved registers rotated): give the second loop its own variable, then permute the zero assignments
  (avrcp_connDeinit).
- A store at a join block through a callee-saved register that holds a global's address (`mov.b r8,@r9`
  where both paths reach it), where ours reloads the pool constant and cross-jumps the block with a similar
  one, means the source keeps the address in a local pointer (`st = &bt_glob.state; ... *st = status;`) for
  that branch only (bt_hciEvent).
- A jump table that starts at 0 (no `add #-1` before the bound check) while case 0 jumps to the code after the
  switch needs a `case 0:` whose body expands to something and is then optimised away (`case 0: st = 0;
  break;` on a dead local). An empty `case 0: break;` is dropped and the table starts at the lowest real case
  (bt_hciInitDone).
- `if (a == 3 || p[7] == 3)` keeps two branches because the second operand is a memory load; with both values
  in locals, fold turns `||` into `movt`/`or` (bt_hciInitDone).
- `mov.l rX,@(0,rN)` with a folded pool constant in rN is a store to a field of the big struct (`bt_glob.name`
  at 0x20fc); the same address as a plain global prints `@rN` (bt_hciReqFail).
- One local reused by several loops is one pseudo and keeps a callee-saved register across all of them, which
  shifts the other loops' registers up by one (r10/r11 for r9/r10). Declare it block-scoped in each loop.
- A `u16` loop index multiplied with `mul.l` (not `mulu.w`) and the table base added separately from its field
  offset means the source indexes the global table directly in each access (`bt_glob.conn[i].flags`); a
  `c = &bt_glob.conn[i]` pointer folds base and offset into one constant and lets combine pick `mulu.w`.
- A field reloaded through a global pointer after each store through it (`mov.l @(20,r3),r2` before every
  store) means each store's type may alias the pointer; a non-char field typed differently (`int f2c` against a
  `void *` global) lets GCC reuse the loaded pointer. Give the stored field the pointer's type (bt_hciOpDone).
- `cmp/hs` on a loop bound like `off < p[0] * 14` means the product is unsigned in the source (`14u`).
- One pool constant plus `add #36`/`add #-16` for several globals means they are fields of one struct addressed
  through the same symbol (`&obex_mgr.links`, `obex_mgr.mode`); separate `extern`s give separate pool loads.
- Comparing a parameter against a loaded field: the operand order decides `cmp/eq r1,r4` vs `cmp/eq r4,r1`
  (`dev == l->acl->dev` vs `l->acl->dev == dev`, obex_linkDevActive).
- An empty-list test whose head address needs a constant register (`x->q.list.next == &x->q.list` at a large
  offset): written with the member, the `&list` side is expanded first and the operands or the compare come out
  swapped. `*(struct dl **)&x->q.list == &x->q.list` loads `next` first and compares `cmp/eq r4,r1` (a2dp_q1Get).
- GCC 3.4 turns a switch whose cases share one body into a bit test (`shld`/`tst`); a compare tree (`cmp/eq #2`,
  `cmp/hi`, `cmp/eq #3`, ...) means each case had its own body, even if cse later stores the same register. Splitting
  the labels into two groups with identical bodies is enough to get the tree back (smlc_SendItemStatus). Case blocks
  are laid out in source order, so the order of the case bodies in the code gives the order of the labels
  (btmgr_evToState). A case that jumps into the next case's code after its own work is a fall-through.
- A loop that keeps its exit test at the top (`bra` back to the test, no rotation) and multiplies `i * size`
  every iteration (no strength-reduced pointer) is `for (i = 0;; i++) { if (i >= n) break; ... }`: loop.c
  leaves it alone. The plain `for (i = 0; i < n; i++)` gets rotated and strength-reduced (bt_devClearAll).
- A loop that tests a flag at its top and the counter at its bottom (`bf.s top` after `cmp/gt`, the flag's `tst` at
  `top`) is `for (i = 0; i < n; i++) { if (flag) break; ... }`; `i < n && !flag` puts both tests at the bottom. A
  flag that is a field of an address-taken local stays in a register through such a loop (loop.c `load_mems`) and
  is stored back after it (DD_GcfMsgMgr_Event_CallListCB).
- `if (a && b && f() == 0 && g() == 0)` with `a`, `b` spilled flags folds `a && b` into `movt`/`negc` arithmetic;
  nested `if (a) if (b) if (...)` keeps one branch per flag (sDeviceData_CheckObject).
- A `dt`-counted loop storing through a decrementing pointer is `for (i = N; i > 0; i--) { x[i - 1] = ...; }` with
  unsigned `i`; `x[N - i]` with an up-counter is not strength-reduced into it (sbc_encode).
- Fixed-point code that mixes `mov #imm` folds and `shad`/`and` of the same coefficient register is a `static inline`
  multiply (`x * (c >> 15) + ((x * (c & 0x7fff)) >> 15)`) called with constant `c`: cse folds the halves that fit an
  8-bit immediate and keeps the rest as operations on a copy. The same text as a macro gives `muls.w` (sbc_encode).
- A product of two variables (`(a >> 15) * (b >> 15) + (((a >> 15) * (b & 0x7fff)) >> 15) + ...`) is a macro when
  `a >> 15` is computed before `b` is loaded; an inline evaluates both arguments first. Scheduling hides the order,
  so the only trace can be local-alloc: the earlier shift conflicts with the table pointer that dies at the `b`
  load (the two `>> 15` temporaries swap registers), and its life is two insns longer, which drops its priority
  (`floor_log2(refs) * refs / life`) below a running sum's (the sum takes r3 in `.lreg`, r8 after global, and the
  shift r6 instead of r0). Compare `.lreg` priorities before trying declaration orders (sbc_encode).
- A `mov.w` load of a field only used as `& 7` is read through an `int` temporary (`r = s->bits & 7;`); used
  directly, fold narrows it to `mov.b` of the low byte (sbc_packSamples).
- One `mov #-15` feeding a `shad` before a clamp and the `shad` after its join is the shift written in each arm
  (`if (x < 0) q = (int)(x < MIN ? MIN : x) >> 15; else q = (x > MAX ? MAX : x) >> 15;`): cse's jump following
  reuses the constant in both arms and crossjumping merges the tails. One `>> 15` after the join gets the constant
  reloaded at each use instead (loop.c merges the two into one hoisted pseudo that loses its register).
- A narrow inline parameter set by `extu.w rX,rX; mov rX,rY` is passed a local of that type assigned in the caller;
  an inline function returning `unsigned short` gives a second `extu.w`, since the parameter re-extends the anonymous
  return value (sbc_packSamples).
- A table lookup entered by `bra` to a bottom `negc`/`and` test of `t->name != 0 && ret == 1`: with the `-1` loaded
  before the loop it is an indexed `i = 0; while (t[i].name != 0 && ret == 1) { ... else i++; }`, which loop.c
  rotates but does not duplicate; a pointer walk `while (t->name ...) t++` gets the test copied to the entry
  (VCard_enumToStr, DataCtrl_enumToStr). With the `-1` reloaded in the test (a call in the body), it is a
  `goto test; do { ... test:; } while (...)` with `p = t` local to the else block (DataCtrl_enumFromStr).
- A table search entered by `bra` to a bottom chain that tests both fields (`bt.s exit` on the first with a
  pointer copy `mov rA,rB` in its slot, `bf.s body` on the second) and steps with `mov rB,rA; add #8,rA` is an
  indexed walk over a local base: `t = table; i = 0; while (t[i].a != 0 && t[i].b != 0) { ... i++; }`. A pointer
  walk gets its exit test copied to the entry, and flow2's crossjump then keeps the entry copy of the second test,
  which lands on top of the body; `table[i]` on the global array is not strength-reduced (Iphone_Process).
- A constant zero stored as call arguments from a callee-saved register set by `mov #0,rN` well before is a
  variable assigned 0 and again later, which CSE prefers over a register a test just proved zero; one assigned only
  once is propagated (`const char *id = 0;` at the top, `id = GPhoneJob_GetId(job);` further down, Iphone_Process).
  A zero stored from a register an earlier test proved zero (`mov.l r9,@r10` with r9 the tested load) is a store
  placed before any variable is assigned 0: after `int i = 0;` CSE stores from `i` instead (`*handler = 0;` ahead of
  the loop variables' assignments, Mds_Process).
- A call whose address is loaded into r0 at the start of its argument setup (`mov.l fn,r0` first, `jsr @r0` with a
  filled slot) calls a function returning a value; a `void` prototype loads the address into r1 after the
  arguments and often leaves a `nop` in the slot.
- `&local` arguments built as `mov #20,r6; add r14,r6` (constant first) come through pointer parameters of an
  inlined helper; direct `&st` in the caller gives `mov r14,r6; add #20,r6`. A field read through `r9 = d + 12`
  (`mov rD,r9` in a `jsr` slot, `add #12,r9` after) is a block-local `struct S *r = &d->req;` set before that call.
- A counter reused for a second loop after its first value is dead (`i = find(); c = &tab[i]; for (i = 0; ...)`)
  keeps the counter in the call-result register (r0); a fresh `j` gets a different register.
- In a loop over big structs, `c = &arr[i]; c->x = ...` gives one or two pointer givs with `add #124` steps for
  far fields; writing `arr[i].x` for each field gives one giv per field. Count the incrementing registers. An index
  with its own register is its own biv (`for (k = 0, j = 0; k < n; j++, k++, e++)` with `list[j]`); the bivs are
  stepped in the order of the increment expression (avrcp_connAvctpEvent).
- Several separate `mov #0` registers in a prologue for locals that end up zero: a chained `a = b = c = d = 0;`
  stores right to left (d first), so write the chain in reverse of the original store order (Mds_UrcClcc).
  The opposite, a zero copied from another register (`mov #0,r8; ... mov r8,r3` where ours loads `mov #0,r3`), is a
  redundant zero: cse_insn turns a set of a register to the value it already holds into a copy from the oldest
  register of its class (with a `REG_EQUAL 0` note, so loop still knows the start). Set the variable to 0 twice
  within one cse range, e.g. `unsigned i = 0;` plus the unchanged `for (i = 0; ...)` when both sit in the entry
  block (avrcp_tgDeinit, Psc_ParseScts), or a plain `i = 0;` at the top of the branch that holds the loop when the
  loop is behind an if/else chain, where the declaration initializer is too far away (GRemoteCtrl_Open). Assigning
  from the zero variable (`i = ret`) does not work: cse folds it back to the constant. `k = i = 0;` right before the
  first of two loops gives its counter `k` as a copy of the second loop's zero `i` (avrcp_connAvctpEvent).
  When the oldest zero is spilled, the copy is a load from its frame slot (`mov.l @(12,r14),r8` for a loop
  counter where ours has `mov #0,r8`), from the same `int i = 0;` at the declaration (Mot_Poll).
- A delay slot filled from the branch target in the original and from the fallthrough in ours, right after a call
  whose result is tested, can come from branch prediction: declaring the callee `__attribute__((pure))` changed the
  guess and matched (Mds_DialReqDone, GPhoneFlags_TestBit). A `bt.s` that holds the fall-through's loop counter
  zero (`if (arr == 0) break; for (i = 0; ...)`) has `i = 0;` written before the test: reorg fills the slot from
  ahead of the branch but did not steal the zero from the fall-through (avrcp_connEvent).
- Two calls to the same function with the same argument registers set up at a loop entry and a loop test that share
  one call site: `if (f('(')) do { ... } while (f(','));` and crossjumping merges them (GPhoneFlags_ParseCHLD).
- `if (handle == 0) failed = 1; else { c = handle; ... }` where the original copies `handle` to a call-saved
  register late (in a `bf.s` slot) and an early error path still reads `handle` from its argument register, while
  ours copies at entry and keeps one register: CSE path following folds `c` back into `handle`. Compile that file
  with `-fno-cse-follow-jumps -fno-cse-skip-blocks` (sRemoteCtrl_EvntSwdl and its siblings); neither flag alone does
  it, and the TU's other functions don't take them.
- A `memcpy` call (the plain one, not StarRec_PAL_memcpy) where the source has no copy is the compiler's
  struct assignment or struct-by-value argument: the field is a small struct (`struct bt_cod` in bt_devs).
  Getting the type right also fixed scheduling around it.
- String literals shared by several functions live once in .rodata: a `""` written in two C files gives two
  copies and shifts everything after (the per-function check passes, the full build doesn't). Reference the
  original address instead (`extern const char bt_emptyName[] __asm__("d_08386934")`). Always run the full
  build before committing.
- A post-increment load (`mov.l @r1+,r4; mov.w @r1,r5`) for two fields passed as call arguments means the first
  field was read into a variable before the call: arguments are evaluated last-to-first, so `f(e->a, e->b)`
  reads `b` first and loses the auto-increment (bt_devAddFromHist).
- After `if (x == 0)` GCC reuses the register holding `x` for later `= 0` stores; writing `y = x` instead makes
  it reload `x` after intervening calls.
- Harman `SCP_CHECK_SELF(self)` (assert strings name it) is a three-way null/pSelf/self check calling
  internStarRec_PAL_assert(0, file, line, msg) and returning; the line number is the `mov.w` constant. A jump
  from after the check back to its start is `do { SCP_CHECK_SELF(...) } while (busy_flag);`. Its message
  strings are shared by every function of the module: reference them by address (see oppserver.h).
- One zero register used for byte, word and long stores (`mov.b r2`, `mov.w r2`, `mov.l r2`) comes from an
  `int z = 0;` variable: literal `0` stores of different widths get separate `mov #0` (cse keys constants by
  mode). Then permute the store order (obex_finish: 720 orders, one exact).
- `sett; movt rN` / `clrt; movt rN` storing a constant 1/0 is what is left of a loop that ran exactly once
  (opp_init/opp_deinit are the HSP functions with one connection instead of two); write the loop.
  A counting loop over a one-element array shows up peeled with no loop left; it must be an `int` index loop
  (an `unsigned char` index keeps the loop, and straight-line code folds the counters to constants).
  A `clrt; movt rN` that replaces a register `i = 0` is different: cse1 used T (known 0 after a folded test) as the
  source of a 0 store just before, postreload dropped that store as redundant, and its reload register happened to
  be i's, so the `i = 0` after it was deleted too. Reload takes the first free register in r1, r2, r3, r7, r6...,
  so this needs the earlier ones to hold live values at the store: pin them non-volatilely (item 9) and give `i`
  its 0 through the use asm after the store. With no such store in the decompiled helper, add the helper's own
  `*out = 0;` even when the caller already zeroes the slot (RcCtrl/PCtrl_GcfMsgMgr_Event_ServiceDisconnectCB).
- A two-way `if` whose arms both end in the same store keeps separate stores (no cross-jump) when the arm that
  sets two fields stores the shared one first in the source: `ev.type = 31; ev.name = buf;` (sched2 reorders).
- A zero that the prologue loads into a scratch register (`mov #0,r7`) and that later field clears reuse is an
  `int ret = 0;` declared first: cse substitutes the variable's register for the constant 0 in the stores, while
  the final `return ret` still becomes `mov #0,r0`.
- `if (fn == 0) x = 0; else if (fn() != 0) ret = 5; else x = 0;` lets cse reuse a register already known to be 0
  for the store; `if (fn != 0 && fn() != 0) ret = 5; else x = 0;` gives one store block with a fresh `mov #0`.
- A function whose code uses registers nobody set (`cmp/eq r1,r2` right after the prologue) starts earlier than
  `layout/PSSBSSProcess.bodies` says: the loads sit in what was taken for the previous literal pool. Look for the
  address passed as a callback (here 081d9348, a list-search comparator) and move the `F`/`R` lines to the real
  start. GCC 3.4's complete-object destructor (D1) right after D2 starts with the vtable `mov.l`, which the bodies
  often give to D2's pool (53 in srv_drivehandler); a `mov.l @r15+,r14` before a start is the previous delay slot.
  A static initializer's first two instructions (`mov.l #0xffff,r1; mov r4,r0`) are often a function of their
  own: the C function goes at that address and the build's prune drops the body entry, no `bodies` change needed.
  A function that opens with `sts macl` reading a multiply nobody did starts one `mul.l` earlier, in the previous
  function's pool padding (libtools' `0x257ca`, whose address the GOTOFF constants of its user give).
- Switch case code reached only through a `braf` table can be missing from `bodies` (taken as data, so the generated
  asm has a hole after the dispatch): disassemble the table, take the case starts from `braf`'s PC + 4 plus each
  halfword, and add `R` ranges for the cases with the literal pools left out (PB_GcfMsgMgr_Call_OpenCB).
- Constant stores to fields of one struct pointer are disambiguated by offset, so sched2 reorders them: when ours
  keeps a constant register live where the original reuses one, permute the stores' source order (sSMS_Open).
- A frame-struct store and a store through a pointer stay in source order when their fields share an alias set; an
  original that hoists the second store's constant above the first (`mov #6,r1; mov.l r3,@r14; bra; mov.l
  r1,@(48,r2)`) has distinct sets, e.g. an `enum` message type (fbusl2cTransport_Notify).
- A table declared `extern const` is unchanging memory, so its load is CSE'd across calls (ours spills it); an
  original that reloads the element after the call reads a non-`const` table.
- A `__movstrSI12_i4` call (an import) is a 12-byte struct assignment (`msg.info = t->info`).
  A small `switch` can use a byte table (`mova; mov.b @(r0,rN),r1; [extu.b r1,r1]; braf r1`), whose targets
  are `braf`'s PC + 4 plus each byte. In a large function a far-branch block (`mov.l r13,@-r15; mov.w L,r13;
  braf r13; mov.l @r15+,r13`) or the loop test after a `braf` can be listed as an `F` of its own: drop those `F`
  lines and their `R` ranges so the whole function is one entry (sPhonebook_BckGrndDwnldStorage).
- `if (x == 1) state = 0; else state = 4;` as a ternary (`state = f() == 1 ? 0 : 4;`) gives `cmp/eq #1; mov r1,rN;
  subc r1,rN; add #1,rN; shll2 rN`; a `state = 0` before an enclosing test plus `if (f() != 1) state = 4;` branches.
- A state constant the original sets in a call's delay slot (`jsr @r0; mov #4,r8`), where ours loads it ahead of the
  arguments, is assigned after the call: `if (f(...) != 0) { ret = 5; state = 0; } else state = 4;`. reorg fills
  the slot from the insn after the call. A case whose tail cross-jumps into another case's code fixes both.
- When only two callee-saved registers are swapped (e.g. `ret` and a counter) and ref counts match, permute the
  declaration order of the initialized locals: pseudo numbers follow declaration order and break global-alloc ties,
  and a zero shared by several `= 0` initializers comes from whichever is declared first. A script over all orders is
  faster than reasoning, for declarations and for short store sequences alike: compile every permutation in parallel
  (`xargs -P`) in throwaway directories. Match against `1 of 1 sections identical`, not a substring like `1 of 1`,
  which also hits `11 of 164`.
- A member read through a union has alias set 0 under strict aliasing, so it conflicts with every store. A pointer
  the original reloads after an unrelated-typed store (`d->srv->refs--` then `d->srv` again) sits in a union;
  btio_dev's 0x148 is a byte in one function and that pointer in another. A store the original keeps above a later
  load of another type, which only `-fno-strict-aliasing` reproduces, is a union member too: btp_msg's payload
  pointer, stored before `e->len` is read (btp_devEvent). Reload gives each spill slot its own alias set, so a load
  the original keeps after a spill store (in a call's delay slot) is a union member as well. Each union reload adds
  a ref to the base pointer: avctp_chanEvent's event pointer reached r13 only once its 32 refs crossed a
  `floor_log2` step.
- Pointer fields typed `void *` alias each other and every other `void *` access under strict aliasing; a typed
  pointer field does not. A load the original hoists above a store, or a store pair it keeps in order, tells which
  fields are `void *` (`btlink_open`: `dev->chan` is `void *`, `chan->dev` is typed).
- A switch on a context field with case values like 0x67c/0x685/0x68d is a protothread: the cases are `__LINE__`
  numbers. Write them as explicit `case 1660:` labels inside the loops (Duff style) with `ctx->line = N; return`.
- A parameter kept in two registers, with a `mov r4,rN` copy in the prologue and rN used only inside a loop, is a
  local alias declared at the top (`struct X *self = rc;`) that the loop body and its condition use while the
  rest of the function uses the parameter (sRcCtrl_RespCommonCallback 08103694). An inlined helper taking the
  pointer puts the copy at the loop start instead.
- A variable kept in a stack slot although registers are free has its address taken: an inline helper returning
  through an out pointer (`bt_findSlot(key, &slot)`). Two live ranges of what looks like one variable in different
  registers are two variables, often an inline helper's parameter. A `mov #0,r0; extu.b r0,rN` after a call
  shared by several paths is an inline helper returning `unsigned char` with a `return 0;` in each branch,
  crossjumped, assigned to an `int` (a single `return 0;` after the join folds to `mov #0,rN`).
  A flag the original sets (`mov #1,r1`) right before a join that tests it was assigned after a loop
  (`while (!f(c)); return 1;`); `while ((h = f(c)) == 0);` lets the test be threaded away, which shortens the
  live ranges of everything used after the join. A lone `mov #1,r1` block ending an inline, reached by `bt` and
  by `bra` with that insn stolen into the delay slot, is a common `return 1;` after a switch whose cases end in
  `break` (avctp_chanEvent).
- When two copies of one tail are crossjumped and each copy keeps a different block (one call in case 5, the
  other in case 9), the `if` polarity in one copy (`if (x != 0) { A } else B` against `if (x == 0) B else A`)
  decides which copy keeps which. `and #127,r0; cmp/eq #126,r0; mov r0,r11` against `mov #127,r11; and r0,r11` is
  the masked value tested in the condition and assigned in the `else` (`if ((p[0] & 0x7f) == 0x7e) ... else key =
  p[0] & 0x7f;`).
- `add #72,rX` then `add #4,rX` before stores is reload handling displacements past SH's 60-byte limit when each
  access is written `table[i].field`; a pointer local (`e = &table[i]`) gets one base plus small displacements.
- GCC 3.4 shares stack slots between block-scope locals of disjoint scopes; distinct slots in the original mean the
  variables were declared at function scope. Only arrays of the same type share (char[1000] never takes a freed
  char[256] slot). An inlined body's array slot drops one level after each expression statement once its address
  is taken and again at the inline's end, so whether two sibling inline calls share depends on braces:
  `if (x) { ret = f(); } else { ret = g(); }` frees the slot at the inner block, the brace-less form keeps it live
  to the enclosing one (a2dp_audioOpen). ADDRESSOF scalars of inlines get slots after all arrays, in order.
  The then and else arm of one `if` never share, a complete nested statement frees its slot for the next arm, and
  a compound condition (`if (a == 0 && b == 1) { ... } else if ...`) keeps every arm's slot: read the nesting of
  a dispatch from which arms share a buffer offset.
- Which register a constant store takes (a zero from `err`, from the mode variable, a fresh `mov #0`) follows the
  last uses cse sees, so a flag tested through a local and one tested by two field reads differ although the
  dispatch code is the same. `sink = c->isSink; if (sink == 1) ... else if (sink == 0)` has its last use at the
  second test from the start, takes the 1-stores of the encoder arms in cse1, and cse2 then lets `err` (used in
  the later arms since cse1) replace the mode variable as the zero of the first arm. With
  `if (c->isSink == 1) ... else if (c->isSink == 0)` the first read's last use is its own test until cse1 merges
  the second read into it: cse1 gives the 1-stores of the later arms to the mode variable, which then outlives
  `err`, so cse2 keeps it as the first arm's zero and only then moves the 1-stores to the flag. The trace is one
  spill more (the mode variable) and a 4-byte larger frame (a2dp_audioOpen).
- `clrt; movt rN` feeding a zero store after an unrelated test is a comparison cse folded to false: the arm repeats
  a condition its caller already decided (`if (c->f184 == 1) ...` in the inline called when `f184 != 1`). The
  T register is then the cheapest zero, and the test's own body leaves nothing.
- An `int` result copied to an `unsigned char` and to a spilled `int` (`tst r9,r9; extu.b r9,r8` plus the spill
  store of r9): the byte copy is written first, from the value itself (`r = f(); ret = r; err = r;`). With
  `err = f(); ret = err;` cse and regmove route the extension through `err`, and a QImode reload is not inherited
  from the store (`mov.b @(r0,r14),r2; extu.b r2,r8`), only from an earlier SImode reload.
- local-alloc ties a call's address pseudo to the result register: `jsr @r0` for a callee that returns a value
  (also when the result is unused), `jsr @r1` for a `void` one. With the address in r1 a store through r1 cannot
  go into the delay slot, so the argument move lands there instead: check the callee's return type before looking
  for a scheduling cause (a2dp_adaptBitrate).
- A value in r0 although r4-r7 look free, with the pseudos around it one register off, is a local reused for a call
  result elsewhere in the function (`n = f(); if (n == 0)` in one arm, `n = cur / 100` in another): the copy from
  the result register gives the pseudo an r0 preference and its conflicts change the allocation order of the others
  (a2dp_adaptBitrate).
- `shld` by -5 followed by a separate `extu.w` for an `unsigned short / 100` (C does that divide in HImode, the
  quotient is zero-extended right after the shift), where a plain `d = cur / 100` gives `shld` by 11 and `shlr16`:
  the quotient went through an HImode pseudo first. Scalars are promoted to SImode, a one-element array or a
  two-byte struct is not: `step[0] = cur / 100; n = step[0];`. combine merges the shift into the HImode copy as a
  store to `(subreg:SI (reg:HI))`, and an insn whose destination is not a plain register is never substituted into
  the extension (a2dp_adaptBitrate).
- An inline that returns its `int ret` as `unsigned char` gives two zero-extensions that combine merges, and when
  every assignment to `ret` is a constant combine drops them (nonzero bits): `mov.l` of the spilled `ret` where
  the original has `mov.b; extu.b`. The inline returns `int`; the caller's assignment converts.
- A shared `ret = K` store at the very end of an inline (`mov.w slot,r0; mov.l r3,@(r0,r14)` reached by
  `bra; mov #K,r3` from several places) belongs to an `else` after the big block: `if (running == 0) { ... } else
  ret = 9;`. With `if (running != 0) ret = 9; else { ... }` the store sits at the test, keeps r0 busy and stops
  reload_combine from turning the `base + 32` accesses next to it into indexed ones.
- An argument loaded after a later argument's computation (`sprintf(buf, fmt, c->f850, kbps >> 10)` with the
  divisions before the `f850` load) has the later value in a local computed in an earlier statement; written in
  the argument list, register arguments are evaluated left to right.
- A function that reads r2 on entry returns a struct: r2 is the SH struct-return pointer (`bt_str2addr`).
- A store whose address is computed ahead of the loop or block that computes its value (`mov r4,r7; add #2,r7`
  first) takes the value from a GNU statement expression or an inline call on the right of the `=`; the same code
  as statements before a plain store computes the address after. Inline parameters are evaluated before the body,
  so a bitfield argument is extracted early; a macro over a statement expression reads it where the body uses it
  (libhybrid's `vgiColorSet`).
- A GOTOFF word for data still in asm (a `static const` table of the original object) comes from an extern
  declared `__asm__("d_<address>") __attribute__((visibility("hidden")))`; libhybrid's GCC accepts the attribute.
- A shared `mov #0,r0; bra <epilogue>` placed between a block and the code after it, reached by a `bra` over it,
  is an `if (...) { ... } else return 0;` whose earlier `return 0`s cross-jump into the `else`; early returns
  put the block and the tail together (libhybrid's `vgiPaintSnapshot`).
- A field loaded twice with nothing between the loads that could change it is read through a `volatile` pointer
  in an inline helper; making the struct field `volatile` also changes the other users (libhybrid's `vgiQueueLast`).
- A function only reached through a function pointer whose address is a GOTOFF word is `static`.
- Consecutive register arguments loaded as `@(N,rB)` for the first and then through a copied base (`mov rB,r2;
  add #N,r2; mov.l @(4,r2),r6; mov.l @(8,r2),r7`) are one small struct passed by value; separate fields, an array or
  a sub-struct's fields fold to plain `@(N+4,rB)` loads (DataAccess_Call_GetPhonebookInfoCB).
- When a store and a later load swap places, or a load jumps ahead of some stores but not others, the field types
  decide it: a load cannot pass a store of the same alias set (int with int, a pointer with the same pointer type),
  and different types schedule freely. Make the fields `void *` or `int` until the order fits
  (DataAccess_VCardParserInit, DataAccess_BssFBusReadCB). An indirect call's target register (`jsr @r0` against
  `@r2`) can follow from the function pointer's return type: `int (*)()` instead of `void (*)()`.
- A single-bit flag test kept as `mov.w #0x800,r1; tst r1,r2` where `flags & 0x800` gives `shld #-11; and #1`
  takes the mask from a local (`unsigned int mask = 0x800; ... flags & mask`): fold rewrites a constant power-of-two
  test into the shift, and a mask in a local is folded only later in RTL (sVCardDyn_BssOppServerPushComplete_EvntCB).
  With two such tests in a loop, a separate local per mask is hoisted out of the loop; one local assigned inside the
  test (`flags & (mask = 0x200)`, then `(mask = 0x100)`) keeps each load at its test, and assigning it in a
  statement before the test schedules the mask load ahead of the flags load (VCardDyn_GcfMsgMgr_Call_CloseCB).
- A null test that branches into the middle of a later failure block (`bt L` to `L: bra end; mov #1,rN`) means the
  null case returns that failure value: cross-jumping merged the two `ret = 1` tails. Ours with the wrong null result
  keeps the failure block separate and differs by whole-block layout (DD_DADisconnect_Call).
- A field tested into r4 just before an indirect call that sets no arguments is that call's argument: the test
  load landed in r4 because the value is passed (`m->PDIParser_Reset(m->pdiParser)`, DataAccess_PDIParser_DeInit).
- An `extu.w` of a key parameter that the original issues after the entry test, in the loop preheader, where an
  `unsigned short` parameter is extended at entry: the parameter is `unsigned int` and narrowed after the test
  (`key &= 0xffff;`). A binary search whose equal arm jumps straight into a later `t[i].value` load is `else return
  t[mid].value;` inside the `do`/`while`; a `break` lays the arm out as a jump to the after-loop tests. A
  callee-saved register pushed in a leaf whose loop uses every scratch register takes a `busy` pinned to it, set
  after the entry test and used in the last condition (Map16_Find).
- A table search whose key is loaded once before the loop is an inline helper taking the key by value; written
  inline, the load stays inside the loop. `for (i = 0, p = table; ...)` and `p = table; for (i = 0; ...)` swap
  the registers of `i` and `p`.
- An address-taken parameter loaded into a register before a call and reused after it is `const` by value
  (`const int service`: its stack slot is unchanging, so CSE keeps it across calls). A table search that tests that
  register in the copied loop header and reloads the slot inside the loop compares through a `const int &` alias
  (`const int &svc = service;`); an inline helper taking `const int &` skips the header copy (updateTranslateService).
- A search loop with no invariants hoisted (callee address reloaded each pass) whose exit jumps straight to the
  not-found arm and whose match jumps straight to the found arm is `int found = 0; for (...) if (match) { found = 1;
  break; } if (found) ... else ...`; `if (i < count)` after a `break` hoists the invariants.
  When the found arm sits inside the loop and ends in a `bra` to the shared destructors, while the loop exit falls
  into the not-found arm with no flag test, the arm ends `found = true; break;` and `if (!found)` follows the loop
  (jump threading drops the test); a `return` in the arm duplicates the destructors (requestGetServices).
- A loop's copied first test with the index replaced by a fresh zero (`mov #0,r1; cmp/ge r2,r1` while the index
  sits in a callee-saved register) is cse substituting another variable known zero there: a found flag declared
  `bool found = false;` before the outer loop and reset `found = false;` at the end of its body. Declared inside the
  body, the same zero lands on the inner loop's first test instead (setDiscoveredElements).
- A member call whose object (`this + 0x400`, a member pointer load) is computed after the arguments, with the
  argument temporaries destroyed after the call, goes through an inline member of the caller's class
  (`void addTask(CBTTask *t) { m_tasks.append(t); }`). Written `m_tasks.append(new X(...))`, GCC computes the
  object first and keeps it in a register across the argument calls (requestRemoveAuthentication,
  requestBthsAutopairing; the same function's other `m_tasks.append` sites are direct).
- An `int` frame slot zeroed before a `||` whose left side compares class temporaries, set to 1 on true, read back
  after their destructors, with the `if` body's temporary in a fresh slot, is `int r; if ((r = a() == b() || c))`.
  `int r = 0; if (...) r = 1;` and a plain `if (...)` add a `bool` slot; `int r = ...;` frees the slots early and
  swaps two callee-saved registers elsewhere (updateTrustedElement).
- An `int` flag slot zeroed in the delay slot after a call's `tst` (not before the call) is `unsigned t = call();
  int f = t || g();`: with the call inline in the `||`, the zero store moves above the call. A flag zeroed in the
  delay slot of an enclosing `if`'s test is declared before that `if` (updatePrioManagement).
- An early `return` in a function with a destructed local duplicates the destructor call; the original's single
  `bra` to the shared epilogue is an `if (error) ... else { ... }`.
- `x == a || x == b` folds to `movt`/`or`; a `switch` with the two cases sharing a body keeps the branches, and
  separate identical bodies keep an equality tree instead of a range check.
- Both operands of an `&&` loaded first and combined with `movt`/`negc`/`and` before one branch: the cheap
  `x != 0` test is the second operand (`p[55] == 63 && dlci != 0`); written first, it short-circuits
  (bt_muxL2Event).
- A string argument held in one register across a chain of `strncmp` calls, while the caller keeps it on the stack,
  is the parameter of an inlined helper (`audiopp_getModeId(mode)`).
- A compare against a constant that survives (`mov #0,r0; cmp/eq #1,r0`) is a local initialised to 0 and never
  set: with `-fno-gcse` nothing propagates it across blocks.
- A branch on the first test and `movt` on the second, where `if (m == 0 || req == 0)` folds to `movt`/`or`, is `if (m
  == 0) bad = 1; else bad = req == 0;`. A loop that tests a register loaded before the loop and reloads at the end is
  `for (call(q); cond; call(q))`.
- A then-branch that only falls through to the shared tail (`sap_checkGcfHeaderContent` failing without setting
  `ret`) still needs its own empty `else if` arm; folding it into the error arm that sets `ret = 1` gives a different
  jump target. A setter's success test written `if (!ok()) {fail} else {ok}` keeps the failure inline.
- Assert strings name the functions (`sap_checkParams(): ...`): read the strings around a function before naming it.
- GCC 3.4 gives an enum type its own alias set. If the original schedules a load of one field above a store to
  another, where ours keeps source order, one of the two fields is an enum (`typedef enum {...} GCFError;`) rather
  than `int`. The same holds for the initial stores of address-taken locals: where
  sched2 places a test between two of them in the original and after them in ours, a later local is an enum, which
  takes its store out of the output-dependence chain (`enum PbType pbType = 0;` in sPhonebook_LoadCachedPhonebooks).
- An error assignment that branches past a later `if (error == OK)` check, straight into another error block, is jump
  threading. The check sits inside that error test's `else` (`if (t > OK) err = 3; else { ...; if (err == OK) ... }`),
  not after it. 2.95 `-O1` does not thread such a jump; a `bra` past the repeated test into its body there is
  `if (!n) A; else { B; if (n) goto skip; } q->cur = n; skip:` (the event queue in `read_ocb.c`).
- `*p++ = x` as `mov rP,rT; add #1,rP; mov.b rX,@rT` (increment before the store) has an inlined function call as its
  right-hand side (`*p++ = hexDigit(c / 16)`). A plain expression gives the store followed by `add #1`.
- Several `switch` cases with the same tail (`if (size <= 0) {...} f++;`) that cross-jumping merges into one copy lay
  out differently from one copy of that code after the `switch`. Write the tail in each case.
- A literal-copy loop that reloads `*f` with `extu.b` at each test and stores the loaded byte reads through
  `const unsigned char *` and tests `*f` directly. A local `c = *f` copy gives different code.
- In an ld 2.16 version script, a `global:` glob (`GCFParse_*`) wins over the same name listed under `local:`. Give a
  global that must stay out of `.dynsym` a name outside the export globs.
- When sched2 order in one block differs and statement order changes nothing, compile with `-dR -fsched-verbose=4`:
  the `.sched2` dump lists each insn's priority and dependences. A store the original issues ahead of one with a
  higher priority depends on it: the two may alias. In `newMsg` the `error` store only follows the `gcf.name` store
  when written `*(void **)&ctx->error = NULL`, in `void *name`'s alias set.
- sched2 scores argument setup by whether the call it feeds ends the basic block. A can-throw call ends its block,
  and `add_branch_dependences` then turns every output dependence on it into an anti one (cost 0); a nothrow call
  sits mid-block and keeps cost 1 for the `mov #N,r0` it clobbers, which lifts the priority of the copy that must
  free r0 first. So when only the order of the register loads before a call differs, try `throw()` on that callee
  (or drop it). SjLj call-site stores don't tell: calls of one region in one extended block share a store. In
  `nv_uni::nv_uni(const char *, int)` a nothrow UTF-8 converter gives `mov r0,r5; mov.l @(52,r15),r4; mov #64,r0`
  after `c_str()`, a throwing one loads r4 first.
- Two identical `bra X; mov.b r1,@r8` tails in a row in the original, where cross-jumping merges them in ours, mean
  one case did more work after its last store. `*dst = value; len -= 2;` keeps the tails apart; sched2 still moves
  the `add` up into the call's delay slot.
- `if (len == 0) ret = 0; else { ...; if (f()) ret = 4; else ret = 0; }` lets if-conversion hoist `ret = 0` above
  the branch. `ret` then takes r0 while `len` is live, and `tmp[len]` is `mov r14,r0; mov.b r1,@(r0,r2)`. The
  original's `@(r0,r14)` with a separate `mov #0,r0` at the join is
  `if (len != 0) { ...; if (f()) return 4; } ret = 0;`. Plain `return K;` statements do the same through GCC 3.3's
  return-value pseudo (`mov #0,r2; bf; ...; mov r2,r0`); returns that share one block stay unhoisted and in r0:
  `if (wait) { ...; if (id != ack) { if (id != nack) { ...; } return -1; } } return 0;` (`nvdsp_send_msg`).
- Some `return K;` arms hoisted above their branch (`mov #0,r0; bf`) and one not (`bf L; ...; L: mov.l K,r0; bra
  exit`): ce2/ce3 speculate an arm that jumps to the return label, never one that falls through into it. Put the
  tests last behind a `goto dispatch;` with the cases as labels above, so the unhoisted `return K;` is the last block
  (`FUN_080f79a0` in io-media-nvidia, `nv_src_cmd_exec.cc`). The `-fno-if-conversion` flags lose the other hoists.
- A test on a parameter's copy (`mov r5,r9; tst r9,r9`) instead of the incoming register means another pseudo got
  r5 before the test, so postreload could not substitute it back. Fix the allocation that gives that pseudo r5, not
  the test.
- `if (*text < ' ')` on an `unsigned char` compares unsigned (`cmp/hi`) after fold shortens it. `int c = *text;
  if (c < ' ')` compares signed (`cmp/gt`). An `unsigned int c` gives `cmp/hi` but regmove reuses `c` in place for
  `c - c / 16 * 16`, which moves every register that is allocated after it.
- A value that lands in r0 and is copied out (`extu.b r2,r0; ...; mov r0,r7`) where the original keeps it in r7
  is a local whose copy cse folded into the pseudo with the R0 preference. Initialize it at its declaration
  (`int c = 0;`): the second set keeps it a separate pseudo.
- `switch` cases that each end `*p++ = X; break;` and cases that end `*p = X; break;` with one `p++` after the
  `switch` cross-jump into different `bra` / delay-slot tails; try both when the case blocks are laid out differently.
- Argument setup around a call whose result is tested: `err = f(...); p = tmp; if (err) return 4;` and
  `if (f(...)) return 4; p = tmp;` put different argument moves in the `bsrf` delay slot.
- A hex digit parsed into the output byte (`*p = *s - '0'; ... *p += *s - 'a' + 10;`) instead of a local keeps
  the second character in its own register (`mov.b @r8,r7; mov r7,r1`) rather than reusing the first digit's.
- `mov.b` straight into `add #-48` with no `extu.b` between is a `char` operand (a `char c` local or a `char`
  helper parameter) even where the buffer is `unsigned char *`.
- A two-iteration `dt` loop whose counter is set after the hoisted loop constants is `for (i = 0; i < 2; i++)`,
  which loop reverses; `for (i = 2; i != 0; i--)` sets the counter before them.
- A local that shares a register with the zero just stored (`mov.l r2,@(16,r4); ...; mov #24,r2`) is assigned
  after those stores (`lx->token = NULL; lx->tokenLength = 0; type = OK;`); an initializer at its declaration
  keeps it live across them and pushes it to the next register.
- The order of initialized declarations (`int more = 1;` before `text`/`pos` copies) is the order sched2 keeps
  for the constant loads and copies at the top of an inlined helper.
- Frame slots holding copies of loop values and of `&local` around an inner loop (`first = next`, `&entries`
  stored once and reloaded as call arguments) are the parameters of an inlined static helper. A parameter the
  helper declares `const` is replaced by the argument when that is itself a `const` parameter of the caller, so
  `pb` and `type` stay the caller's registers and only the non-`const` ones get copies (sPhonebook_DownloadViaAT's
  entry read loop).
- A word load the original hoists out of a loop that stores `int`s (`list[i]` before the loop, ours reloads it
  each iteration) reads another alias set: a `long *` or an enum pointer element lets loop.c move it
  (PB_GcfMsgMgr_Call_GetStorageTypesCB's storage list).
- A constant loaded into a call-saved register (or a stack slot) at entry and stored once much later, where ours
  loads `mov #1` at the store: the constant is the initial value of a variable that is reused for a call result
  further down (`unsigned int r = 1; ... c->active = r; r = avctp_connect(c, a);`). A pseudo set twice gets no
  `REG_EQUIV` note, so local-alloc cannot move the load down to its single use. A local set once always
  rematerialises (avrcp_connConnect, a2dp_connRegister).
- Stores into frame structs that sched2 issues too early or too late around a call's argument loads: read the
  ready lists in `-dR -fsched-verbose=4`'s `.sched2` dump (the last entry is issued first). A store only outranks
  the call-address load when a later load depends on it, and that is decided by the two alias sets. In the GCF
  `*_Call` functions `svc->router` is `const char *`: typed `void *` it aliases the `void *owner` stores of the
  request and response and drags them above the `router` load.
- A local scalar never aliases a struct member reached through a pointer (`fixed_scalar_and_varying_struct_p`),
  whatever its type. A zero store to a frame slot that the original issues ahead of such a load of the same type is
  a store to a member of a local struct (`struct { char *result; } resp; resp.result = 0;` in the `*_SendData_Call`
  functions), not to a plain local.
- A store into a local event struct that the original issues ahead of its equal-priority neighbour (an independent
  `add`, another field store) while a later load through a pointer follows can be a union member: a union field has
  alias set 0, so the later load depends on the store and lifts its priority. `union { unsigned short op; } u;` in
  bt_hciCoreEvent, `union { struct bt_ldev *dev; } u;` in bt_ldevRemove.
- The reverse: `int` field stores that the original issues after a union-member store although they are ready
  first depend on a later `int`-typed load (an address-taken `unsigned int len` read for the next call), which lifts
  them. Declaring that local (and the callee's pointer parameter) `unsigned long` takes the int stores off the load,
  so sched2 issues the union store first while the source order (union store last) keeps the zero it reuses
  long-lived enough to lose the allocation race (DataCtrl_Init's vCard entry, r13 for the zero, r9 for the size).
- A slot search that walks a field pointer and a separate byte offset next to the index (`return base + off`) is a
  user offset, not `&tab[i]` (loop combines that giv with the field's): `unsigned int i = 0; unsigned int n = 6;
  unsigned int off = 0; for (; i <= n; i++, off += sizeof *tab) if (tab[i].busy == 0) return (void *)((char *)tab +
  off);`. The bound in a variable set before `off` orders the `mov #6` ahead of the `off` zero (bt_pinOpAlloc).
- A shared store block of an if/else-if chain that the original lays out right after one middle arm is a label
  inside that arm, reached by `goto` from the others: `if (x) { v = 3; goto set; } if (y) { v = 2; set: out = v;
  break; } ... goto set;` (bt_hciInitDone's version byte).
- A switch case that branches into the middle of the shared call tail, past its `&tab[id]` computation, has its
  own copy of the tail (`tab[id].cb(&ev, tab[id].ctx); reset(id); return 2;`): cse reuses the case's own address
  for the call and crossjump merges the rest (bt_stepStatus).
- `mov r1,r0; cmp/hi r1,r2; subc r1,r0; add #1,r0` (1 - T from `sh_expand_t_scc`) is an if/else into a fresh
  block-scope local: `int ok; if (x > 6) ok = 0; else ok = 1; ret = ok;` (bt_chValid). `ret = 1; if (x > 6) ret = 0;`
  goes through the store-flag mask (`subc; not; and #1`), and an if/else straight into `ret` merges with its outer
  `ret = 0` into a branch.
- `mov rA,rB; add #64,rB` (a copy) where ours adds in place, with `rA` not used afterwards: the address was taken
  before the last use of `rA` in source order, so regmove could not reuse the register. A block-scope pointer
  declared first (`struct MCtrl_codec *codec = &inst->codec;` ahead of the other `inst->` stores) gives the copy;
  sched2 still moves the store through it to the end (MCtrl_BssA2dpAccept_Call). An array index copied before its
  last use (`mov r10,r0; shll2 r0` instead of `shll2 r10`) is often a `const` parameter instead: `fixup_match_1`
  never rewrites an `RTX_UNCHANGING_P` pseudo, so the shift gets a fresh register and the parameter keeps its
  priority (`const unsigned int input, const int output` fixes both copies and the `this`/`output` swap in
  CMixerControl::connect, where loads moved earlier and `asm` uses only untied the copies).
- For a big function whose registers are all permuted, fix the allocation before the code. A diff with register
  numbers and frame offsets blanked out shows the real shape differences; `.lreg` gives each pseudo's `used N times
  across M insns` and `.greg`'s `regs to allocate` line the order global hands out registers
  (`floor_log2(refs) * refs / live_length`; the first one that crosses a call gets r8, the next r9). Compare that
  order with the original's registers and work out which count is off. A diagnostic
  `__asm__ volatile ("" : : "r" (x))` adds one reference without code and shows whether a variable is just short of
  the next `floor_log2` step (MediaRm_io_devctl: 846 of 952 halfwords off, then identical). Global-alloc weighs
  refs by block frequency, so the block that holds the use picks how much it lifts: in a rare block it can lift a
  variable over one neighbour but not the next (bt_stepPair needs one on `ret` and `id` in a `default:`, bt_stepRun
  one on `ret` in the failure block). Put it after a store, not first in a block that fills a delay slot. A cse'd
  global address has no name to use: write the accesses through a local `int *sp = &state;` and put the use on
  `sp` after the first call. Accesses the original makes from a fresh literal (a tail store after the pointer is
  dead) stay direct (bt_stepLinkKey, bt_stepName; there the state is `long`, so its stores don't alias the `int`
  entry fields and sched2 hoists the `mov #1`). In a switch of inlined
  handlers, each case's own `notify(c); return;` instead of a `break` to one shared call adds a `c` ref per case
  (avrcp_connAvctpEvent: 17 sites lift `c` over a case's pointer). Blanked hex also hides jump-table entries: check
  them raw, since swapped case labels in the decompile (0x17/0x18 there) show only as two swapped offsets.
- Scalars that sit in frame slots after an address-taken local (a stack argument copied to a slot at entry, the
  return value stored at the start and reloaded at the end) are spilled pseudos, in pseudo order after the locals.
  A stack argument copied to a local keeps the incoming slot as its REG_EQUIV and is not copied; an
  `__asm__ ("" : "+m" (copy));` after the copy's first test puts the copy in a slot of its own
  (PCtrl_BssHfpRemoteFeaturesGet_Call: `result = pHfpResult;`, the asm after the first memset). Putting them in one
  struct with the address-taken local gives the frame too, but cse then shares `frame + K` for its address (`mov
  #K,r4; add r14,r4` where a lone 8-byte local, an ADDRESSOF candidate, gives `mov r14,r4; add #K,r4`). A zero
  stored from `r1` into such a spilled `ret` is `register int z __asm__ ("r1") = 0; __asm__ ("" : "+r" (z)); ret =
  z;`. Order the stores of a
  struct the original fills in the order of its decompile, and write `ret = 0` under an `if (r == 0)` chain when the
  original loads `mov #0,r1` in the delay slot instead of reusing the zero result of the call (`switch (r) case 0`).
- Two diagnostic `asm` uses on different variables fix a swap that one overshoots: a single use on `ret` lifted it
  over `instance` and `name` in TTYdev_Start (8 halfwords left), a second on `instance` put it back (identical).
  Sweep pairs of (variable, position) when one use swaps two neighbours.
- A byte store that the original emits as `extu.b r7,r1; mov.b r1,@r6` (in the delay slot of the preceding test) is
  `unsigned char b = acc;` before the test and `*dst++ = b;` after; a bare `*dst++ = acc;` stores `mov.b r7,@r6`.
- An error block the original wrote once per check (`SendError(owner, ...); free(self); *out = 0; ret = 1;` after
  each of two calls) crossjumps back to one copy but keeps each copy's refs of `owner`, `out` and `ret`; one
  shared block (`a != 0 || b != 0`, or a `goto` into it) ranks those pseudos a `floor_log2` step lower. A call
  address reloaded from the pool for each of two calls on one cse path, while the `4` and `0` arguments stay in
  registers, is that: its pseudo lost against the parameters and reload rematerializes it (AVRCP_GcfInit).
- A table read through a constant address cast (`((struct cb *)0x083b6370)[i]`) has no alias base, so the stack
  argument stores of the call invalidate its cse'd loads and the body reloads `tbl[i].msg`; an
  `extern ... __asm__("d_<address>")` array keeps the value from the loop test in the argument register.
  `tbl[i].msg != 0 && fail == 0` with an `int fail` that is only ever 0 or 1 is the `negc`/`xor #1`/`and` test
  (the right operand is simple, so fold drops the short circuit; `_Bool` with `!fail` branches twice), and `fail`
  then prefers r0 only and lives in the frame once the callee-saved registers are taken.
- In a switch of inlined handlers, a function-scope variable that the original spills and ours keeps (or the
  reverse) is decided by the case where its live range overlaps the most call-crossing case pseudos, not by its own
  ref count. In avctp_vendorCmd the function's `err` lost r12 to case 0x17's copy of `c`, which only took r12 once
  that case's `ret` (one more set, see below) outranked it; fix the case shapes first and recheck the function-scope
  spills (`.greg` dispositions, frame slots in pseudo order) after each. Line counts of a per-case side-by-side
  (cases split at the dispatch targets) track progress better than ccmatch's halfword count while sizes still shift.
- Error blocks gathered at the end of an inline in reverse order (innermost failure first, then the argument check,
  then `len == 0`) are nested positive tests, `if (len != 0) { if (ok) { ... if (cnt) ... else E1; } else E2; } else
  E3;`: with `-fno-reorder-blocks` each `else` follows its `then`. A `bf.s; bra` pair at the top is the same branch
  out of `bt` range. An error path that `bra`s into another path's call inside the same case and then does `mov
  r0,rN; ... mov rN,r0` assigns the inline's `ret` (`ret = f(...);`); a path that joins the function's common call
  tail is `return f(...);`. An error block reached by one jump gets CSE's values (a pointer register), one reached
  by two jumps (`a || b`) recomputes them (`&c->rsp` from its offset).
- A byte loaded with `mov.b`, range-tested without `extu.b` on `v - 1` and stored raw is an `int v = p[i];` used in
  the test, with the store re-reading `p[i]` (CSE reuses the raw load). `p[i + 2] <= max` written on the memory
  keeps an `&&` as two branches; on a local both sides are simple and fold makes it `movt`/`and`. A raw `mov.b`
  compared with `cmp/hi` is a `char` field read into an `unsigned` local. `mov #8,r0; mov.b rX,@(r0,rY)` instead of
  `add #8,rY` is a position counter (`data[n++]` after `n += 4` steps), not a literal index. A constant held in a
  callee-saved register across a call and stored after it is a local (`cnt = 1;`), not the literal.
- Two equal-priority pseudos are ordered by pseudo number, i.e. declaration order, but an initializer also starts the
  live range there: `unsigned short n; unsigned char cnt = 0; ... n = 1;` gives `n` the lower number with the same
  live length as `cnt`.
- `if (a || b) status = E;` and `if (a) status = E; else if (b) status = E;` end as the same code once
  crossjumping has merged the two stores, but the second form has twice the sets of `status` when registers are
  allocated. A `status` that needs a higher allocation rank than our build gives it was written with one arm per
  test.
- GCF compose/decompose callbacks: chained null checks `if (p == 0) ret = 2; else if (gcf == 0) ret = 2; ...` match
  where `p == 0 || gcf == 0` does not, and a data argument taken as `void *` and copied into a typed local
  (`struct DDReq *pReq = pData;`) fixes register swaps the typed parameter gives. The unused callee-saved push is
  the `busy` pair of section 5.
- A pseudo that lives inside one basic block is allocated by local-alloc, before global: if it crosses a call it
  takes r8 and the function's long-lived variables start at r9. A pointer to a local struct that holds r8 in the
  long cases while a parameter used everywhere sits in r9 is a block-scoped variable (`struct a2dp_cev *e = &evt;`),
  and the arms of the `if` around it are written out in full, including the common tail that crossjumping later
  merges. Reusing another variable for it (`list = &evt`) makes one global pseudo that is allocated last
  (a2dp_connEvent).
- A switch result with the default loaded in the delay slot of the bounds check, in a register other than the
  dispatch temporaries, is preset before the switch (`v = 0; switch (x) { case 1: v = 1; break; ... }`) in a
  variable of its own per switch. With two cases this if-converts to `cmp/eq #1; movt`. One function-scope `v`
  for several switches gets a single register and crossjumping then merges the case bodies of different switches.
  A default loaded after the compare tree is a `default:` arm, and a tree node whose value loads the default string
  is an explicit case with that string (`case 2: p = REASON_DEFAULT;`, avrcpGcfCallback).
- `mov rMsg,rP; add #16,rP` after the state checks of a case rather than hoisted into the dispatch's delay slot:
  the pointer is assigned where it is first tested (`else if ((p = DATA) == 0)`), not at the top of the case.
- A result mapped as `cmp/eq K; bt.s default; ...; tst; bt.s join` with the `tst` in the delay slot is a
  `switch (status) { case K: ...; case 0: break; default: status = 14; }`; the if/else chain puts `mov #14` in
  the slot.
- An `extu.b` on a byte that is only compared with zero and stored back as a byte goes through an `int` local
  (`int st = ev->status;`).
- A message whose payload words are used as different things by different senders is a union after the header
  (`struct msg { int type; struct gcf *resp; union { struct { unsigned count; int *list; } values; int pad[7]; } u; }`).
  Plain fields give strict aliasing other answers and push the function towards `-fno-strict-aliasing` near-misses;
  with the union the callAvrcp helpers match on the plain 3.4.4 flags.
- Register order of variables set on several paths follows their set counts: a status pair written once after a
  `goto` join (`error = OK; reason = EMPTY;` behind the `if`) has fewer sets than the original's, where each arm
  assigns them itself (callAvrcpSetEventDestinationCb).
- Variables spilled to the frame get slots in declaration order, and their initial stores are scheduled in that
  order too: `ret` at the lowest slot, then the address-taken locals, then `fail` means `ret` is declared first and
  `fail` after the address-taken ones (callAvrcpSetPlayerSettingValues).
- Stack-argument calls where the original loads `h->srv` before the call address and the stack stores (sched2 order)
  come from a copied parameter: `int X_Create(struct X *d, ...) { struct X *h = d; ...`. It matched eight phone
  driver Create functions at once (Hfp15_Create, AC75/Hfp/Hfp10/N3230/N6310/Mds/SieHfp_Create) and the
  SieHfp/Hfp15 Poll.
- A `ret = 0` stored after a call, in the delay slot of the branch on its result, is an `else` arm:
  `if (f() != 0) { free(x); ret = 1; } else { ret = 0; }`. Statement order inside the `then` arm matters too.

- A nullable pointer converted to a base at an offset as `r5 = 0; if (p) r5 = p + off` (`mov #0` before or in the
  delay slot of the test) comes from an inline helper `B *l = 0; if (p) l = p; return l;`; the plain conversion
  loads the offset first and zeroes on the null branch. A member pointer used as `this` of that call and loaded in the
  test's delay slot is a local copy (`CSGBluetooth *proxy = m_proxy;`). The helper is evaluated before a call's stack
  arguments are reserved (an inlined body in an argument is precomputed); a firmware that reserves first and then
  converts offset-first is the plain conversion. Reserving first and then converting zero-first is a comma
  expression in the argument, `(l = 0, p ? (void)(l = p) : (void)0, l)` (CBTTaskAcceptService::taskStart,
  CBTTaskConnectService::processEvent).
- g++ 3.4 precomputes, left to right and before the stack-argument area is reserved, every call argument that
  contains a language-specific tree, which includes any inlined call (`c_str()`, an inline accessor, also inside an
  out-of-line call's argument); the other arguments are evaluated after the reservation, interleaved with the stores
  (`calls_function` in `precompute_arguments`). A firmware that evaluates all arguments first, spilling some, wraps
  each in an inline (`enumName(names, field(dev, 0))`) or reads it into a local first (`unsigned msid =
  m_mappings[i].m_msid;`, mapTracksession); an inline returning a reference leaves the final load
  after the reservation, a value-returning one loads before it (logAllLists). With register arguments only, the
  precomputed one is scheduled ahead of the others: `hbListCopy(dst + i + n, m_data + i, count() - i)` loads the
  count before the destination arithmetic, `m_count - i` after (CHBList::insert).
- A member address (`this + 16`) that GCSE code hoisting (`-Os` without `-fno-gcse`) moves into an `if`/`else` test
  block, where the original recomputes it in each arm, is kept alive by CSE: an inline `c_str()`'s `this` pseudo in
  the first arm gets reused by the following blocks of that arm. A `?:` there whose condition CSE already knows
  (`if (success ? m_28 : m_32)`, `int result = success ? A : B` on a `!success` path) still leaves labels that end
  CSE's block, so the pseudo dies and nothing is hoisted (CBTTaskConnectService::processEvent).
- Early-exit arms (`reason = 1; abort = 1;` and a jump on to the later test) that sit out of line after an earlier
  arm's `bra` (before its literal pool), reached by backward branches, are `break`s out of a loop: loop.c
  (`find_and_verify_loops`) moves a block that ends in a jump out of the loop to the last barrier before the exit.
  3.4 emits no loop for `do { } while (0)` (`expand_start_null_loop`), so it is a real one, `while (!abort) { if
  (!a) { reason = 1; abort = 1; break; } ... break; }`. Its bottom test keeps the loop's start label in use through
  CSE, which ends the CSE path there: member addresses computed before the loop are recomputed inside. `for (;;)`
  and `while (true)` give the same layout, but their dead back jump goes before CSE and the path runs on into the
  loop (CGMmePlaybackImpl::processErrorEvent). A branch to such a block that ends up just out of `bt`/`bf` range
  becomes `bf skip; bra block; <its first insn>` with the copy stolen from the block.
- A member object's address computed into a callee-saved register at the start of a block and used only as the
  `this` of a later call whose reference argument is a call result is `m.f(g())`; a named local (`T x = g();
  m.f(x);`) computes the address at the call. The extra long-lived register can push a hoisted callee address out
  of the callee-saved set, which then is reloaded from the pool at each call (processErrorEvent).
- A halfword table lookup that loads the key once after the first terminator test and `extu.w`s both sides compares
  an `unsigned short` with a `short` cast to `unsigned short`, the key by reference (`(unsigned short)p->uuid !=
  uuid` with a `short` field and `const unsigned short &uuid`, or the field `unsigned short` and the key `const
  short &`). Both sides of one type compare the first entry as halfwords and `extu` in the loop; a key by value is
  loaded before the test.
- Address-taken scalar locals get frame slots in the order of their first address use, not their declaration: a
  lookup helper taking `const int &service` uses `&service` before the call that takes the other locals' addresses.
  A constant passed to a `const int &` parameter is a temporary stored right before the call.
- A `const int &` argument set in two arms, computed in a register and stored to its slot once at the join (before
  other arguments' calls), is a plain local set in the arms and copied into the passed variable after the join
  (`int result = status;`). Passing the arm-assigned variable stores in each arm; a cast or temporary stores late.
- `bra L; mov #1,rN` in one arm, `mov #1,rN` falling into `L`, and `L: bra end; nop` is `flag = true;` written once
  after an inner `if`/`else`, not in each arm (CBTTaskAcceptService::processEvent).
- A call result tested sign-extended with its store to a member in the `bf.s` slot, and member addresses (`this +
  16`) recomputed after it, is `if (!m_x) m_x = f(); if (!m_x) { ... }`: jump threading tests the returned value
  and the join ends CSE. `else if (!m_x && !(m_x = f()))` tests the stored member and keeps the addresses in
  registers (CBTTaskConnectService::taskStart).
- `a == 1 || !b` computed with `movt`/`movt`/`or` and no `extu.b` is an `int` local holding the condition; in the
  `if` itself GCC adds an `extu.b`. Inside the `if`, comparing the whole chain with zero drops it too: `if ((dst ==
  0 || src == 0 || n < 0) != 0)` gives `movt`/`movt`/`or`/`tst`, then the `n` test (hbListCopy).
- An `&&` chain holding a class temporary is evaluated into a flag (`mov #0` in the first test's slot, `mov #1`)
  that is tested after the temp's dtor. With a plain `tst` on the flag it is `int f = a && b && tmp() == c; if (f)`;
  an `if` with the chain or a `bool` local adds `extu.b`.
  If the temp's stack slot is also not reused by locals of the following branches (they start after it), the
  chain is assigned in the condition: `int f; if ((f = tmp() == c && d)) ... else { CHBString s; ... }`; a
  declaration (`int f = ...; if (f)`, `if (int f = ...)`) frees the slot at the end of its statement.
- `x == K && local == L` on two cheap operands becomes `movt`/`movt`/`and`; two `bf` branches are nested `if`s.
  `movt`/`negc`/`and`/`tst; bt` into a `||` chain is `bool f = x == K && y != L; if (!f || ...)`: written inline,
  `!(a && b)` folds to `or` plus `extu.b`, and an `int f` adds an `xor`.
- `call() && (x == K || x == L)` with no `extu.b` after the `movt`/`or`: `int f = 0; if (call()) f = x == K || x == L;
  if (f)`. `x != K && x != L` as `negc`/`negc`/`tst` behind a branch: `if (a) { int f = x != K && x != L; if (f) }`.
- `mov rN,r0; xor #1,r0` for `!flag` on a 1/0 local set by assignments is a `bool` local; an `int` one gives `tst`/`movt`.
  `!boolCall(tmp)` as an SImode `xor` with no `extu.b` before the `tst` (`mov #1,r2; mov r0,r8; jsr dtor; xor
  r2,r8; tst r8,r8`) is `int f; if ((f = boolCall(tmp) ^ 1))`: the `bool` return in r0 counts as zero-extended,
  so only `!` (QImode `xor` plus `extu.b`) needs the extension; `^ 1` straight in the `if` folds to `cmp/eq #1`
  (updateDiscoveredElement, SGBluetoothProcessEvent).
- A reference parameter passed on to a callee taking a reference of the other signedness (`unsigned short` to
  `const short &`) makes a stack temporary; the original passing the pointer straight through used a cast
  `(const short &)x`.
- A second `extern` with a name already declared earlier in the file keeps the first `__asm__` label without a
  warning: a function compiled alone matches and fails in the full file. Grep the source for a name before adding.
- A `void *` parameter with a typed copy (`struct X *req = data;`) allocates differently depending on where the copy
  sits relative to `int ret = 0;`: try it both first and after `ret` (sPhone_AppendEvLineState wants `ret` first,
  sPhone_Write_callDataComposeFunc the copy first). When the original saves a callee-saved register it never uses,
  a `void *` parameter with the copy as the first local reproduces it (sPhone_Write_respDataDecompFunc).
- In buffer-filling loops, a shared `return 4` block placed after the store arm (the store arm branches over it)
  is `else if (n < *len) { store } else return 4;`; `if (n >= *len) return 4;` first puts the block elsewhere
  (Base64_Decode, Utf8_ToIso8859_1, Iso8859_1_ToUtf8). A byte loaded once into r3, sign-extended into the argument
  register for both the `>= 0` test and a call, while the other arm stores the raw r3, is a `char c = *src;` local
  for the test and call and `*dst++ = *src++` for the store (Iso8859_1_ToUtf8).
- C++ virtual call `vf(f())`: GCC loads the vptr into a callee-saved register before calling `f`. The original
  loading it after `f`, into r1, is `T &x = f(); vf(x);` (CBluetoothPresCtrl::setPasskeyResponse). In loops, moving
  a flag store (`found = 1;`) after a call instead of before it can swap which of two locals is spilled.
  A virtual call through `p->m` plus an offset (`add #0x284,r4; mov.l @r4,r1; mov.l @(28,r1)`) is a method of a
  secondary base of `*p`, not a member object (GCC devirtualizes calls on members of known type); the primary base
  must be polymorphic too, or GCC makes the polymorphic one primary at offset 0 (CPAMEngineering).
- A destructor that stores more vptrs than it calls base destructors has bases with secondary bases of their own
  (`XClientBase : CHBClient, CHBListener`): model them as a base's bases, not direct bases, or each gets its own
  D2 call. An implicitly destroyed member whose D1 destroys a group of fields (a struct of an `int` and three
  strings) is a struct member, not loose fields (`~CBluetoothPresCtrl`, D0 and D1 from one definition).
- In a constructor, a member's inline template constructor (`CHBList<T>()`) that the original calls out of line
  is kept out of line by declaring the specialization (`template <> CHBList<T>::CHBList();`) and mapping its C1.
  An instance that ends in `jsr`/`rts` on the default member's constructor where the file's own code would sibcall
  has a base with a non-trivial destructor: the cleanup stays open across the call. `CHBList` gets an empty base with
  an empty user destructor and an out-of-line constructor under `CHBLIST_CTOR_OUT_OF_LINE` (`hb/CHBList.h`), and the
  instances come out as the firmware's with no specialization or `leaf/calls_nosib.cc` copy
  (`CBluetoothPrioListHandler.cc`). A member constructor called without its argument register set (r5 left from the previous call) was declared
  without that parameter: declare a no-argument overload and map its C1 to the same address. `new T(args)`
  sizes come from `sizeof`, so a class only used through pointers needs padding up to the `operator new` size.
- Member accesses addressed from a sub-object (`this + 28` kept in a register, then `@(0x110,rN)`) go through
  inline getters/setters of that member object (`mMainFSM.getDeviceFileId()`); direct member access folds the
  offsets into `this`. A `const int &` getter and a value getter of the same field legitimize the address
  differently (`@(r0,rN)` against `base + 0xfc; @(48,...)`): try both. A 64-bit copy as load-lo/store/load-hi/store
  through one register is two 32-bit assignments; a `long long` or 8-byte struct copy loads both words first.
  `mov.l; xor #1` on a field passed on is `f ^ 1` on an `int` (`$GCC_3_4_4`'s `bool` is one byte). A DImode member store
  whose halves sched2 issues hi-first where the firmware stores lo-first: MEM_EXPR proved the store independent of
  a later load of another member of the same class; with the loaded member in a base class the dependence stays
  (`CGMmeZoneComponent` in `CGMmePlaybackImpl`, processTracksessionChange).
- Struct field bounds (`s->channels`, `s->blocks`) hoisted out of nested loops need stores that loop.c can tell
  apart from them: char loads have alias set 0, so only MEM_EXPR disjointness helps. A store through a pointer
  passed to an inline helper (`*out = v`) keeps every bound reloaded; the same store written as
  `s->arr[i][j] = v` lets them be hoisted (sbc_decode's dequant). Loads of other fields that the original keeps
  inside an unrolled loop body (`s->t[k]` reloaded each subband) likewise point to a store through a pointer
  (`out = &s->sb[blk][i]; *out = a; *out += b;`), and a bound reloaded per pass is the field itself in the `for`
  test rather than a local copy (sbc_encode).
- A counter stored in a field and bumped in a loop (`s->sf[sb] = 0; if (m > 1) do { m >>= 1; s->sf[sb]++; } while
  (m > 1);`) is load_mems' shape: one store of 0 before, the count in a register, one store after. A local `n`
  counted and assigned afterwards gives a different giv and slot layout. A `short` local assigned from a halfword
  field keeps the raw `mov.w` value in its register, an `unsigned short` takes the `extu.w` copy.
- SH LEGITIMIZE_ADDRESS turns `s->arr[0]` at a large offset into a shared base plus displacement (`s + 0x77c`,
  `@(60,rN)`); a `s + 0x7b8` base used once for element 0 is the array taken as a pointer (`int *t = s->t; *t =
  ...`). `*(s->t + 0)`, `(&s->t[0])[0]` and casts all fold to the legitimized form.
- In a big function, frame slots follow pseudo creation order, so a static inline helper's parameter copies and
  locals sit together in the order of its declaration; two pseudos evicted from the same hard register (a raw
  coefficient and its masked value) share one spill slot. Matching the slot map first (per-slot use counts of
  both listings) narrows which helper is wrong.
- `cmp/hs` against 0xc0000000 (a clamp of a negative `int`) is a compare with an `unsigned int` local holding the
  constant: a literal `x < -0x40000000` folds to `cmp/hi bfffffff`, and combine leaves the LTU alone since the
  constant does not fit its 32-bit `const_op` check. `swap.w; exts.w` followed by `extu.w` in each arm (no merged
  shift) is an inline function with one `return` per arm: the return label stays and combine cannot fold the
  extension; crossjumping merges the tails afterwards.
- A frame 4 bytes too big in a large function with an address-taken cursor (`unsigned char **pp` into inline
  helpers) can be a pseudo that loses its register: reading `q = *pp` once at the top of each loop iteration
  instead of dereferencing `*pp` per use gave sbc_decode its 0x11c frame.
- A `min` whose default arm reloads a spilled `unsigned short` from its slot as `mov.w` and zero-extends after the
  join is a ternary of `unsigned short` type (`n = len <= (unsigned short)d ? len : (unsigned short)d;`): the
  COND_EXPR temporary is HImode. `n = len; if (len > d) n = d;` reuses len's SImode register instead.
- An error `default:` whose `ret = 1` store sits after the other cases' code, in another register than an identical
  exit elsewhere (so crossjumping kept it apart), means the success path is written inside its `case` with the
  `default:` after it, not `case 4: break; default: ...; }` followed by the success code.
- A temporary that lands in r0 for `and #7,r0` where ours holds a hoisted `mov #7,rN` is a block-scope local
  instead of a reused function-wide one. Block order of an `if`/`else` follows the condition as written: flip
  `if (n > 8) A; else B;` to `if (n <= 8) B; else A;` when the arms are swapped. `if (x == 4) ...; else if (x == 8)
  ...;` and a two-case `switch` dispatch differently (`bt.s; cmp/eq #8; bf; bra` is the `switch`).
- Operand order of a commutative `a + b` decides which load comes first even when the add itself comes out the same
  (`sb[0] + sb[3]` against `sb[3] + sb[0]`).
- A `mov #0,rN` into a callee-saved register at entry that feeds the zero-initialisation of spilled locals and a
  later `x.len = err` store (while the other path reads `err` from its slot) is a pointer declared `= 0` before
  them and only assigned on the other path: CSE uses it as the register holding 0 (a2dp_resample's `d = 0`).
- A stack-argument pop the firmware emits before the final `return x;` (`add #20,r15` in the delay slot of the
  next call), where ours drops it and lets `mov r14,r15` restore the stack: the call is the body of a `do { } while
  (0)` (a trace macro). `expand_return` clears the pending adjust; the label that ends the statement flushes it
  first. An `if (true)` around the call does the same (CReconnectListHandler::getNextValidElement).
- `while (m_stage == K && !found)` kept as two branches, where ours merges the tests into `movt`/`movt`/`and`:
  `found` is `bool` and so is the return type of the functions that set it. `!found` on a `bool` stays a
  TRUTH_NOT_EXPR, which `fold_truthop` does not merge; on an `int` it is `found == 0` (getNextValidElement).
- A reference temporary stored after the stack-argument reservation and push, with the `operator[]` calls that
  produce its value before them: the value was read into a local first and the parameter is a reference to another
  type (`const CHBString &address = list[i].address; int service = list[i].service; deleteElement(address, service,
  list, index);` with `const unsigned &services`), so the conversion temporary is filled while the arguments are
  loaded. `int(list[i].service)` in the argument stores before the reservation (removeUntrustedDevices).
- Constant stores to sibling fields before a call: a zero in r3 loaded before the store of another constant in r1
  (`mov #3,r1; mov #0,r3; mov.l r1,@(12,r2)`), where ours reuses r1, means a zero store is written first
  (`mCurrentList = 0; mCounter = 3; ...`): the two constants overlap, and sched2 then orders the stores itself.
  In an if-chain whose arms store a shared constant and a per-arm one, a single arm with its two stores written
  the other way round moves the shared constant from r1 to r2 in every arm (deleteAllReconnectTasks,
  nextReconnectStage).
- Stores into a local event struct that the original keeps in source order around loads through a pointer parameter,
  where ours hoists the loads or lets the stores sink: the struct's pointer members have the type of the loaded
  member. After reload a load through a reused argument register has no known base, so only the alias sets keep it
  apart from the frame stores; `void *c, *sep` in the event (the loaded `e->fc` is `void *`) pins them
  (avdt_sepEvent, avdt_connEvent, avdt_sepReset with a `void *` descriptor pointer).
- An address or a known-zero parameter the original recomputes after an if-chain (`mov #0,r1` where ours stores the
  zero parameter, a second `mov.w` of the offset): both arms assign, `if (x == A) v = K1; else if (x == B) v = K2;
  else return 1;`. The join label has two uses during cse1; ifcvt hoists the first assignment above the test only
  afterwards and sched2 moves it above an earlier call into its call-saved register, which looks like an
  initialiser before the call (avctp_open).
- A second `extu.b` of a byte still held in a register, where ours copies the first extension: the first one went
  into a `?:` minimum (MIN_EXPR, see the clamp entry below) and the second use, `i = c->have`, comes after its
  join, where cse has no extension left to reuse (avdt_rxParse).
- `mov #0,r2` in the delay slot of a switch's last compare branch, not ahead of the first compare: `default: done =
  0;` in the switch instead of an initialiser before it.
- A list walk whose empty test reads the head again (`if (c->q.next == &c->q) goto closed; n = c->q.next;`) keeps
  the load's address temporary next to the head address (r2 and r1, loads interleaved); testing a loaded local
  uses r1 for both in turn (avdt_connEvent).
- local-alloc orders a block with exactly three quantities by a hand-written sort that compares quantity numbers
  (birth order) after it has exchanged positions. Born as value, pointer, byte with the pointer's priority highest,
  they stay in birth order and the value takes r1; the pointer only comes first when the last-born outranks it too,
  or with four and more quantities (qsort by priority). A short block whose first value sits in r1 where the
  original has a later pointer temporary there had another local pseudo: the block ran on past where crossjumping
  now joins it. The statement after the if/else arms (`hl = end - p;`) was written at the end of each arm, which
  gives the last block of an arm its extra quantities and compiles to the same merged tail (avdt_chSendFrag).
- A list cursor that sits in r4 although the allocation rank would give it r3 has a hard register preference, not
  a lower rank: global.c tries a pseudo's preferred registers first, the others skip a register a conflicting
  pseudo still prefers (`regs_someone_prefers`), and `expand_preferences` hands preferences on to the pseudo set by
  the insn in which their owner dies. The `.greg` dump lists them (`;; 162 preferences: 4`). Here the base of the
  global (`avdt`, moved into r4 for an earlier call) has to die in the cursor's first load and not in the `&avdt.conns`
  add of the entry test: the head address is computed before the load, by an inline `dl_first(&avdt.conns)` or a
  block-local `h` used for the init only, while the loop test still says `&avdt.conns`. A head local used in the
  test as well stays in a register of its own for the whole loop (avdt_sepAdd).
- A clamp that extends one operand, copies it and subtracts (`extu.b r1,r1; mov r1,r3; sub r2,r3; extu.w r3,r1;
  cmp/hi r1,r9`, then `mov r9,r2` in the branch slot and `mov r3,r2` for the unextended difference) is a `?:`
  minimum that fold turns into MIN_EXPR: `n = (unsigned short)(a - b) < left ? (unsigned short)(a - b) : left;`.
  With `int` temporaries and an `if`, regmove renames the extended operand into the difference and the copy is gone
  (avdt_rxParse, avdt_rxEvent's DISCOVER response loop).
- When a load has to stay behind one store but a spill-slot store has to sink below the same load, the union is on
  the store's side: the callback event's payload pointer is `union { void *p; }` (alias set 0), so every later load
  waits for `ev.p = ...`, while the plain `unsigned short` load of `e->len` is independent of the slot store
  (`send = 0`, its own alias set) and of earlier pointer stores. A union on the loaded field instead fixed one case
  and broke two (avdt_rxEvent). Toggle each read between the member and `*(T *)&member` to see which side needs it.
- A reload register that is off by one in otherwise identical code (`mov.w @(r0,r14),r0` for `r1` when reading a
  spilled local) is reload's round-robin: `allocate_reload_reg` continues from `last_spill_reg` over the function's
  spill registers and skips the ones live in the insn. The statements before it in the block needed one step more or
  fewer; here `n = e->len; c->rp = e->p;` in place of the reverse (the address pseudo and `n` then occupy r6 and r7
  when `e` is reloaded). The order only survives sched2 with the right alias sets, see above. For diagnosis, gdb on
  the unstripped cc1 with breakpoints on `choose_reload_regs` and `set_reload_reg` (regparm: `$eax`, `$edx`) prints
  the sequence per insn.
- A product stored straight to a field (`x->v *= 10;`) is a reload: combine folds the `sts macl` copy into the
  store and reload moves `macl` through a spill register, which advances the round-robin. When the product and a
  later shift-count reload must both land in r1, the product went through a pseudo instead: a block-local
  `int t = x->v * 10; __asm__ ("" : "+r" (t)); x->v = t;` keeps combine off it and emits nothing
  (AC75_UrcSCFG). `-dg` lists every reload with its `reload_reg_rtx`.
- A byte or word zero stored from the low part of a spilled local's slot (`mov.w @(r0,r14),r1; mov.w r1,@r3`) is cse
  looking the constant up in a wider mode and finding a local that holds it (`i = 0`), not a chained assignment.
- Copies of one event struct at several frame offsets, each filled before its own callback call, with the handler's
  arguments copied on entry (`mov r12,r8`, a slot-to-slot copy of a spilled pointer), are the locals and parameters of
  `static inline` handlers inlined into the switch (avdt_rxEvent: command, response, START, SUSPEND, DISCOVER).
- Which copy of an error tail crossjumping keeps inside a switch depends on block order elsewhere: a not-found
  error written out in its case (`if (x == &head) { ...; return 0; }`) moved behind the case's else-arm error, onto
  the copy under the following `case` labels, only once the code after the loop was nested as the original has it
  (`if (e->more == 0) { if (c->state != 1) { ...; return 0; } ... } return 1;`). Fix the function's tail before
  reshaping such a case (avdt_rxConfig).

- HMI helper structs (`-Os`, MMI3GApplication): implicit and in-class constructors, destructors and assignments of
  small structs are inlined, so the ones the firmware calls (one copy per type, `*a = empty; rts`) are declared in
  the class and defined in the source; the split drops the unused C2 copies. `strlen` of a literal called at run
  time means the unit had `-fno-builtin` (add it to the cflags, or GCC ignores the `__asm__` label on the builtin).
- A zero that reload materializes next to its store (`mov #0,r0; add r14,r1; mov.b r0,@r1`, where ours keeps value
  and index in local-alloc registers, `mov.b r1,@(r0,r14)`) was shared by cse with a function-wide `int result = 0;`
  that every exit returns (`return result;` ... `result = 1; return result;`): the pseudo spans the calls and loses
  its register (`loadPrioList`).
  The same `mov #0,r0` for zeroing address-taken locals, followed by a parameter load into r0, came from the
  helper's call-result local written `int r = 0;` ahead of them: cse stores its zero, and the pseudo takes r0
  because its other set is the call's return (a2dp_streamWrite's connect and send cases).
- A spill slot has an alias set of its own, so sched2 hoists any typed load above a spill store; a load the original
  keeps behind one (`mov.l r2,@(r0,r14)` of a spilled flag, then `mov.l @(12,r10),r1`) reads a union member, whose
  alias set is 0.
- An address-taken `char` local takes the first frame slot whatever the declaration order; wrapped in a one-member
  struct it keeps its place among the `int`s (`channelMask`).
- `negc`/`negc`/`tst` on two inequalities without the `and`/`extu.b` of a `bool` conjunction:
  `((int)(a != X) & (int)(a != Y)) != 0 && ...` (`allocateBTHSInstID`).
- A by-value argument's temporary destroyed before the result is assigned (`T r(args); out = r;`), and after it
  when the constructor call is the right-hand side (`out = T(args);`) (`CHBDmsSqlClientFacade::buildSelect`).
- `add #4,r15` right after a five-argument trace call where ours defers the pop to the epilogue: the call sits in
  a run-once loop (`do { trace.info(...); } while (0);`), whose end flushes the pending adjustment.
- `extu.b r5,r5` at entry with the parameter otherwise unused: an `int` parameter forwarded as the first call's
  `unsigned char` argument (`setMute`). A call whose result the firmware drops (`jsr`, no `mov r0,rN`) where the
  sibling arms assign it is a statement without the assignment (`getPriority`).
- `@(16,rN)` from a kept object address next to frame-relative loads of the same object is a single-use reference
  to a member (`const T &o = item.object; if (x == o.service)`); with two uses the reference gets its own register
  (`mov r12,r2; add #4,r2`).
- A stack-passed parameter copied into a frame slot of its own at entry (`mov.l @(40,r14),r1; mov.l r1,@(4,r14)`,
  later reads from that slot), where ours reads the incoming slot, is a C++ reference parameter (`T &x`, used as
  `&x` and `x`): the same code with `T *x` keeps the incoming slot (MMI3GApplication `CMmeApi::getTitleChapter`).
- A temporary's address held in a call-saved register across its constructor call and reused for the copy out of
  it is an inline constructor forwarding to an out-of-line member (`T(a, b) { set(a, b); }`); the inlined `this`
  is a pseudo, where an out-of-line constructor gets the frame address as its argument and the copy recomputes it.
- A pending stack adjustment emitted ahead of plain member stores that follow a varargs call means the stores are
  an inlined member function: entering the inlined body flushes the adjustment.
- The outgoing-argument `add #-4,r15` of a call issued before a call that computes one of its arguments: the inner
  call is an argument, bound to a `const T &` parameter as a temporary (`f(conn, getActiveCluster(&conn), ...)`).
  A condition on such a call is `bool found = f(...) && x != -2; if (found)`: inside the `if` the temporary's
  cleanup materializes the `bool` (`mov #0`/`mov #1`/`extu.b`), and `bool found = f(...); if (found && x != -2)`
  lets the CSE pass after gcse keep an argument address in a call-saved register for the next call (MMI3GApplication
  `CAudioManagementPresCtrl`).
- A virtual call whose vtable load comes before the store of its by-reference argument passes a compound literal
  (`requestRequestConnection((CConn){6})`); a named local or a constructor temporary stores the argument first.
- A `mov #1,rN; tst rN,rN` test that survives optimization is a local set once to a constant (`int ok = 1;`) whose
  pseudo got no hard register: reload puts the constant back at the use. A `bt` over a `bra` to a large block that
  comes after a small one is `if (ok == 0) { small } else { large }` with the large arm out of `bt` range
  (a2dp_sinkInit).
- A loop body that copies its struct pointer into a second call-saved register halfway and uses both from then on is
  a static helper taking the pointer, inlined because it is called once; a `return` in the helper is the jump to the
  loop's increment (a2dp_sinkInit).
- `s->buf.data = f(...)` computes the field's base address before the call when the offset needs a new base; an
  original that adds the base only after the call stores through a local (`p = f(...); s->buf.data = p;`)
  (a2dp_srcInit).
- A loop entry test that takes its zero from another local's register (`mov #0,r12; cmp/hi r12,r7`, the counter
  zeroed in the delay slot after it) starts the counter from that local: `for (unsigned i = index; size > i; i++)`
  with `index = 0` declared first. A field load that goes through a scratch register (`mov.l @(4,r4),r1; mov r1,r3`)
  where the original loads straight into the local is `x = field; x ^= other;` instead of `x = field ^ other`
  (srv-drvflsh `CHBMediaDriveCRC::calcCRC`).
- In a sjlj function the parameters go to frame slots in the prologue. A `const` parameter's store is `/u`
  (unchanging) and has no dependencies, a plain one is ordered against the frame stores after it, so sched2 issues
  it first: argument stores in parameter order or late (`timeout` in the delay slot of `_Unwind_SjLj_Register`, `r4`..`r7` stored in order where ours
  stores `r7` first) are top-level `const` parameters, which do not change the mangled name (srv-drvflsh
  `setActiveSlot`, `setAutoSpindleOffTimeout`, `updateDriveFirmware`). A stack argument copied to a frame slot of
  its own is `const` too, and pointer and `short` parameters can need it as well (`uploadPagesTrackUpdPrgress`:
  `const unsigned char *const data`). This holds in plain C without sjlj: a stack argument the prologue copies into
  a new frame slot (`mov.l @(56,r14),r1; mov.l r1,@(20,r14)`) is `const` in the definition, where a plain one is
  read from its incoming slot at each use and a local copy takes a register (PSSBSSProcess
  DataAccess_BssFBusServiceWrite_SendCall's `const int len`).
- A store that the original reaches by a `bra` from another arm and that reloads `this` where ours reuses the
  register is a statement after the `if`/`else`, common to both paths (srv-drvflsh PhilipsM5
  `updateDriveFirmware`'s `setUpdateProgress(-1)`).
- A clamp that loads the value, compares and overwrites the register with the limit on one path, then stores on both
  (`bf` over a `mov.w` of the limit) is `code = length > code ? code : length;`; `code >= length ? length : code`
  puts the limit in the delay slot and copies after it, `if`, a local or a `min` template differ more
  (srv-drvflsh `getMediaBCAcode`).
- A conditional branch whose delay slot holds an `fcmp` taken from its target (the branch then skips that insn)
  where ours fills it from the fall-through is a build flag, not source: with the default `-ftrapping-math` a float
  compare may trap and reorg does not move it speculatively. srv-drvflsh is built `-fno-trapping-math`
  (`-ffast-math` gives the same binary); a 50% `REG_BR_PROB` already makes reorg try the target first.
- A zero kept in a callee-saved register across calls for two uses where the original reloads it fresh for the
  second, and stores the first use from the register a later local is assigned to (`mov #0,r8`, then `fd` in `r8`):
  the store reads that local before its assignment, `int fd = 0; ... p.cam_timeout = fd; fd = open(...)`
  (srv-drvflsh `CAtaDrvUpd::AtaDiscEject`).
- A value packed from several calls in one callee-saved register (`shll8 r8; or r0,r8` after each) is built one
  statement per call (`state = getA(); state = state << 8 | (getB() & 0xff); ...`); one expression keeps the
  partial result in another register. A constant loaded twice, once for an argument and once for a local, is the call
  before the assignment (`set(0xfb); state = 0xfb;`); the other order copies the local (srv-drvflsh
  `requestAtaDrvLoaderState`).
- A loop test that compares with the register of a variable known to equal the constant there (`cmp/hi r8,r1`,
  `r8` the call result tested `== 1` at the top) where ours loads `mov #1` repeats that test in the condition:
  `while (result == 1 && x < 2)`; the known-true test folds away and cse keeps the equivalence (srv-drvflsh
  `CAtaDrvUpd::initDVDChangerDrive`).
- Zero-initialised locals that spill to the frame, stored from a fresh `mov #0,r1` where ours stores the register of
  another zero-initialised local (`state` in r8): those locals are declared before it, so the postreload copy of the
  zero does not exist yet (sSMS_PhoneSMSReadDetail: `ret`, `result`, `n`, `k`, then `int state = 0`).
- `bf.s` to a shared result test with `mov #0,rN` in the delay slot, and a `mov #0,rN` after a block that reuses rN
  for a pointer local, is `ret = 0;` after the block, not before it: the jump to that assignment gets it as its delay
  slot, and `ret` is dead inside the block (sml_Start's device-info item).
- Two independent stores that sched2 issues in the other order, unchanged by every source order: the type of one
  pointer member decides it (`char *` instead of `void *` for sml_Start's target `x0c`).
- A `mov #0` into a callee-saved register just before an `if`/`else if` chain (often in a delay slot), used only
  by a later arm to store a zero: a variable initialized to 0 before the chain and assigned in the earlier arms
  (`int error = 0;`); cse follows the chain's jumps and takes the later arm's `x = 0` from it (srv-drvflsh
  `CAtaDrvUpd::AtaCmdThread`).
- A sjlj frame 8 bytes larger with two class temporaries in separate slots where ours shares one: the first
  temporary is in an `if` condition (`if (atof(info.getRevisionLevel().c_str()) >= 0.71f)`), which keeps its slot
  through the statement; a `double` local for the value lets the second reuse it. Without `-mieee` a float `>=` is
  the `fcmp/gt` of `<` with the arms swapped (srv-drvflsh `PanaYGFD13290::updateDriveFirmware`).
- A sjlj function's locals that the firmware first stores deep inside the code (not at the top with the others) are
  declared in that block. A non-short-circuit loop test that keeps `xor #1`/`negc`/`and` where ours branches on
  each half uses a truth value of the `bool`: `(ok == false) & (retries != 0)` or `!ok` (`ok ^ 1` branches); the
  same for `(reading > total) & (ok == true)` (srv-drvflsh `executeInitialDriveAction`, `loadFirmwareFile`).
- C++ unit layout under unit-at-a-time (srv-drvflsh, one class per file):
  - A namespace-scope `const` with an initializer and a `static const` data member's definition emit their `.rodata`
    at the top of the unit, before the vtables: where the firmware has the vtables first they go at the end of the
    file, with the member's value in the class (`InquiryInfo::msDefaultDataSize = 0x3a`).
  - Destructor clones come `D0 D1 D2` when a function they all call is defined after the destructor, `D2 D1 D0`
    when before; constructors with such a helper come `C1 C2` each, in reverse definition order. Otherwise `C2`
    comes first unless a call to `C1` was built earlier in the unit (an inline `create()` in the header). A clone goes
    where its first caller pulls it, so one constructor's `C1` and `C2` can sit on both sides of another function.
  - An inline virtual defined in the class is a weak `.gnu.linkonce.t` copy at the end of its unit, and a static
    object array gives the unit `.ctors`/`.dtors` slots: both need their address in the cobjects line. A unit's
    `__tcf_0` can sit at the end of the previous unit's range.
  - An unnamed 2- or 4-byte constant next to a function's strings is a `static const` local of that function used for
    a size or limit. A literal used twice is emitted once, at its first expansion, so the string order fixes the
    order of the branches (success path first, each error in the `else` of its test).
  - `T x = {0x20000, &crc}` stores the constant and `0`, then the address; an all-constant initializer is copied
    from `.rodata`. In a sjlj frame a constant equal to a variable already in memory is loaded from that variable.
  - A call whose `int` result is dropped goes through `r0`; one through `r1` is a `void` function.
  - A library base class's vtable, typeinfo and inline virtuals in a unit that never constructs it (vdev-flexgps's
    adapters, ahead of the unit's own vtables): its destructor is declared in the class and defined `inline` after
    it. That makes the destructor the key method, so every unit that includes the header emits the vtable as
    linkonce; an inline destructor written in the class body emits it only where it is used. Its other virtuals
    can stay plain declarations with asm labels.
  - A base class with a typeinfo in the unit but no vtable (no vptr store from the base constructor) is an empty
    non-polymorphic class; the derived class declares the virtuals itself.
  - Constructors take no asm label (the C1/C2 clones ignore it): bind a library constructor with an `export` line
    under its mangled clone name (`_ZN7Sensors15GpsConfiguratorC2Ei`).
  - The PSP3 3.4.4 emits every vtable, typeinfo and typeinfo name as `.gnu.linkonce.r`, also in the unit that
    defines the key method; units that only see the declaration reference it, so it still lands in the defining
    unit. Keep them with addresses on the cobjects line. Vtables come out in the definition order of their key
    methods, inline virtuals and implicit destructors (linkonce `.text`) in class declaration order (vdev-flexgps
    `GpsUblox.cpp`: 29 message classes declared in `UbxCreator::create`'s case order, `getName` defined in another).
  - Namespace-scope `.data` pointers come out in reverse definition order, their string literals ahead of the
    functions' literals. A string the firmware places with them is an external `const char x[]` defined before
    them (`GpsUBloxConfig.cpp`: `ubxConfigTag`, also what keeps `strcpy(dst, ubxConfigTag)` a call).
  - A unit whose callers come before their callees in the firmware (a non-virtual `poll` ahead of the `sendUbx` it
    calls) was built `-fno-unit-at-a-time`: definition order. Under unit-at-a-time the vtable's functions came out
    first in slot order and callees before callers (vdev-flexgps `GpsConfigurator.cpp`).
  - A static init that is one function (`_GLOBAL__I_*` with the initialisation inlined) and a unit's `static`
    functions after its last member mean unit-at-a-time: `-fno-unit-at-a-time` emits
    `__static_initialization_and_destruction_0` as a function of its own. A unit whose members come in definition
    order and inline nothing across each other matches either way, so only these show it (vdev-flexgps
    `GpsNormalizer`). Its file-static (`static const char *s = f();`) is `.local s; .comm s,4,4`, which gas
    allocates in the object's own `.bss`. A variable the firmware places ahead of an earlier object's `.bss` is
    therefore not in any object of the unit, and making the unit one object does not move it there.
  - A unit-at-a-time unit can be one C object only when every function in it matches: the object's functions come
    out in cgraph order, and top-level asm for a parked one is emitted ahead of all of them.
  - A member the firmware has out of line just ahead of its only caller, which also inlines it (vdev-flexgps
    `handleNav` before `parseUbx`), is a plain member defined before the caller in the same file.
  - A POD member zeroed by DImode store pairs (`r6`/`r5` alternating) ahead of a later member's vptr store is a
    value-initialised member in the mem-initializer list (`m_info()`). `memset` in the body stores after the
    members; a `memset` in the struct's own constructor loses the alignment and calls `memset`.
  - Fields of a call argument loaded before the virtual calls in the same argument list (`f(m->getClass(),
    m->getId(), m->m_data, m->m_len)`, the original loading `m_data`/`m_len` first) are read through inline
    accessors (`m->getData()`, `m->getLength()`): the inlined calls are precomputed with the other calls.
  - Placement `new` into a member buffer without a null test is a class `operator new(size_t, void *)` without
    `throw()`; a D0 that only stores the base vptr (no `operator delete` call) has an empty class `operator delete`.
- A 5-byte copy as `mov.l @r2+` plus `mov.b @r2` between aligned offsets is two scalar fields (an `int` and a
  `char`) copied one by one. A `char[5]` struct assignment calls memcpy instead (PSSBSSProcess
  BssGap_ExecSendHCICommand).
- One callee-saved register holding 0 for every `= 0` store in a function, set before the first call, is a local
  `void *zero = 0;` used in those stores. Plain `= 0` stores rematerialize `mov #0` in each block under `-fno-gcse`
  (PSSBSSProcess BssSppcrd_WT_CB_RemoteFeaturesGet went from 64 to 9 halfwords).
  When only the later `= 0` initializers (and an inlined helper's, past calls) use that register and the register
  is a loop counter further down, the counter is declared `unsigned int i = 0;` between them: cse then takes its
  longer-lived pseudo for the zero (PB_GcfMsgMgr_Event_VCardNewPhoneookEntryCB).
- `cmp/hi` against 5 with `bf.s` to a call placed after a `cmp/eq #6; bt` to an out-of-line store is a
  `switch (k) { case 0 ... 5: call; break; case 6: store; break; }`; `if (k < 6) ... else if (k == 6)` (either
  order) puts the call or the store inline (PB_GcfMsgMgr_Call_DownloadCB).
- A counted loop whose entry check stays separate from the bottom test is written `n > i`; `i < n` merges the
  entry check into the rotated bottom test (PSSBSSProcess, 0x08079000-0x080c7fff range).
- Some cues from the PSSBSSProcess BssGap callbacks:
  - Several fields addressed from one base register (`g+0x2bc`, then `@(24)`, `@(32)`, `add #50`) are a sub-struct.
    Pass `&g->sub` to an inline helper, and pass `const char **` when the original loads the strings just before
    each call (CallRemoteNameSetCB, CallServiceConnectedCB).
  - A field address loaded as a pool constant after the `g == &bssgap` test is written `&bssgap.field`.
  - A stack buffer used only in the inlined Exec part is declared in the inline helper. Passed in as a parameter it
    costs one more copy register.
  - A return of the `ret` register, where ours returns a constant 0, is an `if` around the body instead of an
    early `return`.
  - Two loops whose pointer and counter registers come out swapped use separate index variables (`i`, `j`).
  - `ok = ok && sent;` gives the `negc`/`negc`/`and` pair.
  - Several failures jumping to one `mov #1` just before the final `if (abort)` are `goto fail;`, with `fail:
    abort = 1;` after a `goto out;`.
- fold rewrites `(A || B) || C` into `A || (B | C)` when B and C are comparisons of locals, so a chain over a `char`
  local comes out as `movt`/`or` pairs. One `or` pair followed by separate `cmp/eq; bt` tests compares memory
  (`s[i] == '/'`; the loads are cse'd into one register anyway): only the leading range test and its partner fold
  (MergePlugin_StripNumber).
- A call-address pseudo that takes a higher callee-saved register although a lower one is free over its range (the
  `Unidb_Exec` address in r11 with r8 unused) conflicts with a variable live there: the result went into `ret`
  (`ret = Exec(a); if (ret == 0) ret = Exec(b); if (ret != 0 && err != 0) ...`), not into a bare `||` test, even
  though `ret` is overwritten later (Unidb_CreateSysTables).
- Some cues from the PSSBSSProcess GPhoneSms and GPhonePb request handlers:
  - A `ret = 0` kept in its own callee-saved register from the prologue, used for `= 0` stores, needs a second
    assignment: `if ((ret = f()) != 0)` on a branch that never reads `ret` again. Set only to the constant, `ret` is
    equivalent to 0 and its stores take whatever register CSE knows to hold 0 (GPhoneSms_DeleteAll, GPhoneSms_Write).
  - In a `void` function, tail calls kept as `jsr` while others become sibcalls assign the callee's narrower
    result to an `int` local (`ret = f(p);` with `f` returning `unsigned char`); the widening after the call stops
    the sibcall (GPhonePb_PostInitDone).
  - A stack argument loaded into a callee-saved register in the prologue, used by one call, has two uses in the
    source: the call written in both arms of an `if`/`else` that crossjumping merged. With one use it stays an
    equivalence to its stack slot and is loaded at the call (GPhonePb_SetStorage).
  - A value zero-extended once at the join after several arms (`extu.w r0,r8` after a `mov #0,r0`, an add and a
    call) is an `unsigned short` local assigned in each arm of a static inline and returned (obex_chPump).
- A function that saves every callee-saved register plus `pr`, sets up `r14` and keeps parameters and locals in frame
  slots without any address taken is still plain `-Os -fno-gcse` (PSSBSSProcess itostr, strtoi); write the C first
  before looking for another build mode.
- Two `if`/`else` arms with the same indexed load where the original keeps the load in each arm (the first arm's in its
  `bra` slot) while ours crossjumps it: the operands of one address are swapped in the source (`*(v % 10 + tab)`
  against `tab[-(v % 10)]`), so the RTL of the two loads differs (itostr).
- `cond && valid` in a rotated loop test whose bottom copy keeps `movt`/`and` with the flag register, where ours turns
  the flag into `negc`: the source compares `valid == 1` (strtoi).
- A jump table that reaches past the last real case needs a case at the top whose body is optimised away
  (`case 17: e = 0; break;` on a parameter), like the `case 0:` cue above (btio_chEvent).
- A drain loop entered with the guard's load still in `r4` (`if (q->mq) GetStatus(q->mq, ...)`) whose bottom reloads
  the field and branches back to the one call: the call is written twice, before the loop and at the end of its body
  (`f(); while (st.count > 0) { ...; f(); }`), and crossjumping merges them (BssSppcrd_RespondAllCalls).
- Calls whose address arguments are `base + 4`/`base + 8` from a register holding the start of a member struct,
  where ours adds each field's offset to `inst`: the source takes a pointer to the member (`c = &inst->call`) and
  passes `&c->buf`, `&c->len` (BssPbap_GCF_CB_SetPhoneBook).
- A null-parameter arm that sets the flag with `movt` (`tst r9,r9; bf; movt r10; bra end`) while the flag was
  already 1 is `failed = pv == 0;` in that arm; `failed = 1` is dropped as redundant and the arm crossjumps into
  the shared `mov #1` tail. A callee-saved register zeroed in the prologue for the first `= 0` store and later
  overwritten with the parameter copy is a pointer local declared `= 0` first and assigned the `void *` parameter
  in the `else` (RemoteCtrl_DownloadAbort).
- A loop test kept as `negc`/`and` with a register holding 1 at entry (`mov #1,r2` before the loop, `fail ^ 1` at
  the bottom) is a non-short-circuit `!fail & (p->msg != 0)`: expand computes the flag value before cse knows
  `fail` is 0, and `and` with an immediate needs r0 (BssIrmc_Init).
- A call address loaded after the stores in front of the call (into r1) where ours loads it early into r0 can be
  a callee declared `void`: an unused `int` result still ties r0 to the call (obsrv_pullEntry).
- Registers swapped between a cse'd base (`inst + 0xbc`) and a variable come from `floor_log2(refs) * refs /
  live length` in the `.lreg` dump; the two can sit within a few percent of each other (BssBths_WT_CB_Read).
- A clamp that calls its getter twice, `len = mtu(ch) > len ? len : mtu(ch)`, gives the original's `cmp/hs r0,r1`
  + `bf` when the getter is declared to return `unsigned short`; an `unsigned int` return gives `cmp/hi` + `bt`
  whatever the spelling (obcli_l2Connect, obcli_l2Retry).
- A load the original keeps behind stores into a local struct (a callback pointer or context read after the event
  fields are filled, where ours hoists it) shares their alias set: `void *` event fields with a `void *ctx`, and a
  callback kept as `void *` and cast at the call (btl2p_chEvent, `btl2p_cb`).
- Two address-taken `unsigned short` locals where the original stores the result to the stack and reloads it
  before adding (`mov.w r0,@r8; mov.w @r8,r1`) can be a `volatile unsigned short l[2]` (sdp_attrMark).
- Spilled pseudos get their stack slots in pseudo-number order, so a parameter spilled above a local that is declared
  before it (ret at frame + 32, `p` at + 36) is a local copy `struct X *self = p;` declared between them and used
  for the rest (BssPbap_GCF_CB_PullvCardListing).
- `(found ^ 1) & (c->op == 4)` computed with `xor #1`/`movt`/`and` and tested once needs the comparison in its own
  variable (`lsn = c->op == 4; if ((found ^ 1) & lsn && ...)`); written inline, fold turns it into branches
  (obex_srvConnect).
- A loop test `mov rF,r0; xor #1,r0; cmp/hi; movt; and` is `!fail && i < n` with a `_Bool fail`. fold only makes
  `&&` bitwise when both operands of the right comparison are simple (constants or non-addressable locals): with
  `n` address-taken (`GetNumOfItems(a, &n)`) write `!fail & (i < n)` (Phonebook_GetPhonebook_SysCallResp); with
  `i < 4` the `&&` is enough (ObjectAccess_Open).
- An inlined helper whose `if (!fail)` exits jump straight past the caller's `if (fail)` test (to its error block)
  was written in the caller's body: the inline's return value is a separate pseudo, so jump threading stops at
  the caller's test (ObjectAccess_Open's sObjectAccess_ConsistencyCheck).
- `char buf[64] = ""` emits a 64-byte `""` constant (later `""` initialisers of other sizes share it) and a
  constant `struct` initialiser a block copied with `__movstrSI12_i4`; when these sit inside an asm data block, copy
  them by hand from `extern` names with an offset, `__asm__("d_082717bc+64")` (ObjectAccess_Open).
- A callee-saved register that stands in for a constant (`mov.l r10,@(8,r8)` for `= 1` after a `cmp/eq #1` on
  r10) is cse's canonical register for that constant: of several registers known equal to it, a register
  becomes canonical only if its last use lies beyond the cse path or it was set before the path, so the source
  uses that value again later (VCard_ProcessThread, parked).
- A callee-saved register that the prologue saves but nothing uses (r12) is a local the original kept live across
  the function: `int busy; asm ("" : "=r" (busy));` at the top and `asm volatile ("" : : "r" (busy));` before the
  return, the use inside a statement expression after a call so it does not block scheduling.
- `unsigned int limit = 0x708; if (len > limit)` keeps `cmp/hi` where `len < 0x708` gives `cmp/hs`; reading
  `int err = ctx->error;` into a local fixed scheduling and store placement in the BSS ReadCB functions.
- A run of error tests that all branch to one shared error block can be an `||` chain or separate `else if` arms
  with identical bodies that crossjumping merged; the code is the same, but each arm is one more block on cse's
  path. Downstream this shows as which register cse uses for a known constant: after `if (f(&n) != 1) err; else if
  (n > 1)` the original compared against the call result (r0, known 1 on the taken edge) because `ret = 1` from
  the entry was beyond the path limit, while the `||` form still reached it (`cmp/gt r11`). Sweeping
  `--param max-cse-path-length` shows it; the separate arms matched (sDD_AnalyzeKeyOrg). Splitting the `||` the
  same way also gave `ret` the extra references that put it in the lower callee-saved register
  (sVCardDyn_AnalyzeKeyTel, sVCardDyn_AnalyzeKeyTitle).
- A zero stored to a local through a callee-saved register before a call, with that register zeroed again as a
  loop counter after it (`mov #0,r13; mov.l r13,@(4,r14); jsr`), is the counter set early: `i = 0; param = 0;`
  before the call, then the unchanged `for (i = 0; ...)` (sVCardDyn_AnalyzeKeySound).
- The Harman `*_fromStr` helpers return 1 on failure: an error block on the `cmp/eq #1` fall-through with the
  continuation as the `bf.s` target (the next load in its slot) is `if (X_fromStr(...) == 1) error;`.
- A loop test `cmp/hi; movt r1; and r5,r1; tst r1,r1` with `r5` a 0/1 status is `(len > i) & (ret == 1)`: a bare
  `& ret` folds into a branch on the compare plus `and #1`. A null-argument `||` chain that the original tests with
  one `bt.s` per operand (ours `movt`/`or`) is separate `else if` arms (Collation_Utf8ToUcs4).
- A struct passed by value in r5-r7 whose frame stores come after the first local zero stores (ours stores it
  first) is a `const` parameter (sPrvObjectAccessCore_CheckVersion).
- A byte `x / 256` kept as `add #255` plus `shad` (ours `shlr8`) has its low byte taken as `x % 256`, which keeps
  the signed quotient live (FbusPhonet_Step).
- Frame-resident locals zeroed at the top take the zero from the register of the local declared just before them:
  `mov.l r11,@(4,r14)` and `mov.l r12,@(8,r14)` came from interleaving the declarations (`tel, enc, img, email,
  adr`), where grouping them gave the last zero register for both (DA_Append_VCProperty_ParamList).
- Case labels with identical bodies that crossjumping merged can be separate bodies in the source: each copy adds
  refs to the variables it sets, which moves them up in allocation order (`img` r12, `adr` r13), and consecutive
  labels with separate bodies are compared one by one (`cmp/eq #10`, `cmp/eq #11`) instead of as a range.
- A pointer loaded into r1 and copied to r0 for an indexed byte load (`mov.l @(r0,r11),r1; mov r1,r0; mov.b
  @(r0,r12),r1`) is a pointer-typed local, which regclass takes as the base and gives the index r0's class:
  `filter = parser->keyFilter, filter[key]`; reading the field directly loads into r0 (VCEntryEvent).
- A `mov #1,r0` in a branch delay slot plus another before a join, then `cmp/eq #1,r0`, is a local initialised to
  1 and tested at the end (`int send = 1; ... if (send == 1)`): no pass propagates it across the joins.
- A `bt` from the second test into the error block past its `ret` store returns the initial `ret`: `if (m == 0) ret
  = 1; else if (m->owner == 0) ; else ...`.
- A table field read again after each call (`mov.l @(4,r9),r8` after `strlen`) is a non-`const` extern table;
  with `const`, cse keeps the first load across the calls.
- A list-head test that loads the head's address as one literal (`mov.l =smlc+48,r2; mov.l @r2,r1; cmp/eq r2,r1`)
  where ours loads the base and uses `@(48,rN)` goes through an inline helper, `static int dl_isEmpty(struct dl *h)
  { return h->next == h; }`: the argument is a pseudo set to the constant address (smlc_Finish).
- In an error block that ends a list walk, the zero stores (`*list = 0; *count = 0;`) get their own `mov #0` when
  `e = 0;` comes after them; before them, cse stores `e`'s zero register (sSMS_PhoneReadStorages_respDataDecompFunc).
- Tests of one value whose arms come out in another order than the tests (`tst r0,r0; bt.s A; cmp/eq #1,r0; bt B`
  with the fall-through continuing and A and B placed after it) are a `switch`: its bodies follow the dispatch in
  source order, while `if`/`else if` makes the first arm the fall-through. `switch (r) { case 3: break; case 0: ...;
  break; default: ... }` gave sOA_Ready_Event's `r == 3` exit before the `r == 0` arm, and `case 0:`/`case 1:` the
  loops in DA_PDIParser_PropertyCallback.
- A body shared by two case labels sits at the position of the later label: `case 10: case 34:` written between
  `case 33` and `case 35` (DA_PDIParser_PropertyCallback).
- A base copied into a scratch register for an offset store (`mov r8,r2; add #64,r2; mov.l r1,@(8,r2)`) where ours
  adds to the register itself means the pointer stays live past that block: local-alloc ties the sum to a pseudo
  that dies there. An empty `__asm__ volatile ("" : : "r" (m))` at the end of the enclosing block keeps it live
  (sOA_Ready_Event).
- A run of zero and constant stores into a freshly allocated struct follows source order, with the base split at
  the 64-byte steps GCC picks (`m + 0xbc`, `m + 0xfc`, `m + 0x13c`); a pointer-typed local for a byte array gives
  `add #1`/`add #37` walks over its stores (DataAccess_Init, parked).
- A far-field base (`inst + 0xbc`) the original keeps across branches and calls, where ours rebuilds the address
  after the join (`mov.w #240,r0; @(r0,r11)`), is a pointer to an overlay struct at that offset (`struct { char
  pad[52]; void *resp, *a, *b; } *s = (void *)((char *)inst + 0xbc)`), assigned where the original adds it
  (BssBths__WT_CB_SetSniffModeParams).
- A signed `cmp/ge rB,rA` with `bt` to the `else` arm is `if (a < b)`; `if (b > a)` gives `cmp/gt rA,rB` with `bf`,
  the same branch with the operands kept in source order (dproto_Convert). Two equality tests on the switch value
  that `bt` to their bodies, then a `bra` past them, are a `switch` with those two cases, not an `if`/`else if`
  chain (dsdk_Thread).
- A store of the switch register itself (`mov.b r0,@r1` after `cmp/eq #33,r0`) in a body two cases share is two
  case bodies that store their own constant (`kind = 0x1c;` / `kind = 0x21;`): cse knows the register equals the
  constant on each arm and cross-jumping merges the identical bodies. One shared body that stores `n->cmd` reloads
  the field instead (smlc_ItemCreate). The basic blocks of a decision-tree switch follow the source order of the
  case bodies, not the test order.
- A `switch` that ours lowers to bit tests (`shld`, `tst` against a mask) where the original has a jump table has
  more distinct targets: 3.4 uses bit tests for up to three targets over at least six values, so split one shared
  body (`case 0: case 1:` and `case 9:` with their own `value = s_OK; break;`; crossjump merges them again).
- A `case 0:` written next to `default:` is dropped and the table starts at 1 (`add #-1`). A table from 0 whose entry
  0 is the default target needs `case 0:` with its own body; `case 0: unknown: ...; break; default: goto unknown;`
  gives the same table with one copy of the body, which also lowers the refs of the variables it sets
  (sDataAccess_ProtocolCallback's vendor switch, where per-case copies put `version` above `m` in allocation).
- A field load that sched2 moves up between two stores into another struct (`mov.l @(8,r3),r4` after the first of
  three stores) means the later stores have another alias set: `long` fields where the first is `int`.
- A load from a parameter-derived pointer that stays behind stores into a frame struct (`m->protocol` loaded in the
  `jsr` slot after the `cmd` stores) needs a pointer whose base alias analysis does not know: a local set twice
  (`struct DataAccess *m = 0; ... m = cbParam;`). A pointer copied once from a parameter keeps the argument base,
  which never aliases the frame, and the load is scheduled first.
- Stores through a pointer local (`struct VCardRecv *r = &m->recv; r->f04 = 0; ...`) stay ahead of a following
  `m->opp.flags` read-modify-write; written as `m->recv.f04`, the field references of one object are told apart and
  the flags load moves up.
- A spill slot gets a fresh alias set, so sched2 moves its stores freely; a frame store the original keeps behind a
  store through a pointer is a real stack variable, not a spilled pseudo (VCard_GcfMsgMgr_Call_OpenCB, parked).
- The inlined 0/1 helper's `mov r1,r5; subc r1,r5; add #1,r5` (ours `subc r5,r5`) is local-alloc tying the flag
  pseudo to the argument variable; a use of that variable in the other arm of the following `if` (an empty
  `__asm__ ("" : : "r" (type))` in the error arm) keeps them apart (sDataAccess_ProtocolCallback).
- The same constant store twice on one path (`bf.s L; mov #15,r8` then `mov #15,r8; bra L; mov #1,r11`) is a
  `switch` on the result (`case 1: ... case 7: state = 15; ret = 1; break; default: state = 15;`): an if/else
  chain gets the store hoisted above the test by if-conversion and the copy dropped, a switch keeps both and reorg
  fills the slot from the default block (sPhonebook_DownloadViaSyncML).
- Mode-switch cases that only repeat the default (`case 3: state = 0; break;` up to 5) still give jump-table
  entries at the default code: the table covers 0..5 and `cmp/hi #5` goes to the same block. Listed as
  `case 3: case 4: case 5: default:` they are dropped and the switch becomes a compare tree.
- A spilled pseudo's stack slot gets a fresh alias set, so sched2 moves its store across a field store that the
  original keeps ahead of it (`flags |= 1; ret = 1;` with `ret` at frame + 8 stored first in ours). Declaring the
  field inside a union (`union { unsigned int flags; } u;`) gives its accesses alias set 0, which conflicts with the
  slot and keeps the order (VCard_GcfMsgMgr_Call_OpenCB).
- A `""`-initialised buffer away from frame offset 0 that the original clears as `r4 = buf; mov.b c,@r4; jsr
  memset; add #1,r4` (ours folds `buf + 1` into one offset and stores the byte through `@(r0,r14)`) goes through a
  pointer: `{ char *p = num; p[0] = empty[0]; memset(p + 1, 0, N - 1); }`
  (ObjectAccessCore_Object_CalculateHashcode).
- Initial zero stores split over two registers (a scratch `mov #0,r2` for the first ones, a callee-saved register
  for the rest that later is a loop counter) are an `i = 0;` between them: cse canonicalises the later zero
  registers to the longer-lived `i` (same).
- A call result moved into a callee-saved register just before the next call (`mov r0,r9` after a CRC, where ours
  keeps it in `r2`) is one variable assigned in several arms and across calls (`v = atoi(...); free(...); v =
  crc(v, ...)` and `v = crc(0, ...)` in the other arm) (same).
- Two cases with the same body tested with separate `cmp/eq` (`cmp/eq #103; bt.s L; cmp/eq #104; bt L`) are two
  case labels with their own, identical bodies that crossjumping merged; `case 103: case 104:` becomes a range test
  (`add #-103; cmp/hi`) (obex_clientEvent). Case bodies are laid out in source order, so a byte jump table
  (`mov.b @(r0,r2)`) in the original against a word table in ours means the big case comes last in the source
  (obex_srvChEvent).
- A store of a loaded byte followed by its `extu.b` and compare (`mov.b r1,@(r0,r3); extu.b r1,r1; cmp/eq r2,r1`)
  is `e->f = ev->x; if (e->f == 0x80)`: cse reuses the stored register. A local (`x = ev->x; e->f = x;`) extends
  before the store, and `if (ev->x == 0x80)` reloads it as a signed byte (`cmp/eq #-128`) (obex_srvChEvent).
- `tst r0,r0; bt.s A; mov r0,r7` followed by `cmp/eq; movt r1; neg r1,r1; tst r1,r7; bf B` is
  `if (r && len != x) r = 0; if (!r) A(); else B();` (bt_chL2Event).
- One callee-saved zero register stored to both an out-parameter and a spilled loop counter (`mov #0,r9; mov.w
  r9,@r5; mov.l r9,@(4,r14)`) is a local initialised to 0 and stored (`unsigned short n = 0; *len = n;`), the
  register later being `n` (obapp_srvNext). A `bf` whose delay slot the original fills from the target (`bf.s L;
  mov r3,r0`) and ours does not was `if (id != 0) { switch ... }` around the loop body, not `if (id == 0)
  continue;` (same).
- A fail path that computes the field address before the constant (`mov r12,r1; add #1,r1; mov #1,r2; mov.b
  r2,@r1`, ours loads `#1` first) before a call is an inline helper `{ c->state = 1; release(c); }`; a parameter
  copied into a second callee-saved register at a case entry (`mov r12,r11`) is an inlined helper's parameter too
  (obex_clientEvent).
- A parameter copy and a spill store of a global that sit after the function's first test (`if (ev->data[0] ==
  0xff)`) mean the body is a `static` helper called from that test with those values as arguments (cvc_event).
- `tst rX,rX; subc r1,r1; add #N,r1` (N - T) for a 0/1 flag plus a constant is a block-scope `int ok; if (s == 0)
  ok = 0; else ok = 1; t = N - 1 + ok;`; `s ? N : N - 1`, `N - !s`, `(s != 0) + N - 1` and an if/else into `t` give
  `movt`/`neg` or branches (cvc_event).
- `mov #1,r0; shld r2,r0; tst #mask,r0` after a `cmp/hi` range check is a `switch` with a few `case` labels sharing
  one body; `(1 << (x - k)) & mask` folds into `mask >> (x - k) & 1` (shad/and) instead.
- When the wrong one of two long-lived values is spilled, a derived value in its own variable (`plen = len > 4 ?
  (unsigned short)(len - 5) : 0;` rather than assigning back to `len`) lowers the other's reference count enough to
  flip global allocation (cvc_event).
- An address-taken local gets its frame slot when its address is first taken during expansion, so slot order follows
  the order of the `&x` arguments (and an inlined helper's own address-taken local lands between its caller's),
  not the declaration order.
- A switch whose cases each set up the same call and `bra` to one shared `jsr; tst r0; bt` with its error block is
  `r = f(...); if (r != 0) { ret = 1; error(); } break;` in every case: crossjumping merges the calls and checks.
  A case with other code before its call (`da->count++`) keeps its own `jsr; tst; bf` and an error copy that joins
  the shared one at the error call's address load; an empty case jumps past the check. One `if (r != 0)` after the
  switch instead keeps `r` live across it. The merged copies' reloads still advance the round-robin: with the check
  missing in one case only, the next case's reload registers came out one step behind (DataAccess_VCardParser_
  DeviceData).
- A lone zero store from a callee-saved register set at the start of a run of calls (`mov #0,r10` before the first
  of several `memset`s, `mov.l r10,@(r0,r13)` after the fourth) is cse substituting a local assigned 0 at the start
  (`r = 0;`, the variable reassigned later); `r` declared `= 0` or set elsewhere gives `mov #0,r1` at the store.
- A pointer formed in its own register from a copy of the base (`mov r13,r11; add r12,r11; add #5,r11`) where ours
  adds into the dying index register (`add r13,r12`) is a local computed at the top of the block (`char *dst =
  p->line + len + 1;` before the calls that precede its use).
- `cmp/eq #1,r0; movt r1; and r2,r1; tst r1,r1` with `r2` the raw flag is `mode == 1 && flag == 1`; `mode == 1 &&
  flag` tests `flag != 0` with `negc`, `(mode == 1) & flag` branches twice.
- A `switch` on small codes (9, 10, 44) whose compare tree starts at a different case than ours: GCC 3.4 weights
  the pivot with a character-class cost table when every case value lies in -1..127 and the index type is not an
  enum. An enum cast of the index (`switch ((enum AC75Code)d->req.code)`) gives the plain middle pivot and, the enum
  being unsigned, `cmp/hi` range tests (AC75_Process).
- `mov.w K,r1; mulu.w r1,rI; sts macl` with K not a power of two is an `unsigned short` array index times the element
  size (listing constants are hex: `! 128` is 0x128). `e = &r->pdus[(*n)++];` keeps one raw `mov.w` load for the
  multiply, the `extu.w` compare copy and the `+1` store; `e = &r->pdus[*n]; ++*n;` reloads (Hfp15_Process).
- The Process functions of the phone modules are one template (HandleReq, ReadLines, Poll inlined): a module with
  a second request slot repeats the slot's queue and run blocks with its own map, and the run blocks of a module
  with many slots are written out in HandleReq with one shared `fn` variable: per-slot inline helpers keep the slot
  pointer in a register and `fn` in r3 (SieHfp_Process, AC75_Process).
- A call argument load (`mov.l @(4,rD),r4` for `d->srv`) the original keeps after a store where ours hoists it
  above (sched2 freedom, then the store or the load fills the `jsr`/`bra` slot) is an alias conflict between the
  two; a `-fno-strict-aliasing` build shows whether that is all. Stores to a union member conflict with
  everything (a request's parameters as a union in `struct GPhoneReq`), a pointer field and a pointer local of the
  same type (`void *srv`, `void *ptr`) conflict with each other. Where the original still loads the argument
  before such a store, the store is inside the argument list: `SendData(d->srv, 10, (ptr = text, &ptr), n)`
  (Ecall_Process). A scalar local at a fixed frame offset (`@(20,r14)`) never conflicts with a struct field
  under `-fstrict-aliasing` (`fixed_scalar_and_varying_struct_p`); an array local (`void *ping[1]`) of the
  field's type does (AC75_Process).
- A stack-passed parameter that the prologue copies to a frame slot of its own (`mov.l @(44,r0),r1; mov.l
  r1,@(8,r0)`) where ours reads the incoming slot is `const`: a spilled plain `int` keeps its incoming slot as its
  home (sSMS_Read).
- `char buf[20] = "";` whose `""` is shared with other functions (an asm `d_` label) is `char *f = buf; *f = s[0];
  memset(f + 1, 0, 19);`: indexing `buf` directly computes the address twice. Address-taken scalars (`&id` passed
  on) get their slots after the arrays in order of first `&` use, so their declaration order only sets the order
  of their zero stores. In a do/switch state machine, `state = X;` as the last statement of each case puts the
  constant in the `bra` slot to the loop test (sSMS_Read).
- A nested inline whose frame has one spill slot more than the original, where the inner body reloads its pointer
  parameter but the original uses the enclosing inline's register: declare the parameter `T *const` in both
  helpers. The tree inliner passes a read-only argument that is itself a read-only parameter straight through
  instead of copying it (Phonebook_Init: sPhonebook_SetStorageMatrix inside sPhonebook_CheckDefValues, 0x398 to
  0x394).
- `a->p[0] = a->n = 1;` loads `a->p` before the store to `a->n` (the left side's address is expanded first);
  `a->n = 1; a->p[0] = 1;` loads it into the dying base register after the store. `x[6].f = y[6].f = 0;` likewise
  forms `x`'s offset first. Both shifted the reload rotation of everything after them (Phonebook_Init).
- `n == strlen(s) && memcmp(p, s, n) == 0` passes `n` to memcmp; `strlen(s) == n` lets cse pass the strlen result.
- In a large function with the right frame and code but reload registers rotated in a few far-apart regions, fix
  the first differing region by brute force (all orders of its statements, each pair of stores) and recheck: once
  it matched, Phonebook_Init's later regions, over 1500 instructions on, matched too. A last sched2 swap of a
  constant load and a spill reload went away with the field written next to `int`s typed `long`.
- Several components define their own `PbType_fromStr`-style helpers at different addresses; a prototype copied
  from another file can name the wrong one, which ccmatch passes and only the full build catches. Diff the
  `FUN_`/`s_` symbols of the asm's literal pool against the C file's `__asm__` names.
- A fallthrough-looking switch whose cases enter one chain of stores stepped by `add #1,r0` (`mov.w K,r0` per
  entry, then `mov.b r1,@(r0,r3); add #1,r0; ...`) is every case written out in full without fallthrough (`case 0:
  st[0..6] = 0xff; break; case 1: st[1..6] = 0xff; break; ...`): postreload's move2add turns each case's address
  loads into increments, then crossjumping merges the common tails. A real fallthrough keeps a `mov.w` per store,
  since move2add stops at labels (Psc_Process).
- Switch cases that each keep their own load-and-test of a status byte and share only the code after it use the
  per-case constants directly (`psc_seq3->cmd`, `Psc_RunStep(d, job, psc_seq3)`); a shared `tab = psc_seq3;`
  local makes the case heads identical and crossjumping folds them into one test reached by `bra`. sched2 still
  hoists the table load above the test in most cases (Psc_Process).
- A compare whose taken branch goes straight to the join (`cmp/eq #1,r0; bt.s out` before `cmp/eq #2,r0`) is an
  empty `else if (x == 1) ;` arm: nothing removes the test (Psc_Process).
- A single-bit test above the `tst #imm` range kept as `mov.w #0x100,r1; tst r1,r2` (ours `shlr8; and #1; tst`)
  tests against a local mask: `unsigned int bit = 0x100; if (flags & bit)`. With the literal, fold turns every
  spelling (`!= 0`, `== 0x100`, `!!`, `?:`, shifts) into the shift-and form (VCardDyn_GcfMsgMgr_Call_OpenCB).
- `char flag[8] = ""` loads the first byte from a `""` literal and memsets the other 7. When that literal is a
  shared asm label (`d_082a6560`, so no `.rodata=` placement), write it out: declare the array, then
  `flag[0] = empty[0]; memset(&flag[1], 0, 7);` as the first statements, with the other initialisers moved after
  them (sSMS_GetDeviceID).
- `x - 1 < 2` computed into a copy (`mov r11,r1; add #-1,r1`) where ours adds in place: `x` stays live past the
  test in the original. An empty `__asm__ volatile ("" : : "r" (x))` as the first statement of the guarded block
  gives the copy (sSMS_GetDeviceID).
- An inline's pointer parameter set from `&local` with an offset no `add` takes (`mov.w 0x2e8,r1; add r14,r1;
  mov r1,r10`, where the original builds it in r10) is purge_addressof's force_operand temp. regmove only merges it
  into the parameter when the temp dies at the copy, and cse2 keeps later uses (`*handler = 0`) on the temp when
  the parameter's last use in the insn stream comes earlier (loop moved the loop's `break` block ahead). A later
  use of the parameter in the stream, e.g. an empty asm use right after the store, makes cse2 pick the parameter
  (Psc_Process, parked).
- `mov.b @rX,r0; not r0,r0; and #1,r0; tst r0,r0` is `if (~x & 1) { ... }`; `(x & 1) == 0` gives `tst #1,r0`.
  Exits through a shared `mov rR,r0` block before the epilogue are `goto out;` to an `out: return ret;` label, exits
  with their own `bra epilogue; mov rR,r0` are `return ret;` statements, and a `mov #2,rR` block in front of the
  shared one that several tests and switch cases branch to is a `busy: ret = 2;` label falling into `out:`
  (bt_secStep). Tests on a byte reached through a reloaded pointer (`op->lnk->f` after a char store) are written
  through the pointer field each time, not through a local.
  In such a function each exit code is either preset (`ret = 22; if (c) goto out;`) or set in the failing block
  (`if (c) { ret = 19; goto out; }`). Both can give the same `bt.s; mov #K,rR`, but the choice moves cse's constants
  and the register ranks of `ret` and the parameters, so sweep every subset of the sites (bt_hciCmdSubmit,
  bt_scanInquiry). A result constant in the delay slot of the call before the last one (`jsr @insertTail; mov
  #2,r8; jsr @kick`) is `ret = 2;` written after the last call.
- Driver Create functions are one template: list the call sequence (literal loads, `mov #imm` arguments and
  `jsr`) and diff it against the converted Create with the highest opcode-sequence similarity; inserted,
  removed and unchecked init calls, error codes and struct offsets are all that changes (Iphone_Create,
  AppleIphone_Create from Hfp10_Create).
- A constant store the original repeats in an arm although the variable already holds that value (`ret = 1;` before
  the tests and again in two error arms) is dropped by cse; `__asm__ ("" : "+r" (ret));` before each repeated store
  makes the value unknown and keeps the store (DataAccess_DeviceData_VCExportEvent).
- A global's address that sched2 puts ahead of a field load the original issues first (`mov.l @(r0,r8),r1` before
  the `&obex_info` pool load) is loaded later through a hidden pointer: `{ struct obex_info *i = &obex_info;
  __asm__ ("" : "+r" (i)); i->f4 = o->ch.f4; i->f0 = o->ch.fa; }` (obex_notify).
- An `extu.b` of an `unsigned char` parameter that is only stored as a byte, which the original keeps and ours
  drops: an empty `__asm__ volatile ("" : : "r" (op))` after the store needs the extended value (obex_chSendFinal).
- A switch result built in a scratch register and copied to both a callee-saved register and the call argument
  (`mov r3,r8; mov r3,r5`, ours `mov r8,r5`) is a result variable plus a copy for the later tests (`reason = r;
  SetParam5(srv, r);`) with an empty asm use of `r` after the call: cse2 keeps an argument on the variable whose last
  use comes later (AC75_UrcCeer).
- Of two pseudos holding the same pointer (a `void *p` parameter and `struct smlt *t = p`), cse makes the copy the
  canonical one only on a path that ends before the copy's last use. An arm that still uses the incoming register
  (`add r4,r1` next to the callee-saved copy) is the last one in the function with its exits written apart, `if
  (t->pending == 1) { ...; return 2; } return 2;`, so that both of its paths run to the end; `if (t->pending != 1)
  return 2; ...` ends one path early and that path gets the copy (smlt_Flush).
- A parameter copied to a scratch register before its entry null test and used from there (`mov r4,r3; tst r3,r3`),
  while the other parameter's callee-saved copy comes after the test: the other parameter has a block-local copy
  after the test that the rest uses (`if (e == 0 || h == 0) return; { struct dproto_h *c = h; switch (e->type)
  ...`). Brute-forcing which of the copies each case reads through finds it (dproto_Event).
- For a sched2 order that no statement order reaches, compile with `-da -fsched-verbose=5` and read the block's
  dependence table in the `.sched2` dump (insn, priority, dependents): the order is priority first, then insn order,
  and the memory dependences behind the priorities come from the fields' alias sets, so field types move it.
  - A `char` load or store (alias set 0) depends on every store before it. A store the original schedules late
    although ours has it ahead of a byte load means the byte is not a character type: `_Bool` or a packed enum
    (BssGap_ExecSendHCICommand, the `hciLen` byte after the opcode).
  - A store through an indexed address (`mov.l r10,@(r0,r9)`, a field offset over the displacement range) has lost
    its field reference in combine and is ordered against the other stores by alias set alone: after the stores of
    its own type, free of the others. `long handle; long pos;` next to `int state` gives the original's order where
    all-`int` fields do not (sRemoteCtrl_CallClose).
  - Register-argument loads through a pointer parameter (`mov.l @(4,r9),r4`) that the original schedules ahead of
    the stack-argument stores of the same call, ours after them: the stores to `@r15` may alias the parameter's
    memory. A local copy of the parameter used for every access (`struct D *d = dd;`) gives the original's order;
    assigning it after the declarations does not (GPhoneDtmf_Step).
- A default `0` the original reloads from another variable's frame slot (`mov.l @(8,r14),r1` where ours has
  `mov #0`): a store or copy whose value cse replaced with the spilled pseudo known to hold zero. Put the zero arm
  last (`if (n) lvl = n / 20 + 1; else lvl = info->valid;` after `info->valid = 0`), not as a default before the
  test (GPhoneCbc_Parse).
- An address-taken local's `= 0` stored from its own `mov #0` in the prologue, and one zero register for the
  constant arguments of the calls in every arm of the following `if` chain, set in the first test's delay slot:
  `__asm__ ("" : : "m" (clip));` after the declaration keeps the store's zero apart, and a `z = 0;` assigned right
  before the test and passed for the constants gives the shared register (Iphone_UrcClip).
- A spilled flag's `= 0` and a pointer local's `= 0` stored from one callee-saved zero that later holds another
  variable: initialise that variable to 0 and assign the others from it (`int service = 0; ... lines = (void
  *)service; held = service;`) before the call that sets it (Mot_Poll, 1 halfword left).
- A product the original recomputes after an early-return test (`m * 0x760` after `if (q->next == q) return 12;`,
  three more multiplications further down) and a base register reloaded from the callee-saved copy instead of the
  argument register: the TU takes `-fno-cse-skip-blocks`. Run `-fno-cse-skip-blocks`, `-fno-cse-follow-jumps` and
  both over every unmatched draft before touching the C: bt_chSendMsc went 129 to 44 and bt_chSendRls 136 to 18
  halfwords with it alone (single flags, then pairs and triples of the `-fno-*` optimisation flags, are one script).
- `c->f78 = t->buf[0] = x;` stores `c->f78` first; the original's `t->buf[0] = x; c->f78 = x;` as two statements stores
  the buffer byte first and re-evaluates `x` (bt_chSendMsc). A pointer to a later byte taken before a conditional
  (`b = t->buf + 3; ... *b = v;`) puts the `mov.l @(8,rN),r1; add #3,r1` ahead of the test (bt_chSendRls).
- A length that is 1 or 8 depending on a pointer and lives across a call in the 8 arm needs `len = 1; if (p) { len =
  8; ...call... }`: assigning 8 at the end of the block lets the compiler keep it in a scratch register.
- `mov.l sym,r1; mov.w K,r2; add r1,r2; @r2` for a base plus a constant too large for `add #` (bt_regAuthOn/Off,
  `&bt_glob + 0x20d8`) is `g = &bt_glob; __asm__ volatile ("" : "+r" (g));` and a `(char *)g + 0x20d8` pointer. The
  literal and the constant swap registers unless `g` is still live afterwards: `__asm__ volatile ("" : : "r" (g));`
  after the pointer is built fixes it. Inside the `else` of `if (hciState > 1) ret = 22; else {...}` with `ret`
  assigned in every arm and the result returned once, `ret` lands in r0 without a tail call.
- `clrt; movt` for a stored zero is an unsigned comparison against a zero that cse only learns late: `unsigned z;
  ...; z = 0; l->reg = (void *)((unsigned)l < z);` (bt_scoLnkDown). A flush argument the original reloads after
  intervening stores is a `volatile` read: `bt_aclFlushHandle(*(volatile unsigned short *)&s->handle);`.
- A copy of a parameter in its own register inside a loop (`mov r11,r9` where r9 then holds `m` for the call and the
  multiply) is a `static __inline__` helper taking `m`; the pointer register order then follows from an unused
  `struct bt_mux *p = &bt_glob.mux[m];` at the top, which changes the allocator's priorities without emitting code
  (bt_muxFree).
- A `static __inline__` helper called from another inline with the caller's own parameters, where the original
  keeps them in the caller's register or spill slot and ours gives them extra frame slots: declare the parameters
  `T *const` in both helpers. The tree inliner then substitutes a readonly argument directly instead of copying it
  into a new variable (MediaCtrl_Init: 16 bytes of frame).
- A value read once into a register that cse would replace by the argument register (`mov.l @r4,r3` where the
  original loads through the callee-saved copy `@r10`): load it into the local before the loop and use the local
  (bt_scoConnect, 10 halfwords left).

### QNX GCC 2.95 `-O1` (QNX MME code: mme-becker, iofs-pfs)

- A constant test 2.95 keeps (`mov #-1,r1; cmp/pz r1` ahead of a call) is an `int` local initialised to `-1` at the
  top of the function and tested in a later block, with the call's argument computed inside the `if` (6.3.2 libc
  `_band_rlse`).
- 2.95 weights each register reference by the loop depth of its loop notes, so a `for`/`while` around a few
  locals raises their global-alloc priority; an inner loop written as `label: ... if (--n != 0) goto label;` has no
  notes and leaves the outer loop's variables ahead (Gracenote `mp_exptmod`). A function address that cse shares
  across two calls but that loses global alloc is reloaded into `r1` before each call, while one that wins stays in
  a call-saved register: which call address is reloaded follows the same priorities.
  To slot one pseudo between two others, compute `floor_log2(refs) * refs / live_length` from the `.lreg` dump
  (`-dl`) and weight a few statements: each nested `do { } while (0)` adds one to the weight, so two around
  `old = err & ~mask; new = old | (flags & mask);` gave `new` the priority between `err` and `hdl` with
  unchanged code (qdb_parameters); three around the two early `return` tests of `i` gave it the register over `k`
  (io-media-nvidia `ev_graph_remove`). Try every range of top-level statements and depths 1-3 by script: one level
  or a wider range lifted it past the first or moved local-alloc's choices.
- fold rewrites `x < C` and `x >= C` against a positive constant as `x <= C-1` and `x > C-1`, and merges `x > 3 ||
  x < 2` into an unsigned range test, so an `if` never compiles to `cmp/ge` against an immediate. `mov #3; cmp/gt;
  bt out; mov #2; cmp/ge; bt body` is the case-range node of a `switch` (`case 2: case 3: break; default: return;`,
  Gracenote `tea128`).
- loop.c moves a `return` inside a loop out of the loop, after the last barrier before the return label (behind a
  later `return 48`), and jump2 then merges the other copies of that return into the moved one. When the original
  keeps the shared block inline after the loop, the loop's exits were `goto fail;` to a label on that later `return`
  (mpega_scan_frames).
- A loop whose back edge lands on the `sub` that set up its counter, with no decrement in the body, ends with `n -=
  got;`: crossjumping merges that decrement into the setup `n = a - b`. The read count is then a block-local `int
  got;` in the loop; reusing an outer local changes the whole function's allocation. `if (x % y) x += y - x % y;`
  shares one `__sdivsi3_i4` and keeps `x` in the call-clobbered register, where `x / y * y != x` forms swap the
  operands; `if ((flags & 2) || (rc = f()) != 0)` keeps the skipped call's branch on the `rc != 0` path, which an
  `rc = 0; if (!(flags & 2)) rc = f(); if (rc != 0)` threads to the `rc == 0` exit (mpega_parser_start).
- A four-character code assembled at run time (a pool word such as `0x4e550000` or-ed with `mov #77; shll8`, or
  `0x42000000 | 79 << 16 | 79 << 8 | 76`) is a macro over a string literal, `((s)[0] << 24 | (s)[1] << 16 |
  (s)[2] << 8 | (s)[3])`: the string indexes expand to separate constants that are combined in RTL, not folded.
  cse keeps the shared prefix (`NUM\0`) as a pseudo and builds `NUM4`/`NUM8` from it, so a slot holding `NUM\0`
  that is or-ed with `'8'` and stored back is that intermediate, not a variable (wma9_meta_build).
- Identical exit blocks in two places (lock, store, unlock, `return 4`) that come out as two copies differing only
  in which scratch register holds the callee address are not merged by crossjumping. If the original has one copy,
  the source jumps to it: its position shows which site holds the code and which has the `goto`
  (stream_reader_next_buffer).
- In a frame too large for `@(disp,r14)`, struct array elements stored one after another with a fresh base each
  (`mov.w off,r0; mov r14,rN; add r0,rN`, the first field through `@(r0,r14)`) come from a `static __inline__`
  setter taking `&a[k]`. Plain `a[k].f = v` lets reload split the offsets and share one base per 64 bytes
  (`@(24,rN)`, `@(48,rN)`), and a local pointer or a `do {} while (0)` macro lets cse relate every base to the
  array address (dvdifo_update_dvdv_title, -O1).

- io-media-nvidia's io-media core (attribute nodes, object registry, ctrlpnt/graph registration) is also 2.95 `-O1`,
  with a frame pointer: `n = i + 4 + (i >> 2)` shifts first and copies `i` last; `i + (i >> 2) + 4` and the other
  groupings copy `i` first (mm_object_create). A parameter copied to a second register at entry, with a loop
  addressing through the copy, is a second local `d = m` that the loop uses (module_destroy). A stack argument loaded
  into a call-saved register at entry, in a function with no loop, is a local copy `struct dev_ops *f = ops;`; a
  pointer copied to a second register before a test is a second local `in = p` read only there; `n = size;
  msg->ret_val = r;` order swaps which of two long-lived values gets r8 (graph_devctl_get). An early `if (bad) return
  22;` puts the 22 after the body; `if (ok) { ...; return r; } return 22;` puts it first. An `unsigned char` whose
  test (`and #imm` on r0, `exts.b` for a sign test) reads the value from before the `extu.b` copy is an assignment in
  the condition, `if ((b = *++s ^ 0x80) & 0xc0)` or `if ((signed char)(b = *s) >= 0)`, and a `do { } while (--n)`
  reusing a dead parameter gives a bare `dt` loop (utf8_codec). A global's base computed as `mov r9,r2; add #-4,r2`
  from a member address already in a register needs a symbolic address: CSE's related-value lookup works on `symbol +
  offset` only, so a global with no label of its own is `(nearest_label + off)`, not an absolute-address cast
  (read_blocks). A parameter or loaded pointer that is tested in a scratch register and only copied to a call-saved
  one inside the `if` (`mov r6,r8` after the test) is a second local assigned there, the usual resmgr `rd = (struct
  own_ocb *)ocb;` or `a = t;`; with an early `return` the test variable and the used one also need separate names
  (read_ocb). A store through `@(0,rN)` instead of `@rN` is a field at offset 64 or more with `rN = base + 64` split
  off by address legitimizing: the struct starts 64 bytes below the loaded address (mm_options, the globals at
  `0x08380904`). A call whose stack-buffer argument (`mov r14,r6`) is set before the stack argument is stored passes
  an array, `unsigned char b[1]`: a scalar's `&b` is set after the stack store. A struct copy through
  `__movstr_i4_even` with `r6 = n` copies `8 * (n + 1)` bytes, so the struct can span fields used on their own
  (mediafs_dev). Two calls to one function under `a || b` share the callee address in a call-saved register; the
  original reloading it is `if (a) x; else if (b) x;` (mediafs_dev_probe). A frame struct passed by address and then
  read at `@(r0,r14)` with a big index, where ours keeps `&st` in a register and reads `@(44,r8)`, needs the field
  read through a `volatile` pointer cast to stop CSE relating it to `&st` (mediafs_dev_open). Three zero stores from
  two registers (`mov #0,r1; mov #0,r2`, then `r1 @0, r2 @4, r1 @8`) are a compound-literal struct assignment, `*b =
  (struct mbuf){ 0, 0, 0 };`: the first two words go as one DImode store (mediafs_buf). `max - (len + 1)` folds to
  `max - 1 - len` (`add #-1; sub`); the original's `add #1` then `sub` is a local, `need = len + 1; if (max - need >=
  i)` (xml_unescape). A per-iteration VLA (`char mb[_Mbcurmax]` inside the loop, sp saved and restored around each
  pass) comes out as is. A loop with its exit test both above and at the bottom, where our `while (n)` gives a `bra`
  to a single bottom test, is `if (n) do { ... } while (n);` (xml_escape); one register holding two values in turn (a
  call's result, then a length) is one variable reused for both. An outer loop whose two hot values (a parameter and a
  length) swap registers whatever the types or declaration order is a backward `goto again;`, not `for (;;)`: no loop
  notes, no loop-depth weight (xml_path, xml_value). A loop with no hoisted invariants and its exit block placed after
  the back jump is `for (;;) { ... if (ok) goto done; ... } done:`; `break` gets it rotated (xml_find). An error block
  placed in the middle of the function, after a barrier and before code that runs later, is an `if (0) { bad: ...;
  return -1; }` that a loop above reaches with `goto bad` (mmf_init).
- A string constant loaded twice straight into argument registers (`mov.l K,r5` for one call, `mov.l K,r7` for a
  later one), where a macro or plain code CSEs it into a callee-saved register, is a `static __inline__` helper
  taking it as a parameter: integrate.c substitutes the constant into each use (mmf_resources `req_attr`). An
  error block ending in `return` that loop.c (`find_and_verify_loops`) moves out in front of the loop stays put
  when there is no barrier outside the loop to move it to: `if (n) { loop } return 0;` rather than an early
  `if (n == 0) return 0;`.
- Harman's 2.95 `-O2 -fno-delayed-branch -fomit-frame-pointer` (inic-flasher, libi2c-hbfpga): a loop starting with
  `if (call() != EOK) { ...; break; }` and its back jump to that call at the bottom is `while (1)`; `for (;;)` and
  `do { } while (1)` get it rotated (a `bra` to a bottom copy of the test). Walking a zero-terminated table with a
  pointer copy reloaded per loop (`mov r9,r8` before each) is `for (i = 0; t[i]; i++)`, not `for (p = t; *p; p++)`.
  `(unsigned)(sig - 10) <= 1` is `sig == SIGSEGV || sig == SIGBUS` in an `if` chain; a `switch` gives two compares.
  A format string loaded after a nested call (`jsr strerror; mov.l fmt,r4`) where ours keeps it in a call-saved
  register is register pressure, not source order: fix the allocation elsewhere first.
- Fourcc constants built at run time from `mov #'T'` registers (`0x54000000 | r9 << 16 | 0x3254`) are a
  string-indexed macro, `#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])` on `"TX2T"`: 2.95
  doesn't fold string-literal indexing at tree level, and CSE rebuilds the pieces (mm_text_int). A digit test whose
  `c - '0'` is reused by the `v * 10 + ...` is a local, `d = p[i] - '0'; if (d >= 0 && d <= 9) v = v * 10 + d;`.
  Byte loads repeated with dead results (`mov.b @r3,r3` nothing reads) are a `volatile` pointer. An unused stack
  frame (`add #-8,r15`, no stack references) is an unused local array.
- A compare chain that reloads each constant from the pool (`mov.l NUM4; cmp/eq; bt; mov.l NUM8`) where ours turns
  the next one into `add #4,r1` is separate `else if (x == C) body;` arms with the same body, which cross-jumping
  merges, rather than `x == C1 || x == C2` (mm_value_convert). A compare that loads the constant before the
  variable (`mov.l K,r2; mov.l @(8,r14),r1; cmp/eq r2,r1`) has a constant the tree folder can't see, such as
  `FCC("NUM2")`: with a plain integer, fold puts the constant second and it is loaded last (mm_file_meta).
- An `if`/`else if` chain storing fourcc constants that the original keeps as branches with cross-jumped stores,
  where ours becomes `x = C1; if (...) x += C2 - C1` (jump.c's store-flag/`if`-conversion), uses `FCC("M2AP")`:
  the string reads are no constants until cse, so the first jump pass leaves the arms alone. The same constant
  stored at several sites as `FCC(...)` is cse'd into one pseudo per extended basic block that reload spills and
  reloads, where a literal is rematerialised at each site (mpega_parse_frames, mpega_parse_id3v1).
- Entry zero stores to spilled locals where some come from a temporary (`mov #0,r1`) and others from a
  call-saved counter's zero (`mov #0,r8; mov.l r8,@(44,r14)`): write the inits as statements, ordered so that the
  stores from the counter's register come after `i = 0;`. Each store's constant goes through a pseudo, and cse
  replaces it with the canonical register of the zero's class, which becomes the longer-lived i once i is set.
  Keep the declarations in place: they fix the slot order (wav_parser_process, mpega_parser_process).
- `switch` cases whose tests stay apart but jump into one shared body each have a full copy of that body, which
  cross-jumping merges; `goto` into one body leaves the tests merged too. A constant loaded again for the
  `switch` tree (`mov #2,r1` before `cmp/gt`) after an earlier `x > 2` test is `if (x <= 2) return r;` ahead of
  the `switch`, not an enclosing `if (x > 2) { switch ... }` (mmf_play_state).
- Error handling written as `do { ... break; ... } while (0)` or `for (;;) { ... break; }` doubles the reference
  weight of every pseudo used inside (loop depth), so a register permutation where a parameter loses to a short-lived
  local can be that wrapper (mss_ipod_directed_pass1). A real `for (;;)` also shows as loop-invariant addresses hoisted
  before a `bra` to the bottom, where expand_end_loop rotated the code up to the first `break` (mss_ipod_pass).
  A `for (;;)` whose only exits are `return`s gets the loop-depth weight but no hoisted invariants and no rotation
  (browse_getpath).
- A run of calls whose failures all jump straight to the exit, but where each call recomputes a local's address
  (`mov r14,r4`) instead of reusing a copy CSE made earlier (`mov r8,r4`), is a `do { hr = (x); if (hr != 0) goto
  out; } while (0)` macro per call: the first CSE pass runs before loop.c and stops at each `NOTE_INSN_LOOP_END`
  (cse.c `cse_end_of_basic_block`). Plain `if (hr) goto out` or `return hr` keeps the copy (unless that is what the
  firmware does, as in MtpObjectInfo_FillFrom). `if (hr == 0) hr = ...` chains get the registers right but branch to
  the next test: jump.c `thread_jumps` sees the second `tst` set T and never threads on SH (iofs-pfs parsers).
- A shared `return -1` tail after the error logs, with the success `return 0` inside, comes from
  `if (p == NULL) log; else { ...; if (ok) return 0; log; cleanup; } return -1;` (browse_setup_skip_file).
- Two logging calls that the original cross-jumps (shared `mov #2,r7; jsr`) but ours keeps apart need the success
  arm to end in its own `return 0;` with the fallback after the `if`, not an if/else (conf_get_int_from_element_attr).
  A second `return rc;` (e.g. in an early `errno = EINVAL` branch) adds a reference that lets `rc` outrank a
  parameter for the earlier callee-saved register (conf_get_str_from_element_attr).
- jump2 cross-jumping walks jumps in insn order and redirects the earlier matching tail into the later one, so a
  failure log the original keeps while a later one jumps into it is written out in full with its own `return`,
  not a `goto fail`: `goto` to a shared label, if/else chains and `do { } while (0)` all merge the other way
  (io-media-nvidia dcmd lookup, mmf_add_queue).
- A loop with its exit test copied above it and invariants hoisted between, where `while` keeps one bottom test
  behind a `bra`, is a hand-rotated `if (a && b) do { ...; if (!a') break; } while (b');` with each part of the
  test where the original evaluates it; duplicate_loop_exit_test refuses a test containing `||` (xml_is_name).
- A constant-address struct whose address the original loads once into a call-saved register (and reads
  `@(r0,r8)` from) is a `srv = &server` local used by the calls in between, with later calls given `&server`
  directly (io-media-nvidia main).
- Two long-lived values swapping call-saved registers are a global-alloc priority tie (`-dl` lists refs and live
  length; priority is `floor_log2(refs) * refs / live`). An early `if (!ok) return r;` instead of wrapping the body
  in `if (ok)` adds a reference to `r` that can flip it, with the tested pointer in its own local copied to the
  long-lived one after the test (io_unblock).
- A single-bit `|=` whose bit is shifted in a call-saved register and whose target word is loaded first is
  `x |= (y & 4) ? 1 : 0;`; `(y >> 2) & 1` and `(y & 4) >> 2` shift in r0 after the load (mediafs info poll).
- A register swap that no source change fixes can be a per-object flag: sweep the single `-f` options on the
  parked source first. An io-media-nvidia HTTP URL parser matched at 2.95 `-O2 -fno-force-mem` in its own object.
- Error exits that branch straight to a shared `mov rN,r0` before the epilogue are `goto out;` with `out: return
  r;`; a `return r;` in each sets r0 first, and loop.c moves those blocks out of the loop behind the next barrier
  (graph devctl metadata set). Spill slots are assigned in pseudo order, so the declaration order of the spilled
  locals fixes their frame offsets. A frame store as `add #64` then `@(24,rN)` is a field at offset 88 of a frame
  struct; a separate array at that offset gets its address in a register instead.
- Two `int` parameters that land in an adjacent call-saved pair and are only passed on together can be one `long
  long`: a DImode pseudo counts double in the allocation priority, which can move it ahead of another `long long`
  (io-media-nvidia stream reader seek). A `long long` result the original keeps in the argument registers
  (`r5:r6` copied to `r0:r1` at the end) is assigned back to the `long long` parameter (`off = lseek(...); return
  off;`), not to a new local (tmpfile streamer seek).
- A `long long n = 2;` on the stack stored high word first from constants loaded low first is a `union { long long
  v; int w[2]; }` with `w[0]` set before `w[1]`, under strict aliasing (io-media-nvidia file stream rd_u16).
- `tst r0,r0; movt r7; tst r7,r7; movt r4` after a call is a `bool`-returning callee passed through an inline
  `set(bool v) { flag = v ? 1 : 0; }`; an `int` return or a plain `flag = v` gives `mov #-1; negc` (vplay attr).
- A C2 ctor that loads its vptr into a scratch register early and stores it last, just before a call, has a real
  vptr (`virtual` member, `.set _ZTV<class>, <vptr> - 8`), not a `vt` field. Zeros in three registers for three
  adjacent words are an `int` and a `long long`; `@(0,rN)` stores off `this + big offset` are member stores in the
  outer ctor's body, as an inlined member ctor addresses `@rN` (h264 DPB C2/C1).
- An argument register set again in each branch before one shared call (`mov r15,r5` twice, the jump going straight to
  the `jsr`) is a pointer local assigned in both branches and passed instead of the array (`a = m;`, NVMA video free).
- A counter initialised at the top (`int done = 0;`) whose `-dl` live length is about twice the function's
  length loses its register to a pointer; computing the first value in a block-local temp (`int len = ...; if (len
  > n) len = n; ...; done = len;`) roughly halves it (HTTP streamer read). An error path that branches into the
  middle of another path's log call (`bra` to the `jsr`) is a second log call written out in full with its own
  tail, not a `goto` into the first one (tmpfile streamer read loop).
  The same holds for a cleanup tail (`if (v) free(v); return 0;`) shared by a `goto fail` from a loop: writing it
  out in both places swapped two call-saved registers back (int set collect).
- A struct field the original loads once for a compare and two stores is a local (`unsigned m = t->max;`); an
  array element address built as `k * 8 + fp` then `+ 88` instead of `(k * 8 + 88)` indexed off fp is `(char *)&s +
  k * sizeof *io + 88`, not `&s.iov[k]` (graph devctl metadata get).
- A global assigned from a call whose address the original loads into a call-saved register before the call is
  stored through a pointer local (`void **p = &hook; if ((*p = dlsym(...)) != 0)`); a second hook in another block
  gets its own pointer local. A success path placed after the failure tail is a `goto found;` out of the `if`
  (charconvert controller init).
- A stacked `short` parameter read through `mov #8,r1; add r14,r1; mov.w @r1` instead of `@(r0,r14)` means r0 was
  live at that point: a test of `type & 127` written into the condition (`if (!t || !(type & 127))`) with the mask
  recomputed at its use, not a `tp` local (buffer descriptor table set).
- The QNX `alloca` macro inside an `&&` condition with a pointer assignment differs from `p = alloca(...); if (p ==
  0) return 0;`; the separate statement matched (XML info loader).
- A call result copied into a call-saved register that nothing reads (`jsr; mov r0,r9; cmp/eq #-1,r0`) comes from
  each check written as its own `if (f(...) == -1) { <cleanup>; return -1; }` with the cleanup repeated; an `||`
  chain, a result variable or a shared `goto fail` drop the copy (mediafs attach input, XML PI and text nodes).
  The repeated cleanup also counts in global's priorities: jump2 crossjumps the copies only after allocation, so
  a socket the original keeps in a call-saved register while a loop's length is spilled needs `close(fd); return
  0;` written in every failure path, not a shared `goto fail` (HTTP streamer open). Its header loop's three givs
  came in the original's registers with `f(line + n++, 1, fd); hdr[hlen++] = line[n - 1];`; `n++` as its own
  statement rotates them.
- Two pseudos with equal `-dl` priority (`2/234` against `3/351`) fall back to pseudo order; one more reference,
  such as reading `q->first` directly in a branch instead of through `*head`, breaks the tie (reader reply).
- A `for (n = first(el); n; n = next(n))` loop shows as the initial test before the hoisted invariants and the
  `next` call at the bottom; a missing first child returns without the log that a missing element gets
  (conf_metadata_string_maximums).
- A loop-advance call that loop.c hoists into a register is a sign each `continue` repeated `node = next(node);`
  itself; a single advance in the `for` header is not hoisted. A bounded loop (`n < 200`) whose first test checks only
  the node has `n = 0;` set right before it, after any earlier statements, so CSE folds the counter test away
  (mme_util_init_extensions_playlists).
- A `static inline` getter that comes out with the base and index of `mov.b @(r0,rN)` swapped is a macro: the
  inline's parameter pseudo changes local-alloc's order (mss_fsrecurse_sync_files). A loop with its test at the
  top and a `bra` back, and the address and zero of a store after it hoisted into call-saved registers, is a
  `for (;;)` whose exit branch does the store and ends in a call and `return` (`if (o == NULL) { list = NULL;
  unlock(); return 0; }`): jump.c does not copy an exit test that contains a call, and the store inside the
  loop is what loop.c hoists from (_delalloutputdevices). A call's argument register set up before a store into the
  struct it points to (`r4 = &f; r3 = r4 + 64; mov.l r1,@(32,r3); jsr`), with another path jumping to the `jsr`
  with its own `r4 = &f`, is a pointer assigned on each path, `p = &f; p->accurate = 1; ... add(p)`: local-alloc
  ties `p` to r4 and jump2 cross-jumps the paths (mss_bfsrecurse_sync_file_2).
- A function that starts by jumping to its first calls at the bottom (`open`, `lseek`) and jumping back, with
  constants and `&verbose` hoisted into call-saved registers and the parameters spilled, is a
  `while (1) { fd = open(...); if (fd == -1) return -1; ...; break; }` body made of `break` exits
  (wmpinfo_device_id_get). A 64-bit call result whose test reads only the low word is cast to `int`.
- A constant loaded into a call-saved register at entry and passed to several calls (`open` flags) is a local
  `int oflag = O_RDONLY | O_NONBLOCK;`. Frame slots past the arrays that each access through a fresh
  `mov.w off,r0; mov.l @(r0,r14)` or `@(0,rN)` are spilled scalars, not a struct array (mcd_monitor).
- A value stored to a table slot and then passed to a log call straight from the register that was stored, rather
  than reloaded from its variable, is passed as the table element (`tbl[n].ftype`), not as the local.
- A `.data` initializer that points at data still in asm must name the exported symbol (see the `.link` file);
  cplace takes `d_xxxxxxxx` addresses only from code relocations.
- A second walk over a table that starts with `mov rA,rB` from the register the first walk incremented starts from
  the first walk's variable (`e = tbl; if (all) { for (; e->name; e++) ... } ... for (m = e; ...)`); `m = tbl` or
  one shared variable reloads the address (metadata_parse).
- A clamp that copies the loaded value to a scratch register, compares and stores it back is
  `len = len > max ? max : len;`; `if (len > max) len = max;` compares and stores in place (md_string_get).
  A clamp that computes the limit, then loads the value into the result register and replaces it on `cmp/hi` is
  `cnt = lim < pos ? lim : pos;`: written with `pos` first, `pos` is loaded first (trk_getfid).
- A counting loop's two increments come out in the order of the `for` step expressions (`size += 4, i++`), and
  that order also moves the copy of the table base in the rotated loop's pre-header (mme_load_mds).
- `bf L; bra ret0; nop; L: bra ret1` after a test, with other far `return 1` branches reusing that `bra ret1`, is
  `if (f() == 0) return 0; return 1;`: the far `return 0` is the inverted branch. `return f() != 0;` and
  `if (f() != 0) return 1; return 0;` put the trampoline elsewhere (mme_main).
- The SDK's QNX headers are larger than the firmware's: `iofunc_funcs_t` has 12 more bytes and `iofunc_attr_t` is
  0x58, not 0x70. A `.data` initializer of one shifts every later symbol, so define a 3-field ocb funcs struct and
  pad structs that embed `iofunc_attr_t` to the firmware offsets (mme_main).
- A success `mov #0,r0` placed after the shared cleanup (`qdb_disconnect(); mov #-1,r0; bra end`), with an earlier
  `return -1` kept apart from it, is `else goto done; cleanup(); return -1; done: return 0;`; `else return 0;`
  puts it before the cleanup and cross-jumps the two `return -1`s (mmpl_connect).
- `mov rS,r0; cmp/eq #-1,r0; mov.l total,r0; bf end; mov rS,r0` is `return rc == -1 ? rc : total;`; an `if`
  returning either one branches to the epilogue first (mmpl_qdb_statement).
- `mov r1,r2; mov r0,r1` straight after a call whose result is added to an `int` means the callee returns a 64-bit
  value (`int64_t qdb_rowchanges()`) truncated by the assignment (mmpl_qdb_statement).
- A `return -1` that keeps its own `mov #-1,r0` (and `mov #-1,r1` for 64-bit) where ours jumps to the
  `return var` tail sits after an early `if (... == -1) return ...;`: nested `if (... != -1) { ... return -1; }`
  leaves cse knowing `var` still holds its `-1` initializer, so it reuses the variable and cross-jumping merges
  the two returns (mmpl_ms_getmsid_byslot, mmpl_ms_getmountpath_bymsid).
- A `cmp/eq #3; bt; cmp/eq #2; movt` pair where ours folds to a range check (`add #-2; cmp/hs`) is
  `if (s == 3) return 1; return s == 2;`; `return s == 3 || s == 2;` folds (mmpl_ms_isavailable).
- GCC 2.95's `fold` turns `x < C` into `x <= C - 1`, so a loop test against a constant that reads `cmp/hs` with `C`
  itself (not `cmp/hi` with `C - 1`) compares against a local set to `C` (`max = 150; while (tries++ < max)`);
  cse cannot put a constant that large into `cmp`, so the register survives (changer_make_active).
- A call whose argument pop is missing before a shared cleanup tail has no label there: the other path that
  jumps into the tail had its own copy of the cleanup, which cross-jumping merged; a `goto` label would force the
  pending pop (srvr_device_monitor).
- For `p->arr[i]` with a scalar member array, `unsigned arr[1]` folds the member offset into `@(off,rX)`; a real
  size (`arr[10]`) keeps `rB = p + off` and loads `@(r0,rB)` (srvr_log_slot_info). A loop that stores through a
  hoisted `fids + n * 8` (in a register or a spill slot) indexes `(fids + n)[i]`; `fids[n + i]` scales the sum
  every pass (trk_getfid).
- A frame address the original recomputes after a call (`mov.w`/`mov r14`/`add` again) where ours keeps it in a
  callee-saved register means a label sat between the two uses when cse ran: `if (rc != 0) { log; goto fail; }`
  before the success code gives that label, and jump optimization still moves the error block after the success
  path, so the layout matches `if (rc == 0) { ...; return 0; }` (srvr_init). A loop entry test that recomputes
  what the check right before it computed (`n + m` and `*numfids` again after `i = 0`) follows an early
  `if (*numfids == n + m) return 0;`; `if (*numfids != n + m) for (...)` lets cse reuse them (trk_getfid).
- A char test that loads `*s` once into one register, copies it before `add #-48` and later reloads `*s` for each
  further range check is `c = *s; if ((unsigned char)(c - '0') <= 9) ... else if ((unsigned char)(*s - 'A') <= 5)`
  with `int c`; a value computed in each branch and merged (`hi = (c - '0') << 4;`, `hi += *s - 'a' + 10;`) gives
  the per-branch `mov rX,r1` the original has, a `v` assigned per branch and shifted once does not (fs_hex2char).
- A char field loaded into a scratch register and copied to `r0` for `cmp/eq #imm` (`mov.b @(r0,r1),r1; mov r1,r0`)
  where ours loads straight into `r0` is a `volatile` field, typically a cancel flag another thread sets (fs_list).
- A parameter copy (`mov r4,r12`) that sits between the stores of initialized locals rather than first is a local
  copy of a `void *` parameter (`DIR *dirp = NULL; struct fs_ctx *j = arg; int fast = 0;`); its declaration
  position orders it among the initializers (fs_list).
- A parameter copy that first appears after the parameter's NULL test, in the delay slot of the next test's branch,
  is a local assigned inside the `!= NULL` branch from a `void *` parameter: `if (handle == 0) ret = -1; else { c =
  handle; if (buf == 0) ...` (sRemoteCtrl_ReadFunc). Assigned in a later else-if it stays at the block start, out
  of the delay slot.
- `cmp/pz` on `verbose` where ours compares `cmp/gt rN,r1` against a register that happens to hold -1 (an
  `fd == -1` just tested) means the source wrote `verbose >= 0`, not `verbose > -1`: cse substitutes the live
  register for the constant -1, and only the 0 form folds to `cmp/pz` (ipod_session_init).
- A 16-bit byte swap done as `extu.w; shlr8` / `shll8` / `or` (no `swap.b`) is the masked
  `((x >> 8) & 0xff) | ((x & 0xff) << 8)`; the unmasked `(x >> 8) | (x << 8)` into an `unsigned short` becomes a
  rotate (char_convert_utf16_to_utf8).
- A range check folded into `add #-128; extu.b; cmp/hi #31` reads through `unsigned char *`
  (`in[i] >= 0x80 && in[i] <= 0x9f`); through `char *` with casts the first test turns into `cmp/pz` and the
  range is not merged. An `extu.b` between a table byte load and its `tst`/store is an `unsigned` local
  (`if ((c = tab[k][0]) != 0) *out++ = c;`) (char_convert_8859_to_utf8).
- In a large frame, a struct local's field stores through `rB = r14 + (off - 52)` and `@(52,rB)`/`@(56,rB)` (or
  `@(r0,r14)` then `@(4,rB)`) are one-element arrays (`iov_t siov[1]; SETIOV(siov, ...)`); a plain `iov_t siov`
  written through `&siov` chains `r0` with `add #4,r0` instead (audiocd_check_dts).
- Stack slots come in three groups, lowest address first: arrays and structs in declaration order (each rounded up
  to 4 bytes), then `short`/`char` scalars in the order their address is first taken (SH promotes them, so
  `put_var_into_stack` gives them a slot right at the `&`), then `int`/pointer scalars in the order of their first
  `&` (ADDRESSOF, resolved after the whole function). A short that sits below an array therefore had its `&` parsed
  before the array was declared: the array is in an inner block (`if (hr == 0) { char date[20]; ...`), and a struct
  sitting between two shorts is in a later one (pfs_get_object_info). Spilled pseudos follow, in declaration order
  of the variables, so the spill offsets give the declaration order of the non-addressed locals (pfs_device_info).
- The `int`/pointer group is in insn order after cse, not parse order: a retry loop whose top was rolled to the
  bottom by `expand_end_loop` (it starts with an error `break`) puts the `&` of its first call last. A declaration
  in the loop body (`for (;;) { int dr; ...`) leaves a BLOCK note that stops the roll at `-O`. The same note keeps a
  search loop's `if (...) break;` out of the rotated exit test (`for (...) { unsigned h = tab[i].handle; if (h ==
  handle) break; }`): only `i < n` is copied in front of the loop (pfs_open_session).
- An implicitly declared function (`wcslen` without `<wchar.h>`) is pushed into the block it is called in, which
  keeps that block: a loop body gets a BLOCK note at its top and `expand_end_loop` no longer rolls its leading
  `break` test to the bottom. Run the file through `-Wall` for implicit declarations before chasing a loop shape.
  `for (;;)` has no test of its own, so the roll takes the code up to the first `break` (call, `if (hr == 0) ...
  else if (hr != 23) break;`); `while (1)` expands a constant test and only that is rolled (pfs_get_prop_string).
- Reload registers that differ all through a function (`r0` where ours takes `r1`) while the structure agrees come
  from `order_regs_for_reload` counting hard register uses: one swapped compare (`len != ret` for `ret != len`)
  moved a pseudo between `r0` and `r1` and reordered every reload (pfs_read).
- Two values that never live together but share one callee-saved register through a function (`r10` as a group
  count, then as the group index, then as the cleanup index) are one variable reused; split into `n` and `g` they
  each rank below the hoisted loop addresses in global alloc and get spilled. The names in a trace format string
  (`(i=%d,j=%d,k=%d)`) give the count of loop variables (pfs_get_metadata).
- A row pointer that stays in one register across the labels of a loop body (`r3 = lists[g]` used in every arm) is a
  local declared in the body (`struct mtp_objprop *list = lists[g];`); indexing `lists[g][j]` each time makes `&lists`
  and `g << 2` hot enough to be hoisted into callee-saved registers instead (pfs_get_metadata).
- A zero stored through a byte load of a known-zero stack variable (`mov.b @(r0,r14),r3` of `err`) where the
  original has `mov #0`: the store is in the fall-through arm of ours and behind a label in the original, so swap
  the `if`/`else` arms (pfs_get_metadata).
- A stack-passed pointer parameter that is loaded into a callee-saved register at the top, while a local with as
  few uses is spilled instead: the pseudo of a stack parameter is REG_EQUIV to its slot and local-alloc doubles
  its live length, so it loses. The original copied it to a typed local (`void *pnread` -> `int *nread = pnread;`),
  which has no such equivalence (pfs_get_meta_item).
- A value loaded for a call argument before an unrelated store that our statement order puts first (`r5 = xml.data`,
  then `*pret = nbytes`, then the other argument moves): arguments are expanded left to right, so the store is in
  a later argument (`memcpy(arg, xml.data, *pret = nbytes)`) (pfs_devctl).
- A parameter used raw in some places (`%p` in a trace, `memcpy(arg, ...)`) and through a callee-saved copy in
  others is `void *arg` plus a typed local (`char *data = arg;`); field accesses that recompute `data + n` each time
  go through that local, not through a second struct pointer, and its reference count is what wins it the
  register over an `ioflag` parameter (pfs_devctl).
- An array index kept in a callee-saved register across a call and used after it, while the call's own arguments
  recompute theirs: the indexed operand is written left of the call in one expression (`if (files[i].size !=
  (nread = read(fd, files[i].buf, files[i].size)))`). Its address is expanded before the call, the load comes after
  (pfs_read_drm_files).
- A dead `tst` left after a store of a call result, followed by a plain `bra`: the `if` on that result had an arm
  that turned into nothing only after reload (`if ((err = f()) != 0) i = 0;` in front of a loop that sets `i = 0`
  anyway), so the branch went in the last jump pass and the compare stayed (pfs_read_drm_files).
- A stack-argument pop before a call that is the function's last statement, where `return f(x);` would leave it to
  the frame restore: an empty `do { } while (0);` (a compiled-out trace macro) sits before the return
  (pfs_stream_info).
- PIC calls never cross-jump (each `bsrf` site has its own label in the pattern), so a block with calls that is
  shared by several `case`s exists once in the source. A second copy of only its leading test (`tst; bf body; bra
  else`) at a later case is a second `if` there that jumps into the arms: `vp: if (value != NULL) goto known; goto
  null;` with both labels inside the first `if`/`else` (pfs_options).
- A value stored to memory, tested in its register and then reloaded from memory in the taken arm: the arm was a
  jump target when cse ran (`-O` does not follow jumps), so the source is `if (p == NULL || (x->n = f()) <= 0) err;
  else x->n = round(x->n);` and not the `&&` form with the arms swapped (pfs_options).
- A whole-struct temporary filled field by field and block-copied into the variable: the initializer names every
  member (`= { { name, 0 }, arg }`) and reads memory. Leaving the `0` out clears the inner struct first and only
  makes an inner temporary (pfs_options).
- Compare `.rodata` as soon as a unit compiles, not only at link time. Unreferenced format strings are traces compiled
  out with a constant-false condition (`#define TRACE(args) if (X_TRACE) fs_log args`), and their place in the string
  order gives the statement's place in the source: a string that precedes the live one of an `else` arm means the
  trace sits in an early-return `if (p == NULL) { TRACE; return; }`, not in the `else` (ptp_insertion). A `?:` arm
  folded away leaves no string, so a dead plain string (`"media-pfs"`) is an `if`/`else` assignment. Such a dead
  statement also flushes the pending stack adjust like an empty `do { } while (0)`, and a `break` after it in a
  short-read test changes the loop shape though the call is gone (usb_data_read). Strings of a static table defined in
  a function come at the declaration, after the strings of earlier local initializers and before the body's (pfs_mtp).
- A far field access that reloads its offset each time (`mov.w L,r0; mov.l @(r0,r8),r1`) while ours keeps
  `base + 0xfc` in a callee-saved register: combine could fold each access because cse had not shared the address,
  so a loop note sat between them. The check after the call is the `do { if (hr) goto out; } while (0)` macro, not
  a plain `if (hr == 0)` block (MtpDevice_op32).
- A scaled value in one register and its `>> n` copied to another before shifting (`sts mach,r2; mov r2,r5; shlr2
  r5`): the expression first goes to its own variable and the multiply-set one is assigned from it (`pct = n * 12
  / 10; want = pct; if (want < step) want = step;`) (mtp_read_all).
- A compare uses the copy instead of the copied variable (`mov r9,r13; cmp/hi r1,r13` for `n = size; if (n >
  space)`): CSE names an equivalence class by the register whose last use is later, so `size` must die before `n`
  does. Here the remainder had its own variable (`rem = (size - n) % wsize`) instead of reusing `size` to the end
  of the function (iohelper_write).
- A pointer loaded into the register its pointee then goes to (`mov.l @r8,r4; mov.l @r4,r4`), where ours takes a
  scratch register for the first load: both loads assign one variable (`p = h->d; if ((p = *(void **)p) != NULL)
  free(p);`) (iohelper_init).
- Locals zeroed from the register that holds `hr` (`mov #0,r11; mov.l r11,@(r0,r14)` three times, `hr` in r11 later):
  `int hr = 0;` ahead of the `= NULL` initialisers. Without it the zero sits in a scratch register and the
  callee-saved registers are numbered differently (MtpDevice_ApplyQuirks).
- An `unsigned short` field loaded with a bare `mov.w` before the null test of the pointer it is stored through, and
  no `extu.w`: it goes through a `short` local (`quirk = dev->d->x8; if (type != NULL) *type = quirk;`). An `int`
  or `unsigned short` local adds the extension, no local loads it after the test (MtpDevice_ApplyQuirks).
- A 16-bit parameter extended at its use instead of on entry is declared wider (`unsigned code` passed on to a
  callee taking `unsigned short`) (mtp_command).
- A loop entry test that compares the fresh index register where ours reuses the known-zero status register
  (`mov #0,r8; cmp/hs r1,r8` against `cmp/hs r1,r0`): cse had no `hr == 0` on that path, because the check before
  the loop was an early `if ((hr = f()) != 0) return hr;`. Its fall-through side is a jump target until the last
  jump pass, so the equivalence is not recorded; an `&&` chain or `goto out` records it (mtp_enum_1000).
- An error path that branches straight to the epilogue where ours goes through the following `if (hr == 0)`
  test: the test is not there, the code after the call is the check macro and plain statements (MtpDevice_op58).
- Code at a join that goes on from a register only reload inheritance could know (`add #44,r0` on an `r0` both
  predecessors loaded with the same frame offset, one `mov.w r1,@(r0,r13)` after an `or` arm and an `and` arm) was
  two copies merged by the cross-jump after reload: write the tail twice (`if (a) f |= X; else f &= ~X;`, the
  retry block in both error paths), not a `goto` or a `?:`. Both copies count as references in global alloc, which
  decides whether a parameter or a hoisted loop constant gets the last callee-saved register; `-dl -dg` shows the
  order (`regs to allocate`) and `floor_log2(refs) * refs / live length` per pseudo (pfs_open_session).
- A response code or other out-parameter whose `&x` argument is set up after the function pointer load, where ours
  sets it first, is `unsigned short`, not `unsigned` (pfs_abort_transfer).
- A callee that zero-extends `unsigned short` parameters on entry while its callers pass loaded shorts is a
  prototyped `unsigned short` parameter; `extu.w` after a call whose header type is `_uint8` means the source
  declared the callee with a wider return (usbd_pipe_endpoint in mtp_usb.c).
- An entry block that copies the second parameter to its callee-saved register before the first (`mov r6,r10` before
  `mov r4,r9`) is a `void *` parameter assigned to a typed local (`struct ptp_driver *drv = arg;`, `struct xsink *s =
  arg;` in a callback) (ptp_user_handle, xml_save).
- A retry loop whose attach call sits at the bottom, with the success body between the sleep and the increment and
  its exits moved in front of the loop, is `for (...) { status = attach(); if (status != 0) { if (fatal) break;
  sleep; continue; } body; break; }`: expand_end_loop moves everything up to the last leading exit test to the
  bottom (ptp_insert).
- A 12-byte entry moved with three word copies whose address is `sts macl,rN; add p,rN` is `memcpy(&a[i], &a[n],
  sizeof(a[0]))`; the struct assignment computes `p + i * 12` instead (pfs_close_session).
- Function pointers written into a struct through GOT entries (`mov.l @(r0,r12),r0`) are global functions, through
  `add r12` (GOTOFF) static ones (ptp_start_driver's usbd_funcs_t).
- `mov r0,r1; tst r1,r1; mov rR,r0; bt; mov r1,r0` after a call is `if (r) ret = r; else ret = res; return ret;`:
  jump.c loads the else value first into the result register. `return r ? r : res;`, `?:` without a middle
  operand, `if (r == 0) r = res;` and two `return`s all keep `r` in `r0` and branch (libqdb_cldr keycmp).
- A store of `cond ? w ^ m : w` that copies `w` to a new register before the test and then loads `m` and xors `w`
  into it (`mov r1,r3; ...; mov r2,r3; xor r1,r3; mov.w r3,@r5; add #2,r5`) is `*p = cond ? w ^ m : w; p++;` with
  `w` as the first operand of the binary arm: expr.c's `X ? A op B : A` case copies `A` to the result and cse puts
  `A` back into the operation, so both stay live. `m ^ w` misses that case and xors into `w`'s register, and
  `*p++ = ...` takes the address and increments before the value (`mov r5,r7; add #2,r5`), which costs a register
  and shifts the whole allocation (libqdb_cldr makekey).
- An error return placed straight after its test (`tst; bf main; mov #12,r0; bra end`) is `if (p != NULL) { ...;
  return f(); } return ENOMEM;`; `if (p == NULL) return ENOMEM;` moves it behind the main path (CLDRsetup).
- A run of tests that loads a constant or a member once and reuses it in every test (`0xffff`, `c->vartop` for both
  operands) is one `if (a && b && ...) return x; return 0;`; separate `if (...) return 0;` tests reload them
  (asciicmp).
- A variable assigned on only some paths (`l2` set only when a second `mbtowc` ran) is live from the function entry
  and loses its register to the stack; the original assigned it on the other path too (`wc = l2 = 0;`) (getce).
- A loop bound the original keeps in a register while ours recomputes `p->base + n / size` every iteration (the
  loop's stores may alias the member) is an explicit end pointer (`for (e = p->base, end = e + n / 8; e < end;
  e++)`) (cldr_tables).
- Byte flags read as `(p + off)[i]` (`mov.b @(r0,rI)` with `r0 = p + off`) but copied and cleared with one `mov.l`
  are a union of `unsigned long` and `unsigned char[4]`: a byte array or a struct of bytes is copied through
  `memcpy`, and a cast `((unsigned char *)&p->flags)[i]` folds the offset into the index (makekey).
- A flag that takes `r8` where the original has `r9` (the register of a dead earlier local): some value in `r8`
  conflicts with it in the original. A call result assigned to that variable inside the flag's live range, even
  one tested straight from `r0` and never read again (`if ((r = f()) == -1)`), keeps the conflict, because the
  copy is only dropped after global alloc (mss_sync_file).
- A stack argument pop flushed right before a statement that ours pops later marks a loop start there, and a
  one-statement `do { } while (0)` macro is the usual one: `SYNC_FLAG_CLR(c, 0x4000)` for
  `t->flags &= ~0x4000`. Such macros also double the reference weight of the pointer they go through. Error exits
  written as `do { ...; break; ... } while (0)` do the same for everything inside. Together they decide which of
  several long-lived pointers gets which callee-saved register, and which stack parameter stays in its slot
  (incremented in place: `mov.l @(88,r14); add #1; mov.l`). REG_LIVE_LENGTH counts notes and labels too, so
  the margins between such pseudos are a handful of insns (sync_priority_folder).
- A one-bit flag computed into `r0` (`mov r2,r0; shad r1,r0; and #1,r0`) where ours shifts in place and copies
  (`shad r1,r2; mov r2,r0`) is a `char` local: with `int` local-alloc ties the shift to its source, and the
  `and #1` reload adds `r0` to the spill set, which moves every later reload register by one
  (sync_priority_folder `wasprio`).
- A pointer to a later `sql_arg` built straight from the frame (`mov.w #136,r0; mov r14,r8; add r0,r8`, first
  store `@(r0,r14)`) while the first one sits in a base register means separate locals (`struct sql_arg a0, a1,
  a2;`, `&a0` passed to `sql_exec` for 3), not an array: `&args[2]` expands as base + 48 and CSE keeps that,
  being cheaper than `r14+136` (`_mss_bfsrecurse_sync_file_1`). An offset that fits `add #imm` (`&args[1]`,
  `r14+112`) ties and folds to the frame form either way.
- Which side of a 64-bit `!=` is loaded before a call shows the operand order: `st->st_mtime != *cell` puts
  `st` in callee-saved registers ahead of the `qdb_cell` call.
- Which copy of a repeated `return K;` block survives: loop.c moves an `if (x) return K;` block out of its loop
  (to the barrier before the return label), and jump2 crossjumps a copy that follows a label with one matching
  insn, an inline copy only with two. So the inline copy outside loops survives, and the in-loop checks become
  `bt; bra` to it. The move is skipped when the skip label sits just before a `LOOP_END`: `mark_jump_label`
  retargets it past the note, out of the loop, so `do { if (x) return K; } while (0)` stays inline
  (mss_bfs_sync_pass2 in `mme-becker.md`).
- An `errno` stack argument loaded as `mov.l @r0,r0` (not `@r0,r1`): the value pseudo went to global, which
  prefers the register of the address it loads through; local-alloc would take r1 first (`REG_ALLOC_ORDER`). A
  fresh argument temporary is always local-alloc's (one block, one death), so the value is a variable with other
  uses that does not cross a call, assigned in the argument from a pointer set in a statement before it: `ep =
  &errno; log(..., size = *ep)`. Without a call in it the argument is not precomputed, so the load stays after
  the earlier arguments' stores; `size = errno` is hoisted above the `add #-12`
  (updatenowplaying_find_current_fid).
- A spilled 64-bit value copied through `r1:r2` where the original has `r0:r1`, everything else the same:
  reload takes the group from the spill registers starting with the lowest, so the original has `r0` among them,
  from an insn whose `r0` reload costs nothing. A call result assigned to a call-saved variable that is only tested,
  `if ((len = MsgSendvs(...)) == -1)` with `len` dead afterwards, is one: the `cmp/eq #-1` reloads it into the `r0`
  it is already in (mme_sync_directed).
- Parameters that share call-saved registers with later locals (`b` with `fd`, `a` with the read total) where ours
  gives each its own: the parameters are reused as those locals, `if ((b = open(...)) == -1)` and `for (a = 0, ...)`
  (mme_getphoto).
- `(precision>0) | flag_alternateform | flag_altform2` that loads both flags, branches on `precision > 0` and
  reloads the second flag to `or #1` it in the taken arm needs SQLite's own `etByte` (`unsigned char`) flags; as
  `int` the same line gives `cmp/pl; movt`. The flags still live in 4-byte slots (SH promotes them), so keep an
  upstream library's narrow types even where the stack layout looks like `int` (vxprintf in `qdb/qdb_printf.c`).
- A string literal two C objects share at one address (2.95 emits identical literals of a unit once, so the
  original was one file) is a global `const char x[] = "%s";` in the object that places it, used by name from the
  other. The array is emitted where it is defined, so define it ahead of the first function that used the literal
  (`qdb_fmt_s` in `qdb/qdb.c`, used by qdb_printmsg).
- `switch` arms that each load a format into a call-saved register and jump to one shared call, with the last arm
  keeping its own copy of the call: every arm had the whole call (`fprintf(fp, "...", name(res, c)); break;`), and
  cross-jumping merged the arms that end in a jump. A format variable set per arm and one call after the `switch`
  gives the shared call without the copy (qdb_printmsg).
- Two log calls that the original cross-jumps, where ours keeps both: a call followed straight by a label ends its
  basic block, and flow puts a `(use (const_int 0))` after it, so jump2 cannot match it against the same call in a
  block that ends in a jump. An assignment after the call in each arm (`log1; fid = copyfid; } else { ...; log2;
  fid = copyfid; }`, not one `fid = copyfid;` after the `if`) keeps the label off the call, and cross-jumping then
  also turns a `mov rN,r7` (`REG_EQUAL` 1) into the other copy's `mov #1,r7` (trk_copied_fid in `cc.c`).
- loop.c moves an `if (x) { ...; return; }` block out of a loop only when the jump that skips it targets the next
  real insn after the block. When jump threading retargets that jump to a later `goto`'s label, the block stays in
  the loop; a dead statement before the `goto` (`count = 0; goto done;`) stops the threading
  (plss_pls_updateDevicePlaylists in `mme-becker.md`).
- An error tail that the original repeats at each failure site (`fclose(fp); log; return 2;`) is written out in full
  at each site, not as `goto fail` to one label: the copies then sit where the original has them, and cross-jumping
  only merges those whose insns stay equal (plss_m3u_updateDevicePlaylists).
- The per-function compares (objmatch, ccmatch) do not check call targets or pool symbols: `fopen` against `fopen64`,
  `open` against `open64`, `strncmp` against `StarRec_PAL_strncmp` or two string arguments in swapped order passes
  them and fails only in the full build.
  matchsrc also prints no differing lines when the compile fails: count a match only from its "identical" line.
- At `-O2` the copy of a loop's exit test at the entry gives cross-jumping a second identical tail: a test block
  that the original keeps once may come out merged into or duplicated beside an error block, so change the loop form
  and the error tail together when the layout around a loop entry is off (the mpega parser).
- A global that is loaded for a NULL test and loaded again, address and all, for the call after it is tested with
  an early `if (p == NULL) return 0;`: the code after the return starts at a label, where CSE forgets the first
  load. `if (p != NULL) { ... }` reuses it (browse_skip_file).
- A stack pop flushed right after a log call, with a global's address still shared across the call (no reload
  after it), is a plain call followed by a `do { free(p); p = NULL; } while (0)` macro: the macro's loop start
  flushes the pending pop, and CSE only stops at its end. `MME_LOG`'s own `do { } while (0)` stops CSE right after
  the call (browse_setup_skip_file).
- A global's address loaded into a register that ends up dead in front of a cross-jumped error block: that block
  had its own copy of the tail's `f(&g)` and cross-jumping matched it through the `REG_EQUAL` notes. Declare the
  global as a symbol (`extern struct x g __asm__("d_<address>")`), not as a cast address: `do_cross_jump` keeps the
  target's note only when the jumping copy's note is the same rtx, which a decl's shared `symbol_ref` is and a
  fresh `const_int` is not, so with a cast address the first merge drops the note and a later copy no longer matches
  (db_cleanup_start).
- Two identical error blocks (`errno = EINVAL; return 0;`) that both survive and jump to one spot: jump2 merges two
  jumps to the same label only when that label existed before jump2 started (`INSN_UID < max_uid`), so the shared
  `return 0` had no label of its own: an early `if (rc == -1) return 0;` instead of `if (rc != -1) { ... } return
  0;`, whose end-of-`if` label lets the copies merge. The tail `if (id == 0) log; else return id; return 0;` then
  keeps `return id` first; `if (id != 0) return id; log; return 0;` gets its arms swapped (mmpl_mk_folder).
- A spilled variable's reload register one round-robin step off (`r1` for `r2`) with the code otherwise equal: look
  for a statement whose copy vanished. An error branch with its own `do { if (p) free(p); } while (0); return rc;`
  (a cleanup macro repeated before each return) folds into the shared tail, yet its reload of `rc` still advances
  `last_spill_reg` (mss_bfsrecurse_sync_folder).
- `m = a & 0x7f; t = m;` where the original computes into m and copies to t, but ours computes into t (`and #127,r0`
  for `mov #127,r2; and r0,r2`): CSE rewrites a copy right after its source's set to `t = a & 0x7f; m = t;` when t
  outlives the CSE block and m (`make_regs_eqv` makes t canonical). Keep t's last use inside the branches by
  giving the result its own variable (`r = ...` in both arms, then the sign and return on r). A reused constant
  register (the compare's 15 for `m & 15`) then needs the `m &= 15;` statement before the table load
  (wav_alaw_to_linear, -O2).
- `mov buf,r1; add #-2,r1; sub r1,p` where every single-expression form (`p - (buf - 2)`, `p - &buf[-2]`) folds
  to `p + 2 - buf`: the pointer was its own statement, `s = buf - 2;` then `p - s`. fold reassociates only within
  one tree, and the RTL passes leave the pointer subtraction alone; the extra uses of buf also restore its
  register priority (id_list_build).
- Callee-saved registers permuted with the code otherwise equal, around a qdb error log: write it as the
  `do { err = qdb_geterrmsg(db); mme_log(..., err ? err : "null"); } while (0);` macro the other qdb logs use.
  The `do`'s loop notes raise the loop depth that weights the references inside it, which reorders global
  allocation (plss_inaccuratize_playlists).
- Parameters that only feed one call in a loop keep their callee-saved registers over the loop's locals (a best
  score and its entry spilled) when that call sits in a `do { } while (0)`: the extra loop depth weights their
  references. A pseudo that prefers `r0` (an index into `@(r0,rN)`) is left to global alloc with the call result it
  overlaps; which of them takes `r1` follows their priority, so a `do { } while (0)` around the stores gives the
  load the lead (getMdsPlugin). A pseudo that loses by a few references to a hoisted constant gets them from one
  `do { } while (0)` around a statement using it, chosen by script (`fclose(fp)` in plss_pls_updateDevicePlaylists).
- A `do { } while (0)` log macro inside a loop also lets loop.c hoist the mme_log address into a callee-saved
  register; the original's per-call `mov.l` loads with hoisted loop constants (`0xff`, `0xff00`) instead mean that
  site was a plain `mme_log` call. The same function's spilled `ret = NULL` stored from the loop counter's register
  (`mov #0,r8; mov.l r8,@(4,r14)`) is reload inheriting a 0 already in a register: `unsigned i = 0;` declared before
  `ret = NULL`, with `for (; i < n; i++)` (explore_session_add).
- An error block inside a loop (`log; cleanup; return 6;`) that the original keeps inline, while other loop exits
  (`close; return 5;`) sit as 32-byte aligned stubs after the last barrier, has its log in `MME_LOG`: the null loop's
  LOOP_BEG note stops loop.c's backward scan, so the block is not moved out. The same wrapper pops the call's
  arguments at once (`add #4,r15` right after the `jsr`). A divisor or multiplier kept in a register for both the
  `__udivsi3_i4` argument and the `mul.l` of a `%` (`mov r7,r5` from a pool constant loaded once) is the expression
  inside a `do { } while (0)` log macro (`MME_VLOG`): `preserve_subexpressions_p` forces expensive constants into
  pseudos there. A call result tested straight in `r0` (`tst r0,r0`, then `mov.l r0,@(4,r15)`) where ours copies it
  to another register is a separate variable per call site; one shared `rc` conflicts with `r0` somewhere and moves.
  A constant held in a callee-saved register from the entry and passed once (`mov #3,r11` ... `mov r11,r5`) is a
  variable assigned again later (the open mask, then the disk type), since a set-once constant is substituted
  (dvdifo_updateMediastoreMetaData).
- Reload registers one round-robin step off from some point on, with every instruction before it equal: reload
  allocated a register in code that jump2 then deleted. An error exit written out in place (`cleanup(...); return
  -1;` instead of `goto fail`) is processed by reload and then crossjumped into the shared tail, so its reloads
  count but do not show (gracenote_extractdata; `return meta;` with a spilled `meta` in place of `goto out;`,
  wma9_meta_build). The patched-compiler trace of `allocate_reload_reg` per insn finds
  the step. A loop `break` that only reaches a trailing `return rc;` may be `return rc;` in place: loop.c moves
  that exit block after the loop's other moved exits, reload loads the spilled `rc` there and jump2 merges it into
  the function's own `return rc;` (folder_trim's `if (rc & 0x80) return rc;`, one step after its moved
  `rc = 6; break;` block). Without a patched compiler, a gdb `watch` on `last_spill_reg` in the i686 `cc1`, with a
  breakpoint on `choose_reload_regs` that records `INSN_UID` of the chain's insn (`*(*($eax+16)+4)` in 2.95.3),
  lists the step per insn; `-dg` maps the uids.
- A spilled `int` stored through `mov.w off,r0; mov.l rV,@(r0,r14)` where ours splits the address (`r3 = r14 +
  0x103c; mov.l r0,@(20,r3)`) is the same reload one round-robin step off: reload always splits the address and
  `reload_combine` folds it into the `r0` index form only when the stored value is not in `r0`. The base register
  it folds away is invisible, so a missing step can come from a store of that kind: an error branch with its own
  copy of the shared tail (`ntfy(...); failed = 1; done = 1;` in both the lock and the unlock failure arms instead
  of after them) adds one; the gdb watch on `last_spill_reg` with `INSN_UID` of `choose_reload_regs`' chain
  (`$eax` + 16) gives the trace without a patched compiler (mediacopier_copy).
- A constant that the original loads fresh into the next round-robin reload register at each use (`mov #1,r0; mov
  #0,r1` for a DImode 1) while ours keeps it in a local or loop-hoisted register is a variable set once at the top
  (`uint64_t none = 1;`): a global pseudo with a REG_EQUIV constant that gets no hard register, so reload
  rematerialises it. Literal copies of the same constant in the same call stay separate pseudos
  (`(struct cd_metadata){ 0, none, none, none, 1, 1, 1, 1 }` in none_updateMediastoreMetaData).
- The same trick gives reload the allocations a loop that loop.c skips (a `goto` into it from outside) leaves out:
  the original's loop-hoisted, spilled call addresses and constants are reloaded at each use and step the
  round-robin (spill set `r1 r2` in -O1 mme-becker), where ours gives them local hard registers. When the code is
  equal but a reload register is one step off from a point on, a constant-initialised local before that point
  (`int (*exec)(...) = sql_exec;` called as `exec(...)`, `void *z = 0;` stored as `*pres = z`) adds the missing
  step without changing the instructions (mss_syncplaylists).
- The reverse, a constant stack argument that the original loads into a local register (`mov #0,r1` after the
  call's `add #-12,r15`, one register for two equal arguments) where ours reloads a loop-hoisted spilled
  constant: the argument is a variable that loop.c cannot move because the loop sets it twice, assigned inside the
  argument list so its load comes after the stack adjust (`f(path, dir, sig, 0, z = 0, z, 1)` plus a later `z =
  ...;` in the loop body; `z = 0;` as its own statement loads before the adjust) (playlists_check_accurate).
- A frame 4 bytes short with the spill slots otherwise in place, or two slots swapped: 2.95 gives spilled pseudos
  ascending slots in pseudo-number order, and a variable declared at the top of the function is numbered before
  every temporary, while one declared inside a branch is numbered when that branch is expanded. One function-wide
  `q`/`n` reused by two `if` arms is one pseudo where the original spills one per arm; declare the locals in each
  arm (`unsigned char *q = ...;` in the block). A short scan loop whose index sits in `r0` (`mov #0,r0; mov.b
  @(r0,r5)`) where ours takes a call-saved register is a counter of its own, not the `i` a later loop reuses
  across calls (mpega_parse_id3v22).
- At `-O2`, the entry copy of a loop test that loads a value into one register and copies it to a second (`mov.l
  @r6,r1; cmp/hi r1,r2; mov r1,r2`) where ours loads straight into the second is `if (cond) do { ... } while
  (cond);`, not `while (cond)`: cse2 folds the copy that jump.c's duplicated exit test adds.
- A flag computed as `mov #0,r3; tst r3,r3; movt r7` is `!be` of a function-level `int be = 0;` (the other call
  passes `be`, a plain `mov #0`): gcse's cprop puts the constant into the copy but cannot fold the compare. The
  same comparison written in place (`type != X`, `!(...)`, `^ 1`) is folded to `sett` in cse.
- A store `a[t->count] = f()` that loads `t->count` into a call-saved register before the call and shifts it after
  is `k = t->count; a[k] = f();`; written in place 2.95 loads it after the call.
- A zero stored from the register that held a `strcmp` result (`mov r0,r13; tst r13,r13; ...; mov.b r13,@r0`) is a
  plain `*s = 0` after `if (strcmp(...) == 0)`: cse substitutes the known-zero register. Keeping the result in a
  variable changes the allocation (mpega_parse_id3v22).
- Register arguments that the original loads after the stack arguments (`mov.l r1,@(4,r15); mov.w X,r5; mov.l
  Y,r6; jsr`) where ours loads them before: SH has `SMALL_REGISTER_CLASSES`, so `precompute_register_parameters`
  copies every argument costlier than a small immediate (a pool constant, a string address) into a pseudo before the
  stack arguments are stored; only an argument that is already a register is moved late. A variable initialised to
  the constant at the top of the function, which global-alloc leaves without a hard register, is rematerialised by
  reload straight into r5/r6 in the late position (mss_syncplaylists, 163 to 6 halfwords off). Such initialisers
  emit their string literals at the top, ahead of literals the function uses earlier.
- A count loop and a trailing-space trim that share one call-saved register (`add #-1,r8` straight after the count,
  then `add #1,r8; mov r8,r11; add #1,r11` for the length) are one variable: `for (k = 0; ...; k++); for (k = k - 1;
  k >= 0 && s[k] == ' '; k--); k++;` and then `k + 1` / `[k]`. A separate `j = k - 1` takes a second register, and
  two arms that each repeat the sequence need their own block-local `int k;` and their own tail for the frame to
  match (mpega_parse_id3v2).
- A 16-bit load kept apart from its sign extension (`mov.w @r8,r1; exts.w r1,r2`) needs a value whose sign-bit
  copies combine does not know: `short` locals are promoted to `SImode` (`PROMOTE_MODE`) and every load, cast or
  inline form folds the extension. `int f = (short)fmt->format; __asm__("" : "+r"(f)); switch ((short)f)` keeps
  it: the asm output is an unknown set, so `(short)f` stays an `exts.w` (wav_parser_probe).
- A `memset(buf, 0, sizeof(buf))` whose argument loads sched2 orders `r6, r4, r5` (ours `r4, r5, r6`) is a
  block-local `char buf[6] = {0};`: `clear_storage` emits the memset as a libcall, whose register loads come in a
  different order than a written call's (mpega_parse_id3v2).
- A stack-passed parameter that the original reloads from its incoming slot at each use (`mov #124,r3; add r14,r3;
  mov.l @(12,r3),r2`) and still passes on from those registers is a pseudo that lost global alloc, not a
  `volatile` one (a volatile is read again for the argument). `__asm__("" : : "m"(parent))` at the function's end
  stretches its live range until it spills, with no code: a spilled pseudo's `"m"` is its own stack slot
  (browse_path). `(void)&p` and an unused `&p` do not keep it in memory.
- `x & 12` (any K08 mask) gives the result an `R0_REGS` preference from the `and #imm,r0` alternative, so it lands
  in `r0`; the original's `mov #12,r3; and r0,r3` is the other alternative, the constant reloaded into the output
  register. Hiding the 12 in an empty `__asm__` drops the preference but local-alloc then ties the result to the
  loaded byte in `r0` (mpega_frame_bitrate).
- Two call-saved variables swapped with the code otherwise equal: global alloc orders pseudos by
  `floor_log2(refs) * refs / live_length`, and read the `.lreg` dump's "used N times across M insns" to see which
  one wins. An empty `__asm__("" : : "r"(size));` before the function's tail stretches the live range of the one
  that should lose, with no code (explore_get, a parameter used once against a 7-reference local). A
  `do { } while (0)` around a statement raises its references instead (loop depth weights them).
- Sum operand order (`mov.l @(48,r10),r1; add #12,r1; add r9,r1` against ours adding r9 first): fold
  reassociates `a + 12 + b` but keeps a written grouping, so try `a + (12 + b)`, `b + a + 12` and the like by
  script; each sum's statement wants its own form (explore_get: the compare `len + (12 + off)`, the result `off + 12
  + hdr->len`).
- `x = f() + K` into a spilled `x` with K outside -128..127, where the original loads K into the reload register
  and adds the call result (`mov.w K,r1; add r0,r1; mov.l r1,@(r0,r14)`) and ours adds into the dying `r0`: a
  function-level `unsigned k = K;` and `x = k + f();`. The variable stays the first `plus` operand, gets no hard
  register and is rematerialised into the output reload (folder_trim).
- A test whose success block the original reaches by `bt` with the failure falling through is written failure
  first: `if (n < need || f() != 0) { free(buf); goto fail; } free(buf); return 80;` (mpega_probe).
- Call arguments that sched2 orders differently with the code otherwise equal (the original `mov #0,r7` early and
  `mov r9,r5` last, ours the other way), where r7 always gets a 0: the callee takes a 64-bit length in `r6:r7`
  (`long long (*read)(void *, void *, unsigned long long)` called with `(unsigned)n`), not an `int` length and an
  `int` flags 0. The DImode move is split after reload, which changes sched2's dependences (mpega_probe).
- A C unit that owns a string other C units address as `d_<address>` defines it under that label: `const char
  s_id3[] __asm__("d_081f6be4") = "ID3";`, used in place of the literal, lands at the same `.rodata` spot. A
  caller that still names the function `FUN_<address>` through `__asm__` needs the label dropped once the
  function is in C (mpega_probe).
- A register initialised from another one that holds a known 0 (`mov #0,r12; mov r12,r13`), whose source register
  then also serves as the folded `i * 4` index (`@(r0,r12)`): cse substitutes the constant into a copy whose
  source it knows, and combine folds it once the source dies. Hide the first 0, keep the source alive past the copy
  with an empty asm, and set it again so cse sees it as the newest 0: `do { best = NULL; } while (0); bestrate =
  (unsigned)best; __asm__("" : : "r"(best)); best = NULL;`. The second store is a no-op that reload's cse deletes
  (msx_find).
- A variable that needs a few more references to win global alloc gets them with no code from an empty
  `__asm__("" : : "r"(node));` inside nested `do { } while (0)`s: each `do` adds one to the loop depth that
  weights the use. Work out the target from `floor_log2(refs) * refs / live_length` of every competitor; here node
  needed 24 (six `do`s in the main loop), with `MME_VLOG` on three of the field logs lifting the hoisted
  `mme_log` and `verbose` above `&max` (conf_metadata_string_maximums).
- `return done != 0;` where the original keeps `tst; bf; mov #0; bra; mov #1` (combine knows done is 0 or 1 and
  drops the test): `do { if (done != 0) return 1; } while (0); return 0;`. The plain `if` lets jump move other
  return blocks behind its `bra` (populate_dirent_block).
- A pair of call-saved variables swapped where one more pseudo (a 64-bit parameter) should lose every register:
  raise the winner's weighted references with the same nested-`do` asm at its last use (`out: do { do {
  __asm__("" : : "r"(rc)); } while (0); } while (0);`), so the parameter spills on its own. A register argument
  loaded after the others (`mov r14,r6; add #80,r6; mov r10,r4; mov.l sep,r5`) where a later call with the same
  literal loads it in order is a `const char *sep = "/";` local used only by that call (browse_path).
- When a unit moves to C and another C unit addresses its strings as `s_<address>`, define every literal up to
  the last shared one as a labelled array in order before the function (`const char s_error_executing[]
  __asm__("s_082059c4") = "error executing";`), used in place of the literal: arrays are emitted at their
  definition, ahead of the function's own literals (browse_path).
- A call-result copy into the last argument register that the original issues first (`mov r0,r7` ahead of the
  other argument loads) where every form of the argument leaves it last: the callee returns `void`. Without the
  call's `r0` set, the `r0` store after the call depends on the copy too, and sched2 prefers the insn with more
  dependents (wma9_file_get_data, whose `AoLog` result no caller uses).
- Constants that fold merges (`extra + datalen + 15` from `_DEXTRA_NEXT`) where the original adds them in two steps
  in place on the variable (`add r1,r3; add #7,r3; and r0,r3`): the source assigned twice, `extra = (void
  *)((_Uintptrt)extra + sizeof(struct dirent_extra) + extra->d_datalen), extra = (void *)(((_Uintptrt)extra + 7) &
  ~7)`; regrouping inside one expression folds back (populate_dirent_block).

### GCC 3.3.5 `-frename-registers` (io-media-nvidia)

A function that differs only in renamed scratch registers is not a dead end: `regrename_optimize` is deterministic
and its choices say what the source was.

- It walks the blocks in source order (it runs before block reordering) and, per block, the def-use chains from the
  last closed to the first. Each chain moves to the available register with the oldest rename tick, lowest number
  on a tie; a chain never keeps its own register. Ticks start at 0 and count renames over the whole function, so one
  different choice shifts every later one. Fix the first differing register, not the later ones.
- A call address restricted to call-saved registers (`mov.l f,r8; jsr @r8`) had its pseudo in r0, which reload
  picks when the call's value is used or just returned in r0: the callee returns `int`. An address in a low
  scratch register (`jsr @r3`) means a `void` callee. The same r0 pseudo pushes an argument out of r0: a value
  loaded into r2 and copied to r0 for `cmp/eq #imm` before such a call (`if (l && id != -1) l->notify(id, ev)`)
  means the callee returns `int` (`nv_fk_player_src_a.cc`).
  With several indirect calls, ticks make the right void/int mix hard to see: compile all 2^n combinations
  (`mp4_file_close` in `mp4_file.cc`, where trying them one at a time failed, needed three void releases out of six calls).
  The same holds for the function's own return: a small function that tests a call's result in r1-r3 (`not r0,r2`)
  and never touches r0 again returns that result. Declared `void`, its registers shift (`nv_fk_pair_ok.cc`, whose
  caller stores the r0 it gets back).
- A temporary that sits in an argument register the call doesn't seem to need (`mov.l @r11,r6; mov.l @(20,r6),r5`
  before a two-argument call) is a further argument: hard-register arguments are not renamed.
- After regrename, copy propagation rewrites a use of a copy (`mov r4,r3`, `mov r0,r8`) to the older register as
  long as that still holds the value. A use the original left on the copy (`add r3,r7` where ours has `add r4,r7`)
  came after the older register was overwritten in insn order: the argument loaded into r4 earlier because it was
  computed into a local first (`dev = self->nvma.dev;` before the call, `nedl_output_create.c`), or a field store
  moved after a store whose constant took r0 (`nvma_vip_create.cc`).
  The reverse, a copy the original reads from the parameter register (`mov r7,r11`) where ours reads it from the
  parameter's own copy (`mov r2,r11`), was made before the zero that reuses the parameter register: the initialized
  copies come ahead of the zeroed counters (`int par = bottom; int c = k; int j = 0;`). Sweep all orders of the
  initialized declarations; only one of 24 matched (`nv_h264_reflist_pick.cc`).
- A parameter whose address is taken is stored to its slot at entry; the original storing it after the next
  parameter's copy passed a local copy instead (`int key = tid; find(key)`, `nv_thread_set_prio.cc`).
- regrename sees the insns before sched2 reorders them: a later call argument assigned before a copy in the source
  (`dcmd = X; *(W4 *)m.w = p->w;`) holds its argument register across the copy, so the copy's temporaries skip it
  (`nvdsp_rm_ctl.cc`). A 16-byte struct copy instead of four element copies also drops the pointer's refs, which
  can reorder global's priorities.
  A stack argument whose chain skips an argument register that ours already holds (the original's stack value in
  r7, ours in r3 because the register argument was loaded first) was computed first: it went through an inline
  wrapper's parameter (`PayloadPkt(0, hdrlen, 0)` around `Payload(id, pkt, len, a, b)`, `nv_ps_stream_video.cc`).
  To find the first differing chain, compile with `-dn -dP` and pair each `renamed as` line of the `.rnreg` dump,
  through the insn numbers in the assembly, with the original's register; the first mismatch in rename order is
  the one to fix.
- To see the chains, ticks and available sets, build a diagnostic stock 3.3.5 (it renames like QNX's, only the
  scheduling differs) with an `fprintf` after `do_replace (this, best_new_reg)` in `regrename.c` printing `reg`,
  `best_new_reg`, `this_tick` and `tick[]` of the registers not in `this_unavailable`: `overrideAttrs` with a
  `postPatch` on `gcc-3_3_5`, built with `nix build --impure -f`. `-dn` dumps the insns the chains refer to.
  The same override works on `gcc-3_3_qnx` itself (`builtins.getFlake` on a copy of `flake.nix`, `flake.lock`, `nix`,
  `patches` and `qnx`; about two minutes on devbox): an `fprintf` of `reg_names[new_reg]` and `tick[new_reg]` in
  the candidate loop puts every chain's candidates and ticks on its `renamed as` line. The store directory copied
  back runs as `gcc/.xgcc-wrapped` with `QNX_HOST`/`QNX_TARGET` set. Replaying those lines with a changed rename
  order or an extra candidate shows which hidden difference the original had (`park/nv_vp1_dxva2_open.cc`).
  A chain that skipped the lowest-tick candidate had it as its own register before renaming (or live alongside):
  replay with that register removed from the chain's candidates, and if every later pick then matches, look for
  a source order that changes local-alloc there. Storing `cbp % 16` before `cbp / 16` was it for
  `nv_h264p_mb_cavlc.cc`.
  A candidate missing because a short value inside the chain's range holds it before renaming (renamed later, so
  it still blocks) comes back when that value is pinned elsewhere: `register int id __asm__("r3") = c->id;`
  (`nvma_chan_request.cc`; sweep the pin register).
  When picks differ in two blocks that no single ban explains, replay with the blocks walked in every order: in
  `nv_nav_next.cc` only orders with the `n <= count` arm before the `m[12]` test reproduced both, so the `if` was
  inverted (`if (!aae0()) { ...; goto check; }` first). `tools/rnreplay.py` replays a `-dn` dump
  with `ban:`/`force:`/`order:` overrides.
- Two chains that both end at one insn (the operands of a `mul.l`) are renamed in operand order: the second
  operand's chain first. Local-alloc gives the operand computed later r1 and the earlier one r2. When neither
  `a * b` nor `b * a` gets both the operand order and the registers, compute one operand into a local first and
  write the product in the other order (`int hp = h + 1; fh = (2 - fmo) * hp;`, `nv_h264_bsp_slice.cc`).
- A chain never keeps its own register, so the register reload picked matters too: reload gives its spill registers
  (r0-r3 on SH) out round-robin over the whole function (`allocate_reload_reg`, `last_spill_reg`), and one reload
  more or less earlier in source order turns the rotation. An `fprintf` before `return set_reload_reg (i, r)` in
  `reload1.c` prints the picks per insn. The stock `-dg` dump already lists them (`Spilling for insn N` / `Using reg
  R for reload K`) with the register dispositions; pseudos missing there live in the frame.
- Before chasing the rotation, diff the end of the function: a value the original keeps in a call-saved register
  but ours stores to a parameter's frame slot is regmove reusing the parameter's dying pseudo as an add's
  destination (`-dN`: "Fixed operand 1 of insn N"). A `T *const` parameter (unchanging pseudo) blocks that, and the
  whole allocation shifts back (`FUN_080f5400`). The same goes for a parameter kept in a call-saved register: an
  `add #N` in place on it before its last use, where the original copies it to a scratch register first, or two
  parameters in each other's registers, is fixed by `T *const` (`nv_asf_codec_name.cc`, `dvd_auth_title.cc`).
  Trying it on every pointer parameter is cheap and worth doing first. In SjLj functions it also fixes a
  function-context setup scheduled in the wrong order (`Register` loaded first, into r0 or r2), a call-site `#1`
  store one or two slots early, and the entry spill order of the parameters, which follows which of them are
  unchanging (`nv_desc_content.cc`, `nv_spu_scope_open.cc`, `nv_proxy_calls_3.cc` with `const int a`).
- Two call-saved pseudos in each other's registers (`m` in r10, `r` in r9) follow global's priority, which weighs
  refs by block frequency: a pseudo used mostly inside an `if` body loses to one used mostly at entry when the body
  is unlikely. A `__builtin_expect(x, 0)` on the right operand of the condition (`err >= 0 &&
  __builtin_expect(p->sink != 0, 0)`) swaps them; check that the block layout still matches (`mpgdec_configure.cc`).
  Both are cheap to try mechanically: one `__builtin_expect` per condition and per `&&`/`||` operand, `*const` per
  pointer parameter, and a short list of `-fno-*` flags, keeping the best variant and repeating, turned a dozen
  io-media-nvidia parks into matches.
- A store the original issues before a constant load whose store comes later in the source (`bits[0] = 0;` ahead
  of `mov #1` for `count = 1;`) is a tie the scheduler broke by source order: the first store had a dependence on
  the second. Putting the second field in an anonymous union (alias set 0) gives it that dependence
  (`mp4_j2k_bpcc_create.cc`).
- The reverse, loads of one struct the original hoists above stores through a pointer to another, needs the stored
  fields in a different alias set: `long` for the fields whose stores sink below the loads, `int` for those that stay
  ahead of them (`nv_h264_dpb_init_pic.cc`). With the dependences right, the order of a block of independent field
  stores is cheap to find by a permutation sweep (random swaps, keep the lowest diff count).
  Stores to a stack struct that sched2 places after the next block's test and constants also moved there once the
  fields were `long` (`nv_h264_bsp_feed.cc`).
- A byte store that uses the raw `mov.b` load register where ours stores the zero-extended local (or keeps an
  `extu.b` copy alive) was written straight from memory: `p->data[p->size++] = buf[i]` through a pointer local. An
  inline setter with an `unsigned char` parameter, given `b` or `buf[i]`, stores the extended value
  (`nv_h264_bsp_feed.cc`).
- Zero-initialized locals that live in stack slots get their slots in declaration order but their stores in
  assignment order: `int ba, sa, ...;` then `bc = 0; bb = 0; ...` reproduces a store order that does not follow
  the offsets (`park/nv_h264_nbr_abc.cc`). A spilled loop local whose slot sits below the locals set before the
  loop was declared at the top of the function, ahead of them (`park/nv_h264_intra4x4_mode_mbaff.cc`).
- An argument evaluated in an inlined helper can only be ordered through the helper's parameter order: a size
  constant loaded before the address of a stack local means the size parameter comes first
  (`NvRead(sizeof(T), cur, v)`, `nv_asf_priorities.cc`).
- A constant argument loaded ahead of `this` (`mov #0,r6` before `mov r9,r4`), where argument order can't move it,
  is the high word of a 64-bit argument: `seek(long long)` called with a 32-bit offset (`nv_vts_pgcit_find.cc`).
- A pseudo that can't get the hard register the original gave it is often in a hard-register conflict. Local-alloc
  pseudos count as hard registers in global's conflict list (`-dg` top: `;; N conflicts: ... 0 1 4`). An `int` callee
  whose address local-alloc put in r0 while a value is live keeps that value out of r0. Making the callee `void`
  fixed it (`FUN_080f5d20`).
  The converse: a pointer that global gives r3 where the original has r7 lost r3 to a local-alloc pseudo in the
  original. Header byte stores through pointer locals (`unsigned char *c1 = c + 1, *c2 = c + 2, *c3 = c + 3;`)
  keep three addresses live at once and moved it (`park/nv_vp1_dec_i.cc`).
- SH runs no first scheduling pass, and sched2 breaks ties by the original insn order. A store to a field past
  offset 60 gets its `add #64` base when the address is expanded, before the stored value: `p->b = val != 0;` gives
  `add #64` ahead of `mov #-1` (negc). The original's `mov #-1` first means the value was computed into a
  temporary before the store (`int on = val != 0; p->b = on;`, `FUN_081e7fa0`).
- When equal priorities tie, sched2 prefers the insn with more dependents (`rank_for_schedule`; `-fsched-verbose=5`
  prints each insn's priority and dependents). A store that the original issues ahead of stores earlier in insn
  order, though regrename shows it closes last, has an extra dependent: a store of `r0` before a call to a `void`
  callee gets an anti dependence on a later `mov rN,r0` (an `int` callee sets r0 itself and takes that use over).
  The callee being `void` plus one swapped store fixed `nvma_subpic_create.cc`.
- `mov rN,r0` right before the epilogue is a result variable returned once (`ret = X; goto out;` ... `out: return
  ret;`). Plain `return X;` statements load r0 directly.
- A `mov #0,r0` in the prologue that later blocks store as their literal 0s, in a function with no result load
  before `rts`, is `int rc = 0;` at the top and `rc = last_call(...); ...; return rc;`: CSE reuses `rc` for the
  0 constants, and `rc` gets r0 from the returned call (`dsp_ti_send.cc`). With r0 taken, offsets past the
  displacement range go through an `add` instead of `@(r0,rN)`.
- A two-case `switch` whose last compare branches to the default (`cmp/eq #2; bf default`, case 2 falling through)
  is `switch (__builtin_expect(v, 2))`; plain `switch`, `if` chains and case orders all fall through to the
  default (`nv_vplay_scope.cc`).
- `r >= 0 || r == X` that the original tests with two branches (`cmp/pz; bt; cmp/eq; bt`) is the negated
  `if (__builtin_expect(r < 0, 0) && r != X) { ...; return 0; } return 1;`; written with `||` it goes branch-free
  (`not`/`shld`/`movt`), and in SjLj code a label in front of the next call re-stores the call-site number.
- SjLj call-site numbers count up from the last cleanup region in the source: the first scope gets the highest.
- An argument register loaded with the call-site number (`mov #1,r5; mov.l r5,@(16,r15)`) right before a call need
  not be an argument: when ours adds a second `mov #1,r5`, drop the int parameter (`set(float)`, `nv_dev_fwd23.cc`).
- In SjLj code every pseudo lives in the frame and its loads are reloads, inherited along fall-through edges. A
  value the original tests in r4 and then passes as the call's `this` with no second load had its reload in r4
  already; ours reloads into r2 and loads the argument again. A `register T *p __asm__("r4") = ...;` local, passed
  on to the callee by value instead of re-read from memory, gives that (`nv_dev_fwd8.cc`, through `fo_scope_r`).
  The occupy block did nothing here.
- In SjLj code a call that may throw ends its basic block, and regrename's ticks run per block, so an identical body
  whose later blocks (loop test, epilogue, landing pad) rename one register off can mean a library call that the
  original had nothrow: `printf` only through the `namespace std` form (`nv_ps_stream_dts.cc`). `-dn` lists the
  renames per block.
- A loop over two local arrays with one shared index register (`@(r0,r8)`, `@(r0,r4)`) reads them through pointer
  locals; indexing the arrays directly makes loop.c walk one pointer and reach the other at a fixed offset
  (`nv_ps_stream_ac3.cc`, where the pointers' declaration order picks their registers).
- An SjLj function that reloads a frame-resident parameter after a test (`mov.l @(56,r15),rN` again) wants an early
  `if (!x) return 0;` rather than the body inside `if (x) { ... }` (`nv_dev_fwd21.cc`).
- When a variable is live across a call in an SjLj function, its frame slot order follows declaration order: declare
  the result before a pointer fetched earlier to swap their slots.
- In an SjLj function the return value has the lowest frame slot, below `this` and the parameters, when the source
  uses `return X;` statements; a result variable declared at the top gets a slot after the parameters. The error
  constant stored to that slot ahead of the test that returns it (`mov.l rN,@(44,r15); cmp/hi; bt end`) is
  ifcvt's doing, not an assignment before the `if`.
- A 1-bit bitfield set with `and #127; or rM` (the constant in a register) went through an inline setter
  (`void set(bool b) { f = b; }` called with `true`): its parameter is a pseudo when expanded, so the insert keeps
  the mask; `f = 1` gives only the `or`. `mov.b` access needs a pointer to a 1-byte struct; a bitfield member of a
  4-aligned class is read and written with `mov.l`.
- A derived class reuses a non-POD base's tail padding: pad the base to its real size (`unsigned short x10;`
  after a 2-byte member at +8) or the derived members move down.
- With a guard object (scoped lock), each `return` gets its own destructor call and the call-site pass resets at
  every label: a destructor call reached by fall-through keeps the previous number, one behind a join label
  re-stores `-1`. Which exits store and which don't gives the return structure: early `return`s versus nested `if`s
  (`nv_sprm_regs.cc` timer functions, `nv_vtsi.cc` `load_ptt`).
- SjLj functions keep every pseudo in the frame, in pseudo order, so the slot offsets give the declaration order.
  The exception-pointer slot is made at the first cleanup: a loop counter whose slot sits below it was declared
  before the first destructible local (`unsigned i;` at the top of `nv_uni_media_type`), not in the `for`.
- Two parameter stores at entry in reverse order (`mov.l r5,@(4,r10)` before `mov.l r4,@(0,r10)`): the first
  parameter is a reference (or `T *const`). Its unchanging slot has no output dependence on the function-context
  stores, so sched2 gives the store a lower priority than the second parameter's. In a member function `this` is
  unchanging already: stores in parameter order there mean the next parameter is `T *const` too
  (`nv_desc_registration.cc`).
- A field store that the original issues later than its value would rank, ahead of an SjLj call-site store, is a
  `const` member set by a constructor's mem-initializer: unchanging, so the call-site store has no output dependence
  on it. Construct in place with an `operator new(size_t, void *)` declared without `throw()` (or with an extra tag
  parameter where `<new>` is included): a `throw()` one tests the pointer for null.
- A C2/C1 constructor pair of a class with a virtual base (C2 takes the VTT in r5, reads a vbase offset off the
  vptr; C1 inlines the vbase constructor and passes `_ZTT+4` on) matches as an out-of-line constructor of the real
  hierarchy (`nv_sbc_dsp_ctor.cc`). The VTT indices follow from which bases have virtual bases, so read the base
  list off the `__vmi_class_type_info` and the VTT; the vtables only need the right address-point offsets, so pad
  each group with dummy virtuals to the firmware slot count. Leaving the key function (the first non-inline virtual,
  e.g. the destructor or `CDemuxBts::Notify`) declared but undefined keeps the class's vtable, VTT, construction
  vtables and implicit D1/D0 out of the object; bases whose virtuals are all inline (`INvRefCount`) go in a
  `#pragma interface` header so their vtable and destructors aren't emitted as linkonce. `.set` `_ZTV` to the
  start of the group (vbase and vcall offsets included) and `_ZTT` to the VTT. The C2 landing pad that only resumes
  is the vbase cleanup of the in-charge clone.
- The prefix of such a vtable group is one vcall offset per virtual function of the virtual bases (a nearly empty
  virtual base shares the primary vptr), then the vbase offsets, offset-to-top and typeinfo: the vbase offset the
  constructor reads (`mov.w #-192` plus `@(44,rN)` is -148) gives the count, and `_ZTV` is the address point minus
  that prefix. A concrete class whose interface base is all pure virtuals needs the overriders declared (not
  defined) before `new` of it compiles (`nv_file_handle.h`).
- In SjLj code, where gcse is off, a loop that recomputes `&member` and other invariants into a fresh frame slot per
  block was a `goto` loop; `for`/`while` lets loop.c hoist them and the frame comes out smaller.
- In a destructor a virtual call on `this` is resolved statically (a literal `jsr`); a call through the vtable came
  from an inline helper of a base class. A call-site store before a lock's constructor or destructor means it may
  throw: declare it without `throw()` (`nvti_audio_destroy.cc`).
- A scoped pointer that resets itself after deleting writes `delete p; p = 0;` without its own `if (p)`: the explicit
  test lets CSE turn the next call-site 0 into `movt` (`nvti_audio_create.cc`).
- A call-site `#1` stored as `sett; movt` right after a smart pointer is zeroed, before the call that fills it
  through `&p`, is NvPtr's `operator&` asserting `m_pT == 0`: the folded compare leaves T set, and CSE takes the 1
  from it (`nvti_audio_cb_submit.cc`).
- Linkonce template instances with landing pads (`std::map::insert_unique`) leave their LSDAs in
  `.gcc_except_table` after `-linkonce=` drops their code; bind the object's own LSDA with
  `-lsda=<mangled function>=d_<address>` instead of `.gcc_except_table=`.
- A library template call with no call-site store (`map::lower_bound` inside an inlined `operator[]`) while its
  neighbours have one was compiled after that template in the same unit, which marked it nothrow. Make the
  function a member template, explicitly instantiate the library template and then `<0>` of it, and keep only
  it with `-linkonce=<mangled>=FUN_x` and `-lsda=FUN_x=d_...` (`demux_asf_video_conf.cc`).
- A constructor landing pad that holds the base's whole destructor (vptr stores, member destructors, the base
  classes' destructor calls) had an inline `~Base() {}` written in the class. The implicit destructor is not
  inlined there: q3.3 emits it as a linkonce function and calls it, and the pad's call-site numbers come out lower
  by the calls it would have held (`nv_dsp_audio_base_ctor.cc`).
- An implicit destructor that inlines a member's destructor, where the original stores the member's `this` to its
  slot and reloads it and ours keeps it in a register, wants the member's real classes: implicit destructors and
  `const` members as the matched sources of that class have them, not stand-ins with `~T() {}` (`nv_state_dtor.cc`).
- Before taking a lone C1 for an inline constructor, look for its C2: an unused C2 is referenced nowhere, so it is
  the function just before C1 that takes the VTT in r5 (`FUN_080f4d40` before `080f5060`). A class whose destructor has
  only D1/D0 (no D2) has an implicit or inline destructor, emitted as linkonce copies because the vtable needs them.
- q3.3 puts every thunk, and every inline function or implicit destructor it emits, in its own `.gnu.linkonce.t`
  section, and ld places an object's linkonce sections after all of its `.text`, in the order the sections first
  appear in the assembly. Thunks at the end of a unit, behind its `__tcf_*`, are linkonce copies made right after
  their functions, not functions emitted late; a matched object keeps them out with `-linkonce=` when they are in
  another object. Deferred inline functions come out at the end of the file in the order they were deferred (an
  implicit destructor when first used), each followed by its thunks.
- In a split build, a family of linkonce constructors and destructors scattered over many units comes from one source
  of out-of-line `X::X() {}` / `X::~X() {}` mapped by name: where both identical copies survive, the one a derived
  class calls is C2/D2. A virtual declared and left undefined as the first in each class keeps the vtables out.
- To emit a class's implicit D1/D0 with nothing else, make every virtual inline (no key function) and explicitly
  instantiate a template that constructs it in place (`template <int N> void mk(void *p) { new (p) X; } template
  void mk<0>(void *);`): the constructor, vtable and `mk` are linkonce and `-linkonce=<D1>,<D0>` keeps only the
  destructors, in vtable order. Constructing a concrete subclass instead emits D0 first. An interface member whose
  vptr store shows in the destructor needs an inline virtual destructor in the interface and an explicit inline
  one in the member class; an implicit one is called out of line.
- Constructing the class can spoil its destructors: the constructor's cleanups inline many string destructors, an
  inline that fails there marks the callee `DECL_UNINLINABLE` for the rest of the unit (`inlinable_function_p`),
  and the destructors then call it out of line (a member's destructor, or `__gthread_mutex_lock` emitted as a
  static function in `.text`). Reference the vtable instead: `extern char v[] __asm__("_ZTV<class>"); template <int
  N> void *r() { return v; } template void *r<0>();` marks the vtable used, so it and the destructors are emitted,
  with no constructor (`nv_netdir_packets.h`, `ND_VTABLE`). A destructor that only matched under a raised
  `-finline-limit` was this. Destructors without an EH region come out after those with one, so a class with no
  SjLj destructor goes last in its object or alone.
- Which inline calls stay calls is g++ 3.3's throttle (`inlinable_function_p` in `tree-inline.c`): a callee of
  more than 13 statements (`DECL_NUM_STMTS`, every `add_stmt`, 10 insns each) is refused once
  `300 - (10 * (sum + n) - 600) / 32 < 10 * n`, where `sum` is the statements already inlined under the current
  top-level call. A callee's count joins `sum` before its body is walked, and a constructor's member cleanups are
  walked right after each member, a destructor's member destructors in declaration order (so the last member is
  walked last). Bigger callees are refused earlier, so `sum` is pinned between the limits of the calls that stay
  inline and those that don't. For diagnosis, a cc1plus patched to print each expansion and refusal with `n` and
  `sum` (not used by any build) shows the walk; a probe file gives a class's counts (`CNvBinarySerializer :
  virtual INvSerializer` with implicit members: constructor 15, destructor 20). The real `__gthread_active_p`
  counts 6 statements, the `&pthread_create != 0` stand-in 5. To keep 6 without its `.rodata` static, rename the
  header's copy (`#define __gthread_active_p x` around `<bits/gthr.h>`) and redefine it with a `void *const` local
  (`nv_conn_req_info.cc`). io-media-nvidia can't place `.rodata=` below 0x82c31d8: the library objects in
  `link.txt` claim that address, so every earlier `.rodata` is one asm unit and the object's lands at the end.
- `.gcc_except_table` follows assembly order, not `.text` order: linkonce functions compiled before the `.text`
  ones have their LSDAs first although their code is last. The io-media demux units have the implicit D1/D0 LSDAs
  before the constructor's, so such a destructor can't go in its own object behind the others.
- An implicit destructor whose call-site numbers run one higher than ours, with one member's cleanup in the landing
  pad stored under a nonzero call site where ours has 0, held some members in a nested struct: its own implicit
  destructor adds the region. Group the members by the offset the original spills (`nv_fsr_dtor.cc`: the leading
  `long long` and two vectors). A vtable whose second vptr lands further in has more virtuals than declared.
- The SjLj exception pointer is a pseudo made at the first exception-spec handler or cleanup end, and spilled
  pseudos get frame slots in pseudo order, so where its landing-pad spill sits shows how early it was made. An
  interface base constructed inline in a constructor or a `new` gets an implicit `throw()` constructor whose
  `__cxa_call_unexpected` handler makes it at once (`-dr` dump): when the original spills it last, the interfaces
  belonged to an out-of-line base (`nv_spu_dec_ctor.cc`: `CMedia : CNvThread, If1, If2`, not
  `gs_Spu : CMedia, If1, If2`); a base without a declared destructor also inlines its implicit one into the landing
  pad.
- In SjLj code, a temporary destroyed once before an error test (`if (ret < 0) return ret;`) had its own block
  around the call; declared in the enclosing scope it is destroyed on both paths. Two zero registers stored to
  adjacent words are one `long long` member. An error return reached through a new `bra` trampoline where the
  original's branch goes straight out or reuses another block's `bra` took `__builtin_expect(ret < 0, 1)`
  (`nv_file_dvd_open.cc`).
- Stock 3.3 emits an inline virtual destructor's D1 before D0 (vtable order). An original with D0 first takes two
  cobjects lines on the same source, each keeping one with `-linkonce=` and binding its LSDA with `-lsda=`
  (`daudio_encoder_dtor.cc`). A `.gnu.linkonce.t` address on the cobjects line does not reorder code.
- A field store that the original keeps ahead of unrelated stack-slot loads, or a pointer load it keeps behind
  such a store, where sched2 moves ours freely: the field has alias set 0. A member reached through a union
  (`union { Play play; };`) gets it without `-fno-strict-aliasing`, which would pin every other load too
  (`nv_cdda_src_read.cc`, `nv_cdda_demux_read.cc`).
- An out-of-line `tst`/branch after a clamp (`cmp/hi; bt; bra cold`, the cold block testing for zero and jumping
  back) is `if (n > max) n = max; else if (n == 0) { ... }`; two plain `if`s test zero inline after the clamp.
- A constant loaded at the top of a block, long before the store that uses it (`mov #1,r2` ahead of the first
  field store), is a variable with two assignments (`int mode = 0;` ... `mode = 1;`): local-alloc sinks the
  initialisation of a pseudo set once and used once to its use, and a second set stops that. The early load keeps
  its register out of the chains it overlaps, which turns the rename rotation for the whole block. The `.rnreg`
  dump (`-dn`) lists the chains and picks per block. Local-alloc hands out r1, r2, r3, r7 in priority order
  (`log2(refs) * refs / length`), so two stores through one `add #64` base placed next to each other give the base
  a short life and a lower register than the zero the other stores share (`dsp_ti_codec_init.cc`).
- A 0..255 clamp in a loop whose original keeps 255 in a callee-saved register (loaded once before the loop) and
  branches `mov #0,rq; cmp/pz p; bf; cmp/gt r255,p; mov p,rq; bf; mov r255,rq` is an inline helper with the bounds
  as parameters (`static inline int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }`,
  `clamp(p, 0, 255)`): the parameter copy is a movable invariant. The same `?:` written inline reloads 255 in the
  loop, and `p > 255 ? 255 : p < 0 ? 0 : p` hoists it but turns the `< 0` arm into `movt; neg; and`
  (`nv_weighted_pred.cc`).
- When a loop variable takes the wrong callee-saved register because global's priority
  (`floor_log2(refs) * freq / live_length`) ranks it on the wrong side of a pointer, lengthen its live range with
  locals that cost no code: constants a compare can't take as an immediate (`int five = 5; i <= five`) and function
  pointers for calls (`fn_t f = callee;`) stay pseudos set at their declaration, get no register when all
  callee-saved ones are taken, and reload rematerializes them at the use and deletes the init. Declare them right
  after the counter; hand-stepped pointers declared after them, in the order wanted, replace loop.c's givs.
  `__builtin_expect` shifts the window through the block frequencies (`nv_h264p_sps.cc`).
- regrename walks blocks in their order before bb-reorder, which is source order, so where a block sits in the
  source sets the ticks every later block renames with, even when the final layout is the same. When rename choices
  drift from one block on, compare the firmware's registers in the cold blocks (trace inits, error paths) with
  ours to read off which renames came before them, then move statements between the arms of an `if`/`else` chain
  and the code after it. In `h264dec_configure.cc` the codec check sits in the baseline arm and the success path
  after the whole profile chain; with it inside the baseline arm the ticks were off by two renames. A cold `else`
  arm whose register (`jsr @r0`) shows it renamed before the `then` arm's chains is the inverted test with the arms
  swapped: `if (!mode) fini(r); else { ... }` (`nv_spu_render_reset.cc`).
  A cheap test: replay the dump with the `else` arm's blocks walked first (`tools/rnreplay.py order:`). The
  weighted prediction's average arm renamed into r3/r10 first in the original, which kept the hoisted `o0` load out
  of r3 in the other arm's preheader; `if (logwd < 0) { average } else { weighted }` matched (`nv_weighted_pred.cc`).
- An `inline` library template the original calls out of line with no SjLj call-site store in front (`make_heap` in
  the `priority_queue` constructor) was past the inline budget there and already known not to throw. A copy of the
  container that calls an undefined template declared `throw()`, bound to the firmware function with `.set`, gives
  the call and keeps it in the previous call's region (`au_clock_class.h`). The same goes for a member destructor
  called in a landing pad without a call-site store: declare it `throw()`.
- A loop invariant (`mov #-31` of an `r >= 0` test) that sits above the branch of a test before the loop came from
  a preheader ending in a jump: ifcvt's `find_if_case_1` moves such a block into the test block, and only a rotated
  `while`/`for` condition gives the preheader its jump to the exit test. With a call in the condition
  (`while (--n != 0 && f(&c) >= 0 && c != 0) *d++ = c;`) jump.c doesn't duplicate the test, and bb-reorder lays it out
  at the top again, so it looks like a `for (;;)` with `break`s, whose preheader falls through (nv_stream_rd_str).

- A call result tested as a value (`mov #-31; shld; tst; bt`) where a plain `r < 0` gives `cmp/pz` is a flag
  local assigned more than once (`bool f = failed(r); if (f) return r; ... f = failed(r2); if (f) ...`): a
  single-use flag combines into the compare (`nv_conn_pos.cc`).
- `mov #0,r0; cmp/eq #1,r0` in a test that can never pass is a local initialized to 0 and never assigned again
  (`int timeout = 0; ... && timeout == 1`): with -fno-gcse the merge block after an `if`/`else` does not know its
  value, and reload rematerializes the constant at the use (BssHspgw_TimeoutConnect).
- A zero stored through a callee-saved register that just held a dead pointer local comes from assigning the local
  first: `e = 0; c->entry[0] = e;`; with a plain `c->entry[0] = 0;` the zero gets its own register.
- Bitfield loads and stores take the widest mode the outermost object's alignment allows: a 16-bit bitfield word
  inside a 4-aligned class is read with `mov.l`. A pointer to the word's own struct type (`W *w = (W *)&regs[n];
  w->f = v;`) gives `mov.w`. A bitfield store also masks the value (`and #1`), and a run of them keeps every intermediate
  store; a single load/store chain with an unmasked insert
  of a `bool` with `shll8; shlr2`-style 16-bit shifts is `(w & m) | (unsigned short)(b << n)`. QNX's SH g++ makes
  `bool` 4 bytes.
- Zero stores to a local's fields interleaved with their address `add`s (`mov.b r6,@r7; add #5,r2; mov.b r6,@r2`)
  where ours computes the addresses first came from the local's inline constructor
  (`T() : len(0) { data[0] = data[1] = data[2] = 0; }`), not from assignments after the declaration
  (`nv_desc_ts_desc.cc`).
- A 16-byte struct copy into `this` whose first word pair loads in the other order before a tail call
  (`mov.l @(4,r6),r0` first) had a callee returning `int`: the call-address pseudo takes r0 and turns the copy's
  register choice (`nv_spu_render_set.cc`).
- The vtable stores of an inline destructor load each secondary vptr as its own literal only when its offset from
  the primary is out of `add #imm` range; otherwise CSE derives them from one base. Pad the base classes with dummy
  virtuals until the vptr offsets match the firmware's literals (`nv_ats_obj_dtor.cc`).
- Three SjLj destructors in a row with identical first two bodies are an out-of-line virtual destructor's D2, D1
  and D0, emitted in that order. Declare a dummy non-inline virtual ahead of it so it isn't the key function and
  the vtable stays in asm, then `.set` the `FUN_` names (`nv_file_cache_dtor.cc`, `nv_spu_dec_dtor.cc`).
- One-byte stack slots packed right above the SjLj function context, one per call (`&c` at 44, 45, 46), are
  temporaries bound to a `const T &` parameter (`q.put(i, -1)` with `put(const unsigned char &, int)`); block-scope
  `unsigned char c = i;` locals go below the context and shift it (`nv_h264dec_pool.cc`). Fields stored with
  `this` reloaded between queue members are the class's own (`q0(20), last0(-1)`), not a wrapper's.

- A virtual-base constructor that resists hand-written vptr and VTT stores matches as the real hierarchy, with its
  destructors (`nvti_atapi_ctor.cc`). Declaring an inherited override (`AddRef`) before the destructor makes it the
  key function: the vtable, VTT, construction vtables and the base's linkonce destructors, LSDAs included, stay out.
  Read the members off the landing pad, not the body: a POD-looking word that the pad tests, calls through one
  vtable slot and then zeroes is a release-style smart pointer (`if (p) p->Release(); p = 0;`), and leaving it a
  plain `int` makes the frame two slots short. A secondary vptr literal a few words low (the `this + 8` vptr
  8 bytes before the firmware's) counts the primary vtable's slots: add overriders or new virtuals until it lands
  (`demux_raw_ctor.cc`).
- A `new (std::nothrow)` create whose allocation and result frame slots come out swapped takes the out parameter as
  the base interface (`INvAtapi **out`) and tests through it: `*out = new (std::nothrow) X; if (*out == 0) return E;`.
- A template base constructed inline (`CNvWorkerThread<T, 32>` in a derived constructor) emits its vtable and
  implicit D1/D0 as linkonce; `-linkonce=` drops the code but their LSDAs stay. `extern template struct
  CNvWorkerThread<T, 32>;` keeps them out (`dsp_health_monitor.cc`).
- Implicit D1/D0 of a template class (`CNvWorkerThread<Q>`) come from an explicit instantiation
  (`template struct CNvWorkerThread<Q>;`), kept with `-linkonce=name=FUN_x` and their LSDAs bound with `-lsda=`.
- Standalone libstdc++ helpers (`std::fill`, `__uninitialized_copy_aux`, `vector::_M_allocate_and_copy`) match from
  the shipped headers by explicit instantiation (`namespace std { template S *__uninitialized_copy_aux(...); }`)
  where a hand-written copy misses on registers. Try every iterator form (`T *`, `iterator`, `const_iterator`): each
  is its own copy in `.text`. `extern template` on a callee keeps its LSDA out. `<string>` puts gthreads'
  `__gthread_active_ptr` in `.rodata`; the `fr_gthr_` macro (`demux_mpgps_ctor.cc`) avoids it. When the layout
  exports the instantiation's mangled name (weak), keep that name (`-linkonce=<name>` without `=FUN_x`): renamed,
  its callers bind to libstdc++'s copy through a new PLT slot and the image grows. A `.set` to `FUN_x` needs a
  `FUN_x` symbol (asm unit or renamed linkonce); a function already in C under its mangled name is reached by that
  name ("FUN_x is not in a unit").
- Runs of library template code are found fastest by compiling candidate instantiations (`erase`, `_M_insert_aux`,
  `_M_fill_insert`, the uninitialized helpers, over element types of the right size) and comparing each with every
  asm function of similar size. Every class type gets `__false_type` from 3.3's `__type_traits`, so POD-struct
  vectors use the element-wise loops (`vec16_vec12_ops.cc`, `nv_netdir_vec_helpers.cc`).
- A run of `std::sort` helpers (`__final_insertion_sort` through `make_heap`) whose loops keep the iterator in two
  frame slots, or that hand-written pointer versions miss on frame size and inlining, was sorted through a
  `vector::iterator` (`__normal_iterator`), not a pointer: instantiate `std::sort` on the vector iterator and keep
  the helpers with `-linkonce=`. The inlining then comes out as the original's, down to static
  `__gthread_mutex_lock`/`unlock` copies in `.text` and an out-of-line element destructor. Bind each LSDA with
  `-lsda=`, since the unit's other linkonce copies leave tables between them (`sv_ent_sort.cc`).
- A table in a run of template LSDAs that no code points at belongs to a linkonce copy that lost the link to another
  object's: instantiate it in its place and drop its code with `-linkonce=` so the table stays
  (`nv_netdir_vec_helpers.cc`). `-linkonce=name=FUN_x` renames only the definition: a kept function called by
  another in the same object keeps its mangled name and gets `.global FUN_x` / `.set FUN_x, name` instead.
- A member destructor inlined into the enclosing destructor while out-of-line D2/D1 copies sit in `.text` is an inline
  destructor in the class; the copies are plain functions calling `p->~T()` (`nv_es_info.cc`).
- To keep a derived class's vtable in asm while defining its overrides, declare an undefined `virtual void key();`
  first in the derived class: it becomes the key function, and as a new virtual it takes a slot after the
  inherited ones, so the overrides keep their slots (`nv_netfile_cmd.cc`).
- Packet-style code with an `INvBuffer`-like interface: `p += 4; put(x, p);` and `put(x, p + 4)` give the same
  code until a string length is involved, where only one of them schedules the `this` copy and the address add
  right; try both (`nv_netdir_cmd.cc`).
- A virtual call through the vtable in a constructor body was made from an inline member of a base
  (`void Start() { Create(0); }`): `this->Create(0)` written in the constructor itself is resolved statically
  (`nv_file_cache_ctor.cc`).
- Two `if`/`else` arms that each end in the same test, where cross-jumping merged only the last few insns (the
  arms keep different registers up to a shared `sts macl`), had the test written out in each arm with its own locals;
  one shared test after the `if` gives a single copy (`nv_h264_ctx_nbr_cr.cc`).
- In a SjLj destructor's landing pad, a ref-pointer release (`if (p) { p = 0; t->Release(); }`) laid out out of line
  where the original keeps it inline was written `T *t = p; if (t) ...` (`nv_dev_dtor.cc`).
- A frame-slot store of a pointer parameter that the original issues before a load through that pointer, where
  ours loads first, means the load had alias set 0: g++ 3.3 gives no alias set to classes with virtual bases
  (`ok_to_generate_alias_set_for_type`), so a vptr load through such a class conflicts with the slot store.
  Deriving the interface from an empty virtual base fixes the order without changing the vtable slots
  (`nv_netdir_shared_folder.cc`).
  The same holds for a `new`ed object: its pointer's frame-slot store ahead of the vptr load needs the class to
  have a virtual base (`nv_pc_create.cc`). Fields read through an object with a virtual-base member get alias
  set 0 too, so their loads stay behind every store; loads that the original hoists above the copies' stores were
  read through a reference to the member struct, with element types that differ from the destination's
  (`unsigned long` into `unsigned`, `nv_conn_req_info.cc`). A constant stored to a SjLj slot after the flag it depends on is
  loaded, with the slot base reused for the other arm, is `if (!flag) x = a; else x = b;`, not `x = a; if (flag)`.
- A function whose request and response objects share one landing pad, with call-site 0 (must not throw) around
  a member destructor in the pad, declared both locals in one inner block after the early returns; separate blocks
  or function-scope locals give one pad each (`nv_conn_req.cc`). A vptr store that the original keeps ahead of
  unrelated stores is alias set 0: put the vptr in a one-member union (`union { void *vt; };`) in the base.
- A two-word field copy that keeps its word order across neighbouring copies (`mv->v[0] = m->v[0]` interleaved
  with loads) is an array member (`int v[2]`); two scalar members get reordered (`nv_h264_mv_nbr.cc`).
- A test tail shared by two arms from the `sts macl` on (each arm multiplies its own index) was written out in each
  arm and merged by cross-jumping; one tail after the `if` multiplies once. `mov #0,r0` ahead of a branch to an
  earlier `rts`, with `bra` to the `mov #1,r0` before it, is `if (!x) return 0;` nested in the arm and one `return
  1;` at the end; `goto yes` or a final `if (x) return 1; return 0;` inverts or flattens it (`nv_h264_ctx_mb16_left.cc`).
- A container's out-of-line template members (`_M_fill_insert`, an `erase` past the inline budget) are bound to the
  firmware copies by declaring explicit specializations and `.set`ting their mangled names: the object then emits
  neither the template code nor its LSDA. The same works for an inline callee the original calls out of line,
  e.g. a temporary's `~basic_string()` (`nv_netdir_find_first.cc`).
- A field past the displacement range addressed from a base that isn't the usual split (`mov.w 0x1c0` and
  `@(28,r0)` for 0x1dc, where GCC picks 0x1bc and `@(32)`) belongs to a member struct at that base
  (`demux_mp3_ctor.cc`). A dead argument register load before a member constructor call (`mov #1,r5` for a C1
  that only uses `this`) is a constructor argument it ignores (`CNvStreamDevice(int)`).
- An explicitly instantiated template constructor or destructor emits both clones (C1/C2, D1/D2), and the
  dropped clone's LSDA stays in `.gcc_except_table`. To emit only C1 and D1, instantiate a template user instead:
  a placement `new (p, 0) T(n)` through an `operator new(unsigned, void *, int)` without `throw()` and an explicit
  `q->~T()`, each in its own explicitly instantiated function template (`nv_video_ipc_queue.cc`).
- With `-nopad`, a `.text` that ends short of 32 bytes before the object's kept linkonce sections is followed by
  zeros where the firmware has nops: end the `.text` functions with `__asm__("\t.text\n\t.p2align 5")`
  (`nv_video_ipc_dtors.cc`).
- A class with a virtual base whose overrides are followed, after all of the unit's `.text`, by a run of virtual
  thunks (`this += vptr[-12 - 4 * slot]`, then a jump) is one object: the thunks are the linkonce copies made with
  each override and come out in the same order. With the destructor declared and left undefined (the key function),
  nothing else is linkonce, so no `-linkonce=` is needed; `.set` each `FUN_` thunk name to its
  `_ZTv0_n<12 + 4 * slot>_...` symbol. A base parameter the overrides pass on (`r5`..`r7` kept across the checks)
  is part of the base signature even when the base ignores it (`nv_uop_audio.cc`, `nv_uop_video.cc`).
- Guard functions with two checks (`if (!a) return E1; if (!b) return E2; return f();`) whose `E1` block loads its
  constant and jumps into the `E2` block's epilogue: `if (__builtin_expect(a, 1)) { if (__builtin_expect(b, 1))
  return f(); return E2; } return E1;`. The flat `if`s, with or without `__builtin_expect`, let ifcvt load the
  constants into `r0` ahead of the branches (`nv_uop_video.cc`).
- A `switch` of `return`s whose out-of-range test (`mov #0,r0; bt`) jumps to one case's `rts` instead of the last:
  that case is written last in the source, whatever its place in the jump table (`CUopVideo::mask`).
- A literal that the compare tool shows as 0 where the firmware has a data address is an unresolved name, not a code
  difference: an `_S_empty_rep_storage`, vtable or typeinfo the object references needs its `.set`. A class with a
  virtual base has its address point past the vbase offset, so its vptr literal is `_ZTV + 12` (or more with vcall
  offsets), not `+ 8`.
- An implicit `operator=` of a struct whose members' assignment the original calls out of line (a string-like
  member) is matched by declaring the member's `operator=` and `.set`ting its mangled name to the firmware copy.
- A function address loaded into a call-saved register at the start of its statement, ahead of the virtual calls
  that compute its argument (`mov.l f,r11` before `title()->disc()`), is an `int` callee whose value is dropped; a
  `void` one is loaded after them into a scratch register (`nv_uop_audio.cc`).
- Zero stores in a constructor that alternate between two registers (`r13`, `r7`, `r13`, `r7`) are `long long`
  members sharing one DImode zero; a `0x80000000` word above a zero word is a `long long` `0x8000000000000000LL`
  (`demux_mpgps_ctor.cc`).
- An implicit destructor is only emitted with the vtable. Overriders declared out of line become the key function
  and keep both out; declare them `inline` with empty bodies (dropped by `-linkonce=`) so the vtable, D1/D0 and the
  thunks are emitted (`demux_mpgts_dtor.cc`).
- g++ 3.3 writes the deferred inline functions in the order they were defined, so the thunks follow the source
  order of their overriders. A base's inline destructor that the original places after them is declared
  `inline virtual ~ICallback();` in the class and defined after the other inline definitions (`demux_mp4_dtor.cc`).
- A member's fields addressed from the member's own start, with that base reused (`this + 0x578` kept in the frame),
  come from the member's inline destructor, not from the enclosing destructor's body (`demux_asf_dtor.cc`).
- In SjLj functions the parameters live in frame slots (they cross the setjmp), so a value tested and then passed
  on is reused in its register only through reload inheritance, which stops at labels: the call must be on the
  fall-through arm of the test. `if (n == -1) {...} else f(c, n);` reloads `c` and `n` from the frame where
  `if (n != -1) f(c, n); else {...}` keeps the test registers. Values that must stay in registers across a loop
  are locals or inline-function parameters, which are set after the setjmp (`nv_uni_ctor_utf16.cc`).
- `not rN,rM; cmp/pz rM` on a status is the store-flag form of `r >= 0` coming through an inline `bool` predicate;
  `__builtin_expect(ok(r), 1)` keeps the success arm on the fall-through path (`nv_uni_parse_num.cc`).
- A `std::string` char appended with `replace(end, end, 1, c)` is `push_back`; QNX's `operator+=(char)` calls
  `append(1, c)` instead. An `if`'s arms that come out swapped are fixed by inverting the test
  (`ustr_to_latin1.cc`).
- An out-of-line call kept as `jsr` with an `rts` after it, where a plain return would make a sibcall, can be a
  return through a pointer cast (`return 0 == n ? 0 : (T **)alloc(n * sizeof(T *));`, `simple_alloc_ptr.cc`).
- A row loop that keeps one index register (`add r7,r4` by the stride) and rebuilds each store address from it
  (`mov r4,r0; add r0,r0; mov.w r2,@(r0,r6)`), with a `dt` counter, had its own index variable (`k += stride;`
  with `d[k + j]`); `d[i * stride + j]` gives a reduced pointer per column and keeps `i`. A store whose address
  is computed after the value it stores went through a variable declared at the top (`v = s[j]; if (v > 255) v =
  255; else if (...) ...; d[k + j] = v;`); a value-returning inline clamp computes the address first
  (`nv_vp1_clamping.cc`).
- A clip whose bound constant is loaded ahead of the first test (`mov.w 255,r3` before `cmp/pz`) and compared with
  the unclipped value took the bound as an inline parameter (`clip(v, 255)` with `if (v > max) t = max;`).
- A destination addressed as `d + x` (`mov r6,r3; add r7,r3`) where `d[y * 8 + x]` gives `x + d` is a 2-D array
  parameter, `unsigned char (*d)[8]` with `d[y][x]`; a byte store of an `int` variable set to 128 loads the
  constant as `mov.w 0x80` instead of `mov #-128` (`nv_pred8.cc`).
- Callee-saved registers of loop counters that come out permuted across several loops follow the source variables:
  loop.c reuses one pseudo per variable for every loop that counts with it, so the later loops counting with `j`
  instead of `i` move the allocation (`Idct8x8` in `nv_h264dec_transform.cc`; `nv_pred8.cc` sums with `x`/`y`).
- A small SjLj function whose context setup is scheduled differently, or that stores a `this`-derived address back
  over its parameter slot and addresses later fields from it, is a member function: written as a free function
  taking the object pointer, q3.3 treats the parameter like any local (`au_ref_time.cc`, `nv_refbuf_release.cc`).
- The io-media trace singleton (guard byte, four field stores, `_Znaj(0x2000)`, `atexit`) whose `_Znaj` address
  is loaded before the `0x2000` constant was a placement new of an init struct with `const int size` and the
  buffer in its mem-initializers, through a placement `operator new(unsigned, void *, nv_place)` without
  `throw()` (`<new>`'s adds a null test); field assignments give the other order (`nv_fmt_remove.cc`,
  `dsp_usage_sub.cc`, `dsp_health_monitor.cc`).
- libstdc++ template code whose `__throw_*` literal sits in another unit's `.rodata` (`basic_string<unsigned
  short>::_S_create`, `_S_construct`, `reserve`): write an explicit specialization with the 3.3 body and the
  literal as an `s_<address>` name (`ustr_create.cc`). An inline helper that throws (`_M_check`) can be
  specialized alone ahead of an instantiation (`ustr_ctor_sub.cc`). The generic `char_traits` members are only
  declared: specialize `assign`/`copy` inline where the original inlines them. A call the original keeps out of
  line though the header inlines it (`allocator<char>::allocate`) goes through an `__asm__`-named declaration of
  the exported symbol.
- A class template instantiated for many element types (dev-irc's 38 `CGIrcLog<T>`/`CGIrcRingBuffer<T>` logs, 19
  functions each) is one source: the template, one empty struct per type with only its size (`char m_data[N]`), its
  constructor and its `static const` members declared, and `template class X<T>;` per type. The `asmtree-syms` line
  maps each instance's mangled members, its `_ZTV` and the type's externals to their addresses; the C2/D2 copies the
  explicit instantiation adds stay unnamed and `splitfuncs.py` drops them. Find the instances through a member
  with a unique shape (a vtable slot returning `this + K`), then each role through the vtable slots and the callees
  in their pools; the element size is the multiplier before `operator new[]`. Instance functions missing from
  `bodies` (taken as data) get `F`/`R` lines with the length of the same role in another instance.
- To emit one constructor clone of a template class (C1 only, no LSDA), instantiate a linkonce template that
  constructs it through a tagged placement `operator new` with no matching delete, and keep the clone with
  `-linkonce=<C1>=FUN_<addr>`; an explicit instantiation emits C2 too, and `<new>`'s placement new adds a cleanup
  whose LSDA stays in `.gcc_except_table`.
- A field whose stores the original schedules apart from a same-typed store through a pointer parameter (`*out =
  i` versus `ent[i].used = 1`) had a different alias set: `long` instead of `int` frees the order (`nv_tab_alloc.cc`).
  The reverse: a local scope object `{T *p; int a; int b;}` whose pointer the original stores after the two ints,
  and whose destructor's load of `p` still moves above the int result store, takes the pointer as an `int` store in
  the constructor body (`*(int *)&p = (int)v;`, `nv_cdda_close.cc`); `-fno-strict-aliasing` fixes the first and
  breaks the second.
- The link lays out `.gcc_except_table` in cobjects order. A function whose LSDA sits before LSDAs of functions
  earlier in `.text` (a linkonce emitted at the top of its unit) can't be its own object: its LSDA lands after
  theirs, the asm copy at its address stays, and the data grows.
- An LSDA with a type table (a throw spec, a catch, or a `ff00` header) is 4-aligned inside its object. When it follows
  an LSDA that ends unaligned, splitting the functions into separate objects keeps the offsets right. Each object then
  starts at its own LSDA address (`nv_desc_data_bcast_on.cc`).
- A function-local that is only addressed by an inlined `push_back(const T &)` was a temporary,
  `v.push_back(br.Read(8))`, not a named local. The temporary is put into memory after the SjLj function
  context, above it on the stack, and a named local below it (`nv_desc_telephone.cc`).
- A retry loop that recomputes its big-offset addresses on every pass, where `for (;;)` hoists them into spilled
  registers, was a label and a `goto` back edge. Loop optimization only handles loops it recognizes
  (`nv_spu_ent_lock.cc`).
- A load scheduled above a store to a sibling field of the same object needs both to be fields of one struct.
  Reaching the far fields through a cast to a second overlay struct blocks the field-based disambiguation
  (`nv_spu_feed.cc`).
- An SjLj call-site store the original repeats with the same number (`mov #1` before a second call in one
  region) came from an early return: `if (x == 1) return 0; f(); ...` repeats it where `if (x != 1) { f(); ... }`
  drops it (`nv_cmdq_stop.cc`).
- The converse: calls right after a join label with no call-site store, while the next call after them has one,
  were written in both arms and merged by cross-jumping after the call-site pass (`if (a) { v = f(); g(); }
  else { ...; v = h(); g(); }`, `nv_sprm_proxy_cond.cc`). A call the original reaches without a store after an
  `if` is the fall-through arm in source order: `if (c) return f(); return 0;`, not `if (!c) return 0;`.
- Arguments the original computes in a different order from the call's (`(w >> 7) & 1` through `mov #1; and`
  before `w & 31`) are named locals declared in that order; written inline in the call they follow argument
  order (`nv_sprm_proxy_cmp.cc`). A value read only to be passed on, evaluated ahead of the outgoing stack
  adjustment, is a local too (`unsigned short w = read(16); exec(..., w)`).
- A pointer field whose address is computed once, spilled and reused for both a call argument (`mov.l @rN`) and a
  later release is a smart-pointer member (`struct { T *p; T *get(); void release(); }`), not a raw pointer with a
  free release helper; a `T *&` local gets the address but not the registers (`nv_cmdq_read.cc`).
  `-lsda=<function>=d_<address>,...` is the way out for whole units too: an object whose own LSDA address is fine
  but whose dropped linkonce functions leave tables behind (two 6-byte `ff ff 03 02 00 00` LSDAs of inline base
  dtors) binds all its functions to the asm tables instead. The `<function>` is the label in the `.s` after a
  `-linkonce=a=b` rename; thunks in other kept sections still name the old symbol, so keep a function that has
  thunks under its own name and alias it with a `.set FUN_<address>, <mangled>` placed before the first function.
- GCC 3.3 gives every overrider of a virtual from a secondary non-virtual base its own slot in the primary vtable:
  a class `C : I1, Impl, I2` that implements three of `I2`'s functions has three
  more primary slots than one that implements none. Count the slots from the offset of the next secondary vptr
  (`add #72`) and move functions between "declared in `I1`" and "overrides `I2`" until it fits.
- QNX's `std::list` gets its header node from `operator new` (`_Znwj(node size)`, then `next = prev = node`) and
  its constructor's allocator temporary takes a stack word; a hand-rolled `new Node` list gives the same stores
  in a 4-byte smaller frame.
- Two `mov #0` into a register pair stored to a stack struct and then overwritten field by field, kept and
  scheduled ahead of a D2's vbase vptr store, are a constructor zeroing the first 8 bytes in DImode through a cast
  (`S() { *(long long *)this = 0; }`): two `int` mem-initializers are deleted as dead stores, and a `long long` in
  an anonymous union keeps them but orders them after the vptr store (`nv_i2c_dtor.cc`).
- QNX's 3.3.5 `char_traits` only declares the generic members, so an inlined `basic_string<unsigned short>`
  compare needs `eq`, `lt` and `compare` as inline explicit specializations (`if (!eq) return lt ? -1 : 1`).
  `a == b` keeps a second test of the size difference (`sub; tst`) that `a.compare(b) == 0` folds into `cmp/eq`.
  A last-character read as `p + len*2 - 2` (`add r,r; add r,p; add #-2,p; mov.w @p`) is `*(s.end() - 1)`;
  `s[s.length() - 1]` indexes `@(r0,p)` with `(len-1)*2`. On a non-const string `end()` also gives the code around
  it its own landing pad, one call-site index more than `operator[]` (`nv_str3_list_find_path.cc`).
- In SjLj code a getter called as a member (`(*i)->Get(&t)`) issues the call-site store after the `*i` load; the
  same call as a free function `get(*i, &t)` hoists the store over both loads. A reference parameter in place of a
  pointer moves its prologue spill behind the context setup. A nothrow helper's return type matters: an erase that
  returns the iterator (unused) gives other registers than a `void` one (`nv_str3_list_remove.cc`).
- An SjLj frame one word too small, everything else equal, can be a different return constant on one path: the
  shared result slot only appears once two returns store different values.
- A class whose nearly-empty virtual base is its primary (`CNvBuffer : INvBuffer : virtual INvBaseObject`,
  vbase offset 0) gives D2, D1 and D0 from one destructor definition in that order and C2 before C1; asm vtable
  words need a `.global FUN_<address>` for every function of the object, inline accessors included.
- A `std::vector` call without a call-site store in front of it (`erase` of a POD element) is nothrow in the
  original: a `throw()` on the explicit specialization's declaration is ignored, so call it through a free
  `throw()` function declared with the `FUN_` name and `this` as first argument. In a constructor this also keeps the
  member's address out of the frame (`v.clear()` with `&v` recomputed in the landing pad).
- A pointer member reloaded as `add #N,rX; mov.l @rX` (the member's address kept as a value) where ours folds it into
  `@(d,rY)` is read through an inline member of a wrapper class: `operator T *()` on an owning array
  (`nv_ts_parser_ctor.cc`). Constant indexes then still fold at tree level (`0x1fc` base plus displacement).
- A static initializer (`__static_initialization_and_destruction_0`, a 4-byte frame and `prio == 0xffff` tested
  before `init`) is matched as a plain function with one `if (prio == 0xffff && init == 1)` per global, as g++
  emits them. Under FSF 3.4 at `-O2` (ndr) g++'s own `&&` adds an `extu.b` the firmware lacks: write each test as
  `if (int c = (prio == 0xffff) & (init == 1))`, which keeps the `and` result in one register and its re-test
  after each constructor call. A vector's default constructor is three zero stores plus its allocator temporary: an inline helper
  taking `const std::allocator<T> &` gives the frame word, a placement `new` adds a null test; an own inline
  `operator new(std::size_t, T *)` without `throw()` has none and constructs a real `std::map` in place
  (`nv_dev_static_init.cc`). `_GLOBAL__I`/`_D` are tail calls to it, and vcall-offset thunks (`this += *(vptr -
  64 + k)`, then a jump) plain C functions.
- Implicit D1/D0 copies and C2/C1 pairs that sit between asm functions can be their own small objects: the D1 as a
  plain vptr store, the D0 as that store plus a tail call to `operator delete`, a C2/C1 from the class with
  `-linkonce=` dropping the vtable and implicit destructors.
- A member call whose argument call the original makes before it computes the object address (`str()`, then
  `this + 0x9b50`) had the argument in a local (`const char *s = name.str(); vmg.load(s);`): q3.3 evaluates the
  object first and, in SjLj code, spills it to an extra frame slot across the argument's call. Two `if`/`else` arms
  that each end in `if (ret) return ret;` give the duplicated test the original jumps back from; one test after the
  `if` does not (`nv_navctx_load.cc`).
- In SjLj code a local `e = &p->ext` takes over the parameter's frame slot when `p` is dead after it, which moves
  the parameter spills; an original that keeps `e` in a new slot uses `p` again later (`p->ext.lba` after a loop).
  A value the original loads once for a field store and a call argument is an assignment used as the argument
  (`open(a[j].len, a[j].lba = p->ext.lba, &a[j])`); two statements reload it after the store (`nv_udf_walk.cc`).
- A `mov #-1` call-site store in front of a libc call marks it outside every EH region and not nothrow. A global
  `extern "C" void *malloc(unsigned)` is nothrow under q3.3 and loses the store; declare it by asm name
  (`void *m(unsigned) __asm__("malloc");`), and put the code before it outside the `try` (`park/nv_seg_load.cc`).
- A complete-object destructor (D1) of a class whose virtual base has inline destructors shows only the last vptr
  stores into the vbase (its innermost bases' vtables): the intermediate stores are dead and dropped. Inline
  `~Base() {}` throughout and the vtable padding of `nv_sbc_dsp_ctor.cc` give C2/C1/D2/D1/D0 in one object
  (`nv_uop.cc`).
- Commutative operands show in the code: `stride * y` gives `mul.l y,stride`, `p + d` gives `add p,d` (`d` the
  destination), and in `s[i + j]` the operand computed second is expanded first, so a `mul` scheduled ahead of a
  clamp's branches means the product is the left operand. Two sums whose clamped results are averaged come out in
  source order (the first one's register is the `add` destination), and a clamp folded into the variable
  (`int t = clamp(sum >> 5)`) allocates differently from clamping in the `return`. Stack slot order and
  call-saved choices that a declaration list doesn't change can follow a variable on its own line (`unsigned va;`)
  or a hoisted bound (`int wm = w - 1;`) (`nv_qpel_hv_*.cc`).
- In q3.3 C++, `return 0x80000044;` from an `int` function gets no "negative return" branch prediction (the
  unsigned literal's conversion is not a plain constant at expand time); `return (int)0x80000044;` gets it, and
  `-db` shows it in the `.bp` dump. It decides which arm block reordering keeps as fall-through: an error return
  placed out of line after the arm that continues needs the cast (`park/nv_sprm_proxy_cmd.cc`).
- SjLj frames give every variable that lives across a throwing call its own slot, in pseudo order: slots shared
  between `switch` cases mean function-level variables declared in slot order, and a value read and passed
  on without a slot is a block-local. A test that reloads a variable from its slot instead of using the call's r0
  follows a label: the other arm came first in the source (`if (op != 0) return f(); if (c) ...`).
- Zero stores of a 16-byte field that alternate two registers (`r2`, `r6`, `r6`, `r2` with `r2` zeroed in the
  prologue) and are followed by reloads of pointers already in registers (`cur_res`, `mbs` from the struct) are a
  `__builtin_memset(&p->z, 0, 16)`: the block clear goes in DImode pieces with alias set 0, so every later load
  of a pointer field is redone. Element stores or `long long` members get the pieces but keep the pointers
  (`nv_h264p_mb_init.cc`).
- In an SjLj function, `r5`..`r7` stored at entry through one `r15+64` base, just above the parameter slots, are
  separate `int` parameters; a by-value struct gets copied below the function context and the frame grows
  (`nv_dev_fwd24.cc`).
- `a && b` that the original tests branch-free (`tst; negc` twice, then `tst r0,r3`) tests two locals; with table
  reads in the operands fold keeps the two branches (`park/nv_h264p_luma_nbr.cc`).
- A pointer parameter in SjLj code that the original reloads from its frame slot ahead of an earlier `char`
  store (the store would alias it) is declared `T *const`: the unchanging slot may be hoisted, a plain one keeps
  source order (`nv_dev_fwd15.cc`).
- Register choices around virtual calls (the vtable loaded into `r4` and overwritten by `this`, or into a free
  register) depend on the callee's return type: a result the source ignores still needs the right `int` or `void`
  (`nv_vplay_halt.cc`).

- An inline libstdc++ member that throws with a header literal (`substr`, `_M_check` in `erase`) would put the
  literal in the object's `.rodata`. Redefine it as an inline explicit specialization that names the firmware's copy
  (`s_<address>`). For `std::string` the specialization must come before `<string>`'s `extern template`: include
  `<string>`'s own includes up to `<bits/basic_string.h>`, specialize, then include `<string>`; the small inline
  members then come out as linkonce copies, dropped with `-linkonce=` (`park/unc_path_resolve.cc`,
  `path_fix_slashes.cc`).
- A destructor bound to a `FUN_` name by an `__asm__` label is still called by its mangled name in the landing pad:
  bind the mangled D1 with `.set` instead (`txt_parser_shares.cc`).
- An index computed as `j - 2` and then `+ y` (where `y + j - 2` folds to `(j + y) - 2` and becomes a giv) is an inline
  helper that takes the offset as a parameter (`pel(s, stride, w, h, x, y, i - 2, j - 2)`): fold cannot reassociate
  across it, and the sum stays out of strength reduction (`park/nv_qpel_hv_center.cc`).
- An early `return` after a failed call in an SjLj function duplicates the cleanups and adds call-site numbers;
  `if (__builtin_expect(NV_SUCCEEDED(hr), 0)) { ... }` keeps one cleanup path with the success arm out of line, and
  the inline `NV_SUCCEEDED` gives `not; cmp/pz` where `hr >= 0` gives `cmp/pz`. A smart-pointer destructor whose
  release block falls through is `if (T *p = m_pT) { m_pT = 0; p->Release(); }` (`park/nv_error_log.cc`).
- When one copy of an inline differs from its twins in one scheduled constant (the `_Znaj` address load before the
  `0x2000` that is both the size store and the argument), give that call site its own copy of the inline with the
  constant in a local behind `__asm__ ("" : "+r" (n))` used for both (`dsp_boot_deinit.cc`). It also fixes an SjLj
  init block where the placement-new `NvTraceInit` form does not (`nv_cdda_get_toc.cc`); the local feeding only one
  of the two uses is ~100 halfwords off.
- `register T x __asm__ ("rN")` alone does not survive `-frename-registers`: regrename moves the chain like any
  other. Adding `__asm__ ("" : "+r" (x))` pins it, but the asm also reorders the neighbouring constants.
- An `__asm__ ("" : : "r" (x))` input after the store lifts a loop counter's global-allocation priority (the
  counter and the clamped value swap registers back), at the cost of a scheduling barrier
  (`park/nv_pred_chroma_plane.cc`).
- At GCC 2.95 `-O1` an arm cross-jumped into a sibling's `mul.l; sts macl` tail stays whole with an
  `__asm__ ("" : "+r" (v))` on its result (`mediafs_dev_rate.c`).
- A fixed-count loop whose `dt` counter is reloaded from a stack slot that a later loop reuses is one counter
  variable declared for both loops; when nested loops spill their counters, `int i, c;` against `int c, i;` at
  function scope swaps the two slots (q3.3, `nv_sei_film_grain.cc`).
- Two SjLj forwarders of the same shape can differ only in frame size: with a >0x400-byte local (`mov.w` frame
  offsets) the scope's `this + 0x117c` base took r4 and the tracer r2, where the small-frame sibling keeps the
  tracer in r4 (`park/nv_dev_fwd14.cc`, unresolved).
- A chain of result tests where the first is `cmp/pz` and the rest `shld #-31; tst` is one inline `bool
  failed(int r) { return r < 0; }` used for all of them: its first use folds back to a compare. In SjLj code
  `if (failed(r)) return 0;` puts a label before the next call, which re-stores the call-site number; nested
  `if (!failed(r)) { ... }` does not. A field stored from the shifted `r0` after the test is a constant 0
  (`nv_capture_open.cc`).
- A field the original reloads after stores to other fields of the same object, where a neighbour stored just
  before is forwarded, was stored through a cast pointer: `x.h = (&y.w)[1] = s.h` (plain member stores, pointer
  locals and inline setters are all disambiguated or change the address bases) (`nv_capture_open.cc`).
- In SjLj code with destructible locals, the two constant returns of a final test (`0` and an error code) each get
  their own copy of the inline destructor stores; which arm loads its constant before those stores and which
  after follows the source order of the returns: `if (x != K) return E; return 0;` and `if (x == K) return 0;
  return E;` swap it (`nv_conn_link_version.cc`).
- In a constructor, members zeroed in the mem-initializer list share one zero register when they are plain
  members; the same fields in a member struct value-initialized with `d()` get one register each. A complete-object
  constructor (C1) also stores the virtual base's own vptr, which needs that base's vtable bound by `.set`
  (`nv_netdir_ctor.cc`).
- A constructor whose vptr store and member stores keep their source order around the parameter frame-slot loads
  (each `mov.l @(48,r15)` behind the previous store), where ours hoists all the loads, belongs to a class with no
  alias set: one member's class has a virtual base (`ok_to_generate_alias_set_for_type`), so every `this->` access
  is alias set 0, while an inlined base destructor's stores through the base type keep theirs. The member's
  typeinfo shows it (`__vmi_class_type_info`, base flags with bit 0 set) (`nv_spy_server_thread.cc`). The converse:
  member stores that ours keeps ahead of the parameter loads, where the original loads first, had a type of another
  alias set than the parameters (`long` members, `int` parameters) (`nv_cthread_ctor.cc`).
- A call-site `#1` as `sett; movt` right after a member's inline destructor stored its vptr, in a landing pad or a
  destructor: that destructor is `virtual`, and its inlined clone's folded delete-flag test leaves T set.
- A loop in a constructor whose pointer starts at a member's address with fields at small positive offsets
  (`p = this + 0xc4`, stores to `@(4,p)`, `@(8,p)`) was in that member's inline constructor: its `this` is a pseudo
  of its own. Written in the outer constructor, the loop indexes from the outer `this`.
- An SjLj exception-pointer slot that the original has below a loop counter, where ours makes it later (at the
  first `new`), can come from a `throw()` inline accessor called before the loop: its exception-spec handler makes
  the pseudo there and leaves no code (`park/nv_ts_parser_set_program.cc`).

- An SjLj result slot that the original fills with its error constant only after the field load the `if` tests
  (`mov.l @(32,r3),r1; mov.l r2,@(44,r0)`), where ours stores it into the load's latency slot, had the field in alias
  set 0: the class has a virtual base. A one-member union fixes that load alone; a sibling that fills a stack
  struct before loading another field (`e.key = t; e.rev = m_rate < 0.0;`) needs the virtual base, which puts
  every `this->` load behind the struct stores (`au_event_post36_args.cc`).

- An SjLj landing pad that compares the selector with 1 and calls `_Unwind_SjLj_Resume` otherwise before
  `__cxa_begin_catch` is a typed handler (`catch (int)` around `throw(int)` callees), not `catch (...)`. A
  success result stored ahead of a local's destructor (its vptr store) where `return 1;` inside the `try` stores it
  after, and with the handler's registers shifted, was written after the `try`/`catch`, behind an early `if (...)
  return 0;` (`nv_mpa_xing.cc`).

- An `int` or pointer moved through an FP register (`lds r0,fpul; fsts fpul,fr1`, back with `flds`/`sts`) is
  GCC 3.x's own register choice, not a float: a result assigned in both arms of an `if`/`else`, one arm `0`
  (`if (t == 0) r = 0; else r = t; return r;`), or a value kept across calls when the callee-saved registers
  run out (libhybrid's `eglReleaseThread`, `eglCreateContext`).
- `(x == A) | (x == A + 1)` written out folds to a `sub`/`cmp/hs` range check; two `cmp/eq`/`movt` and an `or`
  come from inline `a == b` helpers (libhybrid's `hgeglValidAPI`).
- A C object that ends on a function starting at `2 mod 4` moves the next asm unit by the section padding: end
  the object's range on a 4-aligned function start instead (libhybrid's EGL).
- Separate zero/one initialisation statements give each its own constant register, and their order decides
  which; declaring `int ret = 1` first and the rest uninitialised makes the later `= 1` flags reuse `ret`'s
  register. With a dozen such statements, a hill-climb over their order (move one, rebuild, keep the best) finds
  the original's order quickly; keep data-dependent statements out of the moved set (sDD_RemoveFirstEntryMayBe).
- A `&local` that cse keeps across calls is spilled to a frame slot of its own, with no pointer variable in the C.
- In a bitwise loop test (`(i < n) & !found`, `_Bool found`) the operand order of the `&` fixes the load order.
- `if ((p->f = malloc(n)) == 0) return 2;` tests the call result directly; a separate `p->f = malloc(n); if
  (p->f == 0)` reloads it (smlc_StatusChal).
- Event fields written right before a call and loaded as another type afterwards keep their store order when they
  sit in a union (alias set 0), as the firmware's own event unions do.
- Byte-identical functions back to back (same code, own literal pools) are instances of one template: explicitly
  instantiate `template <int N>` copies and keep them in order with `-linkonce=<mangled>=FUN_<address>,...`. An
  `always_inline` body in three wrappers changes the allocation (`nv_asf_index_obj.cc`). A libstdc++ member of a
  `basic_string<unsigned short>` matches as `template void ustr::_M_mutate(...)` with `char_traits` `copy`/`move`
  specializations on `memcpy`/`memmove` (nothrow, so the `try`/`catch` folds away) and `-linkonce=` keeping only it
  (`ustr_mutate.cc`).
- Fields the original loads again after storing one of them (`x17c = x174;`, then both read for a compare), while
  fields read earlier stay in registers, follow a join CSE could not skip: a `long long e = ext ? ext / 27 : 0;`
  temporary makes one (`if (ext) t += ...` is a skippable block, `t + (c ? a : 0)` folds away). A field the
  original loads ahead of a libcall that the source uses after it went through an inline's parameter
  (`Time(x14c, x15c)`, `nv_ps_stream_pack.cc`).

## 9. Changing a function in a binary that is still partly asm

The whole link only holds at the stock addresses. A function that grows moves everything behind it, and the asm
units keep `bsr` displacements across it as raw words, while `tools/linkasm.py` turns every aligned data word that
falls into the image into a symbol, constants included. So a changed binary is not relinked:

- `layout/<name>.pinned` lists the changed sources in `.cobjects` syntax. When it exists, `src/<name>/build.sh`
  compiles only those and runs `tools/pinned.py` on the firmware file instead of the link.
- The stock file keeps every byte. The objects are linked into pages added below `0x08040000`: the text segment
  starts lower and the file grows at the front, so no address or page offset of the original changes.
- `#: patch <function> [address]` writes a 12-byte jump (`mov.l`, `jmp @r0`) at the stock entry. Functions of the
  object without a `patch` line stay on their stock copy.
- `#: inplace <object address>` links an object at its stock address when its size did not change.
  `#: sym <name> <address>` defines a name the objects need, `#: word <address> <symbol or value>` writes a word.
- A data section with an address on the object line is not copied; it must come out equal to the stock bytes
  there, so the object cannot add or reorder statics. Without the address, read-only data moves with the code.
  New zeroed statics (`.bss`) go after the stock `.bss`. Other new writable data must be put in a `.newdata`
  section (`__attribute__((section(".newdata")))`, e.g. a `PTHREAD_MUTEX_INITIALIZER`: a zeroed QNX mutex is not
  created by the kernel on contention); it follows the new `.bss`, and the data segment's file part grows over
  the stock `.bss` to hold it.
  `.eh_frame` and LSDAs are dropped: no exception may pass through a moved function.
- `tools/pack_fw.sh` takes `efs+:<path>=<file>` for a file the stock efs-system does not have, and `FW_EXTRA`
  in a `build.mk` adds entries to `make fw hnav`.

- A lifter that compares its compile with the whole firmware section misses every function followed by padding
  words: compare the start only (`got == want[:len(got)]`, `clscheck.py`) and let the full verify catch the rest.
  Before building, check that every callee of a lifted function is a function start: a call into the middle of
  another unit (a second entry point) stops the link with "is not in a unit".

## 10. The same binary in another firmware

A program both firmwares build from the same sources differs mostly in addresses. `tools/fwmap.py` maps one file's
addresses to the other's, so one set of sources and layouts builds both (`research/SOURCE.md`, MMI 3G Basic).

- Align by code range (`R`), not by function: a function's ranges need not follow its entry.
- A range that matches at two shifts proves nothing. Keep a new shift only when the ranges after it match too, and leave
  both sides of an overlap in asm.
- Literal pools of matched code pair the two files' addresses; the pairs give the data shifts. A function whose pool
  has a pair that contradicts the map (another constant, a merged duplicate) stays asm.
- Compare the 16-bit constants `mov.w` loads too: a changed frame size or field offset sits there, outside the code.
- Sources may write addresses as decimal constants (`leaf/fields.cc`); translate those as well as `0x` and `FUN_`/`d_`.
- That translation also hits a plain constant in the address range: the mask `0x807ffff` became `0x807febf` in the second
  firmware. Write such a constant another way (`~0xf7f80000`).
- Map PLT entries by import name: their order follows the first reference, which moves.
- `.ctors` and `.dtors` gain or lose single words where a file is only in one of the builds.
