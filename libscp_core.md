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
- `MemMgr_Malloc` (`src/libscp_core/memmgr.c`, body in `layout/libscp_core.park`): semantic draft, first at 227/267 of 298
  `objdump` lines (exact / registers ignored, `difflib` over the whole range with pool words). Left: the best-fit
  search inline's NULL/empty paths (the original returns through `r3`, `mov r10,r3` for the pool) and the prologue's
  `mov #1`/`mov #0` stores after the `0x7fffffff` to `@(24,r14)`. Ruled out: all 120 orders of the five initialised
  locals; `bestd` before `searching`; the `c = cond, c & go` test shape; `return (char *)p;` under `if (p == NULL)`
  (folded to `mov #0`, the caller's `c != NULL` test threaded past); `if (p == NULL) { ret = (char *)p; } else if
  (p->first == 0) ...` with one `return ret;` (keeps `bra; mov r10,rN`, but `ret` and `c` share `r2` where the
  original tests `ret` in `r3`; pins do not move it); computing `g` in each arm of the best-fit loop (`cur` in `r3`,
  but `best` leaves `@(40,r14)` and the frame shrinks to 40); hard-register pins and `+r` asm runs (at most 230/267,
  at 296 lines). Kept from sweeps: `if (need + 16 > grow) n = need + 16; else n = grow;`, `bestd` after `gap`,
  `bp->first = 0;` after `bp->next = NULL;`, `go = 0;` before `c->next = *off;`.
  Tried with `MemMgr_GC`'s shapes (C-BYTE-MATCH: copy reversal, a null pointer returned as itself): `if (p == NULL)
  { ret = (char *)p; } else if ...` plus `g` computed in each arm gives `cur` in `r3` and both tails, but `need`'s
  inline copy takes `r8` (the original's `mov r9,r4`) and `best` takes `r4` instead of slot `@(40,r14)` (frame 40;
  201/269 at 300 lines). The original evicts `best` from `r7`, which reload then uses for the `*off` and `best`
  reloads. `-dl` priorities there: `g` 2.0, `cur` .57, `b` .53, `cand` .19, `ret` .17, `end` .15, `go` .10, `need`
  .098, `best` .065. The first block's `mov r1,r3` is a reload of `p->first` after `*gap = -1` (the store may alias
  it) copied to `cur`; `n = p->first; cur = n;` in any order changes nothing. Still open: the caller's `c` is a copy
  of the search result (`tst r3,r3; bt.s; mov r3,r2`, the block stores through `r3`, `*ref = c + 12` through `r2`),
  so the result pseudo has to outlive `c` for cse not to reverse the copy.
  The draft is now that GC shape plus `n = p->first; end = ...; b = p + n; g = n - *off; cur = n;` (221/280 of 296
  lines): `need`'s copy in `r4`, `best` in `@(40,r14)`, `end` in `r8`, `cand` in `r5`, the original's registers.
  `need` reaches `r4` only in global's pass 1: pass 0 skips `r4` because `mem` (it conflicts) prefers it, and `end`
  now takes `r8` first. Left: the original loads `p->first` into a local `r1` and `*off` into `r7`, so `b`/`cur` sit
  in `r6`/`r3`; ours keeps `n` in `r3`, `*off` in local `r1`, `b`/`cur` in `r7`/`r6`. Also the join (`ret` and `c`
  coalesce in `r2`, no copy) and the prologue zeros. The grow path's `*ref = blk + 12` matches as `c = (char *)blk;
  c += 12; *ref = c;` (cse folded `blk + 12` to `bp + 28`); with `c += 12; *ref = c;` in the search arm and `char *c
  = NULL;` it is the draft (dl.py 218/281 of 298 against 217/280; ours 302 lines). Ruled out this round (from that
  draft or the one before): `p->first` and `*off` in named locals (`first`, `o`) in every order of the six
  statements, each with the loop's `n` shared, coalesced into `g` (`g = b->next; if (g == 0) ...`) or a fresh local
  (600 variants, none above 217: a separate loop `n` frees a register and `best` leaves `@(40,r14)`); the caller as
  `b = Find(); c = (char *)b;` with stores through `b` and `b->ref = ref`; `return mem;`/`blk`/`bp` for the early
  return. A `char *ret = NULL;` declared first with one `return ret;` (`if (mem == NULL) {} else {...}`) gives the
  original's prologue (`mov #1,r1`, the three zero stores through `r0`) but `ret` crosses the calls and takes a
  frame slot (frame 52, 169/242); declared after `blk` it keeps the frame but loses the prologue. Earlier: all 720 orders of that
  block's six statements with `n` or a fresh local for `p->first` and `g` or a fresh one for the first gap (best
  227/273); the caller as `b = Find(); c = b`, `c = Find(); b = c`, `c = (char *)b` in the block, `*ref = (char *)b
  + 12`, each with the four null forms, `return cand;`/`ret = cand;` and `char *c = NULL;` (the caller's shape never
  changes a byte); `c += 12; *ref = c;`; `*off` read into a local kept live into the loop by an asm (diagnostic, no
  byte moves); `-fno-cse-skip-blocks`/`-fno-cse-follow-jumps` (diagnostic, the `+ 12` folds anyway).
  Now 261/286 of 298 (ours 300 lines), prologue, join and `sMemMgr_Link` exact. What got there: `char *ret = NULL;`
  first with `if (mem == NULL) {} else {...} return ret;` and the end as `if (blk == NULL) { ret = NULL; } else {
  Link; c = (char *)blk + 12; ret = c; }` (`ret` dead on the else path, so no slot; the reused `c` gives the join's
  `mov r5,r3; tst r3,r3; bt.s; mov r3,r2`); `blk = b; blk->ref = ref;` after the `if (ref != NULL)` block (else
  `blk->ref` goes through `b`); `bestd` declared before `gap` (store order); `sMemMgr_Link`'s loop reading
  `c->next` into its own `m` (not the top's `n`) with `c->next = *off; go = 0;` in both arms; the empty-pool test
  as `cur = p->room; if (cur >= need) { *gap = cur; ...}`. Left: the else block of `sMemMgr_Find` has `n` in `r3`
  and `cur` in `r7` where the original has `p->first` in a temporary `r1`, `*off` in `r7`, `cur` in `r3` (so the
  loop exit puts `ret = cand` in a delay slot), and the `&boff` `add #8,r5` one slot late. Ruled out on this
  draft: the 94 orders/forms of the else block's first statements (`n`, `cur`, `g` or direct `p->first`, `o =
  *off`), each also with the loop's `b->next` in a separate `m`, in `g`, or not named (none above 261); all 120
  declaration orders of `cur, end, g, n, b`; `p->room` in `g`, `n` or `end`.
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
