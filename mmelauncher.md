# mmelauncher

Harman's MME launcher, supervisor and database checker (`usr/bin/mmelauncher`). Build: `src/mmelauncher/build.sh`,
asm-first with C objects from `layout/mmelauncher.cobjects`.

## Build facts

- ld 2.16.1, QNX 6.3.2 crt objects (`SHARED=1`), no `.note`, `.bss` stored in the file (`mkifs_strip.py --fill-bss`).
  `DT_NEEDED` libgf, libFF-T2K, libsocket, libecpp-ne, libc: the libraries come from the firmware via `soshdr.py`.
- Objects: the main unit (`0x0804165c`-`0x08044358`, C++), the config unit (`0x08044358`-`0x08044ac0`, C++), then
  libc.a's `popen.o` linked behind `libc.so.2` (`object @LIBS`; its names follow the `libc.so.2` block in `.dynstr`).
- Harman's units are C++ (inline `getc` from `<stdio.h>` emitted out of line), GCC 3.4.4 `-Os -ffunction-sections
  -fno-exceptions -fno-builtin -fno-strict-aliasing -fno-crossjumping`. `-fno-builtin` shows as `*cfg` reloaded after
  every store into the `malloc`ed block; gcse stays on (it hoists the common `*cfg` and `i * 8` above a `braf`).

## Parked

- `cfg_read` (`0x080446f8`, config unit), still asm with its strings (`.rodata` from `0x0804644c`). Near-miss C:
  same control flow and calls, but the original spills `ret`, `fp` and `lineno` to frame slots past the three
  200-byte buffers and keeps `found`/`i`/`strcmp` in r13/r11/r12; ours keeps `fp` in a register and reuses the first
  `__get_errno_ptr()` result for `strerror(errno)`, where the original calls it again. `-fno-gcse` gets `ret` and
  `lineno` onto the stack but breaks `cfg_print`'s hoisting; flag sweeps (cse, regmove, scheduling, loop) do not
  help.
