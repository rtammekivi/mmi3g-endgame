# showtimes

`make showtimes` is byte identical with `main` spliced in from `layout/showtimes.park` (written by
`tools/parkexe.py` from the firmware bytes and the unstripped rebuilt link); its near-miss C is
`src/showtimes/showtimes.c`, 19 bytes off at the start of `main`'s first `printf`.

## Parked: `main`

The original keeps `&progname` in r8 (loaded at the top of `main`, stored to after `basename`) and loads
`"%s: %s\n"` into r8 after the `info_version` call; ours loads the format into r8 at the top and `&progname` into r1
just before the store. The literal pool order follows (`progname` and the format swap slots).

Ruled out: `progname` as a local static, a global, a one-member struct or a one-element array;
`printf("%s: %s\n", progname = basename(__progname), ...)`; the version in a variable or only in `buf`; moving the
`tpms` or `t8` initialisers into statements; `-fno-schedule-insns`, `-fschedule-insns`, `-fno-caller-saves`,
`-fno-defer-pop`, `-fstrict-aliasing`, `-fno-function-cse`, `-fno-cse-follow-jumps`, `-fno-peephole`,
`-fno-rerun-loop-opt`, `-fno-thread-jumps`, `-fno-delayed-branch` (all still 19 bytes). `-fno-gcse`,
`-fno-regmove`, `-fforce-addr` and `-fno-force-mem` make it worse.
