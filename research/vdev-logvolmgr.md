# vdev-logvolmgr

Harman's logical volume manager (`usr/bin/vdev-logvolmgr`): serves `/dev/lvm` and `/mnt/lvm`, installs, checks and
mounts the navigation database packages. `make vdev-logvolmgr` links firmware asm with the C objects of
`layout/vdev-logvolmgr.cobjects`.

## Build facts

- Link: ld 2.16.1, `hashorder split`; libgcc's objects sit between `libsocket.so.2` and `libc.so.2` (`@SOCKET`,
  `@LIBC`), QNX's static slog behind `libc.so.2`.
- Harman's C is GCC 3.4.4 `-O3 -fno-regmove -fomit-frame-pointer` (`lvmflags` in `src/vdev-logvolmgr/build.sh`). Without
  `-fno-regmove`, functions of any size keep a wrong copy or two (`mov r9,r3; add #21,r3` against `add #21,r9`).
- `layout/vdev-logvolmgr.cobjects` holds `split` lines: one source per original file, one object per function, so
  `-O3` inlines static helpers as the original did. A function gets its address from its `__asm__("FUN_<address>")`
  declaration; one without an address is compiled but dropped.
- Every function starts on 32 bytes; `layout/vdev-logvolmgr.bodies` has the real starts (Ghidra had put many behind
  their first pool load).
- `LVM_TRACE(level, line, ...)` is the original's debug macro with its source line; `__FUNCTION__` gives the names.
  `lvm_loglevel` is an enum: its load moves over `int` stores, which an `unsigned` would not.
- `LVM_BADPTR` compares with `NULL` and `-1`.
- Files link in alphabetical order of their source names (`io_close`, `io_dir`, `io_hello`, `io_lseek`, ...), so a new
  function's neighbours tell which file it belongs to. The readers between `io_write` and `lvm_term` are `loader_` files:
  in `res_config.c` the helpers defined ahead of them would be inlined.
  `res_recalculate_dependencies` has `res_recalc.c` for the same reason: it calls the list lock that `res_list.c` would inline.
- `-O3` turns on `-frename-registers`: a function that differs only in scratch registers has its if/else arms in the
  other order in the source.

## Parked

