# videotest

Harman's dev-videoctrl test tool (`usr/bin/videotest`, `PLABEL` `PL_qnx_dev-videoctrl_08152A`, QNX 6.3.2 PSP3),
GCC 3.4.4 C, 15 functions behind the asm-first link (ld 2.16.1, `hashorder split`).

- `e_flags` 0xb (sh2e): units and C objects are assembled with `--isa=sh2e`.
- Link: `crt1 crti crtbegin <units> libgf.so.1 libc.so.2 crtend crtn`, crt objects with `SHARED=1`. No static
  slog or libgcc: `__sdivsi3_i4` and `__set_fpscr` come from libgf.so.1.
- C flags: `-O2 -fomit-frame-pointer -fno-regmove -m4` (`build.sh` default), functions and loops 32-aligned.
- `_QNX_info` is the first `.rodata` object.

## Parked

- `initGF` (08041900): 13 halfwords differ, only r8/r9 swapped between the layer loop index and `&layer`. Ruled out: initialising
  the index early, a separate layer number variable, while/for forms, a flags variable, the else form of the vcap test.
- `enterViewport` (08042000): only the entry of the viewport prompt loop differs. The firmware jumps to one copy of the
  `ret == 0 && value >= 0 && value < 10` test at the bottom, ours duplicates it at the entry. Ruled out: for/while/do forms
  of the outer loop, if/else, else-if and switch on the selection, both arm orders.
