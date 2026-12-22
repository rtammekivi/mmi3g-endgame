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

- `cmd_args_create` `080442e0` (14), `log_init` `08048880` (27), `cmd_vopts` `08057e40` (26), `file_watch_test`
  `08045a80` (65), `verbose_parse` `0804bb60` (48), `starter_find` `0804e1c0` (39), `console_parse_command` `08058340`
  (38), `console_input` `08058600` (73), `io_attr_init` `08054060` (76), `cb_timeout` `0804ad40` (59), `cb_receive`
  `0804abc0` (117), `starter_expand` `0804e640` (119), `starter_start_pending` `0804f080` (138): drafted, registers and
  block order differ.
- `multicons_init` `08046ea0`, `multicons_write` `080474a0`, `multicons_putc` `08047640`, `multicons_switch`
  `08047700`, `log_set_path` `080487c0`: drafted, no match.
- `multicons_set_level` `08047360` (4) and `starter_getenv` `0804e580` (1): `bt` against `bt.s` with a filled slot.
  Ruled out in `starter_getenv`: `for` and `do` forms.
- `listener_init` `08057a00` (4).
- `rdbufflist_push` `08055280` (2): order of two string literals. The firmware has "buff is NULL" first, but NULL-first
  forms differ in 38 or more; best is `if (buffer != NULL)`.
- `notify_channel` `08053600` (16): `ocb` is copied to `r9` early, ours late. Ruled out: declaration and loop forms.
- `io_unblock` `08053860` (8): a zero in `r1` against `r0`, and the parameter copy order. Ruled out: casts,
  declarations.
- `io_close_ocb` `08053a20` (119): the 64-bit inode compare reads its zero high word before channel and connection.
  Needed: a separate error variable for the early return.
- `attr_list_read` `08054820` (259), `log_next_buffer` `08042ee0` (170, loop placement), `get_next_outbuff` `08050360`
  (283; `int err = 0` shares the zero).
- `sloop_init` `080560e0` (14): the first failure goes `bf` to a free block at the end, ours `bt`.
- `multicons_output` `08045f40` (130): `r12`/`r13`/`r14` rotated between verbosity address, switched flag and next
  pointer.
- `multicons_input_buffer` `08046fc0` (74), `multicons_fill` `08047820` (104): the firmware's else block sits at the
  loop top.
- `multicons_flush` `08047140` (17): `conn` and `locked` swap `r11`/`r12`, and one zero is in `r3`. Needed: `locked =
  1` before the loop and after the write. Ruled out: declaration orders, nesting, `char locked`.
- `log_first_buffer` `08042d60` (20): file pointer in `r2` against a copy in `r1`.
- `log_check_open` `08043460` (21): `i` in `r8` is the shared zero in the first loop compare.
- `log_index_open` `08048160` (67): the index words are read through a walking pointer. `log_toggle_open` `08048ce0`
  (107): two zero registers, 12-byte frame. `log_write_block` `08049300` (5): `block->size` is loaded after the `0x1fc`
  address add. `log_check_wrap` `08049ce0` (139): `last_offset` in `r5`, copied for the sum.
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
