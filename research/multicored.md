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
- `cb_receive` `0804abc0`: instructions and registers come out with `char buf[0x1000]; int n = -1; if (config == NULL
  || sock == NULL) return -1; conn = sock->conn; if (conn != NULL) { if (conn->flags & 0x400) { conn->flags |= 0x800;
  return 0; } n = read(sock->fd, buf, sizeof(buf)); if (n == 0) { if (sock->closing) { mc_print(...); conn_close(conn,
  0x800); } return 0; } if (n < 0) { if (errno == EINTR || errno == EAGAIN) return 0; mc_print(...); conn_close(conn,
  0x800); return -1; } conn->last_receive = mc_time_ms(); MC_DEBUG(2, 0x20, ..., conn, conn->multicons, buf, n);
  conn_demux(conn, buf, n); } return n;`. Left: block order. The firmware puts the `n != 0` code (`cmp/pz`, time,
  debug, demux, `return n`) before the `read` block, which branches back to it (`bf.s`), with the `n == 0` code inline
  after the read and the errno block last; ours has read, then the positive path inline. Ruled out: `while ((n =
  read(...)) != 0) {...; return n; }` (loop.c hoists the call addresses into `r12`/`r13`).
- `multicons_write` `080474a0`: 53 of 144 halfwords, all of them call-saved register numbers. The shape that gives the
  firmware's instructions: `start`, `p`, `n = 0`, `i = 0`, `total = 0` initialised in their declarations, the body
  nested in `if (conn != NULL) { mc = conn->multicons; if (mc != NULL) {...} } return total;`, `for (; i < size; i++)`
  with `n++; if (*p == (char)0xe5) {...} p++;`, the arm `if (n == 1) { if (conn_write(conn, &mc->out_escape, 2) == -1)
  return -1; } else { if (conn_write(conn, start, n - 1) == -1) return -1; conn_write(conn, &mc->out_escape, 2); }`
  followed by one `total += n; start = p + 1; n = 0;`. Ours orders the registers `p`, `n`, `conn`, `start`, `i`, `mc`
  from r8 up; the firmware has `p`, `conn`, `start`, `n`, `mc`, `i`. Ruled out: early `return total` (spills `total`
  instead of `size`), `continue` for the non-escape byte, a one-case `switch`, the three tail statements in both arms,
  `n - 1 == 0`, `data[i]` without `p`, `*p++` with `start = p`. Needed: what makes the escape arm weigh more than the
  loop counters in the allocation order.
- `io_close_ocb` `08053a20` (119): the 64-bit inode compare reads its zero high word before channel and connection.
  Needed: a separate error variable for the early return. The channel test is a 64-bit compare whose high words are
  both constant zero (`mov #0,r4`, `mov #0,r2; cmp/eq r4,r2`) with only the low word of the inode and of
  `channel_mask` loaded, and the inode's low word is loaded a second time for `channel`: a 32-bit `&` widened before
  the compare. A cast in the expression folds to a 32-bit compare, an `unsigned long long` mask loads its high word.
  The tail is `iofunc_close_ocb` written out (`iofunc_attr_lock`, `iofunc_ocb_detach`, the mount's `ocb_free` or
  `iofunc_ocb_free`, `iofunc_attr_unlock`).
- `attr_list_read` `08054820` (259), `log_next_buffer` `08042ee0` (170, loop placement), `get_next_outbuff` `08050360`
  (283; `int err = 0` shares the zero).
- `multicons_output` `08045f40` (130): `r12`/`r13`/`r14` rotated between verbosity address, switched flag and next
  pointer.
- `log_index_open` `08048160` (67): the index words are read through a walking pointer. `log_toggle_open` `08048ce0`
  (107): two zero registers, 12-byte frame.
- `log_check_wrap` `08049ce0`: the code up to the first debug print matches with `if (log->index_fd < 0 || log->fd <
  0) return -1; if (log->size >= log->last_offset + log->block_size) { block = log_get_block_no(log,
  log->last_offset); if (log->flags & 0x1000000) return -1; MC_DEBUG(0, 0x20000, ..., log->last_offset,
  log->last_block, block); if (log->last_block == block) { next = (log->size > log->last_offset + log->block_size ||
  log->size == 0) ? log->last_offset + log->block_size : 0; if (log_get_block_no(log, next) <= block) { log->flags |=
  1; return 0; } } } else { MC_DEBUG(0, 0x20000, ..., log->size, log->last_offset + log->block_size); } if (log->flags
  & 1) log->flags ^= 1; return -1;`. Left: the firmware keeps the `last_block == block` arm inline and has the
  flag-clearing tail last with its own epilogue, ours puts the tail inline and the arm behind it; and the firmware
  copies `log` to `r8` right after the second push with `mov #-1,r0` in the slot of the first branch, ours has the
  copy in that slot. Ruled out: the size test inverted, `goto` to the tail, a success flag tested after the if/else.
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
- `conf_options` `08044580` (5): the last debug print. The firmware has `jsr; add #5,r6` and `bra` to the loop increment
  with `mov #0,r8` in the slot, ours merges `len = 0` into the print's block. Needed: the console test as `!= NULL`
  first, the clean, nostart and all tests inverted with the rest nested, restart positive. Ruled out: forms of `i + 5`,
  `continue`, `len = 0` in the arms, seven forms of the end-of-text increment, an inline helper, single polarity flips.
