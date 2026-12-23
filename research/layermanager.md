# layermanager

Harman's display layer manager (`usr/bin/layermanager`; `src/ShowDisplayables` is its client side), 139 functions
behind the asm-first link (ld 2.16.1, `hashorder split`, `--gc-sections`).

- `e_flags` 0x17 (sh2a-or-sh4): units and C objects are assembled with `--isa=sh2a-or-sh4`.
- Link: `crt1 crti crtbegin <units> libgf.so.1 libimg.so.1 libsocket.so.2 libecpp-ne.so.4 libc.so.2 crtend crtn`,
  crt objects with `SHARED=1`. No static slog or libgcc: `vslogf`/`slogi`/`slogb`, `__set_fpscr`,
  `__movstrSI12_i4` and `__fpscr_values` (a copy) come from libc.
- `slogi` and `slogb` were referenced only by collected code (`gcname`).
- `textalign 2`: `.text` starts 4-aligned at `0x080424ac`.
- mkifs_strip form: `mkifs_strip.py --fill-bss --size 110592`.
- C: GCC 3.4.4 `-Os -fno-omit-frame-pointer -fno-strict-aliasing -fno-unit-at-a-time -fno-crossjumping
  -fno-rerun-cse-after-loop` (srv-hddmgr's set, the build's default for `layout/layermanager.cobjects`), assembled with
  `--no-pad-sections`.
- The author's shape: locals initialised at the declaration (`int i = 0;` ahead of `for (i = 0; ...)`), one `if` with an
  early return per argument check, `key == map->keys[i]` operand order.

## Parked

- `0804433c` isVideoLayerMoved: 21 of 88 halfwords with every arm as `if (x != y) return 1; return 0;` and a
  `return 0` in each empty arm (all of them 2-byte shifts but one spot). Every compare arm is the flag form
  (`subc r1,r1; add #1,r1`, noce in ce1, which needs the arm's own `return 0`), and ce2 hoists the single-predecessor
  `return 0` of the null check, chip 3, the EMP test, `nlayers <= 2` and chip 6 above their branches (`mov #0,r1` in
  the slot). Only the last `return 0` after the chip 9 test stays a block of its own (`bf.s` to it with `add #64,r2`
  in the slot); ours hoists that one too (find_if_case_2). Giving the last block a second predecessor stops the
  hoist but costs elsewhere: the chip 9 arm falling into it loses its flag form (7 halfwords), `nlayers <= 2` falling
  into it loses the inner flag form or takes `add #64,r2` in its slot (8), the EMP test jumping to it leaves a plain
  `bt` (the trapping load after it fills an annulled slot, 2 bytes short), chips 3 or 6 take the next `cmp/eq` in the
  slot, the null check moves the result to `r0`. reorg does not copy `mov #0,r1` from a shared block when the other
  path touches `r1`, so the second predecessor is not one of the visible branches. Open: what keeps ce2 from
  hoisting a one-instruction `return 0` there (two predecessors, more than one insn, or a set that is live).
  Ruled out besides: a result variable in every style, an inline helper, `do { } while (0)`, narrower return types,
  `chip == 4 && empOption == 2` as its own arm, the last arm as `!= 9`, as `&&` or outside the chain.
- `08044424` getVideoLayerPosition: the logic matches, 129 of 146 halfwords at best, in where the `return -1` blocks
  after the loops sit and in the counters: the firmware has a different register per loop (`r1` in the first loop,
  `r7` in the EMP loop, `r3` later), so each loop has its own counter. Ruled out: a function-level index, a position
  variable, an inline helper, breaks, a block-local `unsigned i` per loop.
- `0804636c` calculateBounds: the logic matches, register allocation differs (original: node r10, y1 r11, x2 r12, w r13,
  h r6 spilled around the settings lookup, count and x1 on the stack; ours has count in r6 and node on the stack).
  Ruled out: declaration order, w/h order, `count = 1` against `++`, for against while, `continue`, split guards.
- `08042714` dataWriteHandler: 5 halfwords off. The original ends the buffer with the zero register that initialised
  `rest` (`r10`); ours reuses the known-zero xtype: for a constant in a narrower mode cse takes the newest register
  of the equal class. Ruled out: declaration order and dead zero initialisers, switch or a variable for the xtype
  test, char and int zeros, `xtype & MASK` without `!= NONE`, `rest = NULL` as a statement at three places.
- `0804e6f4` parseOption: 23 instructions off. The original keeps the character in r0 (tested again after the skip loop)
  and returns -1 through r1; the first test of the name scan and the order of the zero and pointer copies in the lookup
  loop differ. Ruled out: `||` against separate guards, while/for/break loops, a switch on the delimiter, an entry
  pointer against an index, nested else forms.
