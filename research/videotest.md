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
  no source form tried moves it there. By `.lreg` refs, block frequency and length the index stands at 1463 and would
  have to drop below 612, which fewer than 8 refs alone (975) does not reach. Reusing the index for the result of
  `gf_display_attach` makes it conflict with `&displayIndex` (the index then keeps r8 and `&displayIndex` moves to r9,
  16 halfwords): that conflict gives the firmware's registers only if the index also ranks below `&displayIndex` (678).
  `register int i __asm__("r9")` is far off (259). Draft: `out/drafts/videotest/initGF.c`.
- `enterViewport` (08042000): only the entry of the viewport prompt loop differs. The firmware jumps to one copy of the
  `ret == 0 && value >= 0 && value < 10` test at the bottom, ours duplicates it at the entry. Ruled out: for/while/do forms
  of the outer loop, if/else, else-if and switch on the selection, both arm orders.
  The extra copy is made by bb-reorder (`.bbro`: `Duplicated bb 14` when connecting the trace that ends at the bottom of
  the outer loop). Also ruled out: `continue` instead of an inner loop, `for (;;)` with `break` for either prompt loop, a
  ternary for the heading, other splits of the `ret`/`value` test, compiling it in one file with the other units.
  Closer with a limit variable per prompt loop (`max > value`), `int ret = 0` and `do`/`while` loops with `x1 = value`
  after them: then the firmware still loads the `scanf` address into `r14` above the `'M'` test and tests the
  selection once, ours twice.
  bb-reorder rotates a loop instead of copying its header only when the back edge has more than 4/5 of the header's
  frequency (`Rotating loop` in `.bbro`); the viewport test has 1178 of 2404 on the outer back edge and is not the first
  block of its trace: the block that loads the `scanf` address (split off the `'M'` edge) is. The firmware has that load
  in the `'M'` test's own block, ahead of the branch, so its load is not on the edge into the loop. Also ruled out on the
  limit-variable draft: the prompt as `if` with `continue` (both senses), `__builtin_expect` on the prompt test,
  `if (... == 'M') for (;;)` without `else`, and `while (toupper(selection) == 'M')` around the loop (the load moves
  ahead of the test but the loop becomes the fall-through arm). Drafts: `out/drafts/videotest/enterViewport.c`,
  `enterViewport_while_mode.c`.
