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

- A `switch` whose bodies sit in the original's order puts the case bodies in source order and the compares in value
  order (`GCFMem_Seek`: `case 2` written first); a failure block that sits ahead of the success block needs a `goto`
  to the later one.
- Field stores of a known zero that the original issues from a call result proven zero (`mov.l r0,@(24,r8)`) with
  `ret = 0` in `r1` come before the `ret = 0;` (`sTcp_Close`).
- Return values that the original sets in a branch delay slot (`mov #3,r0`) are early `return 3;`; one that ends up in
  a call-saved register (`TcpCom_DeInit`'s `ret = sTcp_Close(...)`) is the pseudo that survives the calls.
- `MemMgr_Malloc` and `MemMgr_GC` (`src/libscp_core/memmgr.c`, bodies in
  `layout/libscp_core.park`): semantic drafts, aligned against the asm. `MemMgr_Malloc` matches 209 of 292
  instructions; the rest is the best-fit search inline's NULL/empty paths (the original returns through `r3`, `mov
  r10,r3` for the pool) and the prologue store order. Declaring `bestd` before `searching` gives the original's first store (`0x7fffffff` to
  `@(24,r14)`) but not the `mov #1`/`mov #0` interleave after it. `MemMgr_GC` matches 170 of 366: a validation pass, then per pool an inlined
  compaction and a merge of the next pool's blocks (header 28 for the first pool, 16 after). The original keeps both
  loop flags in frame slots (`@r14`, `@(4,r14)`) and tests them with `negc`/`and r6,r1; tst r1,r1`, where ours keeps
  them at `@(8,r14)`/`@(12,r14)` and folds the `and` into `tst r1,r3`; its frame is 56 bytes to our 48.
  `MemMgr_GC` with `go` and `go2` declared first (slots `@r14` and `@(4,r14)`) and every loop test written `c =
  cond, c & go` gets the validation pass nearly right (266 of 366 lines aligned against 280). Left: the original
  keeps the pool's `q` in `r13` and the compaction's own `go` at `@(16,r14)`, where ours spills `q` and keeps that
  flag in `r13`. A separate flag for the second pass is worse. The same test shape in `MemMgr_Malloc` is worse.
  `MemMgr_GC` with `q` pinned to `r13` and `b = (MemBlock *)(p->first + (unsigned int)p);` gets 185/269 of 360
  (from 174/255); the original computes that `b` in `r1` and copies it to `r2`, and loads `go` before `b->next`
  (`go & c` changes nothing). `MemMgr_Malloc`: all 120 orders of its five initialised locals give at most 209/261
  of 291 (206/260 as is). Also tried: `(void)&go; (void)&go2;` and `volatile` flags in `MemMgr_GC` (the frame
  slots stay 48 bytes; 188 of 366 at best, as is).
  `MemMgr_Malloc`'s `return (char *)p;` under `if (p == NULL)` is folded to `mov #0` and the caller's `c != NULL`
  test threaded past; `if (p == NULL) { ret = (char *)p; } else if (p->first == 0) ...` with one `return ret;` keeps
  the original's `bra; mov r10,rN`, but `ret` and `c` share `r2` where the original tests `ret` in `r3` and copies
  it to `c` in the `bt.s` slot (210/266 of 291 against 211/262).
  Counted with `difflib` over `objdump` lines of the whole range, pool words included (exact / registers ignored):
  `MemMgr_Malloc`'s grow block as `if (need + 16 > grow) n = need + 16; else n = grow;` gives the original's `cmp/hi;
  bt.s; mov r1,r8` and a fresh `mov #0` for `bp->first`/`bp->next` (where `if (n <= grow)` reused `blk`'s known
  zero): 216/270 of 298 from 211/265, in the draft. The best-fit inline computing `g` in each arm (`if (b->next ==
  0) { g = end - (cur + b->size) - 12; go = 0; } else g = b->next - (cur + b->size) - 12;`) gives the original's
  two copies of that tail and `cur` in `r3`, but `best` leaves its slot `@(40,r14)` for `r4` and the frame shrinks
  to 40 (190/271); its 24x24x2 declaration orders change nothing, an `r3` dummy at best 216/282. A hard-register
  dummy/asm-run sweep over the draft gives at most 220/273. `ret` pinned to `r3` drops the `bra; mov r10,r3`.
  `MemMgr_GC` with one test flag per loop (`c`, `c2`, `c3`) and the compaction's `if (b->next != 0) {...} else go
  = 0;` (the original puts `go = 0` after the moving block) with `b` reassigned for the `ref` fix-up: 214/286 of 376
  from 191/275, in the draft; a dummy/asm-run sweep at best 224/289. Left: the original computes each block pointer
  into a temporary and copies it (`add r10,r1; mov r1,r2`, `add r11,r2; mov r2,r8`, the `+ 12` from the temporary),
  ours straight into the variable; an inline `sBlk(p, off)` at any subset of the ten sites, an intermediate
  `unsigned int`/pointer local, `(unsigned int)p + off` and `(char *)p + off` change no byte. Frame 56 against 52.
  Pair-move sweeps (two statements moved together, every brace block, three greedy rounds; exact/registers ignored
  over `objdump` lines without pool words, which reads the previous drafts as 214/266 and 208/281): the
  draft now has `bestd` declared after `gap`, `bp->first = 0;` after `bp->next = NULL;` in the grow block and `go =
  0;` before `c->next = *off;` in the link inline (`MemMgr_Malloc` 227/267, at the original's 298 lines). No
  semantically valid pair moves `MemMgr_GC`. The best-fit inline's NULL/empty paths and the prologue's
  `mov #1`/`0x7fffffff` stores are still as described above.
  Hard-register pin and empty-asm sweeps (every local of the function and its inlines pinned to `r1`-`r11`/`r13`,
  `__asm__ ("" : "+r" (v))` after every statement, greedy rounds, same counting): `MemMgr_GC` gets 242/284 of
  376 with nine `+r` asms on `go`, `go2`, `nb`, `dst` and `hdr`, but at 392 lines (draft
  `out/wip/unpark-libs12/memmgr-gc-asmruns.c`); `MemMgr_Malloc` moves by at most 3 and loses its length (230/267
  at 296 lines: a `go` asm after the best-fit store, the link inline's `n` in `r1`, the search inline's `g` in `r2`). The search inline written `if (p == NULL) { ret = (char *)p; } else
  if (p->first == 0)` gives the original's `bra; mov r10,rN` with `rN` `r2` (223/273); pins on top of it do not
  move `ret` to `r3`.
  `MemMgr_GC`'s merge inline with the original's test shapes: `if (src == NULL || last == NULL) {} else {...}` and
  `if (nb == NULL || last == NULL) {} else {...}` (`movt`/`movt`/`or`), `if (q->first != 0) src = ...; else go = 0;`
  and `c = room >= src->size + 12, c & go` (`movt`/`and r0`): 216/301 of 376 at 374 lines, in the draft. On the
  asm-run draft the same gives 250/287 at 390 lines with seven asms (`out/wip/unpark-libs13/memmgr-gc-asmruns.c`).
  Left there: the original keeps `src` in its slot `@(36,r14)` and passes it to the memmove from there, and saves
  `nb` (`r3`) and a copy of `src` (`r7`) across both memmove calls in `@(48,r14)`/`@(52,r14)` (caller-saves, frame
  56); ours keeps them in call-saved registers (frame 52).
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
