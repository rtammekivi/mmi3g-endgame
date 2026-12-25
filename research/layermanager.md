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

- `08044424` getVideoLayerPosition: the logic matches, 129 of 146 halfwords at best, in where the `return -1` blocks
  after the loops sit and in the counters: the firmware has a different register per loop (`r1` in the first loop,
  `r7` in the EMP loop, `r3` later), so each loop has its own counter. Ruled out: a function-level index, a position
  variable, an inline helper, breaks, a block-local `unsigned i` per loop.
  In the firmware `display` is `r2` and the first (Coral) loop walks it in place (`add #80,r2; mov.l @r2+,r0`, counter
  `r1`, which is also the result register, so its hit needs no copy), while the four later loops copy it (`mov r2,r1;
  add #80,r1`, counter `r3`, count `r7`) and end their hits in a `mov r3,r1` block each. The EMP loop's `add #1,r7`
  / `add #-1,r7` is only the delay slot's compensation. Ours has one register set for all loops (`display` `r7`).
  Also ruled out: an inline find helper for the later loops only, or for all (123/124 lines of 164).
  Draft: `out/drafts/layermanager/getVideoLayerPosition.c`.
- `0804636c` calculateBounds: the logic matches, register allocation differs (original: node r10, y1 r11, x2 r12, w r13,
  h r6 spilled around the settings lookup, count and x1 on the stack; ours has count in r6 and node on the stack).
  Ruled out: declaration order, w/h order, `count = 1` against `++`, for against while, `continue`, split guards.
