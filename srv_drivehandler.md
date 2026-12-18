# srv_drivehandler

The disc drive handler (`usr/bin/srv_drivehandler`, CAM drive through `libmldr.so`): Harman's HB framework C++
(`HBOperatingSystemQNX`, `HBServices`, `CSGDriveHandlerStub`, `CSPLoaderControl*`), about 2300 functions. `make
srv_drivehandler` links firmware asm with the C objects of `layout/srv_drivehandler.cobjects`.

## Build facts

- The link is ndr's: `crt1 crti crtbegin`, every Harman object (`0x804375c`-`0x80743e0`), libsupc++'s `pure.o`
  (`src/ndr/supc++`), `libsocket.so.2 libecpp-ne.so.4`, GCC 3.4's libgcc with `_floatdisf` between `set_fpscr` and
  `divdi` (its two constants in `.rodata` ahead of `__clz_tab`), `libc.so.2`, libc.a's `slog.o`, `crtend crtn`.
- `.ctors`/`.dtors` (80 entries each) are link sections: every static constructor is in the Harman objects.
- Imports in `.dynsym` without a relocation (`clock_gettime`, `waitpid`, `spawnlp`, ...) and `__cxa_pure_virtual`
  (first seen through a vtable ahead of `SyncMutexLock_r`) take `namepos` lines at the first unit.
- Harman's C++ is GCC 3.4.4 `-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop` (MMI3GApplication's
  HB flags, frame pointer kept), not ndr's `-O2`; some units add `-fno-regmove` like their MMI3GApplication twins. A
  source's `/* cflags: */` line overrides the default. The HB framework sources under `src/MMI3GApplication/hb` port
  with their cflags and only their addresses changed. `tools/ndrcheck.py --bin srv_drivehandler <source>` is the
  compare loop. A ported `asmtree-syms` line names no import and no libc.a function (`slogf`): the link has no
  unit at those addresses.
- `QNX_usage` is `srv_drivehandler.use`, packed with `qnx_info.py --usage-raw`.

## Parked

- `FUN_0804c32c`, `FUN_0804c964` (8-byte struct copied from a global into `*r4`) and `FUN_0805aea4` (table lookup
  forwarded to `FUN_08055810`): the firmware loads the pool word ahead of the `r14` push; ours after it. A
  constructor member init, a by-value return and a local temporary did not move it.
- `FUN_0805b324`, `FUN_0805b33e` (three `short` stores): the firmware steps `r4` by 2 between stores, ours uses
  `r1 = r4 + 2` and `r4 + 4`; `p[i]` and `*p++` give the same.
- `FUN_0806e7dc` (drive notification handler, twin of `CSGDriveHandlerImpl::onNotify` in
  `CSGDriveHandlerImpl.cc` with three ids and the virtuals one slot lower): the firmware keeps `this`/`msg`/kind in
  `r11`/`r12`/`r13`, gives the default `CHBProcess` temporary its own slot (`r14+36`, frame 60) and recomputes
  `r14+16` at each use; the twin's source shape caches it in `r13` and shares the slot (frame 56).
- `FUN_08061400` (`CSPLoaderControlImpl::processEventSlotInfo`, slot loop between the two status loops of
  `CSPLoaderControlImpl.cc`): the second loop and the `changed` store match with an inline `LoaderInfo
  &getInfo()` on the status (`status.getInfo().slots[i] = lookup(si.status[i])`, the exit store reusing the loop's
  `r12`). The first loop keeps `i` in `r8` unreduced (`shll2; add si; @(4,r1)`, `add #1` before the print); ours
  either copies `i`/`i + 1` through `r2` (`for` with `i + 1`, `int i`, a `slot` local) or strength-reduces to
  `@r10+` (`i++` before the print, `do`/`while`, `++i` argument, a `const int *` walk).
- `FUN_08065554` (`CPollingThread` constructor: `CHBWorkerThread` base, `m_state(0)`, `m_frequency(cfg.frequency)`,
  `m_wrapper(CPMldrWrapper::instance())`, `m_count(0)`, retries `1000 / f * 180` and `* 3` or 1000 and 5, a local
  `MldrSettings` from the config passed to `configure`, then `reopen()`): the firmware computes `&cfg.mode` into `r11`
  in the prologue and `this + 64` into `r7` only before the branch; ours hoists `this + 64` into `r11` and `&cfg.mode`
  into `r12` (one more saved register). A `const unsigned char &` for the mode and a pointer local for the second
  retry count change nothing.
- `FUN_08060908` (`CPTracePersistence::read`: `m_size = 0`, `sprintf` the path, `fopen "rb"`, a `for (;;)` loop of
  `fread` into a 256-byte buffer, `break` on 0, the buffer's `CHBStream` base `write(data, n) != n` traced as an
  error, `fclose`): the code is the same but the firmware also saves `r12`, which nothing uses. A `char *p = data`
  pointer, `n` outside the loop, `while`/`> 0` forms and a `written` local do not add it.
