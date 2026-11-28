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
- Harman's C++ is `$GCC_3_4_4_SJLJ` `-m4a -Os -fdelayed-branch -fomit-frame-pointer -fno-builtin -fno-crossjumping
  -fno-regmove -fno-rtti -fno-strict-aliasing`, unit-at-a-time, exceptions on, `bool` one byte, one class per file
  in alphabetical order. Vtables are linkonce in every unit that needs them; the kept copy is the first unit's.
- A namespace-scope `const` with an initializer emits `.rodata` at the top of the unit, before the vtables; in the
  firmware the vtables come first, so such definitions go at the end of the file (`mpsEmptyString`).
- A constructor's clones go where their first caller pulls them: `CHBMediaDriveString(const char *, unsigned,
  unsigned)` is defined after `trim()`, its `C1` sits before `trim` and its `C2` after.
- The runtime after the Harman units: libsupc++ (`eh_alloc` .. `eh_type`, `cp-demangle`), `unwind-sjlj`, all PIC
  `-O2` with frame pointers, 32-byte aligned, weak, from QNX's own 3.4.4 build; QNX's slog is the SDK's
  `slog-1.17-nopic` with `__slog_mux` local.

## Parked

- `CHBMediaDriveVerboseOutput` (whole unit, 0x080605e4): all eight functions match, but `__tcf_0` (the `atexit`
  destructor of `getInstance()`'s `singleInstance`) is the unit's last function in the firmware, after `printF`,
  with `D1 C1 C2 D2` first. With `getInstance` defined in the class and a dead `if (0) getInstance()` in any
  function, `__tcf_0` lands right after `D1`; defined at the end of the file it lands before its first user and
  the clones come out `C2 C1 D2 D1`; `-fno-unit-at-a-time` drops the dead call and with it `__tcf_0`. Every Harman
  unit that uses the singleton has the same `__tcf_0` at its end except `CAtaDrvUpd` (first), so this blocks most of
  them. GCC 3.4.6 orders them the same. Not yet tried: a `getInstance` reached only through another inline
  function or a macro the units share.
- `CHBMediaDriveSenseData::setData` (0x0805f714, unit at 0x0805f618): 11 of 24 halfwords differ in the best shape
  (`int valid = (data != 0 && size != 0);` then the clamp and `memcpy`, else `memset`). The firmware keeps `this` in
  `r3`, `mSize` in `r1`, clamps `size` in `r6` and reloads `mpData` (`@(8,r3)`) in `memcpy`'s delay slot; plain `&&`
  as the condition adds an `extu.b`. The unit also ends in `__tcf_0` (see above), so it waits for that too.
