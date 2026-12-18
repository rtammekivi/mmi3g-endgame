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


## Patterns

- A `switch` whose bodies sit in the original's order puts the case bodies in source order and the compares in value
  order (`GCFMem_Seek`: `case 2` written first); a failure block that sits ahead of the success block needs a `goto`
  to the later one.
- Field stores of a known zero that the original issues from a call result proven zero (`mov.l r0,@(24,r8)`) with
  `ret = 0` in `r1` come before the `ret = 0;` (`sTcp_Close`).
- Return values that the original sets in a branch delay slot (`mov #3,r0`) are early `return 3;`; one that ends up in
  a call-saved register (`TcpCom_DeInit`'s `ret = sTcp_Close(...)`) is the pseudo that survives the calls.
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
- A `ret = 2;` that the first guard already left in `ret` is dropped by cse, while the original keeps its `mov #2,r9`
  in a `bra` slot; `__asm__ ("" : "+r" (ret));` ahead of it keeps the store (`CDispatcher_AddRespMsgListenerSrc`).
- A guard that is plain `tst`/`bt.s` branches into one `mov #2` block (`key == NULL`, `*key == 0`, `value == NULL`,
  `len == NULL`) is one `else if` per test, each with `ret = 2;`; `||` gives `movt`/`or` (`ConfigMgr_GetValueString`).
- Callees local to the library are declared with an `__asm__("FUN_<addr>")` name (`CDispatcher_AddRespMsgListener`
  calls `FUN_00012674`); exported ones go through the PLT. A `bsrf` target is `pc+4+word`; the 28-byte PLT entries
  hold the GOT offset at +20, and the `.rela.plt` slot at that offset names the callee.
- A local that the original copies out of a tested load (`mov.l @r5,r1; tst r1,r1; ... mov r1,r8` in the `bf.s` slot) is
  assigned in the else block after an `else if (*array == NULL)` test; `else if ((p = *array) == NULL)` loads straight
  into `r8` (`ConfigMgr_FreeStringArray`).
- A callee that sits in a matched C object is an ordinary non-`static` function of that file, declared in the caller's
  file; an `__asm__("FUN_<addr>")` name only links to a function that is still in an asm unit (`sGCFRouter_ReadLock`).
- Strings of a unit go in the object line's `.rodata` span (`cdispatcher_send`: `.rodata 00043010 00043098`),
  first use in source order.

- A merged `||` chain (`a == NULL || b == NULL || *b != NULL`) puts the failure block as the fall-through; use it when
  the original's failure block precedes the success block (`locked_op`, `membuf_read`). A redundant
  `else if (b != NULL)` after `if (a == NULL || b == NULL)` reproduces a `cmp/pl`.
- An error test that the original issues first is the first `else if` (`else if (f() != 0) { error; ret = 1; } else {...}`).
- `unsigned char` locals give the `extu.b` placement of byte readers; a void function that the original does not
  tail-call is `int` with no return.
- A variable outside the unit's span is `extern T x __asm__("d_<addr>") __attribute__((visibility("hidden")))`; a
  `.rodata` span end is rounded up to 4.
- A store through a `void *` field followed by a load of a field that the original loads after it keeps the order only when
  both have the same type (`NItem.name` as `void *` next to `*out = n->payload;`); a `char *` name is hoisted into the
  `bsrf` slot.
- `ret = rc;` ahead of `if (rc != 0)` puts the `mov r10,r9` into the guard's `bt.s` slot; inside the block it follows the
  test.
- A string pool shared between functions of one unit sits in the first object's `.rodata` span; a later object that is not
  adjacent reads it as `extern const char k[] __asm__("d_<addr>") __attribute__((visibility("hidden")))`.
- A callee that is `static` in `gcfrouter.c` and called from another object gets a public alias
  (`sGCFRouter_FindChannelPub`) declared in the caller with an `__asm__` name.
- A thread entry passed to `StarRec_PAL_ThreadCreate` is reached `@GOTOFF` when its declaration is `__attribute__((visibility("hidden")))`
  (an `__asm__("FUN_<addr>")` name alone loads it from a GOT slot).
- A local whose zero initialiser the original shares with another register (`mov #0,r8; mov.l r8,@r14`) is the first declared
  and initialised one, and the other local copies it (`HbNode *prev = NULL; HbNode *cur = prev;`, `FUN_0000c230`).
- `ret = f(); if (ret == 0) ret = 12; else if (ret == 3) ret = 0;` is if-converted to `subc`/`not`/`and`; a `switch (ret)` with
  the `case 3` body written ahead of `case 0` keeps the branches and the original's block order (`FUN_0000c0e0`).
- Cleanup of a failed allocation that the original reaches only from inside the `if (ret == 0)` block that allocates sits in
  that block; after it, the guard's `bf.s` slot takes the allocation's `mov #16,r5` instead of the cleanup's load.
- A `chan->d` that the original keeps in `r4` and copies to a callee-saved register in the slot of the state test
  (`mov r4,r8` in `bt.s`) is a second local assigned inside the test: `else if ((t = chan->d) == NULL)`, then
  `else if (d = t, d->state != 1)` (`CDChannel_Run`).
- The original's two-arm `else if (x == NULL)` / `else if (*x == NULL)` guards that return through a shared tail with
  `mov #N,rK` in the call's delay slot and `ret` kept in a callee-saved register came out right as an ordinary else-if
  chain in every case except `FUN_000362f4` and `FUN_00036b4c` (parked).
- `ret == 0 && n != NULL` and `n != NULL && ret == 0` give the two `negc`/`movt` operand orders: the original's order
  decides which (`Tracer_GetTraceObjects`: `ret == 0 && n != NULL`; `hashlist_remove`: `cur != NULL && ret != 0`).
- A struct pointer derived from a call result (`s = &o->data` after `o = calloc(...)`) is hoisted into the test's slot as
  `mov r0,r8` unless it is assigned after the first field store (`mqueue_create.c`).
- A `strlen` that the original calls once is a `len` local used for the test and the allocation size
  (`Tracer_GetTraceObjects`).
- A string used by a function in another object is declared there as a
  hidden `const char name[]` and `extern`ed in the user; a `d_<addr>` alias only works for symbols in an asm unit.
- A first guard `tst r4,r4` whose `mov r4,r8` the original places after `mov #0,r9` is `__asm__ ("" : "+r" (ret));` before
  the guards (`iscore_cbcheckabrt.c`).
- `d` kept in `r4` and copied in the state test's slot: see `CDChannel_Run`; the same shape for `CDChannel_Stop` and the
  `Send*2Router` functions is still open.
- Parameters and counters stored in the frame (`mov.l r5,@(4,r14)`) are register-allocation spills of a function that already
  holds six values in `r8`-`r13`, not `volatile` or address-taken locals: write plain locals (`ConfigMgr_GetPrefixElem`).
- A `ret = 0;` that sits in the delay slot of the test of a later field (`bt.s`, `mov #0,r9`) is assigned ahead of that test
  in the source (`if (item != NULL) { ret = 0; if (sec->name != NULL) {...} }`).

- A `ret = N;` that the original sets in the `bsrf` slot of an error send (`mov #1,r9` after `bsrf`) is written ahead of
  the `CDispatcher_SendError2Router` call; after it `ret` is a plain r0 return and the blocks lose their callee-saved
  register (`EventMgr_RegisterEvent`).
- Strings whose addresses are not in first-use order (`Tracer_Save`: `"*"`, `MaxValue`, `MaxElemNo`, `MaxElemValue`)
  come out as file-scope `static const char k[] __attribute__((aligned(4))) = "...";` declared in memory order.
- A `*pp == NULL` guard that shares its `tst` with `pp == NULL` (`bt.s` to the `tst r4,r4` after `mov.l @r4,r4`) is
  `if (pp == NULL || *pp == NULL)`, with `s = *pp` in the else block (`Alive_DeInit`, `GCFMsgMgr_DeInit`); a local that
  must not hold a separate register for `*pp` is `m = NULL; *pp = m;` at the end.
- Several `if (ret == 0 && ...)` steps in a row keep their `tst` per step only when they follow calls that can change
  `ret`; fields stored as `(*pp)->x` after a calloc into `*pp` give the original's `r0`-based stores (`SAM_Init`: no
  local for the allocation, and a trailing zero store the original issues in the `bsrf` slot is needed for the register order).
- A struct field of pointer type next to integer fields changes store scheduling: `PoolItem *a12; ... a12 = NULL;`
  put the store behind the `head` reload (`FUN_0001768c`).
- Shared constants that sit in no C object's span (`";"`, `"SCF_SERVICE_OK"`, keys used by several callbacks) are
  `extern const char k[] __asm__("d_<addr>") __attribute__((visibility("hidden")))`; they link while the address is in a
  remaining asm data unit.
- Strings the original loads through a data slot (`mov.l pool,r0; mov.l @(r0,r12),r4` with the pool word a GOT-relative
  offset that lands in `.data`, `R_SH_RELATIVE` slots at `0x59b88`...) are pointer variables:
  `extern const char *k __asm__("d_<slot address>") __attribute__((visibility("hidden")))`, used as `k` (`FUN_00009580`:
  `"CTRL ERRO "` etc. at slots `0x59b88`-`0x59b98`); the same text through `mov r12,r5; add r1,r5` is an `extern const
  char k[] __asm__("d_<string address>")` (`configsvc_setvalue.c`).
- `if (rc != 0 && rc != 9) {} else if (...)` with an empty first block keeps the original's `negc` pair and branch where
  `rc == 0 || rc == 9` gives `movt`/`or` (`ConfigMgr_GetValueArray`).
- `if (count == 0) ret = 0; count++;` is the `tst r11,r11` ... `subc`/`not`/`and r1,r10` mask on the way to a break
  (`ConfigMgr_GetPrefixArray`); a loop whose match path sets `item = NULL` and whose other path advances `item` is
  `while (item != NULL) { if (m) {...; item = NULL;} else item = item->next; }`.
- `switch (x) { default: ret = 12; break; case 0: ...; case 1: ...; }` puts the default block ahead of the case bodies
  while the compares stay in value order (`GCFRouter_AddChannel`); `case 7` written ahead of `case 0` keeps the
  `ret == 0 -> 8` block after the `7 -> 0` one (`GCFRouter_AddDefaultChannel`).
- A thread body whose `d` is copied after the first store through it (`mov r4,r9` after `mov.l r1,@(20,r4)`) is
  `CDRouter *d = NULL; ... if (chan != NULL && (t = chan->d) != NULL) { t->flag = 1; d = t; ... }` (`cdchannel_thread.c`).
- A constant that sits in the middle of the zero-initialised locals (`add r12,r11` between two frame stores) is a local
  declared between them (`const char *err = errNone;` after `key` and before `name`, `configsvc_setvalue.c`); the
  ConfigSvc callbacks `FUN_00010e28`, `FUN_00011524`, `FUN_0001165c` share the shape.
- A callee that is `static` in `gcfrouter.c` and called by `GCFRouter_AddChannel`/`AddDefaultChannel` has a public alias
  (`sGCFRouter_AddChannelPub`, `sGCFRouter_RemoveChannelPub`) next to `sGCFRouter_FindChannelPub`.

