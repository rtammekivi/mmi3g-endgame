# libscp_core

`make libscp_core hnav` is byte identical: C objects in `src/libscp_core` (and libparsercreator's `gcflexer.c`), the rest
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
  `RouterThread` function table and the thread at `0x9d08` are reached `@GOTOFF` through hidden `FUN_<addr>` and
  `d_<addr>` declarations (`gcfrouter_create.c`), so a unit can be converted one function at a time.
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
  chain with each `ret = N;` written ahead of its error send (`sEventMgr_AppendNewDest`, `sEventMgr_ChkRemoveEvtFromList`).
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
- A pointer the original loads into `r4`, tests there and copies to a callee-saved register only after the test (`mov.l @r4,r4;
  tst r4,r4; ... mov r4,r8`, later loads still through `r4`) is `register T *d __asm__ ("r4");` assigned in the guard, with
  a second plain local `e = d` in the next test and `e` used after the first call (`IS*_DeInit`, `CDChannel_SendError2Router`,
  `CDChannel_Send*2Router`, `CDChannel_DeInit`; `sCDChannel_Stop` declares `e` first and tests `e->state`).
- A copy the original makes in the `bf.s` slot of the second guard (`tst r5,r5; bf.s; mov r4,r8`) while the failure block
  still reads the parameter (`mov.l @r4,r4`) is a local pinned to the callee-saved register, assigned in that test:
  `register T *c __asm__ ("r8"); ... else if (c = s, call == NULL)` (the SCFService setters, `UnloadFileCallback`).
- Parameter copies the original issues in an unusual order (`mov r5,r9` before `mov r4,r8`) are plain locals initialised
  in that order, `const char *n = name; T *cc = c;`, with `cc` used throughout and `n` passed on (`ISCore_SetDefVerNum`,
  `ISCore_CheckNeedVerNum`); a result whose `0` path the original places right after the test and the error send last
  is `switch (ret) { case 0: ...; case 6: ...; default: send }`.
- `ret` and a copied parameter swapped against the original (`ret` `r10`, `name` `r11`) settle when the copy is pinned:
  `register const char *n __asm__ ("r11") = name;` (`ISCore_AddPostCheck`, `CheckDefVerNum`, `SetCheckResult`). A
  `c + 64` base the original keeps in a callee-saved register for fields past `@(60,rN)` is an explicit pointer to a
  sub-struct at offset 64, pinned and assigned in the test that first needs it (`p = &cc->t, f(p->list, ...)`); a field
  the original loads into an argument register (`mov.l @(56,r10),r5; cmp/pl r5`) is a block-local `register int on
  __asm__ ("r5") = p->timerOn;` (`ISCore_SetCheckResult`).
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
- `x += 7; x += f();` as two statements puts the `add #7` in the call's `bsrf` slot, `x = x + 7 + f()` adds it after the call; a constant argument that the original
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

- `FUN_0000e1b8` (`csv field`, calls `FUN_0000e0f8(o, prefix, key, outA, outB)`, then walks `*outA` for the `idx`-th Later pass: separate else-if guards reach 44/82 halfwords at size 164 against 172; the original has `ret` `r5`, `done` `r10`, `n` `r4`, `count` `r9` and writes the end-of-string zero as `clrt; movt r0`; flag variables and reordered arms did not help.
  comma separated field and returns it through `outA`/`outB`): the draft with a `done` flag has the right blocks but `ret`
  sits in `r5` and the counters in `r4`/`r9`, where ours put them in callee-saved registers; the original's `*pp = NULL;
  *len = 0;` at the end is a `clrt; movt r0` zero. With `sConfigMgr_GetValueString` and the split written as an
  inlined helper 44 of 82 halfwords differ: the original reads the character straight into `r0` and lays the blocks
  out end, match, next; explicit flags, a `char` local and direct `*p` tests did not get there.
- `FUN_000391d8` (`0x391d8`, `|` separated field copy by index): only the loop entry differs: the original has `bt.s fail; bf.s loop` after the null test, ours a single `bf.s`. `if (s == NULL) ret = 4; else for (i = 0; i <= idx; i++)`, a `while`, a `do`/`while` and `goto` loops all give the single `bf.s`; `if (s != NULL) { loop } else ret = 4;` puts the failure block after the loop (27 halfwords). The original sets `i` (`r8`) to zero ahead of `ret` (`r13`) in the prologue. `if (s == NULL) ret = 4; if (ret == 0) { for (; i <= idx; i++) ... }` with `i` declared ahead of `ret` gives the prologue and every other block (10 halfwords left) but keeps a `tst r13,r13` at the loop entry; `text != NULL` or `ret == 0` inside the loop condition and `if (text != NULL)` around the loop are further off. The pair looks like `bt fail; bra loop` (the loop's entry jump) with the failure block in between. Later pass: `||` in the loop condition, a second `if (text != NULL)`, else-if, `while (1)` with `break` and loop-condition forms also fold to the single branch.
- Eleventh pass parked drafts (ret/param register swaps unless noted): `ConfigSvc_PrefixListCb`, `ConfigSvc_KeyListCb`, `ConfigSvc_GetValueCb`, `Monitor_GetTcpData`, `Queue_Add`, `ISCore_CheckDefVerNum`, `ISCore_GetDefVerNum` (ISCore `ret`/param register swap), `SasMsg_Event`, `GCFString_Escape`, `GCFRouter_RemoveChannel`, `Rmss_RmClose`, `PosixQ_Open`, `SAM_StopWorkers`, `Config_StoreEntry`, `SCFService_EvalError`.
- Eleventh pass matched: `Tracer_DeleteTraceObject`, `sSAM_StopInternal`, `SSSConfigMgr_RequestEx`, ConfigSvc LoadFile and StoreFile callbacks, `sSSS_GetValueArray`.
- Patterns: a switch over `{0, 5, 9}` gives the `movt` bit test; `default:` written last restores the original block order; `7 - (rc == 9)` compiles to `subc`; a pointer field plus `GCFRouter_DeInit(&sam->router)` models an embedded router; shared strings inside a C object's span are named hidden globals, not `d_<addr>` labels.
- Twelfth pass parked drafts (compiled, one difference each):
  - FUN_00028020 sSCFService_BuildFilePath (0x28020): every block and string match (CDC_ThrowMsg with the scfservice.c file literal, GetSvcConfig 'SCFService', Files_MakeFileName, backslash loop); ours folds the 'invalid feature value' block inline and loads *file straight into r0 where the original does mov.b/extu.b r1,r0 and keeps the feature block out of line.
  - FUN_0001e8c4 sMonitorSvc_CBStopLogToFile (0x1e8c4): every block, string and call match (guards as an else-if chain with ret = 1, rc != 0 { rc == 3 info, else error } else close, result strings d_00043f08/43fcc/45ba0, key d_00043fdc/4794c); only instruction placement differs: the original issues add #-8,r15 ahead of the string pool load (and mov.l r13,@(8,r14) / add r12,r10 in the prologue) in the later throw blocks (about 6 hunks).
- Twelfth pass matched: `monitorsvc` GCFGetStrValue, `sRmss_Detach`, `StarRec_RmssSub_RmUnblock`, `StarRec_RmssSub_DeInit`, `sSCFService_DeleteFile`, `sGCFChannel_SendMsg2Router`.
- Twelfth pass patterns: a `q = p` copy inside a test reproduces the original's bf.s-slot copy; `path = NULL` after a free keeps the zero register shared; a string shared by several C objects goes in as one array in memory order (`monitorFile` in `monitorsvc_cmp.c`, hidden global); `extern const char k[] __asm__ ("d_<addr>") __attribute__ ((visibility ("hidden")))` for strings outside any C span; a `sed /^object x/i` insert also matches longer names with the same prefix (check for a duplicate link line).
- Read, not drafted: `GCFChannel_SendCtrlRegs` / `SendCtrlRegf` / `SendCtrlRack` (`0x1d520`, `0x1d7ac`) and the smaller entries `FUN_000289a0`, `FUN_00048764`, `FUN_0002c9f0`, `FUN_0004dc0c`, `FUN_0003ef80`, `FUN_0004ceb4`, `FUN_0001c9fc`.
- Thirteenth pass parked drafts (compiled):
- Thirteenth pass matched: `sSCFService_EvaluateSCFError`, `sMonitorSvc_CBStart`.
  - GCFString_Escape (0x22824): same size and shape with `char buf[25]; char *p = buf;`, a `switch ((unsigned char)*s)` of `*p++ = '\\'; *p++ = 'a';` cases, the default `c = *s; uc = c; if (uc <= 31) { ...; hi = uc / 16; *p++ = sHexDigit(hi); *p++ = sHexDigit(uc - hi * 16); } else *p++ = c;` through a `static __inline__ char sHexDigit(unsigned n) { return hexDigits[n]; }` (the helper gives the `mov r5,r6; add #1,r5; mov.b r1,@r6` stores), `n = p - buf; if (n > 20) { buf[n] = 0; ...` and `static const char *hexDigits` in `.data 00059c78`. 52/194 halfwords off, one register rotation: the original has the byte in r7, the store pointer copy in r6 and `p` in r5 (so `out` is tested in r9 after `mov r5,r9`), ours `p` in r6, the byte in r5, the copies in r7 and r2. In `.greg` `p` is allocated ahead of the byte and only the first copy is block-local; the original needs the byte block-local too. Ruled out: types of `uc`/`hi`/the helper parameter, a second variable inside the `if`, the hex escape as one inline helper, `uc -= hi * 16`, split null guards.
- Thirteenth pass matched (continued): `sMQueue_Close`, `GCFChannel_SendCtrlRegf`, `GCFChannel_SendCtrlRack`. A string used by several C objects whose first user sits in the middle of its span (`gcfchannel_tools.c` file literal, `";"`) is a named hidden global between `static const char[] aligned(4)` arrays of that object, in memory order; the other objects declare it `extern`. A single-unit diff must mask only pc-relative pool loads: a wrong field offset (`mov.l @(60,r8)` against `@(56,r8)`) passes a diff that masks every `mov.l`.
- `Tracer_GetCurrTraceObject` (`0x23ca8`, 202/202 insns, 26 diff blocks): clean draft (`TraceObj` search as `Tracer_GetTraceObject`, `kMax*` strings shared with `tracer_save.c`, one `ret`, `value > n->f24`) has every block; `ret` takes `r10` where the original has `r11` (zeroing of the outputs is shared the same way) and the loop tests `n != NULL && found != 1` give a different `negc` order (`found != 1 && n != NULL` was worse). Later pass: hand draft from the listing (search loop as `Tracer_GetTraceObject`, key loop `while (ret == 0 && (rc = ConfigMgr_GetKeyElem(...)) == 0)` with the three `kMax*` `strncmp` tests and an inline `strncmp(key, prefix, strlen(prefix))` helper for `Value_`, declarations `ret, found, rc, index, len, value, key`) has `ret` in `r11` and every block; two things stay: the original tests `a`/`c` in `r6`/`r7` in the second guard while both sit in frame slots (ours reloads them), and its `rc != 9` arm is `mov #1,r11; bra` into the not-found arm's zeroing of the three outputs where ours keeps two copies with different reload registers. `int *pa = a` copies, one `||` guard, `|` guards and reordered zeroing were tried.
- `Tracer_GetElemsOfTraceObject` (`0x2488c`, 245/254 insns, 29 diff blocks): clean draft (`GeNode` search, `kMax*` strings, key walk with `"ID_"` and `ConfigMgr_GetValueStringElem`, unwind of the element array on failure) compiles with every block, but the original keeps its out-pointer and `&len`/`&key` temporaries in a 36-byte frame with `elems` in `r13`, ours uses 32 bytes and a different prologue order.
- `FUN_0000db70` (`0xdb70`, strings and calls `dynstring_init`, `dynstring_deInit`, `dynstring_append`): ours/original 340/330 insns, 69 diff blocks; Ghidra-shaped draft compiles, ours is 10 insns long (extra copies and temporaries).
- `ConfigMgr_LoadStringArray` (`0xeb78`, strings and calls `StarRec_PAL_MutexWait`, `sL3_Free`, `StarRec_PAL_MutexSignal`): ours/original 279/281 insns, 60 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `ConfigMgr_StoreFile` (`0xf0f0`, strings and calls `StarRec_PAL_MutexWait`, `sConfigMgr_DeleteKey`, `StarRec_IoFileInit`): ours/original 746/724 insns, 155 diff blocks; Ghidra-shaped draft compiles, ours is 22 insns long (extra copies and temporaries).
- `ConfigMgr_SetValueString` (`0xf938`, strings and calls `StarRec_PAL_MutexWait`, `sKeyList_Find`, `sChain_Append`): ours/original 262/261 insns, 59 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00010be8` (`0x10be8`, strings and calls `CDispatcher_SendError2Router`, `ConfigSvc_GetValueString_Callback`, `GCFStruct_GetString`): ours/original 221/215 insns, 46 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00010f90` (`0x10f90`, strings and calls `CDispatcher_SendError2Router`, `ConfigSvc_GetPrefixList_Callback`, `dynstring_init`): ours/original 266/262 insns, 53 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0001123c` (`0x1123c`, strings and calls `CDispatcher_SendError2Router`, `ConfigSvc_GetKeyList_Callback`, `GCFStruct_GetString`): ours/original 286/284 insns, 61 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00012b20` (`0x12b20`, strings and calls `CDC_ThrowMsg`, `sCDispatcher_SendCtrlRegs`, `ConfigMgr_GetValueStringDef`): ours/original 1603/1567 insns, 142 diff blocks; Ghidra-shaped draft compiles, ours is 36 insns long (extra copies and temporaries).
- `CDispatcher_Init` (`0x139cc`, strings and calls `SSSConfigMgr_Request`, `ConfigMgr_GetValueIntegerElemDef`, `ConfigMgr_GetValueStringElem`): ours/original 285/283 insns, 51 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `CDispatcher_DispatchMsg` (`0x13c84`, strings and calls `CDChannel_SendError2Router`, `sCDispatcher_CallCtrlCb`, `sCDispatcher_ReceivedCtrlMsg`): ours/original 667/571 insns, 78 diff blocks; Ghidra-shaped draft compiles, ours is 96 insns long (extra copies and temporaries).
- `CDispatcher_GetSvcCompHandle` (`0x14fb4`): shape read from the listing: `return 2` for a null `d`/`name`/`handle`, `*handle = NULL`, an inlined name splitter (`ret = 0; ok = 1;` null check of `name` giving 2, `*idx = 1; n = strlen(name); *len = n; sep = strrchr(name, '_');`, digits checked by `if (*p == 0) ok = 0; else do { if (*p < '0') ok = 0; else if (*p > '9') ok = 0; else p++; } while ((*p != 0) & (ok != 0));`, then `strtoi(sep + 1, strlen(sep + 1), idx) != 1` giving 4, `*len = n - strlen(sep)`, `*idx == 0` giving 2) whose non-zero result returns 4, then `while ((s != NULL) & (found != 1))` over `d->services` (`@16`, next `@36`) and `s->comps` (`@12`) with `strncmp(c->desc->name, name, len) == 0 && strlen(c->desc->name) == len`, `idx > c->count` returning 2, `*handle = c->insts[idx - 1]; found = 1;`, and the not-found error returning 4. Draft is 172/212 halfwords off: the original has `idx` at `@0` and `len` at `@4` (ours the reverse for either declaration order), `d`, `found`, the `idx` pointer and the splitter's result in frame slots 8/12/16/20 with `name` in r11 and `handle` in r13, ours spills `handle` and keeps the result in a register.
- `FUN_00018da8` (`0x18da8`, strings and calls `CDispatcher_SendError2Router`, `receiveThread`, `StarRec_PAL_calloc`): ours/original 529/487 insns, 58 diff blocks; Ghidra-shaped draft compiles, ours is 42 insns long (extra copies and temporaries).
- `FUN_00019240` (`0x19240`, strings and calls `memset`, `StarRec_PAL_FdSetInit`, `StarRec_PAL_getErrNo`): ours/original 329/321 insns, 56 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_000194d8` (`0x194d8`, strings and calls `CDispatcher_SendError2Router`, `monitorSvcOpenLogFile`, `gcf_strcpy`): ours/original 474/466 insns, 78 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `monitorSvcDeInit` (`0x19b70`, strings and calls `GCFRouter_SetMonitorCallback`, `sMonitorSvc_SetComStatus`, `StarRec_PAL_fclose`): ours/original 582/577 insns, 95 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `monitorSvcInit` (`0x1a058`, strings and calls `sSSSMonitor_GetHandle`, `CDispatcher_SendError2Router`, `SSSMonitor_GetMonitorHandle`): ours/original 1956/1851 insns, 268 diff blocks; Ghidra-shaped draft compiles, ours is 105 insns long (extra copies and temporaries).
- `FUN_0001b108` (`0x1b108`, strings and calls `CDispatcher_SendError2Router`, `monitorSetMsgEventCb`, `GCFStruct_GetIdentifier`): ours/original 1391/1332 insns, 137 diff blocks; Ghidra-shaped draft compiles, ours is 59 insns long (extra copies and temporaries).
- `FUN_0001bc00` (`0x1bc00`, strings and calls `memset`, `CDispatcher_SendError2Router`, `monitorGetConfigCb`): ours/original 377/377 insns, 50 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0001bfac` (`0x1bfac`, strings and calls `CDispatcher_SendError2Router`, `monitorSetConfigCb`, `GCFStruct_GetIdentifier`): ours/original 1028/1025 insns, 131 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0001cd04` (`0x1cd04`, strings and calls `GCFRouter_SetMonitorCallback`, `CDispatcher_SendError2Router`, `sendThread`): ours/original 2435/2339 insns, 226 diff blocks; Ghidra-shaped draft compiles, ours is 96 insns long (extra copies and temporaries).
- `FUN_0001e1c0` (`0x1e1c0`, strings and calls `CDC_ThrowMsg`, `sMonitorSvc_CBStartLogToFile`, `GCFStruct_CreateRespHeader`): ours/original 808/889 insns, 100 diff blocks; Ghidra-shaped draft compiles, ours is 81 insns short (loop and inlined-helper shapes differ).
- `FUN_0001ebe4` (`0x1ebe4`, strings and calls `CDC_ThrowMsg`, `sMonitorSvc_CBDeleteLogToFile`, `GCFStruct_CreateRespHeader`): ours/original 391/385 insns, 51 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_0001f4dc` (`0x1f4dc`, strings and calls `memset`, `MsgQueue_GetStatus`, `StarRec_PAL_sprintf`): ours/original 320/318 insns, 71 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `SSSMonitor_Init` (`0x1fa5c`, strings and calls `SSSConfigMgr_Request`, `ConfigMgr_Init`, `StarRec_PAL_MutexInit`): ours/original 420/412 insns, 87 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00020380` (`0x20380`, strings and calls `ConfigMgr_GetNumValueElems`, `memset`, `dynstring_init`): ours/original 1255/1235 insns, 152 diff blocks; Ghidra-shaped draft compiles, ours is 20 insns long (extra copies and temporaries).
- `FUN_00021398` (`0x21398`, `sSSSConfigMgr_Find(name, out)`): shape read from the listing: `ret = 0; cfg = NULL;`, `out == NULL || *out != NULL` giving 2, a null shared list giving 3, an empty `name` taking `shared->head` (`*out = shared->head; shared->head->refs++;`, 9 when there is none), else an inlined lookup (`ret = 9; while ((n != NULL) & (ret != 0))` with `strcmp(name, n->name)`), `refs++` on 0, and on 9 `ConfigMgr_Init(&cfg)` followed by an inlined add `(name, cfg, out)` whose guard is three separate tests giving 2 (`name == NULL || *name == 0`, `cfg == NULL`, `out == NULL || *out != NULL`; one `||` chain is 8 bytes longer), `calloc(1, 20)`, the name copy, the walk to the last entry and the free of a half-built entry; `ConfigMgr_DeInit(&cfg)` when `ret != 0 && cfg != NULL`. Draft has the right size, 121/228 halfwords off: the original has `ret` `r9`, `name` `r10`, `out` `r11` (the add's result reuses `r11`, the shared pointer's address `r13`), ours `name` `r9`, `out` `r10`, `ret` `r11`, and the original jumps to the `refs++` block (`bt.s` on 0, `bt.s` on 9, `bra`) where ours falls into it. Ruled out: a `switch` on the lookup result, `if (ret != 0) { if (ret == 9) ... } else`, `cfg` declared ahead of `ret`.
- `Tracer_Init` (`0x232c0`, strings and calls `ConfigMgr_Init`, `ConfigMgr_DeInit`, `dynstring_init`): ours/original 563/564 insns, 118 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `Tracer_AddElem` (`0x24138`): 26/300 halfwords, same size. Shape: locals `ret, rc, found, old, text, len, hash, idx` in that order, `t == NULL || object == NULL || name == NULL` giving 3, the object search `while (n != NULL && found != 1)`, `if (found == 1 && n != NULL) { limit checks giving 4; found = 0; hash = sHash_Name16(name); while (rc == 0 && found != 1) { ...Tracer_GetElem's body with `else if (rc != 9) ret = 1`... } if (ret == 0) { if (found == 1) { NameFmt(kValue); GetValueIntegerElem(&old); value += old; `<= 0` 3, limit 4, SetValueIntegerList, `n->elemSum += value` } else if (n->maxElemNo != -1 && n->maxElemNo == n->elemCount) 5; else if (value < 0) 3; else { ret = 1; if (SetValueString(...) == 0) { NameFmt; SetValueIntegerList; sum and count } } } } else ret = 2`. `rc` gets its register (and `hash` the frame slot) only with two `__asm__("" : "+r" (rc));` at the top of the element loop (Tracer_GetElem has one). Left: in the three calls that pass `*t->text` with one stack argument the original has the text pointer in `r2` and the stack value in `r1` (`mov.l @(20,r9),r2` first), ours the other way round; a `t->text->buf` field, an inline accessor and other parameter types do not change it.
- `Tracer_DeleteElem` (`0x244c0`): the shape is `Tracer_GetElem`'s search loop (`found = 0` after the hash call, `ret = (rc == 9) ? 2 : 1`, test `(rc == 0) & (found != 1)`), then `ret = 1` ahead of `ConfigMgr_GetValueIntegerElem(..., &value)`, `DeleteKey`, `sNameFmt_Set(kId)`, `DeleteKey`, and a list walk `n = t->head; found = 0; while ((n != NULL) & (found != 1))` with `if (found == 1 && n != NULL) { n->elemSum -= value; n->elemCount--; } else ret = 1;`. Declared `ret, rc, value, hash, idx, len, text, found` it is 132/226 halfwords off, all from one cause: cse2 replaces the list walk's entry-test `-1` with the search loop's, so combine cannot turn the search loop's `cmp/eq #1; negc` into the original's `xor #1` and the long-lived `-1` moves the scratch registers in between. With `&&` in the list walk (no `-1` there) and a `_Bool found` the search loop and prologue match (72 off, the walk then branches). Ruled out: `do`/`while` form of the search loop, a second flag variable, the walk as an inline helper, five forms of the final test. Like `tracer_getelem.c` the draft still needs `rc` raised in priority (`section` goes to the frame, `rc` to r10).
- `SCFService_Init` (`0x25550`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_CheckDefValues`, `ConfigMgr_GetValueIntegerElemDef`): ours/original 246/251 insns, 39 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00025cbc` (`0x25cbc`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetHeaderInfoCallback`, `StarRec_LL_init`): ours/original 727/735 insns, 116 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.
- `FUN_00026fc0` (`0x26fc0`, strings and calls `CDispatcher_SendError2Router`, `sSCFService_GetDataCallback`, `GCFStruct_InitListFV`): ours/original 553/561 insns, 74 diff blocks; Ghidra-shaped draft compiles, same length, callee-saved register assignment and delay-slot fills differ.


## Fourteenth pass (high)

Matched: `sEventMgr_NewEvtItem` (`FUN_000363e0`, 0x363e0), `SysCallMgr_DeInit` (0x34930).

Parked drafts (instruction count ours/original, main difference):

- `SysCallMgr_RecvResp` (`0x34e28`): 1 halfword left. Shape that gets there: else-if chain with `ret = N;` ahead of each `CDispatcher_SendError2Router`, the slot search with its own `found` pointer and `id = resp->id` local (`for (i = 0, found = NULL; i < m->count; i++) if (id == m->entries[i].id) { found = &m->entries[i]; i = m->count; }`, then `entry = found`), `text[0] = empty[0]; memset(text + 1, 0, 127)` with `empty` (`d_00054710`, 128 bytes, also used by `syscallmgr_abortsyscall.c`) defined after the function so the read is not folded, strings as arrays in rodata order. Open: the loop pretest is `cmp/hs r3,r7` (`i`) in the original and `cmp/hs r3,r11` in ours, cse takes `ret` for the zero. An inline lookup with `RespMgr *const m`, `i` initialised at its declaration, `ret = MutexWait()`, `int i` and `m->count > i` do not change it.
- `SysCallMgr_Init` (0x34b20): 358/363; original spills both the `a4` and `startId` arguments to the frame and shares a zero register for the slot-init stores.

Patterns: a shared zero between `ret` and a loop index is `i = ret;` with the guard written `if (i < count)` (`cmp/hs count,ret`), not `count != 0` (`SysCallMgr_DeInit`); a test of `*pp` followed by `m = *pp` in the else block copies the load into the callee-saved register after the test.

## Fifteenth pass (mid)

- `sSCFService_Free` (`0x27cc8`, frees six strings, two item lists and an array of arrays): ours/original 198/199 insns, 48 diff blocks; hand draft, the original zeroes the locals through `r0` and keeps a separate `r10` zero for `a = NULL`, ours shares one register (frame 28 vs 24), `bsrf` slots of the frees unfilled. Eighteenth pass: no source form found that splits the zero into two pseudos (declaration-time initialisers against assignments inside the `if` both share one).
- `FUN_000282b8` (`0x282b8`, `sSCFService_CreateTEFFileCallback`): ours/original 972/1020 insns, 121 diff blocks; Ghidra-shaped draft, 48 insns short, bVar/goto flag chains replace the original's nested else-if error blocks.
- `FUN_00028ae4` (`0x28ae4`, `sSCFService_LoadFileCallback`): ours/original 2416/2339 insns, 202 diff blocks; Ghidra-shaped draft, 77 insns long (30 gotos and copied cleanup tails).
- `FUN_00029d6c` (`0x29d6c`, `sSCFService_AddDataLineCallback`): ours/original 616/612 insns, 62 diff blocks; Ghidra-shaped draft, callee-saved register assignment and delay-slot fills differ.
- `FUN_0002a264` (`0x2a264`, `sSCFService_StoreFileCallback`): ours/original 1354/1293 insns, 115 diff blocks; Ghidra-shaped draft, 61 insns long (26 gotos, duplicated cleanup tails).
- `FUN_0002b2b0` (`0x2b2b0`, `sSCFService_GetPhonemeTagCallback`): ours/original 1160/1132 insns, 114 diff blocks; Ghidra-shaped draft, 28 insns long (extra copies and goto tails).
- `sAlive_CBSetEvent` (`0x2c0b4`): ours/original 522/401 insns, 60 diff blocks; Ghidra-shaped draft, 121 insns long: the event-list insert/replace helper expands where the original calls it, `s = *p` kept in `r9` against `r8`.
- `FUN_0002d27c` (`0x2d27c`, ISCore thread loop: `GCFParse_Parse`, `sCheckList_AddElem`, `sIntegrity_Send`): ours/original 446/456 insns, 53 diff blocks; Ghidra-shaped draft, `negc`/`and #1` flag tests replace the original's `tst`/`bt` branches, `r10`/`r11` swapped.
- `sISCore_CBCheck` (`0x2de60`): ours/original 688/694 insns, 116 diff blocks; Ghidra-shaped draft, callee-saved register assignment and delay-slot fills differ.
- `ISCore_Init` (`0x2f0bc`): ours/original 577/589 insns, 71 diff blocks; Ghidra-shaped draft, 12 insns short (inlined helper calls without arguments in the decompile).

## Sixteenth pass A

- `SysCallMgr_Send` (`0x35318`): ours/original 453/453 insns, 73 diff blocks; hand draft from the decompile, the original keeps `ret` in `r13` while ours spills it to a frame slot behind `text[256]` (`mov.l r1,@(r0,r14)`), `id` in `r8` in ours. Seventeenth pass: `register int ret __asm__("r13")` drops the function to 412 insns (the pinned register is treated as live across the calls and the compare folds change); not a way to keep `ret` out of the frame.
- `EventMgr_Send` (`0x366e8`): ours/original 368/375 insns, 56 diff blocks; hand draft, the large-frame slot offsets reach through `r8` in the original and `r9`/`r13` in ours, and ours adds a `bra`/`nop` pair plus a duplicated `getNext` failure tail.
- `SpeechApiServer_Init` (`0x37c44`): ours/original 391/400 insns, 77 diff blocks; hand draft with the object split into header plus `SrvD data`, the original holds `d` in `r9`, spills `out` to `@(16,r14)` and returns the zero register (`mov r11,r0`), ours holds `d` in `r10`, `out` in `r13` and ends `mov #0,r0`.
- `FUN_0003958c` (`0x3958c`, `sPosixQ_Setup(p, key, mode)`; Ghidra dropped `key`): ours/original 352/359 insns, 70 diff blocks; hand draft, the original keeps `err` in frame slot `@(16,r14)` (frame 20, reloaded into `r10` at the return) and preloads `ret = 4` in `r10`, ours keeps `err` in `r13` with frame 24. Eighteenth pass: `__asm__ ("" : "+m" (err));` after `err = 0` forces the slot (358 insns, 68 blocks, frame 24, `err` stored via `movt`), `volatile int err` gives 352 insns and 55 blocks; `ret` still sits in `r11` against `r10`.
- `FUN_0003a3c0` (`0x3a3c0`, `sMq_Fn8`): ours/original 317/322 insns, 37 diff blocks; hand draft, the original keeps `ret` at `@(12,r14)` and the `out` copy in the frame (frame 24 vs 20), ours holds `ret` at `@(8,r14)` and the time stamp in a register.
- `FUN_0003b11c` (`0x3b11c`, `sRmss_RmOpen` with `SubCreate`/`SubListAdd` inlined): ours/original 396/397 insns, 48 diff blocks; hand draft, the original reloads `&h->cdm` from `@(12,r14)` before every `CDM_ThrowMsg` and returns through `r8` (frame 20), ours keeps it in `r13` (frame 16). Seventeenth pass: a single `int ret = 0` (`r8`, shared with the `sub = NULL` store) used for every early failure (`else if` chain, one `return ret`) matches the return register and the frame slots `sub@0 ctp@4 msg@8`; `psub = &sub;` assigned after the argument tests, `hh = h` for the inlined `SubCreate` and a `la` local for `SubListAdd` come close (63 diff blocks, 399 insns), but `cdm` lands in slot 16 and `psub` in 12 against 12/16 in the original, and `s`/`la` take `r10`/`r8` against `r8`/`r10`.

## Sixteenth pass B

- `FUN_0003b7a8` (`0x3b7a8`, `sRmss_ChRun` with `sRmss_Attach` inlined): ours/original 430/447 insns, 70 diff blocks, frame 24 vs 28; the original keeps `p`, `rc`, `p + 0xf0` and `p + 0x60` in frame slots, ours holds them in registers.
- `FUN_0003bd2c` (`0x3bd2c`, `StarRec_Rmss_Init` with the three `sRmss_ConfigGet*` helpers inlined): ours/original 796/827 insns, 112 diff blocks; the original keeps `params` in `r9`, `p` in `r11` and hoists `p + 0xfc` into `r8` for the `+0x34..+0x44` stores, ours swaps `r9`/`r11` and is 31 insns short.
- `FUN_0003d5c8` (`0x3d5c8`, `sRmssSub_RmWrite`): ours/original 367/377 insns, 64 diff blocks; every else-if block present, the original has `ret` `r9`, `ctx` `r10`, `io` `r8`, `ocb` `r13`, `p` `r11`, ours `ret` `r10`, `ctx` `r11`, `p` `r9`.
- `FUN_0003d8e4` (`0x3d8e4`, `sRmssSub_RmDevCtl` with `sRmssSub_MsgLen` inlined): ours/original 367/377 insns, 67 diff blocks; the original spills `ctx`, `ret` and `len` to the frame (frame 12 vs 4), ours keeps them in registers.
- `FUN_00039e60` (`0x39e60`, queue block send: 11-byte length header, `PosixQueuesSend` per chunk): not close (241/276 halfwords). Read from the listing: a plain (not `volatile`) local struct `{o, data, len, out, ret, s}` at `r14+12`; the parameter pseudos are equivalent to its slots and get no register, so every later use is a fresh load (`mov.l @(24,r14),r1; tst; bt.s; mov.l @(24,r14),r2`); a `volatile` struct gives the loads but loses the threaded `out == NULL` exit. Shape: `if (o != NULL && ... && data != NULL) { if (v.out == NULL) v.ret = 4; } else { if (v.out != NULL) *v.out = 0; v.ret = 4; } if (v.ret == 0) { MutexWait ... }`, then `(v.ret == 0) & (v.s != NULL)` and a `while ((v.ret == 0) & (v.len > sent))` chunk loop. Open: the original saves `r10` and `r11` without using them and has the pad index and digit count in `r3`/`r7` with caller-save slots around `MutexWait`, `n` in `r13`, `sent`/`pos` in `r8`/`r9`; ours gives `n`, the index and the count `r8`, `r11`, `r13`. Two more call-crossing copies must exist in the source (see the playbook on saved but unused registers); initialising `sent`/`pos` at the top spills them instead.
- `FUN_00038dc4` (`0x38dc4`, `sSasSub_Init`, read and work threads): 12/276 halfwords, only `r8`/`r9` swapped (the original has the data pointer `d` in `r8` and `&p->sub.workThread` in `r9`). Shape that gets there: `int ret = 0; SasOuter *h = NULL; SasOuter *p; SasSub *d = NULL;`, `return 2`/`return 3`/`return 4` on the failures and `return ret` at the end, `p = h = calloc(1, 84)` with `Release(&h)` and `h` as the thread argument and `*out = h`, the four handler stores, `p->sub.readThread = NULL; p->data = &p->sub;`, seven zero stores written `p->data->x = 0` and `d = p->data;` after them (that gives the `r1` temporary and `mov r1,r8`), the four parameter stores through `d` and the open call as `d->iface->open(d->iface)`, the four init calls on `&p->sub.x`, `ThreadInit(&d->readThread)`, `ThreadCreate(p->sub.readThread, ..., h)`, `ThreadInit(&p->sub.workThread)`, `ThreadCreate(d->workThread, ..., h)`. `&d->x` folds to the same `r13`-relative address as `&p->sub.x`; all 128 choices of the two forms for the seven later addresses keep the swap. In ours `p` is allocated `r8` and removed after reload (its copy from the allocation result in `r13` is propagated), which pushes `d` to `r9`; the original's `d` does not conflict with that copy.

## Round three

- A `switch` whose constant cases share one store block that sits behind the second case (`a`, `b`, store, then `t`, `n`, `v`
  jumping back to it) has the pointer increment and the flag reset inside every case (`*p++ = 7; esc = 0; break;`), not behind
  the `switch`: the longer common tail is merged from the first pair on, a join behind the `switch` leaves the store in the
  last case (`GCFString_Unescape`).
- A field past offset 255 read twice through `mov.w #304,r0; mov.l @(r0,r9)` where ours hoists `p + 252` into a callee-saved
  register: the two tests are two statements with the same guard (`if (p->config != NULL && p->name != NULL) {...}` then
  `if (p->config != NULL && SSSConfigMgr_Free(&p->config) != 0)`), not one block nested in the other (`StarRec_Rmss_DeInit`).
- `sQueue_SplitName` (`0x393c8`): the two last `sField_Copy(name, 1, &maj)` calls load `mov r14,r6` ahead of `r4`/`r5` and
  add the 8 in the `bsrf` slot. The arguments all have the same scheduling priority, so sched2 keeps the insn order: the
  frame address was in a register before the other arguments were loaded and the offset added last. The source holds
  that with `char **pm = &base; __asm__ ("" : "+r" (pm)); sField_Copy(name, 1, pm + 2);`; a plain `&maj`, an inline
  wrapper, a pinned `r6` and the three strings as an array all give `r4`, `r5`, `r6` or put the add ahead of `r5`. The
  natural source of that order is not known.
- `StarRec_RmssSub_Init` (`0x3d070`): no local for the owner, every access is `(*ppRmssSub)->sub->...`; the sub channel
  local is `RmssSub *sub = NULL;`, read back from the field after the stores, which gives the original's `r4` for the
  tested value and `mov r4,r8` (no pinned register). `sRmssSub_ConfigGet(sub, pConfigMgr)` is inlined and takes the
  config manager as a parameter (with `sub->config` the helper's `ret` gets `r11` instead of the frame slot); the
  interface struct has real function pointer types, `void *privateData` and a `struct ConfigMgr *` config field, or the
  reads are repeated after the stores. The order of the ten field stores came from a search.
- `sRmssSub_ChStop` (`0x3c7f8`): the two extra copies of the sub pointer are source variables: `cdm = p;` in the caller
  for the `CDM_ThrowMsg` handle (spilled) and `RmssStopSub *q = p;` in the inlined `sRmssSub_MsgsRelease` for the router
  call and its throw; the release loop is `do { switch (ret) { case 0: ... case 4: ret = 0; default: throw } } while (ret == 4)`.
- `sRmss_RmDispatchThread` (`0x3ab44`): `__get_errno_ptr` is declared `const` (one call for both `errno` reads), the
  context is a local read once after `dispatch_handler`, and `p = pRmss` is assigned after the `memset` with the first
  two checks on `pRmss`. The original saves `r13` without using it: `register int keep __asm__("r13");` with its use
  before the `snprintf` (the playbook's dummy; a use after the loop or before the return keeps `mov #0,r0` out of the
  `bra` delay slot). What the original had there is not known.

- `sSasSub_ReadThread` (`0x388cc`): the four entry checks are one condition with the assignment inside (`o == NULL || o->data == NULL || (d = o->data)->iface == NULL || d->readSema == NULL`, `SasSub *d = NULL;` declared first so its zero feeds the three local inits), the loop is one three-part `while`, and the buffer `get` result has its own variable `ret` that is reused for the `GCFParse_ParseHeader` and `GCFRouter_CheckGCFMsg` results: only then does cse take the later zeros (`gcf = NULL`, `d->reading = 0`) from `ret` (`mov r0,r8`) and not from the receive result.