- `main` `08046900` (16): only the order of two blocks, "unable to initialize loop" before "can't initialize resmgr".
  Needed: attribute order resmgr, slog, sender, process; `console_run_file(...) <= -1`; `for (i = 0; conns[0]->desc->f4
  < 0; )`; `i = 1` before the `mc_features & 7` test; the retry loop with `continue`; `if (i <= 63) {...; return 0;}`
  before the "not attached" error. The handler goes to `channels['I']`. Ruled out: other forms of both tests, wait
  loop forms, if/else tails.
- `conn_demux` `08047ae0` (443, same size): block order (the firmware has the `'!'` case inline and the alphanumeric
  range test later), one more zero extension before the range test, and the state test after the level switch is
  threaded in ours. Needed: void `multicons_flush`, an if-chain on the state, `f28 = 0` in each level case. Ruled out:
  signedness, compare orders, a local character, inverted range and digit tests.
- `udp_timeout` `080597e0` (63, 25 without shifts): `i = 0` stores through `r3` with `r0 = 96` as index, ours the other
  way round, and the terminator store adds in `r1`, ours in `r0`. Needed: 64-byte text, `len = udp_send(...)` tested
  after, one `&&` condition with `ntohl(t->dest)` on the right. Ruled out: 13 forms of the terminator store at three
  places of `i = 0`, a bitfield for the flag.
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
- `starter_find` `0804e1c0`: one delay slot left. Matches but for it with `if (name != NULL && pos != NULL) { st =
  starters.first; *pos = 0; while (st != NULL) { names = st->names; for (i = 0; names != NULL && names[i] != NULL;
  i++) { if (names[i][0] != '\0' && strcmp(name, names[i]) == 0) { MC_DEBUG(3, 0x10, ..., *pos, st->argv[0]); return
  st; } } st = st->next; (*pos)++; } } return NULL;` (the count lives in a register, loop.c shadows `*pos`). The null
  test in the loop condition shifts the block frequencies enough that the debug print moves behind the found path's
  return, as in the firmware; with a separate `if (names != NULL)` around the loop the print stays inline. Left: the
  firmware's `names == NULL` branch takes `mov r10,r1` from its target into the slot (`bt.s`), ours is a plain `bt`.
  Ruled out: `continue` for the null test or for an empty name (other layout), a local counter with `*pos = n` at four
  places, early `return NULL` forms (they set `r0` before the first branch), `st` as the result variable, the outer
  loop as `for` with either increment order, `st->names` without the local.
- `verbose_parse` `0804bb60`: 4 halfwords, the entry only. The cases stand in the order `v 0 B L M T b c d g i l m n o
  p r s t u`; `int c; int known; while ((c = *options) != '\0') { known = 1; switch (c) {...; default: known = 0;
  break; } if (!known) MC_DEBUG(0, 1, "verbose option '%c' not supported\n", *options); if (single) break; options++;
  } return *flags;` gives the firmware's second read of `*options` for the message (the stores to `*flags` end the
  byte's life at the join, and the flag test is threaded into the default case). Left: the firmware pushes `r10` and
  `pr` before the first `mov.b @r9,r1` and has `mov r6,r10` in the slot of the entry branch; ours loads first, copies
  `single` right after the push of `r10` and puts `sts.l pr` in the slot. Ruled out: the flag with the other polarity
  or set in its declaration, a local copy of `single` (declaration, before the loop, in the loop), `c = *options`
  before the loop and at its end, `for (;;)` with a break, `do` after an entry test, printing `c` (no second read).
- `cb_timeout` `0804ad40`: the two offsets only. Structure found: `unsigned int elapsed = 0; if (config == NULL || sock
  == NULL) return -1; conn = sock->conn; if (conn != NULL) { last = conn->last_receive; elapsed = now - last; if
  (conn->flags & 8) { if (conn->flags & 0x400) { conn->flags |= 0x800; return 0; } if (elapsed > 3999) { MC_DEBUG(0,
  0x40000, ..., now, last, elapsed, mc_signals, config->overrun, conn->flags); mc_print(0, "closing ...",
  conn->desc->name); conn_close(conn, 0x800); return 0; } } } return elapsed;`. The firmware has 0xf8 in `r1` with
  `conn` copied to `r0` for the indexed load and makes 0xe4 from it (`add #-20,r1`), and loads `last_receive` before
  the flags; ours has 0xf8 in `r0`, 0xe4 separately in `r1` and the flags first. Ruled out: no `last` local, early
  returns instead of nesting (other size).
- `file_watch_test` `08045a80` (57 with shifts): the entry matches with a result variable, `file_watch_t *w =
  watch_next; int skipped = 0; file_watch_t *ret = NULL; while (w != NULL) { mc_print(0, "    testing %s\n", w->path);
  if (w->item == NULL) {...; return NULL;} if ((w->flags & 1) == 0 && (starter->flags & 0x2008) == 0x2008) { if
  (access(w->path, F_OK) == 0) { print; if (skipped == 0) watch_next = w->next; w->flags |= 1; if (w->next == NULL ||
  next's starter != starter) { starter->flags ^= 0x2000; return w; } } else skipped++; } w = w->next; ret = w; } return
  ret;` (`item` is the `starter_t`). Left: the firmware advances `w` in `r8` and copies it to `r0`, ours goes through
  `r2`; its found path sets `r0` and branches to the loop's epilogue, ours has an own one; the `next == NULL` arm
  stands last. Ruled out: `for`, `do` with an early return, `break` with `ret = w`, `ret = w = w->next`.
