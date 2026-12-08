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
  `buf += tail` with the low/high forms of `GCFMem_PutMemBlock`. The wrap path as `n = *len; buf += tail; tail =
  n - tail; m->rd = 0;` drops the frame and matches the prologue (131 of 214, the draft). Left: `n` takes `r6`
  (the `memcpy` argument) where the original keeps it in `r1` and reads `*len` through the incoming `r6`; pinning
  `n` to `r1` spills again. In the shrink the original tests `m->wr > m->rd && m->wr >= newCap` on the fields
  (two branches, no `movt`/`and`), so cse loses `m` there and the later accesses go through the inline's copy in
  `r11`; written that way ours matches that part but spills `ret` again, and still takes `m->rd` in the first
  test from the stored `t % cap` where the original reloads it (174 of 214).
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
- `MemMgr_Malloc`, `MemMgr_Free__` and `MemMgr_GC` (`src/libscp_core/memmgr.c`, bodies in
  `layout/libscp_core.park`): parked at first sight, their C bodies are empty stubs. They walk the pool's blocks with
  flag-driven loops (`negc`/`and` tests on a frame word) and address-taken locals.
- A derived value computed into a fresh register (`mov r8,r1; add #-28,r1`) while the source is stored later is
  computed before that store in the source (`p->room = size - 28; p->size = size;`, `MemMgr_Init`).
- A field read after a join is reloaded without `volatile`: cse does not carry the stored value over the label,
  and dbr copies the reload into a `bra` slot that jumps to it, which it does not do for a volatile load
  (`MemMgr_SetGC`'s `ret = p->gc`).
- A void function whose last statement is a call is tail-called through the GOT (`jmp @r1`); a dead `p = NULL;` after
  it keeps the call (`MemMgr_Shutdown`).
- The GCF comment/string scanner at `0x15a10` (`src/libscp_core/gcfdecollator.c`, body in `layout/libscp_core.park`)
  is an empty static stub, parked at first sight.
- Two field stores sched2 swapped against the source (`cb` and `state` of `GCFDecollator_Init`) settle when the
  field's type gets its own alias set (`long state`); no store order moves them.
- A `ret` that loses its callee-saved register to a parameter by a factor of two in priority gets the refs from
  `__asm__ ("" : "+r" (ret));` at the top of the branch that does the work (`GCFDecollator_GetGCFMsg`,
  `GCFDecollator_ReadGCFMsg`); at the function's top it is a barrier that moves `ret = 0` ahead of the stack stores.
