# multicored

Harman's multicore logging daemon (`usr/bin/multicored`): takes console, slog and SH4/ST10 log channels, serves them
over TCP, writes them to toggling log files and starts the processes of its config file. `make multicored` links firmware
asm with the C objects of `layout/multicored.cobjects`.

## Build facts

- Harman's C is GCC 3.4.4 `-m4a -O2 -fno-regmove -fomit-frame-pointer`, assembled with `--isa=sh4a`.
- `layout/multicored.cobjects` holds `split` lines, one source per topic, one object per function. A function gets its
  address from its `__asm__("FUN_<address>")` declaration.
- `MC_DEBUG(level, scope, ...)` is the debug macro (`mc_verbosity > level && (mc_scope & scope)`). Some unconditional
  prints are a `do {} while (0)` macro too (`MC_PRINT`): it pops the stack arguments before the next statement.
- The `struct in_addr` reads of `0x08055700`, `0x08057600`, `0x08058c60` and `0x08058f40` are `movua.l`. The repo's compiler
  models it as `sign_extract:SI`, which cse and combine fold to `mov.l`; upstream GCC has `(unspec:SI [(mem:BLK)])`. With a
  diagnostic build that uses the unspec form plain C gives the firmware's `movua.l`, so the four cannot match before
  `patches/gcc/gcc-3.4.4-sh4a-movua.patch` changes.
- `udp_send` and `udp_receive` (`src/multicored/udp_message.c`) match byte for byte with that diagnostic build. The file is
  not linked; its functions belong in `udp.c` once the pattern changes.

## Parked

Halfwords that differ in brackets.

- `starter_start_pending` `0804f080` (46, exact size): the `flags & 0x808001` test block sits inline after the `0x1000` test, in the
  firmware out of line ahead of the loop's advance. Needed: a `for` with `continue`s, an inline `starter_blocked(st)` with three
  `return 1` tests of `mc_signals`, the `start_time > now` arm first, `if (flags & 0x40000) { if (console != NULL) ... else if
  (starter_run_dyna(...)) } else ...`. Ruled out: about 50 ways to join the tests, larger predicates, nested and `while` forms,
  `switch`, `goto`, `do {} while (0)`, every arm order.
- `log_next_buffer` `08042ee0` (170, loop placement).
- `console_parse` `08058020` (74): the firmware strength-reduces the command loop: `commands + i * 4` is carried round it (`r8`, `r11`)
  with a second pointer into `handlers` (`r12`). With plain indexing gcse moves `i * 4` alone and loop.c finds no giv worth it; a
  byte offset gives the second pointer but folds `names` into the symbol. Needed: the new length in a local, stored in each
  arm, the `argv[1] == NULL` arm first, the `argv[2] != NULL` arm ahead of the `NULL` one, `commands.handlers[i]` at each call.
  Ruled out: about 700 forms of the loop test, body, index and pointers.
- `listener_receive` `08057600` (33 with the diagnostic build): `client` and `new` swap `r11`/`r12`. Needed: both `accepted` arms
  falling into one `free(client); return 0;`. Ruled out: declaration orders and initialisers.
- `addr_trace_add` `08055700` (298 with the diagnostic build): only a first draft.
- `log_loop` `08043640` (257, mostly registers): ours gives the hoisted `pthread_mutex_unlock` address a register, the firmware has none
  left (buffer `r8`, `n` `r9`, `tries` `r10`, `ret` `r11`, sync pointer `r12`, `conn` `r13`, `i` `r14`) and reloads it at each call;
  in ours `n` shares with the sync pointer. Needed: `i = 4` ahead of the unlock, `for (; tries > 0; tries--)`, the `buf->used <= 0`
  arm first. Ruled out: `do` and `while` forms, `goto` and `tries = 0` exits, the unlock behind the loop, inline lock helpers.
- `io_read_prepare_reply` `08053280` (236): the exit of the buffer list loop sits outside the loop in the firmware, and
  `conn` and the reply base swap `r10`/`r11`. Needed: a `blocked > 0` body, `if`/`else` on `f2c == NULL` with one
  shared unlock.
