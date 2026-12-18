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
- Static initializers with stack arguments or more than one `g` block (`FUN_080447c8`, `FUN_08046310`,
  `FUN_0804a9e4`, `FUN_08050684`, `FUN_080522f8`, `FUN_0805a6cc`, `FUN_080626a0`, `FUN_0806699c`, `FUN_080681ac`,
  `FUN_0806c570`): not tried by hand; the generated single-`g` shape differs from the first stack-argument call.
