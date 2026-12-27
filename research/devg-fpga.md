# devg-fpga.so

QNX graphics driver for the Basic's Harman/Becker FPGA (GHuber, 2007, PL_qnx_devg-fpga_07505A), QNX DDK 6.3.2 structure.
Every function is exported, so `.dynsym` names them all. `src/devg-fpga/build.sh` links it from `layout/devg-fpga.link`
with firmware asm for what is not in C yet.

- Link order: driver objects, `libffb.so.2`, disputil (`disp_*`, `cache_*`), libgcc, `libc.so.2`, slog. The `@ffb` and
  `@libc` marker objects put the libraries there, which orders `.dynstr`.
- disputil, libgcc and slog (12f20-16260) are stock QNX code and stay in asm.
- The copy in `ifs-emg` (`lib/dll/devg-fpga.so`) is the same file: only `p_paddr` of the two `PT_LOAD`s differs, which
  mkifs sets. The card build repacks `ifs-root` and `efs-system` only, so that copy stays with the stock image.
- GCC 3.4.4 `-O2 -fPIC -fomit-frame-pointer -fno-regmove -ffast-math`, strict aliasing on, no `-g`.

## Parked functions

`park <function>` in the layout splices the firmware body over the C one; a static function also gets its address and size.

- `fpga_3d_span_complex_x888` (span_x888.c): exact size, 363 of 2910 halfwords differ; `fpga_3d_span_complex_x555` (span_x555.c):
  6110 for 6142 bytes, 165 instructions differ. Both came from one source, and what is left is the same in both:
  - The stencil blocks for `GREATER` and `EQUAL`, and those for `LEQUAL` and `LESS`, stand in swapped places. No order of the cases
    (all pairs of swaps) nor form of the two arms gives it.
  - The factors: the firmware computes a case's value into `r1` and copies it to all three (`r2`, `r7`, `r0`), also for `a` alone, which
    CSE folds unless the temporary is one variable of the function (`factor`). `ONE` in `default` is copied blue, green, red, the others red, green, blue.
  - x888 has `srcRed` in `r4` and `factorRed` in `r6`, the firmware `r6` and `r2`. `srcRed` is allocated too late: the live length of a variable
    doubles for each equal constant at the head of its assignments, here the two zeros of `ONE_MINUS_DST_ALPHA` and `ZERO`. x555 has one
    and the right registers, but any other place for the two cases changes what is spilled (1287 instructions differ).
  - x555 is 32 bytes short; the missing instructions were not located.
  Ruled out: one form of assignment for all cases of a switch, a block-scoped temporary per case (one more spill), other forms of the
  `constant` tests. Judge a change with the registers masked first; the exact count jumps by 1500 when a spill changes.
