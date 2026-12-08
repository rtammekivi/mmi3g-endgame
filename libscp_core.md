# libscp_core

`make libscp_core` is byte identical: C objects in `src/libscp_core` (and libparsercreator's `gcflexer.c`), the rest
generated from the firmware file.

- Link: `crti crtbegin <units/objects> libpal_core.so libparsercreator.so libtools.so libm.so.2 libasound.so.2
  libsocket.so.2 libgcc.a libc.so.2 crtend crtn`, ld 2.16.1 `-z now -z nocombreloc`, version script exporting the
  233 `.dynsym` functions as `VERSION`, `mkifs_strip.py --size` of the original. Runtime as libpdiparser (`SHARED=1`
  crt objects, libgcc's `__set_fpscr` at `0x3ddd4`, `__fpscr_values` at `0x59e10`).
- GOT slots follow one hash walk over hidden and global symbols (`gotwalk single`); the versioned imports hash as
  `name@@VERSION`.
- Compiler flags are libpdiparser's: GCC 3.4.4 `-Os -fPIC -ffunction-sections -fno-gcse -fno-unit-at-a-time
  -fno-omit-frame-pointer -falign-*=1 -fno-zero-initialized-in-bss`.
- `0x876c`-`0x8c70` is libparsercreator's `gcflexer.c`, compiled unchanged. The router unit follows; its
  `RouterThread` function table and the thread at `0x9d08` are reached `@GOTOFF`, so `sGCFRouter_Init` (`0x9034`)
  needs the whole unit in C.
- Bodies are entry-to-entry ranges (`F`/`R`): exports, `bsrf` targets, `R_SH_RELATIVE` and `@GOTOFF` code targets
  and the frame-pointer prologue after each `rts` and its pool.
- Argument checks are else-if chains (`||` gives `movt`/`or`). A loop that stops on a value is written with an
  inner `if (...) break;` (`sMsgQueue_Insert`).
- Most functions keep one `ret` and an else-if chain down to a single return. A zero that `ret` starts with is
  shared with the locals' `NULL`/`0` stores; declaring `ret` after them gives the separate `mov #0` (`GCFStrArray`).
  Initialised locals are stored in declaration order.


## Parked

- `GCFMem_GetMemBlock` (`src/libscp_core/gcfmem.c`, body in `layout/libscp_core.park`): the original has no frame;
  `ret` stays in r13 through the shrink helper (its zero feeds `m->rd = 0`), `tail` and `n - tail` share r8
  and `buf += tail` reuses `buf`'s r10 (sched2 lifts the add above the first `memcpy`). Ours spills `ret` (lowest
  global priority, live over the whole function) or `len`. Tried the shrink written out in a block with `ret` for its
  result, `ret` pinned to r13 (other pseudos then take r13 where `ret` is dead), `__asm__ ("" : "+r" (ret))`, and
  `buf += tail` with the low/high forms of `GCFMem_PutMemBlock`.
- A `switch` whose bodies sit in the original's order puts the case bodies in source order and the compares in value
  order (`GCFMem_Seek`: `case 2` written first); a failure block that sits ahead of the success block needs a `goto`
  to the later one.
- `TcpCom_Init` (`src/libscp_core/tcpcom.c`, body in `layout/libscp_core.park`): loads `mov r5,r9` into the delay
  slot of the `cfg->port <= 0` branch where ours hoists it into the prologue (store order, a local copy of `cfg` and
  `ret = 0` first all give the same six lines). The tail after the checks as an inline helper (with `TcpIf **const
  out`, with or without the port test inside it) or a `sTcp_New(cfg)` helper still copies at entry: cse merges the
  copy into the parameter. A laundered copy (`__asm__ ("" : "=r" (c) : "0" (cfg))` at the top of the `else`) gets
  the late `mov r5,r9`, but the asm keeps dbr from moving it into the slot.
- Field stores of a known zero that the original issues from a call result proven zero (`mov.l r0,@(24,r8)`) with
  `ret = 0` in `r1` come before the `ret = 0;` (`sTcp_Close`).
- Return values that the original sets in a branch delay slot (`mov #3,r0`) are early `return 3;`; one that ends up in
  a call-saved register (`TcpCom_DeInit`'s `ret = sTcp_Close(...)`) is the pseudo that survives the calls.
- `MemMgr_Init`, `MemMgr_SetGC`, `MemMgr_Malloc`, `MemMgr_Free__` and `MemMgr_GC` (`src/libscp_core/memmgr.c`, bodies in
  `layout/libscp_core.park`; the C bodies of the last three are empty stubs). `MemMgr_Init` stores `size - 28` through
  a fresh `mov r8,r1; add #-28,r1` where ours adds in place (store order permutations of the four fields do not move
  it). `MemMgr_SetGC` reloads `gc` for its return value in a branch delay slot: a volatile read gets the reload but not
  the delay-slot fill.
- A void function whose last statement is a call is tail-called through the GOT (`jmp @r1`); a dead `p = NULL;` after
  it keeps the call (`MemMgr_Shutdown`).
- `GCFDecollator_Init`, `GCFDecollator_GetGCFMsg`, `GCFDecollator_ReadGCFMsg` and the GCF comment/string scanner at
  `0x15a10` (`src/libscp_core/gcfdecollator.c`, bodies in `layout/libscp_core.park`; the scanner is an empty static
  stub). `Init` differs by the order of two field stores that the scheduler picks (`0` and `12` swapped, source order of
  the stores does not move it). `GetGCFMsg` and `ReadGCFMsg` give the same instructions but the original keeps `ret`
  in `r9` and the `msg` pointer in `r10`; declaring `ret` first gets the registers but hoists `mov #0,r9` above the
  stack-zero stores, and all 24 declaration orders of the four locals leave one of the two wrong.
