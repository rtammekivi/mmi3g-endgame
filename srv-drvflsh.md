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
  -fno-regmove -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop`, unit-at-a-time, exceptions on, one class per file
  in alphabetical order. Vtables are linkonce in every unit that needs them; the kept copy is the first unit's.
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

- `CHBMediaDriveCRC::calcCRC` (0x0804f550): 10 of 62 halfwords differ, all register choice: the firmware keeps `i`
  in `r6` and the table value in `r7` (ours swap them) and takes the zero for the entry test from `index`'s `r12`.
  Tried the declaration order of `crc`, `index` and `i`, `for` against `while`, a `value` local and both
  `getValue` shapes (an early `return` or `?:` is much worse).
- `CHBMediaDriveSpecificImplBase::loadFirmwareFile` (0x0805f8ac): 832 bytes against 844, register allocation and
  spills: the firmware keeps `totalBytesRead`, `ok` and the buffer in stack slots from the start, the file in `r14`
  and `bufferSize` in `r9`, and reloads `1` for the guard store where ours reuses the `seek() == true` result. The
  retry read is written out twice (its size is `fileSize - totalBytesRead`), both tests non-short-circuit.
- `CHBMediaDriveSpecificImplBase::checkFileCRCAndCalcDriveCRC` (0x0805fbf8): 524 bytes against 580, a sjlj frame
  with every local in memory; the firmware copies the stack arguments (`type`, `pages`, `pageCount`) into frame
  slots first and has 16 bytes more frame, probably a current-page pointer (`pages + pageIndex`).
- `CHBMediaDriveFTenDV0115::updateDriveFirmware` (0x08050448) and `CHBMediaDriveFTenDVBase::updateDriveFirmware`
  (0x08052b10): 7 halfwords differ in each, all scheduling of `fileCRC` (`r7`): the firmware stores the four
  argument registers in order and loads `fileCRC` for `checkFileCRCAndCalcDriveCRC` before the call-site store;
  ours stores `r7` first and loads it after `r5`.
- `CHBMediaDriveFTenDVBase::getMediaBCAcode` (0x08053780): 1264 bytes against 1260, only the clamp of `code` to
  the BCA length: the firmware loads `code` into `r2`, compares its sign extension and overwrites `r2` with the
  length when `code >= length`, then stores; `?:` puts the length in the delay slot and copies `r2` after it,
  `if (code >= length) code = length;` stores only on that path, and a `size` local keeps the length in a
  register.
- `CFlashIt::pickOptsAndFlash` (0x0804d6fc): 1220 bytes against 1256, register allocation: the firmware keeps the
  device name in `r14` and the `-d` flag in `r13`, spills the address, size, file name, file handle and verbose flag
  to frame slots (0x184-byte frame) and rematerializes the `0` for each `length = 0`; ours keeps `0` and the size in
  registers and spills the device name. Tried nested `if`s for the option tests (needed: `&&` becomes the `negc`
  form), random orders of the locals, `bool` flags, a `length` per option block and a `const char *` device.
- `CAtaDrvUpd::initDVDChangerDrive` (0x0804b874): 492 bytes against 488, register allocation: the firmware keeps
  the drive result in `r8` and the slot byte pointer in `r9` (ours swap them) and has one pool word less.
- `CAtaDrvUpd::attachAtaDrive` (0x0804ba5c): 3880 bytes against 3560. The ten function-local statics and their
  `__tcf_*` come out right (from a file-static helper inlined after `~CAtaDrvUpd`), and the error branches are
  written in the order of the firmware's strings, but the sjlj frame is smaller (0xbc against our 0x7c + 92) and the
  `checkDevice` chain is longer; not looked into further.
- `CAtaDrvUpd::requestAtaDrvLoaderState` (0x0804cb44): 35 of 86 halfwords differ, register choice: the firmware
  loads the getter address into `r9` once and builds the packed state in `r8`; ours swap the two.
- `CAtaDrvUpd::AtaDiscEject` (0x0804d064): 136 bytes against 132: ours keeps the `0` of the `memset` in a second
  callee-saved register (`r9`); the firmware uses `r8` alone. Declaring `fd` first fixed the rest.
- `CAtaDrvUpd::AtaCmdThread` (0x0804d0e8): 111 of 672 halfwords differ, starting with the firmware clearing `r11`
  before the command dispatch where ours compares the command (`cmp/eq #79`) first.
- `CHBMediaDrivePanaYGFD13290::setActiveSlot` (0x08055130) and `setAutoSpindleOffTimeout` (0x080555f4): 17 and 11
  halfwords differ, only the order of the argument stores to the sjlj frame (the firmware stores `this` before
  `command`, and `timeout` in the delay slot of the `_Unwind_SjLj_Register` call), the same as the two
  `updateDriveFirmware`s above. Tried `key`/`asc` as `int` and their declaration order.
- `CHBMediaDrivePanaYGFD13290::getUpdateCommandAndOptionCode` (0x080558c4): 7 halfwords differ: the firmware fills
  the delay slot of the `version == 0.74` branch with the `fcmp/gt` of the next test; ours with the `0xf7` store.
  Tried a nested `>= 0.74`, `0.74 < version`, `option` set by `?:` and the stores hoisted.
- `CHBMediaDrivePanaYGFD13290::updateWithOldMechanism` (0x08055a18), `updateWithNewMechanism` (0x08056140),
  `updateDriveFirmware` (0x08057560), `executeInitialDriveAction` (0x08057904) and `getMechanicalStatus`
  (0x08058380): 1820/5160/868/1412/1056 bytes against 1832/5152/880/1424/1060, first drafts from the decompile with
  the firmware's strings and sense-code tests. The firmware's sjlj frames are 4 to 16 bytes larger;
  `getMechanicalStatus` copies its stack argument `status4` into a frame slot, as `checkFileCRCAndCalcDriveCRC`
  does (a local copy of `status4`, or assigning it, does not give it).
- `CHBMediaDrivePanaYGFD13290::getMediaBCAcode` (0x08057e94): 1264 bytes against 1260, the same clamp of `code`
  as `FTenDVBase::getMediaBCAcode`.
- `CHBMediaDrivePanaYGFD63790`: the same nine as `PanaYGFD13290` with the same differences, from `setActiveSlot`
  (0x08059144) to `getMechanicalStatus` (0x0805c394); its source is `PanaYGFD13290`'s but for the temperature
  functions and the one id string.
- `CHBMediaDrivePhilipsM5::uploadPagesTrackUpdPrgress` (0x0805d814) and `updateDriveFirmware` (0x0805e344):
  2784/2312 bytes against 2864/2308, first drafts from the decompile with the firmware's strings, error codes and
  exception table. Both save `fr12`-`fr15`; `updateDriveFirmware` passes `0` as the page count to both
  `checkFileCRCAndCalcDriveCRC` calls and the firmware data starts 0x24 bytes into the file.
- `CHBMediaDrivePhilipsM5::getMediaBCAcode` (0x0805ec48): 1356 bytes against 1352, the same clamp of `code` as
  `FTenDVBase::getMediaBCAcode`.
