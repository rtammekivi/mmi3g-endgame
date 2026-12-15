# rdhex

`make rdhex` is byte identical with `main` spliced in from `layout/rdhex.park`; the C `main` in `src/rdhex/rdhex.c`
is 133 bytes off. `hblog.c`, `options` and the slog, crt and libgcc objects match.

## Parked: `main`

The original keeps a second copy of `&opts.verbose` in r13 (`mov r12,r13` in the
delay slot of the first `opts.verbose` test, r13 pushed in the prologue) and reads `verbose` through r13 on the
devctl path only. Ours has the one register, so `main` is two instructions short and its literal pool and branches
move.

Flags: `-O2 -fomit-frame-pointer -fno-regmove -fno-gcse-lm`. `-fno-regmove` is needed for `hblog.c`.
`-fno-gcse-lm` keeps `value = 0` in memory as the original does; without it `main` is 124 lines off instead of 50.

Ruled out: SysRegsRead as an inline or static function (any body shape gives a second test of the devctl
result); `volatile` value or tmp; tmp declared in the block; `value = 0` per branch; `unsigned char verbose`;
`opts.verbose > 0`; `-fgcse-sm`, `-fgcse-las`, `-fno-strength-reduce`, `-fno-peephole2`, `-fno-caller-saves`,
`-fno-force-mem`, `-fno-thread-jumps`, `-fno-unit-at-a-time`, `-fno-schedule-insns`, `-fno-rerun-loop-opt`,
`-fno-sched-interblock`, `-fno-sched-spec`, `-fno-reorder-functions` (no change); `-fno-gcse`,
`-frename-registers`, `-fno-cse-skip-blocks`, `-fno-if-conversion`, `-fno-crossjumping` (worse).