- A frame local the original copies into a callee-saved register right after the allocation (`mov.l @r14,r8` after `m = malloc(...)`,
  `&m` later passed to the cleanup call) is a second local assigned from it, with the field stores written through the copy and
  the `calloc` result tested from its own local (`GCFMsgMgr_Init`: `mgr = m;`, `it = calloc(...); mgr->items = it; if (it == NULL)`).
- A global the original reaches through one `r10 = &global` kept across calls is `T **pm = &global;` with every use `(*pm)->`
  (`SSSMonitor` senders); a local array declared to cover the unused part of a status struct (`int status[3]`) sets the frame size
  (`SSSMonitor_DeInit`).
- `x = x + 7 + f()` puts the `add #7` in the call's `bsrf` slot where `x += 7 + f()` does not; a constant argument that the original
  passes from the zero in `ret` is `ret` (`sSSSMonitor_Send`).
- A function pointer called through a list node (`l->fn(l->arg)`) and strings that are not in first-use order are file-scope
  `static const char[]` arrays (`CDispatcher_DeInit`); a loop that reads `next` before a free call keeps `next = n->next;` ahead of it
  (`sSpeechApiServer_Free`).
- Static variable text in `.data` (`itostr`'s `"0123456789"`): `static char numerals[]` with `.data <addr> <end>` on the object line.
- Early returns that the original routes through the guard block's `bra end; mov r9,r0` (plain `bf` back to it) are
  `ret = 2; goto out;` in the guard and `if (ret != 0) { out: return ret; }` after the first step, later steps
  `goto out` while the branch is in range (`HostAgent_DeInit`).
- A parameter copy of an inlined helper spilled to the frame (`mov.l r9,@(16,r14)`) and read back only from some
  later step on is where cse2's path (9 taken branches) stops: write each step as its own `else if`/nested `else`
  block, not one `||` chain, and keep a `d == NULL` test that the inliner's copy needs (`HostAgent_Init`'s
  `sHostAgent_ReadConfig`/`sHostAgent_ReadRegf`). `rc != 0 && rc != 9` as a statement after `rc = f();` gives the
  `negc` pair; inside a condition with the assignment it gives branches.
- `mov r14,r5` before the call-address load and `mov rN,r4` (`&local` argument computed ahead of the first) is
  `register T **p __asm__ ("r5") = &local;` passed to the call: the ADDRESSOF local is otherwise materialised after `r4`.
- A list head reloaded in the loop body with a callee-saved register saved and never used (`r8`) is `o->l.head` written
  out at every use; a `l = &o->l` local keeps the test's load for the body (`FUN_000160c4`).

- An error path reached through a value the original keeps in `r0` (`bf.s <test>; mov #1,r0` into a shared `tst r0,r0`, a
  later failure threaded straight to the error block) is a `static __inline__` helper returning its own `ret`; written inline
  in the caller, the result becomes a callee-saved local and swaps the caller's registers (`IS*_Init`:
  `sX_RegisterToISCore`/`sX_RegisterToCDispatcher`, `ISCommon_Init` included).

- A zero the original keeps in `ret`'s register for the locals' `NULL` stores before `ret` gets its real start value
  (`mov #0,r9`, three `mov.l r9,@(n,r14)`, `mov #2,r9`) is `int ret = 0;` with the `NULL`s as statements after it and
  `ret = 2;` last (`sCDispatcher_AddStdNotificationCb`); `int ret = 2;` with `= NULL` initialisers takes a scratch zero.
- An inlined helper's own `ret` that also stores its zero (`*g = r8` after `free`) starts as `int ret = 0;` in the helper,
  with no `ret = 0;` in the success arm (`sSharedLock_DeInit` in `SSSConfigMgr_Free`); an early `return 2;` for two
  guards is two `if (...) return 2;` statements, `||` puts the return block between them.
## Parked

- `CDispatcher_AddCtrlMsgListener` (`0x148a4`): block order (calloc failure, `service not registered`, the list insert
  falling into the epilogue) comes out with `goto add;` / `goto done;`, but the original's `bt.s` slot holds the
  calloc's `mov #1,r4` and its not-registered block loads the string before `mov r12,r5`; ours puts `mov r12,r5` in the
  slot (35 bytes differ).
- `ConfigMgr_GetValueIntegerElem` / `ConfigMgr_GetValueIntegerElemDef` (`0xfba4`-`0xfca4`): callees are
  `ConfigMgr_GetValueStringElem(c, section, key, index, &text, &len)` then `strtoi(text, len, value) != 1` -> 3, and
  the `Def` one calls `ConfigMgr_GetValueIntegerElem` with `value` on the stack and clamps to `min`/`max`, `9` giving
  `def`. The else-if chain (as `ConfigMgr_GetValueString`) is the right shape for the logic, but the original has
  `bt.s <end>; mov #1,r8` / `mov #2,r8` in the guards' slots (error blocks out of line, success inline) where ours
  keeps `bf.s next; bra end; mov #1,r8` (191 bytes differ); a nested success-first form was not tried.