- `log_write` `08049660` (69, 10 lines, exact size): the last loop test loads `done` and `size` into `r2`/`r0`, the firmware into `r0`/`r1`: one
  reload more comes ahead of it, most likely a hoisted `0x1000000` of the error arm (`r2` in the firmware too) without a hard
  register. Needed: `p` and `left` locals (they push `done` to the stack), the `E6` loop as `for (;;) { if (pos < size) { MC_DEBUG;
  break; } ... }`, `if (escape < 0) continue;` inside the `pos < size` test, `data[pos] = x; pos++;` for the mark. Ruled out:
  every form of the error arm but `done = -1; break;`, which fixes the test and stores `done`; loop forms, declaration orders.
- `conn_demux` `08047ae0` (443, same size): block order (the firmware has the `'!'` case inline and the alphanumeric
  range test later), one more zero extension before the range test, and the state test after the level switch is
  threaded in ours. Needed: void `multicons_flush`, an if-chain on the state, `f28 = 0` in each level case. Ruled out:
  signedness, compare orders, a local character, inverted range and digit tests.
- `sloop_check` `080564a0` (341, 1344 of 1376 bytes): the firmware keeps a second stack copy of `&loop->wr` for the add
  loop, which rotates `r9`/`r10` and `r12`/`r13`/`r14`, and tests `loop->flags >> 6 & 1` through `movt`. Needed: `while
  (j < loop->max)` with `j++` last, `added = 0` after `pending[i] = NULL`. Ruled out: eight forms of the tail, a `for`
  loop, signed counters.
- `io_write` `08050720` (2816 bytes, 983 halfwords at 2656 bytes): entry, dispatch and the main loop have the firmware's
  code; the shared `nbytes` exit sits before the loop body in the firmware and at the end in ours, which shifts the rest,
  and the `i + 1` of the session parse loop is spilled in the firmware. Needed: `data`, `conn`, `nbytes` first and the
  parse pointer last in the declarations, a `goto` from the closed level to the last exit, `waited = 0` in both lock
  arms, `total == 0` tested first. Ruled out: about 200 forms of the parse loop.
- `send_loop` `08043a40` (195, 1856 of 1888 bytes): the `events & 0x1000` arm with `pending[i] = 0` sits inline in the
  firmware and out of the loop in ours, and the escape failure keeps its own unlock block, which ours merges with the
  `n == 0` one. Needed: the success arm of the lock ahead of the error,
  the `ETIMEDOUT` test inverted, `n = 0` in the declarations (it gives the entry stores), the wrap step in the `for` increment,
  `for (;;)` ended by `if (count < 3) continue; break;`, `NO CLIENT` last. Ruled out: all exit forms, nestings and
  outer arm orders, eight forms of the last arm with seven escape tests and four `switched` tests.
- `io_devctl` `08051280` (34 instructions at the exact size): the stop loop of command `0x520` is not rotated and loads `&mc_config` again
  in each turn, the "no length" error loads `nbytes` into `r7` (ours `r1`), one `bt.s` in the `statvfs` loop, and the base address of
  the start loop. Needed: `mc_config.flags` as `unsigned short`. Ruled out: about 150 forms of the two loops.
- `log_next_buffer` `08042ee0`, more: the code up to the file loop matches with `while (file != first && file->used ==
  0) {...} if (file == first) sync = 1;` (the second test is threaded away), but the loop then stands behind the
  function; `for (;;)` with the two exits keeps `conn` and `steps` swapped. The firmware copies the loop's first test
  (`first` reloaded, `out` and `file` in registers) ahead of the loop and at its end; ours is too long to copy
  ("can't be copied because its size = 28" in `.bbro`). Ruled out: operand orders, a found flag, written-out rotations.

- `conf_options` `08044580` (5): the last debug print. The firmware has `jsr; add #5,r6` and `bra` to the loop increment
  with `mov #0,r8` in the slot, ours merges `len = 0` into the print's block and sched2 places it before the call. The
  far-branch stub at `08044828` shows the firmware's block did end in its own `r8 = 0; bra`, so the zero was held back
  behind the call (five insns ahead of it leave a free slot at issue rate 2). Needed: the console test as `!= NULL`
  first, the clean, nostart and all tests inverted with the rest nested, restart positive. Ruled out: forms of `i + 5`,
  `continue`, `len = 0` in the arms, seven forms of the end-of-text increment, an inline helper, single polarity flips.
  A sixth insn in the block gives the firmware's order (seen with an extra argument), so one was there at sched2 and
  went away in reorg; also ruled out: `col` locals, `strlen`/`sizeof` and 64-bit forms of the 5, other `len` types.
