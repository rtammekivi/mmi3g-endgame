# srv_drivehandler

The disc drive handler (`usr/bin/srv_drivehandler`, CAM drive through `libmldr.so`): Harman's HB framework C++
(`HBOperatingSystemQNX`, `HBServices`, `CSGDriveHandlerStub`, `CSPLoaderControl*`), about 2300 functions. `make
srv_drivehandler` links firmware asm with the C objects of `layout/srv_drivehandler.cobjects`.

## Build facts

- The link is ndr's: `crt1 crti crtbegin`, every Harman object (`0x804375c`-`0x80743e0`), libsupc++'s `pure.o`
  (`src/ndr/supc++`), `libsocket.so.2 libecpp-ne.so.4`, GCC 3.4's libgcc with `_floatdisf` between `set_fpscr` and
  `divdi` (its two constants in `.rodata` ahead of `__clz_tab`), `libc.so.2`, libc.a's `slog.o`, `crtend crtn`.
- The two firmwares' files differ in one constant besides the load address: the checksum `main` passes to
  `hbRunProcess`, which `build.sh` defines for bnav.
- `.ctors`/`.dtors` (80 entries each) are link sections: every static constructor is in the Harman objects.
- Imports in `.dynsym` without a relocation (`clock_gettime`, `waitpid`, `spawnlp`, ...) and `__cxa_pure_virtual`
  (first seen through a vtable ahead of `SyncMutexLock_r`) take `namepos` lines at the padding after `FUN_080437f4`, the first unit that no C fills.
- Harman's C++ is GCC 3.4.4 `-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop` (MMI3GApplication's
  HB flags, frame pointer kept), not ndr's `-O2`; some units add `-fno-regmove` like their MMI3GApplication twins. A
  source's `/* cflags: */` line overrides the default. The HB framework sources under `src/MMI3GApplication/hb` port
  with their cflags and only their addresses changed. `tools/ndrcheck.py --bin srv_drivehandler <source>` is the
  compare loop. A ported `asmtree-syms` line names no import and no libc.a function (`slogf`): the link has no
  unit at those addresses.
- `QNX_usage` is `srv_drivehandler.use`, packed with `qnx_info.py --usage-raw`.
- Code hidden in literal pools (a function only a vtable or a pool word names) counts as part of the unit before it;
  each one is named at its own address.
