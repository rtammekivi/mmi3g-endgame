# flashit

`make flashit` is byte identical with `main` spliced in from `layout/flashit.park` (`parkexe.py --literals`, then
`strorder.py`). The rest matches from `src/flashit/flashit.c`; `main` differs in register allocation and block
order only, with the same control flow and calls.

Data order: `opts` is a global defined ahead of `_QNX_info` (globals come out in reverse definition order), and
`spinner` a static `const char[]`, whose string the original has between `opts`' `"/dev/fs0"` and `get_info`'s `"?"`.

## Parked: `main`

Flags: `-O2 -fomit-frame-pointer -fno-regmove`; `err`/`errx` declared noreturn (no `err.h` in the QNX headers).

The draft is about 300 differing instructions in an aligned diff (from 500): no `end` variable (the F3S branch uses
`addr + fsize`, ETFS `fsize + addr`), `addr` declared per branch, per-phase `left`/`n`/`nread`, a `do`/`while`
verify loop reading into `nread`, and block-local `ret`s. What still differs:

- The gcse pseudo for `&opts` gets r10 and the `devctl` NULL zero r11; the original has them the other way round,
  which shifts every use including the ETFS branch.
- The erase head loads `opts.verbose` through that pseudo before the start-address division; the original reloads
  `&opts` after it. `&erase` is in r3 where the original has r2, and the program phase reaches `fsize` through an
  `r15+0xfc` base instead of `mov.w 0x110,r0; @(r0,r15)`.
- ETFS: cse replaces `addr` with the product after the size test; the original keeps `addr` in r10. Swapping the
  comparison operands does not change it.
- Cold blocks come out in a different order (the original's strings: can't write, `DCMD_F3S_ERASE`, `FAILED!!!`,
  read src, read dev, could not close, address+size, can't read %d bytes, not a flash raw, can't stat, can't seek,
  can't rewind, `FAILED! [%s]`), and the original keeps its two verbose `printf` blocks and two `can't seek`
  errors separate where ours cross-jumps them.

Ruled out (aligned score against 301): `-fno-defer-pop` 299 (fixes the erase `devctl` pop and `fflush` in r14 but
nothing else), `-fno-gcse-lm`, `-fno-strict-aliasing`, `-fno-unit-at-a-time`, `-fno-caller-saves`,
`-fno-schedule-insns` (no change or worse); `-fno-cse-follow-jumps` 341, `-fno-rerun-cse-after-loop` 318,
`-fno-cse-skip-blocks` 425, `-fno-if-conversion2` 579, `-fno-crossjumping` 641, `-fno-loop-optimize` 635,
`-fno-thread-jumps` 772, `-fno-reorder-blocks` 1091; `-fno-gcse`, `-fno-force-mem`, `-fno-if-conversion` break
`etfs_write`/`etfs_verify`. A greedy sweep over declaration order, independent statement swaps and comparison
flips found nothing below 301; one function-level `n` for all phases and an `end` variable are worse.
