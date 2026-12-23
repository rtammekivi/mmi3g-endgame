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
- The `struct in_addr` reads of `0x08055700`, `0x08057600`, `0x08058c60` and `0x08058f40` are `movua.l`. GCC 3.4.4
  emits it for the packed `s_addr`, but combine folds it to `mov.l` when address and use are in the same block.

## Parked

Halfwords that differ in brackets.

- `starter_expand` `0804e640` (119), `starter_start_pending` `0804f080` (138): drafted, registers and block order
  differ.
- `io_close_ocb` `08053a20` (60 of 176, 16 halfwords short): found so far: the lock result is its own variable with
  an early return (`err = attr_list_lock(conn); if (err != 0) return err;`, it stays in `r0`), `ret` is only the
  `iofunc_ocb_detach` result. The channel test is a 64-bit compare of two zero-extended 32-bit values: the firmware
  loads the inode's low word twice (`r7` for the test, `r10` for `channel`), keeps `r8` free until `attr` (the
  test's value is a 64-bit pseudo in `r7`/`r8` whose high word is never set), and has `mov r7,r1; and r3,r1;
  mov #0,r2`. Closest: `unsigned long long inode = (unsigned int)ocb->attr->attr.inode;` and `unsigned long long
  mask = channel_mask;` declared after `conn` and `channel`, tested with `(inode & mask) == 0x44000000`. Open: ours
  keeps the high `and` (`mov #0,r2; and r4,r2`) and loads the mask into the result register, so `r8` stays usable
  and `r12` is not needed. Ruled out: casts inside the expression (they fold to a 32-bit compare), a 32-bit `&`
  stored in a 64-bit local, a 64-bit `channel`, operand order of the `&`.
  The tail is `iofunc_close_ocb` written out (`iofunc_attr_lock`, `iofunc_ocb_detach`, the mount's `ocb_free` or
  `iofunc_ocb_free`, `iofunc_attr_unlock`).
- `attr_list_read` `08054820` (259), `log_next_buffer` `08042ee0` (170, loop placement), `get_next_outbuff` `08050360`
  (283; `int err = 0` shares the zero).
- `multicons_output` `08045f40` (130): `r12`/`r13`/`r14` rotated between verbosity address, switched flag and next
  pointer.
- `log_toggle_open` `08048ce0` (107): the firmware holds zero in `r13` and `r14` from the entry on and has a 12-byte
  frame: the read buffer at 0, nothing at 4, `&log->dir[len]` (the `strncpy` target) spilled at 8, and `open` loaded
  afresh for each call. `r13` is stored as the new `toggle_no` and as the terminator byte through the saved pointer
  when the first `open` fails with another errno; `r14` is the terminator after the second `open` and after `read`
  fail; the success path writes `log->dir[len] = 0` with a fresh zero. Ours has one zero register, an 8-byte frame
  and `open` in `r14`. Ruled out: two zero-initialised locals (`int`/`char`, any declaration order, used as the
  terminators per path or as the result), an 8-byte buffer.
- `console_parse` `08058020` (98): the firmware strength-reduces the command loop (pointers into `names` and
  `handlers`), ours recomputes `commands + i * 4`. Needed: the new length in a local, stored in each arm. Ruled out:
  `for`, `while` and `do` forms, a pointer to `commands`, a local handler pointer, plain `if` traces.
- `listener_receive` `08057600` (89): `client` and `new` swap `r11`/`r12`, and `ntohl` arguments load with `mov.l`
  instead of `movua.l`. Needed: both `accepted` arms falling into one `free(client); return 0;`. Ruled out: declaration
  orders and initialisers, a `volatile` address, own packed types.
- `addr_trace_add` `08055700` (283): same `movua.l` problem, only a first draft.
- `slog_thread` `08055320` (110): registers from the header decode on. Needed: a 24-byte date buffer with `strftime`
  size 20, `if (!(flags & 10)) { delay(2000); continue; }`. Ruled out: four orders of the header fields, four forms of
  the length scan.
- `log_loop` `08043640` (257): ours hoists `pthread_mutex_unlock` into a register for the buffer loop, the firmware
  loads it at each call. Ruled out: `do`, `for` and `while` forms, one `break` for both arms, plain `if` traces.
