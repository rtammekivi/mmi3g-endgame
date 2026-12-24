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
- `0804636c` calculateBounds: the logic matches, register allocation differs (original: node r10, y1 r11, x2 r12, w r13,
  h r6 spilled around the settings lookup, count and x1 on the stack; ours has count in r6 and node on the stack).
  Ruled out: declaration order, w/h order, `count = 1` against `++`, for against while, `continue`, split guards.
- `0804e6f4` parseOption: 14 lines off at 356 of 360 bytes. Needed: each skip and scan loop on `*line`, `if (*line ==
  '\0') return -1;` ahead of `text = line;` (the second skip loop's exits are then threaded into that `return -1`, which
  keeps it a block of its own and gives the null checks their `bra` to branch to), `for (i = 0, entry = names; ...)` and
  `found = i; *value = text;` in the hit. Left: the name scan. The firmware tests `(c != '\0') & (c != '=')`, space and
  tab ahead of the loop and again behind `line++` (ours rotates the first test only and keeps the two breaks at the loop
  top), and its entry test still compares with `'='`: ours has that folded to 1 by cse, because the two `return -1`
  tests stand in the same extended block. With the first skip loop on an `int c` (`while ((c = *line) != '\0' && ...)`,
  tests on `c`) nothing is folded and the size is 360, but the scan loop reloads the character and the result moves to
  `r0`. Ruled out for the scan: all four tests in one `while`, a `for`, `do`, `goto` and `continue` forms, `c` in the
  scan loop too, both `return -1` tests in one `if`, `name = line` ahead of them.
