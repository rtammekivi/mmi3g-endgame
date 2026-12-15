# flashit

`make flashit` is byte identical with `etfs_write`, `etfs_verify` and `main` spliced in from `layout/flashit.park`
(`parkexe.py --literals`, then `strorder.py`). `get_info` and the data match from `src/flashit/flashit.c`; the
three parked functions differ in register allocation only, with the same control flow and calls (`main` 16 bytes
long).

Data order: `opts` is a global defined ahead of `_QNX_info` (globals come out in reverse definition order), and
`spinner` a static `const char[]`, whose string the original has between `opts`' `"/dev/fs0"` and `get_info`'s `"?"`.

## Parked: `etfs_write`, `etfs_verify`, `main`

Flags: `-O2 -fomit-frame-pointer -fno-regmove`; `err`/`errx` declared noreturn (no `err.h` in the QNX headers).

- `etfs_write`, `etfs_verify`: the original copies the `addr` argument to r9 in the prologue and keeps the raw
  cluster size (`clustersize + 16`) in r10; ours swaps the two. `addr` reused as the device offset brings
  `etfs_verify` from 300 to 230 diff lines. The transaction stores are in `fid, cluster, nclusters, tacode,
  dacode, sequence` order (other orders are worse).
- `main`: the erase loop keeps `spin` in r10, `verbose` in r11, `devfd` in r13 and `fflush` in r14; ours has r11,
  r10, r14, r13. The original sets `erase.status` from its own zero instead of sharing the spinner's, and loads
  `opts.verbose` after the start-address division. Its two `can't seek` errors stay separate (different
  registers for `addr`); ours cross-jumps them.

Ruled out: `rawsize` as a macro or declared last; `-fno-gcse-lm`, `-fno-strict-aliasing`, `-fno-unit-at-a-time`,
`-fno-cse-follow-jumps`, `-fno-caller-saves`, `-fno-schedule-insns` (no change or worse); `-fno-reorder-blocks`,
`-fno-gcse`, `-fno-force-mem` (much worse); per-phase `left`/`n`/`nread` declarations.
