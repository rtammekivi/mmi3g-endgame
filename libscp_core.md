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
  The original reads `*len` through the incoming `r6` after computing `n`, which keeps `n` out of `r6`; `want =
  *len;` read first goes through `r6` but `n` still takes it, read after `n` goes through `r11` (131 either way).
  An uninitialised `register unsigned *l6 __asm__("r6")` as an input of `__asm__ ("" : "+r" (n) : "r" (l6));`
  after the clamp keeps `r6` live over `n`, and the `*len` read then goes through `r6` as in the original; `n`
  lands in `r2` (the original's `cap` load register is `r1`), and pinning `n` to `r1` on top of it spills again.
  `rd = m->rd; cap = m->cap; t = rd + cap + ...;` in both arms loads `rd` before `cap` as the original (130).
  The clamp as an inline `sMin(a, b)` (`if (a > b) a = b; return a;`, called `n = sMin(n, *len);` after `n = m->cap
  - m->avail;`) matches everything up to the wrap path, `n` in `r1` and `*len` read through `r6` included, and with
  the shrink's field tests and no `ret = 0;` before `m->rd = t % cap` the draft has 156 of 196 lines (181
  ignoring registers). Left: in the wrap path the original loads the `memcpy` address into `r2` before `m->rd = 0`
  and copies `n - tail` to `r6` in the delay slot (ours: `r6` first, address in `r1`; no order of `n = *len`,
  `buf += tail`, `tail = n - tail`, `m->rd = 0` or a barrier moves it), and the shrink's copy of `m` (`mov r9,r11`)
  with its `ret` in `r13`.
- A `switch` whose bodies sit in the original's order puts the case bodies in source order and the compares in value
  order (`GCFMem_Seek`: `case 2` written first); a failure block that sits ahead of the success block needs a `goto`
  to the later one.
- Field stores of a known zero that the original issues from a call result proven zero (`mov.l r0,@(24,r8)`) with
  `ret = 0` in `r1` come before the `ret = 0;` (`sTcp_Close`).
- Return values that the original sets in a branch delay slot (`mov #3,r0`) are early `return 3;`; one that ends up in
  a call-saved register (`TcpCom_DeInit`'s `ret = sTcp_Close(...)`) is the pseudo that survives the calls.
- `MemMgr_Malloc`, `MemMgr_Free__` and `MemMgr_GC` (`src/libscp_core/memmgr.c`, bodies in
  `layout/libscp_core.park`): semantic drafts, aligned against the asm. `MemMgr_Malloc` matches 209 of 292
  instructions; the rest is the best-fit search inline's NULL/empty paths (the original returns through `r3`, `mov
  r10,r3` for the pool) and the prologue store order. Declaring `bestd` before `searching` gives the original's first store (`0x7fffffff` to
  `@(24,r14)`) but not the `mov #1`/`mov #0` interleave after it. `MemMgr_Free__` matches 120 of 152 with `ref`, `p` and `found`
  pinned to `r11`, `r9` and `r13`: the entry's `movt` pair is swapped, the original reuses the `mem == 0` T bit for the
  loop entry (`cmp/pl`, `negc`, `and`), the block pointer sits in `r2` (ours `r4`) and the loop's bottom test is `xor
  #1` on `found` (ours `tst`/`movt`). `MemMgr_GC` matches 170 of 366: a validation pass, then per pool an inlined
  compaction and a merge of the next pool's blocks (header 28 for the first pool, 16 after). The original keeps both
  loop flags in frame slots (`@r14`, `@(4,r14)`) and tests them with `negc`/`and r6,r1; tst r1,r1`, where ours keeps
  them at `@(8,r14)`/`@(12,r14)` and folds the `and` into `tst r1,r3`; its frame is 56 bytes to our 48. For `MemMgr_Free__`, `found`, `ref` and `p` unpinned with
  `while ((p != NULL) & !found)` give the entry's `movt` order and `cmp/pl r2`, but fold the entry's `& 1` (the
  original's `and r3,r1` with `go`'s 1), keep `mem` in `r13` instead of `@r14` (118 of 148); the condition as a
  flag computed at both ends (`w = ...; for (;;) { if (!w) break; ... }`) is worse (133 of 150).
  The loop test as `w = p != NULL, w & (found ^ 1)` (an `int w`, pins kept) gives the entry's `negc`/`and` with a
  `1` register (118 of 154); left are the swapped `movt` pair and the `cmp/pl` on the `mem == 0` flag.
  `MemMgr_GC` with `go` and `go2` declared first (slots `@r14` and `@(4,r14)`) and every loop test written `c =
  cond, c & go` gets the validation pass nearly right (266 of 366 lines aligned against 280). Left: the original
  keeps the pool's `q` in `r13` and the compaction's own `go` at `@(16,r14)`, where ours spills `q` and keeps that
  flag in `r13`. A separate flag for the second pass is worse. The same test shape in `MemMgr_Malloc` is worse.
  Swept without pins over five declaration orders and the loop test as `(p != NULL) & !found`, `&&`, `found == 0`,
  `found != 1`, `found ^ 1`, `1 - found`, `!((p == NULL) | (found == 1))`: at best 113 differ (`found` pinned to
  `r13` or behind a `+r` asm, `found != 1`), which still computes both operands at the entry where the original
  branches on the `mem == 0` flag first and `and`s the rest with `go`'s `1`.
  Counted with `difflib` over the `objmatch --dis` lines (exact / registers ignored): the `MemMgr_Free__` draft now
  pins only `ref` (`r11`), sets `pb = b;` in both arms of the first `next == 0` test and writes that else
  `c = (char *)(b->next + (unsigned int)p + 12);` (132 of 152, from 124). Left: the `movt` pair, the `cmp/pl`
  entry, the test's polarity (ours falls through into the else) and the original reloading `b->next` in the else.
  `MemMgr_GC` with `q` pinned to `r13` and `b = (MemBlock *)(p->first + (unsigned int)p);` gets 185/269 of 360
  (from 174/255); the original computes that `b` in `r1` and copies it to `r2`, and loads `go` before `b->next`
  (`go & c` changes nothing). `MemMgr_Malloc`: all 120 orders of its five initialised locals give at most 209/261
  of 291 (206/260 as is).
- A derived value computed into a fresh register (`mov r8,r1; add #-28,r1`) while the source is stored later is
  computed before that store in the source (`p->room = size - 28; p->size = size;`, `MemMgr_Init`).
- A field read after a join is reloaded without `volatile`: cse does not carry the stored value over the label,
  and dbr copies the reload into a `bra` slot that jumps to it, which it does not do for a volatile load
  (`MemMgr_SetGC`'s `ret = p->gc`).
- A void function whose last statement is a call is tail-called through the GOT (`jmp @r1`); a dead `p = NULL;` after
  it keeps the call (`MemMgr_Shutdown`).
- Two field stores sched2 swapped against the source (`cb` and `state` of `GCFDecollator_Init`) settle when the
  field's type gets its own alias set (`long state`); no store order moves them.
- A `ret` that loses its callee-saved register to a parameter by a factor of two in priority gets the refs from
  `__asm__ ("" : "+r" (ret));` at the top of the branch that does the work (`GCFDecollator_GetGCFMsg`,
  `GCFDecollator_ReadGCFMsg`); at the function's top it is a barrier that moves `ret = 0` ahead of the stack stores.
