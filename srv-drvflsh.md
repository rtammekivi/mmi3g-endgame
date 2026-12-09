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

- `CHBMediaDrivePanaYGFD13290::updateWithNewMechanism` (0x08056140): the draft is 5152 bytes like the firmware and
  differs in one swap: after `progressStep = (pageCount + 99) / pageCount` ours issues `sts fpul,r7` and the
  `progressStep` spill store before `ret`'s loop-test load, the firmware after it (store in the `bf.s` slot). Fixed
  this round: `key == 0 && asc == 0 && ascq == 0` (fold_truthop makes it an `unsigned char` or, hence the `extu.b`),
  `retries = 0;` after `setUpdateProgress` on a good page, and no argument to the "Even after %d retries" message.
  The `command`/`option` zero: cse takes it from `ret` (canonical pseudo of the zero class, it outlives the block),
  the firmware makes a fresh `mov #0,r7`. `(void)&ret;` (ADDRESSOF during cse) gives the firmware's zero, but the
  purged `ret` spills to a slot with no MEM_EXPR, so sched2 cannot separate its load from the `progressStep` store:
  that is the swap left. Without it (plain `ret`) the swap is gone and the zero and 8 bytes of pool shift come back.
  `__asm__ ("" : "+X" (ret))` before `if (opened == true)` also gives the zero, but blocks the `bt.s` slot fill
  (16 lines); at the top of the block it blocks scheduling (18). `volatile ret`, `ret = mUpdateResult`,
  `mUpdateResult = ret = ...`, `ret` declared before or after the member stores, `progressStep` as `const`, `int`, a
  reference temporary or assigned after `page`/`retries` do not fix either.
  Why: cse's wider-mode lookup turns every narrow `const 0` (the `unsigned char` zeros, also a separate
  `unsigned char`/`unsigned short`/`int zero` local) into a subreg of the qty's canonical reg, and `make_regs_eqv`
  makes `ret` canonical because it outlives the block. A purged ADDRESSOF reg is a fresh `gen_reg_rtx` without
  `REG_EXPR`, and `alter_reg` gives a slot a MEM_EXPR only for the decl's home pseudo, so `&ret` cannot keep it.
  Tried this round: `__asm__ ("" : "+X"(ret))` first in the `if (opened == true)` block fixes the swap but the
  spilled `X` operand moves `mov.l @(0,r3),r5`, renumbers one slot and adds 4 bytes; between `file`'s constructor
  and `open()` (`+X`/`+g`) it reloads the slot address into r0 (31 hunks); `+r` loads and stores `ret` around it;
  `=r`/`"0"(0)` as the initialiser and `+X` after the member stores move the top block; `*(volatile ...)&ret` at
  the loop test, final test or return (1710 halfwords); `ret = eUpdateRunning` moved into the block or before the
  loop (drops the top store of `ret`, frame shrinks); `setUpdateProgress(0)` for `mUpdateProgress = 0`.
  The swap needs sched2 to put the `ret` load before the `progressStep` store (dbr never moves a store past a
  load), so `ret`'s slot needs its MEM_EXPR. A zero local that outlives `ret` would become the canonical reg and
  reload would rematerialise it, but nothing in the source outlives `ret`: its last use is the copy after `file`'s
  destructor (the epilogue reloads `0x288`), so `int z = 0` used by an `asm` (`"g"`/`"X"`) before the return
  changes nothing. Also no change: `int`/`unsigned int ret` with a cast at the return; the zero for `command`/`option`
  laundered through `__asm__ ("" : "=r" (z) : "0" (0))` (cse feeds the asm `ret`'s value, loaded from its slot);
  `-fno-cse-follow-jumps`, `-fno-cse-skip-blocks`, `--param max-cse-path-length` break the rest of the unit.
  Type tricks on the `progressStep` store cannot help: with `-fno-strict-aliasing` every MEM is alias set 0, so
  only a MEM_EXPR on `ret`'s slot separates it. In the `(void)&ret` draft cse takes the zero from the
  `mUpdateResult = eUpdateRunning` temporary (canonical, set once, so reload rematerialises `mov #0,r7`); plain
  `ret` joins that class and outlives it. Tried this round without `(void)&ret`: an `int z = 0;` declared first
  with its last use after `ret`'s (`r = ret; __asm__ ("" : : "X" (z)); return r;`) keeps `z` canonical and gives
  both the `mov #0,r7` and the firmware's `progressStep` order, but `r` crosses `_Unwind_SjLj_Unregister` (the
  firmware loads `0x288` after it) and takes a slot (frame `0x31c` against `0x318`); `{ ... }` around `file` does
  not move the copy past that call. `return (EHBDriveFirmwareUpdateResult)(ret | z);` keeps an `or #0,r0` and the
  same slot. `__asm__ ("" : : "m" (ret))` (no ADDRESSOF, a real stack variable with MEM_EXPR) puts `ret` at `0x278`
  among the locals and shifts the frame layout (3900 halfwords). What is needed is a zero reg that outlives `ret`,
  whose last use is the epilogue's `0x288` load.
  Tried after that, without `(void)&ret` and with `int z = 0;` declared first (the unit at 9 halfwords with the
  draft): `return (EHBDriveFirmwareUpdateResult)(ret + z);` (4307), the same after `__asm__ ("" : "+r" (z))` (4490),
  `__asm__ ("" : "+X" (ret) : "X" (z)); return ret;` (4398) and `__asm__ ("" : "=r" (z) : "0" (z), "X" (ret))` before
  `ret + z` (4490). The `ret + z` forms put the result in a new pseudo that crosses `_Unwind_SjLj_Unregister`
  (frame `0x31c`); the `+X` asm keeps the frame but `command`'s zero is still a byte load from `0x288`.
  `make_regs_eqv` makes `z` canonical only when its last use is strictly later than `ret`'s, which nothing in the
  body can be: `ret` is read after the unregister call. A destructor of an
  object declared first runs before that call too, and its member would sit in memory.
  The compiler is ruled out as a difference within the binary: both functions sit in units whose other methods match
  with the same `$GCC_3_4_4_SJLJ` flags and SJLJ model, and `layout/srv-drvflsh.cobjects` gives no unit its own flags.
  No source shape found keeps a zero register live past `ret`'s read, so the swap likely needs a compiler-side
  difference that does not show in the other functions.
  Round after that, plain `ret` (no `(void)&ret`): the zero reaches `command` along cse1's path from the entry,
  which skips the inlined `c_str()` null block. A label between `ret = 0` and `command = 0` that keeps a use through
  cse1 starts a new cse block and gives the firmware's `mov #0`: a `__builtin_constant_p(fileCRC)` goto around
  `open()` (purged only after gcse), or a backward `goto` to before `open()` or before the `command` decl whose
  `bool again = false` test cse folds in the later block. Every such split recomputes `file`'s address
  (`r15+0x23c`) in the second block and spills it: frame `0x31c` against `0x318`, 2218-2272 halfwords. A forward `goto`
  that cse folds in the same block (`if (ret != eUpdateRunning)`) changes nothing: cse runs on past a label whose
  uses drop to 0. Also no change: five `c_str()` shapes (`if`/`?:`, either order, a local copy), empty
  `do {} while (0)` and unused labels (removed before cse). `ret`'s last use is the `r0` copy after the unregister
  call and every path stops at the `opened` join label, so `ret` is canonical whenever it joins the zero class.
- `CHBMediaDrivePanaYGFD63790::updateWithNewMechanism` (0x0805a154): the same function, the same draft and the same
  swap left.
