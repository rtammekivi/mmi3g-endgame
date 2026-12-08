# srv-drvflsh

Working notes for the srv-drvflsh whole link (`PLAN.md`): build facts and the functions tried and left in asm. The
procedure is in `WHOLE-BINARY.md`.

## Build facts

- `efs-system/usr/bin/srv-drvflsh`, PSP3 (`QNX_LABEL=RL_qnx_632_PSP3_10174A`, `GCC_VERSION=3.4.4`): non-PIC EXEC
  linked `-E -z now -z nocombreloc` with ld 2.17, usemsg'd (`qnx_usemsg.py --psp3`, usage text in
  `src/srv-drvflsh/srv-drvflsh.use`).
- Link order: `crt1 crti crtbegin libc.so.2`, then the objects in `.text` order, slog (`object slog` in the link
  description), `crtend crtn`. `.comment` tags give the object list: crtbegin, 30 Harman units (3.4.4), 7 Dinkumware
  objects (`3.3.1 (qnx-nto)`, `src/libcpp`), 14 libsupc++/unwinder objects (3.4.4), slog (2.95.3), crtend.
- The Dinkumware objects are `src/libcpp`'s build, placed by `layout/srv-drvflsh.libcpp`. The C objects' `.comment`
  is stripped and the `.comment` unit keeps every tag but crtbegin's, slog's and crtend's. `newop` repeats `newaop`'s `bad_alloc` typeinfo; both copies get the
  same address and ld keeps the first.
- Harman's C++ is `$GCC_3_4_4_SJLJ` `-m4a -Os -fdelayed-branch -fomit-frame-pointer -fno-builtin -fno-crossjumping
  -fno-regmove -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-trapping-math`, unit-at-a-time, exceptions
  on, one class per file in alphabetical order. Vtables are linkonce in every unit that needs them; the kept copy is the
  first unit's.
- Without `-fno-trapping-math` (or `-ffast-math`, which gives the same binary) reorg does not fill a branch's delay
  slot with an `fcmp` from its target (`getUpdateCommandAndOptionCode`'s `version > 0.74`): a float compare may trap.
- A namespace-scope `const` with an initializer emits `.rodata` at the top of the unit, before the vtables; in the
  firmware the vtables come first, so such definitions go at the end of the file (`mpsEmptyString`).
- A constructor's clones go where their first caller pulls them: `CHBMediaDriveString(const char *, unsigned,
  unsigned)` is defined after `trim()`, its `C1` sits before `trim` and its `C2` after.
- A getter that returns `CHBMediaDriveString(...).trim()` assigned to its result has the temporary of `trim` at
  `sp+0` and the constructed one at `sp+8`; a named local for the latter swaps the two slots.
- `static const` data members with a value used in the code get the value in the class
  (`InquiryInfo::msDefaultDataSize = 0x3a`) and their definition at the end of the file.
- Without `-fno-rerun-cse-after-loop` the address of the singleton is kept in a register across the inlined
  `getInstance()` guards; the firmware reloads it from the pool at each use. `HBVERBOSE(...)` in
  `CHBMediaDriveVerboseOutput.h` is the `if (getInstance().isEnabled()) getInstance().printF(...)` the units inline;
  `printF` returns `void` (a call whose `int` result is dropped goes through `r0`, the firmware's through `r1`).
- A function called by every destructor clone (`CHBMediaDriveFile::close`) defined after the destructor puts the
  clones `D0 D1 D2`; defined before it, `D2 D1 D0`. The same for constructors: with
  `initPassThroughStructure` defined after them, each comes out `C1 C2` and the constructors in reverse
  definition order.
- `isOpened() == true` (an inline `mpFile != 0`) is the `negc`/`cmp/eq #1` test of `CHBMediaDriveFile`.
- An unnamed 4-byte constant in `.rodata` after a function's strings is a `static const` local of that function
  (`getUpdateResultCategory`'s count of `msUpdateResultCotegories`), emitted with the function. A 2-byte one
  before a function's strings is the same (`FTenDVBase::getMediaBCAcode`'s `0xc0`).
- `(a < b) & flag` (non-short-circuit) is the `movt`/`and` loop test; the firmware writes loop bounds as
  `count > i` (`cmp/hi`) where `i < count` gives `cmp/hs`.
