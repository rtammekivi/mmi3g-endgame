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

- `CHBMediaDriveSpecificImplBase::checkFileCRCAndCalcDriveCRC` (0x0805fbf8): 21 halfwords differ, all in the page
  switch. The `const` parameters (stack arguments copied to frame slots), the CRC header's null-checked `calcCRC` with
  its by-value `unsigned char` overload (the per-call byte temporaries) and the `unsigned int value` give the rest.
  The firmware increments `pageIndex` and the page pointer (a loop giv, slot 0x90) first, then zeroes `pageEnd` and
  `pageCRC` from `r3` and compares the `r1` still holding `pageIndex`; with that statement order ours takes `r1` for
  the zero and reloads `pageIndex` (4 bytes more), and zeroing first (the source now) is the 21. Tried every order of
  the three statements with `++`/`+= 1`, `<`, `>` and `<= count - 1` tests, a `next` local, and five header forms.
  `__builtin_expect` on each condition and each `&&` operand, the three locals in anonymous unions, and an explicit
  page pointer stepped with `pageIndex` (190 to 214) change nothing or more. All these locals live in frame slots,
  so the registers are reload's: with the increment-first order, `pageIndex++` takes r1, the giv's address and
  value r2/r3, and the zero for `pageEnd`/`pageCRC` comes next in reload's round-robin over the spill registers
  r0-r3 (`allocate_reload_reg` starts after `last_spill_reg`), which skips r0 (the `+64` base) and gives r1, so the
  compare reloads `pageIndex`. The original's r3 means the round-robin stood one register earlier, i.e. one
  reload allocation more or less between the giv store and the zero; the reload numbering of the giv insn
  (address before value) is fixed by `find_reloads`.
- `CFlashIt::pickOptsAndFlash` (0x0804d6fc): 1256 bytes, 514 halfwords, register allocation: the firmware keeps the
  device name in `r14` and the `-d` flag in `r13`, spills the address, size, file name, file handle and verbose flag
  to frame slots (0x184-byte frame) and rematerializes the `0` for each `length = 0`; ours keeps `0` and the size in
  registers and spills the device name. Tried nested `if`s for the option tests (needed: `&&` becomes the `negc`
  form), random orders of the locals, `bool` flags, a `length` per option block and a `const char *` device. The
  firmware's zero stores for size, file name, verbose flag and the first `length` all come from the `-d` flag's
  `r13` (CSE made it the zero register); `char *const string`, `eraseFirst` declared first and the 24 orders of the
  zero assignments after uninitialized declarations stay at 493 to 524.
- `CHBMediaDrivePanaYGFD13290::updateWithOldMechanism` (0x08055a18), `updateWithNewMechanism` (0x08056140) and
  `getMechanicalStatus` (0x08058380): 1808/5160/1056 bytes against 1832/5152/1060, first drafts from the decompile
  with the firmware's strings and sense-code tests. The firmware's sjlj frames are 4 to 16 bytes larger;
  `updateWithOldMechanism` (`mUpdateProgress = 0` first, `ret = key == 0 && ...; if (ret == true)`) differs only
  after the sense-code test: the firmware spills the `movt` result to an extra slot, reloads it as the call-site
  `1` and guard byte in the second `HBVERBOSE` and drops the first call-site store. Tried a separate `bool`,
  `int` or `unsigned` `success`, `(key | asc | ascq) == 0`, `ret = true` in the branch, `== 1`, `!= false`,
  a second `bool` copied into `ret` and tested, and `int`/`unsigned int` sense locals. The firmware's test is
  `or`/`or`/`extu.b`/`tst`/`movt` stored to both slots; `(unsigned char)(key | asc | ascq) == 0` gives that sequence
  (340) but still one slot and the `mov #1` call-site stores;
  `getMechanicalStatus` copies its stack argument `status4` into a frame slot, as `checkFileCRCAndCalcDriveCRC`
  does (a local copy of `status4`, or assigning it, does not give it). `const` pointer parameters give the copy
  (all four `*const`: 1060 bytes, 416 halfwords, the constants `1`/`0` in `r0`/`r7` against `r1`/`r0`): ours
  stores `status3` first and uses `r7` as scratch in the `retries % 10` test, the firmware stores `r5`-`r7` in order and never touches `r7`; the order of `ret`/`retries`/`retry`, `ret = 1` before `retry = false`
  and `while (retry)` do not change that. `updateWithNewMechanism` (`mUpdateResult` before `ret`, `const pageSize`,
  5164 bytes) first differs at `command = 0; option = 0;`: ours takes the zero from `ret`'s slot, the firmware
  loads `#0`; moving them up, `option = command`, a chained assignment, one declarator list, `'\0'`, declaring
  `option` first, swapping `mUpdateProgress`/`ret` or `ret = mUpdateResult` and dropping `opened` do not change it.
- `CHBMediaDrivePanaYGFD63790`: the same three as `PanaYGFD13290` with the same differences, from
  `updateWithOldMechanism` (0x08059a2c) to `getMechanicalStatus` (0x0805c394); its source is
  `PanaYGFD13290`'s but for the temperature functions and the one id string.
- `io_read` (0x08060e10): 1008 bytes, 10 halfwords differ. The firmware computes the second `size - offset` in
  `r3`, reloads `msg` into `r6` and `binary` into `r0`; ours gets `r12`/`r3`/`r6` with `state0` reused for it, and
  `r2` with a variable of its own (46 halfwords). Tried every declaration position, reusing `nleft`, `nbytes`,
  `status`, `device` and the loader `state`, the ternary and if/else `min` forms, `-=`, `< 1` and a `bool`, the
  `ATIME` test first, the difference inline in the test, nested `if`s and the state locals in the case 6 block.
  A second difference sits in case 6: the original computes `(unsigned char)(state0 >> 16)` in r0 (`swap.w r12,r0;
  exts.w r0,r0; extu.b r0,r6`), ours in r6, where local-alloc ties the shift temporary to the argument;
  `(state0 >> 16) & 0xff`, `(short)` and `(int)`/`(unsigned)` casts on it, `/ 0x10000` and `(state0 & 0xff0000) >>
  16` keep r6 or get worse.
