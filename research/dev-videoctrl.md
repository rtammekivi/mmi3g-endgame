# dev-videoctrl

Harman's video input resource manager (`usr/bin/dev-videoctrl`, `PLABEL` `PL_qnx_dev-videoctrl_08152A`, QNX 6.3.2
PSP3), GCC 3.4.4 SH4A C against libgf.so.1, 24 functions behind the asm-first link (ld 2.16.1, `hashorder split`),
videotest's recipe with `--isa=sh4a`.

- Link: `align.o crt1 crti crtbegin <units> libgf.so.1 libc.so.2 crtend crtn`, crt objects with `SHARED=1`. No
  static slog or libgcc: `vslogf`/`slogi`/`slogb`, `__set_fpscr` and `__movstr_i4_*` come from libgf.so.1.
- `.text` starts 32-aligned (`_btext` `0x08041760`, the PLT ends before it): `align .text 5` in
  `units/align.o`, linked first.
- `qnx_info.py --fill-bss --data-paddr`.
- C flags: `-O2 -fomit-frame-pointer -fno-regmove -m4a` (`build.sh` default), functions and loops 32-aligned. The log unit is readsmart's `hblog.c`.

`devctl.c`, `fpga.c` and `i2c.c` share strings with `main`, so placing `main` needs all three merged into one file.

## Parked

- `main` (08044700): 23 of 2240 halfwords differ. Shape that gives this:
  - Inlined helpers `attachCapture(Config *c, unsigned i)`, one `init7113`/`init7118`/`init7179`/`init7180(Config *c, unsigned i)`
    per chip (own id byte, own bus word) and an `initProcessor` that dispatches on the type. Called with `&config`.
  - The signal loop's index is reused for the `getopt` result; the option errors follow the good path
    (`if (level <= 7) { ...; break; } logError(...); return -1;`); the dispatch loop is `for (;;)` with a `break`.
  - `init7180` retries: `tries = 0` in all three arms, FPGA arm first, then capture, then the "VPConnect" error.
  - Left, all in `init7180`: the `NULL` of `devctl` shares a zero register set before the device test, r10 in the firmware,
    r9 in ours; after the "Invalid parameter" call (r2 against our r0) the reload registers of the last wait loop are
    rotated by two.
  - Ruled out: per-arm counters, a wait helper with the counter by value or reset inside, a connect helper with or without
    a result variable, an error flag, `ret` zeroed and assigned from `devctl`/`open`/`readI2C`, `switch` on the type,
    capture arm or wait arm first, validating the type first, everything written directly in `main`.