- A unit with a static object array (`FTenDV05`'s IdStrings) gets `.ctors`/`.dtors` slots: give their addresses in
  the cobjects line like the other sections.
- A unit's `__tcf_0` can sit at the end of the previous unit's range (`FTenDV04` starts at its `__tcf_0`,
  0x08051228, not at its first method).
- In a sjlj frame, a constant that equals a variable already in memory is loaded from that variable:
  `FTenDV0115::setDriveSpeed` stores `*speed` (known 1) as the call-site index and `updateDriveFirmware` passes
  `open()`'s result as the page count 1.
- `SHBFirmwareUpdatePage page = {0x20000, &crc}` stores `0x20000` and `0`, then `&crc`; all-constant
  initializers are copied from `.rodata` instead.
- `bool` is four bytes (QNX's `BOOL_TYPE_SIZE`): `CHBMediaDriveCRC::mReflected` is a `mov.l`, passed on to a
  `bool` parameter as is.
- A constructor's `C2` comes before its `C1` unless a call to `C1` was built earlier in the unit: the CRC header's
  inline `create()` puts `C1` first. The four `static` lookup tables in the `calcCRC*` functions come out in
  reverse definition order, with their `__tcf_*` after the table class's `D1`.
- `CHBMediaDriveVerboseOutput::getInstance()` is defined in the class. A unit that uses it starts with its own
  `__tcf_0` (the `atexit` destructor of `singleInstance`), made when the header is parsed; units that don't use it
  have none, and its guard and object are linkonce `.bss`.
- The runtime after the Harman units: libsupc++ (`eh_alloc` .. `eh_type`, `cp-demangle`), `unwind-sjlj`, all PIC
  `-O2` with frame pointers, 32-byte aligned, weak, from QNX's own 3.4.4 build; QNX's slog is the SDK's
  `slog-1.17-nopic` with `__slog_mux` local.

- A parked body's pool words that point at PLT entries or copy-relocated data (`_Stdout`) are written as
  `.long <name>` in the park file instead of `@word`, so the unit still references those imports and they keep
  their `.dynsym`/`.dynstr` place.
- An inline virtual defined in the class (`CHBMediaDriveAtapiDevice::loadMedia`, `ejectMedia`) is a weak
  `.gnu.linkonce.t` copy at the end of its unit; give it an address in the cobjects line.

- A parked function's strings still come from the C source, in the order its literals are expanded, so its
  branches must follow the firmware's string order: the success path first, each error in the `else` of its test
  (`PanaYGFD13290::updateWithNewMechanism`). A literal used twice is emitted once, at its first expansion.
- A 2- or 4-byte gap before a function's strings that holds a small value is a `static const` local of that function
  used for a size or limit (`PanaYGFD13290`'s `statusSize = 4`, `maxRetries = 2`, `bcaSize = 0xc0`).

## Parked

Bodies spliced from `layout/srv-drvflsh.park`:

- `CHBMediaDrivePanaYGFD13290::updateWithNewMechanism` (0x08056140): 5164 bytes against 5152 (`mUpdateResult` before
  `ret`, `const pageSize`), first differs at `command = 0; option = 0;`: ours takes the zero from `ret`'s slot, the
  firmware loads `#0`; moving them up, `option = command`, a chained assignment, one declarator list, `'\0'`,
  declaring `option` first, swapping `mUpdateProgress`/`ret` or `ret = mUpdateResult` and dropping `opened` do not
  change it. `register unsigned char z __asm__ ("r7") = 0;` for both initializers gives the firmware's `mov #0,r7`
  and the `&option` argument from r1 (5156 bytes), but the next reload (`mov.l @(r0,r15),r0` for the firmware's `r2`,
  at the first `fileName` test) and about 200 later hunks still differ. `__asm__ ("" : "+r" (ret));` right after
  `ret`'s initialisation hides its zero from cse: `command`/`option` then get a fresh `mov #0`, but in `r0` and
  issued before the `fileName` reload instead of after it.
  The `+r` asm on `ret` and the `r7` zero together are worse (681 of 2338 lines differ in the aligned listing, against
  652 now; the `r7` zero alone 683). The original also has one more spill slot below `pageBytes` (its spills at
  `0x27c+32` and up are ours at `+28`), so a pseudo that ours keeps in a register is spilled there.
  That slot is `pageCount` (`mov #3`/`mov #7` stored to `@(28,r1)`): spill slots follow pseudo creation, so the
  draft declares `pageCount` before `pageBytes` and assigns it later. With that, the loop test `pageCount > page`
  (`cmp/hi`), `unsigned char *data = passThrough.getData();` tested and passed to `memcpy` (the firmware computes
  it once, into `r4`) and `(key | asc | ascq) == 0` for the success test, the draft is 5152 bytes like the
  firmware, 2132 of 2328 lines aligned (1905 before). Left: the `command`/`option` zero above, the
  `extu.b` the firmware applies after that three-way `or` (no operand order, cast or `int` locals give it), and
  `page * progressStep` with `progressStep` loaded before the increment (`++page`, `page += 1` and the swapped
  product change nothing).
- `CHBMediaDrivePanaYGFD63790::updateWithNewMechanism` (0x0805a154): the same as `PanaYGFD13290`'s with the same
  difference and the same draft changes (2132 of 2328).
