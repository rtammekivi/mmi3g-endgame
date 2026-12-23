# videotest

Harman's dev-videoctrl test tool (`usr/bin/videotest`, `PLABEL` `PL_qnx_dev-videoctrl_08152A`, QNX 6.3.2 PSP3),
GCC 3.4.4 C, 15 functions behind the asm-first link (ld 2.16.1, `hashorder split`).

- `e_flags` 0xb (sh2e): units and C objects are assembled with `--isa=sh2e`.
- Link: `crt1 crti crtbegin <units> libgf.so.1 libc.so.2 crtend crtn`, crt objects with `SHARED=1`. No static
  slog or libgcc: `__sdivsi3_i4` and `__set_fpscr` come from libgf.so.1.
- C flags: `-O2 -fomit-frame-pointer -fno-regmove -m4` (`build.sh` default), functions and loops 32-aligned.
- `_QNX_info` is the first `.rodata` object.

The strings that several units use (`s_08043a84`, `s_08043adc`) stay in asm and are declared in `videotest.h`.

`main` ends its option loop with a dead `if (errors)` block. The firmware has an unused 8-byte stack slot between the
`-x` locals and `update`; an address-taken `Parameter` in code that GCSE removes leaves exactly that. What the original
block did is unknown.

## Parked

- `initGF` (08041900): 13 halfwords differ, only r8/r9 swapped between the layer loop index and `&layer`. Ruled out: initialising
  the index early, a separate layer number variable, while/for forms, a flags variable, the else form of the vcap test,
  one inlined attach helper for both arms, index and test order, the arms swapped, `i = layerIndex` before the test. Global
  allocation ranks the index (13 references) before `&layer` (3); the firmware's order is the other way round.
  In the `.greg` priorities the index would have to fall between `&vcap` (418) and the loop's `&layer` copy (612);
  no source form tried moves it there.
- `enterViewport` (08042000): only the entry of the viewport prompt loop differs. The firmware jumps to one copy of the
  `ret == 0 && value >= 0 && value < 10` test at the bottom, ours duplicates it at the entry. Ruled out: for/while/do forms
  of the outer loop, if/else, else-if and switch on the selection, both arm orders.
  The extra copy is made by bb-reorder (`.bbro`: `Duplicated bb 14` when connecting the trace that ends at the bottom of
  the outer loop). Also ruled out: `continue` instead of an inner loop, `for (;;)` with `break` for either prompt loop, a
  ternary for the heading, other splits of the `ret`/`value` test, compiling it in one file with the other units.
  Closer with a limit variable per prompt loop (`max > value`), `int ret = 0` and `do`/`while` loops with `x1 = value`
  after them: then the firmware still loads the `scanf` address into `r14` above the `'M'` test and tests the
  selection once, ours twice.
