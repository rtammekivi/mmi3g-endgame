# devn-mlb

- Link: `crti crtbegin <data unit> <units/objects> libgcc.a libc.so.2 <hwi/slog unit> crtend crtn`, ld 2.16.1
  `-shared -Bsymbolic -z now -z nocombreloc`, every global exported, `qnx_info.py` with the usage from `mlb.c`.
  Runtime as iofs-hbextdrive (no `__dso_handle`, no `__set_fpscr`, `crtn` without `SHARED`). libgcc is GCC 3.4's
  `libgcc2` object without `__ashldi3` (`__divdi3_i4`, `__udivdi3_i4`, `__udivmoddi4`, `__clz_tab`) plus
  `__udivsi3_i4`.
- The first unit holds `_QNX_info_devn_mlb` and `.data` `0xd0bc`-`0xd12c` (`io_net_dll_entry`, the registrant,
  the function table and the option names) and has no `.text` section: `.rela.data` lists libdrvr's
  `nic_drvr_opts` relocations before these.
- Spans: driver `0x2040`-`0x75c0` (`io_net_dll_entry` init at `0x44e0`, functions at `0x2200` and `0x6e60` only
  reached through pointers), mutex/thread/trace `0x75c0`-`0x9360`, libdrvr `0x9360`-`0x9f38` (`libdrvr/nic.c`,
  `nic.o` of the 6.3.2 SDK's `libdrvrS.a`), libgcc
  `0x9f40`-`0xa690`, libc `hwi_find_item` (with `match_item` at `0xa6a0`), `hwi_find_tag`, `hwi_off2tag`, slog
  `0xa900`-`0xad4c`, `__hwi_base`, `__hwi_find_string`. The first function (`0x2040`) is scheduled `-O2` code
  without a frame pointer.
- libc objects: `slog` is `$QNX_SLOG/slog.s` and the five `hwi_*` are `$QNX_HWI` (openQNX 6.4 source, GCC 2.95.3
  `-O2 -fPIC -fdelayed-branch -msmallpools`, the two leaves `__hwi_base` and `__hwi_find_string` with
  `-fcall-used-pr`), all identical. `slog`'s `.bss` (`__slog_mux`) sits right after
  `thread`'s, before the two commons, so libgcc's empty `.bss` span is `0xd2dc` to keep linkso's gap after slog.
- Compiler: GCC 3.4.4 `-O2 -fPIC -fno-delayed-branch -fomit-frame-pointer -fno-regmove`, strings through
  `mergestr.py`: ld merges them as suffixes across objects (trace's `""` is the NUL of a driver string at
  `0xb4e4`).
- `traceGetDataString*` advance `buf` itself and return a saved copy (the copy is what gets spilled), and test
  the room as `pos + 3 <= size` with `pos = 4` and `pos += 3` in the body: the first test folds to `7 > size`.
- The timer reads are QNX's inline `ClockCycles()` (`<sh/neutrino.h>`: both timer-page addresses as asm inputs, so
  the two constants are loaded before either read), shifted down by `CLOCKCYCLES_INCR_BIT`; the rate is the 64-bit
  `cycles_per_sec >> CLOCKCYCLES_INCR_BIT`, and the elapsed time is compared as 32 bits, written first
  (`(unsigned)(ticks / (rate / 1000)) >= timeout`).
- The driver links as C objects (`ionet`, `txthread`, `funcs`, `init`, `rxproc`, `rxthread`, `flush`) after the
  text-less data unit, so the registrant and the option names are `d_<address>` externs. The function table's
  words point at static functions through `A_<address>` symbols, which `build.sh` adds with objcopy and marks
  `.hidden` in the units. Functions static in the original whose callers sit in other objects (`mlb_deregister`,
  `mlb_dl_advert`, `mlb_rx_process`, `getInfo`, both thread functions, `mlb_shutdown2`) are `.hidden` globals.
  One translation unit in the original's order would make them static again; a merged trial did not change the
  parked bodies.
