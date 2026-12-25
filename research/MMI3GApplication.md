# MMI3GApplication

Working notes for the MMI3GApplication whole link (`PLAN.md`): build facts and the functions tried and left in asm.
The procedure and the general source shapes are in `WHOLE-BINARY.md`.

## Link

- New layout, ld 2.16.1 `-z now --gc-sections`, ifs-root form (`mkifs_strip.py --fill-bss --size 0x1d6b000`), runtime
  as PSSBSSProcess: QNX `crt1`, and `crti crtn crtbegin crtend` with `SHARED=1`. No libgcc, QNX libc or usage
  sections: every helper (`__sdivsi3_i4`, `__set_fpscr`, `__udivdi3_i4`) is imported.
- Link line: `crt1 crti crtbegin A1 libned libEGL libpal_core libparsercreator libsac libpdiparser libqdb_icu A2
  libsqlite3 libm libasound libGLES_CM libgf libusbdi libFF-T2K libFF-T2K-cache libFF-T2K-fm B libicu C libsocket
  libecpp-ne libc E crtend crtn`, all libraries the firmware copies. A1 ends at 0x805dc60 (after the object with the
  first `.ctors` entry), A2 is the allocator (`malloc`/`free`/`calloc`/`realloc`) up to
  0x805e960, B/C at 0x89f11d8 (zero fill), C/E at 0x93ca504. E is C++ library code with the last `.ctors`/`.dtors`
  entries and the `fdopen`/`fwide`/`pathfind_r` references, linked after libc (not identified yet).
- No toolchain runtime is linked in besides the crt objects: libgcc helpers come from libc.so, `__cxa_*` from
  libecpp-ne, and openQNX's `lib/c/startup/sh` is the later startup (`_preinit_array`, `__cxa_finalize`), not
  6.3's. The rest is Harman-style code that calls Harman functions:
  - the exported `operator new`/`delete` (0x807e414, 0x807e738-0x807e7b0) are 20-byte sibcalls into Harman's
    allocator;
  - A2 is `-O0` code (calls through `r8`, nop-padded to 32 bytes) around `pthread_once`;
  - E is `-Os` frame-pointer code that calls the HB trace functions and `__get_errno_ptr`.
- The local `memcmp`/`memcpy`/`memset`/`strlen`/`strcpy`/`strncpy` (0x8a68090-0x8a69388) are `-Os` frame-pointer C,
  with word-at-a-time `strlen` (`0x7efefeff`/`0x81010100`), not QNX libc's. They belong to the browser's
  `slim` runtime (`../browserlib/src/slim/noredist`), which is proprietary. The code around them works on
  `{ptr, len}` strings with a character-class table. Its `.rodata` (0x9778000) holds the browser strings ("GIF89a",
  "about:blank", "cache.fat", "data:", ";base64", "text/plain;charset=US-ASCII") and the digit alphabets for the hex
  encoder at 0x8a67f5c. Its `memcpy`/`memset`/`memcmp` take signed lengths (`shad`, `cmp/gt`), unlike newlib's
  generic ones.
- The section spans of A1, A2 and C/E come from the code's references and only decide which unit a name is first
  seen in; the B/C `.rodata` (0x9728384) and `.data` (0x9a504f0) boundaries are the best splits of the references,
  not object starts. All `.bss` is in B.
- The original was built with `-ffunction-sections`: 23 imports in `.dynsym` have no reference left, and 30 names in
  `.dynstr` come before their first remaining reference. Both get `gcname` lines with the position from the
  original's `.dynstr`.
- `.data` of A1 starts 8-aligned (`align .data 3` with `linkasm.py --align-units`).

## C objects

- `layout/MMI3GApplication.hnav.cobjects`, one object per source at its `.text` address; compiler `$GCC_3_4_4` unless
  `-gcc=2.95`/`-gcc=3.3`, flags from the `asmtree-cflags:` comment on top of `-m4 -ml`. `asmtree-syms:` names that
  are not addresses (constructors and destructors, whose `__asm__` labels GCC ignores) are renamed to `FUN_`/`d_` of
  their address with objcopy; calls to a PLT entry's `FUN_` address are renamed to the import.
- A `split <source>` line compiles the source once with `-ffunction-sections` and links every `FUN_xxxxxxxx` in it
  as its own object at its address (`tools/splitfuncs.py`), for scattered functions that use no data sections.
  `src/MMI3GApplication/leaf/` holds generated, byte-checked C++: `tools/liftsimple.py` (empty functions, constant and
  parameter returns, single field loads and stores), `tools/liftstraight.py` (branch-free code by symbolic execution,
  `calls`/`fields`) and `tools/liftgoto.py` (one statement per instruction, registers as variables, branches as
  `goto`). `*_nosib.cc` adds `-fno-optimize-sibling-calls`, which a large share of the HMI was built with.
- `liftgoto.py` also takes frame-pointer functions: the prologue's `add #-N,r15` before `mov r15,r14` is one local
  `int fr[N/4]` at `r14+0` (outgoing arguments are pushed per call, so nothing sits below it), `@(d,r14)` past it
  is an incoming stack argument (`s0`, `s1` after `r7`, behind the saved registers), and every later
  `add #-N,r15`/`add #N,r15` pair is a call's argument push and pop. Calls get as many arguments as were set since
  the last call (the `min` variant: `new` plus constructor factories), and a call through `r0` returns `int`.
- Rerun a lifter on the pruned tree with the leaf directory as output; it adds only functions that match.
- Code with unfilled delay slots (`nop` after every `rts`/`jsr`/`jmp`, epilogue `mov.l @r15+,r14; rts; nop`) is the
  same compiler with `-fno-delayed-branch`; most of 0x8a30000-0x8cb0000 is built that way. `liftstraight.py` and
  `liftgoto.py` take `--nodelay` for it (outputs in `leaf/nd/`, run with `leaf/nd` as the output directory).
- `--c=FLAGS --gcc V` makes both lifters write C (`.c`, temporaries declared at the top, `-w`) compiled with the
  compiler of `--cc` and exactly those flags (`--c=-Os`, the `=` keeps argparse from reading it as an option);
  `--range lo-hi` limits the candidates. Output sits in `leaf/ns2/` (`<family>_<kind>.c`, family `s`/`g` for the
  straight/goto lifter, then `33`/`34`/`295`, `n` or `d` for no-delay or delayed code).
  - The HMI flags carry `-fno-strict-aliasing`: a second family is `-Os` with the default strict aliasing (GCC 3.4
    and 3.3, delayed and no-delay code; `-fno-crossjumping` makes no difference). GCC 3.3.5 `-Os` (also with
    `-fno-delayed-branch`) matches code 3.4 does not, in the same address ranges.
  - After this pass the remaining straight candidates (5.8k) and goto candidates (40k) match under none of these
    families; the goto misses are mostly register-allocation differences in long bodies (the lift fixes registers by
    name), not flags.
  - GCC 2.95.3 `-O2 -fno-delayed-branch` (32-byte aligned, pool load ahead of the pushes) gives the three
    `0x805e900-0x805e940` forwarders; `splitfuncs.py` reads its `.FUN_xxxxxxxx` sections. `-O1`/`-Os` match none.
  - No flag set of 3.3/3.4/2.95 (`-O0`-`-O3`, sched flags, `-fomit-frame-pointer`) gives the no-delay functions
    that hoist their first load above `mov.l r14,@-r15` (`mov.l @r5,r1; mov.l r14,@-r15; sts.l pr,@-r15`, 0x8b0652c),
    the `@(0,rN)` loads (`0x5N?0`, where `*(int *)p` gives `@rN`), or the delayed forwarders with
    `sts.l pr; add #-4,r15; jsr @r1; <load>; add #4,r15` (0x80b34c8, 0x80b3dec).

## Classes

- `tools/classdb.py` lists the vtables from the firmware (`layout/MMI3GApplication.hnav.bodies` and pool loads): primary
  vtables (0, 0, functions) with their secondary vtables (-offset, 0, thunks), the constructors and destructors that
  store them, a base from those functions' calls, and class names from `Class::method`, `path_Class_method` trace
  and `Class.cpp` strings. No RTTI (`-fno-rtti`); slot 0/1 are the complete and deleting destructors.
- Real classes are `split` sources (`src/MMI3GApplication/hb/`). Headers use `#pragma interface`, so GCC emits no
  vtable and refers to `_ZTV...`; methods take their address with an `__asm__("FUN_...")` label. Names GCC picks itself
  (C2/D2/D1/D0, `_ZThn16_` thunks, `_ZTV`, `_ZdlPv` = `FUN_0807e414`) go in the `asmtree-syms:` comment, which
  `splitfuncs.py` applies before splitting; functions left without an address (the unused C1 copy) are dropped.
- `tools/clscheck.py <source>` compares every addressed function with the firmware; `tools/leafdrop.py` then removes
  the leaf one-liners it replaces (`clscheck.py -s` writes its input).
- The HMI classes need `-fno-rerun-cse-after-loop` on top of the HMI flags: without it a secondary vptr within
  `add #imm` range of the primary is computed from it instead of loaded.
- `tools/genclientbase.py` writes the DSI `*ClientBase` classes (base at 0, `CHBListener_093d4d2c` at 16, broker
  attach/detach, stubs to `FUN_08070064`) and keeps those that match. `CSGTelephonyClientBase`,
  `CSGTelephonyDevicePhoneClientBase` and `CHddMgrIntClientBase` have a second method after `request` and are not
  generated. The message dispatcher (vtable slot 2) of each stays in asm.
- `tools/genclass.py classes.txt <vtable> <out.h>` writes a class skeleton (bases, every slot with its label) and
  checks the emitted vtables word for word. `--base-len N` synthesizes a primary base of N slots when its vtable is
  not in the listing (the media player controllers). Trace infos (`d_09c...`) are named by the module initializers'
  `project_..._Class_method` strings, which gives method names.
- GCC 3.4 ignores `__asm__` labels on constructors and destructors: map them in `asmtree-syms:`
  (`hb/CHBString.h`). So do `new[]`/`delete[]` (`_Znaj=0x0807e760 _ZdaPv=0x0807e79c`, like `_Znwj`/`_ZdlPv`):
  without them `clscheck.py` reports their callers as differing.

- `CBluetoothPresCtrl.cc` needs `-fcheck-new`: the list `reserve`s null-check the `new[]` result.
- `CBluetoothPrioListHandler.cc` needs `-fno-builtin` (`strlen("CollisionGrp=")` is called) and defines
  `CHBLIST_CTOR_OUT_OF_LINE`: `CHBList` then has an empty base with a destructor and an out-of-line default
  constructor, which gives the firmware's `CHBList<T>()` instances (`WHOLE-BINARY.md` section 8). Its priority
  list is a sorted list of (collision group, object) items with a comparator object (`CHBSortedList`,
  `CHBCompare`); the element accessors at lines 851/872 are the plain `operator[]` pair.
- GCC 3.4 crashes (segfault in the thunk) when the first function a source defines is a method reached through a
  `_ZThn` thunk; any other function before it avoids that.
- The `CGMmePlaybackMainFSM` triggers (`devFileEnd`, `devTimePos`, `continuePlay`, `devListEnd`,
  `onTimerStopPendingCheck` in `CGMmePlaybackImpl.cc`, class in `mme/CGMmePlaybackMainFSM.h`) run their state chain
  in a run-once loop: `bool done = false; do { m_inAction = 1; bool processed = true; if (isInState(...)) ...
  else processed = false; <"Not processed" trace>; m_inAction = 0; done = true; } while (!done);`. That is what
  makes the final "Not processed in state" `info` call reload its address while every arm calls through one
  register (`WHOLE-BINARY.md` item 9), in triggers of any length: the one-arm `onTimerStopPendingCheck` shows it
  too, and the ten tests of 0x8405954 share one `isInState` register, so the cse path starts at the first test.
  The triggers still in asm at 0x8403df0 and 0x840509c show the same reload.
  `CGMmePlaybackSkipFSM::abort` and `notPlayable` (same file) have the same loop.
- Source shapes from the `CGMmePlaybackImpl` helpers:
  - The event value converters (`onEvent9`, `onEvent10`) are `int value = (int)ev.m_data; int mode = 0;
    switch (value) { ...; default: mode = 0; break; }`. The redundant `default` store keeps the zero in a register
    of its own (r3) across the range check and puts the first store in the `bt.s` delay slot; without it the zero
    shares r1 with the bound and is stored before the index is loaded.
  - Comparisons through a `const int &` getter are not merged: `getDevicePlayState() == 4 || ... == 5 || ... == 8
    || ... == 9` stays a `cmp/eq` chain (`onEvent4`), where the same test on the member becomes a range and a bit
    test. `int fast = state == 5 || state == 9; if (fast)` gives `movt`/`or`/`tst` without the `extu.b` that
    testing the `||` directly adds.
  - `CGMmePlaybackMainFSM::setStatus` with four `const int &` parameters reads the fields relative to the event
    pointer (`processFileChange`); a pointer or array parameter gets a base register of its own.
  - A 64-bit reference parameter copied to a local before the first test (`unsigned long long id = fid; int pos =
    s_invalidPos; if (id == 0) return pos;`, `getAbsoluteTracksessionPos`) loads it before the global.
  - `CHBList<unsigned long long>` members that stay in asm are declared as explicit specializations
    (`template <> void CHBList<unsigned long long>::reserve(int n);`) and mapped in `asmtree-syms`, so the
    source emits no copy of them. `clear()` is written as `resize(0, 0ULL)`: the firmware has it inline.
- FSM state helpers (`isInState`, `exitState`, `enterState`, `transition` of both FSMs, `CGMmePlaybackImpl.cc`):
  - `exitState`/`enterState` take `const int state`. With a plain `int` regmove shifts the dying parameter in place
    for `m_activeSubstate[state] = X` in the jump-table arms (`shll2 r8`), the firmware copies it first
    (`mov r8,r1; shll2 r1`). The arms index with `state`, not with the case constant.
  - `isInState` compares `state == s` (parameter first) while walking the parent table.
  - `devPlayState` tests the fast/slow play states through an `int`-valued inline predicate
    (`isFastSlowState(const int &)`); the `||` chain written into the `if` adds an `extu.b` after the `or`.
  - The timers are 16 bytes with their interval behind them (`m_timerB8.start(m_intervalB8, -1)`).
- `CGMmePlaybackImpl` helpers reach the FSM and interface members through inline accessors (`mMainFSM.get134()`,
  `setNextFileId`, `mPlaybackIf.get70()`): that gives the sub-object base register (`r8 = this + 28`) where direct
  member access indexes from `this`. `mSkipFSM.setA0(1)` takes `const int &`, which keeps the last call of
  `trackSessionViewUpdated` from becoming a sibling call.
- `CGMmePlaybackImpl::skipOnPlay` (MainFSM action, slot 16) ends in `if (err == 0) m_3f4 = 1; else
  handleError(err);`: with `if (err)` first, the sibling call to `handleError` is the fall-through arm and the store
  is moved out of line, where the firmware has it the other way round.
- `CGMmeZoneNotifyMsg::create` is `new CGMmeZoneNotifyMsg(ev)` with a class `operator new(unsigned) throw()`
  (mapped to `0x807e738`) for the null check.
- QNX `libmme` client (`src/MMI3GApplication/libmme/`, 0x93bd740-0x93c29e0, 134 functions, each aligned to
  32 bytes): QNX GCC 2.95 `-O1 -fno-delayed-branch`, placed by address (`split` cannot take 2.95 output, whose
  function sections are named `.<function>`). 0x93c29e0 and 0x93c2a80 have delay slots filled and belong to another
  library. The message header is filled by `MME_HDR`, a `do { } while (0)` block of four field stores (`type`,
  `mgrid`, `subtype`, `combine_len`): written out as plain statements the register allocation around 64-bit fields
  and `&msg` differs. The error path is the early `if (MsgSend(...) == -1) { mme_timeout_check(hdl); return -1; }`,
  and `errno` needs the `const` attribute.
- `__get_errno_ptr` has to be declared `__attribute__((const))`, as QNX `errno.h` does: only then a load that
  both arms need (`m_name` in the `CMmeApi` wrappers, `mme/CMmeApi.cc`) is hoisted above the `rc != -1` branch.
- `hbFatalError` (0x807eebc, `hb/hbFatalError.cc`) picks its format into a local first (`const char *fmt = A;
  if (!text) fmt = B;`); `text ? A : B` as the argument moves the stack adjustment in front of the test.

- Zone event worker (`mme/CGMmeZoneEventWorker.cc`) and player request shapes:
  - Events are temporaries, `post(CGMmeZoneNotifyEvent(payload))`. A temporary's stack slot is free again after the
    statement, and a later block-scoped payload struct and the next event are carved from it (event at `sp+104`
    behind a 104-byte payload). A named `CGMmeZoneNotifyEvent ev(payload)` gets a fresh slot (`sp+112`).
  - One `int result` takes every API call's return value. With a second variable CSE knows the first one is 0 in
    its success arm and stores that register where the firmware loads a fresh `mov #0`.
  - 8-byte payloads of two ints are filled field by field (`s.a = msg.m_low; s.b = msg.m_high;`): load and store
    through one register. A 64-bit copy loads both words first.
  - `if (result == 0 && ((flags >> 2) & 1)) { } else { ... }` with the empty arm gives the firmware's
    `shlr2`/`and #1`/`tst`/`bf`; the negated condition gives `xor #1`, a bitfield gives `and #4`.
  - A `const unsigned long long &` argument made from a 32-bit constant is a DImode constant in `.rodata`. A split
    source has no data sections: declare it `extern const long long x __asm__("d_...")`, the conversion makes the
    temporary.
  - `strncpy` and `memcpy` are builtins and ignore `__asm__` labels: map them in `asmtree-syms:`.
  - A by-value parameter handed to an inline `const T &` setter has its address taken, which stops the sibling
    call: `CPMMEPlayer::changeTrack` and `resume` end in `jsr`/`rts`, the neighbours that only pass references
    through end in `jmp`. The request parameters are a sub-object at `+56` used through a reference (base
    register `request + 56`).
- Framework helpers (`hb/CHBTrace.cc`, `CHBTraceCommand.cc`, `CHBString.cc`, `CHBStringList.cc`, `CHBTimer.cc`,
  `CHBVariant.cc`, `CHBDmsRow.cc`, `CHBBitArray.cc`, `CHBAttribute.cc`, `CHBEventHandlerList.cc`) and their shapes:
  - `CHBTrace::info`/`error`/`warning` test `isEnabled` themselves; `CHBTrace::debug` (0x8079b9c) writes at level
    64 unchecked and is called as `if (trace.isEnabled(64)) trace.debug(...)`. `va_list` is passed by value to the
    text formatter (a 20-byte `memcpy` to the stack); headers are not on the include path, so the sources use
    `__builtin_va_list`/`__builtin_va_start` and map `memcpy`/`strlen` in `asmtree-syms`.
  - A callee whose address is loaded into r0 (`jsr @r0`) returns a value, one called through r1 returns `void`,
    also when the result is unused (`CHBVariantListBuilder::add`, the statement infos' `assign`).
  - `delete p; p = 0;` twice keeps one zero register for all stores; with explicit `if (p)` around the `delete`
    the last store gets a fresh `mov #0` (`~CHBTraceCommand`).
  - `bool valid = isValid(); if (m_value != value || !valid)` stays two branches; an `int` result or `!(a && b)`
    becomes `negc`/`movt`/`or` (`CHBByteAttribute::set`). A masked compare written `mask == (data & mask)` puts the
    mask first in `cmp/eq` (`CHBBitArray::test`).
  - `CHBString::mid(n)` (0x807923c) returns the last `n` UTF-8 characters: the continuation test is on `char`,
    `(*p & (char)0xc0) == (char)0x80` (`and #-64`, `cmp/eq #-128`).
  - `CHBList<CHBString>::operator=` (0x80b1208, copy and swap) is in a unit built with `-fomit-frame-pointer`.
  - Data in the asm tree's `.rodata` with no label of its own (`std::nothrow` at 0x93d5930, the variant format
    strings at 0x9489cd0) is the nearest label plus an offset, `*(const nothrow_t *)(nothrowData + 2)`: a `d_`
    name for the address itself is undefined at link time.
  - Tables in `.data` must not be declared `const`: a load from a `const` table moves above a store through a
    pointer parameter (`findChannelMapping`).
  - `CHBDmsStatementData`'s full constructor (`08315eb0`) takes `const int b`, its first stack argument: then the
    load of `b` is scheduled ahead of the `m_a` store.
  - An address held in one register by every `case` while the code after the `switch` reloads it from the pool is
    a dead first load, `int options = syncOptionFiles;` before the `switch` whose cases assign it again
    (`mediaSyncOptions`, `mme/CPMediaList.cc`): classic gcse replaces each case's load, and gives up after the join.
  - The asm tree's `mov.w` comments give the pool value in hex: `mov.w ...,r4 ! 120` before `hbAssertFailed` is
    line 288.
  - Two type tests that fall into one arm (`CHBVariant::formatText`) are `bool ok` set in an `if`/`else if`; `a ||
    b` on the type folds into a range check (`add #-5`, `cmp/hi`). `CHBDmsSqlViewQueue::add` needs `bool` flags:
    with `int` flags `!a && b && c` becomes `xor`/`and`.
  - `CHBDmsSqlViewQueue::process` keeps the list address in a register only through a `CHBDmsSqlViewList *views =
    &m_views` local, and the list holds `CHBDmsSqlViewBase *`: appending the derived pointer copies it into a
    temporary instead of making the parameter addressable.
  - An `hbAssertFailed` call in tail position that the firmware reaches with `jsr` and falls into the epilogue
    (the `CHBAddress` constructor) needs the `noreturn` declaration, which GCC 3.4 does not sibcall.
  - `CHBList<CHBEventHandler>::insert` tests the `new[]` result: the unit needs `-fcheck-new`.
  - `CHBStubBase::send` (0x806f2a0) declares `CHBStubClientList &list = m_clients;` at the top of its loop body
    and uses it for every call but the `clone` argument, which spells `m_clients`: classic gcse (the `-Os` variant)
    replaces that block's own `this + 16` with `list`, and two computations then reach the code after the loop,
    which recomputes it. The `at` address and `list` then rank into r8 and r10.
  - `CHBString::replace` (0x8078ccc) tests its copy loop as `notEnd(p) & below(count, n)`, two `int`-returning
    inlines: `&` of two comparisons is shortened to `bool` (`and`/`extu.b`/`tst`), the inline results keep it SImode
    (`tst r1,r2`). The range checks are nested `if` blocks with `return *this` after each, not early returns:
    no label then sits between the entry reload of `at` and the `insert` call, which reuses it.
- Harman's layermanager client (`lmgr/`, 0x85131b0-0x8513a8c) is the C of `src/ShowDisplayables` with the HMI flags
  (no `-fno-rtti` for C). This copy returns `LMGR_ERR_OPEN` when `pthread_key_create` fails (mutex still held) and
  times out after 20 s. Its two 64-bit constants are read through different labels (`d_09548762 + 2`,
  `s_09548750 + 28`): from one label GCC shares the base register.
- QNX's io-media graph client (`iom/devctl.c`, `iom/open.c`, `iom/graph.c`, `iom/graph_state.c`, the graph calls
  over `devctl`, with the qdb client in `qdb/`) is QNX
  GCC 2.95 `-O1 -fno-delayed-branch` with 32-byte aligned functions and labels after barriers. 2.95 names function
  sections after the C identifier, so these cannot be `split` sources: they are address objects, one per run of
  adjacent functions, and gas's `nop` padding to the next 32-byte boundary is part of the match. The error path
  comes first with `if ((err = devctl(...)) == 0) return value; errno = err; return -1;`.
- `CPAudiMMEQueryCatalog` (`mme/CPAudiMMEQueryCatalog.cc`) is the media player's DMS statement set: 240
  `CHBList<CMMEQueryPart>` members (32 bytes each, 20-byte parts of SQL text, argument, type and two flags) and a
  name map. The constructor is one basic block of 240 `reserve`/`append`/`insert` groups, generated from the asm
  (parts and `$name` strings in pool order); it holds SQL text only and runs no query.
  - `m_queries.insert(CHBString(name), &m_x)` binds the address to a `CMMEQuery *const &`: every such temporary
    keeps a frame slot of its own (240 slots), while the `CHBString` and `CMMEQueryPart` temporaries share one.
  - `insert` returns a value nobody uses. A call that returns one sets `r0`, so the later calls no longer depend
    on the `mov.w <spill offset>,r0` in front of it; with a `void` `insert` that load has more dependents than
    the `add r14,r6` of the slot address and sched2 issues it first in every group whose slot is past the
    displacement range. Check the return type of every callee in a long call sequence, used or not.
- `CGMmeDvdImpl`, its stub (`mme/CGMmeDvdStub.cc`) and the `CMmeApi` wrappers under the zone worker:
  - A stack-passed parameter that the firmware copies into a frame slot of its own at entry (`mov.l @(40,r14),r1;
    mov.l r1,@(4,r14)`, the slot behind the trace object) is a C++ reference: `getTitleChapter(unsigned long long
    &title, ...)` with `&title` handed to `mme_get_title_chapter`. The same function with pointer parameters reads
    the incoming slot. `updateReconnectLists` below shows the same copy.
  - The event value comes out of the payload by value: `unsigned long long data = p.data(); if ((int)data != -1)
    f((int)data);` keeps it in the argument register and copies it to r0 for the compare (`onEvent1010`); an `int`
    read of the low word lands in r0 and is copied to r5 after the test.
  - Reference locals declared first (`CGMmeDvdStub &stub = m_stub; const int &available = m_stub.m_108;`) give the
    address computations ahead of the first test (`onEvent2`), and a typed reference to the payload body
    (`const CEventWords &d = p.words();`) the `p + 8` base register next to `p` (`onEvent22`, `onEvent1009`).
    Stub fields read through an inline getter (`subtitleState()`) are addressed from the stub pointer, a direct
    `m_stub.m_11c` from `this`.
  - A temporary whose address is kept in a call-saved register across its own constructor (`CDvdLanguage(a, b)`
    in `onEvent1007`/`1008`) has an inline constructor that calls an out-of-line `set(a, b)`. With the
    constructor itself out of line the address is recomputed for the copy.
  - Two member stores after a varargs trace call with the stack adjustment ahead of them (`tst; add #4,r15; mov.l;
    bt.s; mov.l`) are an inline setter (`CMmeApi::setConnected` in `connect`); written in place the adjustment
    goes into the delay slot.
  - `int result = 0` sits where the firmware's `mov #0` is: before the trace object in `playGetOutputAttr`
    and `connect` (`int result = 1`), after `m_call = name` in the other wrappers, after `startCall` in
    `videoGetAngleInfo`.
  - The DVD list constructors `CHBList<CDvdSubtitle>(int)` and `CHBList<CDvdAudioStream>(int)` (0x83f3710,
    0x83f377c) run `hbListInit`, then `new T[m_capacity]` with a null check, store `m_data` and construct
    `m_default` last, ending in `jsr`/`rts`: explicit specializations `: m_data((hbListInit(this, capacity), new
    T[m_capacity])), m_default() {}` in `CGMmeDvdImpl.cc`, which needs `-fcheck-new` and
    `CHBLIST_CTOR_OUT_OF_LINE` (without the base's destructor the last call is a sibling call). The header's
    `m_default = T()` body constructs `m_default` first. The four `operator[]` are specializations there too.

- `CSGMmeInternalProxy::info` (0x8452d60, `mme/CSGMmeInternalProxy.cc`) fills the interface info on the first call
  and sets its "done" flag last in the source; set first, the flag store is scheduled ahead of the method table store.
- The `CMmeApi` constructor (0x8f95a20, `mme/CMmeApi.cc`) needs `boolName` (0x8f95a00, a static of the unit)
  declared `pure` and its stack argument declared `const unsigned b`.
- Two zeroed words in a constructor stored from different zero registers, the higher offset first, are one
  `unsigned long long` member (`CVideoWatchdogWorker` +56, `video/CVideoWatchdogWorker.cc`); two `int` members
  share one zero.
- Media player controller (`mme/CPMediaPlayerPresCtrlDefaultImpl.cc`, base methods in `CPMediaPlayerPresCtrlImpl.cc`):
  - Varargs trace arguments whose calls all run before the `add #-N,r15` while the field loads from their results
    come after it read the fields through inline `const int &` getters (`path[i].contentType()`,
    `setPlaybackFolderPath`); plain members interleave the calls with the argument stores.
  - A member at an offset past the displacement range read as `mov.w #off,r0; mov.l @(r0,rN)` where the plain member
    gives `add #124; mov.l @(28,..)`, and `mov.l @rN` where it gives `mov.l @(0,rN)`, go through an inline
    `const int &` getter (`m_player->random()`, `m_dvd->videoDomain()`).
  - Two switches on one field whose default warnings reload it switch on `update.id()` (inline `const unsigned &`)
    and print `update.id()`; with the plain member the default passes the index register (`onPlaybackUpdate`).
  - `CPlayPosition::m_id` is `unsigned long long`: handed to a `const long long &` parameter it makes the frame temp
    copies of `onPlaybackUpdate` and `onPositionUpdate`.
  - A `char text[200]` used after an `if` block is declared after it, so the block's `CPlayerStatus` takes the
    lower frame slot (`mmePlayState`).
  - Two `extern` declarations of one name with different `__asm__` labels compile silently with the later label:
    the code matches and only a pool word differs.
- Audio management controller (`mme/CAudioManagementPresCtrl.cc`): bases at 0 (11 slots), +108 (the DSI
  audiomanagement provider, `request*` at slots 5-10, the responses `stopConnection` ... at 11-17, `m_available` at
  +108) and +0x284 (`CAudioRouter`). The `request*` overrides of the +108 base are virtual (primary slots 17-22,
  after six placeholders), so GCC also emits `_ZThn108_` thunks; the firmware's sit in the pools of the preceding
  functions, and ours have no address and are dropped. Connection and sound requests map the connection with
  `findChannelMapping` and call the amplifier proxy at +0x3ac (`CSGAudioManagementProxy`) or the stub at +0x3b0.
  The sound requests come in through the `CSPHSoundStub` base at +0xe0 (`audio/CSPHSoundStub.cc`: request id
  `m_48` to vtable slots 28-68); its `_ZThn224_` thunks also sit in pools, so those asm files hold only pool words.
  - Volume requests: `findChannelMapping` maps `LC_WILDCARD` (2) to sink -3 (`eSRC_FOREGROUND`), source 0, and the
    proxy sends that pair. The audio-management server `CGAudioManagementDevCtrl` (`SetVolume` 0x8389eec,
    `IncreaseVolume` 0x8389fcc, `DecreaseVolume` 0x838a0b8 in `audio/CAudioMixerReqAV9.cc`) looks the pair up in
    `CLogicalSourceFactory::getLogicalSource` (+0x11c, 0x83801d0), which returns -2 for sink -3 without resolving it,
    and calls `CAudioManager` (+0x118) slot 9 (`setVolume`) or 15 (`addVolume`). `CAudioManager::send` (0x8380eec) and
    `setSetting` (0x838124c, `audio/AudioManager.cc`) replace -2 with `foregroundConnection` (0x8380e70): the first
    entry of the `CAudioVector` (+16, `at` 0x837e378) that `CAudioTable::isBlackSource` (+12, 0x837d37c) does not
    reject, e.g. `LC_MUMFP_AMP` (20). `CAudioMixer` (+20, `audio/CAudioMixerSetting.cc`) clamps the value and finds
    the amplifier sink with `CAudioChannels::sinkOf` (0x83856e0, `audio/CAudioChannels.cc`).
  - `!updateMixerControl(...)` adds `xor #1`/`extu.b`; the firmware's plain `tst`/`bf` is `if (...) { } else`.
- `CSoundSettingTable` (`audio/CSoundSettingTable.cc`): `audioChannelCount` must be `extern const` for the range
  checks to load it ahead of the prologue (`CAudioVector::state`, `audio/CAudioVectorRelease.cc`).
- `setDeviceIsReadyForPlayback` (0x879910c) declares `const int b`; with a plain `int` sched2 puts the `b` store in
  the trace constructor's delay slot instead of `mov r14,r4`.
- `CBTReconnect::updateReconnectLists` (0x8809a60) declares `const int result` and copies it into a local `int
  error` first: the copy gets a frame slot of its own at entry. Without `const` the copy folds into the parameter
  and the code reads the incoming slot.
- `CPMMETracksessionManager::isTracksessionSet` returns `1 - T` of an `or` of two `movt` (`mov r1,r0; subc r1,r0;
  add #1`) with no `extu.b`: `bool set = a || b; return set ? 1 : 0;` inside the outer `if`. An `int set` gives
  `negc`, the `||` in the `?:` adds an `extu.b`.
- `CReconnectListHandler::reconnectListsRestore` (0x88110e8): `ST_UNSPECIFIED = 1`; the UUID table search compares
  `entry->uuid != uuidOf(prof)` with `uuidOf` an inline returning `unsigned` (a plain `prof.uuid` narrows the
  compare and drops the `extu.w` of the first test), and the `mask & ST_TELEPHONY_HANDSET` tests are
  `bit4(mask)`, an inline `unsigned b = m >> 4; return b & 1;` (`shlr2; shlr2; tst #1`; the same in the function
  body gives `and #1; tst`).
- `CBthsCradle::getCounts` (0x8807a04): the `CHBTrace` sits in its own `{ }` block with `return count;` after it,
  which flushes the deferred `add #12,r15` of the six-argument `trace.info` before the destructor call.
- `CBthsCradle::onIoctrlResponse` (0x8808488): the firmware lays the "measurement settled" block out right after
  the early `return 0` and before the loops; `if (0) { matched: ...; return 0; }` after the early return and a
  `goto matched` in the loop gives that order.
- `~CBTCarInfoNotificationHandler` (D1 0x8808f98, D0 0x880909c): the first `detach` takes a local copy of `this`
  (`CBTCarInfoNotificationHandler *self = this; m_onOff->detach(self);`), the second `this`. The copy's base
  conversion has a null check that is deleted later, and its join keeps cse from giving the second `this + 44`
  the pseudo of the vptr store, so it is computed after the trace constructor (from r9, not r4).
- `CReconnectListHandler::addReconnectTask` (0x8810dc4): the skip test is `bool add = true; if (skip) {
  trace.info(...); add = false; } if (add) { ... }`, not `if (skip) ... else`. Code hoisting then leaves each
  arm its own load of the `info` address (the last `info` in r1 like the skip arm's); the `else` form hoists
  it into one spilled pseudo that reload gives r1 and then r2. Also `MAX_LIST_31 = 5`,
  `isNotService(...) & isNotService(...)` and `int skip = ...;` before the test.
- The `CBthsHmiCtrl`/`CBthsPhonebook`/`CBthsSMS`/`CBluetoothPresCtrl` forwarders (`bt/CBthsHmiCtrl.cc` and
  siblings) read the stub at `this + 20`: `if (m_proxy) return m_proxy->req(this, a, ...); hbAssertFailed(line,
  file); return 0;` for `int` ones, `if (m_proxy == 0) hbAssertFailed(...); else m_proxy->req();` for `void` ones
  (the assert is the `bf.s` fall-through, the stub call a sibcall). The line is the `mov.w` literal in hex. The
  array copy `if ((dst == 0 || src == 0 || n < 0) != 0) { hbAssertFailed(51, file); return; } while (n-- > 0)
  dst[n] = src[n];` is the 4-byte `hbListCopy` of each unit's list header, one file string per source.
- `CPBTTelephonyFactory`: its objects derive from a base with `static void *operator new(unsigned) throw()`
  (mapped to 0x807e738 in `asmtree-syms`) and a virtual destructor, so `new T(args)` null-checks before the
  constructor and `delete` calls slot 1; the class sizes decide whether `new`'s size argument matches
  (`m_4[N]` padding).
- `CSGBluetoothDevice::Resp_BSS_GAP_*` pass `cb->onX(b == 0 ? a : 4)` with the ternary inside the call: the
  vptr load then comes before the `const int &` temporary's store (`int value = ...;` first stores in both arms).
  A call on an embedded object (`m_cb.onX()`) is direct; go through a pointer for the virtual one.
- Parked in `bt/`: `CSGBluetoothApi::Call_BSS_GAP_ConnectionHistoryEntryRemove`
  (0x84823e0) and `CSGBluetoothDevice::requestRemoveConnectionHistoryEntry` (0x847ff28): the call's `delete
  handle` keeps its null test and `valid` stays a materialized `mov #0,r10; ...; mov #1,r10`, ours folds both
  (`int valid = 0; if (...) valid = 1;`, `? 1 : 0` and `!= 0` tried); the request needs the `this + 20` Api
  pointer in r8 where ours takes r12 (a local `api` pointer did not change it).
- `CBthsHmiCtrl` busy-gated requests (`bt/CBthsHmiCtrl.cc`, `gate*`): `if (gate->busy) { vcall; return 0; } gate->busy =
  c; return target(...)` with `HmiGate *gate = (HmiGate *)(self + 0x57c)` keeps the base in r2; the `== 0` first
  shape folds it into `0x588`. A string-copy variant returns early the same way (`if (busy) return 0;`). Parked:
  0x88290fc, 0x8829160, 0x8829330 (firmware hoists `mov r7,r6` above the branch and `mov r6,r3` for the forward
  arguments, ours leaves it in the proxy arm) and 0x8829224, 0x8829294 (stack argument in r3 and the two vtable
  offsets 0x134/0x124 loaded as separate `mov.w` constants, ours shares one base and the argument lands in r0).
  `CHBList(int)` of element types with a destructor and a constructor (0x882b550, 0x882b5c0) is `hbListInit` in a
  base constructor, then `m_data(new T[m_capacity])`, then `m_default` constructed, in a `-fno-optimize-sibling-calls`
  unit (`bt/CBthsHmiLists.cc`).
- `CPMMEPlayerPresCtrl` (`mme/CPMMEPlayerPresCtrl.cc`, vtable 0x95ec100, 124 primary slots): the header declares every
  slot as a placeholder `sN()` with the signature known so far, so a forwarder is `void sN() { sM(); }`; unmatched
  slots keep their `FUN_` label only when a body exists. The members it reaches are sub-objects at fixed offsets
  (`m_32c` embedded listener: its virtual call needs an inline `listener()` pointer, else GCC calls it directly).
  The sub-controllers (`+0x914`, `+0x19f8`, `+0x200c`, `+0x2618`) are `C_095fb50c_0`: `active()` picks one by
  `m_mode`, `initSubControllers` calls `C_095fb50c_0::vf2_095fb50c_0` qualified. A virtual call with a constant
  reference argument (`s40(0)`, `requestSetVideoFormat(5)`) stores the temporary after loading the vptr; a named local
  stores first. A callee reached through `@r0` returns `int` (`s121`, `CPMMESessionStore::save`).
- `tools/liftlist.py` writes `leaf/list_index.cc` (and `_nofp`): the checked `CHBList<T>::operator[]` instances
  (`hbListCheckIndex`, line 851 or 872), one `E<N>`/`L<N>` pair per element size.
- `media_list_small.cc` (split): `Log` plus a few `CPMediaList` helpers.
- The element getters of `CReconnectListHandler` (`getNextListElement`, the four per-stage getters,
  `getNextValidElement`) return `bool`, and the list masks go through `const unsigned &`
  (`WHOLE-BINARY.md` section 8).
- Bluetooth stubs (`bt/CSGBluetoothStub.cc`, `CSGBluetoothStubResp.cc`, `CSPHBluetoothStubSet.cc`,
  `CSPHBluetoothStubResp*.cc`, `CSPHBtPresCtrlStubResp.cc`) and the `CGBluetoothDevCtrl` forwarders:
  - Property setters are `if (m_state == 2 && field == v) return; field = v; notify(code);` with a sibcall `notify`;
    string and struct fields call `equals`/`assign` methods, and an `int`-returning `assign` (callee in `r0`) is needed.
    A field past displacement range gives `add #124`/`#64` plus the offset: a plain member, no sub-struct.
  - Response senders: `int client = findClient(id); if (client >= 0) { const int &address =
    m_clients.at(client).m_address; Msg *msg = new Msg(address, 0x200, id); <payload>; post(client, msg); }`. The
    `address` reference local fixes the `at()` result into r8 and the `new` result into r9. A payload behind `add #56`
    is a struct pointer into the message (`(Payload *)(msg->m_data + 56)`); a direct `msg->m_data + off` store
    does not give the `add #56`.
  - Mangled names in `asmtree-syms` count the class name length (`_ZN10CBTStubMsgC1ERKiij`); a wrong count compiles
    and `clscheck.py` reports every function as differing.
  - Proxy dispatchers (`bt/CBTProxyDispatch.cc`, five `CSG*/CSPH*Proxy` and `CSPHBtPresCtrlStub`): `if (!sender.equals(m_sender))
    { hbAssertFailed(line, file); return; } A *a = msg ? (A *)cast(msg, &tagA) : 0; if (a) { onA(a); return; } B *b =
    msg ? (B *)cast(msg, &tagResponse) : 0; if (b == 0) { hbAssertFailed(...); return; } onB(b);`. Two `if (msg)` blocks
    hoist the cast address into a register, the `?:` form reloads it. The same function shape (`FUN_080604b4` casts,
    `FUN_08072604` compare) probably recurs in other `*Proxy` dispatchers.

- DSI stub senders (`FUN_0806ee48` client lookup, `FUN_0806f404` send; tuner, audio, USB, media recorder stubs):
  `int client = findClient(id); if (client >= 0) { const int &address = m_clients.at(client).m_address; Msg *msg = new
  Msg(address, 0x200, id); <stores>; send(client, msg); }`, clients at `this + 16`, one message class per
  constructor (all mapped to one address in `asmtree-syms`). The `address` reference local decides which of r8/r9 holds
  the message; without it they swap. A second view of the message at `+56` (`msg->bytes()`) is a cast accessor declared
  before the `body` reference. Nested sub-object stores use a `Sub &s = msg->sub(off)` local, a payload `operator=`
  call a `*(P *)(msg->m_raw + off) = v` (declare the field type's `operator=` with its `__asm__` label).
- DSI message dispatchers of the stubs and proxies (67 instructions, two message types: `FUN_08073cb0(msg + 28, this + 52)`
  or `FUN_08072604(msg + 20, this + 20)` for proxies, then two `FUN_080604b4(msg, type)` casts) are `if (!matches(&msg->key,
  &m_key)) { hbAssertFailed(l1, file); return; } void *a = as1(msg); if (a) { h1(a); return; } void *b = as2(msg); if (!b) {
  hbAssertFailed(l2, file); return; } h2(b);` with `as_N` static inlines `m ? castTo(m, type) : 0` (a single `castTo`
  call hoisted into r10 with plain `if (msg)` blocks, and `if (b) h2(b); else assert` puts the handler before the assert).
  The same shape exists in about 190 functions of the binary, all lifted from the pool order: line numbers (`mov.w`),
  file string, then type and handler addresses.
- Change-notifying setters (`if (state == 2 && value == v) return; value = v; notify(id)`) of the tuner and audio
  presentation controllers read state and value through inline `int &word(int off)` accessors; objects compared with
  `eq`/`assign` calls go through `objT(off)` accessors evaluated twice (a `T &cur` local is shared, the firmware
  recomputes `this + off`).
- `CGAudioManagementDevCtrl` 0x838fbf0 (`postG`, `audio/CGAudioManagementDevCtrlPost.cc`) stores all four fields
  through inline `const T &` setters of the message's data struct, a real member at +56: that keeps `msg + 56` as the
  base of the byte at +128.
- Setters where the firmware recomputes `this + off` for the store, reads the value relative to the state's base
  register (`add #-60,r1`) or reloads a `mov.w` offset are plain members with an early return, `if (m_state == 2 &&
  m_value == v) return; m_value = v; notify(id);` (`tools/genplainsetter.py`, `hb/notifySetterPlain.cc`, 211
  functions with 0x9128d90, 0x9128dcc, 0x9128e84): the accessor form shares the address.
- Parked: the 26 functions that start `mov r2,r4`
  (`FUN_08084d62(r2, a, b)`, r2 an implicit input, 0x87dc240 and others) cannot come from C.
- Static initializers (`staticInit` of one trace info, `CAmpLC::global` and the like, `audio/staticInit.cc`,
  `video/staticInit.cc`): the asm file starts 4 bytes late (its `mov.l ..,r1; mov r4,r0` sit in the next function's
  island), so the C function takes the label of the real entry, `FUN_<address - 4>`; callers already refer to it.
- `CSPH*SA` setter family (`audio/CSPHSoundSA.cc`, `tuner/CSPH*TunerSA.cc`, generated from the asm): `if (!this)
  hbAssertFailed(line, file); op(p.m_a); if (lockStatus(&lock) == -1) { op(p.m_b); lockStatus(&lock); }`, the
  request struct a `const T &` parameter (a pointer parameter swaps r8/r9), `-fno-optimize-sibling-calls`. A callee
  with a constant 0 second argument (`FUN_087000d4`) takes one `unsigned long long`: `op(p.m_8)` with an `unsigned`
  field gives the `mov #0,r6`, a 64-bit field both words (`audio/saWriteWide.cc`).
- `CAmpLC` (`audio/CAmpLC.cc`) fields past displacement range are plain members; the mixer link is at `this + 64 + 4`.
- `CTVTunerPresCtrl` request traces (`tuner/CTVTunerPresCtrlRequest.cc`): byte arguments are `const unsigned char &`,
  a signed third one `const char &` (no `extu.b`), the error name is `errorName(const int &)`; `switch` bodies are
  emitted in source order (`requestSetEPGMode` writes `case 2` before `case 1`).
- Parked: `CVideoConnection` 0x8433564 (starts `mov r2,r10`).
- `CSGTelDevPhone` (`bt/CSGTelDevPhone.h`, `CSGTelDevPhoneReq/Resp/Evnt.cc`, `CSGTelDevPhoneApiCall.cc`) and the other
  `CSGTelDev*Api::Call_*` (`CSGTelDevApiCall.cc`: trace, message object from a per-API constructor, `send(lookup(name),
  a, &msg)`):
  - Requests are `trace.info(msg[, args]); m_api.Call_X(args, 0)` with the api at `this + 0x1d4`; a callee in r0 means
    an `int`-returning method. Pending ids live at `this + 0x27c` (`m_ids[n]`, `noRequestId` = `*0x9931fc8`).
  - The callbacks object sits at `this + 20` and its vtable is read by raw offset. `Resp_*` map the result through
    primary slot 0x1d0 and call callback slot `base + disp`: `char *vt = *(char **)callbacks() + base;` with
    `*(Fn *)(vt + disp)` (a plain absolute offset gives separate constants and no shared `r8`). The `Evnt_*` and
    `GetX` variants use plain `*(char **)callbacks() + off` (`add #64` plus `@(0,rN)` is the compiler's own split).
    `(result == 0 && gcf == 0)` tests merge to `or`; a second arm calls the same slot with a local `0`.
  - `bthsPBGet*Numbers*` (0x8836a70, `bt/CBthsPhonebookGetNumbers.cc`; its five siblings are in `bt/CBthsPhonebookState.cc`): the proxy at `this + 20` is a
    `char *` and both state reads are `*(int *)(s + off)`, with `int w` read first and `char *k = s + 104` before
    the tests; a struct pointer with members folds the second load into `p + 0x13c`.
    `HandleResp_*`/`HandleEvnt_*` of the `CSGTelDev*Api` (about 180, 46-349 insns: message getters `FUN_08f71190`/
    `08f71230`/`08f711dc`, local helper structs with constructor, converter and destructor, then a virtual call) are
    untouched.
  sub-object-reference form read the value from the sub-object too); the functions that start `mov r2,r4`
  are struct returns (`T f() { return T(a, b); }`, r2 the return pointer); the remaining ones with r2 as an implicit
  input (`FUN_08084d62(r2, a, b)`, 0x87dc240 and others) cannot come from C.
- Browser (`browser/`): `CSGBrowserImpl` forwarders call `browserImplCallXXXX(browserImplSub(m_sub), a)` (this + 996);
  the message-post family (`FUN_0839b3e4(this + 0x3cc)` queue, `FUN_083a8860(queue, 0, msg)`, check
  `83aa308(839c0b0(this + 0x3e4), a)`) is generated into `CSGBrowserImplMsg1.cc`. A `const int &` virtual argument
  from an int member makes no temporary: use an unsigned member. A trace scope followed by a virtual call needs its
  own `{}` block. `this + 124` setters need plain members, not `word(off)`. Parked: 0x8f694a4 (`@(0,r1)` store
  with 0xc0000004).
    `HandleEvnt_` Callwaiting 0x84af7dc, Clir 0x84af904, Suppservice 0x84b0074
    and `HandleResp_ReadSCA` 0x84a1eec (42 diff lines in every declaration order).
  - `HandleResp_*`/`HandleEvnt_*` (`bt/CSGTelDev*ApiHandle.cc`, `CTelDevApi.h`): `CHBTrace trace(&T); trace.info(fmt,
    gcf);` then the argument objects, a getter chain (`getInt` `FUN_08f71190`, `getArg` `FUN_08f71230`, `getString`
    `FUN_08f711dc`) and a virtual `Resp_X(values, gcf, x)`. Pass the value getters inside the virtual call so the vptr
    loads first. A two-fetch chain is `int ok = 0; if (c0) ok = 1; int good = ok != 0; if (!good || !c1) gcf = 1;`
    (plain `ok` folds through gcse); with three fetches only the last test uses `good`. Events start with `int gcf =
    0;`. The goto lifts in `CSGTelDevApiLift.cc` cover the irregular ones.
  - Enum parse/value helpers (`CTelDevEnumParse.cc`, `CTelDevEnumValue.cc`): `unsigned i` over the `{value, name}`
    table (`cmp/hi`), `m_4 = s; m_4.truncate(0)`. `Call_X(const T &a, int b)` with an argument: `lookup`,
    `handle->checkInt/checkStr`, `delete handle; handle = 0`, then `send` (`CSGTelDevApiCallArg.cc`). List copies
    `copyElems_*` (`CTelDevListCopy.cc`): 12-byte elements, assert line 51, element `operator=`.
  - Untouched: the `CHBList<T>::resize` family (shape of 0x84b9a9c), the 12-byte-element `CHBList` destructors,
    `CBthsSMS`/`CBthsPhonebook` 0x8830000, the `CSms*` FSMs 0x8970000-0x8990000, `CConMan`, `CBTTasks`,
    `CBTReconnect`, `CBTPersistenceData`, `CBluetoothPres*`.

## Upstream libraries

- zlib 1.2.3 (fetched into `.cache`, sha256-checked) links in C at 0x8f4c7e4 with `-Os -fdelayed-branch
  -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -ffunction-sections -fdata-sections`.
  `layout/MMI3GApplication.hnav.placement` is `tools/gcplace.py` output: the gc'd section layout from the entry points.
- IJG libjpeg 6b (decoder only, `jconfig.doc` as `jconfig.h`): `-m4a -Os -fno-regmove -fno-omit-frame-pointer
  -fno-delayed-branch -fno-strict-aliasing -ffunction-sections -fdata-sections`. `-m4a` only for the divide calls
  (`__sdivsi3_i4` clobbers r0/r1); the objects assemble as SH4. It came from one archive with libpng and Harman image
  code, pulled in over several passes, so it links as four groups (jpeg1-4 in `layout/MMI3GApplication.hnav.link`).
  Source-level `memset`, `memcpy`, `malloc` and `free` go to local copies (`layout/MMI3GApplication.hnav.jpegsyms`, by
  `-D`); struct copies GCC turns into `memcpy` still call the import.
- `jpeg-6b.patch` carries Harman's jerror and jmemmgr changes: `error_exit` without `exit`, `output_message` without
  `fprintf`, empty `emit_message` and `format_message`; jmemmgr with no `JPEGMEM` getenv and `size_t` as `long` (the
  size checks and pool arithmetic are signed).
- libpng 1.2.5 links in C as two groups, png1 (read side, archive order png, pngerror, pngget, pngmem, pngpread,
  pngread, pngrio, pngrtran, pngrutil, pngset, pngtrans) and png2 (write side: pngwio, pngwrite, pngwtran,
  pngwutil), with the libjpeg flags and `-D` symbols. Upstream png.h, the 2004 security patch
  (`libpng-1.2.5-all-patches.txt`) and Harman's `libpng-1.2.5.patch`; `NULL` is `((void *)0)`
  (`png_handle_as_unknown`'s `&&` folds to an `or`). `WRITE_FLUSH` stays on: its fields fill `png_struct` to 0x178.
  The strings go through `tools/mergestr.py` (the original's ld merged them across both groups, suffixes included)
  and `ZLIB_VERSION` and `png_get_libpng_ver`'s "1.2.5" point at the earlier asm copies `d_0977e46c` and
  `d_09779134` (`tools/extstr.py`). The patch drops `png_read_init`, `png_read_init_2`, `png_write_init` and
  `png_write_init_2`: their strings ("1.0.6 or earlier", the struct-too-small errors) are nowhere in the firmware,
  while `_3`'s are. Struct copies GCC turns into `memcpy` (`png_sig_cmp`, `png_write_sig`) call the import,
  source-level calls the local copy.
- libpng is built with `$GCC_3_4_4_SJLJ -fexceptions` (QNX's SJLJ compiler emits no `.eh_frame`, and `-fexceptions`
  stops GCC from tagging earlier same-TU helpers like `png_crc_finish` `TREE_NOTHROW`, letting `png_handle_sCAL`
  crossjump its `png_crc_finish` and `png_free` sibcall epilogues).
- libpng calls a second zlib 1.2.3 (pngz1-5 in `layout/MMI3GApplication.hnav.link`): the same fetched source under the
  libjpeg flags and `-D` symbols, `-DNOBYFOUR`, strings merged. Its globals get a `pngz_` prefix so they don't clash
  with the first copy. zutil stays asm: in the firmware its `z_errmsg` strings run "file error" to "incompatible
  version" and then "need dictionary", "stream end", while our cc1 and ld keep source order. `zcalloc`/`zcfree`
  (MY_ZCALLOC) are Harman's, in `zlib/zcalloc.c`: `malloc` plus `memset` after an overflow check.
- MD5 (`src/MMI3GApplication/md5/md5.c`, split per function) is in C except `MD5Transform` (0x8a74c64, 2448 bytes),
  which stays asm: Plumb's `MD5STEP(f, w, x, y, z, in[i] + K, s)` gives 2568 bytes (the firmware adds F, w, in[i], K
  in that order) and RFC 1321's `a += F + x + ac` order 2512; neither schedules the same.
  The step written `w = F(x, y, z) + w + in[i] + K, w = x + ROTL(w, s)` (or `... + x`) with `UWORD32 *buf, *in`
  locals gives 2440 bytes and the firmware's first instructions, but its registers are one higher (a, b, c, d in
  r13, r12, r10, r11 for the firmware's r12, r11, r9, r10): global alloc keeps the CSE'd `in[10]` load in `r9`.
  Without `register`, with `const` or swapped `in`/`buf` locals it is the same; through `ctx->in` directly 2420.
- QNX's flash MTD probe (`f3s/flash_probe.c`, 0x89f6a60: `f3s_flash_probe`, `flashcfg_setup`, `set_flash_config`)
  is the branch's 2.95 `-O1 -fno-delayed-branch`; its memory accessors (`f3s/mem_access.c`, 0x89f7320, eight leaves
  plus `write_value` and `send_command`) are `$GCC_2_95_3_QNX_NTO` (`-gcc=nto2.95`), which saves no `pr` in the
  leaves and does in the two callers. Both objects end in zeros, not `nop`s (`-nopad`). `F3S_BASETYPE` is 64-bit,
  `flashcfg` is the first `.data` word of C, and the flash list advances in one expression
  (`*flash_ptr = (f3s_flash_t *)((unsigned char *)*flash_ptr + (*flash_ptr)->struct_size)`): through a
  `flash_ptr_inc` local the sum is kept in a register and the loop test reads `@r1` instead of `@(r0,r2)`.
- QNX's libcache (`libcache/`, 0x93c29e0-0x93c2cdc) is the 2.95 of mme-becker's static QNX libc: the branch with
  `-O1 -fdelayed-branch`, the leaf `cache_flags` with `-fcall-used-pr`, so it is an object of its own
  (`cache_flags.c`, nop-padded to `cache_init`), and the two `msync` callbacks another (`cache_msync.c`, `-nopad`).
  With nto2.95 the argument copies (`mov r14,r5`, `mov r8,r4`) come after the callee's address load. Function and
  `257` are CSE'd across the two `confstr` calls only when their failures share one `return -1` (`||` chain,
  `goto fail`); the `CACHE_NOP` arm jumps into the write-back arm's `flags = 0x30000000` store (`goto nop`), and the
  `dlopen` failure's `return 0` is reached by cross-jumping only when written as its own `return 0`; the `dll_init`
  failure arm returns its saved `ret` (`return ret;`, with `if (dllname != 0) return -1;` after the `dlopen` block)
  so `jump2` cross-jumps it into `return -1` while keeping `mov r0,r11` in `bf.s` and `@r10` untouched by `reorg`.
- 0x89f0518-0x89f1130 is escrypt's SHA-1 and RSA (asserts name `Q:\\thirdparty\escrypt\src\sha_1.c` and `rsa.c`):
  proprietary, stays in asm. 0x89f1130-0x89f1840 (13 functions, S-box and inverse S-box at 0x9728384 and 0x9728490) is
  AES-256 CBC and by all signs escrypt's too (no string names it): same code style, `.text` and `.rodata` directly
  after `rsa.c`. It is not Ilya Levin's `aes256.c`: the key schedule, rounds and MixColumns work on 32-bit words.
- 0x89f752c-0x8c53fa4 is the ACCESS NetFront browser (`../browserlib/src/slim/noredist`, preferences `fMaxHistories`,
  `fNavigatorAppName`, ...): proprietary, out of scope. The QNX code in between (qdb, iom, f3s) is in C as whole objects,
  so its functions carry real names, not `FUN_`; a list of missing `FUN_` names wrongly shows them as asm.

## Bluetooth DevCtrl notes

- `CGBluetoothDevCtrl` request methods (`bt/CGBluetoothDevCtrl.cc`): `CGBluetoothDevListener *l = m_164; int ok = 0;
  if (l == 0) hbAssertFailed(...); else ok = isActive(); if (ok) l->listenN(a); else { trace.error(...);
  proxy()->notifyState(code); }`. Bodies whose `ok` is not a register need the `goto fail` / `done:` form.
- `requestEnableBluetooth` (0x8f876bc): the mode is the proxy's field, `proxy()->mode()` with `const int &mode()`
  on `CGBluetoothDevProxy` (offset 108) and one `proxy()` per use; `m_80` on `this` folds to `this + 84` + 44.
- Constructor 0x8f855c4 and destructors 0x8f85688, 0x8f85740, 0x8f857f8 (`bt/CGBluetoothDevCtrlClass.h`,
  `CGBluetoothDevCtrlCtor.cc`): bases at 0 (60 slots with the derived class's), +20 (63 slots) and +0x154, a
  member with constructor at +0x180, `m_158(a)` and nine zero members in the initializer list; the `42` goes to
  its own global at 0x9d76b90, not `traceDevCtrl + 12`. The `_ZThn340_`/`_ZThn20_` thunks follow D2 and D1.
- Round bt18 (`CSmsFSM*18.cc`, `CBths*18/19/20.cc`, `CBTCallback18.cc`, `CGBtDev18/19.cc`): shapes that matched: `const int &` getter for
  `@(r0,r1)` loads, `int w = v;` to pin a callee-saved copy, separate `char`/`int` zero locals, `memset` declared through
  `__asm__("FUN_..")` so it is not inlined, raw vptr slot calls. The `CBthsSMS` constructor 0x883080c
  (`bt/CBthsSMSCtor.cc`) is a two-base class (`Base(0)` at 0, a listener interface at +4, 105 primary slots) with
  `new` of the timeout object and the by-value `apply(config)` in the body.
- Bluetooth list templates (`bt/CBTLists.cc`, `CSGBluetoothApiLists.cc`, `CBSSEnums.cc`, `CBSSFactory.cc`,
  `CGBluetoothDevCtrlTestSinks.cc`, `CSGBluetoothDeviceDtor.cc`, `CSGBluetoothDeviceCtor.cc`,
  `CSGBluetoothApiBase.cc`) are matched; the `CSGBluetoothDevice` constructor is `CSGBluetoothApiBase(new
  CBSSClient(CHBString(thread), CHBString(name), CHBString(bssHost()), bssPort()), CHBString(api), 1)` with a
  `throw()` class `operator new` and `d_09cdcac4 = 42` in the body. Parked:
  - Large and untried: 0x847ff28, 0x84823e0, 0x8480864, 0x8480c50, 0x8480f3c, 0x8481294, 0x8481aac, 0x8481c3c,
    0x8481d70, 0x8481ff8, 0x8482114, 0x8482dc8, 0x84831fc, 0x84832fc.
- Static initializers: C name is the asm label minus 4 when the body starts `mov.l r8; mov.l r9; cmp/eq r1,r5`, and
  the exact address when it starts `mov.l r8; mov r4,r0` (multi-info bodies). Shape: `int k = 0xffff; int g = priority
  == k && initialize == 1; if (int c = g) init(...); g = priority == k && initialize == 0; if (int c = g) fini(...)`.
  Event-with-creator registrations take the creator function pointer.
- A cast bound to a `const T &` parameter gets its stack slot after the named locals (fixes frame layout); a callee
  declared `int` instead of `void` makes GCC call through r0.
- The `CPAudioManagementDevCtrl` `setAttribute*` family (`audio/CPAudioManagementDevCtrlAttribute.cc`): `if (src ==
  -1) warning(noSource); else if (!findMapping(...)) warning(noMapping);`, then the `info` trace and the send on
  every path, also after the "no source" warning.

## CHBList instances and iPod

- `hb/hbListCopyInst.cc`, `hbListResizeInst.cc`, `hbListReserveInst.cc` and the `*Inst2.cc` second rounds
  (`tools/genlistcopy.py`, `genlistresize.py`, `genlistreserve.py`): the `hbListCopy<T>`, `CHBList<T>::resize` and
  `reserve` instances, one function per element type read from the asm (size from the `shld`/`mul.l`/`shll2` scale,
  `operator=`, constructor and destructor addresses from the pool, a file string per original source). Element copies
  are `operator=` (some need `void operator=`), plain scalars, `__movstrSI12_i4` (12-byte POD) or `memcpy` (`struct {
  int m[N/4]; }`). Run them with `GEN_ONLY` listing the addresses no source mentions yet. Still in asm: ~94 copies (a
  second operator= taking spilled locals, memcpy copies that fold the element offset), ~24 resizes and the `reserve`
  functions with a second constructor, and the `insert`/`remove`/`squeeze` instances.
- `hb/hbListInsertInst.cc` (`tools/genlistinsert.py`: plain element types only; the constructor/destructor ones differ in
  the pool order), `hb/dsiDispatchInst.cc` (`genlistdispatch.py`: all 369 two-cast message dispatchers, with the
  handler-less first cast `if (a) return;`; a file literal without an `s_` symbol is `d_<addr>`) and `hb/dsiStubInst.cc`
  (`genliststub.py`: the stub senders with no payload, one word payload (`msg->word(off)` or `sub(B).m_w[k]`) or two
  `const int &` words). `hb/dsiStubPayloadInst*.cc` (`tools/genstubpayload.py`) interpret the code after the message
  constructor into stores (`int`/`unsigned char`/`unsigned short` payloads as `const T &` parameters, `sub(B)` base from
  the first `add #B` or `mov.w` constant) and `operator=` assigns (`__movstrSI12_i4` for 12-byte structs) and try
  absolute `msg->m_raw` offsets, then a sub-object base. About 100 senders are left (two objects behind a spilled
  stack argument, `fmov`, `mov.b @rN+`, mixed `mov.w`/`mov.l` bases, byte stores before a call).
- `hb/factoryInst.cc` (`tools/genfactory.py`): the `T *create(args) { return new T(args); }` factories (class
  `operator new(unsigned) throw()` mapped to 0x807e738, an incoming-argument `int` constructor); about 340 candidates
  remain, mostly factories that return a base sub-object (`mov #N,r0` null path, `add #N,r0`).
- These files are generated from the asm and match function by function; delete a function from them when it is matched
  by hand elsewhere (duplicate symbol).
- `CSGObjectAccessDevice` (`media/CSGObjectAccessDeviceResp.cc`, `Req.cc`, `Empty.cc`; `tools/genobjaccessresp.py`,
  `genobjaccessreq.py`): the callback handlers are `if (msg == 0) hbAssertFailed(line, file);
  callbacks()->resumeRequest(msg->m_4); char *vt = *(char **)callbacks() + base; int code = err ? 5 : *val;
  (*(Fn *)(vt + slot))(callbacks(), &code ...); if (msg) delete msg;` with a function-pointer typedef per handler; the
  requests `new Req(callbacks()->newRequest())` then the api call at `this + 136`, which goes through `r0` (an `int`
  callee) when it takes a fourth stack argument.
- `CSGExternalMediaPlayerDevCtrl` (`media/CSGExternalMediaPlayerDevCtrlResult.cc`, `Signal.cc`, `Queue.cc`, `Names.cc`):
  the `devctl` result senders compare a 12-byte key as `long long id` plus `int` (`key.m_id == x.m_id && key.m_c ==
  x.m_c`) and deliver through `FUN_08c75724`; the event name lookup is an `if`/`else if` chain into a `name` local
  (a `switch` gives a range tree).
- iPod (`mme/CPIPodCtrl.cc`, `CPIPodData.cc`, `CPIPodAutoplay.cc`, `CPIPodListHandling.cc`, `CPIPodSkipFolder.cc`):
  the `CPIPodCtrl` slots use `CPMediaSubCtrl`'s order; the 44/32/52-byte list elements carry a `CPlaylistEntry`.
  Parked: `CPIPodCtrl::reset` (0x878a578: ours schedules the `entry` stack store before `mov r8,r5`, so the call address
  takes r1 where the firmware has r0; every spelling of the local gave the same).
- Bluetooth leftovers (`bt/CBTEmptyHandlers.cc`, `CBTFactoryInst.cc`, `CTelDevPostInst.cc`, `CTelDevRespCbInst.cc`, `CSGTelDev*Inst*.cc`, `CTelDevReqFwdInst.cc`, `CTelDevResultMap.cc`, `CTelDevTriple.cc`, `CBthsSMSMisc.cc`, `hb/hbListReserveBtInst.cc`; generators `tools/gen{factory,callarg,respcb,post,handle,handle2,vfwd,reqfwd}.py`, `clsdiff.py`).
  Parked: `CBthsPhonebook` list updates 0x8837254..0x88374e8 (vcall slot 0x1b0, r0/r1 swap); post forwarder 0x84910ac (stack/register permutation);
  `CGBluetoothDevCtrl` 0x8f8685c, 0x8f86b88, 0x8f87c60, 0x8f88080, 0x8f883b4, 0x8f88ba8; 0x8419468, 0x841874c, 0x8418710.
- audio/video/tuner leftovers (`tuner/CTVTunerPresCtrl*.cc` with the `CTVTunerPresCtrlV.h` 64-slot view, `video/CVideoConnection*.cc`,
  `CVideoManagerEvent.cc`, `audio/CAmpLC*.cc`, `CSGTextToSpeech*.cc`, `CAudioMixerMore.cc`, `CAudioChannel*.cc`): each file
  declares its own local class view. Parked near-misses, schedule or register differences only: `CAmpLCStatus` (StatusMute,
  StatusMixerLevel), `CGTelAudioHandlerMic`, `CSGTextToSpeechDevice` Resp variants, `CSPHAMFMTunerSA`, `CVideoConnection` Vwd,
  `CVideoControlInterface` convert functions.
  Round 5 (`tuner/CTVTunerPresCtrl{Triple,Pair,Misc,Assign,Lists,View,Find}.cc`, `CTVTunerPresCtrlConv.cc`,
  `audio/CAMDevCtrlFwd.cc`, `CAudioMixerGet.cc`, `CDiagnoseSpeechReq.cc`): value converters are `int mode = 0; switch (v)
  {...; default: mode = 0;}` (a case that maps to 255 gets its own arm; the first load needs `int value = v;` for the 7-case
  one).
  A sub-object at `+124` with a manager pointer at `+28` (`CAMDevCtrlFwd`): `char *base = sub().m_mgr;` first, then the
  request temp, gives the firmware's order. Struct returns (`r2`) are `T f() { return T(a, b); }`; the constructor needs its
  `C1` name in `asmtree-syms`. Parked: 0x89b2804 (tried earlier), 0x89b318c, 0x89b3608 (`s4(3)` / `s4(state)` arms: the state copy
  is stored to the frame before the test in the firmware), 0x89b3cf4 (state load into `r0` before the pair copy), 0x89b4d04
  (`m_3c4` stored twice around a `mov.l @(r0,r8)` in the firmware, ours folds the offset), 0x89b5ddc (`movt` into the return value in the `bt.s` slot, ours takes r9 and pushes it),
  0x89b2324/0x89b3794 (not tried), 0x8363a3c, 0x8363a78,
  0x8363ba8, 0x8363b78, 0x8363d74 (request struct built after the base pointer in the firmware, ours before), 0x89b9cc0 (hex dump: the firmware
  reads the count at `+144` as `mov.w 0x90,r0; mov.l @(r0,r12)` in the loop, ours hoists an `add #124` base, and `n`/`i`
  are swapped; a `self + 128` base for the entry read tried).
  Also parked: `CHBList<12-byte>::remove` 0x8788a10 (firmware takes `&m_data[i]` before
  `&m_data[j]`, `base + r6` in the delay slot; struct, pointer and temporary spellings all keep the `j` address first).
- iPod notes: a pointer to a member function is `{pfn, delta}` with the virtual bit in `pfn & 1`: spell it as raw
  `unsigned m_fn; int m_delta` and an explicit `(fn & 1) ? *(vtable + fn - 1) : fn` call (0x878f208, 0x87b7724), a
  `pmf` member emits `xor #1` instead. A field read through a sub-object at a smaller offset (`add #116` then `@(20)`)
  needs `Sub *s = &obj->m_sub;` as a local, else the offset folds into `124/12`. A handler that calls without a tail
  jump (`jsr` then a shared epilogue) is built with `-fno-optimize-sibling-calls` (a second file with that flag). A
  by-value struct returned through `r2`, a sorted-list element built as a temporary (`list.indexOf(*(Elem *)&Key(a, Buf()))`)
  keeps the key before the temporaries it takes in its constructor.
  `0x878fd64` (index select with trace): ours keeps `*index` in r9, the firmware loads it into r6; early `return` and
  `else` spellings give the same registers.
- DMS query and result-row handlers (`mme/CPMMEPlayerFolderCtrl{Done,Sel,Query,Select,SelectId,SelectFirst,SelectMode,Add,Scan}.cc`, `CPMMEPlayerDBLCtrl{Select,Row}.cc`, `CPMMEPlayerQueryArgs.cc`, `CPMMEPlayerPresCtrlModeTrace.cc`): each file declares its own `CHBVariant64` (`C1x` 0x8328da4 from a `const long long &`, `C1Ei` 0x8328d14, `C1Ejj` 0x8328e10 as `(lo, 0)`; a zero-extended `unsigned` argument is `(unsigned lo, unsigned hi)`) and a facade view whose slot 2 is `selectQuery(listener, sql, 0, -1, 0, 0, &key, -1)`. A `CHBString` built in the argument list (`selectQuery(this, CHBString(sql), ...)`) loads the receiver before the string constructor. Row handlers take the 12-byte `Row`, `Variant get(col)` (struct return in r2) and `rs->row(i, row)`; a `const int &` parameter bound to `row.get(0).toInt()` keeps the temporary `Variant` alive until after the call (destructor after the call), and an `Id` parameter taking a copy of a member (`CPMMEDblId id = m_x; f(id)`) gives the stack copy. A `long long` ID compare is `id != m_current` (parameter first).
- iPod/DMS leftovers parked: `085e525c` (`tick`: the firmware stores `m_count` in the `bt.s` delay slot and zero-extends into r6; every `m_count` spelling gives `extu.w r2,r2` and no delay slot), `085e54f4` (same counter shape), `087c2bdc` (pmf delegate with `m_id != 0 && id == m_id && m_obj != 0`: the firmware keeps `fn` in r7 with `mov r2,r7` in the `bt.s` slot, ours r2), `08814754` (`mov #1,r6` hoisted into the `bf.s` slot above the other arguments).
- Generators of the USB/HDD round (all keep only matching functions; run with `GEN_ONLY`/an address file inside `nix develop`):
  `tools/genstaticinit.py` (trace/event info static initializers `staticInit<addr>(initialize, priority)`, label = address - 4;
  `hb/staticInitTraceAll.cc`, `staticInitEventAll.cc`), `genstaticevtime.py` (`CEvTime` static objects, 194 of 428;
  `hb/staticInitEvTimeAll.cc`), `genifver.py` (`CInterfaceVersion getInterfaceVersion()` returns, `hb/CInterfaceVersionAll.cc`),
  `genproxyget.py` (`get<Interface>Proxy(name)` into `hbGetProxy`, `hb/hbGetProxyAll.cc`), `genproxyreq.py` (CHBProxy request
  methods: track call 0x8094130, message factory, payload, send 0x8093164, `hb/hbProxyReqInst.cc`), `genproxysend.py` (message
  senders ending in a `jmp` to 0x8093164; byte/short stack parameters go through `const T &` inline setters, a `-fno-optimize-sibling-calls`
  variant for the rest; `hb/hbProxySendInst*.cc`), `genassertfwd.py` (`if (!(p = this[n])) hbAssertFailed(line, file); else g(p, ..)`,
  `hb/hbAssertFwdInst.cc`), `genattrset.py` (attribute setters that set a flag on success; body variants A/D/C by return shape,
  `hb/hbAttrSetInst*.cc`). `tools/asmindex.py out/asmindex.pkl` must exist for `genfactory.py`.
  Left in asm (whole binary): about 230 CEvTime initializers, 180 proxy request/payload senders (spilled stack payloads),
  100 hbListCopy (80 resizes with a second constructor, 107 reserves, 280 `cdo` inserts), hbAssertFwd with a second argument shape.
- Parked in `hdd/`: `CHddMgrIntImpl`-area setters 0x853bca0, 0x853bcdc, 0x853be30, 0x853be70 (state test `== 2`, compare, store, `notify(id)`:
  the firmware recomputes `this + 0x1ac` after the branch, ours keeps one `mov.w` in r0 whichever way the members are spelled).
- Parked in `usb/`: 0x89c1926 (`CUsbByteInt` equality: the firmware loads `a`, then `b`, but compares `b == a` in `cmp/eq r2,r1`; the `a == b` spellings swap the loads or the compare).
- Bluetooth leftovers parked: the gate-proxy forwarders, the 19/18-instruction
  `0848374c`/`08483864` functions (read caller registers), the 37-instruction `08481430` family, the `084838a8` PTMF invokers,
  the 107-instruction `0881b060` family, the per-class `0897xxxx` FSM functions and the `0x883` BTHS handlers not generated.
- `0848374c`/`08483864`/`08481558` are r2 struct returns (12-byte struct), not caller-register reads; the `084838a8` PTMF invokers match with the ternary fn expression.
- Bluetooth `bt/` FSM round: the `0881b060`-family triggers (14), dispatchers `0881b96c`, `089734e0`, `0897553c`, `08979e18`, `transition()` copies and `staticInit` pairs are in C; `08976b64`, the larger `0881cf30`/`0881cc38` families and the `0881a91c`/`0881aa1c` constructors/destructors, the `0897xxxx` per-class bodies and the `08f8` big handlers stay in asm.
- Bluetooth `bt/` handle/dev-request round (`CBTHandleChain.cc`, `CTelDevEnumParse2.cc`, `CBTDevReq.cc`; generators `tools/genbthandle.py`, `tools/genenumparse.py`): parked the Call_N-check family and the new-Req Call family (`0849305c 0849314c 08493248 0849333c 08493608 084936e4`).

## Stub notification-request handlers

`tools/genstubnotifyreq.py` emits `hb/stubNotifyRequestInst.cc`: the 219 generated HB stub handlers that call
`FUN_0806f5a4` (the attribute ids a client registered) and `FUN_080616a4` (client-list remove). Kind 0x104 drops a
disconnected client (`int ids[N]`, then `last(id)` for each id nobody else listens to), 0x102 unregisters, 0x101
registers and sends the value: `case -2` the stub's `value()` (vtable slot 3) through `FUN_0806e900`, every other
`case 0xc00000NN` `if (m_sK == 2) m->m_data.setK(m_vK)`. The generator decodes the case tree by emulating the
compares (and `mov.w`/`braf` far jumps), walks each case body for the state, value and message-field offsets, and
keeps the matches (216).
- The "any process" clients come from inline factories with a named `CHBProcess process;` local that return
  `CHBStubClient(id, -1, process)` by value: `anyClient(ids, i)` (array and index, `ids[i]` read inside) in the 0x104
  loop and `CHBStubClient any(anyClient(msg.m_attr));` (by-value id) after it. Written as `CHBStubClient(ids[i], -1,
  CHBProcess())` the two temp addresses swap r8/r9 once `ids` is past 127 bytes, the `&ids[i]` arithmetic comes
  before the process constructor call for two ids, and the second `CHBProcess()` temporary lands at +32 for +36 for
  three.
- The stub's value fields mirror the message's data struct at +56 (stub offset = message offset + 52); states are a
  separate block of ints. The value is set through an inline setter of the data struct (`m->m_data.setK(v)`): the
  firmware then keeps `msg+56` as a base for offsets past 60 and reloads `this+vo` for each value.
- Value types: `int`/`short`/`char` copied inline, word-by-word POD structs, `memcpy` (byte-aligned POD) and
  `__movstrSI12_i4` (12-byte POD) copies, and an out-of-line `operator=`: called through `r0` it returns a
  reference, through another register it is `void`. Fields sharing one `operator=` share one type, or the
  firmware's CSE of the function address is lost.
- `switch` on `unsigned` attribute ids (`cmp/hi` in the tree); the attribute temporaries are `unsigned id = msg.m_attr`.
- The walker seeds each case body with the constants the tree leaves in r8 and up: a `mov.w K,r9` in a tree delay
  slot is the case's `this + K` base (`add r10,r9`). `float` fields are `fmov` copies. A vtable slot can come from
  `@(r0,rN)` with the constant in either register, or from an `add rK` of a frame offset that GCC reused as the slot
  offset. Past 127 ids the capacity is `0x104 - K` (`add #-K,r1` after the 0x104 compare constant).
- Three handlers are the generator's output with a value type edited by hand (`hb/stubNotifyRequestStructs.cc`,
  `hb/stubNotifyRequestNoFp.cc`):
  - `08168324`: attribute `0xc000000b` assigns its value over the start of the data struct (`operator=` with
    `msg + 56` as the destination, overlapping the other fields): its setter is `*(V *)this = v`. Its two-word
    value is copied word by word through two base registers (load, store, load, store): a struct of two `int`
    with an inline member-wise `operator=`; `int m_0[2]` is one 8-byte move that loads both words first.
  - `08d2a77c`: `fmov @r1+,fr3; fmov @r1+,fr2; fmov fr2,@r2; fmov fr3,@-r2`, twice, is a struct of two `double`
    with an inline member-wise `operator=`.
  - `08c892b8` (`-fomit-frame-pointer` module): an 84-byte value with an inline member-wise `operator=`. Two words
    loaded before either store are a two-`int` struct member, a new pair of base registers at `+44` is a nested
    struct of four `int` with its own inline `operator=`, and `@(0,rN)` on a base of `+64` is a direct member at 64
    (a nested struct there gives `@rN`).

## Audio, tuner and CSPH/DAB stub generators

`tools/gensph*.py` emit the `*AV6.cc` sources under `audio/` and `tuner/` (CEvTime static initialisers, factories, setters,
trace forwarders, create/destroy/handle, ctor/dtor, constant getters, post tests); each keeps only functions that match.

- Constant getters need `-fno-omit-frame-pointer`; the D2-style dtors need `-fno-optimize-sibling-calls`.
- Constructors and destructors take their address from `asmtree-syms` (`_ZN9T09071224C1Ei=...`, prefix is `len("T"+addr)`).
- A static initialiser's C label is its asm address minus 4; grep for that label before defining one.
- `&(x = 0)` as an argument moves the store into the jsr delay slot; a `switch` gives the `shld`/`tst` bit tests.

Parked:
- `audio/mixerQueuePost.cc` (0x83634e8, 0x8363578): the mixer pointer is a `register ... __asm__("r0")` local as in
  `traceAV19F.cc`, the "not ready" value an `int` handed to a `const unsigned &` parameter (a temporary filled in the
  else arm only). 0x8363578 posts a `CEvTime()` whose inline constructor calls the out-of-line `now()`: an argument
  with an inlined call is evaluated before the others, so the queue is a `CMixerQueue &queue` local and the kind an
  `int kind = 0;` local declared ahead of it. `audio/mixerRequestBuild.cc` (0x83641e0, 0x8364418) follows `FsmAV19B.cc`.
- The 71-instruction SA attribute requests (0x9092cc0 and 17 more, `tools/gensarequest.py`, `audio/saRequestFlag.cc`) are
  built with `-fno-gcse`: `int value = p->m_0; info(fmt, name(), value, flag ? on : off); M m; m.m_p = p; m.m_code =
  flag ? 0x9000 : 0x9001; m.m_id = id(); m.send();`. With gcse the three `&m` computations become one register
  and `m.m_p` is stored through it; without it combine folds the first use into `@(8,r14)` as the firmware has it
  (cse cannot: it never folds `(r14 + 4) + 4`, two equal power-of-two constants). `090ac75c` (`audio/respNoGcse.cc`) is
  `genresp2.py` output with the same flag.
- The 77- and 79-instruction variants with a message constructor and destructor (0x9098b4c, 0x90b1120, the five with a 0x370 frame and 19 more,
  `audio/saRequestFrame.cc`, same generator): the trace and the message are one frame struct `struct { Trace trace;
  M m; } l;` with explicit `init`/`fini` calls, `M &m = l.m;` used for the calls and `m.m_id`, and `l.m.m_p = p;
  l.m.m_code = ...` written through `l`. The member stores then expand as `fp + 8`/`fp + 6` while `&l.m` stays one
  pseudo in r8 from the constructor call on. As a plain `M m;` every access expands as `(fp + 4) + n` and cse
  shares the constructor's register.
- 0x90c5ce8 (81-insn handle family), the 374-insn switch handlers (about 45), 0x89b3794 and the other large 0x89b functions.
- Generators of the 2,6k-function round (match-only; `hb/*All*.cc`, `hb/*Inst2..5.cc`, `leaf/*_2.cc`, `leaf/*_4.cc`): `genlistinsert.py`, `genswitchname.py`
  (jump-table string switches), `gentraceonly.py`, `geneq.py` (pair equality with `movt`), `genassignswap.py` (copy-swap `operator=`),
  `gengetstring.py`, `gentmpcall.py`, `gencondcall.py`, `genfactory.py`, `genstaticevtime.py`, `genleaf2.py`, `liftstraight.py`/`liftgoto.py`.
  A pruned asm file that starts 4 bytes late is a static-init leftover already covered by a matched function: regenerating it gives a
  duplicate-`FUN` link error. Scan new files for `.section .text.FUN_*` names defined twice before registering.
- Parked in `usb/`, round 2: 0x89c23d8, 0x89c247c (equality, r6 against r2), 0x89c2aa8.
- Parked: setters with object values compared through `eq`/`assign` calls;
  about 95 hbListCopy and 200 insert instances with inline-constructor vptr elements.
- Generators of the static-init and instance round (`tools/genstaticpair2.py`, `genfactaddr.py`, `genstreamlist.py`, `genstaticmulti.py`,
  `genlistdtor2.py`, `genassignlw.py`, `gencopyctor.py`, `gendefctor.py`, `genlocalstatic.py`, `genassignplain.py`, `genlockedser.py`,
  `genproxyctor.py`): each keeps only functions clscheck matches. A CHBProxy ctor needs a derived class with an out-of-line virtual over the
  base ctor, with `_ZTV` mapped to vptr-8 in `asmtree-syms`.
- `tools/genmsgpost.py` (`hb/messagePostInst.cc`, 114): the 0x838deb4 message-post family, `m = create();
  m->m_data.m_0 = this; Data &s = m->m_data; s.m_8 = b; s.m_4 = c; s.m_12 = d; m->m_4 = e; m->post();` with `const int e`.
  The source stores `this` first; sched2 moves the three stores through `s` ahead of it.
- Parked: 0x9077e78 `r6` equality family (about 20), 0x8344798 array equality (10; original folds the
  call with `subc/not/and` and tests `a!=0, b!=0` with `tst`), about 20 local-static leftovers (string pointer register swap), 10 locked-serialize
  variants with a 3-arg op, 4 proxy ctors.
- Bluetooth round 13 (`bt/CBTTraceLeft.cc`, `CBTSmallLeft.cc`, `CBTSmallNosibLeft.cc`, `CBTSmallTraceNosibLeft.cc`, `CBTCountLeft.cc`, `CBTListTraceLeft.cc`, `CBTSyncCopyLeft.cc`, `CBthsSMSProxyLeft.cc`, `CGBluetoothDevCtrlLookup.cc`): a callee declared `int` instead of `void` calls through `r0`
  (the `FUN_08737d6c` copies); the `CGBluetoothDevCtrl` lookup handlers are `trace; getArg(cmd, arg, local)...; findDev(key)` with `info`/`warning` arms
  (`const int t = a` for a `const int &` argument, `v != 0` into `negc`, `unsigned char` parameters for `extu.b`).
  Parked: 0x88393cc, 0x89847e0 (`mov.w 0x8c` + `@(r0,r1)` field load folds to `add #124`),
  0x8970b60 (`get(...)->m_118` folds into `add r8,r0`), 0x8972b3c, 0x898fa08 (`@(0,r8)` slot call), 0x89850b0, 0x898ff98 (`mov.l @(44,r9),r9` in the `CHBString` constructor delay slot), 0x8971268 (the `0x81`/`+16` code keeps `r0+24` in r9 from the load). The `08973a60`-style `staticInit` leftovers are covered by `hb/staticInitEventAll.cc`.

## Engineering access, HDD and USB round

`eng/` (generated from the asm, each file keeps only functions that match; sources `eng/*.cc`):
- `tools/genstaticmulti.py`: multi-call static initializers (`priority == 0xffff && initialize == 1/0`, guard recomputed where the
  firmware emits a `movt`; label = address, or address - 4 unless the body starts `mov r4,r0`). 49 of 50.
- `tools/gentypeswitch.py`: engineering request handlers `trace; switch (msg->type)` with arms 11, 12, 1 (that arm order) and a
  default warning; self/msg registers read from the prologue.
- `tools/genfieldreset.py`: `trace; one log call; constant stores into self (+K)`.
- `tools/genfamily.py <template.in> <out.cc>` (templates in `tools/famtpl/`; `tools/genlistdtor2.py` is the plain-element list destructor variant): every asm function with the same mnemonic sequence as the template's `//@family`
  address gets the template body (`@@expr@@` over `A`, `I<k>` first integer of instruction k, `P<k>` pool entry k); `//@shared-begin`
  blocks, `//@syms` and per-member `//@msyms` feed the asmtree-syms. Used for the CIOC `requestWrite*` families (trace, key
  `const unsigned long long &`, vcall with `const int &` temporaries), `CHBList` stream in/out, `CHBList(int)` with an element ctor
  and dtor (the dtor makes `new[]` store a cookie), `new Msg(tmp, kind)` factories, sub-object forwarders.
- Parked (still asm, tried): 0x8905970 family (`unsigned long long` -1 at +60 and an int at +68: the firmware keeps two registers for
  -1 and orders the stores around `mov #0`; five spellings), the D0 deleting destructors of the CIOC classes (0x89202d0, 0x890521c,
  0x8905ce4: need the class skeletons), the `0852ee0c` four (`add r1,r4` with no `r1`: tails of functions that start earlier),
  0x852c11c-style message senders with a spilled stack payload, 0x853a590 and 0x89c2074 (`new M(..)` then a store and a sibcall: the firmware hoists both argument moves above the store, ours keeps them behind it).
- Left: HDD 188, engineering access 379, USB 64, mount job 5, SGX 7 untried or parked in asm. They are the per-class bodies of the
  CIOC/CEngineeringAccess classes (about 65 vtables: `classdb.py` shows the slots), the 100+-instruction trace handlers, the
  hbListCopy/insert/setter families listed above and the `CHddMgrIntImpl` setters.
- Parked (Bluetooth/SMS FSM, tried): 0881f21c, 08815f2c. Untried: the large
  SMS FSM bodies at 0x8970000-0x8990000 and the browser trace families at 0x8811c10-0x8817478.

## Browser and external media round

- Matched under `browser/CBrowserMed5*.cc`, `browser/CSGBrowserImplMsg5.cc`, `media/CExtMed5*.cc` (factories, trace forwarders, message posts, D0/D1 dtors).
- Parked: 083af00c (global test loads `*d_09a37738` once in the firmware; pointer and int spellings both differ in pool order).
- Round mmi-med7 (`browser/CBrowserMed7*.cc`, `media/CExtMed7*.cc`): trace-handler shapes as in Med5; `f(self, KeyA(key, KeyB()))` temporaries
  sit higher in the frame than named locals, `unsigned short buf[c+1]` gives the `(2c+8)&~3` alloca. Parked: 085d3948,
  085d453c, 085d4810, 085dd458, 085d8ef8.
- Left untried: 0x839e000-0x83a3000 and 0x83a5000-0x83af000 large handlers and message families, 0x85d2000-0x85df000 error-name chain handlers, 0x87b8000-0x87c4000 DMS/CHBList functions.
- Round mmi-usb7 (`eng/EngSmall.cc`, `EngDtor*.cc`, `EngMsgCtor.cc`, `EngEnumName.cc`, `liftCalls*.cc`, `hdd/CHddSmall2.cc`,
  `usb/CUsbRec.cc`, `CUsbStatic.cc`): `tools/liftauto.py <asm> <outdir> <names>` lifts branch-free functions like `liftstraight.py` with
  `-fno-rerun-cse-after-loop`, trailing entry registers dropped from calls and repeated `a+K` as locals. By hand:
  - CIOC D0/D1 destructors and the 3-vptr CIOC family are `*(char **)self = vt; *(char **)(self+20) = vt+K;` then the calls on
    `self`/`self+K` and `operator delete(self)` (D0, sibcall) or `-fno-optimize-sibling-calls` without the delete (D1); a callee used
    twice needs a function-pointer local declared first (`char *(*f)(char *) = g1;`), one whose result is dropped is `int` (call
    through `r0`), a `self+K` that the firmware computes after the first call is declared after it.
  - `int c = (p != 0) & (b != 0); if (c)` keeps `tst r1,r2` where `&&` adds `extu.b`; a local-static getter keeps the guard store last
    (`guard = 1` before `return`) and, when the firmware loads the first string into `r7`, `obj[3]` before `obj[6]`.
  - `CHBString` enum names are `CHBString N::name(const int &v) { switch (v) { case 0: return CHBString(s); ... } }`; a
    `long long` argument on the stack is two loads (`@(32)` then `@(29)`) before the stores (`*(long long *)(self+44) = k`).
  - A pointer to a nested struct (`E *e; S *p = &e->s; p->f4 = ..`) gives the shared `add #56,r2` base.
  - Parked: 0x8917f38/0x8905970 family (the two registers for -1 again), 0x853bca0/0x853bcdc/0x853be30/0x853be70/0x89c2aa8 (`state == 2`
    setters: the firmware recomputes the field address and the `*r5` load after the compare; volatile and the cse flags did not give
    it), 0x89c3e78 (three adjacent `char` copies come out as `mov.b @r8+`), 0x891caa4/0x891cb68 (`b` and the function-pointer local swap
    registers), 0x891d4e8/0x891e710 (zero loaded before `add #44,r2`), 0x8921ac0 (argument moves one slot off), 0x8532ce4 (`add #64,r2`
    copy of `self`), 0x853bc40 (see setters), the 0x852b140/0x852b48c/0x89bea68 families (tails of functions that start earlier).
- Round mmi-usb8 (`hdd/CHddSmall3*.cc`, `eng/EngSmall3.cc`, `eng/EngDtorB.cc`): small copies, ctors, trace handlers and D0 deleting destructors by hand
  (`void (*h)(..)` locals, `-fno-defer-pop` for 0x8538284, `-fno-optimize-sibling-calls` for 0x8530910/0x853fee0). Parked: 0x853e410 (`this`/function-pointer
  registers swap r8/r9), 0x891c794 (`mov r8,r9` copy of the sub-object base), 0x8921950/0x8921bec (function address loaded into r3 first), 0x8921bc8 (two zero
  registers), 0x89bde98 (`a` lands in r11, not r8), 0x8926644 family and 0x8925220/0x8925270 (hidden r2 input).
- Left (untried or parked in asm): engineering access about 320, HDD about 145, USB 53, SGX 6 (mostly bodies of more than 25 instructions; the
  remaining shorter ones are the parked families above)

## Media leftovers, round 6 (mmi-med6)

- Matched under `hb/staticMultiMed6*.cc`, `staticPairMed6.cc`, `media/CMed6*.cc`: static-init and stream generators rerun on the
  0x8770000-0x87d4000 asm, the `CHBList<T>::remove` and element-destructor list instances, and trace wrappers. Source shapes:
  - `CHBList` destructor with a non-trivial element: `struct R { char m_pad[N]; ~R(); }; template CHBList<R>::~CHBList();` with `_ZN..D1Ev`/`D2Ev`
    of the element mapped in `asmtree-syms`.
  - A `switch (m_16) { case 0: ..; break; case 1: ..; break; }` around two `trace.info` arms keeps the default falling into the code after.
  - A computed `self + K` pointer argument in a call with stack arguments goes into a local declared before the call.
  - A three-case `switch` on an event id before tail calls needs the cases in the right source order (`0xc000000a`, `0x80000001`, `0xc0000003`
    in `0x8791b90`); the layout of the return path follows it.
  - A pair copy `*(Pair *)&self->m_20 = *p` loads both words before the stores; `short f = m; if ((f >> 1) & 1) m |= 4; else m = 4;` gives `shlr; and #1` with no `extu`.
- Parked: 08f646d0 (`self` and the third argument land in r9/r11 swapped; every order of the five payload stores through a payload reference, const-reference arguments and a local `this` copy tried, best is client, total, handle, count, first), 087971cc (firmware branches `==1` first into a shared tail), 087c354c/087c31ac (64-bit variant constants), 087c0c28/087c0e40
  (large destructors with 20+ sub-object calls), 0877ca90/0879e504 (name switch with a default pointer in r0), 08f6a7fc (static-init getter, stores differ).

- Parked: 08f646d0 (`self` and the third argument land in r10/r11 swapped), 08f65898/08f65b14 (the firmware advances one `r2` pointer through the
  sub-object stores, ours folds to `r4` offsets), 087971cc (firmware branches `==1` first into a shared tail), 087c354c/087c31ac (64-bit variant constants),
  0877ca90/0879e504 (name switch with a default pointer in r0), 08f6a7fc (static-init getter, stores differ).
- Left in asm in this area: about 570 functions (0x8770000-0x87d4000 about 500, mostly 60-400 instruction class bodies, constructors and
  destructors; 0x8f63000-0x8f6b000 about 25; 0x87b8000-0x87c4000 about 55 of them large).

## Audio/tuner/speech generated families (mmi-av8)

- `tools/gensatrace.py`, `genstubspill.py`, `genfsm834.py`, `genstaticmulti2.py`, `genlisteq.py`, `genlistcopyctor.py`,
  `genstubnotify.py` emit `hb/saTraceSwitchInst.cc`, `dsiStubSpillInst.cc`, `fsmSingleArmInst.cc`, `staticInitMultiInst.cc`,
  `listEqInst.cc`, `listCopyCtorInst.cc`, `dsiStubNotifyInst.cc` (functions that compile identical; the rest are skipped).
- Parked: 0x917d230 family (a load is placed differently), the 45-instruction trace-plus-vcall family at 0x8426408 (delay slot),
  0x8436758 (state dump: the `bt.s` delay slot holds `mov r9,r4` from the fall-through, ours takes the counter copy from
  the increment; `continue`, `while`, `++i`, an `int` counter, an int-typed test and empty-then tried), 0x843641c (`self`
  and `on` in r10/r9 swapped; `ret` placement, `bool`/`unsigned char` flag, a member function and a device local tried),
  0x843d3b8 (`m_64` read through `mov r8,r1; add #64,r1; @(0,r1)`, ours adds to the dead `r8`; a sub-struct, a local
  and pinned `r1`/`r4` registers tried),
  58-instruction array equality, FSM single-arm variants of 120/151+ instructions, 0x902-0x906 local-static leftovers.
- Untried: 38-instruction proxy request senders 0x91489d4, 0x9148a28, 0x9148a7c, 0x9148ad0 (`newMsg(self, 33)`, four int stores at
  +120+8..+20, sibcall `FUN_08093164`); other DSI stub senders; small 0x842 families; CDiagnoseSpeech and CTVTunerPresCtrl.

## Bluetooth browser/post/sorted-list families (mmi-bt15)

- Parked: 0x88168d8 and 0x8811e44 (browser state, register allocation), the `CHBList` copy ctor from 0x84ab90c,
  ctor 0x8972cd4 (zero-displacement `@(0,rN)` store).
- Untried: 0x8f8a608, 0x8f8b218, 0x8f84348, 0x8f8add4, 0x8f80194, 0x8f8318c handlers; 0x8830000-0x8840000 SMS/phonebook bodies.

## Audio/tuner small families (mmi-av9)

- Matched with `tools/genretctor.py`, `genvdtor.py`, `genstatictab.py`, `genstatecheck.py`, `gensetnotify.py`, `genmixreq.py`,
  `gentraceonly2.py` (`hb/retCtorAV9.cc`, `vdtorAV9.cc`, `staticTabAV9.cc`, `stateCheckAV9.cc`, `setNotifyAV9.cc`,
  `audio/CAudioMixerReqAV9.cc`, `hb/traceOnlyAV9.cc`) and by hand (`hbProxySendAV9.cc`, `factory*AV9.cc`, `owner*AV9.cc`,
  `sortedFindAV9.cc`, `audio/CAudioBufAV9.cc`, `CAudioChainAV9.cc`, `CDiagnoseSpeechCmpAV9.cc`, `tuner/CTVTunerTinyAV9.cc`).
- Shapes: a call through `(*(Sink **)sub)->m_72(sub, &zero)` is a virtual call on an embedded sub-object, and the zero local is
  `&(zero = 0)` (`CTVTunerTinyAV9.cc`); `*p == 2 && check()` setters are `if (state == 2 && check(sub)) return;`; a
  `T *create() { T *o = 0; if (!holder) assert; else { int v = ...; o = new T(v, a); } return o; }` factory needs the field copied to a
  local inside the `else` block; `operator==`/`!=` against a temporary wrapper is `W w; return *s == w.get();`.
- Parked: 0x8350e54 family (6; registers `r8/r9/r10/r11` assigned a/c/self/b in the firmware, self comes first in ours), 0x86f3010
  family (`lower` with a 4-byte comparator local: `mov r10,r6` sits in the `jsr` delay slot in the firmware, `mov r14,r7` in ours),
  0x870cbd8 family (union equality, `r6` where ours picks `r2`),
  0x8609c98/0x8609df0 (struct-return `CHBString` temporaries), 0x8609c34, 0x8425e0c (trace plus vcall, delay slot like 0x8426408),
  the 0x9092cc0/0x9098b4c request families.

## Bluetooth telephony and listener leftovers (mmi-bt16)

- Matched: `CSGTelDevPhone` Resp/Evnt/request bodies (`bt/CSGTelDevPhoneResp2.cc`, `Req2.cc`, `Evnt2.cc`), three `CSGTelDevPhoneApi` calls with a
  stack argument object (`ApiCall2.cc`: `checkObj` of `CArg_*` locals built inside `if (handle != 0)`), `CSSSPresCtrl::send` (`CBTSssSend.cc`, the
  field read through an inline `const int &` getter and an early `return` after the error path), `CGBluetoothDevListenerCtx` (`bt/CGBluetoothDevListenerCtx.cc`).
  A slot-0 callback with a class-typed vtable pointer (`CbBlockFc *vt = *(CbBlockFc **)callbacks(); vt->m_fc(...)`) is the `@(0,rN)` form.
- Parked: `CallSS_Unlock` 0x84b3168 (two-argument check, same shape as the matched `CallSS_CLIR`; not retried).
- Parked: the `CBthsSMS`/`CBthsPhonebook` `request*Failed` family (0x88328c0, 0x8833848, 0x8833988, 0x8832604, 0x8832f00, 0x883321c, 0x883333c,
  0x8833478, 0x8833e54, 0x8834230, 0x8838214, 0x883846c, 0x883852c, 0x88385e0, 0x8838694, 0x883874c, 0x8838804): the listener call is a real virtual
  call (`mov.w 0x134,r1; mov r2,r0; mov.l @(r0,r1),r4`, slot offset derived from the same r1 with `add #-20`), ours puts the offset in r0.
## Audio/tuner, HDD request builders (mmi-av10)

- Generators: `tools/genfsm835.py`, `genfsm836.py`, `genchain3.py`, `genreq0853.py` (FSM triggers, three-call DSI chains, 0x8531xxx
  request builders); the rest by hand (`hb/smallAV10*.cc`, `audio/chain2AV10.cc`, `tuner/ctorAV10.cc`, `hdd/CHddAV10.cc`,
  `audio/CDiagnoseSpeechAV10.cc`). Ctors with `if (!p) hbAssertFailed` need `-fno-optimize-sibling-calls`.
- Parked: 0x837e258/0x837e378, 0x837dc20, 0x8354dd4 check family, 0x890652c/0x8908804/0x890a908 ctors,
  0x86017fc/0x86018d0 dtor pair (store order of the vptrs and the `mov #0` placement after the null check).
## Media 0x877-0x879, round 8 (mmi-med8)

- Matched under `media/CMed8A.cc`, `CMed8C.cc`, `CMed8DNosib.cc`, `CMed8H.cc`: trace handlers, list-index finders, a static-guard factory switch, request senders
  with a `long long` id argument (`long long id = c; int one = 1;` before the call keeps the id load ahead of the `&one` store; stack arguments
  push as `h(o, key, id, &one, b, a)`), `switch` handlers with one `h(o, &v[k])` per case (`v[k] = k;` inside each case), a `CHBTrace`
  `info` followed by a sub-object virtual call (`((Sink *)(self + 20))->v7(..)`); a `switch` writing one local per case then `h(o, &l)` needs separate
  `int l0, l1, l2` locals (an array folds the offsets), a jump-table switch assigning one int per case (`0878fe94`) is a plain `switch` with the default
  left out.
- Parked: 0878b3ac (56-byte copy is inline word moves in the
  firmware, a struct copy of 48 bytes calls memcpy), 087755a4 (12-byte copy inline in the firmware, `__movstrSI12` here), 08771f78/087722bc
  (stack-argument order around a `CHBString` temporary and a `long long`), 087846bc (`self`/`p` swap r8/r9), 08787640
  (frame and store order), 08778644 (`remove` copy loop with a 12-byte element: the two multiplies swap), 08784848, 0878fd64 (branch layout),
  0877f1c8 (a second function starts at the end of the symbol), 08785130 (self re-read
  after the first call), 0877f3fc (case 0 reuses the zero the switch proved, the firmware stores a fresh one).
- Left in asm in 0x8770000-0x8790000: 185 functions with code (most of more than 60 instructions or with shared tails, 132 of them untried,
  50 to 700 instructions, mostly 0x8770284-0x8772fb8, 0x8774be0-0x8777d48, 0x877d10c-0x877e800, 0x8780000-0x8790000), plus about 400 tiny leaf
  forwarders and 4-byte-late static-init leftovers already covered by the generators.
## Media leftovers, round 9 (mmi-med9)

- Matched under `media/CMed9*.cc` (33): trace forwarders and trace-plus-vcall handlers (`Trace*.cc`, `Sel.cc`), destructors and list scans (`Dtor*.cc`, `Nosib.cc`, `NoPop.cc`), `liftauto.py` calls (`Lift*.cc`), null-checked base-pointer forwarders (`Misc.cc`), the proxy sender `08f64898` (`Proxy.cc`), a string-builder constructor (`Str.cc`) and a three-vtable constructor (`Ctor3.cc`).
- Shapes: a base-class pointer argument (`self ? self + 4 : 0`) goes through an inline helper taking the object pointer, with the converted pointers in the argument list (`Misc.cc`); a trace-guarded handler that destructs the `CHBTrace` in every arm is early `return`s after each arm, not `if`/`else` (`0x87ac810`: the `else` form merges the destructor calls); a loop result reloaded after an early arm is `goto done` (`0x8791580`); a constructor whose `self + K` sub-object address is only needed after the base call declares it after that call (`0x879a53c`: declared first, the `add` reads r4 where the firmware copied `self` to r9); `-fno-defer-pop` for a constructor that pops its stack arguments before the vptr stores (`0x87a4de8`); a destructor's `self + K` sub-object pointers are locals declared in the firmware's register order (`0x87b1f80`).
- Untried: the `CHBVariant64` DMS statement builders `087a16f8 087aaad8`, the pointer-to-member dispatch family (`087d17d8 087b58b8 087c2a68`) and the other 100-600 instruction class bodies of 0x8790000-0x87d4000 (about 270 left in asm, about 70 of them reading a caller register such as r2/r1 and not expressible in C).

- Untried: the `CHBVariant64` DMS statement builders `087a16f8 087aaad8`, the pointer-to-member dispatch family (`087d17d8 087b58b8 087c2a68`) and the other 100-600 instruction class bodies of 0x8790000-0x87d4000 (about 270 left in asm, about 70 of them reading a caller register such as r2/r1 and not expressible in C), `08f663c4 08f66750 08f670f0 08f673e0 08f69118` in 0x8f63000-0x8f6b000 (proxy payload list classes, ctors/dtors).
## Browser and external media round 10 (mmi-med10)

- Matched under `browser/CBrowserMed10*.cc`, `media/CExtMed10*.cc`: enum-name switches (`CHBString` local assigned per case), trace-handler pairs, the `CHBList` `remove` and copy-ctor instances, and the player request switches (`switch` with a `trace.info(str)`/value arm per case, arms in table order).
- Source shapes: an unused vararg value is live in `r6` when the firmware loads the field into `r6` (`trace.warning(text, v)` keeps `int v = o->m_284; if (v > 0)`); two asserts sharing one return are `if (!a) { assert; goto fail; } if (!b) { assert; fail: return; }`; `trace.error(text, *req)` in a switch default keeps the switch value in `r6`.
- Untried (large or odd): 085d3f40, 085d4d6c..085d54d8 (list indexing loops), 085d56fc, 085d5a80..085d9f44, 085dd458..085debc8.
## Engineering access, HDD, USB round 12 (mmi-usb9)

- Matched under `eng/Eng*12*.cc` (trace handlers with `find088fe720`, list/pair/remove/clear bodies, switch-return functions), `hdd/CHdd*12*.cc` (request builders, event handlers, destructor), `hdd/CHddReqAV12.cc` (`08531b44`, `08531c28`: `f06fb00(self)` precedes the state test and the trace is constructed before it) and `usb/CUsb12.cc`.
- Shapes: switch-return functions emit case blocks in firmware block order with equal targets as fallthrough labels; a callee declared `int` is called through r0; `v[1]` and `v[0]` stored in the order the firmware stores them keeps the vcall argument slots.
- Untried: the 0x8905000-0x8911000 class bodies, 0x891xxxx/0x892xxxx ctors and dtors, 0x852e000-0x8539000 event handlers and request builders, 0x88ff000-0x8903000 trace handlers, 0x89bd000-0x89c4000 USB, SGX 0x8f90xxx destructors.
## Media leftovers, round 12 (mmi-med11)

- Matched under `media/CMed11*.cc`, `mme/CMed11Dvd*.cc` (13): trace handlers (`A`, `C`, `G`, `H`), a string find/erase/insert (`D`), a 37-slot dummy-virtual class (`I`), an array equality of 28-byte elements (`J`), `CPMediaPlayerPresCtrlDefaultImpl` default-language and mask setters (`DvdLang`, `DvdMask`), a reset (`L`) and the proxy payload assignments `08f662be` (`M`) and `08f6656c` (`N`).
- Shapes: pointer locals declared early create the early address registers (`L`); an `int`-returning virtual calls through `jsr @r0`, a `void` one through `@r1`; `ok &= -(x != 0)` gives subc/not/and; `if (n-- > 0)` puts the decrement in the delay slot; `setMask(int(mask))` stores after the vtable load; struct copies call memcpy, so a 60/64-byte block is word-by-word member assignment with the last two words in temporaries (`ta = o.w[14]; tb = o.w[15]`); `if (&o != this)`, not `this != &o`; a real default `CHBString` member (inline ctor storing `hbEmptyString`) gives the `mov.l r11,@(r0,r9)` stores.
- Parked: the DMS builders `087bfaf4`, `087be91c`, `0877b8ba`, `087a4ad8`.
- Untried: about 378 functions, mostly 60-600 instruction class bodies of 0x8770000-0x87d4000 (including `087a16f8 087aaad8` and the pointer-to-member family `087d17d8 087b58b8 087c2a68`), and large handlers in 0x85d2000-0x85df000 and 0x839e000-0x83af000.

- Constructors cannot be matched as functions: the `__asm__` label is dropped from a constructor and GCC 3.4 emits separate C2 and C1 bodies, so `08f663c4` (matches byte for byte as C2, with the base as a first member) is parked.
- Parked: and the DMS builders `087be91c`, `0877b8ba`, `087a4ad8`.
- Untried: about 378 functions, mostly 60-600 instruction class bodies of 0x8770000-0x87d4000 (including `087a16f8 087aaad8` and the pointer-to-member family `087d17d8 087b58b8 087c2a68`), the payload classes `08f66750 08f670f0 08f673e0 08f69118`, and large handlers in 0x85d2000-0x85df000 and 0x839e000-0x83af000.
## Bluetooth Api requests, ctors and handlers (mmi-bt17)

- Matched under `bt/CBTBt17*.cc` (A-V, 42 functions): request forwarders (`trace; vcall(a + 20, ...)` with raw `int a`), `HandleEvnt_*` with one `CHBString`, the Api constructors that register descriptors (`tools/genapictor.py`, GEN_ASM/GEN_ONLY like the other generators: base ctor, vptr store, per entry a descriptor local from an init pair, `CHBString(name)`, `add`), `new Msg(...)` request builders, config readers (`trace; getInt/getString into locals; switch`), the Api/Req D1 and D0 destructors.
- Shapes: a member at an offset above 60 read or stored through a plain `int a` base gives `mov r8,r0; mov.w K,r1; @(r0,r1)`, the firmware has `mov.w K,r0; @(r0,r8)`: declare the parameter as a pointer to a struct that has the field (`struct Dv { char m_pad[0x278 - 24]; int *m_278; }`) and access `a->m_278`. A `char *vt = *(char **)(a + 20);` read before the value store (`e = 6; (*(VFn2 *)(vt + 40))(a + 20, &e)`) puts the vtable load first. `f(...), r = 1;` fills the delay slot of the call with `mov #1,rN` (the returned flag stays in a callee-saved register); a callee called through `r0` returns `int`. A `CHBString` local declared after `trace.info(..)` has its ctor store in the next call's delay slot. A global holding a table pointer is `extern char *gTab` (one load), not a pointer to pointer.
- Parked: SendLeaf and Mode families listed above.
## Audio/tuner/speech round 11 (mmi-av11)

- Generators: `tools/gensetter2.py` (`state != 2 || cur != v` setters of int/short/byte fields and the eq/assign object form, `at<T>(off)` flat or `sub<T, base, disp>().m_v` through a sub-object base: the two forms give different address arithmetic, the generator tries both), `tools/genenumname.py` (`const char *name(int v, bool flag)`: two `switch`es, `enumFail(obj, line)` then a default string; the case table is read by executing the asm), `tools/genfamily.py` templates `famtpl/f24..f27.in`, `tools/fndiff.py` (first instruction that differs after `clscheck.py -s`).
- Candidate lists must also drop addresses named in `asmtree-syms` (`=0x0xxxxxxx`, constructors and destructors of `hb/*Inst*.cc`): a `FUN_` grep misses them and the link reports a multiple definition (liftauto output and copy-and-tail-call functions hit this).
- Matched under `audio/*AV11.cc` (84): `setter` (35), `enumName` (16), `lift` (`liftauto.py`, 20), `factory` (3) and `factory2` (4) (`new M(arg->m_8, kind, arg->m_0)`, a stored field, a registration call), `send` (4), `diag` (2 CDiagnoseSpeech trace handlers).
- `audio/mixerListenerPost.cc` (0x8350d44, 0x835269c): `m = create(kind); if (m) { m->m_4 = &m_16; m->post(); }` with `create(const int &)`.
- Parked: 26 larger enum-name switches (0x908a724...: the firmware keeps the literal pool at the end of a 1100-byte function, ours splits it), 0x8425d1c-family trace + vcall handlers (as 0x8425e0c), the 0x8422f20/0x8423048 three-vtable class (ctor, D0).

- Round bt19 (`bt/CBTBt19A..I.cc`, 31 functions): the Check-Call family (`0849...` Call_N with a `lookup`/`send` pair and per-argument `checkInt`/`checkStr`) is `int okK = 0; if (okK-1 && chk(...)) okK = 1;` per argument, then `if (!okN) { delete handle; handle = 0; }` inside `if (handle != 0)` and `return send(self, handle, e, &msg)`. Slot-0 callbacks match when the vtable load is inlined in the call: `(*(Fn *)(*(char **)callbacks() + base))(callbacks(), &(code = err ? 5 : *val), ...)` (gives `@(0,rN)` and fixes stack-argument Resps). Req forwarders: `newRequestHandle(self+20)`, `new CReq(handle[, *p])` with a class `operator new(unsigned) throw()` and the constructor in `asmtree-syms`, locals `L[0]=200; L[1]=0;`, the check Call returns `int` (goes through `r0`). A `const short &` parameter puts its temp above the address-taken int. A `CHBString` the firmware destroys early needs its own `{}`.
  Parked: not attempted (220-440 insns): 0x84a681c 0x84ab5d0 0x84aaaa4 0x8492c30 0x8493888 0x8485130 0x84abd18 0x84b0584 0x84b45c4 0x84b5434 0x84b5750 0x8484044. Untried check-Call variants (other checkers `08f71888`/`08f71568`/`08f7161c`, other message constructors, TTS `08488070`): 0x8498de8 0x8498ee4 0x84992fc 0x849913c 0x849921c 0x8499510 0x849960c 0x84996ec 0x84997cc 0x8499a80 0x8499c38 0x8499ee8 0x849a1b0 0x849a494 0x849a918 0x849aa18 0x849aafc 0x849afc8 0x849b0c8 0x849b4f4, 0x8488254..0x8488a20, 0x84a2630..0x84a498c, 0x84b1a80..0x84b653c.
## Bluetooth, SMS FSM and browser handlers (mmi-bt20)

- Matched under `bt/CBTBt20*.cc` (A-O, 49 functions): SMS FSM triggers (`C`, `D`, `E`, run-once do/while), a 13-case switch table (`0897a694`), the `CHBList` ctor specialisations and element copy (`B`), `CBrowserDtor` D1/D0 (`I`), browser handlers with `CHBTrace` (`O`, `L`, `M`, `N`), CBths put/find helpers (`A`, `F`).
- Shapes: a callee whose result is used through `jsr @r0` is declared `int`; an explicit `return;` duplicates the cleanup tail; `self->v(1)` needs a temporary; sub-object pointer locals give the firmware address arithmetic; a D1/D0 pair needs a base class with a non-dtor virtual.
- Untried: `088179d4`, `0898e0a0`, `0898e858`, `0897e548`, `0897e908`, `0897e3ec`, `0897f1f4`, `0897e83c`, `089851ac`, `08834154` and the remaining browser handlers of 0x8812000-0x8819000.
## Audio/tuner/speech round 13 (mmi-av12)

- Matched under `audio/*AV12.cc`, `hb/*AV12.cc`, `tuner/CTVTunerPresCtrlAV12.cc`: FSM/converter bodies (`smallAV12.cc`: switch converters with `default` last, `int` vs `char` returns of virtual calls, `char *vt = *(char **)o;` read before the value store), CDiagnoseSpeech and CTVTunerPresCtrl trace handlers (`CDiagnoseSpeechAV12.cc`), local-static singleton initialisers, stream list readers/writers, three-call attribute setters, `genfactaddr`/`genfsm835`/`genfsmtransition` instances, `liftauto.py` calls, `gencopyfields.py` (field-by-field copy functions), `gencfgread.py` (config readers: `getv(a, b, &v)` with `v = -1`, `look(str)`, `set(o, v > 0 | (unsigned char)v | v)`, `fin(o)`).
- `genstaticmulti_eng.py` also covers the `genstaticpair2.py` 0x906xxxx event-pair initialisers: one of the two per address (duplicate symbols otherwise).
- Parked: 0x860857c create-and-fill family (18 functions at 0x8608xxx/0x9060xxx..., `m_4 = e` and the `Sub::set` stores in another order and registers: no permutation of the five stores matches), 0x8362c50 (`m_870 + 40` store through `r1` with `add r2,r1` first and the state words as `0x100 + 24`/`+ 28`; member sub-structs, reference locals and cast accessors all fold to `0x898` and `0xfc + 28`), 0x8363a3c/0x8363a78/0x8364624..0x8364768/0x836347c/0x8363774 (trace plus checked call: field address computations ordered differently). (0x860f324 list-capacity constructor family in `audio/hbListCtorCapAV15.cc`, 0x835c5d8 family and 0x835b6e0 in `audio/audioDspDevCtrl.cc`.)
- Untried: about 1430 functions in these ranges stay in asm, roughly 800 of them over 60 instructions (FSM trigger bodies 0x8350000-0x8370000 with 100-700 instructions, 0x8420000-0x8431000 class bodies, 0x8600000-0x8610000, 0x89b0000-0x89c0000 and the 0x9060000-0x9120000 SA request families of 71/77/79 instructions), plus about 100 4-byte-late static-init leftovers already covered.
## Engineering access, HDD, USB round 13 (mmi-usb10)

- Matched under `eng/EngTrace13B.cc`-`13E.cc` and `hdd/CHdd13A.cc`: trace handlers with a message-type test or `switch (*a)` (`h(self, a, 0)` arm, else a `vt + K` virtual call with `int v1, v2; v2 = 3; v1 = 2;` assigned in that order, `X13E x;` temporaries with the 0x835cd10/0x835cd58 pair), the `-fno-defer-pop` variants, `(unsigned long long)(*a - K) <= N` range tests, `switch (*a)` on a `long long` with one helper call per case (the `addc` range test and the `braf` byte table), `&(v = 2)` as the last argument, and the `0x8531588` `const int &` stack code.
- Shapes: a mask test `(1u << d) & M` becomes `shld`/`tst` only through a `switch` with the set bits as cases; `f(a)` with a `const int &` parameter takes a literal (`5`) where the `int *` parameter takes `&b`.
- Left in asm in the area: about 280 functions (eng 0x88fe000-0x8930000 about 200: constructors with 20+ external calls at 0x892ad7c-0x892bee8, the 0x8905000-0x8911000 class bodies, 0x8911000-0x8930000 about 125; HDD 0x852e000-0x8539000 about 53; USB 0x89bd000-0x89c4000 about 19; SGX 5), 66 of them over 200 instructions.
## Media/browser leftovers, round 13 (mmi-med12)

- Matched under `media/CMed12*.cc`, `browser/CBrowserMed12*.cc`: the four 0x85dd8f4 handlers (`new M44()`, list scan with `FUN_085dd8bc`/`085ddb14` indexing, `new M48(...)` and a `post(self, id, &v)`; the vcall-slot and list offsets differ per member), `083ae360`/`083ae478` (trace plus lookup helper calls), the `Table12C` family of `083a9xxx`/`083aaxxx` trace handlers (mutex guard, `find(key)`, `use(it, ...)` or a warning), a list-element remove (`083aa4e0`), small holders and `list<R>` destructor (`0879d8cc`), pair/event constructors (`087834c8`, `087a0f9c`, `08783894`) and a few list helpers.
- Shapes: a trace function whose sub-object pointer must be read before the key is `const int *sub = &req->m_20;` declared after the `CHBTrace` and the guard and used for the second field only; `if (x) { f(); return; } g();` gives the shared trace destructor register (`0877488c`); a `0` store after `f()` stays inside the `if` (`0839ef38`); callee returning `int` calls through r0 even when the result is dropped (`0879da00`); an `Item *const &` argument needs a local copy of the pointer (`083aa4e0`).
## Bluetooth round bt21

- Matched under `bt/CBTBt21A.cc` (`CSGTelDevPhoneApi::CallSS_Unlock`, `CallSetRingtoneAndVolume`, `CallSelectNetworkOperator`, `CallSS_CallWaiting`, `CallSS_CallForward`: check-Calls with `checkInt`/`checkObj`/`checkObjB`/`check` per argument, one `okK` per step), `CBTBt21B.cc` (`Evnt_PhoneEvUssd` 0x84aaaa4: the USSD state words are read through a `this + 0x23c` base pointer, `base[13]` is stored before the string reset), `CBTBt21C.cc` (`Call_BSS_GAP_EnabledServicesSet` 0x84831fc, `checkObjC` = 0x8f71888) and `CBTApiCtor21.cc` (0x84b0584, `tools/genapictor.py` now accepts the base-ctor call in the first three loads).
- Parked: none (0x84a6fe4 and 0x84b0164 matched).
- Left in asm in 0x8480000-0x84c3000 (about 55, none over-tried): large bodies 0x84a681c 0x84ab5d0 0x84abd18 0x8484044 0x8485130 0x8492c30 0x8493888 0x84b45c4 0x84b5434 0x84b5750 0x84c2fa0 0x8480864 0x8480c50 0x8480f3c 0x8481294 0x849e08c 0x849ea9c (list/struct converters of 100-400 insns), 0x8487778, the thunks 0x848f49c 0x849e7f0, and the parked families listed above.

## Bluetooth, SMS FSM and browser leftovers, round 22 (mmi-bt22)

- Matched under `bt/CBTBt22A-M.cc`, `browser/CBrowserBt22A.cc` (19 functions): a two-base client ctor (`089851ac`), SMS FSM list scans and `look`/`put` bodies (`0897e548`, `0897e83c`, `0897f1f4`, `0898454c`, `089850b0`, `089706a4`, `089719fc`, `08970988`), a switch table (`0898f598`), timer-equality dispatchers (`0898e0a0`, `08976b64`), small trace bodies.
- Shapes: `if (v <= 0)` first when the firmware branches to the `v > 0` arm; a `switch` on the looked-up value gives the `bt.s` chain of `0898454c`; a callee whose result is dropped but called through r0 is declared `int`; a field read through the call result as `@(r0,rN)` needs an inline `const int &get()` accessor; `Sink *sink = m_2c;` before a `CHBString` local puts the load in the ctor call's delay slot; `if (a == 3) { if (r != 0) ... }` instead of `&&` avoids the `negc`/`and` flag.
## Media leftovers, round 14 (mmi-med13)

- Matched under `media/CMed13A.cc`, `CMed13B.cc`, `CMed13C.cc` (11): a config reader with a `short` temporary (`08776cfc`), an event-id `switch` that maps to a local then `h(self + 20, v)` (`0877589c`: the value goes through a second local), trace handlers with a sub-object field read through a `const int &` inline getter (`08790c54`), a vcall-slot 37 handler with a state flag (`0879d344`), a list pop with a 48-byte element copied through its out-of-line copy constructor (`0879fa2c`), the 40-int/CHBString/16-byte-element payload assignment `08f669a4`, the `08f69ce8` event switch (callees through `r0` are `int`), and the DMS selects `087a4fe0`/`087ba8dc` (`CHBTrace`, `CHBString sql`, `CHBVariant64(m_46c.get(), 0)` or `CHBVariant64S(entry.m_id)` from an out-of-line sret `lastEntry`, `dms->selectQuery(this + 4, sql, 0, -1, cookie, cookie, &key, -1)`).
- A wrong mangled name in `asmtree-syms` (`_ZN14X` for a 13-letter class) leaves the callee unrenamed and shows up only as a differing literal-pool word, not as a code difference: check the relocation names first.
- Left untried: about 45 functions of 40-100 instructions in 0x8770000-0x87d4000 (`08784ef0 087cbe28`), the other 100-600 instruction DMS builders (`087a16f8 087aaad8` and the `CHBVariantListBuilder` family).
## Audio/tuner/speech round 14 (mmi-av13)

- Matched under `audio/CDiagnoseSpeechAV13A..R.cc` and `audio/ProxySendAV13A,B.cc`, `audio/FsmAV13A..D.cc` (35): struct-return ctor wrappers (`08605adc`, `0860a2c4`, `08609e88`, `08609eac`), a lazy table initialiser (`08608520`: the `init` flag store comes last), a string list join (`0860d848`: the result string needs an out-of-line destructor), trace handlers and helpers of the 0x860c000-0x860d000 class (`0860c630`: `int f = x & 32; if (f)`; `0860c6bc`: `if (y == 0) { if (k != 0) goto done; } v = 1;`; `0860c7d0`, `0860c4cc`, `0860c734`, `0860a658`, `0860a740`: `char *s = self + 40;` declared after the `if`, `0860a888`, `0860bbf0`, `0860af70` (the `ev` field is read before the state test), `08609c98`, `08609c34`, `08609df0` (W string wrapper: `return W(a + b)`, nested struct return, `w = W(w.m_s + b)`), `0835d4c0` (list find, remove, then vtable+20 call when empty), `0860cd3c`: seven `CHBString(literal)` temporaries as `const CHBString &` arguments).
- Shapes: a function that reads like `r6 == K && r7 == 0` is one `unsigned long long` parameter in r6:r7; a vtable slot read with the offset in r1 and the vtable in r0 is `int vt = *(int *)self; (*(Fn *)(vt + K))(...)`; a `const CHBString &` argument built from a literal is a temporary destroyed right after the call.
- A function whose instructions match but `clscheck` says "differs" is usually missing `asmtree-syms` for the `CHBString` constructor/destructor (`_ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040`) or a local helper class's constructor/destructor: `tools/fndiff.py` then shows identical instructions.
- `tools/genproxysend.py` now also reads `add rA,rB` address arithmetic and `@(r0,rK)` indexed stores (large message offsets): `ProxySendAV13A.cc` (`09065458`), `ProxySendAV13B.cc` run with `EXTRA_FLAGS=-fno-optimize-sibling-calls` (`090656f0`, `09065830`); by hand `0906xxxx` senders with a short/char value parameter (`putW(msg + 0x1cc, p1)`, `CDiagnoseSpeechAV13Q.cc`: `09065540`, `090656b8`) and `086083d0` (`CDiagnoseSpeechAV13P.cc`: the stack argument's store comes first).
- `0842a274` (`CDiagnoseSpeechAV13R.cc`): the list pointer local after the `CHBTrace`, the loop condition on `self->m_list.m_count`.
- `FsmAV13A.cc`, `FsmAV13B.cc` (`0836a740`, `0836a704` stays in asm: the third field compare reuses `r1` where ours adds in place): FSM actions `083517f4`/`08353e4c` (the sub-object pointer `self + 64` declared after the `CHBTrace`), `08366240` (`FsmAV13C.cc`: the vtable read before the `int z = 0` local), `0835faac` (the `@(r0,r1)` read through an inline `const int &` getter of a struct with the field at `0xa10`).
- Untried: about 1060 functions in 0x835-0x836 (FSM trigger bodies), 0x842, 0x860, 0x89b and 0x906-0x911 stay in asm; none of the `tools/gen*.py` generators found a new match in them (run with `GEN_ASM` pointing at a directory of symlinks to just the candidates).

## Eng/HDD/USB leftovers, round 14 (mmi-usb11)

- Matched under `eng/*U11*.cc`, `usb/CUsbU11*.cc` (23): `eng` destructor pairs with the `FUN_08953b10`-style base chain (`0892ad7c`/`0892ae34`/`0892be30`/`0892bee8`: the `+124` sub-object read is `char *s = self; ... s += 124;` after the helper call), trace/request-info constructors (`08926344 08929a74 08929fa8 08920a50 08922504 0892ac38 08922f84 0892e248 0892f5f4`: sub-object calls with literal `self + N` arguments before the `a`/`b` locals), the 15-bit mask loops `0890ed5c 0890ee30 0890ef04 0890efdc` (`long long v2` pair at fr+8, `mask & field` vs `field & mask` per variant), the list loop `089228a8`, the string-key lookups `08921b6c`/`08925270`/`08925220`, `0892c6d8`, and the 60-byte-element array equality `089c2404` (`CMed11J` shape).
- Parked: none.
- Candidates left (about 230 in 0x88fe000-0x8930000, 0x852e000-0x8539000, 0x89bd000-0x89c4000) are 70 to 40000 bytes each: the `0890e7c4` mask/`CHBTrace` family and the HDD ioctl wrappers.
## Media leftovers, round 15 (mmi-med14)

- Matched under `media/CMed14A-I.cc` (9): `08774dac` (flag bits of a `ushort` struct, `g(x)`/`h(x)` take the sub-object pointer; `if (*a == 0) { if (b) ...}` not `&&`), `087954a8` (64-bit key compare in a list scan; the `use` callee through `r0` returns `int`), `087b1308` (`CMed14C.cc` nosib: `switch` on the event word, `int *x = &p->m_184; int *y = &p->m_188;` before the tests), `0879cec8` (`self->findLast(s) != self->end()` with the `end()` iterator a temporary of the condition; `z` iterator in its own block before the `left()` result), `0879abf0` (`O` local with `long long m_0` plus a third word, vtable read before the `int x = 2` local, a zero `long long` store gives two zero registers), `087b997c` (`str->findLast(CHBString(lit))` as a temporary in the iterator initialiser), `087bb0c0` (`int start = 0; if (*p) start = 2;` before the result string), `087ba9bc` (vcall and call through `r0` return `int`), `087970ec` (`*out = mid(self, add(self->begin(), start), n)` as one expression: the temporaries die after the assignment).
- Parked: `087cbe28` (read, not tried further: big constructors, bit-field mask code, `CHBList` iterations with byte fields).
- Static-init leftovers (`0878f524 08797410 0879d2ac`, asm starts 4 bytes late) are covered already.
- Left untried in 0x8770000-0x87d4000: about 330 functions (about 90 of 60-110 instructions, 130 of 110-200, 100 over 200), mostly `CHBVariantListBuilder` builders and selects (no header exists for the builder in `hb/`), the 0x8770000-0x8790000 and 0x87b0000-0x87d0000 class bodies.
## Audio/tuner round 15 (mmi-av15, 0x9060000-0x9120000)

- Matched under `audio/*AV15.cc` (46): `hbListCtorCapAV15.cc` (`CHBList<T>::CHBList(int)` with a default-constructed element, `tools/genlistctorcap.py`), `hbListCtorMemAV15.cc` (element without a constructor: `memset(&m_default, 0, 6)` with `-fno-builtin`), `staticTabAV15.cc` (lazy 8-word tables: `p`, `q` then `v4` last when the constants repeat), `saWriteAV15.cc` (SA writers with a pre-call, `P2` pair or unsigned byte arguments, `tools/genlockedser2.py`), `smallAV15.cc`/`smallNosibAV15.cc` (compare and copy helpers, singleton getter, refcounted pointer assign), `copyCtorAV15.cc` (copy constructors with one `CHBString` member), `ctorPairAV15.cc`.
- Shapes: a `long long` return is `mov.l @r4,r0; mov.l @(4,r4),r1`; two adjacent `int` fields passed in r5:r6 are a `P2 {int a, b;}` by value; two leading zero stores in different registers (`mov #0,r1`/`mov #0,r2` next to a callee-saved zero) are `Pair z = {0, 0}; *(Pair *)p = z;`; `if (x == y && ...) return 1; return 0;` where a plain `&&` return chain gives `movt`; comparisons of signed bytes need `signed char` locals for the operand order; a call through `r0` is an `int` callee.
- Byte/short zero-store constructors (`audio/valueTypes.cc`: `09074078 09074184 09074384 09074cae 09074d8c 09074ed8 090744b4 090748a4 09076f18`) are init lists in member order over `unsigned char`/`unsigned short`/`int` members, `m_0(0), m_4(0), m_8(0), ...`; the `add #1` walk is what GCC makes of consecutive byte stores. `0907bc44` is `bool result = false; if (this == &o) result = true; else if (a == o.a && b == o.b) result = true; return result;`, `0907c398` a three-way compare (`if (a > b) return 1; if (a < b) return -1; return 0;`).
- 0x906xxxx by hand: `audio/valueTypesDerived.cc` (`0907b46c 0907b588` equality over a base
  `operator==`: `bool r = Base::operator==(o); if (r) r = m_4 == o.m_4; return r;`, member `char` or `unsigned short`
  for the `cmp/eq` operand order), `hb/notifySetterFloat.cc` (`09064060 090643dc 08d2a6cc 08167b94`), `audio/createSend.cc`
  (`0906538c 09065408 090652d8 09066070 09065bb8 09066120`: `m = create(kind);` then inline `const T &` setters of the
  data struct at +56, `send(m)`; a `short` parameter read from its frame slot after the call and one forwarded from a
  register are `const short a` both), `audio/proxyRequestAssign.cc` (`0906b8c0 0906b934 0906b9a8`, as `reqAV20A.cc` with
  the stack argument `const void *const`), `audio/stubPostValues.cc` (`09062c5c 0906b1ac 0906b26c 0906b32c`),
  `audio/assignOps.cc` (`09061b94 09061c0c`: `if (&o != this)`; `09063320 0906b168`: copy and swap) and
  `audio/proxyCtorNosib.cc` (`09060984 09069560`: `CHBProxy(a, b, n, info(), &m_x, ...)`; the `add #12,r15` ahead of the
  vptr store needs a member with an inline empty constructor).
- `audio/recordCopy.cc` (`09061ae4 09063204 090618a8`: assignment, copy constructor and equality of one record): the
  words at +4/+8 are one `long long` member (copied load, load, store, load, store, store; compared as a pair).
  `audio/listCopyCtor.cc` (`09062f48 09063288 09063404`) instantiates `CHBList<T>(const CHBList &)` as
  `misc27/MiscAV27D.cc` does.
- CHBProxy-style constructors: `tools/genproxyctor.py` (now also with a member that has an inline empty constructor,
  which gives the `add #12,r15` ahead of the vptr store; `hb/proxyCtorEmptyMember.cc`, 28) and
  `tools/genproxyctor2.py` (`hb/proxyCtorMembers.cc`, 120: vptr stores of members with an inline constructor and
  constructor calls of other members after the base call, `-fno-optimize-sibling-calls`); `0906b7f8` by hand in
  `audio/proxyCtorVptrMembers.cc`. `081ce800 081da7b4 08f5fbd8 09030758` (member constructors with constant arguments, a vptr member and a
  2-aligned member at +166) by hand in `hb/proxyCtorArgMembers.cc`. Left: about 30 the parser rejects.
- `tools/genstubrequest.py` (`hb/stubRequestInst.cc`, 47): the stubs' request handlers with up to four requests,
  `CHBStubClient client(msg.m_id, 0, msg.sender()); if (msg.m_kind == 0x100) { switch (msg.m_id) { case 0: v5(msg data
  fields); break; ... } m_busy = 0; }`, a single request as `if (msg.m_id == 0)`, an arm guarded by
  `check(client, 0x8000000N, msg.m_52)`; the cases are written in the order the firmware lays the arms out.
  `tools/genstubrequest2.py` (`hb/stubRequestInst2.cc`, 149; `hb/stubRequestInstNoFp.cc` with `GEN_CFLAGS=-fomit-frame-pointer`
  for the r15-frame module at 0x8c8xxxx) takes the rest. It runs every request id 0-255 through the firmware code
  (compare trees, `mova`/`braf` byte and word tables), collects each arm's vtable call with the register and stack
  arguments, and writes the arms in address order, the ids of a shared arm as stacked `case` labels. Arguments are
  `msg.at(off)` references or `msg.get<T>(off)` by-value loads (`mov.b`/`mov.w` with `extu` give the unsigned types).
  Far fields need the data-struct base: `msg.m_data.at(off - 56)` keeps `msg+56` in a register and adds to it, as the
  firmware does. `084c55fc` matched once the bodies file gave it its whole body: the layout had split
  the far-branch islands at 0x84c5aa4 and 0x84c5d54 off as functions and listed 0x84c5d5e-0x84c5e6a as data.
- `audio/recordSet.cc` (`0907ae90 0907a64c 090761b8`): record setters with `unsigned char` parameters and members;
  `090761b8` calls the base `set` and stores its own three fields through an inline `setOwn(c, v, m)`, which gives
  the `add #4,r15` right after the call. `hb/staticInitString.cc` (`0835e820 08fdaf78 08fdb0a0`): static
  initializers of one `CHBString` object, the "chunks" at +4 of the notes below.
- `audio/stubCtorZeroed.cc` (`0906a2c4`: base `(name, 17)`, a vptr member with an inline empty constructor at
  +0x84 and eight `int` zeros in the body), `audio/createSendPair.cc` (`090658e8`: the two words in r6/r7 are one
  `long long` parameter stored through `setValue(const long long &)`, which puts them in r9/r10 ahead of `m`, the
  record and `this`).
- `audio/arrayEqual.cc` (`09063018` and 12 more): element-array equality, `bool r = a == b; if (!r) { bool valid = a
  && b; if (valid && n >= 0) { r = true; while (n-- > 0 && r) { if (!(a[n] == b[n])) r = false; } } }`.
- Mixer FSMs at 0x8354000-0x8358100, per FSM (`audio/fsmIsInState.cc`, `fsmEnterState.cc`, `fsmResetInitial.cc`, 4
  each): `isInState` walks the static parent table (`for (s = m_state; !r && s != TOP; s = parent[s]) if (state ==
  s) r = true;`), `enter` follows `m_initial[state]` recursively down to the leaf, and the third recurses first and
  then resets `m_initial[state]` in a `switch` whose `TOP` case reports an error.
- `audio/valueCtors.cc` (21 default constructors), `valueCopies.cc`, `valueCopiesNosib.cc` (5): plain member
  initializers in declaration order; two zero registers for adjacent words are a `long long` member, as are two
  words loaded with `@r5+` before either store in a copy constructor. `091be46c` assigns in the body (the vptr
  member's store comes first).
- `audio/valueSmall.cc` (7), `valueAssign.cc` (11): `operator=` with `if (&o != this)`, equality as `bool result =
  false; if (this == &o || (...)) result = true;` (the `bt.s` to a shared `mov #1,r0`) or as a `movt` chain (`bool r
  = a == o.a; if (r) { r = ...; }`, first member `unsigned char`). In copy constructor `09105118` the two shorts
  are one-member structs: plain `short` members get the second `add #20` scheduled ahead of the first store.
- `audio/valueEqual.cc` (`0907ac02 0907b03a 0836a704`): equality written `if (a && b && c) return true; else return
  false;` sends the first mismatch to a trailing `mov #0,r0`. Fields whose addresses are formed afresh per compare
  (`mov r4,r1; add #2,r1; mov.w @r1,r2; mov r5,r1; ...`) are read through inline accessors returning `unsigned
  short`; a plain `short` member compares as `cmp/eq r1,r2`.
- Untried: about 590 functions stay in asm in 0x9060000-0x9120000 (about 270 over 140 instructions, the SA request families of 71/77/79/93/222 instructions, about 115 SA writers with a local `CHBString` or list), none of the `tools/gen*.py` generators matched any of them with `GEN_ONLY` set to the candidates.
- Round 15 (bt23): `08f8f1b0 08f8f23c 08f8f2c8 08f8f354 08f8f44c 08f8f4d8` (sink calls with a 0x268-byte `CSinkBig` temp, `memset`, flag byte, `memset` of the text: ours puts the flag store in the `jsr` delay slot, the firmware `add #17,r4`; ctor-style struct, local pointer, `volatile` flag tried).

## Audio/tuner/speech round 15 (mmi-av14)

- Matched under `audio/FsmAV14A-F.cc`, `audio/CDiagnoseSpeechAV14A.cc`, `audio/AudioListAV14A.cc`, `tuner/CTVTunerPresCtrlAV14A/B.cc` (30): FSM trace actions in 0x835xxxx/0x8426xxx, `0860a56c` (vcall slot 17 through a `Vt{f[32]}` struct, `jsr @r0` means an `int` return), CTVTunerPresCtrl name switches (`CHBString` sret) and trace handlers.
- Shapes: a `const int &` parameter gives the stack temporary, a by-value getter (`val()`) gives the register copy; a sub-object accessor returning a reference stops offset folding (`sub().m_1c` against `m_44.m_1c`); typed struct members instead of `char*+offset` change the r0/r1 allocation; a local read first forces the load order; a vptr local before a local store fixes the vcall setup; switch case order sets the arm layout (`0xc08` before `0xc02` in `08424710`).
- Parked: the 0x8425xxx forwarder family. (`0860a3ac` matched in `audio/audioParkedRetries3.cc`.)
- Candidates left: the mid and large 0x835e000-0x836fff FSM bodies, the 0x860xxxx handlers above 150 instructions and the larger 0x89bxxxx bodies.

## Audio/tuner/speech round 16 (mmi-av16)

- Matched under `audio/FsmAV16A.cc`, `audio/CDiagnoseSpeechAV16A.cc`, `AV16B.cc`, `AV16C.cc` (`-fno-optimize-sibling-calls`) (21): FSM actions of the `self+16` -> `x084ecNNN` getter family (`0835e63c 0835e710 0835e3fc 08360338 083606c4 0836045c 0836020c 08361d68 0836223c 08362350 08362b94 08362ce8`), jump-table switch `0835fd04`, the `0860xxxx` trace handlers around `089eb664` (`086030f8 086034b8 08603618`), `08424d38`, and destructor pairs `08424bb4`/`08424c80`, `08369314`/`083693d8`.
- Shapes: switch case order follows the firmware blocks (`0835e63c`: 0, 2, 1); a callee reached through `r0` is `int` (`z08c6d43a`, `0835e0f8`, `0805e960`); in a destructor pair the in-charge D1 needs `-fno-optimize-sibling-calls` (the base call stays a `jsr`), D0 ends in a `jmp` to `operator delete`; a base-class pointer `char *b = self + 20` kept in a local gives the original's `r12` copy; a sub-object offset repeated through an inline `char *sub(char *self)` accessor keeps the `0x7f4` constant in a register (`08362ce8`); `int a = ...; int b = ...;` before a many-argument constructor call stops the stack push from being interleaved.
- Parked: none (`0836241c`, `08604710`/`08604658`, `0842bcf0`, `089b8948`, `08364308` all matched).
- Candidates left (address not mentioned anywhere under `src/`, from the base asm tree): about 270 functions, 0x835e000-0x836fff about 63 (31 up to 100 instructions), 0x8420000-0x8431000 about 89 (45 up to 100; the 0x8425d1c-0x84262e8 forwarder family is parked), 0x8600000-0x8610000 about 56 (10 up to 100), 0x89b0000-0x89c0000 about 60 (23 up to 100).
## Audio/tuner round 17 (mmi-av17, 0x9060000-0x9120000)

- Matched under `audio/*AV17.cc` (134): `saWriteAV17.cc` (93 SA writers, `tools/genlockedser3.py`: op chains with `p.f` fields, immediates, P2 pairs, float fields, sub-struct arguments, result stores `r = op(); if (lock == -1) { p.f = r; ... }` or unconditional `p.f = op()`, 64-bit results, local `CHBString` copies `{ CHBString s(p.f); op(s); if (lock != -1) return; }` and string getters `{ CHBString s; s = op(); if (lock != -1) return; p.f = s; }`), `reqTraceAV17.cc` (7, `tools/genreqtest.py`), `reqSwitchAV17.cc` (31 traced requests with a switch over the id, `tools/genreqsw.py`), `respAV17.cc` (3 SA responders, `tools/genresp.py`).
- Shapes: two int arguments with an immediate (`op(p.f, 0)`) are `P2 t = { p.f, 0 }; op(t)` for the first call of a callee, plain ints for later calls (`mov #0,r6` before `mov r8,r4` in the firmware; the callee really takes one `unsigned long long`, see `saWriteWide.cc`); the case constant must be written as the literal in `req(0xc0000003, ...)` (`req(p, ...)` reuses the register); `sub()->m_in.m_f` at offset 64+40 gives `add #64; @(40,r1)`. A lock check whose both exits destroy a local is `if (lock != -1) return;` (not `== -1`). Responder: the early `short v = p->m_36` keeps it in r8, `M *pm = &m` keeps the message address in r11, block order error arm then ok arm needs `goto ok;`, and an op that writes straight into the message takes `&pm->m_N`.
- `090b8924 090cbe2c 090e9a1c 09100134` (`audio/saRequestCheck.cc`, by hand): `if (check(h)) return; if (p.m_head.m_code == 1000) { info(msg, name()); if (!m_stub) assert; m_stub->put(...); }` with `const H &h = p.m_head` only where a value is read through it after the check (`h.m_8`, `h.m_16`); reference arguments are spelled `p.m_head.m_8`.
- Struct trace dumps (`audio/structTraceDump.cc`, by hand): `unsigned char`/`unsigned short` members passed straight to `trace.info`, flags as `m == 0 ? strFalse : strTrue`, a trailing sign-extended byte is `char`.
- `0911b388` (`audio/saListWrite.cc`): a list of `unsigned short` written as `const short &v = list[i]; opB(v);` (the temporary is the `mov.w r5,@r14` store ahead of the `exts.w`); `090d3410` (`audio/saWriteStrings.cc`) is `genlockedser3.py` output; the string-object static initializer 0x8363ec0 is in `audio/staticInitMixerName.cc`.
- `090dcbe0` (`audio/saRead.cc`): the reader `FUN_086ffaec` returns `unsigned long long` into a 64-bit local, stored to an `unsigned` field after the lock check.
- `0908a1d8` (`audio/saAttributeRequest.cc`): plain `int` members at 120-136 of the stub give both bases (`add #64` with `@(56)`/`@(60)`, `add #124` with `@(4)`...); no union is involved.
- Parked: the 11 larger SA responders (`090f4260 090d7094 0909d548 ...`: several `v == C` arms, message objects with constructor). `0906cf98` (proxy response dispatcher): 14 halfwords, the firmware's attribute arms are `add #64,r2; mov r2,r5; add #48,r5; mov.l @r5,r5` where ours folds `add #112`; `p` in `r2` (register variable) fixed the rest; sub-object accessor, pointer and reference locals and a base class tried. `090854b4` (proxy handler): about 100 halfwords, `m_140` read as `mov.w 0x8c,r0; @(r0,r11)` (ours base plus offset), `d+84` unfolded in id `0x80000003`, the type spill before `bt.s`; the empty `case 0x80000000` stays in the table as `{ int unused = m.m_140; break; }`.
- Untried: about 460 functions stay in asm in 0x9060000-0x9120000 (about 220 over 140 instructions; the trace-based SA writers with 9758/970c chains, 1000+ instruction switch handlers, the 84 enum-name returns calling `FUN_086fb7b4`, create-and-fill and byte-zero constructors at 0x9060xxx-0x9078xxx).
## Media leftovers, round 16 (mmi-med15)

- Matched under `media/CMed15A-C.cc` (3): `087c046c` (a reset that calls `g(this + off)` for 16 offsets, then `((Sub *)(this + 0x4ac))->h()` and `->k()` as members of the sub-objects, not of `this`), `087c354c` (`CMed15B.cc`: sibling of `CPMMEPlayerFolderCtrlAdd::add` without the `remove`), `087cbdac` (`CMed15C.cc`: constructor with a `#pragma interface` class, `_ZTV...=0x096258c4`, two `long long` zero members give the two zero registers, the sub-object constructor sits between the zero member inits).
- A `CHBVariantListBuilder(2, n)` select (`087ce610`): `this`/`dms` in r13/r12 against r12/r13 with derived variant classes per value type and a `Sub *s = &m_4bc` local. Its siblings `087c0064 087bfaf4` matched with the one `CHBVariant64` class of `mme/CMediaQuery.h` (all constructor overloads, one destructor), temporaries passed to `append` and plain member access (`m_modeCtrl.m_waitQuery`); not retried with that shape.
- Left untried: 367 functions in 0x8770000-0x87d4000 (about 60 of 80-125 instructions, mostly `CHBVariantListBuilder` selects with a `CHBTrace`, 110-250 instruction class bodies and constructors at 0x8770000-0x8790000 and 0x87b0000-0x87d0000), 25 external-media functions in 0x85d2000-0x85df000 (81-675 instructions), and the five browser handlers (240-1168 instructions).
## Bluetooth, SMS, eng, USB, DevCtrl and browser round 16 (mmi-bt24)

- Matched (10): `bt/CBTBt24B.cc` (`08837444`: counter struct at `this + 0xbc`, `unsigned v = *a; limit = v; if (v > 20) limit = 20;`, `register ... __asm__("r0")` for the hmi and for the callee), `bt/CBTBt24A.cc` (`0883852c 088385e0`: `CBthsPhonebook` handlers with the `m_hmi` proxy call), `usb/CUsbBt24B.cc` (`089c6b88 089c6fc8`: trace plus three-case switch dispatchers, cases ascending), `usb/CUsbBt24C.cc` (`089c6c34`), `usb/CUsbBt24D.cc` (`089c7f84`: `new` plus a four-argument init, `self` dummy first parameter), `hb/CHBBt24B.cc` (`08f83de0`: `if (c) assert` inverted, `useD` declared `int` for the `jsr @r0`), `browser/CBrowserBt24A.cc` (`0881e8d4` D0 and `0881ea38` ctor, `-fno-optimize-sibling-calls`).
- Shapes: a proxy field at `+0x134` read as `((char **)m_hmi)[0x134 / 4]` gives the `mov r2,r0; @(r0,r1)` index form (a `->m_134` or cast-sum read splits it as `0xfc + 56`); `register void (*fn)(...) __asm__("r3") = ...` and `register char *vt __asm__("r1")` pins the callee and vtable registers where the firmware swapped r2/r3 or r0/r1; `char *s = m_30; s += 112; *(int *)s` gives `add #112,r1; mov.l @r1`.
- Parked: 

- Near misses recorded from round 15: `08836898` (twelve `add(this + off, 0xc000000N, 0)` calls and a six-store tail: callee addresses r8/r12/r9 and code constants r9/r13 come out in other registers, every ordering of the local pointers tried gave the same split).
- Left in asm in the area (untried, about 410 after this round): 0x8830000-0x8840000 about 75, SMS FSM 0x8970000-0x8990000 about 100, eng 0x88fe000-0x8930000 about 150, USB 0x89c0000-0x89c8000 about 40, DevCtrl 0x8f80000-0x8f90000 about 30 (most over 100 instructions), browser 0x8810000-0x8820000 about 17 (all over 100); the large Bluetooth 0x84 bodies are listed under bt21. The small ones left are the parked shapes above.

## Audio/tuner round 18 (mmi-av18, 0x9060000-0x9120000)

- Matched (43): `audio/serChainAV18.cc` (`090dfc54`, `tools/genserchain.py`: `if (!this) assert; op(p); if (lockStatus == -1) { op(p + 72); ... }` untraced SA writers, `-fno-optimize-sibling-calls`), `audio/enumIntAV18.cc`, `enumIntAV18B.cc` (`tools/genenumint.py`: `int map(int v, bool flag)` enum-to-enum twins of `genenumname.py`, two switches plus `enumFail` and `-1`; `GEN_FORM=goto` writes `{ r = N; goto out; }` arms for the shapes whose firmware keeps one shared `mov #-1` tail), `joinAV18.cc` (`0907a428`, `0907a4b8`: `*out = first; CHBString tmp; for (i < l->m_count;) { if (i) *out += sep; e = l->at(i++); *out += fmt(e, tmp); }`), `reqSwitchAV18.cc` (`090c8dd4 090cb4dc 090fdb70`, `tools/genreqsw2.py`: traced request handlers whose `switch (p)` is a two-case compare chain instead of a jump table).
- Parked: the list-loop SA (de)serialisers `090df9bc 090dfd2c 090dffc0 090dfdd0 090e0074 090e4580`.
- Untried: about 310 functions stay in asm in 0x9060000-0x9120000 (about 140 byte/short zero-store constructors and small helpers at 0x9060000-0x9080000, 13 `086fd83c` SA handlers of 350-950 instructions, `086fb7b4` enum switches of 140-850 instructions with 56 candidates, and 1000+ instruction switch handlers).
## Audio/tuner/speech round 19 (mmi-av19)

- Matched under `audio/FsmAV19A-B.cc`, `sortListAV19A.cc`, `traceAV19A-G.cc`, `smallAV19A.cc` (46): the sorted-list family at 0x8438xxx/0x8439xxx/0x843fxxx (`lbf`/`find` over `at()` and a 16-bit key compare, `K` key with a ctor/dtor pair; the `cmp` of `08438ea0` is defined in C), the traced `CTVTuner` forwarders at 0x8437xxx (`08437128 084371c8 08437268 084373c0 08437488 08437308 08437550 0843761c`: unsigned byte arguments passed by `const U &` after a permutation, vcall slot through `self + 20`; `08437cac 08437d14 08437d7c`, `08437b7c 08437c04`), `0836347c 08363774 08364624 08364694 08364768` (`register char *o __asm__("r0"/"r2")` for the field-test-then-call shape), `083659a0` (jump-table switch to an `int` local), `08363ba8 08364258 0836446c` (local struct passed by member addresses, `register ... __asm__("r2")` for the sub-object pointer).
- Left untried in the area (about 400): 0x835xxxx FSM bodies (about 190, 60-1100 instructions), 0x8425d1c-0x84266a0 trace family (parked), 0x8420xxx list bodies (115-190 instructions), 0x8600000-0x8610000 about 56, 0x89b0000-0x89c0000 about 60.
## Media leftovers, round 17 (mmi-med16)

- Matched `media/CExtMed16A.cc`: `085d3948` (trace and a `switch` on the message code, case order `0xc0000005`, `0x80000000`, default; `int e = p->m_ec; int *q = &p->m_100; int v = *q;` before the test keeps `add #100` unfolded). Parked `085d39d8` (trace, `FUN_0874fe26`/`FUN_0809d03c` bool chain and two vcalls: only the tail `self + 88` byte load differs, `mov r9,r1; add #88,r1` in the firmware against `add #88,r9`; `unsigned char` field, `int` and cast returns tried).
- Matched under `media/CMed16A.cc` (2): `087971cc` (`if (m != 1) { if (m == 2) {...} } else tail`: the `==1` tail block sits after the `==2` arm), `08794328` (three `self ? self + n : 0` arguments held in locals before each call, the field loaded inside the call expression with `self + 64 + n`).
- Parked near misses: `08773ea8`/`087b58b8`/`087d17d8` (trace, `CHBList` find/at, `{pfn, delta}` call as raw `m_fn & 1` and a vcall slot 4; all but the register split match: the firmware keeps `a` in r11 and the find callee in r12 where ours shares r8 with the later index), `087835c8`/`087a1150` (three `if (self->m_24)` vcalls, nested; only the last `b->m_2` test differs: firmware `mov r8,r1; add #2,r1` in a `bf.s` slot, ours `add #2,r8`), `0879a6d0` (`s->m_24 || s->m_20` tail call: base in r1 and `m_24` in r2 in the firmware), `087857ac` (`i` read through `mov.w 0x198,r0` indexed in the firmware, ours folds to `0x17c + 28`), `087846bc` (self/a registers r8/r9 swapped; `register __asm__("r8")` makes it worse), `087755a4` (12-byte local copy in reverse order: only the middle store base `@(4,r8)` against `@(8,r14)` differs).
- Left untried in 0x8770000-0x87d4000: about 340 functions, none under 30 instructions; singletons beyond the parked ones are big constructors, trace selects and `CHBList` iterations.
## Bluetooth, SMS, eng and USB, round 25 (mmi-bt25)

- Matched (29): `bt/CBTBt25A.cc` (22 `CBthsPhonebook` handlers at 0x8832000-0x8839000: trace plus `m_hmi40->bthsId()` plus proxy vcall plus gate reset `busy = 0; id = -1`, the older parked `08833b48`-style `0x134` split solved by `register int k __asm__("r1") = 0x134; __asm__("" : "+r"(k)); proxy = *(char **)(hmi + k); ... k -= 20/k += 44; fn = *(int *)(vt + k)` with `vt` pinned r0 and `fn` pinned r3), `bt/CBTBt25B.cc` (`08972cd4`: FSM constructor, `p[16] = 0` through an `int *` parameter gives the `@(0,rN)` store, `-fno-optimize-sibling-calls`), `bt/CBTBt25C.cc` (`089894dc` key search in a `CHBList`), `bt/CBTBt25D.cc` (`089881b0`: `m_20 = 1` before the `assign` call lands in the `jsr` delay slot), `usb/CUsbBt25A.cc` and `B.cc` (`089c7278`/`089c71f4` D1/D0, D1 needs `-fno-optimize-sibling-calls`), `eng/CEngBt25A.cc` (`0891cc0c 0891b754` proxy-client constructors: `p[16]`/`p[17]` direct stores give the `@(0,rN)` form, a `q = p + 16` local does not).
- Shapes: a counter block at `this + 0xbc` or `0xfc` is `(T *)(0xfc + (int)this)` (a member struct splits the constant); `if (v) {...} else {...}` with `gate->busy = v` in the zero arm; `jsr @r0` callees of a `this + off` sub-object are declared `int`.
## Audio/tuner/speech round 20 (mmi-av20)

- Matched under `audio/*AV20A.cc` (32): `reqAV20A.cc` (`09065998 090661c8 0907064c 090708d0 090721b4 0908034c`: proxy requests `proxyTrack(++m_16)`, `newMsg`, payload stores, `proxySend`; store order follows the firmware, `putW` for `const short &`), `eqAV20A.cc` (nine field-by-field `==` chains with `0806d7e8`/`0907b03a` sub-compares: `if (a == b) r = 1; else if (... && ...) r = 1;` where the firmware has the `a == b` shortcut, plain `&&` otherwise; `long long` compares for adjacent field pairs; signed byte compares need `signed char` locals with `q == p`; `09073518` is a 32-case `unsigned char` string switch with `p + 12 + 12k` labels), `ctorAV20A.cc` (`0907a9d0`), `listAV20A.cc` (`0907f2f4`, `0907f284`: `count` and `find` over a `{m_4, m_16, m_28, m_40}` list), `enumIntAV20A.cc`/`enumNameAV20A.cc` (11 enum maps after `tools/genenumname.py` learned the `braf` byte-table and `mova` jump tables), `traceAV20A.cc` (`08368b64 08368c18`), `smallAV20A.cc` (`0836d6b0`: `int r = 0; Node *head = gHead;` before the `while (gHead)` walk).
- Untried: about 340 functions stay in asm in 0x9060000-0x9120000 and 0x835e000-0x836fff (about 60 under 70 instructions: byte/short zero-store constructors, struct-trace dumpers, `0907xxxx` SA writers with locals; the rest 70+ instruction SA request, `086fb7b4` enum and `086fd83c` handlers).

## 0x8420000-0x8440000, 0x8600000-0x8610000, 0x89b0000-0x89c0000 (mmi-av21)

- Matched under `misc21/` (29): list wrappers (`084383f0`, `08439d5c`, `0843ac4c`, `084389f8`: forward to the index/remove/insert helper with `i, i` or `*self, 1, i`), `CHBList<T>::remove` instances (`084340e8`, `08439ce4`, `0843abd4`), destructors/constructors (`0843e628`, `08437728`, `084376ec`, `08422fb8` with `char *q = self + 0x2fc` shared, `089b8b84`/`089b8cb0`, `0843f488` with `-fno-optimize-sibling-calls` and `a >> 8, a & 0xff`), `089b89d0`/`089b8a8c` (jump-table switch of `setk(o, n)` / `setp(o, &v)` arms), `08433768` (genstreamlist), the 0x2eb/0x28a/0x2a1 factory trio `0843e5b0`/`089b8d98`/`089b8e70` (same shape as `f08f83de0`; the third needs the result in one local across an if/else and `(int)(a == 0) & (int)(b == 0)`), trace bodies `0842700c`, `08438a24`, `0843d6cc` (`-fcheck-new`), `084364f4`, `08436900`, `08439d84`, `084378a0`, and two `hbListCopy` instances (`0842a4ac`, `08437e80`: element `struct { char m[2 or 4]; }` so the copy is a `memcpy` call, not a load/store).
- (`08438ec0`/`0843989c`/`0843fb60`/`0843fbf0` matched in `audio/audioParkedLowerBound.cc`; `089bad70` matched in `audio/audioParkedRetries2.cc`.)
- Untried (about 300 functions in the three ranges): 0x8420xxx list bodies (116-187 insns), 0x8430xxx-0x8439xxx traced switch handlers and list helpers, 0x8600000-0x8610000 and 0x89b0000-0x89c0000 bodies above 80 insns; `08425fd8`-style functions share the parked delay-slot problem. The 37-insn `genstaticinit` leftovers (`08423540`, `08426720`, ...) start 4 bytes late and are already covered.

## Media and external media, round 18 (mmi-med17)

- Matched `media/CMed17A-E.cc`, `CExtMed17A/C/D/E/F.cc` (17): local-static `CHBString` getter `087b7964` (the `static CHBString s` guard/`__tcf` pair needs `_ZGVZ..`/`_ZZ..` names in asmtree-syms and `clscheck.py`/`splitfuncs.py` now drop their `.local`/`.comm`), `CPMediaPlayerPresCtrlDefaultImpl`-style `setFolderForPlayMode`/`setPlaybackMode`/`mmePlayState`/`requestSkip` copies (`08791820 0879bbe0 0879b260 0879b394 0879acd8`), folder-path helpers `08789c9c 087972b8`, `CHBList` iteration `085d4d6c`, a three-argument lookup-or-create family (`085d59a8 085d5a80 08781450 08781528`: `if (c) assert; getA(); t = (uchar)getC(x, getB()); r = lookup(o + 4, key); if (!r) { r = new; if (r) ctor; reg } else init`, the `a == 0` variant tests `int none = !pred(); int zero = !a; if (none & zero)` and returns through a shared `r`), a `FUN_0874fxxx` getter chain `085d3f40`, and two chains with trace calls `085d4e2c 085d2e80`.
- Shapes: `self + 56` list address is computed lazily when the cast is written at each index (`(*(L *)(self + 56))[i]`), a local `L &list = m_list` hoists it; `*(vt + 20)` vcall with a stack argument stores the argument after the vptr load (`int vt = *(int *)o; arg = i;`); a condition ending the chain and a failure branch with `return` keeps the error block before the success block (`if (!(a && b)) { error; return; } ok`).
- Left untried in 0x8770000-0x87d4000 and 0x85d2000-0x85df000: about 255 functions (none under 60 instructions besides the parked), mostly large constructors, `CHBVariantListBuilder` selects and the 0x85d9000-0x85de000 error-name chains; browser handlers `0839e4e8 0839f594 083a05a4 083a2520 083a2c84` (240-1170 instructions) not touched.

## Bluetooth, SMS, eng and USB, round 26 (mmi-bt26)

- Matched (18): `bt/CBTBt26A.cc` (`08833c04`: `CHBString` copy to a proxy slot `0x13c + 32`, `k = 0x134` pinned r1 with `char *h = (char *)m_hmi40` read first, callee cast to `int` for `jsr @r0`), `bt/CBTBt26C.cc` (`08838374 08838d4c 08838f68`: `*a == 0` / else `m_hmi` proxy vcalls, slot `0x24c/0x264/0x268`), `usb/CUsbBt26A.cc` (`089c72d8 089c7b4c`: assert on `c != 0`, `unsigned char idx = f(o, key())`, find-or-new), and D0/D1 destructor pairs with the same body (D1 in a `-fno-optimize-sibling-calls` file, no `delete`): `eng/CEngBt26A-D.cc` (`0891831c 089183e4`, `0890e424 0890e568`: pointer-array delete loop), `bt/CBTBt26F-M.cc` (`08988df8 08988f1c`, `08831544 08831714`, `08839618 08839864`, `0897ab7c 0897ad80`).
- Shapes: in a destructor `register int k __asm__("r0") = N;` then `*(self + k) = v; k += 16;` gives the `@(r0,rN)` store chain; derived pointers are declared at their store (`char *p = self + N; *(char **)p = v;`) so the register assignment follows; a vtable plus constant (`d_ + 72`) is `v0 + 72`; `s5 += 28` instead of `s5 + 28` gives the in-place `add #28,r2`; a `CHBTrace` block scope inside a destructor ends before the sub-object calls; `void (*f)(char *) = g;` pins one callee register for repeated sub-object calls.
- Not a function start: `089c5dd8` (a static initialiser that begins at `089c5dd4`).
- Left in asm and untried in the round's area: about 310 (cbths 0x8830000-0x8840000 ~45, SMS FSM ~80, eng ~125, USB ~20, browser 15 over 100 instructions each, the 0x84 bodies above). The remaining small ones are constructors with many vptr stores (`08834c10`), 64-bit mask loops () and multi-callee request senders (`0891826c`); destructor pairs not detected by `mov.l r1,@r4` in the first 30 instructions may still exist.

## Audio, tuner and speech, round 22 (mmi-av22)

- Matched (35 functions in `audio/AV22A-AB.cc`): copy constructor with eight byte members and a short (`S0907c2` member-wise init list, not a char-array copy, which turns into a post-increment loop); by-value argument constructors with `StrA &operator=` calls (`08360110`: `unsigned char` stack argument gives the `extu.b`; `09073b8c`: `const T &` parameters; `09076c64`); byte/short zero-store constructor `0836fda0` (member offsets by declaration, no pad member before an aligned int); `strdup`-style helpers and a buffer arena in the slim string runtime (`09079178` (CRC-16 0x1021 over a byte list), `0836ce48` (three guarded secondary-vtable vcalls; the `const short *` pair parameter folds `b + 2` into r8, a `const P2 &` struct reference keeps the `add #2` copy), `0906b0d0` (`CHBList` copy constructor with 184-byte elements: the genlistcopyctor template with `N=184`, whose generator only accepts `mov #N,r1` sizes), `0907d8ec`, `0907d858` with a two-word va_list local stored high word first, `0907f4d8` with `(p == 0) & (n != 0)` to avoid `extu.b`, `0907e410`, `0907f754`, `0907f528` base64 length with `do { s--; n--; } while (*s == 61)`); `CHBString::operator=` name switch `0907ad68`; enum name/int switches `090c4360`/`090c44dc` built by hand from the firmware tables (genenumname fails on `.ualong` pools; table entries are byte offsets from the `braf`+4); trace functions `090c4bbc` (`if (chk) return; return;` keeps both cleanup paths), `090c4c10` (short read before the call), `083681ac`, `0836774c`, `09078cbc`, `09078e98`/`09078f1c` (`for (char i = 1; i >= 0; i--)` byte emitter, `short` vs `unsigned short`); assignment operator `0907c604` (`&o != this`, base call returns int); constructors `0907caf0` (everything in the init list, stores precede the sub-constructors) and `09083c58` (derived class over a base constructor with arguments, vtable `_ZTV=vptr-8`); destructor pairs `08365db4`/`08365d14` (`delete` of five polymorphic pointer members; the earlier free-function attempt had the delay-slot mismatch), `0836fef0`/`0836fe5c` (class with a member at +4 whose destructor the firmware calls last) and `08377c98`/`08377cdc` (array member of 36 objects), with class headers under `#pragma interface`; `083661c0` (D1 whose first 4 bytes the asm tree puts in the previous function: a `FUN_xxxxxxx4` file with a vtable slot at a-4 is a real, untried D1/D0).
- Parked: none (all previously parked `0907643c`, `0907df3c`, `0907dbd0`, `09076a58`, `0907d7d0`, `0907964c`, `090749f4`, `0837544c`/`08375570` matched in `audio/audioParkedXmlList.cc` and `audio/audioParkedDtorNoGcse.cc`).
- Left untried in 0x835e000-0x836fff and 0x906-0x911 under 70 instructions: `0836e12c` (traced jump-table switch); the 0x908-0x911 SA bodies of 200 and more instructions. The area is exhausted except those traced switches and the large bodies.
## 0x8420000-0x8440000, 0x8600000-0x8610000, 0x89b0000-0x89c0000 (mmi-av23)

- Matched under `misc23/` (about 27): deleting/list dtors (`08423048`, `08433600`, `086017fc`, `086018d0`, `0843f990`), traced vcall forwarders and byte-packing handlers (`0842f124`, `0842f2a0`, `0842f478`, `08430358`, `0843da00`, `0843db1c`, `0843dbc4`, `0843ddf4`, `0843dff0`), clear-field forwarders (`0843eab8`, `0843ef34`), key-remove loops (`08439e08`, `08439ec0`, `0843ac74`, `0843b2d4`, `0843c3f0`), `08605f48`, FSM triggers `084209b0`/`08420af4` (generated).
- Index trick: `int k = N; ((int*)p)[k]` avoids the `add #N` split of large field offsets; `const int &` with literal arguments gives the stack temporaries.
- (`089b6b5c`, `08437fb8`, `0843aac4`, `0843df00`, `0843dcb4`, `08430120`, `089b318c` matched.)
- Untried: the two-arm FSM triggers `08420c38`, `08420ddc`, `08420f80`, `0842178c` (157 insns, same shape as `fsmTrig836AV10.cc` with owner at +4, `m_32` at +32, sub at +64, check `0841a240`/enter `0841a27c`/leave `0841a058`; only the info constants and line numbers differ) and the remaining 0x8420xxx list bodies and 0x8430xxx-0x8439xxx handlers.
## Media and browser, round 19 (mmi-med18)

- Matched `browser/CBrowserMed18A.cc` (5: `088168d8 088181ec 088141c0 08814310 08813218`), `media/CMed18C.cc` (`08780eb8`). Shapes: trace `debug` arguments are `a->c_str()` of `const CHBString *` with the first call result in a local declared before the call (`const char *n = name(o); trace.debug(f, n, ...)`); an out-of-line `CHBString` getter returned by sret is `CHBString name = get(o);` and a temporary passed as `const CHBString &` in the call expression (`send(o, k, CHBString(name), CHBString(lit), 3, 0)`) gives the `add #-8,r15` before the temporaries; a vcall base `o = self + K` and `*o + 124` are read before a later `CHBString` local; `if (c) trace.warning(..);` followed by unconditional vcalls; nested `switch (a) { case 0x202: switch (b) {..}` with `int *sp = (int *)(*(char **)(self + 0x7d4) + 108); switch (*sp)` (pointer local keeps the `add #108`) and `int c = (v == 0) | (v == 2); if (c)`.
- Left untried in asm (stale asm tree, base `0d697f7a7`): about 353 functions in 0x8770000-0x87d4000, 35 in 0x85d2000-0x85df000 (the 0x85d9000-0x85de000 error-name chains read caller register r2 and are 200-650 instructions), 22 in 0x8810000-0x8820000 (constructors with constant stores `0881aa1c`, `088179d4`, `08817b24`, `08812970`, `0881e248`), the five 0x839e-0x83a2 browser handlers (240-1170 instructions).
## Bluetooth, SMS, eng and USB, round 27 (mmi-bt27)

- Matched (17): `bt/CBTBt27A-E.cc` (CBths handlers `088388bc 0883717c 08834c10 088310cc 08831190 08830dc0 088301f0 08837ab8 08836990`), `eng/CEngBt27B-F.cc` (sqlite request wrappers `088fff3c 089002c8 08900004 089003a4 08900488 088ffd40 089006e4`, constructor `089008f0`).
- Shapes: in a trace function with two `&w` stack locals, `int w1, w2;` declared at the top and `register int k __asm__("r2") = 2; w2 = k;` fixes `mov #2` landing in r1 (`088fff3c`, `089002c8`); `CHBString s;` declared after the first `t.info` (`08900488`); `ok &= -(f(h) == 101)` gives `movt/neg/and`; `s.format(f, (int)*p, (int)*p)` loads r6 first, a `short i` loop counter gives `exts.w`; nested `if (u[13] == 2) { if (w == 2)` keeps two `cmp/eq` instead of `movt/and`; `register unsigned left __asm__("r2")` plus `v __asm__("r5")` pins the `cmp/hs` temporaries; `(*c)++` as a value gives `mov r1,r3; add #1,r1`; `(self + 112)` stays out of a `self + 64` struct base with `__asm__("" : "+r"(c))`; a `CHBString` constructed after the field stores goes in its own block; CHBList ctor with embedded trace (`08834c10`): `p[4] = 0` before the sub-object call, `int z` assigned right before `resize`.
- Parked: //.
## 0x8420000-0x8440000, 0x8600000-0x8610000, 0x89b0000-0x89c0000, round 24 (mmi-av24)

- Matched (45) under `misc24/`: FSM triggers `FsmAV24A/B.cc` (`tools/genfsmn.py`, N check arms with optional exit/owner slot/enter and state store, optional `int` parameter: `08420028 08420174 08420348 0842051c 08420c38 08420ddc 08420f80 08421124 08421308 0842162c 0842178c 08421930`), traced forwarders `FwdAV24A/B.cc` (`tools/genfwdtrace.py`, `p = this->m_p; if (p) p->slot(args) else this->vslot(&p)`: 14 plus `0842647c 08426500` by hand), devctl setters `DevctlAV24A.cc` (`08430e54 0843117c 08431264`), `HelpAV24B/C.cc`, `TraceAV24A.cc` (`08427138 08426b00 08438564 08436eb4 089b4d04`, `0842f22c 08436888 0842a2d8 0842ac5c 0842aae8 0842aa1c 0842acf4 0842a924`).
- Shapes: `mov r14,r5` in the `bt.s` delay slot of the forwarders needs `struct { CHBTrace t; char *p; }`, `register char *b __asm__("r5") = (char *)&l;` before the test and `b += 4; __asm__ volatile("" : "+r"(b));` plus a pinned `register int k __asm__("r1") = V; __asm__ volatile("" : "+r"(k));` in the else arm; a `bool ok = 0` zero kept apart from other zeros by `__asm__("" : "+r"(ok))` right after it (`08430e54`); `register int ok __asm__("r9") = 0` fixes the result register of a bounds-checked table read (`08427138`); the compare-tree enum-name switch (13 cases, no jump table) is a plain `switch` with the default string preloaded (`08426b00`); `register int k __asm__("r0") = 0x3c4; ... k -= 88;` gives the `@(r0,r8)` chain and `register char *o __asm__("r5")` pins the argument (`089b4d04`); a field read `*(int *)(self + k)` with `register int k __asm__("r0") = 0x80` for `mov.w 0x80,r0` (`0842f22c`).
- Matched since: (`084353fc`, `0842bcf0`, `08438ec0 084396b4 0843989c`, `089b8948`, `0842f0b0`, `08430f14`, `08432cb4`, `0842a64c`, `08433a90`, `0842ab90`, `089b318c`, `08429c48`, `0842a0f4`, `089b5ddc` matched.)
- Left in asm and untried: about 228 functions in the area (0x8420000-0x8430000 ~60 list/handler bodies of 60-480 instructions, 0x8430000-0x8439fff ~70 traced handlers of 70-520 instructions, 0x8600000-0x8610000 ~60, 0x89b0000-0x89c0000 ~65); no other repeated instruction signature was found.
- More shapes (av24): a loop-invariant `char *lp = self + 68;` declared before the loop gives the hoisted `add #68` (`0842a924`, `0842ac5c`), a `self + 68` used only after the loop stays a recompute from `self`; locals declared after the first `t.info` (list/struct ctors) put their `add #8` after the trace call (`0842acf4`); a copy `char *y = x; f(&y)` keeps `x` in its register (`0842ac5c`); three separate `list[i].field` reads give three `jsr` calls (`0842aa1c`, `0842a924`); `-fcheck-new` for `new` results tested before the constructor call (`HelpAV24E.cc`).

## Audio/FSM/media round 25 (mmi-av25)

- Matched: `audio/saMsgAV25.cc` (`090c5660`, `tools/gensamsg.py`: `trace.info(msg, name(), p->m_0, b ? A : B)` then an 8-byte `struct { short; short; int; }` message at `r14 + 4` with `m_2 = 0x9000 + k; m_4 = p; m_0 = op0(); send`).
- The `trace.info` + stack message writers of 71/77/79 instructions in 0x9080000-0x9120000: see `gensarequest.py` above (the 71-instruction ones match with `-fno-gcse`; the 77/79 ones with a message constructor stay parked).
- Parked chunks that are not functions (start in the middle of a body or leave `r1`/`r2` undefined): `087cfe34` and the 37-instruction `08084d62`/`08084e20` pool tails at 0x9080810-0x90a0000, `083661c4`.
- `genenumint.py`/`genenumname.py` take the address file in `GEN_CANDS` (`GEN_ONLY` is a literal list): on the 0x9080000-0x9120000 leftovers all 37 int and 19 name candidates still fail (compare-tree tails).
- Untried: about 200 functions stay in asm in 0x9080000-0x9120000 over 70 instructions (SA writers with locals, `086fb7b4` enum switches, 1000+ instruction handlers), 31 FSM bodies of 70-1100 instructions in 0x835e000-0x836fff, and about 215 in 0x8770000-0x87d4000 (constructors with `CHBString`/`CHBList` member runs such as `0878c764`, `CHBVariantListBuilder` selects).

## Bluetooth, USB, browser and media, round 29 (mmi-bt29)

- Matched (47): `hb/staticMultiBt29A.cc` (9 static-init functions of 140-1700 instructions, `tools/genstaticmulti_eng.py` over the whole area), `browser/CBrowserBt29A.cc` (10 browser FSM triggers with `isInState` arms that trace and call a slot of the object at `this + 32`, `tools/genfsmtrigger4.py`), `bt/CBTBt29A.cc` (assert-forwarders with 2 and 3 arguments), `bt/CBTBt29B-F.cc` and `usb/CUsbBt29A-B.cc` (`CHBList` instances, array/list equals, `setter2`), `bt/CBTBt29G-J.cc` (CBths handlers and a D0/D1 pair `08834154 08834070`), `browser/CBrowserBt29B.cc` (`0881fbf0` constructor with a vptr, empty `CHBString` members and an empty trace block), `usb/CUsbBt29C-F.cc` (`089c2074` factory that stores through the unchecked `new` result, `089c0320 089c0390` get-and-use helpers, `tools/genctorconst.py`: `089c19b4 089c39a8` constant-store constructors whose members are declared in offset order and initialised in an init list, CHBString members from one literal; `CHBList<E68>` copy constructor `089c45c0`).
- Generator lessons: generators that count literal-pool words (`len(pool) != 2`) fail whenever a matched function follows in memory, because the asm file carries that function's bytes as trailing `.long` words; `tools/genlistdtor2.py` now cuts the pool to its first two entries. `out/sanit.py`-style truncation of every asm file at its last pool reference (and rerunning all `GEN_ONLY` generators) is the cheap way to find more. Power-of-two element sizes use `shld` instead of `mul.l` (`CHBList<E8>::CHBList(int)` `0881fa04` by hand).
- Shapes: 2-argument assert forwarder `g(p, self, a, b)` needs `register int aa __asm__("r6") = a; register int bb __asm__("r7") = b;` (else `a` lands in r2); 3-argument one with a stack argument needs `register char *s3 __asm__("r3") = self; register int a1 __asm__("r1") = a; register int b2 __asm__("r2") = b; __asm__("" : "+r"(s3));` (barrier on the pointer only); a vcall whose stack argument is pushed before the vptr load: `register char *vt __asm__("r0"); ((Fn)*(int *)((vt = *(char **)proxy) + k))(proxy, ..., b)`; a counter at `this + 124 + 12` shared with the hmi at `this + 64 + 12` is `char *c = this + 124; ++*(int *)(c + 12); char *b = c - 60; hmi = *(T **)(b + 12)`; `register int g __asm__("r1") = 0x588; register char *h __asm__("r0") = hmi; *(int *)(h + g)` gives `mov.w 0x588,r1; mov r2,r0; @(r0,r1)`; D1 locals `char *b = self + 20; char *a = self + 48;` in that order fix r10/r9; callee `int` for a `jsr @r0` load.
- Left in asm and untried in 0x8830000-0x8840000, 0x89c0000-0x89c8000, 0x8810000-0x8820000, 0x85d2000-0x85df000: about 215 functions (cbths 84, usb 51 including about 10 47-instruction leftovers that start inside a static init, media 48, browser 34), of which 84 are 100 instructions or fewer. The big ones are `089c51ec` (1270), `085d7e40`/`085dcd64`/`085dad1c` (570-675).

## Bluetooth, USB, browser, eng and SMS, round 30 (mmi-bt30)

- Matched (31): `hb/staticMultiBt30A-B.cc` (12 static inits, `genstaticmulti_eng.py`/`genstaticmulti2.py` over the fresh pruned asm tree; the older runs predate them), `bt/CBTR30A.cc` (`089724f4` constructor, `089c369c` open with two duplicated cleanup arms, `0890e690` `hbListCopy` of 6-byte elements), `bt/CBTR30C-F.cc` (`CHBList<E20>::remove` `08922194`, `hbListCopy<E24>` `08985a60` and its copy constructor `08985adc`, `CHBList<E6>` copy constructor `0890e70c`), `eng/EngR30A-B.cc` (sorted-list `insert` `08921dfc`, `hbLowerBound` with `compare >= 0` `08925154`), `bt/CBTR30H.cc` (recursive `exitState`/`enterState` `08972b74 089730cc 08973c14 0881a774`), `bt/CBTR30I.cc` (CBths handlers `08837624 08838c90 08834cec 08836db8 08838e7c 0883d15c`).
- Shapes: `if ((dst == 0 || src == 0 || n < 0) != 0)` is not the only `hbListCopy` guard: `int a = dst == 0; int b = src == 0; if (a | b) goto bad; if (n < 0) { bad: ... }` removes the `extu.b` after the `or`; `if (n-- > 0) do {...n...} while (n-- > 0);` puts the decrement into the delay slot; `(x == 0 ? ...)` spellings all add `extu.b`. A struct copy of 20 bytes is a `memcpy` call at `-Os`. `-fno-crossjumping` keeps duplicated cleanup tails when each arm returns explicitly. State-chain `exitState` switches store `m_sub[k] = v` through `register char *p __asm__("r2") = (char *)this; __asm__ volatile("add #K,%0" : "+r"(p)); *(int *)p = v;` when the firmware computes `this + K` per arm (volatile keeps the add ahead of the constant). Handlers with `local x1, x2` for the two arms of an `if/else` get separate frame slots; a callee returning `void` (`jsr @r1`) versus `int` (`jsr @r0`) changes where its pool word is loaded; `int tmp = st; f(&tmp); b[15] = st;` keeps `st` in a register.
- Left in asm and untried in the area: about 370 functions (browser `0x8810000-0x8820000` 11, CBths `0x8830000-0x8840000` 40, eng `0x88fe000-0x8930000` 159, SMS `0x8970000-0x8990000` 122, USB `0x89c0000-0x89c8000` 37), 66 of them 100 instructions or fewer; every `tools/gen*.py` family now keeps nothing on them. The CBths trace/`bthsId` handlers (`08832a34 08832c98 08833040 088336ec 088345d4 08834764 08834f10 08837f44 08839d50 08839ee4 0883b0e4`) are the likeliest next yield.

## eng and SMS, round 28 (mmi-bt28)

- Matched (12): `eng/CEngBt28B.cc` (constructors `08908804 0890a908 0890652c`), `eng/CEngBt28C.cc` (eight-case request switches `089076dc 08909454 0890bae4`), `eng/CEngBt28H.cc` (`08900590`), `eng/CEngBt28I.cc` (`08900cdc`), `eng/CEngBt28J.cc` (`08900e1c`), `eng/CEngBt28K.cc` (`088ff97c`), `bt/CSmsBt28A.cc` (`089877cc 089876cc`).
- Shapes: a trace function with a jump table of word offsets keeps `self + 60` in each arm (gcse hoists it above the `braf`); frame objects that the firmware allocates first (`4..24`) are one local struct declared first, with plain constructor/destructor calls on its members; an argument expression containing a call, `(ctor(o, s), g[0] = 8, o)`, makes the stack adjust come before the constructor call and fixes where the `g[0]` store lands; `register int *pe __asm__("r2") = &e;` fixes the address register of a store plus stack argument; `mov #0,r1` before `mov r8,r2; add #64,r2` is `__asm__ volatile("mov #0,%0" : "=r"(z))` followed by a second volatile asm building `p + 64`; `*(*(self + 20) + 108)` read as `add #108; mov.l @r1` is `char *s = ... + 108; __asm__("" : "+r"(s));`; `cmp/eq #0` against a register pair is a `long long` parameter in `r6/r7` (`a == 0x30000`); a frame gap is a local struct `{ int e; int pad[17]; int ob; }`.
- Parked: /.
- Left in asm and untried in the area: about 110 in eng `088fe000-08930000` and 87 in SMS `08970000-08990000`, all over 60 instructions and singletons (no instruction-signature twin remains); every `tools/gen*.py` generator run over them keeps nothing. CHBList and `hbLowerBound` instances are already in `bt/CBTSortedList.cc`, `bt/CBTListResize.cc`, `bt/CBTListRemove14.cc`, `bt/CBTListDtor14.cc` under `=0x` asmtree-syms (grep those too, not only `FUN_`).

## Handlers, trace functions and parameter families, round 21 (mmi-av26)

- Matched (27, `misc26/`): `CtorAV26A.cc` (`08426844`), `AssertAV26A.cc` (`08436f00`), `CopyAV26A.cc` (`089b3710` copy constructor with a `movstrSI12` member), `DtorAV26A.cc` (`08433528` class destructor), `ParamAV26A.cc` (`08437948 08437a50`), `ParamAV26B.cc` (`08437788`, `-fcheck-new`), `TraceAV26A-O.cc` (`083677ec 089baa24 089b1e5c 0860d3f4 089b423c 08436af4 089ba720 08434d18 089b0ab4 089b1f34 089b6580 089b6d9c 089b694c 089ba8a8 089bb67c`).
- Shapes: `*(long long *)p == 0x203b2` for a 64-bit compare; switch case bodies follow source order; `const T &` parameters and `(int)x` casts give call-time stack temporaries; a vcall returning a struct is sret in r2; `int k = 27; ((int *)self)[k]` gives `add #108; @r1`; separate `return;` paths give separate trace-destructor tails; a local declared before the trace object renumbers registers; pre-constructor field loads go before the constructor in source. Parameter family: locals initialised to -1, `rd(table, name, &v)`, `getp(nm)`, call with `(int)` temporaries, `pc(p)`.
- Generators `genfsmn.py`, `genfwdtrace.py`, `genfsmtrigger4.py` found no new members in the area.
- Untried: about 160 functions in 0x8420000-0x8439fff, 0x8600000-0x8610000, 0x89b0000-0x89c0000 and 0x835e000-0x836fff, traced singleton handlers and list bodies of 100-1100 instructions, some with sret or jump tables.
## Media, external media and audio, round 20 (mmi-med19)

- Matched under `media/CMed19B-G.cc` (8): `087b5c9c` (descriptor constructor, four `Dsc(self(this), flags, long long)` members as a mem-init list, `long long` member for the zero pair), `085de598`/`085de958`/`085debc8` (`CMed19C.cc`: `strncmp` chains with `-fno-builtin`, `char buf[20]` declared before the `mid()` temporary), `08792430` (`CMed19D.cc`: `int kind = 0` instead of a `default`, case 8 split from case 7), `087925b0` (`CMed19E.cc`: message dispatcher, case order follows the firmware blocks), `08790b70` (`CMed19F.cc`: two `long long` stores through typed sub-struct casts at `+0x77c`/`+0x7bc`, `Sink *k = m_8; k->v14(&t)`), `08791d20` (`CMed19G.cc`: nested `if (a == 3) { if (id == 0x140031) {` with a `long long id` parameter).
- Left in asm and untried in 0x8770000-0x87d4000: about 195 functions of 90-1100 instructions (constructor `0878c764`, `CHBVariantListBuilder` selects trace handlers), 0x85d2000-0x85df000: 19 (200-675 instructions, error-name chains `085d9a80 085da7e8 085dad1c`), 0x9080000-0x9110000: about 180 SA writers with locals and `086fb7b4` enum switches.

## eng and USB, round 31 (mmi-bt31)

- Matched (6): `eng/CEngBt31A.cc` (`0891826c` trace + stack-argument vcall, `register char *s __asm__("r10") = self` swaps the `self`/`a` registers), `CEngBt31B.cc` (`0892a24c` byte counter, `int a = c != 112; int b = c != 0xf0; if (a & b)` gives the `negc`/`tst` pair), `CEngBt31C.cc` (`08928188` search over `CHBList<E32>` with a 32-byte local element: ctor/dtor/`operator=` as `089280f8`/`08928110`/`08928138`, `at()` is `08777728`), `CEngBt31D.cc` (`0892824c` loop `i <= n` with a 24-byte `memcpy` element copy, needs `memcpy=0x08049910` in asmtree-syms), `CEngBt31E.cc` (`0891fa9c`: `((int *)self)[16]` for the `@(0,r8)` store), `usb/CUsbBt31A.cc` (`089c48d0`: `write(self->fd, itoa(N, buf, 10), strlen(buf) + 1)` nine times).
- Not functions: the 37-instruction USB leftovers (`089c2eb0 089c3268 089c347c 089c3910 089c42dc 089c4838 089c626c 089c63a4 089c75e0 089c7e30`) start inside another body.
- Left in asm and untried: about 110 in eng `088fe000-08930000` and USB `089c0000-089c8000`, all over 100 instructions apart from the pool leftovers above; no instruction-signature twins remain.
## eng and USB, round 34 (mmi-bt34)

- Matched (12): `eng/CEngBt34A.cc` `08927fcc`, `CEngBt34B.cc` `08913fac 089132b4`, `CEngBt34C.cc` `0891e3b8`, `CEngBt34D.cc` `0892c5a0`, `CEngBt34E.cc` `0890dae0`, `CEngBt34F-I.cc` `08914768 0891541c 08915640 0892038c`, `usb/CUsbBt34A.cc` `089c7898`, `CUsbBt34B.cc` `089c677c`.
- Shapes: keyed `requestRead/Write*` handlers are `switch (*a)` over `long long` with the case list from the range tree (`key - 0x140020 <= 3` is four cases) and a default `t.warning(.., *a)` + slot call; `0891541c`/`08915640` are `int x = (u64)(*a - 0x100000) <= 0xffff | (u64)(*a - 0x120000) <= 0xffff; if (x || ... || *a == K)` and the warning arm passes a copy `int l12 = x;`; a local whose value the firmware spills after its siblings is a second variable (`int l28 = x;`, not `&x`); a constant-return jump-table (`0890dae0`) is a `switch` with cases in firmware block order and `default: return -1`; the `@(r0,rN)` field pair is `register int k __asm__("r0") = 252; ..(o + k); k += 28; ..(o + k)`; `int *q = (int *)(o + 108); v = *q;` keeps `add #108,r1; mov.l @r1,r1` unfolded; `int *c = (int *)(self + 64)` declared inside each arm keeps `self` in the low register; `char **c = (char **)(self + 124)` with `c[3]` reloads per arm; `char *vt = *(char **)p + 64;` before the local stores gives `add #64,r3` first; a switch tail that only the `0xc0000005` arm reaches must put the call inside that case (do not guess a shared break).
- Left in asm and untried: about 75 in eng `088fe000-08930000` and USB `089c0000-089c8000` (130-1700 instructions): the other `requestReadInt/ReadString/ReadBuffer/WriteInt` handlers (state-chain tails like ), and the four-digit-size bodies.

- Looked at, too tangled: `089c3798`.
- Left in asm and untried: about 75 in eng `088fe000-08930000` and USB `089c0000-089c8000` (130-1700 instructions): the other `requestReadInt/ReadString/ReadBuffer/WriteInt` handlers (state-chain tails like ), `089c40b0 089c4e9c 089c4d70 089c5f1c` (float math), and the four-digit-size bodies.

## eng and USB, round 35 (mmi-bt35)

- Matched (6): `eng/CEngBt35A.cc` `08919e14`, `CEngBt35B.cc` `0891e0bc`, `CEngBt35D.cc` `089204dc`, `CEngBt35E.cc` `0891aa8c`, `CEngBt35G.cc` `089249e0`, `usb/CUsbBt35A.cc` `089c24a8`.
- Shapes: siblings of `0891e3b8` (`switch (*a)` cases 38/39 or `*a == 1`, an `X` ctor/dtor member for the `+64+44`/`+64+36` vcall, `register int k __asm__("r0") = 0xbc` after `char *q = *(char **)(self + 60)` for the `@(r0,r1)` field read, `(l8 = 1, &l8)` comma arguments store the locals after the `add #-4,r15` and keep r1; with a `CHBString` temporary arg `const CHBString &` and `(l8 = 6, &l8)` for the stack argument); `tst; subc; add #1` is `int l = -(x == 0); l += 1;`; a local `register char *self __asm__("r10") = self0;` swaps `self` with a byte-table value register; `switch (*a)` with `case 1: case 16:` stops GCC hoisting the constants `0` and `16` into callee-saved registers that `||` gives; a dispatch `switch (r) { case 0: l = r; goto done; case 1: l = r; done: s = 0; break; default: s = 0; }` gives the `bt.s`/`bt.s` ladder with a shared tail; the constructor `Y(char *)` needs `_ZN..C1EPc` in asmtree-syms (wrong mangling only changes a pool word); `fl` declared before `key` swaps `self`/`fl` registers (`089c24a8`).
- Left in asm and untried: `089c68c8`, `089c6588`, plus the others in the round 34 list.

## SMS FSM, CBths and browser, round 32 (mmi-bt32)

- Matched (21): `bt/CBTR32A.cc` (`08832a34`: trace, six-case byte-table `braf` switch over `a` where case 4 is the default block and 5 stores 0, so the source cases are 0,1,2,3,5 plus `default`; the `self + 64` fields are written as `((int *)(self + 64))[k]` at each use, a shared `int *s` makes the tail reuse its register), `bt/CBTR32B.cc` (`0897cdc0 0897cc0c 08983ab4 089819e8 08982078 0883333c`), `CBTR32C.cc` (`08833478`: `0x134` proxy recipe plus pinned `r1 = 0x588`/`r0 = h` pair), `CBTR32D.cc` (`0883321c 08833e54`), `CBTR32E-G.cc` (`0897dfb0 0898fb94 0898fd28 089717cc 089716dc`), `CBTR32H.cc` (`0897c6b8 0897d3a4 0897e908 0897e9c4 0898a944 0898e858`).
- Shapes: the `a == 0x205` replies (`0883321c 0883333c 08833478 08833e54`): `if (a != 0x205) { char *vt = *(char **)self; l4 = 1; vcall(vt + k) } else { sleep(1000); info; z = ...; if (z) { l8 = 1; post } else { l12 = z; post } }` with the vptr read before the local store; a `+124` base that gcc folds is `char *q = self + 124; __asm__("" : "+r"(q));`; a parameter whose address is taken is spilled at entry (`mov.l r5,@(92,r14)`) and a later `int c = a;` reads it back; a `bra` early exit with its own trace destructor is `return;` in the first arm (do not rewrite as `else`); `int l4 = 0;` goes after that early return so the store lands in the `bt.s` slot; `switch` cases that are 0/1/2 with a default error and a `case` list of 8 consecutive values give the firmware compare tree; a callee reached through `jsr @r0` is declared `int`; `register int k __asm__("r0") = 0x88; *(int *)(self + k)` gives `mov.w 0x88,r0; mov.l @(r0,rN)`; a loop `for (; v == 0 && i < *keys(m); i++)` with `int i = 0; int v = 0;` before `int key = obj[6]` puts the key load in the `bra` delay slot; the `089717cc`/`089716dc` twins differ only in the extra `obj[48]` test; `self ? self + 0x394 : 0` computed into a local before the call matches the null-checked secondary base.
- Parked: none left (`0897d7e0`, `08988c9c`, `0898e36c`, `0898dcf0`, `0898fa7c`, `0897cab8` all matched).
- Left in asm and untried in the area: 83 functions outside the parked lists (browser `0x8810000-0x8820000` 11 including `08812970` 571 insns, CBths `0x8830000-0x8840000` 40 including the bthsId state handlers `08832c98 08833040 088336ec 088345d4 08834764 08834f10 08837f44 08839d50 08839ee4 0883b0e4` (100-440 insns, one `0x134` proxy arm per case), SMS `0x8970000-0x8990000` about 60, mostly 90-500 insns: `089715cc` (local list copy `831b288` with a `3` default), `08971434`, `0897d4a4`, `0897cab8` family jump tables, `089804b4`, `08980860`).
## Media and external media, round 21 (mmi-med20)

- Matched `media/CMed20A.cc`, `CMed20B-E.cc`, `CMed20G.cc` (6, plus the `__tcf_0` of `0879d924`): `0879089c` (sibling of `CMed17C` `mmePlayState`: the `CPlayerStatus` copy lives through the whole `if (state == 3)` block, `trace.debug(fmt, name(state), state)`, `int *fc = (int *)(m_10 + 0xfc); if (fc[12] == 2) mode = *fc` gives `@r4`), `087ba36c` (trace, `long long` table store, `Sink::v33()` returning `int *`), `0879d924` (`CMed20C.cc`: list find of a 56-byte element returning a function-local `static` element with an out-of-line constructor/destructor; `__tcf_0` is generated and the `calls.cc` leaf one-liner dropped; `E *r = at(); __asm__("" : "+r"(r); return r;` keeps the found return from becoming a sibling call without `-fno-optimize-sibling-calls`, which would also turn the `__tcf` into a call), `0877132c` (`Snapshot` copy as in `08771290`; `Elem *e = at(i); unsigned char b = at(i)->m_0; info(.., e->m_4, b)` keeps `e` as a pointer; `break` after the store), `087a3304` (`CMed20E.cc`: trace, `||` chain of content types, `check(path)`), `087cdaa0` (trace, vcall slot 15, two `peer->v3(this, CHBString(lit), 0, 0, 1)` with the vptr read before the `if` through an explicit function-pointer table and the `CHBString` as a call-expression temporary, which gives `add #-8,r15` before its constructor).
- Left in asm and untried: about 210 functions in 0x8770000-0x87d4000 (90-1100 instructions; none under 60 instructions without a caller-register read), about 20 in 0x85d2000-0x85df000 (200-675 instructions: the error-name chains `085d9a80 085da7e8 085dad1c`, `085d5d8c`, `085d6c80`, `085d939c`, `085db234`).
## SA readers, traced handlers and lists, round 22 (mmi-av27)

- Matched (17, `misc27/MiscAV27A-E.cc`): A `08436990 0842635c 084265f8 0842406c 08431084 089b5fd4 084382b0 08602a68`, B `090c7a4c 090e4848 090e4a78` (own list/element types with ctor/dtor `asmtree-syms`), C `0908e6fc 090e4640 090dd070 090e4914`, D `0908e8a0` (five list types), E `090e9efc` (SA responder, `goto ok` after the error block).
- Shapes: SA reader family is `lockStatus 086fb6d4` on `d_09cf5e04` plus readers `086ffbb4 086ffaec 086ffcc0 086fffa8` and assert `08084cfc`; the `register int k __asm__("r0") = 308` pin stops base CSE of a slot call; a callee taking only `v` is a method of the `V` type; a struct with a non-trivial destructor is returned sret in r2; the list accessor is `(L *)((char *)this + 0x144)`.
- Parked: `0843146c` `CVideoControlInterface::convertVWDStatusToEventInfo(const SVWDStatus &)`, returns the
  `CVideoEventInfo` of `video/CVideoRecords.cc` (ctor `084297b0`, state name `08429758`). Declaring a copy
  constructor on the class builds the result in the return slot, which leaves 35 lines: the firmware keeps
  `&info.m_sink` in r10 from the prologue, masks with 15 in a register three times (`mov #15,r3; and r2,r3`, r3
  loaded twice, r0 for the state) and stores the sink before the first shift and the source in the `bt.s` delay
  slot; ours masks the sink with `and #15,r0` and stores it last. It also pops the pushed `%d` argument in the
  trace destructor's delay slot. Ruled out: a mask variable (before or after the trace), `>> 8 & 15` and `>> 16 & 15`
  expressions on the field or a local, `% 16`, `/= 256`, `(unsigned char)` casts, byte locals stored afterwards
  (32), pointers to the two bytes, bitfields in `SVWDStatus` (123), an `int` value, `unsigned long long`.
- Untried: about 150 in 0x8420000-0x8439fff, 0x8600000-0x8610000, 0x89b0000-0x89c0000 (large traced handlers) and about 170 in 0x9080000-0x9110000 (SA writers with locals, `086fb7b4` enum switches).
## CBths, browser and SMS FSM, round 33 (mmi-bt33)

- Matched (9): `bt/CBTR33B-E.cc`, `CSmsR33A.cc`, `CSmsR33C-E.cc`, `browser/CBrowserR33A.cc`: `08834f10 088336ec 08834230 08971c34 08819034 08839d50 0897e0ac 0897e200 0898f648`.
- Shapes: a callee reached through `jsr @r1` is declared `void`; `register Fn fn __asm__("r0")` for a loop callee; a flag-to-mask `if` ladder re-calls `(*l)[i]` per test; bit-test switch groups `{0,1,5} {4} {2,3,6,7}` need each arm stored separately; a duplicated `*a != 0` arm is written twice.
- Untried: about 35 CBths 0x8830000-0x8840000 (incl. SQL builders `0883a0ac 0883a44c 0883a6f8 0883aa98 0883ad44`), about 11 browser, about 70 SMS FSM.

## Media and external media, round 22 (mmi-med21)

- Matched `media/CMed21A-I.cc` (8) and `087ae1d0` in `CPMMEFactorySettingsHandler.cc`: `087b0564` (mapping prune; `CPMMETracksessionManager.h` gained `pruneMappings`, `onTimeout`, `CTracksessionTimer::stop`), `0878434c` (path string builder, `CHBString` operator+ temporaries), `087a6a40` (`CPFolderPath &path` and `List &list` locals keep the pointers in registers), `087afd48` (timer switch: `m_pendingTopState = 0` before the `m_lastModeId` copy), `087b2118` (`switch` over list values, `int count` cached), `0879eb2c` (item copy, `(unsigned long long)it.m_4` copies give the stack temps, conditional string inline in the call args), `0877eadc` and `0877e6a4` (`CPMMEPlayerPresCtrl`; `m_5c0.flag()` reads `this + 124 + 24` from the view base, `v != m_8e4` operand order, `default:` carries the final info), `087ae1d0` (`CIODevice open/devctl`).
- Shapes: a pointer to a member address used on two sides of a join is recomputed when written inline, kept in a register when held in a local; a call through `r0` needs an int-returning declaration even when the result is unused.
- Left untried: about 170 functions of 107-1170 instructions in 0x8770000-0x87d4000 (constructors such as `087b2248`, `087a65e0`, `08778994`, `087afd48` neighbours in 0x87b5-0x87b8) and 7 in 0x85d2000-0x85df000 (`085d50e0 085d903c`) besides the error-name chains.
## SA writers, forwarders and list writers, round 28 (mmi-av28)

- Matched (`av28/AV28A-AB.cc`, 41): A `090fec18`, B `090e8a40`, C `09105210`, D `09107318` (siblings of `090e9efc`: the switch becomes an `if` ladder with `goto ok`; `09105210` tests `1003`, `1004` separately), E `084260b0 08426194 08426274` (proxy forwarders with one `info` argument), F `0842c81c 089b9768` (listener forwarders, the second nests the third test in its `if (m_ls)`), G `08431008`, J `090e0130`, L `090dc8f8 090dcab0`, M `090d3574 090d3740`, N `090df9bc`, O `090dfd2c`, P `090ae5d0 090dffc0`, Q `090dfdd0 090e0074`, R `090dd5a4`, S `0908c110`, T `0908c1e8`, U `090e01b4`, V `0908c438`, W `090f0b50 09097400`, X `090df87c 0908c2e8`, Y `0908bf74 09090f6c`, Z `0910a450 090bf444`, AA `09091c18`, AB `0910fd98`.
- Shapes: the `mov.l @(n,rP),r5; mov #0,r6` argument pair of `087000d4` is `unsigned long long` (an `unsigned` field zero-extended, or a `unsigned long long` member for two words); a `P2 {a, 0}` struct gives `mov #0,r6` first and fills the `bf` delay slot. Writers are `-fno-optimize-sibling-calls`; a CHBString block is `{ CHBString s = p.f; opStr(s); if (lockStatus(..) != -1) return; }`; a list is `int n = p.list.m_count; op(n); ... for (int i = 0; i < n; i++) { opE(p.list.at(i)); if (...) return; }` with `at` a method label; a byte element passed through a stack slot is `const short &r = (unsigned char)p.list.at(i); op(r);` (`const signed char &r = <char &>`), and the loop's list address is hoisted with `L &l = p.list;` declared after the first check.
- Left in asm and untried: about 380 in the area. 0x9080000-0x9110000 holds the `086fb6d4` request switches `090ab9fc 090afbb0 090b2ebc 090bbbcc 090c4c84 090b8b1c` (171 insns, `c000000x` enum cases with `braf`) and about 190 other 100-2000 instruction handlers; 0x8420000-0x8439fff about 100 (switches with `braf`, list functions at 0x8430000-0x8439000), 0x8600000-0x8610000 about 45 and 0x89b0000-0x89c0000 about 20.

## SMS FSM, CBths and browser, round 36 (mmi-bt36)

- Matched (5): `bt/CSmsR36E.cc` (`0898aa1c`: three-arm switch, `char *lp = L; char *b = self + 0x1cc;` per arm), `bt/CBTR36A.cc` (`08836898`: unsubscribe run of `request(id, 0)` calls; two separate zero registers via `int x = 0; __asm__("" : "+r"(x));` declared in the firmware's order, `register int off __asm__("r3") = 0xfc; off += (int)a;` gives `mov.w; ... add r10,r3`), `CBTR36B.cc` (`0898f468`), `CBTR36C.cc` (`0897b18c`), `CSmsR36D.cc` (`0897d6a4`).
- Shapes: a `braf` byte table's bytes are little-endian words (`0x581a581a` is `1a 58 1a 58`: cases 0,2 share the first block); a test that precedes the positive arm in the firmware (`bt.s` over an error arm) is `if (id != K) {error} else ...` with the second operand loaded first as `int v = msg[7];`; `register int id __asm__("r6")`/`v __asm__("r2")` pins swap loaded-argument registers; `register int k __asm__("r0") = C` per index access keeps each `mov.w C,r0; mov.l @(r0,rN)`; `if (v == 1) { if (b == 3) { ...; goto tail; } }` plus a pinned `register char *s2 __asm__("r4")` gives the shared else arm; `(st == 12 | st == 13)` needs a laundering helper (`int r = v == c; __asm__("" : "+r"(r));`) or gcc folds it to a range test; `(unsigned)(st - 3) <= 2` and `st == 7` in separate `int g, h` locals avoid the `extu.b`.
- Parked: none left (`0898cd2c`, `0898c5dc` matched).
- Left in asm and untried: 84 in the area. SMS `0x8970000-0x8990000` about 55 (large handlers `08971434 089715cc 0898a068 0898aa1c 08987f3c` with temporaries/`CHBString` locals), CBths `0x8830000-0x8840000` about 25 (member-initialising constructors `08831a60` with nested temporaries, the `bthsId` handlers `088345d4 08834764 08837f44`), browser `0x8810000-0x8820000` about 10 (`088179d4` returns a `CHBString` temporary, `0881aa1c` constructor).
## Media and external media, round 23 (mmi-med22)

- Matched `media/CMed22A-D.cc` (4): `08784848` (trace, `T t; t.m_0 = *a; t.m_8 = 0; m_8->v14(&t)` with a `long long` through `const long long *`), `0877f3fc` (`switch (a)` with the cases in firmware slot order 0, 1, 2: each case's `k`/`v` locals take the next frame slots), `0877f1c8` (`CMSKeyX k; k.m_a = a; k.m_id = 0; h(o, k.m_id, k.m_a)` as `08776564`), `087cc30c` (traced state chain; `trace.error` is `08079c54`, `warning` `08079d18`; the `m_130 != 0` arm comes first in source).
- Left in asm and untried: about 190 functions in 0x8770000-0x87d4000 (60-3100 instructions; the 100-220 instruction ones are class constructors with `0x80xxxxx` member constructors `0878c764`, DMS row builders `087cb9e0` and traced methods with unknown helper types), and 19 in 0x85d2000-0x85df000 (200-760 instructions: `085d50e0 085d903c` and the chains `085d9a80 085da7e8 085dad1c 085d5d8c 085d6c80 085d939c`, large traced bodies with sret and list helpers, not name switches).
## Round 29 (av29)

- Matched (`av29/AV29A-H.cc`, 13): A `0860b258` (`sscanf` into five locals, `return CHBString(buf)`; an `int` next to the `char[]` locals gives the original slot order), B `089b3cf4 089b3608 089b3794 089b6be4` (CTVTunerPresCtrl handlers: `const T &r = *(T *)(p + K); T v = r;` stops `p + 0x11c` folding into `@(32,rN+0xfc)`; a `vt` read before the local store fixes the vcall setup; nested `if` instead of `&&` keeps two branches), D `09106828 090fe55c 090d6814 090f3724 090ee628 0909ca98` (proxy request handlers: `chk(self, p + 20)`, `short code = *(short *)(p + 22)`, per code `n = name(self); s = self + 124; info; if (!s->m_56) assert; send(s->m_56, ...)`; a single `s` pseudo set per arm, `__asm__ volatile("" : : "r"(p))` at the end when the firmware keeps `p` live (loads of `p + K` then go through `r1`), `register int code __asm__("r5")` plus `__asm__("" : "+r"(code))` when the firmware holds the code in `r5`, `int`-returning callee for `jsr @r0`), E `0860be74` (`L`/`W` temporaries, `W` in its own scope, `ok` set inside), H `08601160` (braf byte table: the table entry order is the case order, so read the cases off the targets; `CHBString` copy plus an `int` vcall at `vt + 124 + N`).
- Parked: `08439188` (not tried beyond reading). (`084271bc`, `084381d4` matched in `audio/audioParkedRetries5.cc`.)
- Skipped: `09098b4c 090b1120 090e8b88` (the M::send writer family), the 53 `tst r6,r6` enum converters of the area (`genenumint`/`genenumname` fail on them), the 4-byte-late static-init leftovers.

## Round 30 (av30)

- Matched (`av30/AV30A-K.cc`, 8): `0860baf0` (`W(literal)` temporaries as `const W &` arguments of a struct-returning call, `W r = f(p, W(a), W(b))`; `sscanf` needs `sscanf=0x0804b4d8` in `asmtree-syms`), `0860b178` (`return w.eq(W(a)) || w.eq(W(b));` with temporaries gives the result slot and the register flag), `0860c530` (`W` compared with `const W` globals through an `if ... return` / `else if ... return` chain: `else if` gives each temporary its own slot), `0860b300` (`if (v == N)` ladder instead of a `switch` for a 9-way `CHBString` name), `086036d4` (`int h = 0; int local = h;` puts the zero in `h`'s register), `0860bcb8` (`register char *self __asm__("r13") = self0; __asm__("" : "+r"(self));` pins the register order; `char *q = self + 0x3a8` inside the arm), `0860d294`, `089b9960` (`const int &` literal parameters and a `const Obj &` temporary: the argument area is pushed before the temporary's call).
- Not tried beyond reading (list loops, class constructors/destructors, chained `CHBString`/sqlite-style call sequences): 089b0138 089b0db8 089b38f0 089b3f04 089b43f8 089b4d6c 089b50e8 089b5260 089b817c 089b83b4 089b8604 089b87ec 089b8f7c 089b9834 089baad8 089bae0c 089bb788 089bb960 089bbca0 089bc650 089bcca8 089bd09c 089bf988 089bfb0c 089bfc7c 089bfdb8 08600914 086022c8 086028bc 08602fb0 086031a8 08603330 08604274 0860538c 0860620c 08606c90 086071c0 08607394 086076ec 0860b444 0860b558.
## Lists, devctl wrappers and byte-table switches, round 31 (mmi-av31)

- Matched (`av31/AV31A.cc`, 3): `0842b0b8` (list local `char l[16]`, `for (i < *(int *)l)` over `*at(l, i)`; `warning` is `08079d18`), `0842b1d0` (a `jsr @r0` callee declared `int`; `char *vt = *(char **)m;` before `int one = 1;` gives the vcall setup; the element is read into a local before `int v = 8;`), `0842e230` (braf byte table, cases 0-5 and 8 in block order, `int` assign callee, `register int c4 __asm__("r4")` for the `@(4,r8)` test).
- Parked: none (`08431350`, `08432d60` matched in `audio/audioParkedRetries2.cc`; `08431994`, `08435624`, `08431fc4` matched in `audio/audioParkedRetries3.cc`).
- Left in asm and untried in 0x8420000-0x843a000: about 40, mostly the nested-loop `08432bcc`, and the 08423xxx-0842dxxx list/byte-table functions with no callee list (`08423870 084244d0 08426d88 0842b308 0842dd5c 08439034`).
## Round mmi-av32 (0x9080000-0x9110000)

- Matched (28): `audio/AV32A.cc` (12 `tools/genhandler1000.py` code-switch handlers: `chk(self, q = p + 20)`, per code `n = name(self); s = self + 124; info; assert m_56; call(m_56, args)`; the arms test `*(short *)(p + 22)` first and `*(short *)(q + 2)` afterwards, which reproduces the firmware's reload after the cse path limit; a `jsr @r0` callee returns `int`; arguments are `p + N`/`q + N` pointers and typed loads), `audio/enumIntAV32.cc` (`genenumint.py` forms: tree A `r = N; goto out;`, tree B `return N`; probes widened to x-24..x+28 so low case values such as `0xc0000000` are found), `audio/enumIntAV32B.cc` (`tools/genenumint2.py`: arms ordered by return-value group, ascending value inside a group), `audio/enumNameAV32.cc`.
- Parked enum maps, not retried with the rule that solved the other thirty (`case` labels in the address order of the interface's name strings, `return` in every arm, the int maps in the order of their name map): int maps `090f8c08 0910d914 090f5578 091088e8 090f9130 0910de18 09108d7c`; name maps `090f4f90 090f8424 091016d4 091081d0 0910d178`.
- Untried: about 60 functions of 213-6986 instructions stay in asm (the M::send writer family with `08700a80`/`086fb6d4` and `08700b78` message objects, and `086fcf34` parse-and-convert readers such as `09094718 09103428`).

- All 14 previously parked handlers (`090f61dc 090f05a8 0910234c 090d3ba4 09096d70 090c9ab8 090b5908 090c6c64 0910f350 090cf0dc 0908c918 0910978c 090bb768 090eb6f4`) matched in `audio/AV32B.cc` using real C++ class layout (`m_stub` at +180, `const H &h = p.m_head`, `long long` 64-bit fields, and a `const Sub &` at +64 of `H` for `090d3ba4`).
- Parked enum int maps (arm order inside groups beyond ascending/descending, the `bra` tail copies are assigned differently: 3-12 lines differ): `090b2098 090efb98 09099c7c 090c65b0 09090c88 090b4fac 090eb01c 090b22ac 0908b27c 090cd994 090efe5c 090cde28 090a616c`; name maps `090906a8 090996ac 090a55b0 090aa5cc 090b1d2c 090b4938 090c600c 090cd284 090eaa44 090ef794`; not read by the generators `090a5cbc 0909f2bc`.
- Untried: about 60 functions of 213-6986 instructions stay in asm (the M::send writer family with `08700a80`/`086fb6d4` and `08700b78` message objects, e.g. `090cbee0`, and `086fcf34` parse-and-convert readers such as `09094718 09103428`).
## SMS, CBths, browser, USB and media, round 37 (mmi-bt37)

- Matched (`usb/CUsbR37A.cc`, `CUsbR37B.cc`, `browser/CBrowserR37B.cc`): `089c68c8` and `089c6588` (float classifier handlers, siblings of `089c677c` in `CUsbBt34B.cc`), `088179d4` (traced browser handler: sret `CHBString` local; `if (in range) { ...; return; }` gives the two separate epilogues, with the dtor address loaded once ahead of the branch; `char *vt = *(char **)self; int z = 0; (*(Vf *)(vt + 132))(self, z);` loads the vptr before the zero store). Shapes: `int w = 0;` declared just before the first `if` keeps the first block's zero in `r3` and `r11` as the zero of blocks 2-3; the `*a` ladder with a `w` join is a `switch (*a)` (the `default` falls straight into the `w != 1` arm), the 22-case `k = i` table has `register int sel __asm__("r6") = *a; __asm__("" : "+r"(sel));`; in the blocks after the join the vtable is read before the stack store (`int tv = *q; char *vt = *(char **)(self + 20); v = tv; int L = 0; (*(Fn *)(vt + 16))(o, &L);`, giving `mov.l @(20,r9),r2` first); `k != d(...)` swaps `cmp/eq` operands.
- Untried in the area: `08831a60`, `088345d4 08834930 08835348 088377e0 08837bb8 08837f44`, `0878c764`, `0877f848` (6 struct arguments through the stack).

- Untried in the area: `08831a60`, `088345d4 08834930 08835348 088377e0 08837bb8 08837f44`, `089c4e9c` (select/bit-array loop), `0878c764`, `0877f848` (6 struct arguments through the stack).
## CBths, media and eng leftovers, round 38 (mmi-bt38)

- Matched (`media/CMedR38C.cc`): `087cb9e0` (DMS statement builder: `{ CHBString s(..); Variant v(n); st.add(s, v); }` blocks with a `jsr @r0` int-returning final member call and an sret `get()` result).
- Parked: `0878c764` (13 `item(self + k, self, key, long long)` calls match; the firmware loads the call address into r9 before the vptr store and spills `a` after the first table load, ours spills `a` first), `08831a60` (21 calls with a parked callee `0883080c`).
- Untried in the area: `08839a28`, `088345d4 08837f44`, `0877f848`, `085d50e0 085d903c`, `08812970`.
## Round mmi-av33 (0x8420000-0x843a000, 0x8600000-0x8610000, 0x89b0000-0x89c0000 leftovers)

- Matched (`av33/AV33A.cc`, `AV33B.cc`, 3): `08432ac0` (traced two-stage check, `goto next` joins after the warning; the second stage tests `*key == 4` with three separate `int k = 6` locals, the third declared after a `goto` into the `else`), `08431ca4` (10-slot search: `do { ...; i++; if (i > 9) break; } while (!ok);` gives the firmware's two-branch tail, `&&` and `for` forms give the `xor`/`movt` merge), `089b9834` (listener event handler: `char *q = self + 28;` hoisted above the first test gives the `r9`/`r10` split, vcall callees declared `int` for `jsr @r0`, `__asm__ volatile("" : : "r"(b))` at the end keeps `b` live so each `b[1]` is a `mov r8,r1; add #2,r1` pair).
- Parked: none (`08431558`, `08431b70` matched in `audio/audioParkedRetries2.cc`; `08432bcc` matched in `audio/audioParkedRetries3.cc`; `08602fb0` matched in `audio/audioParkedRetries4.cc`).
- Left in asm and untried: the other ~95 of the lists above (state handlers with by-value struct stack parameters `08435b44`, constructors `084393e0`, chained `CHBString`/sqlite sequences in 0x8600000-0x8610000 such as `0860b444`, 0x89b0000-0x89c0000 listener/list handlers `089baad8`).
## Round mmi-av34 (0x9094000-0x9110000)

- Matched (8): `audio/reqTraceAV34.cc` (`090c5ce8`, siblings of `090e9240`), `audio/respAV34*.cc` (`090b3a20 090bc9ac 09094718` from `tools/genresp2.py`; hand `090f4260 0909d548 090d7094 09103428`): multi-case `086fcf34`/`09052b3c`/`086fcf04` responders. Shapes: `if (v == C) { p->get(&m.m_K); if (lockStatus(&lock) != -1) return 0; m.m_L = m.m_K; goto ok; }` ladder with empty `if (v == C) goto ok;` arms kept separate (an `||` chain adds `mov #2,r2`); the stores copy from scratch fields of the message (frame size shows them: `m.m_28` is r14+32), a short or byte store takes `short *`/`char` fields; `&m.m_K` not `&pm->m_K` once the message has more than 8 fields; `m.send()`.
- Untried: the message-constructor responders `0910b9f4 090d10c8 090fc34c` (arms with several typed getters, `genresp2.py` handles one getter per arm with an `int` result); `090ddc10` not attempted.
## Round mmi-av35 (message-constructor responders, 0x9094000-0x9110000)

- Matched (10): `audio/respAV35.cc` (`090f71b8 090b0c34 09098640 090a9394 090c0600 090ca614 0909b2d0`, from `tools/genresp3.py`), hand `respAV35B.cc` (`090f1930`), `respAV35C.cc` (`090d50a8`), `respAV35D.cc` (`090c3294`). Shapes: the message is a ctor/dtor struct holding only the typed getter outputs that are never copied; every scratch that is later stored to a message field is a separate top-level local, sorted by frame offset, declared after `M m` (the struct ends where the first local starts); `09052ae4` writes a `long long` local (low word copied), `086fcf04` a `short`; stores take the sim of `add #K,r1 / mov.l @r1,r1 / mov.l r1,@(D,r14|msg)` forms, a store in a getter's delay slot comes before that getter's call. List arms (`n` getter, list `init(n)`, loop of element getter + `add`, `m.f.assign(&L)`, `L.fini()`) use a POD list local declared before the scratch locals with plain member calls (`init`/`fini` are not ctor/dtor), `assign`/`add` void or int per `jsr @r1` vs `jsr @r0`; a `char` scratch needs `union { char c; int i; }` to avoid hole filling next to a `short` local.

- Untried: the message-constructor responders `090c7dd8 090ecbac 090a3784` (arms with several typed getters, `genresp2.py` handles one getter per arm with an `int` result); heap-message writers `090cbee0`; `090e02ac 090e55ec 090a19e0` not attempted.
## Round mmi-av35 (message-constructor responders, 0x9094000-0x9110000)

- Matched (10): `audio/respAV35.cc` (`090f71b8 090b0c34 09098640 090a9394 090c0600 090ca614 0909b2d0`, from `tools/genresp3.py`), hand `respAV35B.cc` (`090f1930`), `respAV35C.cc` (`090d50a8`), `respAV35D.cc` (`090c3294`). Shapes: the message is a ctor/dtor struct holding only the typed getter outputs that are never copied; every scratch that is later stored to a message field is a separate top-level local, sorted by frame offset, declared after `M m` (the struct ends where the first local starts); `09052ae4` writes a `long long` local (low word copied), `086fcf04` a `short`; stores take the sim of `add #K,r1 / mov.l @r1,r1 / mov.l r1,@(D,r14|msg)` forms, a store in a getter's delay slot comes before that getter's call. List arms (`n` getter, list `init(n)`, loop of element getter + `add`, `m.f.assign(&L)`, `L.fini()`) use a POD list local declared before the scratch locals with plain member calls (`init`/`fini` are not ctor/dtor), `assign`/`add` void or int per `jsr @r1` vs `jsr @r0`; a `char` scratch needs `union { char c; int i; }` to avoid hole filling next to a `short` local.
## Round mmi-av36 (heap-message writers, CBths/media leftovers)

- Matched (`audio/hmsgAV36A.cc` 6, `media/CMedAV36A.cc` 1): heap-message writers `090ee748 090e9ac4 090e859c 090ca150 090fe7a0 090940a0` (`new M(id, short, 0, 0, cnt, v)` with `operator new` asmtree-sym and ctor `08700b78`; per-key arms `put`/`putp`/`putv` then `if (lockStatus != -1) goto fail`, `trace.info(msg, name(), k, conv(t))` as one expression, shared `ok`/`fail`/`done` labels, `if (m) m->v1()`). Shapes: `v` is the spilled value when `register int n0 __asm__("r13") = op0();` is pinned (plus `register Sub *sbp __asm__("r12")` with `"+r"` barrier); `__asm__ volatile("" : : "r"(n0))` before the returns keeps r13 off the function pointers when the firmware reuses r11; a last check written `if (lockStatus == -1) goto ok; goto fail;` gives `bt.s ok; bra fail`; `const int &r = *(int *)(y + 120); put(r)` gives `add #120,r1; mov.l @r1,r5`, `register int k __asm__("r0") = 128; "+r"(k)` gives `@(r0,r1)` with r1 the base; `@(0,rN)` stores come from `*(int *)(self + K) = 0` written per word; `087b2248` (member constructor with a `PLst` of four appended ints and a `CHBString` from a getter).
- Untried: `08837f44` (bthsId handlers), `085d50e0 085d903c`.

- Untried: `08837f44` (bthsId handlers), `085d50e0 085d903c`, `089c4e9c`.
## Round mmi-av37 (0x8420000-0x843a000, 0x8600000-0x8610000, 0x89b0000-0x89c0000 leftovers)

- Matched (8): `video/CVideoConnectionRes.cc` (`08433564`, `CVMValue` get into a 4-short struct), `av37/AV37A.cc` (`08435e8c`: seven `g(self, &k, f)` calls with the results as separate locals, `int h = 1;` declared right before `if (a)`, `if (flag) { if (rc) {..} }` nested, last check a nested `if` chain), `AV37B.cc` (`0860b444` `W` loop: literal temporaries as `W(lit)` arguments inside one expression, `b` in an inner block so its destructor runs before the `ok()` test; `0860b558` `plus(plus(..), W(lit))` chains with `W x = ...` as the sret), `AV37C.cc` (`08600914` recv wrapper), `AV37E.cc` (`0842b308`, sibling of `0842b1d0`), `AV37F.cc` (`0843490c`: by-value `CVMValue` parameter, `rect()` callee `int`, `apply()` callee `void`, `unsigned char src = m_src; sink` read right after the first call), `AV37G.cc` (`086022c8` `CHBString` 10-slot search: `n = a >= b ? a : b` with unsigned operands gives `bt.s; mov r2,r8; mov r1,r8`).
- (`089bfc7c`, `086028bc` matched in `audio/audioParkedRetries3.cc`; `08431884` matched in `audio/audioParkedRetries4.cc`.)
- Not tried beyond reading: `08432eac` (stack struct copied to a local, `08430f14` callee), `089baad8`, `089b0db8`, `08430228` (three stack words copied to locals), `08436094` (keyed `braf` switch), `08607394` and `086071c0` (complete/base destructors of a four-vtable class that has no source yet).
- Left in asm and untried in the three areas: about 75 (state handlers with stack-word parameters, 0x8600000 `W`/`CHBString` chains of 150-780 instructions, 0x89b0000 listener/list handlers); the 4-byte-late static-init leftovers `08426848 08427268 0842ebb8 0842f018 08430590 084330ec 08435aac` are covered by their callers' definitions.
## Round mmi-av38 (heap-message writers, 0x9080000-0x9110000)

- Matched (`audio/hmsgAV38A.cc`..`J.cc`, 10): `0909ab14 090c289c 090c72d0 091001e0 090b5d18 0909cd50 09091e58 090bf598 09106a64 090f66f4`, heap-message writers like the av36 ones with many arms; A and B hand matched, C..J generated by `tools/genhmsg.py` (analyses the asm into arms of `put`/`putp`/loop puts, tries per-arm spellings `ref2`/`pinn` and writes the source). Shapes: the first put at a large offset takes a plain `int k` (r0 index), later ones an asm-pinned `rd()`; loop counts `register int n __asm__("rN")`; `U` arms (codes 0x8000000x) call `info` first, `C` arms (0xc000000x) keep `int t` and `put(conv(t))`.
- Near misses (parked, generator output within diffs): `09097550` (21), `0908d4f8` (97), `090ebed8` (123): need arm-specific register pins or the `add #127` move2add form. Unsupported by the generator: braf tables `090a7bbc 090cfb80`, frame-address stores `0910a584`, non-list structures `0908a724 0908efd8`.
- Untried: the giants `090e02ac 090e55ec 090a19e0`, the remaining non-generated handlers of 0x9080000-0x9110000 (about 15 of the 25 candidates).
## Round mmi-bt39 (SMS, bthsId, eng key-flag switches)

- Matched (11): SMS `08971434 089715cc 0898a068` (`bt/CSmsBt39*.cc`: trace-error dump, list-copy temp with address-taken result slot, `switch (*list[i])` bit test), `08837f44` (`bt/CBthsBt39A.cc`, `CBthsPhonebook26C` shape), eng `0890d8a8 0890c9d0 0890cba8 0890cd78 0890d2ac 0890c350` (`eng/CEngBt39B-F.cc`): `switch (*a)` on a `long long` key (`addc` range check, `braf` table, cases in key order) with `trace.info(msg, *b)`, `flagA |= bit; if (*b) flagB |= bit; else flagB &= ~bit` and a closing `flagB &= mask`; `0890c350`'s last arm passes `0x8000000` to the trace but ORs `0x80000000`.
- Parked: .
- Untried and heavy: `0877f848` (struct passed through the stack), `085d50e0 085d903c` and the error-name chains, `08812970`.
## Round mmi-av39 (heap-message writers with far branches, 0x9080000-0x9110000)

- Matched (`audio/hmsgAV39A-C.cc`, 3): `090a7bbc 090cfb80 0910a584` from `tools/genhmsg.py`, which now reads the `mov.w K,rN; braf rN` far branches of 2000-instruction writers as plain `bra`, recognises loops closed by `bf.s` or left through a backward `bt`, a helper taking `unsigned long long` (`mov #0,r6` after the load) or `long long` (`@r,r5` plus `@(4,r),r6`) and the byte-to-short helper (`const short &r = *(unsigned char *)at(..)`, dead frame store). Seeds via `GEN_SEED='{...}'`, `GEN_TMP`. Shapes: `register int i __asm__("r11")` (global `ipin`, per-arm `ipin`/`ipin2` for the second loop) fixes `this`/`cnt` to r12/r11 where the loop counter shares r11 with `cnt`; `long long` loads need `const long long &q = *(long long *)(y + K)` (plain expressions fold `K` into `@(56,rN)`); `h(m, (int *)(y0 + 104))` wants `const int &r = ...` (`href`); `tpin` (`register int t __asm__("r13")`) for the arm where the firmware keeps `t` in r13 instead of the lock function.
- Not tried: `0908a724` (a `tst r6,r6` enum-to-string switch over 40 keys, `long long` key, hand-built tables), `0908efd8` (message copy writer keyed on a `short`).
## Round mmi-av40 (0x8600000-0x8610000, 0x8420000-0x843a000, 0x89b0000-0x89c0000)

- Matched (5 + 12 class thunks): `hb/CDiagnoseSpeechServiceImpl.h/.cc` (`08607394` complete/`086071c0` deleting destructors of the six-vtable class: bases `C_093d5154`@0, `CDiagnoseSpeechServiceStub`@20, the real `CDiagnoseSpeechClientBase`@128, `C_0954edf8`@156, `C_095a32cc_264`@264, members `M124`@0x124 and `M134`@0x134; `D2` stays unmapped so only `D1`/`D0` get addresses; nine `request(0xc000000N, 0)` calls, the two member words read before the `CHBString` call; the `_ZThn20/128/144/156/264` thunks come out of the same source), `av40/AV40A.cc` (`086076ec` ten-arm if-ladder over `10 - i` with the arm bodies written out, `if (msg != 2) error else loop` gives the error block first; `0860620c` 14 unrolled blocks: free function taking `CDiagnoseSpeechServiceImpl *p`, `C_095a32cc_264 *b = p;` as a local after the first `info` gives the `p ? p + 0x108 : 0` before the string, `req(o, b, CHBString(..), n, L(1, 0), item, 1, 3)` with temporaries for the by-const-reference arguments, the final `C_0954edf8 *q = (C_0954edf8 *)(self + 0x9c)` declared before the string), `av40/AV40B.cc` (`08606c90` 14-way `*kind` ladder: `bad = chk(); bad ^= 1;` keeps `mov #1,r1` after the call, the lock in its own block so its destructor runs before the test, `int ret` assigned `0` in every arm and stored once after the ladder), `av40/AV40D.cc` (`08430228`: seven reference parameters, `const int &w = *(int *)(q + 108); int wv = w;` stops the `q + 108` folding, the `0x380` arm uses `self + 0x380`).
- Left in asm and untried in the three areas (0x89b0000: list/listener handlers `089b38f0 089b3f04 089b50e8 089b5260 089b87ec 089b8f7c 089bae0c 089bb960 089bcca8`; 0x8420000: `08431dc0`, mostly braf-table or by-value struct handlers).

## Round mmi-av41 (0x8600000-0x8610000, 0x89b0000-0x89c0000)

- Matched (6): `av41/AV41A.cc` (`089b0db8` stream reader: `int` returns on the three stream operators give `jsr @r0`; vcall slot 3 returning an 8-byte object is the `r2` sret), `AV41B.cc` (`0860538c` dispatcher: the repeated `type == N && p && !cmp(p, S)` tests written out per arm, handlers `int`), `AV41C.cc` (`08604274`: locals declared before the trace, zero pinned with `register int z __asm__("r0") = 0`, `if (s) {ladder} else error` puts the error block last, `int bad = a == 0 || b == 0` for movt/or), `AV41D.cc`/`AV41E.cc`/`AV41F.cc` (`089b817c`, `089b83b4`, `089b8604`: CTVTunerPresCtrl jump-table handlers; all event locals declared up front, one per arm, cases in firmware block order read off the braf table; `vt` read before the value store; nested `switch (x)` for the 0/1/2 sub-cases; `089b8604` needs `int k = kind; ... error(fmt, k)` (r6 kept), a `T { ushort v; const ushort &get() }` sub-struct at +26, and `__asm__ volatile("" : : "r"(m))` in the arms where `m` stays live).
- Parked (near): `089bd09c` (map lookup plus two-level loop over `self + 0x11c + 16 * idx`; first block matches, the loop spills the key and hoists `0x11c` into a register). (`089bf988` matched in `audio/audioParkedRetries3.cc`; `089bfdb8` matched in `audio/audioParkedNoGcse2.cc`; `089b43f8` matched in `audio/audioParkedRetries4.cc`.)
- Left in asm in the two areas: 21 in 0x89b0000 (`089b38f0 089b3f04 089b50e8 089b5260 089b8f7c 089bae0c 089bb960 089bcca8` untried, plus the four near-misses above); `089b4d6c`/`089b50e8` and `089b38f0`/`089b3f04` pair with `089b43f8`-style list builders over the `89af1fc`/`907c9a8` list and element helpers.
## Round mmi-av42 (0x8420000-0x843a000, 0x8970000-0x8990000)

- Matched (`av42/AV42A.cc`, `C`, `D`, `E`, 4): `084362f4` (`ret = f() ? 0 : 5;` instead of `ret = 0; if (!f()) ret = 5;` moves the `mov #0` into the `bf.s` slot; the `unsigned char` trace arguments are written in the firmware's load order), `08436094` (`switch (*key)` on a braf byte table, case order follows firmware blocks; table words are little-endian pairs so read the byte dump pairwise; the rect arm passes `self->m_4->getVideoRect()` as a `const CVMRect &` temporary so `nm(key)` is evaluated before it and `~CVMRect` runs after the trace call; a `void` callee gives `jsr @r1`), `08423870` (loop over a request list: `int i = 0; int n = ..; char *d = ..; for (; i < n; i++)`; `char *o = obj(m); get(o, o + K, i)` reuses one call; a two-case `switch` whose arms both store `v` keeps the two compares, an `if` chain merges them), `08433ee0` (`switch (*key)` with arm 8 `if (cnt) {loop} else info; break;` and an explicit `default: break;`; `unsigned char e = *at2(..)` as a separate statement keeps the stack push after the call).
- Near misses parked: none (`08434a54` matched in `audio/audioParkedRetries5.cc`; `08439034` matched in `audio/audioParkedRetries6.cc`; `08434618` and `0898e4f8` matched in `audio/audioParkedRetries7.cc`).
- Left in asm and untried in 0x8420000-0x843a000: 13: `0842c118` (by-value struct, callee `08435b44` parked) `08431dc0`; in 0x8970000-0x8990000: 37 (118-557 insns), most with unknown callee types or by-value struct parameters.
## Round mmi-av43 (0x9080000-0x9110000 untried, CBths, browser, SMS)

- Matched: `audio/enumNameAV43.cc` (`0908a724`, `tools/genenumname.py`: the generator now orders the flag-0 cases by unsigned key, so tail copies of negative keys such as `0x8000000d` come after the small ones; the parked enum name/int maps with `0x8000....`/`0xc000....` keys may match with this order).
- Untried in asm: `0908efd8` (1164 insns, 33 arms of lock/copy helpers keyed on a `short` plus a 0x41c-byte stack message), `08812970` (571 insns, `0x3f4` frame, many nested temporaries), the giants `090e02ac 090e55ec 090a19e0` (2700-5900 insns).
## Round mmi-bt41 (eng 0x88fe000-0x8930000, untried 100+ instruction functions)

- Matched (`eng/CEngBt41C.cc D E G`): `0892074c` (message-struct arms with `(l = v, &l)` call arguments, the flag as `(l20 = -(y == 0), l20 += 1, &l20)` inside the argument list, `default: return;` gives the separate epilogue), `08925398` (64-bit `((long long)x << 32) + g` store, three `switch (*m)` arms), `0892a6b8` (`switch` over a `short` code into `|=` bits), `08926738` (`char tmp[16]` with ctor/dtor calls at every exit, one `case` range, `char *lp = &loc0` keeps the address in r10, `const char &` argument for the temp).
- Parked: .
- Left in asm and untried in the area: about 30 (the rest of the 200-1700 instruction functions of 0x8900000-0x8930000).
## Round mmi-med23 (media 0x8770000-0x87d4000, external media 0x85d2000-0x85df000)

- Matched (`media/CMed23A-E.cc`, 5): `08778994` (`self + 20` kept opaque with an empty `+r` asm and the `0xbc`/`0xcc` offsets as a pinned `k`, `k += 16`), `087a65e0` (vtable load before the `id` test needs temporaries `d->req(this, CHBString(..), ..)`, `jsr @r0` needs the call declared `int`), `087a121c` (trailing `__asm__ volatile("" : : "r"(q))` keeps `q` live), `08780848`, `087bcccc` (`switch` with the case bodies in firmware order, an empty `+r` asm on `self + 0x37c`/`self + 0x3bc` stops the offset folding).
## Round mmi-bt42 (SMS FSM 0x8970000-0x8990000, untried)

- Matched (`bt/CSmsBt42A-C E G H`, 6): `0897f84c` (scan of two lists, `jsr @r0` helpers declared `int`), `0897fe38` (`NULL`-terminated string table into a `CHBList<CHBString>`, run twice), `0898825c` (six slot tests: `static inline` getters with named locals keep `+0xaac` and `+0x13c` as separate adds), `0898ec24` (switch table of trace messages, struct member for the `0x5d0` load puts the base in r1; `void *o` before `c1 = 13` fixes the order), `0897f044` (`__builtin_expect(a > 0, 0)` gives the delay-slot choice, `int a = x > 0` temporaries, `goto end` instead of `return`), `0897fa50` (message struct `L[88]` with an in-place `CHBString` at `L + 84` and fields through `(int *)(L + 64)` helpers; `length()` instead of `isEmpty()`).
- Parked: none left (`089707ec`, `0897fcac`, `0898f768`, `0897c920`, `089897b0`, `0898cf60` all matched).
- Not attempted: `0898d318` (constructor filling a stack array of `{id, 3 bytes}` records), `0897b514`.
## Round mmi-bt43 (eng 0x88fe000-0x8930000, usb 0x89c0000-0x89c8000 untried)

- Matched: `eng/CEngBt43C.cc` (`088fe174` key dispatcher: `else if (int c = k == 1 || k == 16)` gives `movt/or/tst` without `extu.b`; `|` of bools and an inline helper do not), `usb/CUsb43A.cc` (`089c0054` descriptor trace: an empty `asm volatile` use of `p` at the end keeps it live and stops `mov.b @r8+` auto-increment on the 60/61/62 reads).
- Parked (near): `0890f9c8` (CEngBt26D class constructor, only the tail differs: firmware stores byte 124 first with the loop's zero register `r2`, ours gets a fresh `mov #0,r1` there, and places the `mov.w` offset load differently; stores after the `i < 5` zero loop).
- Not tried beyond reading (all large): the rest of the 600+ instruction list.
## Round mmi-av44 (0x8600000-0x8610000, 0x89b0000-0x89c0000 untried)

- Matched (`av44/AV44A.cc C D`, 3): `089bbca0` (nested count loop written with gotos, `goto test; top: ...; j++; test: if (j < *(int *)l) goto top;`, gives the firmware's jump into the bottom test instead of a copied header; the found arm leaves through `goto next_i`), `089bfb0c` (a by-value 8-byte struct returned in r2 needs a user destructor (`~T() {}`) to be returned in memory, and a user `operator=` with two member stores avoids the `memcpy` block move; `*(T *)(p) = m->add(new K(..))` evaluates the destination address before the `new`; `operator new(unsigned) throw()` gives the null test; the two identical arms are written out), `089bb788` (copy-constructed list loop: `int *d = &l[i]; *d = idx(l[i]);`, `int *e = &l[i++]; c = 3;`, vptr read into a local before the value store in each arm with `char *o = self + 0x88` per arm).
- Parked: none (`089bc650` matched in `audio/audioParkedRetries5.cc`).
- Not tried beyond reading: `089b4d6c`/`089b50e8` (`089b43f8`-style list builders with the pushed `debug` argument), `089b38f0`/`089b3f04`/`089b0138`/`089b5260`/`089bae0c`/`089bb960` (list builders and 800-instruction loops with unknown element types), `089b8f7c`/`089bcca8` (multi-vtable class constructor/destructors with member array loops).

## Round mmi-med24 (media 0x8770000-0x87d4000, untried)

- Matched (`media/CMed24A-D.cc`, 17): `087d22c4 087b8398 087b8244 087d3148 087cd8fc 087cd298 087a15a4 087d24d8 087b87cc 087b84e8 087a1418 087a4130 087a8020 087a82f0 087a7584 087a60d0 087b30f0`. Most are query-result handlers (`ResultSet` with `count` at vtable slot 8 and `row(i, Row &)` at slot 12; `Row`/`Variant` locals, `get(n).toUInt()/toInt64()/toUInt64()/toString()`, an `(rs == m) & (rs != 0)` guard, `g(&member)` is `FUN_0879cea0`). Shapes: a `const unsigned long long &` or `const unsigned &` parameter fed a different-typed lvalue gives the stack copy (`b(m_12)`); a `register`-free opaque base (`char *q = (char *)&m_sub; __asm__("" : "+r"(q));`) keeps a later `m_obj` load behind the store; `l = self + 32` assigned inside the `for` condition (`for (...; l = ..., i < *(int *)(self + 32); ...)`) gives the per-iteration recompute; a `static inline int cnt(L *l) { return l->m_count; }` turns `@(0,r0)` into `@r0`; byte-table `switch` tables are little-endian words (read the bytes, not the long); `if (a > 0) { if (a == b) .. } else warning(..)` for unsigned 64-bit.
## Round mmi-med25 (external media 0x85d2000-0x85df000, 0x84 leftovers)

- Matched (`med25/ExtMediaAV25A D E G`): `08432920` (devctl trace handler: `int ok = 0` placed right before the `unsigned char b = 0` local, `int ty = g(a); const char *str = sd; switch (ty)`, the 8-byte devctl argument as a two-int struct, `case` order 0..3 gives the firmware `braf` table), `08426d88` (11-way string switch with `default:` last), `084244d0` (event switch on a `ushort`: a `const L &` parameter built as a temporary loads the receiver before the constructor call, `goto def` from `case 0xc01`, inner `switch` cases in firmware block order 0,1,2,3,0xff), `085d2ca0` (`if (m44) { chain ...; return 0; } return 70;` with the `if/else if` chain falling through to the shared `return 0`).
- Untried in asm: `085d50e0 085d903c` (CHBString/list locals with 0x40-0x278 byte frames, struct-return slots in r2), `08431dc0` (by-value struct parameters, nested loops).
## Round mmi-bt44 (SMS FSM 0x8970000-0x8990000 never-opened)

- Matched (`bt/CSmsBt44A-G.cc`, 7): `08987980`, `0898d318`, `0898d634`, `0897b514`, `0897b290`, `0897ced0`, `0898ee60`. Shapes: a `long long` pair in r6:r7 is `unsigned long long key` (`key == 0x140023ULL` gives `cmp/eq r2,r10` against a zeroed r2); `register char one __asm__("r10") = 1` pins swapped constant registers; `unsigned *p2 __asm__("r8")`/`p1 __asm__("r9")` pins fix the pointer registers of a handler; a local `char *vp = *(char **)q;` before the store `t = 0;` puts the vptr load first; `char *w = ...; w[0x234]` gives `@(r0,r1)` with the base in r1; `(a = 1, &a)` as call arguments loads the receiver before the local store; `if (code == 1) goto ok; if (code == 0x80000004) { ok: ... } else ...` gives the two `cmp/eq` branches where `||` gives `movt/or`; `int nz = x != 0; if (!nz)` gives `negc`; `int e = *p == 0; if (!e)` gives `movt/tst`; an `if/else` of two `switch (*k)` with the then-arm first in the firmware is `if (!e)`; a `switch` with a `register int st __asm__("r2")` and an `int one = 1` used by an arm store shares `mov #1,r3` with the switch compare; a `{ CHBString s(..); r = f(o, s); }` with `char *o = self + 0x108;` declared before `s` gives the register order; `jsr @r0` callees are declared `int`; `k -= 4` after an empty `+r` asm on `k = 0xfc` gives `@(r0,r1)` twice.
- Not attempted (all 280-460 insns with several struct locals or class bodies): `08982810 08980c8c 0897eb70 0898a1c0` (128-byte frames, `new`, loops), `089814b0 089810f4` (class destructors).
- Untried in asm: external media `085d50e0 085d903c` (`085d50e0` skimmed: sixteen CHBString fields built in a 64-byte frame), usb `089c0e58 089c4a70` (`089c4a70`: 0x244-byte frame of locals).

- Untried in asm: external media `085d50e0 085d903c` (`085d50e0` skimmed: sixteen CHBString fields built in a 64-byte frame), usb `089c0e58 089c4a70` (`089c4a70`: 0x244-byte frame of locals).
## Round mmi-med26 (media 0x8770000-0x87a0000, untried)

- Matched (`media/CMed26A.cc`, `CMed26B.cc`, `CMed26C.cc`, 14): `08774d3c 087805bc 08777974 08777848 08789f10` (handlers; reference locals defer the loads past the `at()` calls, an extra variadic `n` explains an `r7` load, `goto end` instead of `return`), `0878c264` (static initializer with `0878bc60`/`0878c23c` items), and `08792728 08796a70 08799eec 08786f7c 08773534 08781ee8 0877a434 08793508` (`tools/genstaticmixed.py`).
- Untried in asm (about 70, 0x8770000-0x87a0000): `8770adc 8770cb4 8771088 8771638 8772024 8772368 8772978 8772d1c 8774e4c 87745fc 8775c34 8776ed4 87771bc 8778ab4 87792cc 877913c 8779edc 877a434-style leftovers 877bd64 877cb70 877ce94 877d520 877da5c 877fc24 87800ec 8780fd8 878097c 8781cb8 8783f14 8785260 8785454 8785644 8785a04 878682c 8786274 8786ac0 87877a0 8787968 878adf4 878cb54 878cdb4 878d510 878d7a4 878d950 878db00 878de74 878e000 878e218 878e408 878e674 878e7d8 878e978 878ebe8 878f638 878ffa8 87918e8 8791624 8791f50 8794aec 8794dbc 87956f8 879533c 8795d18 8796388 8796628 879b554 879b854 879ba04 879bda4 879c074 879c25c 879f200`.
## Media 0x87a0000-0x87b8000, round mmi-med27

- Matched (`media/CMed27A-E.cc`, 5): `087a8d84` (child-pointer match chain, one `found` flag, trace warning after the chain), `087aa92c` (`__asm__ volatile("")` after the early `return` stops jump threading of the repeated field tests; `clear(); return;` keeps the second trace destructor; a callee reached by `jsr @r0` returns `int`), `087b3478` (`Lst *l = &m_32` hoisted before the empty test, one loop compares `e->m_0 == *k`, the other `*k == e->m_0`), `087a8bac` (row handler: `rs->row(0, row)` status temp plus 8-byte `Variant` temps give the `@16`/`@20` slots, `const unsigned long long &` parameter makes the stack copy of a `long long`, `int *q = (int *)m_64; q[10] = ...` keeps `this + 64` in a register), `087b51a0` (nested row loops; `if (!ok) {error call} else {...}` order, `ok` passed as the zero arguments, an `int`-returning callee for `jsr @r0`).
- Parked: `087a3d00` (`CPMMEMediaRecorderDelete::updateAfterFolderSelection(entryID, path, selectAll, selected)`, fifth argument on the stack; the class now derives from `CPMMEBaseDBLCtrl`, whose `m_dms`, `m_listener`, `m_views`, `m_viewMode` it uses). Logic and most shapes are found: both `CHBString sql, where` declared after the two flag stores; `m_1d8 = 0; m_1d4 = selectAll != 0 && isSelected != 0;` with `const int &isSelected = selected;` at the top (the param must be addressable there or the `&&` folds to `and`); `bool updateAll = m_viewMode == 1 && selectAll != 0; if (updateAll)`; deepness `path->count`, minus one with `selectAll`; `for (i = 1; i <= m_views.count(); i++) if (m_viewMode == m_views.at(i).m_8) { m_1bc = m_views.at(i).viewId; break; }`; `switch (m_1bc)` cases 1 (inner `switch (*entryID)` 2, 8, 9, 10, default), 2, 3, 4, 6, 7, 11, 14, 15, 17, default (`updateFolderEmpty(0); return;`); tail `sql.format(update where)`, trace, `m_dms->execute(this, sql, 0, 0, 1)`, `getCounts()`. The 0/1 flags (`tst; subc; add #1`) come from an if/else, an inline `flagValue(int)` gives them inside the argument lists. Off: `&sql` (r14+4). The firmware rebuilds it at every use (`mov #4,r4; add r14,r4`), which is one pseudo for the whole function left without a hard register; ours has one pseudo per region and keeps it in `r9` (`mov r14,r9; add #4,r9`), about 25 lines. Ruled out: flag locals before the calls, the inline helper, ternaries (`negc`). Untried: getting gcse to hoist `r14+4` above the `updateAll` test (find the path that lacks a pseudo set of it), a `CHBString` constructed out of line.
- Parked: `087b1a18` (`CPMMEDriveErrorMonitor::onDriveStatus(device, status)`, one instruction pair off). Shape that gives the rest: `switch (status.m_4)` with the cases in the order 0, 10, 6, 5, 1, default, each error as `if (flag.reported == 0 || flag.active == 0) { trace.info(...); m_errorMemory.setStatus(code, 1, CHBErrorData()); flag.active = 1; flag.reported = 1; }` (reset: `active == 1`, status 0, `active = 0`), `const SLoaderStatus &loader = device->m_loader;` in case 10 for the two `@(4,r8)` reads. Off: in case 10 the firmware builds the flag base as `mov r12,r11; mov.w K,r1; add r1,r11` (0xbc constant in its own register, `this` copied), ours `mov.w K,r11; add r12,r11` as in every other case. Ruled out: range test as `switch`, `>= 2 && <= 4`, unsigned subtract, a state local, one combined condition, `default: break`, an inlined helper taking the monitor, direct `device->m_loader.state` for either read (both turn r0-indexed), a `SDriveErrorFlag &` local (0xc8 base). `087b1930` (loader status) has the same blocks and is untried.
  Retry: `mov r12,r11; mov.w K,r1; add r1,r11` is the order reload emits for an add whose constant operand has no
  register (copy of `this`, constant into a scratch, add), so the 0xbc constant is probably a pseudo set ahead of the
  loader trace calls and live across them; not reproduced. A `SDriveErrorFlag &` or pointer local for `m_loadEject`
  moves the base to 0xc8 with offsets 0 and 4.
  Retry 2: regmove ties the base to the constant (`mov.w K,r11; add r12,r11`) unless the constant's pseudo is set in an
  earlier basic block of the same cse path (`reg_is_remote_constant_p`) or the base pseudo is unchanging (a `const`
  pointer or an inlined `this`). Case 10 is a direct jump table target, so the earlier use of 188 sits between the
  case label and the range test's `bt`; `device->m_loader.state` is at device offset 188 too, but a direct read of it
  legitimizes to `device + 188` in a register and the firmware reads `@(4,r8)` off `device + 184` both times.
- Left in asm and untried in 0x87a0000-0x87b8000: 15 functions of 235-600 instructions (the list above); everything shorter was already matched or parked.

## Round mmi-med28 (media 0x87b8000-0x87d4000, row family and untried)

- Matched: `087c2fcc 087cdc5c` (constructors: `long long` members give the separate zero registers), `087b9b00` (forwarder; `int x = m_418; __asm__("" : "+r"(x))` loads it first), `087d0b0c` (`o` loaded before the call; `s = self + 124; __asm__("" : "+r"(s))` gives `mov r8,r1; add #124,r1`), `087ba5dc`, `087bbb6c` (row handlers in `media/CMed28B.cc`: `id == v.toUInt64()` with `id` a local gives the held zero register; `row.get(2).toUInt64()` on the temporary; `p[4] == rs && p[4] != 0` as two memory reads gives the branch form).
- Parked: `087be04c` (`CPMMEPlayerFolderCtrl::vcCountTracks`: all but one register match with `unsigned count = 0` declared between `CMediaRow row` and `CHBVariant64 value`, `CMediaResultSet *folders = m_countFoldersQuery` read before the two `= count` stores, and each `A || (B && (C || lastEntry(m_path).type != 5)) || (D && lastEntry(m_path).type == 5)` condition kept in a `bool` local before its `if`; the firmware holds the `this + 0x43c` base of the two `m_countTracksQuery` loads in r10, ours in r8, so its pseudo must overlap the `0x33c` base of the `m_unknownCount` store, which the firmware sets up (`mov.w 0x33c,r8`) before the `row(0, row)` call. Ruled out: the row fetch inside the right-hand side (`(q->row(0, row), row.get(0)).toUInt()`, an inline `firstValue(q, row)` or `firstRow(q, row).get(0)`: 116-119 lines off), a reference to `m_unknownCount` taken before `row(0, row)` (gets r10 but addresses 0x360 directly and swaps r8/r9), dead reads of the counters, comma expressions, `count` as the row index, a `tracks` local, either order of the timestamp maximum. From the dumps: the base is a global pseudo that dies at the `m_countTracksQuery` load for `row(0, row)`; it conflicts with r9 through the result temporary at `r14+24`, and r8 stays free because the `0x33c` base is born after the call, so the firmware either sets an r8 pseudo before that load or has a conflicting pseudo that prefers r8. `(m_countTracksQuery->row(0, row), row).get(0).toUInt()` does give r10, but then the `row` result and the `get` value take two stack slots where the firmware reuses `r14+24`).
- Parked: `087b8e5c` (`CPMMEPlayerFolderCtrl::vcFolderList`, 64 lines off, all of one kind). Shape that gives the rest: `unsigned count = result->rowCount(); long long previousID = 0, nextID = 0; CHBString path(""); CMediaRow row; CHBVariant64 value;`, the search loop `for (i = 0; i < count; i++)` setting `bool found = true; break;` on `m_skipFolderID == folderID`, `if (found)` after it, `unsigned next = i + 1;` before `if (i != 0)`, `selectMode(previousID)` or `selectMode(nextID)` on `m_skipPrevious`. What differs: before each of the two tests (`i != 0`, `next < count`) the firmware loads `&row`, `&value` and the `~CHBVariant64` address into r9/r11/r12 and its row arm uses them; ours computes them inside the arm (`&value` in r10, the destructor in r1). The same three registers at both tests is one gcse hoisting pseudo per expression, so at gcse time each test had a second directly dominated block computing all three (they are what the row arm shares with the `value`/`row` cleanup), which the final code no longer shows; there is no sched1 at `-Os` on SH, and loop.c leaves the search loop's own addresses inside it. Ruled out: `if (i < count)` without the flag (the exit test stays), `i + 1` written twice (reloaded from the stack slot), the found code inside the loop before `break` (296 off), the `i == 0` arm first (243), `row`/`value` declared after the `looking for` trace (94), `i > 0` (no change).
- Parked: `087bb1f4` (`CPMMEPlayerFolderCtrl::setPath`, about 160 lines off, all in the reset section between the trace loop and the observer selection). The loop matches with the trace arguments as ordered locals (`const char *file`, `title`, then one `const CPlaylistEntry &` per field). Found for the rest: the last int store is `m_syncState.m_sizeFlags = 0` (0x3ec), not a second `m_createTrackTemp`; `m_path.size()` for the first count read keeps `&m_path` in a pseudo shared with `lastEntry()` (firmware spills it at r14+112) and spills the `m_syncState` base at r14+100 as the firmware does. Still off: the firmware holds one 64-bit zero in `r10:r11` for all five `long long` stores (`m_trackTempStamp`, `m_requestID`, `m_folderCount`, `m_playlistCount`, `m_mediumID`), which puts the 0x3fc base in `r13`, the 0x2fc base in `r8` and makes the frame 116. A `long long noID = 0` local gives that pseudo, but with 6 refs across 156 insns it ranks below the 0x3fc base (9 refs across 140) and is rematerialised into `r2:r3`. Ruled out: literal `0`/`0LL`, chained assignments, inline setters taking the value (same pseudo, same rank), the local declared before the loop, before or after the `stopQuery` calls, `folderID == noID` (cse folds it back to a constant), an `int` zero local. Wanted: a shape with two more references to the 64-bit zero or two fewer to the 0x3fc base.

## Round mmi-med29 (media 0x8770000-0x87a0000, untried)

- Matched (`media/CMed29A.cc`, `CMed29C.cc`): `08785644` (`else { error; return; }` before the shared `vf16` tail; `int t; f(.., t = 2)` gives the receiver load before the temp store; a `struct { char pad[0x198]; int pm; }` cast gives `@(r0,r1)` with the base in r1), `0877d520` (`switch` with the `0x80000001` case first; `int *p = store + 124` and `char *b = store + 64` through an empty `+r` asm keep the `add #124`/`add #64`; `char *vp = *(char **)o` before `int z = 0` fixes the vcall setup).
- Parked: `0878097c` (`fileNotFound`: the firmware puts the found block after the search loop (`bt` forward, loop exit `bra` to the end); `for (..) if (match) { ..; break; }` gives everything else but the found block inline; `goto found` after the loop and an inline `find()` returning the index give the layout but spill `this`; `__builtin_expect` does not move it), `08775c34` (`CPMMEMediaRecorderPresCtrl::onMediaStoreEvent`; 3 instructions left: after the 64-bit id compare the firmware tests a constant, `mov #1,r1; tst r1,r1; bt`). Everything else comes from: the ignored-event trace as the `if (event.id != ...)` arm; the media store pointer read through a handle object at `this + 0x220` with an inline `operator->` (a plain inherited `m_mediaStore` shares `this + 0x1e8` or `this + 0x1fc` in a callee-saved register); `const int &stateRef = store->mediaState; int state = stateRef; const unsigned long long &idRef = store->mediaID; unsigned long long id = idRef;` in that order; `const unsigned &eventRef = store->event; int eventState = store->eventState; unsigned storeEvent = eventRef;` after the test. The id test has to be a flag pseudo with two definitions (`bool isHdd = false; if (state == 2 && id == hddMediaID()) isHdd = true; if (isHdd)` or an inline predicate with two `return`s), which ends the cse block so that `this + 0x220` is loaded again; gcse's jump bypass then proves the flag 1 on the fall-through edge and removes the test (`Bypass edge from 4->5 to 6` in the `.bypass` dump), and the firmware kept it. A hard register flag (`register int f __asm__("r1")`) keeps the test but not the join. Ruled out for the flag: `int`/`bool`/`char`, `&&` value, ternary, nested ifs, all-arms assignment, a copy of the flag, inline predicates by value, by reference, with a result local and with two returns
- Parked: `08778ab4` (`CPMMEMediaRecorderPresCtrl::requestSetActiveMedia`, 60 masked lines of 600, draft
  `out/drafts/CPMMEMediaRecorderPresCtrl_activeMedia.cc`): one cause is left. The firmware keeps the `CHBTrace::info`
  address in `r10` for the content filter, directed sync and CDDA traces, ours loads it again for each; every other
  difference is the reload register rotation shifted by those two extra loads. After cse both have one pseudo for the
  three calls (set before the content filter call). In ours classic gcse turns that set into a copy of the first
  trace's pseudo, the last cprop pass (`LOCAL COPY-PROP`) puts that pseudo into the content filter and directed sync
  calls, and it is then spilled and reloaded per call; the firmware's cprop left the two calls alone. `-fno-gcse`
  keeps the register but shares the first two traces in `r9`, which the firmware does not. What the rest needed:
  `hdd.mediaID = 0` before `hdd.deviceID = 0`, the pending test as `if ((findMedium(...).slotType != 8 &&
  m_syncRequest.isIdle() && hdd.mediaID != 0 && mediaID != 0 && deviceID != 0) != 0)` (without `!= 0` the temporary
  makes a `bool` in `r8`; a reference local shares `this + 0x1e8`), `clearCopy` in the `!= 8` arm, and the request
  fields in the order playlist, name, entry, content filter, track, flat. Ruled out for `r10`: a local or `if`/`else`
  for the filter string (shares the register from the browse mode trace on), two calls, `!= 0` in the ternary, the
  volume check as an inline function, inline accessors for `findMedium` (by reference, by value, with a local).
  Retry: the gcse dump of ours has the chain (browse mode trace from the first trace, content filter from browse mode,
  directed sync from content filter). Classic gcse replaces a set only when exactly one computation reaches it
  (`computing_insn`), so in the firmware two reached the content filter trace or the browse mode one was not a
  computation of its own; no source form that does it was found.
- Parked: `08785260` (`CPIPodPlayerPresCtrl::onPositionUpdate`, matches except `this` and the played track position swap `r10`/`r9`; the playlist request takes the entry count as its argument; one more read of the played position gives the firmware's registers, but local references and pointers for its fields did not); 38 flags and 30 branch weights change nothing).
- Parked: `08770adc` (`CPMediaListCtrl::onMediastores`, matches except the order around `readMedium(rows, device, slot, medium)`: the firmware loads `rows` before it stores the 64-bit temporary of `slot`, ours after; named locals, an inline conversion, pointer and reference arguments did not change it).
- Parked: `0878097c` (`CPMMEPlayerPresCtrl::onFileNotFound`, matches except the search loop: the firmware tests the count against a separate zero before the loop and has the found block after it; a `goto` out of the loop gives the block but not the zero, a flag, an index helper and `break` give neither). Retry: the zero is its own register (`mov #0,r1; cmp/ge r2,r1` with `mov #0,r12` for the counter in the slot), so the entry test does not read the counter; `if (media.size() > 0)` around the loop gives `cmp/pl`. Also ruled out: `do`/`while` with the pre-test, a search loop followed by `if (i < media.size())` or by `if (i >= media.size()) return;`, an early `return` inside the loop, an index local set at the match, a found flag in the loop condition.
- Parked: `08770adc` (`CPMediaListCtrl::onMediastores`, 24 of 376 halfwords): everything matches with
  `const CDeviceList &devices = m_devices;` as a local (keeps the list address in `r13` and spills the device counter)
  except the argument setup of the `readMedium(rows, device, i, medium)` call. The firmware loads `rows` from its slot
  into `r5` ahead of the `long long` temporary for `i` (so sched2 fills the waits with the `r5` and call address loads
  and `mov r12,r6` lands in the delay slot); ours builds the temporary first, the load then depends on the two stores
  and comes last, and the push lands in the slot. The dumps show no sched1 pass, so the order is the one expand emits.
  Ruled out: a `long long` local or `const long long &` for the row, an inline `rowIndex(i)`, a pointer local or a
  reference local for `rows`, inline helpers taking `rows` by const reference or by address, `self()->readMedium`, an
  inline `int row` overload of `readMedium`.
- `08775c34` retry (see the note with `0878097c` above; 17 of 290 halfwords): a member predicate
  `inline bool isHddMediaStore()` with the state by value, the id through a reference local and two negative early
  returns (`if (state != 2) return false; if (id != hddMediaID()) return false; return true;`) keeps the
  `tst r1,r1; bt` test without a handle object, but sets the flag with `mov #0,r1` on the invalid path and `movt r1`
  after the compare where the firmware branches to the end and loads `mov #1,r1`. The positive form
  (`if (..) return true; return false;`) gives `bt.s; mov #1,r1; mov #0,r1`. A compare-only helper for the ids and a
  `do`/`while (0)` or `while (..) { ..; break; }` around the flag fold the test away. An `int` predicate folds it away too;
  a `bool` local for the predicate's result, `== true` and an inverted call test change nothing for the better.
- `08775c34` second retry: the original is `cmp/eq r1,r9; bf; cmp/eq r0,r8; bf.s end; mov #1,r1; tst r1,r1; bt end`, with
  the state test also branching straight to the end: both zero paths are threaded and only the 1 keeps its test. The
  closest without a handle object (27 lines, right length and loads) is the plain `&&` passed to
  `static inline bool isTrue(const bool value) { if (value) return true; return false; }`; it keeps `mov #0,r1` on the
  zero paths and jumps over the `mov #1,r1`. Its other bodies (`!value` first, ternary, result local, `else`) and
  `bool`/`int`/reference parameters give the same or worse; `!= false`, `== true` and `(first & 1)` under the state
  test fold the test away (59 to 89).
- Parked: `08785260` (`CPIPodPlayerPresCtrl::onPositionUpdate`, 32 of 354 halfwords): the body matches (status at
  `m_player->m_118`, `m_entryCount = position.m_count` passed on to `requestPlaylistUpdate`, the file change trace as
  `info(fmt, m_entryID, entryID)` under `entryID != m_entryID`, `playPosition.m_id` set before `m_time`) but `this`
  and the `m_player->m_trackPosition` reference swap `r9`/`r10`. `r8` is taken by a block-local pseudo, so the first of
  the two that global allocates gets `r9`. With `-Os` every reference weighs the same and the priorities are
  3*13000/114 = 342 for `this` against 3*10000/88 = 340 for the reference: one pseudo instruction more where only
  `this` is live (before the reference is set, or behind its last use), or one reference to `this` less, flips it.
  Ruled out: no early return, a local for the event id, the player, the skip state, the time, the index or the
  `getTitleInfo` result, the reference declared behind `entryID`, `m_player->m_trackPosition` spelled out in the
  call or in the traces (reloads `m_player`), split conditions (duplicate the trace destructor), `isActive() == 0`.
- Left in asm and untried (about 70): `0878c764` and larger ones (iPod player-state bodies with `FUN_0878c498` guards and unknown callee structs, `CPMMEPlayerPresCtrl` handlers around 0x877c000-0x877f000).
- Parked: `08783f14` (key event dispatcher: two event members at +28/+56 compared with `FUN_0836a740(&m, source, code)`, replaced by `m = Event(this)` (`087834c8`/`08783894`, `operator=` `08783664`/`08783d48`) when code and `info.m_state` are zero, then listener slots 2, 3, 6, 4 and 8). Draft `out/drafts/CMediaKeyEventDispatcher.cc` matches every instruction except the frame: the firmware reserves 168 bytes (six 28-byte slots, both temporaries at offset 0) where ours reserves 28. A temporary in the assignment, an inline by-value factory, an inline by-value setter, named locals in inline reset helpers and named-return factories (alone or fed to the by-value setter) all give 28. Retry, read only: both temporaries share offset 0, so the other 140 bytes are never referenced; 140 does not split into two equal aligned halves, so the unused space is not one set of slots per event but uneven or function-wide (locals that expand to no code).
## Round mmi-med30 (media 0x87a0000-0x87d4000, remaining untried list)

## Round mmi-med31 (external media 0x85d2000-0x85df000, USB)

- Nothing matched. `085d5d8c` (struct-return path builder; the 0x10000 loop of `outer(0xec list, i)`/`inner`/`at(j)` over a `CHBString name + format` prefix) differs only in loop tests: the firmware compares `i < count` with the zero held in the register shared with `found` (`cmp/ge r1,r9`, short-circuit branches), ours folds to `cmp/pl` and an and-form; `for`/`while`/`i = found = 0` variants gave the same code.
- Parked near misses: `085d52d8` (all but one schedule: the firmware has `tst r8,r8` before `add #124,r1` ahead of the `self[128] = cf` store; `cf = *(int*)(self+0x130)` is the dead stack store, nested `if (state != 3) { int a = state != 0, b = mode != 1; if (a & b)` gives the `tst r1,r2` form, `h(...)` returns `int` with `(unsigned short)` casts, `index ? (cnt ? list[index-1].m_10 : 0) : 0` as if/else).
- Parked later: `086e7fc8 086e80f8` (retry loops), `0868e46c`.
- Read, not tried: `085d50e0` (struct local at r14+4 built by `08f6fb84`), `085d54d8` (twin of `085d52d8` with a 0x270-byte frame), `085db7f0 085db51c 085db234 085d67e0 085da7e8 085d939c 085d9f44 085d6c80 085d9a80 085dad1c 085d7e40 085dcd64` (large struct locals, 290-900 instructions).
## Round mmi-av45 (0x842, 0x860, 0x89b, 0x881 leftovers)

- Matched: `08817b24` (`CHBTrace` plus `CHBString` locals; the struct-returning `FUN_08820f80` is `CHBString s2 = f(..)`, `FUN_0804cee0` returns `int` for the `jsr @r0`).
- Parked: `08431dc0` (bit-flag decode over `*o1,*o2,*o3` written out and its control flow matches; the registers come out shifted: firmware `ok`=r9 `&b`=r10 `k`=r11 `v`=r13, ours `v`=r9; a 240-way sweep over declaration orders did not give them, and `o3` is copied to a slot in the prologue in the firmware only).
- Read, not tried: `089b50e8` (list loop over `FUN_089b43c0` with a byte-copied `{ptr, flags}` element), `089b8f7c` (constructor with eight member constructors).
## Round mmi-bt45 (eng 0x88fe000-0x8930000)

- Matched (`eng/CEngBt45A.cc`): `08923d44` (response handler: key tests are `if (k == a || k == b)` ranges, not a `switch`; the two local objects, the string temporary and the argument ints sit in one `char Lb[92]` plus separate `int e1..f4` locals; the first `e = 4` store goes inside the argument comma expression after the string constructor; `register char *vp __asm__("r3") = *(char **)o` fixes the vptr/argument register order; jump-table bytes are little-endian, so the first byte is the first case; a literal-pool dtor differs per object type).
- Parked: .
- The SMS FSM list and the other eng addresses of the brief are already parked or tried in earlier sections.
## Round mmi-med32 (media 0x8770000-0x8790000)

- Matched (`media/CMed32A-F.cc`, `CMed32I.cc`, 12): `CPMMEPlayerPresCtrl::sync` (`switch (m_8dc) { case 7: ...; case 2: ...; default: return; }` puts the case 2 load out of line), `resetMaxDriveTemperature` (the zero of the out-of-range arm is `register int k __asm__("r2") = 0` in the `else`; `int *p = &d->m_ac.m_0` before the test), `processEmptyGeneralData` (`CPMMEFlags &f = m_63c;` after `m_5bc = 1` fixes the `mov.w` order), `requestSetEnable` (`int t = -(enable == 0); info(.., t + 1)` for the `subc`/`add #1` bool), `handleEvent` (locals `b` before `o` swap the r9/r10 roles), `enableDevices`/`disableDevices` (call chains over unknown helpers; no local for the second operand `this + 0x270`, no `-fno-optimize-sibling-calls`), `08777400`/`08780498` (`CHBList` ctor and copy ctor of a 28-byte element, `CMed32B/C.cc`), `08777a98` (four `at(i)` pointers evaluated first), `08775f34`, `08771a9c` (lower bound: `int v = h; if (cmp > 0) { v++; n -= v; lo += v; v = n; } n = v;`).
- Parked: `08788a10` (`CHBList<12-byte>::remove`: `int m[3]` element gives the `__movstrSI12_i4` call; all but the order of the base load: firmware loads `m_data` into r4 and adds the source offset to r5 first, ours r5 then r4; `i`/`j` order, references, pointer locals did not change it). Retry: the firmware is the mirror of the 16-byte instance `087b04ec`: source address first as `mov r3,r5; add r4,r5`, destination second in place in `r4`, and the destination offset multiplied first. Every element shape builds the destination first: three ints, a nested 12-byte struct, an inline `operator=` assigning the nested struct (directly, through a reference local, a getter or a setter), a base-class assign, `__builtin_memcpy` of the element or its array; a by-value parameter or a temporary adds a second block move.
## Round mmi-med33 (media 0x8789000-0x87a0000, iPod autoplay and player position)

- Matched: `0878e674` and `0878d7a4` (`mme/CPIPodAutoplayStep.cc`: autoplay list handlers; the item is a `CPIPodAutoplayItem` copy at `r14+4` made by a user-declared copy constructor mapped through `asmtree-syms`; `register int idle __asm__("r12") = isIdle()` fixes the callee-saved order; item and `{a, b}` pair in one frame struct give `mov r14,r1; add #48,r1`; `jsr @r0` callee returns `int`; fields past displacement 60 of the mapper through a `char *mp = (char *)m_mapper` local per use block and `int k = 0x84` give `mov r1,r0; @(r0,r9)`; `register int k __asm__("r0")` alone (no empty asm) keeps the index in r0 and the scheduling), `0879b554` (`media/CMed33A.cc`: player position update; direct `m_5bc.field` accesses instead of a pointer local give the per-block `add r10,rN`).
- Read, not tried: `0878adf4`, `08791624`.
## Round mmi-av46 (0x842-0x843a, 0x860, 0x89b leftovers)

- Matched: `0842c118` (`av37/AV37H.cc`: stack parameters `char *const x, const int y` give the prologue loads into frame slots; the `x`-block return is an `else` arm, not an early `return`), `08435c04` (`av42/AV42F.cc`, twin of `08436094`), `084337d0` (`video/CVideoConnectionSet.cc`: the `const T &` arguments `0`/`4`/`5`/`8` are temporaries, not named locals; the `+4` payload setters are free functions returning `int`), `0842dd5c` (`av30/AV30L.cc`, seven-fold twin of `089b9960`; blocks 3-7 take a `char *m = self + K` for the byte at `m[16]`), `0842d708` (`av30/AV30M.cc`: seven `{ m = self + K; if (*a == m[16]) ... }` blocks, event locals in an inner scope, trailing `__asm__ volatile("" : : "r"(b))` keeps `b` live; event constructors are `C1` in `asmtree-syms`), `08438bf4` (`misc23/AddAV23A.cc`: `register int i __asm__("r11")` fixes the self/i swap, member `count()` accessors, `(C *)e` temporary for the `const &` list append), `089b4d6c` (`tuner/CTVTunerPresCtrlSync.cc`: state/data loaded before the list copy, `int t = at(i).m_4 + 17;` ahead of the `debug` call).
- Not tried, read only: `089b0138`.

## Round mmi-bt46 (eng 0x8902000-0x892e000, external media 0x85d5000-0x85dd000)

- Matched (`media/CExtMed46C.cc`, `CExtMed46D.cc`, generated by `tools/genextevsw.py`): `085db51c` and `085db234` (`switch` on the `unsigned short` at `ev + 26`, 17 cases in firmware block order, each `trace.info/error(msg); handler(self); break;`; case 0x412 of `085db234` also traces `self[88] - 1` with an empty `asm volatile("" : : "r"(self))` keeping `self` live).
- Parked near-misses (not in cobjects): `media/parkedExtMed46B.cc` `085db7f0` (case 12: the `@(52,r2)` store and the `0x13c` store swap order, the `*(int *)(self + 0x13c) = q[13] = 1;` form fixes the loads but swaps the stores); `eng/parkedEngBt46A.cc` .
- Not tried: external media `085d54d8 085d67e0 085da7e8 085d939c 085d9f44 085d6c80 085d9a80 085dad1c 085d7e40 085dcd64`.

## Round mmi-av47 (0x840000-0x870000 families, `av47/F30-F83.cc`)

- Matched (about 530 functions through `tools/genfamily.py` templates `tools/famtpl/f30..f83.in`, `GEN_ONLY` = still-asm addresses of 0x8400000-0x8700000): assert forwarders (`p = *(this+K); if (!p) hbAssertFailed(line, file) else p->vslot()`, the two-pointer `!a || !b` form with the assert first, the `if (p) return fwd(...); assert; return 0` form for a stack argument), `new T(...)` factories (`if (p) ctor(p, a+8, K, *a)`; the second form stores `p[40] = a[1]` outside the `if` and tail-calls), the `G` guard class at `086eb0e4`/`086eb108` (variadic ctor `G(const void *, ...)`, 8 bytes; `CHBTrace` + `G` getters/setters, `G` + sub-call, `G` + `find`/`at` lookups; `info` pointer read through a `S { char pad[N]; const void *info; }` view and `char *r = self + 4` taken first keeps `self` in r8), sorted-list `find`/`lookup`/`insert` (`i = lbf(); if (i >= n || cmp(self+K, at(self, i), key)) i = -1`; insert is `f32 || i >= n || cmp`), the lower-bound `08543880` (`char *const &b = base;` spills the base to the frame, `int m = half; if (c > 0) { m = half + 1; n -= m; lo += m; m = n; } n = m;`), small trace/forwarder/getter/setter and destructor-like families (`-fno-optimize-sibling-calls` through `//@head` when the firmware does `jsr` + `rts` after a void or int callee; a callee that goes through `jsr @r0` is declared returning `int`; `unsigned char` argument conversion is `extu.b` at the call, so declare the callee parameter `unsigned char` and keep the caller's `int`).
- Parked: state-2 setters `084615ec 084584b0 0846ae54 084584ec` families (known unsolved). (`086d7e7c`, `086992d8`, `085fdd08`, and `0845bf6c` families all matched in `audio/audioParkedRetries.cc` and `audio/audioParkedAv47.cc`.)
- Template failures left in asm (same mnemonic signature, other constants): `085f07fc 085f0844` (f41), `085e0aec 085fd744 0861cad0 08623880` (f43), `08663e28` (f44), `08413840 084139f8 08415a10 08415ac0 08415b18 086ce36c 086ce41c 086ce4cc` (f82).
- Not in the range of this round and left in asm: the members of these families at 0x874-0x875 (`0874cd8c 087560f4 087571c8 08757334 087574ac 08759b08 08759c80 0875a310 0875a630 0875b314 0875b480 0875b5ec 0875b758 0875b8c4 0875ba30 0875bb9c 0875bd08 0875be74 0875bfe0 0875c158 0875c2c0 0875c428 0875c978 0875e050`, `f30`) and the other families of 0x870-0x875.
- Untried: about 4300 functions of 0x840-0x870 still in asm and not parked (about 500 under 30 instructions: mostly one-off tiny trace/forwarder/constructor shapes; the rest 30-600 instruction class bodies, `CHBList`/sorted-map members and FSM actions). Media 0x87a0000-0x87d4000 has nothing left outside the med30 judgments; 0x8810000-0x8820000 and 0x89b0000-0x89c0000 hold only 2 and 0 whole functions (`0881e6f4`; the 0x89b entries are tails of earlier functions).

## Round mmi-fam1 (0x8400000-0x8500000, `fam1/`)

- Method: `tools/famcluster.py` clusters the still-asm functions of a range by mnemonic signature (`out/clusters.txt`), `tools/famview.py` prints a function without prologue noise, `tools/famtry.py` compiles variant blocks of one head and keeps the passing ones, `tools/famjoin.py` joins them, `tools/famdiff.py` diffs one variant; templates `tools/famtpl/g1 g4-g13.in` through `tools/genfamily.py` (`GEN_ASM` can point at a directory of symlinks to the range for speed).
- Matched (107): `G1` (32 `08098884`-based view constructors of 74 insns, `//@head -fno-optimize-sibling-calls`), `G12` (18 `if (p) { e120 x4; b69c x4 }` resets of 63 insns), `G13` (8 view constructors of 79 insns), `G4-G11` (assert forwarders with one vcall argument: `*a`, `unsigned short`, a field of `self`, stack arguments, `hbAssertFailed(line, file, a)` three-argument form), `H1-H4`/`N1` (small zero/vtable constructors, `*(long long *)p = 0` for the `r1`/`r2` zero pair, struct-with-`char` copies, `const int &` vcall arguments for the stack temporary stored after the vptr load, `int r = 1; if (a != b) { r = x == y; if (r) ... }` equality chains with `movt` in the delay slots, post-event wrappers).
- Untried: about 1470 functions of 0x840-0x850 (clusters of 2-18 with `r14` frame and large bodies at `0841a438-0841e9d4` (~60 view constructors of 110-140 insns), `084e2408-084e3864` and `084eb254-084eb53c` (`b69c` ctor/dtor variants), `084d4910-084d5fa0` (20 of 67 insns), the singleton static initialisers `0844ec58 084561a0 0846887c 0847298c 08478474 08451370 08454450 084c8c74 084d83d4`, and about 200 singletons under 45 instructions).
## Round mmi-fam2 (0x8500000-0x8600000, `fam2/*.cc`, `tools/famtpl/fam2_*.in`, `tools/fam2cluster.py`)

- Matched (348): static initializers with event/trace/creator registrations (`staticMixed*.cc` via `tools/fam2staticmixed.py` = `genstaticmixed.py` plus the `08084d7e/08084da2/08084e20/08084e30/0807c900/0807c94c` helpers, `staticMulti2.cc`, `staticPair2.cc`, `staticPair3.cc` via `tools/fam2staticpair3.py` which reads the literals from the `mov.l ..! value` comments because the asm tree loses misaligned pool words, `static37.cc` labelled address - 4), FSM triggers of the `085a` class (`fsm_q/r/s.cc`: trace, `state == K` assert, busy check with `CHBFormatString`, run-once loop with one or two `check`/`trans` arms; sub-object at `0xbc` for r/s), FSM `transition` (`fsm_trans.cc` through `genfsmtransition.py`), list members (`tiny_g/h/i` array-delete loops with `for (;;) { if (self->p == e) break; e -= N; dtor(e); }` and `-fno-optimize-sibling-calls`, `tiny_u` `CHBList` copy constructors, `tiny_v` `remove`, `tiny_w/y` capacity constructors, `listReserveVd.cc`, `tiny_x` lower bound of 44-byte elements), serializers `tiny_l/m` (`wr(s, &n)` chain, `for (i < *(int *)o) g(s, *(char **)(o + 8) + i * 20)`), CHBTrace getters/lookups (`tiny_j/k/n/o/p/af`: `if (trace.isEnabled(L)) trace.debug(s); g(...)` keeps `g` outside the `if`), `tiny_f` (`S t = get(a); p = alloc(N); if (p) ctor(p, &t, b); dtor(&t)` with the SH hidden r2 struct return), `tiny_z` (two `S(str)` locals plus `int k` passed by reference), `tiny_ab` (`S f() { return S(str); }`), `tiny_ac/ad` (named return value `T t; g(&t, s + 96); return t;`), `tiny_t` (26 null-fill ctors), small frame-pointer getters/copies `tiny_a-e`, `tiny_ae`. Constant getters, destructor-like stubs and the two-store ctors need `//@head -fno-omit-frame-pointer`.
- Templates that work on every instruction-signature twin in the whole binary (other areas can run them with `GEN_RANGES=lo-hi` and a fresh asm tree): `fam2_f` (72 members), `fam2_h` (130), `fam2_g`, `fam2_u`, `fam2_ab`.
- Parked (not in cobjects): `08524b20` family (10, `m = mk(); m[5] = a; s = m + 20; s[3] = d; s[2] = b; s[1] = c; vcall`: stores and register order match but the first parameter takes r8 where the firmware has it in r11-r8 reversed; reordering stores and a pinned `r8` did not move it), `08543d64` family (7 left, sorted insert; `08543d64` itself matched in `waveplayer/CWavePlayerSortedList.cc`, same shape for the others), `085ccaf4` (3, `x = *a` in r6 where ours uses r2; a pinned `register ... __asm__("r6")` regresses), `085262f0`/`0853be30` families (known unsolved state-2 setters). (`085fdd50` family matched in `audio/audioParkedAv47.cc`.)
- Untried left: about 1970 functions of 0x850-0x860 (about 650 under 50 instructions, 620 of 50-99, 290 of 100-149, then a tail up to 22000), nearly all single signatures spread evenly over the range (no cluster of 3 or more members is left except the parked ones above and `0852ee34 0852ee60` fragments).
## Round mmi-fam3 (0x8600000-0x8680000, `fam3/F*.cc` templates `tools/famtpl/fam3_*.in`, `fam3/H*.cc` hand batches)

- Matched (about 130): templates `fam3_a..r` (struct-return `R(self+K)` and G/trace forwarders with an `R` return slot, `G` + sub-call, `lookup(s, &a)` getters with `i != -1` before the fetch, the `0x650` guard with an `R` or `int` return, the CHBTrace/G wrappers around `obj->vf(slot, 0xffff, R(str), 0)` as a real virtual call with a class of N dummy virtuals and a temporary `const R &` argument (this is what puts `add #-4,r15` before the object-returning call; the cast spelling gives it after), the 20/24-byte-element lower bound (`f78` with `mul.l`), the `remove(a, b)` shifting loop (`do while` with a pre-test `if`)), hand batches `H1-H11` (G/trace singletons, k-switch field accessors `if (k == 1) .. else if (k == 2) .. else if (k == 4)`, `self+496` wrappers, small forwarders).
- Parked (near-misses): `0861cb7c` (`mov r5,r1; add #8,r1` byte load before the call).
- Untried left in this range: about 750 functions, mostly 40-600 instruction bodies: `0862xxxx` class bodies on `self+0x1f0` (about 25 more), CHBTrace/G bodies calling `08078040`/`08077774`/`08084cfc` (about 130 at 0x8625-0x8641 and 0x8655-0x8678), event/query builders with a local 200-byte `086e6200` object, loops over `0865d038`/`0865c730`, the `0867cc24..0867ce94` k-switch members not done, and about 300 singletons above 100 instructions.
## Round mmi-fam4 (0x8680000-0x8700000 frame-pointer families, `fam4/`)

- Matched (generated by `tools/genfamily.py` templates `tools/famtpl/fam4_*.in`, plus `tools/genfam4all.py` and `tools/genfam4static.py` applying the older templates and static-init generators with `-fno-omit-frame-pointer`): empty and forwarder functions, list `operator[]` (element sizes 4, 8, `1<<n`), stream accessor stack-object families, CHBList destructors, assignment with `o != self`, ctor/dtor with vtables, `G` guard forms, delete-like `p=*self; if(p){g(p);h(p);}`. Outputs in `src/MMI3GApplication/fam4/`.
- Parked: a family whose only difference is an `extu.b` of an unused `unsigned char` parameter; the copy-ctor, ctor-with-capacity and equality list generators (hard-coded range); `genlistdtor2` (duplicate explicit instantiation).
- Several hundred candidates in the range were already defined elsewhere (`hb/tmpCallAll.cc`, `condCallAll.cc`, `hbAssertFwdInst.cc`, `traceOnlyAll.cc`, `hbListCopyInst2.cc` and others); `cobjects.txt` of an older build does not list them, so scan the sources before adding a family.
- Untried: the remaining 0x868-0x86f asm functions not covered by any cluster above (one-off shapes and clusters under 3 members).
## Round mmi-med34 (media 0x8770000-0x87a0000: iPod autoplay, player folder-path handlers)

- Matched (`mme/CPMediaPlayerPresCtrlFolder.cc`): `08791624` (`setPlaybackFolderPath` of a `C_095fb50c_0` subclass, same body as the DefaultImpl one without the DVD gate; the member struct is read as `position()`/`flagsRef()` helpers over `(char *)this + 0x77c`, no shared base pointer; a 64-bit store/load through `((long long *)((char *)this + 0x77c))[0]` gives the `@(0,rN)` form that `.m_id` does not) and `087918e8` (cached-folder handler: `getCachedFolder` member call at `this + 92`, then the DefaultImpl `case 0` body; the tail fields go through an inline accessor `T &tail() { return *(T *)((char *)this + 0x77c); }`, which shares one base inside the first block and recomputes `mov.w 0x77c,r1` in the else arm, where a `T *tail` local or an asm-opaque `this` did not).
- Read, not tried: `0878adf4` (64-bit id from an int via `subc`, 8-argument call).
- Left in asm and untried in this area: `08781634` (190-700 instructions).
## Round mmi-fam5 (0x8700000-0x8770000, `fam5/`)

- Method: asm tree from a base build, candidates = still-asm functions not parked, GEN_ONLY over the existing templates (`f40 f80 fam2_f/g/h/u fam3_a/r fam4_f/z3 g12`, `fam5_*.in`) and generators run with `GEN_ASM` pointing at a symlink farm of only the candidates. `famcluster.py` stars every address mentioned in any `.cc` (callee declarations in `leaf/calls*.cc`, `asmtree-syms` aliases): the starred ones are still asm and are candidates, so do not drop them.
- Matched (389, all `*.cc` in `fam5/`, one `split` line each in the cobjects): change-notifying setters (`gensetter2.py`, 76), stream list readers/writers (`genstreamlist.py`, 40), static initializer pairs/mixed (`fam2staticpair3.py`, `fam2staticmixed.py`, `genlocalstatic.py`, 52), `CHBList::reserve` with an element that has a sub-object destructor at `+N` (`tools/genlistreserve5.py`: element = `char m_p[N]` plus a sub struct with `~S()`; 8), `CHBList` copy constructors (`tools/genlistcopyctor.py`, 7), view constructors (`tools/genviewctor.py`: traces the asm symbolically and emits every store and call in asm order, delay slot first, incl. stack-spilled pointers; 28 of 36 traceable; the hand template `fam5_g/l/m.in` matched 14 of the same), array equality loop (`fam5_e.in`: `int r = a == b; if (!r) { int x = a != 0, y = b != 0; if (x & y) { if (n >= 0) { r = 1; if (n-- > 0) { do r &= -(c(a + n*S, b + n*S) != 0); while (n-- > 0 && r); } } } }`; the `-(x != 0)` gives `tst; subc; not; and`), call with a 64-bit zero stack argument (`fam5_f.in`: `g(K, c, d, e, 0LL, 0, 0)` gives the store order 0,8,12,4), `jsr @r0` callee declared `int` plus `-fno-optimize-sibling-calls` for message senders with an assign payload (`fam5_j.in`), trace + `debug(..., int, unsigned short)` (`fam5_c.in`), resets (`fam5_a.in`, `fam5_b.in` with a 12-slot dummy vtable).
- Parked: static initializers `08702f30 08704370 08705ae4 08706250 08706a08 08707962 087082b0 08712730 087199d8 0871b970 0871df40 0871e8b0 087211b4 08723e5c 0872539c 0872542a 08726b58` (fam2staticmixed `bad`).
- `fam4/*.cc` has no lines in the cobjects, so its functions are still asm in the build; adding the lines is the caller's decision (several hundred were already defined elsewhere).
- Untried left in 0x8700000-0x8770000: only the entries under "MOST devices, media clients and HMI clients".
## Round mmi-fam7 (0x8400000-0x8500000 singletons, `fam7/fam7_*.cc`)

- Matched (54): `fam7_a` (array-alloc ctors, vcalls with a `const int &` stack argument), `fam7_lstat` (guarded static descriptors via `genlocalstatic.py`), `fam7_c` (`if (!test(self + 388, 0)) { set(...); r = 1; }`; cast-and-vcall setters `int r = 0; char *v = (char *)r; o = cast(self, a, k, 6, &v)`, the `v = r` spelling shares the zero register), `fam7_d` (null-checked vcall plus tail calls on `a + 4`/`a + 12`), `fam7_e` (`Str s; s.p = vt; fmt(&s, lit, *a + 17); put; g; fin`), `fam7_f` (`switch`-less literal selects: `if (k != 0) { if (k == 1) .. } else ..`), `fam7_h` (`r = 0; if (a != 0) { if (a == 1) r = 2; } else r = 1`, struct-return copy with an asmtree-syms constructor, `int on() { return x != 0; }` for the negc pair, setter with assert), `fam7_i` (trace + `state != K` assert + flag store pair around a call; `!=` with the assert first is the arm order that matches), `fam7_j/k` (trace + getter chain; `jsr @r0` callees declared `int`; `CHBTrace` with no message), `fam7_l` (`!o || !self[3]` assert else two vcalls), `fam7_m` (`&o != this` assignment, `int r = a.eq(b); if (r) r = x == y; return r`, copy with `int` callee), `fam7_n` (`&&` chain of three compares with `r = 1`).
- Parked (near-misses, files not kept): `084591c0 08462868 0846fd1c 0847e314 084cee3c 0845c340 0845ec74 08465fa4` (local statics: the two string constants land in swapped `r3`/`r7`), `0840db50 0840df40 0840dff8 0840e0b0 0840e168 0840e4c8` (`int ok = 0; if (chk(..)) ok = 1; if (ok && ..)`: the firmware keeps `ok` in `r9` across a second test, every spelling folds it), `084e111c 084e5dac 084fe5b4` (destructors: `self` and the member-dtor pointer in swapped `r8`/`r9`), `08407470 084074ac 084074e8` (getters: `@(0,r2)` loads and a separate `mov r4,r1; add #64,r1`), `0840d4a4 0840d408` (zero in `r1` and base in `r2`, ours swapped).
- Read, not tried: the `0841a438-0841e9d4` view handlers (31 of 116/120 instructions: 16-case state switch, 260-byte local, trace), `084eb2d0` class loops.
- Untried left: about 290 functions of 2-60 instructions plus about 370 larger ones in this range: about 60 trace/event handlers of 55-90 instructions (`0840e220`, `0840dc74`..), event wrappers with `p + 56`/`p + 120`, and the `084e`-`084f` ctor/dtor variants.
## Round mmi-fam8 (0x8500000-0x8700000 singletons, `fam8/`)

- Matched (about 155; `fam8_l-t.cc` are more trace wrappers, singleton getters and twin pairs): all of the older `tools/famtpl` templates re-run with `GEN_ONLY` on the still-asm list gave 19 twins (`fam8_fam*.cc`, `fam8_stub.cc` void `g();` stubs with `-fno-optimize-sibling-calls`), the rest by hand in `fam8_a-k.cc`: trace wrappers (`CHBTrace t; t.info(s, *a + 17); g(self + K, ...)`), `vptr` store constructors (`s[i] = (int)vt + n` then `g(s)`), `new T` factories, small getters, `R(self + K)` struct returns with a `mov.w` offset, and the CHBString bodies. Shapes that paid off: a `CHBString(lit)` temporary inside the argument list of the final call reserves the outgoing stack area before the ctor call (`g(self, o, CHBString(s), k, -1)`); `R44k(...CHBString(s), CHBString(s)...).get()->v3()` keeps the strings and `R` alive to the end of one full expression (dtors R, b, a); `Rq r((CHBString(lit)))` (extra parentheses against the vexing parse) destroys the temporary right after `Rq`; `char *o = self + K;` or `*(char **)(self + 4) + 20` written before the `CHBString` local reproduces the firmware hoisting (also `char *vt = *(char **)o;` before it for a vcall); a scope block around the string puts later stores after its dtor; `jsr @r0` means the callee is declared `int`; string getters with up to 11 cases are an if-chain `if (k == n) return CHBString(lit);` ending in `CHBString t; t.format(fmt, k); return t;` (a `switch` gives a jump table), the 4-case one with `braf` is a real `switch`.
- Read, not tried: `085ca5ec 0856009c 08560168` (CHBString bodies), `0863a1b0 0863b440`.

- Read, not tried: `085ca5ec` (CHBString bodies), `0863a1b0 0863b440`.

- Read, not tried: `085ca5ec 085caf7c 085cd394 085ce958 085cebc4 085e38b4 085c0d20` (CHBString bodies), `0863a1b0 0863b440`.
- Untried left: about 3430 functions of 0x850-0x870 (1020 under 50 instructions, mostly fragments that start mid-function with `jmp @r` or an uninitialised `r1`/`r2`; 1150 of 50-99; 1300 above), 326 of them call `08078040` (CHBString).
## Round mmi-med35 (iPod autoplay, fresh media list, eng, ext-media, USB hand matching)

- Matched: `0878adf4` (`mme/CPIPodCtrlFolder.cc`: switch with the case-2 and default blocks after the status-error block needs `if (status == 3) { switch } else { error }`; `CPFolderPath::last()` twice, `const unsigned long long &` params bound to temps), `0879c25c` (`media/CMed33B.cc`: event switch, cases in firmware block order 0x80000001, 0xc0000000, 0xc0000003, 0xc0000002, 0xc0000001; offsets above 60 pinned with `register int k __asm__("r0")` declared after `char *o = m_20;` so the pointer loads first; `add #120,r1` needs `__asm__("" : "+r"(q))` on `o8 + 120`; nested ifs instead of `&&`).
- Left in asm and untried: `08781634`, ext-media `085d67e0 085da7e8 085d939c 085d9f44 085d6c80 085d9a80 085dad1c 085d7e40 085dcd64`.

## Round mmi-fam6 (0x87a0000-0x8a00000, `fam6/`, `tools/famtpl/fam6_*.in`)

- Matched: families via the existing templates and new `fam6_*` templates (trace listeners, dtor-like release functions, lock-guarded singletons, stack objects with msyms ctors, vptr read before stores), plus hand batches `fam6_m295a..e.cc` in the 0x089f7000-0x08a00000 module.
- That module is GCC 2.95: `-gcc=2.95 -O1 -fno-function-cse -fno-delayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb`. The tiny functions from about 0x089f8340 match GCC 3.4 with `-fno-omit-frame-pointer -fno-delayed-branch`.
- Parked (families, templates kept in no tree): a copy of 11 members of one release shape differing in register order, 6 members with register-order differences after the vcall, 4 + 4 members of two further shapes.
- Untried: about 120 functions of 46 or more instructions in 0x089f7000-0x08a00000 (GCC 2.95 hand batches), one-off shapes elsewhere in 0x087a-0x089f.

## Round mmi-fam9 (0x8400000-0x8500000, `fam9/`)

- Method: asm tree from a base build on devbox; its `asm/seg0` still lists functions that `bt/`, `fam1/H*.cc` and other sources define (several regions are kept), so a candidate is only free after a definition scan that handles header-declared labels, `Class::member` bodies and one-line bodies (`int f(..) { ... }`); the link reports the rest (`multiple definition`). Asm files starting 4 bytes late are static-init leftovers of the function at address - 4.
- Matched (about 270): 54 event+creator static initializers (`fam2staticpair3.py` over the `0x0000ffff` pool family), `fam2staticmixed`/`genstaticmulti2` leftovers (17), `tools/genstaticcalls.py` (init/fini parts of plain guarded calls with literal arguments, 2), indexed flag setters (`084eb254` x7: `i * (unsigned char)self[0x1a9] + k`, the vcall argument stays `i + 1`), event builders `e = mk(self, K); stores; post(self, e)` (`tools/genevt9.py`, `genevt9s.py`: symbolic trace of the asm; a `const char &cr = c;` binding gives the stack store of a by-value byte argument; `char *q = e + 56` keeps the shared base; two adjacent word copies are one `long long` copy; `tools/genevt9p.py`: counter bump + `0x08094130` prefix, `int *q = (int *)(e + 56); q[8] = *b; q[6] = *c`), the `0809e120` reset family (4), `0809cfb4` destructor pairs (6: `register int k __asm__("r0") = 0x8c` after the first vptr store gives the `@(r0,rN)` store; the non-deleting variants need `-fno-optimize-sibling-calls`), type-lookup vcall wrappers (`get(a, b, K)` then `(*(vptr + 64 + n))(o)`; with a 20-byte stack object `tinit/tfini`, else-branch result in a second variable), `08c57c08` conditional flag setters with constant argument 1-3, stream list readers (`genstreamlist.py`, 41), and generator re-runs on the untried list (`genfactaddr` 11, `gensphsetter2` 45, `gensphsetterobj` 36, `genctorconst` 4, `gencopyfields` 2, `genproxyctor` 2, `genlocalstatic` 2). `tools/gentelcall0.py`, `genwrap9.py`, `genwrap9b.py` match the `CSGTelDev*Api` requests and `trace + call(self + 0x1d4, ..)` wrappers but every one of those functions is already defined in `bt/CSGTelDevPhone*.cc`.
- Not tried: the `0841a438-0841e9d4` view handlers, the event builders with stack arguments or `080641d0` copies (about 25 of `084ceca0`), CHBList copy constructors without a constructor loop (`0842a460 0844bac8 0846d814 084ab90c`, 18), the 15-member `0844da24`/`0844da88` stream readers with 4-byte elements (genstreamlist does not match them).
- Untried left in this range: about 1100 functions of 0x840-0x850 (59 under 31 instructions, 324 of 31-60, 367 of 61-120, 352 above 120).
## Round mmi-fam10 (0x8500000-0x8600000, `fam10/`)

- Matched (about 75): `fam10_a` equality forwarders, zero/vtable constructors, assign operators (`&o != this` or `this != &o`, P2 pair copy), copy constructor; `fam10_b` list getters (generated, K=56 ones use `int r = 0`), derived assign; `fam10_c` guarded static descriptors (guard store position found by `tools/genfam10guardpos.py`, generated by `tools/genfam10static.py`); `fam10_d` assert (`FUN_08084cfc`) and errno (`FUN_0804acc0`) forwarders; `fam10_nosib` (`-fno-optimize-sibling-calls`); `fam10_e` CHBTrace wrappers (`isEnabled(64)` then `debug`, `info(s, *a + 17)`, vcalls via `*(char **)(self + K) + n`). Shapes: callee `int` for `jsr @r0`; `char *vt = *(char **)self + 124;` before `int v = 1;`; `char *p = X + 116;` two-stage against displacement folding; `if (!p) warning else vcall` arm order; an int load passed to an `unsigned char` parameter.
- Untried left: about 1800 functions, mostly 40-600-instruction class bodies, CHBString/CHBTrace bodies, sorted-list members and FSM actions across 0x850-0x860.
## Round mmi-fam11 (0x8600000-0x8680000, `fam11/`, `tools/fam11*.py`, `tools/famtpl/fam11_*.in`)

- Matched: about 146 functions: CHBList destructors and `remove(int,int)` families, static initializers with many trace infos (including the CHBString statics `0862c988 08673508`), trace + G wrappers, copy ctors, assigns, getters, string format helpers, vcall stubs.
- Parked: template `fam11_d.in`.
- Untried: `0861e2e4 0861e374 0861e404` and singletons.
## Round mmi-fam13 (0x8700000-0x8770000, `fam13/`)

- Method: asm tree from the stale main-checkout build filtered by `tools/famdefs.py <seg0> 8700000 8770000` (candidates = asm addresses with no registered definition, no `address-4` static-init definition and no parked mention; the plain `famcluster.py` over-excludes), every template in `tools/famtpl` re-run with `GEN_ASM` = a farm of the candidates plus the template family heads, then hand batches `fam13_h*.cc`. The stale tree still lists functions that `hb/assignSwapAll.cc` and similar already define under other spellings (20 copy assigns `if (self != o) { T t; ctor(&t, o); assign(self, &t); dtor(&t); } return self;` linked twice and were dropped): grep `FUN_x` in `hb/` before trusting a candidate.
- Matched (107): `f30` (24 assert forwarders), `fam2_a` and `fam2_v` (5), new templates `fam13_b` (11 view constructors; the sub-object pointer `register void (*sp)(char *) __asm__("r8") = s; __asm__("" : "+r"(sp));` fixes the r8/r9 order), `fam13_c` (4 factories, `mov.w` size), `fam13_f` (4 `r = 0; if (t(self + A)) { p = self + B; if (!c(p, k)) { s(p, k); r = 1; } } return r;`), `fam13_g` (3 trace + `x > y ? x - y : 0` + vcall at `self + 0x16c`); hand: byte-buffer methods (`*a > *b ? -1 : *a < *b` comparators for u8/u16/u64 with a dummy first parameter, `put16`, `append`, `get16`), `if (s != d) { ...; sub(d + 4, s + 4); } return d;` copy assigns (`int *` with `*s++` for the post-increment form), equality `int r = 1; if (a != b) { r = a->h == b->h; if (r) r = a->i == b->i; }`, message senders `m = mk(self, N); q = m + 56; q[..] = ..; send(self, m)` (`fam13_h13/h14`, the non-tail ones need `-fno-optimize-sibling-calls`; an 8-byte payload is a struct copy), `jsr @r0` callee declared `int`, forwarders.
- Parked (near-misses, not in cobjects): vptr-pair destructors `087592b8 0875946c 0875a400` and their deleting twins `087592f4 087594a8 0875a43c`, `0875964c 0875969c 0875f844` (the second store is `mov.w k,r0; mov.l r1,@(r0,r4)` with k hoisted above the first store: a pinned `register int k __asm__("r0")`, struct casts and store swaps all schedule the `mov.w` later), `08741520` (deleting destructor: the two sub-calls load their address before the vptr), guarded constant tables `08705ae8 08706a0c 08712734 08732160 0871df44 087211b8 087082b4` (match but the guard pointer is `r4` in the firmware and `r2` in ours; pinning r4 changes the delay slot), the 14-member `08768a7c` family (already parked as the `08705c38` shape), `08705250` (vptr-pair destructor with three bases, not tried).
- Third lifter pass (`leaf/ns3/`): GCC 3.3/3.4 `-O2`, `-fno-rerun-cse-after-loop` and 3.3 `-fno-strict-aliasing` straight lifts match nothing new; the 63 new matches are no-delay and the `liftstraight.py` pad-tolerant compare (a function ending in a 2-byte-aligned literal pool). Goto lifts of the same families ran to the 3.3/3.4 `-O2` miss lists only. Near misses (store order swapped: `0807d9d4`, `08e7f11c`; `08d340b0` wants `@(0,rN)`) not matched by any flag set tried.


- Hand-matched leaf near misses (`leaf/hand/`, 931 functions): the lifters spell memory as `*(int *)(a + K)`; the same body with a struct pointer (`struct { char p[K]; int fK; } *a`, globals as `extern S g __asm__("d_...")`) fixes register and schedule differences of one to three halfwords. A trailing literal pad of four zero bytes after a short leaf is only alignment (`same()` ignored it for one halfword). `asm volatile("" :: "r"(x))` after a call keeps a parameter live in its callee-saved register (`FUN_08062c44`: `B(a,b,c,d); a->f16 = b; asm(..a..)` swaps the r8/r9 copies). Left: about 440 candidates within three halfwords, mostly `mov.l @r4,r0` against `r1` call-address choices (`int` against `void` callee), `r14` push order before a first load, and `mov #0` constant hoisting in zero-store runs.


## Audio parked and skipped retries (`audio/valueCtorsNosib.cc`, `fsmClearIdle.cc`, `hb/staticTabInfo.cc`)

- `091bb818` (`valueCtorsNosib.cc`): a derived constructor `CValueRecordRead(CValueStream &s) { s.read(*this); }`.
  The base constructor `091ba4f0` takes only `this`; passing it `b` was what swapped r8/r9.
- `090b9940 091181e8`: `0804d180` is the `__movstrSI12_i4` import, so the "member constructor" at +20 is a 12-byte
  struct member copied in the init list after the base constructor `08075b40()`.
- `091a1420`: member with a constructor at +8, a `CValueBase` member (vptr only, inline empty constructor) at +76
  and `init(b, this)` in the body.
- `08362c50` (`fsmClearIdle.cc`): the owner has two instances of one class, at 0x84 and 0x7f4 (the `sub7f4` of
  `08362ce8`); `m_7f4.set(0)` on the member at +0xa4 and by-value getters for +0x94/+0x98 give the `0x870`/`@(40)` and
  `0x100`/`@(24)`/`@(28)` pairs.
- `09079524` (`valueArrayDtor.cc`) is the destructor of a class with an array member of 15 20-byte elements,
  `0836a484` (`ampTargetCreate.cc`) `new CAmpTarget(t)` with a `throw()` `operator new`, `091ba128`
  (`valueInitRead.cc`) two calls with the second as a sibcall.
- Lazy tables (`hb/staticTabInfo.cc`, 123 over the whole binary, `091b8f60 083911ec 091a8614` among them):
  `staticTabAV15.cc`'s shape unchanged, whatever order the stores come out in (the early flag store in `091b8f60`
  is only the shared constant 1). `tools/genstatictab.py` now reads the stores from the firmware and takes every
  function left in asm (it used to want one instruction order and skipped addresses named anywhere in `src/`,
  which callers' declarations do). Variants it writes: a pointer variable that is only read (`tab.p = ptrP`, set by
  another table's function), a nonzero last word and constants loaded with `mov.w` or `add`.

## Round mmi-audlo (audio and SPHSound 0x8365000-0x8387758)

- Matched: `CAmpLCCtor.cc` (16 branch-free amplifier widget constructors lifted by `tools/genctorexpr.py <seg0> <out.cc>
  addr...`, which bails on constructors that read `this` fields, branch, build a temporary functor or store bytes),
  sound setting tables, `AudioManager` destructor and helpers, mixer slots, wrapper requests and channel sinks.
- `08374940` (`CAmpLCCtorHand.cc`): the `self + 20` store lands after `24` only with the 16-28 header words
  as struct members and the `0xe8`/byte stores raw.

## Round mmi-audlo2 (the parked audlo functions)

- Matched (20): `08384dd8 0838553a 08384e78 0838614e` (`CAudioChannelSink.cc`), `08377508`, `083783dc`, `08379adc`,
  `0837cf24 0837da6c 0837e258` (`AudioManagerHelpers.cc`), `08381d78 08381e10 08381ea0`
  (`CAudioSourceSinkMapping.cc`), `08383a4c`, `083700dc` (`CAmpLCConstruct.cc`), `0837078c 08371b1c 08372a68
  083734c0 08373ca0` (`CAmpLCCtorHand.cc`).
- `083734c4 08373ca4` were no entries into a constructor: the function starts four bytes earlier, with `mov.w
  off,r1; mov #0,r5` scheduled above the first push and swallowed by the pool before it. `layout/*.bodies` now has
  them as `FUN_083734c0`/`FUN_08373ca0` (`ampSet(self + 0x184, 0); return 1;`). A function whose first instruction
  after the push reads a register nobody set is the sign.
- `0837da6c` (singleton with a guarded static): its `__tcf_0` came out of `leaf/calls.cc`, since the unit emits it.
- The shapes are in `C-BYTE-MATCH.md` (HMI C++ classes): `T *const self`, `.bp` predictions, nested `if`s around
  calls with `const int &` temporaries, zero registers per store width, members against raw casts in sched2.

## Round mmi-audlo2 (audio 0x8378000-0x838a000)

- Matched: `audio/CAudioVectorOps.cc` (`CAudioVector` status handlers, vector add/delete, `RequestFadeIn`,
  `RequestSource`), `audio/CAudioMixerEvents.cc` (mixer reset, `runMixer` and its steps, results, channel events,
  transition dump), `audio/CAudioTableSinks.cc`, `audio/CGResourcePrioManagerLC.cc` (RPM list and timers) and
  `audio/proxyFactoryAudio.cc`.
- `tools/genproxyfactory.py <asm/seg0> <out.cc> get:create[:typed]...` writes the proxy get/create factory pairs
  (assert, type lookup, registry find, `new` + construct + register); see the audio presentation-control round for
  the other variants.
- `CAudioMixer` (0x1fc bytes): twelve 36-byte channel entries, then the sound mode, transition bytes at 0x1c0-0x1cd,
  `int` state at 0x1c4/0x1d4/0x1d8, fade-in connection 0x1dc, APS volume `short` 0x1e4, then the table (0x1e8),
  `CAudioVector` (0x1f0), channels (0x1f4), `CAmpLC` (0x1f8) and settings (0x1fc).
- The functions parked here are in C (shapes in `C-BYTE-MATCH.md`, HMI C++ classes):
  - `08387ac0` (`checkTimers`): one slot per trace since `CHBTrace::m_info` is `const`; the plain if/else matches.
  - `083889ac` (`handle`): the base's virtual takes the event type, and the definition has it `RpmEvent *const e`.
    A `const` local cast from a `void *` parameter is not unchanging, the parameter itself is.
  - `083886ec` (`jobStateStatus`): case bodies in the order 0, 1, 2, 5, 3, 4, 6, 7, default; the listener has a
    slot per job state (granted +8, suspended +12, released +16, blocked +28) besides `requestFailed` (+24).
  - `0837f98c 0837fb64` (`RegisterSink`/`RegisterSource`): a `bool valid` set in each good case, the stores and
    `connect` under `if (valid)`, `refuse(conn, 32, 2)` in its `else`. `CAudioSourceList::refuse` is `void`.
  - `0837a328` (`runMixerStepSoundMode`): a block-local `int found` set by the nested tests and tested in the loop
    body (`if (found) { ret = verifySoundMode(m_entries[i].m_12); break; }`).
  - `0837ddcc` (`CAudioTable::sameTransition`): `unsigned i = a;` ahead of the two range tests, and the three
    compares as `if (x && y && z) r = 1; else r = 0;` under them; the getters return `int`.

## Round mmi-fading

- Matched: `audio/CAudioMixerFading.cc` (`runMixerStepFading`): `isRunning` declared pure, block-local
  `bool` flags for the stereo wait and the conflict/running tests, nested `if`s where a `const int &` temporary
  would turn an `&&` into a flag, one `i` for the first two loops and one `j` for the two fade loops.

## Round mmi-audlo3 (mixer steps, transition handler, `CAudioChannel`)

- Matched: `audio/CAudioMixerSteps.cc` (`runMixerStepActivate`, `runMixerStepConflict`), `audio/CAudioMixerCtor.cc`,
  `audio/CAudioTransitionHandlerOps.cc` (source action, new transition, trigger), `audio/CAudioChannelRequest.cc`,
  `CAudioChannelFifo.cc` (sound FIFO), `CAudioChannelsCtor.cc` (`CAudioChannelContext` constructor and destructors),
  `ACSinkSelect.cc`, `CAudioChannelContext.cc` (`InitChannels`, get/set channel, `isBusy`),
  `CAudioChannelStore.cc`, the `CAmpLC` settings, init and status handlers (`CAmpLCAudioSettings.cc`,
  `CAmpLCDoSettings.cc`, `CAmpLCInit.cc`, `CAmpLCStatus.cc`, `sendAmplifierType` in `CAmpLCTrigger.cc`) and
  `rpmCheckNode` in `CGResourcePrioManagerLC.cc`, `CListenerRegistry.cc`, `CGAudioManagementDevCtrlMisc.cc`,
  `CSGAudioManagementMapping.cc`, `CAudioManagerRegisterLog.cc`, `CNamedRegistration.cc` (replaces its `leaf/`
  destructor), `CSGAudioManagementCtor.cc` (constructor, destructors, `UnregisterClientInterface`),
  `CEntSourceList.cc` (the cluster list's `remove`), `CAudioErrorText.cc`, `AudioManagerEntSource.cc`,
  `responseError` in `CSGAudioManagement.cc` and six handlers in `CAudioMixerReqAV9.cc`.
- The functions parked here are in C (shapes in `C-BYTE-MATCH.md`, HMI C++ classes):
  - `08379b4c` (`calculateTargetVolume`): one `unsigned volume` at function scope for the NAV and the APS block,
    `active = entry == 1` under each `needsUpdate`, and `((m_step == 1) | (m_step == 3)) != 0`.
  - `08386c94 08386f28 083870a8` (`setConnection`, `setSourceDelayed`, `setSourceActive`): an `int found` with
    `break`, no `return` inside the loops; the free-sink loop reads the list through a reference local, and
    `setSourceActive` tests `found != 1` after its first loop.
  - `08385880` (`setSoundSettings`, `audio/CAudioChannels.cc`): the items are indexed by the channel,
    not the source; `state()` (`08385710`) is defined ahead of it in the same file and called per comparison.
  - `0838318c` (`sendMixerStart`): the count, then `i = 0`, then the byte locals; `while (i < n) { i++; ...`.
  - `08389830` (`CAudioListener::invoke`): the member-pointer call written out by hand on `{fn, adj}`.
  - `0838c234` (`sendCurrentEntertainmentSources`): the entry filled in the order src, sink, state, cluster.

## Round mmi-audhi (audio/SA/SPH upper half 0x9058a94-0x91d0000, `sa/`)

- Generators: `tools/genctormembers.py` (default constructors: member `T()` calls in offset order, an optional
  `B(name, k)` base with its own vtable, `CValueBase` vptr members, constant/argument stores, a final
  `reg(arg, this)`; one type per member constructor address so repeated calls share the pool word),
  `tools/gencopymembers.py` (member-wise copy constructors in the init list) and `tools/genctorassign.py` (copy
  constructors that default-construct and assign in the body), `tools/genmsgq.py` (message senders
  `m = create(self, kind); char *q = m + 56; stores; post(self, m)`, tries store orders, `const` stack parameters,
  data-struct fields through `m->d` or a late `D &d = m->d`, and `self` in a register local; `sa/msgFieldsNosib.cc`).
- Message payloads: `char *q = m + 56; *(int *)(q + 64) = v;` gives the firmware's `@(0,rN)` store (an offset that is
  a multiple of 64 is legitimized as `(plus sum 0)`) and also fixes some `self`/parameter register orders. Stack
  parameters are `const int pN` in the definition only, so their load schedules early; stores follow parameter order.
- Copy shapes: two words loaded before either store are one 8-byte member, `struct { int a, b; }` or `long long`
  (they schedule differently, try both); `0804d180` is `__movstrSI12_i4` (a 12-byte POD member) and `08049910`
  `memcpy` (`char[n]` member assigned with its implicit `operator=`); a member at 64 next to one at 80 gives
  `add #64` into a callee-saved register and `@(0,rN)`. List readers/writers (`sa/listIo.cc`): `int n = m_0;
  io2(io1(s, &n), &m_12); for (i < m_0) io2(s, m_8 + i * E);`, readers `int n = 0;` with `reserve(n)` before the
  loop and `m_0 = n` after it.
- `audio/respAV35*.cc` were committed without their `split` lines; they are registered now.
- Message senders (`sa/msgFieldsNosib.cc`, `msgStackNosib.cc`, `msgRequestNosib.cc`, `msgFactory.cc`):
  - The callee-saved registers follow local-alloc's priority, references over lifetime in insns: `self` (three
    references) ties with a parameter stored right after `create` and wins the tie as the older quantity. Each
    insn between two stores at allocation time moves that order, and so does every access path.
  - The message is a struct with its data struct at +56, and the stores are field accesses: `m->d.f0 = p1;
    m->d.f4 = p2; D &d = m->d; d.f8 = p3;` gives `@(56,r0)`, `@(60,r0)` and `@(8,r1)`. Field references of one
    struct type are known not to overlap, so sched2 moves the `m->d` stores behind the `d.` one
    (`-fno-strict-aliasing` only keeps `*(int *)` stores in order). Fields at +56/+60 written through `m` with the
    rest through a late `D &d` puts `self` between the parameters (`09191090`); `D &d` declared first, then an
    `m->d.f0` store, keeps `d` in a callee-saved register next to them (`090721b4`, `091c4920`).
  - Two stack words loaded before either store are one `long long` parameter and field (`0918d768`, `091911b4`).
    A stack pointer parameter loaded ahead of an earlier store is `const int *const p`: the load of an unchanging
    slot does not wait for the stores.
  - `char`/`short` register parameters with a frame slot go through `const T &` member setters of the data
    struct (`m->d.set8(p)`). A parameter reloaded from its slot after `create` is plain, one kept in a callee-saved
    register with its slot store still there is `const` (the slot is unchanging, so the read is forwarded from
    the register); `const` on the first one also orders the two entry stores (`0916a698`, `0917e47c`).
    `unsigned short`/`unsigned char` stack parameters are extended and written back to their slot at entry
    (`0916a574`).
  - Request senders (`proxyTrack(self, flags, ++self->m_16, a)`, `m->m_52 = self->m_16`, `return self->m_16`)
    take the same data-struct shape; a field past +316 of the data gives the `mov.w`/`add r0` base (`09125b44`).
  - Six senders of two or three register parameters with every field at +64 or above keep `self` in a
    `register void *s __asm__("rN") = self;` local (`09185604 09185764 091858d0 09185918 09185b14 0918d818`): the
    firmware has `self` after the first two parameters, which needs one more insn after the second store at
    allocation time than any field, cast or setter shape gave.
  - `091cfcfc` is the message factory `new M(address(), kind)`; the sender behind it at 0x91cfd4c had no entry in
    the bodies file (its range was listed under 0x8879bdc).
- `0913d568` (`sa/stubSendWord.cc`): the DSI stub sender template with `D &d = msg->d; d.f64 = p0;`.
- `sa/assignMembers.cc`: member-wise `operator=` returning `*this`. `09186db4`: the 8-byte members are `long long`;
  as two-`int` structs `this` and `o` swap registers and the high-word stores move. `0907cba8`: `if (&o != this)`
  (operand order of the `cmp/eq`), a base `operator=` call, and two-`char` members whose inline `operator=` has
  the same self test.
- `0905d9a8` (`sa/ctorBlockMember.cc`): a base constructor call, then the 12-byte member in the init list
  (`__movstrSI12_i4` through r3, the vptr store in its delay slot).
- `0905d484` (`sa/handler1000.cc`): `short code = *(short *)(p + 22); __asm__ volatile("" : : "r"(p)); if (code ==
  1000)` copies `p` in the `bt.s` delay slot instead of adding in place.
- Parked:
  - Left for the stub-handler round: about 70 `08093a20` dispatchers, 50 `080604ec` request handlers and 70
    `0806ee48`/`0806ed8c` notification setters (`09068f0c 09180f90 0913b57c`).

## Hand2

- Matched (about 480, `leaf/hand2/h2_a`..`h2_x`): clusters of near-miss functions from the high range grouped by normalized lift text, one hand-written C template per cluster, bulk-checked.
- Parked: families whose only difference is `bt` against `bt.s` delay-slot filling (reorg liveness at the branch target); the 70-halfword `FUN_09213614`/`FUN_090001a0` family (two-arg `FUN_0809e120` and three-arg `FUN_0809b69c` calls through r8/r9 with frame pointer) was not written.
- Overlap: functions may also be defined by the ns3 and hand branches; drop duplicates at merge.

## GCF API clients (`gcf/`, `bt/CSGTelephonyDevice*.cc`)

- The PSS clients (`CSGTelDev*Api`, `CSGBluetoothApi`) derive from `CGcfApiBase` (0x8f71b3c-0x8f73b94, vtable
  0x9931fcc) and share one `CGScpApi` (0x8f70834-0x8f70d9c) per container; `CSGTelephonyDevice` (0x849dde4-0x849e300)
  holds the SCP connection to `/dev/scp_pss` and the seven TelDev clients, created by the `TelDeviceThread` factories
  0x804f534/0x804f5a8. `CGcfMessage` (0x8f71128-0x8f71b20) wraps a `GCFStruct` for every `HandleEvnt_*`/`Call_*`.
  `CGScpApi` is GCC 3.3 for its two pointer-to-member loops (`gcf/CGScpApiDispatch.cc`) and 3.4 otherwise: 3.4 folds
  the member pointer's virtual bit test into `xor #1; and #1` where the firmware has `and #1; tst; bt.s`.
- Shapes: `int a = p == 0; int b = q == 0; if (a | b) goto bad; if (r == 0) { bad: return 0; }` gives `movt/movt/or/tst`
  with the third test after it; `int failed = !f() || !g(tmp) || !h(); if (failed)` keeps an `int` flag where the `||`
  inside the `if` makes a `bool` with `extu.b`. A temporary in an `if` condition holds its stack slot through the whole
  statement (`if ((failed = CHBString(x) == m_name || ...)) ... else switch`); as a separate statement it is freed and
  the next block-local is carved from it. `((n + 1) << 1) + strlen(s)` keeps the add before the shift (`* 2` folds into
  `n * 2 + 2`). Two `new`s through one address register are the global `operator new` with `-fcheck-new`, not class
  `operator new`s. Raw `.rodata` words with no label (member-pointer constants 0x9932078, 0x9931fc8) can be named
  `d_...`: linkasm labels what the C objects need.
- `executeCall` (0x8f735c8): its `default` arm is `trace.error(gcfInvalidState, m_state)` (the format ends in
  `"%d"`). The varargs argument is the `switch` value still in r6 from the range test, so the arm loads nothing and
  the only trace of it is the casesi index register.
- `CSGTelephonyDevice` (`bt/CSGTelephonyDevice.h` under `#pragma interface`, so defining the destructor emits no
  vtable): the constructor's name getter goes through an inline `const char *const &` wrapper, and D1/D0 index the
  reader-thread table through an `int` copy of its address.
- The handler and pending-call maps are `CHBSortedList` instances (`gcf/CGcfMaps.cc`, the template of
  `bt/CBTSortedList.cc`). Untried: their list destructors, element assigns and `remove` (`08f71edc 08f71f74 08f72b20
  08f7312c`).
- `Ctemicscpapi` (`gcf/Ctemicscpapi.cc`, 0x89eab48-0x89ec7dc, vtable 0x9726ab4) is the SAC transport under `CGScpApi`:
  a `CtemicscpEventHandler` base (0x89eec20, 16 bytes, slot 2 `processEvent`), listener and pending-call lists of
  8-byte `hbMalloc` nodes (0x807e348/0x807e3c4), two 32-byte semaphores (0x8084800, `lock(-1)`/`unlock`), the GCF
  parser handle at +100 and the `CtemicsacProxy` (0x89ee450) at +116. GCC 3.4 like `CGScpApi`, with
  `-fno-omit-frame-pointer -fcheck-new`. Its `CtemicscpapiListener` slots take the API (`connected(Ctemicscpapi *)`)
  and `mapGCFMessageToApi` gets the listener and the pending call's callback, so `CGScpApi`'s overrides carry them.
  Shapes: `while ((a != 0 && b != 0) != 0)` and `while ((!found && node != 0) != 0 && m_stack != 0)` for the
  `negc`/`movt` loop tests that end in `tst r1,r2` or `and; tst` without `extu.b`; `strlen` through a non-builtin
  alias (the firmware reloads `m_name` after each call).
- `executeSACReading` (0x89ebccc): the three `ctrl*` virtuals (slots 8-10) all take `(msg, gcf)`. `ctrlRegister`
  and `ctrlUnregister` are empty, so their third argument shows only as the `gcf` load for `gcf->ctrl` sitting in
  r6, with no `mov` before the two calls; `ctrlReset` comes after other calls and loads it again. The `ctrl` chain
  is an `if` chain on 10, 11, 12, 16, 8 and the three listener loops share one function-level `node`.
- `processEvent` (0x89ec008): function-level `int ret = 0; int opening = 2;`, with the `executeSACReading` result in
  its own block-local `int`. The open arm is `if (state != opening) m_state = opening; else if (ret != 0) m_state =
  state;` and the reset arm tests `state != 2`. The proxy's +128, +132 and +136 fields are read through `const int
  &`/`const CHBString &` accessors (`mov.w #128,r0; mov.l @(r0,rN)`). The proxy keeps the SAC answer `CHBString` at
  +100, its code at +104, the open state at +112, the retry count at +124, the unsent-command flag at +128, the
  command at +132 and its resend flag at +136.

## Track info for the A2DP path (`mme/CPMMEDirectedSyncCtrl.cc`, `mme/CPMMEPlayerFolderCtrlActive.cc`)

- `CPMMEDirectedSyncDetailTr` derives from the DMS transaction base at 0x879371c (`CDmsTransaction(int)`, query
  handle at +16); its constructor (0x87939a8) and row handler (vtable slot 5, 0x87cd438: 15 columns into
  `CPMediaTrackInfoCopy`, title fixed up by 0x87971cc, `finished(1)` at slot 21 when the row is the requested entry)
  are in C. `ResultSet::row` returns a 4-byte struct in memory.
- The folder controller's `setActive` (0x87c0a64) registers its listeners and takes the `"mme"` DMS facade at +0x408.
- `CPSoundSettingsHandler` (`audio/CPSoundSettingsHandler.cc`, 0x87ef338-0x87f14d8) is a member of
  `CAudioManagementPresCtrl` at +0x41c, built by its constructor 0x87ea64c with the full object as `m_owner` (+60);
  the owner's `CSPHSoundStub` base sits at +0xe0. Bases: the audio-management client (0x8391a80, its message handler
  is 0x87efe88), the sound-settings client (0x83967d0, dispatcher 0x87f0f9c) and the persistence client (0x871a370,
  0x87f11f4); members at +48/+52/+56 are the three brokers, then `m_owner` and `m_state`.
- The persistence handler (0x87f11f4) has its three cases as inline members, each with its own `CHBTrace`; the
  setters get literals (`setHandDrive(2)`, `setAmpParam(12, ...)`) and the variant is `(data.at(1) << 8 & 0xff00) |
  (unsigned char)data.at(2)`. Its frame has one slot per trace because `CHBTrace::m_info` is a `const` member
  (`hb/CHBTrace.h`).


## Round mmi-audpres (proxy factories, audio presentation control 0x87e4000-0x87f4000, `mme/`)

- Proxy factories: `tools/genproxyfactory.py` matches every get/create pair (`tuner/proxyFactoryTuner.cc`,
  `car/proxyFactoryCar.cc`, `irc/proxyFactoryRemote.cc`, `bt/proxyFactoryTel.cc`, `eng/proxyFactoryLogDev.cc`,
  `hb/proxyFactoryMost.cc`, `mme/proxyFactoryMme.cc`, `usb/proxyFactoryUsb.cc`). Variants: a third function
  `get:create:typed` (or `get:-:typed`) is the create that takes the type as its first parameter (`pfUseD(t)`, no
  type lookup); `=addr:create` declares a get that is already C; a type id loaded as a `mov.w` constant (the MOST
  dispatcher) replaces the `getB()` call; sizes come from `mov #N` or a pool word.
- Matched in the presentation-control range: the AM console callbacks and timer dispatchers
  (`mme/CAudioManagementPresCtrlCallbacks.cc`), event handlers and requests (`CAudioManagementPresCtrlEvents.cc`,
  `CAudioManagementPresCtrlExport.cc`), `CPAMEngineering`'s constructor, `CPMutePinWorker`'s destructors, the
  microphone handler's list helpers, mode switch, connect and deleting destructor (`CMicrophoneHandler.cc`), `UserDataFile`'s map
  accessors, destructor and constructor (`UserDataFile*.cc`) and `CAMUserDataExport`'s small members.
- Matched in the second pass: the cluster-connection methods and same-amp/same-MU table helpers
  (`CPClusterConnection.cc`), the BTHS event, BTHS switch,
  stop-audio-done and mic-mode switch of the microphone handler, `UserDataFile` readLine/hash/setUserData/load/store
  (`UserDataFileIO.cc`), `CAMUserDataExport` export/import (`CAMUserDataExportIO.cc`) and its constructor, both
  destructors and their thunks (`CAMUserDataExportCtor.cc`, a real class on `CSGPersistencyAdminClientBase`),
  `CHBList<short>::insert` (0x87ec810, `hb/hbListInsertInst.cc`), and the responses foreground, set-audible,
  current-ent, start, stop, display-turn-mech, MMI state and revert-to-factory
  (`CAudioManagementPresCtrlResponses.cc`).
- Shapes:
  - An `add #-4,r15` for a call's stack argument issued before another call is that call's outgoing area: the
    earlier call is evaluated inside the argument list (`amMenuVolEntRange(conn, m_variant,
    getActiveCluster(&conn), min, max)`, a `const int &` temporary).
  - A `||` of two compares tested with `movt`/`or` and no `extu.b` is an `int`-returning inline helper
    (`isOpening(state, v)`, `anyOne(m_404, dtc)`); spelled inline it is a `bool` and gets an `extu.b`.
  - Arguments read through an inline accessor (`m_ruAuxIn->hi()`) are evaluated before the call's `const int &`
    temporary is stored; read as fields the temporary store comes first.
  - Switch arms come out in source order: the firmware's arm block order gives the `case` order.
  - Raw pool words (no label) for trace infos, vtables and the AM worker globals are cast constants
    (`(const CHBTraceInfo *)0x09cfae8c`, `*(T **)0x09a39d40`); a vptr store of one is `*(int *)self = 0x...`.
  - The `UserDataFile` constructor (0x87f2d80) needs a real class with an init list (members `CHBString`, the map
    with a `CHBString(udNull)` temporary, `CHBString(256u)`), mapped in `asmtree-syms`: the free-function form adds
    `self + 12` from the parameter register instead of copying `this`'s.
  - `delete m_export; m_export = new CAMUserDataExport(...)` with a class `operator new` and a virtual destructor
    recomputes the member's address around the `new` call; free `opNew` + constructor calls keep one.
  - The route lookups (0x87f2570-0x87f2774, tables at 0x9a39d7c/0x9a39e9c/0x9a3aa30) are plain index loops that
    `break` with `route` set, then `if (route == 0) return false;` and a second index loop: the two-pointer loops and
    the direct `return 0` come from that form (inline finders returning `&T[i]` keep a null test).
  - `tst; subc r1,r1; add #1,r1` for a 0/1 value stored to an addressed local is an `if`/`else` into a register
    local that is then copied (`int muted; if (on) muted = 1; else muted = 0; int value = muted;`, 0x87f1604):
    if-conversion needs the register. `on != 0`, `?:` and `bool` expand to `mov #-1; negc` and keep `*on` in a saved
    register; an `if`/`else` straight into the addressed local stays a branch.
  - `requestGetMenuVolEntRange` (0x87e7f28) works on the member connection (`m_entConnection`), not a parameter:
    `findChannelMapping(m_entConnection, m_variant, getActiveCluster(&m_entConnection), sink, source)` like its
    siblings, then `switch (type)` with `case 1` before `case 0`.
  - `onLogDevEvent` (0x87e4d28) compares `dev->id() == ev.id()` with `ev.id()` an inline `unsigned short` getter;
    `responseAudioManagement` (0x87e530c) tests `stub->state() != 8` (`const int &` getter) and passes `stub->m_state`
    to `stub->refreshState(const int &)` (forming `stub + 0x124` in `r5` and resolving the `r11`/`r12` swap), and reads
    `r->m_dtcStatus` through `const int *`.
  - `responseGetProfileDataOfProfile` (0x87ebd28) and `responseSetProfileDataOfProfile` (0x87ecc90) take reference
    (`const CHBVersion &`, `CVMValue &`) and `const int` stack parameters, which GCC copies into new frame slots at
    entry; `CHBVersion::major()`/`minor()` inline getters set the register order, and `do { trace.warning(...); }
    while (0);` before the early `return` flushes `add #4,r15` ahead of `~CHBTrace`.
  - `CAudioManagementPresCtrl` constructor `0x87ea64c`, destructors `0x87e9a14`/`0x87e9d64` with all 20
    secondary-base thunks (`CAudioManagementPresCtrlCtor.cc`), static initializer `0x87eaa4c`
    (`CAudioManagementPresCtrlStaticInit.cc`), `responseErrorAudioSource` (`0x87e8ae4`,
    `CAudioManagementPresCtrlResponses.cc`, `register int pc __asm__("r3") = m_phoneConn.m_id`), and
    `CAMUserDataExport::readProfileData` (`0x87ec92c`, `CAMUserDataExportIO.cc`): in the destructor, the last
    `detach` (`m_574->detach(p)`) converts a local copy `CAudioManagementPresCtrl *p = this`, inserting a deleted
    null-check join that ends the entry CSE block before `m_timer1..3.stop()` (so vptr stores fold to `@(r0,r4)`
    and `m_timer1..3` stay CSE'd across `if (!closeMuteReg(m_594))`). `readProfileData` streams into
    `data.m_stream` (`CVMValue + 4`) with `CAMShortList` (`0x87ec7ac`/`0x87ec2a8`).
  - Retried and matched from audio/tuner/speech parked lists: `0x8366b0c`/`0x8366bf4`
    (`CPAudioManagementDevCtrlSetting.cc`, `default: trace.error(msg, settingType)` keeps switch index in `r6`),
    `0x836d82c`/`0x836d8c8` (`audio/CSingletonListDtor.cc`, `#pragma interface` class destructor with `gHead`
    extern), `0x89b2804`/`0x89b672c` (`tuner/CTVTunerPresCtrlRequest.cc`, `switch` into `const char *s` for
    `requestVideoStandardInfo`, `bool ok` split for `requestSwitchSource`), `0x90e84ec`/`0x90eeb38`
    (`audio/saRequestCheck.cc`, class `m_stub` at 180 and separate `if (code == C) goto ok;`), `0x8439c94`
    (`operator=` returning `*this`) and `0x86027f4` (`register const char *z __asm__("r0") = 0` + `isNull2`
    inline, `audio/audioParkedRetries.cc`).

## RGI arrow: the cluster maneuver string (`nav/CRGWgtAudiManeuverDescriptor.cc`, `nav/CRGManeuver.cc`, `nav/CRGCauseOfUpdate.cc`, `nav/CRGFlags.cc`)

The `short[]` that DSINavigation `updateRgiString` carries (attribute RGIS) is one byte string built by the nav
core's `CRGWgtAudiManeuverDescriptor` (vtable 0x947b830, slot 3 `build`, slot 4 `send`), widened byte by byte to
`short`. Path, with the functions that are still asm:

1. `CRGWgtAudiManeuverDescriptor::build(m)` (`CRGWgtAudiManeuverDescriptor.cc`, 0x82ec280) clears the descriptor
   and fills it from the maneuver; `send()` (0x82eb700) writes it as ring-buffer message type 0xe8
   (`{0, 0xe8, 0, 0xdc, length, bytes[]}`, posted by 0x82d1f18) and traces `KD3 %02X%02X` plus a hex dump.
2. `RGImpl` (dispatcher 0x81ee384, message types 0xd5-0xea; 0xe8 is `acr_rg_nextmaneuverdescriptor_audid3result`)
   calls 0x81ee26c, which clears the SGNav attribute, copies the message's bytes into it when the length is 1..256
   and notifies 0xc0000012.
3. `CSPHNavAudiNG3Impl` update handler (0x8579d7c, case at 0x857a934) copies the bytes into a byte vector. If bit 1
   of the word at `this+0x183c+52` ("route options changed") is set it clears it, and if the vector is then empty
   and `this+0x1330` is nonzero it pushes the single byte 1 ("replace NoSymbol with NoInfo": RG_MET_NoInfo). It
   traces each byte with `%02x` and hands the vector to vtable slot +0x98.
4. `SPHNavigation` (0x90e02ac, `UPD_ID_RgiString` = 0xc0000022, `ATST_RgiString` = 35) writes the vector length and
   then each byte zero-extended to a short (0x8703dcc). So `short[i]` is byte `i`, 0..255, and Java's
   `ClusterService.updateRGIString` puts `{220, len}` in front.

`update(last, cur)` (slot 2, 0x82eafd0) decides whether the string changes and sets `CRGCauseOfUpdate` bits
(`CRGCauseOfUpdate.cc` and `CRGFlags.cc` are units of their own: defined in the widget's unit, GCC sees their
bodies, treats `get()`/`isSet()` as pure and merges the firmware's repeated calls and reloads). 1: element id (+0) differs; 2: element type differs; 4: the count at +8 differs and
either is above 1. Only if none: by `getKind()` of current/last, 0x200 (current 0/1/4 after 2/3, turn valid) or 8
(turn not valid), 16 (3 after 2), 32 (2 after anything but 2/3). Only if still none: 0x80 when `guidanceStateOf`
differs; for element type 41 or 1, 64 when `directionOf(getDestinationAngle())` differs (state 6) or 0x100 when
`directionOf(getTurn()->m_angle)` differs. It returns whether any bit is set; `build` reads 0x200.

### Layout (`CRGAudiManDescriptor`, `send` draft)

| index | content |
|---|---|
| 0 | symbol, an `RG_MET_*` value (table below). 0 = no symbol: then the whole string is empty (length 0) |
| 1 | direction byte, present only if the builder set one (`m_hasDirection`, set by `setDirection`) |
| 2.. | arm bytes, at most 30 (`TStaticString30::append` drops the rest) |

Length = 1 + (direction present) + arms, at most 32. No terminator; the length is the DSI array length. Only
`setArrived` leaves the direction out, so Arrived is `[3]`; every other symbol has a direction byte.

Direction and arm bytes (`directionOf`, `CRGJunctionArms8/16`):

- High nibble: direction in 16 sectors of 22.5°, counterclockwise from straight ahead: `0x00` ahead, `0x20` 45°
  left, `0x40` left, `0x60` 135° left, `0x80` back (the road the car comes from), `0xa0` 135° right, `0xc0` right,
  `0xe0` 45° right. `directionOf(angle)` = `((short)(angle + 360) * 2 + 22) / 45 << 4 & 0xf0`, i.e. the angle in
  degrees (counterclockwise positive) rounded to the nearest 22.5° (`directionOf`, 0x82ec670).
- Low nibble: 0, except bit 0 in the `0x41`/`0xc1` arm, an extra arm in the turn's own direction (left `0x41`,
  right `0xc1`). `setTurnLanes` adds it when the element's count field (`CRGManElement::m_lanes`, short at +8) is
  nonzero; `setTurn` when `CRGJunctionCalcTurn::turnArms` reports it, i.e. the count is negative or above 1 (2 gives
  1, others 2; the gates on config byte 2 bits 2/4/8 per turn kind are all open with the constructor's config).
- `0xff` = no direction: `setFollowStreet` (symbol 11) and the arm after a 2-way fork (`setFork2`).
- Turn arms (`setTurn` → `CRGJunctionCalcTurn::turnArms`): `turnKind` maps element types 11/10/12 to right
  45°/90°/135° and 16/15/17 to left; 0x82ec844 (asm; config byte 2 bit 0, set by the constructor 0x82eb8a4, else
  0x82eca4c) puts the junction's other roads into 8 sectors of 45° by `angle mod 360` rounded, moving a road that
  falls on a taken sector to a free neighbour, and drops the entry (sector 4) and the turn's own sector
  (`turnSector`, mirrored `8 - s` for right turns); `CRGJunctionArms8::updateMask`/`buildList` then list the rest in
  sector order as `s * 32`: `0x00` ahead, `0x20`, `0x40`, `0x60` left, `0xa0`, `0xc0`, `0xe0` right.
- Roundabout and square arms (16 sectors, 0x82ecf68/0x82ecdd8 in asm): `CRGJunctionCalcTurn::positionSector` turns
  each road's position around the circle (percent of the circumference from the entry, in driving direction;
  `100 - p` for left-hand traffic) into sector 1..15 (`percent <=` 9, 15, 21, 28, 33, 40, 46, 53, 60, 65, 72, 77,
  85, 90, 99; above that 0), `sectorDirection` makes the byte `(sector << 4) - 128 & 0xf0` (25% is `0xc0`, 50%
  `0x00`, 75% `0x40`), and `CRGJunctionArms16::buildList` writes the remaining sectors as `s * 16`.
  The square (0x82ecdd8) places its roads by angle instead, with `angleSector` (0x82ec57c,
  `((angle + 3600) % 360 * 16 + 179) / 360 & 15`).

There is no z-level and no road class in this string, and the roundabout exit number is not a field: the exit is
the direction byte, and the other roads are listed in sector order after `0x80`. With the constructor's config
(byte 0 bit 0 set) all roads except entry and exit are listed; with it clear only those before the exit. The exit
number is then 1 + the arms whose sector lies before the exit's.

### Symbols (`RG_MET_*`, names from 0x833f7b0, asm)

0 NoSymbol, 1 NoInfo, 2 DirectionToDestination, 3 Arrived, 4 NearDestination, 5 ArrivedDestinationOffmap,
6 OffRoad, 7 OffMap, 8 NoRoute, 9 CalcRoute, 10 RecalcRoute, 11 FollowStreet, 12 ChangeLane, 13 Turn,
14 TurnOnMainroad, 15 ExitRight, 16 ExitLeft, 17 ServiceRoadRight, 18 ServiceRoadLeft, 19 Fork_2, 20 Fork_3,
21 RoundaboutTrsRight, 22 RoundaboutTrsLeft, 23 SquareTrsRight, 24 SquareTrsLeft, 25 Uturn,
26 ExitRoundaboutTrsRight, 27 ExitRoundaboutTrsLeft, 28 PrepareTurn, 29 PrepareRoundabout, 30 PrepareSquare,
31 PrepareUTurn, 32 ExitRightRampUp, 33 ExitRightRampDown, 34 ReservedForFutureExtensionsBegin,
0x80 ReservedForSidestreetsBegin, 0xff ReservedForSidestreetsEnd. The builder also emits 35 (unnamed). "Trs"
is the traffic side: 21/23 for right-hand traffic, 22/24 for left-hand (`isRightHandTraffic`, vtable +52).

### Element type to string (`CRGWgtAudiManeuverDescriptor::buildElement`, 0x82ebbe4)

`build` (0x82ec280) first switches on `getKind()` (vtable +28): 0, 1, 4 give `[9 CalcRoute, directionOf(turn
angle)]` when cause bit 0x200 is set, else empty; 3 gives `[3]`; 2 runs `buildElement` on
`getElement()->m_type` (+4, 0..56). The `SPF_*` names (strings at 0x13e1d18, in this order) fit types 0-28.

| type | SPF name | string |
|---|---|---|
| 0 | NIX | empty |
| 1 | NORMAL | `[10, 0x00]` if `guidanceStateOf` is 7 (recalculating), else `[11, 0xff]` |
| 2 | WENDEN | `[25, 0x40]` right-hand traffic, `[25, 0xc0]` left-hand |
| 3 | KREISVERKEHR | `[21/22, exit, 0x80, arms...]` |
| 4 | IMKREISVERKEHR | `[21/22, exit, arms...]` without the `0x80` entry arm; `[11, 0xff]` if there are no arms |
| 5, 6 | Y_RECHTS, Y_LINKS | `[19, 0xc0, 0xff]`, `[19, 0x40, 0xff]` |
| 7, 8, 9 | Y3_RECHTS, Y3_MITTE, Y3_LINKS | `[20, 0xc0]`, `[20, 0x00]`, `[20, 0x40]` |
| 10 | RECHTS | `[13, 0xc0, (0xc1), arms...]`; lane mode 2 (`getLaneInfo()->m_mode`): `[13, 0xc0, (0xc1)]` |
| 11, 12 | HALBRECHTS, SCHARFRECHTS | `[13, 0xe0, ...]`, `[13, 0xa0, ...]` with arms |
| 13 | BABRECHTSAUSFAHRT | `[15, 0xc0, 0xc0, (0xa0)]` (`setExit`) |
| 14 | BABHALBRECHTS | `[19, 0xc0, 0xff]` |
| 15 | LINKS | `[13, 0x40, (0x41), arms...]`; lane mode 2 without arms |
| 16, 17 | HALBLINKS, SCHARFLINKS | `[13, 0x20, ...]`, `[13, 0x60, ...]` with arms |
| 18 | BABLINKSAUSFAHRT | `[16, 0x40, 0x40, (0x60)]` |
| 19 | BABHALBLINKS | `[19, 0x40, 0xff]` |
| 20 | GERADEAUS | `[13, 0x00]` |
| 21, 27 | DEMNAECHSTRECHTS, CHANGE_LANE_RIGHT | `[12, 0xc0]` |
| 22, 28 | DEMNAECHSTLINKS, CHANGE_LANE_LEFT | `[12, 0x40]` |
| 23 | DEMNAECHSTKREISV | `[29, 0x00]` |
| 24 | DEMNAECHSTWENDEN | `[31, 0x40]` right-hand traffic, `[31, 0xc0]` left-hand |
| 25, 26, 42, 46 | | `[11, 0xff]` |
| 31, 32 | | `[3]` |
| 34, 35 | | `[35, 0xc0]`, `[35, 0x40]` |
| 41 | | direction to the destination (below) |
| 45 | | `[23/24, exit, 0x80, arms...]` (square) |
| 47 | | as 3 |
| 50, 56 | | `[15, 0x00, 0x00]` |
| 51, 52 / 53 | | `[15, 0xe0, 0xe0, (0xa0), 0x00]` / `[16, 0x20, 0x20, (0x60), 0x00]` |
| 54 / 55 | | `[15, 0xe0, 0xe0, (0xa0), 0xc0, 0x00]` / `[16, 0x20, 0x20, (0x60), 0x40, 0x00]` |
| 29, 30, 33, 36-40, 43, 44, 48, 49 | | unchanged (empty after `build`'s clear) |

`setExit` writes `[sym, d, d, (second), (main), (0)]` from four tables at 0x947b97c indexed by
`right + (mainRoad ? 2 : 0)`: symbols {16, 15, 16, 15}, d {0x40, 0xc0, 0x20, 0xe0}, the second arm {0x60, 0xa0,
0x60, 0xa0} when the element count is above 1, and the main-road arm {-, -, 0x40, 0xc0} when `mainRoad` > 1, then
`0x00` when `mainRoad` is set. Type 41 uses `guidanceStateOf` (0x82ec5dc: `getGuidanceState()` 30..36 → 4, 5, 2, 1,
7, 8, 9, other 3) and writes `[sym, directionOf(getTurn()->m_angle)]` with sym 9 (state 1), 8 (2), 10 (7), 7 (4),
2 (8), 4 (9), else 6; state 6 takes the angle from `getDestinationAngle()` (+32).

### Cluster flags (`CRGManeuver.cc`)

`CRGManeuver::getManInfo` (0x828c068) fills a 9-int record (distance, length, way flags, next-way flags, two
position words, kombi, action, +44 of the way) and takes the last two from `getManInfoKombiAndAction` (0x828bf60):
kombi is 3 for junction type (+0x5f0) 10/11, 4 for 20-24 and 26 ("BABKRZ"), else 2 or 1 when the byte at +0x296 is
positive (2 if +0x297 is set), else 0. Action from the type at +0x5e0: 1, 2, 5, 6, 17, 18 → 1; 8, 14, 15 → 2; 20,
21 → 3; 7, 11, 22 → 4; 9, 10 → 5; 3 → 6; 12, 13, 16, 19 → 7; 23 → 8; others 0. These feed the `SACT_*_KOMBI`
announcements, not the RGI string.

### Parked

- Not tried: the arm placements 0x82ec844 (turn by angle), 0x82eca4c (turn by type), 0x82ecf68 (roundabout),
  0x82ecdd8 (square), the constructor 0x82eb8a4, the name function 0x833f7b0.

## Cluster display: `CDataDisplayPresCtrl` (`datadisplay/`, `diaghmi/CDiagHMIImpl.cc`)

The presentation controller behind DSIDataDisplay (`CDataDisplayPresCtrl.cpp`, version string "MMI3G-1.18", 0x88bc158-0x88c79c8)
and the SPHDataDisplay proxy/stub (0x91714f0-0x91739c0). It talks to the cluster's MOST DataDisplay FBlock through a
LogDev; the cluster side is DDP 1.0 (on the cluster CAN as VW TP2.0, which the MMI does not see).

- The `draw*` functions at 0x88bdbac-0x88be380 and 0x88bf638 are debug-console handlers registered by the unit's
  static init (`_staticInit`, from `tools/fam2staticmixed.py` with the unit's own static object ctor/dtor 0x88c6118
  and 0x88c60cc added as 1-argument init/fini): `showFrame`, `drawStatusLine(text, cell)`,
  `drawTextInList(text, line, highlighted)`, `drawCursor`, `drawPhoneBarPercent`, `setStyle`, `drawRGI(0..6)` and the
  rest call the proxy (`d_09a5028c`) directly. `drawRGI` builds raw maneuver bytes (`dc 02 08 50` NoRoute,
  `dc 02 0b ff` FollowStreet, `dc 03 0d 40 00` TurnLeft, `dc 02 22/23 40/c0` Michigan) and sends them through proxy
  `FUN_09172954(CHBList<unsigned char>)`, a raw element passthrough the HMI uses only here.
- SPHDataDisplay requests (proxy kind → stub slot, payload at msg+56): 0 ShowFrame, 1 HideFrame, 2 SetDistanceBar,
  3 SetTextInList (string, line, highlight), 4 SetTitleLine, 5 SetStateLine (string, cell), 6 SetPhoneFieldStrength,
  7 SetStreetName, 8 SetDistanceToManeuver, 9 SetDistanceToDestination, 10 SetEstimatedTimeOfArrive, 11 SetCursor,
  12 SetStyle, 13 SetManeuver. Attributes 0xc0000000 power, ..01 frames, ..02 distance bar, ..03/04/05
  StateLine/List/RGI visibility, ..06 an unnamed byte; event 0x80000000 TxBufferFreeElements.
- MOST FBlock function IDs: 0x300 Power, 0x302 Version, 0x330 FrameRequest, 0x332 FrameStatus, 0x405
  TxBufferFreeElements; element writes 0x336 (active frame), 0x390, 0x394, 0x3da, 0x3dc, 0x3de, 0x3e0, 0x3e2, 0x3e4
  (model getters 0x9203e70-0x9203f72). LogDev events: 1 status, 4 error, 11 connected, 12 disconnected, 14 internal
  error.
- Init (`m_initState` 0x220, odd states wait): free-elements request, power OFF (2), power ON (1), version, frame
  requests 1/2/3, state 14 = initialized (`m_mainState` 4). Power retries: 6 (`d_09a5029c`). Timers 0x2ac[4]: 0
  NEW_INIT, 1 FRAME_STATUS (20 misses → reinit), 2 POWER_OFF (30 s after clamp 15 off), 3 TXBUFFER (2 s).
- Flow control: free elements at 0x2da minus pending at 0x2db; a send needs more than reserve + 1 free (reserve 2
  for state-line orders 19/20); at 8 or fewer the controller re-queries 0x405. Orders that cannot go out are queued
  as `{param, order}` at 0x228, one per order; more than 29 → reset. Orders: 1 power, 2 version, 3-5 frame request,
  6-8 show, 9-11 hide (STL/LIST/RGI), 12 style, 13 maneuver, 14 distance bar, 15 street, 16 DTM, 17 ETA, 18 DTD,
  19/20 state line center/complete, 21 title, 22-25 list lines, 26 cursor, 27 field strength.
- Frames: 1 status line, 2 list, 3 RGI; show/hide = frame id + command 0/1, one in flight (`m_feedbackArrived`).
- Text (getter 0x9203f0e): length byte, cell id, highlight, string; every request trims to 45 (`ddTrimString`).
  Cells: 1 status line complete, 3 status line center, 4 phone field strength, 5 title (wide LIST layout) or 14
  (small status-line layout), 6-9 list lines 1-4, 10 street, 11 distance to maneuver, 12 distance to destination,
  13 ETA. `ddEncodeText` maps code points 0..0x233 through the u16 table `d_096989c8` into cluster codes; anything
  above ends the string (0xfffe). The phone bars are UTF-8 private-use glyphs U+E000-U+E005 (`s_09698fb8`), so the
  cluster font carries icons in the PUA.
- Cursor (0x9203f36): line 1-4 (0 hidden), bit 0 up arrow, bit 1 down arrow. Distance bar (0x9203ee6): percent ×
  255 / 100 as one byte; -1 sends the remove message (0x9203efa). Style 1 telephone, 2 radio, 3 address book, 4 car,
  5 navi (never sent), 6 media, on frame 2. Maneuver: byte 0 must be 0xdc, byte 1 the length, then the RGI string
  (see "RGI arrow"); symbols 0x22/0x23 log "might be unsupported".
- Version reply (0x9203e82): manufacturer (0, 3, 7, 11, 19, 65, 67 → 1-7), software year and week (BCD), project
  description, country (bits 0-2), variant (bits 3-4), language, minor, major, frame version, bitmap version and
  colour depth (1/2/4/8/16/24 bpp → 1-6). Only traced and handed to the HMI; nothing acts on bitmap version or colour
  depth.
- Errors: 0x06 parameter wrong → resend every valid frame; 0x20 function specific with info `[0]`: 1 message too
  large, 2 queue full, 3 no TP2.0, 0xc0 reject (`[1]` reason, `[2]` rejected opcode). Opcodes the reject mapper
  knows: 0x00, 0x02, 0x30, 0x32, 0x34, 0x36, 0xdc, 0xde, 0xe2, 0xe4 (re-sent), and 0x38, 0x3e, 0xe0, 0x90, 0x94 (not
  handled). No element in this code draws pixels or bitmaps.
- `FUN_088c79e4` after the unit's `_GLOBAL__I/D` is `CDiagHMIImpl`'s constructor (assert file "CDiagHMIImpl.cpp").
- Thunk `_ZThn20_` of requestSetPhoneFieldStrength at 0x88c07ec-0x88c07f8 and the 2-byte padding `d_09172cba` stay in
  asm.


## Round mmi-fam14 (0x8040000-0x8400000: HB framework and navigation, `fam14/`)

- Method: candidates from `tools/famdefs.py` on a fresh build's `asm/seg0`; `GEN_ASM` = a farm of the candidates plus
  every template's family head taken from the unpruned `.cache/fwasm/MMI3GApplication-*` tree (a fresh build has the
  heads in C, so its pruned tree lacks them); every `tools/famtpl` template run with `GEN_ONLY` = candidates, each
  function then given to the template with the most members (one `fam14_<template>.cc` each).
- Matched (637 over 54 templates): the `g12`/`f13` field reset family (65 in the 0x8187-0x81a8 nav block), `f11`,
  `f12`, `fam2_l/m`, `fam4_av`, `f76`, `f80`, `f75` and smaller ones.

## Round mmi-fam15 (0x8a00000-0x9400000, `fam15/`)

- Method as mmi-fam14 over 0x8a00000-0x9400000; 821 matched over 53 templates, mostly in the navigation and map
  blocks 0x8c5-0x904 and 0x91d-0x93c.
- Dropped from `fam4_d`: `08dc7b38` (pool word is no constant), `08dd49cc 08e46c48 08e47ce8 08e481e0 08e486d8
  08e48bd0 08e490c8 08e495c0 08e49ab8 08fe6718 092a346c` (the constant is a `.data` address: the template's
  literal does not match).

## Round mmi-fam16 (0x8400000-0x8a00000 template re-run, `fam16/`)

- The templates written after mmi-fam1..13 (`fam6_*`, `fam11_*`, `fam13_*`) and the older ones re-run over this
  range's untried list: 115 matched over 32 templates.

## Round mmi-fam17 (new templates for 0x8040000-0x8400000 and 0x8a00000-0x9400000, `fam17/`, `tools/famtpl/fam17_*.in`)

- Matched (513): `fam2staticpair3.py` event info/creator static initializers (128), `genstreamlist.py` (2), and new
  frame-pointer templates (`-fno-omit-frame-pointer`, most of the navigation code is built so): trace + `debug` +
  forward to `self + K` (`n1`, with a `CHBString` returned by value as the debug argument `n2a`), trace + vcall
  test with a warning pair else (`n3`), `castObj` attribute setters with and without the `0809b520`/`0809b566` flag
  pair (`n4`-`n6`), `08c57c08` flag setters (`n15`), struct returns through a constructor (`n8`: a class with a
  declared copy constructor, constructor mapped by `msyms`), the two-vptr destructors with one or two member
  destructors (`n9`-`n14`; the complete ones with `-fno-optimize-sibling-calls`), and getter + vcall (`n17`).
- The `08db2200` family (15: `if (m_20) m_20->v4(m_12);` then a pointer-to-member call on `m_24`) matches as one hand-decoded call expression
  that reads the members again in every place (`research/C-BYTE-MATCH.md`, last section).
- Left by `n17`: `0923b148 0923b188 0923f5ac 0923f5ec 0923f62c 0923f66c`; by `n8`: `08da1ad4 08e741d4 08e741f8
  08e744dc 08fa516c` (other constructor arguments).

## Round mmi-fam18 (more templates for the same ranges, `fam18/`, `tools/famtpl/fam18_*.in`)

- Matched (187): deleting destructors with two vptrs (`n18`) or one without a frame (`n24`,
  `-fomit-frame-pointer`), placement constructors returning the new object or 0 (`n19`, leaf: without
  `-fomit-frame-pointer` GCC 3.4 here still saves `r14`/`pr` in a leaf), `new A; new B(a)` registration factories
  (`n20`, `-fcheck-new`; the two stores after the second `new` are unconditional), `new T((unsigned char)g())`
  (`n26`), no-delay call chains (`n21`, `-fno-delayed-branch`), trace + `debug` of a `CHBString` returned by a
  virtual (`n22`), `new[]` plus `memset` init (`n23`, `-fno-optimize-sibling-calls`), flag setters and getter +
  vcall shapes (`n25`, `n27`-`n29`), a 20-byte guard local destroyed on both return paths (`n30`).

## Round mmi-ctorexpr (branch-free constructors and destructors over the whole binary, `ctorexpr/`)

- Matched (790): `tools/genctorexpr.py` run on every still-asm function with a call, in 10 parallel chunks
  (`<seg0> <out.cc> addr...`, 40k candidates in under a minute). Among them the 37 view constructors of 94
  instructions on the `08c59114` base (`base(self, mk(ctx()))`, then the header stores at 16, 20, 0xe8, 24, 28),
  and 520 more of the 822 still-asm functions that call `08c59114`.
- The lifter now follows the frame pointer set in a delay slot (spilled sub-object pointers), reads `this` fields,
  passes a stack functor temporary (`vptr` stored in a frame slot, passed by reference, destroyed by `08077774`)
  as `T()` with its destructor mapped in `asmtree-syms`, and retries each function with: store runs sorted by
  offset, each adjacent pair of stores swapped, indexed stores (`@(r0,rN)`) through a laundered offset or a
  `register int k __asm__("r0")`, `jsr @r0` callees declared `int`, repeated store constants in one local.
- Left: 481 that lift but differ (register allocation of the store groups: a shared zero register set earlier, a
  far base such as `this + 0xfc` reused for two stores, sub-object pointers kept in a callee-saved register across
  the destructor calls) and 102 without a frame pointer, which all have the unmatched `add #-4,r15` around the
  call (section "C objects").

## Round mmi-padded (lifter re-run with the prefix compare, `leaf/padded/`)

- `liftstraight.py` and `liftgoto.py` compared a compile with the whole section (code, pool and what follows up to
  the next function, at most a 2-byte pad), so a function followed by padding words never matched however right its
  lift was (`return a + 260` at `0813731c`). `--prefix` accepts the start of the section, as `clscheck.py` and the
  generators do; `--extra` adds flags to every variant (`-fno-omit-frame-pointer -fno-rerun-cse-after-loop`: the
  frame-pointer leaves that save `pr` need it), `--swaps` (straight lifter) also tries every adjacent store pair
  swapped. `liftauto.py` gained the `-fno-omit-frame-pointer` flag sets.
- Matched (1108): passes over the whole pruned tree in parallel address ranges, straight then goto, each with the
  frame-pointer flags, the plain variants and `--nodelay`, then `liftauto.py` on the rest; outputs merged by flag
  header (`leaf/padded/<kind>_<flags>.cc`, callee names suffixed with the caller's address so `liftauto.py`'s
  pointer-typed variants can share a file).
- Dropped after a match: `088a1638 08b8cfe8 08a7fce8 08a7f718 08d1d2e0 08da94b4 08dd4dd4 08ea2ba4 08f3f010
  088d127c` call an address inside another unit (`08bc4f08 08beca8c 08bf0388 09027cfc`, second entry points), which the link rejects ("is not in a unit").

## Round mmi-liftauto (`lift/`, `hb/sortedListFind.cc`)

- Matched (194): `liftauto.py` `--nodelay` (no-delay code) and `--gcc33` (GCC 3.3.5) over the pruned tree, 52 in
  `lift/liftedCalls*.cc` (its other matches came in with round mmi-padded), and 142 `CHBSortedList<T, C>::find`
  instances by `tools/gensortedlist.py` (comparator copy or empty comparator, count, `at(0)` when not empty, lower
  bound).

## Round mmi-fam19 (whole binary, `hb/staticInitHelpers.cc`, `fam19/`, `tools/famtpl/fam19_*.in`)

- Matched (1045): `tools/genstaticany.py` (571 static initializers that call any helper with literal arguments:
  arguments are the r4-r7 loads since the previous call, a guard recompute at each `movt` after `cmp/eq #1,r0`
  (initialize 1), a `tst` (0) or a `priority` compare (same kind), label `A` or `A-4` tried both, non-address pool
  words passed as integers), and 474 from new templates over the 43.6k still-asm candidates: sorted-list
  comparators, interface getters, list stream readers and writers, CHBList range removal (`l->data[j++] =
  l->data[i]` for assignment elements), `new E[cap]` list constructors (`-fcheck-new`), CHBList destructors with
  virtual elements, struct returns through a copy or default constructor, string switches and constant getters.
  The older `tools/famtpl` templates gave 3 more (`fam19_fam17_n*.cc`).
- Parked: the `08e8bb8c` family (40, `fam19_q` draft dropped): the function starts at `A-4`, whose two instructions
  the asm tree reads as a pool word of the unit before, so a C body at `A-4` duplicates those bytes.
- Second pass (fam19 `ae`-`dn`): 287 more from templates over clusters of five or more: bit tests and
  setters (`(*self & m) != 0`, `|=`/`&=~` on char, short and int fields), float and `long long` stores, null-checked
  field reads, pair-array lookups, local statics through an extern guard, `char t[N]` temporaries, CHBList copy
  constructors and destructors with non-virtual elements, `g(a, 2147483647.0)`-style double literal calls (`-fno-delayed-branch`).
- Parked from that pass: `08baf69c` (base register order), `080bbd00` (registers for the zero stores),
  `08a56368` (add operand order), `08e46ea8` (scheduling), `08cbde4c` (unmatched
  `add #-4,r15`), `08daf050`/`08182ac0` (constructor zero registers),
  `080d6c14` (CHBList insert, not tried).

  `08a56368` (add operand order), `08e46ea8` (scheduling), `080b0304`/`080b3c9c`/`08cbde4c` (unmatched
  `add #-4,r15`), `08daf050`/`08182ac0` (constructor zero registers).

## Round mmi-fam20 (non-leaf functions below 0x8de1a7c, `fam20/`, `tools/famtpl/fam20_*.in`)

- Candidates: the build's `asm/seg0` keeps every unit's asm, also of functions a C source defines; the still-asm
  set is its `FUN_` files minus `out/build-hnav/MMI3GApplication/defined.txt` (43.5k of 50.4k at the start of the round).
- Every `tools/famtpl` template and every `tools/gen*.py` re-run over the candidates (each generator in a directory
  of its own with symlinks, since they share scratch paths such as `out/to_try.cc`; `genfamily.py` takes
  `GEN_TMP`) gave 280: CHBList copy constructors, list destructors, constructors with members, list reserve, message
  queue and event builders, FSM transitions. Generator outputs can define addresses besides their targets (element
  constructors), and the leaf round's `leaf/os/oslift_*.c` matched 19 of the same functions in parallel: compare a
  batch's sections with the latest `defined.txt` before landing.
- `tools/twinclone.py` (one-line definitions) and `tools/twinblock.py` (generated blocks: the paragraphs naming the
  twin and its asmtree-syms entries) copy a matched function's source onto still-asm functions with the same
  instructions, mapping the twin's address, pool symbols and member names.
- New templates: CHBList `insert` with an element whose destructor is a member's at offset K (`add #K,r4` before
  the destructor call in the `delete[]` loop; the element has no destructor of its own), in `mul.l` and `shld`
  size encodings (`ins`, `ins2`); `hbListCopy` with the frame pointer (`copy`); list destructors with virtual
  elements in `shld` and `mov.w` encodings (`ldtor`, `ldtorw`); elements constructed as `E(int v = 0)` (`mov #0,r5`
  in the `new[]` loop) for `insert`, `reserve` and `squeeze` (`ins0`, `res0`, `sq0`); the no-delay browser
  converters at 0x8b19xxx (`conv`, `conv2`, `reg`, `chk`); a getter, lookup and virtual test with an assert
  (`vget`); the trace + virtual test handler of `fam17_n3` with a `const int &` argument (`n3a`).
- Shapes: a flag bit tested through a bitfield gives `and #2`/`tst`, `x & 2` gives `shlr`/`and #1`.
  `char *s = *src; r = s ? g(*(char **)s + 16, ...) : 0;` in one arm and `r = *src` in the other loads `*src`
  once before the branch into r1 and copies it to r8 (one variable for both gives a single r8 load).
  `if (!y) assert(...); else if (y->test(c)) { ... res = run(); } return res;` keeps `mov r13,r0` on the assert
  path where an early `return res` becomes `mov #0,r0`. `if (a != X || b != Y) { if (err) {...} return def; }
  return g(self + 8);` puts the error arm first and the sibling call last.
- Later templates: list destructors of elements with a CHBString member (`sdtor`), `reserve` of `-fcheck-new`
  elements (`resc`), array compare (`eqarr`), list stream writer and reader (`lio`, `lio2`), `lastIndexOf`
  (`flast`), copy-and-swap `operator=` in four frame encodings (`swapeq`: two adds, `swapeqw`: `mov.w`+`sub`,
  `swapeq1`/`swapeq1b`: one add, `swapeqn`: no frame pointer), message build and send (`msgset`), and the
  CSGBluetoothApi-style BSS calls of the other API classes (`bss*`, `bssobj` with a temporary argument object).
  The BSS calls take a local handle class whose check functions take a forward-declared type: the reference
  type does not change the code, so one template covers `check`, `checkInt` and `checkObj` members.
- `twinblock.py` checks each half of a failing group alone, so members that redefine the same struct names pass
  alone and clash together: it re-checks the merged file and writes members one per file when it fails. Wrapping
  members in namespaces breaks their asmtree-syms (the mangled names change) and passes vacuously.
- `reserve` of elements with a `shld` size (`rescs`); telephony FSM triggers in the `CTelFSMTriggersAll` layout
  with one owner-slot arm (`fsmtrig`) and with two `transition(p, f, t)` arms (`fsmtrig2t`; `fsmtrig2tb` when the
  illegal-call message names a string other than the trace's). The `genfsmtrigger*.py` generators need their
  reference functions in `GEN_ASM`: run them on the full asm tree with `GEN_ONLY` for the candidates.
  The other arm combinations are generated from the asm by `tools/genfsmarms.py` (round mmi-fsm).

## Round mmi-high (non-leaf, 0x8de1a7c and up, `famhi/`, `hb/*Twins*.cc`, `tools/famtpl/famhi_*.in`)

- Matched (200): HB twins found by masked byte comparison against srv_drivehandler, dev-irc and dev-mv2trace
  (`hb/hbTwins.cc`, `hbTwinsNosib.cc`, `hbListTwins.cc`: CHBList range removal, reserve, insert, copy and destructor,
  hash `contains`, `lastIndexOf`; `hb/clientBaseTwins.cc`: three ClientBase constructor/destructor/request sets),
  27 mutex-guarded forwarders (`famhi/mutexGuarded.cc`, `mutexLocked.cc`) and `genfamily.py` templates over
  clusters of five or more: flag test-and-set, CHBTrace wrappers, interface getters with a vcall, `new` plus
  constructor factories, list destructors with secondary vtables (`famhi_g`/`famhi_h`).
- Second batch (64, `famhi_zc`-`famhi_zzb`): vcall getters behind a lookup, trace-wrapped `new` plus vcall and
  vcall triples, a lower bound with two comparator calls, `operator=` with a self check, deleting and complete
  destructors (member `delete`, three member destructors under a secondary vptr, a node list), a hash
  find-or-insert (`-fno-optimize-sibling-calls`), struct returns through a vcall or a two-pair constructor, and
  small forwarders.
- Parked:
  - `08de656c` constructor family (16): the first stores are scheduled differently (`mov r8,r2; add #16` before
    `mov #0,r3`); an `r0` pin and a laundered offset fix the indexed store but not the order.
  - `08f51f6c` family (7): the vcall block sits after the early return with its own epilogue and uses `r3`/`r2`.
  - `08e73728` (8), `08e30fa4` (7), `08e2068c` (7) families: parameter and callee-saved register assignment.
  - `08efc2c0` family (6): `-1` and `44` header stores; the original keeps them in `r2`/`r1` and loads `44` before
    the third store, ours reuses `r1` (struct, inline init, constructor, separate constants and barriers tried).
  - `08ff02f4` family (6): first template differs, not diffed.
  - `08f52770` family (3): list copy constructor; the original zeroes through `r2` and stores the vptr from `r3`
    after the first zero store (initializer list, plain stores, an inline base constructor tried).
  - `08e34218` family (4): the original loads the count through `r0` (the return value's register) and hoists
    `add #16,r4` into the first branch's delay slot (`&&`, nested `if`s, a named list pointer tried).
  - `08e5b768` family (4): deleting destructor that releases a member; not diffed.
  - Skipped: `08e8eae2` family and `08de4a0c` (start at `A-4`), `08dfc7e8`
    (read as data), the IRC client module `09027604`-`09029ac8` (about 60 functions, still asm in dev-irc too).

## Round mmi-leaf-os (`tools/hmioslift.py`, `leaf/os/oslift_<set>.c`)

- `hmioslift.py` runs SSSProcess's `oslift.py` symbolic lifter over the asm tree under the HMI flag sets and keeps
  what compiles to the original bytes; one `split` source per flag set. `tools/osdrop.py` removes lifted functions
  by address, or (`--calls`) every function calling one of the listed addresses.
- Matched 4392: the first pass over the whole binary (4061, any function up to 150 instructions; 9 dropped that call
  an address inside another C object, "is not in a unit"), then leaf passes over the 2982 leaf candidates (no
  `jsr`/`jmp`/`bsr`/`braf`, parked addresses excluded): `void *` parameters except where an argument is compared
  with `<`/`>` (262), single-precision floats with `mova` pool constants and narrow stack arguments read through
  `r14` or `r15` (59), QNX `ENDIAN_RET16/32` inline asm for `swap.b`/`swap.w` and `muls.w`/`mulu.w` (10).
- Tried without effect on the leaf misses: default strict aliasing, `-fno-rerun-cse-after-loop` with
  `-fno-delayed-branch`, GCC 3.3 for every set.
- Left (about 2600 leaves): register allocation and scheduling in loops and longer bodies (the lift keeps one
  variable per register and `goto` control flow), 64-bit `dmulu.l`/`dmuls.l`/`addc`/`subc` arithmetic, double
  precision (`fcnvsd`), frameless functions with stack locals (`add #-N,r15`), and fixed shapes below.
- Parked:
  - `08258cc0` (global struct fields): the original keeps the global's base in `r1` with `@(52,r1)` and loads above
    both pushes; a struct global gives the base and displacement but still loads after the pushes.
  - `081cfdb2` (zero stores to two ints and two shorts): the original computes `p + 8` in `r1` and `p + 10` in place
    and keeps zero in `r2` (struct fields and a shared `short` zero tried).

## Round mmi-fsm (FSM triggers and state helpers, `fsm/`, `bt/bssCallTemps.cc`)

- `tools/genfsmarms.py` runs a forward data-flow pass over a function's asm (register values merged at labels,
  stack slots as memory, `tst x,x` fixing `x` to 0 on the branch where it is zero, `braf` jump tables read from the
  firmware) and emits C++ from the events. Three kinds (`FSM_KIND`):
  - triggers (default): trace, state assert, illegal-call check, run-once loop whose arms are conjunctions of
    atoms (calls returning `int`, field tests, `cmp/eq`/`cmp/gt`/`cmp/hi` compares, `int *` parameters) and action
    lists (member calls declared `void`, owner vcalls, field stores, trace lines with stack arguments, incoming
    stack parameters forwarded). Stack temporaries passed by address become `const int &` arguments.
  - `enter` (`fsm/enterState.cc`): trace of the state name, a `switch` of entry actions (table or compare tree;
    `TOP` reports an error), then `m_state = s` or `enter(m_initial[s])`.
  - `reset` (`fsm/resetInitial.cc`): recursion into the initial substate first, then a `switch` that writes
    `m_initial[state] = X`; four emit variants (index `state` or the case constant, with or without an empty asm
    barrier on `state` after the switch), the first that matches is kept. The barrier stands for a `const int state`
    parameter (`CGEngineeringFSM::resetInitial` matches that way without it).
- `tools/famtpl/fsm_isin.in`, `fsm_isinsub.in`: `isInState` parent-table walks with the frame pointer
  (`fsm/isInState.cc`, `isInStateSub.cc`; the `Sub` form reaches the state through `add #64`).
- `tools/genbssobj.py` (`bt/bssCallTemps.cc`): BSS calls that construct argument objects from reference parameters
  before a chain of handle checks (`int okN = 0; if (okN-1 && check(...)) okN = 1;`), temporaries destroyed after
  `send`. A parameter spilled to the frame takes the top slot, so the last temporary's size ends below it.
- Matched 227: 164 triggers, 14 `isInState` (`fsm_isinw.in`: state offset over 60 loaded with `mov.w`), 22 `enter`,
  19 `resetInitial`, 8 BSS calls.
- Parked (generated, differ):
  - `085a52ec`: the original frame is 0x22c (a large local) where ours is 0x108.

  - `08973334`: two arms test the same field first; the original's failed test jumps to the next
    arm's start, ours past that arm's identical test (GCC threads the jump). `CPOnOffFSM`'s triggers (`car/CPOnOffFSM_*.cc`)
    and `CGRequestFSM::request` had the same difference and match as plain member calls: retry it in that form.
  - `085a52ec`: the original frame is 0x22c (a large local) where ours is 0x108.
  - `09221b08` (`resetInitial`): a `mov.w` pool constant lands inside the jump-table region.
- Left by the generator (rejected shapes, not tried by hand): triggers
  `085a7960` (address of an uninitialised local passed);
  `enter` `0834c91c`
  (no `TOP` error case), `085a4174` (local address argument).
- `0863ec4c` is not a `resetInitial`: it is `CASWDLFileCopyThread::nextModule` (5828 bytes, `swdl/`, the file's flags plus
  `-fno-omit-frame-pointer -fno-optimize-sibling-calls`). Drafted to the firmware's size with 63 differing lines. Shapes
  that hold: the nested `if (m_index > 0) { if (restart == 0 && !finishModule()) return 0; }`; the path as one
  `path << root + CSwdlString("/") + ... << (int)hardware << ...` chain; `if (isInfoFile(name)) {...} else {...} continue;`;
  the directory arms as `int other; if (exists && (other = target == CHBString(def) || name != CSwdlString(target + CHBString(tmp))) != 0)
  {...} else if (exists && target != CHBString(def)) {...} else if (!exists) {...} else hbAssertFailed(681)` with
  `const CHBString &target` declared after `CSwdlString entry;`; the tail `if (m_resumed) {...; return 1;} return nextModule();`.
  Open: from `CSwdlString entry` on the temporary's address and `&target` sit in each other's register (firmware r11 and r13);
  the kept-directory assert tests `name == ...` as `mov #1,r3; mov r0,r8; xor r3,r8; tst r8,r8` after the temporaries
  die where ours has `xor r0,r11; extu.b` (`!`, `!= 1`, `!= true`, `== false`, `^ 1` and an `int` local all give ours);
  the loop flag is tested from r0, ours r3. Ruled out: the reference declared before `entry` (72) or at the loop top (176),
  an inline `isDefault(name)` helper for the comparisons (215 to 336), the arms in Ghidra's order, the comparison
  declared as returning `int` (74 to 81), its result kept in `other` or a `bool`/`int` local (81 to 169), `other`
  declared before `exists` or `entry` (69), the reference declared after `exists` (63).

  - `0834d40c 08973334 088eca98`: two arms test the same field first; the original's failed test jumps to the next
    arm's start, ours past that arm's identical test (GCC threads the jump).
  - `08402498 08403df0`: the original copies an incoming stack parameter into the frame (`mov.l @(52,r1),r2;
    mov.l r2,@(8,r1)`), a by-value parameter; ours has no copy and a 4-byte smaller frame.
  - `088ecec4 088ed3d0`: `this` and the sub-object pointer (`this + 64`/`+ 124`) in other callee-saved
    registers.
  - `09221b08` (`resetInitial`): a `mov.w` pool constant lands inside the jump-table region.
- Left by the generator (rejected shapes, not tried by hand): triggers `0834f7dc` (byte store), `08352328`
  `08406438` `08406758` (argument register gap), `0840509c`
  `088ed6c0` (branch with no compare), `088ed0b8` `088edbac` `088ee40c` (other header shapes); `enter` `0834c91c`
  (no `TOP` error case); `resetInitial` `0834dabc` (`!x` argument).

## Round mmi-hi2 (non-leaf, 0x85f7448 and up, `famhi2/`, `tools/famtpl/famhi2_*.in`, `tools/gendtormembers.py`)

- Candidates: non-leaf functions still in asm, minus every function sharing a mnemonic signature with an address
  parked in this file (about 24400).
- Matched 747: 341 lifts by `hmioslift.py` (4 dropped that call an address inside a C object), 86 destructors of
  classes with member destructors (`gendtormembers.py`), 15 twins (`twinblock.py`) and 305 from templates: stream
  readers, null-checked releases, bit set/clear, sorted find/insert, trace-guarded releases, value getters with
  defaults, browser record lookups and constructions through the 16-bit offset at `self + 16`, list copy
  constructors and pops, `new` plus constructor and register.
- Parked:
  - `08ad0d58` family (6): the looked-up value stays in `r0` and doubles as the zero return; ours loads it into
    `r2` and returns `mov #0,r0`, and indexes the table through `@(r0,r8)` (four return shapes tried).
  - `08acfab4` family (3): record construction plus a call with `0x80000000`; the original sets `r7` after the
    stack store (`int`, `long long` argument tried).
  - `08dc0b64` family (4): constructor storing four parameters; the original gives the first parameter `r11`,
    ours `r9` (statement order tried).
  - `08a3b7fc` family (4): two sibling calls sharing one `jmp @r1` tail; a function pointer gives `jsr`, two
    `return`s give two tails.
  - `08a450f0` family (4): bit flip then sibling call; the original copies the loaded word to `r0` before the
    `and`, ours loads into `r0` (barriers on the word and on the result tried).
  - `08892704` family (4): the global's address is loaded above the `r14` push.
  - Skipped: `08daf0b8` constructor family (13) and `08dc0ce4`, `08daffdc`, `08dc0d4c` families (zero kept in
    several registers: a member function pointer set to 0, see `nav/CNavCallbackCommandCtor.cc`), `09242488`,
    `08eb8e58` and `08c8e240` families (start mid-function).

## Round mmi-famlo (non-leaf below 0x85f7448, `famlo/`, `tools/famtpl/famlo_*.in`)

- Matched 198 with `genfamily.py` templates over clusters of two or more: trace-wrapped forwarders, vcall getters,
  `new` plus constructor factories (`-fcheck-new`), struct copies through `__movstrSI12_i4`, CHBTrace message
  builders (`log`, `mk`, field stores, `send`), mutex-guarded calls, array constructor loops after a vptr store,
  and complete and deleting destructors of a class with a member array of virtual-destructor elements. Complete and
  base destructors share one vtable, so each pair is split over two templates with `//@only`.
- `hmioslift.py` over the remaining candidates (up to 400 instructions) matched 192 more (`famlo/oslift_<set>.c`,
  `oslift2_<set>.c`, the template matches dropped). Turning `__movstrSI12_i4` calls into struct assignments in the
  lifter matched nothing new.
- Parked:
  - `082d43b8` family (8): range-checked table lookup; the original keeps `k` in `r3` across both arms and loads
    `mov #0,r0` outside the `bra` slot (8 variants: `short`/`int` `k`, nested `if`s, a ternary, a local table).


  - `0839556c` family (4): the original assigns the first argument `r9` among the callee-saved registers (store
    orders, references, a local base and two arguments as one `long long` tried).

  - `082e5798` (`appendMexicanNumberForms`, the Mexican twin of `082e2714` in `nav/SpanishNumberSpeech.cc` with the
    ordinal limit 12): 5 halfwords off; the original loads `mov #0,r13` just before the second number call, ours ahead
    of the first branch. Ruled out: named locals, `bool`/`short`/`unsigned` parameters, `-fno-gcse`, without
    `-fno-rerun-cse-after-loop`.
  - `082da4e8` (`appendPortugueseNumber`, called by `nav/PortugueseNumberSpeech.cc`): with `-fno-gcse` and one shared
    `ending` only registers differ; the original has ones in r10, tens in r8, ending in r9, ours r8, r9, r10. Ruled
    out: every declaration order of hundreds, tens, ones and ending.
  - `082cf9f0`, `082d1448` (phrase dispatch through a member pointer from `082cf95c`/`082d13d0`, `nav/navRussianPhrases.h`):
    5 off with the pair read through a union and the call written out; the original tests with `mov #1,r1; and r2,r1`,
    ours `mov r2,r0; and #1,r0`. Ruled out: `__complex__ int`, `long long`, a real member call, `-fno-regmove`.
  - `082d0370` (number to text: `joinedText(hundredsText(), tensText(), onesText())`, texts returned by value): only
    the frame differs, the original leaves an unused 152-byte slot between the tens and ones temporaries. Ruled out:
    by-value parameters, copy constructors and destructors on the text, casts and conditionals around each argument.
  - `082c1fb0` (counts distinct ids, `& 0xffff7ffe`, stops above 8): 23 off; the original walks `targets` with two
    pointers and masks the outer id once. Ruled out: `while`/`for`/`do` forms, an inline compare, loop flags.
  - `082c2ca4` (twin of `082c2bd0` in `nav/navVectorLists.cc`, no directions): 14 off; the original keeps the `0` for
    the last stack argument in r8 and compares the count with it. Ruled out: pointer walk, a null local.
  - `082c3078` (map point equality), `082c34a0` (sign post field text): 1 off each, one swapped `cmp/eq` operand pair
    and one swapped `mov`.
  - `082c8efc` (rotate the items not yet joined): 2 off, the original adds the base to the offset (`mov offset,r8; add
    items,r8`). Ruled out: `const` parameters, a reference or pointer to the item, a cast byte offset, `-fno-regmove`.
  - `082c3b04` (sign post parser init): 3 off, `mov r15,r14` comes six instructions earlier in the original. Ruled out:
    every order and chaining of the seven stores.
  - `082cc214` (get way info, twin of `082cc2c0` in `nav/navWayInfos.cc`): 6 off, `number` and `info` swap r8 and r9.
    Ruled out: `const` parameters, struct assignment, an early return, locals.
  - `082d1e20` (fill the maneuver copy, structs in `nav/navManeuverCopy.cc`): 9 off, the data pointer and the kept
    `memcpy` address swap r9 and r10. Ruled out: each store through `self` or through the data reference.
  - `082d2214` (maneuver distance, twin of the functions in `nav/navTargetDistance.cc`): 1 off, `tst r0,r0` of the
    zero way test sits in the delay slot of the branch before it in the original. Ruled out: the test orders, `goto`
    and nested forms, `-fno-gcse`, `-fno-thread-jumps`, `-fno-if-conversion`, `-fno-guess-branch-probability`.
  - `082ea8b4` (junction symbols, `nav/CRGJunctionSymbols.cc`): 8 off, all in the loop that counts the lane nibbles;
    the original counts in `r10` itself and shifts in `r0`. An inline count of a copy is closest. Ruled out: `for`,
    `while` and `do` forms, signed types, reference parameters.
  - `082d3214` (speech mode of a point, see `nav/navSpeedPointSearch.cc`): 24 off, the original keeps the result in
    `r0` and the mode in `r2`. Ruled out: a result variable, direct returns, `const` and `char` locals.
  - `082eee94` (looks for another way at the node, `nav/navLaneSearch.cc`): 6 off, the count and the kept address of
    `082947d2` swap r9 and r10. Ruled out: declaration orders, `count++` under an `&&`, one return, `-fno-regmove`.
  - `082c3368` (`maskPosition`, sign post calculator): 3 halfwords off; the original loads `mov #3,r1` later. Statement
    order and a mask helper do not move it.
  - `082c360c` (`describeSignPost`): about 35 off, only registers: r12 and r13 swapped, and the item address is
    `r12+r14` in the original.
  - `082c56fc` (`copyConstructManeuver`): 1 off, `mov r9,r3` is one instruction later than ours.
  - `082c4de0` (`combineKind`): only the last return differs. The original keeps two `mov #6` blocks (`bt` to the last
    one, `bt.s` with 5, `bra` with 6); every `if`, `||`, `?:`, `goto` and `switch` form merges them.
  - `082c544c` (`nextToCalculate`): about 20 off; the original holds the address of `s_maneuvers[2]` in r8 as a
    literal and 1468 in r10, ours reaches it through the array base.
  - `082c5d20` (`removeManeuver`): 7 off, load order of `#1` and of the passed length in r1 and r2.
  - `082c5e7c` (`removeCombined`): 3 off, `mov #0,r2` in a delay slot where ours reuses r0 as the zero.
  - `0832c45c` family (3): the original keeps `p` in `r8` and `p + 8` in `r9` with a branchy return (6 variants).
  - `08106068` family (5): CHBTrace builder with a field at `m + 56 + 120`; a laundered `d = m + 56` and an `r8`
    pin give everything but the order of the two copies of `r0` (`mov r0,r8` comes first in the original; 9
    variants).
  - `082d0890`, `082d0d84` (`famlo_n` shape with six cases over four blocks), `082207b8` (`famlo_y`), `08082cb8`
    (`famlo_zm`): not diffed.
  - Skipped: functions starting at `A-4` (`0805f8d4` family of 40, `0820dd66`), static initializers (`080b3b40`,
    `081820b8`, `083276fc`).

- `082caf38` (reads a crossing from the route): all blocks and calls are known, frame and stack slots agree. The original keeps the
  reader object in `r13` and the route position on the stack; ours does the reverse as soon as the address of the tree's own way gets
  its slot, without that slot 228 lines differ. Separate counters for the tree and the way loops and `short` helpers are needed.
  A later draft gets the reader into `r13` with the frame intact, about 360 lines left: one `position` for all three loops, a
  pointer walk in the first fork loop, a `lanesOf(&m_tree.m_way)` helper in both switches, a `bool isRoad` in the two arm loops,
  sequential `if`s for `from` and the flag test written out as `(m_flags & 7168) == 5120`. Reader and position are one reference
  apart in the allocator. Left: the value of `start` in `r0` against `r1`, slot address forms, the argument order of the counter
  way read, the way id as a direct member and the first `to` kind test, which the original branches on.
- `082c0418` (what the cluster shows as speed display): about 19 instructions left. At the entry the original computes the index
  address, the flags address and the mask before the mask test; in the totals switch cases 1 and 2 go through a second pointer
  register (`r11`) beside `r10`. Closest with an inline `isPendingAt(&s_flags, &status->m_index)`, a `data` pointer for the
  function and an inline `setTotal`.
- `082c124c` (speed collection of a way): only the conversion of the byte angle differs. The original keeps the angle in `r4` and
  copies it to `r1` before the shift, ours has it in `r1`; one store goes through `r14` against `r8`. Helper forms change nothing.
- `082c09dc` (arrows of a lane): the original keeps `flags` in `r13` and spills `arrows`, ours the reverse, and
  `(kind == 2) & (turning != 0)` has an extra `extu.b`.
- `082d3398` (rest areas along the route): the original keeps id and direction in `r12`/`r13` and spills the entry and exit
  fields; ours the reverse, with one more spill slot.
- `082ca098` (entrance way of a cross): blocks and calls agree; reloads take `r0`/`r7` where the original takes `r1`-`r3`, and the
  members at 52 and 54 of the best way are addressed in other steps. The walk object needs 48 unused bytes for the frame size.
  Ruled out: `short` against `int` locals, a by-value struct argument, a pointer to the best way.
- `082ef9e8` (joins the marks of two lane sets): the set is spilled where the original keeps it in `r12`, the index lands in `r12` instead
  of `r13` and the frame is 48 instead of 44. Ruled out: `const` parameters, every order of the declarations, split tests, `i + 1`
  instead of a named next index.
- `082ca694` (drops oncoming ways of a cross): 3 of 4 functions of the family match (`zfCounterWays.cc`). Code agrees with one index for both loops and
  `isSet`/`kindOf` helpers; the registers do not: the original has `&cross->m_way` in `r8`, ours in `r13` because it lives on into the last loop. Draft `out/drafts/082ca694.cc`: gcse (off: the registers agree) merges the `&cross->m_way` of the last loop with the local of the first block only while one computation reaches it. With a `way` local for the first block and `&cross->m_way.m_id` written out in the shifted branch two reach the loop, the address is computed again there and all callee-saved registers and the first 190 lines agree. Left: the firmware hoists both `cross + 24` and `cross + 108` out of the last loop and reads the flags through them, ours hoists only the first (inline `isMotorway(const SCrossWay *)` per test; one helper taking both is worse). The pair test is an inline `isBoth(first != 0, second != 0)`, and the trace reads `cross->m_way.m_id`.
- `082cc558` (oncoming flag of a cross): 7 lines left, all in the loop test `i >= 0 && sides != 3`: the shifted sign and the comparison sit in
  each other's registers and `mov r11,r1` is not pulled into two delay slots. It takes a `const` tree pointer and an `int` index stepped with
  `i = (short)(i - 1)` or a `short` one with the test in a helper.

## Car CDEF handlers

- Shapes that matched: each getter value computed into a local before the virtual listener call; far service fields
  read through inline `const int &` accessors (`mov.w #K,r0; mov.l @(r0,rN)` per field, where plain members share an
  `add` base); a `CVMValue` returned by value bound to a `const CVMValue &` keeps the virtual call; byte compares of
  several fields merge into one masked word compare when written as `a.x != b.x || ...` in the `if` itself.
- Parked: `0887e638`, `0887e744` (`c = this->f548 (f544); if (c) c->vt[15](c); else 0887e5bc (0887e67c)(this, 3 by
  reference, this + 0x4fc);`): the firmware keeps `this` in r2 and copies it to r6 for the third argument, ours puts it
  in r6 from the start. A local `this` copy, an inline helper, `(char *)this + 0x4fc` and no `c` local give the same.
  Also ruled out: the third argument as a real member by reference, through a reference or pointer local, an inline
  getter, a base class at `+0x4fc` passed as `*this`, a static callee taking `this`, a `const int` local for the 3, an
  early `return`. The callees are `ViewResult2nd`/`ViewResult(const int &, const T &)`. In ours expand loads `r4 = this`
  first and combine folds the data address into the `r6` load after it, so `this` dies there and is tied to r6; the
  firmware needs the `r6` value set while `this` is still live. A reference or pointer local declared inside the `else`
  arm, an inline `data()` getter, an `int` local for the 3 and a `self` copy are all folded back the same way.
  Retry 881ex: the initial RTL is `P = this + 0x4fc; r4 = this; r5 = &temp; r6 = P`. Ours folds `P` into the `r6`
  load, so `this` dies there and global-alloc gives it r6; in the firmware `P` itself was tied to r6, which is then live
  while `this` is, so `this` took r2. So combine was refused for `P`: a second use of it, or a set it cannot move.
  Ruled out: the address taken before the test (it is then computed there), a pointer assigned in both arms, the
  `second()` getter, an early `return` with `const` locals, the arms the other way round, a conditional expression.
- Parked: `08874414` (`CCarServicePresCtrl` constructor; bases at 0, 20, 0x1a0 (named "OnOffPresCtrl", second vptr
  at 0x1b0), 0x1bc, 0x1cc, 0x1dc, 0x1ec, 0x1fc as in `car/CCarServicePresCtrl_dtor.cc`; models at 0x20c/0x210/0x214
  from 087ea540/08874308/0884d544 with the `+0x1cc` listener, nine zero words, zero 0x23c/0x240, persistence and key
  panel handles from 0871951c/0870814c, zero timers, two zero bytes at 0x258; trace d_09cff054; eleven listeners as
  the destructor removes them; `if (!p) trace.error("mSPHPersistenceProxyPtr is NULL") else p->087195f0(0x80000001,
  +0x1bc)`; speed 087081d8(0xc0000000/0xc0000001, +0x1ec); two `new` 16-byte timers (08094968, `+0x1dc`);
  08872a14(this, 500); 0871d9ac(+0x1a0, 0xc0000003, 1)). The persistence handle read into a local first gives the
  `r4` test. With `-fno-cse-skip-blocks -fno-cse-follow-jumps` everything but the second timer store matches (ours
  recomputes `this + 0x23c` for it, the firmware keeps r10 from the speed calls); without them cse carries
  `this + 0x1bc` from the vptr store into the `else` arm and the allocation differs from the first instruction.
  Pointer-copy conversions in the arm, the speed calls, the timers or `notify` and a second `if (p)` test don't
  cut it.
  Retry 881 (written again: base constructors in class order with `CCarServiceTwo(name)`, the three models, nine
  zero members, the handles and timers in the initialiser list; `-fcheck-new` for the two timers; same result,
  136 lines with the normal flags, the second timer store with both flags off). What the firmware needs: the
  handle load on the constructor's own cse path (it uses the spilled `this + 0x23c` of the initialiser list), the
  `else` arm not followed (a taken branch is followed when its label has one use and a barrier before it, a
  skipped block otherwise), and the timers' skipped-block paths kept (the second store shares `r10`). Ruled out
  too: the arm wrapped in `for (;;) { ...; break; }` or `switch`, the member instead of a local, `self` declared
  before the `if`, `&& this != 0`, and a null-checked conversion to the speed listener in front of the `if`
  (leaves `tst r13,r13`).
- `0887a1d4`, `0887a200`, `0887b710`, `0887d1cc`, `0887d1f4`, `0887d62c`, `0887ec60`, `0887ed24`, `0887f08c` are
  `CAddressbookPresCtrl` code (0x8879d18 up), in `bt/CAddressbookPresCtrl_dtor.cc` and `bt/addressbook*.cc`.

- `COnOffFSMHandler` (`car/COnOffFSMHandler.h`): the FSM data at `+56` (`m_data`, flag names from the
  `FUN_088e4368` attribute dump) is read and written through its inline `const int &` accessors where the firmware
  keeps the `+56` base, plainly where it folds; constant stores the firmware schedules into the destructor's delay
  slot go through those setters too.
- `CDomain*` (`car/CDomains.h`, one source per startup domain): `construct` clears the package list with a zero of its own,
  pinned to `r1` in `CPackageIdList::clear()`; as a plain temporary cse shares it with the `packages.insert(id, 0)` zeros.
  || m_288)`, trace all three): the firmware forms the `m_data` base (`mov r10,r3`, `add #56,r3` in the first test's
  delay slot) before `any = 0` in r7; ours computes `any` into r3 first, or merges the tests with `or` once the
  fields are not read through accessors. `int`/`bool` locals, `?:`, `||`, data setters taking both fields and a
  data reference or pointer local don't give it.
  registers differ, the firmware keeps the shared `1` in r9 and `operator[]`'s address in r10, ours the reverse. An
  `unsigned char`/`int`/`bool` local for the 1, a data reference and passing the 1 to the later write don't swap them.

- Skipped: `088e75d4` (`~CDomainSupportPackage` D1): the function starts at `088e75d0`, so the entry has to move first.
- Parked: `088ddb58` (`CStarterHandler` package state scan: per package `devctl(0xc3100507)`, then for each
  listener of `listeners.find(i)` the change test, trace and `packageStateChanged(i, info->state == 2)`): one extra
  `extu.b r1,r1` is left. `int state = 0;` at function scope gives the two zeros at entry, `int started = info->state == 2`
  tested as `started == 1` gives the `cmp/pl`, and `((started == 1) & (state != 1)) || (((started != 1) & (state == 1)) != 0)`
  the rest; `!= 0` on the first half too drops the `extu.b` but folds `and; tst` into one `tst`. Result variables, inline
  helpers, variable types, about 700 spellings of the first half and single flags don't give `and; tst` alone.
  Retry: 54 more forms of the first half (operands in place, named `int` and `bool` halves, `> 0`, which gives
  `cmp/pl` for the state test too) ruled out.
- `COnOffPresCtrl` (`car/COnOffPresCtrl.h`): the class layout shared by the `COnOffPresCtrl_*.cc` units: 23 direct
  bases (vtable group `0x96a69f0`, the `COnOffProxy` MOST client at `+748` has its second vptr at `+764`), the
  proxies from `+1140`, the FSM at `+1204`. The pointer at `+1140` is the `COnOffDevCtrl` (`worker`, read as
  `devCtrlStatus` for its attributes), `+1184` the car service (`request(id, client)` with the `CCarServiceClient`
  base at `+1040`). Constructor `088db450`, destructors `088daf9c` (complete) and `088da96c` (deleting) are in
  `COnOffPresCtrl_ctor.cc`. `COnOffPresCtrl_kombi.cc` still declares its own view of the class; its date/time at
  `+2028`/`+2032` are the header's `date`/`time`, and its `clockActive`/`timeValid`/`dateValid` at `+2040..2048`
  the header's `networkPending`/`networkUp`/`networkReady`.
- Parked: `088dbebc` (`COnOffPresCtrl` persistence response switch on `0x80000000..5` by key): only the `KeyHwInfo` case
  differs: `&hwIndex`/`&variant` are in r11/r9 in the firmware, r9/r11 in ours, and the `hwIndex` load is one line early.
  Known shapes: a free function on `self`; `value` set in both the error and the read branch and tested after the join
  (else `&self->broker` is shared); `if (mode == 0 && ..) {} if (mode != 0 && ..) {}` in sequence; a `CPersistencySysListener *`
  local before `0903053c`, which returns int; `struct stat` declared for the whole case and again inside the mount branch;
  `variant` a reference bound first, `dataAt(0)` through a byte local, the high byte as `unsigned short` of a signed char.
  Ruled out: 2,400 orders and types of those references and locals.

## Round mmi-r3 (0x846fdd4-0x86dab70, `famr3/`, `tools/famtpl/famr3_*.in`, `tools/genviewlistctor.py`)

- Matched with `genfamily.py` templates (table accessors, pin checks, view destructors over member lists, view list
  loops), `hmioslift.py` (`famr3/oslift_*.c`), `gendtormembers.py`, and `genviewlistctor.py` for constructors of views
  on the `08c60388` base with list members from `0x1b8` and four list inits at `0x178`-`0x19c`.
- Parked:
  - `0868cc64` family (4): the original branches `bf good; mov #0,r0; bra end`, ours `bt.s end` (13 return shapes and
    a `bool` check tried).
  - `086d556c`: the original keeps `this` in `r10` and the string in `r9`, ours `r9`/`r8` (3 shapes).
  - `086cf8b0`: the `z8` variant did not match, not diffed.
  - Skipped: `085f5834` family (4), the shape of the parked `08106068`.
## Round mmi-r4 (0x86dab70-0x89b3218, `famr4/`, `tools/famtpl/famr4_*.in`)

- Candidates: the 3219 functions of the range still in asm and not named in this file. `twinblock.py --imm`,
  `gendtormembers.py` and every older template found nothing new here.
- Templates: timer-expiry handlers with a `const int &` vcall (`tmr`), the diagnosis register setters behind
  `tr(self, k, msg, f); if (m36 == 1 && f == 1)` (`bitset`, `clamp`, `onoff`, `mode3`, `diagb`, `diagc`), the
  errno retry wrappers around libc calls (`retry`: up to 100 tries, a 100 ms sleep and a log line every tenth, the
  argument count and the failure test read from the asm through `INS`), `new` plus constructor and list add
  (`newadd`, `newadd1`, `newadd1r`), a call with two `CHBString` temporaries (`strcall`) and destructors of classes
  with two or three bases that delete two members (`dtor2`, `dtor3`).
- `genfamily.py` exposes the instruction texts as `INS`, for templates whose shape varies with the member
  (argument counts, `ret == -1`/`ret != 0`/`ret == 0`, `D0`/`D1` by a trailing `jmp`).
## Round mmi-r7 (0x08f33a5c-0x0915a0cc, `famr7/`, `tools/famtpl/r7_*.in`, `tools/genlistdtor.py`)

- `genfamily.py` templates over clusters of two or more: null-checked member resets, a dispatcher with error 73,
  IRC message sends, int array equality, trace-wrapped vcall handle dispatchers, view constructors adding fifteen
  `const unsigned short &` members, `new X(v)` plus vcall, CHBString returns by value and a switch converter with a
  trace default. Older templates (`f76`, `f77`, `fam20_ins2`, `fam20_msgset`, `fam20_swapeq1`, `famlo_k`) matched
  more in this range.
- `tools/genlistdtor.py` generates destructors of classes holding N pointer lists (per list, delete the elements
  from the back through one shared `int i`, then tail-call the base) and the matching release functions; the
  deleting destructors build with default flags, the complete ones with `-fno-optimize-sibling-calls`.
- `hmioslift.py` over the remaining candidates, template matches dropped with `osdrop.py` (`famr7/oslift_nosib.c`);
  `liftauto.py` added one (`famr7/liftCalls.cc`). `gendtormembers.py`, `genstaticany.py`, `genfsmarms.py` and
  `genbssobj.py` matched nothing here.
- Parked:
  - The MOST function constructors calling `080ab738`/`084f4cc0`/`08098884` do not match as lifted C (zero register,
    order of the `@8` stores) but do as real classes with the items as members (`most/CMost{Telephone,Microphone,Mme,
    ObjectPush,Phonebook}Functions.cc`, 58 constructors).
  - `0900ed0c`, `090112c0` (telephone text properties storing `&m_item` at both `+0xf0` and `+0xec`): the original
    computes `this + 0xbc` into `r8` before the item constructor call, ours into `r1` after it. Ruled out: two plain
    stores, a chained assignment, a copy from `m_parameter`, a pointer local.
  - `08f43f28` family (3): parameter register assignment (4 variants).
  - `08f71310` family (3): `(p != 0) & (name != 0)` gives `and` plus `extu.b` where the original has `tst r1,r2`
    (6 variants).
  - `09039a50` family (3): the original keeps `this` in `r8` instead of reusing it.
  - `0904cd4c` (pool load scheduled into the prologue); `08f46648` (`-1` path layout).
  - `09149030` (switch misdecoded in the asm tree, skipped).
## Round mmi-r8 (0x915a0cc and up, `famtop/`, `tools/famtpl/top_*.in`)

- Matched 182: the 0x9229000-0x923c000 query/record module by hand (query calls and response handlers, record
  checks, listener replies through vtable slots, mutex getters) with its repeated shapes as templates (`top_geo*`,
  `top_trq*`, `top_bp*`, record constructors and complete/deleting destructors, `top_sctor`), four jump-table
  dispatchers (`eventDispatch.cc`), and the float code above 0x9248000: LUT converters to float/double through
  `0804bc10`/`0804b3a4`/`0804be40`/`0804bf90`, double-to-short converters, `V2`/`V3` operators (`vectorOps.cc`),
  the 16.16 `Fixed` class (`fixedPoint.cc`) and float field accessors.
- Record destructors: the complete one needs `-fno-optimize-sibling-calls`, the deleting one normal flags (its
  `delete` is a sibcall).
- Parked:
  - `092d546c` family (6, and `092747ac` 5 with 8-byte elements): binary search returning `lo`; all matches but the
    second compare's `bf`: GCC fills its slot with the loop's `cmp/pl` from the target, the original leaves it
    unfilled (32 forms).
  - `09229394`: the handle's zero comes from a fresh `mov #0`, ours reuses the result register (6 orders).
  - `0922e288`, `09232e5c`: lock, optional out, read, unlock; the original rematerialises `self + 0x94` for the
    unlock, ours keeps it (or the constant) in a register. With `-fno-cse-skip-blocks` only `09232e5c`'s `bt.s`
    slot differs. `0922fc18`, the same getter with an early return, matches as written.
  - `09234a94`: `top_sctor` with two more stores and no `info`; GCC loads the trace argument above the zero stores
    (7 store orders).
  - `09211a04` (`CPDeviceAudiNetworkMasterImpl::onFBlockKeys`, class in `most/`): copies up to 40 `m_key`s of a copied
    `CFBlockKeyList` into a local array. All matches but the loop index scaled in r2 (ours r0) and the list address
    kept in r10 for the destructor. Ruled out: reference, pointer and struct-copy locals, `keys` in the outer block.
  - `09210f30` (`CNetworkMasterDevice::init`, class in `most/CNetworkMasterDevice.cc`): all matches but the registers
    of the constants in the last seven stores (`+175 = 2, +168 = 1, +176 = 4, +177 = 0, +172 = 2, +173 = 4, +174 = 0`;
    the original has 2, 1, 4, 0 in r7, r1, r2, r3). Ruled out: 330 store orders, inline setters, named constants.
  - `0923e6a0` (array window text search over `m_records[row].parameters()[column - 1]`): matches but the address of
    the window's tag (`entry + 8`): ours computes it once and spills it (frame 36), the original computes it at both uses.
    Ruled out: accessors, inline helpers, a second pointer or reference, a nested struct.
  - `0922b34c` (BSS_GAP history reply: "data" list of name, hex byte, hex byte): matches up to the virtual call with
    `rc ? 0 : entries, rc ? 0 : count` as arguments. There our jump bypass pass joins the two `rc` tests; the original
    keeps both. Ruled out: declaration orders, mixed ternary directions, casts, `do/while (0)`, a reference temporary, `if/else` calls.
  - `0922d204` (`Ctemicbluetoothdiagnoseapi::onExecute`, class in `gcf/Ctemicbluetoothdiagnoseapi.h`): `onOpen` with a
    string-list loop and the send after the append `if`/`else`. The list's zero is an `int rc = 0` that also takes
    call results; all matches but `gcf` and `ok` swapped in r11/r12 (priorities 0.125 and 0.129). Ruled out: every
    subset of calls through `rc`, declaration orders, `if (!gcf)` first, `i` and `count` spellings.
  - `0922cfdc` (`respIntegrityVersionRead`, same class): 5 delay-slot lines; the original fills the `bt` of the
    second entry's null test and leaves the one of its value open, ours the reverse. Ruled out: nested `if`s, `continue`,
    an inverted condition, `fv` reused for the second entry.
  - `0923764c`, `092378b4` (`Ctemicphoneapi::respNetworkOperator`, `respVoiceMailNumber`): all matches but the
    scheduling of the trace constructor's `mov r10,r4` against the last zero store (4 lines). Ruled out: `char[1]`
    and `char[2]` empties, declaration orders, barriers, a pinned trace pointer, a second `r0` local. The other
    replies of `gcf/Ctemicphoneapi_responses.cc` match with the zero in an `r0` local.
  - `09239ce4` (`Ctemicphoneapi::onCallWaiting`): `onCLIR` with a list value. With both zeroes from an `r0` local,
    declared before `cmd` and an empty `asm` on it between them, only the trace argument's load lands one line late.
    `actionName` needs a live length over 153 insns to lose `r13` to the string destructor's address.
  - `0923fe4c` (array window abort acknowledge): only the stack slots differ: the original gives the two
    `CHBParaTag sender` objects separate slots (frame 80), ours shares one (frame 56). Ruled out: early return,
    inline functions for either or both arms, `switch`, inverted condition, reference temporaries, `?:`.
  - `085669b8` (`MapPresCtrl::requestViewFreeze`, class in `nav/MapPresCtrl.h`): all matches but the slot of the
    `view == m_viewIndices[0]` branch: the original fills it with the else arm's `mov #0,r6` (a needless last
    argument of the warning), ours with `mov r14,r4` of the first arm. Ruled out: named and by-reference operands,
    `__builtin_expect`, `switch`, argument types, eleven flags.
    Retry: an `int error = 0;` local as the warning argument, declared before the test, before the trace object or before
    `trace.info`, leaves the slot as it is; 38 flags and 30 branch weights too.
  - `08577e4c` (`CSPHNavAudiNG3Impl::checkRouteData`): only r8/r9 swapped (`this` and `this + 2492`). Ruled out: loop forms,
    local order, a zero local, 14 flag variants.
    Retry from a fresh draft: needs `unsigned char i = 0` before the trace (its zero is stored as the reset index), a
    local for the copy's current index and `critical` for the wrong index. Ruled out too: a `const` local, `count()`,
    a reference to the index, a chained assignment, a `this` alias, the inverted compare, a `while` loop and
    `__builtin_expect` on the three conditions (18 combinations).
  - `085802a8` (`CPNavDBChecker::errorBits`): the original spills the result and keeps `isFound` in `r13`, ours the reverse.
    With a reference bound to the result only its return differs (loaded before the trace destructor). Ruled out: flag
    types, scopes and tests, `?:`, `volatile`, casts, a union. Retry: with
    the reference the two differences are the packet's bits copied through `r1` (original `r0`) and the result loaded
    to `r8` before the destructor; the original reads its slot after it, so the slot is not address-taken there (the
    load is a reload of an equivalent memory). Declaration order of `bits`/`isFound` and a late `bits = 32` are worse.
  - `085814b4` (`CPNavDBChecker::finishFinalize`): the search for the previous packet tests `0 >= count` with its own zero and
    ends in `mov #-1` on the index itself; ours goes through the return register. Ruled out: an inline function by value and
    by reference, `goto`, a loop with the index tested after it.
    Retry: the firmware also keeps `this` in a stack slot and the index in `r12` (not by reference) and computes `this + 76`
    again in every block; a draft rebuilt against the current headers is 257 lines off, so the loop shape is still unknown.
  - `08560ca8` (`MapPresCtrl::responseShowLandmark(int objectId, float aspectRatio)`, virtual at 364): the original
    saves `r10` without using it and keeps `this` in `r11`. Ruled out: copies of each parameter, a reference.
    Retry: `register int keep __asm__("r10"); __asm__ ("" : "+r" (objectId) : "r" (keep));` as the first statement gives
    every register and leaves one pair: the firmware has `mov r14,r4` in the delay slot of the trace constructor call and
    the parameter store `fmov fr5,@r8` before it, ours the other way round (sched2 issues `r4 = r14` together with
    `add #4,r8`, so the store is the nearest candidate for the slot). `float ratio = aspectRatio;` before the trace gives
    that order but keeps the copy in `fr12`. Ruled out: the closing-use and `"=r"` forms of the dummy (they also swap the
    `fmov @r8,fr1` and `mov r9,r6` pair), a volatile barrier, the dummy after the constructor or tied to `this`,
    `-fno-omit-frame-pointer`, `-fcheck-new`, a reference or pointer to the ratio declared first, a trace reference.
  - `0856f3e8` (`CPNavAudiNG3AppADRSM::processEvent`, class in `nav/CPNavAudiNG3App.h`): only the string load and
    `mov r14,r4` after the second `status == 2` test are swapped, which also turns its `bf.s` into a `bf`. Ruled out on retry: the test as nested `if`, as early `return` and through a
    local, and `-fno-regmove`, `-fno-cse-follow-jumps`, `-fno-if-conversion`, `-fno-thread-jumps`.
  - `0858d218` (`CPNavUpdateCtrl`, class in `nav/CPNavUpdateCtrl.h`): only `r8` and `r10` are swapped between the
    `hasAciosDbIni` result and `&m_foundPaths`. Reference locals, declaration order and the usual flags do not move them.
    Retry: the result's register is the zero stored to the error bits. Ruled out: the call inside the `if`, `bool`,
    `const` and `unsigned` results, the result written as the stored bits or the list index, both store orders,
    `count()`/`count() > 0` tests and `__builtin_expect` on the three conditions.
  - `09236508` (`Ctemicphoneapi::getCallList`): right size and registers with 16 `r0` zeroes, `calls = 0` just before
    the trace and a non-builtin `strcmp`; loops `fv = list->value, i = 0; fv && i < nameCount`. In every loop but the
    first the original loads `nameCount` into `r2` before the `fv` test and fills the `bt.s` slot with it. Ruled out:
    `while`, `do`, scoped counters, swapped tests, 30 flags.
  - `092ad074`, `092ad08c`, `09255f98`: float member copies; GCC moves the first load above the `r14`/`pr` pushes.
  - `0936bba4`, `09275f3c`: float stores at two offsets the original reaches from a second base register
    (`mov r4,r1; add #16,r4; add #12,r1`), ours walks one pointer. `0932ce24` and `0932cf28` had the same and match
    with the matrix elements written through an inline `float &at(row, column)`.
  - `V2` `operator-`/`operator==` (`09275ddc`, `09275f04`): the original loads the right operand first; 3 to 7 lines
    apart after about 12 forms. The `V3` ones matched with `m_x - other.x()` (`CG3DVector3D.cc`).
  - Skipped: mid-function entries (`0925641a` family of 12, `09256232` family of 6, `092e0e02`, `09375fc8`,
    `093c6994`, `093c76b0`), unmatched `add #-4,r15` (`0922cae4`),
    calls to odd addresses (`092e0f74`, `092f4ee4`),
    static-initialiser glue (`09211128`, `0921746c`), a mid-function start (`0923fc74`).

## Telephony and browser media, 0x8820000-0x883ffff

- `CBthsHmiCtrl`, `CBthsPhoneBook`, `CBthsSms`, `CASWDLBthsUpdate`, `CBrowserMediaMgr`, `CBrowserConfig` and the browser
  mount job are real classes (`bt/CBthsHmiCtrlClass.h`, `bt/CBthsPhoneBook.h`, `browser/CBrowserMediaMgr.h`). The api is
  reached as `m_ctrl->m_access.api()`; data stubs hand out a value by reference and its state (2 is valid) through an
  `int &`.
- Parked:
  - `08825b40` (`CBthsHmiCtrl::onReadIMEI`): one spot left. With `const unsigned char &id = m_access.m_bthsId` for the
    first three traces, `int type = 0; if (m_btStub.data().deviceTypeState() == 2) type = m_btStub.data().deviceType();`
    (not a ternary: the skipped block lets cse reach the later traces, which gives `trace.info` in r10 at the last one
    and the single load of the data pointer), a `known` flag with `if (!known) imei = invalidImei`, and `imei` assigned
    directly (a `CHBString &out` local hands r11 to the destructor), only the second `data + 124` differs: the firmware
    computes it again in r1 for the address state, ours keeps the first in r3. Ruled out for that: a `const int &`
    getter for either state (the load becomes r0-indexed), one `const CBtData &data` or a pointer assigned twice, a
    state local reused or read early, inline helpers for the type and the address test, nested `if`s, `goto`,
    `2 == x`, the string declared after the data or the type, `do while (0)`/`for (;;)`/`switch` wrappers,
    `-fno-gcse` and the cse block flags.
  - `08831a60` (`CSWDLBthsClient` constructor): calls and stores right, 83 lines of register allocation; the firmware
    spills `device` and `version` and keeps `this + 280` in r9, ours spills `this + 280`. Best form: `new
    CASWDLBthsUpdate` into a local before the member. Ruled out: member initialiser order, sub-structs, trace pointer,
    copies of `version`, `-fcheck-new`.

## Tuner presentation controllers and telephony (0x8990000-0x89affff)

- `089995fc` (`CTelephonyActionHandlerImpl::check_lockState`): in the `else` path the original reloads the device's status
  pointer from `m_device`, ours keeps it from the first test. A `volatile` read of the pointer in both blocks leaves only the
  schedule of the validity load. Ruled out: device and status locals and references, getters, reassigned status pointer.
  Retry 881e: the first test is `(attachValidity == 2) & (attachState == 6)` on two `int` locals (`movt`, `movt`, `and`,
  no `extu.b`), the lock code mode an `if`/`else if` chain, the invalid arm an `else` with `return` at the end. With the
  status pointer read once per arm through a `volatile CTelephonyDevice *` cast, 6 lines are left: the original loads the
  validity into `r2`, compares, then copies it to `r11` (`mov r2,r11`) ahead of the hoisted `trace.info` address; ours
  loads it into `r11`. Ruled out: a second validity variable, the test on the member, a `const int &`, an enum type, a
  by-value inline reader, flag variables for the first test (they reload the device as well), a device or phone local,
  all `getStatus()`/`getDevice()` combinations (same code as the members).
  The copy in `r11` has one use: it is the `2` stored for `requestLockCode(1, 2)` (cse takes the register known to
  equal 2 on that path). So the original has the loaded validity (`r2`, dies at the test) and a second register that
  lives to the third call; ours has one. Also ruled out: the assignment inside the condition (19 lines), a comma
  expression reading both fields in the condition, a `volatile` validity, an unused copy.
  Retry 881ex: `requestLockCode` takes both arguments by `const int &`, and cse fills all three calls' temporaries
  from registers known to hold the value (0 and 1 from the mode test, 1 from the switch's bit mask, 2 from the validity),
  so the `r11` copy is not written in the source as an argument. Ruled out: the validity variable passed instead of
  the 2 (it is then homed in the slot at once), `unsigned`/`long`/enum/`short`/`unsigned char` variables passed through
  a converted temporary (`short` gives `exts.w r2,r11` before the compare, the nearest form), a second read of the
  member in the test, at the call or at the top of the valid arm, a `mode` variable assigned from the tested one
  inside the arm (cse stores the tested one, the copy dies). A plain copy made after the compare cannot survive cse
  and gcse's copy propagation, so the firmware's second register comes from something that is not a copy when they
  run. The same shape is parked in `088d6518`/`088d6e58`.

- `0899bcec`: the layout entry starts two instructions into `CSuppServicesActionHandlerImpl`'s reset method at `0899bce8`
  (`m_services` load and the zero belong to it), so it has no source of its own.
- `089aa1d4` (`CTTSPresCtrl::initTTS`): the original keeps a zero in a saved register (`mov #0,r12`) from before the device
  check and uses it for the `funcJobAdd` value and `m_currentParameter = 0`; ours loads `mov #0,r1` for the first and takes
  the `isEmpty()` flag for the second. The rest of the function is identical (early `return`s, `!(validity == 2 &&
  getConnectionState() == 2)`, the 2 of `TTSJOB_VALUE_NONE` taken from the state register by cse). Ruled out: a zero
  local (int, pointer, declared at three places; constant propagation removes it again), an int connected flag in six
  shapes, an inline helper. With a zero local used at both
  places every other register already matches, but the local keeps its constant equivalence, gets no hard register
  and is loaded again at each use; the firmware's zero is a pseudo that lost the equivalence (set twice or not from a
  constant). Also ruled out: `register`, `unsigned`, a pointer local, an inline returning the zero, an inline around
  `funcJobAdd`, a state local set to 0 and then to the connection state, int and bool flags set before the warning.
- `089abde8`: static-initialiser glue of the audio handler source, skipped.
- **`089a1680`** (`CPhonebookDeviceClient::responseSwitch`): the firmware keeps the address of `CHBTrace::info` in r8
  across the four `m_storages[i] ==` tests and calls through it again, ours reloads it; `j` is compared and
  `replaced = 1` is set through r2. Ruled out: `||`, inverted `&&` with swapped blocks, `continue`, a stored flag,
  split `if`s, both orders of the loop locals, a ternary chain, an `else if` chain, nested `if`s, a `while` loop and
  a `break` out of the tests. The `||` form matches everything else.
  Cause, from the dumps: classic gcse makes the simulated-storage trace call use the pseudo of the first trace call's
  address (`Replacing the source in insn 212 with reg 189`), as in the firmware, but ours also replaces the address of
  the "replaced" trace inside the `j` loop (insn 288). That stretches the pseudo over the loop (4 refs, 156 insns), it
  loses its register and reload loads the address at every use. In the firmware the loop's trace loads its own address,
  so a second computation of that address must reach it, or it is not available on one path into the loop.
  `-fno-gcse` is not it (33 lines). Draft (16 lines): `out/drafts/retry881ex/CPhonebookDeviceClient_switch.cc`.
- AM/FM tuner presentation control (`tuner/CAMFMTunerPresCtrl.h`), parked:
  - `087de7f8` (field strength status): register allocation only. The original spills half the station count to
    `@(8,r14)` and keeps the `0x43c` base in `r13`, ours the other way round (all local declaration orders).
    Retry: Written again from the matched frequency twin (out of tree); best 87 lines with `&&` and
    `m_diagPollingStatus = numberStatus`; nested ifs, early returns, const/reference locals all keep `stub` in a frame
    slot instead of r13.
  - `087deb98` (device station to station, 6 of 92 halfwords): matches with an HD state object (`isOn()`,
    `isScrolling()`), the name as `isTrafficName(..) == 1 ? hbNoString : device.name`, all arguments as locals and
    `int value = isOn() ? subChannel : 0; const unsigned char subChannel = value;`, except that the value takes `r5` (the
    register of the narrowed copy) instead of `r1`. A `short` value gives `r1` but adds one `exts.w`. Ruled out: getters,
    `if`/`else`, a reused variable, enum, struct and 64-bit values.
    Retry: the original also loads the HD state byte again after the value's join (`mov.b @r10,r0`) and keeps
    `mov #0,r1` although `r1` is zero on that path, so its cse block ends at the join; ours reads the byte once in
    every form. `int value = state.isOn(); if (value) value = device.subChannel; else value = 0;` (or the same through
    an `int &` out parameter of an inline) gives `r1` and `extu.b r1,r5` but drops the `mov #0` (24 lines). Ruled out
    too: an inline returning the value as `int` or `unsigned char`, a `const int` narrowing helper, a value local read
    through `const int &` (keeps the `mov #0`, copies the byte from a register), a wrapper struct, a `volatile` byte,
    an inline `set` wrapper, and the arguments written in the call (8 bytes shorter).
  - `087e0eb4` (constructor): the base constructors, vtables, initialiser list and the calls match; the original keeps
    the `0x4fc` member base in `r11` from the initialiser list to the timers and loads `0x47c` again at the fourth
    assert, ours loads `0x4fc` again at the fifth. Needs `-fcheck-new`; `if (!x) if (!x) assert` on the second or third
    assert ends the cse path there. Ruled out: doubled tests on every assert and timer, `-fno-gcse`, branches in the
    initialisers.
  - `087e31e4` (waveband info, 10 of 218): only `isEnabled` and the list append address swap `r12`/`r13`. Both have five
    uses; ours gives the append address the shorter life by one instruction (the `1000` load between the two sets).
    Ruled out: field orders, `stub` or the list bound earlier, per-band references.
- Parked: `087d3ae4` (`CPMMEBaseDBLCtrl::vcSelectList`, 33 of 576): only the reload registers are one step off, from the
  `start = 0` store on and again after the `index < 0` arm, with `start`, `count` and `flags` declared before the list;
  with the list first (as the original calls its constructor first) 85 differ. The original seems to pick the zero's
  register before the slot address. Ruled out: the other declaration orders, `?:` or `switch` for the flags, `count` as
  `int`, forms of the index check. Retried from the matched recorder twin `087a33fc` (same loop body, flags as
  `flags | (v.toInt() == 0 ? 4 : 0)` and `entry.flags |= v.toInt() == 0 ? 0 : 2`): everything from `0x87d3b90` on
  matches, the list declared first. What is left is the head: the original stores `flags = 0` through `r1` before it
  loads `view` (ours loads `view` first and uses `r2`), loads 16 into `r3` (ours `r1`) and reloads `result` from its slot
  for `r4` of the `rowCount()` call and of the first `row()` call (ours keeps it in `r2`/`r3`). The twin has the other
  form in the firmware too, with `flags` in the slot below `count`; here `count` is below `flags`. Also ruled out:
  `count` initialised to 0, `index = flags = 0` either way round, `flags = index`, `flags |= 16`, `flags += 16`,
  unsigned `flags`, `first` and `i` declared at the top.
- Skipped in 0x87d0000-0x87effff, not functions of their own: `087d60a0 087d9abc` start inside the previous
  function (they read its registers), `087ed1f8 087eedc8 087ef2a0` are static initialiser glue behind a 4-byte entry.

## Address book, profile manager and DTC collectors (0x08880000-0x0889ffff)

- Parked:
  - `08886d8c` (`CADBView` constructor): only the last seven of the eight middle `m_lastEntryQueries.insert` calls
    differ, the original has `mov r8,r5` before the `jsr` and the map load in the slot, ours the reverse (33 lines).
    Ruled out: other initialiser orders and sets, `int` keys, named strings, a map reference, inner blocks, strict
    aliasing, `-fno-gcse`, `-fno-regmove`, `-frename-registers` and the cse flags.
    In sched2 the move and the load have the same priority; ours picks the load for its dependents (7 against 5) and
    its earlier position. Best draft: `out/drafts/CADBView_ctor.cc`.
  - `0888edb0` (`CSPHNetworkMasterDtcCollector` constructor): the original keeps `this + 252` in `r13` throughout and
    recomputes `this + 256` and `this + 272` for the attach calls; ours recomputes `this + 252` after the first join
    (23 lines, first null check nested, the other two not). Ruled out: every nesting of the three asserts, ternary
    and `||` asserts, value and reference accessors, a listener local, body assignments, gcse and cse flags. Retried with the class in
    `dtccollector/CSPHNetworkMasterDtcCollector.cc` (attach statics, `registerClient(dtcs, name)`, 0xc0000001
    attaches): all three checks nested gives the firmware's size (552) with the base recomputed after every join;
    cse only skips a block whose end label has one use, and the nested assert uses the outer label too. The
    sequential form (`if (!p) trace.error(..); if (!p) hbAssertFailed(..);`) keeps the base but also keeps
    `this + 256` and `this + 272` alive for the attach calls (532 bytes, other registers). Inline, `static_cast`
    and reference spellings of the attach arguments change nothing.
- Skipped: `088832e4`, `08884d58`, `0888a18c`, `08890630` (static-initialiser glue).

- Not functions of their own, skipped: `088a1638` starts inside the thunk before it;
  `088a8df8` is the static initialiser already in `hb/staticInitEventAll.cc`.

## Engineering access (`eng/CEngineeringAccessPresCtrl*`, 0x8930000-0x8954000)

- Parked: `08944048` (system, `requestReadString`): only the two address loops differ, the list reference and the
  `part` string swap `r11` and `r12`. Ruled out: `do`/`while`, `i` or a reference to `part` declared outside, the list as a
  pointer or bound after the state test, `int` casts of the bytes.

## Satellite tuner (`tuner/CSDARSTunerPresCtrl*`, 0x8956000-0x895c000)


## Messages (`sms/`, 0x895c000-0x8970000)

- Parked: `0896e960`, `0896e9a4` (job base constructor): with the body order `m_8, m_16, m_4, m_12, m_20` only
  `mov r15,r14` and the `@8` store are swapped (a sched2 tie; with `m_16` first the `@8` store lands after the stack
  load instead). Ruled out: every order of the five assignments and every split between initialisers and body, `m_8`
  set by an inline base constructor, an inline setter for the others, a member pair with its own constructor,
  `int`/pointer types for all five (with and without strict aliasing), 50 single flags.
- Skipped: `0895e0a4`,
  `0895e3f0` (static-initialiser glue).
- Skipped: `089695fc` (static-initialiser glue for the trace infos).

## Spare part number (`diag/CMUSparePartNumber*`, 0x8954000-0x8956000)

- Parked: `089544b0` (number received): the string iterator is in `r8` and the "000" temporary in `r9`, ours swaps them.
  Ruled out: named temporaries, references, inline helpers around `advance` and `replace`, the iterator as an unnamed
  temporary stepped by an inline helper, `CHBStringIterator position(...)`, an explicit `CHBString("000")`, a
  `CHBString &` local for the member. Both address pseudos have 4-5 references, so the shorter-lived string temporary is
  allocated first and takes r8; the firmware's order needs the temporary's address to have one reference fewer.
- Skipped: `08955030` and `089545e4` (their first
  instructions belong to the function before).

## MOST telephony devices, 0x89d0000-0x89effff

- `most/` holds the MOST device controllers (`CtemicbluetoothmostdeviceCtrl`, `CtemicphonemostdeviceCtrl`,
  `CtemicphonebookmostdeviceCtrl`, `CtemicmicrophonemostdeviceCtrl`, `CscpObjectPushMostDeviceCtrl`), their services, the
  SAC proxy and `CGSpeechIOImpl`. No browser or other third-party code in the range.
- Skipped: 22 entries that start 4 bytes into a static-initialiser wrapper matched in `hb/staticInit*All.cc` (`089d5b44`,
  `089d6afc`, `089d6ec8`, `089d8360`, `089d8ecc`, `089da0b8`, `089da484`, `089db29c`, `089dd1c8`, `089dd594`, `089de3d4`,
  `089df220`, `089ea25c`, `089ea628`, `089ec7e0`, `089ecf38`, `089ed434`, `089ed9e8`, `089edb60`, `089ee3bc`, `089eea74`,
  `089eedc0`).
- Parked:
  - `089dbb80` (`RespGetTelephonebookEntries`): structure known (error arm first, cases 1, 2, 3, 4, 0, 5/6, default;
    `CMostRange` returned in r0/r1 and kept in r12/r13), 899 lines differ, all from register allocation. The firmware
    spills every function-level variable in declaration order (`this` 8, count 12, entries 16, api 20, handled 24, usage
    28, first 32, i 36, remaining 40, frame 92) and gives r8-r13 to case-local values only: properties in r11 (case 1),
    r8 (case 2), r10 (case 0) and slots (cases 3, 4), the entry pointer in r9. Ours matches the head and the case loops
    except that `this` gets r10 (frame 68). In the firmware's case 1 loop r8 and r10 are not used at all, yet neither
    `this` nor the loop's own offset counter gets them, so something lives in both across that loop; what was not found.
    The firmware loop keeps a byte offset (start 0, step 24) beside `i` and adds `entries` to it each round; `entries[i]`
    gives one walking pointer instead. A separate `offset` counter per loop gives the firmware's loop shape but frame
    112: local-alloc then puts the string temporary's address and the constructor address in r8/r10, `this` in r13 and
    the range in slots. Ruled out: named strings, temporaries, entry reference/pointer (also one function-level
    pointer), range per case, loop counter per case, download reference, properties declared at the top, `||` for
    `|`, `usage` declared before `first` (needed for the slot order).
  - `089dcc30` (`RespGetProperties`): one register: the firmware loads a new 0 for `setPending` and another for the
    index, ours stores the known-zero error (r0) and compares the count against it. The second test
    (`startDownload(api) == 0`, zero arm on the fall-through path) does use its known zero in both builds, so in the
    firmware cse did not follow the taken branch of the first test into the zero arm. Testing `(unsigned char)error`
    gives both zeros but leaves an `extu.b`. Ruled out: 1100 combinations of doubly assigned `pending` and index,
    `!succeeded(error)`, `ok`/`failed` flags, `error != 0`, `(unsigned)error > 0`, a `switch` on the error in both
    orders, zero arm first, two separate `if`s, an early `return`, `mapResult` returning `unsigned char`, `bool`,
    `unsigned short`, `signed char` or `unsigned` with `int`, `unsigned char`, `unsigned` and `bool` error variables.
    Draft (54 lines off, most of them pool): `out/drafts/retry881ex/CtemicphonebookmostdeviceCtrl_properties.cc`.

## Device proxies and stubs (0x08440000-0x0847ffff)

- Skipped: `0847722a` (tail of the function before it). The 74-byte entries here are static-initialiser glue listed 4
  bytes late; `hb/staticInit*.cc` and `audio/staticInitMore.cc` define them.

- `087cbe28` (list handling constructor, `mme/CPMMEDSyncListHandling.h` class; 59 of 146 lines from a new draft, 25 with
  the loop below): the firmware keeps the addresses of the two transactions (`this + 80`, `this + 0x98`) in frame slots
  from their constructors to `setObserver` and computes `this + 20` late, in `this`'s register; ours keeps the `this + 20`
  of the vptr store alive from the top and spills it. The class is `CDSyncListRequests` (15 slots, vtable `d_09930110`),
  a timer listener with 12 bytes (+4), `CDSyncTransactionObserver` (+20) and `CDSyncTransactionHandler` (+24), then the
  members from +28; constructors `087cbd6c(handler)`, `087cbdac(data, handler)`, `087cbc14(handler)` twice, `087cbe00()`,
  then `setCreate` (`087cbc60`) 0 and 1 and `setObserver` (`087cd058`) twice. An empty one-iteration loop before the first
  `setObserver` gives the late `this + 20` but ours then recomputes `this + 0x98`. Ruled out: self pointers, an observer
  local, a cached array element, the observer nested under the timer base, an inline `observer()` accessor of that base.
- `0878c764` (iPod autoplay constructor): every call matches with typed listener members and extern member function
  constants; the first parameter's spill comes one pair of instructions earlier and its reload later. Reference
  parameters, a context struct, a base class and a self accessor do not change it.
  Retry: the class is `CPIPodAutoplayStrategy` of `mme/CPIPodAutoplay.h`, the constants start at `d_095f5174`. With
  `-fsched-verbose` ours gives the spill store priority 268 (it depends on the vtable store) and schedules it first; a
  `const` parameter gives the firmware's early reload but priority 263, the store last before `mov r8,r5`; the firmware
  has it after `add #4,r4`, ahead of the event literal. Ruled out: `const` or `volatile` on either parameter, body
  assignments, an inline identity for `data`, 38 flags.
- `087add94` (`CPMMEFactorySettingsHandler::processEvent` of `media/CPMMEFactorySettingsHandler.cc`: trace, slot 2 of
  the object at `this + 32` with the event's 64-bit id at +20, then the close and thread cancel of the destructor and
  `destroy()`; 3 instructions): the firmware loads the id into `r2`/`r3` and then moves it to `r5`/`r6`, ours loads
  `r5`/`r6` directly because combine merges the load into the argument copy. `long long`, two ints, `double`, a
  `volatile` field, a struct of two ints or of one `long long` by value (plain, with a constructor from the halves,
  from a `long long` or from another struct, or built by an inline function), `(hi << 32) | lo` (leaves the `or`s),
  locals and an inline wrapper do not keep the pseudo apart.
- Skipped in 0x8770000-0x87cffff, not functions of their own: `0877b8ba 08797410 0878f524 0879d2ac 087a4ad8
  087be91c 087cfe34` start inside another function or are static initialiser glue.

- Skipped in 0x8770000-0x87cffff, not functions of their own: `0877b8ba 08797410 0878f524 0879d2ac 087a4ad8 087ae380
  087be91c 087c1a5c 087cfe34` start inside another function or are static initialiser glue. First instructions of
  four of them, from the vtables and the bytes ahead of the entry: `0877b8ba` at `0877b8b8`, `087a4ad8` at `087a4ad4`,
  `087be91c` at `087be918`, `087d9abc` at `087d9ab8` (`CPMMEFolderSelectsFake::setMediaId`, vtable slot 8).

## Diagnosis, display management and recorder controllers (0x088c0000-0x088dffff)

- Parked:
  - `088cf2a0` (`CDisplayManagementPresCtrl::processPersistenceEvent`): matches with `int` line and model flags,
    `if (isLineCoding || isModelCoding || m_persistence->key() == keyDerivatCoding)` and `> 0` tests below, except the
    delay slots of the two `> 0` branches: the original fills them from the else arm (the next flag, the zero), ours
    leaves them empty. Ruled out: forms of the tests, of the count-down and of the third comparison.
  - `088d19a4` (`CInfotainmentRecorderPresCtrl` constructor): the original keeps the `0x13c` member base in `r10` past
    the two null checks of the persistence broker, ours loads it again after them, which moves the registers below.
    Ruled out: nested and flat checks, inline assert helpers, attaching in the body, cse, gcse and rerun flags.
    Retry 881: closest is the nested form with `unsigned short all = 0xfff; functions.append(all);` (31 of 385 lines).
    The firmware shares `this + 0x13c` across the checks but computes `this + 0x114` again after them; nested checks
    (the path ends at the shared label) compute both again, flat checks (cse follows the path around) share both.
    Ruled out too: `?:` and inline assert helpers returning `bool`, `int` or the pointer, `do {} while (0)`, a
    `noreturn` assert, `-fno-cse-follow-jumps`, `-fno-cse-skip-blocks` (48), `-fno-thread-jumps`,
    `-fno-delete-null-pointer-checks`, `-fno-if-conversion`, `-fno-regmove`.
  - `CMOSTInfoPresCtrl` (`mostinfo/`), the rest of the class is in C++:
    - `088d6518` (`processDeviceInfo`, 18 lines) and `088d6e58` (`processReadBuffer`, 48 lines): the last validity is
      tested in `r1` and copied to a saved register that later stands for the literal 2; ours keeps one register.
      Validities are read as `int` locals before the reference to the value, tested by nested `if`s. Ruled out: inline
      tests, a shared validity variable, a success local, cse and gcse flags.
      `processDeviceInfo` with five `const T &getX(int &validity) const` getters on the net block broker (result,
      device id, instance, description, data), one `&&` chain in the order description, data, result, device id,
      instance and `-fno-omit-frame-pointer` is 15 lines off, and those are only the registers of the validities: the
      firmware loads them in the order of the tests (description `r7`, data `r5`, result `r6`, device id `r1`,
      instance `r2`), ours in getter order (result `r5`, device id `r6`, instance `r7`, description `r1`, data `r2`).
      The copy of the last validity that stands for the 2 is there. Ruled out: getter calls with description, data or
      result first, getters mixed with plain accessors, values and validities through separate accessors in eighteen
      orders (38 lines off at best), twelve orders of the local declarations.
      What the firmware's registers say: the values are loaded in the order result, device id, instance, description
      (the `add #N,r0` chain), the description validity is block-local and loaded while the `r1` value temporaries
      live (so it gets `r7`), data and result validities are loaded before the description value, device id and
      instance validities after the last value temporary dies (`r1`, and `r2` as the base's last use). Five getters in
      any order pair each validity with its value and cannot give that; plain `int` validity locals read in the test
      order give the load order but lose the copy of the last validity (with `&&` they are and-combined, nested `if`s
      keep the branches).
- Skipped in 0x88d2a00-0x88d55ff: static-initialiser glue `088d2a50 088d2e64 088d30dc 088d3bd0 088d4058 088d43a4
  088d5590` and `088d0d6c`.

## Persistence controllers (0x088f0000-0x0892ffff, `persistence/`)

- Parked:
  - `088f8cf4` (`CIRCPresCtrl::processResponse`, 2600 bytes): draft `CIRCPresCtrl_response.cc`, written again from
    the listing with the log access classes now in `CPersistencePresCtrl.h`, 13 lines left: only the 4-byte
    big-endian block size differs, its third byte in `r1` and fourth in `r2`, swapped in ours, so ours loads the third
    byte before the low pair is combined. What the rest needed: case order 0x502, 0x500, 0x501, 0x503; the id as
    `(p[1] | p[0] << 8) | (unsigned short)(p[2] << 12)` (the shifted operand is expanded first); `unsigned sizeOneBlock
    = 11` as a variable; `SIRCLogFile file = SIRCLogFile()`; `bytes += offset` after the area trace. The fourth byte
    has to lose to the high half in local-alloc: sharing its variable with the block size's low byte gives that (4
    lines left) but then the later load goes through `r1` (`extu.b r1,r2`), and a variable live outside the block
    gives it too, so the original's fourth byte is probably not block-local. Ruled out: about 150 forms of the reader
    (byte, short and int variables, casts, one accumulator, `+`, statement orders, the `p += 5` position).
    Retry (draft in `out/drafts/bigmedia`): in the lreg dump the fourth byte's quantity (load, extend, shift: 6
    references over 4 instructions) outranks the high half's (8 over 10), so it takes `r1` first; no placement of
    `p += 5` or of the shift can turn that, and 128 type and expression forms (`unsigned`, `short`, `int`, `long`,
    `char` for either half, `|=` or `x << 8 | y`, the top byte in the final expression or in a local) all give the
    same 13 lines. A long-lived or twice-set variable for the fourth byte is what the original has to have: an
    `unsigned char` shared with the block size's low byte gives the size reader exactly, but a promoted variable's
    second set is not tied to its load (`mov.b @r12,r1; extu.b r1,r2`), with the block count's low byte too (7
    lines). Inline `be16`/byte readers taking `const unsigned char *&` change nothing, an inline
    `makeWord(low, high)` taking both by value neither (13, or 22 with a byte local), and a `char` or
    `signed char` variable shared with the block size and count low bytes gives 23 to 25.
  - `0892a884`, `0892a2f8` (Most `requestReadInt` and allocation event): the copied registry object's address gets a
    higher register priority than in the original. Ruled out: copy-init, by-value getter, bound reference, client
    local, block shapes, flags.
    Retry on `0892a884` (switch on the key, `m_value = client->status(); CMostRegistry registry(client->m_registry);
    if (m_value == 2) { convertRegistry(registry, value); m_result = 0; } else { value = 0; m_result = 4; }`, second
    switch on `m_result`, 37 lines, all register names): the firmware allocates `&m_result`, the zero, the key and then
    `&registry` (r9 to r12), ours `&registry` first. At `-Os` global's priority is `log2(refs) * refs / length`, so the
    firmware's `&registry` pseudo has three references (its set, the copy constructor, `convertRegistry`) and ours
    four: classic gcse also rewrites the destructor's `r14 + 4` to it. `-fno-gcse` gives exactly the firmware's four
    registers (and loses the shared `CHBTrace::info` address in r13), so the source has to keep gcse off the
    destructor's address only, which it does when two computations of `r14 + 4` reach it. Ruled out: an `if`/`else if`
    chain for the keys, the inverted validity test, `switch (m_value)`, a reference to the copy for the call, a
    `getRegistry(int &validity)` getter, a by-value getter, a bound temporary, `__builtin_expect`,
    `-fno-cse-follow-jumps`, `-fno-cse-skip-blocks`.
  - `0890de20` (`processResponseDataSetWriteBuffer`): matches with a block-local `char id = data[0]` before each call,
    except the first `dataSetLength` call, where `mov.b @r11,r5` stands before the two length bytes in the original
    and in the `jsr` slot in ours. Ruled out: id, pointer and length locals in every order, inline readers, casts.
    Retry: rebuilt from the dump, same single swap (`mov r12,r4` early, `mov.b @r11,r5` in the slot). The sched2 dump
    shows why: both moves are ready with equal priority and the lower insn number wins; ours has `r4 = this` (99)
    before `r5 = sext(data[0])` (100) because combine folded the argument's load (96, 97) into the `r5` copy. The
    original kept the load at its own place, which at the other call sites a temporary's store between load and
    call does; here nothing is stored in between and the frame (68) has no spare slot. Ruled out now: `this->`,
    `int`, `unsigned char` and `char` locals before and after the length bytes, a reference and a `const char *` to
    the id, `*--p` readers, `unsigned short` and `int` lengths, declaration first, explicit casts, a second
    assignment to the local.
    Retry 881e (rewritten, same single swap): the scheduler's trace shows `r4 = this` and `r5 = sext(data[0])`
    tied at the dual-issue slot after `add #-1,r1`, the lower insn number wins and the other ends in the `jsr`
    slot. The argument expands straight into `r5` behind `r4`, with or without a local. Ruled out now: strict
    aliasing (moves the stub calls instead), a walking `const unsigned char *p` read for the id before `p +=
    size - 1`, `int id = (char)data[0]`, a pointer-to-member call. Not tried: a store between the id load and
    the call, which stops combine folding the load into the `r5` copy (`use_crosses_set_p`), from a type that
    leaves no instruction behind.
    A never-running loop (`while (false) { }`) before, between or after the id and length reads gives 8 lines, a block
    around the three statements and a two-step `received` 4.
    Retry 881ex, read only: the firmware's order is what an unfolded argument gives (`id = sext(data[0])` in its own
    pseudo tied to `r5`, so its instruction keeps the lower number). `0887e638`/`0887e744` show the same: the data
    address there is not folded into the `r6` load either. Combine links a use only to a set in the same basic block
    and refuses a set with a second use, so look for one of the two between the argument's evaluation and the call.
- Not functions: `088f16f0` (static initialiser), `08926694` (tail of `08926644`).
  - `0890fd28` (`CIOCPresCtrlPersistence::processResponseDataSetReadBuffer`, 1704 instructions): drafted, the four
    static cleanups (`0890e1ec 0890e350 0890e36c 0890e388`) match and everything up to the language data set
    (`case 37`) matches once r0-r3 are ignored; the function is 4 to 12 bytes long. Shape: `static CPersistenceData
    buffer; buffer.resize(0, 0);`, `switch (data[0])` with the simple data sets `0 1 3 33 35 36 39 40` first, then
    `2`, `6`, `37`, `default`; `short total = size; int expected = dataSetLength(data[0]) + 5; if (total ==
    expected)`; locals in the order `end = data + size`, `received`, `payload = data + 5`, `int length = size - 7`;
    the trace loop bound in its own `unsigned short`; the default builder with `CDataSetEntries entries` (a list of
    6-byte `{offset, length, value}` entries, 20 bytes with its default entry, which is what puts the language
    string at frame offset 20 and the name at 24), an inner switch in the order `0 1 39 3 33 35 36 40 default` with
    `operator=` `0890fc68`, and the two trailing bytes appended as `end -= 4; append(*end++); append(*end);`; the
    three multi-part data sets take a `static SIOCRequest request` each, in the order 2, 6, 37 (`__tcf_1` to
    `__tcf_3`), and need `m_e4`, `m_fblockOffset` and `m_languagesOffset` of the class as three `CPersistenceData`
    members. `0890e334` drops the last element, `09079178` is the list's CRC. The language list builder of
    `case 37` is one counter for two jobs, declared after the string: `CPersistenceData languages; char name[6];
    name[5] = 0; CHBString text(5u); unsigned short offset = 1; unsigned char n = 0; if (m_languageData.m_count >
    2) n = (m_count - 3) / 5; unsigned char count = n; if (n != 0 && at(0) < n) count = at(0); for (n = 0; n <
    count; n++, offset += 5) { ...; text = name; languages.appendString(text); }`, the count read as the member,
    not through `size()`. With the offset declared first the address of `text` takes r12 and the offset goes
    to the stack. The default builder declares `int count; int withCrc = 1;` in that order (slots 0xf4, 0xf8);
    the second request bit is `((unsigned char)m_languageRequests >> 1) & 1` (`shlr`). Left, 9 lines, same size:
    in the simple data sets the firmware loads `data` for `payload` after the store of `end` (ours before it:
    the scheduler sees no overlap between the two slots, so in the firmware one of them is not a variable's
    own pseudo), and one reload register (`r1` for ours `r3`) in the trace of case 2, probably a consequence.
    Ruled out for that: `data[size - 1]` instead of `end[-1]` (15 to 25), `end` set in two steps or inside the
    CRC expression (9), the CRC read in two statements (31), eight orders of `end`, `received`, `payload`,
    `length` (9 to 19), `data` as a local copy of the parameter (9). In our build both slots carry their
    variable (`data+0`, `end+0` in the flow2 dump) and the load is first in line order only after sched2.
  - `0898b7ec` (`CTelephonyCallListsImpl::updateMELists`, the call list response, 1457 instructions): drafted, same
    size and frame, about 200 lines differ once r0-r3 are ignored, nearly all of it which scratch register reload
    takes. The firmware's reload registers go round r1, r2, r3; the draft never needs a third one, so its ring is
    r0, r1, r2 and every later choice and schedule shifts. Shape: `int i; int updateSimu; int simMc; int simRc = 0;
    int simLd; int meMc; int meRc; int meLd; int updateMe;` in that order (slots 112-140, all spilled but
    `updateMe`), the mode switch written `case 3`, `2`, `1`, `0`, `4`, `default` with `updateMe = 0` first in each
    arm, the mode read through an inline accessor returning the state struct by reference (`add #108; @(4)`),
    `case 3` as `index = find(2); if (index == -1) index = find(15); if (index != -1)`, `case 2` three times
    `if (index != -1) switch (protocol) { case 3..8; case 1: case 2; default } else flag = 0`, list switches in
    the order `2/15`, `4`, `3`, `6`, `8`, `9`, `7`, an early `return` after the empty-response loop, the row loop
    with `listId = 5; target = 0; sim = 0; bool update = false;` and an `else if` chain of `storage ==` against
    the eight storage names, `insert = state == 1 ? current != 1 : current != 0`, and `0898b7a8` taking the queue
    at `this + 0x1fc` as its argument. Left: the empty-response loop starts with `i = count` kept as a register
    copy (the firmware stores r0 after the `tst r0,r0` branch and compares r0 with the list count), ours folds
    it to 0 in cse whether written `i = 0` or `i = count`, as `if`, `switch`, `__builtin_expect` or a second
    zero variable; a signed `< 1` test keeps the copy but changes the compare. The insert flag is computed into
    the register of `current` in the firmware (`negc r1,r8` on both arms, one `tst` after the join), ours gets
    its own scratch register and a `tst` per arm. Ruled out: initialising all flags at their declaration, the
    lookup flags set before the `if`, `||` for the two `find` calls (makes a flag register), `update` declared
    before `sim` (four bytes short).
- Untried: `0890f9c8`.
- The DAB engineering controller has one static `CHBString` (guard `09d04584`, object `09d045a8`, cleanup `0892c020`) that several of its members use; `requestReadBuffer` declares it as a function-local static, so another member that is matched needs it at class or file level and the cleanup moves with it.

## MOST framework, 0x8c55830-0x8c6ffff

- `most/CHBParameter.h` is the parameter base (`0809e198`); the field classes derive from it. `-fno-omit-frame-pointer`.
- Parked: `08c57ec8 08c58670` (CHBParaBoolField and CHBParaBitField constructors): firmware takes `this + size field`
  into a register before the zero stores and gives each 64-bit zero its own order; ruled out: member initialisers,
  body assignments in every order, reference and pointer init helpers, default arguments.
- `most/CHBLogFuncBase.h` has the shared vtable slots 0-18 (`CHBLogFuncBase`), the property slots 19-25 and the parameter
  lists; the error info stream of `sendError` is passed by value.
- Parked: `08c5aacc 08c5abb4` (CHBLogFuncPropUnclassified SETGET/GET checks): only the loop guards differ, `bt cond; bra after; nop`
  against our `bf after; bra cond; nop`; ruled out: guard spellings, gotos, early exits, no-op else arms.
- Parked: `08c6f7a4` (CHBLogDevBase::processMessage): firmware forms `message + 45` in its own register before `message + 44`,
  ours steps one register (`@r8+`); ruled out: every order of the two id bytes, locals, inline getters, a pointer to the inner
  message. `08c6f830` (disconnect): firmware computes `&m_functions` at the loop head before the compare and saves an unused
  `r12`; ruled out: `for`/`while` shapes, a reference to the list inside and outside the loop.
- Parked: `08c5df48` (CHBLogFuncPropDynamicArrayOfRecord, writes one element, one record or all): firmware starts both loop indices
  with a copy of the zero position argument, ours loads or reuses a zero; ruled out: every width of the tag and position
  arguments, `i = position`, `switch`, combined conditions.
- Parked: `08c60bd8` (CHBLogFuncPropArrayOfRecord GET check, otherwise the SET check on the get mask): only the `m_posY = 0` after
  `m_posX = posXOf(start)` differs, firmware loads the zero after the `m_posX` store (`r2`, offset in `r1`), ours before it;
  ruled out: statement orders, a zero local, conditions and one-pass loops around the pair, scopes of the loop variables.
- Parked: `08c684bc` (CHBLogFuncMethod::processEvent): firmware gives each block-local `CHBParaTag`, event and stream its own stack slot
  (frame 156, loop flags spilled), ours shares them (frame 64, 84 with strict aliasing); ruled out: copy initialisation,
  `-fexceptions`, flag widths, a result flag for the early returns.
- Parked: `08c6a570` (CHBLogFuncDynArrayIns::start, otherwise `CHBLogFuncDynArrayDel::start` plus a record stream): firmware copies the
  stack argument `records` into its own slot at entry (frame 36), ours reads it from the argument area (frame 32); ruled out:
  pointer, reference and by-value parameter, a local copy, reassigning the parameter.
- Parked: `08c6cd50` (CHBLogFuncCreateDataChannel::start: create a session, enter the mother channel, set the function id, select the
  result parameters, send): only the reload register of the initial `senderHandle = 0` differs, firmware `r0`, ours `r1`; ruled
  out: conditional and late initialisation, zero locals, early returns, nested conditions.
- Parked: `08c57460` (CHBParaString::readFromStream, otherwise as `validateStream` plus a copy into a `CHBMessageStream`): one
  instruction differs in the decoder call, firmware forms the temporary string's address (`add #32,r8`) before loading the
  `CHBString::operator=` literal; needs `int length = read - 2` and a local `CHBString`; ruled out: temporaries, references, the test order.
- Parked: `08c56588` (CHBMOSTControlClientBase::onMessage: kinds 0x202/0x203 attributes, 0x204/0x205 request results, 0x200/0x201
  results, then `vf11(id)`): firmware keeps the broker in `r5` and the message in `r1`, ours the broker in `r2`; the result is read
  through `broker + 64 + 56`; ruled out: a broker local, declaration order, inverted guard, accessors by value and by reference.
- Skipped: `08c53250`-`08c53e2c` (11 functions before the MOST framework) are browser text-style code.

- `08784ef0` (`CPIPodPlayerPresCtrl` constructor: base `087ad560(this, config)`, `08463170(this + 32)`, four vptrs,
  `0878a494(this + 56, hub, m_20)`, `08784eb4(this + 0x468)`, zeros at 0x4b0-0x4b8, `08784edc(this + 0x4bc)`,
  `087b5c9c(this + 0x4f0, mapper)`, then the body stores and `08787940(list, this + 52)`; needs
  `-fno-optimize-sibling-calls`): flat calls on a raw struct match except the 64-bit zero at 0x468, where the firmware
  has the zero in r2:r3 and `this + 0x43c` in r1 and ours has r1:r2 and r3. Ruled out: the store at every position of
  the body, `long long zero` declared before the `-1` store, a `set(long long)` inline (spills `this + 0x468`),
  `*(long long *)` cast, an `int`/`unsigned` zero and `m_entryID = m_position = 0`. The firmware pair looks like a
  reload of a constant that had no register, not a local-alloc pseudo.
  Retry: `long long noEntry = 0; m_entryID = noEntry; m_position = noEntry;` gives the firmware's registers and leaves
  one instruction, the position stored from `r2` (low word of the zero) where the firmware stores `r10`. With one use
  `update_equiv_regs` moves the zero's set next to the store (its declaration position changes nothing), the pseudo
  then lives two instructions, is allocated first and takes `r1:r2`. The firmware's zero has a third reference that
  keeps it where it was set, overlapping the `-1` in `r1`. Ruled out for that reference: a two-int struct for the id
  (`{0, 0}`, `SEntryID()`, member-wise), the id stored as `(int)noEntry` and `(int)(noEntry >> 32)` (zero in `r3:r4`),
  a packed member, the declaration before each earlier call.
  Retry on a flat draft: a pointer local for the `this + 52` listener set right behind the `08463170` call gives the
  frame slot and its reload for `08787940`, which leaves only the zero pair. In `.lreg` the base (`this + 0x43c`, 6
  references over the three stores) has priority 1.2 and the 64-bit zero 2.0 (2 references, 8 bytes, set and stored in
  adjacent instructions: `update_equiv_regs` moves a once-used constant next to its use, so declaring it earlier
  changes nothing), so the zero is allocated first and takes `r1`/`r2`. The firmware order needs the zero to have a
  third reference or to be two word-sized pseudos. `long long noEntry = 0; m_entryID = noEntry; m_position = noEntry;`
  gives the firmware registers (`r2`/`r3`, base `r1`), one instruction off: `m_position` is then stored from `r2`
  where the firmware uses the shared zero in `r10`. Ruled out: an inline setter or reset helper taking the id by
  value, `m_entryID = m_position = 0`, a comma expression, the three stores in every order, an inline `noEntry()`, a
  two-word struct member assigned from `{ 0, 0 }`, from a default-constructed temporary or from a union, a 32-bit zero
  (local or inline parameter, `int` or `unsigned`) widened into the member, a two-word struct or union
  local built from a zero variable ahead of the `-1` store (the struct goes to the frame, the union folds).
- Untried in 0x8770000-0x87cffff after this round: `08788a10`,
  and the others of the 103 listed that have no note above.
  Porting a matched sibling (`CPMediaPlayerPresCtrlDefaultImpl.cc`, `CPCDCPlayerPresCtrl_*.cc`,
  `CPMMEPersistencyMapper_store.cc`) to the DVD or settings class matched four of them at once and is the first thing
  to try for the DVD rest.

## Speech diagnosis, software download controllers (0x08600000-0x0862ffff)

- Parked:
  - `086031a8`, `08603330` (`CDiagnoseSpeechApi::onReadIntegrityVersion`, `onReadDialogVersion`, 10 lines each): delay slot
    filling (`tst r1,r1`) and the place of the `CHBString` constructor's address load. Ruled out: inline helpers, nested
    `if`s, `continue`, a by-value parameter, shared variables, loop forms.
    Retry on `086031a8` from a fresh draft (21 lines): the original zeroes the three locals through `r0` and loads
    the trace constructor's address first, ours zeroes through `r1` and loads the address last. `result` declared after
    the zeroed locals keeps its zero apart from theirs (before them it shares the register, 30 lines); a separate
    `next` variable for the second field is needed. Ruled out: every order and late assignment of the four locals,
    `unsigned` counts, a cursor struct, a `bool` result, a named version string, a text local.
    Retry: Now 5 lines. A return-code local declared first (`int rc = 0; int result = 0;` then list, count, size; `rc
    = findField(...); if (rc)`, `rc = fieldCount(...)`) fixes the r0 zero and the trace constructor order. Left: `mov
    r14,r8` (temporary address) is scheduled after the CHBString constructor load instead of before, which moves one
    `tst r1,r1` delay slot from the `value == 0` branch to the `m_text == 0` branch. Ruled out on top: named temporary
    (57), implicit conversion, text local, casts, every nesting/continue form of the three value checks, value reusing
    item (9).
  - `08616bc8` (`CSWDLDevCtrlSelection::beginDownload`, 31): the frame and the slots of the two name temporaries. A named
    `int` result fixes both but swaps r9/r10 (65). Ruled out: `bool`, ternary, statement and `return` forms, inline
    helpers returning the file, loops as cse breaks.
    Retry: Rewritten from the disassembly (the old draft is gone). What it needs: `int failed =
    savePersistentInfo(m_75c ? userUpdateFile() : updateFile(), m_75c) ^ 1; if (failed)` (the firmware has `xor`, `!`
    gives `tst`/`movt` and lets cse reuse the zero result as the two null arguments), no early `return` in the error
    arm (the firmware has one trace destructor: `do { ... break; ... } while (0)` or a `goto` to the end), `(m_phase
    == 1 || m_phase == 4) != 0`, timers `m_startTimer` then `m_popupTimer`. Left (about 25 lines, registers only): the
    firmware has `this` in r10, the member base (`this + 0x73c`) in r9, then the file address (frame + 4) in r9,
    copied to r11 at the start of the error arm for the last destructor while r9 becomes frame + 8 (`add #4,r9`). Ours
    keeps one pseudo for frame + 4 through the whole error arm, so it is long-lived, ranks below `this` and gets r11,
    with `this` r9 and the base r10. An unnamed test (`if (save(...) ^ 1)`) has the right registers but keeps the file
    slot alive (frame 68) and folds the xor into `cmp/eq #1`. Ruled out: inline phase predicates (lose `movt`/`or`),
    plain `||`, a flag over the whole function (r12/r13), separate calls per branch, a named `CSwdlString`. Later: in
    the firmware the address of the file temporary (r14+4) is a pseudo of its own block and takes r9 from local-alloc,
    which pushes `this` to r10; the first text of the error block has its own pseudo for the same slot (`mov r9,r11`),
    the second is `add #4,r9` and the event data takes r10. Ours shares one pseudo for the slot (6 refs over 106
    insns, global), so `this` gets r9. Not: the two texts as an array, `do/while (0)` around the error trace, a
    two-return predicate on the flag.
  - `0861a634` (`CSWDLDevCtrlSelection::checkConsistency`, 22 lines, one block): the original loads a new 0 for `number`, ours
    stores the zero of the section flag. Rewritten (the old draft is gone): both line tests are `if ((a && b) != 0)` with the
    string literals as temporaries (a plain `if (a && b)` tests the flag through `extu.b`; an `int` local for it moves the
    temporaries' slots). cse1 does the store: `insert_regs` puts the temporary zero in the quantity of the flag's pseudo,
    which is the older `SImode` register of the constant's class, and `canon_reg` then uses the flag. So the firmware has
    no `SImode` pseudo equal to 0 in the table when `number = 0` is expanded. Ruled out: flag types (promoted to `SImode`),
    declaration order and scope, inline zeros, the two as a `for` initialiser, the flag set or read through an inline helper
    by reference or pointer and `*&flag` (the address is folded away before cse).
    Retry: the pair as a two-`int` struct lives in one `DImode` pseudo, and then the zero for `number` is the
    firmware's fresh one, but the pair is stored as two word sets with the constants in `r0`/`r3` (60 lines; the
    firmware's `r1`/`r2` with base `r0` is what two spilled `int` pseudos give). The members assigned one by one are
    zeroed at function entry (78), a brace initialiser of constants is copied from `.rodata`, a struct with a constructor
    or three members lives in the frame (206, 242), a `volatile` flag is 93. So the flag is a plain `int`.
    The store is redirected twice: by cse1, and again by the block-local cse run that follows gcse (a `start` variable
    older than the flag, shared with `mid(start, position)`, survives cse1 and is replaced there, since the flag
    outlives it once cprop has put the constant into the call). So in the firmware the flag's `= 0` and the
    `number = 0` were not in one basic block at that point, though nothing is left between them in the code. An older
    zero at function level (`int count = 0; errors = count;`) takes `r11` for all three stores.
  - `0861f2cc` (`CSWDLDevCtrlProgress::onFlashEvent`): rewritten from the listing, 188 lines, 14 with one empty asm. The
    second branch is a rank tie: the job reference (4 refs over 98 insns) takes `r13` from the address of `m_button` (6 over
    148), which the firmware keeps there with the job in a frame slot. One more insn in the job's range, or three in the
    common one, flips it, but that range is one scheduling block: a volatile asm there becomes a dependent of every earlier
    register copy and turns three `r4`/`r5` argument ties (14 lines left), and an asm with an input operand (`this`, the
    button address) moves the ranks elsewhere. Found on the way: `m_updateTarget.length() == 0` (the inline `isEmpty()`
    keeps its flag for the zero store), an `unsigned char button` local read before `int id = 3`, the byte list
    append taking `notification.m_button` itself (a named byte local gets its slot before the string temporaries), the job
    reference declared after `updatePath()`. Left in the first branch: the firmware forms the name address (`r9`) before the
    job (`r12`, from `r8`), ours the job first from `r5`.
- Skipped: `0860064c`, `08608b68`, `08608eb4`, `08622dec` (static-initialiser glue, the layout entry starts too late).

## DSI channel and shell adapter (0x8700000-0x8706000, `dsi/`)

- Class and method names come from the trace infos (`project_dsi_CDSI..._method`). `CDSIStream(short, ...)` needs strict aliasing
  (`dsi/CDSIStream_request_ctor.cc`), the rest of the class does not match with it.
- `08704e5c` (`CDSIShellSA::sendSetNotificationsEvent`): the store of the pointer member is `mov.l r9,@(8,r14)` before the type store, ours
  `@(4,r8)` in the `clientId()` delay slot. Ruled out: every store order, a union, an inline setter, a nested struct.
  Retry: with `int first = notifications[0];` before the trace everything else matches (`name()` is `FUN_086fcfd8`). Each
  member access computes `&event` anew; in ours classic gcse replaces the copy in the pointer store by the constructor's
  pseudo (`r8`), in the firmware it stays a pseudo of its own that reload replaces by its `r14 + 4` equivalent, as it does
  for the type store. Ruled out: `0x9000 + !set`, `!set + 0x9000`, `0x9001 - set`, `if`/`else` for the type in all six
  orders of the three stores, 38 flags (`-fno-gcse` keeps `@(4,r8)` and adds a second `r14 + 4`).
  Classic gcse leaves a computation alone when two earlier ones reach it (see `CDSISocketChannelThread::execute` in the
  playbook), so the original probably has a second `&event` in one arm of a branch between the constructor and the
  pointer store; a `short` or `int` type local, `m_type = 0x9001; if (set) m_type = 0x9000;` and the client id read first
  do not give one.

## MOST devices, media clients and HMI clients (0x8706000-0x876ffff)

- Parked:
  - `08742b28` (`CRemoteAccessDevImpl::processLogDevInfoEvent`): the original keeps `&info` (frame + 33) in `r13` from the
    read on and recomputes `&flags` (frame + 34) after the branches join; ours does it the other way round, which also
    swaps `this` between `r12` and `r13` (64 lines). Ruled out: conversion by value or by reference, a compare helper,
    every nesting of the accept test, an accept flag, operand orders, `-fno-gcse` and the cse flags.
    Retry: Read again with the gcse picture. The firmware shares the address of `info` (frame + 33, r13) only between
    `readByte(info)` and the compare in the same fallthrough chain (cse1), and forms it again for `setInfo`; the
    address of `flags` is formed three times (straight into r5 for `readByte(flags)`, r10 in the conversion block,
    which starts at a join). Ours lets gcse replace the conversion block's address with the one of `readByte(flags)`
    (r12, live across the chain) and then has no register left for `&info`. So gcse must not find the
    `readByte(flags)` address at the join; no source form for that found (not tried beyond reading: 15 minutes).
  - `08739e6c`, `08739ecc` (a trace, then `return 0`): `mov #0,r0` comes before the frame `add`, ours after it. Ruled out:
    return types, inline bodies, result variables, dead loops and branches, buffer kinds and the scheduling flags.
    Retry: `char buf[8]` (`buffer[532]`) gives the frames, and the order is then the only difference. sched2 ranks
    `mov #0,r0` (type `move`, latency 0) below the epilogue `add` (latency 1) whenever both are in one block, as in
    the matched `open()` at `08739e9c`, so the firmware had the return value at the end of one basic block and the
    epilogue in the next: the return label had a second predecessor that is gone from the final code. `-m3` (no SH4
    pipeline model) matches `08739e6c` by accident and not `08739ecc`. Ruled out: a destructor that stores into a local
    declared before the trace, dead stores of the arguments into a local struct, an empty `for`, `switch`, `goto`
    to a label before the `return`, a nested scope with the result outside, `volatile` locals, a result read back
    from a local array or struct.
  - `08767fb8` (`CMediaClient` constructor): `CMediaClient::CMediaClient() {}` added to `mme/CMediaClient.cc` (C1 at the
    address) matches except one pair: the offset 620 is loaded into `r0` after the vtable pointer, ours before it. Both
    loads are moved next to the store by local-alloc (`update_equiv_regs`) in the order of the store's `REG_DEAD` notes,
    ours index first: combine merges `this + 620` into the address and puts the index note in front. The firmware order
    needs the value's note first, as when the address is already `(plus this index)` at the first life pass. Ruled out:
    `-fforce-addr`, `-fforce-mem`, `-fno-gcse`, `-fno-regmove`, `-fno-expensive-optimizations`, cse rerun after loop,
    `-O1`/`-O2`, explicit stores through an `r0` offset (same order, and more differences).
  - `08718e44` (`CSPHPersistenceClientBase::onMessage`): only the case 0x80000001 differs, in the registers of the valid
    flag and of the fourth reference. Ruled out: value types, declaration orders, local copies.
    Retry: Firmware flags are r2, r6, r7 (ours r2, r7, r6), the fourth reference is in r9 and the fourth validity in
    r1 with a copy to r0. Binding the fourth reference inside the test of the third flag (`if (valid) { const T
    &fourth = ...; if (fourthState == 2)`) gives exactly these registers (6 lines left), but then its address is
    formed after the compare instead of before the flag test: the firmware forms all four before their tests. So the
    third flag must outrank the second in global alloc with the address still inside its range. Ruled out: separate
    int/bool flags with an inline isValid, flags declared up front in all six orders, all 60 orders of the third and
    fourth state/reference/update lines, the fourth state or reference moved to any earlier place, nine forms of the
    last test, 18 flags, 54 `__builtin_expect` weights.
  - `08749d50` (`CPAudi3GDiagnostics` constructor): the null-checked upcast of `this` is computed in `r0` and moved to `r5`,
    ours computes it in `r5`. Ruled out: upcast helpers, casts, a listener local. Retry: the implicit conversion and
    `-fno-cse-follow-jumps`, `-fno-if-conversion(2)`, `-fno-thread-jumps`, `-fno-delete-null-pointer-checks` give the same code.
- Skipped: `0874b364` and `087680fc` start inside the previous function.

### Software download, 0x8630000-0x864ffff

- `swdl/` holds the software download classes: the debug stubs (`CSPHSwdl*StubDebug`), the endurance test (`CASWDLTestMD`),
  the pre/post script runner (`CASWDLScriptManager`), the file copy thread and manager
  (`CASWDLFileCopyThread`, `CASWDLFileCopyManager`), the block copier with direct I/O and checkpoints (`CASWDLFileCopy`) and the shared string, vector, timer and data target headers.
- Parked `08656d1c` (`CASWDLSummaryContainer::updateSummary`): 56 lines differ, all in the bootloader half: ours keeps the
  address of its `entry` (which lies in the slot of the `find` temporaries, `r14 + 24`) in `r11`, the firmware forms it
  again at every use and has the `c_str()` result in `r11`. gcse leaves that address alone because two computations
  reach the second `find` (the one of the first `find` and the one for `device.name()` after the first trace), so the
  firmware has only one there. The entry matches with `CASWDLDownloadState *const state` and the name by value
  (`CSwdlString name`, as the caller's temporary says): the store of a reference parameter is unchanging memory, which
  the delay slot filler does not move past the load of the trace info. The body (rewritten from the decompile, the
  earlier draft is gone) wants the early return for a started, cancelled or finished state without `isForced`,
  `if (result) { changed } else if (version) { new entry }` in both halves, `if`/`else` for both targets, and for the
  `short` counter `int next = j + 1;` after the second `find` with `j = (short)next;` at the end. Ruled out for the
  address: the target as `?:` or through a local, the original branch order in either half, a second result variable,
  a named temporary for the last name.

## Software download logs and containers (`swdl/`), 0x8680000-0x86cffff

- Parked: `0869c670` (`reportStatusOfSwIds`): the firmware extends `bytes[4]` once more (`extu.b`) for the trace call,
  which also swaps r10 and r11 (`id`, `this`). Ruled out: about 60 byte/word split forms, inline helpers, local order.
  Retry: plain shifts of `id` (`id >> 24`, `id >> 16`, `id >> 8`) have the right size and the `extu.b` (17 lines) but
  no `extu.w` for the low word and compute the high word twice. Ruled out too: an `unsigned short` or masked low word
  with an `unsigned` high word, the low word shifted in place (`low >>= 8`), a cast in the shift.
- `086a6608` (`CASWDLSource` constructor, 194 of 194 instructions): only the block that initialises the mount thread id
  (`m_80 = 0x7fff`) schedules differently. The firmware stores the handler and loads the `CSWString()` address before
  it loads `32767`; ours loads `32767` first. Ruled out: a plain `short` or a class with every constructor form, handler
  or device set in the body, and all single flag changes.
  Retry: The old draft put into the current `CASWDLSource.cc` no longer gives the noted state (frame 20
  against 24, the member addresses at +44 and +64 kept in registers instead of a frame slot); not taken further.
- `086b1158` (`CSwdlDvd` constructor): after the inlined `new CSwdlDvdClient` fw recomputes the drive control base
  (`this + 128`) but keeps the timer address; ours keeps both, one more saved register and two instructions fewer.
  cse1 shares both through its skip of the `new` block (`cse_skip_blocks`); `-fno-cse-skip-blocks` recomputes the
  base as fw does, but the timer address too (41 lines). Ruled out: inline helpers, locals, member order, the flag
  sweep, qualified and cast forms of `request`, `new CSwdlDvdClient()`, each with and without that flag.
- `086c6060` (`CASWDLSvmManager::writeLog`): 440/444; fw reloads the `CSWString` callees and spills two more values.
  Retry: The draft still gives 440 of 444 against the current headers. In the first loop the firmware
  loads the string constructor and destructor addresses once per call (r1, r2 in turn) and keeps only operator<< in
  r10, with r11 free; ours shares the constructor in r11, so the index and the path address swap r12/r13 and the frame
  is 8 bytes smaller. gcse replaces the later uses and cprop puts the constants back in ours, so the shared pseudo is
  cse1's. Ruled out: an inline two-return predicate on constants after the first statement (folded before cse).
- `086c4ca8` (`CASWDLCrc::update(unsigned char)`): 55/55, scheduling only; fw saves `r14` first and stores the value
  before it loads the bit count. Ruled out: mask and value locals, the flag sweep.
  Retry: the firmware order (`push r14; load m_type; push pr; pool; mov; shll2; load m_value; load table`) is what sched2
  gives when the pushes rank as high as the `m_type` load and `m_value` is loaded before the table entry, i.e. when the
  first scheduling block ends right after the `shll2` of the index and `mov r15,r14` reaches the `bt.s` slot from there.
  In ours the whole head is one block up to the branch, so the pushes rank last (issued at cycles 5 and 7). No source
  shape with a block boundary after the index was found; the operand order of the first `^` does not matter.
- Not functions of their own: `086a5bae` and `086a5c02` begin inside the previous function.
- `0869fd2c` (`CASWDLDigitalRight::log`): 532/530. The body matches; the firmware spills both `number` and
  `number + 1` before the first loop, ours spills `number` and recomputes the bound, which shifts the later slots.
  One `int i` shared by both loops and a `const char &` local for the appended byte were needed. Ruled out: a `last`
  local, zero-based loops with `number + i`, `while`, `<`/`>=` forms, `const`, flags.
  Retry: The spilled `number + 1` has the last stack slot (52), so its pseudo is made by classic gcse (-Os), which
  needs an earlier computation of `number + 1`: the copy of the exit test in front of the loop. In ours cse1 rewrites
  that copy to `i + 1`, because `i = number` makes them equivalent and `i` (last used in the key loop, later than
  `number`) becomes the canonical register, so gcse sees two different expressions. With a separate index for the key
  loop `number` stays canonical and the head matches the firmware exactly (store to slot 24, `add #1`, store to slot
  52, no recomputing in the loop), but then the first index gets r11 instead of r13 and the path address stays in r12
  instead of being spilled; the firmware has r13 for both loops. A `last` local gets slot 28 (wrong). Ruled out on
  top: `while (false) { }` between the copy and the loop, `while`/`do` forms, `i < number + 2`, the index assigned
  first. The draft needs `CSWString::replace` (`FUN_086e3924`) declared and `CASWDownloadCtrlDataContainerCore.h` for
  `swdlContainer()`.
- `08691864` (`CASWDLLogPostConditionWriter::writeApplications`): 550/553, same slots and block order. The firmware
  reloads the spilled event count and `written` for the entry test of the event loop and keeps the result of the device
  comparison in `r8` as the null fourth argument of `result`; ours keeps the count in `r0`. The listed test is
  `application.empty() || !isListed(application)`, and the record writes `event.m_application`. Ruled out: order of the
  eight totals, `int` and `short` counters, index declared outside, flags.
  Retry: The parked draft (retry850b/park_applications.cc) no longer compiles against the current headers
  (swdlContainer needs CASWDownloadCtrlDataContainerCore.h; CSWString::differs and isListed are gone); not retried
  further.

## TV tuner, software download jobs and Bluetooth services (0x8f90000-0x8fbffff, `tvhi01/`, `swdl/CHB*`)

Parked:

  - `08fa60cc` (`CGSwdlIpcWorker::init`): ours hoists the `CHBTrace` destructor address of the last two exits into `r12`, the
    firmware loads it at each exit. Ruled out: `else if`, no early returns, inverted tests, a scoped block, event and result
    locals, `-fno-gcse`, `-fno-gcse-lm`, `-fno-cse-follow-jumps`, with and without the aliasing and rerun-cse flags.
  - `08fa524c` (`CHBIpcBase::diagParser`): two instructions in the null exit are swapped (`*code = 0` against `mov r14,r4`).
    Ruled out: `code` as reference and as other byte types, the result type, `return *code = 0`, a zero local.
  - `08f91080` (`CSGExternalMediaPlayerDevCtrl::devctl`, a switch over the client request codes): all but one pair matches: the
    code argument of `eventName(command->m_code)` loads before `mov r8,r4`, ours after. Ruled out: locals, `const` and
    reference parameters, `volatile`, enum/struct arguments, free function, inline getters.
  - `08f90cb4` (`CSGExternalMediaPlayerDevCtrl` constructor): `r8`/`r9` swapped between the configuration and the notification
    pointer of the `createConsumer` call. Ruled out: locals for either argument, inline casts, a consumer local or reference.
  - `08fbeb2c` (`CtemicBthsApi::getCallid`): the zero for the `value` slot sits in `r0` and is stored right before the
    `CHBTrace` constructor call, ours uses `r1` and stores it earlier; the rest matches. Ruled out: declaration order,
    `result`/`value`/`callid` types, late initialisation, locals for the zero, `0xffff` and the trace info, `const` parameters.

## MOST properties and connectivity (0x8500000-0x852ffff, `most/`)

- Parked:
  - `0850ab34` (`CMostArrayc5d` constructor, class in `most/CMostArrayProperties.h`; 9 differences): the only array property
    with one row. The firmware loads the member offset 0x1a8 after the function id and the operation types, ours before.
    Same body as the ten matched constructors; 1600 orders of the eight member stores ruled out.
    Retry: the operation types last (after `m_1ac`) gives the firmware's tail but moves the 0x1a8 load ahead of the
    `m_14` store (12 lines); 38 flags and 30 branch weights change neither form.
  - `08515608` (`CPersistencySysCtrl` constructor, class in `persistence/CPersistencySysCtrl.h`): everything matches but
    `&m_transactionConsumer`, which gcse shares between its constructor and the final `subscribe()` call (a spilled slot)
    and the firmware computes twice. Ruled out: `-fno-gcse`, inline and free-function `subscribe`, copies of `this`. Retry: it is cse1 that
    merges the two `this + 300` (one left in the `.cse` dump); `-fno-cse-skip-blocks` and `-fno-cse-follow-jumps` cost
    more elsewhere, and ternary, `||`, `&&`, `do/while (0)` and empty-then forms of the second-instance check change nothing.
  - `0851dcd0` (`CPersistencyFileIO::processDeleteFiles`): clear and rescan both file lists, remove every file of the
    profile, rescan; the function pointers around the loops stay in `r10` and the first index starts as a copy of
    `result`, ours reloads them. Ruled out: shared or separate index, inline rescan helper, `^ 1` helper for the check.
    Retry: The final rescan belongs behind the if/else (the not-operable branch jumps to it: `if
    (!isFullyOperable()) result = -2; else { rescan; loops } rescan;`). With that gcse no longer joins the callee
    addresses of the two rescans and both keep r10; 3 lines are left: the first index is a copy of the spilled result
    made after the rescan (`mov.l @(16,r14),r13`, compare on r13), ours sets it to 0 before the rescan and compares
    the result. cse must not know the result is 0 there. Ruled out: `i = 0`, `== 0`, two-return predicates and
    `negate()` on the test, a bool local, empty `do/while (0)` in either branch or before the loop, a reference to the
    result, volatile.
    A pointer local to the result (`int *status = &result; *status = -3;`) does give the late load, but makes the
    result a real stack variable ahead of the spilled job pointer (slots 12 and 16 swapped). Reading the result
    through its address only for the final store (cast, `memcpy` of one byte, inline helpers by pointer or by
    reference) changes nothing.
  - `08521f3e` (`dataSetChecksum(data, size)`): sum of the bytes, every second one times 13; the toggled flag and the next
    pointer are computed at the top and copied at the bottom, with the sum in `r7`; ours updates them in place with the
    sum in `r0`. Ruled out: old/new flag locals, `for` steps, `bool`/`int` flag, conditional expression, `switch`.
    Retry: the firmware carries the old flag (`r1`) and the read pointer (`r2`, post-increment) over the back edge and keeps
    the new flag (`r6`) and the new pointer (`r3`, a copy of `r2`) only inside one iteration. `const char *cur = p++; int was
    = even; even = 1 ^ even; if (was) sum += *cur; else ...` is nearest (sum in `r7`, 13 in `r4`, both arms and the bottom
    copy right) but keeps `even` and `p` as the carried pair, three instructions longer. Ruled out: `value = *p++` with a
    `was` copy in every statement order, `next`/`nextEven` locals assigned at the bottom (while, do-while on `next`, for),
    the copies inside the loop condition or the for step, `!`, `^= 1`, `1 -`, `== 0` flips, `unsigned char` flag,
    `sum = sum + value` and `value * 13 + sum` operand orders.

## HDD manager, wave player, time and map view (0x08530000-0x0855ffff, `hdd/CHddMgr*`, `waveplayer/`, `ndr/`, `tmc/`, `mapviewer/`, `iconrenderer/`)

- Parked:
  - `08547b44`, `085478a0` (`CGWavePlayerDevImpl::processWaveSetUpCurrent`, `processWaveSetUpNext`): four values read from the
    property are stored to stack slots before they are copied to a `CWaveSetUp`. The addresses of the second and third
    slot take `r8`/`r9` in the original, `r9`/`r8` in ours. Ruled out: a by-value and by-reference `set`, single setters, named
    locals, reference locals in all mixes and declaration orders. Retry: the original's third slot address is live before the
    first getter call (so it cannot share `r8` with the getter's address, and the second slot's takes it); ours computes
    each address at its store. Ruled out: all 16 mixes of by-value and `const` reference parameters of an inline `set`
    (all by value is the closest; any reference costs 70 lines or more).
  - `0854c6ec` (`CHBGWavePlayer::fillContinous`): only `r9` (`this`) and `r10` (sample byte count) are swapped. Ruled out:
    size types, scopes and arithmetic forms, stream and synthesizer references, setters.
  - `0854dda8` (`CHBGWavePlayer::validate` of a set-up): matches except that `this` (`r9` in the original) and the address of
    the set-up's index, which shares its register with the result (`r8`), are swapped. In the PCM branch the configuration
    is read through a reference (`CHBWaveConfig *const &config = m_config;` inside `if (setUp.pauseTime() == 0)`, or an
    inline accessor returning that reference), which gives the original's `mov.w 0x134,r0; mov.l @(r0,this),r4` where a
    plain `m_config` reuses the `this + 252` base; the other two reads are plain. Ruled out for the swap: branch weights
    on every condition, the declaration order of result, index and trace, `unsigned char` and `const` index, an
    initialised result, a result copy, a `self` local, a flag local for `isValidIndex`. Global alloc
    takes `this` (7 references over 49 insns) before the index address (4 over 31); the two priorities are close.
  - `0854e22c` (`CHBGWavePlayer` play loop, 78 lines): the original loads the retry function's address at each call and
    computes the job base before the `isEnabled` test; ours keeps the address in `r13`. Ruled out: loop forms, gcse and
    loop flags. Retry: the original is 4 bytes longer. Its base `this + 0x1fc` for the buffer and its size sits in `r11`,
    a call-saved register, so it is computed before the `isEnabled` call and only used in the silence scan; the scan is
    strength-reduced there (size / 4 in `r7`, a walking pointer `add #4,r2; mov.l @r2,r1`), ours reloads the buffer and
    indexes it in every pass. So something ahead of the trace test already addresses the buffer. Ruled out for the scan:
    a words pointer local (80), a separate index (77, right length, but the retry counter then goes to the stack and
    `setUp` to `r13`), a `break` body (97 and 118), `while`, an empty block, a count local (101), `sizeof(int)`.
  - `0854c6ec` retry: only the allocation order of `this` against the configuration base and the size differs; the
    original gives `this` the lower register. Ruled out: branch weights on all eight conditions, `const` parameter and
    size, declaration order of result and trace, a `written` local, a `self` local, the wave branch as an inline
    helper (115).
  - `0854d110` (`CHBGWavePlayer::computeFragSize`, 20 lines): the original stores the `div` result to the stack and reloads the
    quotient, and halves the size in `r0`. Ruled out: `div_t` as `volatile`, with constructors, arrays, a union or a
    reference, and forms of the halving.
    Retry: the firmware reloads the quotient between the two word stores, which `volatile` never gives (its load
    comes after both), so the result is a plain 8 byte object in memory that is returned in `r0`/`r1`. Also ruled out:
    a pointer to the local, assignment after declaration, `hbDiv(...).quot`, a `const int &` to the quotient, and inline
    accessors taking the result by reference, by pointer or as a member function (all stay in registers).
  - `085490b4` (`CGWavePlayerDevImpl::buildMOSTStopMsg`, 30 lines): the original keeps the data length and the request's
    timeout 0 in `r2` and builds the fblock address in `r3`; ours has them the other way round and loads the 0 late. Ruled
    out: locals for length, timeout and address, their types, inline wrappers and derived request/header classes, and on
    retry seven more places and shapes for the length and the address (declared first or last, `int result` style).
  - `0854d1f8` (`CHBGWavePlayer::initDevice`, 217 lines, needs `-Iqnx/include -D__QNX__ -D__QNXNTO__ -D__SH__
    -D__LITTLEENDIAN__` for `sys/asound.h`): the logic is complete, but the original recomputes `&info` at each use and
    keeps the samplerate argument in `r13`; ours keeps `&info` in `r9` and spills the argument. Ruled out: declaration
    order, separate error locals, references, inline clear and range helpers, gcse, `bool` or `int` result.
    Retry: Storing params.mode before params.channel is closer (197 lines). In the firmware the params
    address of the first block (memset, mode, channel, base of the far fields) is its own short pseudo in r8, which
    leaves r13 for the sample rate; the far-field base (r9) and the constant 1 do flow into both branches, yet the
    rate and voices stores there and later use a second params address without a register (r0 indexed, or loaded with
    the constant first). Ours shares one address everywhere (r13) and spills the sample rate. Ruled out: two-return
    inline predicates for the fragment size test (also split the info address), a second folded condition on that
    test, a reference to params or to params.format from the size test or from the memset on, with the format or all
    later fields through it.
  - `08555a98` (`openSystemTime`, 64 lines): C, `-O3 -fno-gcse` like `timemanager/hbSystemTime.c`. It keeps its 0 and its
    result in own registers from the start. Ruled out: single and split returns, an inline body with a wrapper,
    `-fno-regmove`, `-fno-cse-skip-blocks` and the other `-O3` passes one by one. Retry, 7 lines left: with `-fno-rerun-cse-after-loop` added (the
    file's four other functions still match with it) and
    `int result = 0; if (!systemTime) { int error = openError; if (error != 0 && error != 2) { result = -1;
    *errorNumber() = error; } else { ...open and map...; result = isMapped(); } } else { result = isMapped(); }
    return result;` the code is the original's but for two allocations: the zero gets `r11` and `number` `r10` (swapped
    in the original, global alloc takes `number` first), and with that the `errorNumber` address is called through `r0`,
    not `r11`. How it works: cse1 reuses the dead initial 0 for `*number = 0`, the `mmap` offset and `systemTime = 0`,
    `-fweb` gives that web its own register and the `-1`/`isMapped()` web `r9`; cse2 would replace two of the zeros by
    the tested `and` value; the two inline checks are merged again by crossjumping, which is what lets the entry branch
    skip the null test. A plain zero local is single-set and its load moves to the first use. Ruled out for the swap:
    `number` declared at the top, explicit `result` in the three zero places, store order, swapped arms, `goto done` and
    early `return` forms (all worse).
  - `08534b90` (`CHddMgrJob::setDebugMode`, 18 lines): the original loads 0 again for the `info` argument of the first
    `hddMgrDeviceControl` call, ours reuses the 0 of the debug state local. Ruled out: `bool`, `int` and `unsigned` locals,
    a struct, reference setters, declaration orders. On retry: cse replaces the argument's own zero register with the
    `wasDebug` one, since both are in one block; the original kept them apart. Ruled out: a null `int *info` local in five
    places (folds the same way, or takes `r13` when used by all three calls), the two locals as one `long long` union (they
    move to registers and the constant to the pool), redundant `else` arms setting them again (cse deletes them), `volatile`
    on either or both (81 to 119 lines).
  - `08533efc` (`readPartitionInfo`): only `r8` (the mounted state) and `r9` (the result) are swapped. Ruled out: a local for
    the state, `switch`, inverted branches, a name reference, cse, gcse and regmove flags.
    Retry (allocation order is info, state, device; the state needs to come first): Bit-field flags, flags
    in a local, a 64-bit join helper, `!` and if/else for the writable flag, inverted and early-return branches, a
    space reference, the state stored as the zero, the name from `info` in the trace. The global rank at -Os is
    floor_log2(refs) * refs / live length: the state (4 refs over 18 insns, 0.44) loses r8 to info (26 refs over 165,
    0.63); the state needs 6 refs or a life under 13 insns, and its life already holds the three calls of the else
    branch.
  - `08557254` (`getStyleArchive`): matches with `const char archivePath[] = "/database/MMI3G_MapArchive.xar"` and the like as
    locals (`usrPath` passed to `CHBString` folds to the literal, and GCC adds a clobber of the `const` object to the
    `memcpy`, which keeps the address register `r1`). `split` sources cannot bind `.LC` literals, so it needs
    `splitfuncs.py` and `clscheck.py` to map them. `extern` strings copied with `memcpy` or as structs leave 8 lines. The
    archive is a function-local static (object `09ce0198`, guard `09ce0190`, `__tcf_0` `08557238`).
  - `0855fde4` (creates the "map2D" and "mapJV" views): only `r10` (the `MapRect` constructor's address) and `r12` (the
    0) are swapped. Ruled out: separate zeros of every type and place, statement orders, setters, default constructors,
    and on retry the zero and the heading declared later (worse) and the six cse/regmove/jump flags.
- No functions of their own (the first instructions belong to the function before, or static initialisation):
  `08557178 08557690`.

## Browser and audio management clients (0x8f60000-0x8f8ffff)

- Parked: `onMessage` of `CSGBrowserClientBase` (`08f68374`) and `CSGAudioManagementClientBase` (`08f811a8`): slot methods return
  `void`; a type switch in the order attribute, rejected, response; one function-level `int state` whose address goes to the
  attribute slots; responses are `int s = broker->xState(); const T &x = broker->x(); valid = isValid(valid, s);` per argument with
  `isValid` as `int r = 0; if (valid) if (state == 2) r = 1; return r;`. Every instruction then matches except registers: the broker
  takes r5 and the type r2, the firmware has them in r2 and r5. Ruled out: a broker local, block-scoped states and references,
  other load orders of type, id and sequence.
- Parked: `08f77930` (`CSmsTimeStamp::encode`, the reverse of `decode` in `sms/CSmsTimeStamp.cc`: `CDateTime::split` into one local
  struct of `CDate` and `CTime`, then `smsEncodeSemiOctet` per field, `unsigned full = fields.date.year; year = full % 100;`):
  the firmware keeps the returned count in `r13` and recomputes the address of the `CTime` member, ours keeps that address
  in `r13` and the count on the stack. Ruled out: separate locals, getters, pointer parameters, condition nesting, inheritance. Also ruled out: `used++` per octet,
  early returns, the count set before the split. The count has 3 references over 120 instructions, the address 4 over 88, so
  the count only wins with 6 or more references.
- Parked: `08f77810` (`smsDecodeSemiOctet`: `low = *octet & 0xf0` valid up to `0xa0`, `high = *octet & 0xf` valid up to 10, value
  `(low >> 4) + high * 10`): one instruction, the firmware loads the 10 of the multiplication again after the comparison with 10;
  ruled out: types of all three variables, `else if`, early return, `>= 11`, ternary.
- `08f6be34` (`CSGBrowserPayload(CValueStream &)`) runs to `08f6bebc`; its `R` range in `layout/MMI3GApplication.hnav.bodies` stops at
  `08f6be7c`. The source covers the whole function.
- `0935fc08` (clamp a point to a radius with sine and cosine): the firmware reads the clamped point back from memory for the copy, ours keeps
  it in registers. Ruled out: struct assignment, inverted test, early return, setters by value and reference.
- `08f8a608` (`dumpAttributes(int role)`, Bluetooth DevCtrl test): two pairs differ, both before a call to `08f8893c`: for the
  connections count and the passkey device the firmware sets `r4` (state) first and loads `r8` in the delay slot, ours
  the other way round. Everything else matches with one shared `int state` read before each `const T &` attribute.
  Ruled out: separate state locals, count and required locals or references, getters by reference, early return, loop
  forms.
- `08f78450` (`CSmsPdu::decode(int storage, const CHBString &hex)`): only the two argument loads of the `smsMessageType` call are
  swapped (firmware: storage, then the first octet in the delay slot). The octet count compared through
  `bool complete = true; if (decoded != size) complete = false;` with `result = SmsMalformed` set just before it gives the rest.
  Ruled out: types of storage, first octet and their parameters, a local for the message type, header flag forms.

  087be91c 087cfe34` start inside another function or are static initialiser glue. `087913cc 087a3270 087baca8`
  read their caller's registers.

## Round mmi-hmi86d (0x86d0000-0x8700000: software download, diagnosis, DSI; `swdl/`, `dsi/`, `fileio/`)

- Parked:
  - `086f6f48` (parse address ranges): the original loads the first byte to `r3` through `r2`, ours to `r0` through
    `r3`; about 130 shapes. `unsigned id = entry[1] | entry[0] << 8;` before the length gives the firmware's copy of the
    pointer with `add #1` for the second byte (the address of byte 1 is formed before byte 0 is loaded, so flow makes no
    post-increment) and the size; 29 lines are left. local-alloc gives the bytes 3 and 4 of the length `r1` and `r2`
    before the pointer, which then takes `r3` and leaves `r0` for the first byte; the firmware places the pointer before
    them. Extra references to the pointer and read helpers do not change that; no `-fno-gcse`.
  - `086e08e8` (find the image layout section): only `add r14,r1` and `mov #0,r12` swap before the two flags; 9 shapes.
    Retry: also not the condition without the stored flag, a `bool` flag, `== 0`, De Morgan, or
    `-fno-cse-skip-blocks`, `-fno-force-mem`, `-fno-peephole2`, `-fno-thread-jumps` (others make it worse).
  - `086ed3e8` (`CASWDLMountWorker` run): one scratch register left, the last `trace.info` goes through `r1` in the original
    and `r3` in ours. A `const` member in the packed-file class gives the three objects their own stack slots, an inline
    `setServer()` the string assignment; 30 forms of the tail, the event and the count do not move the register.
    Retry: the `trace.info` address is one gcse pseudo with 15 uses across 45 calls and no hard register, so each use is a
    reload, and reload hands out its spill registers round-robin: an earlier reload more or less in the function moves the
    last one from `r3` to `r1`. 38 flags and 30 branch weights do not.
- `086d2864` (`saveIgnoredImages`): a `const` member in both file classes gives all stack slots. Left: in the loop the
  original works out `&checksum` after the argument, ours keeps it in `r8` across it, which rotates `r8`, `r9` and `r10`.
  Ruled out: inline wrappers, references and pointers to the checksum, loop forms, pure string getters.
  Retry: the original's `&checksum` has no register at all (reload rebuilds it at the call, `mov.w; mov r14,r4; add r1,r4`),
  the first `operator[]` result has `r8` and the `~CHBString` address is loaded before the conversion. Ours gives the
  address `r8` (4 references over 60 insns, all in the loop block) and the `operator[]` result `r12`. A named
  `CASWDLString text(...)` or a `const` reference to it in a block gives the original's registers (23 lines) but
  destroys the two `CHBString` temporaries before `add`; the original destroys them after `~CASWDLString`. Named locals
  for the entry, the newline and the line move the slots (105 to 246). An inline `addText`, a by-value parameter,
  `self().add` and `operator<<` change nothing. The draft depends on `-fno-cse-skip-blocks` (216 lines without it: ours
  then shares the slot addresses the original rebuilds), so the real source has cse cuts the draft lacks.
- `086ede64` (`yyparse` of the ini parser): the bison 1.3x skeleton (`bison.simple`, pure parser, `alloca` stacks, returns instead of
  exit labels) with a string class as `YYSTYPE`, `YYFLAG` 32768 and `yysetstate`; 47 lines left in two places. The jump to `yysetstate`
  takes its delay slot from the target (ours from the block before), and in the stack growth the firmware leaves `r8` free, so
  `memcpy`'s address gets no register. Ruled out: `yyfree_stacks`, `yynerrs`, loop notes, `__builtin_memcpy`, forms of `alloca`,
  declaration orders, 38 flags.

## Round mmi-hmi902 (0x9020000-0x904ffff: infotainment recorder client, resource manager, sync sources; `irc/`, `most/`)

- Parked:
  - `09027a74` (`errorMemoryUpdate`): the original evaluates `connected == 0` first and the zero extension of the first
    parameter between the zone store and the sign extension; 25 forms of the block and of the parameter types.
  - `09027d74` (`logTelHfpCallDrop`): one instruction left, the first `data[0] = 0` has its own `mov #0,r1`, ours shares the
    zero of the later terminators; pointers, `unsigned char` and locals for it tried.
  - `090284e4` (`logSmsError`): `r8`, `r9` and `r12` rotate and ours spills one more parameter; 36 forms of the text pointer.
  - `09028df8` (`CGIrcFileContents` constructor): only the registers of the descriptor, size and count rotate.
  - `0902909c` (`CGIrcFileIOStream::open`): the exits of the first `creat` retry loop.
  - `0903b628` (`CGAllocLogDevCtrl::processExtAllocateResult`): `r8` and `r11` swap, the original takes the address of the
    channel list before `allocateDone`; aliases of list and payload, inline values and 24 local types tried. Its siblings are
    in `most/CGAllocLogDevCtrlResult.cc`.
  - `09024710` (`CTVProgramListFunction` constructor, function 0xc04): the body of its siblings in
    `tvhi01/CTVHI01ArrayFunctions.cc` with `setPartial(1)` after the row count; only the store of `m_opTypes` and the load of
    the address of `set` change places. All orders of the four statements, 24 other forms and ten flags tried.
  - `0904454c` (`CJobTable::checkForRevoc`): the instructions agree but `r8` (`this`) and `r9` (the quantity total, later the job
    index) swap. Shared and separate indices, the order of the locals, 9 forms of the increment by `isWaitable` and the loop
    conditions of the first loop tried. Its siblings are in `most/CJobTableCheck.cc`.
  - `09047dbc` (`CHBCentralResourceManager::handleWaitingJob`): only `r8` (the job table) and `r9` (the walked parent) swap, as
    in `0904454c`. Loop forms, locals for the state, the manager and the parent, inline lookups and an enum switch tried. Its
    siblings are in `most/CHBCentralResourceManager.cc`.

## Bluetooth handset, diagnosis and MOST device APIs (0x08fc0000-0x08feffff)

- Parked:
  - `08fc2a24`, `08fc2e80` (`CtemicBthsApi::respSmsRead`, `eventSmsPush`, 30 lines each): the original reloads `indexList`
    and indexes it with `shll2`, ours makes an auto-increment pointer of it. Ruled out: `int i`, pointer arithmetic, `while`,
    `goto` out of the loop, a const or reference parameter, a named message or index, the address of the parameter.
  - `08fc4b68` (`CtemicBthsApi::onCallForward`, 2 lines): the original loads the address of the enum lookup again for the
    query of a mode, ours keeps it in r12. Ruled out: inverted and split conditions, `switch`, a named reason, early return.
  - `08fc5b34` (`CtemicBthsApi::respPbkIndentification`, 8 lines): scheduling of `mov r13,r5` before the first enum lookup and
    of the load of `this` before the final release. Ruled out: declaration order, combined conditions, early release, `goto`.
  - `08fd1080` (`CtemicBthsCtrlApi::sendStringArray`, 29 lines): a zero register set before the command string is stored to the
    list pointer after the trace; ours has the same instructions with r8, r9 and r10 swapped. Ruled out: an error flag, an index
    variable, `break` and flag loops, flag before or after the messages.
  - `08fd837c` (`CDiagWrapperImpl::receive`, 14 lines): the original keeps the client of the delivery loop in r2 and addresses
    the data argument over r1, ours takes r0 for both. Ruled out: other loop shapes, `goto`, an inline helper, a copied client.
  - `08fd54ac` (the performance table of `diag/diagLog.cc`, 43 lines): the original reloads with r3 as well as r1 and r2, ours
    only with r1 and r2, and loads the record index before the table. Ruled out: counter types, a record copy, named quotients
    and times, `%` against a subtraction.
  - `08fcced8` (`CtemicBthsApi::onAddressBookResolve`, 5 lines): the zero of the list and the count is in r0 before the load of
    the parser's address, ours takes r1 after it. Ruled out: declaration orders, a shared zero, chained assignments.
  - `08fe3d38` (`Ctemicmicrophoneapi::onMicClippingStatistic`, 10 lines): the zero stored to the error pointer is in r0, ours in
    r1 or shared with the flag. Declaring `error, param, rest, token, it` before `clipped, channel, samples, failed` leaves only
    the initialisation block. The pinned zero that matched its siblings `08fe3bf8` and `08fe3c98` in `gcf/Ctemicmicrophoneapi.cc`
    does not match here for either pointer or both, with all orders of the counters and three places of `failed`. Also ruled out:
    all GCC 3.4.4 `-f`/`-m` flags, GCC 3.3, `__builtin_memset`, an inline zero helper, struct, union and array initialisers.
  - `08fe75e4` (`CGDSPSinkDTCPExchange::processMessage`, 8 lines): the event pointer and the zero of the text buffer have r8 and
    r9 swapped. Ruled out: declaration orders of the buffers and index, message before the trace, an early index.
  - `08fe84c8` (`CGDSPSinkDTCPExchange` constructor, 16 lines): after the open check the original computes `this + 64` again for
    `m_config` and `m_source`, ours keeps the register of the timer listener base. Ruled out: inline helpers, a local copy of
    `this`, a reference to `m_config`, inverted condition, `-fno-gcse`, `-frerun-cse-after-loop`, the `-fno-cse-*` flags.
  - A sweep of 29 optimisation flags improved none of `08fc5b34`, `08fd1080`, `08fd837c`, `08fe3d38`,
    `08fe75e4`; `08fd54ac` only went from 43 to 41 lines with `-fforce-addr`.

- `08c7c6b8` (time of day with a zone from microseconds): 28 instructions. Needs the literal `zone * 3600000000ULL`
  (a constant at `09808108`, so its own file with `.rodata=09808108`), a separate u64 `local`, and
  `remainder(local, 1000000)` before `seconds = local / 1000000`. The firmware keeps a second copy of `zone` in `r6`.
  Ruled out: about 80 forms of the divisions, helpers and locals.
- `08c7c970` (`CHBDateAndTime::set(date, time, zone)`): 11 instructions, register names only (8 with a u64 day count).
  The body is `daysOfDate(date) * microsecondsPerDay + time.toMicroseconds(zone)`. Ruled out: inline and reference
  multiply helpers, locals, operand order. Read from the dumps (draft `out/drafts/08c7c970.cc`, 22 lines): the firmware has the zero-extended day count as a 64-bit value in r1:r2 and the constant in r3:r4 (so `mov r8,r4` waits); ours leaves the day count to global (r6:r7) after local gave the constant r1:r2. Ruled out besides: signed 64-bit, the product in a local, the sum in two statements.
- `08c7cdf4` (`CHBCrc::update(unsigned char)`): scheduling only, the same difference as its twin `086c4ca8`; the
  firmware saves `r14` and `pr` first and stores the value before it loads the width. Ruled out: order of the final
  xor, an unsigned char index, mask and value locals.
- Not functions of their own: `08c74f84`, `08c77fd4` and `08c7d6e0` are static-init glue. The bodies layout starts three
  character comparers four bytes late: `08c7a19c`, `08c7a1b2` and `08c7a1de` should be `08c7a198`, `08c7a1ae` and
  `08c7a1da`.

## MME ripper and folder jobs (`mme/`), 0x83d0000-0x83effff

- `083ef244` (`CGMmeFolder::searchForSubDir`): one place differs. After `readDirectory` the firmware stores `entry`, clears
  the flag and tests `entry` reloaded from its stack slot; ours tests `r0`. The condition is
  `if ((isEntry = entry && name != dot && name != dotDot))` with `int isEntry`, and `stateName` is `const`. An `entry`
  passed or bound by reference gives the reload but swaps its slot with the flag's. Ruled out: `volatile`, inline
  predicates, assignment in the condition, `entry != 0`, ternary, eleven optimiser flags.
  In the plain draft both are spilled pseudos in the firmware's slots (`entry` 140, flag 148) and the test is done on
  `r0` ahead of the store; an `entry` set through an inline `nextEntry(directory, entry)` taking `dirent *&` has the
  reload and rotates the three slots (`entry` 148, flag 144, the third 140), in every declaration order. Also ruled
  out: the flag cleared first and set in an `if`, nested `if`s, the flag assigned in a statement of its own, a
  `void *` return cast to `dirent *`, `entry` declared last.
- `083d831c` (`CGMmeRipImpl::onCopyStatus`): one place differs. The last branch, `else if (status.m_units == 0)
  progress.m_percent = 0`, and the `updateProgress` argument compute the address of `progress` again from `r14`; ours
  reuse `r8`. A separate `if` after the chain fixes the argument only. Ruled out: `switch`, `goto`, pointer, reference and
  inline-function forms, `progress` at function scope, `noRipProgress` copy, strict aliasing, gcse and cse flags.
  Also ruled out: storing `status.m_units` in the last branch, reference locals for the last store and the argument,
  `progress` declared after the first store, a `volatile` pointer (128 instructions).

## Bluetooth call handler

- Not functions of their own: `08c74f84` and `08c77fd4` are static-init glue.

## Static initialisers

`tools/genstaticreg.py <address> <function> <trace prefix> <out.cc>` writes the registration kind; `-e <address>` lists the
calls of any other. Parked:

- `092a0284` (`CGMapName`, 200 name styles of 60 bytes at `09d85f8c`) and `0926ba98` (`CGMapStyleConfigurationHolder`, 100 at
  `09d83cf8`): the firmware keeps a second pointer through the floats at +32/+36 and the byte at +54 in `r3`, ours computes
  `style + 32` on each pass. The floats from an inline pair constructor and the byte in an object of its own give the store
  order. Ruled out: loop forms, placement `new`, a real static array, nested constructors, `-fno-regmove`, `-fno-gcse`, `-O2`.
- `08d21210` (distance rounding tables `09d0cf6c`, `09d0cef4`, `09d0ce90` and units `09d0ce60`): real static arrays with
  `-fno-regmove` match except for the guard (`mov r12,r1; and r8,r1` for `and r12,r8`), and need their `.ctors` entry dropped.
  An inline `set()` per element with a `--remaining` counter after each has the right guard; the registers of the stores
  differ. Ruled out: all store orders, base pointers and references, placement `new`, a running element pointer, `-fno-gcse`.

## Device data and recorder events (0x08480000-0x084fffff)

- `084c4aa4` (`DDNotificationConsumer::processEvent`, device data notifications): 229 instructions on both sides; only in the
  arms `0x8000000c` and `0x8000000b` the proxy pointer (firmware `r1`) and the state (`r2`) are swapped. Ruled out: statement
  order, state type, state as value or reference getter, the same for service, user id and result, tests through a `bool`,
  an inline helper or `^`, a local proxy pointer, 20 flags.
  Also ruled out: one `state` variable shared by the arms and declared at function scope, before the trace object or
  at the head of the response case; `const` locals; a `const` proxy pointer global (232 instructions).
  Also ruled out: the states read as public members instead of through getters (no change); every value as a
  member, the state tested without a local, values as `const int &` locals (224 to 227 instructions).
- `084dc144` (`CInfotainmentRecorderDevImpl` worker event handler, IRC-MOST): 1152 instructions against 1150. The firmware has
  the length in `r13`, the message in `r12`, `this` in `r11` and reloads the `CMostPayload` constructor address; ours keeps
  that address in `r10`, which rotates the others. The last block info field (offset 18) is computed again from
  `offset + message`. Ruled out: data pointer, array references, offset types, a struct with the header, 30 flags.
  In the `1281` arm the firmware holds the address of the entries payload (frame + 24) in `r10` for its
  constructor, `setValue` and destructor (`mov r14,r10; add #24,r10`), where ours rebuilds `#24 + r14` each time;
  that register is why the constructor address stays out of `r10`. The block payload of the `1280` arm is addressed
  directly on both sides. In the error arm the firmware reads the code (`mov.w @r9,r1`) ahead of `add #28,r8`.
  Also ruled out for the entries payload: a `const` reference or pointer to it for `setValue`, a pointer local
  (`const` or not) used for every access, `= CMostPayload()`, the declaration after `field`, a derived class with an
  inline constructor (adds vtable stores, 1157), a second class name for the same constructor (1158; the register
  rotation of `this`, message and length stays).

  `0853d9cc 0853ede8 08552be4 08557178 08557690 085577c4 08558510`.
- AM/FM tuner devctrl and audio management, 0x835-0x838:
  - `08364828` (`CGAMFMTunerStub::updateActiveStation`):
    the code is equal, but the original keeps the addresses of the column and flag getters in callee-saved registers and
    puts one more station value on the stack. Ruled out: `bool`/`unsigned char` parameters of the station's `set`
    (`08360110`), getters by value and by reference, locals, an inline `set` wrapper, `-fno-caller-saves`, `-fno-gcse`,
    `-fno-regmove`, the waveband compare with its operands swapped, the station and waveband references declared in the
    other order or not at all, a `bool` valid flag, `const` on the info pointer and the frequency.
  - `083644c0` (`CTunerProperties::statusLastSituation`, stores the ten last-situation values into the devctrl and reports the profile state to the master FSM): 141 instructions on both sides; only r10 and r11 (`trafficSwitch`, `regionMode`, the parameters from r7 and r5) are swapped. Without `-fno-optimize-sibling-calls`. Ruled out: the three first stores through inline setters by value or by reference, in locals or reference locals, 20 flags.
  - `08368de4` (`CAudioMngPersistence::storeSoundSettings(int feature, stream &)`, writes the version at 1132 and each value of `m_ampFeatures[feature]` through `0810f3ba`): 88 instructions on both sides, the same difference as `08368ce0` (`08368cbc` is `__attribute__((pure))` when defined earlier in the file): for the second `08368cbc` call of the loop body the firmware loads the feature pointer and has `mov r10,r5` in the delay slot, ours has the load there. Ruled out: `int`, `const` and `unsigned short` element parameters, `const` getters, pointer, value and position in locals, inline wrappers on the value class and on the persistence class, pre-increment.
  - `08351dc4` (`CTunerExclusiveFSM` constructor; bases at 0 (`0808581c`) and 16 (`08351da0`), four primary virtual slots, timer at 116, three stations from 140): with real base classes and the eleven history stores written out 87 instructions against 90. The firmware keeps one 0 in r13 for the stores at 112 (initialiser list) and 164 (body) and has `this + 16` in a stack slot; ours loads 0 twice into r1 and keeps `this + 16` in r13. Ruled out: `bool` member at 112, the 164 store from the member at 112, `-fno-gcse`, `-fno-regmove`, `-fno-force-mem`, `-O2`.
  - `08352328` (`CGExclusiveFSM::abortSelectStation`, trigger of the `083524a8` kind whose arm calls handler slot 21 with `(const int &0, SStationHD())`): 140 instructions on both sides in the form of the matched triggers; only the frame differs. The firmware does not reuse the 256-byte `CHBFormatString` slot of the illegal-call arm: its `SStationHD` temporary is at 260, the `int` at 272 and `processed` at 276 (frame 280); ours puts the station at 4 (frame 268). Without `-fno-strict-aliasing` the slots are right, but the vptr load moves behind the `SStationHD` constructor call and `mov r13,r4` before the busy store. Ruled out: the format string as a temporary or bound to a reference, station or flag in named locals (11 instructions fewer), station by value, a `char` third field.
  - `083604dc` (`CGInformationActionHandler::updateStationInfoHD`: fills the HD stub station info at 112 through `08f6c7f4` from fblock functions 47/48 and the HD program (dual tuner) or from the active HD station, then notifies `0xc0000001`; needs `-fno-optimize-sibling-calls`): 192 instructions against 206. The firmware keeps `this` and the info reference in stack slots, the address of the second byte temporary in r10 before the first getter call and loads `08c57118` again for each text; ours keeps `this` in r11 and computes the temporaries late. Ruled out: casts on the byte arguments, byte and flag parameters as small classes with inline constructors, 14 flags.
  - `084268d8` (`CTVHI01DevCtrl::registerAudioSource`: with the audio management proxy at 708 and a connected tuner at 704 (slot 3) registers the source at 700 with the tuner slots 4 and 5 and one channel through `08390948`): 68 instructions against 67. The firmware keeps `this` in r8 next to the base `this + 700` in r10 and reads the source through `@(r0,r8)` into a temporary for the reference parameter; ours has only the base and passes the address of the member. An enum member gives the temporary but still reads it through the base. Ruled out: the three members as a sub-object with inline getters (the constructor `08424dc8` then differs too).
  - `08378630` is the static initialisation of the `CSoundSettingTable` ranges and trace infos (priority 0xffff); `083760c4`
    is the same kind of function. Both skipped.

    `set` wrapper.
  - `08365a08` (`CAudioManagementInternalEvent::processEvent`): the code is equal, but the original has `this` in r8 and
    the event in r9, and copies the event pointer before adding 24 for the byte value (`mov r9,r1; add #24,r1`). Ruled out:
    the event data through a reference, pointer, getter or copied event pointer, a wrapped or `volatile` byte.
- Telephony devctrl, 0x841:
- Video management, 0x843:
  - `0843641c` (`CVideoChannel::setVideoWatchdog`): only r9 and r10 (`enable`, `this`) are swapped; with an inline
    that picks enable or disable the registers are right and `tst r0; mov r0,r8` against `mov r0,r8; tst r8` is left.
    Ruled out: result by value and by reference, `const` parameters, connection and control in locals, `switch`.
    The result is one `int` set to 0 at the start, assigned by either call, then 1 or 0 at the end (the firmware
    returns it unchanged when there is no active connection). Declared before the trace object it takes r10 and `this`
    r8 (37 lines); declared after it, r8 is right and `this`/`enable` swap (25). Also ruled out: a separate status
    variable for the calls, `result = 1` before the error test, the inverted error test, `register`, the error
    declared before the trace, free and member inline helpers returning the call result or storing it through a
    reference, `?:`, a copy of `enable`, explicit `!= 0` tests, swapped arms on any of the three tests.
  - `08431dc0` (`CVideoControlInterface::getStatus(connection, int &activity, int &lock, int &standard)`: finds the
    viewport of feature 7, reads `{viewport, status}` with devctl `0xc0080506`, maps the control result like
    `setFeatureAtVP` and decodes bits 4, 5, 8, 9 of the status): 221 instructions on both sides; only r11 and r13 are
    swapped (the constant 7 of the two `const int &` temporaries and `status`). `int ok = 0; unsigned status = 0;`
    stand before the trace object, the request and the viewport byte after the first trace call, and the decode is
    `if ((status & 0xf0) != 0xf0 && (status & 0x300) != 0x300) { ... } else { ok = 0; ... }`. Ruled out: all 24
    orders of the four locals before the trace or after the first call, `request.status = status`, `viewport = ok`,
    `status` passed as the flags argument, a `const`, `static const` or plain `int` feature local (passed as an
    rvalue too), a signed status (`shad`), `?:` for the status, a copy of the status for the decode, a `const`
    connection pointer, the request initialised from the locals.
- DTCP device controller, 0x843a:
  - `08439188` (`CGDTCPDevCtrl::startMapping`: looks up the log device of `job->source()`, and when its slot 3 says available traces and sends an `SDTCPSetupFlags` (`0848c340`, destructor `0848c3a6`) through `CDTCPSetupClientBase::requestFlags` `08436de4`): 120 instructions on both sides; only the source key differs, the firmware ors the instance into the shifted fblock (`or r1,r2`) and stores r2, ours `or r2,r1` and stores r1. Ruled out: key in a local or reference local, reversed operands (loads swap), `+`, `^`, `* 256`, casts on either half or the whole, masks, inline helpers by value and by reference, `int`/`short` halves, with and without `-fno-optimize-sibling-calls`.
  - `0843a49c` (`CGDTCPDevCtrl::triggerAuthentication`): only r10 and r11 (`key`, `&m_contentKeys`) are swapped in the
    first loop. Ruled out: `const` key, key from two locals, map pointer or reference in a local, `while`, helpers
    taking the key by reference, one or two loop variables.

- Skipped: `0874b364` and `087680fc` start inside the previous function; `0873c510 0874d004 0874d940 08751750 08755568
  08758ad8 0875d2f0 08761a80 08766c08` are static initialiser glue (`priority == 0xffff && init == 1`).

## Navigation application, map viewer and HMI navigation (0x8110000-0x813ffff, 0x8560000-0x858ffff, `nav/`, `mapviewer/`)

Parked functions, with the best attempt and what was ruled out:

- `0858ef1c` CPNavUpdateCtrl constructor, 171 lines: the firmware recomputes `this+128`/`this+160` for the later requests, ours
  keeps them from the base constructors. Not: `do {} while (0)` or `while` around the trace, casts, a base pointer or
  reference, constant conditionals in member initialisers.
- `08562fdc` MapPresCtrl constructor, 32 lines: `this+1296` is computed after the temporary thread name, ours before. Not: implicit
  conversion, a thread object, a default argument, a wrapper class, `static_cast`.
- `0857e754` CPNavDBChecker::initLvm, 97 lines: the timer's zero is reused for `fdMap[0]` only and a second zero register serves
  the other stores; `sigaction`'s address is reloaded per call. Not: a named or `bool` timer state, `== 1`, a loop or counter
  over `fdMap`, reordered stores.
- `08131f68`, `081320e0`, 25 lines: the first `isEnabled` stays in `r8`. Not: counter placement, `while`, a shared or shadowed
  index, line reference, count local, inline helper, swapped arms, `continue`.
- `0813e7cc` calculateFirstRoute, 10 lines: constants 0 and 636 swap `r8`/`r9`. Not: an unnamed route, named constants or locals.
  Both are block-local pseudos, so local-alloc hands out `r8` upwards by `floor_log2(refs) / length`: ours has 636 with 4 refs
  over 98 insns and 0 with 4 refs over 82, so 0 goes first. The firmware's 0 must live 99 to 109 insns, born up to ten insns
  before the `setRIC_Routes` line. Not: an `int` or `unsigned` index declared at any of four places and used for `at()`, the
  index call or the result call (folded, or it becomes a stack variable), the handle read back for the result, `-1` stored
  before `setRIC_Routes`, the index call before the store.
- `0813dacc` CGNavAppRISM::processNavEvent, 66 lines, the RT2 ways loop. Not: `const &way`, shared index, `while`, pointer or state
  local, call order.
- `081235c0` setVisibleArea, 3 lines, store order.
  setVisibleArea: the x of the origin goes to the temporary point first and to the visible area second, ours the other
  way round. Both stores wait for the same load; sched2 takes the one with more dependents first, and the store through
  `this + 36` has the y store through the area pointer behind it. Ruled out: `setOrigin(x, y)`, a named point (copy,
  two-int constructor, field by field), assignment to `m_origin` directly (23 lines), `origin()` accessors, a `const`
  reference to the temporary, `int` locals, an area reference or pointer.
- `081110d8` setViewportToPositions, 21 lines, `r0`-`r2` in the `type == 1` arm. Not: a copy, a named value, mode outside.
  The registers are reload's: the call addresses and frame addresses have no hard register of their own, and the first
  difference is the address of the first `readPosition` call (`r1`, ours `r0`), which shifts the turn of every reload up to the
  end of the arm. Not: mode inside the block, `type` declared before the position, an `int` copy of the type, a `switch`
  (54 lines), `operator>>` for the mode (24). The draft needs `CHBMemoryStream &` to compile against the header.
- `0811a7e4`, `0811a8c4` CGMapCommandQueue run/processEvent, 52 lines: the member pointer test is GCC 3.3's.
- `081176e4` appendRanges 91 lines, `08117870` appendCards 28, `08117df4` updateRouteZoomability 63, `08118418` requestRouteRange 20
  (`r0` reused for the constant 1). Not: flag position, set order, helpers, named features, references.
- `0811d850` processTimerEvent 30 lines, `0811ebc4` transformedList 103 (trace pointer in `r10`, `this` in `r12`).
  `0811d850` is down to one swapped pair. The firmware builds the address of the maneuver three times: one pseudo for the
  result of `maneuver()`, a second for the argument and the destructor that gets no register (reload copies `r8` for the
  argument and builds `r14 + 20` again for the destructor). Ours joins all three in cse. A loop note between the address
  and the second call splits them: `while (0) { }` before the `if` gives 3 lines, but the note makes the `this` argument a
  scheduling barrier and the call address then loads behind it; in `static inline CGNavPosition *source(CGNavPosition
  *position) { while (0) { } return position; }` around `m_position` for the `maneuver()` call the second call matches and
  the member load is left behind `mov r14,r8` (the firmware loads it first; they tie and the earlier insn wins, and the
  result address is always emitted before the object expression). Not: the note behind the `if`, inside it, behind the
  call, before the declaration; `do { } while (0)`; `-fno-cse-follow-jumps` and `-fno-cse-skip-blocks`, alone and together;
  a pointer local for the member (64 lines); an inline function returning the maneuver; a test of the flag before the call.
- `0811987c` updatePersonalDestList, 11 lines: only the mode reference and the address of `info` swap `r9`/`r13`. The code
  is `bool isAdded = info.m_type != 5 & index == -1; if (isAdded) { ... } else if (bool isKnown = info.m_type != 5 & index !=
  -1) info.m_id = ...;` (the `tst r7,r1` of two flags is a `bool` of a `&`), the clear test stays `int isNewList = mode == 3;
  int isFirstList = mode == 1; if (isNewList | isFirstList)`, and one `int i` at function scope serves both loops. Left: both
  pseudos have 4 references and global-alloc takes the shorter life first, the mode with 115 insns before the address with
  118; the firmware has them the other way round, so three insns before allocation. Not: the counter declared before or
  after the lists, `info` before `ids` (43), a `bool` for the clear test, the known test as a statement, a type local, the
  id step as `++`, `+= 1` or with the arms swapped (16) or as a conditional expression (60), a reference to `info` in or
  before the loop (70).
- `0811d1c8` handleDCNavEvents, 41 lines, `r9`/`r10` swap in case 4. Not: `operator!=`, inline comparison, `switch`, a shared flag.
- `08116ac4` handleEventViewInterface, 134 lines, only a `this`/temporary `r9`/`r10` swap. Not: reference or outer flags, char
  count, view local, outer index, `switch`.

## Navigation and TMC controllers (0x8590000-0x85c0000, `nav/`)

- Parked:
  - `085ab8f4` (`CWndClient::requestWindowPane`): only the registers of `this` and `m_busy` are swapped (`r9`/`r8`). Ruled out:
    a named or temporary empty list, both branch orders, an early return, zero constants or `m_busy` as arguments, all flags.
    Retry: `this` and `m_busy` both have five references over 20 insns, so global-alloc's priorities tie and the lower
    pseudo (`this`) takes `r8`; under `-Os` branch weights do not enter. Named `int` locals for the three zeros make `this`
    live longer and give the firmware's registers but store the zeros before the reply base's vtable load (15 lines).
    Ruled out: one or two named zeros, the locals before the list, `switch`, base pointer locals for either call, a
    `const` copy of `m_busy` or of the window id, swapped member stores, `__builtin_expect` both ways.
  - `085cbd70` (`CVoiceNameWriter::write`): only `r1`/`r2` are rotated in the reloads from the first `buildLine` call on. Needs
    `isWritten = true` at the start and `int result = written; if (!isWritten) result = -1;`. Ruled out: const pointers, a
    static or `bool` `buildLine`, the declaration order of the voice tag ID, pointer parameters. Retry: at the first
    `buildLine` call the original has the callee address in `r1` and the reload of `secondReading` for the stack argument in
    `r2`, ours the other way round, and the same swap at `written++` and the final `info`. In ours the callee address is one
    pseudo for both calls (3 uses over 104 insns, no register, reloaded per call) and the argument store is reloaded first.
    Branch weights on all conditions change nothing.
- Skipped: `085c0540 085d1acc` start inside the previous function; `085cb1d0 085e4e34` are static initialiser glue.

## Display, key panel, audio and diagnosis device controllers (0x85d0000-0x85fffff)

- Parked:
  - `085d8ef8` (`requestAttributes`): the original keeps the entry in `r7` and reloads the folder from its stack slot for
    the folder trace, ours loads it to `r6` and passes that; the `memset` size lands in the delay slot in the original.
    Follow-jumps is on in the original (the zero type store reuses the tested `r1`). Ruled out: inverted test, test on
    the folder or the stored attribute, an inline constructor for the `memset`, declaration order,
    `-fno-cse-follow-jumps`, `-fno-cse-skip-blocks`.
    Earlier rounds: the real `memset`, `-fno-builtin`, by-reference mask helpers.
  - `085d7388` (audio management constructor): the firmware has a dead `mov r9,r4` in front of the stores of `m_284` and `m_288`,
    everything else matches with the `memset` of the features declared under another name. Ruled out: nested structs. Retry: a `pure` member
    called for an unused value in the initialiser of `m_284` leaves nothing behind either.
  - `085eb11c` (`requestFadeToOpacity`, 49, same size): the reload registers rotate from the "already has opacity" block on.
    The comparison is `static inline bool sameOpacity(const int &a, const int &b) { if (a == b) return true; return false; }`
    tested as `if (sameOpacity(displayable.getRestoredOpacity(screen.getID()), opacity) != 0)`: that gives the firmware's
    `movt; tst`. Ruled out: other `bool`, `int` and helper forms of the comparison and of `contains() != 1`, a do-while around
    the lock block, the display name helper by value and by reference.
    Retry: the firmware uses `r0` as a reload register at the `getID` call of the debug block, ours never does; 44
    spellings of the `isEnabled`, `contains` and `sameOpacity` tests change nothing.
  - `085f5834 085f58e0 085f598c 085f5a38` (`CSGDisplayManagementProxy` requests 10 to 13): the store of the value goes into the
    delay slot of the call, ours puts `mov r0,r5` there. Ruled out: store orders, inline setters by value and by reference,
    local copies, a separate event pointer, an `int` result.
    Retry: two nested structs at `+56` and `+120` with inline setters, `-fno-optimize-sibling-calls` and the store order
    a, c, b give the firmware's instruction order with `r10` and `r11` swapped (b in `r11`); the order a, b, c gives the
    registers and fails only on the delay slot, because reorg cannot move the b store past the c store. So the source order
    is a, c, b and local-alloc has to rank b before c although b lives one insn longer: with two references each c always
    wins. Ruled out: `const`, `unsigned`, `long`, `short` and enum parameters, c by reference, reference and accessor forms
    of the two structs.
  - `085facac` (`requestKeyInputAvailable`): only the call-saved registers of the code, `this` and the key differ. Ruled out: key
    types and order, a reference helper, a 16-bit mask.
  - `085d8ef8` (file attributes request): the reload of the entry is in `r7`, ours in `r6`, and the last argument of the
    `memset` is set later. Ruled out: an inline clear, the real `memset`, `-fno-builtin`, by-reference mask helpers.

    types and order, a reference helper, a 16-bit mask. Retry: global alloc takes `code` first
    (ours shifts it in place for the key source, which gives it a second set and five references), then the key, then
    `this`; the original shifts a copy in `r1` and ranks key, `this`, `code`. Ruled out for the copy: eight forms of
    the inline source helper (`int`, reference, `unsigned short`, own local, `>>=`), open code with one reused variable.

## Bluetooth controller and media services (0x89b0000-0x89cffff)

- `CMediaLauncherWorker` constructor (089c50dc, `/dev/medialauncher`), 4 words: the base register for the two stores after
  the first `FD_ZERO` (`m_running = 1`, the word after it = 0) is r3 where GCC reloads r2. An inline `FD_SET` helper is right.
  Tried: `timeval`-like structs, initialiser lists, store order, inline `FD_ZERO`, the file handle set in the body.
- `CSGUSBSDC` constructor (089c07f8), 3 words: the first upcast of `self()` (this + 244) is computed in r0 and moved to r4
  in the delay slot, GCC computes it in r4. Job threads and their `CHBJobId(noJob)` are separate members. Tried: locals of
  either type, inline wrappers, a member or a free function, an explicit `?:`.
  Retry 881: the upcast result is a pseudo of its own that global alloc places; its only copy preference is `r4`
  (the argument), `r0` is a plain preference through the `plus` with the call result. Copy preferences are taken in
  register number order, so the firmware's pseudo also has `r0` as a copy preference (the result itself copied to
  it) or `r4` conflicts with it. The second upcast (offset not yet in a register) is the same in both.
  Retry: also ruled out an inline function or inline member doing the upcast, a listener local (declared with or
  before the call), a `CSGUSBSDC *` local for one or both calls, a reference wrapper and a `reinterpret_cast` done in
  place (`r0`, but the null arm goes and `r11`/`r12` swap). Without if-conversion the value is still in `r4`.

## Browser integration (0x839-0x83c, `browser/CHBEZWorkerThread_*.cc`)

- Parked: `083c17e0` (`CHBEZPlusWave::getCaps`, only the register of the first store's constant 1: `r3` in the firmware, `r1` in ours.
  Statement orders, locals before and after the null test, `const` and an `else` arm ruled out).
  Retry 881e: `r3` means the constant is alive while `this + 64` (r2) and the bar width (r1) are set, so its store came
  later before scheduling. Ruled out: all 5040 orders of the seven stores, 528 forms with `width`/`height` locals (types,
  orders, the trace reading locals or fields, the count stored last), a count local set before the test, a validity flag.
  A never-running loop after any of the stores or before the first does not move the constant either.
  Retry 881ex: `r3` is what global-alloc gives a count pseudo that lives from before the null test, once local-alloc
  has put the bar width in `r1` and `this + 64` in `r2`. A `count = 1` local set before the test does not stay there:
  it has one set and one use, so `update_equiv_regs` moves the load down to the store and local-alloc gives it `r1`
  again. Ruled out: that local with and without `barWidth`/`barHeight`/`width` locals, an inline setter taking
  count, width and height (the constant is then loaded last), an inline `capCount()`. Open: a second use or set of the
  count that leaves no code.

- `08071a84` (`CHBProxyMux::proxy(name, known)`): the format string of the failed check and the index searched for in the other
  arm have separate stack slots (268 byte frame), ours share one (256); `known` is tested without `extu.b`, which only
  `(address == noThread) ^ 1` gives. 30 forms tried (temporaries, early return, inline report and lookup helpers).


  The slot at fp + 16 holds three temporaries in turn (the thread address before the loop, the one behind it, the
  component link) and gcse makes one pseudo of its address: 8 references across 256 insns, which in ours outranks the
  found index (6 across 158) and the registry (4 across 97); the address of `m_components.at` takes r13 the same way. In
  the original both lose, the frame is 8 bytes smaller, and the address is rebuilt at each use (`mov #16,r4; add r14,r4`,
  reload's form for a pseudo without a register). One reference less on the temporaries would turn the order.
  The message part is settled: the original builds the link, then reads `m_address.m_thread` into r9 unextended, then
  allocates and extends at the constructor call. `short thread = mux->m_address.m_thread;` between a link and the `new`
  gives that (an `unsigned short` local or parameter is extended before the `new`), as a statement after a named link or
  in an inline `sendLoaded(const CHBThreadAddress &, const CHBComponentLink &)`. Named thread addresses free r13 for the
  registry but cost frame (44 bytes against 32): the three temporaries have to stay unnamed in the one slot.
- `080754ac` (thread-local component id, set): the firmware does `extu.w r1,r1` in place for the current id and extends the
  new id into r2 in the branch slot. Tried `unsigned short` and `int` locals, casts and an inline comparison.
- `08068cb4` (`CHBDeviceAdmin::processMessage`): same size, all but one spot matches: where a simulated device gets
  `m_isDefault = 1`, the firmware loads the constant before the address (`mov #1,r1; mov r4,r2`), ours after it, which
  shifts `r1`/`r2` in the next reload. Setter shapes, flag types and assignment orders ruled out.
  Retry 881e: the constant is the first instruction of the non-null arm there (it fills the `bf.s` slot), so it is set
  before the address is formed. 612 sources (the twelve orders of setter, call, `handled = 1`, `found = 1`; the value as
  `1`, `true`, `isDefault`, `isSimulated`, `instanceId == 0`, `handled`, `found`; setter, member store or a value local;
  `int`, `bool`, `unsigned char` flags) keep the eleven lines.
  Retry 881ex: every form ends as the same RTL before sched2 (copy of the device, `add #124`, the constant, the store):
  a constant pseudo with one set and one use is moved down to its use by local-alloc whatever block it was set in, and
  one that crosses the call is replaced by reload at each use. sched2 then takes the copy first because its chain is one
  longer. Ruled out: `int`/`bool`/`unsigned char`/`const` value locals set before the null test or before `indexOf`,
  with the setter or a direct member store; setters taking `const int &`, `const bool &`, a modified or copied
  parameter; one value local for the flag, `handled` and `found`; `found = handled = 1`; a double assignment;
  `handled`/`found` set before the call and passed to the setter (34 to 35 lines). Open: what gives the constant's
  instruction the priority of the copy in sched2 (a longer chain behind it, or a load instead of a constant).
- `0807ea8c` (the backtrace writer): the logic is known (lock guard, three strings, block-scoped text buffers, a scan of
  the stack from the caller's address), the first third matches. After that the firmware keeps the return address and
  the stack end in stack slots and reloads the callee addresses; ours keeps them in registers. `volatile` on either local
  and `asm` copies ruled out.
- `08077994` (`CHBStringIterator::operator-`): the character length table value must be extended in its own register
  (`extu.b r1,r1; cmp/hi r2,r1`) and the next position copied before the length test; `p += length; if (length > 6)
  p = end + 1;` in the function body with a second local for the loop step is closest (17 lines). Inline helpers are worse.

## HB framework 08080000..080affff

- `080875b8` (`CHBMOSTServiceRegistry::onInstanceChanged`): everything matches except two stores at the top; the
  original stores `this + 64` before the `instance` parameter. A local copy of the parameter as `unsigned char`, `int`
  or `unsigned`, before or after the other locals, does not change it.
- `08087940` (`addServices`): the original loads the constant 1 into `r11` at the top of the loop and again in the
  `state() != Reassigning` branch, and stores it as the argument of `setPower(1)`. A flag set to 1 there, as `int` or
  `bool`, with three forms of the branch, gives no second load.
- `08087bc4` (`replaceServices`): `const int state` gives the original's slot copy; 8 lines are left: where `add #-4,r15` is scheduled,
  and `&services`, which the original keeps in `r8` from before the loop. GCC 3.3 gives 16, a reference or temporary for the address no change.
- `0808d530` (event forwarded to a handler): `r7` and `r3` and the order of two loads. Helper, reference, pointer and `volatile` forms do not
  change it.
- `080ab8e4` (`canCreateSessionRESULTMessage`) has `this` and the parameter set in swapped registers, `080ae940` its result in `r11` instead
  of `r9`, `080aba70` (`writeSessionResult`) one `extu.w r9,r8` where ours has `extu.w r5,r8`. `const` parameters do not help.
- `080a82e4` (array of records): the branch for size 0 reuses the loaded size as the constant 0.
- `080af5bc`: the original keeps the address of
  `m_language` in a register. `080af7c0`: the trace info literal is loaded twice, 8 lines left.
- `0808de88` (`CHBLogDevRegistry` destructor): the original copies the loop index to `r10`. `080969e4`: compare of two 16-bit addresses, 22 lines.
- `080abecc`, `080ac30c` (START ACK and STARTRESULT ACK readers): the second `CHBParaTag` local, in another branch, takes the first
  one's stack slot in the original; ours gives it a new one (frame 84 against 60 and 64).
- `080ad7cc` (method message dispatcher): the same slot problem, and the result in `r13`; 48 lines. The conditions need the `isEither` and
  `isNeither` helpers of `CHBFunctionProperty.cc`. A `reportStatus(status, const int &)` member changes nothing here.
- `080adb30` (session processing reply): the original keeps `mov #1,r9; tst r9,r9` for the `written` flag, ours threads the test away.
  `080aded8` (session error): the flags sit in `r9` and `r8` the other way round.
- `080a1a9c` (`CHBFunctionPropDynamicArrayOfRecord::writeRecords`): the original starts the record loop and the parameter loop from the
  `position` register, known to be 0 there. A loop starting at `position` gives that in the first loop, with `cmp/pl` instead of `cmp/ge`.
- `080a6864` (its `vf30`, sending after insertions and deletions): code and branches agree, the registers do not: the original spills
  `this + 64` and keeps the session object in `r9`, ours the reverse.

    Also ruled out: the loop variable declared or zeroed before the trace object or before the first trace call,
    the `find` result in a local, `< 0`, a `const` key, copy-initialised key, a reference to the key, the key's halves
    in locals, `highByte`/`lowByte` on the key, the reversed loop test, an `unsigned` counter.


## DMS SQL jobs and base library (`dms/`), 0x8310000-0x833ffff

- `08320968` (`CHBSqlJobOpenDatabase::execute`): one register copy. The guard on the function list loads `m_functions` into `r1`,
  copies it to `r4` for the loop and reads the count through `r1`. Closest: `if (m_functions) { functions = m_functions;
  for (int i = 0; i < m_functions->count() && result.isOk(); i++, functions = m_functions) ...`, which merges the two
  pointers. An empty asm on `functions` keeps the copy but moves it two instructions down. Ruled out: pointer and
  reference locals, inline accessors and predicates, `&&` guards, one-pass loops, `__builtin_expect`.
- `08332a0c` (`readRows` in `CHBSqlConvert.cc`): two reloads. The firmware stores the `offsets` parameter and reads it back before
  `count()`, and loads the zero for `left` before the pointer store. Ruled out: parameter as pointer, `const` or alias,
  every order of the pointer, `left` and the buffer, forms of the capacity, one-pass loops, asm uses.
- SQL service (`dms/CHBDmsSqlServiceImpl.h`), registers only:
  - `0830fa40` (`startQueries`, 10 lines): `kind` goes straight to `r0` and the job to `r3`, the firmware keeps `kind` in `r5` and the
    job in `r1`. Ruled out: switch, nested `if`, inline creator, other pointer types and `const` copies.
  - `0830eb04` (`openTable`) and `0830b098` (`appendQuery`): `tables` and `index` swap `r12`/`r13`, in opposite directions. Both have
    the same reference count. Ruled out: loop forms, inline helper for the add branches, gcse/regmove/cse flags.

## Navigation MOST devices and proxies (0x81b0000-0x81dffff)

- Parked:
  - `081c9e88`, `081ca548` (`SSDevImpl::onExtAllocSR`, `onExtSrcConnSR`; the other two handlers are in
    `most/CSSDevImpl_requests.cc`): same code with an `isAllocated(source) || prepare(source)` test, a device stream and a proxy
    `connect`. Only `r8` and `r9` are swapped between the `writeByte` address and the stream (later the request temporary and the
    handle copy). Ruled out: chained and inline stream writes, a stream reference, a named request, a source or fblock local,
    the gcse, regmove, scheduling and cse flags.
  - `081bd544` (`CNavDeviceRouteGuidanceCtrl::updateTurnList`): copies the turn list at proxy + 376 and writes a 4-byte zero to an
    empty payload before `setTurns`. With a zero local the vptr load of the write comes one insn late; with the size variable passed
    itself only `bf` against `bf.s` is left. Ruled out: inline, reference and base class writes, const, unsigned and struct zeros.
    The zero local is right (the store is in the fall-through block). In sched2 our vptr load has a memory dependence on
    that store (cost 1, so `mov r9,r4` goes between); in the original the load follows the store in the same cycle, which
    is the cost of the anti dependence on r1 alone, and the rest is then the order the size variable form gives. Ruled out:
    stream references and pointers declared before and after the zero, a payload reference, the zero at function scope, a
    data pointer local, an empty `while (0)` between store and write (3 lines, the function pointer load comes early),
    strict aliasing, a `const` stream class for the write (other address code). The test file needs
    `_ZN9CTurnListC1ERKS_=0x081cfe88 _ZN9CTurnListD1Ev=0x081cfe44` and the function ahead of the others in
    `CNavDeviceRouteGuidanceCtrl_updates.cc`.
- `081b08b4` (UTF-8 to Latin text encoder behind `copyDBString`, 1 instruction): the original loads the string header into `r0` and
  copies it to the text pointer (`mov r0,r6; add #17,r6`), ours loads it straight into `r6`. Ruled out: header by reference,
  copy, `const` pointer, second load from the source, pointer set before the length clamp, iterator class, gcse/cse flags.
  With the text pointer set behind the clamp (after `last`, or in the `for` init) the order is right and two lines are
  left: ours keeps the header in `r6` and adds 17 in place, the original holds it in `r0` and copies. Ruled out there: a
  second load of the header for the pointer (with and without the header variable), `&m_16 + 1`, a cast plus 17.
- `081b914c` (`CTMCServiceListProperty` ctor, 13 lines, schedule only): the sibling `081b9034` matches from the same source; here
  rows and columns are both 4. The best of about 40 statement orders and constant types is 8 lines (columns before functionId).
  Also ruled out: chained assignment of the two sizes, a pointer to the sizes, a named size (int, char, const), a loop.


## Hydra server (0x80b)

- Parked in `CGFileResource`: `080b2348` (`create`: the trace context and the `resource` reference swap r11 and r12),
  `080b27b8` (`pending`: the busy count in the trace is loaded with `@(r0,r8)`, ours reuses the base register of the test
  above it), `080b28ec` (`read` without check: the `length` argument stays on the stack and the `TimerTimeout_r` address in
  r9, ours the other way round). Ruled out: early returns, `do`/`while (0)`, local copies, getters, `volatile`.
- Parked in `CGMostFileResourceLocator`: `080b4124` (`found`): the address of the sized `CHBString` constructor and
  `&length` swap r8 and r12, and the second `readString` recomputes `&length`. Ruled out: wrapper inlines, pointer
  parameters, `int` length, declaration order.
- Parked in `CGnLogTraceAdministration`: `080b5c44` (`write`: remaining length and log buffer swap r9 and r10), `080b5d7c`
  (`traceAssert`) and `080b5f08` (`trace`: the two halves of the `length >= 0 & length <= available` test swap r1 and r2).
  Ruled out: operand order, `bool`/`int` helpers, locals, macros, minimum helpers, loop forms.
- Parked in the heap classes (`CHeapManagement`, `CHeapJobQueue`, `CHeapObjectBasePointer`, `CHeapMemoryHeap`), all with the right
  structure: `080b7830` (`allocate`: the block that takes the found object sits inside the trace test of the failure assertion),
  `080b7a00` (`stop`: address of the stopped flag in r9, ours r1), `080b8240` (`insertJob`: with a `const` parameter only
  the early return differs, its zero comes from the null job array); `080b9a40` (`find`: `const` pointer parameters bring it
  near), `080b9da8` (`allocate`: the store of
  the type comes before the load of the next object). No optimisation flag changes these.
- The Hydra server and heap sources need `-fno-rerun-cse-after-loop`: without it constants and addresses are kept in
  callee-saved registers where the original loads them again.

## Junction view (0x80ba-0x80cf, `mapviewer/CGMapJV*`)

- Parked in `CGMapJVRenderer`: `080bd944` (`updateViewport`: the point made for `setPosition` takes the stack slot of the
  size made for the default viewport, ours gets a new one) and `080bdb90` (`setManeuver`: the copy of the style base address stays
  behind the `distanceChanged` test, ours fills a delay slot before it). Ruled out: named locals, block scopes, constructors and
  inline helpers for the first; inline predicates, early returns and negated tests for the second.
- Parked in `CGMapJVView`: `080c0db4` (`selectSign`: same instructions, but the loop index and the sign list, and the
  appearance and the maneuver, swap registers; returning from an inline search fixes both and drops the separate result).
- Parked in `CGMapJVView`: `080c1884` (`createJunctions`: same structure; the tile and scene addresses are spilled differently,
  `(m_tiles + i)->` comes nearest).
- Parked in the 3D segments: `080c5704` (`CG3dPolyline::draw`: the original walks `this` with `@r1+` over the vertices and the
  amount and passes a second copy of it), `080c3c08` (`CG3dJVSymbolicTurn::calculate`: only the prologue is scheduled
  differently), `080c6aa0` (`CG3dJVSymbolicDoubleExit` constructor: the base address of the members behind `m_tunnel` is in r2,
  ours in r1) and `080cbd7c` (`CG3dJVSymbolicFork::drawBorder`: colour and amount addresses swap r9 and r10). Ruled out:
  argument and member orders, local copies, helpers.
- Parked: `0905afd8` (TMC stream writer `CSPHTmcSAStream`: the destructor and string-writer addresses stay in different callee-saved
  registers; nested tests, scopes, list references, loop forms and flags tried, best 581 differing diff lines).
- `090f0014` in the bodies layout is not a function start: it is the second part of `090efe5c` (`090efe5c-090effac` and
  `090f0014-090f0160`).
- Parked: `080cd158` (`CG3dJVSymbolicFork2::calculate(tile, street, isReversed, style)`; constants and control flow known, about
  90 diff lines). It needs `style` as a `const` parameter, `floorf` (`0804c594`) with `-fno-builtin-floorf` and the odd test in an
  inline `int isOdd(unsigned short)`. Left: the lane amounts of both sides stay unextended in r3/r7 across the stores to
  `m_points`, and the address of `m_right[0]` is formed after the `side()` call; locals, `max` helpers and member reads ruled out.

## TMC device controllers and data handling (0x80d2000-0x80fffff, `tmc/`)

- Parked:
  - `080dada4` (`CTmcKeyedStorage<CTmcRadiusKey>::erase`): its route and area twins match (`CTmcKeyedStorage.h`); here the list
    pointer is spilled to `@(76,r14)`, through `r0` in the firmware and through a `+64` base shared with the position in ours.
  - `080d39e0` (`CGTmcShmDevCtrl::responseTmcMessages`): the first test of the inner line loop compares a separate zero
    (`mov #0,r2`) with the count, ours compares the counter. The rest needs `else { while (0) {} if (debug enabled) ... }`.
    Ruled out: loop forms, the counter's scope and type, inline helpers, single flags. `080d5f4c` has the same shape.
    The separate zero is a variable of its own that holds 0 when the line loop starts and is referred to again further down:
    cse then keeps it as the register of the copied entry test (`C-BYTE-MATCH.md`, "First loop test against a zero of its own").
    In the firmware it has one set and one use left at allocation, so its `mov #0` is put next to the compare. With
    `int once = 0;` in the loop body and `while (once) {}` in the `else` branch the first cse makes the substitution, but the cse
    run after gcse undoes it (`once` and `j` are in one block path, and gcse has folded the later use). A preset `int isDebug`
    assigned from the second `isEnabled` keeps the substitution but also keeps a register (`mov #0,r9` per pass). Still open:
    a shape where the zero is not known in the second cse run (a label between its set and the loop). Ruled out as well: the
    zero declared at function scope, before the outer `if` or before the outer loop; the line dump as the `else` branch (block
    order turns over); a second empty `while (once)` before the constructor, before or after the dump.
  - `080de2bc` (`CGTmcDataHandler::requestTmcData_Details`): same shape and the same separate zero in the inner line loop; the `else`
    branch also forms the address of the trace object again, ours keeps it in `r13`. All but 11 lines match. Ruled out: counter
    scope and type, do-while wrappers, inline helpers, references to the trace, `max-cse-path-length`, single flags.
  - `080d79e8` (TMC details setter of `CGTmcShm2SGTmcDevCtrl`): the same separate zero, the registers around the first trace call, and the
    address of the country name, taken after `countryCode()` in the firmware.
  - `080d7df8` (its `requestGetMessages`): only the `CTmcMessageData` construction differs: the firmware loads the addresses of the
    event part and reception temporaries after the third and fourth `directory[i]` call, ours before. Ruled out: references to
    the entries, local or inline-made temporaries, casts, copy initialisation, appending the temporary directly, single flags.
  - `080f54c4` (`CTmcEvent::dump`), `080f7314` and `080f78a4` (`CTmcMessageData::toString` and `dump`): only the order of
    `mov rN,r4` and the load of the last `c_str()` in front of the first getter call of one long `format` line. Ruled out:
    `int`/`bool`/unsigned getters, `? 1 : 0`, casts of the string argument, single flags.
  - `080e9f0c`, `080e9e64`, `080e9dc0` (`CGTmcMsgQueueManager` constructor and destructors, class in `tmc/CGTmcMsgQueueManager.h`):
    the null-checked upcast of `self()` (`CTmcMsgReceiver::detach(self())`, `m_timer(self())`) is adjusted in `r0` and then moved to
    the argument register, ours moves first. Ruled out: locals, inline and template helpers, casts, `dynamic_cast`, `void *` and
    base class parameters, single flags. Everything else matches.
    The firmware's result lives in the register of the call result and reaches the argument register only in the delay
    slot, so that pseudo has no preference for the argument register or conflicts with it. Not: a receiver local with a loop
    note behind it, a late assignment, a `const` reference to the pointer, `&*self()` (all 9 lines in the destructor), a zero
    preset with an `if` (37), `self() ? self() : 0` (26).
  - `080e8f4c` (`CTmcDetailsQueue::send`, class in `tmc/CTmcDetailsQueue.h`): `requestDetails(request.messageId(), request.details(),
    jobId)`, `m_current = CTmcCurrentDetails(jobId, request.storageId())` and the message id into `m_current.m_data`; the second
    temporary is stored before the callee's address is loaded, ours puts the store in the delay slot. Ruled out: locals, casts.
  - `080dd928` (lower bound over the event codes, `CTmcEventCodeListFind.cc`): `int half = count / 2; if (less) { half++; count -=
    half; position += half; half = count; } count = half;` matches but for the `bf` delay slot, empty in the firmware.
    Ours copies the `cmp/pl r2` of the join into the slot. Not: a `for` with `count = half` as its step, `do while` under an
    `if`, `half` at function scope, a named result or element reference, a loop note in the arm or at the join; `continue`
    in the arm or an `else` for `count = half` (23 lines), a `bool` inline for the comparison (70).
- Parked in `dvd/CDiagDVDTestExecuteJob` (class header complete): `085e2b80` startTest matches except for the open result, negated with `mov #1,r3; xor r3,r8` where ours gives `tst; movt` (`? 0 : 1`) or `cmp/eq #1` (`^ 1`); `085e2578` readBlocks: the original keeps `bytes` in a stack slot and `this` in r12, about 180 lines differ. The three `insert` calls are the arms of a `?:` chain (separate frame slots for the temporaries).
- `080d0024` (`CGRGSParser::createCrossing`, class in `nav/CGRGSParser.h`): the code matches in shape with one `short` for the end of
  the road loop and the loop back over the roads before; the original spills `symbol` and the end as `int` and keeps `elements` and
  `count` in registers, ours spills `count`. Directions are looked up from the last range at `093e2128` when there are 8 segments.

## Navigation application state machines (0x814-0x817)

- Parked: `0814e088` (`CGNavAppLDSM::deleteDestination`, 276 bytes): the original tests `0 >= count` before the loop with the
  zero in its own register and reuses `this + 16` of the loop for the removal behind it; ours tests `i` and computes the
  address again. Ruled out: `for` and `while` loops with `bool` and `int` found flags in both orders, an index variable, removal
  inside the loop with `return` or `break`, a list reference. The two halves come apart: a found flag declared behind the first
  debug trace, set before `break` and tested as `if (!found) { warning } else { remove }` gives the entry test and the
  block order (40 lines left), but the removal is then reached only through the flag test, which the bypass pass threads
  after cse has run, and the file builds without the cse rerun, so nothing shares the address any more. A `goto found`
  out of the loop gives the shared address and the block order but no zero (a result variable of another type keeps the
  zero in r12 over the calls; an index preset to zero does too). A list pointer or reference local with the flag leaves
  24 lines: the address is then set before the entry test. Also ruled out: the flag tested inside the loop (the loop pass
  hoists the address, the removal computes its own), removal inside the loop with the flag set behind it. A flag that is
  never set with `goto found` out of the loop and `if (!isFound) { warning; return; }` behind it gives neither.
- Parked: `08149938` (`CGNavAppLISM::processEvent`, 4630 bytes): written out completely, about 30 lines differ in two places.
  The state of `IsExtendableByTown` is loaded with the offset in r0 and the proxy in r2, ours the other way round; and the
  search for the first `.` of the house number range starts with a test of the length against zero, ours compares it with the
  index. Ruled out: `for`, `while` and `do` loops, inline search functions, a length variable, the getter returning a value or
  taking the address first, `int` and class types for the state.
- Parked: `08147a8c` (`CGNavAppLISM::onMultiCriteriaData`, 1520 bytes): the original spills `this + 188` and keeps the address
  of the second unique characters in r13, its frame is 4 bytes larger. The statements agree. Ruled out: an inline function for
  the loop condition, `const` locals, the ways to combine the two full match flags.
- Parked: `08140b38` (`CGNavAppPoiInputSM::processEvent`, 2334 bytes): written out completely, 12 lines differ. Where the
  details of the selected location are put together, the original keeps the new `CNavLocationDetails` in r10 and the empty title
  in r11, ours the other way round. Ruled out: named locals, temporaries in a direct assignment, inline setters in the state,
  the state machine and as functions, implicit conversion of the title.

## Navigation core services (0x81e0000-0x81fffff, `nav/CSNC*Impl*`, `nav/CNav*From*`)

- `CSNCNavTrailMgtImpl::requestTrailStore` (081f4bc8), about 30 words: `this`, the data object and one shared zero hold
  r12/r13/r11, GCC keeps the length address in a register and rotates the rest. Tried: every order of the three locals,
  the buffer handling as an inline helper (pointer and reference), a named zero.
- `CNavSpeakerListRingSp::readNavCoreMessage` (081f1a10), about 12 words: speaker id built in r1 (GCC r2) and the spilled
  loop counter starts in r11 (GCC r1). The language word is read before the name is copied and split with
  `code >>= 16`, `code >>= 8`. Tried: all statement and declaration orders of the loop body, three loop forms.
- `CSNCNavPositioningImpl::readGpsRawdata` (081e6f44), order of six loads at the first field: the latitude is loaded
  before `this` is set up for the first range check. Tried: array and struct raw data, latitude from the message before and
  after the raw pointer, the counter increment moved. The year is masked in a second statement, the accuracy locals are
  declared before the satellites.
- `CSNCNavLocationInputImpl::readLI_Error` (081e1b54), branch lengths only: with an "unhandled" flag set in the default
  case the code is the same, but GCC takes the branch to case 51 as too far. A flag that starts at 1 has the right
  lengths and shares the 1 with the range checks. Tried: flag types, an inline lookup function, a zero request,
  `return` and `continue` in the default case, `goto` past the send and a warning block behind it. Retested: the
  flag that starts at 1 still takes the branch to case 51 as too far (34 lines). Two decisions differ and both span the
  first four case bodies: the branch to case 51 and the default branch of the 54/55 range check, which ours sends
  through the nearer jump the earlier range checks use.
- `CSNCNavLocationInputImpl::requestSDS_TranslateList` (081e291c), about 20 words: a 1 is stored in the slot of the result
  flag before the text loop and never read, and each entry's offset from the texts is added back. Tried: the flag set in
  the count check, the offset as a local. The flag's slot lies behind the spilled parameters, so it is a pseudo reload
  spilled (all of r8-r13 are taken over the loop) and the 1 was still live at allocation; ours deletes the set as dead and
  the flag gets r8 behind the loop. Ruled out: the 1 set inside the loop (first or last statement), the flag preset to
  zero, declared first; the offset in two steps, `unsigned`, integer casts, an index into `m_entries`, the text bound to
  a reference first (83 lines). `volatile` stores the 1 but puts the slot elsewhere.
- `CRouteManager::checkRouteAfterInterDestination` (081fef64), registers: `this` and the done flag swap r11/r13, and the stop test
  keeps `^ 1` in r0 behind the flag test where GCC makes `movt`. `-fno-cse-follow-jumps -fno-cse-skip-blocks -fcrossjumping` gives
  the accessor address its r8 before and inside the loop. Inline helpers for the stop test and for the scout job keep both flag
  tests as in the original. Tried: int and bool helpers, ternary and `||`, loops with break, a settings struct.
- `CSNCNavRoute_NewTrip::writeRoute_NewTrip` (081ea9d0), registers and about 10 words: the address of the order (r14 + 4) is
  built again for each use, GCC keeps it in r9 and moves `this` to r10; the first type loop is tested against the status
  register. A 1280-byte local follows the order. Tried: the order as reference and at function scope, a loop around it,
  the failure path as `else`, the message size in one and two steps (`size = length; size += 156` is right).
  The form `mov #4,r4; add r14,r4` at each of the three uses is what reload emits for a pseudo that got no register, so
  the address is one pseudo there too and all of r8-r13 were taken at that point; in ours the register of the data
  buffer address (`this + 0x918`) is free by then and takes it. `this` and that buffer address also swap r9/r10, which
  fits a buffer address that lives longer than ours. Ruled out: empty `while (0)` loops between the constructor, the
  append and the trace (cse ends its path at a loop end, gcse shares the address again).

## Navigation core, 0x8200000-0x8220000

- These files need `-fno-cse-skip-blocks`: every function that takes `CNavSemaphore` recomputes its address after a join.
  `acquire()` returns `int` (compared with 1), `release()` returns `bool` and its result is stored, which stops the tail call.
- Parked `0821f6ac` (`CManeuverListCalculator::updateSegment`): same length, only the scratch registers (r0/r1/r2) of reloads differ from the
  first `addLink` on; flag sets, order of link, index and distance, and forms of the reverse bit (flag evaluated before the link) tried. The
  functions in front of it, separate or `const` locals and `const` parameters change nothing.
- Parked `08204798` (`CGrmMostMsgReorder::begin`): only `this` and the zero swap r11/r13. `bool size = m_stream.size()` gives the right
  registers but normalises the value (2 instructions more); condition, helper and zero forms, branch weights and flags tried.
  The cause is a tie in global-alloc: `this` and the size (which cse also uses as the zero of both `CNetworkLong(0)`) are
  each used 4 times across 33 insns, so the lower pseudo (`this`) is allocated first and takes r13; the original gave the
  size the higher priority. One insn more in the life of `this` or one less in that of the size would do it. Ruled out for
  that: the positions through `int` locals (the address constants leave r8), named `CNetworkLong` objects, the size
  variable passed as the value.
  Global allocates the stream first (r12), then the tied pair: the first takes r13, the second steals r11 from the local that
  held the constructor's address. Also ruled out: a stream reference or pointer local, early returns, nested `if`s, inline
  helpers taking the object or the stream (their copies of `this` are merged back into the parameter's pseudo). One `__asm__ volatile ("");` at the top gives the registers (size 2424, `this` 2352) but keeps the prologue out of the body (14 lines); an asm use of the size and `CNetworkLong(size)` change the code. Draft `out/drafts/08204798.cc`.
- Parked `0820f8e0` (`CWhereAmI::describeAhead`): the direction byte is loaded before the frame pointer is set and the latter fills the
  delay slot, ours the other way round. `findNextIntersection` is void with an `int` direction; accessors, `const` and `volatile`
  reads, parameter types and flags ruled out.
  With `int direction = oppositeDirection(...)` as a local before the call the registers are right and only that order is left.
  In sched2 the frame pointer copy and the byte load become ready in the same cycle after the `pr` push and ours issues the
  copy first; the load depends on the pushes (not unchanging). Ruled out: a `const` field view of the candidate, `const` block and
  position parameters, a `const` local for the byte or the direction.
- Parked `082028e8` (`CGrmRouteGuidance::check`): with `-fno-gcse` and "start requested and already running" as an `if` before the
  `switch`, only a second `request == 1` test is left over; the firmware jumps past it. With gcse `this + 24` is shared and the
  registers change. The plain `switch` has the right length and the arms in the wrong order.
- `CRouteManager::getHRSectionsLevel1FromLevel0` (08200dac), only the order of argument moves at five calls: the firmware sets
  `r4` first and the constant in the delay slot, ours the other way round (`setOption(0)`, the two list getters, `execute`). The
  message, options and map display parameters are `const`. Tried: every mix of `const`, 26 single flags, the visitor through a
  pointer; without the job destructor it gets worse.

## NavCore TMC decoder and scout (0x08240000-0x0825ffff, `navcore/`)

- Parked: `0825d01c` (sets the traffic jam and other event flags of a message, 14 of 73): the firmware copies the event's address
  (`mov r5,r1; add #34,r1`) where ours steps it in place, and loads the shift count 25 earlier. Ternary, `bool`, `&&`, getter and
  reference forms and the event code's type ruled out.
- Parked: `0825bce8` (`CTmcEventDecoder::sendEvent`, 22 of 183): the firmware reads `text[1]` straight from the frame and early, and keeps the
  event code in `r10`, ours in `r8`. Two separate tests on the character (inline helpers or `goto`) are needed, `||` and `switch` fold to
  a range test. A struct with a leading marker character is worse.
- Parked: `0825d778` (parses the `PI`, `SEK` and `MGS` parameters of a source update, 28 of 176): the firmware has three zero registers before the
  loop and keeps the index only in `r0`. The loop reads `parameters[i]` everywhere; initialisation orders and an extra zero variable tried.
- Parked: `0825deb0` (`CTmcLocationDecoder::getLocation`, 33 of 112) and `0825e360` (`getAffectedLocations`, 2 of 135): both read the
  message id, a stack argument, from its slot at every use, before the job type constant. `long long`, struct, reference and pointer forms
  and all store orders ruled out. In `0825e360` the job is filled and sent by inline functions taking a pointer.
- Parked: `0824fd84` (checks the message tables, 39 of 312): the firmware keeps the table size and the message limit in one register (`r8`).
  Separate and stepwise size expressions ruled out.
- Parked: `082505c8` (channel selection, 24 of 123): the firmware enters the loop at the selection test at its bottom. `do ... while` with `&&`
  or `&` ruled out.
- Parked: `08252178` (selects the data messages, 145 of 286): the firmware puts two error exits in front of the inner loop and keeps `found` in
  `r10`. Manual inlining, `return` against `break` and ternaries ruled out.
- Parked: `082511e8` (combines events, 16 of 158): registers of the count, target and offset. Pointer target, `int` count, `memcpy`, `do ... while`
  and an extra index ruled out.
- Parked: `0824b354` (adds a scout job, 1 of 88): `mov #1,r1; cmp/ge r1,r4` where ours has `cmp/pl r4`. Everything else matches with:
  `int result; if (s_freeJobs) { switch (type) { case 1: case 2: case 3: if (!message) { result = -1; goto done; } fill; break; case 4: ...;
  default: result = -1; goto done; } next; s_freeJobs--; if (s_fewestFree > s_freeJobs) {...} result = -(s_freeJobs > 1); result += 1; }
  else { trace; s_jobsLost = 1; result = 1; } done: return result;`. The `cmp/ge` is the switch's own `type < 1` test, which combine turns
  into `cmp/pl` when the register holding 1 has no second use. `int result = 1;` at the top gives that second use (and the firmware's
  compare) but keeps the 1 in `r8` across the calls. Ruled out besides: range helper, `if` chain, case ranges, case order, an explicit
  case 0, `result = 1` at the head of the arm, a `for (;;) { ... break; }` around the switch or the arm.
  The 1 has to stay live behind the range test without crossing a call; the call-free paths (default, null message, case 4) have no use for it.
- Parked: `0824cecc` (adds a link's delay, 29 of 162): the firmware spills the key pointer and keeps the pace in `r13`. Key list as a struct or as
  array and count, index or pointer loop and inline key helpers ruled out.
- Parked: `082408fc` (rates a label, 12 of 103): one inline rating function called for near and far labels gives the shape; the remaining length
  is in `r9`, ours `r11`, and the length weight is loaded before the multiply. 56 parameter orders, separate helpers, locals before the `if`, C++ and
  `-fno-gcse` ruled out.
- Parked: `082492dc` (attaches a label to its parent, 7 of 196): each test sets a short 0 or 1 of its own (`bt.s; mov #1,r2; mov #0,r2; extu.w`).
  `unsigned short` variables, nested `if`s, ternaries, inline helpers, C++ and `-fno-gcse` ruled out.
- Parked: `082498e8` (moves a label to another parent, 54 of 127, C++): the firmware keeps the parent in `r3` and reloads `label->m_parent` for the
  priority test. An inline function for the traffic entry, C and `-fno-gcse` ruled out.
- Parked: `08249178` (joins the two trees, 56 of 98): the block for a common link stands in front of the outer loop. `do ... while` with `return` or
  `break`, `for (;;)`, assignment in the condition, an inline search, a found flag and `while (findTarget()) { ...; break; }` ruled out.
- Parked: `082475bc` (skips the way between two crossings, 95 of 207): the frame is 0x2f8 bytes with 12 way ends. The link is masked with
  0xffff7ffe in both branches; the option bit 31 is compared as `unsigned short`, bit 15 as `unsigned`. Open: the spilled end count (`@0x2f4`)
  and the word at `@0x2f0`, which ours keeps in registers.
- Parked: `08245ee0` (rebuilds the queue for a road class, 9 of 190): after `label->m_next = 0` the firmware loads the previous link, then the
  options, then the priority in the delay slot of the first branch; ours loads the link and priority earlier. `volatile` loads get to 6. Ruled out:
  C++, `do ... while (0)`, the loads in each branch, an inline function for the link, a local for the options. Now 12 lines apart with equal count (`out/drafts/08245ee0.c`, with the bit fields of `out/drafts/08245ee0.scoutLabel.h.patch`): a pointer to the slot as loop variable, `*slot = (*slot)->m_next`, the queued flag cleared as a one bit field (`label->m_isQueued = 0`, which holds the loads behind the store of `m_next`), the options read once through a plain `unsigned` pointer before the priority, the backward arm first, the keep test as one condition with `?:`, and a variable of its own for the waiting labels. Left: the two reload registers after the first arm (`mov #1` into r1 in both arms and the open queue restored through r2, ours r2 and r1) and `i = 0` before the store of the open queue. Ruled out: the arms the other way round, the link as a union with a direction bit.
- Parked: `08242074` (passes a label's better costs to its branches, 59 of 374): structure and calls are right (`switch` on the kind; state and
  flags with inline helpers; `isNoted` as a bitfield copy at bit 8). Open: the firmware computes `branch + 64` again after a call but keeps it over the
  queue calls (`-fno-gcse` gets 72), the region mode and the cost are tested with one `negc; movt; tst`, and the search for the next branch
  leaves a 0/1 value before the choice.

- `08261064` (TMC trace levels, seven `08e833b0` calls with five stack arguments): the firmware sets r4-r7 before the stack
  stores of every call, ours stores first. Ruled out: member function, default arguments, variadic, inline wrappers, locals.
- `082613e8` (TMC main loop): everything but the allocation matches; the firmware keeps the round counter in r13 and spills the
  idle counter, ours the other way round. Ruled out: scopes and declaration order, `volatile`, sharing the zero.
- `08264928` (TMC: format one event into a text): 151 of 152 instructions. The firmware keeps `size -= prefix length` in r9 and
  loads the unit before the first `mov #-1,r0`. Ruled out: early return, order of the target and length locals.
- `082664bc` (`CTmcRouteList::copyMessages`): equal instructions; the lost messages and the bit of the first loop get each
  other's register pair. Ruled out: shared and separate locals, order of declaration, `continue`.
- `08266d38` (TMC road expansion, close one road as a route segment): equal instructions; the open road gets r10 and its key r11,
  the firmware the other way round. The speed needs `unsigned long long scaled` set before the size test.
- `08266e70` (TMC road expansion, move to a position): 335 of 339; the firmware walks the road keys with a spilled pointer in
  either loop. Ruled out: one or two key pointers, indexing.
- `08264bb4` (TMC: country at a position): equal instructions; the firmware puts the default region object at the frame start and
  the position copy behind it, ours the copy first. Ruled out: inline by-value helper, error first.
- `08264e30` (`CTmcTrackLocationTables`, select tables by country): the firmware leaves the slots of the two regional tests empty,
  ours fills them with the first instruction of the target; 0-4 more instructions follow. Ruled out: `continue`, inline helper, `?:`,
  the iterator record used directly, negated `isEmpty`, single compiler passes switched off.
- `08267d30` (TMC car position, read link, heading and position): 160 of 166; the firmware keeps the "is matched" flag on the stack and
  tests the shared-state bit as a `short` (`negc; exts.w; tst`). Ruled out: inline helpers by pointer, `bool`/`?:` for the bit.
- `0826866c` (`CTmcTextDecoder`, take over a changed language): the address of the local text is loaded one instruction earlier
  in the firmware. Ruled out: a pointer local.
- `08268764` (`CTmcTextDecoder`, write a location name): 149 of 151; the firmware copies the request argument to a local stack slot.
  Ruled out: a second pointer local, single and early returns.
- `08269450` (`CTmcSiriusDriver`, decode an SDTP stream): 259 of 257, the logic is known; the firmware keeps the header bytes in r3 and
  tests the size bit in r5, ours uses r0 and r6, and it walks to the market with a pointer. The coded size needs its own variable.
- `0826b148` (`CTmcRdsDriver`, request switch): equal count; the firmware loads the 1 of the
  header before the flag test. The flag is an `int` tested with `<= 0`. Ruled out: order of the header stores, a local for the 1, `switch`.
- `0826e56c` (`CTmcServiceTable`, verify the chains): 96 of 93; with `bool isBad` and three `for (...; !isBad && i <= n; i++)` loops only an
  `extu.b` follows each negated call result, an `int` flag merges the loop conditions. Ruled out: inline negation helpers, `^ 1`, `& 1`, do-while,
  helpers that return `bool`.
- `0826ffe8` (`xacVectorTree`, build a vector tree under the lock): 104 of 106; the firmware tests the default access object twice after one
  `tst` (`bt`, then `bf/s` to the next instruction), ours has one branch. Ruled out: second test in either block, a copy, result variable.
- `0826f300` (`xacBuildVectorTree`, collect the vectors at a node, then the null vectors, with two inline helpers): 1502 of 1506, frame equal,
  everything before the null-vector helper equal except delay slots. Shapes that hold: `short level` as the sixth parameter, option bits 0-4
  through an inline `int` helper, `swap16` reading a `short` into an `unsigned` that is swapped in place and cast to `unsigned short`,
  `nextOffset = swap16(...); nextOffset *= 2;`, one function-wide `word`, `turn` (also the vector number of a reference) and `short i`,
  `if`/`else` for the turn count, one `target` pointer for the copied vector, `switch` on the read result in the null-vector helper.
  Open there: the firmware multiplies the vector count by 56 at every store, ours strength-reduces it unless the index is cast to
  `short`, which then loads it with `mov.w`; the current entry, the cursor and the vector number take r8, r9, r10, ours r9, r10, r8.
  Ruled out: a `goto` loop, do-while, inline copy helpers, `memcpy` against assignment, an index copy, a `short` count, every order of the
  four initial assignments.
- `08268a6c` (`CTmcTextDecoder`, write a message's location): 729 of 749, all blocks and the frame equal; the firmware keeps the element
  count in r0 and the return value in r1 (`mov r0,r1; bt.s; bra end`), ours swaps them, which shifts every early return. Ruled out: one exit
  with `goto`, one variable for both, call results in locals, the count set in an `else`.

- `083c79d6` starts 2 bytes earlier (`083c79d4`: the load of the vtable address belongs to it).
- `083ad57a` and `083ad596` start 2 bytes earlier (`083ad578`, `083ad594`: the `mov.w #352,r1` belongs to them).

## Navigation 0x822-0x823 (nav822)

Parked:

- `0x082399f4` (update scout link, 84): the flag mask `0x200000` is hoisted out of the branch loop into `r10`, which spills the length.
  Settled: a `short levels[2]`, a branch reference inside the loop, way id and direction split before the call. Testing the flag twice in the
  match condition is worse.
- `0x0823a090` (match scout links, 199): whole logic drafted, `way` belongs in a slot and `&wayCount` in `r13`. Locals in a struct, `int`
  parameters and `-fno-gcse` ruled out.

- `080ac830` (`CHBFunctionMethod::readABORTACKMessage`): the second `CHBParaTag` local has its own slot in the original (frame 116), ours
  shares the first one's (68), the reverse of `080abecc`. `switch`, `do ... while (0)`, early returns and a cleanup `goto` ruled out.
- `080af6bc` (6), `080aef60` (46), `080976a0` (137): drafted, cause not found. `08090970` (`CHBDeviceBase` read notification) is the base twin of `CHBDeviceSWDownloadExReadNotification.cc` with a second
  reply path for wrong functions.
- `080ab7ac` has no `F` entry in `layout/MMI3GApplication.hnav.bodies`.

## Navigation library 08270000..0828ffff (`xaclib/`)

Lines that differ in the best draft are in brackets.

- Schedule or operand order only: `08282770` (2, `shld` for `shad`), `0828b9c8` and `0828bb38` (2 each, constructor twins), `0828f7dc` (2),
  `0827d5cc` (2, order of two constant loads), `08280c98` (2, `exts.w` one place early), `0828bca8` (3), `0827c470` (3, `volatile` reads),
  `08289e3c` (4), `08271eb4` (4 as C++, 11 as C).
- `0828fa38` (8): the original loads the limit before it saves `pr`. A `const` extern gives that order, but then swaps `r9` and `r10` (24).
  Pointer, reference and accessor forms and no local at all give one or the other.
- `082732c0`, `08273360` (24, 25): 9 with an unsigned return of the swap helper. `0828266c`, `082826f0` (10): `r9` and `r10` swapped.
- `0827f8f4` (19), `082832c8`, `08283350` (20): the original has a separate last `return -1` block. A `result = -1` local gives 7 to 9 in the
  last two; `switch`, `goto`, an inline predicate and `if`/`else` ruled out.
- `08283580` (15): the chunk version is read again before its `> 8` compare. A `volatile` field and a pointer to the version ruled out.
- `08282170` (37): 9 with `-fno-gcse`, so an accessor or another variable split is missing. `0828bd5c` (30): the last compare has two
  `mov #0` results; inline helpers are worse.
- `082731ec` (50): the original keeps the element pointer in `r8` for the traces and the walk, and adds 28 to the table before it indexes.
  Integer types, byte offsets, a `switch` on the kind and a pointer to the entries ruled out.
- `082785b0` (90): the variadic trace; the original builds the argument list after the first trace call and keeps the pointers to the saved
  float registers unmerged. `va_start` first, an inner scope and `-fno-optimize-sibling-calls` tried.
- `0827735c` (189): decoder of coded names, an inline `short` function with the reader (20 bytes) and count of the caller; the original
  keeps the data pointer in `r4` and reads the number from `r5` throughout.
- Drafted without finding the cause: `082723a8` (6), `08270f7c`, `08281754` (7), `082798e8`, `0828b128`, `0828f8d4`, `082855e8` (8), `0828e04c` (8),
  `0827e678`, `0827e810` (9), `08286622` (10), `082754d0`, `08289db8` (11), `08274558` (14), `08279ec8`, `0828f034` (15), `082724a0` (17),
  `082721cc` (19), `08278cd0` (23), `08272548` (24), `0827fe84` (25), `08280a5c`, `08285f40` (26).
- Further off: `082760bc` (32), `08278004` (36), `0828837c`, `082743e8` (37), `0827e98c` (41), `082864f2` (43), `08271034` (55), `082725ec` (56),
  `08278478` (59), `0827a864` (104), `08272410` (114), `082757ec` (137), `0828c2cc` (150), `0827be2c` (207), `082740bc` (226, better as C++).

## Navigation functions 0x829-0x82b (`nav/`)

Parked functions, each complete in logic; the differences are what is left after the tries named.

- `0829df80`: which of two globals sits in `r13`. `08298c68`: `bt L` against `bt.s L; cmp/eq r10,r8`. 32 flag combinations on both.
- `0829e4ac`: `bf.s L; mov #3,r5` against `bf L`. `0829d470`: load and copy order of a short count: the original loads
  the count, sign extends it and copies it to `r6`, the mask result is in `r3`. A `volatile` count gives the extension but not the
  copy; count and index types, an inline `size()`, mask forms, parameter types and loop forms (450 combinations) stay at 19 lines.
- `082b5e74` (`r3` and a reload against `r10`), `082b044c` and `082b063c` (`r8`/`r9`), `082b3f74`: register allocation only.
- `0829bb60`: `mov #-1,r0` in the first branch's delay slot. `0829dd64`: the third `isScoutRunning` call does not
  share `r9`. `082a1c28`: 46 lines, the address of the route list getter.
- `08294454`: temporary copy in the flags constructor. `08295dac`: the parameter's stack
  home. `08295fec`: `xor #1` on a member-pointer test.
- `082a6ab8` (delay slot), `082b0178` (result checked twice, 3 instructions).
- `082bba4c`: `subc; add` against `mov #-1; negc`. `082b5d20`: a mask in place of a
  branch. `082afc48`: the `return 0` block is not merged: the `!news` test jumps over a
  `bra` to the epilogue with `add #12,r14` in its slot, ours shares the label of the other returns. One result variable for the first
  three returns and one combined condition in three groupings change nothing.
- `082bb208` (send arrival): the original shares the address of `state->m_id` in `r3`; 13 lines. `082a86c0` (announce destination): argument
  order and the slot of `announcement = 15`; 37 lines. `08296fc0` (find junction): frame 4 bytes too large.
- `082a570c` (announce next): the tail only; the original keeps `add #-4,r15` in the slot, ours `mov #0,r0`. Ternary, `else`, result variable and
  `-fno-if-conversion` do not change it.
- `082a5db0` (announce next street): the original adds 64 to the position pointer and takes the part address from the frame; 78 lines.
- `082a3464` (`zfsc_look4scout`): `r11`/`r12` swapped around `scoutBreak` and the caller string.
- `0829e6d4` (`trystart_newweg`): the detour test is `length > 1999 && !isTurnPossible(...)` (the draft had it without the
  `!`); with that 127 lines differ, all from one allocation: the original keeps the kind in `r13` for the whole function, ours
  gives `r13` to the address of `08298b58` (4 references over 152 insns, priority 0.053 against the kind's 0.041) and to
  `08298d18`. In the original `08298b58` is loaded to `r0` for the first call and, with `082a1f38`, to `r8`/`r9` at the start
  of the detour body before the first inner call, so its three calls do not share one pseudo there. `-fno-gcse` gives the
  matching prologue and 150 lines. Ruled out: the two `break` tests joined with `&&`/`||`.
- `08290fac` (`get_triangle_val`): only the inner search's registers (`r10`, `r11`, `r12` rotated between index, inner index and object
  pointer), 30 lines. Loop forms, `goto`, reference parameters and nine flags do not change it.
- `082adcbc` (`zfdoit_mache_ggf_zielansage`): 31 lines. The trace function sits in `r11` where ours takes `r8`, and the announcement flags
  (2 when silent, else 3) come from `subc; not; add #3` against `movt; add #2`; the ternary, `3 - (x != 0)` and a decrement were tried.

## Speech driver for the navigation (`nav/CSecDriver*`, 0x82f0000-0x830ffff)

- `083013f4` `CSecDriver::retrievePhoneme(name, phoneme)` (-4 +3): the firmware sets a zero register before `phoneme.clear()`,
  tests the loop entry with it and reuses it for the entry name; ours tests `count` with `cmp/pl`. Ruled out: locals initialised
  early, do-while, a second index, a const table reference, nested ifs.
- `08303f70` `CSecDriver::streetName` (-4 +4): `mov r9,r4` and `mov r1,r5` swap around the call for the two
  `name.append(secTextContent(...))`. Ruled out: inline helpers, locals, reference casts, `append` return types.

## Navigation atlas, trail, terrain and gdb (`nav/`, 0x8ca0000-0x8caffff)

- Trail and terrain (`CGTrailController.cc`, `CGTerrainController.cc`):
  - `08ca0aa8` `completeGetContainer` (17 lines, registers): the firmware keeps the trace info in `r9` through the loop's trace and
    the list in `r12`. Ruled out: loop forms, inline trace helper, flags.
  - `08ca1bf8` `pushTrackpointUpdate` (8 lines): `r10`/`r11` of the trace info and the log address swapped, one load a store
    earlier. Ruled out: store orders, slot reference.
  - `08ca17d8` `requestFreeContainer` (2 lines): load order of `base` and `end`. Ruled out: operand order, pointer types, helpers.
  - `08ca16d4` `requestGetSingleContainer` (-16 +15): the firmware keeps `&accessor` in `r9` from the block's start. Ruled out:
    references, pointers, inline setters, destructor forms.
- Atlas (`CAtlasSurfaceModule.cc`, `CAtlasContainerJob.cc`):
  - `08ca6e50` `createSurfaceLevels` (6 lines): the zero of a new reference sits in the T bit (`clrt`, `movt`), ours in `r1`.
    Ruled out: flag types, constructor forms, early and late returns.
  - `08ca777c` `CAtlasContainerJob::execute` (-6 +7): the firmware leaves `this` in `r4` through the first tests and has the mutex
    in `r5`. Ruled out: inline token accessors, member `abandon`, statement order.
- Geometry (`coordinateDistance.cc`):
  - `08ca8144` `distanceBetween` (1 line): load order of the two `m_x`. Ruled out: locals, inline helper, nested ifs.
  - `08ca837c` `vectorLength` (-42 +39): absolute values, `x * x + y * y` through `08ca8d38`, 64-bit squares through `08ca8d4c`.
    Best is `__builtin_abs` with both sides widened to `long long` locals. The firmware computes the first absolute value in a
    copy and the second in place. Ruled out: written-out sign form, parameters reused, inline square, summing in one variable.
- Gdb (`CGdb*.cc`):
  - `08cac020` `CGdbTile::layerNumber` (9 lines): `r2`/`r3` of number and tile swapped, zero set before the test. Ruled out:
    return forms, conditional shift, tile types, copied id.
  - `08cad594` `CGdbRefTableCache::addReference` (7 lines): `r8`/`r9` of `this` and the count swapped. Ruled out: count types,
    decrement, reference, next-index local.
  - `08cadbb8` `CGdbRefCache::addItem` (7 lines): `r9`/`r10` of the trace info and the id swapped. Ruled out: index declared
    early, item pointer, direct array access.
  - `08caec3c` `CGdbCluster` ctor (-24 +23): the entry pointer and `this + 64` swap `r9`/`r10`, and the firmware copies the entry
    before adding 8 for the block count. Ruled out: if and conditional forms of the capacity, a count local, member order,
    loop forms, inline accessors. It needs a `CGTraceMark` local and `next += size` after the layer pointer.
  - `08caef1c` `CGdbCluster::requestHeader` with outputs (29 lines): the firmware keeps `level` in `r6` and copies it for each field,
    ours advances `r6`. Ruled out: inline accessors, separate shift local.
  - `08cafa8c` `CGdbCluster::tileAt` (6 lines): `sts fpul` of the first quotient belongs in the second call's delay slot.
  - `08cafb88` `CGdbCluster::tileId` (-24 +23, registers): level in `r3`, id in `r8`. Ruled out: shift locals, combined conditions,
    a split id expression.

## Hydra client and controllers (0x8c8-0x8c9, `hydra/`)

- Parked in the client: `08c84170` (`CGClient::processRequestEvent`: the block for a found request sits behind the trace's null test,
  ours in front of the event's constructor; loop, local, macro and nested forms ruled out), `08c85944` (`processAttributeEvent`:
  copy of the frame address and load of the proxy swapped around the inner jump table; proxy locals and the place of the switch ruled
  out).
- Parked in the messages and proxies: `08c8a6c8`, `08c8b08c` (`CGHydraMessage` constructors: the zero for the second position is
  stored two instructions later), `08c8b1b8` (its copy constructor: spill order of the member addresses), `08c89ce0` (the message
  register is copied and the first word stored before the type is loaded), `08c87c90` (stub attributes constructor, 3 lines),
  `08c88ea8` (r3 and r7 swapped, client in r10, ours r8).
- Parked: `08c89af8` (`CGHydraInterfaceProxy` constructor: one instruction; the first zero of the last member's `SGRouteKey` is stored
  two instructions earlier, while the same key in the middle matches). The `CGHydraMessage` constructors end the same way, so
  something after that last position is probably missing; empty constructors behind it, flags and key forms ruled out.
- Parked in the log functions: `08c81080` (range decoder loop, 4 bytes longer), `08c82fe8` (the window id stays in a register and the
  sender's address is spilled, ours the other way round).
- `08c8fbe0` and `08c8fdfc` (Atlas area tasks) use 64-bit literals, which a `split` source cannot bind (`08c8eefc` and `08c8efdc` did, see
  `CGAtlasSurfaceContainerId.cc`). `08c8f704`: 4 lines left.
- A default `SGRouteKey` built inside another constructor or assignment is scheduled differently in `08c907cc`, `08c96c24`, `08c99018`,
  `08c9908c` (the last two also need `CHBLIST_BASE_INIT`) and `08c9a640` (which also swaps r11 and r12). About 45 forms of the key's
  constructor ruled out; one solution should fix all.
- Parked in the GDB route classes: `08c90694` (`requestFreeContainer`: first and third offset swap r5 and r6; pointer orders, casts and
  inline checks ruled out), `08c93780` (`getLayers`: the route key is stored through `@(r0,r9)`, ours through a pointer),
  `08c9c26c` (`CGGdbRouteConversionTask::execute`: the sleep-and-leave blocks stay inside the loop, ours move in front of it; all loop
  and exit forms ruled out).
- Parked: `08c949d4` (`CGGdbController::close`: same instructions, the index and the database's address swap r9 and r10; index types,
  references, pointers, loop forms and an expanded reset ruled out).
- Parked in the Lit classes: `08c9e8ec` (extended element information task: the container reference's address is shared between the test
  and the destructor, ours shares the address behind it; aliases, inline checks and cse/gcse flags ruled out), `08c9fef4` (terrain
  header: the 64-bit size 4 is loaded at each use, ours once at the start; `if` nesting, `&&` chains, inline readers ruled out).
- Parked in the junction view: `080bf12c` (`CGMapSymbolicJVStyleDB::getTransformation`: everything but the lookup in the old value
  table matches; there the two trace calls keep separate stack adjustments and `row * size` multiplies the other way round. Found:
  `transformation` is a `*const` parameter, `findRow` a template over the array size, the old table's values are stored through an
  advancing `float *`. Ruled out: scopes, inline trace helpers, operand orders).

## IsDb library: route objects and lit search (0x8cb0000-0x8cdffff, `isdb/`)

Differences are the number of instructions of the best draft that differ.

- Order or scheduling only: `08cb03a4` 2, `08cb8a7c` route matcher constructor (one store) 1, `08cb9370` getElementFromReference
  (`extu.w` one instruction early) 2, `08cb1600` read 3, `08cbead4` 3, `08cb54d8` init_nach_laden 4, `08cd1eac` setValue (copy of
  `this` later) 4, `08cc7830` restart 4, `08cba5f0` getFirstUnconvertedRoutePart (stores around the visible block) 5, `08cd060c`
  getDistance 5, `08cc4b38` reAlloc 9, `08cc11d4` converted route constructor 12, `08cba878`
  knot killer constructor (argument loads earlier) 14. Statement orders were searched.
- One instruction more or fewer: `08cdf848`, `08cdf968` loadObject 2 each; `08cd15bc`, `08cdc7a0`, `08cbe318`, `08cc3250`: an
  `extu.b` that only one side has, with `int`, `bool` and `|` forms of the test tried.
- Same code, registers swapped: `08cb993c` getEndRoutePart (r8/r10, saved position and clip result) 6, `08cba110`
  skipRawRouteElementsByCoordBoundings (r11/r12, `this` and the raw route) 23, `08cd50e0` getRangeTexts (r1/r3) 7, `08ccbf38` countTexts
  (result in r2) 9, `08cd9434` restoreAddress (r8/r9, `this` and the second text) 48, `08cce738` findText (r10-r12) 14. Declaration
  order, extra locals and `*const` were tried.
- `08cbef74`, `08cbf0d0` (7 each), `08cbf1c8` 10, `08cc3b1c` 13: MRD object constructor, Destroy and GetObjects; the empty pointer
  temporaries land in other stack slots.
- `08cce1a4` getCodes 7: the flag that ends the loop is tested again after `next()`; a `bool` helper gives the second test but not
  the filled delay slots.
- `08cceb48` iterator seek 40: only the place of the two failure blocks, which the firmware has between the two ways the cursor is null.
- `08cd72e0` enter 80: `index` is spilled in the firmware and stays in a register in ours.
- `08cdc7d8` findCode 10: the 64-bit node is loaded in r3/r4 and copied to the result; ours loads r0/r1.
- `08cc141c` tile id of a route conversion 15: every member address is rebuilt from a second copy of the pointer.
- `08cd162c` search constructor 28: the members after the sub-objects are stored in another order; local search over it stopped there.
- `08cb3e70` tile element iterator 14: the zero of the `short` at 12 is a separate constant.
- `08cdb82c` 12: loop over array constructors tested at the bottom. `08cdbf04` 6: zero kept in r8. `08cdc3d8` 37: the text pointer is
  read again after `strlen`. `08ccb53c` 6: `not; and #1` where ours gives `xor`. `08ccded8` 37: column address before the increment.
- `08cd1d74` loadTree 51 and `08cd3750` collectTexts 11: the flags word is loaded again for each bit. `08cd2ce8` findCrossing 14:
  result variable folded in ours. `08cd2e80` readNames 94: `last` kept in r14.
- Further away, structure right: `08ccf6a4` 8, `08ccda44` 12, `08cd524c` 7, `08cd324c` 7, `08cc4e78` 16, `08ccc38c` 21, `08ccd97c` 23,
  `08cc7440` 26, `08cd14a0` 28, `08cb27dc` 8, `08cb0964` loadDirectory 19, `08cb16a8` read_prelude 20, `08cb56dc` 41,
  `08cb4fd4` 102, `08cbbc40` Reset 15, `08cbeb68` 10, `08cbdf60` 25, `08cbc0a0` copyFrom 39, `08cbb404` addCallback 56,
  `08cbc5c8` 110.
- `08cbca2c` getConvRoute has a function-static pointer (0x9d0aff8, guard 0x9d0b000) registered with `atexit`: needs its own file
  with an explicit data line in the layout. Untried.
- `08cdc57c` addCode 22: the first four value bytes stay in r8 next to the 64-bit code in r9/r10; ours reuses r8. `08cdc840` findJoined
  119: `text` is spilled in the firmware and stays in r14 in ours.
- `08cd6ac8` nextText 59 (register names ignored): result in r2 where ours uses r0/r3, with the return branches that follow; gcse shares the addresses of
  getLocation and position, which the firmware loads again. Tried: `while`, `break` and `return` loops, a start variable, isLast inlines.

## Navigation device controller (0x8d70000-0x8d9ffff, `nav/CGNavDev*`)

- Parked:
  - `08d83728`, `08d83864`, `08d839a0`, `08d83adc`, `08d83c18` (`CGNavDevCtrl::setRT2_*`, one body): 129 instructions against 128. The
    firmware loads `isEnabled` inside the loop (`r8`, shared by the two level tests), ours before it (`r13`). It also compares a
    separate zero with the line count, as in `085aba00`; setting `line` to zero again after `dump` moves closer without
    giving that zero. `CWndClient::receiveWindowPane` had both and was a flag: `bool isShort = true; if (trace.isEnabled(8)) { isShort = false;
    ... } if (isShort && trace.isEnabled(64)) ...` (see `research/C-BYTE-MATCH.md`); not tried here yet. Ruled out: all loop forms, post-increment, the scope of the index, an iterator class, `const int &`
    count, `continue`, a short or long index, inline helpers for the lines, one segment or the whole list.
  - `08d968a0` (`CGNavDevLIPrepareRouteSM::prepareNextPoint`): 626 against 624. In the waypoint branch the firmware keeps the address of
    `FUN_0855e064` in `r8` from the test on and uses it in both "Waypoint needs Details" requests, ours loads it again. Ruled
    out: a local for the result, a reference to the position, `&&`, inverted branches, inline helpers for the request.
  - `08d8da38` (`CGNavDevRTGetChildsCommand::processMessage`): 257 of 257, only the block order differs. The firmware puts the
    `return 1` of the path without a machine between the notify return and the follow-up request, ours puts it last. Ruled
    out: early return, both `else` positions, nested ifs, `goto`, `switch`, `do`, `while` and `for` with `break` or returns.
  - `08d89134` (`CGNavDevFunctionTable::find`, 1394 instructions): best 0.729 with a result local and `function = 0; break;` in every empty
    case. Empty cases that fall through or only `break` are merged into ranges and change the tree; `return 0;` in each gives the
    right tree, but the zero is loaded ahead of the switch and spilled.

## Orion database (0x8ce0000-0x8cf0000, `orion/`)

- Parked:
  - `08ce1688` (`COrionIndex::create`): matches but for one swap, the trace context in `r13` and the `index` reference in `r14`; ours
    allocates them the other way round. Needs a reader object with a destructor (it then lives on the stack) whose
    `read(T &)` forms the whole value from `data[0..7]`, moves the pointer, then stores. Ruled out: wrapping the index
    pointer, `created` locals, a shared loop counter (needed anyway), counters from `m_amount`.
  - `08ce1a1c` (`COrionIndex::getContainersInRange`): with `const UInt64 to` in the definition only two stack slots are swapped: the
    firmware has the copy of `to` below the spilled `visitor`. Needs `first -= (m_offsets[first] == from) & (first != 0)` and
    `break` in both loops. Ruled out: `const` on the other parameters, a local copy of `visitor`.

## Terrain and trail tiles (0x8cf0300-0x8cf0e00, `terrain/`, `trail/`)

- Parked:
  - `08cf0340` (`CSoarTerrainHeader` constructor): all fields are assigned in the body after `m_size` and the version (`m_24`, `m_20`,
    the magic, then `m_dataOffset`, `m_28`); the zero double and the address of the range are scheduled differently.
    Ruled out: orders of the double, the range and the last three members, a range constructor or reference.
  - `08cf093c` (`CSoarTerrain::getContainer`): the firmware keeps `this` on the stack and the oldest timestamp in `r11`, ours the other way
    round. Ruled out: entry references and pointers, a counter shared by both loops.

## XAC database (0x8cf0e00-0x8cf6100, `xac/`)

- Parked:
  - `08cf4730` (`CXacDataBlock::buildTable`): only the branch after the second `strcmp` differs, its delay slot is filled in the firmware.
  - `08cf4f54` (`CXacFileJob::addData`): the firmware loads a fresh zero for `m_error = false` in the last arm, ours reuses the
    one in `r0`. Ruled out: other nestings of the range checks, `return` against `else`, locals.
  - `08cf2fb8` (`CXacDb::checkIsFree`): the loops compare `cmp/hs i,m` in the firmware, `cmp/hi m,i` in ours, and fill other delay
    slots. Ruled out: casts, `break` with a flag, nested `if`s, a conditional expression.

## Map graphics (0x8cf6300-0x8cfff00, `mapviewer/`)

- Parked:
  - `08cf9444` (`CGColor::scale`, declared in `CGColor.h`): only the epilogue differs, the firmware pops the returned colour with
    `mov.l @r14+,r0`. Ruled out: a named result, a copy of it.
  - `08cf950c` (cosine, next to `getSine` in `GMapFloatTools.cc`): `index = angle % 360; index -= 270; while (index < 0) index += 360;`
    matches but for the copies of the argument before the division. Ruled out: `int`, `short` and `const` locals, a separate
    remainder, `angle - angle / 360 * 360`.
  - `08cf982c`, `08cf9a44`, `08cf9e5c` (`drawText` of a `CGMapJVOverlay`: with a font, with the font of a style database and four outline
    copies, with a clip rectangle, ellipsis and drawn bounds): all share an inlined anchor computation in front of `CGPRFEngine::layout`
    (margin for outline 1 and 2, then `CGMapJVOverlay` 24 as horizontal and 28 as vertical alignment, 44 as baseline). The firmware keeps
    `x` and a second copy of the rectangle's `x` in two registers, ours merges them; it tests `alignment & 1` with `tst #1,r0`. Ruled out:
    alignment helpers by value and by reference, `switch`, conditional expressions, direct member reads.
  - `08cfa844` (`blendGlyph(image, format, size, position, glyph, color, limit, isBlended)`, 32 bit and 4444 images, `CGLetterImageCreator`):
    the control flow matches with a `switch` on the format, `size.m_width + size.m_width % 2` as the 16 bit stride and the weights as
    `level / 15.0f`; stack slots and registers of both pixel loops differ. Ruled out: a level helper, the pixel pointer before and
    after the assertion, a stepped pixel pointer.
  - `08cfa2f0` (`drawGlyph(glyph, target, stride, begin, end)`, the four rotations of the 4 bit glyphs, `CGLetterImageCreator`): the same code
    with `const short &height = glyph.m_height` first in every case and `while (--x >= 0)` for the columns; the glyph data goes to `r2`
    and the height address to `r3`, the firmware has them the other way round.
  - `08cfb088` (`CGLetterImageCache::drawLetter` on a draw context): a `tst` of `isRotated` is scheduled earlier and
    `isRotated ? 0 : angle` branches the other way. Needs a named colour, centre and rectangle parts in each branch, the background
    colour and `baseline + CScreenPoint(1, 1)` as temporaries. Ruled out: other parameter types, an angle variable or helper.
  - `08cfba30` (`CGPRFEngine::createOutlines(font, glyphs, outlines, count)`, copies glyph 0 and glyph `count`, then `placeGlyph`): matches with
    `for (count--; count >= 0; count--)` and `goto failed`, except that ours fills the delay slot of the loop entry test. Ruled out:
    an index variable, `break` with a result, `while (--count >= 0)`.
  - `08cfbbac` (`CGPRFEngine::arrange` with the ink box, ellipsis when wider than the area): the firmware loads `glyph.m_width` again for the
    copy into the array, ours reuses the hoisted load. Needs `int ellipsis` cast to `UInt16`, `unsigned` switches and
    `(size - extent) / 2 + (position - start)`.
  - `08cfc1ec` (`CGPRFEngine::getExtent` of a `CHBString`, twin of `08cfc458`): `i` and `bottom` swap `r12` and `r13`, and the character code
    is zero extended after both arms of `isWide ? character : data[i]`. Ruled out: code variables, inline helper, `short` results.
  - `08cfd494` (`CGPRFEngine::layoutRotated`): `right` and `top` swap `r6` and `r7`. Ruled out: declaration order, `glyphs[i]`, a point for the origin.
  - `08cfe4f8` (`CGPRFont::placeGlyph`): the vertical origin is read in every case in the firmware, ours hoists the load above the switch.
    Ruled out: origin references and pointers, a position per case, constructor calls, direct member stores.
  - `08cff164` (`CGPRFont` constructor, declared in `CGPRFont.h`): matches except that the firmware zero extends the first and last code
    again for the size of the index table, and advances the data pointer in the arm for old versions instead of computing `data + 8`.
    Needs `CGPRFAngle` with its own copy constructor and assignment, `do` loops, a chained assignment for the zero rotations.
  - `08cfed3c` (`CGPRFont::createGlyph`): the firmware tests `angle < 0` again after the assertion and keeps `code` and `isExact` on the stack.
  - `08cfef10` (`CGPRFont::areCrossing`): only float registers differ in the two rotations. Plain `float`s, not `CGPRFFloat`; the four
    test vectors keep their own stack slots. Ruled out: coordinates as `int`, reused variables, factor and term orders, products as locals,
    `-=`/`+=` on the first product.
  - `08ee4ae0` (`CISPosFalt::load`): the firmware forms `this + 24` and `this + 40` once and reuses them. Ruled out: reference locals, order of the
    reads.
  - `08ee62f4` (`CISPosConnector::isPossible`: closed for the driving side, state 1, 3, 0 or 5, attributes 20, 48, 40, 44): the last test
    branches over `return 0` to `return 1` in the firmware, here the `1` moves into the delay slot. Ruled out: `if` chains, one `||`, `&&` with
    both returns, `? :`, a result variable, a `bool` return.
  - `08eebd00` (`CISPosParkingPossibility::update`): the address of `getPath` is loaded again in the first case instead of staying in `r12`.
  - `08eeec74` (`CISPosFaltDoubleCleanup::cleanup`): the first pair of comparisons gives `and; tst r1,r1` instead of `tst r1,r7`. Ruled out: `&` and
    `&&` in `int`, `bool`, `short` and unsigned locals, one variable for both pairs.
  - `08eeeed4` (`CISPosFaltLimitCleanup::cleanup`): `mov r8,r1` belongs in the delay slot of the first loop's `bt.s`.
  - `08ee7364` (`CISPosDemoRoute::read`): the firmware forms the address of the stack twid again in every round of the link loop. With
    `m_links[i] & 1 ? 0 : 1` 18 lines differ, with `~m_links[i] & 1` only registers. Ruled out: helper functions, declaration orders.
  - `08ee78e0` (`CISPosDemo::match`): the firmware forms `this + 89` and `this + 90` after the branch and uses 8 bytes less stack; the weight
    test is `(weight < 0) & (path != 0)`. Ruled out: orders of the stores, a candidate pointer or reference.
  - `08cff580` (`CGPathStepperSpline` constructor, declared in `CGPathStepperSpline.h`): the four B-spline weight tables match when written as
    `CGFixed` expressions without locals (`w1 = (3vvv - 6vv + 4) / 6` and so on, `v = CGFixed(i) / CGFixed(256)`). What differs is how
    the two groups of three words at 1752 and 1776 are cleared: the firmware steps a pointer. Ruled out: `CGFixed` members and
    arrays, a value initialised struct of two or three words, nested structs.

## Navigation MOST devices 0x8e0-0x8e2 (`nav/CNavExDevice*`, `nav/CNavExLogdev*`)

- `08e21afc` (`responseNav_DiskInfo`): 122 instructions against 123, 23 lines. The original computes the text buffer's address again before
  `setText` and before the destructor, and stores the state through its own address. The found flag before or after the trace, the state
  and the buffer, `int` and `bool`, a separate state assignment and a struct around both were tried.
- `08e22f70` (`requestRouteNewTrip`): 90 lines. The original gives the two readers separate stack slots (28 and 40, frame 56), ours share one
  (frame 44). Copy-initialised payloads, inline helpers by value and by reference, a split helper, a ternary and reference-bound temporaries
  were tried.
- `08e2676c` (`responseLI_ValueListGet`): right size (211), 41 lines. The handle, `this` and the start index sit in other registers. Best with
  the size read before the option count and the option set outside the loop.

- `CGSceneryData::traceCoverage` (08d195a0), 13 lines: `distance << 5` is computed before the visibility test of the previous
  argument, GCC computes it after. Everything else is the same with the visibility flag kept in memory (a one-element array;
  a plain int merges `priority || isVisible` into an `or`), the entry built by `hbMapEntry` and passed through an inline
  `find(const Entry &)`, `(areas - i) << 1` as the distance and the image bounds taken from the map entry. Tried: the shift in
  its own variable (moves registers), const variables, an inline colour helper, `margin - 1`.
- `CGMapStylePropertyTree::find` (08d1dc68), registers only: the child node and the remaining depth swap r8/r9. Depth 0 returns the
  node (or 0), then the subtree, then the `'*'` child with the path shortened step by step, the loop written out in both branches;
  the test for missing children or path is an inline int helper. A depth kept in its own variable next to a `const` parameter with
  `if (node) { loop }` blocks gives the right registers but fills two delay slots (5 lines left). Tried: an inline wildcard helper
  (reuses registers), one or two node variables, `for` loops, `return node` for the null returns.
- `CGMapStyleResourceParser::findGroup` (08d1d698) and `findTable` (08d1d704), loop addressing: the offsets follow the ids in one word
  array. The firmware keeps the index and adds `count * 4` per hit, GCC makes a second pointer for the offsets. The rest is the
  same with the assert as `if`, the search in the `else` and one return. Reading the count through an accessor each time brings
  `findGroup` to 17 lines. Tried: ids and offsets as struct fields, word pointers, entry pointers, references, offsets first.
- `copyRgba8888` (08d1e4e4) and `copyRgba4444` (08d1e708) of the map style images. The first differs only in registers: the opacity,
  the output pointer and the image sit in r9/r10/r11, ours in r11/r9/r10. The opacity keeps the last pixel's value when the alpha is
  negative and starts at 0, which is also the zero of the line constructors. The second (66 lines) keeps `(color >> 8) & 240` where
  GCC narrows the mask to -16, and builds `out + 1` before the value. Tried: int and byte opacities, channel helpers, the value in
  its own variable, `const` parameters, the opacity declared first.
- `CGMapStyleArchive::convert` (08d1ef8c), 15 lines, scheduling: the last zero argument of the second conversion is loaded before the
  image size, and the zeros of the error path are in r0. `isAllocated` as a `const` parameter gives its copy at 8(r14). Tried: size
  in variables, the format inline, the flags in a variable, the store order.
- `CGPathStepperSpline::moveSideways` (08d009b4), one `extu.b` on the test `index == 0 && distance < 0` of the backward loop. The rest
  is the same with `operator+=`, `while ((index <= count) & (distance != 0))` forward, an inline int `isBoth(a, b)` backward and
  `__builtin_abs` for the slopes. Tried: int and bool helpers, nested tests, int variables (all give `tst r0,r2`), the operands
  swapped, `+ 0` and `!= 0` around the test, `== 1`, an inline `isAt(index, distance)`.
- `CGPathStepperBase::setPath` (08d03dac), registers only. With standard flags the address of the second normal coordinate (8(r14)) stays
  in r4 for the whole function where the original forms it at each use; `-fno-caller-saves` fixes that and leaves r2/r3 and r4/r7 swapped
  in the point sums and the plain loop, plus the order of two stores after the scaling. The third parameter is the `CGPathBuffer` with
  `reserve(count)` inline (`-fcheck-new`), the fourth the sideways offset in 16.16, `m_smoothing` 64, 128 or 192 adds points in the
  middle. The condition with `reserve` needs `(...) + 0`, the result is one `isValid` variable, the squares are named variables before the
  length, the third middle point adds `points[i + 1]` first, and the sums for `points[0]` go through an int (`pointX += y.truncated()`).
  Tried: the coordinates as a struct, an array, copies and references, by-value helpers, the sums reversed, `const` parameters, a shared
  loop counter, `truncated()` with a local, all the scaling orders, twenty single flags.
- `CGMapLaneRecommendation::laneImage` (08d05088), registers only: the lane type and the image swap r3/r7. The image id is an int that also counts
  the type loop, the lane is a `* const` parameter, the types 128 and 129 give the two line images. Tried: the type as int, byte,
  const, before the switch, read again from the lane, a `do` loop.
- `operator-(CGPixel, CGPixel)` (08d0ba98) and `operator+(CGVector, CGVector)` (08d0f2f0), registers: the return slot in r2 is copied
  to r0 first and `b` is loaded before `a`. Tried: locals, members, a named result, the sums in the constructor body, const
  references, a destructor, a copy constructor, swapped operands.
- `CG3DRectangleSet::splitColumns` (08d0bbd8), 5 lines: the second rectangle loads the left edge before the top edge and the width
  between them. `splitRows` matches with the same shape. Tried: the edges in locals, the pixel constructor, the assignment order,
  every accessor or field form of the second rectangle's four arguments (162 combinations, 5 at best), a local for its left edge
  only, an inline wrapper around the constructor (16). Firmware order: left, width, bottom, add, right, store of bottom, top.
- `CG3DRectangleSet::subtractFrom` (08d0c824), 4 lines: at the inserts of the top and bottom pieces the address of the piece goes
  into r7 as `mov r14,r7; add #16,r7`, ours is `mov #16,r7; add r14,r7`. Each of the four pieces is inserted at the end when it is
  not empty and clears the result; a split part is removed. Tried: an inline append by reference, a pointer or reference local,
  the pixel fields, the negated emptiness test, copy initialisation.
- `CG3DRectangleSet::edgeCollapse` (08d0c410), loop structure: two index loops around `adjacentEdge((*this)[i], (*this)[j])` with
  `(*this)[j]` evaluated first; a collapse jumps back to the first loop, and the end keeps `mov #1,r1; tst r1,r1` of the outer
  `do while`. The four cases match (cases in the order top, bottom, left, right; two pixels, the merged rectangle, remove i, remove
  j or j - 1, insert). Tried: a flag as bool, int and char in both senses, in the loop conditions and as breaks, recursion.

## Map viewer value types and proxies (0x08d20000-0x08d3ffff)

- `08d30f1c` (path block `>>`): the firmware loads the bit-field word at +20 before the value read into the frame, ours
  after it. Ruled out: signed and unsigned fields, the value `int`, `unsigned`, an array or a bit-field struct, a pointer or
  reference to the block, the mask written out on an `int` (gives the load order, but the `or` lands in the other register).
- `08d3140c` (`CGMapPoiInfo::operator==`): the position compare takes both positions by value. With an `int` helper only the first name
  address differs (the firmware uses the copy of `other` in `r9`, ours the argument register); with a `bool` helper that is right but a second
  test of the result stays. Ruled out: ten bodies for each, early returns, ternaries, destructors, the flag sweep.
- `08d3af80` (`CGMapView::setAppearance`): the firmware masks the traffic bit before the style compare (`and #1,r0; cmp/eq`),
  ours in the branch after it. Ruled out: shift and mask, mask and `!= 0`, bit-field read, `bool`, inline flag helpers.
- `08d344e4` (`CGMapView::setTarget`): only `r9`/`r10` (tile and `this`) are swapped, which makes the byte copy of the tile's layer one
  `mov` longer. Ruled out: inline setters, a tile reference, `const` locals.
- `08d345b4` (`CGMapView::dragCenter`): storing the scaled x and y in the member through a reference before the stack copy gives the head. Left:
  the address of the camera control is loaded after the step in the firmware, before it in ours, and the target is cleared later. Ruled
  out: 90 forms of the scaling, the step and the tail.
- `08d33d6c` (`CGMapView::startPendingJob`): the firmware keeps the ready flag in `r8` and moves it to `r6` for the trace. Passing
  `m_window.m_isReady` and the call straight to the trace keeps it in `r8`, but loads it before the call instead of after. Ruled out: locals in
  both orders, inline helpers by value and by reference, a reused variable.
- `08d37244` (`CGMapAxisParallelRect::normalize`): five lines left. Setters for the size, the shift in two `int` locals and `m_origin -= shift` give
  everything but a second copy of `this` (`mov r4,r0`) that the firmware uses for the origin. Ruled out: `abs()` and `move()` members, separate
  point and size classes, reference locals, the shift by value.
- `08d3c54c` (`CGMapAxisParallelRect::intersects`): one pair is swapped, the firmware loads the height before `mov r15,r14`, ours after. What gives the
  rest: a point class with copy constructor and empty destructor, `operator+` taking the size by value, `int isInside = 1;` first and
  `if ((a || b || c || d) != 0) isInside = 0;`. Ruled out: forms of `end()` and `operator+`, accessors, the flag sweep.
- `08d3c3a0` (`CGMapRotatedRect::contains`): the firmware ands `i <= 3` with the inside flag and keeps both index copies; ours branches
  or strength-reduces the corner pointer. `int isOutside = side > 0; isInside = isOutside == 0;` gives its `cmp/pl; movt; xor`.
- `08d3e4c0` (`CGMapViewImpl::requestShowRegion`): the firmware keeps a second, always taken branch on `isAnimated`
  (`tst; bt.s; ...; bf.s`) and ors `#514`/`#512` in each arm. Ours merges the arms or drops the branch. Ruled out: one or two `if`s,
  ternaries, a separate mode or flags local.
- `08d33728` (`CSortedMap<int, int>::lowerBound`): the `rest` shape of `most/CHBLogDevSearch.cc` with the inlined three-way compare gives
  all but one branch: the firmware leaves the second `bf` without a delay slot, ours fills it with the `cmp/pl` of the loop test. Ruled
  out: other compare bodies, loop forms and flag sets.
- `08d3fac8` (`CGMapViewImpl::navInfoChanged`): the firmware loads the source state into `r1` and copies it to `r0` for the compare, and
  keeps the item id in `r1` over the test of the name mode; ours loads into `r0` and reads the id twice. Ruled out: a `switch`, a
  state reference, an id local, an item reference, ternaries both ways.
- `08d38944` (`CHBList<CGMapSelectedSegment>::remove`): the firmware computes `first - last` in a fresh register, ours writes it back
  to the spilled `first`. Ruled out: seven forms of the count update, `int` temporaries, the copy loop with `j++` and `i++` inside.
- `08d203e4` (`CGCarPosition` constructor): the firmware writes the tile's x before the two ints ahead of it and reaches 44/48 through
  the register of 72/76. Ruled out: 200 orders of the initialisers and body assignments, `clear()` members, nested structs.
- `08d20960` (`CGCarPositionData` constructor): the upcast of the timer's listener stays in `r0` in the firmware and moves to `r5`
  first in ours. Ruled out: a derived timer class, casts, a separate getter.
- `08d38090` (`CGMapRotatedRect::updateBounds`): declaring the centre first but computing the diagonal before it, both with setters, leaves 14 lines:
  the firmware subtracts the diagonal's x after the centre's y sum, ours before. The centre computed first gives the order but permutes
  `r0`/`r4`/`r5`/`r6`. Ruled out: halves as ints, a `square()` helper, a size class for the diagonal, `-=`, strict aliasing.
- `08d37b18` (`CGMapView::findObject`): only the copy of the tile key is scheduled differently: the firmware loads the tile's x before the
  layer byte, ours stores the layer first. A key class with an empty destructor and a copy constructor that assigns the layer first, `const
  unsigned short segment` and both tests written `(a || b) != 0` give the rest. Ruled out: all orders of the x, y and layer copies, setters,
  a base class, a `const` key, the flag sweep.
- `08d30138` (`CGManeuverDescriptions::read` of a payload, with a hex dump): one spot is left, the firmware stores the first byte of the line
  from the register of the index (`mov #0,r10; mov.b r10,@r12`). A line buffer whose constructor clears it gives all registers but its own
  zero; `line[0] = i = 0` shares the zero but swaps `r8` and `r10`. Ruled out: orders of the initialisers, loop forms, inline clear helpers.
- `08d3cdc8` (`CGMapViewImpl::requestShowLimits`): two spots are left. The firmware compares the from and to positions through one saved
  pointer to `m_to`, ours computes the address of `m_to.m_y` anew; and it loads the rect's width before the middle and the lower edge.
  `scale` rounded up by an inline function returning `float`, and the differences taken by an inline function of two `const double &`, give
  the rest. Ruled out: 15 forms of the compare and 25 of the middle.
- `08d37420` (`CGMapView::CGMapView`): one spot is left. Around the constructor call of the overlay at `0x9afc` the firmware loads the overlay's
  address and the client argument before the three zero stores at `0x9af0`, ours stores first. The changed flags followed by the overlay
  with the client as a flat initialiser list gives the rest. Ruled out: nested structs over 1, 3, 5 or all of the drawing members, an
  overlay wrapper or subclass, body assignments, a `const &` client, the flag sweep.

## Map viewer and TMC classes, 0x8d40000-0x8d6ffff

- `08d65468` (`CTmcMessageStore::collect`) needs `-fno-loop-optimize`: its loop exits stay inside the loops. The other
  functions of the class need the loop pass, so it has its own file.
- Parked `08d655f8` (`CTmcMessageStore::setLocations`, 75 lines): the original keeps `codes` in `r13` and `count` on the
  stack, ours the reverse; `-fno-if-conversion` gets the registers right (29 lines) but not the returns. Ten ways of
  writing the three location bytes, and `const` parameters, change nothing.
- Parked `08d60774` (`CGTmcVehicleDistanceFilter::insert`, 80 to 100 lines): the original keeps the result flag in `r13` and loads the
  address of `readPosition` again for each call; ours keeps that address in `r11` and spills the flag. Order of the flag and the
  reason list, one combined condition, `if (!isInserted)` tests, a loop over both ends and `-fno-gcse` ruled out.
- Parked `08d6ccd8` (`CGNavDevRTSM::onError`): one instruction off, the vtable load of `setState(m_specialReturnState)`
  comes before the store to `m_specialRequest`, in the firmware after it. The function id has to be read again into a
  local before `stateText()`. Ruled out: `int` and `short` parameters, casts, locals and references for the state.
- Parked `08d6ded8` (`CGNavDevRTSM::updateNextNode`): only the order of two stack arguments of `requestSections` differs
  (the found flag is stored after the zeros). Ruled out: literal 1, a local flag, `isRequested` for the zeros.
- Parked `08d5d734` (`CGXvpParser::parsePaths`, the path decoder of the vector pictures): the frame is 80 bytes, ours 100. The
  firmware keeps the position in `r13`/`r11` and both fixed y values in `r12`/`r8`, and spills the entry pointer and both bit
  widths. Operations 0 to 6: end, move, line, quad, cubic, smooth quad, smooth cubic. Ruled out: temporary points, named
  points, coordinates per case or per function, `-fno-web`.
- Parked `08d578c8`, `08d57b40` (`CGIZPagedArray::at` and `set`, 13 lines): the firmware shifts the index by 5 and then extends it
  to 16 bits, ours merges both into one bit field. Ruled out: `/` and `>>`, a local, an accessor taking or returning
  `unsigned short`, C, other optimisation flags.
- Parked `08d57330` (constructor of `CGIZTextBuffer`, reads the whole file): one inverted branch around the read loop.
- Parked `08d5b4d0` (`CGMapLayerManagerImpl::requestSaveScreenshot`, 19 lines): the seconds are an `unsigned long long` multiplied in full by
  1000000, and the firmware loads them a second time into an unused register pair. Ruled out: local, helper function, constant as variable.
- Parked `08d58624`, `08d5870c` (`CGManeuverTile`: next restricted street, number of restricted streets at a node, 24 and 6 lines): only
  registers differ, in the loop. The test is `m_restriction` 1 with the last node or 2 with the first node, read once and compared in
  inline functions; `m_streets[street]` written out and references to the street ruled out.
- Parked `08d59110` (`CGManeuverTile`: symbol for a fork, one insn): the delay slot of the first ramp test holds the next comparison, ours
  a copy of the branch target. Needs the bit fields of `CGManeuverStreet`; five bodies for `isRamp` ruled out.
- Parked `08d58b0c` (`CGManeuverTile::classifyFork`, 21 lines): only registers differ (`street` in `r12`, step counter in `r13`, ours swapped).
  The class is an `int` cast to `unsigned short` in each comparison, the angle a `short`, and offset 12 of the node two `unsigned short` streets.
  Ruled out: separate variables per loop, order of the initial values, accessor and parameter types, casts.
- Parked `08d551ac`, `08d55240`, `08d552d4` (destructors of `CGMapRGSStyleDB`): only the place of the store to field 64 differs. About 700 orders
  of the stores and a helper of the member ruled out.
- Parked `08d51f64` (draws a label text glyph run by glyph run, 9 lines): the second bit of the flags is tested with `tst #1`, ours `and` and
  `tst`, and the width is sign-extended once more. The clip area and size are references and the engine's draw returns a value. Ruled out: bit
  fields, helpers and locals for both.
- Parked `08d52a30` (adds a text part to a line of a sign, about 45 lines): the address of the zero position at frame offset 56 is kept in `r9`
  for the later rectangle, ours computes it again. The empty rectangle comes from an inline function; 144 bytes of the frame are unused.
- Parked `08d53724` (draws the texts of a sign line by line, 50 lines): the two loops that shorten the text test the width at the bottom without a
  copy at the top, and read it from the frame. A helper with two returns gives the loops, but then the address of the area stays in a register.
  Ruled out: a size by value (adds a `memcpy`), members and helpers for the comparison.

- Raw route (`CGdbRawRouteContent*.cc`):
  - `08ca9820` find vector by id or nearest position (-68 +65): the first `return start` has its own jump and the two returns of the
    neighbour loop keep `mov r7,r0` out of the branch's slot; the count is in `r2`. The nearest search counts in `start` itself.
    Ruled out: inline predicates, an index variable, nested ifs, eight flags (`-fno-cse-follow-jumps` gives -53 +52).
  - `08cafe50` `CGdbCluster::loadTile` (-32 +34): `this` and the tile entry swap `r9`/`r10`; `size = 50000` is stored ahead of the kind
    test, yet the kind is read again for the next one. Ruled out: ternary, `switch`, inline size helpers, a separate null test after the check.
  - `08ca1870` `CGTrailController::addUpdateBounds` (-6 +6): only the register that holds `last` before it goes to the stack differs (`r8`,
    later reused for the start index, against `r13`). Ruled out: min/max helpers, ternaries, a reused parameter, a volatile end, cse and gcse flags.
  - `08ca2634` `CGTrailController::findRange` (-5 +5): the zero of the two flags is loaded into `r0` ahead of the trace scope's stores, ours
    into `r1` after them. Ruled out: order, type and position of the flags, a shared zero, clearing helpers, an info pointer.
  - `08ca85c4` `convertPosition` (-160 +176, mostly shifted pool offsets): `switch` on the source unit, inside it on the target unit, cases in the order
    2, 1, 3, 4, 5, `goto done`, scale factors as `double` locals. The converted longitude is always in `r1` and the latitude in `r0`; from unit 3
    the latitude comes first and each constant is loaded just before its use. Ruled out: temporaries per case or shared by all, literal factors, helpers.
  - `08cac2b8` `CGdbTile::string` (-1 +1): in `text[size - 1] = 0` the firmware loads the zero before `add #-1`, ours after. Ruled out: pointer,
    index and reference forms, zero variables, `memset`, inline helpers and values, branch order, ternary.
  - `08e31b34` `CNavTripSegment::setValues` (-1 +2): our copy loop counts down from `count + 0` (`mov r2,r7; add #0,r7`), the firmware's
    from `count`. Ruled out: one or two index variables, unsigned index, `!=` and `<=` bounds, pointers, copy helpers, `do` loops.
  - `08e34cc4` `CNavRISegmentInfoList::isListInfo` (-5 +5): the bit test of the `switch` shifts in `r0`, which also holds the 1 returned for types
    above 12; ours shifts in `r1`. Ruled out: a result variable of either type, a default case, the or-chain, inverted flag.
  - `08e353bc` `CNavRISegmentInfoList::getLocationList` (-3 +3): the firmware loads a stack value in the delay slot of the
    missing-location branch (`bt.s`, ours `bt`) and orders one pool load differently; tried null-initialised pointer, nested ifs, conditional.
  - `08e5a528` `CNavGrammarBuilder::addNumber` (-8 +8): only the registers of `number` (`r8`) and the quotient (`r10`) differ;
    tried digit locals, a stepping slot pointer, quotient by hand and signed/long types.
  - `08e5ed94` `CConstituentTraversor::compare` (-3 +1): the last `return 1` keeps its own `bra; nop` to the epilogue, ours falls into
    `mov #-1`; tried nested ifs, `goto`, a result variable, inline helpers, inverted conditions.
  - `08e5fa80` `CConstituentTraversor::resume` (-15 +15): the pending flag is in `r9` and `this + 64` in `r10`, ours swapped; tried a list
    reference and pointer, the flag as counter, late assignment, the depth declared first or counted in the state.

- `0828c878` (38, `CRGManeuverCalc::setDestination`): the two checker objects need their own frame slots and the branch for the 200 limit
  stands before `/ 10`. Wrapper struct, inline helpers, temporaries and limit forms ruled out.
- `0828e488` (18, `countExits`): where 0 is stored to sharpness and exits, and the reload of the inner loop's limit. Declaration and
  assignment orders, an inline inner search and reference forms ruled out.
- `08277110` (41, location names of traffic messages): the swaps as three separate asm statements, one block pointer walked forward
  and `prefix = 0` right before its loop took it from 156. Left: the first 16-bit swap into the count's own register and an index
  loop that jumps to its bottom test (`for`, `while`, `break`, `continue` and an inline skip helper ruled out).
- `0828a114` (57, `addRoadIcon`; 35 with `-fno-cse-skip-blocks`): macros against inline ctype helpers, parameter types, skip helpers, loop
  forms and the cse, gcse and regmove flags ruled out.
- `0828d4dc` (8, `setStreetTurn`): `mov.w` then `exts.w r1,r2`. Integer types of the count, direct field use, casts and inline helpers ruled out.
- `082748e0` (90, `get_names_of_vector`): register choice only. Declaration and assignment orders ruled out.

## Speech dialogue and map viewer 08da0000..08dcffff (`nav/CGSNav*`, `mapviewer/`)

- `CGSNavDialogue` (6864 bytes) holds all parts and commands of the speech dialogue; `nav/CGSNavService_connect.cc` shows which command
  runs which handler of which part and with which timeout.
- `08dc4ca0`, `08dc4d38` (16 to 22, position inserters): the insert block stands right after the loop and is not a tail call, the last `set`
  is one. `for`, `while`, `continue`, a found flag and an index test after `break` ruled out.
- `08dc1294` (23, `CGSNavFile::responseGetListInfo`): `this` and the `sscanf` pointer swapped, order of three address computations. Result
  inversion, local references, an inline parse helper and declaration places ruled out.
- `08db997c` (9, `CGSNavCtrl::requestSP_getFileStatus`): register choice; the original calls `08db98b0` without setting `r5`. An overload
  without argument, references to the state, `switch` and local copies ruled out; best with the status command in a local before the test.
- `08da6fa4` (228, default views of the map): the frame matches once the point, area and position types have copy constructors. The
  schedule of the settings block that is written twice differs; setters, a shared inline function, assignment orders and `-fno-gcse` tried.
- The bodies layout is wrong for `08da15dc` (event handler of the navigation device listener): the `case` blocks `08da168c..08da1748` are in
  no range. Under `08da90c8` it lists ten more functions that
  start at `08da8824 08da8864 08da887c 08da8894 08da88ec 08da8924 08da89e0 08da8a44 08da8b58 08da9028`.

- `082a2414` (`restartRoute`, 24 lines): the original keeps the address of the local position in `r8` across `readTwidPosition`. Scope, reference,
  pointer and inline forms, loop forms and `-fno-cse-follow-jumps` were tried.
- `082ad0f4` (announcement update, 12): in the `UNIT_NONE` case the original clears `isArrival` before `isDistance` but uses the known-zero
  register for `isDistance`. Statement and case order, chained assignment, flag types and setters were tried.

## MOST subsystem (0x8dd0000-0x8dfffff, `nav/CGMOST*`, `nav/CHBMOST*`, `nav/CGDevice*`)

Parked functions, each complete in logic; the number is the differing lines.

- Constructors: `08defd28` (`CMostHandle`: masks with `0xffff` and copies `this` to `r0`; no GCC 2.95, 3.3 or 3.4 level and no parameter type
  gives it), `08dd7688` (`CHBMOSTDiagnostics`, 9: the first timer's listener is computed in `r0`).
- Net block and registry: `08dd7c00` (`findRequest`, 40), `08dd7f44` (`requestNetBlockInformation`, 54), `08dd8144`
  (`processDeviceInfoResult`, 28: only `r10`/`r11` swapped), `08dd9260` (`onConfigInvalidMsg`, 51).
- Device scanner: `08ddbe98` (`checkForConflict`, 73), `08ddc308` (`sendConfiguration`, 17: counter and text pointer swap `r10`/`r11`),
  `08ddcdbc` (`onAnswerFromIgnoredDevice`, 18).
- Net service wrapper: `08ddf650` (service status event, 15), `08ddf898` (`onSyncInitResourceCompleted`, 6: `r8`/`r9`).
- Packetizer, monitor and routing: `08de073c` (`checkForPacketizerActions`, 10: `r8`/`r9`), `08de1d14` (`onInicMsg`, 30),
  `08de3744` (`removeEntries`, 7: a zero store to the key before it is filled, and the operand order of the key compare is
  `fblockKey != ...`), `08de419c` (`addSession`, 28).
- MOST message transport: `08df2d68` (`sendMOSTMessageToClient`, 34), `08df2ee0` (`changeInstanceId`, 36), `08df30ac`
  (`processMOSTMessage`, 35), `08df321c` (`sendMOSTMessageToClients`, 62), `08df3630` (`sendMostMessage`, 22), `08df38a0` (`sendDeviceId`, 7).
  The header words are built in another order; value, const reference and word helpers, `-fno-regmove`, `-fno-gcse`, `-O2` and
  `-fforce-addr` were tried.

- Parked: `080bf854` (`CGMapSymbolicJVStyleDB::updateCache`: the store of 0 to `m_178` goes before the one to `m_ec`, ours after it, which
  also moves the next address load). Found: single exit with nested `if`s, `08d1db38` takes `&m_ec` as a third argument, and the zero in a
  register of its own needs `unsigned short &type = m_ec; type = 0;` before `m_178 = 0`. Ruled out: all orders of the zero stores,
  volatile, bit-field, `memset`, struct and chained assignments, `do while (0)`.
- Parked: `080be87c` (`CGMapJVRenderer` constructor `(provider, client, name, kind, display, configurations)`: three spots left. The timer's
  listener argument stays in r0, ours goes straight to r5; the 3 for `m_mode` is loaded after the first zero store; the shift count in
  `getViewport` is in r0, ours r2). Found: `m_size` and the word at 0x9e8 are surfaces with the constructor `08d0678c`, the flags at
  0xa10 are set by an inline method of the second one, a `CGMemoryScope` spans the end, `080d1a40` returns `int`. Ruled out: flags,
  timer and mode wrapper classes, ways to write the viewport lookup.
- Parked in the route classes: `08c933c8` (`onRouteChanged`: one stack slot, the tile cache reference in the removal case is at 72, ours
  at 116; numbers of empty trace objects ruled out), `08c9633c` (`handleNewRawPos`: the first two conversions keep the `long long` x and
  the int y in spill slots, frame 248, ours 224), `08c917d4` (`getMatchedPositionOnRoute`: `this` and the index swap r13 and r14, the
  routes and the trace r10 and r11).
- 64-bit literals (`08c8fbe0`, `08c8fdfc`) can be bound with a file per function and a layout line
  `<address> <path> .rodata=<literal>`, as `CGAtlasSurfaceContainerId.cc` does; not tried on these two.
- `08c84170` is worth a retry with the changed `CGnTrace::isTraceEnabled` (early return), which solved `08c84398` and `08c922e8`.

## Speech grammar and GPS (0x8e6-0x8e7, `fuf/`, `gps/`)

- Parked in the feature classes: `08e71080` (`CCurNode`: early exit of the free
  test, 4 lines), `08e691a8` (`CPatType` rebuild: the item list's address is computed before the call, 7 lines), `08e675f4` (feature
  count table, register priority), `08e6ae7c` (constituent set members, r9, r10 and r11 rotated), `08e6cd8c` (node unification: the
  result reference's address is cached, `isUnified` in r12, ours r10). `const` and `*const` parameters ruled out for `08e691a8`,
  `08e675f4` and `08e6ae7c`.
- Parked in the text functions: `08e7e500` (UTF-8 check, register of the character read), `08e7c140` (sentence checksums, r11 and r12
  swapped), `08e7f224` (`latinCompareExpanded`: place of the early exit block), `08e7bff0` (GPS checksum loop shape).
- Parked: `08e787bc` (`reportError`: `code` and the old flag swap r9 and r10; `const` parameters ruled out), `08e7c660` (`getDay`: one
  extra `mov r0,r1` before the compare of the month's length).
- The bodies layout has wrong starts here: `08e7b24c` also covers the functions at `08e7b14c` and `08e7b18c`; `08e7ba90` also covers
  `08e7b2ac`, `08e7b384`, `08e7b430`, `08e7b4cc`, `08e7b71c` and `08e7b828`.

## Navigation database manager and CDM (0x8e90000-0x8ebffff, `nav/cdm*`, `nav/CCdm*`, `nav/dbm*`, `nav/xac*`, `nav/nav*`)

GCC 3.4 `-Os -fno-builtin`, all C++. Traces go through a `do { } while (0)` macro where the stack is popped right after the call.
Job queue is `d_09d22aa4` (`SNavJob`), database `d_09a5be94` (`SNavDatabase`), header `d_09a5beb0`, chunks `d_09a5bea8`.

Parked:

- Registers only: `08e93cf4` addPath (`this`/`result`), `08e9a4c4` lockCdm (r8/r9), `08e9c54c` getState 21 (r12/r13), `08ea0694`
  traceName, `08e93ab8` readIniFile about 40, `08e97d84` loadNavDb 4 (file size read into r0, not r8).
- Order of two instructions: `08e919ac` CCdmMultiDatabaseAccess::init (last two stores; volatile, local, ternary ruled out),
  `08e9041c` getDatabaseNameKind, `08e992c4` compareFilename 3 (parameter copies), `08e94b0c` SCdmTraceValue::set, `08ea1758`
  createRing 13 (first `movt` before the zero stores), `08e91e04` read (untried: `long long` offset with `const` parameters).
- Block layout: `08e91c78` getNext (`m_count == 0` return stays separate), `08e936c4` matchIniLine 17, `08e93f6c` checkConsistency 10,
  `08e94368` openFiles 63, `08e948e0` CCdmDatabaseFiles::read (stack slots of file and retries swapped), `08e9a60c` iterator init 17
  (length check as two flags), `08e958a4` buildNavDbFileName 7, `08e96bf0` searchDbInfo 12, `08e92208` getIsoStatus (second
  `cmp/pz r0` after the stores), `08e9b398` CCdmAttachJob::execute 37.
- `08ea3bcc` lockDatabase, `08ea3cac` lockNdl: the lock address is copied to a second register after `pthread_mutex_lock`. Pointer,
  reference, `const` pointer and volatile subsets ruled out; best 7 with a non-volatile `m_writers`, which breaks `08ea3abc`.
- `08ea4b34` getExternalPoiData 8: data pointer in r7, then copied to r0; result variable and early returns ruled out.
- `08ea9380` getChunkListText, `08ea9644` getNodeListText about 60: the inner loop stands before the outer test.
- `08eaa03c` getPreviousTable 2: `mov #-1,r0` in a delay slot where ours has `nop`.
- `08eaf658` loadLayerLibrary 13: inlined xac scan is right; the firmware reloads getLoadError each time and keeps
  `&navDatabase` in r13, ours the other way round.
- `08eb454c` unloadDestinations 12: loops are right, the address of the unload function goes through r2, ours r1; return types and
  the count getter ruled out.
- `08eb4a54` createFreeMemory 5: `cmp/ge; bt.s; mov #1; mov #0` at the end, ours `movt`; `if`, ternary, inline getter ruled out.
- `08ea6da8` reduceLoadingCorridor 5: at the entry of the first two loops `mov.l @r1,r3; mov r3,r1`, ours `mov.l @r1,r1; mov r1,r3`. Ruled out:
  `for`, `while` and `do` forms, index types, shared and local variables, list and database accessors, references.
- `08eb7dbc` printMemoryStatus 5: only two frame slots differ (record at 148 and trace stream at 200; ours stream at 148, record at 160). Ruled out:
  temporaries, inline writers, nested scopes, one struct for info and buffer, stream sizes 4 and 8.
- `08eb280c` updateSystem 44 of about 900 (belongs in `dbmInstall.cc`): in the retry part the firmware keeps the address of the trace object in a second
  register, which pushes `start` to the stack (frame 68, ours 64). Ruled out: nested or inlined conditions, all loop forms, declaration orders.

CSISAdaptor (`08ea1f38`-`08ea2ac8`) is untried but read: `d_09a5bd8c` isCreated, `d_09a5bd88` isConnected, `d_09a5bd84` last error,
`d_09a5bd90` channel, `d_09874976` isDisabled, mutex `d_09d22248`. The writers `08ea25e0` (float), `08ea26c4` (int), `08ea27a4`
(byte) and `08ea2890` (data) share one body around a `CNdrMessage(id, 1)`. `08ea1f38` has a function-static array of 32 entries
(`d_09d22258`, guard `d_09d22250`). `08eba08c` is a hand-written `movca.l` copy loop.

## Way points, positions and announcements of the navigation (0x8f30000-0x8f47fff, `nav/Sot*`, `nav/CGraIZ*`, `nav/CCISSotGpsMost*`)

Where only the count of differing lines is given, the function has the right structure and length unless stated.

- `CGraIZVectorList::add` (08f327cc), 4 lines: `m_count | 0x8000` in r3, ours in r1.
  Draft `out/drafts/08f327cc.cc` (the tree file plus `add`, 7 lines with the ternary). The firmware's entry is in r3 because it is set to `m_count`
  ahead of the second flag test, while r1 holds the way and r2 the slot address: `unsigned short *slot = &m_sent[m_sentCount++]; unsigned short entry =
  m_count; if (!flagsOf(...)) entry = m_count | 0x8000; *slot = entry;` gives r3 and the `mov.w` constant but zero-extends the entry and forms the slot
  address in the base's register (16 lines). Ruled out: `int` entry (`mov.l` constant, 23), `|=`, a reference slot, an index local (address formed
  late), the inverted ternary, two stores.
- `CGraIZPointList::link` (08f33394), 15 lines (draft `out/drafts/08f33394.cc`): the firmware returns the index as `shad` by -4 and `extu.w` in the point's register, ours combines both into `shld`/`shlr16` in r0 (one instruction more), and the three loads ahead of `hash` come in another order. Ruled out: `short`, `unsigned short` and no local for the index, the index read back from `m_next`. `CGraIZArea::intersect` (08f31a44), 2 lines. `CGraIZArea::create`
  (08f31868), 43, and `contains` (08f319a8), 30: one draft each.
- `CGraIZRouteExpander::expand` (08f32b34), 47 lines, one draft.
- `CGraIZCollector::insertVector` (08f30c8c), 50 of about 970: whole structure and registers right. The first `find` result is in r2, ours r12; a
  variable of its own for it gives r2 but takes `vector` out of the frame into a register (155). The new point number is stored to its slot
  before the `isEnd` test and read back as a short; `m_isReverse` is loaded before `m_flags` in `setDirection`. `*const vector`, an `int` accessor for
  the loop bound and `setPoint(isEnd, index)` on the vector are needed. Ruled out for the number: written-out assignments, a conditional lvalue.
- `SotTimeReducer::findIndex` (08f46de4): blocks and frame shape right, 1604 of 1620 bytes. The firmware keeps the 64-bit sums in r9:r10 and r11:r12 and
  spills endX, cornerX and firstX, ours uses r3:r4. The products go through an inline `multiply(long long, long long)`; `(long long)x * y` gives `dmuls.l`.
- `SPosResult::collect` (08ee1700), 38 of 681, all in the candidate loop: the firmware makes the address of `m_next` (`base + 108`) in the common part and
  spills it (frame 32, ours 28), and loads `getPath` again in the `m_amount == 0` block. Ruled out: references and pointers to `m_next.m_vid`
  with four ways of storing (83-112), a base pointer to the slot (42-44).
- `CNavVersionTelegram::encode` (08f34ac4), 50 lines: the string length stays in r13 and the prefix length is spilled.
- `SotHistory::restore` (08f37450), 2 lines.
- `SotWayPointExtractor::extractRange` (08f39c44), 19 lines: point and index swap r12 and r13. `int index = first` at the top gives
  the right registers but copies too early.
- `SotPositionQueue::init` (08f3acb4), 8 lines: r6 is loaded before r7 and r5 before r4. Tried: locals, flags.
- `squaredLength` (08f3c8ec), 20 lines: the 64-bit sum and its range check. Tried: inline multiply variants.
- `CCISSotGpsMost::update` (08f3bb10), 3 lines: at the last timer check the frame is popped and pushed again around the branch.
- `CCISSotGpsMost::handleCommand` (08f3bd4c), 29 lines: the frequency is in r7, ours in r2. `checkFrequency` (08f426e8), 18 lines:
  frequency and queue swap r8 and r9.
- `SotWayPointTracer::flushPending` (08f40cb0), 6 lines: the address of `notify` is loaded for each of the last two calls, ours keeps
  it in r8. Tried: the test of the flag as loop, switch, else branch and helper. Draft `out/drafts/08f40cb0.cc`; ruled out now: `do`/`while (0)`, `switch`, `while` and `?:` forms of the reduced test.
  Draft `out/drafts/08f40cb0.cc` (written again from the asm; `time` declared ahead of `isChanged` gives the slots). One cause is left. Ours calls both
  `notify` through one pseudo in `r8`: cse1 follows the branch around `traceInfo()` (a skipped block whose label has one use), and with
  `-fno-cse-skip-blocks -fno-cse-follow-jumps` the classic gcse of `-Os` replaces the second load all the same (`GCSE: Replacing the source in insn 528
  with reg 268`). The firmware loads the address into `r0` at both calls, so there either a second path reached the label ahead of `notify(2)` without
  a `notify` (two uses of the label stop cse1, a missing computation stops gcse), or two computations reached it (`computing_insn` gives up). Ruled
  out: a predicate with two constant returns (threaded before cse1), an empty `else`, a doubled test, `do { if (!isChanged) break; ... } while (0)`,
  `do ... while (0)` around the call, a `goto` to a label behind the call.
- `SotWayPointTracer::addExamples` (08f41128), 6 lines: the coordinate pointer and the time swap r9 and r11. Copies up to 601 points
  from d_09926bbc, times from 100000. Tried: declaration order, an array of pairs of ints, `do while`, `coordinate[0]` and
  `[1]` with `+= 2`, indexing by `2 * i`, the time as `0x100000 + i` or stepped in the `for` header, a `while` with both tests.
- `SotMostCommand::notifyUpdate` (08f41470), 18 lines: the first search loop stands before its entry (the step `at(++index)` first,
  then `first()`), and the registers follow. Tried: `for`, `while`, `for (;;)` and an outer `if`.
- `SotWayPointTracer::removeBetween` (08f3f7e8), 4 lines: the difference is formed in r8 and copied to r11 before `dt`. Closest is a
  second variable, `int i = count; while (--i)`.
- `SotWayPointTracer::reduceByTime` (08f456f4), 44 lines: the backward search for the last reduced point stands before its error
  returns, ours behind them. Tried: `for (;;)`, `do while`, `while (!index)`.
- `CNavTreeReader::selectQuadrant` (08f3ed48), 63 lines: the state is copied member by member (area by `memcpy`, then two widths), the
  child index lives in a frame slot, and `child <= n && offset` are two branches.
- `CNavTreeReader::selectPoint` (08f3eaf8), one draft with an asm helper for the bit reader (`add; extu.b; tst; bf.s; swap.b; mov.b @+;
  bra; rotcl; shlr; movt`); the bit buffer and the data pointer must stay in registers, references put them in the frame.
- 08f3e800 is a function of its own (`SNavTreeArea::contains`) in the extent of 08f3e830, which only tail-calls it.

## NDR client library (0x8f514c0-0x8f58a00, `ndr/`)

The library is also linked into the `ndr` binary, so `src/ndr/` holds most of its classes. Its objects are built with `-O3 -fno-regmove
-fno-strict-aliasing -fno-gcse -fno-rerun-cse-after-loop`, most of them with `-fno-builtin` too (copy the `cflags` line of `ndr/CSocketBase.cc`).
`CLibSocket` (vtable `0992e9a0`) and `CLibResMgr` (`0992eca0`) implement `Ndr::CNdrConnection` of `ndr/CNdrConnection.h`.

- Parked `08f52558` (`CValue::updateValue`): only the order of the switch blocks differs; the firmware has zero, Int/Long/ULong, UShort, Float,
  SByte, UByte, Short. 720 case orders and forms of guard and break ruled out.
- Parked `08f56a20` (`CNdrMutex::waitFor`): the firmware keeps only the address of `pthread_mutex_lock` in a register over the loop, ours the
  constants too. 46 forms of the loop ruled out.
- Parked `08f56af4` (`CNdrMutex::lock`): `r10` and `r11` swapped between the id and the thread. 144 variants ruled out.
- Parked `08f57d58` (`CNdrTelegram::resize`): scratch registers rotated from the `hbFree` call on. Early or single return, the length computed
  once or twice and both directions of the size test ruled out.
- Parked `08f57e80` (`CNdrTelegram::append`): the firmware loads the -1 before the first test and shares it for both null tests, and `r10`,
  `r11`, `r12` are rotated. 90 variants ruled out.
- Parked `08f581ec` (`CNdrTelegramBuffer::append`): layout equal with an early `return -1`, but the length and the data swap `r11` and `r12`; with a
  single exit the registers are right and the error exits differ.
- Parked `08f58660` (`CNdrTelegramList::removeAt`): the second word of the next entry is read through its own pointer (`mov r6,r0; add #8,r0`).
  Struct copies, `memcpy` and inline copy helpers ruled out.
- Parked `08f57480` (`CSocketBase::receive`): scratch registers rotated from the read of `*length` on, and the load of `recv` one place early.
- Parked `08f555e4` (`CClientSocket::init`, one insn): the second message address belongs before the branch, ours sits at its target.
- Parked `08f55648` (`CClientSocket::open`): the result is `subc; not; and` (as in `CClientSocket::write`), ours a branch. 56 variants ruled out.
- Parked `08f5574c` (`CClientSocket::waitForData`): the firmware loads the shift count -5 twice, ours keeps it in `r13`.
- Parked `08f53b68` (`CLibNdr::open`): the result variable is in `r12` and set to -1 after the shared error trace, the block order differs. 30
  variants ruled out.
- Parked `08f518dc`, `08f51998` (write and read a `CValue` through the InfoX stream): only scratch registers and one more copy of the data
  pointer (`mov r0,r2; mov r2,r5`). Inline wrappers and pointer types ruled out.
- Parked `08f54434` (`CLibSocket::command`) and `08f55a04` (`CLibResMgr::command`): the layout is right with the cases in the order 41 to 27
  (odd), 17, 25, 23, 21, 19, 7, 5, 3, 1, 13, 9, 15, default. Only the registers of the reloaded addresses differ (`setType` in `r1`, `setId`
  in `r13`, the destructor in `r9`), and `08f55a04` spills the id where the firmware does not. Default first, const locals, one shared
  `setId` and early returns ruled out.
- Parked `08f54b60`, `08f54d5c` (`CLibSocket::readNotification`, `readReply`): scratch registers rotated from the first `message.value()`
  on. Arm orders and places of the result ruled out (500 variants).
- Parked `08f5636c` (`CLibResMgr::wait`): ours keeps 16100 and the address of the set in registers and spills the result.
- Parked `08f565b0` (`CLibResMgr::receive`): the firmware has the `errno` block before the loop test. Loop forms and case orders ruled out.

## Telephone and phonebook function blocks (0x9001ab8-0x901e000, `most/`)

- Parked `09011fc0` (function 0x491): the store of `m_e0` is scheduled one place early. All places in the constructor body ruled out.
- Parked `0900c728` (`CPhonebookDeviceBlock::registerProperties`): the calls are right, but the firmware keeps the map at `+92` in `r13` and spills
  `&m_function091`, ours the other way round. References to the maps taken at every statement ruled out. Functions 0x080 to 0x094 are attached to the
  block, put into the map at `+32` in the order 080, 081, 090, 091, 092, 093 list, 094, then 093 to 0xd00 are registered, and the seven entry lists go
  with their records (`+516`) into the maps at `+92` and `+64`.

## SQL client (0x8f5a000-0x8f5fe72, `hb/CHBDms*`)

- Parked `08f5e1f8` (`CHBDmsViewClient::update` of `hb/CHBDmsSqlClientView.h`): only the entry of the loop over the tables differs. The firmware
  compares with a zero of its own (`mov #0,r2; cmp/ge r1,r2`) before it clears the counter in `r10`. 20 loop forms ruled out.

## Literature application, SDS lists (0x8f16000-0x8f24000, `lwt/`)

- `08f20fe0` (`CLwtSDSDataCollectorStrTiles::readTileSize`): right size, only the header pointer and the row amount swap `r3` and `r7`.
  Ruled out: a header reference, a separate index or offset, the other term orders.
- `08f21044` (`readTileHeaderFromBinary` of the same class): 115 instructions against 121. The firmware keeps the header pointer in `r10` and
  builds the address of the second corner again for each call, ours keeps that address and spills the header. Ruled out: ternary, `if` and
  inline helper for the larger extent.
- `08f209a4` (`CLwtSDSDataCollectorSpellchars::moveToFirst`): 144 against 136. The firmware spills the statistics address and the character
  pointer to the stack and derives the end of the text from the former. Ruled out: index and pointer loops, a separate end pointer.
- `08f21964` (`CLwtSDSDataCollectorStrList::getData`): right size, 12 lines. For the arguments of the "Seek failed" trace the firmware copies
  the address of the location and reads it with a post-increment; a reference to the location reads the index first.
  Needs a nested test of a flag for the positioned record and `_Ctype` declared as a constant pointer.
- `08f22cb8` (`CLwtSDSRowData` constructor): 105 against 99. The firmware has the zero of the first loop test in its own register and so keeps
  the created flag on the stack. Ruled out: `bool`, a guard before the loop, `do`, unsigned index.
- `08f22e18` (`CLwtSDSFileHeader` constructor): only the store order and address registers differ (31 lines after permuting the statements);
  the firmware stores the last member first.
- `08f23f70` (`CLwtSDSFileIO::convertLocationName`): the firmware loads and tests the first character again at the loop entry and compares the
  lower case range unsigned. Ruled out: `int` range helpers, an assignment in the loop condition, an early return.
- `08f18210` (`CLwtSDSPrepareList::handleResult`): the firmware frame is 200 bytes larger, because the search and collector objects of the
  four result blocks have their own stack slots; ours share them. Ruled out: a request reference, an inline helper for the blocks.
- `08f19240` (`CLwtSDSGetListInfo::getPoiInfo`): only the address of the country differs, the firmware copies the request pointer before it
  adds the offset. Ruled out: a local country, a reference to the columns or to the country, an `int` access.
- `08f19cb8` (`CLwtSDSGetListInfo::handleRequest`): the firmware reads the search type once for the index and the comparison but loads a new 1
  for the size flag; a local type matches the former and then shares the 1 of the option strings.
- `08f168ac` (`CLwtSDSTranslateList::setFileOptions`): the firmware keeps the second test of the valid flag, ours is threaded away. Nested
  `else` blocks give the shared zero register.
- `08f16a1c` (`handleRequest` of the same class): 458 against 448. The firmware spills `this` and the request and keeps 1024 in `r11`.
- `08f1ae5c` (`CLwtPoiCategorieSpeller::isSameSearch`): the loop condition is joined with `and` in ours, two branches in the firmware.
- `08f1cc3c` (`CLwtPoiSearchManager::handleRequest`), 13 lines: the virtual-bit test of the member pointer is a plain `and #1` in the firmware, `xor`/`and` in ours. Ruled out: `!= 0`, `*this.*`, a copy of `this`.
- `08f1d84c` (`CLwtPoiSearchManager::startSearch`), 395 instructions against 388: the same/sorted/change tests are separate branches in the firmware and joined in ours. Ruled out: `bool` flags, reordered condition.
- `08f1ef58` (`CLwtListRequest::select`), 18 lines: register and order of -1 and the amount, order of the bases of the members at 3708 and 3738.
- `08f1f168` (`CLwtListRequest::request`): as `08f19240`, the firmware copies the columns pointer before adding the offset at the second use.
- `08f1f5a0` (`CLwtNameList::searchAll`), 118 instructions against 119: the firmware computes the base of the columns once per block and keeps the pool in a register.
- `08f1f834` (`CLwtNameList::searchBackward`), 16 lines: `isIncluded ? last : last - 1` as an argument is a branch in the firmware and `movt`/`sub` in ours. Ruled out: inline helper, `if` before the call, other arithmetic forms.
- `08f1fbcc` (`CLwtNameList::search`), 153 instructions against 161: the firmware spills the address of the member at 4476.
- `08f1d154` (`CLwtPoiSearchManager::getAttributeTypes`), 300 instructions against 299: address of the second entry in the naming block at the end. Ruled out: entry pointers, inline helper, type locals.
- `08f1a860` (`CLwtPhonemeReader::read`), 158 instructions against 157: the firmware tests the block of the copied location before storing the copy. Ruled out: test of the source, copy as `long long`, by-value accessor.
- `08f1e9bc` (`CLwtNameListRequest::verify`), 4 lines: the 64-bit `types & finalTypes` has a constant 0 as high word in the firmware.
  Body: `pool = getLwtLitAccess()->getNamePool()`, `copyLitText(columns->m_columns[columns->m_type].m_text, text, 120)`, both
  results zeroed, `pool->prepare(columns, 0)`, `pool->openResult(0, columns, &types, 1, 0)`, type 34 sets `*isSelectable`, then the
  mask test with `finalTypes` an `unsigned` at `d_099215e0`. `types && (types & finalTypes)` keeps `and r7,r2` on the zero (5 lines);
  `types && (types & 0xffffffffULL & finalTypes)` drops it (4 lines) but loads `finalTypes` into the result register, where the
  firmware copies the low word of `types` (`mov r6,r1`), loads `finalTypes` over its own address and ands that in. Ruled out: a
  nested `if`, a local for the mask or the widened constant, helpers returning `int` or the 64-bit mask, either operand order, the
  low-word mask in a helper, a 64-bit `finalTypes`.
  Draft `out/drafts/08f1e9bc.cc` (the body sits in `if (pool)`). Also ruled out: a zero-extended 32-bit `and` (folds to one `tst`), in-place masking of
  a 64-bit local, inline helpers taking the low word or returning the widened mask, a shift pair for the low word, six associations of the three-way
  `and`.
- `08f1519c` (`CLwtCountryDetails::splitFields`), 7 lines: the firmware reads the first character between the stores of the four field pointers and keeps it in one register. Ruled out: a `char` local, `for` in place of `while`, reading it before the pointers.
  Draft `out/drafts/08f1519c.cc` (7 lines, loop test `isBoth(*text != 0, count <= 3)`). The character has r2 because it is read while the address chain
  of the stores holds r1: `char c = *text;` behind `fields[0] = ...`, `c` in the outer test and `c = *text` at the end of the body gives the entry
  exactly (`out/drafts/08f1519c_early.cc`, 9 lines), but then the skip loop reads its first character again. Ruled out with it: the skip loop on `c`
  (`c = *++text`, or an `if` on `c` ahead of a `do` or pre-increment loop: the two tests merge into `negc`/`and`), the assignment inside the outer
  condition (the early read is dropped), a hand-rotated `if`/`do`/`while`.
- `08f11150` (`CLwtTryBestMatchPlus::splitHouseNumber`), 220 instructions against 221: the firmware sign-extends the saved separator (`exts.b r8,r8`) before the second copy and gives it r8. Ruled out: `unsigned char`, `int` and `short` separator, loop over a character local.
- `08f10e18` (`CLwtTryBestMatchPlus::resolveHouseNumber`), 2 instructions: the final `isFound = 1` uses r1 in the firmware, r2 in ours. Ruled out: order of the locals, `bool`, comparison forms. A rewrite from the asm is in `out/drafts/08f10e18.cc` (84 lines, not the 2-line state): nested `if`s with one exit (early returns turn the stack read of the result into `mov #0,r0`), the scan loop as `while (*digits) { scanText(digits++, ...); if (number) break; }`, and the exact search and the nearest search as `if (search && (getNextCharacters, !characters[0])) best = number; else if (isNearest)` (an `isExact` flag stays in a register). Left there: ours keeps `&number` in r9 from the test behind the scan loop to the end, the firmware computes it again.
- `08f141e8` (`CLwtTBMRankingList::containsLocation`), 118 instructions against 117: the default case of the switch jumps to the test of the result in the firmware, straight to the return in ours. Ruled out: `do`/`while` loops, result in the loop condition, explicit default.
- `CLwtPoiResultList::add` (08f2bbd0): 38 lines differ, only the last branch: the firmware reads both `m_index` values as `@(r0,r3)` with 524 in r3, ours reuses the entry + 508 base left by the `find` arguments. Local, reference, helper and accessor forms and inverted branches were tried.
- `08f2ce78` (`CLwtPoiSearch::run`): 13 lines. The firmware zero-extends the list amount again before passing it to the handle constructor and clears the result before that call instead of after the notification; comma, helper and early assignment forms did not give both.

  - `08eef930` (`CSensorAdapter`: address and size of a part of the shared navigation memory): `*data = 0` is stored before the arguments are set
    up in the firmware, here after them. Ruled out: every order of the four initialisations.
  - `08ef577c` (`mostFillTexts` of mmi_most_strlist, prototype in `mmiMostOrder.h`): `next->m_previous = 0` is stored before the two list
    words in the firmware, after them here. Ruled out: every order and chain of the three clears, start pointer shapes.
  - `08ef5b7c` (copy of a `SMostGuidance` out of a `SMostTarget`): the amount is stored right after its load in the firmware, after the loop
    test here. Ruled out: `while`, outer index, test on the source amount, a source pointer.
  - `08ef6008` (`mostSetState`): `state == 4 && value > 0` lands in r7 and is reused for the zero stores at 16, 20 and 52, with a zero of its own for the
    byte at 36; here one zero in r2 serves all four. Ruled out: orders of the stores, `strcpy(x, "")`, one byte `memset`.
  - `08ef7970` (`mostSendSpeakers` of mmi_most_lang): the pointer into the 16 spoken languages lives in r8 and the language code in r9 in the firmware, the
    other way round here. Ruled out: `if (amount > 0)` guard, pointer loop, forms of the language code.
  - `08ef7e5c` (language, database language and speaker selection, three `static` functions called once from a `switch` on the order type, which gives the
    firmware's shared 132 byte frame): only the last answer differs, where the order id is loaded before the speaker is stored. Ruled out: all orders of
    the four stores, a local id.
  - `08ef293c`, `08ef297c` (`mostFirstLink`, `mostNextLink` of mmi_most_search): the firmware copies the search pointer before adding 64
    to read the link, here 64 is added to `r8` itself. Ruled out: inverted test, result variable, `? :`, `goto`, `switch`, inline accessors, a
    pointer to the criteria.
  - `08ef3154` (`mostSelectName` of mmi_most_destinat): the result lives in r12 and the expanded name in r11 in the firmware, swapped here. Ruled
    out: position of `result = -1`, return forms, forms of the `strchr` test.
  - `08ef3520` (loads the ways and vias of an order, internal vias as fallback): placement of the two early `return 0` branches and
    the last trace call, which the firmware loads into r1. Ruled out: nested `if`s, `goto end`, the fallback as an inlined `static` function.
  - `08ef6720`, `08ef6a98` (route file list and coloured route of mmi_most_routen): the firmware loads a fresh 0 for the last argument of
    `mostLoadFile` although the result of the call before is known to be 0, and keeps `!isFirst` in `r8`. Ruled out: other return types, `_Bool`, `char`
    and unsigned parameters, result variables, `else` branches.
  - `08efa114` (`CLim` constructor): the address of the sender is formed before the size argument is loaded in the firmware. Ruled out: casts,
    inline function for the size, assignments in the body.
  - `08efa508` (`CLim::handleLwtStatus`): `extu.w` of the job number placement. Ruled out: signed and unsigned members, inline getter.
  - `08efa6c4` (`CLim::work`): the flags at 0x13888 and 0x13890 are addressed one by one in the firmware, through one base here; `m_4 = 0` is stored after
    the address of the commit function is loaded. Ruled out: orders of the stores, `&&`, `? :`, early returns.
  - `08efb394` (`CLim::handleRequest`): the address of the offline flag stays in `r12` here and is loaded twice in the firmware; the second null check of the
    function survives only with the first one in an inline function. Ruled out: `goto`, nested `if`s.
  - `08efddb4` (`CLimFilter::setEntries`): the firmware loads the next kind with `@(r0,r1)` and puts `mov #1,r2` into a delay slot. Ruled out:
    `break`, assignment in the condition, orders of the stores.
  - `08ef5340` (`mostReadTexts` of mmi_most_strlist), 392 against 390: reload registers rotate. `!iterator->m_current` through an inline
    helper with an `if` for the first use gives the right size and the separate zero of the first stores, with that zero in r2 for r0. Ruled out:
    2600 orders of the first statements, 0 or the length for the two sizes.
  - `08eff93c` (`CLimTryBestMatchPlus::handleLwtResult`), 243 against 242, 63 lines with `if (amount > count) while (count < amount)`: the firmware
    tests `amount` for zero first and keeps the second test against a zero in r11. Ruled out: loop forms, orders and types of the counters, early
    returns, a filter pointer.
  - `08f02818` (`CLimDetailGet::handleRequest`), 309 against 310, 39 lines from one store: `data->m_flags = 0` has the base in r0 and the offset in
    r1, which makes r0 a reload register for the whole function. Ruled out: orders, chained assignment, `result` as the zero, inline setters and
    `isSet(0)`, pointer, reference and `job->m_data` as the base.
  - `08f0930c` (`CLwtManager` constructor), 109 against 111, 6 lines with `CLwtColumns` as the type of the columns: `this + 44` for the database
    monitor is computed before the call of `getQueue` here, after it in the firmware. Ruled out: reference, `int` or converted queue argument, default
    argument, inline constructors, a derived class or a member struct around the monitor, `-fcheck-new`.
  - `08f0db24` (`CLwtBlockTable::add`), 80 against 80, 6 lines with `m_collisions += (entry.m_next = m_hashes[hash]) != -1`: the firmware stores
    `m_collisions` first and `m_next` after `result = 1`. A `next` local gives that order but moves the hash and the index to other registers.
    Ruled out: statement orders, types of the hash, the index and the next block, inline helpers, a pointer to the hash head, direct `m_blocks[m_amount]`.

## Map style and name functions (0x927-0x928, `mapviewer/`)

- `09272200` (`CGMapStyleAreaHandler::area`, height to area): the search loop `while (scaled >= m_heights[index] &&
  index + 1 < m_heightCount) index++` keeps its index unreduced in the original (`mov r2,r10; mov r10,r0; shll2 r0`)
  and enters at the test. Ours copies the test ahead of the loop, or with the condition in an inline helper enters at
  the test but walks a pointer. Ruled out: `for`, `break` forms, a `next` local, `int` index, `||`, `?:`.
- `0927a830` (`CGMapStylePOI::drawIcon`): everything matches but one delay slot. The branch for a container style without an
  entry (`tst r2,r2; bt.s; mov #0,r1`) takes `frames = 0` from its target in the original, ours leaves the slot empty. The
  rest needs `int` for the inlined container flag with a `bool` local holding it, and constant layers read straight from the
  layer table. Ruled out: `entry` as a default 0, nested tests, `?:`, an icon helper, `frameCount` set first.
- `0927131c` (`CGMapStyleTrail::update`): 2 of 438 lines, the symptom of `0926af54`: without traces the firmware stores
  `m_lines[1].m_isEnabled` between the address of `m_lines[2]` and its store. Ruled out: all store orders, chained stores, references,
  pointers, loops, a local zero.
- `09270c20` (`CGNamingTexturedInitializer::initialize`): 34 of 513 lines. The counter's zero in `r8` is reused for the glyph
  constructor's zeros (the firmware has a separate `r3`), and the first parameter spill and the arguments of the last `upload` call are
  ordered differently. Ruled out: about 40 single flags, places and types of the counter, length helpers, `?:`.
- `09286a5c` (`CGMapNameManager::setVisible`): 4 of 109 lines. When nothing is selected the firmware stores `m_isSelectionChanged` before
  `m_selection.m_number`. Ruled out: all orders of the five stores, chained assignments, an inline `set` on the key.
  Draft `out/drafts/09286a5c.cc`. Also ruled out: the result assigned from `m_isStateChanged` or `m_isSelectionChanged` behind the stores, both in one
  chained assignment, returning the member.
- `09286b90` (`CGMapNameManager::setModes`): 10 of 132 lines, only registers in the first loop: the pointer to `m_modes[i]`, the index and
  the second flag are in `r6`, `r7`, `r5`, ours `r7`, `r5`, `r6`. Ruled out: orders of the three clears, `|=`, `?:`, mode accessors.
- `09286ed8` (`CGMapNameManager::selectTiles`): 11 of 178 lines, `r2` and `r3` swapped between the tile's bounds and the view's left edge in
  the inlined `overlaps`. The count test needs `(short)(count + 0) >= 150`, so that it is not merged with `i >= 0`. Ruled out: helpers on
  the tile collection, named references and pointers, by-value bounds.
- `09285854` (`CGMapNameCollection::setTargets`): 42 of 361 lines. The firmware tests the old `m_areTargetsChanged` and the new flag
  separately, ours merges them with `or`, which also shifts the registers. Ruled out: `||`, `?:`, `if` forms, `bool`, inline helpers.
- `0927f8a4` (`CGMapNameCollection::nextName`): 14 of 135 lines. The first range check needs an unsigned copy of the index, which turns the
  loop's `mulu.w` into `mul.l`. Ruled out: `unsigned` parameter, range helpers, all accessor forms of `m_nextName`.
- `0927da5c` (`CGMapStyleArea::load`): 6 of 182 lines. The type is loaded into `r1` in the delay slot of the `m_isHeight` test, ours loads it
  into `r0` before the test. `isForced` is a `bool`. Ruled out: type accessors by value and by reference, local copies, name buffer scopes.
- `09278a4c` (`CGMapStyleTMCMarker::appearance`, 9 of 260, registers only): `CGFloatValue(1.0f) + CGFloatValue(length) / CGFloatValue(width)`. The
  firmware adds the ratio to the register that holds 1.0, ours adds 1.0 to the ratio. Ruled out: swapped operands, `+=`, by-value and
  free operators, one conditional expression, a named factor, single compiler flags. The class is in `CGMapStyleTMCMarker.h`. Read from the dumps: the source order is `one + ratio`, and cse1 swaps it because the first operand is a known constant; the firmware keeps `one` first.
- 09277bbc (`CGMapStyleCity::drawLabels`): 486 of 1024 lines. The label loops, the panel's bounds loop and the frame size match
  with label accessors (`left()`, `bottom()`), bit-fields for the panel byte and the height flag, and an `int` copy of the
  label count. Left: `100` hoisted out of the layout loop (r12), the order of the outer rectangle's point and size, and the
  reload registers that follow. A named point and size, a rectangle helper and the operand orders of the sums were tried.
- 09288680 (`CGMapNameManager::isLandmarkAllowed(x, y)`): 16 of 87 lines, register choice only. The range test loads the spacing
  into r1 and r2 the other way round. Operand orders, a helper with four bounds, points and local orders were tried.
- 09281c9c (`CGMapNameCollection` constructor): 9 of 240 lines, order only. The store of the member at 4 comes before the spill of
  the handler parameter, and in the last loop the store through the 16-byte step comes earlier. A base at offset 4, a base with
  an argument and all single moves of the loop's nine statements were tried.
- `09287700` (`CGMapNameManager::placeTmcSigns`): 3 of 161 lines, with the `appendName` of `placeTargets`: in the inlined `markShown`
  the type and the factor 24 swap `r1` and `r2`. A plain `return append(...)` fixes that but moves the first 24 to `r2`. Ruled out: other
  forms of both helpers, array accessors.
  Draft `out/drafts/09287700.cc` (with `appendName`: 3 lines; with a plain `append` in the test only the first 24 differs, `r2` for `r1`). Also ruled
  out: the shown count through a pointer variable `m_names + name->m_type` in place of `markShown` (same registers, one `add` more).
- `09287888` (`CGMapNameManager::placeStreetSign`): 22 of 237 lines, 12 (registers) with `-fno-gcse`. gcse bypasses the test of `isPlaced`
  after `update`, the firmware keeps it. Ruled out: `&&` with `addName`, `bool`, `?:`, an inner variable, inline helpers.
- `09287f20` (`CGMapNameManager::placeLine`): 88 of 312 lines, 15 with `-fno-gcse`: as `placeStreetSign`; `isPlaced` is on the stack in
  the firmware.
- `09288344` (`CGMapNameManager::placePresorted`): 20 of 301 lines: the null test of the cast before `placeCity`, and name and count of the
  list search swap `r8` and `r9`.
- `0928135c` (`CGMapNameCollection::writeStreet`): 41 of 264 lines, 27 with an `int` store to the item's last field and a pointer local for the
  points. The firmware computes the address `r14 + 24` of the item's name count into a register at each use, ours stores through `@(r0,r14)`;
  the order around the address of the points before `readPoints` differs too. Ruled out: `volatile`, helpers, references,
  declaration orders, `-fno-gcse`, `-fno-cse-*`, `-O2`.
- `0928bbd0` (`collectShapes`): 2 of 489 lines: the address for the tile pointer's destructor is `mov r14,r4; add #24,r4`, ours is
  `mov #24,r4; add r14,r4`. Ruled out: loop shapes, `continue` against nested `if`, forms of the tile declaration, scope of the limits, `const`
  counters, 40 flag sets.
- `09283aa0` (`CGMapNameCollection::nextPoi`): 48 of 1011 lines with `-fno-defer-pop`, same control flow. From the test `tile < 150` in the last
  block the scratch registers rotate differently, and in the block of the created POI the state is stored before the address of the type is
  computed. Ruled out: store orders, element and tile locals, loop and index types, references, literal zeros in the inline
  `classify`, about 200 variants in all.
- `0928ff1c` (`CGMapNameManager::beginPositions`): 82 of 1740 lines, size and frame equal. Registers and load order in the drag case (the
  firmware keeps `&m_offset` in `r8`), the arguments of three traces, the end test of the scale loop, and `&view->m_displayRect`, which the
  firmware computes before the call of `geoRect`. `isBoth(!(height > 50), distance < 32000)` as an inline gives the merged loop test.
- `092b0fe4` (`CGTextureCorners::unite`, as `CG3DRectangle::unite` on 16-bit corners): 12 of 46 lines, only the register of the other
  corner's value: the firmware loads and extends it in `r2`, ours loads `r3` and extends into `r2`.
  Draft `out/drafts/092b0fe4.cc` (direct member compares, `-fno-omit-frame-pointer`). The load, load, extend, extend order is sched2's and follows from
  the registers: the firmware extends the other corner's value in its own register and stores the extended register, so the loaded short dies at the
  extension. Ruled out: the accessor form of `CG3DRectangle::unite`, `unsigned short` locals, the stored value through an accessor or an inline setter
  (stores the extended register, but the load takes `r1`), by-value inline compare helpers, combined lower/raise helpers, the corners read as signed
  shorts.
- `092b0cd0` (the texture areas' `edgeCollapse`): 13 of 365 lines. The firmware ends the pass with `mov #1,r1; tst r1,r1; bt` back to the
  start, a constant done flag, and sets the inner index in the delay slot. An inline `mergeOne()` and `isDone` flags get folded.
- `092b0790` (`CGTextureManager::update`, writes a picture and its empty border): 145 of 283 lines. The firmware reloads `GL_RGBA` and
  the type for each `glTexSubImage2D` from the pool, ours keeps them in registers, which spills the pointer to `m_y`. No flag changes it.
- `092d0dc8` (`CGGRTile::touch`): 28 of 116 instructions, registers only. The copy of the position on the stack is written
  through a saved pointer (`r9`), which spills the vector argument; `operator=`, copy constructors, plain structs, arrays
  and inline helpers returning a point all store straight to the frame.
- `092de61c` (`CG3DBrunnel::prepare`): 62 of 88 lines differ, frame 52 instead of 36. The original keeps the loop index in a
  register and has no third corner copy on the stack; passing the corners as locals, temporaries or through value accessors
  and `-fno-gcse` do not give that.
- `092d5a30` (`CGGROpenGL::knownTiles`): 38 of 176 lines, 404 bytes instead of 408. With `result[found++]` in the last loop all loops
  match; the original keeps the tile array in `r13` and `this` on the stack, ours the other way round, and reads the tile's data
  before the level. `do {} while (0)` around the array's uses and assignments to the parameter do not swap them.
- `092dacf0` (`CGBrunnelRouteSegment::updateHeights`): 72 of 263 lines. The original keeps `0.0f` for the zeroed point in
  `fr12` and the address of `m_start` in `r9` through the distance; a `height` started at zero gives only the first part.
- `092dc1d8` (`CGBrunnelRouteSegment` constructor: level, tile, element, options, 16-byte area by value, `signed char` width,
  strip, textures): same instructions, 16 lines of order. The original loads the strip pointer after widening the width, and
  the level before it stores the buffer's textures (`@(0,r1)`, which only an assignment in the body gives). Ruled out: `bool`,
  `char` and `unsigned char` widths, `const` values, strip as a pointer, key by constructor, other store orders.
- `092d1880` (`CGGRTile::prepare(SGGRDrawContext *, const SGGRPoint *)`: model view, view and screen transform, the two scales, the
  quad of the visible corners and the strips inside it): same instructions, 42 of 358 lines are order and two registers. The firmware
  has the quad address in r10 and the constant 1 in r11, ours the other way round, and it loads the spilled context earlier. Ruled
  out: accessors, const context or members, an early visible flag, the `if` and loop forms, inline helpers, aliasing flags.
- `092d5df8` (`CGGROpenGL::deleteTile`): 29 of 328 lines. The firmware keeps `this` in r12, the tile transform in r13 and the
  `operator*` address in r11, ours has them in r13, r11 and r12, and the address of the top left point is computed earlier for the
  rectangle constructor. `-fno-builtin` (for `floor` and `ceil`) and a local for the shown tile are needed. Ruled out: inline
  helpers for the area, the points, the rounding and the size, a limits object, members instead of accessors.
- `092dbed0` (`CGBrunnelRouteSegment::createCorners`: for each point of the left strip the normalized direction to the next one,
  its cross product with (0, 0, 1) times 0.5 is appended to the right strip, point plus and minus normal go to all six layers;
  then `setTextureCoords(layer, 31)` and the size of `m_corners`): same instructions, 67 of 384 lines are registers. The firmware
  keeps the point index and index + 1 on the stack and rebuilds `&m_strip.m_left` after each layer loop. Best: a reference to the
  left strip and one counter shared by all layer loops. Ruled out: accessors, reference per block, strip reference, `while`.
- `0930027c` (`CG3DRenderer::checkDilation`: loads the tiles of the given cells whose corners the frustum shows): 2 of 522 lines, the
  register of the flag test (r2, ours r1). Four corner tests in one `||` inside the `if`, cells as `SG3DPoint` by copy constructor and
  a local column count give the frame. The firmware tests the spilled integer flag itself; ours needs `(...) & 1` to keep it an
  integer, a plain `if` keeps a byte (36 lines), a separate `int` is threaded away (232). Ruled out: inline helpers, `bool`, comma,
  conditional and `switch` forms, dead values beside the test, `-fno-gcse`.
- `092f7b28` (`CG3DRenderer::makeDummyDrawArrays`: triangle strips of an empty tile): 78 of 588 lines, registers only. The firmware
  keeps the address of the tile's cell in r11 and spills the column, ours keeps the column and spills the corner pointer. Ruled out:
  about 3500 combinations of the cell as a reference or direct reads, counter types and places, and orders of the stores.
- `09316e78` (`CG2DRenderer::doNaming`, sibling of `CGGlobeRenderer::doNaming`): 22 of 718 lines. Ours keeps the address of `m_view`
  in r10 from the scroll offset to the last argument of `startNaming`, the firmware computes it twice. Ruled out: accessors,
  references, casts, nested scopes and split conditions between the two, `-fno-gcse`, `-fno-cse-skip-blocks`.
- `092e2b1c` (`int CGGlobeRenderer::triangulate(SGGlobeTile *tile)`): 4 of 814 lines, both scheduling ties in the set-up. Ours
  copies the first `wrap(..., 8)` result to `fr12` ahead of the second call and loads its argument in the delay slot, the firmware
  the other way round, and our `fneg` of the texture step comes after the division instead of before it. The mesh is one strip that
  runs back and forth, the vertex function (assert line 225) is an inline with the six results as leading reference parameters.
  Ruled out: struct, reference and inline forms of the two `wrap` calls, a random search over orders and spellings of the set-up (4000 tried).
- `0930fbe0` (`CG25DRenderer::renderCityModel`): everything but the projection matrix matches, 82 of 560 lines are order and registers
  of its float arithmetic. The firmware computes the third row before the second and spills one value, ours two. Ruled out: about
  3500 orders of the statements, locals or direct matrix reads, named quotients and sums, compound assignments.
- `092dd3f8` (`CG3DBrunnel::collectKnots`: walks the edges from a knot, collects the knots in a list, recursive; edge by value):
  same length and instructions, only callee-saved registers differ: the firmware keeps the address of the edge list's `operator[]`
  in r13 through the loop and rebuilds `&next` each time, ours keeps `&next`. Ruled out: passing the edge without a local, loop as
  `while`, condition as `&&`/`continue`/a flag, inline accessors for the edge and the knot.
- `092dcba8` (`CG3DBrunnel::addStrip`): 7 of 154 lines differ. The original keeps an `isInside` flag in `r13` that is set to 0
  in the prologue and tested after both `contains` calls; ours threads the jumps past the test. An inline helper with
  named positions, `|=`, `++`, `!= 0` and `-fno-gcse` (31 lines) do not keep it.
- `092e1944` (`CGGlobeRenderer::updateHeight`): 19 of 137 lines. The `add #4,r15` that pops the level argument of `cellAt` comes
  after both `wrap` calls in the original, right after `cellAt` in ours; the other lines are registers that follow. The key
  is eight bytes that compare as a `long long`. Comma expressions, nested calls and `do {} while (0)` do not defer the pop.
- `092e0a94` (`CGGlobeRenderer::setVisible` for a tile range): the original keeps the tile, its visibility and its changed
  flag in three walking pointers and forms the flag address from the tile; ours walks the flag address too, runs out of
  registers and spills the counter (94 of 131 lines).
- `092b2e2c` (`CGGRTileRenderer::drawOverlay`): 9 of about 170 lines. The marker argument is zero-extended once on entry, ours twice
  (`unsigned char`, `bool`) or only at the call (`signed char`); the x of the size is stored after the `lds.l` instead of
  before it. Ruled out: a local copy of the marker, other parameter types of the virtual `collect`, the size by operator,
  by named variable or by a class with a destructor.
- `092b38f0` (`CGGRLineRenderer::joinNormal`, 11 of 202 lines). The copy of 1.0 for `1 - projection` is loaded before the
  first subtraction in ours, right before the use in the firmware. Moving the cross product, scalar or class
  operands, a separate zero and other operand orders were tried. Draft `out/drafts/092b38f0.cc`. All 20 lines come from one choice: the product `square * rest` is the argument of `sqrtf` in fr5, and the firmware multiplies into the square (`fmul fr2,fr5`, so the square lives in fr5 and the rest in fr2 with its copy of 1.0 late), ours into the rest: regmove copies the rest into the result (`507 = 468` before `507 = 375 * 507`). Ruled out: `rest * square`, the product before the square, the cross product behind the square or the product, `rest` built with `-=`, no `projection` local. Why: the rest is set once in another block and gcse leaves a `REG_EQUAL` note with the 1.0 on it, so regmove takes it for a remote constant and copies it; a rest that is set twice or has no note would not be copied. A named 1.0 (`CGGRValue` or `float`) changes the frame and is worse.
- `09282374` (`CGMapNameCollection::nextPresorted`): 2 of 1690 lines: in the line case the firmware reloads `view` before it stores `to.m_y`, ours
  after it. The candidate source of `startTile` (`CGMapNameCollection_sorted.cc`) is shared with an `isStarted` argument of 1, the
  first `describe` goes through `CGNamingTileDataPtr::describe`, and the style's `textSize` returns an `int`. Ruled out: 40 forms of the two
  points (constructors, fields, helpers, structs), copies of `view`, forms of the difference.
- `09280c18` (`CGMapNameCollection::setTiles`): first draft only, about 310 of 695 lines (698 instructions against 695). The structure is right: two
  passes over the current tiles and the requests, compared by kind first, then by 64-bit id, with kind 4 as the default for
  an index out of range; `isKept` is `i >= 0` of the inner loop's counter. The frame is 4 bytes too small (`this` in r12, not
  r11: the name count parameter's address is copied to a slot at entry) and the first loop keeps its products in other registers.
  Reference parameters and loop shapes are not all tried.
- `0927e24c` (`CGMapNameCollection::dump`): 157 of 1244 lines, same control flow. It is a `switch` over the level with `default` first, then 1, 2
  and 3; the geometry's virtual functions 14, 23, 24 and 25 are the element count, the count of presorted names, a presorted
  name and an element's name count; the printed handle is the low half of the tile's 64-bit id. In level 1 the firmware keeps the element
  counter in r13 and spills the 16-bit tile index, ours does the reverse. Ruled out: counter before or after the
  trace, accessors against direct calls, signed counts, 30 flag sets. `0927ed2c` in `leaf/goto.cc` calls it.
- `092871a4` (`CGMapNameManager::redraw`): 106 of 309 lines after a few tries, 68 with `-fno-expensive-optimizations`. Two passes over the
  icons for the POI category while a selection is pending, otherwise one loop with a `next(name)` helper that restarts at the first name
  for a null pointer. The firmware spills `category` and keeps the address of the POI mode in r13, ours keeps `category` in r13. Ruled out:
  forms of the hidden flag, order of the selection compare, locals for the draw arguments. Loop shapes are not all tried.

- `08cdcc68` tree match 4: only the spill of the `characters` parameter, which the firmware puts in the first branch's delay slot.
  Parameter copies, typed copies and the order of the checks were tried. `08cc6af8` directory load 6: loader and its vtable are loaded
  after `getOffset`. `08cc5c70` main directory load 11: delay slot of the last assert. `08cbf82c` distance of a point to a segment
  130: the address of `abs` is shared in r9 and x/y are spilled.
- `08cbcd20` route tree way 10, register names only: the address of the bit reader's bit amount is in r7 in the firmware and in r1 in
  ours. Constructor, reset, setter, base class, reference and separate variables were tried.
- `08ccd420` search pool range collection 7: the copy of `this` that fills the delay slot of the cancel test, and one `cmp/eq` operand
  order in the loop test. Helper and pointer forms, both spellings of the test and the declaration orders were tried.
- `08cc2aa8` checkRoutePart 40: from the test of the best candidate on, the spilled variables are loaded in other registers. All orders
  of the three best values and five forms of the test were tried.
- `08ccb6cc` prepare 108: registers rotated (-1 and the column in r12, the columns in r13, the search in r8).
- The layout has the start of `08cc7224` (complete destructor of the lit block) at 08cc7230.

## NavCore base library (0x8e80000-0x8e8ffff, `navcore/`)

Differences are the number of instructions of the best draft that differ. The flags of the C files are in their `cflags` lines.

- Order or scheduling: `08e80968` xacDistance 2, `08e8471c` setDefaultConfig 4, `08e8dfb0` getNextFile 5, `08e8fe44` CCdmMountJob
  execute 6, `08e880d8` sleepTicks 7 (the last `TimerTimeout_r` argument is made with `clrt; movt`), `08e801f8` getWeights 8,
  `08e82044` clearSections 9.
- Registers swapped: `08e802fc` compareCharacters (r3/r7) 17, `08e823ac` initializeNobss (r9/r10; the settings value is read from
  0x987496c with `mov #188,r0; mov.l @(r0,r1)` in both branches) 62.
- `08e8903c` destroyChannelLock 6, `08e83ad4` createChannelLock 14, `08e89d70` openConsole 5, `08e8ab5c` hasConsoleInput 10, `08e8d96c`
  checkHeader 13, `08e8a190` readDebugLevel 24, `08e8401c` splitSeconds 31.
- `08e8a2e0` watchDebugLevel 117: a switch with fall-through is right, but the firmware tests a known flag again and computes
  `r14+64` again.
- `08e85b40` readBits 53: the firmware jumps into the middle of its loop and does not hoist the mask table.
- Untried: `08e862b4` (formatter, 3292 bytes), `08e8720c` (scanner, 1968 bytes), `08e8ace0` readBlocks.
- `08e80f1c` has no `F` line in the layout; `08e88d8c` is the tail of the static initialiser adapter `08e88d7c`, not a function.

## Hydra accessors, xim bitmaps and the gdb tiles (0x9240000-0x924ffff)

- Function starts: `0924ab36`, `0924ab84`, `0924ac86`, `0924acd4` (78 bytes each) begin 10 bytes before the
  `sts.l pr`. Without a body in the layout: `0924aa70`, `0924aa86` (first two entries of the packed reader table `09a5d8c8`) and
  `09246e7c`, `09246eca` (the first two `CPointArrayReceiver::addPoint` overloads, vtable `099f1644`).
- `0924e6ec` `CGdbRouteTileAccessor::findPosition`: same 1085 instructions and frame (1884 bytes), only the scratch
  registers of reloads rotate, as `r5` is never picked in ours. `const unsigned vectorIndex` makes the count exact. Ruled out: about 4000
  combinations of const locals, expression forms and declaration order.
- `09243b2c` `CHBXimNibbleAlphaStream::unpack` (27 lines), no draft kept; the table `nibbleAlpha` is not `const` (that gave `fill`), not retried with it.
- `09242efc` `scanAdditionalData` (11) and `09243340` `createAlphaStream` (23): register order; ruled out 41 flags and const
  parameters and locals on the second.
- `09245aa0` `initializeGdbClient` (gdb client factories): the addresses of `operator new` and the trace info swap `r9`/`r10`. Ruled out:
  10 forms, 41 flags, const locals. Its atlas, lit and terrain siblings match.
- `09246434` `CGLoader::startLoadJob` (17): `status` stays in `r5`, the firmware's in `r0`; `CHeapSingleFileJob *const job` is best.
- `CAtlasSceneryIterator`: `09247510` `getBounds` (16, `r9`/`r10` swap), `092475ec` `nextObject` (34), `09247a50` `nextPrimitive` (16),
  `09247b2c` `nextMaterial` (222), `09247d74` `readPackedVertices` (110). Not tried: const parameters in the inline helpers of
  `CAtlasFields.h`.

## Map name classes (0x929-0x92a, `mapviewer/`)

- `09299018` (`CGMapNameTopTargetTMC` constructor): only the stores of `m_80` and `m_style` are swapped, with `m_id`,
  `m_faceScale`, the face anchor, `m_index`, `m_80`, `m_style` assigned in the body. Ruled out: all orders of the
  body, the anchor by constructor, `set()` or chained assignment, member initialisers.
- `0929e3ac` (`isSame`), `0929e49e` (`isElement`): the operands of the element comparison are swapped (`cmp/eq r1,r7`,
  ours `cmp/eq r7,r1`). Ruled out: both operand orders, by-reference helpers, casts, `^`, `-`, `?:`, nested tests.
- `092917f0` (`CGMapNameStreetSign`, is a place free): everything matches except the two `isFree = 0` exits of the sign loops, which the
  firmware moves behind the first loop and we leave inside. `break`, `goto`, `return` and condition variants and all cse flags give the same.
- `09299d94` (`CGMapNameTopTargetTMC::collect`): one store: the firmware writes `from.y` before it loads the size, we after. Ruled out:
  temporaries, `set`, compound operators, an inline helper, all cse flags.
- `0929d1a4` (`CGMapNameIconContainer::addIcon`): instructions and order agree, but the spilled `view`, position and count pointers are
  reloaded into other registers. Ruled out: `const` parameters, copy forms of the position, all cse flags.
- `092928f0`, `09292d3c` (street sign position search): the loop pointer and the loaded coordinate swap registers.
  Ruled out: loop forms, accessors, references, negated comparisons, declaration orders.
- `0929a91c` (`CGMapNameIconWithText::addCollisions`): only `r12` and `r13` are swapped (label offset and address of
  `addRect`). Ruled out: declaration orders, loop forms, return types.
- `0929ad4c` (`CGMapNameIconWithText::move`): `r1` and `r2` are swapped in the offset index. Ruled out: references,
  local sums, `operator+`, member stores.
- `0929aedc` (`CGMapNameIconWithText::textRect`): the loop index is set up before the prologue ends and lives in `r6`,
  the union rectangle's origin is built below its size on the stack. Ruled out: `left`/`top`/`width`/`height` locals
  with named or temporary rectangles in both arms, a `while` loop.
- `0929c68c` (`CGMapNameIconContainer::release`): the original forms `&m_target` again for the face test, two
  instructions more. With `-fno-cse-follow-jumps -fno-cse-skip-blocks -fno-gcse -fno-optimize-sibling-calls` (which
  match the other `release` functions) 12 differ. Ruled out: `switch`, `do`/`while (0)`, an inline for the face.
- `0929bf7c` (`CGMapNameIconContainer::createIcon`): the null check of `new` and the one before the initialisation are
  one test in the original, and `m_state` is 0 by `clrt; movt`. Ruled out: early returns, assignment in the condition,
  a second local.
- `0929496c` (`CGMapNameLine::releaseImages`): the letter index and the address of the centre point swap `r11` and
  `r12`, and the test of the target fills its delay slot in the original. Ruled out: index types and scopes, a named
  target or rectangle, the centre built by `set()`, assignment or locals, `goto` and `continue` exits.
- `092989e4` (`CGMapNameLine` update): `this + 64`, used for the mode and the zoom, is formed before the call of
  `clearCandidates()` in the original and after it in ours. Ruled out: references to the mode, a state struct, `const`
  parameters, `setMode()`, all flag sets.
- `092a2290` (`CGMapNamePainter::boundingRect`): only the order after the loop differs, the original subtracts the
  height and stores the top first. Ruled out: `set()`, rectangle helpers by corners or sizes, `width`/`height` locals.
- `09295b14` (`CGMapNameLine` scale from the font height): the original loads `m_length` a second time for the
  vertical offset; ours reuses the first load. Ruled out: `m_length` as `int` or `unsigned short` local, accessors,
  `fabsf` helpers, `-fno-gcse`, `-fno-cse-skip-blocks`.
- `092ae0c8` (`CGFaceRenderer::drawShadow`): the original keeps the address of the rotation matrix in a register and reloads the address of
  the matrix product function at each call, ours does it the other way round, which costs four bytes of frame. Ruled out: rotation as member or
  reference, named or temporary corners, assigned or constructed window positions, all single flags.
- `0929194c`, `09291c98`, `09292ee0` (`CGMapNameStreetSign`: `placeSign`, `placeOnElement`, `placeFirst`): the code is complete, the reload registers
  rotate differently (r3/r2 for our r2/r1) and the incoming arguments are stored in another order. With `-freorder-blocks
  -fno-guess-branch-probability` the bodies match, but the early exits and one delay slot move, so the original has another block order before
  register allocation. Ruled out: early return or nested tests, const parameters, index and element types, `goto` out of the loop, every single flag.
- `09292df8` (`CGMapNameStreetSign` slot 22, `show`): one swap, the original loads the context argument before the
  reference to the source. Ruled out: a named offset, late or `const` references, all flag sets.
- `092a1980` (text decoding): only the delay slot of the UTF-8 test differs, the original stores the zero there and
  loads the Latin flag later. Ruled out: early returns, inline helpers, `const` parameters, all flag sets.
- `092aa284` (`CG3DGLModel::updateOutlines`): everything matches except the two copies of an edge's end points: ours keep their frame
  addresses in `r8`/`r9` across both branches, the firmware keeps `removeOutline` there and forms the addresses at each use. Ruled out:
  a struct, an array, references, by-value helpers, temporaries, scopes, all cse flags.
- `092a6510` (brunnel bounds contain a point), `092a95b4` (ground position of a camera ray): register choice of the
  float loads. Ruled out: operand orders, by-value and by-reference helpers, locals, compound assignments.
- `092a6bfc` (`CG3DBrunnelMgr::hit`): `this` and the loop index swap `r10` and `r11`. Its last two parameters are
  `const`. Ruled out: loop forms, declaration orders, `break`.
- `092acfc4` (`CGTexturedFace` height from the brunnels or the view): the point for the view lies below the height on
  the stack. Ruled out: an early point declaration, an inline helper for the brunnel half.
- `092acea0` (light direction for the 3D models): the addresses of the matrix and the rotated vector swap `r8` and
  `r9`. Ruled out: reference and by-value results, an inline setter, all flag sets.
- `092a03e0` (map redrawer constructor): matches apart from the order of the parameter spills and the first store at the
  top. Ruled out: reference and pointer parameters, a const styles member, all flag sets.

## POI texts and intersection zoom (0x8f28000-0x8f2ffff, `lwt/`, `nav/CGraIZ*`)

- `08f28c30` (`CLocationItemReader::read`): the registers of the kind and the description swap (`r7`/`r3`) and `m_kind` is
  stored with the offset in `r1`. Ruled out: int, short, const and reference kinds, setter helpers, a pointer local.
- `08f28b38` (`LocationDescriptionTransformer::calcRefineByInclusion`): the firmware keeps the byte offset of the entry on the
  stack and adds the list base at each use, ours reduces to pointers. Ruled out: accessor, index, entry reference, 14 flag sets.
- `08f2dfb4` (`CGraIZManDescGenerator::buildPointChunk`): only the loop index (`r12`) and the address of `putShort` (`r13`) swap.
  The loop is `if (isBuilt) while (i < count) { ...; i++; point++; if (!isBuilt) break; }`. Ruled out: indexed points, temporaries,
  declaration orders.
- `08f2e620` (`CGraIZManDescGenerator::buildLaneChunk`): only `isBuilt` (`r11`) and the chunk size (`r10`) swap. The loop index and
  the chunk start are declared first. Ruled out: declaration orders, `if` and `?:` forms of the `isBuilt` updates.
- `08f2e23c` (`CGraIZManDescGenerator::buildVectorChunk`): 5 lines; the test that a roundabout vector is not the start vector is
  `(isRoundabout ^ 1) | (start != i)` without a branch in the firmware, ours branches. Ruled out: `!= 0`, `?:` and negated forms.
  Draft `out/drafts/08f2e23c.cc`: an inline `isDifferent(int, int)` for `start != i` (or `isEither(a, b)` returning `a | b`) gives the branch-free
  test, but then the vector pointer and the chunk size swap r10/r11 (22 lines): in `.lreg` the vector has 17 references across 213 insns (211 with the
  branch) against 4 across 25 for the size, and it needs 212 or less, or the size 26, to be allocated first. `reached = 0` behind the size gives the
  registers and moves its store (5 lines). Ruled out: `bool` and `unsigned` helper parameters, swapped operands (worse), `!isSame()`, a local for the
  comparison, casts, a `bool` roundabout flag.
- `08f2f5e4` (`CGraIZServer::measureArms`): same instructions and size, but `xx`, `yy` and the first eigenvalue sum use `r10`, `r11`,
  `r9` in the firmware and `r9`, `r10`, `r12` in ours. The variables are reused through the function (the coordinate offsets are
  `xx`/`yy`, the axis is the last loop's difference). Ruled out: separate variables, declaration orders.

## Tile geometry (0x9250000-0x9253fff, `isdb/`, `hydra/`)

- `09250d54` (`get_lbits`): `count = -end & 7`, `255 >> (position & 7)` in every case; 19 lines differ, all from
  `position & 7` staying a second register instead of r5.
- `09250f64` (`readExtra`): only the default case differs (29 lines), registers of the rest count and the addresses.
- `09252490` (`CGdbTmcRangeReader::next`): 7 lines. The reader address is hoisted either above the list test or into the
  sub-branches; the firmware computes it once per arm.
- `09253418` (`CGdbContentPointIterator::close`): 9 lines with `SReader reader = s_noReader; m_reader = reader;` ahead of
  `m_8 = 0` (draft `nav8f1-925/CGdbContentPointIterator_open.full.cc`): the firmware loads both words there but stores them
  behind `m_extras = 0`, the function word, then `m_triangleState = 0`, then the offset word. Ruled out: `m_reader = reader`
  or `m_reader = s_noReader` behind `m_extras` or `m_triangleState` (the loads move down with it, a local kept that long takes
  `r8`), a `const` local, the two words assigned one by one.

- `09251d10` (`CGdbTileGeometry::findNearestNode`): 10 of 486; the clamp's low value sits in `r3` instead of `r2` and one store
  moves. Ruled out: min/max helpers by value and by reference, `?:` clamps.

## Map tiles (0x9254000-0x926ffff, `mapviewer/`)

- `0926a54c` (`CGMapStyleStreet::nameOffset`: anchor `if` chain, 16 the
  text's bottom, 24 half the line width, 40 offset plus half the line width, 32 the offset): in the third case the halved width is
  computed in `r0` instead of `r1`. Ruled out: named widths and offsets, a shared local, inline helpers.
- `092695e0` (`CGMapStyleStreetRules::add`): same instructions and size; for each `mask` bit `first = 0; last = maximum; if (bit)
  first = last = field`, then eight nested loops, the outer one on `firstClass` itself; the single rule call (`mask & 63 == 63`) is the
  `else` branch. The firmware stores `m_count - 1` at once, ours keeps it in `r9`, which shifts the constants from `r1`/`r2`. Ruled
  out: assignment orders, one declaration list, `rule` as a reference or bit-fields.
- `0926da38` (`CGMapStyleHandler::routeTraces`): 17 lines; the class is zero-extended into `r0` before the count is loaded, ours the
  other way round. Ruled out: named type and class, accessors, a `switch`.
- `09259d64` (`dumpGraphicState`): about 95 of 333 lines, registers of the `CHBTrace::error` pointer and the loops' zero; the
  physical address minus `0xd0000000` is a `sub` in the firmware.
- `092541f8` (`CLitCharacterStatistics::open`): 3 of 284; `m_block < 0` is `shld -31; tst` without `extu.b` in two places. About
  500 forms and flag sets tried.
- `08f21308` (`CLwtSDSDataCollectorStrTiles`, the ring's turn direction): 6 of 208, load order of corner and ring in the first and
  the last block.
  Draft `out/drafts/08f21308.cc`; it needs an inline member `restart(int isTurning)` (corner and step 0, then the flag) in the class, a helper taking
  `m_spiral` gives other base addresses. Without the `ring` local the first block has the firmware's load order with the 0xb7c base and the ring in
  each other's registers (12 lines). Ruled out: `m_spiral.m_corner == m_ring` in the last block (order right, base in r7, 13), locals for the corner,
  `ring <= corner`.
- `08f14404` (`CLwtTBMRankingList::goToItem`): 13 lines; copying the found text loads `m_columns` through `this + 10724` instead of
  the cached base, and a zero is in `r2` instead of `r1`. About 150 forms tried.
- `08f11cd8` (`CLwtTryBestMatchPlus::getMatchingLocation`): 17 of 369; the text pointer is computed again in the second conversion
  branch, and one indexed load has its registers the other way round.
- `08f2b448` (`CLwtPoiDatabase::searchAllTypes`): 1 line, operand order of the `cmp/eq` on the short index. Ruled out: about 25 loop and
  120 compare forms.
- `08f1375c` (`CLwtTryBestMatchPlus::request`): all 885 instructions agree, but the branch on an empty house number skips the
  `nearest < 0` test in the firmware and goes to it in ours. A plain `nearest < 0` has the right target and loses the `not; cmp/pz`.
  It needs `allocate()` (`FUN_08f140c8`) in `CLwtBestMatchInstancePool`. About 60 forms tried.
- `0926af54` (`CGMapStyleStreet::update`): only two adjacent stores are swapped. It is `CGMapStyleRouteTraces::update` plus the line ends:
  without a line the firmware clears `m_lines[1].m_isEnabled` between the address of `m_lines[2]` and its store, ours stores
  `m_lines[2]` first. The styles are filled in the order 1, 0, 2 with direction (`0`, `1`, `-1` for flags 1, 2, 4) and
  `(flags & 22) >> 4`; the end `m_ends[m_primitive->m_isSecond != 0]` gets the `points%d` list. Ruled out: all store orders,
  chained and repeated stores, pointers, references, inline setters, 6 flag sets.
- `08f29688` (`LocationDescriptionTransformer::transform`): 35 of 1050 lines. The open question is the frame: country text at 376 and its
  value object at 600, the path at 864, the crossing search (404 bytes, a nested filter with its lookup at 236) at 3848, and every later
  value object at 376 again, so slot 376-864 is not free as a whole when the search is declared. With the country text in its own block the
  search lands at 376; with it in the function the later objects land at 600. Also left: the end pointer of the two name marks, the
  `extu.w` of the code type before `getNumber() > 0`. Ruled out: one value object with a setter, the scope of the path, `?:`.

- `08ed3fdc` (`addCrossingWay`): complete apart from the order of the loads and stores between `memset` and the first search: the
  original loads the twid before it forms the address of the attributes. Shape: `flags = class & 0x300` kept as the zero of the
  search, `rank = 3` variable in an inline, one `return 1` for a missing sort. Ruled out: all store orders, early and late pointers, all flag sets.
- `08ecdcec` (`scale`): `cmp/eq r4,r1` for our `cmp/eq r1,r4` with `long long product = value; product = product * numerator`. Ruled out:
  operand orders, narrowed locals, helpers, the inverted condition, all flag sets.
- `08ec1e0c` (`isWholeArea`): the result is in `r0`, ours in `r1` (11 lines). Best: the body of `isInsideArea` with line 476 and an
  inline `isWholeType` (`switch` with returns; type 3 is `n = isMapDisc(); n > 0 ? 0 : n == 0 ? 1 : -1`). Then only the trace arm's
  `-1` is in `r1` and the join has `mov r0,r1; mov r1,r0`: the helper's result and the function's are two pseudos. Ruled out: one
  result variable, nested tests, a `switch` in the function itself (24), the trace arm inside the helper (10), `else return`, a
  helper for the legal test, nested helpers for the stripped case, inline helpers for type and part count, all flag sets.
  Draft `out/drafts/08ec1e0c.cc` (inline `fullState`/`fullType`): 2 lines, `subc r1,r1; not r1,r0` where ours has `subc r0,r0; not r0,r0`: the flag
  temporary takes the dying state register. Ruled out for the state result: the state reassigned, a result preset to 0, `if`/`else` statements, three
  returns, `-(state != 0) | 1`, a flag local.
- `08ed7204` (`CKdvMetaArray::add`): `r11`-`r13` rotate and the original loads the twid before the member offset. Ruled out: declaration
  orders, all flag sets.
- `08ed3e6c` (`addWay`): level and distance compete for `r13` (12 lines). Ruled out: declaration orders, inline level helpers, spellings of `kind > 4`.
- `08ed96dc` (`nearestWayName`): the store of the name goes through a frame address instead of `@(r0,r14)` (5 lines). Ruled out: copies,
  references, pointer forms, loop forms, all flag sets.
  Draft `out/drafts/08ed96dc.cc`. Ours is reload's displacement split (`0xfc + 40`), chosen because the loaded name is in `r0`; the original loads it
  into `r1` and has `r0` free for the index. Also ruled out: a volatile name local, the name local used in the tests or in the assignment.
- `08f45d38`, `08f46bd8`, `08f47438` (`SotTriangleSubstitution`: tracer, five points, first and last index; replaces a run of way points by one
  corner): the code is complete.
  - `08f45d38` (37 lines, registers only): the products are compared as `long long` locals, the limit is a `long long` local set before them, and
    `deltaX`, `deltaY` are declared before the direction bits. The original has the deltas in `r2`/`r3` and the right product in the limit's `r8`/`r9`.
  - `08f46bd8`: products through an inline `long long` multiply, the difference of the cross products passed to it twice. The original spills the
    first product to the stack before it adds the second. Ruled out: named parts, `+=`, argument orders.
  - `08f47438` (19 lines): the zero that widens the square root is set in `r8` before the call. Ruled out: result variables, `long long` scales, all flag sets.
- `08f477fc` (`xacCheckVia`): a via point is accepted when the detour through the place stays inside the limit, distances shifted left by 10, all
  comparisons unsigned. The original spills the radius, the end point and both distances and keeps the last sum in `r11`/`r12`. Ruled out: orders of
  the sum, inline helpers, min/max forms, all flag sets.
- `08ec60c8` (`checkRelocatedDatabase`: checks the database header and every block of the chain at its new address): all errors leave through one
  `failed: return error;`. 2 lines are left in the block for the unaligned next pointer: the original loads the offset into `r5` before it copies the
  pointer to `r4`. Ruled out: locals for the pointer and the offset, `else if`, helpers for the alignment test, all flag sets.
  Draft `out/drafts/08ec60c8.cc` (worktree t3-00744a6a). The unaligned test has one predecessor, so the slot load is taken from the unaligned block,
  where the original sets `r5` before `r4`. Also ruled out: the offset in a local assigned ahead of the test (the outside test becomes a 0/1 flag in
  `r7`, 8 bytes more), an unused offset parameter on the predicate, re-reading `block->m_next` in the test or in the call.
- `08ec5a94` (`relocateMemoryBlocks`: relocates the block chain, then the pointers of the layer block table through an inline returning `short`):
  5 lines left. The original loads the table size before the shift constant and tests `0 < count` with a zero of its own before the loop.
  Ruled out: `count` and index types, loop forms, inline loops, size locals, all flag sets.
  Draft `out/drafts/08ec5a94.cc`: one place is left, the entry test (`mov #0,r1; cmp/hs r10,r1` against our `cmp/hs r10,r9`). Also ruled out: the index
  declared ahead of the lock call, `if (0 < count) do ... while` (gives `tst` and takes the index init out of the lock call's delay slot).
- `08f32d2c` (`CGraIZRouteExpander::expand` from one way to another inside an area): 9 lines left. The loops are `while (way && (m_isInside = isInside(...)))`,
  the results go through one `result` and a `failed:` label. The original keeps the blocks `result = 7` and `isComplete = isFound` behind the last
  `result = 1` and stores the spilled `area` later in the prologue. Ruled out: forms of the found test, all flag sets. Retry (`out/drafts/08f32d2c.cc`, 7 lines): the tail is right with `if (m_vectors) { ... failed: result = 7; } else { result = 1; }`, the block of `result = 7` then keeps its jump over the `else`. Left: the branch on the found test goes to `isComplete = isFound` and falls into `isComplete = 1` (ours the other way round, in every `if`/`?:` form, negated or not, and with the value preset), the reload of `this + 64` after it is dropped at the second branch as redundant, and the store of `area`. A local copy of `area` changes nothing.
- `08f428ec` (`CCISSotGpsMost::sendAttributes`): 13 lines left, all from one place: the original computes `position + 70` in `r1` and keeps
  `position` in `r13`, ours adds to the register of `position` and so swaps it with `this`. The attributes go through a pointer set before the queue
  is fetched, the segment info through a pointer that is set twice. Ruled out: inline helpers, bit fields, copies of the position, all flag sets.
- `08f49f9c` (`xacGetFirstHouse`, uses `xaclib/xacHouse.h`): 23 lines left, registers only (index, constant 3, version address and block start are
  rotated by one: `r7 r6 r5 r0` in the original). The search for the start is a `goto again`, one `entry` pointer serves both table forms.
  Ruled out: locals for start and end, inline number readers, declaration orders, all flag sets.
- `08ecdf48` (`buildWayInfo`): 15 lines left in the two restriction switches at the end (blocked, warning). The first result lives in `r2` and the
  second switch reuses it without a new zero; the jump past the warning test is not threaded only when that condition is first made an `int`
  (`int warn = !limit && (...)`), which then moves the second result to `r1`. Ruled out: shared and separate results, inline forms, all flag sets.
- `08ec6590` (`initMemory` of the database header): 5 lines, all in clearing the last three size bytes. The original stores byte 11, 9, 10 with
  10 reached as `add #1,r2` from 9; `m_sizes[10] = m_sizes[9] = m_sizes[11] = 0` gives the store order but takes 10 from the previous address (`add #2,r3`).
  Ruled out: every order, chain and split of the three stores, a running pointer, stores through the header, all flag sets.
  Draft `out/drafts/08ec6590.cc`. Also ruled out: bytes 9 and 10 as a packed unaligned short behind a char (shift code, 12 bytes more).
- `08f43408` (`SotAcdList::insert`): one cause left, 18 lines with the registers it swaps. The address of `position->m_layer` in the block for new entries is
  `mov r12,r1; add #10,r1` in the original; ours adds to the dying `position` register itself. Reading the layer through a pointer made before `m_y`
  gives 5 lines. Ruled out: orders of the three copies, references, inline setters, all flag sets.
- `08f49458` (`xacGetLaneLinks`, the links of a lane from the record `CXacLaneInfo` reads): 3 lines, only `r6`/`r7` of `&offsets` and `&count` in the inlined block
  index lookup of `xacVectors.h` (which needs `*count = 0; *offsets = 0;` in that order). The original allocates `&offsets` first. Ruled out: seven
  shapes of the lookup, both parameter orders, a struct for the pair, all flag sets. `08f490b4` (reads the lane record) inlines the same lookup.
- `08f490b4` (`xacGetLaneRecord`): 5 lines, `r3`/`r7` of the same two pointers, all else equal. `local_cprop` turns `r14+4` into `offsets+4`, so `count`
  loses its `REG_EQUIV` and ranks ahead of `offsets`. Passing `&count` first gives the registers but swaps the two frame slots. Ruled out: a
  struct or union for the pair, const parameters, wrappers, an extra parameter, declaration orders. Draft `out/drafts/08f490b4.c` with `out/drafts/xacLanes.h` (6 lines). The two locals are pseudos under `ADDRESSOF` until `purge_addressof`, which hands out the frame slots in the order the insn stream first names them, so the declaration order changes nothing and the parameter order decides the slots. `local_cprop` rewrites `r14 + 4` only when `offsets = r14` precedes it with no label between (cselib forgets at a `CODE_LABEL`): the original has either a label between the two pointer sets or the count pointer first with the slot of `offsets` named earlier. Also ruled out: `*const` on either or both pointer parameters (no change), the shared `xacGetBlockIndex` (far off), both swaps together.
- `08ea4174` (`splitBlockNumber`: FE and layer of a block by interpolation search, with a cached place per process): far off (108 of 428 with register
  names ignored). `begin`/`end` stay in memory at `@(16,r14)`/`@(20,r14)` in the original, for us only as a struct or array passed on. The first layer loop
  walks one pointer, the second indexes twice. The original does not keep the address of the header pointer over the calls. Ruled out: plain, struct, array
  and reference forms of the range, all flag sets.
- `08ec4e0c` (`acdbm_update_virtual_scout_view`: loads the layers around a path): 50 lines left. The lists are walked with a fetch in the loop condition
  (`i < count && (fe = fes[i], 1)`), `iterator`, `fe`, `neighbour` and `group` are one variable each for all loops. Two causes are left: the choice of the
  spill registers from the first `addVirtualLayer` loop on (one more hidden reload in the original), and the walk over the copied list, where the original keeps
  the offset 696 in `r3` from the loop test into the body. Ruled out: inline helpers with the list by value or by pointer, conditional and comma forms, all flag sets.
- `08ea5174` (`installResources`): 11 lines, registers only. The original has the built-in data in `r9` and the hoisted address of `s_dbmData` in `r11`, ours the other
  way round. With one variable for both `builtInResources` calls (which the original's `r9` suggests) the priority is 12/95 against 8/54 for the address, so it
  loses `r9`. Ruled out: inline helpers for copying and loading, one or two variables for the file name, places of the block pointer, all flag sets.
- `08eaaa74` (`loadLocationTables`: loads the `.tlt` files of the database, uses the declarations of `nav/dbmTableLoading.cc`): 15 lines left, registers
  only. The file loop is a `for` with `getNextFile` twice, the name parser zeroes its results behind null checks (`clrt; movt`). The reload
  registers for the spilled callee address, that zero and the pass counter are `r0` in the original and `r1`, `r2`, `r2` in ours. Ruled out: loop
  forms, a per-file inline, types of the results, all flag sets.
- `08eca400` (`checkGpsTime`, uses `navcore/icb/icbMessages.h`): 46 lines left with `-fno-cse-skip-blocks`, 77 without. One `seconds` variable serves both
  clock readings and one `difference` all three differences, else a spilled product takes their registers. The original keeps the address of `icbTrace` in `r10`
  from the UTC line to the `difflast` line and loads it again for the last error, but loads the 100 of the second product again; ours shares both or
  neither. The spilled zeros are in `r3` instead of `r2`. Ruled out: inline range tests, nested tests, `do { } while (0)` traces, path length, all flag sets.
- `0929f1fc` (`CGMapNameArea::addPoints`, uses `mapviewer/CGMapNameArea.h`, flags of `CGMapNameArea.cc`): 111 lines left with registers ignored, one cause. The
  original keeps `&triangleBuffer` in `r8` from the first use to the corners, across the bounds test; that moves `index` to `r9`, `lower` to `r11` and `upper`
  to `r13` and leaves `points` in the frame. A reference local gives the shared pointer, but it has 3 references over 148 insns and ranks below `index` (6 over
  91), so it gets no register; a diagnostic with more references puts `count`, `points` and `index` right. Ruled out: places and types of the reference, type of `index`,
  the corner forms, copies of the display size.
- `08ecee14` (`updateCache`, uses `kdv/kdvWay.h`, flags of `kdvWayMove.cc` with memcpy built in): 24 lines left, all order inside four of the
  `info->x -= scale(other->x, part, length)` lines (kind10, oneWay, timeBlocked, kind16): the original loads the address of `scale` and `part` before `info->x`, ours
  after. Everything else matches with the sub-array skipping in an inline function taking `CKdvMetaArrayPos *position` and the length and duration read into
  locals at the start of both arms. Ruled out: eight forms per line hill-climbed over all 13 lines, `pure`/`const`/`nothrow`, 16 scheduling, cse and gcse flags.
- `08f498fc` (`xacParseHouse`, uses `xaclib/xacHouse.h`, flags of `xacHouse.c`): right length (733 insns) and 16 lines left, one cause. The original keeps the
  pointers to `m_offset`/`m_nextVectorOffset` in `r12`/`r13` and those to `m_block`/`m_nextBlock` in the frame; ours the other way round, or with the two copies back
  swapped the registers fit but the copies are in the wrong order. Both pairs have 3 references; with `m_next` read between the first two copies the live lengths are
  525 and 522 insns, and the priorities (30000 / length) only differ from 527 on, so 2 insns are missing in the live range that leave no code. The outer loop is a
  label `again` with `goto`. Ruled out: 127 single changes measured (types of the kinds, split reads and shifts, chained assignments, order of the resets),
  inline readers returning the pointer.
- `092931b4` (`CGMapNameStreetSign::refreshFaces`, flags of `CGMapNameStreetSign_refresh.cc`): about 300 lines left with register numbers ignored, 850 insns against
  856. The frame is 24 bytes short: the original gives the locals of the second arm (size at 32, rect at 40, limits at 56) slots of their own, ours reuse those of
  the first arm (limits at 4, size at 24), and most other lines are offsets that follow from it. The top also sets `r12` to 0 before the branch, which the
  second arm stores into its size. Settled: the counters set after `displaySize`, the display area as a pointer passed to inline tests returning `int`,
  `first` as two ints, one `m_signs` reload before the three loops. Ruled out: strict aliasing and seven other flags.
- Map viewer 0932....-0934.... (`mapviewer/`, `-Os` flags of the neighbouring files):
  - `0932d35c` (`CGGR2DFramebufferBackendFloat::drawElements`): 57 lines, register numbers only.
  - `093358c0` (`CGMapProjection::direction`, class in `CGMapProjection.h`): 14 lines, one cause: the original computes the
    address of the pitch matrix after the pitch angle, ours before. Ruled out: rotation classes, functions returning the
    matrix, named matrices, `Pi` in a local, reference and `const` parameters.
  - `CGGR25DFramebufferBackendFixed`: `09328f04` (`loadMatrix`) 4 lines, one swap before the last `set`; `09329410`
    (`translate`) has `r9`/`r10` swapped between `this` and the factor; `09329488`, `09329600` (clipping) keep the clip
    codes in stack slots, about 78 and 130 lines; `09329784` (`drawLine`) about 10; `0932a318` (constructor) about 41.
  - `0932d06c` (float triangle fill, twin of `CGGRFixedTriangleRasterizer`): 142 lines; the original reads the points' `y`
    again after the clip codes, ours shares the loads. The codes are `(x < left ? 1 : 0) | ...` in an inline function.
  - `0933878c` (`CGDrawJob::createStreetLayers`): 10 lines. The style copies read the border colour into a `const` local
    first and store it before the colour; the first and third copy then match, the second has `r2`/`r3` swapped.
  - `09337758` (`CGDrawJob::findSplitPoint`): 35 lines, `r10`/`r11` swapped between the tile and the split position, the
    rest follows. The helpers are in `CGDrawJob.h` (`locate`, `readPoint`), the outputs are references.
  - `0933f420` (`CGProvider::overviewBoxAndScale`): 305 lines, mostly renamed registers. The original keeps the pointer to
    the scale history in a stack slot and copies the view's size once, ours twice. The emptiness test has to stay in the
    function: as an inline member of the area both temporaries share one slot. The area holds its size as a point.
  - `0933fbc4` (`CGProvider::updateArea`): about 200 lines; the original spills `this` and keeps `box.add` in `r13`.
  - `093438d8` (`CGRouteData` blockage markers): 74 lines; the original computes `this + 0x18c` again and has the entry
    and index registers swapped.
  - `09347aa0` (`CGSurfaceData` constructor, class in `CGSurfaceData.h`): 8 lines; the client cast of `self()` stays in
    `r0` until after the null test. Ruled out: casts, inline accessors, a reference parameter of the timer.
  - `0934abcc` (`CGTmcData::printEvent`): 1 line; the loop end reads the point count through `@r11`.


## Map renderers (0x92f0000-0x931ffff, `mapviewer/CGGR*`, `mapviewer/CG3DRenderer*`)

- 092f1f18 (`CGGRTemporaryLine::setPosition`): 10 of 246 lines. The firmware keeps the point size 12 in r11 from before
  the `next == previous` test to `points[previous]`, ours loads it into r1 at each use. Ruled out: forms of the
  same-place test, a const size local, 30 single flags.
- 092f97bc (`CG3DRenderer::heightOffset`): 8 of 332 lines. The tunnel lookup as an inline helper copies the trace
  pointer into r9 once more than the firmware; written in place with a `goto` the copy goes but the flat test differs.
- 092f9a54 (`CG3DRenderer::updateHeightScale`): 74 lines, registers only: the firmware keeps the widened offset in dr12,
  the scale's address in r11, the next scale's in r8, shrink in r12, raise in r13.
- 092fa2e4 (`CG3DRenderer::heightAt` with a hint): 12 lines: the place of the first trace's text load, and `add #-4,r15`
  ahead of the nested `tileIndex` call.
- `092f2c04` (CGGRPolygonContainer::drawFill, draft): 11 lines, only r3 and r7 swapped: the height and the address of the
  matrix's second offset. Ruled out: every order of the statements, int and double sizes, helpers, single flags. An empty asm anywhere in the texture arm moves the float schedule (42 lines and more).
- `CGGRPolygon::addOutlinePoint` (`092f3e2c`, draft `CGGRPolygon_addOutlinePoint.cc`): 14 lines. The firmware loads
  `context` into `r9` ahead of `glShadeModel(GL_SMOOTH)` and compares the loop bound ahead of the moves of the two
  buffers. Points indexed through an inline `pointAt(i, outline)` and the count in a local are needed; accessor,
  reference and local forms of the graphics, loop forms and flags were tried.
- `CG2DRenderer::render` (`0931aa40`, draft `CG2DRenderer_render.cc`): 16 of 140 lines, only the order of the last call:
  the firmware loads its last stack argument ahead of the stack adjustment. Ruled out: other types for it, locals,
  single flags.
- `CG3DRenderer::fillMissing` (`092ffea8`, draft `CG3DRenderer_fillMissing.cc`): 39 lines. The firmware keeps the 0/1 of
  `fillArrays(fine) && isCoarseFilled` in r10 and tests it again; all forms are threaded into two jumps. `-fno-gcse`
  keeps the test but loses the function address in r11.
- `0931e3c8` (`CGGRRectangleInstance::drawShadow`): the firmware keeps the address of the image rectangle and the image in registers (frame 56), ours recomputes the address, keeps a zero in a register and spills the image (frame 60). Ruled out: const reference corners, named origins, one image rectangle for all blocks, no gcse, the cse follow/skip flags.
- `092f9278` (`CG3DRenderer::updateTextureArea`): the firmware keeps the constant 0 in fr13 and the near and top parameters on the stack; ours gives near a register, because regmove negates it in place. Setting the angle twice brings it into fr12 as in the firmware; `0 - near` puts the zero right but subtracts. Ruled out: named zero, negated locals, an inline mirrored vector, the usual flags.
- `092f9d74` (`CG3DRenderer::beginProjection`): everything matches except the last two `CGDrawMatrix::set` calls of the near plane change, where the firmware loads the value (fr12, fr15) into fr5 ahead of the row and ours puts it into the delay slot. Ruled out: every order of the computed values, values changed in place, const parameters, the usual flags.
- 092f8e5c `CG3DRenderer::levelFor` (draft `CG3DRenderer_level.cc`, 12 of 464 lines): everything in place but the level and the address of the area width swap r9 and r12. Assigning the level ahead of `m_grid.set` gives those two registers and puts the second level in r1. Ruled out: order of the row and column defaults, ternaries, a grid or area reference, a separate result variable, both spellings of the decrement. Not a near tie: the level ranks 1030 (5 uses over 97), the width address 877 (5 over 114).
- `0930e688` (CG25DRenderer::drawGroups, draft: view offset, area of (0, 0) and the device size, `draw` per group): 24
  lines. The firmware's (0, 0) is one `clrt; movt` value stored twice, apart from `i = 0`, and `&area` is recomputed in
  the loop. Ruled out: a named origin, `CScreenPoint()`, compares of the offset's address, the cse/gcse/loop flags.
- 0931cda8 (`CGGlobeRendererBase::invertCorners`): 35 of 166 lines: r8 and r9 swapped for the addresses of the point and of
  the result, all else equal. Ruled out: float, reference and body constructors of the point, result locals, single flags.
- `093124fc` (`CG25DRenderer::CG25DRenderer`): 4 of 304 lines, all ahead of the base constructor's call: the firmware makes the
  zero of the later members in the prologue and loads the images argument in the call's delay slot, ours the other way
  round. It needs the light vector set by a loop, the corners as float points and the face renderer in a wrapper with a
  constructor. Ruled out: pointer and int types of the third argument, the zero member inside its neighbours, single flags.
- `092e3c98` (`CGGlobeRenderer::updateVisibleArea`): 89 of 306 lines from one register: the firmware keeps the zero of the
  three vectors in fr13 and the far parameter on the stack, ours the reverse, which also puts the lower width in r11. The
  height is the `else` value of the upper limit and the width is converted ahead of `1.0f - width / total`. Ruled out:
  vector constructors by value and by reference or with their own zero, a named zero, inline compares, single flags.
- `092b33a4` (`CGGRTileRenderer`, draws all tiles through `createContext`, `loadBuffers`, `updateLevel` and `draw`): 9 of 286
  lines, only the schedule of the mask in `if (flags & 1) level = 0;` against the stack arguments, one slot earlier in the
  firmware. Two loops from one `int last = m_tiles.count() - 1` are needed. Ruled out: `?:`, `&= -!`, inline and bool forms
  of the test, the mask in the argument, single flags.

## Diagnosis blocks (0x93a5000-0x93affff, `diag/CRBDiag*`)

- `093ad954` (`CRBDiagTable::checkParameters`, 9 lines), `093add54` (`map`, 31) and `093adf4c` (`CRBDiagSelect` if branch,
  17, with `?:` 11): the firmware keeps `mov #0,r0; cmp/eq #1,r0` for the failed range test, ours threads that jump away.
  Ruled out: inline int, bool, char and short results, nested ifs, `?:`, `&&` and `||` compared with 1, single flags.
- `093adc30` (`CRBDiagTable::mapNext`): 11 lines: the firmware loads the zero of two locals into r1 and r2, ours shares one.
  Ruled out: declaration order, separate assignments, a local for the page.
  Draft `out/drafts/093adc30.cc` (the whole file, needs `-Isrc/MMI3GApplication/diag`). Ours has one pseudo for both zeros after cse1; the firmware's
  second zero is set in the prologue. Also ruled out: chained assignments in both orders, one local initialised from the other, `0u`, `false`.
- `093ab9cc` (`CRBDiagCollector::collect`): 15 lines: the firmware copies the stacked result parameter into a local slot
  (frame 12, ours 8) and swaps index and base in the store of the place. Ruled out: reference, pointer, accessor and local
  forms of the result.
- `093a0b68`: the 0 of the last entry is made with `clrt; movt` and stored through a pointer to the entries. Ruled out:
  `!result`, `end == 0`, comparisons of stored values, pointer, inline, loop and index forms of the fill.
- `093b599c` (`CRBDiagFormat::format`): 4 of 786 lines: the sum of the field's start and width is added into the start's
  register, ours into the width's (`bit += from + width` gives the add but swaps the mask and the start). Ruled out: order
  of the declarations, two adds, a sum local, forms of the mask loop, the variables at function scope. With `bit += from + width` the start ranks 4242 (7 uses over 33) against 4166 for the mask (10 over 72): one `__asm__ volatile ("");` behind the width gives every register, and as a barrier keeps `mask = 0` and the delay slot store in place (6 lines). Behind the mask loop both grow; the first `mask = 0` moved to its loop changes the code. Draft `out/drafts/093b599c.cc`.
- `093b6040` (`CRBDiagFormat::reformat`): 8 of 356 lines: `format / 100` ends in `shld #-5; extu.w`, ours is combined into
  `shld #11; shlr16`. Ruled out: inline helpers, casts, unsigned and int quotients, types of the group, no local.
- `093b2860` (`CRBDiagIOSub::Impl::readFile`): 27 of 306 lines: the four stacked locals behind the 500 byte buffer go through one
  base register, ours index each one. Ruled out: the buffer and the parameters at function scope, the state declared first.
- `093b4b78` (`CRBDiagIOSub::Impl::notify`): 31 of 208 lines: the index gets a saved register and the scope the stack, ours the
  other way round. Ruled out: a short index, order of the declarations, locals for the type and the answer, forms of the count.

## MOST modules (0x9392000-0x93a4800, `nav/mmi_most_*`)

- `09394860` (editing a route): 5 lines: the order of the loads of the memory's address and of the spilled trip ahead of the
  two stores of 434636. Ruled out: locals, unsigned and char trips, an inline setter, a pointer.
  Draft `out/drafts/09394860.c` (the request is the tree's `SMostTarget` with the mode in `m_guidance.m_serial`, offset 0x4d4). Without sched2 ours has
  memory, constant, trip at both stores, which is the firmware's order at the second; the firmware's first is memory, trip, constant. Ruled out:
  `mostGlobals` read as `const` (the pointer is then kept in a register over the calls), no `-fno-strict-aliasing` (other registers).
- `09395040` (debug string): 5 lines: the size and target of the `strncpy` of the answer are set up around the load of the
  order's id. Ruled out: locals, size types, no prototype, an inline copy, swapped statements.
  Draft `out/drafts/09395040.c`. Without sched2 ours has the id copy, then r4, r6, the callee and r5; the firmware schedules r4, r5, the id load, the
  callee and r6 last.
- `09396264` (`mostSearchPosition`): 157 lines: the firmware keeps the distance in r5, not in a saved register, and does not
  hoist the station loop's 15 and amount. Ruled out: station helpers, `else`, short and context forms of the step helper.
- `09396620` (`findPlaceName`): 27 lines: refinement, name and error rotate through r12, r10, r11. Ruled out: copies of the
  part, an inline text helper, the error declared outside, the order of the `strcmp` operands, loop forms.
- `09397630` (`mostUpdateDestination`): 3 lines: in the name loop `i * 4` and the context pointer swap r8 and r1. Ruled out:
  pointer locals, `i + base`, inline accessors, struct and array casts, unsigned and short `i`, while and increment forms. Integer sums (`i * 4 + (int)owner->m_context->m_destination.m_56`) put `i * 4` in the address register as the firmware does, then the address and `&chunks` swap r8 and r9 (20 lines). Draft `out/drafts/09397630.c`.
- `0939d7d0` (`mostSendPosition`): 42 lines: the zero of the kind and of the street text sits in r10 from the start, apart
  from `segment = 0`. Ruled out: extra zero variables, declaration orders, pointer, array and struct segments.
- `093914b4` (`CLwtSpellSearch::open`): 13 lines: only which zero register a store uses (r3 for the shorts and ints, r2 for
  the text, r13 for the position). Ruled out: field orders, an inline clear, chained stores, short and unsigned positions.
- `093a2b8c` (`extendWay`): 23 lines: the sum of squares is in the register of `start.y`, the loop's way is copied into r7.
  Ruled out: `setVector` forms, inline search helpers, id locals, order swaps.
- `093a277c` (`collectWays`): about 187 lines: the firmware computes `i * 4` anew at each access, keeps the state in r12 and
  way and direction on the stack. Ruled out: entry pointer, inline read, `continue`, while, switch, a `route` local.
- `093a23bc` (`findRoundabout`): about 237 lines: the address of the extreme points and the order of the max and min
  copies. Ruled out: point arrays, struct boxes, a max helper.


## Navigation, sensors and the literature search (0x9350000-0x938ffff, `mapviewer/`, `nav/`, `lwt/`)

The drafts named `out/parked/` are not in the repository; the notes say what they had.

- `CGTmcData::checkDirectoryQueue` (`0934ff88`), 38 of 240: the firmware loads the list's offset 324 in the loop twice,
  ours keeps the list's address; `count()`, a named list and the loop flags do not change it.
- `CGSoarTerrainProxy::processEvent(const CGClientNotification &)` (`09353c0c`), 22 of 460: both `default` branches read the
  identifier and the type again although r6 and r7 hold them, and the layer and `CHBTrace::info` swap r12 and r13. Ruled
  out: the cse and gcse flags, a local identifier, the warnings without arguments.
- `CGSurfaceTexManager::getUpdatedAreas` (`09360e7c`): 25 lines, order only, where the box's two corners are copied into
  points and subtracted. Ruled out: both orders of the points, coordinates in locals, corner, extent and area helpers by
  value, copies through references.
- `CGCityModelRendererVbo::newTile` (`0936204c`): 20 lines. The firmware makes the zero value of the lookup entry with
  `clrt; movt`, ours with `mov #0`; the rest is scheduling. Ruled out: null compares held in locals or passed as the value.
- `CGCityModelRendererBase::render` (`093670a4`): same length, 10 lines. The firmware passes the result of
  `activateTexture` on through r1 (`mov r0,r1; mov r1,r6`), and it clears the vertex count and tile index of the closing
  statistics after the `memset` of the specular colour, ours before. Ruled out: a variable for the result (local or shared),
  inline wrappers, an array or a class for the colour, `-fno-gcse`. Also ruled out: a `bool` result (with a `bool` or an `int` parameter) and a one-member struct as the result. Draft `out/drafts/093670a4.cc`.
- `hbListLowerBound` of the image manager's texture list `093682bc` (out/parked/CGSceneryImageManager_lists.cc): 7 instructions; the firmware keeps the shift count -31 in r13 and reloads the element size 20 in the loop, ours the other way round. Ruled out: a separate index, pointer or reference for the middle entry, `count >> 1`, the order of `half`/`rest`. `find` and `insertSorted` with the same comparator match. The two hoisted constants rank 192 (20: 2 uses over 104) and 185 (-31: 2 over 108) for r13, and both are live through the whole loop, so no empty asm separates them. Draft `out/drafts/093682bc.cc` (add `-Isrc/MMI3GApplication/mapviewer`).
- `CHBList<CGSceneryOutline>`'s copy constructor (`0936c780`): 14 lines. The firmware keeps the result of `allocate` in r1
  with the zero set in both delay slots, ours in r0 with one zero at the top.
- `netServiceRun` (`09370cd0`): 4 lines. The firmware clears the idle flag for the data event only in the branch's delay
  slot, and it swaps r1 and r2 in the last store. Ruled out: the flag before the switch, after the lock, a missing default.
- `netServiceSendMessage` (`09370fd4`): register choice from the MHP address on (fblock in r1 and instance in r2, ours the
  other way round). Ruled out: the order and type of the fblock key, value and reference accessors.
- `nalSysLldI2cReceived` (`09372aa0`): 8 lines. The firmware loads the shift count 24 once into r0 for both length
  computations, ours twice. Ruled out: a flag or `goto` for the shared unmask, `bool`, the order of the zero sets.
- `CSensorWheel::addCounts` 093751f4 (115 of 1204, layout right): `count4` is loaded from the stack once and early where mine loads it late or twice; other store orders, a local copy and inline setters ruled out.
- `CSensorPhalanx::encodeCalibration` 09377cb0, 37: the last write loads the function address again instead of keeping it in r10
- `CGyroKalman::store` 0937bd0c, 130: the write function's address gets r8 instead of r12, all else follows from it
- `CGyroKalman::addGyro` (`0937f44c`), 17 of 264, registers only: the elapsed periods and the remainder are in r6, the
  amount and the quotient in r7, ours the reverse. A telegram of the same period sets the known flag again (`goto` past the
  store); `||` folds the two tests. The last telegram is a 12-byte copy at 1736.
- `CGyroKalman::trace` 0937c29c (95 of 504): the standstill flag is computed after the call of `sensorPhalanx()` as `subc; add #1`; with a getter it is computed before the call, with `? 1 : 0`, `!= 0` or a cast it is `negc` with the -1 shared with `hasHeading()`. The reference to the counters at 1084 is right.
- `CGyroKalman::load` 0937c8b0, 9 lines: the last `load() ? 1 : 0` is a branch in the firmware and a `negc` or `subc` in the draft, and one delay slot is filled from the epilogue. Ruled out: a result variable, an else-if chain, `!= 0`, inverted test.
- `CGyroKalman::checkMovement` 0937df60, 3: the stack adjustment after the first trace is scheduled one instruction later
- `CGyroKalman::processSample` 0937eac4, 44 bytes: `time` and `isValid` swap r8 and r9, and one fadd in the offset arm has the other destination
- `CGyroKalman::addSensors` 0937f348, 5: flag bit 5 is read with a zero extension or shad; the firmware uses mov.b and shlr2, shlr
- `0938178c` (`CIffDataBlock::add`): everything matches except that the incomplete flag is cleared from its own `mov #0,r1`; ours reuses the result's zero. A `bool` result, setters, chained assignments and early returns do not change it.
- 09383164 CSensorQueue readQueue: 30 of 192 bytes; the firmware saves r11 without using it (an unused register shifts the others) and compares 436 >= size with the constant on the left. Tried: limit as local, as inline argument, as caller's local. Draft out/parked/CSensorQueue.cc
- `09384794` (quoted text of an abbreviation file): the copy loop tests the character three times ahead of the loop and again at its end; ours keeps one copy of the tests. Tried `while`, `for (;;)`, `do` and predicate helpers.
- `093855e0` (`CInputExpander` expansion): only `r9` and `r11` are swapped between the text and the result.
- `09385dd8` (`CLevenshteinMatcher`: characters up to a separator), 37 of 232: the loop's end tests the size and the next character ahead of the jump back; ours jumps to the character test at the top.
- `CAbbreviationReplacer::shorten` (`09386f38`), 98 of 364: the firmware keeps the result flag on the stack and the text
  in r13, ours the reverse. Draft `out/parked/CAbbreviationReplacer.cc`.
- `CAbbreviationReplacer::expand` (`093870a4`), 18 of 348: `if (!word) isReplaced = 0;` ahead of `if (isReplaced)` gives the
  nearest layout; the length and the offset still differ in register.
- `CNavTelegramWriter` 09387980, 9 of 300: the first character of the loop is loaded to r1 and copied, the one at its end to r3; the source gives the reverse `char character`, a comma test or a `short` give the direct load at both places (5 lines: the entry lacks the copy). Draft `out/drafts/09387980.cc`.
- `serializeMessage` (`09387b64`), 43 of 524, registers only: the message and the offset swap r8 and r10, and the head
  pointer is in r2 instead of r1. Ruled out: no local for the identifier, the offset set late, `buffer[0]` first.
- `09389800` (navigation database mutex): the second pool lookup keeps the pool in `r0` and puts the 0x18f18 offset in `r1`; ours swaps them. Tried getters, locals, a nested struct and both forms of the conditional.
- `CLwtDetailsWriter::select` (`0938b124`), 81 of 496, registers only: the index of each appended detail is in r1 and its
  pointer in r2 in the first group, the other way round in the later ones; ours is the reverse everywhere. Ruled out:
  a named index, a target pointer, reference and template parameters, a nested struct, `m_amount++` in the index.
- `CMostScreens::showPage` 0938d27c, 7 of 800: the search loop's end jumps to the error without a second test of the found screen; `return 0` after the loop puts the result in r2 instead of r3 A `break` and one `return screen` behind the loop tests r3 itself (4 lines, 359 instructions): only the jump from the loop end to the error is missing. Ruled out: the end test inside a `for (;;)`, a `found` local tested ahead of the assignment. Draft `out/drafts/0938d27c.cc`.
- `readTwids` 0938e450, 31 of 448: the `return 0` block of the outer loop stands before the error blocks at the end
- `CTaggedBlock::read` 0938e690, 10 of 236: r10 and r11 swapped between the tag and the address of `getAvailable`; the warning's arguments load r6 before r7. Draft `out/parked/CTaggedBlock.cc` One `__asm__ volatile ("");` ahead of the too-long warning gives r10/r11 (tag 1600 against 1666 for the address); 4 lines are left, the order of the r6 and r7 moves. Ruled out: `int` return of `warnStream`, a local for the available size. Draft `out/drafts/0938e690.cc`.
- `0935d85c` (`CGMapRouteScroller::distanceBetween`): one line: the type compare is `cmp/eq r3,r1` in the firmware, `r1,r3` in
  ours. The body: `INT_MAX` for different keys, the difference of the offsets, else the difference of the squared
  distances to `m_route->point(first.m_key, first.m_offset)` in integers. Ruled out: `operator==` and `!=` with either
  operand order, inline type getters and compare helpers by value and by reference.
- `09378f90` (`CSensorPhalanx::CSensorPhalanx`): 32 lines differ. The member initialiser list in declaration order gives everything except the
  three heading fields at 3360, 3364 and 3368. The firmware stores the two ints relative to `this + 3324` and the short through that base
  plus 40, early in the block; ours stores the short through `@(r0,r8)`. Ruled out: a class with an inline constructor, a POD member with `()`
  (calls memset), a union, a 16-bit bitfield, a one-element array and a one-field struct.

`09382ba8` `CSensorTelegramSource::next(telegram, size, target)` (sibling of `nav/CSensorTelegramSource.cc`; blocks by telegram type: 5
command, 4 text, 21 message, 28 saved solution, 5 again): 7 lines differ with `telegram` declared `*const`: the failed `readText`
leaves through `bf; bra; mov #0,r0`, the failed `readMessage` jumps to the shared `return 0` with `mov r9,r4` in the slot, and
`mov #0,r6` and `mov r14,r4` swap in the last block. Ruled out: `else if` chains, one `return`, the success path inside the
`if`, `target` or `size` as `const`, locals for the text, compiler flags.

`0935411c` `CGInterleavedSoarTerrain::setHeight` (sibling of `CGInterleavedSoarTerrain_fillArray.cc`, own file with
`.rodata=0x09a14d4c` for the container key): size equal, 29 lines differ, all scheduling at the start (the firmware loads the
proxy and the address of `find` ahead of the key's shifts) and `r2`/`r3` swapped in the two attribute reads. The stack slots
need the read result to be a plain struct without a constructor. Ruled out: key as a class, a function or built in steps, order of the
key and the accessor, the proxy or the map as parameter, `dataOf`/`tableOf` helpers in either order. `09354c80` `getHeight`
uses the same `findPoint` (line 274) and waits for it.

`0935c650` `CGMapViewportHandler::update`: size equal, 43 lines differ. `changes` and the address of `center()` swap `r11`/`r12`,
and in the trace call the firmware has the outgoing stack pointer in `r2` and `this + 64` in `r3` (ours `r1` and `r2`). The four
centre coordinates are locals and the first argument is `int isActive; if (m_isAnimating) isActive = 1; else isActive = 0;`
(the only form with `subc; add #1`). Ruled out: rotation, scale and time as locals, their order, forms of `changes`.
- `0933c28c` (`CGDrawJob::generateRoute`): one pair swapped. In the clear of the car position the address of the `short` at 14 is
  formed (`add #2,r2`) ahead of the store of `x` in the firmware and after it in ours. Ruled out: every order of the
  five stores, chained assignments, pointer and by-value forms of the clear, and the forms of the flag around it.
- `CGCityModelRendererBase::getBuildings` (`09365ce8`, virtual slot 14 of the city model renderer): 77 lines, size equal (1356). Overlap tests, hit and the three float traces match; the firmware reloads the area parameter from the stack for its width in the first trace, ours copies it from r3, and every later reload register is one step off. Ruled out: all argument orders and by-value or by-reference helpers for the first trace, the area's members instead of its getters, a separate buffers reference. Coordinates reach the trace as (west value, east reference, north value, south reference).
- `08231c5c` (`CGtmHeaderChunk::readHeader`): 2 instructions; the store of the low word of the start (12) comes before the
  zero stores in the firmware, after the vtable load in ours. The chunk's end (12), next (20) and start (28) are 64-bit
  (the firmware clears the high word first). Ruled out: `long long`, a struct of two words, an inline reset, all store orders.
- `0822f304` (`CMRDCalcRgTrail::calculateMapRouteDisplayInfo`): 2 instructions; `m_state = 0` and `mov r14,r4` of `source.begin()`
  swapped. Ruled out: both store orders, an inline wrapper with the source by reference, `const` source.
- `08232200` (hard destinations, next viewpoint): 3 instructions; `m_type <= 1` has the 1 in r0 and the type in r1, ours r1 and
  r2. The nested form with one `return point` gives the rest. Ruled out: `switch`, `== 0 || == 1`, enum, getters.
- `082320a8` (hard destinations, fill the viewpoint buffer): `size = 0` after the read error gives the loop; the firmware
  computes `this + 64` again after the count, ours keeps it.
- `0823bee0` (scout way search, recursive; uses `scoutWaySearch.cc`'s types): 7 instructions; the `return 0` for a way that is
  already on the path stays inside the loop (`bf.s; add #1; add #-1`), ours moves it behind the loop, and the entry test of the
  next loop has no slot stolen. Nearest: `return none()` with a helper of `for (;;) return 0;`. Ruled out: inline helper with a
  flag, `goto`, nesting the rest, `do {} while (0)`. The draft `scoutWaySearch_searchWay.cc` (hmileft) needs `CSearchWay::isForward` and other members that `scoutWaySearch.cc` in the tree does not have yet.
- `08226c30` (way flag reader, append): 17 instructions; `tst r12,r12` stays before each loop and one zero serves both entry tests.
  Ruled out: types and copies of the flag, `-fno-gcse`, `-fno-thread-jumps`, an inline append.
- `0822fec0` (delete tours): 97 lines; the firmware keeps the target name (`@(3188) + 4`) in r11 and loads the trace function per call.
- `08236158` (`CNdlLoader::openDatabases`): 6 instructions; `error = 0` takes r0 ahead of the loader thread's address. Ruled out:
  both orders of the locals, a getter, the database as a local.
- `08236550` (`CNdlLoader::useSharedHeap`): 23 lines; recovery as an inline helper with one result, whose last value the firmware
  tests in r10 and copies to r8.
- `08239474` (`applyTrouble`): 37 instructions, all in the second branch loop; its index has its own zero, ours takes `isFailed`'s, and
  the type test addresses the frame while the rest goes through a branch pointer. Settled: `(isForward != 0) & (next != way)` in an
  `if (... != 0)`, `limit > type`, an `int` best level, a branch pointer in the first loop. Ruled out: a joined read test (then the whole
  address is reduced), getters, `bool` failure flag, launders of the flag (it gets a register).
- `0827eb98` (`xacFillPoiTables`, xac_dbm.c), 18 of 490 differ: GCSE hoists the zero of the version 7 letter and brand fields into `r10`; the firmware reloads `mov #0,r1` at each store. Everything else follows from the rotated reload registers. Ruled out: order of the zero stores, `!= 5` return first, shared zero variables, laundered zeros.
- `082802e0` (`xacGetAreaNames`), 56 of 396 differ: the walked `data` pointer gets `r12` and the pointer to the area bits `r11`, the firmware has them the other way round, and the first `goto found` does not share the inner loop's `bra`. Needed so far: laundered pointers to the two bit counts, `length` reused as the result. Ruled out: separate chunk pointer, extra references to `data`, declaration order.
- `08275ac8` (`xacFindRegion`, C++ in the xaclib): 261 of 466 instructions differ, almost all by register. The first
  corner is in r3 where the firmware has r4, and the bitmap pointer holds a register where the firmware spills it
  at 52. Tried without effect: declaration order, conditional expressions for the clipping, a separate header pointer,
  the order of the rounded ends.
- `08284240` (`xacGetPoiLinks`), 20 of 880 instructions differ: the pointer to the local tables struct is spilled in the firmware and the base `tables + 124` of the version 5 branch has `r13`, `tables + 64` has `r7` (ours `r4`). Needs two launders of the pointer so far, one of them after the links assertion. Ruled out: extra assertions, order of the offset, last and count computations, loop forms, split of the packed data reads.
- `08241b3c` (`scoutJoinTraffic`), 29 of 570 instructions differ with the lead search in an inline helper: the exits ahead of the loop go to the `tst` of the cost instead of past it. Without the helper, with an empty asm behind the loop, the exits and registers fit, but the comparison of `m_previousLink` with the spilled `link` takes `r6` as a reload register (the firmware `r5`), which rotates every later reload. The kind of the lead is read again from `leads + 72 + index` in the `switch`; only a volatile read gave that so far. Ruled out: `-fno-gcse`, field and local types, order of the comparison operands, a found flag, the link test in an inline function.


MOST IPC decoder (`src/MMI3GApplication/most/CHBIpcDecoder.cc`), two members left:

- `093c7d7c` `send`: 44 lines. The firmware loads both address bytes ahead of forming the field pointers, and 5 field pointers
  swap registers. The allocation is not a `malloc` the compiler knows (byte 1 is loaded again after the store of byte 0).
  Ruled out: the address as a local of any type, both comparison orders, order of the locals.
- `093c84e0` `handleTransmitStatus`: size equal, 12 halfwords. The last trace loads the block and the instance right after the
  low address byte, ours after the function. Best form: all arguments but the block as locals. Ruled out: all orders of the locals.

IPC protocol (`src/MMI3GApplication/most/CHBIpcProtocol.cc`), one member left:

- `093ca680` `transmitThread`: the code is the same but for registers. The firmware has `&telegram->m_size` in `r13` and forms the
  address of the frame at each use, ours the other way round. Ruled out: `goto` or a flag for leaving the inner loop, wider types,
  helpers for appending to the frame, order of the locals.
  Read only: the firmware keeps `telegram` in a frame slot and loads it into `r13` for a post-increment read (`mov.l @r13+,r12; mov.w @r13,r1`), and
  has the position in `r11`, ours in `r13`.

MOST high protocol callbacks (`src/MMI3GApplication/most/ns_cb_mh.cc`, the firmware's `ns_cb_mh.cpp`), two functions left:

- `093c8aec` `mhpTxStatus`: 2 halfwords. In the header copied for `093b91d8` the firmware loads the block after the store of the
  address, ours ahead of it. The release at the end is `if (isPresent(telegram->m_data) & 1)`. Ruled out: orders of the five
  fields, a copy, constructor or setter for the header, types of the second argument.
- `093c97f0` (packet count from the frame size, returned as `unsigned short`): 6 halfwords. The firmware keeps the smaller of the two sizes
  in `r8` from the start and cuts it to 16 bits there, ours uses `r5` up to the call. Ruled out: `short` parameters or locals,
  a conditional, the frame size as a local ahead of the division. With `limit = (unsigned short)limit;` ahead of the call all but the two call-saved registers match. Global orders by `floor_log2(refs) * refs / length` (under `-Os` every reference weighs the same): the limit has 6 references over 16 insns, the sizes pointer 8 over 25 (regmove makes both `add` of the stores set it in place) and comes first. Storing the quotient into the limit (8 references) gives the registers but `sts macl,r8`; a chained assignment of the two counts gives them too but forms the second address in `r1`. Ruled out: 60 combinations of the comparison, the cut, the division and the test. Drafts: `out/drafts/ns_cb_mh.cc`, `ns_cb_mh_quotient_in_limit.cc`.
- `09325c40` (`CGTexTileRenderer::renderTiles`, splits the tile area and calls `renderArea`): same size, 11 lines, all registers in the
  loop that finds the outer tiles. The firmware keeps the new `right` in `r2` (ours `r1`), which moves the tile's top to `r3` and its area
  pointer to `r7`. Ruled out: order of the four statements, delayed stores, helper forms and parameter types, declaration order.
- `0932ad2c` (`CGGR25DFramebufferBackendFixed`, fills the perspective table from the inverse projection): all of it matches up to the
  table loop. The local `CGGRPerspectiveVertex` for the horizon is the open part: the firmware stores `m_point` at the frame address,
  reads it back through the pointer the constructor used and never forwards the values, ours forwards the 0 and the table entry. Only
  `volatile` accesses gave that. In the loop the index and the first row have `r2` and `r6` swapped. Ruled out: a copied, returned or
  initialized `CGGRPoint`, an array of one, references, `do while (0)`, types and order of the loop's locals.
- `09335f64` (`CGMapProjection::visibleCorners`, the map corners of the visible trapezoid): same size, 34 lines, registers only. The
  rectangle and the point array (which starts at the freed size argument) have `r8` and `r9` swapped, and the second `float` of a corner
  goes through `fr2` instead of `fr1`. Ruled out: `right()`/`bottom()` against sums, named insets, size and position, reference
  aliases, a point class with and without a base, assignment helpers and a placement `new` for the corner.
- `092faa84` (`CG3DRenderer::makeDrawArraysFromSoar`, the vertices of a terrain tile): 183 lines, 1480 against 1464 bytes. All
  calls, constants and conditions are there; the texture rectangle and the vertex area are one type (one constructor
  address, `092e54c8`, kept in `r11`). Open: the firmware has the pixel rectangle at 44, its two offsets at 60 and 68 and the
  area at 76, and forms `&m_heights` only after the last constructor. Temporaries in the call give the slots but form
  `&m_heights` early and spill the grid pointer; named offsets give the registers but put the rectangle at 60. The remainder
  of the column is taken from a copy, and the first tests have no `extu.b`. Ruled out: `const` references to the temporaries,
  the call inside an inline member, `const` fields in the offsets or the area, helpers for the remainder, the order of the tests.
- `092ed1c4` (`CGSkyRenderer::draw`, the coloured bands of the sky and the horizon texture): 34 lines, 1700 against 1696 bytes.
  All calls, constants, conditions and stack slots are there; the slot at 340 is an empty `CGGMemConsumer` around the texture
  load, and the last edge is written through a `float *`. Open: the firmware computes `count * 24` a second time for the copy of
  the last two edges and then takes off 24. `&edges[count - 1]` reuses the first product (63 lines); `&edges[--count]`
  computes it again and gives the registers, but subtracts before the product. A few neighbouring instructions are in another
  order. Ruled out: `edgeCount`, the loop index or a reloaded count as the index, a point array, a flat `float` index, an edge
  pointer stepped back, an inline edge setter, without gcse, cse following jumps or strength reduction.

## Junction view (0x80b0000-0x80cffff, `mapviewer/CGMapJV*`)

- `080c1f04` (`CGMapJVView::onMessage`), 2 of 599 instructions differ: in the loop that clears the scenes, the first
  `m_maneuver` of the obsolete test is read as `@(852,scene)` in the firmware and through the reduced pointer of
  `hasManeuver` in ours (`mov.w @r10,r1`). The loop pass finds the read because it follows the definition of `scene`
  without a branch between them. Ruled out: `scene` at the top of the loop, declared outside it or stepped as a pointer,
  helpers and accessors by value, reference or index for either test, flags between the two tests.
  Draft: `out/drafts/CGMapJVView_messages.cc`.
- `080c8800` (`CG3dJVSymbolicDoubleExit::drawTunnel`), same 779 instructions, 6 lines differ: after
  `points[1].m_coordinates[0] -= offset` the firmware loads `color.m_red` before the store to `points[1]` and `m_blue`
  before `m_green`, ours after the store: sched2 sees a dependency of the load on the store. Ruled out: colour helpers by
  pointer or reference, float arrays for the colours, other forms of the subtraction, move helpers.
  Draft: `out/drafts/CG3dJVSymbolicDoubleExit_drawTunnel.cc`.
- `082b0e78` (`updateWayPoints`), same 2656 bytes, one swap left: in the look-ahead loop the firmware has the lot
  distance `line` in r12 and `&m_ahead[i]` in r13, ours the other way round (12 lines). Global alloc ranks by refs and live
  length: `line` 5 refs / 133 insns, the pointer 7 / 186 (with `point` declared in the block of the prints; 180 at the top of
  the loop, since the inits of the strength-reduced pointers stand in reverse order of the code). One insn less for `line`
  ahead of or behind the loop, one more in the loop, or the pointer's init ahead of that of `&m_ahead[i - 1]` settles it:
  reading `m_ahead[i - 1].m_point.m_x` ahead of `if (i > 0)` does (8 lines, the load is then too early), so does dropping
  the hoisted `result = 0` of the second `return 0` (which the firmware has). Ruled out: print helpers, `last` pointers,
  other forms of the limit, of the early returns, of the offset and of the last test.
  Draft: `out/drafts/082b0e78_wayPointUpdate.cc`.
- `08273434` (`xacGetMetaInfo`), same 2004 bytes, 16 lines differ in four spots: the firmware forms `&count` before
  `&offsets` for the call of `xacGetBlockIndex`; in the reading of the attribute's flags the `add #28` comes before the shift
  of the index (near half) and the pointer is copied to `r3` and back (far half); in the loop over the links the swapped word is
  extended in the delay slot's place. Ruled out: a helper with swapped arguments (right registers, swapped stack slots), a
  struct of both, helpers for the flags pointer, `testBit`. Draft: `out/drafts/08273434_xacMetaInfo.c`.
- `08240fd4` (`scoutTurnCost`, `_KOSTEN.cpp`), structure complete, about 2900 bytes, 412 lines differ through registers: the
  firmware leaves the parameter `cost` in its frame slot (@52) and gives r8-r12 to both links, the region, the two flags, the
  limit and `&s_rootLabel`; ours gives `cost` r11. Ruled out: a helper for `*cost +=`, `int *const`, variants of the two flags,
  short or int region, C instead of C++, the two costs with a constructor. Drafts: `out/drafts/08240fd4_scoutTurnCost_noEnd.cc`
  and `out/drafts/08240fd4_scoutTurnCost.cc` (end pointer in the loops, their registers right, 426 lines).
- `082a8af8` (`announceMain`), structure and frame complete, 5484 bytes, 145 lines differ. In the target case (23) the firmware
  loads `spoken` and forms `flags & 6` again in the default arm and tests `isReached` after the three arms that set it; ours
  folds all three. Letting the default arm run into that test keeps it (122 lines), but the firmware jumps out there. Smaller:
  `m_repeatedTurn` is read through a shared constant 1788 plus 20, and `m_laneCount` in case 7 is addressed anew, not through
  r9. Ruled out: `-fno-gcse`, short `spoken`, bool/short/char `isReached`, helpers for the default arm and for the lanes, a
  member function or an out pointer for the repeated turn. Draft: `out/drafts/082a8af8_announceMain.cc` with
  `out/drafts/082a8af8_maneuverRecord.h` as `out/sp/maneuverRecord.h` (`m_laneKind`, `m_isGuided`).
- `0827659c` (`xacReadTmcInfo`, the reading of a traffic location), 1073 of 1081 instructions, 62 lines differ: in the plain
  half the shared result sits in `r3` (firmware `r1`, which then fills the delay slots with `mov #-1,r1`), because
  `update_equiv_regs` lengthens a result set to -1 several times and it is allocated after the offset; in the packed half
  the variables of the binary search are permuted and the table pointer is copied before the first test. Settled: two
  inline readers returning `short`, versions up to 5 and 16-31. Ruled out: C++ (168 lines), return types, a single failure
  label, a separate group variable. Draft: `out/drafts/xacReadTmcInfo.c`.
- `080c3f04` (`CG3dJVDrawList::draw`), 884 of 885 instructions, about 100 lines differ: the pointer to the shadow colour is
  hoisted out of the entry loop and gets the last spill slot (564) in the firmware, ours the one after the drawn colour,
  which shifts the slots after it; `r9`/`r10` (the constant 12 and the pointer to the entry's amount) are swapped, and a few
  float loads and stores are scheduled differently. Settled: vertices written per coordinate, separate variables for the inner
  corners, one shared centre. Ruled out: aliasing, GCSE, regmove and unit-at-a-time flags, orders of the arrow corners.
  Draft: `out/drafts/CG3dJVDrawList_draw.cc` (needs `const CG3dVertex *vertices() const` in `CG3dPolyline`).
- `080cc62c` (`CG3dJVSymbolicFork::calculate`), same 972 instructions, 4 lines differ: in the block of the split lane the
  firmware stores `m_arrow[12]`'s x before `m_arrowAmount` and then loads `m_arrow[10]`'s y before `rightSide`'s, ours the
  other way round (sched2). Ruled out: about 60 orders and helpers for the six statements.
  Draft: `out/drafts/CG3dJVSymbolicFork_calculate.cc`, with its two header accessors in the `.headers.diff` beside it.
- `0824f2d4` (`formatMessage`, the text of a traffic message), 950 of 957 instructions, about 120 lines differ without the
  registers: the bodies, frame and rodata agree, but the firmware spills the inner separator and `isMissing` of the area
  helper and reloads through frame offsets, ours keeps other values in registers. Settled: inline helpers per location
  class, two `switch` on the state in one loop, tables defined after the function with `-fno-unit-at-a-time`, an inline
  `!((done >> state) & 1)`. Draft: `out/drafts/tmcFormatMessage.c`.
- `080bc854` (`CGMapJVRenderer::drawTile`), structure, calls, frame and pools agree (code to 0xce0, about 290 lines differ, all
  registers): the firmware spills `scene` (slot 240) and has `r13` for the shared constant 1, `&area` and `glDisable`; ours keeps
  `scene` in `r13`. All of it follows if `&vertices` (4 refs, live 260, priority .031) were allocated ahead of the pointer to
  `glDisable` (5 refs, 248, .040), which then takes `r13` ahead of `scene` (11 refs, 838, .039). Settled: the statics of the
  frustum start from non-constant locals (`int size = 200`, 25, 400) and an inline returning -25; `viewport` and `area` at
  function scope; the zero angle is a `const float` ahead of `glClearColor`. Ruled out: `*const` parameters, helpers for the
  tunnel test and the maneuvers, vertices as struct, flat array or stores after `memset`, `-fno-builtin`, rerun cse.
  Draft: `out/drafts/080bc854_drawTile.cc`.
- `082b6f94` `handleDbmJobs`: 68 lines, same size (draft `out/drafts/082b6f94_handleDbmJobs.cc`); frame, blocks and
  calls match. Three things left, the rest is registers that follow from them. (1) The corridor branch of the OK state
  loads the address of `rgTrace` before `routeWay(2)` and uses it only in the "opt. Korridor" trace; ours loads it there.
  gcse hoists only into the immediate dominator of two blocks, and that block has one such child here. (2) After
  `get_dbm_status("handle_dbm_jobs/5")` and in the reset, each store of 0 loads its own 0; ours shares one register.
  `bool`, inline setters, `switch` and `?:` change nothing or lose. (3) `isOptimizeForced` is cleared with the result
  of `isPriorityRaised` instead of the zero of `isNeeded`. The names object sits on the stack from the start
  (`volatile` in the draft), or its slot swaps with `distance`.
- `08255454` (`tmcDataWork`), same 766 instructions, 21 lines differ: the reload registers of the table comparison for the
  channel's own key, of the store block after it and of the comparison in the loop over list 11 are rotated by one
  (`r0`/`r1` swapped). Ruled out: operand orders, helper signatures and types, statement orders in the change blocks,
  C instead of C++. Draft: `out/drafts/tmcDataWork.cc` (C++; needs the flags of `tmcDataDecode.cc`).

## Large navigation functions (0x9250000-0x93ab000, second pass)

- `092d8898` (`CGGROpenGL::displayVRAMUsage`): same size, 89 lines, all from one place: the firmware keeps `&info` of
  `gf_surface_get_info` in a saved register (`r8`, so the zero result moves to `r9`) and copies `info.paddr` before the base is
  subtracted. Ruled out: a pointer or class around `info`, packed, volatile or 64 bit fields, helpers for offset and size. The 2D
  vertex needs a destructor (all vertices share one slot). Draft `out/drafts/CGGROpenGL_displayVRAMUsage.cc` with its `.patch`.
- `0931c4dc` `CGGlobeRendererBase::draw3DCarsor` (draft `CGRenderer_draw3DCarsor.cc` with its header patch): same size
  (2092), 4 lines differ. The firmware stores the depth of the bitmap face two instructions later and loads
  `styles->m_direction` before the constant 180. Ruled out: every order of the four statements around it, setters by
  value and by reference, a face or point local, `short`/`int`/`const` angles, accessors for the direction, a `const` field,
  `-fstrict-aliasing` (364 lines), `-fargument-noalias`. The order fits a load that does not depend on the depth store.
  Draft and patch rebased on the present headers: `0931c4dc.cc`, `0931c4dc.patch`.
- `09314ed8` `CG2DRenderer::computeExtension` (draft `CG2DRenderer_computeExtension.cc` with its header patch): same size
  (2740), 25 lines differ in three places. The firmware's cse forgets addresses after every condition: `&m_surface.m_visibleSize` and the
  second `&area` are computed again, and `&m_3640` is in `r2`, not `r0`. The draft needs `-fno-cse-follow-jumps`, probably not
  the original flag. Ruled out: helpers for the flag tests, nested `if`, helpers for the size compare and for
  `right()`, the other cse/gcse/jump flags.
- `093187d8` `CG2DRenderer::renderChanges` (draft `CG2DRenderer_renderChanges.cc` with its header patch): same size (2956),
  27 to 30 lines differ. In the part that redraws around the centre of the buffer the firmware reads `margin.m_y` again from
  the stack (`mov.l @(4,r8),r7`) while `margin.m_x` stays in its register; the first call of `extendedArea` has `&m_3664` and
  `m_3656.m_x` in swapped registers. Ruled out: `const` margin, helpers and operators for the subtraction, the order of the two
  parameters, the size as one expression or in steps, the calculation written out in the caller.
- `0931598c` `CG2DRenderer::scroll` (draft `CG2DRenderer_scroll.cc` with its header patch): blocks, calls and frame agree and
  the size too (3140), but about 460 lines differ in registers. In the four strip loops the firmware keeps `this` in `r10`, `step` in
  `r11` and the scrolled area in `r12`, and copies the loop value in the delay slot of the bottom test; the draft has `this` in `r11`.
  The y offset for `translate` is loaded and converted after the x offset. Ruled out: `translate` with `int`, `double`,
  `const double &` and point parameters (the point gives the size), offsets in locals.
- `09395338` `mostHandleLine` (draft `09395338.c` with its header patch): same size (3772), 16 lines differ, all in the "msk"
  command: the firmware has the argument pointer in `r11` and the number of words in `r10`, the draft the other way round
  (allocation priorities 2182 and 2174). Ruled out: a helper for counting, the loop shapes, operand orders, types and
  declaration order of both variables, extra pointers, initialisers of the result.
- `092fe028` `CG3DRenderer::finishRender` (draft `092fe028.cc` with its header patch): same size (4512), 6 lines differ, all
  FP register numbers in the call of `findHeight` (`FUN_092a6cf4`): firmware keeps x, the view scale and y in fr1, fr2
  and fr3, the draft in fr4, fr1 and fr2. Local allocation takes the view scale first (shorter life); firmware takes x
  first. Ruled out: parameter order, casts, locals, inline wrappers with float/int/double/reference parameters, nested
  `if`s instead of `int isInside`. The patch holds facts for the headers: `m_layers` + `m_4200` are one
  `CGGlobeFrustum`, `m_tunnels` is a `CG3DBrunnelMgr`, `draw3DCarsor` takes the flag before the two floats.
- `0930e7d4` `CG25DRenderer::setCamera` (draft `0930e7d4.cc` with its header patch): same size (4912), 9 lines differ, all from
  the `1.0f` of `sqrtf(1.0f - ratio * ratio)` in the light block: the firmware loads it from the pool again, the draft reuses
  the register that `ratio >= 1.0f` compared with. Ruled out: `--param max-cse-path-length` 2 to 14 (no change), literals as
  `1`/`1.0`/`const float`, inline helpers for the clamp, the height and the whole block, a checked `operator[]`. Nine folded
  range checks before the clamp do give the second load, but the light's stack address is then computed again too. The patch
  holds facts for the headers: `m_projection` is a `CGGlobeCamera`, and its 126 includers still match with it.
- `0939f4f0` `mostAddNextDestination` (draft `0939f4f0.cc` with its header patch, which moves the class into `CMostTrail.h`):
  calls and blocks agree, 4152 against 4052 bytes and about 500 lines. In the firmware cse stops at the test
  `point.m_speed == UNKNOWN_SPEED` in `addWayPoint`: the addresses of the scale and of `trip->m_target` are computed again after it.
  In the draft cse goes on (`--param max-cse-path-length=7` brings the count to 436), and the frame is 20 bytes too big.
  Ruled out: `?:`, `switch` and `else` for the speed, helpers for the position, the result forms of `loadDestination`
  (`< 0` gives 367 lines, but the firmware tests for zero), one to three more conditions before the call.