- `CDispatcher_GetSvcConfig` (`0x14a20`): the draft with `GCFStruct_GetNextFV4Name`, a `return 4;` out of the first
  call's failure and one `||` chain of the four guards has the original's block order and strings, but cse knows the
  second guard's `movt r2` is zero and stores that for `*out = NULL` (4 bytes short), where the original has a fresh
  `mov #0,r4` in the first `bf.s` slot and `movt r1` first in the second guard. Its `"CONFIG"` is the shared string at
  `0x42010` (outside the unit's `.rodata` span); `extern const char k[] __asm__("d_00042010")` with hidden visibility
  links it.
- `CDChannel_SendError2Router` (`0x11988`), `CDChannel_SendInfo2Router` (`0x11fc8`), `CDChannel_SendMsg2Router`
  (`0x11ef4`), `CDChannel_DeInit` (`0x1214c`): the draft with `CDChannel` -> `d = chan->d` (`rif`, `ident`, `state` at
  16/0/24/28), `||` of the null checks and `d->rif->sendError(d->rif, chan, d->ident->id, text)` has the original's
  blocks, but the original keeps `d` in `r4` and copies it (`mov r4,r1` in a `bf.s` slot) for the later `d->ident` load
  while `chan` sits in `r3`; ours puts `d` in `r3`/`r9` and `chan` in `r6`, no copy. Locals for `d`/`rif`, a chain of
  `else if`, `chan->d` spelled out each time and a second `d = chan->d` after the test did not change it. `DeInit` has the
  same copy (`mov r4,r8`) plus `r1 = *pp` held across the `->d` load.
- `GCFRouter_SetDefaultChannel` (`0xb91c`): logic matches (`FindChannel` is `FUN_00008e98`, `SemaWait`/`SemaSignal` on
  `data->sema`), but `ret` gets `r9` and `data` `r8` where the original has `ret` in `r8`; declaration order and
  `ret = 12;` before the wait did not move it.
- `ConfigMgr_DeInit` (`0x1068c`): all but the section loop matches; the original keeps the chain in `r1` with
  `mov.l @r1,r5` ahead of the pool load, ours uses `r5` for the section and the load lands in the `bsrf` slot.
- `FUN_00038470` (pool pop-tail under the mutex): 3 bytes; the original has `mov r1,r2` in the `bt.s` slot before
  `mov r1,r9`, ours has the two swapped; source order did not change it.
- `FUN_000125bc` (entry add, calloc 16): original `o` in `r13`, `c` in `r11`; field store permutations match either
  the registers or the store order, not both.
- `FUN_00038cb4` (pool post, calloc 12, calls `FUN_000384e4`): 4 bytes; original `mov.l r9,@r0` precedes `mov r0,r5`.
- `FUN_000178c4` (locked op with out param): original `ret` r8, `o` r9, `out` r10, `a` r11; ours allocates differently.
- `FUN_00025984`, `FUN_00026688`, `FUN_00026c5c`, `FUN_00026f38`, `FUN_00027454`, `FUN_00027854` (SCFService setters
  sending `SCF_SERVICE_ERROR` through `FUN_000257c8`): the nested `svc == NULL` / `text == NULL` / `SendGCFResp != 0`
  form has the original's blocks; the original has `mov r4,r8` in the `bf.s` slot and `mov r12,r6` later, ours copies
  `r4` early and puts `mov r12,r6` in the slot.
- `ISCommon_DeInit` (`0x32158`), `ISGcfGdm_DeInit` (`0x329b0`), `ISPrompter_DeInit` (`0x33b64`), `ISRecognizer_DeInit`
  (`0x34874`), `ISSpm_DeInit` (`0x33274`): chain `pp == NULL`, `*pp == NULL`, `MutexWait(s->mutex)`, `sX_Reset(s)`,
  `MutexDeInit(&s->mutex)`, each failure sending `X_DeInit(): ... failed.` through `CDispatcher_SendError2Router(s->disp, ...)`
  with `ret = 1`, else `free(s); *pp = NULL`. The original loads `*pp` into `r4`, tests it and copies to `r8` after the
  test (the mutex arg reads `r4`), ours loads straight into `r8`; `s = *pp` placement, `(*pp)->mutex` and a `&&` guard
  did not change it (the `&&` form swaps `ret`/`pp` registers). `if (pp == NULL) ret = 1; else if ((t = *pp) == NULL)
  ret = 1; else if (s = t, ...)` gives the original's `ret` `r9`/`pp` `r10`; adding `({ __asm__ ("" : "+r" (t)); })` ahead of
  `s = t` also gives the `mov r4,r8` copy, and only the `MutexWait` argument load reads `@(20,r8)` where the original reads
  `@(20,r4)` (1 halfword): cse rewrites `t` to the longer-lived `s`.
- `FUN_0002d148` (`svc_setmode`): the zero stored to the stack local lands in `r1`, the original uses `r0`; the
  `mov r4,r8` / `mov r6,r9` order differs.
- `FUN_000376f4` (pool add waiter): pool and waiter registers are swapped (ours `r8`/`r9`, original `r9`/`r8`) and the
  field store order differs.
- `FUN_0002ccb0` / `FUN_0002cc00` (register update/set calling `FUN_000313f8`): the original keeps zero in `r11` for the
  stack args and has `mov #1,r0` in the guard slot with zero in `r0` for the local; ours matches neither.
- `PaCo_ReleaseSamplesForChannel` (`0x254a4`): logic matches (`FUN_00024bb8` release under the mutex, `totals[channel - 1]
  += amount`, `x == NULL ? state == 0 : state != 0` guard), but `ret` takes `r10` and `channel` `r9` where the original has
  `r9`/`r10`; the ternary guard, a nested `x == NULL &&` / `x != NULL &&` chain and `__asm__ ("" : "+r" (ret))` did not
  swap them.
- `FUN_0000e1b8` (`csv field`, calls `FUN_0000e0f8(o, prefix, key, outA, outB)`, then walks `*outA` for the `idx`-th
  comma separated field and returns it through `outA`/`outB`): the draft with a `done` flag has the right blocks but `ret`
  sits in `r5` and the counters in `r4`/`r9`, where ours put them in callee-saved registers; the original's `*pp = NULL;
  *len = 0;` at the end is a `clrt; movt r0` zero.
- `SpeechApiServer_Run` (`0x38130`): matches except that the original has `ret` in `r11` with a `mov r9,r10` copy of
  the server loaded from for `data`, and the `mov #5,r1` failure flag set ahead of the load; ours has `ret` in `r10`
  and `srv` in `r11` (`srv` declared first, `__asm__ ("" : "+r" (srv))` and a `goto` out of the loop tried).
- `FUN_00032400`, `FUN_00032cc4`, `FUN_000335b4`, `FUN_000342c4` (`ISGcfGdm`/`ISSpm`/`ISPrompter`/`ISRecognizer`
  version/check senders: mutex, `GCFStruct_Init`, two `GCFStruct_AddGCFAddr` with the service name and the message name,
  type `3`, value copied from the service, `CDispatcher_SendGCFStruct2Router`, free on failure): the draft with `rc`
  assigned to `ret` before `if (rc != 0)` has every block; the original issues `mov #0,r9` ahead of `mov r4,r8` in the
  prologue and has the `pending = 0` store in the `bf.s` slot ahead of the `GCFStruct_Init` address load; ours puts the
  store after it (declaration order of `ret`/`rc`/`gcf` and the order of the `gcf = NULL` / `pending = 0` stores did not
  move it).
- `FUN_0000c0e0`, `FUN_0000c230` (hash list add/remove by name through `FUN_0000be80`/`FUN_0000beac`): not tried beyond
  reading; the removal has the `negc` chains of a `n != NULL && found == 0` loop with a carried `prev`.
- `FUN_00024b04` (`0x24b04`, ring drain: `cb != NULL` calls `cb(slots[tail].pkg, arg)`, else `*out = slots[tail].pkg`, clears the slot, `FUN_00024ad0(p, &p->tail)`, repeats while `slots[tail].state == 2 && cb == NULL`): the loop body is identical; the guard (`p == NULL`, `out == NULL` needing `cb != NULL`, `out != NULL` needing `cb == NULL`, each failure `ret = 2`) differs. The original jumps from the `out != NULL` arm into the loop past its `mov.l @(4,r9),r3` (the header's load and test copied into the arm), ours puts `mov #2,r11` ahead of the failure join; a guard + `if (ret == 0)`, an else-if chain with `&&` and a nested form with `goto drain` all gave other orders.
- `FUN_0000e264` (`0xe264`, count elements: `FUN_0000e1b8(o, prefix, key, i, &text, &len)` for `i = 0, 1, ...` while the result is `0`, `*count += 1` per hit, result `9` with `i != 0` ends with `0`; `o == NULL` -> 1, `key == NULL`, `*key == 0`, `count == NULL`, `*count != 0` -> 2): the draft has every block, but the original keeps `ret` in `r2` with the locals' zero (`mov #0,r2` first, `mov r0,r2` after the call) and the "ended" flag at `@(8,r14)` reloaded at the loop test as `!flag & (ret == 0)`; ours puts the zeros and `ret` in `r0` (`rc` local, nested `rc == 9` / `i != 0` tests and plain locals give 44 differing instructions), a `volatile` flag moves the loop counter to `r10` and reorders the whole prologue.
- `FUN_00035e14` (`0x35e14`, event queue dispatch loop): `SemaWait(q->sema)`, `state == 1` ends, `MutexWait(q->mutex)`, take `items[head]` (16-byte items: `arg`, `cb`, `kind`), clear them, `head = (head + 1) % size`, `count--`, `MutexSignal`, `kind == 1 && cb != NULL` calls `cb(arg, 1)`; returns 0. The nested form has every block and the load/store set (30 differing instructions); the original has the stop flag in `r9`, `cb` in `r10`, `kind` in `r11`, loads `@4`, `@8`, `@12` of the item in that order and stores the zeros after them as `@8`, `@4`, `@12`; ours swaps `stop`/`cb` and stores `@12` before `@4`. No order of the six declarations changed the count.
- `FUN_00011c94` (`0x11c94`, `CDChannel_Stop`: `chan->d` null -> 2, `d->state != 2` -> 4, `MsgQueue_SendMsg(d->queue, NULL, 0)`, `StarRec_PAL_ThreadWait(d->thread, &tmp)`, `CDispatcher_DeInit(&d->a8)` each failing through `CDChannel_SendError2Router(chan, "CDChannel_Stop(): ... failed.")` with 4, else `d->state = 1`): the draft has every block, but as in the `CDChannel_Send*2Router` family the original keeps `chan->d` in `r4` (`mov.l @(16,r4),r4`, state read through `r4`) and copies it to `r8` after the `MsgQueue_SendMsg` argument setup began; ours loads straight into `r8` (a `||` chain with the assignment in the test and a separate `chan->d == NULL` test with `d = chan->d` in the else both gave this).
- `FUN_0001f2d0` (`0x1f2d0`, SSSMonitor message free: `sssMonitor == NULL` -> 1, `pmsg == NULL` / `*pmsg == NULL` -> 2, `mem = msg->type == 0 ? sssMonitor->@16 : sssMonitor->@12`, `MutexWait(sssMonitor->@4)`, `MemMgr_Free__(mem, &msg->@12)`, `&msg->@4`, `&msg`, `*pmsg = NULL`, `MutexSignal`; failures 3): with `msg` declared first, then `rc`, `ret`, `mem` the registers match and only the stack zero differs (`mov #0,r1; mov.l r1,@r14` where the original stores the shared `ret` zero `mov.l r13,@r14`); declaring `ret` first or `msg = NULL;` later or an `__asm__ ("" : "+r" (ret))` shares the zero but puts `ret` in `r9` and `pmsg` in `r11` (original `r13` and `r10`).
- `FUN_00011c94` (`0x11c94`, `CDChannel_Stop`: `chan->d` null -> 2, `d->state != 2` -> 4, `MsgQueue_SendMsg(d->queue, NULL, 0)`, `StarRec_PAL_ThreadWait(d->thread, &tmp)`, `CDispatcher_DeInit(&d->a8)` each failing through `CDChannel_SendError2Router(chan, "CDChannel_Stop(): ... failed.")` with 4, else `d->state = 1`): the `d = t, d->state` form of `CDChannel_Run` (`mov r4,r8` in the state test's slot) does not give the copy here; ours loads `chan->d` straight into `r8` where the original keeps it in `r4` for the `queue` load and copies it.
- `CDChannel_SendError2Router` family, second look (`d = t, d->state != 2` after `(t = chan->d), t == NULL || text == NULL`, which fixed `CDChannel_Run`): ours still puts `chan` in `r6` and `d` in `r3` (no `mov r4,r3` first, no `mov r4,r1` copy in the `bf.s` slot); the original has `chan` in `r3`, `d` in `r4`, the copy for `d->ident` in `r1`.
- `FUN_00038b2c` (`0x38b2c`, speech service release of `SrHandle **pp`: `d = (*pp)->d` else `ret = 4`, drain `d->jobs` through `FUN_00038400(d, job)`, `GCFParse_DeInit(&d->parser)` -> 5, two `SemaDeInit` -> 6, `MutexDeInit(&d->mutex)` -> 7, free `d->buffer`, free `*pp` and null it): logic and blocks match, but the original has `pp` in `r9`, `ret` in `r10` and the first-test failure falling into a second `tst r8,r8` after `mov #4,r10`; ours puts `ret` in `r9`, `pp` in `r10` and merges the two (declaration order, the `d` test as else-if or after, and an `__asm__ ("" : "+r" (ret))` did not move it).
- `FUN_000362f4` (`0x362f4`, `sEventMgr_AppendNewDest(m, item, dest)`: `m == NULL` -> 2, `item == NULL` / `dest == NULL` send `CDispatcher_SendError2Router(m->disp, "sEventMgr_AppendNewDest(), invalid parameter \"pEvtItem\"." / "...\"pEventDestination\".")` -> 2, `calloc(strlen(dest) + 1, 1)` failing sends `... StarRec_PAL_calloc(2) failed.` -> 1, `StarRec_LL_addLast(item->list, copy)` failing sends `... StarRec_LL_addLast() failed.` -> 1, else `strcpy(copy, dest)`): the else-if chain has every call and string; the original keeps `ret` in `r13` (`item` `r11`, `dest` `r10`) with each error block ending `bra <end>; mov r13,r0` in the order of the source (the `m == NULL` block right after the first test), where ours has `ret` in `r11`, `item` in `r13` and the error blocks after the success path (`goto done`, early `return ret`, which propagates the constant, did not give it).
- `FUN_00036b4c` (`0x36b4c`, `sEventMgr_ChkRemoveEvtFromList`: `m == NULL` -> 2, `item == NULL` sends an error -> 2, `StarRec_LL_isEmpty(item->list, &empty)` failing -> 1, `empty == 1` then `StarRec_LL_deInit(&item->list)`, `StarRec_LL_remove(m->list, item)`, two `free`s): not tried beyond reading; same shape as `FUN_000362f4` (error blocks in source order, each `bra <end>` with `ret` in a register, no constant propagated into the return).
- `FUN_0000e980`, `FUN_0000c5e4`, `FUN_0000ea80`, `Tracer_GetElem` (`0x24390`), `FUN_0001c7f4`, `FUN_00038540`: only read, not matched. Parameters and loop counters in the frame (`mov.l r5,@(4,r14)`) are spills of a function that uses all six callee-saved registers; plain locals reproduce them (`ConfigMgr_GetPrefixElem`).
- `SAM_Reset` (`0x2104c`): wait/deinit the old thread, `ThreadInit`/`ThreadCreate(sSAM_ResetThread)`/`SemaWait` with a `ThreadDeInit` per failure, then a final `ret != 0` cleanup: code matches except the cleanup's `mov r8,r4` precedes the pool load in the original and follows it in ours (12 bytes of layout shift).
- `PaCo_ReleaseSamples` (`0x253ec`): guard (`p == NULL`, `pkg == p->releaseArray`, `x == NULL ? state != 0 : state == 0` ok) then `ret = 7`, `MutexWait`, add loop, `memset`, `FUN_00024bb8`, `MutexSignal`; the original's failure block is a shared `bra end; mov #2,r9` with `ret = 7` set after the guards, ours inlines the epilogue (`bra`/`mov r9,r0`) with `||` and with a positive guard.
- `FUN_0001c8ec` (`monitorSetRouterCallbackCb`, `0x1c8ec`: `s == NULL` -> 1, `msg == NULL` / `msg->type != 1` send errors -> 1, `s->state == 0` calls `GCFRouter_SetMonitorCallback(s->router, FUN_000191dc, s)`, then `FUN_0001afb0(s, msg, "monitor_error", "MONITOR_OK", 0, 0)`; the two keys are hidden `d_00043fdc` / `d_00043f08` externs): every block matches; the original has `ret` in `r9`, the service copy in `r8` (`mov r4,r8` in the `msg` test's `bf.s` slot), `type` in `r11` and `msg` in `r13`; ours puts `ret` in `r10` and the copy in `r9` (`d = s` at the top, in the `else if (d = s, ...)` test and after the tests did not move it).
- `FUN_00031648` (`0x31648`, prepend a name/value node: `pp`/`name`/`*name` guards -> 1, `calloc(1, 16)`, name and optional value `strlen + 1` callocs and `strcpy`, failures -> 5, link `n->next = *pp; *pp = n; n = NULL`, else free `n->name`, `n->value`, `n`): the else-if guards and `__asm__ ("" : "+r" (ret))` give the original's registers (`ret` `r10`, `value` `r11`); the original keeps a second `tst r10,r10` after the link block and a `bra` over the value block from the name failure, ours threads `ret == 0` and is 9 instructions shorter (`&&` of `ret != 0` and `n != NULL` gives `negc` chains).
- `FUN_0002fe70` (`ISCore_SetDefVerNum(c, name, a, b, e)`, always returns 0: `c == NULL`, `name == NULL` / `*name == 0` and `MutexWait` failures send and `return 0`, `state` not 1 or 2 sends, else `FUN_0002cc00(c, name, a, b, e)` failing sends, `MutexSignal`): the body inside `if (c != NULL)` with early `return 0` matches except the prologue, where the original copies `r5` to `r9` before `r4` to `r8` (ours `r8` first, 4 bytes of layout).
- `FUN_00030198` (`ISCore_SetNeedVerNum`, same shape as `FUN_0002fe70` with `FUN_0002ccb0` and the `sISCore_SetDefVerNum() failed.` text): same prologue copy order; `__asm__ ("" : "+r" (name))` at the top fixes the order but then tests `r9` instead of `r5` and moves the `c == NULL` target by 2 bytes.
- `FUN_000361d8` (`sEventMgr_GetEvtItem(m, name, pp)`: `m == NULL` -> 2, `name` / `pp` NULL send errors with `ret = 2` ahead of the call, `*pp = NULL`, `StarRec_LL_getFirst(m->list, &cur)` and `StarRec_LL_getNext` failing when `rc != 0 && rc != 3` (`cur = NULL`, send, 1), loop `strcmp(name, cur->name) == 0` stores `*pp = cur`): every block and the negc tests match; the original stores the failure path's `cur = NULL` through a fresh `mov #0,r1` where ours reuses the `ret` zero in `r9` (5 instructions of difference in total).
- `FUN_0002fd1c` (`ISCore_AddPostCheck(c, name, a, b)`, sibling of `ISCore_AddCheckComp`: `c == NULL` -> 1, `name == NULL` / `*name == 0` / `a == NULL` send and return 1, `MutexWait` -> 7, `state != 1` -> 7, `FUN_0003131c(&c->list, name, &elem) != 6` -> 7, `FUN_00031254(&c->list, name, a, b)` failing sets 5 ahead of the send, `MutexSignal` -> 7): every block matches; the original has `ret` in `r10` shared with the `elem = NULL` frame store and `name` in `r11`, ours `ret` `r11` and `name` `r10` (`__asm__ ("" : "+r" (ret))` and declaring `elem` first did not swap them).
- `ConfigMgr_FreeKey` (`0x10008`): draft with `const unsigned char *prefix` (gives the `extu.b`) and the `do { ... } while ((s = c->head) != NULL && ret == 0)` section loop has every block; the original has `c` in `r10`, `prefix` in `r9`, ours the two swapped, and `__asm__ ("" : "+r" (prefix))` swaps them but moves `mov r4,r10` behind the `r12` push and turns two `bt` into `bt.s`.
- `CDChannel_Init` (`0x11d5c`): every block matches (`CiRouter` fields `0`..`28`, hidden `FUN_00011b0c`/`b44`/`c20`/`c94` addresses as `@GOTOFF`); the original stores `ident` (`@24`) before `state` (`@28`) and `a14` (`@20`) in the `SSSConfigMgr_Request` call's slots, ours emits `state`, `a14`, `ident` for any source order and for a `long ident` field.
- `GCFRouter_RemoveChannel` (`0xb6e4`), `FUN_0000e7bc`, `ConfigMgr_GetValueArrayEx`, `FUN_000108c4` (jump table over the `ConfigMgr_LoadFile` result), `FUN_0001644c`, `FUN_00016c98`: read, not drafted (callees in other objects, recursion or a result switch).
- `FUN_000391d8` (`0x391d8`, `|` separated field copy by index): only the loop entry differs: the original has `bt.s fail; bf.s loop` after the null test, ours a single `bf.s`.
- `SysCallMgr_AbortSysCall` (`0x35728`): all instructions match except register naming: original `mgr` r8, `rc` r9, `ret` r11, offset r13, ours `mgr` r9, `rc` r8, `ret` r13, offset r11 (declaration order, `__asm__ ("" : "+r" (mgr))`, no `rc` reuse for the header result did not swap them).
- `FUN_0003b63c` (`0x3b63c`, `sRmss_ChStop`): matches except the first block: the original has `bsrf; mov #2,r10; bra <second block tail>; nop` (the `bra` targets the second block's own `bra end; add #8,r15`), ours has its own `bra end; add #8,r15` in the slot (`ret = 2` before the throw and `p = c->priv` in the state test were needed for the rest).
- `FUN_0002bda0` (`0x2bda0`, `sAlive_CBSendEvent(unused, ev)`: `GCFStruct_CreateEvnt`, `GCFStruct_InitListFV(&lst, "error_call_list")`, `GCFStruct_AppendFV`, `CDispatcher_SendGCFStruct2Router`, each failing through `CDispatcher_SendError2Router` and a shared free tail, always `return 0`): matches except the slot filling of the two `ev->svc` null tests: the original has `bt.s cleanup+2; mov.l @r14,r4` on the first and `bt.s cleanup+4; tst r4,r4` on the second, ours a plain `bt` on the first (goto cleanup, `||` and nested forms alike).
- `FUN_000302a8` (`0x302a8`, `ISCore_CheckNeedVerNum(core, name, kind, ver, out)`: `name`/`*name`/`out` null send `ISCore_CheckNeedVerNum(): invalid parameter.`, `MutexWait` -> 7, `*out = 3`, `FUN_000314e8(core->list, name, &elem)`, `elem->kind == kind && elem->ver >= ver` sets `*out = 1`, `!= 6` sends, `MutexSignal` -> 7): every block matches as an else-if chain with `ret = 1` ahead of it; the original has `ret` in `r9` sharing the zero with `elem` and `name` in `r10`, ours the two swapped (`ret`/`elem` declaration order and `__asm__ ("" : "+r" (ret))` did not move it).
- `FUN_0002fb78` (`0x2fb78`, `ISCore_SetCheckResult(core, name, result)`, strings `0x51e9c`-`0x5200c`): every block matches (`int ret = 0; elem = NULL; ret = 1;` ahead of the else-if chain, `__asm__ ("" : "+r" (ret));` before the redundant `ret = 1;` of the `*name == 0` and `result > 3` blocks keeps the original's slot stores, `ret == 0 && (ret = FUN_0002d078(c)) != 0` for the timer flag); the original has `ret` in `r9` and the `c + 64` base in `r10`, ours the two swapped.
- `FUN_0002eb3c`, `FUN_0002ece8` (`sISCore_CBGetErrorList` / `CBGetWarningList`: `call->messageType == 1`, `GCFStruct_CreateRespHeader`, `MutexWait`, `state != 4` sends with `code = 2`, else `FUN_0002d8b0(core, "error_list", 3, &list)` failing with `code = 7`, `FUN_0002d988(core, "error_list", list, "geterrorlist_error", code)` on success clears both, `MutexSignal`, one shared `ret = 1` tail that frees `hdr`/`list`): the nested form with `goto done` has every block; the original tests `r4` before copying it to `r8` and holds the zero shared with `hdr`/`list` in `r9` (`ret`) with `code` in `r10` separately, ours copies `r4` first and shares the zero in `r10` (`__asm__ ("" : "+r" (ret))` at either position did not change it).
- `FUN_0002d988`, `FUN_0002da90` (`sISCore_SendListFV(core, hdr, name, list, resp, code)`: guards `core`, `hdr`, `name == NULL && list == NULL`, `name != NULL && *name == 0 && list == NULL`, `resp`, `*resp == 0` -> 1, `list == NULL` builds one through `GCFStruct_InitListFV(&tmp, name)` (the `2da90` one also appends an empty list), `ret = 7` then `GCFStruct_AppendFV(hdr, lst)`, `FUN_0002ca2c(core, code, &text)`, `GCFStruct_AppendIdentFV(hdr, resp, text)`, `CDispatcher_SendGCFStruct2Router`, free `tmp` on failure): the guard else-if chain and the `InitListFV` block match; the original joins the failed `AppendFV` and the failed `ret = 7` paths through a `tst r8,r8` (`bsrf; mov #7,r8; tst r0,r0; bf.s; tst r8,r8`) where ours has `mov.l @r14,r4` in that slot (several nestings and an early `return ret` tried).
- `FUN_0003cc58` (`0x3cc58`, `sRmssSub_ChSendMsg(c, gcf)`, strings `0x57ab8`-`0x57ce8`, file string `d_000572c0` from `rmss_chsetrouter.c`): the else-if chain with `ret` after each throw has every block (`c->priv->sub`, `router == NULL` -> 2, `MsgQueue_SendMsg(sub->queue, NULL, 0)` -> 4, `MutexWait`, `state == 1` then `FUN_0003ca08(sub, sub->msg, &sub->rcvid, sub->size)` and `MsgReply`, `MutexSignal`); the original keeps `ret` in `r10` and `sub` in `r11` (it pushes `r8`, `r10`, `r11`) and its first throw block loads the call target into `r0` (`bsrf r0`), ours uses fewer callee-saved registers (an early `return 2` form did not change that).
- `EventMgr_DeRegisterEvent` (`0x36c40`, strings `0x558bc`-`0x559d0`): every block and string match (`ret = 2` ahead of the error send, `StarRec_LL_getFirst`/`getNext` with `rc == 3` -> `cur = NULL`, `rc != 0` -> 1 and send, `strcmp` loop calling `FUN_00036a08` then `FUN_00036b4c`); ours is 8 bytes short: the first `getFirst` `rc == 3` path is cross-jumped into the `getNext` `rc == 3` block (`ret = 0; cur = NULL`), the original has its own `bra end; mov.l r9,@r14` (the `cur = NULL` store uses the zero `ret`); the nested `rc != 3 { rc == 0 { loop } else { send } }` form and the `rc == 3` / `rc != 0` / loop form give the same merge.
- `PaCo_Reset` (`0x25030`): the `FUN_00024b04` guard (`out == NULL ? cb == NULL : cb != NULL`, also as a `&&` chain); ret takes `r10` where the original has `r11` and the slot stride `12` in `r8`.
- `itostr` (`0x22b2c`): `if (out == NULL || *out != NULL) ret = 0;`, an uninitialised `ret`, `*p = ...; p--;` and a `numerals` array in `.data` get everything but the scheduling of the sign ternary (the original's negative arm has the `mov.b @(r0,r5),r1` in its `bra` slot).
- `FUN_0001f39c` (`0x1f39c`, SSSMonitor message send): `pm = &sssMonitor`, `ret` before `msg` before `buf`, `size = size + 7 + f()` match all but the `bt.s` slot of the `b != 0` skip (the original has `mov r12,r5`, ours hoists `tst r13,r13`).
- `StarRec_Rmss_DeInit` (`0x3bb7c`): every block and string match (`CDM_ThrowMsg` lines 2366-2428, file `d_00055c2c`); the private fields at `0x12c`/`0x130`/`0x138`/`0x144` come out as `base + 52` on a hoisted `p + 0xfc` and `p + 0x114` with one more callee-saved register (`ret` `r11`, `pp` `r13`), the original indexes `@(r0,r9)` with `ret` `r10`, `pp` `r11`.
- `FUN_0002ca98`, `FUN_0003a17c`, `strtoi`, `CDispatcher_AddCallMsgNotification`: read, not drafted (global state lists, spilled counters, version parsing with flags, jump table over a find result).
- Eleventh pass parked drafts (ret/param register swaps unless noted): `ConfigSvc_PrefixListCb`, `ConfigSvc_KeyListCb`, `ConfigSvc_GetValueCb`, `ConfigSvc_Init`, `Monitor_GetTcpData`, `Queue_Add`, `ISCore_CheckDefVerNum`, `ISCore_GetDefVerNum` (ISCore `ret`/param register swap), `SasMsg_Event`, `GCFString_Escape`, `GCFRouter_RemoveChannel`, `PaCo_StoreSamplePackage`, `Rmss_RmClose`, `PosixQ_Open`, `SAM_StopWorkers`, `Config_StoreEntry`, `SCFService_EvalError`.
- Eleventh pass matched: `Tracer_DeleteTraceObject`, `sSAM_StopInternal`, `SSSConfigMgr_RequestEx`, ConfigSvc LoadFile and StoreFile callbacks, `sSSS_GetValueArray`.
- Patterns: a switch over `{0, 5, 9}` gives the `movt` bit test; `default:` written last restores the original block order; `7 - (rc == 9)` compiles to `subc`; a pointer field plus `GCFRouter_DeInit(&sam->router)` models an embedded router; shared strings inside a C object's span are named hidden globals, not `d_<addr>` labels.
- Twelfth pass parked drafts (compiled, one difference each):
  - FUN_00027ebc sSCFService_UnloadFileCallback (0x27ebc): sibling of DeleteFileCallback, every block and string match; the original copies s to r8 in the bf.s slot of the call == NULL test, ours at the top (18 lines; a p = s comma test adds a register).
  - FUN_0002ef80 sISCore_CBCheckTimeout (0x2ef80): blocks match; the stack zero is in r8 shared with core where ours is r1 (c = NULL local then c = core gets r8 but moves tst/bt.s order).
  - FUN_0001778c hashmap add (0x1778c): original keeps m twice (r11 and r9 copy) and spills value and rc to the frame; a p = m copy is propagated away.
  - FUN_00018c04 sMonitorSvc_ToFileCloseElem (0x18c04): every block matches (strings via monitorFile hidden global from monitorsvc_cmp.c); the fclose-failure block has ret = 1 after the pushed constants: ours reuses r9 for the pushed 1s (4 bytes shorter); ret = 1 plus an asm barrier gets the pushes right but puts mov.l @r10,r4 ahead of the add instead of the bsrf slot.
  - FUN_0003ad84 sRmss_SubDestroy (0x3ad84): every block and string match with an inlined list remove (sRmss_SubListRemove, ret = 3 in r2 and the router copy r13 = r9 in the original); ours holds the inlined ret in r10 and drops the r copy (static inline helper or inline body, 33 lines differ).
  - FUN_0003d34c StarRec_RmssSub_RmRead (0x3d34c): all blocks match (q = ocb->priv spilled to the frame, p = q in the msg test, async block after the state == 1 throw); one load differs: the original loads msg->nbytes after the p->ocb store, ours ahead of the memcpy setup (2 lines).
  - FUN_00028020 sSCFService_BuildFilePath (0x28020): every block and string match (CDC_ThrowMsg with the scfservice.c file literal, GetSvcConfig 'SCFService', Files_MakeFileName, backslash loop); ours folds the 'invalid feature value' block inline and loads *file straight into r0 where the original does mov.b/extu.b r1,r0 and keeps the feature block out of line.
  - FUN_0003a910 sRmss_ChSendMsg (0x3a910): matches except one delay slot: the first error block (pChannel) ends bra 0x3a978 / nop in the original (the jump goes to the second block's bra/add #8,r15), ours threads it to bra <end> / add #8,r15 (t = ch->priv in the test, rm = t, md = rm->msg locals give the registers).
  - FUN_0001e8c4 sMonitorSvc_CBStopLogToFile (0x1e8c4): every block, string and call match (guards as an else-if chain with ret = 1, rc != 0 { rc == 3 info, else error } else close, result strings d_00043f08/43fcc/45ba0, key d_00043fdc/4794c); only instruction placement differs: the original issues add #-8,r15 ahead of the string pool load (and mov.l r13,@(8,r14) / add r12,r10 in the prologue) in the later throw blocks (about 6 hunks).
  - SpeechApiServer_SendMsg (0x381e8): every block and call match (ctrlRack/semicolon/regfOk externs d_00055a2c/38/3c, success blocks inline with the failure after); the original spills server to the frame (mov.l r4,@(4,r14), reload before the data load, plus a nop in the pool tail) where ours keeps it in r4 (2 hunks).
- Twelfth pass matched: `monitorsvc` GCFGetStrValue, `sRmss_Detach`, `StarRec_RmssSub_RmUnblock`, `StarRec_RmssSub_DeInit`, `sSCFService_DeleteFile`, `sGCFChannel_SendMsg2Router`.
- Twelfth pass patterns: a `q = p` copy inside a test reproduces the original's bf.s-slot copy; `path = NULL` after a free keeps the zero register shared; a string shared by several C objects goes in as one array in memory order (`monitorFile` in `monitorsvc_cmp.c`, hidden global); `extern const char k[] __asm__ ("d_<addr>") __attribute__ ((visibility ("hidden")))` for strings outside any C span; a `sed /^object x/i` insert also matches longer names with the same prefix (check for a duplicate link line).
- Read, not drafted: `GCFChannel_SendCtrlRegs` / `SendCtrlRegf` / `SendCtrlRack` (`0x1d520`, `0x1d7ac`) and the smaller entries `FUN_000289a0`, `FUN_00048764`, `FUN_0002c9f0`, `FUN_0004dc0c`, `FUN_0003ef80`, `FUN_0004ceb4`, `FUN_0001c9fc`.
- Thirteenth pass parked drafts (compiled):
  - FUN_00019a40 (0x19a40, drain list under mutex with `StarRec_LL_isEmpty`/`getFirst`/`remove`, frees item `+12`/`+8` fields): every block matches; the free call's pool load takes `r0` where the original has `r1` (3 sites).
  - FUN_00038764 (0x38764, `EVNT SAC NAME=` text builder pushing a 12-byte item through `FUN_000384e4`, failure through `rif->sendInfo`): every block and string match; the final `r4` reload sits ahead of the item field stores in ours, in the `bsrf` slot in the original.
  - FUN_000303e4 (0x303e4, `ISCore_CheckDefVerNum` with `unsigned char` major/minor, `sNameListC_Find` then version-chain walk): every block and string match; `ret`/`name` registers swapped (ours `r10`/`r9`, original `r9`/`r10`) and the `ret = 1` leaves the `bt.s` slot.
  - FUN_0003af94 (0x3af94, `sRmss_RmClose`: `iofunc_attr_lock`, `iofunc_ocb_detach`, `attr_unlock`, `FUN_0003ad84(attr, &ocb)`): every block, string and line number match; the original tests `ocb->attr` in `r4` and copies to `r8` after, ours loads straight into `r8`.
- Thirteenth pass matched: `sSCFService_EvaluateSCFError`, `sMonitorSvc_CBStart`.
  - FUN_00034fc4 (0x34fc4, sSysCallMgr_ProcessThread: sema wait loop over groups of 20-byte slots, countdown at +16 signals sema at +8; 368 bytes): draft has every block and string; original keeps done/pending/group index in the frame (16-byte frame) and mgr in r9, ours 17 diff blocks from the prologue.
  - FUN_00030998 (0x30998, ISCore_GetDefVerNum(core, name, a, b, c) copying three version bytes): every block and string match; same ret/name register swap as FUN_000303e4 (ours ret r10 name r9, original ret r9 name r10).
  - PaCo_DeInit (0x24d94, 408 bytes): draft has the slot drain loop, cb/out hand-off and free chain; original loads paco into r9 and tests out first with the cb test nested per arm (bt.s/bf at 0x24dca), ours keeps paco in r8 and merges the two arms; 15+ diff blocks.
  - FUN_0000e428 (0xe428, config add of name/key/value: sKeyList_Find FUN_0000df90, sChain_Append FUN_0000e320, sPrefixList_Find FUN_0000e050, dynstring_deInit swap or sChain4_Append FUN_0000e3a0; 456 bytes): else-if chain draft has every block; original spills value (r7) to the frame and keeps cfg in r10, name in r8, ours keeps value in r13/key in r11 (prologue register order differs).
  - GCFString_Unescape (0x229a8, 480 bytes, escape decoder with 24-byte buffer flushed every >20 bytes through dynstring_append, escapes n t r v a b f quote backslash and x hex pair): switch draft has every escape; original keeps four callee-saved registers with the write pointer in r6, ours five and the pointer in r8.
  - FUN_0001c9f0 (0x1c9f0, monitorStopCb: type check, mode==0 reply OK, resp pending reply ERROR, CreateRespHeader, sSSSMonitor_Dispatch(0, "STOP", ...), mode = 0, reply OK; 392 bytes): else-if draft has every block and string (shared strings as hidden externs); original hoists "MONITOR_OK" into r13 once and copies s to r9 in the msg test bf.s slot, ours loads the string at each use and copies s at the top.
- Thirteenth pass matched (continued): `sMQueue_Close`, `GCFChannel_SendCtrlRegf`, `GCFChannel_SendCtrlRack`. A string used by several C objects whose first user sits in the middle of its span (`gcfchannel_tools.c` file literal, `";"`) is a named hidden global between `static const char[] aligned(4)` arrays of that object, in memory order; the other objects declare it `extern`. A single-unit diff must mask only pc-relative pool loads: a wrong field offset (`mov.l @(60,r8)` against `@(56,r8)`) passes a diff that masks every `mov.l`.
  - FUN_00009b08 (0x9b08, `sRouterCtrl_ShutMsgReceived(o, chan, msg, res)`: guards send `ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): ...` through `FUN_0000982c`, `"*"` broadcasts through `FUN_00009504` and resets the table with `FUN_0000c7a4`, else `FUN_0000c1d8` lookup, `FUN_0000c230` removal, `FUN_00009310` notify): else-if chain has every block and string; the original keeps `ret` in `r9` and `chan` in the frame, ours keeps `msg` in the frame and `ret` in `r10` (shared zero).
  - FUN_00039cd8, FUN_00037818, FUN_000162d8 (0x39cd8 queue request-connection close, 0x37818 speech server thread, 0x162d8 monitor start): read, not drafted.
- `CDispatcher_AddRoutingAddr` (`0x14b30`, 227/228 insns, 26 diff blocks): clean draft (else-if chain, `ret` single return, `rackTerm` for `";"`) has every block and string; the original keeps `ret` and `name` in frame slots and loads `ret` into `r0` after storing `mov #2,r1`, ours folds the `ret = 2` returns to `mov #2,r0`.
- `Tracer_GetCurrTraceObject` (`0x23ca8`, 202/202 insns, 26 diff blocks): clean draft (`TraceObj` search as `Tracer_GetTraceObject`, `kMax*` strings shared with `tracer_save.c`, one `ret`, `value > n->f24`) has every block; `ret` takes `r10` where the original has `r11` (zeroing of the outputs is shared the same way) and the loop tests `n != NULL && found != 1` give a different `negc` order (`found != 1 && n != NULL` was worse).
- `Tracer_GetElemsOfTraceObject` (`0x2488c`, 245/254 insns, 29 diff blocks): clean draft (`GeNode` search, `kMax*` strings, key walk with `"ID_"` and `ConfigMgr_GetValueStringElem`, unwind of the element array on failure) compiles with every block, but the original keeps its out-pointer and `&len`/`&key` temporaries in a 36-byte frame with `elems` in `r13`, ours uses 32 bytes and a different prologue order.
- `FUN_000098d4` (`0x98d4`, strings and calls `sRouter_SendCallback`, `sGCFRouterCtrl_CtrlRackMsgReceived`, `sRouter_AllocBuf`): ours/original 220/225 insns, 43 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0000db70` (`0xdb70`, strings and calls `dynstring_init`, `dynstring_deInit`, `dynstring_append`): ours/original 340/330 insns, 69 diff blocks; Ghidra-shaped draft compiles, ours is 10 insns long (extra copies and temporaries).
- `ConfigMgr_LoadStringArray` (`0xeb78`, strings and calls `StarRec_PAL_MutexWait`, `sL3_Free`, `StarRec_PAL_MutexSignal`): ours/original 279/281 insns, 60 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `ConfigMgr_StoreFile` (`0xf0f0`, strings and calls `StarRec_PAL_MutexWait`, `sConfigMgr_DeleteKey`, `StarRec_IoFileInit`): ours/original 746/724 insns, 155 diff blocks; Ghidra-shaped draft compiles, ours is 22 insns long (extra copies and temporaries).
- `ConfigMgr_SetValueString` (`0xf938`, strings and calls `StarRec_PAL_MutexWait`, `sKeyList_Find`, `sChain_Append`): ours/original 262/261 insns, 59 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00010be8` (`0x10be8`, strings and calls `CDispatcher_SendError2Router`, `ConfigSvc_GetValueString_Callback`, `GCFStruct_GetString`): ours/original 221/215 insns, 46 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00010f90` (`0x10f90`, strings and calls `CDispatcher_SendError2Router`, `ConfigSvc_GetPrefixList_Callback`, `dynstring_init`): ours/original 266/262 insns, 53 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0001123c` (`0x1123c`, strings and calls `CDispatcher_SendError2Router`, `ConfigSvc_GetKeyList_Callback`, `GCFStruct_GetString`): ours/original 286/284 insns, 61 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00012314` (`0x12314`, strings and calls `ConfigMgr_GetValueIntegerElemDef`, `CDChannel_SendError2Router`, `sCDispatcher_CreateSvcComp`): ours/original 216/220 insns, 37 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00012868` (`0x12868`, strings and calls `CDChannel_SendError2Router`, `sCDispatcher_DeInitServices`, `svcCompDeInit`): ours/original 290/287 insns, 44 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00012b20` (`0x12b20`, strings and calls `CDC_ThrowMsg`, `sCDispatcher_SendCtrlRegs`, `ConfigMgr_GetValueStringDef`): ours/original 1603/1567 insns, 142 diff blocks; Ghidra-shaped draft compiles, ours is 36 insns long (extra copies and temporaries).
- `CDispatcher_Init` (`0x139cc`, strings and calls `SSSConfigMgr_Request`, `ConfigMgr_GetValueIntegerElemDef`, `ConfigMgr_GetValueStringElem`): ours/original 285/283 insns, 51 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `CDispatcher_DispatchMsg` (`0x13c84`, strings and calls `CDChannel_SendError2Router`, `sCDispatcher_CallCtrlCb`, `sCDispatcher_ReceivedCtrlMsg`): ours/original 667/571 insns, 78 diff blocks; Ghidra-shaped draft compiles, ours is 96 insns long (extra copies and temporaries).
- `CDispatcher_RemoveRoutingAddr` (`0x14d88`, strings and calls `CDChannel_SendError2Router`, `CDChannel_SendMsg2Router`): ours/original 220/209 insns, 39 diff blocks; Ghidra-shaped draft compiles, ours is 11 insns long (extra copies and temporaries).
- `CDispatcher_GetSvcCompHandle` (`0x14fb4`, strings and calls `strtoi`, `CDChannel_SendError2Router`): ours/original 200/200 insns, 38 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00016584` (`0x16584`, strings and calls `memset`, `MsgQueue_SendMsg`, `StarRec_PAL_ThreadWait`): ours/original 186/184 insns, 40 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00016720` (`0x16720`, strings and calls `MsgQueue_ReceiveMsg`, `GCFParse_ParseHeader`, `switch`): ours/original 298/298 insns, 41 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_000169a0` (`0x169a0`, strings and calls `GCFDecollator_Init`, `StarRec_PAL_ThreadCreate`, `StarRec_PAL_printf`): ours/original 228/222 insns, 51 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00018da8` (`0x18da8`, strings and calls `CDispatcher_SendError2Router`, `receiveThread`, `StarRec_PAL_calloc`): ours/original 529/487 insns, 58 diff blocks; Ghidra-shaped draft compiles, ours is 42 insns long (extra copies and temporaries).
- `FUN_00019240` (`0x19240`, strings and calls `memset`, `StarRec_PAL_FdSetInit`, `StarRec_PAL_getErrNo`): ours/original 329/321 insns, 56 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_000194d8` (`0x194d8`, strings and calls `CDispatcher_SendError2Router`, `monitorSvcOpenLogFile`, `gcf_strcpy`): ours/original 474/466 insns, 78 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `monitorSvcDeInit` (`0x19b70`, strings and calls `GCFRouter_SetMonitorCallback`, `sMonitorSvc_SetComStatus`, `StarRec_PAL_fclose`): ours/original 582/577 insns, 95 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `monitorSvcInit` (`0x1a058`, strings and calls `sSSSMonitor_GetHandle`, `CDispatcher_SendError2Router`, `SSSMonitor_GetMonitorHandle`): ours/original 1956/1851 insns, 268 diff blocks; Ghidra-shaped draft compiles, ours is 105 insns long (extra copies and temporaries).
- `FUN_0001b108` (`0x1b108`, strings and calls `CDispatcher_SendError2Router`, `monitorSetMsgEventCb`, `GCFStruct_GetIdentifier`): ours/original 1391/1332 insns, 137 diff blocks; Ghidra-shaped draft compiles, ours is 59 insns long (extra copies and temporaries).
- `FUN_0001bc00` (`0x1bc00`, strings and calls `memset`, `CDispatcher_SendError2Router`, `monitorGetConfigCb`): ours/original 377/377 insns, 50 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0001bfac` (`0x1bfac`, strings and calls `CDispatcher_SendError2Router`, `monitorSetConfigCb`, `GCFStruct_GetIdentifier`): ours/original 1028/1025 insns, 131 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0001cd04` (`0x1cd04`, strings and calls `GCFRouter_SetMonitorCallback`, `CDispatcher_SendError2Router`, `sendThread`): ours/original 2435/2339 insns, 226 diff blocks; Ghidra-shaped draft compiles, ours is 96 insns long (extra copies and temporaries).
- `FUN_0001dfb8` (`0x1dfb8`, strings and calls `CDispatcher_SendError2Router`, `monitorReInitCb`, `sMonitorSvc_SetComStatus`): ours/original 222/211 insns, 49 diff blocks; Ghidra-shaped draft compiles, ours is 11 insns long (extra copies and temporaries).
- `FUN_0001e1c0` (`0x1e1c0`, strings and calls `CDC_ThrowMsg`, `sMonitorSvc_CBStartLogToFile`, `GCFStruct_CreateRespHeader`): ours/original 808/889 insns, 100 diff blocks; Ghidra-shaped draft compiles, ours is 81 insns short (loop and inlined-helper shapes differ).
- `FUN_0001ebe4` (`0x1ebe4`, strings and calls `CDC_ThrowMsg`, `sMonitorSvc_CBDeleteLogToFile`, `GCFStruct_CreateRespHeader`): ours/original 391/385 insns, 51 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0001f4dc` (`0x1f4dc`, strings and calls `memset`, `MsgQueue_GetStatus`, `StarRec_PAL_sprintf`): ours/original 320/318 insns, 71 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `SSSMonitor_Init` (`0x1fa5c`, strings and calls `SSSConfigMgr_Request`, `ConfigMgr_Init`, `StarRec_PAL_MutexInit`): ours/original 420/412 insns, 87 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00020380` (`0x20380`, strings and calls `ConfigMgr_GetNumValueElems`, `memset`, `dynstring_init`): ours/original 1255/1235 insns, 152 diff blocks; Ghidra-shaped draft compiles, ours is 20 insns long (extra copies and temporaries).
- `FUN_00021398` (`0x21398`, strings and calls `ConfigMgr_Init`, `ConfigMgr_DeInit`): ours/original 199/206 insns, 29 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `StarRec_UCS2vsnprintf` (`0x21e9c`, strings and calls `StarRec_UCS2strlen`): ours/original 532/613 insns, 50 diff blocks; Ghidra-shaped draft compiles, ours is 81 insns short (loop and inlined-helper shapes differ).
- `StarRec_utf8vsnprintf` (`0x2236c`, strings and calls libc only): ours/original 530/601 insns, 55 diff blocks; Ghidra-shaped draft compiles, ours is 71 insns short (loop and inlined-helper shapes differ).
- `Tracer_Init` (`0x232c0`, strings and calls `ConfigMgr_Init`, `ConfigMgr_DeInit`, `dynstring_init`): ours/original 563/564 insns, 118 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `Tracer_AddTraceObject` (`0x23730`, strings and calls `ConfigMgr_SetValueIntegerList`): ours/original 204/214 insns, 39 diff blocks; Ghidra-shaped draft compiles, ours is 10 insns short (loop and inlined-helper shapes differ).
- `Tracer_SetTraceObject` (`0x23928`, strings and calls `ConfigMgr_GetKeyElem`, `ConfigMgr_GetValueIntegerElem`, `ConfigMgr_SetValueIntegerList`): ours/original 299/306 insns, 54 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `Tracer_DeleteElemsOfTraceObject` (`0x23f84`, strings and calls `ConfigMgr_GetKeyElem`, `ConfigMgr_GetValueIntegerElem`, `ConfigMgr_DeleteKey`): ours/original 161/188 insns, 15 diff blocks; Ghidra-shaped draft compiles, ours is 27 insns short (loop and inlined-helper shapes differ).
- `Tracer_AddElem` (`0x24138`, strings and calls `sHash_Name16`, `sNameFmt_Set`, `ConfigMgr_GetValueIntegerElem`): ours/original 266/272 insns, 40 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `Tracer_DeleteElem` (`0x244c0`, strings and calls `sHash_Name16`, `sNameFmt_Set`, `ConfigMgr_GetValueIntegerElem`): ours/original 192/198 insns, 40 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `SCFService_Init` (`0x25550`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_CheckDefValues`, `ConfigMgr_GetValueIntegerElemDef`): ours/original 246/251 insns, 39 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00025a0c` (`0x25a0c`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetColumnNamesCallback`, `GCFStruct_InitListFV`): ours/original 258/257 insns, 48 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00025cbc` (`0x25cbc`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetHeaderInfoCallback`, `StarRec_LL_init`): ours/original 727/735 insns, 116 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00026330` (`0x26330`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetColumnDefinitionCallback`, `GCFStruct_InitFV`): ours/original 325/316 insns, 68 diff blocks; Ghidra-shaped draft compiles, ours is 9 insns long (extra copies and temporaries).
- `FUN_00026710` (`0x26710`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetKeyNamesCallback`, `GCFStruct_InitListFV`): ours/original 258/257 insns, 48 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_000269c0` (`0x269c0`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetKeyInfoCallback`, `GCFStruct_InitFV`): ours/original 254/245 insns, 53 diff blocks; Ghidra-shaped draft compiles, ours is 9 insns long (extra copies and temporaries).
- `FUN_00026ce4` (`0x26ce4`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetSeparatorCallback`, `GCFStruct_InitFV`): ours/original 221/218 insns, 40 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00026fc0` (`0x26fc0`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetDataCallback`, `GCFStruct_InitListFV`): ours/original 553/561 insns, 74 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_000274dc` (`0x274dc`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_SearchDataCallback`, `GCFStruct_InitFV`): ours/original 359/338 insns, 89 diff blocks; Ghidra-shaped draft compiles, ours is 21 insns long (extra copies and temporaries).


- `FUN_000198f0` (`0x198f0`, `monitorSvcGetTcpData(dec, s)`: `ReadGCFMsg` loop with `len`/`buf` frame locals,
  `RequestRouterMsgBuffer`, a second `ReadGCFMsg`, `SendRouterMsgBuffer(d, &buf, 256)` with an error counter at
  `d_00059c48` capped at 9, `ReleaseRouterMsgBuffer(d, &buf)`, `do ... while (ret == 0)`): every block and string match
  except the prologue. The original stores `len` from `ret`'s zero (`r8`) and `buf` from a second zero in `r9`, which
  becomes `s` after the guard (`mov r5,r9` in the loop entry); ours shares one zero for both and copies `s` in the
  prologue, and crossjumping then merges the loop test with the guard. `int ret = 0; len = ret;`, declaration orders,
  `ret = len` and `(void *)len` forms and a `while (ret == 0)` loop all keep one shared zero or give `r1`/`r8`.

## Fourteenth pass (high)

Matched: `sEventMgr_NewEvtItem` (`FUN_000363e0`, 0x363e0), `SysCallMgr_DeInit` (0x34930).

Parked drafts (instruction count ours/original, main difference):

- `SysCallMgr_RecvResp` (0x34e28): 161/164; original keeps mgr/resp/ret in r9/r10/r11 with the slot in r8 and separate epilogue paths, ours mgr r8, ret r10.
- `SysCallMgr_Init` (0x34b20): 358/363; original spills both the `a4` and `startId` arguments to the frame and shares a zero register for the slot-init stores.
- `ISSpm_Init` (0x33068), `ISPrompter_Init` (0x33958), `ISRecognizer_Init` (0x34668): 202/203; original keeps `out` spilled to the frame and `ret` in r10, ours ret in r11/r13.
- `FUN_00032da8` (0x32da8, `sISSpm_CbGetVersionInfo`), `FUN_00033698` (0x33698, prompter `CbCheckOtd`), `FUN_000343a8` (0x343a8, recognizer `CbCheckDsr`, its NeedVerStr text says `sISSpm_CbGetVersionInfo`), `FUN_000324e4` (0x324e4, `sISGcfGdm_CbGetDlgVerInfo`), `FUN_00031c90` (0x31c90, `sISCommon_CbCommon`, decrements the pending count): 256/256 (259/259), 9 diff blocks; original stores `r4` to r8 after the r14 push and keeps `pair` in r1 with `pair->text` loaded first, ours reloads through r2 (a `pair` local, `cur->val` spelled out, `(pair = cur->val) != NULL` in the test and `t = pair->text` / `hv = pair->head->val` comma forms all leave the same 9 blocks: ours loads `pair->head` first and `pair->text` in the `bsrf` slot).
- `FUN_00032260` (0x32260, ISGcfGdm GDD name request): 178/171; original holds `ret` in r9 and builds the `GCFStruct_AppendStringFV` call differently.
- `FUN_0003c7f8` (0x3c7f8, `sRmssSub_ChStop`): 204/214; original keeps sub in r9, ret r11, rc r10 and an extra r13, spills the `CDM_ThrowMsg` first argument.
- `FUN_0003ab44` (0x3ab44, `sRmss_RmDispatchThread`): 262/259; original keeps the pulse type as an unsigned short in r8 across the errno/strerror calls and one fewer callee-saved register.

Read, not drafted (Ghidra output garbles argument lists or digit loops): `FUN_00037980` (0x37980), `FUN_00032abc` (0x32abc).

Patterns: a shared zero between `ret` and a loop index is `i = ret;` with the guard written `if (i < count)` (`cmp/hs count,ret`), not `count != 0` (`SysCallMgr_DeInit`); a test of `*pp` followed by `m = *pp` in the else block copies the load into the callee-saved register after the test.

## Fifteenth pass (mid)

- `sSCFService_GetLineCountCallback` (`0x278dc`): ours/original 210/210 insns, 4 diff blocks; hand draft, only the stack-local zero stores come out as `@(4)` before the `status` pool add where the original issues `@(0)`, add, `@(4)`; `d = s` in the `call == NULL` test and `__asm__ ("" : "+r" (ret));` at the top give the original's `r8`/`r9`.
- `sSCFService_Free` (`0x27cc8`, frees six strings, two item lists and an array of arrays): ours/original 198/199 insns, 48 diff blocks; hand draft, the original zeroes the locals through `r0` and keeps a separate `r10` zero for `a = NULL`, ours shares one register (frame 28 vs 24), `bsrf` slots of the frees unfilled. Eighteenth pass: no source form found that splits the zero into two pseudos (declaration-time initialisers against assignments inside the `if` both share one).
- `FUN_000282b8` (`0x282b8`, `sSCFService_CreateTEFFileCallback`): ours/original 972/1020 insns, 121 diff blocks; Ghidra-shaped draft, 48 insns short, bVar/goto flag chains replace the original's nested else-if error blocks.
- `FUN_00028ae4` (`0x28ae4`, `sSCFService_LoadFileCallback`): ours/original 2416/2339 insns, 202 diff blocks; Ghidra-shaped draft, 77 insns long (30 gotos and copied cleanup tails).
- `FUN_00029d6c` (`0x29d6c`, `sSCFService_AddDataLineCallback`): ours/original 616/612 insns, 62 diff blocks; Ghidra-shaped draft, callee-saved register assignment and delay-slot fills differ.
- `FUN_0002a264` (`0x2a264`, `sSCFService_StoreFileCallback`): ours/original 1354/1293 insns, 115 diff blocks; Ghidra-shaped draft, 61 insns long (26 gotos, duplicated cleanup tails).
- `FUN_0002b2b0` (`0x2b2b0`, `sSCFService_GetPhonemeTagCallback`): ours/original 1160/1132 insns, 114 diff blocks; Ghidra-shaped draft, 28 insns long (extra copies and goto tails).
- `sAlive_CBSetEvent` (`0x2c0b4`): ours/original 522/401 insns, 60 diff blocks; Ghidra-shaped draft, 121 insns long: the event-list insert/replace helper expands where the original calls it, `s = *p` kept in `r9` against `r8`.
- `Alive_Init` (`0x2c778`): ours/original 227/222 insns, 53 diff blocks; hand draft with the inlined `sAlive_RegisterCallbacks` as an `||` chain, the original spills `ppCompHandle` to the frame (`mov.l r4,@(4,r14)`) and keeps `rc` in `r13`, ours keeps it in `r13` and `disp`/`cfg` in `r8`/`r9` swapped. Eighteenth pass: `AliveIn **volatile pp = pp0;` or `__asm__ ("" : "+m" (pp))` spills it (228 insns, 36 blocks) but into slot `@0` with `s` at `@4`, the firmware has `pp@4`, `s@0` and pushes `r13`; `(void)&pp` folds away.
- `FUN_0002d27c` (`0x2d27c`, ISCore thread loop: `GCFParse_Parse`, `sCheckList_AddElem`, `sIntegrity_Send`): ours/original 446/456 insns, 53 diff blocks; Ghidra-shaped draft, `negc`/`and #1` flag tests replace the original's `tst`/`bt` branches, `r10`/`r11` swapped.
- `sISCore_AbortThread` (`0x2d62c`): ours/original 273/257 insns, 44 diff blocks; Ghidra-shaped draft, frame 16 vs 8 and bVar flag chains (`bVar5 & bVar6`) where the original branches on `ret`.
- `ISCore_SetDefVerStr` (`0x2dc10`): ours/original 232/241 insns, 51 diff blocks; hand draft with the inlined `sISCore_SetDefVerStr`, the original keeps the inlined result in frame slot `@(12)` (frame 16 vs 12) and `s` in `r9`. Eighteenth pass: `volatile int rc` plus `DvNode *node` inside the `case 3` block gives frame 16 and 242 insns, but slots land `rc@4 node@8 pmin@12` against `node@4 pmin@8 rc@12`, `name`/`ver` take `r11`/`r10` against `r10`/`r11`, and the pinned `cc` (`r9`) brings back `r2` call targets in the guard arms. The `sISCore_ParseVerStr` label in the draft is `FUN_0002ca98` (the draft said `FUN_0001ca98`).
- `sISCore_CBCheck` (`0x2de60`): ours/original 688/694 insns, 116 diff blocks; Ghidra-shaped draft, callee-saved register assignment and delay-slot fills differ.
- `sISCore_CBGetCheckList` (`0x2e51c`): ours/original 262/263 insns, 53 diff blocks; Ghidra-shaped draft, `r10`/`r11` swapped and the original's error-first else-if blocks are laid out as the goto-ed success path.
- `sISCore_CBGetVersionList` (`0x2e7b0`): ours/original 374/369 insns, 75 diff blocks; Ghidra-shaped draft, frame 28 vs 44 and `movt`/`or` where the original has `negc` state tests.
- `ISCore_Init` (`0x2f0bc`): ours/original 577/589 insns, 71 diff blocks; Ghidra-shaped draft, 12 insns short (inlined helper calls without arguments in the decompile).
- `ISCore_DeInit` (`0x2f578`): ours/original 295/298 insns, 51 diff blocks; Ghidra-shaped draft, frame 8 vs 4 and `s = *pp` held in `r9` against `r8`.
- `ISCore_SetNeedVerStr` (`0x2ff80`): ours/original 216/217 insns, 48 diff blocks; hand draft, block order matches (`switch` on the parse result with `default` last), the original re-tests `ver != NULL` inside the inlined helper (`tst r11,r11`) and `mov r4,r8` sits after the saves. Seventeenth pass: the remaining differences are the epilogue copies GCC puts into the first error arms where the original branches to one shared epilogue (`bra`), not only the `ver` re-test.

## Sixteenth pass A

- `FUN_00030b28` (`0x30b28`, `ISCore_GetDefVerStr`): ours/original 247/248 insns, 47 diff blocks; hand-built draft, `name` in `r10` against `r11` and ours repeats the `mov #7`/`bra` error tails the original shares (its `mov #1,r9` sits in the `bra` slots). Seventeenth pass: error-first nesting (`if (ret != 0) {err} else {...}`) for every step gives 246 insns: GCC then moves the error arms to the tail with fall-through where the original has `bra end` after each, and duplicates the epilogue into the first arms.
- `FUN_0003197c` (`0x3197c`, `ISCommon_Load`): ours/original 299/307 insns, 66 diff blocks; hand draft with `ret` forced into the frame via `__asm__ ("" : "+m" (ret))`, the original also spills the inlined helper's `c`/`name` copies (`@(20)`/`@(24)`, frame 28 vs 24) where ours keeps `c` in `r13`, and zeroes the locals through `r2` loaded from `ret`.
- `FUN_00033ed4` (`0x33ed4`, `sISRecognizer_CheckComp`): ours/original 401/498 insns (the tool counts the function's mid-body literal pool, about 410 real), 101 diff blocks; hand draft, `rc = r & ~-(r == 6)` is `cmp/eq`, `subc`, `not`, `and` in the original and folds to `cmp/eq` plus branches in ours, `s`/`name` in `r10`/`r13` against `r9`/`r8`.
- `SysCallMgr_Send` (`0x35318`): ours/original 453/453 insns, 73 diff blocks; hand draft from the decompile, the original keeps `ret` in `r13` while ours spills it to a frame slot behind `text[256]` (`mov.l r1,@(r0,r14)`), `id` in `r8` in ours. Seventeenth pass: `register int ret __asm__("r13")` drops the function to 412 insns (the pinned register is treated as live across the calls and the compare folds change); not a way to keep `ret` out of the frame.
- `EventMgr_Send` (`0x366e8`): ours/original 368/375 insns, 56 diff blocks; hand draft, the large-frame slot offsets reach through `r8` in the original and `r9`/`r13` in ours, and ours adds a `bra`/`nop` pair plus a duplicated `getNext` failure tail.
- `SpeechApiServer_Init` (`0x37c44`): ours/original 391/400 insns, 77 diff blocks; hand draft with the object split into header plus `SrvD data`, the original holds `d` in `r9`, spills `out` to `@(16,r14)` and returns the zero register (`mov r11,r0`), ours holds `d` in `r10`, `out` in `r13` and ends `mov #0,r0`.
- `FUN_000388cc` (`0x388cc`, speech server read loop): ours/original 260/260 insns, 38 diff blocks; hand draft with `self` as first argument of the reader/router calls, the original loads `s->d` into `r4` and copies it to `r9` after the NULL chain (zero stores via `r9`), ours loads it straight into `r8` and zeroes via `r1`. Seventeenth pass: `t = s->d` tested, then `(d = t, t->reader == NULL)` puts `mov r4,rN` in the test's `bt.s` slot as in the original (261 insns, 43 blocks); `d` still gets `r8` and the zero stores `r1`, and `int zero = 0` with an `__asm__ ("" : "+r" (zero))` barrier does not move the zero into a register.
- `FUN_0003958c` (`0x3958c`, `sPosixQ_Setup(p, key, mode)`; Ghidra dropped `key`): ours/original 352/359 insns, 70 diff blocks; hand draft, the original keeps `err` in frame slot `@(16,r14)` (frame 20, reloaded into `r10` at the return) and preloads `ret = 4` in `r10`, ours keeps `err` in `r13` with frame 24. Eighteenth pass: `__asm__ ("" : "+m" (err));` after `err = 0` forces the slot (358 insns, 68 blocks, frame 24, `err` stored via `movt`), `volatile int err` gives 352 insns and 55 blocks; `ret` still sits in `r11` against `r10`.
- `FUN_0003a3c0` (`0x3a3c0`, `sMq_Fn8`): ours/original 317/322 insns, 37 diff blocks; hand draft, the original keeps `ret` at `@(12,r14)` and the `out` copy in the frame (frame 24 vs 20), ours holds `ret` at `@(8,r14)` and the time stamp in a register.
- `FUN_0003b11c` (`0x3b11c`, `sRmss_RmOpen` with `SubCreate`/`SubListAdd` inlined): ours/original 396/397 insns, 48 diff blocks; hand draft, the original reloads `&h->cdm` from `@(12,r14)` before every `CDM_ThrowMsg` and returns through `r8` (frame 20), ours keeps it in `r13` (frame 16). Seventeenth pass: a single `int ret = 0` (`r8`, shared with the `sub = NULL` store) used for every early failure (`else if` chain, one `return ret`) matches the return register and the frame slots `sub@0 ctp@4 msg@8`; `psub = &sub;` assigned after the argument tests, `hh = h` for the inlined `SubCreate` and a `la` local for `SubListAdd` come close (63 diff blocks, 399 insns), but `cdm` lands in slot 16 and `psub` in 12 against 12/16 in the original, and `s`/`la` take `r10`/`r8` against `r8`/`r10`.
- `FUN_00037980` (`0x37980`, speech server accept thread): ours/original 168/176 insns, 38 diff blocks; hand draft from the asm, the original keeps one zero in `r13` for `conn`, the return value and the loop flag, ours materialises `mov #0,r1`/`mov #0,r0` at each use, and the `AddChannel` rollback tail is laid out after the `release` call in ours. Eighteenth pass: also `tab[2]` is `@(8)` in ours against `@(4)` in the original and the original calls `release` through `jsr @r0`; the draft's structures need rework before shape changes pay off.
- `FUN_00032abc` (`0x32abc`, `sISSpm_CheckComp`): ours/original 214/214 insns, 35 diff blocks; hand draft sibling of `sISRecognizer_CheckComp`. Eighteenth pass: else-if guard chain (`s == NULL`, `name == NULL`, `*name == 0`, each `ret = 1`), the `ok` flag replaced by `rc != 0` and `name` pinned to `r10` (`register const char *name __asm__("r10") = nm`) with `rc` pinned to `r9` bring the entry to the original's registers (`ret` `r11`); still open: the `Clear` failure arm is one shared `mov #7,r11` in ours against `bra end; mov #7,r11` in the original, and `h = s` sits in `r13` in the original but in a frame slot (`@(12)`) in ours.

## Sixteenth pass B

- `FUN_0003b7a8` (`0x3b7a8`, `sRmss_ChRun` with `sRmss_Attach` inlined): ours/original 430/447 insns, 70 diff blocks, frame 24 vs 28; the original keeps `p`, `rc`, `p + 0xf0` and `p + 0x60` in frame slots, ours holds them in registers.
- `FUN_0003bd2c` (`0x3bd2c`, `StarRec_Rmss_Init` with the three `sRmss_ConfigGet*` helpers inlined): ours/original 796/827 insns, 112 diff blocks; the original keeps `params` in `r9`, `p` in `r11` and hoists `p + 0xfc` into `r8` for the `+0x34..+0x44` stores, ours swaps `r9`/`r11` and is 31 insns short.
- `FUN_0003d070` (`0x3d070`, `StarRec_RmssSub_Init`): ours/original 343/355 insns, 19 diff blocks; the three guard failures end `bra join; mov #1,r10` in the original (`ret` in `r10`, shared `add #8,r15` join), ours puts `add #8,r15` in the `bra` slot and sets `ret` at the join.
- `FUN_0003d5c8` (`0x3d5c8`, `sRmssSub_RmWrite`): ours/original 367/377 insns, 64 diff blocks; every else-if block present, the original has `ret` `r9`, `ctx` `r10`, `io` `r8`, `ocb` `r13`, `p` `r11`, ours `ret` `r10`, `ctx` `r11`, `p` `r9`.
- `FUN_0003d8e4` (`0x3d8e4`, `sRmssSub_RmDevCtl` with `sRmssSub_MsgLen` inlined): ours/original 367/377 insns, 67 diff blocks; the original spills `ctx`, `ret` and `len` to the frame (frame 12 vs 4), ours keeps them in registers.
- `FUN_000393c8` (`0x393c8`, version split `(a, b, out, major, minor, mode)` over `FUN_000391d8` fields): ours/original 196/198 insns, 27 diff blocks; every block present (`b != NULL` arm first, right-nested `ret = 4` ahead of the `v1`/`v0` tests), the original loads `r6 = r14` ahead of the field call and puts `mov #4,r8` in the `v1` test slot, ours hoists it, and its `mode == 2` store pair is laid out the other way round.
- `FUN_00039e60` (`0x39e60`, queue block send: 11-byte length header, `PosixQueuesSend` per chunk): ours/original 239/265 insns, 17 diff blocks; the state sits in a local struct in the frame (`o`, `data`, `len`, `written`, `ret`, `p` at `r14+12`), the original reloads it more often and keeps the digit loop in `r13`/`r7`, ours `n` in `r3`/`r13`.
- `FUN_00038dc4` (`0x38dc4`, `sSasSub_Init`, read and work threads): ours/original 216/215 insns, 49 diff blocks; `||` guard and the `cmp/pl` reuse of the `params == NULL` flag match, the original keeps `p` in `r13` with `out` and the flag spilled (frame 12) and `&p->readThread` in `r8`, ours has frame 4 and `params` in `r11`.
- `FUN_00033384` (`0x33384`, `sISPrompter_CheckOtd` with the `ISPrompter_OtdFile` config helper inlined): ours/original 226/230 insns, 51 diff blocks; the original copies `p` to `r13` for the inlined helper (`mov r8,r13` after `sRes3_Reset`), ours uses `r11`, and its config failures branch to the shared `rc != 0` cleanup from the call slot where ours inverts the test.