- `mlb_rx_process`: plain `TAILQ_INSERT_HEAD` and plain flag tests (an earlier `__builtin_expect` on the insert
  and the link-down test moved the right block but shifted the frequencies of everything behind it), the address
  as `(unsigned short)(hdr[5] << 8 | hdr[6])` in an `unsigned`, the frame length in its own variable (`flen = len
  + 14`, kept in a register across `tx_up_start`), `nb = TAILQ_FIRST(...); niov = nb->net_iov;` in two steps, the
  MAC comparison as `current_address[4] != buf[14]`, and the registrant declared `visibility("hidden")` so
  `func_hdl` is read `@GOTOFF` as in the original's single translation unit.
- `mlb_rx_down` tests the message through a typed local (`type = nb->net_iov->iov_base; if (type != NULL)`):
  only a pointer variable gets the pointer heuristic (81% not null), and with the 50% of an untyped load the
  trace block falls below the round's frequency threshold in block reordering, which keeps its `perror` inline
  and swaps the `printf` blocks. It walks the list with `npkt` itself and tests `tx_tail != NULL` first.
- `layout/devn-mlb.strings` lists the driver's literals in `.rodata` order; `strorder.py` sorts each parked
  function's string run by it, since GCC writes a function's literals in its own block order.
- Parked: `mlb_tx_thread` (`txthread.c`), ours 4708 bytes, the original 4736; blocks and spill slots
  differ. The original's frame is 188 bytes, ours 184: one more spilled loop invariant. It keeps the "Allocate new tx
  IOV array" block inline after its test and the `left == 0` copy of the iov loop out of line, ours the reverse.
  Matched so far: the body as an `if`/`else if` chain per packet with the `tx_done` after it (no `goto done`), the
  wait test as `if (code == ... || npkt == NULL) { if (npkt != NULL) continue; } else continue;` (`movt`/`or`,
  then `cmp/pl`), `(flags & NIC_FLAG_LINK_DOWN) == 0` (`xor #1`), the success path inside the `for (;;)` retry loop
  with `break` (its strings and `&stats.octets_txed_ok` are copied to slots before the loop), a 32-bit `start`.
  Ruled out for the allocate block: the operands of its test swapped.
  Ruled out after init matched: `return` for `goto out`, `writev` in a statement expression, `14U` in the length
  log. The original loads `tot_iov` before the link-down test and keeps `dev + K` bases for `tx_iov`/`tx_niov` in
  two more stack slots (sp+128, sp+160).
- `mlb_tx_thread`, further: the main trace matches up to the first `rts`. The original hoists only the
  `'writev' error (%s)` and `   Header: %s)` format addresses (the two with a nested call) before the main loop;
  ours also hoists the "PM sent" format out of the retry loop. `__builtin_expect(..., 1)` on the allocate test
  puts that block inline as in the original, which says its frequency is too low here, not what the source was.
  The original's pulse test reads as `if (code == ev || npkt == NULL) { if (npkt == NULL) { dequeue } if (npkt !=
  NULL) { send } }` (`movt`/`or`, `cmp/pl`, `npkt` kept on the stack); written that way the blocks move further
  from the original than with the `continue` form.
- `mlb_tx_thread`, flags: `txthread.c` holds only this function, so any flag could go on the unit, but none of 45
  tried (`-fno-*` for cse, gcse, crossjumping, scheduling, loop, rerun, aliasing, force-mem, block reordering and
  alignment; `-freduce-all-givs`, `-frename-registers`, `-Os`/`-O1`/`-O3`) brings more halfwords in line than the
  build's flags.
  Also ruled out (aligned mnemonic diff no better than the current source): the iov loop as `if (left == 0)` first,
  with `continue`, or with `__builtin_expect` either way; the allocate test as `dev->tx_niov < tot_iov + 2` or
  `!(>=)`, or through `niov = npkt->tot_iov + 2` first.