- `res_comm_check_input` (`0x0804cf60`), 71 of 224 halfwords: the same instructions, three registers rotated (the input
  buffer's `rd` base in `r9`, `c` in `r11`, the line offset `0x4030` in `r12`; ours `r11`, `r12`, `r9`) and `mov #0,r0` in
  two delay slots. Global allocation has to rank base > `comm` > `c` > offset; ours ranks offset (922) > `comm` (891) >
  base (766) > `c` (711). With the line-end arm predicted at 27 to 34% instead of 50% the order comes out right, but a
  `goto` in the arm (30%) moves the arm out of line; nothing natural gives it the call prediction, its first block has
  no call. Needed: the `sem_wait` loop and the read loop inside an outer loop whose condition can never hold (`do { while
  (sem_wait...) ; do {...} while (c >= 0); } while (c >= 0)`), which hoists both buffer addresses to the entry. Ruled
  out: no outer loop, `for (;;)` with `continue` for the retry, `goto` and `do` forms of the retry, `continue`, `return 0`
  and `goto` at `c < 0`, `continue` for the line end, a local pointer to the input buffer, inline helpers for the line end,
  `if (c >= 0) {...; continue; }` forms of the read loop (78 at best). The firmware's `bf.s`/`bt.s` with `mov #0,r0` say
  its `c < 0` exit is predicted taken while the loop stays hot; ours predicts it as a loop exit (5%).
  Also ruled out: `if (c < 0) continue;` (the exit is then predicted 25% by the continue and opcode heuristics instead
  of 5% as a loop exit, the slots stay empty and the order becomes `comm`, base, offset, `c`; 41), the whole character
  handling in an inline that returns at `c < 0` (same code as the draft), the line end as a flag or an inline predicate
  compared with 1 or 0, `__builtin_expect`. Draft: `out/drafts/vdev-logvolmgr/res_comm_check_input.c`.
- `res_filedef_check_integrity` (`0x08052120`): 1208 of 2144 halfwords, 1038 of 1431 instructions equal; exact up to
  `0x080521a6`, so the prologue and both flags in `r13`/`r14` match. Draft `out/drafts/vdev-logvolmgr/
  res_filedef_check_integrity.c`. What the allocator says is still missing:
  1. `ret` has to be live over the check area loops (it then conflicts with `r13`/`r14` and goes to the stack). The draft
     does it with `else if (ret == 0)` ahead of the partial check, which leaves a test the firmware does not have.
  2. The progress code is `last = percent; now = done; if (total / 100 != 0) now = done / (total / 100); percent = now;
     if (last != now) ...`: `percent` in `r9` over the back edge, `last` at 980, the new value in `r13`. The new value
     has 3 references (priority 3.33) and loses `r13` to the 64-bit `left` (2.14, times 2 for its size); a fourth
     reference is enough, but regmove (`optimize_reg_copy_1`) turns the compare's into `percent`. With both forced by an
     `asm`, `checks` still moves to `r14` and the area loops' offset stays 4 bytes low.
  Needed: a chain of `if (ret == 0)` blocks (`dir != NULL && ret == 0` first, `(checks & 0x40) && ret == 0` last), both
  flags `= 0` at the top, set by the two strings and cleared with `if (!(checks & 2))`, the limit read three times,
  `areas[i][k++] = strtol(...)` with `j += 2`. Ruled out: `last = percent` behind the compare (gives `last` a register),
  an inline function that takes `last` (the copy is propagated away), other forms of the `RES_BADOBJ` guard (a main path
  at 45-47% would also free the registers, no guard gives that), 48 ways to set and mask the flags.
- `res_filedef_if_ctl` (`0x080531e0`): 55 of 2304 halfwords at the exact size, block layout and callee-saved registers
  match; left are 16 of 263 rename chains, the first in `ACTIVATE`: the address of `basename` in `r9` (ours `r14`), then
  the trace's `printf` in `r13` (ours `r9`) and `links` in `r14` (ours `r13`), and the same turn carried on to the end.
  All chains ahead of `ACTIVATE` match, so the case order up to there is right (`SET_CALLBACKS, 0x4395, GET_PATH,
  GET_STATE, LOCK, UNLOCK, 0x8056, 0x100b, 0xb, ACTIVATE, THOROUGH_CHECK, 4, WRITE_ENABLE, QUICK_CHECK, 0xb001, GET_NAME,
  DEACTIVATE, ...`); no move of one arm or of two to four neighbours improves it. The firmware's turn says `r14` was
  given out once more just ahead of that call and the address did not take a call-clobbered register. Needed: `return X`
  in every case and `return -1` behind the switch, `obj->unmount(obj); ret = -20;` in `DESTROY` (its `return ret` then
  shares `r8` and the exit with the thorough check's), `if (ret != 0) { trace; state = 3; } return ret;` in the thorough
  check, `int ret = -22;` local to the `ACTIVATE` block (the lower pseudo wins the tie against the target path's
  address), `owner->ctl` in the write enable/disable arm with a `break` for no owner, `ret = trylock; if (ret != 0)
  {...} if (ret == 0) locks++`, `if (ok) return 0; return -8` after the chunk check. Ruled out in `ACTIVATE`: `ret =
  -8` ahead of the second join or only in the `NULL` arm, a local for `basename`'s result, the first join inside the
  test, nested tests, doubled statements (they merge before the renamer), 45 more forms of the
  `ACTIVATE` and `0xb` arms, `WRITE_ENABLE` and its counterpart as separate cases, about 7000 `if`/`else` arm swaps. The `strcpy` tails of `GET_NAME` and `4` merge
  after reload and their one chain sits with the later arm, so `GET_NAME` ahead of `ACTIVATE` does not give `r14` out there.
  The renamer walks the blocks in source order, so the first chain that differs is the `basename` address (the thorough
  check's trace is laid out earlier but renamed later). There `r5`, `r6` and `r7` are free too and in ours older than `r9`
  (given out last by the third call of the unlock error trace), so `r14` being taken would not give the firmware's `r9`:
  the tick order ahead of `ACTIVATE` differs although every earlier chain has the firmware's register. The firmware's
  picks from there on (`r9 r5`, `r4 r6 r7`, `r12 r13`, `r10 r11 r14 r3`) need the order `r9 < r5 < r4 r6 r7 < r12 < r13 <
  r14 < r3`; ours is `r14 < r10 < r5 < r4 r6 r7 < r12 < r9 < r8 r2 r11 r13 < r3`. So one chain that takes `r14` is renamed
  between the `0xb` arm's 64-bit add and `ACTIVATE`'s first block in the firmware, and the one that takes `r9` ahead of
  the `UNLOCK` arm's `pthread_mutex_unlock`. Draft `out/drafts/vdev-logvolmgr/res_filedef_if_ctl.c`; `rnreg_map.py`
  beside it lists each chain of the `.rnreg` dump with the firmware's register (run it next to a `-dP` assembly and
  the `ccmatch.sh -d` output).
- `loader_filedef_read` (08045400): 521 halfwords at the exact size (dead loop with an empty body); stack slots, block order and the calls match, the scratch
  registers and the loop after `res_config_expand_newlines` differ. The firmware keeps a dead loop there that counts up to
  `len` and tests its entry against a second zero register. Needed: `fopen` in both arms of the global flag test,
  `struct stat` inside the `fd != -1` block, the `case 12` arrays declared without braces, no NULL test in the item
  lookup. Ruled out for the loop: sum, xor and count accumulators, an inline counting helper, a test of the sum.
- `res_package_if_ctl` (0805a580): the calls and the block layout match, about 70 instructions differ besides registers. The
  `-O3` renamer gives the `case` order: `SET_CALLBACKS, 7, GET_SET, 0xb001, PACKAGE_RECALC, FREE, GET_OWNER, THOROUGH_CHECK
  (with QUICK_CHECK), 4, WRITE_ENABLE, 0xb, LOCK, UNLOCK, DESTROY`, then `GET_DESCRIPTION`, and `ACTIVATE, DEACTIVATE,
  GET_FILEDEFS, GET_PROJECT, GET_INFO` last; `7`/`GET_DESCRIPTION` and `4`/`GET_NAME` can trade places. Needed: `state = 2;
  checks = 0; pkg->base.info.checks = 0;` in the recalculation. Left: `DESTROY` keeps `i` in `r11` and the lookup's address
  in `r14` (ours `r13`, `r11`), `GET_DIGEST` tests its byte in `r0`, `INSTALL` has a zero register for each 64-bit half.
  Ruled out for `DESTROY`: `i` local, declaration orders, loop forms, `continue`, nested tests, a separate reference count.
  The epilogue's stack adjustment takes its scratch from the same renamer ticks: `r3` in the firmware, `r9` in ours.