- `io_read_prepare_reply` `08053280` (240): the exit of the buffer list loop sits outside the loop in the firmware, and
  `conn` and the reply base swap `r10`/`r11`. Needed: a `blocked > 0` body, `if`/`else` on `f2c == NULL` with one
  shared unlock.
- `log_write` `08049660` (270): `done` lives on the stack in the firmware, in `r13` in ours. First draft only.
- `io_stat` `08052900` (297): the clamp of `size` at zero stays a branch in the firmware (`movt; neg; and` in ours),
  and `msg` stays in `r14`, ours spills it. Needed: `st_ctime = st_atime = st_mtime = time(NULL)`, mode before uid and
  gid.
- `conn_demux` `08047ae0` (443, same size): block order (the firmware has the `'!'` case inline and the alphanumeric
  range test later), one more zero extension before the range test, and the state test after the level switch is
  threaded in ours. Needed: void `multicons_flush`, an if-chain on the state, `f28 = 0` in each level case. Ruled out:
  signedness, compare orders, a local character, inverted range and digit tests.
- `sloop_check` `080564a0` (366, 1344 of 1376 bytes): the firmware keeps a second stack copy of `&loop->wr` for the add
  loop, which rotates `r9`/`r10` and `r12`/`r13`/`r14`, and tests `loop->flags >> 6 & 1` through `movt`. Needed: `while
  (j < loop->max)` with `j++` last, `added = 0` after `pending[i] = NULL`. Ruled out: eight forms of the tail, a `for`
  loop, signed counters.
- `io_write` `08050720` (2816 bytes, 983 halfwords at 2656 bytes): entry, dispatch and the main loop have the firmware's
  code; the shared `nbytes` exit sits before the loop body in the firmware and at the end in ours, which shifts the rest,
  and the `i + 1` of the session parse loop is spilled in the firmware. Needed: `data`, `conn`, `nbytes` first and the
  parse pointer last in the declarations, a `goto` from the closed level to the last exit, `waited = 0` in both lock
  arms, `total == 0` tested first. Ruled out: about 200 forms of the parse loop.
- `send_loop` `08043a40` (234, 1856 of 1888 bytes): the `events & 0x1000` arm with `pending[i] = 0` sits inline in the
  firmware and out of the loop in ours, and the escape failure keeps its own unlock block, which ours merges with the
  `n == 0` one. Needed: `n = 0` in the declarations (it gives the entry stores), the wrap step in the `for` increment,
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

- `multicons_write` `080474a0` (18): only `start` and `n` swapped (`r10`/`r11`). Shape: `start`, `n = 0`, `mc`, `i = 0`,
  `total = 0`, `p` declared in that order with their initialisers, `if (conn != NULL) { if (conn->multicons != NULL) {
  mc = conn->multicons; if (mc->out_channel != channel) multicons_select(conn, channel); for (; i < size; i++) { n++;
  if (*p == (char)0xe5) { mc->out_command = mc->escape; if (n == 1) { if (conn_write(conn, &mc->out_escape, 2) == -1)
  return -1; } else { if (conn_write(conn, start, n - 1) == -1) return -1; conn_write(conn, &mc->out_escape, 2); }
  total += n; start = p + 1; n = 0; } p++; } total += conn_write(conn, start, n); } } return total;`. Global's
  priority (`floor_log2(refs) * freq / live_length`) is about 92 for `n` (8 refs, 120 insns) and 84 for `start` (6
  refs, 44 insns), with `conn` at 97: the firmware has `start` between the two. Ruled out: all declaration orders,
  the three tail statements in any order, `while`, `p++` in the `for`, `start = p; start++`, `continue` forms,
  `n - 1 == 0`, a length local, `(*p ^ 0xe5) == 0` (other code).
- `conf_options` `08044580` (5): the last debug print. The firmware has `jsr; add #5,r6` and `bra` to the loop increment
  with `mov #0,r8` in the slot, ours merges `len = 0` into the print's block and sched2 places it before the call. The
  far-branch stub at `08044828` shows the firmware's block did end in its own `r8 = 0; bra`, so the zero was held back
  behind the call (five insns ahead of it leave a free slot at issue rate 2). Needed: the console test as `!= NULL`
  first, the clean, nostart and all tests inverted with the rest nested, restart positive. Ruled out: forms of `i + 5`,
  `continue`, `len = 0` in the arms, seven forms of the end-of-text increment, an inline helper, single polarity flips.
