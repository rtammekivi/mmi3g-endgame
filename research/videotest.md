# videotest

Harman's dev-videoctrl test tool (`usr/bin/videotest`, `PLABEL` `PL_qnx_dev-videoctrl_08152A`, QNX 6.3.2 PSP3),
GCC 3.4.4 C, 15 functions behind the asm-first link (ld 2.16.1, `hashorder split`).

- `e_flags` 0xb (sh2e): units and C objects are assembled with `--isa=sh2e`.
- Link: `crt1 crti crtbegin <units> libgf.so.1 libc.so.2 crtend crtn`, crt objects with `SHARED=1`. No static
  slog or libgcc: `__sdivsi3_i4` and `__set_fpscr` come from libgf.so.1.
- `_QNX_info` is the first `.rodata` object.
