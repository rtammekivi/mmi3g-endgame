# flashit

`make flashit` is byte identical with `main` spliced in from `layout/flashit.park` (`parkexe.py --literals`, then
`strorder.py`). The rest matches from `src/flashit/flashit.c`; `main` differs in register allocation only, with the
same control flow and calls (16 bytes long).

Data order: `opts` is a global defined ahead of `_QNX_info` (globals come out in reverse definition order), and
`spinner` a static `const char[]`, whose string the original has between `opts`' `"/dev/fs0"` and `get_info`'s `"?"`.

## Parked: `main`

Flags: `-O2 -fomit-frame-pointer -fno-regmove`; `err`/`errx` declared noreturn (no `err.h` in the QNX headers).

- The erase loop keeps `spin` in r10, `verbose` in r11, `devfd` in r13 and `fflush` in r14; ours has r11, r10,
  r14, r13. The original sets `erase.status` from its own zero instead of sharing the spinner's, and loads
  `opts.verbose` after the start-address division. Its two `can't seek` errors stay separate (different registers
  for `addr`); ours cross-jumps them.

Ruled out: `-fno-gcse-lm`, `-fno-strict-aliasing`, `-fno-unit-at-a-time`, `-fno-cse-follow-jumps`,
`-fno-caller-saves`, `-fno-schedule-insns` (no change or worse); `-fno-reorder-blocks`, `-fno-gcse`, `-fno-force-mem`
(much worse); per-phase `left`/`n`/`nread` declarations.
