# proc_scriptlauncher

Two functions of `main.c` are parked (`layout/proc_scriptlauncher.park`); the C versions stay compiled.

- `wait_medialauncher`: the original allocates `r3` to the `tv` constants (`4`, then a fresh `0` for `tv_usec`) and
  stores `tv_sec` between the `FD_ZERO` stores, so the constant was live across the DImode zero pair. Every order of
  `FD_ZERO`, `FD_SET` and the two `tv` stores, `struct timeval tv = { 4, 0 }` and `fd_set rfds = { 0 }` gives `r1`
  and the stores after the zeroing. Flags ruled out: `-fno-gcse`, `-fno-regmove`, `-fno-force-mem`,
  `-frename-registers`, sched2 superblocks/traces.
- `read_medialauncher`: `static long ret` (the `ret = read()` conversion makes GCC load `&ret` before the call, as in
  the pool order) leaves one pair: the original moves `fd` into `r4` before loading `read`'s address, ours loads the
  address first (it is created by reload, so it wins sched2's priority tie). `int ret` with the assignment in the
  condition, `read(fd, buf, 200)`, a `long fd` parameter and `char buf[200] = { 0 }` do not change it.
