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
- Parked: `mlb_tx_thread` (`txthread.c`): size (4736), the 188-byte frame, block order, call order and every spill
  slot match; 1753 of 2062 instructions are identical. The shapes that got there are in `txthread.c`: the wait as
  `if (ret == 0) { ... } else { if (ret != EINTR) ...; break; }`, the pulse test as `if ((code == ev || npkt ==
  NULL) && npkt == NULL) { dequeue; if (npkt != NULL) { send } }` with no `continue`, the retry loop as `if
  (writev(...) == -1) { if (errno == ENOMEM) { retry, timeout break } else { error, goto out } } else { sent;
  break; }`, and `len`/`niov` declared in an `else` block after the `tx_iov == NULL` test. The `if`/`else if` chain
  per packet, `tx_done` after it, `(flags & NIC_FLAG_LINK_DOWN) == 0` and the 32-bit `start` hold from before.
  What still differs:
  - The preheader before `threadWaitForEvents` (0x22d0-0x2326): the original stores the two `&dev->tx_head` copies
    (r9 into sp+156 and sp+112) after the `tx_iov` base stores, through reload-inherited bases (`@(32,r7)`,
    `@(48,r3)`). Ours stores them first (`mov #112,r0`). So before reload the original's copies come after the
    `tx_iov` invariants, while ours are loop.c's first pass-1 move (the pulse test's `tx_event` base is the first
    invariant in the loop). The base register for the wait's arguments (r0 against our r3) follows from this.
    In the `.loop` dump the original's store order is ours with the `&tx_head` pair (ours from the first pass) moved
    behind the first pass's `dev + 0x83c` pair and ahead of the second pass's moves (`dev + 0x2bc`, `&eth[12]`, the
    copies), the order the second pass would give. Their savings and lifetime (4 and 34 with the matches) clear the
    threshold in the first pass whatever comes before them, and a `for (;;)` is scanned from its top, so no shape
    with the pulse test ahead of the processing in insn order can give it.
  - Register choice for the PLT offsets in two `printf` arms of `TRACE_LOG` (the original r2, r3, r7, r1, ours r1,
    r2, r3, r7 at 0x2494, the same at 0x2eb4), and scheduling in the header setup at 0x26be (the `niov = 1` store
    after `len`, `dev` in r7).
    These are reload's round robin over the spill set r0, r1, r2, r3, r7 (`-dg`). The first `TRACE_LOG` agrees
    through `slogf` (r3) and `perror` (r7), and from its `printf` arm on ours is one step behind (the arm, then
    `threadCreateChannel` r2/r1, `threadConnectToChannel` r7/r3). Only `minor`'s load and the `r4 = TRACE_DEFAULT`
    copy lie between `perror` and `traceGetTime` in insn order, and neither needs a reload in ours, so the original
    has a reload there that left no code. The header setup's sp+124 base (r2/r7) and sp+164 pointer (r7/r0) are
    the same kind of shift.
  - Constant pools one block apart (0x307e and 0x309c, 0x3198, 0x31d6), which follows from the shifts above.
  Ruled out on the current shape: `while ((ret = wait) == 0)` (loses the hoisted constant 1, so `mov #1` moves), the
  pulse test as `if (a || b) { if (npkt == NULL) { ... } if (npkt != NULL) { ... } }`, `__builtin_expect` on the
  allocate test, all locals block-local at the start of the branch, `ret != 0` tested first (swaps the sp+112
  and sp+120 slots), the packet processing at the top of the loop with the dequeue after the wait (4640 bytes), and
  reordering `memset`, `len`, `niov` and `left`. Also ruled out (495 of 2368 halfwords off, unchanged or worse): the
  dequeue as a `static inline` returning `npkt`, the parameter as `DEVICE *dev`, `npkt = NULL;` as a statement
  after `threadSendEvent`, the first `TRACE_LOG` open-coded, and random orders of the declarations of the locals
  that are not spilled.
- `mlb_tx_thread`, flags: none of 45 flags tried on the unit (`-fno-*` for cse, gcse, crossjumping, scheduling,
  loop, rerun, aliasing, force-mem, block reordering and alignment; `-freduce-all-givs`, `-frename-registers`,
  `-Os`/`-O1`/`-O3`) brought more halfwords in line than the build's flags. That was measured on the earlier
  `continue` shape.
  Also ruled out on the earlier shape: the iov loop as `if (left == 0)` first,
  with `continue`, or with `__builtin_expect` either way; the allocate test as `dev->tx_niov < tot_iov + 2` or
  `!(>=)`, or through `niov = npkt->tot_iov + 2` first.
