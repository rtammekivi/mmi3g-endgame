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
- `res_package_if_ctl` (0805a580): 204 of 3392 halfwords at the firmware's size, the calls and the block layout match.
  Draft `out/drafts/vdev-logvolmgr/res_package_if_ctl.c`. The `-O3` renamer gives the `case` order: `0x100b,
  SET_CALLBACKS, 7, GET_SET, 0xb001, PACKAGE_RECALC, FREE, GET_OWNER, THOROUGH_CHECK (with QUICK_CHECK), 4, WRITE_ENABLE,
  0xb, LOCK, UNLOCK, DESTROY, GET_DESCRIPTION, GET_CUSTOMER, GET_STATE, GET_MARKET, GET_DIGEST, GET_ERROR_TEXT,
  GET_SIGNATURE, GET_PATH, GET_TYPE, 0x8056, GET_NAME, 0x1009, INSTALL, ACTIVATE, DEACTIVATE, GET_FILEDEFS, GET_PROJECT,
  GET_INFO`. Needed: `state = 2; checks = 0; pkg->base.info.checks = 0;` in the recalculation and `state = 3;
  pkg->filedefs[i] = NULL;` in its CRC arm. The first rename chain that differs (164 of 478) is `case 4`: the firmware
  loads `arg` into `r5` for the test and copies it to `r4`, ours loads it into `r4`. That is reload's rotation of spill
  registers (`allocate_reload_reg`, one step per reload in source order): ours gives `r1`, `r2`, `r3` to the three
  reloads of the check case and `r4` to the test, the firmware is one step further, so one more reload stands somewhere
  ahead of `case 4`. The check case itself is identical. Two getters behind it show the same (`r2` then `r0`, ours `r2`
  twice), and the rest follows from it: the epilogue's scratch (`r3`, ours `r9`), `DESTROY` (`i` in `r11`, the lookup's
  address in `r14`), `INSTALL`. In the recalculation's "Failed to bind" arm the firmware has `mov #3,r3` in the slot of
  the branch around the trace, ours has `stuff_delay_slot` there. Ruled out: every single move of one `case` from this
  order (moving `LOCK` ahead of `4` fixes that chain and breaks 80 others).
