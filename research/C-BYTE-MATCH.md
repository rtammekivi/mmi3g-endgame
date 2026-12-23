# C/C++ Byte-Matching Playbook

Short field guide for turning a disassembled SH-4 function (or a parked near-miss) into byte-identical C/C++. Build mechanics, link layouts and compiler flags live in `WHOLE-BINARY.md`.

## 1. Keep the inner loop under one second

Never iterate through full binary links. Compile the single translation unit with the exact flags from `src/<name>/build.sh` (or the file's `/* asmtree-cflags: ... */` header) and compare the function directly against the firmware binary with relocations masked out:

- Executables with `.bodies` (`io-media-nvidia`, `PSSBSSProcess`, `mme-becker`, `SSSProcess`): `tools/objmatch.py -v --bodies layout/<name>.bodies <firmware-bin> <unit.o> <addr> --dis <fn>` (or `tools/ccmatch.sh -b <name>` / `tools/matchsrc.sh`).
- ndr: `tools/ndrcheck.py src/ndr/<file> [--dis FUN_x]` (split C++ units, literals checked by content; ours left);
  `--bin <name>` for the other binaries on ndr's layout (srv_drivehandler).
- Shared libraries with `-ffunction-sections` (`libhybrid`): extract `.text.<fn>` from `<unit.o>`, mask its `.rela.text.<fn>` slots, and diff halfwords against the firmware range in `layout/<name>.park`.

Run `make <name>-verify` only after the single function hits 0 halfword diffs (and for SjLj C++, `.gcc_except_table` matches the firmware LSDA bytes referenced from the function's literal pool).

## 2. Diagnose the first divergence, not the diff count

Under GCC 3.3 `-O2 -frename-registers` or `-O`, a single early mismatch cascades into dozens of register renames and instruction shifts. Ignore everything below the first `*` line and ask which compiler pass made that exact choice:

1. **Front-end / types** (wrong parameter type, return type, signedness, or struct layout).
2. **Call expansion / alias analysis** (hoisted locals across a call, argument order, stack adjustment).
3. **Inline / statement shape** (helper inlined vs called, local initialized too early, short-circuit vs bitwise).
4. **Register allocation / regrename** (only look here after 1–3 are ruled out).

## 3. Check types, signatures and linkage first

Before rewriting control flow or shuffling locals, verify every callee and parameter type against sibling units in the codebase. Type mismatches are the most common cause of "mysterious" `-frename-registers` and scheduling diffs:

- **Missing argument**: a parameter register the original keeps live up to a call that our prototype doesn't pass
  (a pointer built in the incoming `r5` with `add #4,r5` in place, ours in r2) is an extra argument: read the
  callee's matched source. `nv_cfg_set(c)` was `nv_video_cfg_update(c, &p->port)` (`nv_video_cfg_set.cc`, 48 to 0).
  An `add #-8,r15` with stores before a call is a fifth and sixth argument, even when the matched callee never
  reads them: give its definition the unused parameters (its code stays the same) and pass them
  (libpdiparser's `PDI_Unescape(..., encoding, charset)`).
  A callee that is itself still parked has no matched definition to check against: read its draft's parameter
  list (GRemoteCtrl_Process called AT_Process with two of its three arguments, 96 to 18 halfwords).
  Check each callee's prototype against its own draft too: values computed into `r5`/`r6` just before a call (a
  stored width, a product) are its arguments even when the callee is still parked (`gd_alloc_pics(d, w, hc)`,
  io-media-nvidia `nv_h264_decode_c_sps.cc`, 27 to 0).
- **A C++ definition that misses its `__asm__` declaration**: when the earlier `__asm__("FUN_x")` prototype has other
  parameter types than the definition, the definition is a new overload with a mangled name, the asm keeps
  `FUN_x`, and both the per-function check and the full verify still pass. Confirm the function left the generated
  asm (dev-mv2trace FUN_0804b018 was declared `(H *, int, int)` and defined `(H *, int, unsigned)`).
- **A matched sibling's body, verbatim**: for a function of a family (the `*_PhoneRegisterEvents_Call` of each
  module), copy the matched sibling's body and change only names and constants before shaping anything, no-op
  statements included: PB_PhoneRegisterEvents_Call is DD_PhoneRegisterEvents_Call's text with its dead `if
  (resp.result != 0) ret = 0;`, after a dozen rounds on a hand-written draft (75 to 0).
  Where no body is close, take the sibling's declarations: a struct or callback another matched unit already
  declares carries types found the hard way. DataAccess_Call_PhoneBookCancelCB needed
  DataAccess_SCResponse_BssServiceWriteCB's event struct (`may_alias` fields, so the callback is reloaded after
  the stores) and its `int`-returning callbacks (an `int` call result takes `r0`, which lets the `l2cCb == 0` error
  call and the callback call be crossjumped into one `jsr @r0`): 46 to 0 with three statement-order fixes.
  The same two types took _dss_io_write from 12 to 0: its parked note blamed `(plus C s)` against `(plus s C)`
  address operand order, which was only the register choice the `void` callback type left.
  A library linked in twice (two MD5s, two base64 coders) leaves a matched copy of the same code in another unit:
  PSSBSSProcess's OBEX MD5Transform, parked through four rounds of register-allocation work at 950 of 1044
  halfwords, is sml_auth.c's copy verbatim (`w = (w<<s | w>>(32-s)) + x` as one MD5STEP expression, where the draft
  wrote Plumb's `w = w<<s | w>>(32-s), w += x`). Compare a parked function's opcodes, registers and literals masked,
  against every function in the binary before shaping it.
  Search for siblings by callee sequence, not by name: `tools/callsibs.py <name> <firmware-bin> <addr>` ranks
  the binary's functions by the similarity of their `jsr`/`bsr` target lists and size, across modules.
- **`void` vs `int` return type**: a unit whose every logger call is off by the call address and argument
  registers (a dead callee-saved parameter register reused for the `jsr` address, r0 where the original has r5) may
  see the logger as `void` while its definition returns `int`: ndr's `CConfigLogger::print` as `void` in `CConfig.cc`
  turned three handlers from 43-72 off into matches. Declaring a `void` callee as returning `int` marks `r0` live/defined after the call, shifting register allocation and `-frename-registers` across the whole block (e.g. `CNvAudioNVTI::Tick` dropped from 40/192 diffs to 0 by changing `virtual int Notify(...)` to `virtual void Notify(...)`). On SH-4 an `int` callee whose result is unused gets its address loaded into `r0` early (sched2 hoists it); `void` loads it late into `r1` (obex_serverEvent, with obex_sendData a `void` wrapper around a tail call). Sweep it per callee: `nv_h264_ctx_skip_mv.cc` went from 59 to 11 with one callee `void`.
  A function whose last statement is a call that the original makes with `bsrf` and a normal epilogue, where
  ours makes a sibcall (`jmp`), is an `int` function with no `return` statement (libscp_core `sPool_Push`,
  `FUN_000376f4`).
  Sweep it on the near variants too, not only on the best draft: a shape that fixes the first block but scores
  worse can be the one a `void` callee finishes. io-media-nvidia's frame done moved nothing at 99, while its
  175 variant (first block right) went to 78 with `nv_iqueue_put` as `void`.
- **The function's own `void`**: a `mov #1,r0` in a loop-exit delay slot with no `mov #N,r0` in the epilogue is
  the loop's own constant, not a return value: Sermux_Receive is `void` (as Ghidra says), and a `return 1` kept it
  parked through 20 rounds of slot-fill shapes.
- **A parameter copied in a later block**: `mov r5,r8` in the delay slot of a `switch` range test, with the calls
  before it passing the incoming `r5` (`mov r5,r4`), is a block-local copy (`struct SIMClient *c = arg;` inside the
  `if (ev != 0)` block), not the parameter itself; the entry block's `mov r4,r9; tst r9,r9` then follows too.
  Asm uses, `self` copies and `-fno-cprop-registers` don't place the copy (SIMClient_callback, 13 to 0).
- **`long long` vs two `int`s**: on SH-4, 64-bit arguments change register/stack splitting and live ranges (e.g. `CNvAudioNVTI::a5` dropped from 25/192 diffs to 0 once its `(int, int)` pair became the real `long long` used by its sibling `Submit`).
- **A constant 0 second argument next to a field**: `mov.l @(f,r9),r5; mov #0,r6; jsr; mov r8,r4` on some calls of a
  callee and `mov.l @(f,r9),r5; mov.l @(f+4,r9),r6` on others is one `unsigned long long` parameter: the first is an
  `unsigned` field zero-extended (`op(p.m_8)` with `void op(unsigned long long)`), the second a 64-bit field. An
  `(int, int)` prototype with a literal `0`, or a two-`int` struct by value, gives the same registers but another
  insn order around the `bf.s` and the callee-address load on some calls (MMI3GApplication
  `audio/saWriteWide.cc`, parked as a "hoisted `mov #0,r6`"). A reader whose low word alone is stored while the
  result sits in a register pair across the next call (`mov r0,r8` with r9 saved and unused) returns `unsigned long
  long` into a 64-bit local (`audio/saRead.cc`).
- **A `switch` index in an argument register**: a casesi index loaded into r5/r6/r7 where ours takes r2 (`mov.l
  @(4,r8),r6; cmp/hi r1,r6; ... add r6,r6`), with nothing else different, is the `switch` value passed to a call in
  the `default` arm: the range test jumps there with the register already set, so the arm has no load of its own.
  Read the arm's format string: `trace.error(fmt, m_state)` with a `"%d"` in `fmt` (MMI3GApplication `executeCall`,
  parked through pins, flags and condition shapes as a register-allocation tie).
- **A pointer loaded into an argument register with no call next to it**: `mov.l @(4,r14),r6; mov.l @(4,r6),r0`
  ahead of a compare chain, where ours loads into r1, is the value cse shares with a later call's argument: the
  arms that pass it have no `mov` of their own, so an empty callee's unused parameter leaves no other trace. Give
  the sibling virtuals the parameter list of the one whose argument is visible (MMI3GApplication
  `executeSACReading`: `ctrlRegister(msg, gcf)`, parked as a spilled-pseudo shape). A hard-register local
  (`register T *g __asm__("r6")`) confirms the register is all that differs before looking for the copy.
- **A call result in its own variable**: a pointer that dies in the load of a function-level `int ret` inherits
  `ret`'s hard-register preferences (global's `expand_preferences`), and `ret = f()` elsewhere gives it r0. The
  pointer then takes r0 and a value that needs r0 for `cmp/eq #imm` is copied (`mov r1,r0`). Where the original
  has no copy, the call result is another variable (`int read = f(); if (read != 1)`): read the `;; N preferences:`
  lines of the `.greg` dump.
- **Which of two equal registers cse stores**: after `if (a == b)`, cse's `make_regs_eqv` makes `b` the canonical
  register only if its last use (by position in the function) is later than `a`'s. A store that uses the tested
  value where ours uses the constant's variable means the variable has no later use in the source: write the later
  tests and stores with the literal (MMI3GApplication `processEvent`: `m_state = state` kept once the reset arm
  compared with `2`, not `opening`).
- **Check that a parked function is still parked**: before working on a list from the notes, look for its asm file
  in the build's tree (`out/build/<name>/asm`) or grep its label in `src/`. A later generator round may have matched
  it, and a second definition only fails at the final link.
- **Stack parameters**: take their types from a caller's prototype (a matched caller or another draft's) before
  sweeping store orders. Feed's four `int` stack arguments were `(long long off, void *cur, int seq)` in the
  process draft's call; with them, a `void` return and its stores in Ghidra's order it matched, where 5040 orders of
  the `int` form stopped at 13 (io-media-nvidia `nv_ps_stream_feed.cc`).
- **Argument order of a pointer call**: when a register-allocation diff ends at an indirect call, map each argument register and stack slot back to its value before trusting the draft's prototype: a forwarding call with its arguments permuted gives the same flow and only different registers (`nvma_vmix_render.cc`).
- **Parameter order of a mixed int/float callee**: float and int arguments take `fr5`/`r5` independently of their
  position, but the order of the argument loads follows the prototype. A call whose delay slot holds `mov.l @(n,rO),r5`
  with `fmov fr12,fr5` or the constant load ahead of it, where ours leaves the `fr5` move in the slot, is a callee
  declared `(float *p, float v, int n)`, not `(p, n, v)`: the caller's own prototype may order the parameters
  differently from the callee's definition (libsse `fill_one`/`fill_float`: six reset functions went from a
  delay-slot swap to identical).
- **Clamp through a pointer**: `v < lo ? lo : v > hi ? hi : v` stored through `short *p = &o->f;` set in the
  `if` arm gives `mov.w ...,r7; add r4,r7` ahead and one store at the end with `r1` holding the choice; the two-`if`
  form stores `v` through `@(r0,r4)` (libsse `adapt_params.c`).
- **Constants loaded before the first field read** (`mov #18,r2; mov.w ...,r3` ahead of everything, stores of them
  later): the source declares `int a = 18; int b = 5000;` at the top of the arm and stores `a`/`b`; a chained
  `x = y = 18` or literals load them next to the stores (libsse `export_levels.c`).
- **Signed vs unsigned**: `cmp/hi` vs `cmp/gt` in a `switch` (`switch (d->flags & 7u)`) or loop bound, `shlr` vs `shar`, `extu` vs `exts`.
  A three-case `switch` on an unsigned index (`cmp/eq #1; bt; cmp/hs #1; bf; cmp/eq #2`, case 0 reached by `bf` with no test) is `unsigned int kind`; a signed one gives `cmp/gt #1; tst` (vguAppend).
  The same `cmp/eq #1; bt; cmp/gt r1(=1); bf; cmp/eq #2` with no test for 0 at all comes from a `case 0:` that stores
  what the default already holds (`case 1: m = 2; case 2: m = 1; case 0: m = 0;`); without it GCC tests 1 and 2 only
  (MMI3GApplication `0x0885b784`).
  A division or `%` call looks the same either way: resolve the `jsr` target's import name. The patched 3.4.4
  `__sdivsi3_i4` clobbers r0-r3, `__udivsi3_i4` r0/r1/r4/r5, so a value the original keeps in r2/r3 across the call
  (ours moves it to r7 or a callee-saved register, which looks like a register swap) means an `unsigned` operand
  (DeviceData_InsertExtendedData: `unsigned int notifyStep`).
- **`cmp/eq` operand order**: fold's `tree_swap_operands_p` strips casts and moves a bare variable to the second
  operand, so `(unsigned short)h == g.f` and `g.f == (unsigned short)h` both compare `(g.f, h)`. The original's
  `(h, g.f)` order is a variable on the right: `unsigned short b = g.f; if ((unsigned short)h == b)` (bt_coreRxTask).
  Two variables of different types (`size_t n`, `long size`) keep the cast one first whatever the source order;
  with one type the source order sets it: `int n; ... if (n != size)` gave `cmp/eq rSize,rN` (vdev-flexgps ldc).
- **Each test against the decompile**: a draft condition that GCC cse's into the same compare can still steer
  block layout. A guard written as `cur <= 0` where Ghidra shows `a != cur` (the earlier `a == cur && b == on`
  return makes them equal) was 211 of 368; Ghidra's test and arm order was 125 (`nv_nav_spu.cc`). An early-out
  that Ghidra shows inside one arm (`if (r) { clamp; if (empty) return 1; }`) placed after the join instead
  changes the layout and size (`nvma_bsurf_upload.cc`, 241 to 200).
- **`static` linkage or `__attribute__((pure))` for same-TU helpers**: GCC 3.3/3.4's `mark_constant_function()` automatically infers `pure`/`const` on already-defined functions in the same TU. Without `static` (or `__attribute__((pure))` on an external declaration in a split file), `calls.c` assumes a nested call can clobber addressable stack locals (`&x, &y`) and hoists them into callee-saved registers before the call (e.g. making `HWGDrawable_getFadeWidth` `static` eliminated an extra `r13` save and matched `HWGDrawable_drawShadow` byte for byte), and `sched2` adds an anti-dependence from an earlier vptr load to the call, hoisting the vptr load out of the call's delay slot (`CSGTextToSpeechDevice::Resp_prompt_*` calling same-TU `mapResult` 0x8486f7c).
- **Callee return type `int` vs `void` steering `r0` and `bt.s`**: on SH-4 GCC 3.4 `-Os`, declaring a callee as returning `int` instead of `void` causes GCC to load the function pointer into `r0` (`mov.l ...,r0; jsr @r0`, `CSGTelDevPhone` ctor's 9 register calls) and puts that `r0` load first at a join target, blocking `reorg` from hoisting `mov #1,r1` into a preceding `bt`'s delay slot (`CBthsPhoneBook::onProfileInfoUpdate` / `onActiveProfileUpdate`).
- **Array-index `while` loop vs pointer walk**: `int i = 0; while (tab[i].in != val && ...) i++;` lets GCC 3.4 `-Os` strength-reduce `&tab[i]` into `r0` with `bra enter; mov r9,r0` and hoist sentinel constants cleanly, whereas `const Entry *p = tab; while (...) p++;` peels the first iteration (`CBthsConverter::fromBthsConverter` 0x08835f9c).
- **`unsigned long long` argument zero-extension across a following argument call**: when a function passes an `unsigned int a` to an `unsigned long long` parameter followed by a call argument (`f(p, a, g(...))`), GCC zero-extends `a` into `(rA, rB=0)` before calling `g`, leaving `mov #0, rB` in a callee-saved register across `g` (`CBthsPhoneBook::onAddressBookWindow` 0x088376dc). Similarly, a `long long` first member in a struct interleaves the first two word loads (`mov.l @r5,r1; mov.l @(4,r5),r2`) in a copy constructor (`0x08837ef0`).
- **Key method on classes with external vtables (`_ZTV...` in `asmtree-syms`)**: in a `split` `.cc` file, if a polymorphic class has no out-of-line virtual declared on itself (or defines its first declared virtual in the TU, such as `~T()`), GCC 3.4 emits `.gnu.linkonce.r.d_xxxxxxxx`, which fails `cplace.py` at full link. Declare an out-of-line virtual override (e.g. `virtual void v0();` before `~T()`) on the class without defining it in the TU so no vtable comdat is emitted.
- **Pad virtuals before the destructor**: when a secondary base needs N slots before its destructor to place the
  `_ZThn` thunk offset, declare the pads (undefined) before `virtual ~T()`; the first declared virtual is then an
  undefined pad, so it stays the key method and no vtable is emitted (MMI3GApplication `hb/clientBaseTwins.cc`).
- **Lock/unlock pairs around one call**: `lock(m); f(...); unlock(m);` written as plain calls keeps `m` in a different
  callee-saved register than the original; a guard object `struct G { void *m; G(void *p) : m(p) { lock(p); } ~G() {
  unlock(m); } };` with `G g(self + off);` gives the original's copy and epilogue (MMI3GApplication
  `famhi/mutexGuarded.cc`, 27 functions).
- **vptr load after an argument call**: in `y->f(*get(&t), s)` GCC loads `y`'s vptr before calling `get`; when the
  original loads it after, the argument was a named local (`unsigned char v = *get(&t); y->f(v, s);`). A vcall through
  `r0` returns a value, through `r1` returns `void` (MMI3GApplication `famhi/famhi_zl.cc`).
- **A pointer copied into a fresh slot for each `T *const &` call while it stays in a register**: the argument is a
  derived-class pointer converted to the parameter's base type, which makes a temporary even at offset 0. Each call
  gets its own slot, so the frame grows by one word per call (`CTunerDomain *t = get(); map.insert(2, t);` for
  `insert(const int &, CDomain *const &)`, MMI3GApplication `CDomainHandler_constructDomains.cc`).
- **Temporary passed by `const S&`**: a call taking the address of a stack temporary whose other arguments are
  loaded first is `const S&` with the arguments computed into named locals before the temporary is built; building
  the temporary first moves its stores ahead of the argument loads.
- **Multiple inheritance bases vs flat member structs in ctors/dtors**: writing secondary vtable bases as real base classes with matching virtual slot counts lets GCC emit the exact multi-vptr stores, register allocation, and `mov r15,r14` delay-slot placement (`0x084a6fe4`, `0x08988080`, `0x0898cd2c`, `0x0897e3ec`, `0x089767cc`).
- **`if (*p != 0) cnt++;` vs `cnt += (*p != 0);` and `switch` on `unsigned long long`**: on SH-4 GCC 3.4 `-Os`, `if (*p != 0) cnt++;` emits `tst; subc; add #1; add` (`0x0897e8a8`), while `cnt += (*p != 0)` emits `mov #-1; negc`. A `switch` on `unsigned long long` checks both cases before entering either body (`0x089875c8`), whereas `if / else if` emits the first body inline.
- **Inline member getters (`m_list.size()`) exposing `(plus this off)` to GCSE**: reading `m_list.m_count` directly produces `(mem (plus this off))`, whereas calling an inline `m_list.size() const { return m_count; }` evaluates `this_list = this + off` first, exposing `(plus this off)` to `hoist_code()` and avoiding `sh_legitimize_address` `(this + 124) + delta` folding (`0x08987f3c`, `0x0898cf60`).
- **Pre-loop `int i;` declaration across sibling loops and pre-call argument temps**: declaring `int i;` once before two consecutive `for (i = 0; ...)` loops keeps `i` in one callee-saved register instead of allocating/spilling a second counter (`0x0898cf60`), and evaluating `Item *it = list.at(i);` before `f(m_member, it, ...)` avoids holding `m_member` in a callee-saved register across `at(i)`.
- **Short-circuit `if (a) goto L; if (b) { L: ... }` vs `if (a || b)`**: GCC 3.4 `-Os` folds `a || b` / `a || b || c` into `movt`/`or` when operands are already in registers or stack slots; explicit `if (a) goto L; if (b) { L: ... }` reproduces short-circuit branch ladders (`0x0897c920`, `0x089897b0`, `0x08988a18`).
- **Recheck a rewritten draft, not only the first one**: compile every parked draft with `-Wall -W` and rerun the
  callee-prototype comparison after each rewrite. sppcrd_write's free-slot loop tested an uninitialised `j` for
  four rounds (83 to 53 once it was `i`), and SMS_GcfMsgMgr_Call_DownloadCB called ObjectAccessCore_Device_Delete
  with one argument where its six matched callers pass `(db, id)` (the original loads the id into `r5`).
- **Trace each field's base register to its variable**: a block whose field offsets match the draft's struct can
  still read another object. obsrv_event's type 3 block added its offsets to the incoming `r4` (the event, still
  live from the dispatch) where the draft read the same offsets from the server `p` (109 to 67 aligned lines).
  A store to a union member (alias set 0) after that forces a reload of an address-taken pointer local that the
  original keeps in a register; a view pointer to the stored fields (`struct obsrv_res *r = (void *)&p->code`)
  gave the original's base register (67 to 60).
- **A local reloaded after a store through a pointer**: a store through a struct pointer never aliases an
  address-taken scalar local (`fixed_scalar_and_varying_struct_p`), a store through a plain `int *` may. An
  original that reloads the local between two such stores writes them through `int *` parameters of an inline
  helper (`sSMS_ReadTEStorages(m, &p->usedSize, &p->totalSize)` with `*pTotal = count; *pUsed = count;`,
  SMS_GcfMsgMgr_Call_GetPropertiesCB 13 to 9).
- **A call result that never reaches `ret`'s register**: when the original tests a call's result twice (`== 1`,
  `== 7`) without copying it into the register that holds `ret`, the result is a separate local and `ret` changes
  only in one arm (`r = sSMS_Insert(...); if (r != 1) { state = 5; if (r == 7) { ret = 1; state = 0; } }`).
- **One more jump-table entry than cases**: a `braf` table that covers `case 5` separately from the range check's
  default target means `case 5:` and `default:` are two labels with their own bodies, even when both only do
  `state = 0;` (crossjumping then merges each into a different neighbour).
- **A field reached through an inline member's `this`**: a store at `@(8,rN)` with `rN = msg+56` where GCC would
  write `add #64` and `@rN`, or a load `add #108,r1; mov.l @r1,r1` that ours folds into an earlier `this+64` base,
  is a field of a sub-object set or read through an inline function or a `const T &` (`m->m_data.setK(m_vK)` with
  `setK(const T &v) { m_fK = v; }`): the sub-object address stays a pseudo of its own (MMI3GApplication stub
  notification handlers, 18 more matched).
  The same on a sub-object at `this + 20`: `mov r8,r9; add #20,r9` once ahead of a branch and `mov r9,r1; add
  #108,r1; mov.l @r1,r0` in each arm is `proxy()->mode()` written per use, with `proxy()` an inline returning
  `this + 20` and `const int &mode()` on the sub-object: `-Os` hoists only the `this + 20` the arms share, and
  `+128` does not fit one `add`. A pinned `px` local gets `px + 108` hoisted too
  (`CGBluetoothDevCtrl::requestEnableBluetooth`, 58 to 0).
- **An out-of-line `operator=` through `r0` or another register**: `jsr @r0` with the address loaded early is a
  callee that returns a value (`T &operator=`), `jsr @r3`/`@r1` a `void` one. Two fields whose copies share one
  callee need one type: two types with the same `__asm__` label lose the CSE of the function address.
- **A register kept live into a varargs call for no visible use**: a value the original computes into an argument
  register (or keeps a separate copy of, so an increment needs `mov rA,rB; add #1,rB`) and then never reads is an
  argument the format string asks for: `debugErr("... %u/%i/%ld\n", len, 16, errors)` with the error counter as
  the third (ndr `processTEMPERATURE`, 80 to 0).
- **A byte store with a fresh zero through its own `this + N` register**: where the other fields of the record
  are stored `r0`-relative with the zero the function already holds, the odd field is stored from a `char` local
  (`unsigned char valid = 0; rec.valid = valid;`): the QImode constant gets its own register and the address its
  own pseudo. Its position matters (after the `ts` local, or right after the `memcpy`); 24 store orders of the
  constant form never move it (ndr `CProcessCh5_hfs` setters, three functions to 0).
- **`switch` case order in a compare chain**: a two-case `switch` on non-dense ids is a compare chain whose arms
  are laid out in source order, and the order also picks the delay-slot fill of the first test: the `if`
  chain and the other case order were 18-28 halfwords off (ndr `CProcessCh5_hfs::notify`).
  The same holds behind a range dispatch (`cmp/eq #8; cmp/ge; add #-11; cmp/hi #1`): the arm that falls through
  from the dispatch is the first case in the source (dev-irc `E0804814c`: `case 11: case 12:` before `case 8:`).
- **Two fields loaded into `r1`/`r2` before either store** in a member-by-member `operator=` that copies every other
  field load-store: those 8 bytes are one struct (`{ unsigned int; unsigned char; unsigned char; }`) copied as a
  DImode pair. An `int` plus a 4-byte struct schedules a fresh `this + N` into `r2` there instead (dev-irc
  `E0804896c`, 9 to 0).
- **A 0/1 or 1/2 byte argument without `extu.b`**: `write((unsigned char)(m ? 1 : 2))` keeps the zero-extension;
  `unsigned char t; if (m) t = 1; else t = 2; write(t);` passes `movt; add #1` (`subc; add #1` for 1/0) as is. A
  read into a flag `int` that stores `r0` on one arm (`cmp/eq #1; bf.s; mov #0,r1; bra; mov.l r0,@(N)`) is `if (t ==
  1) m = 1; else m = 0;`; `m = t == 1` is a `movt` (dev-irc entry streams).
- **`and #N; tst; negc rM,rN` for a flag where ours shifts**: `(v & 0x10) != 0` written in place is folded at parse
  time into `(v >> 4) & 1` (`shlr2; shlr2; and`). The original's `tst`/`negc` (`movnegt`) form comes from the same
  test inside an inline function: inlined trees are not folded again, so the `!= 0` reaches expand as a compare
  (ndr `CProcessCh5::processRainSens`, 7 to 0). If/else, `?:`, `bool` locals and other types all fold.
- **Block copies through helpers**: a call to `memcpy` with a constant length after a store, or to
  `__movstrSI12_i4`, is a plain assignment of a POD struct (`char m[n]` for `memcpy`, 12 word-aligned bytes for
  the `movstr` helper); give the helper's address an `asmtree-syms` entry so the check resolves it.
- **A cse flag that fixes the head of a function names a block shape**: when `-fno-cse-skip-blocks` alone gives
  the original's addressing (fields `r0`-indexed where ours shares a `this + K` base pseudo across a later
  store), a one-armed `if` that cse's skip-blocks path jumps over is an `if`/`else` in the source: `d = a - b; if (a
  <= b) d += 0x10000;` was `if (a > b) d = a - b; else d = a - b + 0x10000;` (ndr `process3DAcceleration`, 381 to
  156).
- **Rounding written as `if (v >= 0) r = (int)(v + 0.5); else r = -(int)(-v + 0.5);`** gives the original's
  `fcmp/gt` with the positive arm inline; `if (v < 0)` first puts the negative arm inline, and one store after a
  `?:` or a join is 300 halfwords worse (ndr `process3DAcceleration`).
- **`cmp/eq; movt; cmp/eq; movt; or; tst` without `extu.b` in C++**: `(int)(u == a) | (int)(u == b)` still folds
  back to a `bool` or and adds `extu.b`; compute each compare into its own `int` local first (`int p = u == a; int
  n = u == b; if (p | n)`). The constant register of an earlier `(u & e) == e` test reused by that later block's
  `u == e` (ours reloads the pool word) is the constant held in a local (`unsigned long e = 0x7f800000;`)
  (ndr `GyroKalman::CalibGps`).
- **An argument left in its incoming register where ours loads the constant it was compared with** (`cmp/eq #-1`
  on the parameter, then a call with no `mov #-1,r5`): pin the parameter at the top and test the pinned copy,
  `register int f __asm__ ("r5") = fd; if (f == -1) fd = open(f, flags);`. Pinned inside the branch cse has already
  replaced it by the constant; an empty `asm` on it keeps the register but moves the test behind the prologue
  (ndr `CInGps::reopen`).
- **A call address in a free low register where ours renames it into a callee-saved one**: call through
  `register void (*m)(T *, float, float, int) __asm__ ("r6") = fn; m(this, a, b, 1);` with `fn` the member
  function's own symbol declared as a free function; an empty `asm` on `m` moves the load behind the arguments.
  The same function took `@(r0 = k, r5 = 0x1d8)` from `({ register int o __asm__ ("r5") = 0x1d8; *(int *)((char *)k
  + o); })` and its shared `= 0`/`= 1` stores from pinned locals with an empty `asm` (ndr `GyroKalman::UpdateBias`).
- **`bt` to one case, `bra` to another, the default inline**: `cmp/eq #4; bt; cmp/eq #5; bf; bra` with the default
  body falling through is a `switch` with `case 4`, `case 5` and `default`; the `if`/`else if` chain puts the
  default last and swaps the registers of the shared operands (ndr `GyroKalman::Correct`).
- **Loop counters swapped between consecutive loops** (`r0` against `r6` for the same counter, the structure
  equal): each loop declared its own counter, `for (int j = 0; ...)` per loop instead of one `int j, l;` shared
  by all (ndr `CKalman::Measure`, 34 to 0); a later loop over another array may want a fresh name too.
- **`negc`/`negc`/`tst rA,rB` for two flags** where ours has `and`, `extu.b`, `tst`: the C++ `&&` or `&` of two
  `bool`s is truncated to a byte; `if (((a != b) & (c != 0)) != 0)` keeps it in `int` (ndr `CISGyroBiasKalman`).
  The `||` form (`cmp/eq; movt; cmp/eq; movt; or; tst` with no `extu.b`) came from an inline helper returning
  `int` (`static inline int anyOne(int a, int b) { return a == 1 || b == 1; }`), spelled inline it is a `bool`
  (MMI3GApplication `CAudioManagementPresCtrl` responses).
  In C, `if (ret == 0 || ret == 3) { body }` gives `movt`/`or`; the original's `negc`/`negc`/`tst; bf` over the
  body is `if ((ret != 0) & (ret != 3)) {} else { body }` (`&&`, `!(a && b)` and `== 0 | == 3` all give `movt`/`or`;
  SSSProcess AudioMatrix_Remove*Channel).
  A loop whose back edge computes `negc`/`movt`/`tst r2,r1` and `bra`s to the entry's plain `tst; bt end` is
  `if (s != NULL) do { ... } while ((s = head) != NULL & ret == 0);`; the `&&` form branches twice
  (libscp_core `ConfigMgr_FreeKey`).
- **A parameter copied to a stack slot inside a block while the outer function keeps it in a register** (`mov.l
  r4,@(4,r14)` mid-function, reloaded as an argument in a loop there): a `static` helper inlined at that point, its
  parameters fresh pseudos (SSSProcess AudioMatrix_RemoveOutputChannel, the input-link loop).
- **A step result tested in `r0` through a shared `tst r0,r0`** (`bf.s <tst>; mov #1,r0`, the next failure threaded
  past that test straight to the error block) while the caller's own `ret` and arguments sit in callee-saved registers
  that ours swaps: the steps are a `static __inline__` helper with its own `ret`, called as `else if (helper(s) != 0)`.
  Written out in the caller the step result becomes one more callee-saved local (libscp_core `IS*_Init`, 23 diff
  blocks to 0, and four siblings from the same text).
- **An inlined helper's argument kept in the caller's own register from the prologue** (`mov r7,r13` among the
  saves) while the other arguments get copies inside the call's block: that parameter is `const` in both the helper
  and the caller (`void *const cb`). GCC 3.4's tree inliner substitutes a read-only argument variable for a read-only
  parameter instead of making a copy, which also changes which value the allocator spills (libscp_core
  `CDispatcher_AddCallMsgNotification`, 57 halfwords to 0).
- **`mov.b @rA; cmp/eq; extu.b; mov.w 0xff; cmp/eq` for a byte key with a `0xff` wildcard** where ours folds the
  wildcard test into `cmp/eq #-1` and reloads the key: an inline helper over references,
  `static inline int match(const unsigned char &x, const unsigned char &w) { return x == w || w == 0xff; }`
  (MMI3GApplication 0x842a3a0); by-value, `char` or `int` parameters fold or reorder it.
- **A search loop that leaves on `i < n` and then on a found flag with two branches** (`add #1; cmp/ge; bt.s; tst;
  bt`) where ours folds `i < n && !done` into `movt`/`and`/`extu.b`: `while (i < n) { ...; i++; if (i >= n) break;
  if (done) break; }` (0x8436a20). With the flag first, `!done && i < n` keeps branches in that order (0x8434394).
- **A branchy `a && b && c` test where ours folds `a && b` into `negc`/`movt`/`tst`** (and so hoists a `mov #-1`
  into a register for the whole loop): fold merges two leading comparisons of plain locals into one bitwise test.
  `a && (b && c)` keeps `a` as its own branch when `c` reads a global (pci-sh7785 `find_host_bridge`, 167 to 0
  with a positive `if (x == k || any) { body }` around the rest of the loop body instead of `continue`).
- **A call's `const int &` temporary stored before its other arguments are loaded**, where the original loads the
  other arguments (fields through a pointer member) first: those arguments came through inline accessors
  (`dev->hi()` for `dev->m_hi`); an inline call in an argument is evaluated before the temporary is made.
- **A `const int &` argument stored from a register into a fresh slot** where ours passes the address of an `int`
  local: the original passed an rvalue, an `unsigned` local converted at the call (`unsigned on = (s == 2) | (s == 8);
  if (on || s == 5) ... else sink->setReason(on);` keeps `on` in a register; MMI3GApplication `COnOffDevCtrl::processKey`).
- **A field loaded before the store of another in a run of plain assignments** (`m_lo = d->lo; g_hi = d->hi;` with
  `d->hi` loaded ahead of the `m_lo` store): the two values are an inline call's arguments, evaluated before its body
  stores (`setHardware(d->lo, d->hi)` with `{ m_lo = lo; g_hi = hi; }`; MMI3GApplication `COnOffDevCtrl::processEvent`).
- **A converted value stored and read back** (`float` of the chosen bound stored to a member, then the member
  reloaded for the products): each arm assigned the member directly, `if (t < lo) mT = lo; else ... mT2 = mT * mT;`,
  not a `float t` local.
- **Polynomial terms with their `int`-to-`float` conversions placed among the loads**: write the members in the
  expression (`mC1 * mTmin`), not `float tmin = mTmin;` locals that convert everything up front.
- **Byte flag tests as `extu.b; shlr2; shlr; xor #1; and #1`** with `mov.b`/`or #13`/`mov.b` for the sets: an
  `unsigned char` member and explicit shifts, `if (!((f >> 3) & 1))` and `f |= 13`. `unsigned char` bitfields give
  `mov.l` accesses under SH's `SLOW_BYTE_ACCESS` (ndr `GyroKalman`).
- **A 32-bit bit test as `shlr8; shlr2; xor #1; and #1; tst`**: an `int` local, `int fto = !(x & 0x400); if (fto)`;
  `if (!((x >> 10) & 1))` and `== 0` forms give `and #1; tst` and branch the other way (pci-sh7785 `check_pcicr`).
- **A comparison materialised with `negc` and tested again with `tst`** where ours branches on the load: the test
  came from an inline member returning `int` (`int UseGps() { return mGpsMode != 0; }`).
- **Loads of several members ahead of an unrelated constant store** (the products stored after it): the source read
  them into locals first; with `-fno-strict-aliasing` a float store keeps later float loads behind it.
- **A last call that the original does not tail-call** (`jsr` and the epilogue where ours ends in `jmp`, in a unit
  whose other functions do tail-call): its result went into a dead local the sibcall pass still sees, `int ok = 1;
  ok &= b->Add(...);` (`int ok = b->Add(...)` alone is dropped first and still tail-calls). ndr `CWheelPolarity::Save`.
- **A global object loaded ahead of the arguments and copied to `r4`** (`mov.l @rG,r2` first, `mov r2,r4` at the
  call) where ours loads it straight into `r4` in the delay slot: the object came through an inline accessor or a
  pointer local (`senTrace(senTracer(), ...)`), whose result is a pseudo of its own (ndr NavLibs DR traces).
- **An `extu.w` of a call result before a compare** that a `unsigned short` callee would not need: the callee
  returns `int` and the caller casts, `(unsigned short)b->GetId() == 0x190` (ndr `CIFFDataBlock` users).
- **Two callee-saved registers swapped between an error arm and a later block**: regrename takes the least
  recently used register, in pre-reorder block order, so the order of the arms in the source decides it even
  when bb-reorder lays them out the same. `if (x < 8 || x > 16) { ok = 0; err(); } else if (s == 0) s = 1 << x;`
  was `if (x >= 8 && x <= 16) { if (s == 0) s = 1 << x; } else { ok = 0; err(); }` (36 to 0).
- **`this` one callee-saved register off, with the block's pointer temporaries in the registers below it**:
  local-alloc gives block-local pseudos their registers before global allocation sees `this`. A trace call
  behind `if (trace == 0) f(args); else f(args);` with identical arms splits the block until crossjumping
  merges the arms after register allocation, so a pointer used on both sides of it becomes global; no branch is
  left in the output (ndr `CProcessCh5::process3DAcceleration`, 155 to 0).
- **One store block reached from two arms, with `mov #0,rN` where ours stores the tested register**: cse replaces
  the constant with the register it knows is zero, so the two stores no longer crossjump. A shared assignment
  through a pointer local keeps the address and the value apart: `int *cnt = &g; if (*cnt > 2) { if (fix) goto
  done; k = 0; } else { if (!fix) goto done; k = *cnt + 1; fix = 0; } *cnt = k; done:` (ndr `CProcessGPS::reconstruct`).
- **A block-scoped struct at a frame offset above a freed one**: block-scoped addressable locals get temp slots
  that are freed at the block end, and under `-fno-strict-aliasing` adjacent freed slots are combined, so a later
  block's struct lands at the lowest free offset. One at a higher offset sat beside a slot that was still live (a
  function-scope local) or shared a variable with the earlier block.
  Two `if`/`else` arms each with their own `int m[24]` after a smaller freed block: the arm expanded first gets a
  new slot above it, the second the combined one at the bottom, so the arm order in the source picks which arm
  gets which offset (io-media-nvidia `park/nvma_heap_alloc_pitched.cc`: `if (id == 1)` first).
- **Byte members compared as one masked word**: `mov.l @(8,r4); and 0xffff` on both sides of an `operator==` is
  two adjacent `unsigned m : 8;` bitfields (fold merges their compares; three give `0xffffff`). The same
  bitfields copy byte by byte where `char` members of a three-byte tail fold into a `dt` copy loop
  (MMI3GApplication `usb/usbDeviceRecord.cc`).
- **An 8-byte argument above two `int` temporaries in the frame**: an aggregate local or temporary always gets the
  lowest slot, whatever the declaration order; scalars whose address is taken get theirs later, in argument
  evaluation order. When the two words of a `const &` argument sit above the scalar temporaries (`{36, 0}` at
  `@(12)`/`@(16)` above `0` and `3`), the argument is a `long long` temporary: `o->req(3, 36LL, &m, 0)`
  (MMI3GApplication `eng/levelRequest.cc`).
- **A `short` parameter stored to `@r15` at entry and reloaded with `mov.w`/`extu.w` at each use**: its address
  is taken by an inline that takes a reference, `template <class T> void nv_align(T &v, unsigned m) { v = (v + m) &
  ~m; }`; both masks are computed into locals before the first call when the original loads both fields before
  the first store (io-media-nvidia `park/nvma_heap_alloc_pitched.cc`).
- **A table base in a register with `add #16`/`add #17` for an entry's fields** (`mov.l tab,r3; mov r3,r7; add
  #16,r7`, then `mov r3,r6; add #17,r6` in each arm) where ours loads `tab+16` as one constant: the index is a
  variable (`int heap = 2; e = &tab[heap];`) and the unit has `-fno-gcse`; gcse's constant propagation folds the
  `reg + 16` back into one constant.
- **A value read before a call that may write memory** (`mov.l @r13,r12` ahead of a `memset` whose message gets it
  later) is read into a local before the call in the source: `int hv = *h; memset(m, 0, sizeof m); ... m[13] = hv;`
  (io-media-nvidia `nvma_rm_pool_alloc.cc`, 84 to 50).
- **A `switch` whose call cases share `jsr @r0; tst r0,r0; mov r0,r7; bf out`**: each case writes `ret = f(); if
  (!ret) err = 3;` and `break`s to a plain `return ret;`, and crossjumping merges the copies. One shared `if (!ret)`
  after the `switch` tests the copy (`mov r0,r7; tst r7,r7`) and makes the flag-setting cases jump back to it
  (io-media-nvidia `nvma_layer_ctl.cc`, with each bit test `__builtin_expect(..., 0)` for the out-of-line call).
- **A virtual call's vptr loaded before a temporary's constructor** (`mov.l @r0,r8` right after the object's
  getter, the constructor call next, then `add #64,r8` and the slot load): the temporary's address is written in
  the argument list, `e.setElement(&CValue(t[i]), i)` (GCC 3.4 only warns "taking address of temporary"). A
  `CValue v(t[i]);` statement constructs first, and an inline `ref(CValue(...))` helper leaves a `STMT_EXPR` in
  the argument, which `expand_call` precomputes (language-specific tree codes) before the function address. The
  vptr held across the constructor is the extra register that spilled `this` (ndr `processTEMPERATURE`).
- **Float arithmetic in one register** (`float fpul,fr3; fdiv fr13,fr3; fsub fr5,fr3; fmul fr12,fr3`) where ours
  adds `fmov` copies between new registers: the source updates one variable in place, `float f = v; f /=
  1000000.0f; f -= (int)f; f *= 60.0f;`. Under `-fno-regmove` the temporaries of `f = (f - x) * k` are not tied
  to `f`. An `exts.b` right after each `ftrc` with `float fpul` reusing the same `fpul` is `signed char d =
  (signed char)(int)f;` followed by `f -= (int)f;` (cse shares the conversion).
- **A value built from several fields before an unrelated call** (loads, shifts and `or`s ahead of `member()`,
  the result kept in a callee-saved register for the constructor after it): the source computed it into a local
  first, `unsigned date = a << 16 | ...; member(id)->update(CValue(date), -1);`.
- **`tst rN,rN; subc rN,rN; add #1,rN` for a flag** where ours has `mov #-1; negc`: `sh_expand_t_scc` on a
  condition already in T, which if-conversion produces from `int f; if (x != 0) f = 1; else f = 0;` (an `int`
  local, not the stored `short`); `x != 0`, `!!x`, `?:` and inline helpers all give `negc` (ndr `SaveData`).
- **`mov.l @(0,rN)` where the firmware has `mov.l @rN`**: `rN` holds `&this->member` (CSE'd from passing its
  address) and the read was `this->member`; reading it through an inline getter on a member struct (`limit.get()`)
  gives `@rN`. A pointer or reference local moves the allocation instead (MMI3GApplication `0x0887aebc`).
- **A constant stored to a fresh frame slot right before each call, its address passed**: a `const int &` parameter
  bound to a literal (`vt(obj, a, b, 0)`); each call gets its own slot. A local `int r = 0;` passed as `&r` stores
  it earlier, ahead of the argument loads (MMI3GApplication `0x088412dc`).
  The slot is written after the `vt` load only when the call names the slot directly (`sink->vtRef[24](sink, 0)`
  through a union member typed for `const int &`); an inline `send(const int &v)` helper binds it before (`0x08846c8c`).
- **`xor #1; and #1; tst; bf` on a shifted bit**: `!isClear(i)` through an inline `bool isClear() { return !((d[i >> 3]
  >> (i & 7)) & 1); }`; testing the bit in place gives `and #1; tst; bt`. The bound before it, `cmp/hi rIdx,rLim; bf`,
  is `lim > idx` (`idx < lim` gives `cmp/hs; bt`) (MMI3GApplication car bit dispatchers, `0x088632e8`).
- **A compare constant one register above the value it is compared with** (`cmp/hi r3,r2` with the constant in
  r3, ours in r2): the constant was a local set before the expression, `unsigned int lim = 1000; if ((unsigned
  short)(a - b) > lim)`; its longer life lowers its local-alloc priority (ndr `GyroKalman::TempUpdate`).
- **A threshold from a sub-object computed ahead of the operands it is compared with** (the member address and
  its field read first): an inline accessor on the sub-object stored in a local, `int lim = mCalib.Interval();
  if (a - b > lim)`, with `unsigned short q = mQuality; return q * 1000 + 1000;` for `extu.w` plus `mulu.w`.
- **Two field loads in the opposite order to their address registers**: one operand through a pointer local
  declared first and the other read into a local, `float *w = &mWScale; float v = c->mVar2; fabsf(*w - v)`.
- **A second test of the same field not threaded into the first** (the original re-tests after the `||` arm's
  store, ours jumps past it): the second test went through an inline function (`int GpsOnly() { return
  p->mMode == 1; }`); `-fno-thread-jumps` shows whether threading is the difference.
- **`cmp/eq` with a `short` member on the other side**: `int b = x > 2; if (m14 != b)` keeps the converted member
  first whatever the order; `int m = m14; if (b != m)` makes both plain `int` variables, and the source order
  then sets the operands (ndr `CSensorPhalanx::GpsTick`).
- **Two stores of one value in the other order**: `a = b = v` stores `b` first; swap the chain
  (`mMilage2 = mMilage = n * 1000`).
- **`bt.s epilogue; mov #0,r0` on the first test of a function that returns a member**: an early `if (m == 0) return
  0;`; `if (m != 0) { ... } return m;` reloads the member on that path.
- **`memcpy` address operands in mixed order** (`mov rOff,r5; mov rDst,r4; add rSrc,r5; add rOff,r4`: source as
  `off + src` set first, destination as `dst + off`): an address that goes through a pointer local or an inline's
  `this` comes out base first, one written in place offset first. `E *d = &dst[n]; d->i = src[n].i;` gave the mix;
  `dst[n] = src[n]` is offset first on both sides and an inline `operator=` base first on both (MMI3GApplication
  list copy 0x8f803f8, 4 to 0).
- **A register `add` in a call's delay slot where ours puts the store before it** (the instructions otherwise the
  same, a `mov.w`/`mov.l` pool load between the store and the `jsr`): the delay-slot pass scans backwards and
  skips a store to unchanging memory once it has passed a pool load (both seem to count as unchanging memory), so
  the stored object is `const`: `const CSinkText p = { 0, 0, 0, "" };`. Scheduling flags and statement order do not move it;
  compare the order with the slot instruction put back where ours has it (MMI3GApplication TestSink payload
  sinks, seven functions, 5 to 0).
  The `""` in that initializer is a real `.rodata` literal (one byte read, the rest `memset`), which a `split`
  source cannot carry: `splitfuncs.py` stops with "switches section". Such functions go in a file of their own on
  an address line with `.rodata=<literal address>`, together with the functions lying between them.
- **A base-pointer adjustment (`this + 44`) copied from the callee-saved `this` where ours copies the incoming
  `r4`** (`mov r9,r10; add #44,r10` against `mov r4,r10`), in a destructor or constructor whose vptr stores use the
  same offset: ours shares the vptr store's address pseudo, the original computed the conversion again after
  the first call. An earlier conversion in the function went through a pointer copy (`T *self = this;
  a->detach(self); b->detach(this);`): the copy is not known non-null, its conversion gets a null test that is
  deleted later, and the join it leaves ends the cse block, so the next conversion finds no earlier `this + 44`.
  The copy on both calls keeps the second test (`~CBTCarInfoNotificationHandler`, 4 to 0). In large multi-base destructors (`CAudioManagementPresCtrl::~CAudioManagementPresCtrl`), placing `{ T *p = this; m->detach(p); }` on the last secondary-base conversion before a branch/member-stop sequence likewise ends the entry CSE block, folding secondary vptr stores into `@(r0,r4)` + `move2add` and cutting frame spills. The same copy inside a one-armed `if (m_p) m_p->detach(self);` stands in for `-fno-cse-skip-blocks` when the base destructor calls after the `if` recompute `this + K` (`CCarServicePresCtrl::~CCarServicePresCtrl`).
- **A one-armed `if` cse must not skip, with nothing to convert in the arm**: `if (!h) { T *self = this; if (self)
  t.error(s); }` puts a label inside the arm, so `-fcse-skip-blocks` stops at the join and the code after it
  recomputes `this + K` and `@(r0,this)` loads; the `self` test is deleted later because the vptr stores dereferenced
  `this` (`COnOffPresCtrl::COnOffPresCtrl`: `-fno-cse-skip-blocks` matched the constructor but broke the destructor of
  the same unit, which needs the conversion form above).
- **Base pointer computed before the object load**: `L *l = this; f(obj, id, l); f(obj, id2, l);` computes `this +
  K` first and reloads `obj` in each call's delay slot; passing `this` directly loads `obj` first.
- **Base reference cast on a pointer keeps the null test**: `static_cast<B &>(*self)` on a non-`this` pointer still
  tests `self`; an inline member `B *b() { return this; }` called as `self->b()` converts without one.
- **Masked pool words in `ndrcheck --dis`**: lines with a relocation are starred even when they match, so a small
  count can hide among them; print the differing offsets (compare `want` and the halfwords the way `compare` does)
  instead of reading the listing.
- **A `switch` decision tree with an extra pivot that leads nowhere** (`mov #114,r6; cmp/gt r6,r9` and a range
  test whose arms reach the end of the switch through their own `bra`): the source has empty cases (`case 0x71:
  case 0x72: break;`). GCC 3.4 drops cases whose label is the default's, so `default` needs a statement of its
  own (even a redundant `ret = len;`) for them to stay in the tree (ndr `CNdrSystem::iosWrite`).
- **A parked draft's branch targets first**: before reading a scheduling difference, check where every `bra`/`bf`
  of the original lands. The `setAttribute*` family was parked for "scheduling of `trace.info` around the nested
  calls"; its first differing line was a `bra` to the trace call: the warning arm falls through to the common tail
  (`if (a) warn1; else if (!f()) warn2; info; send;`), where the draft nested the tail in the `else`. With the tail
  in both paths the varargs call is no longer in a conditional arm and its argument loads schedule as the original's.
- **Two temporaries' address registers swapped** (`CHBStubClient(id, -1, CHBProcess())` with frame offsets past the
  displacement range: client address in r8, process in r9, ours the other way): local-alloc ranks by references per
  insn of life, so the shorter-lived address gets the first register. Written as nested temporaries the outer
  object's address is computed first (argument 0 of its constructor) and lives across both calls. The original's
  outer address is born after the inner constructor call although its frame slot comes first: an inline function
  returning the object by value with the inner one a named local (`static inline T make(unsigned id) { P p; return
  T(id, -1, p); }`). The return slot is allocated when the call is expanded, the local's slot and constructor call
  next, the `this` of the return slot last. Naming or reference-binding either temporary in the caller fixes the
  registers and breaks the slot order.
- **An inline helper's parameter types set when its argument is evaluated**: a by-value `int id` parameter is loaded
  before the body (into a call-saved register across the helper's first call), a `const int &id` computes the address
  first, and `(const int *ids, int i)` with `ids[i]` at the use leaves the index arithmetic after that call, where
  sched2 can only put part of it in the delay slot (`mov r11,r9; jsr; shll2 r9`). One helper shape then covers the
  whole family (MMI3GApplication `hb/stubNotifyRequestInst.cc`, 60 handlers).
- **A generated family's parked members by hand, plainly**: a draft written straight from the disassembly with plain
  members and the obvious statements often matches where the family's generator shape (cast accessors, `!= ||`
  conditions, pointer walks) did not: the change-notifying setters are `if (m_state == 2 && m_value == v) return;
  m_value = v; notify(id);` on plain members (`hb/notifySetterPlain.cc`, 206 of them), the struct trace dumps
  `trace.info(fmt, m_0, m_8, m_9)` with `unsigned char` members (`audio/structTraceDump.cc`), the traced SA
  requests a `const H &h = p.m_head` reference for the fields read after the check (`audio/saRequestCheck.cc`).
  A flag printed as one of two strings with the "false" string loaded first is `m == 0 ? strFalse : strTrue`.
- **Two base registers for neighbouring `int` members are not two sub-objects**: SH-4 splits an SImode offset past
  60 into a base that `add #imm` can reach and a displacement up to 60: `add #64` for offsets 64-124, `add #124` for
  128-184. Members at 120/124 and 128/132 of one plain struct come out as `add #64; @(56)`, `@(60)` and `add #124;
  @(4)`, `@(8)`; a value read as `add #-60,r1; mov.l @(60,r1)` right after the state at `@(36,r1)` is cse rewriting
  the second base from the first (`this + 64` as `(this + 124) - 60`). Byte and word members get the full offset in
  the `add`. Plain members first, before accessors, sub-structs or unions.
- **`cmp/eq` operand order follows the members' signedness**: two byte or word members compared without an
  extension (`mov.b @r1,r3; mov.b @r2,r1`) give `cmp/eq r1,r3` for `char`/`short` and `cmp/eq r3,r1` for `unsigned
  char`/`unsigned short`, with the same source text `m_4 == o.m_4`. Sweep the member type before reordering the
  operands (MMI3GApplication `audio/valueTypesDerived.cc`).
- **A field of a stack object stored straight to the frame while the object's address sits in a register**
  (`mov.l r8,@(8,r14)` next to `mov r14,r8; add #4,r8` for the neighbouring field and the call): every access to a
  `BLKmode` local at a non-zero frame offset computes `&m` into a fresh pseudo. cse1 merges them, and gcse merges
  them across blocks; combine folds only the first use after the definition (the only one with a log link), and cse
  never folds `(fp + 4) + 4`, a `PLUS` of two equal powers of two (kept for auto-increment). So the direct store means
  the unit has no gcse (`-fno-gcse`) and the store is the address's first use. Try the flag on a parked family
  before reshaping the source (MMI3GApplication `audio/saRequestFlag.cc`, 18 functions parked through several
  rounds).
- **Three words copied load, load, store, load, store, store** (`mov.l @r5,r1; mov.l @(8,r5),r2; mov.l r1,@r4;
  mov.l @(4,r5),r1; mov.l r2,@(8,r4); mov.l r1,@(4,r4)`): an `int` followed by a `long long` member, each assigned
  on its own; three `int` members or a 12-byte struct copy give other orders or a `__movstrSI12_i4` call
  (MMI3GApplication `audio/recordCopy.cc`).
- **Zero stores with a fresh `mov #0,rN` each where the others share one register**: a `long long` member assigned
  0. The 64-bit zero is split after cse into two word moves, each with its own constant load (or one taken from a
  register reload cse already holds), so a constructor that stores one shared zero from a callee-saved register and
  two pairs of fresh zeros has `int` members and `long long` ones (`m44(0)` with `long long m44`). The same holds for
  the high word stored first and the low word last (MMI3GApplication `famr6/r6_ctorll*.cc`, `r6_dtorll*.cc`).
- **A `short` parameter spilled to the frame at entry and reloaded after a call**, where ours keeps it in a
  callee-saved register: the parameter is passed by `const T &` to an inline setter (`put(m + K, a)`), which makes it
  addressable (MMI3GApplication `famr6/msgBuilders.cc`).
- **`add #N,r15` right after a call, ahead of plain stores**, where ours leaves the pop to the epilogue's `mov
  r14,r15`: the statements after the call belong to an inlined function. Expanding an inlined body flushes the
  pending stack adjustment even when the body is empty: a member with an inline empty constructor after a base
  constructor call (MMI3GApplication `audio/proxyCtorNosib.cc`, 149 proxy constructors), an inline `setOwn(c, v, m)`
  after the base `set(...)` call (`audio/recordSet.cc`).
- **A self-assignment test's operand order is the source's**: `cmp/eq r4,r5` is `if (&o != this)`, `cmp/eq r5,r4`
  `if (this != &o)`.
- **A stack-passed pointer loaded ahead of the register stores** (`mov.l @(24,r14),r5` before two field stores,
  ours in the call's delay slot): the parameter is `const` (`const void *const d`).
- **FPU code in a split source**: `-m4` code switches precision through `__fpscr_values`; map it to its address in
  `asmtree-syms` (`__fpscr_values=0x09a61230` in MMI3GApplication) or the compare tool sees no function at all.
- **An argument holding an inlined call is evaluated first**: `expand_call` precomputes every argument whose tree has
  a C++-specific node (`calls_function` gives up on them), and the body of an inlined function is one. So
  `q.post(0, T())` with an inline `T()` runs the constructor before `this` and the other arguments are computed: a
  value the original computes ahead of that call and keeps in a call-saved register (`mov.w K,r8; jsr ctor; add
  r0,r8`) is a local declared before the statement (`Queue &queue = mixer->m_89c; int kind = 0;`). The inlined
  constructor's `this` is also what keeps the temporary's address in one register for both calls (MMI3GApplication
  `audio/mixerQueuePost.cc`).
- **A named local built by an inline factory moves the temp slots**: `T any(make(id));` allocates `any`, then the
  factory's local; `T any(id, -1, P());` takes the `P` temporary's slot first, out of the block the previous scope
  freed, so the temporary lands 4 bytes lower (`+32` for `+36`) once freed slots of other sizes are split.
- **A byte far inside a message addressed from the payload base** (`mov r9,r3; add #56,r3; mov.w #128,r0; mov.b
  r1,@(r0,r3)`, ours `mov.w #184,r0; @(r0,r9)`): the payload is a real member struct (`msg->m_data`) and every field
  is stored through its inline setters taking `const T &` (`msg->m_data.setC(c)`). A cast accessor to the payload
  (`*(Data *)((char *)msg + 56)`) or direct member stores fold the two offsets.
  Reads work the same way: a router whose cases pass `@(12,r3)` with `r3 = msg + 20` reads `b.arg` through
  `const Body &b = msg->body` while switching on `msg->body.id` directly; switching on `b.id` moves the registers
  (MMI3GApplication `0x08856a80`).
- **`new T[n]` in a constructor's member initializer list with `-fcheck-new`**: `bt` (not `bt.s`) skipping the array
  cookie store and element constructor loop, followed by later member constructors, is `C::C() : m_data(new E[m_count]) {}`
  compiled with `-fcheck-new` (plus `-fno-optimize-sibling-calls` when the last member constructor uses `jsr` instead of `jmp`;
  MMI3GApplication `audio/audioParkedNewArr.cc`).
- **Destructors written as C functions** (vtable stores, member and base destructor calls): the deleting one
  tail-jumps to `operator delete`, but the complete one ends `jsr` to the last base destructor and `rts`; it goes in its
  own unit with `-fno-optimize-sibling-calls`. Take the base pointers (`p + 20`, ...) into locals before the vtable
  stores so they stay in callee-saved registers to the end (MMI3GApplication `car/COnOffDevCtrl_dtor.cc`).
- **Template container instances need the element's real shape**: in `CHBList<T>::insert`, an element with a declared
  constructor and `operator=` gives the `new T[n]` constructor loop and the out-of-line copy calls; an 8-byte element as
  `char m[8]` copies through `memcpy` and shifts the register allocation, as `int m[2]` it is two `mov.l` pairs; a
  user-declared destructor (even empty) adds the array cookie, so leave it out when `delete[]` takes the bare pointer
  (srv_drivehandler `hb/CHBSortedList.cc`, three instances 140 to 0).
- **`add #K,r4` then `@(d,r4)` for a field of an embedded member**: an inline accessor of the member's class called
  on it (`return m_buffer.changed();`); naming the field directly (`m_buffer.m_changed`) folds to one `@(K+d)`.
- **Local spilled to the frame from the prologue on**: a pointer kept in `@(4,r14)` across calls while the callee-saved
  registers hold function addresses was declared at the top with its initializer (`T *e = 0;` before the string
  temporaries), not right before the loop that uses it (dev-irc `CGIrcLog<T>::write`).
- **Index searched in two branches, then one `cmp/pz` test before the element address**: `int i = -1;` before the
  emptiness test, every failure as `i = -1` in an `else`, and `if (i >= 0) e = &a[i]; else e = 0;` at the end; a
  separate `k` for the second branch, `?:` or a hoisted capacity local move the index into `r0` (dev-irc
  `CGIrcRingBuffer<T>::next`).
- **Real C++ class members instead of `char *` pointer arithmetic in code-switch handlers**: replacing raw
  `SubH *s = (SubH *)(self + 124)` and `char *p` with a real class member `T *m_stub` at offset 180, `const R &p`,
  `const H &h = p.m_head`, and `long long` for 64-bit payload fields lets SH-4 `legitimize_address` and register
  allocation naturally assign `this`/`this+124`/`p`/`h` (and `add r1,r9` for 64-bit loads), matching all 14 parked
  `mmi-av32` DSI handlers (`audio/AV32B.cc`).
- **Byte-stream big-endian decoder storing the same word twice** (`mov.b @r1+,r2; shll8 r2; mov.l r2,@r9; mov.b @r1,r1; add r1,r2; mov.l r2,@r9`):
  `m_0 = p[0] << 8; m_0 += p[1]; p += 2;` followed by `*p++` advances for the remaining bytes (`audio/audioParkedXmlList.cc`).
- **`mov.l r1,@(0,r3)` (`0x1310`) vs `mov.l r1,@r3` (`0x2312`)**: SH-4 encodes displacement 0 differently from bare `@rN`.
  A displacement-0 store after `add #120,r3` comes from a member at offset 64 inside a sub-struct at offset 56
  (`struct Data { char pad[64]; Pair p; inline void set(const Pair &v) { p = v; } };` at offset 56 of `Msg`),
  not a bare field at offset 120 (`audio/audioParkedAv47.cc` `08465dec`).
- **`const unsigned char &rb = b;` temporary binding**: when a virtual call passes a `const unsigned char &`
  argument computed from an `int` call result and the byte store precedes the `m_obj` load (without hoisting the
  stack slot address across an earlier call), bind `int b = f(); const unsigned char &rb = b; m_obj->v(a, rb);`
  (`audio/audioDspDevCtrl.cc` `0835c5d8`).
- **Inline `count()` + declaration order for zero-initialized loop locals**: an inline `int count() const { return m_cnt; }`
  keeps `i < m_list.count() && !found` as two branches (instead of `xor`/`movt`/`and`) and keeps `&m_list`
  addressing (`add #68`) instead of `add #64; @(4)`; declaring `bool found = false; int i = 0;` lets CSE pick
  `found`'s register (`r10`) for the initial `0 >= count` test (`audio/audioParkedRetries.cc` `0842bcf0`, `084353fc`).
- **`if (p[i] <= 255) cnt++;` vs `cnt += (p[i] <= 255);`**: the `if` form if-converts to `cmp/gt; subc; add #1; add`,
  while `cnt += (...)` emits `cmp/ge; movt; add` (`audio/audioParkedXmlList.cc` `0907d7d0`).

## 4. Read C idioms directly from SH-4 patterns

- **Getter result before a virtual call**: when the firmware calls the getter, then loads the listener and its vtable,
  the value was computed into a local first: `int v = propInt(rec + 0x1e4); m_listener->f(v);`. Passing the call
  as the argument loads the listener first and shifts every register after it. A byte getter that ends in `extu.b`
  returns `int` and is cast at the call: `(unsigned char)propByte(...)` (MMI3GApplication car CDEF handlers).
- **Inline helpers**:
  - An inlined loop helper that comes out straight-line for a 1-byte call but as a loop for a 2-byte local array
    is called once per byte on separate locals: `ubxChecksum(&lo, 1, ...); ubxChecksum(&hi, 1, ...)` (cse folds the
    one-iteration loop and forwards the stored byte from its register; vdev-flexgps `ubxFrameOk`).
  - A short function whose tests and stores are another function's with constants folded in (`8 > size || buf ==
    0` for `len + 8 > size || buf == 0`, no copy loop) is that function inlined: `return ubxPack(buf, size, cls,
    id, 0, 0);` (vdev-flexgps `ubxPackPoll`, 70 to 48).
  - A small stack array written via a base pointer (`mov r14,r7; mov.l ...,@(k,r7)`) and read back via `r14` comes from an inline helper taking an array pointer (`hgeglDecodeConfig(idx, id)`).
  - Repeated bit/math sequences whose final step happens inside vs outside the helper (`return 32 - n;` vs `32 - clz(...)`, or `n += expr; return n;` vs `return n + expr;`) control whether the tail `neg`/`add` folds into the caller's register.
  - A global's address held in a callee-saved register and used once as `@(r0,rN)` while its other fields are stored through folded constants is an inline helper's pointer parameter (`helper(&g, ...)` with `b->field`). One store of several branch constants through that register (`mov rK,@(r0,rN)` after `mov #a,rK`/`mov.w X,rK` in each arm) is a store in every arm, crossjumped, not one store of a temporary (btmgr_start).
  - A parameter copy into a callee-saved register (`mov r4,r8` where the outer value stays live) is an inline helper's parameter; moving a block into a `static inline` taking the pointer fixes the copy (bt_l2chEvent, bt_hciDisconnComplete). A copy taken from the incoming register before the caller's own first test (`mov r4,r5` in that test's delay slot) where ours copies late from the callee-saved copy means that test belongs inside the inline too (obex_disconnected: `if (c->flags & 1) obex_evt.cli = o;` at the top of `obex_down`).
  - A constant loaded once into a callee-saved register and copied into the same argument of several calls (`mov
    r10,r7` before each) where ours reloads it from the pool per call is an inline parameter passed that constant
    (`PDI_Decode(..., 0x800, ...)` with `size` in the calls): a non-`const` parameter keeps its own pseudo. Fields
    loaded ahead of the inline's first tests are locals initialised from them at its top (PDI_ParseLines).
  - One callee-saved register holding a different variable in each phase of a function (`ret` in a receive loop,
    the dequeued command in the next loop, the index in the last) is one inlined helper per phase with its own
    locals; declaration orders and shared variables stay off by a register (bt_coreRun, 457 to 0 halfwords).
  - Frame addresses (`mov r14,r5; add #28,r5`) set up before a block's first test and used as pointers later are an
    inline helper's out-parameters, and that test is inside the helper (bt_muxRxCmd's frame parse with its length
    check). The parameter order follows the order the addresses are set up.
  - A parameter copy (`mov r8,r10`) made on one branch whose uses in that branch's extended block still read the
    original register is the same inline-parameter copy: cse canonicalises it to the older register, so only uses
    past a join show the copy (bt_muxRxCmd's PN command helper).
  - An address-taken local the original loads ahead of a final `a && b` test (in the first test's delay slot) and
    stores in its body is an inline's argument: `putRx(m, rx, buf, len)` with both tests inside. Written in place,
    no dummy or flag reached it, and the dummies that came close were stale once the inline was in
    (sModem_Common_RespCB).
  - A jump table on an inline's result (`add #2`, `cmp/hi #4`, most entries one target) where ours has `if (r !=
    0) return r;` is a `switch (r)` with one `return r;` per case and default; cases sharing one `return r` give no
    table (PDI_ParseLines after `ScanGroup`).
  - Field addresses of a struct pointer (`v + 4`, `v + 8`, `v + 12`) built at an inline's top into slots or
    registers, NULL-tested beside `v` and used for the field accesses after a few initial stores through `v`, are
    pointer parameters the caller passes (`helper(p, n, v, &v->name, &v->namelen, ...)`); `&v->name == NULL` tests
    on `v` alone fold away (PDI_ParseLines `ScanParam`, +67 lines).
- **Comparison operand order on SH**: `i < n` expands to `cmp/ge` with the branch inverted, `n > i` to `cmp/gt`. A
  rotated loop's back branch `cmp/gt rI,rN; bt top` is `for (...; n > i; ...)` (`i < n` gives `cmp/ge rN,rI; bf
  top`), and `cmp/gt; bf` over an `if` body is `if (n > i + 1)`. Check each loop: one function can mix both
  spellings. A step repeated at the loop bottom before the test (`n--; p++; cmp/pl` at entry and again before the
  back branch) is the step in the `for` header, `for (n--, p++; n > 0; n--, p++)`, not `n--; p++; if (n < 1) break;`
  inside `for (;;)` (PDI_ParseLines).
- **Unsigned clamp without `extu`**: `mov.w @r3,r2; cmp/hi #127; bf; mov #127,r2; mov.w r2,@r3` on a field is
  `short v = c->mtu; if (v < 0 || v > 127) v = 127; c->mtu = v;` (fold makes the range test unsigned). As a
  one-armed `if` cse skips the block and keeps the struct pointer for a following call; the ternary `x > 127 ?
  127 : x` builds a diamond and ours recomputed the pointer, and a conditional store reloaded it (bt_muxRxCmd, 32
  to 0).
- **`mul.l` against `mulu.w` for a `ushort` index**: `&g.conn[g.idx]` gives `mulu.w` with its own `mov #28`, while
  field accesses `g.conn[g.idx].f` that share one `mov #28` give `extu.w` and `mul.l`; a `conn` pointer local for
  some fields and indexed accesses for others reproduces a mix (bt_coreRun).
- **Case ranges in a byte test**: `cmp/ge K; bf ok; cmp/gt K+1; bf hit; add #-L; cmp/hi #M; bt ok` on an `extu.b`
  value is a `switch` with consecutive labels (`case 0xc0: case 0xc1: case 0xf5: ... case 0xff:`), which GCC merges
  into ranges. A case that jumps past the default's flag test straight to its store repeats that store in its own
  body (`bad = 1; text[i] = 0;`), crossjumped with the default's (PDI_ParseLines `Utf8Clean`).
- **`negc` on a value register**: `negc rN` where `rN` holds a value cse knows equals `-1` on that path (a loaded
  field just compared with `-1`) is an `a != 0 && b != 0` test borrowing it, and it keeps that value live in a
  callee-saved register. The original's `movt`/`or` is `if (a == NULL || b == NULL) {} else {...}`.
- **Loop flag computed at both ends**: a loop whose 0/1 condition is built into one register before the loop and again at the end of the body (`negc`/`and`, then `bra` back to a single `tst; bt` at the top, the body reloading what the condition loaded) is `go = cond; for (;;) { if (!go) break; ...; go = cond; }`. `while (go)` is rotated and gives the entry value its own pseudo; a plain `for` lets cse reuse the condition's load (BssIrmc_Init and its Pbap/Pbftp/Bths siblings).
- **A compare materialized inside an `&&` chain**: `cmp/eq; mov #-1; negc; tst; bt` as one operand of an `if (a && b)` (the 0/1 value built, then tested) is an inline function returning `int` (`return x->state != none;`). A plain `!=` branches directly; an inline returning `bool` adds `extu.b` before the `tst` (dev-mv2trace FUN_0804a200).
- **Rotated `&` condition with a clean entry test**: a loop whose bottom test is `cmp/hi; movt; tst; negc; and; tst; bf top` while the entry is a bare `cmp/hi; bf.s exit` (the first iteration's `d != 0` known true) and the body reuses the entry's load is `int d = 1; while (((len > got) & (d != 0)) != 0)`. Without the outer `!= 0` the loop stays unrotated (`movt; extu.b; tst` at the top, `bra` back); a separate flag (`more = d != 0`) turns the bottom `&` into branches (dev-mv2trace FUN_080498fc).
- **Search loop with a found flag (3.4 `-O3`)**: the flag tested in the compare's delay slot (`cmp/eq; bf.s next;
  tst rF,rF`) and again after `mov #1,rF`, with the next element's end test after it, is `while (!found && a[i]) {
  if (c == a[i]) found = 1; i++; }`: the flag first. `a[i] && !found` gives another loop, and `for` with `break`
  or a `do`/`while` other shapes. Declaration order sets the zeroing order (`int i = 0; int found = 0;`). A flag the
  outer loop never re-zeroes, its zero also stored as `ok = 0` on an empty-input test before the loop, is declared
  before that test (NavLibs Util `skipDelims`/`skipToken`, five tries at 39 of 48 to 0).
- **Loop entered at its bottom test**: `bra test` into a loop whose test sits at the bottom, with no copy of it
  before the loop and a pointer field reloaded and stored every pass, is `for (;;) { if (x >= n) break; ... }`. A
  `while (x < n)` gets its test duplicated at the entry and loop.c keeps the field in a register (NavLibs Util bit
  stream, 85 to 49).
- **Empty test at the entry and at the end of the body**: two exit blocks that each store the tested byte (`m_ok
  = r1`), one before the loop and one after the body, are a test before the loop plus `for (;;) { ...; if
  (!buf[pos]) { ok = 0; return 0; } }`; `while (buf[pos])` shares one exit block (NavLibs Util quoted string, 178
  to 17).
- **Two arms sharing one position step**: a `'\\'` arm and a plain-copy arm that both end in `pos++`, where the
  original loads the position straight into the register it increments in the copy arm, are one `else { if (c ==
  '\\') esc = 1; else dst[n++] = c; pos++; }`; an `else if` chain with `pos++` in each arm adds a copy (NavLibs Util
  quoted string, 6 to 0).
- **Case order sets the constant registers**: in a `switch` whose cases each store their own constant, the
  registers of the constants follow the case order in the source; sweep the permutations (NavLibs Util escapes,
  12 to 6 with r, n, t, f).
- **Zero path that sets the result before the flag store**: `mov #0,rC; mov.l rC,@(ok)` (a fresh zero into the
  result register, then the flag stored from it), where ours stores the tested byte (cse's jump equivalence), is
  `char c; if (buf[pos]) { c = buf[pos]; ... } else { c = 0; ok = 0; } return c;`: the byte is tested as an
  expression of its own and copied into `c`. Testing `c = buf[pos]` itself gives the byte's register to the store
  (NavLibs Util `getChar`/`peekChar`, 45 and 7 to 0).
- **Address-taken locals reloaded from their slots in a loop** (GCC 2.95 `-O2`), where ours keeps them in registers
  and stores them at the exit: that is loop.c's `load_mems` (`-dL` prints `Hoisted regno N r/w from (mem ...)`); a
  loop built from `goto`s gets no loop notes and keeps the slots, but also loses the `for` block layout (QNX libc
  `_iofunc_lock_scoid`, parked).
- **Zero stores from two alternating registers**: `mov #0,r3; mov #0,r2` and four stores alternating between them
  are an inline-expanded `memset(&s, 0, sizeof(s))`, not field stores (NavLibs Util bit reader constructor).
- **Fields stored `r0`-indexed from `this` among scalar members**, where ours stores them through an address
  register: a struct member set by an inline constructor, by value-initialisation or by `clear_by_pieces` (more than
  two stores) gets its own address pseudo, so those fields are scalar members. Arrays read only at constant indices
  may be scalars too (`mSigma[1]` against `mSigma1`): splitting `mLast` and two float arrays matched ndr's
  `GyroKalman` constructor, `Reinit` and `ResetHistory` at once.
- **A count-down loop in a constructor** (`mov #n-1,r0; ... add #-1,r0; cmp/eq #-1,r0`) over a member array is
  GCC's array construction loop: the element type has a constructor. Stores scheduled ahead of an out-of-line member
  constructor's call all belong to the init list; a constructor body runs after every member.
- **A tail block reached from two tests that uses an address register each test computed** (`mov r11,r9; add
  r2,r9; mov.b @r9,r8` in both, the shared block storing through `r9`): the source has the block twice, each right
  after its test, and crossjumping merged them; one copy behind a `goto` gets its own address computation (ndr
  `GyroKalman::GpsPosition`'s reset, 348 to 285 with the next two).
- **An `exts.w` of a `short` again at its use** (in a delay slot, after both arms already extended it): the value
  came out of an inline function returning `short` (`short HeadDiff(short a, short b)`).
- **`add rB,rA` into the constant's register where ours copies first** (`mov rA,rN; add rB,rN`): the result is a
  fresh variable, not the earlier one reused (`unsigned lim2 = ...` after `lim`); the same for a square,
  `int a = ...; int t = a * a;` instead of `t *= t` (285 to 174).
- **`fadd` of a `-1.0` pool constant**: `x += -1.0f`; `x -= 1.0f` gives `fsub` with `1.0`.
- **A frame larger than the local**: `add #-8,r15` around a 4-byte `memcpy` into `@r15` read back with `mov.l` is
  an 8-byte local (a union with a `double`, a two-element array); the 4-byte one gives `add #-4`.
- **Loop with an early-exit action, all registers right up to the loop test and renamed differently after it**:
  regrename picks oldest-ticked registers, so the order the loop's blocks reach it in decides every pick from the
  test on, and no single block move in the replay shows it. Write the exit test into the loop condition and the
  action after the loop: `while (n < count && p) { ... } if (n < count) { reset; }`, not a `goto` loop or a
  `while (n < count)` with `if (!p) { reset; break; }` inside (io-media-nvidia `nv_dir_first_entry.cc`, 137 to 0,
  and its `GetNextEntry` sibling).
- **A loop's second test against a register on the first pass** (`cmp/gt off,len` at the entry where ours has
  `cmp/pl len` because `off` starts at 0): jump copies the whole `for` condition to the loop entry before cse, so a
  `&&` term on a zero-initialised variable folds there. Move that term into the body as `if (off >= len) break;`:
  then only the first term is copied, and the body's test sits after the join with the back edge (ndr
  `CProcessCh5_hfs::reconstruct`, 53 to 17 with the `if`/`else` order). A counter the original copies from the
  register a branch just tested for zero (`mov r5,r10`) is folded to `mov #0` by cse's jump equivalence;
  `short i = tag; __asm__("" : "+r"(i));` keeps the copy.
- **Loop bound kept as the constant itself (`cmp/hs` against `2` in a register)**: fold turns `i < 2` into `i <= 1` (`cmp/hi` against a `1` that loop opt may share with other stores); a local `unsigned int n = 2; for (i = 0; i < n; i++)` reaches RTL as `ltu i 2`, and cse substitutes the constant only after fold (io-media-nvidia `nvma_recs_init.c`, 37 to 7). The last 7 there were a callee-saved permutation from a `__builtin_expect` on the loop's `continue`, which made the body cold and lowered the count pointer's priority: with expects, check the block-frequency weighting first. When the `mov #2,r7` sits inside the loop, the count is set before calls (`cnt = 2; list = calloc(cnt, 4); ...; for (i = 0; i < cnt; i++)`): live across calls with no callee-saved register left, it is spilled and reload rematerialises it at each use, the `calloc` arguments included (SSSProcess `GDM_GetVersion.c`).
- **Loop argument loaded before the loop and again after the bottom test** (`mov.l @(8,r4),r1; mov r1,r4` on entry, `mov.l @(8,r11),r4` after the `bt` out, the callee's address loaded ahead of the entry test): the source reads the field inside the loop, `while (n) { recv(s->fd, ...); }`, with an earlier `int fd = s->fd;` used elsewhere (another arm). gcse's load PRE makes the in-loop read redundant on entry (the copy) and reloads it on the back edge; a hand-written `fd = s->fd;` at the end of the loop body gives the address load after the test instead (io-media-nvidia `nv_socket_recv.cc`).
- **Loop counter copied before the entry test** (`mov r2,r3` ahead of `cmp/hs r7,r2; bt`, the loop counting in r3
  while r2 becomes the pointer giv): `unsigned q = k; if (k < end) { do { ...q...; q++; } while (q < end); k = q; }`.
  The dead `k = q` after the loop keeps `q` its own pseudo, so loop.c builds the giv from `k` in place; without it
  the copy lands in the preheader. The same shape fixed a bit reader's slow-path loop (`r = q` used after it). Loops
  whose copy sits in the preheader stay plain `for (; k < end; k++)`; there a k/end register swap was the
  declaration order, `unsigned end = (code << s) + (1 << s), k = code << s;` (io-media-nvidia
  `nv_h264_cavlc_total_zeros.cc` 42 to 0 with `int i, j;` shared by both loop nests, `nv_h264_cavlc_coeff_table.cc`
  128 to 0).
- **A table load ordered against two kinds of field store**: a table element type puts its loads in an alias set; when
  the original moves a `const unsigned` table load across an `int` store in one path and an `unsigned long` store in
  another, neither type fits. An enum element type (`enum m { m_max = 0xffffffffu }; extern const m tab[];`) has an
  alias set of its own (`nv_bbits_get.cc` draft).
- **Two out-parameter stores swapped**: `*out = 0; *kind = 0;` through `char **` and `int *` are in different alias
  sets, so sched1 orders them freely and source order does nothing. Giving both the same pointee type (`int *out`)
  keeps them in source order without `-fno-strict-aliasing`, which also pins the other loads behind stores
  (SSSProcess `GDM_BuildCommand`).
- **`or` tied to the wrong operand at a shared return**: `or r7,r6` with the result in the shifted operand where the
  original has `or r4,r7` into the accumulator: declare the result variable once before the `if`/`else` and end in
  one `return v;`, so the accumulator is the return pseudo; a `v` per arm with its own `return` lets local-alloc
  tie the other operand (`nv_bbits_get.cc` draft, 33 to 21).
  An entry test on the flag alone (`mov.l @(4,r14),r1; tst r1,r1`, the rest of the condition known true there) with
  the full `negc`/`and` at the bottom branching back to that same `tst` is `c = go2; while (c) { ...; c = q != NULL;
  c = c & go2; }` (MemMgr_GC).
- **Values saved in frame slots around a call**: `mov.l r3,@(48,r14)` before a `bsrf` and the reload after are
  caller-saves: a pseudo crossing calls goes to a call-clobbered register only when its `REG_N_REFS` exceeds four
  times the calls it crosses (`CALLER_SAVE_PROFITABLE`), else it spills to its own slot. Count refs in the `-dl`
  dump. A value the original keeps both in a slot (only as a call argument) and in a register (tests, fields) is two
  variables: `from = q + q->first; src = from;` with `memmove(dst, from, src->size + 12)` (MemMgr_GC).
- **Bit test where the original has a jump table**: GCC 3.4 turns a switch with at most three distinct targets
  over enough cases into `mov #1; shld; tst #mask` tests. One body per case label (`case 0: return 1; case 1:
  return 1;`) counts each as its own target, gives the table, and cross-jumping still merges the bodies
  (ndr `CIDNode::write`).
- **64-bit store from an `int` in an even register pair**: an `int` stored to an `int64` field in both arms of an
  `if`, where the original sign-extends from r2/r3 and ours from r1/r2, is a `long long` local assigned in each arm
  and stored once (ndr `CIDNode::notifyRead`).
- **Result held in a callee-saved register from entry**: a `mov #-1,rN` in the prologue returned as `mov rN,r0`
  on every exit, also from a guard before any work, is a `ret` variable with one exit: wrap the body in
  `if (guard) { ... }` instead of `if (!guard) return ret;`, which lets cse fold the constant into the early
  return (ndr `CInLVM::requestLVMPackage`).
- **Compare operand loaded into an argument register**: a field the original loads for a compare into r6 or r7,
  where ours uses r4, is an argument of the next call that cse reuses from the compare: a format string with two
  `%d` printed with one value is `debugErr(fmt, n, ocb->m36)` (ndr `sendReadReply`).
- **A value in an argument register it was never passed in**: global's first pass skips registers that a
  conflicting pseudo prefers (`mem` copied from the incoming `r4` prefers `r4`) and callee-saved ones not used yet,
  so a pseudo lands in `r4` only in the second pass, once every register already in use conflicts. Ours taking `r8`
  for the original's `r4` means a pseudo the original allocates earlier holds `r8` there: give it that register
  (`MemMgr_Malloc`: `n = p->first; ...; cur = n;` put `end` in `r8` and the inline's `need` copy in `r4`).
- **A one-block temporary in a callee-saved register**: a load used once right after (`mov.l @r2,r8; ... mul.l
  r4,r8`, with r0-r7 free there) is a variable the source reuses in a later loop that crosses calls. Its pseudo is
  then global, and its conflicts and call crossings cover every range, so it lands where the later loop's index
  does: `s = pStorageTypeList[i]; ... storagePbs[s][k]` with the StorageDataV2Reset loop's `s`
  (PB_GcfMsgMgr_Call_DownloadCB; the two asm uses that had ranked `s` became unnecessary). Its giv register pair and
  the hoisted constants then swapped by live length: a separate pointer for the store array, set in the inner
  `for` after the index (`for (k = 0, b = bgDl; ...; k++, b++) ... b->requested = 1`), gives the original's
  order and schedule; `b = bgDl` as a statement before the `for` is one swapped pair off.
- **Two values swapping registers after every shape is right**: global allocates in `floor_log2(refs) * refs /
  live_length` order, and two pseudos a hair apart (0.533 against 0.526 in the `.lreg` counts) flip when one
  statement moves past another: computing a flag before the next byte load (`cr = ...; c = buf[1];` rather than
  after it) lengthens the flag's range and gives the pointer the lower register (SermuxLink_Receive). A byte the
  original tests and masks without an `extu.b` is a `char` local, stored back as `buf[1] = c & 0xef`.
- **A block-local address rebuilt through `r0` where the original keeps it in a callee-saved register**: local-alloc
  did give it one, and global took it back for a global pseudo (`find_reg` kicks out local allocations of lower
  priority when nothing is free). The local order is `floor_log2(refs) * refs / (death - birth)`, so the position of
  each address pseudo's last use picks the one that is kicked: in sml_SetCredData the third `in.len`/`in.size`/
  `in.pos` store group, reordered so the encode-call address (live to the last call) ranks below the three field
  addresses, let `n` share r11 with it and kept `&in.len` in r9 (59 to 51 aligned lines). The `.lreg` dump lists
  local-alloc's picks as `;; Register N in R.`; a pseudo there that is missing from `.greg`'s dispositions was kicked.
- **A call's address loaded on its own before calls that share a cse'd one**: the first call sits in both arms of
  an `if`/`else` (`MD5Update(&ctx, buf, strlen(buf))` and `MD5Update(&ctx, c->data, strlen(c->data))`), and
  crossjumping merges them after cse; written once after the join, cse shares the address with the calls that
  follow. An arm's value held in a `char *s` set per arm gets its own pseudo and stops the merge; the arms must use
  the value directly so both tails come out in one register (sml_SetCredData, 43 to 19).
- **Two block-local values with the same global priority in swapped registers**: ties go to the lower regno. User
  variables declared without initialisers at the top of the block (`short dl; char *d;`) take their regnos in
  declaration order; assign them inside the test (`(d = c->data) == 0 || (dl = c->dataLen) == 0`). A `short` keeps
  the test on the loaded value where `unsigned short` adds an `extu.w`.
- **A `return ret;` reached by another arm's `return 18`**: a `mov rR,r0; L: bra` whose label a later arm's branch
  enters (its `mov #18,r0` in the branch's slot) is a `return ret;` at the end of that arm, inside the `if`, not one
  after the `else if` chain: the chain's end is laid out last, the arm's own return block stays in place and the
  later return crossjumps onto its jump (sml_SetCredData, 13 to 7).
- **Every value crossing calls one callee-saved register off**: global hands r8..r14 out in priority order, so
  the fix is the refs of each value, not its statements. A `"+r"` launder adds a use and a set: count them per
  variable against the original's order. In `nvma_rgb_surf_io.cc` (87/78 to 67/64) the original's r9 `fifo` needed
  two launders, and the buffer pointer, which a launder at entry ranked second, needed its one launder moved to just
  before its `+=` in the copy arm (none at all ranked it below `st`).
- **Launders move the constant pool**: SH `find_barrier` counts every empty asm as one 2-byte insn (and every
  `bt`/`bf` as 6), so a draft that differs only in where its first literal pool sits (the same words one
  aligned gap earlier) has too many asm statements before that pool. Put the launders of several values into one
  asm, `__asm__ ("" : "+r" (A), "+r" (ia));`: same refs, one insn. `nv_h264_cabac_cbf_cac.cc` went from 12 to 0
  with nine launders merged into six asms and the `cur` uses dropped; ld.py masks branch targets and pool
  addresses, so check pool positions with an unmasked disassembly.
- **`base + i * size` with the product as the sum's register**: an original that loads the array base before the
  multiply (`mov.l @(r0,r9),r10; ...; sts macl,r5; add r10,r5`) is `T *m0 = c->mbs; T *p = (T *)(i * 112 +
  (int)m0);`. `&c->mbs[i]` multiplies first, and `&m0[i]` or `(char *)m0 + i * 112` add into the base's register.
- **An `extu.b` on a 0/1 flag**: combine drops the zero-extension of a `char` local it knows is 0 or 1 (`p = a &&
  b`, `if` arms of 0 and 1, `bool`). An original that keeps `extu.b` before shifting the flag into a bitfield held it
  in a one-member struct or a one-element array, `struct { unsigned char b; } q; q.b = a && b; o->present = q.b;`
  (`nv_sei_film_grain_get.cc`, 121 to 82 lines).
- **A struct address built in a scratch register, then copied**: `mov r14,r1; add #96,r1; mov.l r9,@r1; mov r1,r11`
  (an 8-byte ADDRESSOF struct, its first field stored through the purge temp, the rest through the copy) where ours
  keeps one register: cse2's `make_regs_eqv` makes the later address pseudo canonical only if its last use (counted
  before cse2 deletes anything) lies past the current cse block. A dead read of the struct after a later label does
  it: `case 0: if (resp.result != 0) ret = 0;` with `ret` already 0 there, which cse2 then deletes. The single-use
  temp of the other struct is still merged, so that struct gains refs and ranks higher in global allocation
  (DD_PhoneRegisterEvents_Call; `-fno-rerun-cse-after-loop` gives the same copy but changes the matched neighbours).
- **Byte slots early, int slots late (SH, GCC 3.4)**: an address-taken `char`/`short` local or inline parameter
  gets its frame slot during expansion, in source order with the arrays, because PROMOTE_MODE widens it and
  ADDRESSOF needs the declared mode; an address-taken `int` waits for purge_addressof and lands above all of them.
  A byte slot in that late group is a reference temporary: `void sendByte(const char &c) { send(&c, 1); }` called
  with a constant, interleaved with the `int` ones in call order (AtmelGpsUpdate `run`).
- **Base-class member initializers pick the constant registers**: when a derived constructor's `-1`/`0` stores take
  different registers, moving the base members' initialization into an inline base constructor
  (`GpsUpdate() : m_result(-1), m_dbg(0), m_adapter(0) {}`) changes their expansion order (AtmelGpsUpdate C1/C2).
- **Frame slot order**: spill slots are handed out in pseudo order, so an inline's parameter order (`(p, hdr, q)` for
  slots `@20 p, @24 hdr, @28 q`) and the declaration order of its locals set them.
  Address-taken scalars and small structs get their slots in purge_addressof, before reload's spill slots, so a
  struct whose slot sits after a spilled parameter's is a register pseudo that reload spilled; a field at a nonzero
  offset read through a pointer (`c->status` after inlining `f(&c)`) forces it into an ADDRESSOF slot instead.
  Two spilled pointer parameters at one `rB + K` base are not a struct: pass `&p, &status` to two parameters.
  A spilled 64-bit value copied from one slot into a later one (an SjLj function spills everything) is a variable
  declared after the expression it copies: `a = t / bs * bs` declares `a` first, so its slot comes first and the
  product goes straight into it; `r = t % size; a = t - r;` makes `__udivdi3`'s zero-extended divisor, the product
  and then `a` (io-media-nvidia `FsFile::Seek`, five rounds of copy shapes, 138 to 0 with the stores after the read
  in the original's order).
- **A spilled frame address stored twice** (the constant, then after `add r14` the sum, where the original adds in
  a scratch register and stores once): `f(..., &p)` gives the inline's parameter two sets and regmove ties the
  constant to it. An assignment to an outer local inside one argument (`f(d, ch, &p, ps = &status)`) gives both
  parameters a single set (AC75_HandleLine).
- **A parameter spilled while one block uses a register copy** (`mov.l @(r0,r14),r13` once at the block's start,
  the slot reloaded everywhere else): the block is a `static __inline__` helper taking that parameter, called after
  the early returns; the helper's copy gets the register and the outer pseudo loses it (AC75_HandleLine).
- **A frame address passed fresh to the first call but kept in another register for the later ones**: a call with
  a `?:` argument written once (`f(&p, ch == 1 ? a : b, &fn)`) lets cse share `&p` with the following calls; the
  call written in both arms of an `if`/`else` gives the first call its own address (AC75_HandleLine).
- **`exts.b` on every use of a loaded byte**: SH loads already sign-extend (`LOAD_EXTEND_OP`), so a `char`, `short`,
  cast or address-taken digit never keeps the extension. It survives when the byte lives in a one-member struct,
  `struct { char c; } s; s.c = p[i]; t = s.c;`, with the test on `int t` and the arithmetic on `s.c` (SapDrv_Response).
- **One call block reached from two tests** (an `alt1` block at the end that a `v == 62` test and a failed
  `valid()` test both branch to, where ours has two calls): write the arms alike, `v = *a = alt1(p);` in both, so
  crossjumping merges them. An arm reaching a different block (`v = alt2(p);`, no store) and the fall-through
  (`else v = *a;`) assign `v` too (io-media-nvidia `nv_dec_ctx_alt.cc`, 32 to 0).
- **A store that should fill a `bra` slot lands in a crossjumped tail**: crossjumping runs before sched2, so arms
  ending `ret = 1; x = 0;` share their tail; writing `x = 0; ret = 1;` keeps the store in each arm and dbr puts it
  in the slot (SapDrv_Response).
- **Identical loads kept in both arms, one of them in the `bra` slot**: crossjumping compares RTL exactly, so arms
  ending in the same `mov.b @(r0,r11),r1` merge unless their addresses differ in operand order. `t < 0 ?
  d[-(t % 10)] : (t % 10)[d]` gives `(plus d i)` in one arm and `(plus i d)` in the other: only the store after
  them is merged, and dbr's backward scan puts the jumping arm's load in its `bra` slot (StarRec_utf8vsnprintf).
- **A `bt.s` slot holding the next block's zero where ours takes the insn before the branch**: dbr fills from the
  nearest insn before the branch, so the original had that zero (`mov #0,r9`) ahead of the test: an inline's
  `int n = 0;` declared before its `if (buf != 0)`, not inside it (StarRec_utf8vsnprintf).
- **A compare issued before the store ahead of it, at the end of a copied loop test**: sched2 ranks the compare
  above an independent store when the block ends in a jump to the shared conditional branch (the jump uses `T`)
  and below it when the block falls through into that branch (luid order). Blocks are still in source order at
  sched2, so the copy that falls into the crossjumped `bt` must come right before the loop body in the source:
  put the loop test at the bottom (`for (;;) { body; test: if (n >= size) goto bail; }`, entered by `goto test`)
  and let the early path end in its own test. bb-reorder places the blocks afterwards; `__builtin_expect` on the
  early path's guard moves it back out of line (io-media-nvidia `mp4_es_desc_read.cc`, 5 to 0 with an arm-order
  sweep; `mp4_object_desc_read.c`, 13 to 0).
  A spilled variable slotted after a temporary made while expanding an earlier statement (a 2.95 `i * 28` node
  offset) is declared in a later block (`int first;` in the second loop's body, `unsigned cnt;` in the inner loop's),
  since a pseudo's number is taken when its block is expanded (io-media-nvidia `event_routes.c`).
  Loop-invariant addresses hoisted by GCSE's PRE (`p + 96` .. `p + 105` for a CDB's byte stores) get their pseudos
  in hash-bucket order, `(K + offset) % size` with `size = insns / 4 | 1`, so their slots come out rotated
  (`p+101..105` before `p+64, p+81, p+96..100`) when the function's insn count gives the wrong table size; the
  `Expression hash table (N buckets` line of a `-dG` dump shows it. Getting the control flow right (a `switch`
  case, an `__builtin_expect`) changed it from 61 to 63 buckets there and put the slots in the original's order
  (io-media-nvidia `cd_read10.c`). The preheader insns themselves stay in first-occurrence order.
  `K` includes the base pseudo's number, so moving the base's regno rotates every bucket by the same amount without
  touching the code: a parameter copied into a local (`T *p = p0;`) declared after the other register locals at the
  top of the function (C89 style) takes a regno past theirs (159 to 170, 4 slots in the original's order, 234 to
  197 halfwords in io-media-nvidia `atapi_send_cmd.c`); declared inside a loop body cse folds it back into the
  parameter. The `Index N (hash value H)` lines of the same dump give each expression's bucket.
  The insn count is the number of `insn`/`call_insn`/`jump_insn` lines in the `-dF` (addressof) dump. To find
  the size the original had, pad with a dead cycle that survives cse (`za = zb + 1; zb = za + 1;` in a loop,
  flow deletes it later) or push the base's regno with dummy `int z = 0;` locals (diagnosis only), then reach that
  count with spellings that leave the code alone: an assignment inside the test (`if ((ok = r == 0) & good)`),
  `do { } while (f)` for a loop whose first test is known true, `for (;;) { if (!c) break; ... }` for a `while (c)`
  (io-media-nvidia `atapi_send_cmd.c`, 325 to 319 insns, 110 to 97 halfwords).
  Check first that the order matters at all: a diagnostic cc1 whose `alloc_hash_table` takes the expression
  table's size from an environment variable shows it without padding. Over 60 io-media-nvidia q3.3 drafts the PRE
  pseudos came out permuted across sizes 11-99 and not one count moved; it only pays where a
  hoisted value is spilled or ties another pseudo in global's order.
  The dump is taken after cse and jump, so dead stores, local copies cse folds and other tree-level spellings
  (`_Bool`/`char` locals, a pointer local for a repeated `p->q`, `!x` for `x == 0`) leave the count alone; in C a
  `static inline` wrapper around `if (f(...) == -1) g(...);` adds one insn per use without changing the code (the
  C++ tree inliner adds none). For `(plus (reg R) (const_int K))` the hash value is a constant plus `R + K`
  (`17619 + (R - 170) + (K - 80)` under q3.3), so for the original's order you can list, per bucket count, the
  base regnos that give it, and pick the pair (count, regno) the source can reach: the parameter itself (regno
  159) at 83 buckets instead of a `self0` copy (170) at 79 (`atapi_send_cmd.c`, 96 to 86 halfwords).
  GCSE does not run at all in a function that calls setjmp (`gcse_main`), which includes every SjLj C++ function
  with a landing pad: no `Expression hash table` line in its `-dG` dump, so neither the count nor the base regno
  steers anything there.
- **A constant kept in its own callee-saved register for later stores**: the original sets `mov #1,r9` before a
  call and stores r9 for several later `= 1` stores; ours reused a register that a jump equivalence says holds 1
  (the loaded `result` after `if (result != 1) return ...;`). An assignment of the constant to a variable right
  after the test (`ok = 1;`) makes cse substitute that variable for the later 1s (io-media-nvidia
  `atapi_send_cmd.c`).
- **A large offset reloaded from the pool where ours keeps it in a callee-saved register across a call**: the
  later use is not a plain constant index. `rx[n - 1]` under `n == 1 && ...` folds to `rx + 0x8ee8` only in cse,
  after the lookup that would reuse the earlier `rx + n` constant, so each use loads its own (GRemoteCtrl_Process:
  `g->f92ec == 1 && g->rx[g->f92ec - 1] != 0`, not `g->rx[0]`; 16 to 0). Address spellings, labels and flags don't
  stop the reuse.
- **A test whose branch skips the `ret = 1` it seems to share**: a `bt` into the `bra` of another arm's `mov #1,rR;
  bra end` (the instruction after the `mov`) returns the initial value. The arm is empty, not `ret = 1`
  (sPhonebook_DAPhonebookEntry_EvntCB: `else if (status == 2) ;`, where `ret = 1` crossjumps the other way).
- **A field address held in a callee-saved register after a join**: cse forgets `c + 81` at every label, so the
  original reading `@r11` in a block several branches join is a pointer local (`unsigned char *pm = &c->f51;`, then
  `*pm`), not `c->f51` (bt_chCreditSend). The same block-local forgetting keeps an inline parameter's copy in a block
  whose label is also a fall-through target: cse follows a jump only into a target preceded by a BARRIER.
  `-fcse-skip-blocks` also follows a branch around a block when no used label lies between and the target has
  that one jump. An early `return 0` inside the skipped block makes its own label and barrier there, and a test
  written `t != u && (t != 38 || u != 17)` gives the dispatch label a second jump; `goto no` to a `no: return 0;`
  at the function end leaves one, so the inline parameter copies stay cse'd to the caller's registers in the
  switch arms (bt_hciReqFind, 4 to 0, after the byte-load hard registers below had fixed the loop top).
- **A call result passed on in r0, then a later one in a callee-saved register**: when the original hands its first
  token results straight to the next call (`mov r0,r4`) but keeps a later one across a call (`strchr`, `strlen`), the
  later one is a separate local. One `p` reused for every token is one pseudo: global puts all of its uses in a
  callee-saved register and the return value moves out of r1 (ndr `parseMonitor`/`parseCreate`, `char *v` for the
  list token).
- **Callee-saved registers rotated over several loop variables**: one index reused by two loops, or one pointer
  reused by two walks, sums their references and live ranges into one pseudo and moves it up global's priority
  order; give each loop its own variable (`event_routes.c`: `k`/`n` and `s`/`p`, 78 to 0, with the in-place
  `add #64` on the non-`const` parameter). Splitting only one of a pair can also swap the two registers back: a
  pre-pass loop written with `p`/`q` gives the main loop's `p`/`q` each other's registers, and with its own `u`
  for the match (keeping `p`) they come out right (MergePlugin_SplitWords, 24 to 8 aligned lines).
- **A parameter updated in the loop and returned**: try a local copy of it (`int n = n0;` at the top, the loop
  stepping `n`). The copy is a fresh pseudo, and the original's register choices across the loop came only with it
  (io-media-nvidia `nv_h264_reflist_add.cc`, 17 to 0 where declaration orders, loop shapes and rename replays
  didn't move it).
- **A pointer parameter's register and a spilled local swapped** (a flag spilled across the calls where ours spills
  the pointer argument passed last): the original advances the parameter in place (`dst += y * pitch + x * 4;
  f(..., dst, pitch)`), not an expression in the argument list; the extra set and use raise its priority over the
  flag (io-media-nvidia `nvma_rgb_surf_io.cc`, `nvma_subpic_upload.cc`, 170 to 92 and 213 to 129).
- **A loaded value one reference short in global's order** (an asm use of it flips two callee-saved registers):
  under `-Os` every block has the same frequency, so the priority is `floor_log2(refs) * refs / live_length`; a
  sweep of one asm use over every statement shows where the missing reference is. An arm with a nested optional
  call, `else { if (i != last) f(); a = 2; b = 0; }`, written as two arms, `else if (i != last) { f(); a = 2; b =
  0; } else { a = 2; b = 0; }`, adds it (sDeviceData_CalcStorageInfoAndServiceType).
  The use of a variable that ends up spilled to a slot past `@(60,r14)` costs a `mov #off,r0` address reload,
  even with an `"X"` constraint. `__asm__ ("" : : "X" (v == 1));` keeps the reference and the longer live range
  but emits nothing (sSMS_CreateDevice, 1 to 0).
  An asm without outputs is volatile, and a volatile asm flushes cse's whole table (cse.c): a constant cse would
  have reused across it (a loop-bottom `mov #7,r3` for a test after the loop) is loaded again. Check the lines
  next to the asm before crediting it with the allocation change (DmlMgr_..._SysCallRegisterDmlServiceCB, 44 to 5).
  Only an asm whose pattern is a bare ASM_OPERANDS (inputs, no outputs) flushes it: `asm volatile ("")` and
  `asm volatile ("" : "+r" (p))` don't, and both are sched2 barriers. The `"+r"` form also gives `p` two more refs,
  which can lift its global-allocation priority over a pseudo it competes with for r0 (sml_SetCredData, hp21).
- **Telling a note barrier from an asm barrier**: a run of dependent insns with nothing paired beside it, followed by
  the rest of the block, means a sched2 barrier. An asm owns its whole cycle, so the next block's first insn starts a
  new cycle; a loop-note barrier (MOVE_BARRIER on the next real insn) can let that insn pair with what follows. Loop notes
  also end cse1's block, so a constant cse reused from a branch test (a zero strcmp result) is lost after them.
- **A `ret` spilled where ours keeps a callee-saved register**: look for a value the original keeps in a callee-saved
  register over the same calls and give it a variable. `room = 0x200 - rawlen;` recomputed in a branch (ours
  tested `0x200 - rawlen` inline) took the register and spilled `ret` to the original's slot (PDI_ParseLines).
- **A zero returned from the prologue's stores**: an early `return NULL` whose `r0` is the zero the initialised locals
  are stored from (`mov #0,r0; mov.l r0,@r14; ...; bf.s; ...; bra` to the epilogue) is `char *ret = NULL;` declared
  first with one `return ret;`. To keep `ret` out of a frame slot, assign it on every path past the first test
  (`if (blk == NULL) ret = NULL; else { ...; ret = c; }`) so it does not cross the calls (MemMgr_Malloc).
- **Two registers for one variable's reads**: a pointer walk whose first read sits in one register and the loop's read
  in another (`mov.l @r11,r2` then `mov.l @r3,r1` in the loop) reads into two variables (`n = p->first;` and `m =
  c->next;`); one variable gets one register for both (MemMgr_Malloc's `sMemMgr_Link`).
- **Parameters spilled only after the argument checks**: incoming `r6`/`r7`/stack arguments tested in place and stored
  to their spill slots past the last check (`mov.l r6,@(28,r14)` in a `bra` slot) are locals copied from the
  parameters once the checks pass (`buf = bf; fill = fl; tok = t;`), declared in slot order (PDI_ParseLines).
- **Stack arguments copied to frame slots at entry**: stack-passed pointer parameters loaded from the incoming area
  and stored to new frame slots in the prologue (`mov.l @(52,r14),r1; mov.l r1,@(4,r14)`) where ours reads the
  incoming slots where used are reference parameters (`int &p3`), not pointers (`CAudioChannelContext::getChannel`).
- **Field address built in a scratch register, not in the dead parameter's**: the firmware has `mov r8,r1; add #26,r1;
  mov.w @r1,r6` in a switch arm where ours has `add #26,r8; mov.w @r8,r6`. The parameter is a reference
  (`const SLightEvent &e`), not a pointer. Reordering cases, accessors and sub-struct refs don't help (car `0887227c`).
  For `self` the same shape (`mov.w K,r8; add r9,r8` against ours `add r1,r12`) means the function is a member
  function and `self` is `this` (car `0887ea98`).
- **`movt`/`negc` truth value tested without `extu.b`**: the condition comes from an inline function returning `int`
  (`int isRunning() const { return running != 0; }`, `return which == -1 || which == g;`). A `bool` return, a
  `bool` local or a plain `||` in the `if` zero-extends the QImode result first (car `08874724`).
- **A destructor call per exit path**: when each `switch` arm, the `default` and the failed guard end in their own
  `CHBTrace` destructor call (`bra` to the epilogue after it) instead of one shared call, the arms end in `return`,
  `default: return;` included, and the guard wraps the body (`if (ok) { ... }`) so its exit keeps the last copy
  (MMI3GApplication `sendAuxTimer`).
- **Virtual call on `this + N` through the vptr**: when the original loads the vtable from `@(N,rThis)` and calls
  slot k with `this + N`, a member object at N gets devirtualized into a direct `mov.l X,r1; jsr`. Make the class a
  second base (a polymorphic first base of size N in front of it) and call the method on `this`
  (MMI3GApplication `SQueryOwner::onAdbState`).
- **`const` on an extern global moves its load**: a `const int` global's load can be scheduled differently from a
  plain `int` one, around neighbouring `sts mach`/`sts macl` and stores. When only that load sits in the wrong slot,
  declare the global without `const` (a second name for the same symbol is fine).
  The same goes for a pointer global and the delay slot of the first call: when the firmware has a parameter's spill
  store in the slot (`jsr @r1; mov.l r6,@(4,r14)`) and ours pulls a register copy from the prologue instead, the
  global loaded between the store and the call is `T *const g`. The delay slot pass moves a store back over an
  unchanging load only (three `CRouteManager` functions with `navMarkLog->mark(...)` as their first statement).
- **Stack parameter copied to a local slot at entry** (`mov.l @(32,r14),r0; mov.l r0,@r14`, read from there later):
  the parameter is `const int x` in the definition. A plain stack parameter is read from its incoming slot.
- **Result pointer stored through before it is spilled** (`mov.l r10,@r6; mov.l r6,@r14`, ours the other way round):
  the parameter is `int *const result`. Its spill slot is unchanging, so the store through it need not wait.
- **First loop test against a zero of its own** (`mov #0,r12` at the function start or `mov #0,r2` right before
  `cmp/ge count,r12`, and the counter starts from another `mov #0`): an older variable holds 0 there and is used again
  after the loop, typically a result preset to zero (`int isStored = 0; ... for (i = 0; i < count; ++i) ...;
  isStored = store(...); if (!isStored)`). cse puts `i` in the class of that variable and keeps as canonical register
  the one whose last use comes later, so the copied entry test `i >= count` reads the old variable; `0 >= count` is not a
  valid compare, so the constant never replaces it. A zero used only as the start value or passed on the stack later
  does not do it: the first loses the canonical place to `i`, the second stays live to the end and gets no register.
- **A frame address built in two steps** (`mov #4,r4; add r14,r4; add #4,r4` where ours has `mov r14,r4; add #8,r4`):
  the address of a member of a local was a pseudo of its own, set in another basic block than its use, and the call
  adds the base class offset to it. Bind a reference to the member before the loop (`CLaneList &list = lanes.m_lanes;`
  ahead of the `for`, `list.append(entry)` inside): cse forgets the pseudo at the loop label and combine does not cross
  blocks. With all callee-saved registers taken the pseudo gets no register and reload rebuilds it from its equivalence
  at the use, in the `mov #N,rX; add r14,rX` form. Declared inside the loop body the two offsets are folded.
  A found flag set before `break` and tested as `if (!found)` behind the loop is likewise a zero of its own for the
  entry test when it is declared after the last call before the loop.
- **An address computed again behind conditional blocks** (`this + 144` built for the base constructor and once more
  for calls after two `if (x) send();` blocks, where ours keeps the first value in a saved register): cse did not carry
  the value that far. Its path skips a conditional block and goes on (`-fcse-skip-blocks`), but ends at a loop end note,
  and sched2 moves nothing across one. An empty `while (0) { }` leaves such a note: put it where the later code starts
  being scheduled (here inside the second block, behind the `if` and before the destructor of the block's local, since
  the constant of the new address is loaded ahead of that destructor call). `do { } while (0)` leaves no note.
  `-fno-cse-skip-blocks` also separates the two but stops the sharing between the conditional blocks themselves, which
  shows up as other constants kept in registers.
  Behind a `new` in a member initializer (the null check of `-fcheck-new` is such a block; the member's address is
  formed before the call and again for the body) the note goes into an inline helper: `static inline T *create(H *h)
  { T *p = new T(h); while (0) { } return p; }` and `m_p(create(this))`. A loop at the start of the body is too late when
  a later initializer already reads the member. Stores in the body then address the members from `this`
  (`m_info.m_length = 0`), not through a reference to the sub-object.
- **Virtual call on a local object**: GCC 3.4 calls a virtual on a local object (or a reference bound to it)
  directly. When the firmware goes through the vptr of a stack object, call it through a pointer:
  `T obj = f(); T *p = &obj; p->method();`.
- **Constant loaded before a spilled base's spill store**: when `self + 64` is spilled right after its `add` and the
  original loads the stored constant only after that spill (`mov.l r2,@(r0,r14); mov #1,r1; mov.l r1,@(12,r2)`), the
  fields behind the base are a nested struct reached through a named pointer: `S *st = &self->state; st->f = 1;`.
- **Calls in the arguments of a call with stack arguments**: where the firmware makes the argument calls first and
  only then `add #-N,r15` and the cheap arguments (`this+48`, a global load), the original held the call results in
  locals (or an inline helper's locals) before the call; written inline, ours adjusts the stack and computes the
  cheap arguments first. The stack pop after such a call also tells the form apart: a pop right after the `jsr`
  is the call returning through an inline helper, a pop after the result's store is the call written out in the
  function (`handleBapParkingSystemCapabilities`).
- **A constant in `r0` where a sibling statement uses `r1`**: `mov #1,r0; mov.l r0,@(4,r12)` for one of two
  identical `if (...) x = 1;` stores was the constant shared with an earlier `self->received = 1`: cse keeps one
  pseudo for both, it gets no hard register over that range and reload puts it in `r0`. A local `int one = 1;` used
  by both stores reproduces it (`processStatusACC`).
- **`pos == a || ... || pos == f` as `movt`/`or` pairs**: the firmware tests six positions as three
  `cmp/eq; movt; cmp/eq; movt; or; tst` pairs where ours folds neighbouring constants into ranges (`add #-4;
  cmp/hi`). The constants were arguments of an inline helper (`isPos(pos, -1, 3, 4, 5, 6, 7)` returning
  `pos == a || pos == b || ...`): the 3.4 tree inliner passes them as variables, so fold has no constants to merge
  (`processStatusSIA`).
- **A base register for a struct tail** (`mov r14,r13; add #68,r13` once, then `@(0..36,r13)` stores for fields
  past the `mov.l @(60,rN)` range) where ours rebuilds the address per store or bases it on the first field written:
  a pointer local to the tail's first member, `int *z = caps.zone;` with the later fields as `z[8]`, `z[9]` (MMI3G
  climate capabilities).
- **`a && b` stored as 0/1**: `mov #0,r2` in the first test's `bf.s` slot and `mov #1,r2` after the second is plain
  `x = (v & m) == m && (w & m) == m;`; the same with `? 1 : 0` sets 0 at the join instead.
- **A `pos == -1` result kept across two `pos == -1 || pos == N` blocks** (`movt r12` in one test, `or r1,r12` in
  the next) where the original recomputes `cmp/eq #-1` and has a register to spare: cse's skip-blocks path jumped over
  a straight-line body. A branch in that body at cse time stops it, even one combine folds away later:
  `int off = (propByte(p) & 1) ? 1 : 0;` compiles to the same `and #1` (car processStatusLDW). The freed register
  can decide which long-lived pointer gets spilled.
- **`this` spilled from the prologue on although it has the most uses**: check `;; N conflicts` for the pseudo in the
  `-dg` dump. If it lists every hard reg r8-r13, local-alloc gave block-local pseudos crossing calls all callee-saved
  registers in one long straight block. An inline helper's parameters do that (`bit(p, n)` keeps `p` and each shift
  count as user variables); writing the expression out per statement frees them (car processStatusBordcomputer).
- **Call result copied or stored before the argument pop** (`mov r0,r9; bf.s; add #4,r15`, or the store ahead of
  the `add #4,r15` that lands in the next `jsr` slot) where the same call through an inline helper gives the pop
  first: the inlined `return` jumps to a label, which flushes the pending pop before the result is copied. Write that
  one call out directly, with the arguments in locals so they are still evaluated before the stack slot is made:
  `(bits = f(p), e = g(p), dispatch(&m, 29, bits, e))` (car processStatusInteriorLight, processStatusDoorLocking).
- **A struct member past the displacement range stored through `add rC,rB; mov.l r0,@rB` and read through
  `@(r0,rC)`, with the base loaded before the value's call**: the original reached the member through an inline
  accessor returning a reference (`m_listener->caps().numberOfDoors = ...`); the plain member path splits the offset
  into a base add and a displacement instead (car processStatusDoorLocking).
- **`not r0,r0; and #1; tst` before a `? 0 : x`**: the negated bit kept as a value, `int no = ~v & 1; y = no ? 0 :
  x;`; written inside the condition, fold turns it into `and #1; tst` with the arms swapped. Likewise `and #32; tst`
  where a direct `(v & 32) ? x : 0` gives `shld`/`and #1`: put `v & 32` in a local first.
- **A pointer argument (`this + 36`) held in a callee-saved register across an argument's call**, where the
  original builds it straight in `r5` after that call: the call argument was a local, `unsigned char e =
  propByte(p); f(&m, e);`. The same local also decided which of `this` and `&m` took r12 and r13 when both were
  long-lived (car processStatusUnitMaster). Likewise a `const int &` argument whose `mov #1,r2` and stack store come after the
  vtable load is a literal bound to a temporary (`l->update(1)`), not a named local (car processStatusACMaster).
- **A stack argument's call made before the register arguments are set up** (the `propByte` call ahead of a
  reference temporary's `mov.b` that the register arguments need): register arguments are expanded before stack
  arguments, so a call inside a stack argument comes after them. The original computed that argument into a local
  first, `int available = propByte(p) == 0; f(id, bits, state, &cap, available, 1);`; an `a && b` local still gets
  its own stack slot there (car Kombi processStatusCapabilities).
- **One byte slot shared by `const unsigned char &` calls**: an `unsigned char state` local gives one frame byte every
  by-reference call reuses; an `int state` makes a new temporary per call.
- **Loop written out once before itself**: `mov rP,r9` before the loop label and the same value reloaded into r9 in
  the back edge's delay slot (`bra L; mov.l @(20,r14),r9`, L at the `add` after it) is a loop whose first iteration
  is written before it: `last = p + off; ...; while (last->next != 0) { off = last->next; last = p + off; ... }`.
  Crossjumping merges the two copies' tails (MemMgr_GC).
- **An `if` body laid out before its test, indexing with a zero register**: `bt.s back; mov #0,r3` to a block
  above that computes `targets[r3]` with a shift and stores `r3` (where ours folds the index to 0) is a one-entry
  search loop, `for (i = 0; i < 1; i++) if (e->t == s->transports[i]) { ...[i]...; s->tgt = i; break; }`: the
  body sits before the test and cse does not carry `i = 0` into it (sml_TransportEvent).
- **A pointer the original uses in place where ours copies it** (`mov r12,r8` at a case's top): a typed local
  `t = data` gets its own pseudo; casts on the one variable (`((struct T *)data)->len`) keep it (AC75_HandleLine).
- **A pointer computed into a temporary and copied**: `mov.l @r8,r2; add r11,r2; mov r2,r8; mov.l @(8,r8),r1;
  add #12,r2` is `c = (char *)p + b->next; b = (MemBlock *)c; c += 12; *b->ref = c;` where `c` outlives `b`. cse
  makes the longer-lived pseudo the head of the copy's class and then reverses the copy (`b = p + next; c = b`), so
  `c` needs a reference after `b`'s last one: reuse it where the loop recomputes `b` (`c = (char *)p + off; b =
  (MemBlock *)c;`), or use an existing long-lived local such as the loop flag (`c = p->first + (unsigned int)p; b =
  (MemBlock *)c;`, MemMgr_GC). An offset added to a pointer that cse knows as `base + k` (`blk = bp->base` after
  `bp->base = bp + 16`) folds into `bp + (k + 12)`; `c = (char *)blk; c += 12; *ref = c;` keeps the `add #12` on
  the pointer's own register (MemMgr_Malloc).
- **Far fields loaded through `@(r0,rB)` with the index stepped by `add #16,r0`/`add #-4,r0`**, where ours adds
  `#124` to the base and uses displacements: each field is read through an inline accessor returning a `const int &`
  (`int v = b->valueRef();`). A `const long long &` accessor gives the firmware's `add rB,r1; mov.l @r1; mov.l
  @(4,r1)` (car `0885cae4`). The same accessor keeps `f == 3 || f == 2` as two `cmp/eq` tests with a reload, where a
  plain field (or a `switch`) folds into `add #-2; cmp/hi` (car `0886c6a8`).
- **A far field stored through `@(r0,rB)` and its address recomputed in every later arm**, where ours forms
  `rB + 0x2ad` once and reuses it: the store sits in each arm of the test that guards it, `if (o->f2a4 == 2)
  o->f2ad = 2; else if (o->f2a4 == 3) o->f2ad = 3; else goto out;`. The join after the arms starts a new cse block,
  reload legitimizes each store with the `r0` index and crossjumping merges them (obex_srvSendDone).
- **A store at an `if`'s join through a copy, not the pointer it copies** (`mov r3,r13` in the test's delay slot,
  then `mov.l @(16,r14),r3; mov.l r3,@(8,r13)` past the block): cse skips the `if` block (`-fcse-skip-blocks`) and
  at the join replaces the copy by the head of its class, the pseudo with the latest last use. A local reused after
  the loop (`c = (char *)blk + 12; ret = c;`) is that head; the skipped `c += 12` drops it and the inline's result
  takes over. `ret = (char *)blk + 12;` leaves `blk` the head (MemMgr_Malloc).
- **Argument copies of an inline in the wrong order** (`add #8,r5` before `mov r13,r6`): the helper's parameter
  order sets them; `Link(p, b, &off)`, not `Link(p, &off, b)` (MemMgr_Malloc).
- **A loop variable spilled where ours keeps it in a free register** (`best` at `@(40,r14)`): find the block-local
  temporaries that hold the remaining registers over its life in the original (`p->first` in `r1`, `*off` in
  `r7`). A field read several times in one block (`b = p + p->first; g = p->first - o; cur = p->first;`) is one
  block-local pseudo where a named local carried into the loop is global; `register unsigned int o __asm__("r7");`
  pins the other. `cur = cur + b->size; cur += 12;` adds into `cur`'s own register, `cur = cur + b->size + 12`
  into a temporary tied to the load (MemMgr_Malloc).
- **A null pointer returned as itself**: `mov rP,r1` ahead of the null test where ours has `mov #0,r1` is `ret = 0;
  if (p == NULL) { ret = (int)p; } else { ...; ret = 1; } return ret;`. An early `return 0;` or `return (int)p;` is
  folded to the constant. A parameter copy the original makes after a field test (`mov r10,r11` in that test's
  delay slot) is a local `pp = p;` at the top of the `else`.
- **A loop address recomputed from the counter**: `mov rF,r1; sub r0,r1; add #10,r1` every iteration where ours
  strength-reduces the address into its own decrementing register is a pointer local set twice in the body,
  `unsigned char *s = f - j; s += 10; *s` (Psc_HandleFrame). loop.c only takes a register set once as a giv; a
  single expression (`f[10 - j]`, `(f - j)[10]`, `s = f - j; s[10]`) is one giv with benefit 8 against an add cost
  of 4, and reduced: the `-dL` dump lists it as `Giv ... mult (-1)`.
  An indexed load `mov.b @(r0,rI)` with the base copied to r0 each pass (`mov r9,r0` in the `bf.s` slot) and an
  up-counting `cmp/ge` is the same shape: `unsigned char *q = d; q += i; *q` (ndr sensor message writer).
- **Initialization point**: initializing a flag/accumulator (`int flags = 0;`) at the top of a function can force a stack spill if earlier code uses all scratch registers; assign it right before its block instead.
- **`tst; subc; add #1` count**: `count += (v < -t) | (v > t)` and `!= 0` forms give `or` and `negc` with a `-1` register; the original's `or; tst; subc; add #1` is `if ((v < -t) | (v > t)) count++;` (libsse range_stats). Which of two running extremes sits in `r0` follows declaration order: `min = p[0]; max = p[0];` put the first load in `r0`.
- **`bool` flags keep an `||` chain as branches**: `int ret = 0; if (a || b || c) ret = 1;` over `int` locals folds
  to `or` into one register and a single `tst`; the original's `tst; bf.s` per flag are `bool` locals (a callee
  returning `bool`, stored without `!= 0`), which fold_truthop leaves alone. The same type change moved the
  callee-saved register between two flags that 720 declaration orders did not (`CAudioMixer::verifySoundMode`).
  A `negc` result passed without `extu.b` is an `int` parameter, not `bool`.
- **Bitwise `|` / `&` vs `||` / `&&`**: `tst; movt; tst; negc; or; tst; bt` is a non-short-circuit `(a == 0) | (b != 0)`, not `||`. fold decides which `||`/`|` survive: `x || y > 0` with a comparison on the left and a plain local on the right becomes one `|` (fold_truthop, BRANCH_COST 2), `(x == 0 | v)` becomes `x == 0 ? v | 1 : v` and branches per operand, and `x == 0 || v || y > 0` keeps `movt; or; tst; bf` before a separate `cmp/pl` but tests `v != 0` with `negc`. `(z | v) || y > 0` with `z = x == 0` in a local evaluates both sides (fold_truthop, both operands simple); a non-simple right operand keeps the `||` branch: `(0, y) > 0` (bt_lnkRelease).
  A plain local on the right that must stay in a register (`m_19c && powerState != 5` branching per operand with
  `powerState` in r11) becomes non-simple with `(void)&powerState;`: fold_truthop sees an addressable decl and
  keeps the `&&`, purge_addressof later puts the local back in its register (MMI3GApplication
  `COnOffFSMHandler_normalMode.cc`).
  An address-taken parameter does the same for a chain: `either(s == 9, s == 3) || s == 43 || s == 41 || s == 42`
  on the parameter `s` (bound to a `const int &` elsewhere) keeps `cmp/eq; bt.s` per test, where a plain local
  merges `43 || 41` into `movt; or; extu.b`. An inline `is(s, 41)` helper also stops the merge, but branch_prob runs
  before combine and sees `tmp != 0`, so the tests get no opcode prediction (50% in `-dd`) and dbr fills their slots
  from the target. A value stored after calls from a register (`mov.l r9,@(r0,r10)`) while the other uses reload the
  parameter is a plain copy `int state = s;` used only there (`COnOffFSMHandler_processEvent.cc`).
  `mov #-1,r1; tst rX,rX; negc r1,r1; and rRet,r1; tst r1,r1` with `rRet` a 0/1 `ret` is `(p->x != 0) & (ret == 1)`:
  combine drops the `== 1` because `ret` only ever holds 0 or 1, and the operand order picks which register `and`
  writes (`(ret == 1) & ...` gives `and r1,rRet`; DataAccess_Call_PhoneBookCancelCB).
  `tst; movt r1; and r8,r1; tst r1,r1` on a 0/1 flag is `(ref == 0) & (flag != 0)`: a bare `(ref == 0) & flag`
  becomes `ref == 0 ? flag & 1 : 0` and branches first (io-media-nvidia spatial direct).
  That rewrite is fold's `fold_binary_op_with_conditional_arg`, done at parse time for any comparison operand, and
  casts of the comparison fold away with it. A statement expression hides the comparison from fold:
  `while (ret & ({ k < 8; }))` keeps `cmp/hs; movt; and rRet,r1; tst` where `ret & (k < 8)` gives `cmp/hi; bt.s;
  and #1` (DmlMgr_GcfMsgMgr_SysCallRegisterDmlServiceCB's service loop; an inline `lt8(k)` does the same).
- **`extu.b` before testing an or of chars**: `or; or; extu.b; tst` on `unsigned char` locals is
  `a == 0 && b == 0 && c == 0`: fold_truthop merges it into an or in the char type. `(a | b | c) == 0` is an `int`
  or and needs no extension (PanaYGFD `updateWithNewMechanism`).
- **A narrow constant taken from a variable's slot**: a `mov.b @(r0,r15)` from a spilled `int` local known to be 0
  where the original has `mov #0` is cse using the local as the zero class's canonical register (a pseudo that
  outlives the cse block wins). Taking the local's address (`(void)&ret;`) keeps it out of the class during cse, but
  the purged ADDRESSOF pseudo spills to a slot without MEM_EXPR, which changes sched2 dependences on that slot.
- **A GOT or field reload after a join**: when the original reloads a `__udivsi3_i4@GOT` address or a field that
  ours takes from an earlier register, the earlier computation sat in both arms of an `if`/`else` and crossjumping
  merged the copies back at the join: the join label then starts a new cse block (`GCFMem_GetMemBlock`'s
  `m->rd = (rd + cap + len) % cap;` in each arm). Reusing one local for a later value (`thr = (thr + ...) / b * b`)
  gives both values the original's register.
- **Two identical functions back to back** (same size, same pool, one maybe unreferenced) are a C++ constructor's
  base and complete copies: write a real constructor and `.set` both `FUN_`s to its `C2`/`C1` symbols. Zeroing
  64-bit fields with `r2:r3` pairs scheduled like the original came from `{int, int}` struct copies of a local
  `{0, 0}`, not `long long` stores, whose alias set lets the scheduler reorder them (`nv_h264_decode_c_ctor.cc`).
- **Copy constructor ahead of a field load in one call** (3.4 C++): `T key(msg.m_id, 0, msg.m_sender)` with a class
  argument (by value, or a `CHBAddress(...)` temporary bound to `const &`) loads `m_id` into a callee-saved register
  before the copy constructor's `jsr`. The original copies first and reloads `m_id` after it: the class value comes
  from an inline accessor returning by value, `T key(msg.m_id, 0, msg.sender())`. A named copy declared first gets
  the order but takes the lower frame slot (MMI3GApplication `audio/CSPHSoundStub.cc`).
- **Case bodies in address order**: GCC 3.4 emits a `switch`'s case bodies in source order, not label order; write
  the cases sorted by their jump-table targets (`CSPHSoundStub.cc`, 41 cases).
- **`tst; subc rX,rX; not; and`**: ce1's store-flag mask on `if (test) x = 0;` (x keeps its old value otherwise), `x &= -(!test)`; `and #1` when x is known to be 1 (`ret = 1; ... if (memcmp(...) == 0) ret = 0;`, sdap_uuidCmp; `if (i == 2) l = 0;`, btlink_infoOpen). No `!= 0` or `?:` spelling gives it (those expand to `negc` with a `-1` register). The THEN block must belong to one test: a `default: return ret;` in the same switch shares the join with the other cases' `ret = 0` blocks and ce1 converts none of them (`0 IF blocks converted` in the `-da` `.ce1` dump).
  `tst; subc r1,r1; add #1; neg; and` for the same `if (test) x = 0;` is ce1's raw sequence left uncombined, i.e.
  the conversion ran in ce2, after combine: the THEN value is a constant only after cse2/combine, e.g. `x = ret ==
  0;` with `ret` known to be 1 on that path (avrcpdev_write's RELEASE branch, where `x = 0` gives `not`).
  The branch the mask replaces (`bf.s` with `mov rV,rX` in the slot, then `mov #0,rX`) is `x = v == -1 ? 0 : v;`
  into a fresh variable: the else value is not `x` itself, so the mask does not apply (srv-hddmgr prefix add).
- **A far global field as `mov.l sym,r1; mov.w #off,r0; mov.l @(r0,r1),rN`** where ours folds `sym+off-56` into the
  pool and loads `@(56,r1)`: read it through a local `T *mgr = &global;` (srv-hddmgr mount loop).
- **Constant kept across a call for a switch tree**: a `cmp/gt rN,r0` against a callee-saved register that an earlier
  `mov #12,rN; mul.l` (an array index) loaded, with one case body storing `rN` and another storing `r0`, is cse's path
  reaching the switch from the multiply: raise `--param max-cse-path-length` until it does (avrcpdev_write 4 to 5),
  then order the case labels by the original's body order (each case's body, even when two store the same value).
- **`break` block inline vs after the loop**: loop.c (`find_and_verify_loops`, the `.loop` dump) moves a loop's `x = 5; break;` block to a barrier at the depth of the exit label, e.g. the one after a later `return`. The original keeping it inline before the increment means no such barrier: nest the rest under `if (ret == 0) { ... }` instead of `if (ret != 0) return ret;` (bths_deinit, hsp_deinit, sppcrd_deinit). `-fno-loop-optimize` confirms the pass.
  The move needs a conditional jump right before the block (no label between: a branch inside the block, even with
  identical arms that crossjumping later merges, keeps it inline) and a barrier at the target's loop depth before
  or after the target; with nested-`if` argument checks that all fall to a final `return` there is none before an
  outer loop, and `if (last check) goto ok; return ret; ok:` supplies one. The move changes more than layout: a
  block left in the loop gets its own givs for `p + i + 1`-style stores and lengthens the loop, which stops loop.c
  hoisting a constant used twice in it, and both shift register allocation (libpdiparser `ScanQpFold`).
  The same holds for a failure path: an alloc loop whose limit `7` and call address the original reloads per pass
  (ours hoists both) had its free loop and `state = 5; return r;` written inside the failure test, not behind a
  `goto` after the loop (io-media-nvidia `nv_spu_render_open.cc`, 24 to 12). Conversely, a draft carrying
  `-fno-loop-optimize` whose original loads call or global addresses into callee-saved registers in the prologue
  and calls through them inside the loop had loop.c on (`nv_spy_run.cc`, 154 to 137 without the flag).
  To keep a `return` block in the loop without a branch inside it, write the exits as one chain with a shared
  return after it, `if (a) {...} else if (b) {...} else {...; return 0;} return 1;`: each arm then ends in a jump
  to a label inside the loop, which is never moved, and jump threading later points it at the return label. To
  get the move for a `break` block at the end of an arm, the insn after its jump must be the target of the test
  before it: `if (x > 3) {...; break;} continue;` leaves a bare forwarder that cleanup_cfg threads to the loop's
  continue label, so nothing moves; `if (x > 3) {...; break;} y = 0; continue;` moves it, and dbr puts `y = 0`
  in the test's slot. The block lands on the last barrier at the outer depth before the loop's exit label, e.g.
  the `else` arm's jump of `if (!named) {...; i = 0;} else i++;` before the loop (`bf.s; add #1` and a `bra`
  around the moved block); with `i++;` before an `if` there is no barrier there and it goes before an earlier loop.
- **Giv pairs per written expression**: loop.c never combines `DEST_REG` givs whose register is used once
  (`combine_givs`), so every written `p + i + 1` / `n - i - 1` stored at an exit is its own reduced pair, even
  with identical expressions. Count the original's pairs in the loop bottom's `add #1`/`add #-1` (registers and
  frame slots) and write that many expressions; arms with identical stores each add a pair.
- **Inline parameter order**: an inlined helper's parameter copies are emitted at its entry in declaration order,
  so the last parameter's pseudo is born a few insns later. Moving a long-lived pointer parameter (`len`) last
  shortened it enough to outrank a giv pair at `-Os` and take a register (libpdiparser `ScanQpFold`, 736 to 752
  against 754/740); the callers pass the arguments in the new order. In a large function with many inlined helpers
  this is a strong lever on its own: a greedy sweep moving one parameter (or one local declaration) of one helper
  first or last per round, keeping the best, moved PDI_ParseLines from 3153 to 3506 matched lines.
  The copy order also decides conflicts: a copy `w' = w` emitted while the outer `left` is still live (its own copy
  comes later) conflicts with `left`, so the two can't share a register. When the original copies into a register
  the caller's value just vacated (`mov r6,r12; mov r5,r8; mov r11,r6`), move that parameter after the ones whose
  register it reuses (StarRec_utf8vsnprintf, 19 to 7 aligned lines). The greg dump's `conflicts:` lines show it.
- **Flag updates on a copied flags byte**: `mov rF,r0; or #4,r0; mov.b r0,@rP` (the original) after an earlier `f = l->flags;` is `l->flags |= 4;`: cse reuses `f` for the load and the result gets its own pseudo. `l->flags = f | 4;` ties the result to `f`'s register (`mov #4,r1; or r1,rF`, obex_linkConnect, obex_linkEvent).
- **A tested value loaded again for its use**: `mov.l @r14,r1; tst r1,r1; bt.s out; mov.l @r14,r4` (the use's
  load in the slot) where ours tests and uses one load is a volatile read in the test only: `if (*(struct T *volatile
  *)&obj == 0) break;`, the other accesses plain. cse records no equivalence for a volatile MEM, and unlike a
  barrier asm nothing stops dbr from filling the slot (sVCard_OppObject_ClearAll; `in->len <= in->pos` in
  sml_b64Encode reloads both fields the same way).
  With a far field the volatile test also keeps its address in a register (`add r1,r6; mov.l @r6,r1; tst`, the use
  `mov.l @r6,r6` in the slot), since combine won't fold into a volatile MEM: `static inline int testError(const int
  &e) { return *(const volatile int *)&e; }` in the test only (`COnOffFSMHandler_persistenceData.cc`).
  A field reload after a store that sched2 still moves freely (the store's constant scheduled late, its priority
  low) is the same: strict aliasing and a volatile read of only the reloaded pointer
  (`*out = (*(cg_ent *volatile *)&c->v)[i].p;`). `-fno-strict-aliasing` keeps the reload too, but makes the store
  feed it and every frame load, which raises the store chain's priority (io-media-nvidia `conn_cache_get.cc`).
- **A sub-struct base built before a call**: a `mov.w` constant below the field's offset (`vc + 0xfc` into r8, then
  `@(32,r8)` for the field at 0x11c) where ours loads `@(r0,vc)` with the full offset is a pointer local taken
  before the call: `MutexWait((q = &vc->opp)->mutex)` with `q->list` for the later calls. The original rebuilding
  that base mid-loop is a second `q = &vc->opp;` there. Comparing the sets of `mov.w` pool constants of both sides
  finds such spots.
- **A switch index in a later caller-saved register**: when the original keeps the index in r6 and ours takes r2
  (the first free one in the SH order r1,r2,r3,r7,r6), copy it to a local and clobber the skipped registers right
  before the switch: `unsigned int c = entry->category; __asm__ ("" : "+r" (c) : : "r2", "r3", "r7"); switch (c)`
  (DataAccess_Phonebook_PBEntryEvent). A `register ... __asm__ ("r6")` local does not stick.
- **A status set again where cse knows it**: a `mov #1` for `ret` the original repeats in an error arm (a branch
  delay slot, or a fresh `mov #1` for a later `num > 1` compare) although `ret = 1;` came before the tests is
  `__asm__ ("" : "+r" (ret)); ret = 1;` in that arm, and a bare `__asm__ ("" : "+r" (ret));` at the head of the
  block whose compare loads its own 1 (DA_vcExport_Key_SOUND, DA_vcExport_Key_ORG, VCExportEvent). The opaque
  belongs in the arm: one on the first `ret = 1` stops dbr's backward scan, so the store before the first test
  stays out of the `bt` slot.
- **A bit test through `@(r0,rK)`**: `mov.w K,r1; mov rB,r0; mov #1,r2; mov.l @(r0,r1),r1; and r2,r1` (constant
  in rK, base copied to r0) where ours folds the offset is `(plus base k)` with k a pseudo: `int k; __asm__ ("" :
  "=r" (k) : "0" (0xf0) : "r0"); if (*(unsigned int *)((char *)m + k) & 1)` (VCard_GcfMsgMgr_Call_RecvAcceptCB).
- **A store-flag into a 1-bit field**: `cmp/eq #1; subc rX,r0; and #1` is `o->flag = -(x == 1);`.
- **One zero for several stores**: zero stores whose register and order the original fixes (one `mov #0` reused
  across stores of different fields) are a laundered local `int z = 0; __asm__ ("" : "+r" (z));` used by all of them
  (sPhone_Callback). The same launder keeps a zero store in an `if (x == 0)` arm off `x`'s register, which cse's
  jump equivalence otherwise substitutes for the constant (MMI3GApplication RGI `send`, 1 to 0).
- **Several zeros in different registers**: where the original fills some zero stores or arguments from one
  `mov #0` and others from a second, pin the odd one out, `register int e __asm__("r2") = 0;` (no asm statement),
  and leave the rest literal (MMI3GApplication `setDeviceIsReadyForPlayback`, 2 to 0). A `long long` field set to 0
  takes its own pair (`r1`/`r2`); the `int` zero stores beside it sharing a third register are one
  `register int z __asm__("r3") = 0;` stored by all of them, then sweep the store order (`onMediumRemoved`).
- **Generated constructors: retry the store order before anything else**: a branch-free constructor lifted in asm
  order often differs only in a run of field stores between two calls, where the scheduler moved one store past
  its neighbour (MMI3GApplication view constructors: asm order 20, 16, 0xe8, 24, 28, source order 16, 20, 0xe8,
  24, 28). Trying every single adjacent swap of the run is cheap and finds most of them; a far vptr store indexed
  through `r0` that the laundered offset does not give comes from `register int k __asm__("r0") = off;` declared
  at the top of the function (`tools/genctorexpr.py` tries both).
- **A store at `+128` as `mov.w #128,r0; mov.l r1,@(r0,r8)`** where ours folds it into `add #124` and `@(4,rN)` with
  its neighbours: index through a laundered offset, `int k = 128; __asm__("" : "+r"(k)); *(char **)((char *)self +
  k) = vtbl;` (a `register int k __asm__("r0")` also gives the indexed store but moves `this` to another register).
  Constructor zeros in three registers are a `long long` pair plus an `int`; a pair whose halves are stored far apart
  is one `long long` assigned last (MMI3GApplication ctor 0x8787640).
- **A destructor pair written raw**: D1 ends with a `jsr` to the base destructor and its own epilogue, D0 with the
  same body plus a tail `jmp` to `operator delete`. In C the D1 call becomes a sibcall: build D1 in a
  `-fno-optimize-sibling-calls` unit and D0 in the plain one (MMI3GApplication `media/CExtMedMultiDtorNosib.cc`).
  Vptr stores past displacement 60 that the firmware indexes through `r0` (`mov.w #0x154,r0; mov.l r1,@(r0,r4)`) come
  out that way from a plain `*(char **)(self + 0x154) = vt`; a second one at `+4` (`add #4,r0`) needs
  `register int k __asm__("r0") = 128;` and `k += 4` between the stores.
- **An inline field copy that loads two ahead** (`mov.l @(4,r5),r2` before the first store, stored after the third
  field): read that field into a local first and store it after the next two copies, `int a1 = s->m_a[1]; d->m_a[0] =
  s->m_a[0]; d->m_a[2] = ...; d->m_a[3] = ...; d->m_a[1] = a1;` (MMI3GApplication copy ctor 0x87d1d28). Copies into a
  constructed temporary that cse rewrites as `@(4,r8)` through the temporary's address register: call the
  constructor explicitly on a laundered `T *tp = &t;`, then pin the alternating temporaries to `r1`/`r2`
  (0x87757a8).
- **`mov.l rN,@(0,r1)` with `r1 = this + 64`**: store the member through `self->m_64.a`, not through a pointer
  local to the sub-struct (which gives `@r1`) (MMI3GApplication 0x87a6318).
- **A 64-bit compare in the wrong register pair** (entry halves in `r7`/`r6`, ours `r4`/`r3`): copy the field into
  a pinned `register long long id __asm__("r6") = e.fid;` and compare that (MMI3GApplication `onMediumRemoved`).
- **An error call with an empty slot**: `mov.l @rX,r4; mov.l msg,r5; bra; nop` in the original where ours fills the
  slot with the r4 load means the plain argument order: an asm before the call reorders the loads so the r4 load
  joins the crossjumped tail and dbr steals it.
- **A `bt` to a near `bra` with an empty slot** (ours fills it from the fall-through): the order of an earlier
  `if`/`else` sets which blocks dbr's liveness search finds. `if (state == 0) { ...; } else ret = 4;` left the slot
  empty where `if (state != 0) ret = 4; else { ... }` filled it, with the same code otherwise (MtagPlugin_Start).
  A far `bt` over `bra end; nop` whose slot ours fills from the target is `if (ret == 0 && f() != 103) {...}`, not
  `if (ret != 0) goto end; if (f() != 103) {...}`, which predicts the jump at exactly 50% (MergePlugin_Start).
- **`bf.s; <arg>; mov.l a,r5; bra; nop; mov.l b,r5` before one shared call**: two calls in an `if`/`else`
  (`if (ret == 0) f(x, a); else f(x, b);`) crossjumped after if-conversion; one call with `ret == 0 ? a : b`
  is if-converted to `mov.l a,r5; bt; mov.l b,r5` (MergePlugin_Start). A local set in each arm and passed once
  gives the same branches in a scratch register and a `mov r2,r5` at the call (SSSProcess `GDM_AppendValues`).
- **Callee-saved registers permuted around a call after an `if`/`else`**: a value set in both arms and used by one
  call after the join (`&m`, computed per arm) is a global pseudo with a long range that global-alloc ranks last.
  The call written in each arm (`nvma_rm_free(12, m);` / `nvma_rm_free(10, m);`, crossjumped back into one tail)
  makes it block-local, and local-alloc hands it r8 before global allocation runs (io-media-nvidia
  `nvma_rm_obj_destroy.cc`, 25 to 0).
  The same decides two parameters' registers: global ranks `msg` above `ocb` in a resmgr devctl handler, yet the
  original has `ocb` in r8 and `msg` in r9 because block-local call-crossing values in the case bodies (a constant
  set before a print and stored after it, `msg + 16` rebuilt per case) already hold r8 where `msg` is live and `ocb`
  is dead. With a `data = _DEVCTL_DATA(msg->i)` local those values are not block-local and `msg` takes r8
  (vdev-flexgps devctl, parked).
- **Two `mov #0` into different registers for the first and last word of a reply struct**, with the middle words
  stored from variables: `memset(&msg->o, 0, sizeof(msg->o))` before the field stores; flow drops the overwritten
  zero stores. The memset also moves the spill slots of the stored variables (vdev-flexgps devctl).
- **A global stored from a known-zero register in its own `bra` block** (`mov.l r11,@r1` beside the shared `mov.l
  r2,@r1` store): a store written in each arm of nested `if`s, `if (ret == 0) { ret = g(); if (ret != 0) s = 0;
  else s = 1; } else s = 0;`; `if (ret == 0) ret = g();` before one test merges them (DataBase_Start).
- **A loop's return block**: loop.c moves a loop exit's `return` block to the last barrier before the target label,
  so for it to land after an arm, that arm must end in a jump (an early `return ret`, btlink_devctl).
- **A moved exit block also moves reloads**: the block's reloads (SjLj code reloads `this` for every store) run
  where loop.c put it in the insn chain, so it turns reload's round-robin for the code after that barrier even when
  the final layout is identical; a block right before the loop puts the first reload after it in r0 instead of r3.
  `-fno-loop-optimize` with that block matching confirms it. Reach the exit through a label so nothing moves:
  `if (!failed(r)) goto keys;` and `continue; keys: x = 1; break;` at the loop end, or the exit as the else arm,
  `if (a || b) { ... } else { x = 1; break; }` (io-media-nvidia `nv_file_dvd_auth_open.cc`, 330 to 113).
- **A join block that inherits a reload**: reload forgets its registers at every label, so a block with two
  predecessors that still uses a reload register both of them set (`mov.l @(12,r2),r3` off the `sp + 64` base of the
  store before it) was written once per predecessor, each falling through from its own store, and crossjumping
  merged the copies after reload: `if (failed(r)) { if (!retry()) return r; } else { r = g(); if (!failed(r))
  break; if (!retry()) return r; }`. The `else` label also gives `g()` its own call-site store in SjLj code
  (`nv_file_dvd_auth_open.cc`, 113 to 9).
- **A reload repeated where ours inherits it**: two loads of one spill slot back to back (`mov.l @(56,r15),r9;
  mov.l @(56,r15),r8`) for two stores off the same spilled base mean reload lost the first register between them
  (a label, a call, or a write to it). To confirm, put `__asm__ ("" : "=r" (d) : "0" (v) : "rN")` (rN the
  inherited register, non-volatile so it doesn't block scheduling) between the stores; it is a diagnosis, not
  the source (io-media-nvidia NEDL ctor).
- **An out-of-line arm that reloads a spilled pointer the test just loaded**: bbro moves a fall-through `then` arm
  after the function body, but reload ran on the source order and inherited the test's register across the
  conditional jump. The original's arm started at a label: `if (c) goto app; ... return; app: ...` with the arm
  after the function's `return` (io-media-nvidia `nv_ts_section_packet.cc`, 29 to 0, after the sweep's pins that
  had approximated it were dropped: with the pins it stayed at 16).
- **`negc` then `and #1`**: `mov #-1,rK; cmp/eq #1,r0; negc rK,r0; and #1,r0; tst r0,r0` is a `!=` value masked
  in a separate statement, `g = st != 1; g &= 1; if (!g) ...`; `(st != 1) & 1` in one expression folds the `and`
  (io-media-nvidia `atapi_send_cmd.c`).
- **Volatile globals**: a byte the original stores early and whose `bra` delay slot gets the next block's load instead (dbr skips a volatile store) is a `volatile` object: obex_connected's `*(volatile unsigned char *)&obex_btState = ev;`. A dead store the original keeps (`o->mapped = 0;` before `o->mapped = 1;`) with the other field stores between them in source order is a struct of `volatile` fields (`nvma_rm_heap_create.cc`).
- **Byte stores sunk below independent insns**: a header byte store (`f[1] = len + 2`) the original issues late,
  after the next field's address and the following test, where ours issues it right away, is a store through a
  struct field (`h->len`, `h->type` with `h = (struct Hdr *)f`). `f[1]` and `*q` are both `char` stores with no
  MEM_EXPR, so sched2 keeps an output dependence between them that raises the first store's priority; two fields of
  one struct are proven apart (`nonoverlapping_component_refs_p`) and the store drops to the end (Psc_SendMsg).
  The reverse holds for direct fields: stores the original keeps in source order behind other field stores (where
  ours fill load stalls early) go through an element of a one-element struct array (`mgr->grp[0].x = 0`) or a
  `*mgr->name = '\0'` on a `char` array member (srv-hddmgr IoInit, Attach).
- **A field store kept ahead of a later one where ours swaps them across a `mov.w K,r0`**: the original's store
  goes through an inline `const int &` setter of a member object (`m_data.setShutdownInProgress(0)`); the inlined
  store has no MEM_EXPR, so sched2 keeps it in source order against the next field store and dbr fills the `bra`
  slot with the later one (MMI3GApplication `COnOffFSMHandler_normalMode.cc`).
- **Memory access ordered against a stack store**: a stack slot of a named local (also its reload spill) carries the
  variable as its MEM_EXPR, so sched2 proves it apart from fields and globals and hoists a load above its store. A
  load the original keeps behind such a store (a `char` guard byte after a spilled result, a field after a spill
  slot written twice) means the slot had no name: bind the value to a reference temporary (`const int &a = f();`,
  `const T &g = T(...)` for a struct passed by address; io-media-nvidia `nv_obj_start.cc`), or put the field in an
  anonymous union with a `char` member so it is in alias set 0 (`nedl_frame_in.cc`); `__attribute__((may_alias))` on
  the field does the same. A parameter's spill store issued before an independent `add` where ours issues it after
  is the same case: the store only wins the sched2 tie when a later field load depends on it (`nv_ts_put_audio.cc`).
  The other way round, a field store the original issues ahead of an independent constant load or `add` (ours
  delays it) gains priority from a later load of an addressed local that may alias it: `may_alias` on the stored
  fields, not `-fno-strict-aliasing`, which also reorders the NvPtr release (io-media-nvidia `nv_src_d_process.cc`).
  An inlined `memset`/`__builtin_memset` stores with alias set 0, so every later load (spill-slot reloads too, which
  have their own alias sets) stays behind its stores; typed stores of the same zeros let them pass.
  When the original lets a spill-slot reload pass the zeros but keeps a pointer field load and local stores behind
  them, zero through value-initialised 8-byte structs whose members have those types (`struct Z { clock *c; int
  i; }; z[k] = Z();` through a cast of the buffer): the struct's alias set holds its members' sets, the zeros still
  go out as `r10`/`r9` DImode pairs (io-media-nvidia `nedl_worker_idle.cc`). Union members and `may_alias` stay in
  alias set 0 like `memset`.
  A block behind a `memset` keeps all its memory ops in RTL order, so regrename's closing order for chains that
  end at stores is fixed too; a register pick that needs another closing order there has to come from the
  pre-rename registers (which chains are live or own which register), not from statement order
  (io-media-nvidia `nv_ps_stream_audio.cc`).
- **Zero-extension high word in r0 early**: an `add rB,rA; mov.l @rA` address where ours uses `@(r0,rA)` can
  mean r0 already holds a value set before the load. Expand sets a zero-extension's high word after the low
  load, so `t |= x` with a 32-bit `x` cannot put the zero there (io-media-nvidia `nvma_vip_next.cc`).
- **Frame access ordered behind a store through the parameter**: a frame slot load or store the original keeps
  after a store through the incoming pointer (`h->pollCpas = 0;` then the spilled counters), where ours schedules
  it first, means the pointer is a local copy of the parameter: `int f(struct X *d, ...) { struct X *h = d;`. The
  copy is emitted after `NOTE_INSN_FUNCTION_BEG`, where alias analysis no longer gives the argument register its
  base value, so `base_alias_check` cannot tell the store from the frame and sched2 keeps the order. It costs no
  code (MotHfp15_Poll, Hfp10Clcc_Poll).
  The copy also moves a pointer parameter's callee-saved register against another value's (the parameter in r12
  and a call result in r11 where the original has them the other way round, declaration orders and a named local
  for the result no help): `struct X *d = c;` at the top, every access through `d` (SSSProcess
  sAmxOutputChannel_CbGetNodeState, 8 to 0).
- **A local struct's field reloaded after every store through a parameter**: where the original re-reads a word of a
  local message (`mov.l @(4,r3),r0` per bit-field, `r3` = `&msg + 16`) and ours loads it once, the reads go through a
  pointer local that is set twice (`struct S *s = 0;` at the top, `s = (struct S *)&m->f;` in the arm): a pseudo set
  more than once has no base value, so the stores through `d` may alias it (SapDrv_Process).
- **Stack stores issued before a call's argument load**: sched2 gives a literal argument load (`mov.l t,r4`) a
  higher priority than stores ahead of the call, whose dependence on it costs nothing. The original storing first
  had a block boundary there: `__asm__ volatile ("");` after the stored values' assignments. The barrier also holds
  back the call-address load the original issues before the stores; load it into a function-pointer local pinned
  to the original's call register before the barrier (`register int (*tv)(...) __asm__ ("r9"); tv = f;`, the
  calls through `tv`; unpinned it swapped registers with a base pointer). RcssMsgReceive_PowerState.
  A spilled loop counter stored before the limit reload, with an unfilled `bt` at the bottom test, is the same
  barrier in the increment: `for (; i < e->last; ({ i++; __asm__ volatile (""); }))` (ATResp_CPBRSet, whose
  `buf[0] = 0` before it also needed its zero pinned to `r0`).
- **Argument move before the call-address load** (`mov r8,r4; mov.l f,r0` after an earlier call, ours the other
  way): the load outranks the move (latency 3, both output-depend on the previous call). Pin the argument and fence
  both sides: `memset(...); __asm__ volatile (""); { register int a __asm__("r4") = fd; __asm__ volatile ("");
  *p = f(a, ...); }`. Without the first barrier the second one raises the priority of the prologue's `mov r4,r8`.
  A global result kept in a callee-saved register (`mov.l &g,r9` before the first call, every access `@r9`) is an
  `int *p = &g;` local used for the stores and tests (read_medialauncher, proc_scriptlauncher).
- **`&local` argument computed before the first argument's move** (`mov r14,r5` in the previous branch's slot, the
  call-address load, then `mov rN,r4`, `add #8,r5` in the `bsrf` slot; ours moves `r4` first): an address-taken
  scalar is an ADDRESSOF pseudo, so `&local` stays an rtx until `load_register_parameters` and is set after `r4`.
  Pin it: `register T **p __asm__ ("r5") = &local; f(a, p);` (libscp_core `HostAgent_Init`). A one-pointer struct
  or a `RegfItem **p = &local;` copy does not move it; an `__asm__ ("" : "+r" (p))` does but keeps the `add` out of the slot.
- **An inlined helper's parameter copy read back from its spill slot only from some step on**
  (`mov.l r9,@(16,r14)` at the helper's entry, the first steps through `r9`, later ones `mov.l @(16,r14),rN`): cse2
  replaces the copy along paths of at most 9 taken branches from each block start. Each step written as its own
  `else if`/nested `else` block takes one branch, an `||` chain none, so the split shows which form the original had
  (`HostAgent_Init`'s config reads). Count with `-da`: `;; Processing block from A to B` lines in `.18.cse2`.
- **Constants in a higher register while an inline memset's DImode zero (`r1:r2`) is live**: `mov #4,r3` with the
  stores interleaved into the memset's, where ours reuses `r1` after it, is a pinned local set before the memset:
  `register long t __asm__("r3"); t = 4; tv.tv_sec = t; t = 0; tv.tv_usec = t; FD_ZERO(&rfds);`. No statement order
  or initializer gives it (wait_medialauncher, proc_scriptlauncher).
- **A call-address load the original issues early among stack-argument stores** (`mov r14,r1; mov.l f,r0; add
  #16,r1` against ours with the load after the stores): the store chain outranks the load in sched2 because a stack
  store may alias the reload of a spilled pointer parameter after it (`mov.l @(20,r14),r1` for `*p`). Declaring that
  parameter `T *const p` in the definition makes its pseudo and spill slot `RTX_UNCHANGING_P` (`maybe_set_unchanging`
  does it for `PARM_DECL`s only), alias analysis drops the dependence, the priorities tie and the load goes first.
  It costs no code; a `const` local does not get the flag (sDD_AnalyzeKeyPhoto, 4 halfwords to 0). Check the
  priorities with `-dR -fsched-verbose=6`.
- **Plain `bf` where ours fills the slot from the target-less side**: dbr steals the fall-through block's first insn
  into the branch's delay slot. A barrier opening that block (`__asm__ volatile ("");` right after the `if`) keeps
  the slot empty (GPhoneSrv_LookupOperName).
- **Plain `bt` where the original's slot holds the last insn of the target-less side**: dbr's backward scan stops at
  the insn before the branch, so the slot is the insn right before it; the original's is further back. Make that
  insn the last one on the fall-through side of the test: move the store ahead of the `if (n == -1)` test it feeds,
  `int n = *avail - 1; *avail = n; if (n == -1) {...}` (utf8_put). The store is then the first insn of the branch's
  fall-through block, so dbr wraps the branch in a SEQUENCE with it as the slot and emits `bt/s`; with the store
  after the test, `tst` (the first insn after the branch) took the slot and the branch stayed plain `bt`.
- **Plain `bt` where ours steals a target insn into the slot** (`bt.s` with the target's `mov r14,r6`): make that
  register live on the fall-through path, which dbr's `opposite_needed` then protects: `register int z
  __asm__("r6"); __asm__ volatile ("" : : "r" (z));` in the fall-through block (after its first load, so the
  block keeps its load order). It emits nothing. A volatile asm in the target block also stops the steal, but sched2
  then issues the insns with no register input (literal loads) first after it (RcssMsgReceive_CallList).
- **`bt.s` slot filled from the fall-through after a call test**: `tst r0,r0; bt.s fail; mov r10,r4` (the next
  call's argument), where ours steals the fail block's `mov #0,r0`, means dbr predicted the failure branch not
  taken. 3.4's call heuristic makes a guarded block holding a call unlikely, so the branch past it counts as taken;
  `if (__builtin_expect(!f(p, n), 0)) goto fail;` flips it. Where the next block has no call (or the target is an
  already filled `bra`) the plain form fills from the fall-through as well (sdp_reqValid's case 4 and 6 tests).
- **`add #1` on one arm where the original recomputes**: `bt.s L; add #-3,r5` then `add #1,r5` on the fall-through
  is dbr's compensation for a target insn it put in the slot (the arms were `r5 -= 3` and `r5 -= 2` on one shared
  `mov r11,r5`). The original's `mov r11,r5; add #-2,r5` arm sets the argument register from scratch, so the steal
  needs no fix-up: build the argument in a hard-register local, `{ register int r __asm__("r5") = len; if (mode ==
  0xff) r -= 3; else r = len - 2; n = r; }` (cse rewrites any pseudo spelling into the shared form). A two-step
  `r -= off; r -= 3;` per arm gives the original's `mov r11,r5; sub r8,r5; ... add #-3` (sdp_reqValid).
- **Call argument `p + K` rebuilt for each call**: `mov r10,r4; jsr; add #6,r4` before two calls, where ours keeps
  `p + 6` in a callee-saved register, is the base copied into the argument register at each call: `{ register
  unsigned char *b __asm__("r4") = p; f(b + 6, n); }`. A hard register holding `p + 6` itself still gets a shared
  pseudo; one holding `p` is clobbered by the call, so cse can't reuse `b + 6` (sdp_reqValid).
- **Stored field reused without a reload**: a 64-bit sum whose operand is still in the registers it was just stored
  from, where ours reloads it from the source object (same type, so the store may alias), adds the member just
  written: `m_pos = p->pos; ... m_end = m_pos + p->size;` (io-media-nvidia `nv_asf_src_data.cc`).
- **One register for two values in a block gives their source order**: regrename runs before sched2, so when the
  original reuses a register (`mov #1,r4; ... addc r4,r2; ... sts macl,r4`: a `seq++`'s 1, then `&bufs[i]`), the
  first value's last use preceded the second's definition in the source, however far sched2 moved them apart.
  `rno.py` shows it as "orig reg busy" on the later chain. Move the later computation below the earlier
  statement. If that pushes a DImode temporary into `r7:r8` in local-alloc and shifts global, name the 64-bit
  temporary (`long long q = seq++; ... b->seq = q;`) so it stays short; a two-move statement sweep then finished
  `nv_ps_parser_get_buffer.cc` (34 to 0).
- **64-bit value from two words with `or` against zero** (`mov #0`, then `or` per half): build it in steps,
  `unsigned long long t = f->hi; t <<= 32; t |= f->lo;`; the one-expression `(u64)hi << 32 | lo` schedules the halves
  differently (io-media-nvidia `nvma_layer_flush.cc`, 65 to 7).
- **Map element base**: fields of a `std::map` element addressed off `node + 16` (the pair) with the `second` offset
  folded into each displacement are `it->second.f` at every use; a `T &c = it->second;` local gives `node + 20`.
- **Disjoint frame slots per branch (GCC 3.3 C++)**: locals of sibling `if` arms that each get their own slot in the
  original (the frame is the sum of them) are declared at function scope in arm order; declared inside the arms,
  some share slots and the frame shrinks (`nv_asf_parser_object.cc`).
- **Counting pass into a temporary record**: a two-pass parser whose first pass reads into stack slots laid out like
  the stored record (GUID, then fields at the record's offsets) reads into a local of the record type
  (`NvAsfGuidRec rec;`), not into separate locals. A product used both for the allocation size and the offset of the
  next array, computed once across the `Alloc` call, is a local (`sz = count * 36`) written after the cursor
  rewind (`nv_asf_guid_recs.cc`).
- **Struct assignment vs `memcpy`**: a call to `__movstr_i4_odd` or `__movstr_i4_even` with `r6 = bytes / 8 - 1` (`_odd` copies one more word: 116 bytes give 13) is `*(Struct *)dst = src;`, not `memcpy`.
- **Call arguments hoisted into a switch test**: an arm's `mov r15,r4` and `mov.l s,r5` issued before the `bf` of
  its `case` test (the other arms setting both again and jumping to the shared call), where ours loads only `r5` in
  the arm and crossjumps the `r4` copy into the tail, is ce3's IF-CASE-2 on the arm: it needs that edge predicted
  taken, which `switch (__builtin_expect(access, 1))` gives (io-media-nvidia `nv_fs_open.cc`).
- **Stack argument loads behind the prologue's stores**: incoming stack arguments the original loads after a run of
  member stores (`f8` stored first) where ours loads them first: `const` on the scalar stack parameter
  (`const int x`), which the greedy `*const` sweep over pointer parameters misses (io-media-nvidia
  `nv_vp1_dxva2_decode.cc`; `const unsigned addr` likewise put a SjLj call's argument load ahead of the call-site
  store in `conn_cache_get.cc`).
- **A stack parameter copied to its own frame slot at entry**: the original loads an incoming stack argument once and
  stores it to a new frame slot (frame 4 bytes larger), then reloads it from there; ours reloads the incoming slot.
  Reload uses a spilled pseudo's `REG_EQUIV` slot only if that MEM is not `RTX_UNCHANGING_P` (reload1.c), so a
  `const` parameter (`const T *const p`) is spilled to a fresh slot instead. The original may pass the value by
  pointer: a by-value struct (`fpm_nibs col`) became `const fpm_nibs *const col` (io-media-nvidia
  `park/nv_spu_set_rect.cc`, now 6 halfwords off). Unchanging loads also drop their dependences on stores, so `const`
  on scalar stack parameters moves their loads (see the entry above).
- **A frame slot reloaded after each store that is neither `volatile` nor address-taken** is a pseudo global
  alloc spilled: spill slots follow every declared local, while `volatile` and `char` locals take the first slots
  and address-taken ints follow in first-use order. Which of two long-lived pseudos spills follows their priority
  (uses over live length), so start the cheaper one's live range later: libsse `0x31e04` kept `err` in memory
  once `acc = 0` moved after the first call's test. A stack parameter spilled to a fresh slot rather than read from
  its argument slot is `const` and used at least twice (a loop bound counts twice before loop optimization; an
  inline call's single use does not): libsse `0x10710`'s `const int m`, 134 to 41.
- **A stack parameter updated in its incoming slot**: `e -= c` stored back to the argument slot and the slot reloaded
  for the next use (`sub r14,r8; mov.l r8,@(4,r12); ... mov.l @(4,r12),r14`), never held in a register, is a
  `volatile` parameter (`volatile unsigned int e`). Ours copies it into a callee-saved register at entry, which
  takes the register the original gives another value and spills that one to a new slot instead, so the frame is
  4 bytes larger (io-media-nvidia `park/nv_vplay_span.cc`, 162 to 112; `*volatile` on the two pointer stack
  parameters after it, 94).
- **A stack parameter's sum stored back and used without a reload** (SjLj, `mov.l @(r0,r15),r1; add r3,r1;
  mov.l r1,@(r0,r15)`, then `r1` stored elsewhere): the update is a statement inside an `if`
  (`if (len) { pos += len; e = pos; } else e = K;`). As a ternary (`len ? (long long)(pos += len) : K`) the
  write-back is dropped, and a `volatile` parameter adds a reload (io-media-nvidia `nv_dev_fwd29.cc`).
- **SjLj call-site index stored again before a later call**: `sjlj_mark_call_sites` skips the store only when no
  label lies between the two calls in expansion order, so `if (!failed(hr)) r->done();` reuses the previous index.
  `if (!failed(hr)) goto ok; return hr; ok: r->done(); return hr;` stores it again. Because that block is then no
  longer the fall-through of the one before it, reload also stops inheriting that block's `r15 + 64` base and
  reloads a spilled pointer through `mov #72,r0; mov.l @(r0,r15),rN`, as the original does (`nv_dev_fwd29.cc`).
- **Stack parameters loaded at entry and changed in place**: incoming stack arguments the original loads into
  callee-saved registers in the prologue (`mov.l @(40,r15),r9; add #1,r9; and r0,r9`, `mov.l @(48,r15),r11` with a
  later `or r5,r11`) where ours reads them next to their one use are parameters the source assigns. A stack
  parameter's pseudo carries a `REG_EQUIV` to its slot, so if it gets no register, or has one set and one use,
  `update_equiv_regs`/reload read the slot at the use; a second set drops the equivalence. Write the update on the
  parameter itself (`w += 1; w &= 0xfffe;`, `w <<= 16;`, `NV_OUT(f, fmt |= C)`): each in-place step also adds refs
  and raises the pseudo's global priority, which decides which other values spill. A local copy (`unsigned v = fmt;`)
  is just another single-use equivalence and changes nothing (io-media-nvidia `nv_pb_image.cc`, 157 to 102).
- **A field reloaded after a test that jumps past a block**: the original reloads a member (`afc`) for a later test,
  while ours reuses the load because cse's skip-blocks follows the jump around a test. The original's `afc == 1`
  path jumps past an `afc == 0` test that the other path runs right after loading `afc`. The file is
  `-fno-cse-skip-blocks`, with the tests nested (`if (afc != 1) { if (pid == 0x1fff) break; if (afc == 0) break; }`).
  The flag alone turns the `||` form into a reloading join block (io-media-nvidia `park/nv_ts_packet_parse.cc`).
- **A store's value computed after its address**: `a[i++] = x |= C` expands the address (`i * 4` into r0 for
  `@(r0,rn)`) before the right-hand side, so `C`'s local is born while r0 is live and gets another register, which
  lets sched2 hoist its pool load; `x |= C;` as a statement before the store hands `C` r0 and keeps the load late
  (io-media-nvidia `nv_pb_image.cc`).
- **Declare a callee's return type as its matched callers do**: an `int` callee whose value is dropped still
  expands to a `call_value` that sets r0. Regrename sees the call address chain open at the call, so it needs a
  call-saved register (`jsr @r12` where the original has `jsr @r7`), and every later pick shifts. A `void` callee,
  as in the matched siblings, took io-media-nvidia `nv_pb_image.cc` from 86 to 36. `"=z"` dummies an earlier sweep
  put next to such calls stand in for that r0 set: drop them together with the return type (`nv_h264p_slice_data.cc`,
  118 to 111). `out/wip/unpark-hp24/voidall.py` tries void/int on every callee whose result is unused, alone,
  in pairs and all together, with and without the dummies.
- **`"+r"` launders as priority bumps**: when two global pseudos have each other's registers, a launder
  (`__asm__ ("" : "+r" (x));`) right after the value's last set adds two refs at that block's frequency. That raises
  the value's priority, `floor_log2(refs) * freq / live_length`, without moving its live range. Put it after a
  statement, not between an `NV_START` and its `NV_OUT`. `__asm__ volatile` uses are scheduling barriers and cost
  far more. Count the refs in `.lreg` (`used N times across M insns`): one launder can push a value past the next
  power of two and above a third pseudo too, so bump that one as well (`nv_pb_image.cc`: one on `i * 4` and two on
  `w` give `w`, `i * 4`, `fmt` the original's r9/r10/r11). `out/wip/unpark-hp24/prio.py` prints greg's order with
  refs, length and summed block frequency. `out/wip/unpark-hp24/lsweep.py` adds one or two launders after each
  assignment to a local, greedily: over 33 hard-parked drafts it moved `nv_ts_packet_parse.cc` from 180 to 123 and
  four others by 14-67. The one-step greedy sweep misses combinations: `nv_h264_cabac_cbf_cac.cc` needed launders on
  three values at once (110 to 62, found with a small grid over the counts).
  The sweep only pays once the block structure is right: on a draft whose loop had the wrong live-out value it found
  nothing, after a hand fix it went 20 to 0 in two steps. io-media-nvidia `nv_bbits_get.cc`: the original's loop
  temporary `t` dies in the loop and `q` carries the count out; with `left = 8 - q` after the loop and a launder on
  `q` behind the loop (inside the `if`), the loop's code was the original's and only global allocation differed (`q`
  r2, `t` r3, the original r3/r8); two launders on `q = r` and one on `v` put `q` ahead of `t` in greg's order.
  Fix the shape by hand (`rno.py` lists which chains are live out), then run the launder sweep.
- **"orig not renamed" with free candidates**: regrename never picks the chain's own register, and it renames
  whenever any register is free. So an original register equal to our pre-rename one, with r2-r7 free, means the
  original had another register before renaming. Usually the reload register was taken there, and the chain was then
  renamed into r1, whose tick stays 0 because r1 is everyone's pre-rename register. Compute the stored value into a
  block local first, `{ unsigned v = pitch << 16; NV_OUT(f, v); }`: the spilled parameter's reload then lands
  before the address arithmetic (`nv_pb_image.cc`, 36 to 0).
- **Two arms' tails shared from the call on**: two cleanup paths whose different call setups (`close(fd)`,
  `fclose(fp)`) jump into one `jsr @r0` and `return` store, with one shared `return 0` block, where ours keeps
  each arm's tail and ce3 hoists the `return 0` store into each test: the arms end in one `return 0;` after the
  `if`/`else` instead of a `return 0;` in each. The shared block keeps ce3 off and lets flow2 crossjump the calls
  before regrename (io-media-nvidia `nv_fs_open_qnx.cc`). There, `(access != 1) & ro` with `int ro` folds into a
  branch; separate `int na = access != 1;` and `if (na & ro)` give the `negc`/`and`, and an argument the
  original computes as `cmp/pl ro; negc` from that spilled flag is the source's `mode != 0` (not `!ro`).
- **Constant argument set before a branch**: a call argument the original loads into its argument register before an `if`/`else` (and reuses as the value of a store in one arm) is a local assigned that constant before the branch (`code = 1; if (...) { state = 1; fail = 0; } else ...; cb(code, fail);`, btvnd_cmdDone). A parameter tested `ev == 1` gets substituted for that constant and kept in a callee-saved register; `(ev ^ 1) == 0` hides the equality.
- **Constant load hoisted above a branch**: ours `mov.l X,r1; bf L` where the original branches first and loads X in its own block is ce3 (`-fif-conversion2`, IF-CASE-1 in the `-da` dump) moving a one-insn THEN block, left after crossjumping, into the test. A `-fno-if-conversion2` build confirms it; in the source the failure path does something: `if (a == 0 || f(a) > 18) { ret = -1; break; }`, not two plain `break`s (bt_ctl).
  ce3 can't move the block when its register is one the test reads (`tst r0,r0` with the constant reloaded into
  r0), so an original that keeps it out of line may only differ in reload's register; in an SjLj function a
  `goto` to a `return C;` label at the function end does the same without the flag (`nv_vqueue_probe.cc`).
- **Zeroing a result in a branch's delay slot (3.4 `-O3`)**: `mov #0,r7` in the slot of the second test, after an early
  `return 0` that loads its own `r0`, is a local declared after the early return (`if (!m_ok) return 0; int v = 0;`);
  declared above it, `v = 0` comes first and takes the return register's place (NavLibs Util's parser).
- **Duplicated pair of stores in both arms**: `len = 0; ok = 0;` stored only on the non-null path (one in a `jsr` slot)
  while the null path stores `ok = 0; len = 0` from the tested register is an `if (buf) { len = 0; ok = 0; len =
  strlen(buf); ok = 1; } else { ok = 0; len = 0; }` (a reset inlined in one arm), not stores ahead of the test.
- **Parameter spilled late**: a parameter the original copies to another register, or stores to its stack slot, only after the early `return`s means the body after those checks is an inline helper. Its parameters are new pseudos (`if (buf == 0) return 3; ... return helper(buf, &pos, out);`, sdpp_parseAttrs). Nested `ret = 0` reloads of a value already known to be 0 also point to inline helpers that each have their own `int ret = 0;`.
- **Byte parameter spilled in one arm**: an `unsigned char` parameter stored with `mov.l` to a frame slot inside one `switch` arm and reloaded there without `extu.b` is that arm's inline helper taking it as `int`. A delay slot in another arm that loads the argument register (`mov r10,r4`) early for a shared tail call, where ours loads it at each exit, is also an inline helper around that arm's if chain (bt_muxRxFrame).
- **Separate compares for same-bodied cases**: case labels that share one body get merged into ranges (`add #-64; cmp/hi`). If the original tests every value with its own `cmp/eq` and then joins, each case stores its own constant (`case 0x40: a = 0x40; break;`); cse turns the constants into the switch value and crossjumping merges the arms. The same goes for an `else if` arm the original keeps that does the same thing as the `else`: write it as a `switch` with both labels.
- **`tst #0,r0` on a computed value**: `cmp/eq; subc rX,rX; not rX,rX; mov rX,r0; tst #0,r0; bt` is `if (v & m)` where `m` is assigned once, `m = 0`, on a path to the test but uninitialized on another (`int m;`, set inside an earlier `if`). Live at entry, combine cannot fold it; local-alloc gives it a REG_EQUIV constant and reload substitutes `#0`. With `int m = 0;` combine folds the test away, with `m = 0` after the test flow deletes the store and `m` is a stack load. The `subc; not` value is `f() == 2 ? 0 : -1` (bt_onStackEvent draft).
- **`cmp/hs; subc; not; and` as a status**: `rc = K; if (x >= min) rc = 0; return rc;` (GCC 3.4 `-Os`) if-converts to the
  store-flag mask; `return x < min ? K : 0;` and `((x >= min) - 1) & K` keep a branch.
- **`cmp/eq #1; movt; add #-1` as a status**: an `if (f() != 1) return -1; return 0;` tail (GCC 3.4 `-Os`, libtools's
  uio header writers); `f() == 1 ? 0 : -1`, `!= 1 ? -1 : 0`, `(f() == 1) - 1` and `-(f() != 1)` give `subc; not`.
- **`!(f & 1)` against `(f & 1) == 0`** (GCC 3.4, `unsigned char f`): in an early-`return` chain `if ((f & 1) == 0)
  return 2;` becomes `xor #1; and #1; tst; bf`, `if (!(f & 1))` keeps `and #1; tst; bt` (libtools
  `UC_NORMSUPPORT_LNOC`). `tst; movt; add #1` for a 1/2 value is `v = (f & 64) ? 1 : 2;`; `!(f & 64) + 1` gives
  `subc; not; add #2` (`UC_LetterNumberOther`).
- **A length copy after the branch, not in its slot**: `bf L; ...; L: mov.l @(20,r9),r4; mov r0,r8; ...; add #8,r8`
  (the call result copied after the next load) is `n = strlen(s); if (n == 0) {...} len = n + 8;` with a second
  variable; `len += 8` on the same one hoists the copy into a `bf.s` slot (libtools `FUN_0001df24`).
- **Base or index in `r0` of `@(r0,rN)`**: `out[pos++] = x` puts `pos` in `r0` (`mov r5,r0; mov.b r1,@(r0,r6)`);
  `out[pos] = x; pos++;` puts the base there (`mov r6,r0; mov.b r1,@(r0,r5)`), likewise `t[p[i]]; i++;` against
  `t[p[i++]]` for loads (libtools `StarRec_Base64Encode`/`Decode`).
- **A loop counter copied from a parameter**: `n` kept in `r0` for the tests and the size computation and the counter
  in `r3` (`mov r0,r3` early) is `i = n;` written right after the last other use of `n`, not at the loop; with `n`
  itself decremented, or the copy at the loop, the parameter and the counter share a register (Base64Encode). A
  value's register reused for the next one (`r2` for the first and third characters) is one variable assigned
  twice (`a`/`b` for the four characters of Base64Decode).
- **Constant loop test, `mov #1,rX; tst rX,rX; bf top`**: a back edge testing a rematerialised 1, with the loop's success path jumping straight to the exit, is `int failed = 1; while (failed) { ...; if (ok) { ...; failed = 0; } else ...; }`. Jump threading sends the `failed = 0` path to the exit, flow deletes that store, and the one set left gives `failed` a REG_EQUIV 1 that reload loads at the test. A flag set only to 1 (before or in the loop), `while (1)` and `break` forms get folded by gcse cprop or cse to a plain `bra` (`atapi_send_cmd.c`).
- **Variable reuse for register conflicts**: a value in a later callee-saved register than ours conflicts in the original with the pseudo that holds ours. Reusing that pseudo's variable for an earlier result (`if (id != 0 && (c = lookup(id, l)) != 0) return;`) creates the conflict; two values the original keeps in one register back to back (`id`, then a length `n`) can be one variable, whose summed refs raise its global priority (bt_l2sigReq). The reverse holds too: reusing a loop variable after the loop makes it conflict with everything live there, so two values that share a register in the original (`q` and `n` in r8) end up apart; a fresh variable or one the original already shares (the tail's string in `name`'s register) fixes it. The `-dl` `.lreg` dump gives each pseudo's uses and live length (priority is `log2(uses) * uses / length`), the `-dg` `.greg` dump the conflicts and allocation order (io-media-nvidia `mpa_genre.c`, 2.95 `-O2`). Loop counters that sit in one register across several loops of one function are a guide to which loops share a counter variable: in a hot loop a counter of its own outranks a loop-hoisted invariant that the original gives the lower register, while one shared with a sibling branch's loop is long enough to lose (`nv_h264p_pps.cc`, two counters for four loops). The same holds for a temporary: a byte the original keeps in one register through three loops of a row is one variable declared at the row's top, and per-loop declarations let the head loop's counter outrank it (`nv_spu_blit2_16.cc`).
- **A hand-hoisted constant cse folds into an earlier register (2.95)**: cse's block runs through the fall-through of
  conditional jumps up to the next label, so `lk = &ttyctrl.lock;` after an inline lock of the same address becomes
  `mov r2,r12` where the original loads the pool word fresh (tti_canon's goto loop, which keeps loop.c from hoisting
  it). A label on that assignment kept alive by a dead asm taking its address, `{ void *x; __asm__ ("" : "=r" (x) :
  "X" (&&lkl)); }`, ends the cse block there; flow deletes the asm and the label emits nothing. In a `while` loop the
  same label keeps loop.c from moving an in-loop `*done = 1; goto out;` block out (the backward scan stops at it),
  but loop.c then hoists the block's constant. tti_canon's remaining permutation was priority: three `"r" (nbytes)`
  uses and one of `cbp` at the exit (`.lreg` refs over length) put nbytes before dev and cbp before `lk`.
  This is 2.95 only: 3.4's first jump pass deletes the asm and turns the label into a NOTE_INSN_DELETED_LABEL
  before cse runs, so the block does not end there (sChat_Run, obex_srvAddHeader).
- **A search loop's hit block above the loop, behind a `bra` to its init**: write it there. `goto search; found:
  ...; ret = 1; goto out; search: for (i = 0; i < 3; i++) if (e->hdr[i].id == 0) goto found;` keeps the loop's
  address registers in the hit block and the rotated loop without an entry test (obex_srvAddHeader, 28 to 5). A
  check before it that reads `bt out; bra search` where ours inverts to `bf search; bra out` is `if (len <= room)
  goto search; goto out;`.
- **A conditional branch's slot holding the first insn of an owned exit block** (`bf.s out; mov #0,r11`, with the
  same `ret = 0` also in the shared `fail` block that falls into `out`): dbr stole it from a block of its own, `odd:
  ret = 0; goto out;`, used by that branch only. Keeping that block needs cse not to drop the store (an `__asm__
  ("" : "+r" (ret));` before the test), if-conversion not to hoist it above the branch where postreload then
  deletes it (`-fno-if-conversion`), and flow2 not to crossjump it into `fail` (`--param max-crossjump-edges=3`,
  below the exit's predecessor count) (obex_srvAddHeader, 2 to 0).
- **Identical call tails kept apart (2.95 jump2)**: jump2 merges two jumps to one label when at least two insns
  before them match, but the backward scan of the jump being processed stops at a label. So `call(); L: return
  0;`, where L is also reached by a branch, keeps the call: each `if` arm ending in its own `return 0;` after its
  inner `if`s gives `kick(dev); bra ret0` per arm, only the `mov #0,r0` being shared. One `return 0;` after an
  `else if` chain makes every arm jump to the same label behind identical `mov r10,r4; mov.l kick,r1; jsr` and
  merges them (tti_edit: 5 of 9 kick calls left). An arm whose call is followed by a plain `return 0;` (no label)
  still merges; there the original wrote `else if` so the call jumps to the shared `return 0;`.
  The same function needed `bup->head = bup->tail = x` (the inner store comes first), `&buf[size - 1]` (size
  loaded before buf, unlike `buf + size - 1`) and the forced-label trick above before a test that reloads `*tail`.
- **A tag loop over two values is a `switch` (2.95)**: a loop body testing one byte against two constants with
  `if`/`else if` places the second test after the first arm; `switch (d[i]) { case 8: ...; break; case 9: ...;
  break; }` gives the original's compare-both-then-branch order and its loop registers (obsrv_event, 59 to 35).
  Assigning inside the test, `x == (len = y)`, makes `len` the canonical copy for cse instead of `x`.
- **A compared value extended into a scratch register and copied after the branch** (`extu.w r1,r1; cmp/eq r2,r1;
  bf; mov r1,r12`, where ours extends straight into a long-lived variable's register): the value is a short-lived
  hard-register local of the scratch register, with the other operand read first in a comma expression, `(b = ev->len2,
  a = ev->len, a == b)` with `register unsigned a __asm__("r1")`; the inline taking `a` gets its own copy. A plain
  local or either compare order loads the operands the other way round (obsrv_event).
- **A view pointer built from the store's address register** (`add #64,r1; mov.l r2,@(60,r1); mov r1,r3; add
  #60,r3`, ours `p + 124` before the store): store through the object, then set the view and store the same value
  again through it, `p->code = 15; r = (struct res *)&p->code; r->code = 15;`. cse builds `r` from the address
  of the first store and deletes the second (obsrv_event).
- **Loop weight in global-alloc priority (2.95)**: the ref counts global alloc sorts by are recomputed after sched1,
  weighted by the loop notes around each insn (an insn sched1 moves past a loop note changes weight), so anything
  inside N nested `do { } while (0)` blocks gets weight `N + 1`: wrapping a single isolated assignment (`i = 27;`) or
  block raises only that pseudo's priority (`floor_log2(refs) * refs / live_length`) against a competitor without
  emitting extra code. Wrapping a loop or a block boundary still changes scheduling (labels end the block) and
  interblock motion; if GCSE PRE hoists a `SYMBOL_REF` string literal (`extern const char s[]`) into a wrapped
  pre-loop block where the extra weight makes `regclass` allocate a register instead of rematerialising it, spelling
  the literal as `((const char *)0x...)` keeps GCSE from creating a pseudo for it (mme-becker `mpega_parse_id3v1`).
  It works at `-O1` too (no sched1; the `.lreg` "used N times" counts show the weights). To raise one value without
  its neighbours, wrap only the statement that sets it: a call result moved into a temporary inside the wrapper
  (`do { p = memchr(path, '/', len); } while (0);`). The `.lreg` counts and lengths give each pseudo's priority, so
  the needed ref count can be computed before trying (io-media-nvidia `mm_resolve.c`).
- **Block frequency in global-alloc priority (3.3)**: GCC 3.3 weights refs by block frequency, so a
  `__builtin_expect` that makes the pre-loop blocks colder drops a pointer used only there below a byte compared in
  the loop. Two call-saved values swapped (`d` in r8, `s` in r9 where the original has r9/r8) flipped with
  `__builtin_expect(!d->idx, 0)` on the early-out (io-media-nvidia `nv_dmx_idx_seek.cc`).
- **Global-alloc priority at `-Os` (3.4)**: `optimize_size` weighs every ref with `REG_FREQ_MAX`, so the order is
  `floor_log2(refs) * refs / live_length` with no loop or branch weight. The `.lreg` length is not the plain count:
  `update_equiv_regs` doubles it for each set of the pseudo, in insn order, to the same constant as the first set,
  until a set to another value (`x = 0;` at the top and `x = 0;` before a loop, then `x = 1;`, gives four times
  the length). A diagnostic `cc1` whose `dump_conflicts` prints each allocno's refs, length, calls and priority
  (a few lines in `global.c`, built once on devbox, used for `-dg` dumps only) shows the order directly
  (PDI_ParseLines).
- **Zeros stored right after the checks come from the latest-dying zero variable**: cse makes every pseudo set to
  0 one quantity and uses the one whose last mention is latest (`make_regs_eqv`) for each `*p = 0;`, which adds
  those refs to it and raises it in global's order. `int r = 0;` on the result variable (its last mention is the
  `return`) moves those refs off a loop flag; in the original that is the register stored for the other zeros
  before the checks (`mov #0,r3; mov.l r3,@slot`), which reload reuses for a spilled `cr = 0` set right after it
  (PDI_ParseLines' `ScanMimeParam`). The zero initializers of spilled locals follow the same rule: reload stores
  each from the latest register known to hold 0, so the declaration order of `int x = 0;` locals decides which
  `mov #0,rN` feeds which slot (two zero registers in the original is a register-allocated zero declared after
  the first spilled ones).
  With several copies of one inlined scanner, sweep the order of their `int x = 0;` locals in every copy at once
  (24 orders): `cr, lines, ws, fold` moved `lines` ahead of the loop's `len - i - 1` giv in global's order, so the
  giv took the dead caller `len`'s register and the `rest` copy got one, 184 to 64 aligned lines
  (dproto_ParseNode). A copy whose zeros come from the loop index's register (`mov #0,r8` early, then
  `mov.l r8,@(52,r14)` and `*outLen = 0` from r8) declares `int i = 0;` first and keeps `for (i = 0; ...)`.
- **Two spilled slots past @(60,r14) read through one base**: `mov #64,r0; add r14,r0; mov.l @(0,r0),r1; ...;
  mov.l @(12,r0),r0` is the second load inheriting the first one's address reload. Where ours reloads the value
  into the address register (`r1 = r14 + 64; r1 = @(r1)`, see the `.greg` "Reloads for insn" lines) the base is
  gone, the second load reloads its own, and postreload turns both into `mov #K,r0; mov.l @(r0,r14)`. The original's
  value reload took the next round-robin register instead of sharing; no source shape or `"=z"` dummy position
  reproduced that (dproto_ParseNode's quoted-printable scanner).
- **Byte spill slot (2.95)**: a counter spilled to a frame byte (`mov.b @(r0,r14)`, `add #1`, `mov.b`, `extu.b`)
  is not an `unsigned char` local, which SH promotes to SImode (a word slot), but a one-member struct
  `struct { unsigned char v; } i;` (QImode, never promoted). With it the plain `while` loop matched, where
  the word-slot draft needed `goto` loops and wrappers to get close (io-media-nvidia `mfs_set_param` in
  `mediafs_2wire_input.c`). The same holds under 3.4 for a nibble stored by `mov.b` and reloaded with `extu.b`
  (SmsPdu_DecodeAddress, 28 to 12 aligned lines).
- **A statement after a loop that a zero-trip entry skips** (the entry test's `bt.s` jumps past it, the bottom test
  and the `break`s land on it) is inside the guard of a do-while: `i = 0; if (i < n) { do { ...; i++; } while (i <
  n); last = x; }`. A `for` loop followed by the statement has one exit label for all three.
- **Byte spill slot (3.4) from a switch on a load**: a `mov.b` store of the loaded byte to a frame slot, `exts.b`
  for the compares and a later `mov.b` reload for `*last = ...` is no local at all: `switch (p[i])` with `*last =
  p[i];` keeps the byte a QImode temporary. A `char c = p[i];` local is promoted to SImode and spills to a word
  slot that it shares with other pseudos spilled from the same hard register (PDI_ParseLines `NextParam`).
- **Case that stores its own switch value**: `extu.b r1,r0` before the compares and a case storing `mov.b r0,@rN`
  (no `mov #k`) is `unsigned char c = *fmt; switch (c)` with that case writing `c`, not the literal; `*fmt` there
  reloads through the pointer (StarRec_utf8vsnprintf, `case '%': *buf++ = c;`).
- **Sign test before a divide, two remainder copies**: `cmp/pz; bt` ahead of the `dmuls` by 0x66666667, each arm
  computing its own remainder (`q * 10 - t` and `t - q * 10`) and the table load, is `if (t < 0) *p = d[-(t % 10)];
  else *p = d[t % 10]; p--;`. The ternary in the index (`d[t < 0 ? -(t % 10) : t % 10]`) or around the loads
  (`?:`, a block-local `ch`) changes the allocation of the whole helper (StarRec_utf8vsnprintf, 47 to 24).
- **Dead register sets kept**: a variable the original sets in two arms and never reads (`mov #1,r4` in one case,
  `mov #0,r4` in another) survives a test whose arms are identical: `if (cr == 1) { lines++; cr = 0; } else {
  lines++; cr = 0; }`. Flow sees `cr` read, and flow2's crossjump merges the arms and drops the test after
  allocation. It only works when `cr` gets a hard register; spilled, the arms' reload registers differ and the
  test stays (PDI_ParseLines).
- **Raw byte reused after a redundant `exts.b`**: `mov.b @(r0,r8),r1; exts.b r1,r0; cmp/pz r0`, then `extu.b r1`
  and a `mov.b r1` store from the raw load (ours: both from r0), is the same one-member struct in a register:
  `struct { char c; } s; s.c = in[i];` with `s.c < 0`, `(unsigned char)s.c` and `buf[0] = s.c` (a promoted
  `char` local feeds every use from the sign-extended copy). A mask that stays `mov #127,r4; and r1,r4` after the
  `extu.b` instead of folding into `and #127,r0` is a local `int mask = 0x7f;` (Mds_PbDecodeUcs2Ext, 3.4 `-Os`).
- **Function address register shared into an out-of-line error block (2.95 `-O1`)**: a `goto` handler placed
  before the loop that calls through a register the loop loaded (`jsr @r11` with no `mov.l`) where ours reloads
  the address: `-O1` has no `-fcse-follow-jumps`; adding it as a unit flag lets cse carry the address along the
  branch (io-media-nvidia `mm_resolve.c`).
- **Error handlers between an early return and a loop, using the loop's registers (2.95)**: they are written
  inline in the loop (`if (err) { log; cleanup; return 0; }`). 2.95's `find_and_verify_loops` moves a block that
  ends in a jump out of the loop and sits under a conditional jump around it to the last barrier before the jump's
  target at the outer depth, which is the earlier `return`'s; cse saw it inside the loop, so it keeps the loop's
  pseudos, and later handlers follow in source order. One whose guard jump got threaded (`if (err) {...}
  continue;`) stays in the loop. `goto`s to labels before the loop give the layout but not the registers
  (io-media-nvidia `mediafs_status_thread.c`).
- **Loop-invariant address computed after the counter's `mov #0` (2.95)**: a loop.c movable, hoisted to the
  preheader behind `i = 0`. Write the field in the loop (`d->mask >> i`, `d->mask &= ...`) rather than through a
  pointer local set before the `for`, which is computed ahead of the counter (io-media-nvidia `graph_md_get.c`).
- **Large frame offset as a split base (`fp + 0x1fc`, `+ 36`) vs `mov.w 0x220; add r14` (2.95)**: a variably
  indexed array that is a member of a local struct gets its field offset added in `expand_assignment`/
  `expand_expr` and legitimized (SH splits offsets over 60); a separate local array keeps its `virtual-stack-vars`
  offset until instantiation, which builds the whole constant. Split such arrays out of the struct, declared right
  after it so the frame layout stays. For `@(r0,rB)` the second address operand goes into r0: `p = base; p += i;
  s = *p;` puts the base there, `p[i]` the scaled index (io-media-nvidia `graph_md_get.c`).
- **Signed vs unsigned 64-bit division looks identical per function**: the code is the same and the compare tools
  show the libcall literal as an unrelocated 0, so `__divdi3_i4` for `__udivdi3_i4` only shows up in the full
  link (a moved PLT slot and `.dynstr` entry). Check which helper the original's literal points at and bind it in
  `asmtree-syms` (io-media-nvidia `mediafs_status_thread.c`: `unsigned long long ns`).
- **Hard-register locals for a 2.95 priority swap**: when two call-saved values swap registers and no weight or
  order change moves them, `register const char *p __asm__("r9");` on each settles it, since the rest allocate
  around them. A copy-plus-add into another hard-register local then comes out as `add` on the source and a `mov`:
  `path = p; path++;` gives the original's `mov; add`. A local-alloc tie inside one block (the loaded `mode` and its
  `and` result in r2, the mask in r1, ours the other way round) takes a block-scoped
  `register unsigned m __asm__("r2") = o->mode;` (io-media-nvidia `mm_resolve.c`).
- **Loaded byte in `r0` where the original has `r1` (3.4)**: `mov.b @r0+,r1; extu.b r1,r2` against ours `mov.b
  @r1+,r0; extu.b r0,r2` (the spilled pointer's reload register and the byte's swapped). local-alloc ties the
  load's QImode temporary to the `extu.b` result when it dies there, and the result prefers `r0` for a later `and
  #15`; local and type changes of the byte keep the tie. A hard-register local for the load gives the original:
  `register unsigned char t __asm__ ("r1") = *p++; unsigned char b = t;` (SmsPdu_DecodeAddress, 12 to 0).
  Two byte loads issued before either `extu.b` (`mov.b @r1,r1; mov.b @r2,r2; extu.b r1,r3; extu.b r2,r1`, where
  ours loads and extends each in turn) are two such locals, one per load register (bt_hciReqFind, 35 to 4).
- **Spilled local reloaded from its slot where ours reuses the register that stored it**: postreload's cselib
  knows the slot holds that register's value until something invalidates memory. A volatile store between them
  (`*(volatile unsigned char *)&nib[1] = hi;`) does that without the scheduling barrier of an empty volatile asm
  (SmsPdu_DecodeAddress).
- **Partial sum kept apart (2.95)**: `mov r3,r2; add #8,r2; add r2,r1` (`(a + 8)` in a new register, then added
  into `b`'s) where every one-expression form reassociates to `(b + 8) + a` is a local `unsigned s = a + 8;`
  declared after the other locals and tested as `b + s`. A struct pointer the original keeps in r0 for
  `@(4,r0)` loads, where ours folds the field into the parent's offset, is a hard-register local
  `register struct dev_hdr *p __asm__("r0") = &msg->h;` (io-media-nvidia `graph_devctl.c` set handlers).
- **Indexed byte store kept as `@(r0,base)` (3.4)**: `((unsigned char *)f)[57 - n]` folds to `(f - n) + 57`
  (`sub; add #57; mov.b @rN`) where the original has `neg; add #57,r0; mov.b @(r0,r10)`. A
  `static inline unsigned char *at(void *f, int i) { return (unsigned char *)f + i; }` keeps the index whole, and
  so does an array field at offset 0 (`union { struct dl dl; unsigned char hdr[12]; } u;`, `f->u.hdr[57 - n]`).
- **Two stores in a join that sched2 keeps in source order where the original swaps them (3.4)**: a store
  through a `char *` has no MEM_EXPR, so it conflicts with every field store of the same base whatever the alias
  sets. Written as an array field of the struct (`f->u.hdr[i]`), both MEMs carry COMPONENT_REFs of different
  fields, `nonoverlapping_component_refs_p` drops the output dependence, and sched2 issues the store with the
  longer address chain (`mov r10,r1; add #31,r1; mov.b r6,@r1`) first. A bitfield wrapper struct for the bytes
  frees the order too but also stops the reload of a `char` field the original re-reads after the store
  (PSSBSSProcess bt_muxSend: `f->hlen = hl` before the crossjumped last header byte).
- **Blocking `R0_REGS` so `b`/`i` take `r3`/`r2` and a hoisted constant takes `r7` (2.95 SH-4)**: in indexed byte
  loops (`mov.b @(r0, rN)`), both base `b` and index `i` get `pref R0_REGS`; when the loaded byte is narrowed to
  `GENERAL_REGS` (`(unsigned char)b[i] == ' '`, local-allocated to `r1`), whichever of `b`/`i` allocates first takes
  `r0`, letting a hoisted `#0` take `r3`, and reload then spills `r0` to `r7`. Writing one pre-loop test as a plain
  signed `if (b[i] == ' ')` inside `do { } while (0)` gives its short-lived byte pseudo `pref R0_REGS` with higher
  priority than `b`/`i`, so it claims `r0` during `global_alloc` (forcing `i`/`b` into `r2`/`r3` and `#0` into `r7`),
  and reload then moves that pre-loop byte out of `r0` into `r1`, which is free before the loop (mme-becker
  `mpega_parse_id3v1`, io-media-nvidia `mpa_parse_id3v1`).
- **Last call returned with `jsr`, not a sibcall**: a final call whose result goes straight to `r0` and through the shared epilogue, with every other status loaded into `r0` in a delay slot, is plain early returns ending in `return ret = f(...);`. `return f(...)` becomes a sibcall, and a `ret` variable assigned on every path (`ret = f(...); return ret;`, `goto out`) lands in another register with a `mov rN,r0` at the exit (obsrv_getResp).
- **Clamp of a narrowed value kept**: `exts.b` then `cmp/gt` against 0xff (a test GCC folds away on a `signed char`) is an `int` assigned through a cast, `int c = (signed char)(a / b);`, clamped with `if (c > 0xff) n = 0xff; else n = c;`. The `MIN` macro or a ternary there lets cse keep call addresses and `&d->field` in callee-saved registers across the calls that follow; the if/else reloads them per call like the original (btio_rxCredit).
- **Field read through the wrong equal pointer**: after a taken `cmp/eq` of a loaded value against a parameter, cse's jump equivalence merges the second operand into the first one's class, so `if (slot != p)` reads `p->field` through the slot register on the equal path; `if (p != slot)` keeps `p` but swaps the `cmp/eq` operands. cse makes the merged-in register the class head only when it lives beyond the cse block, or when the other one is a hard register: the original's slot-first compare with reads through `p` is `register T *q __asm__("r1"); if ((q = e->h[i]) != p)` (obapp_srvRemove). `-fno-cse-follow-jumps` in the file's flags does the same when the original also keeps a redundant `p == 0` test after the compare (obapp_respond, obapp_setTarget).
- **Flag in `r0` after a `cmp/eq #imm,r0` test**: a 0/1 flag the original keeps in `r0` (`mov #0,r0` in the delay slot of the test, `tst r0,r0` at the join) is the variable that held the tested byte: `r = d->excl; if (r != 2) r = f(); else r = 0;`. Its load gets the `R0_REGS` preference from the immediate compare; a separate `ok` is global-allocated to `r2` (btio_sdpEvent).
- **One global store reached with different constants**: switch arms that end `bra L` with `mov #k,rN` in the slot, and `L` storing `rN` to a global, are one variable stored after the switch (`case 3: v = 1; break; ... } g = v;`). An early exit that gets the same `bra L; mov #0,rN` without a `mov #0` of its own jumps to the join's `v = 0` (dbr steals it into the slot): `case 4: if (idx != 0xff) { ... } v = 0; break;` (sppch_rfEvent).
- **Array element address added in two steps**: `mov.l &arr[0],rN; add macl,rN; add #member,rN` where ours folds the member offset into one literal is a pointer to the element first: `ch = &sppch.ch[idx]; l = &ch->link;` (sppch_rfEvent).
- **Cleanup paths sharing a tail**: crossjumping runs before sched2 and redirects the lower-numbered block into the higher one's matching tail, so the pre-schedule order of a path's last stores decides where it joins. A `bra` that skips fewer stores than the original's joins a host path whose store before the shared run differs from the original's: reorder the host (the latest path with that tail, found in the `-da` `.sched2` labels), not the jumper. A store through a cse'd address register (`@r12`) never matches one through a fresh `@r1`, so ending a path with it keeps the path out of every crossjump; one ending with `ret = 2` does the same but sorts that store last on ties (bt_stepDiscovery).
- **Switch default landing on another path's `bra`** (and any far `bt`/`bf`): an out-of-range `bt` for a `switch` default goes to the first later `bra` to the same label within 262 bytes (sh.c `split_branches`); a `bf; bra` pair means no such jump. Which path's jump it lands on follows from the crossjumps above (bt_stepDiscovery).
  The range is judged before dbr: every unfilled delay slot counts 2 bytes and every empty `__asm__` counts as one
  2-byte insn, so a `bt`/`bf` that reaches its target in the original's final code can still be redirected in ours
  through a later `bra` to the same label (the `bra` then gets a `block_branch_redirect` insn in front, which keeps
  its slot from filling backwards). Removing a few pre-dbr bytes between the branch and its target fixes it with no
  other change: drop asm uses there, and write a path that ends like a shared tail as a `goto` to that tail (its
  final `bra; mov` slot is then a copy stolen from the tail, 4 bytes pre-dbr, instead of its own move, 6). Find the
  margin by deleting a statement between the two: when the redirect goes away the rest is distance
  (btlink_devctl: the write helper's `return -1` had to reach case 2's `ret = r` join past the pair helper).
  Where such a helper still needs a register-priority push that an asm use would give, pin the variable instead:
  `register int ret __asm__("r9");` costs no insns, so the range holds (btlink_devctl's pair helper, `ret = -1`
  before the `s == 0` test: 6 halfwords to 0).
- **Switch arms left as full copies**: at `-Os` block reordering is off (`-fno-reorder-blocks` changes nothing), so arms sit in source order and only cfgcleanup's block merging moves them. Identical arms the original keeps as separate copies, each reloading the same values into a rotating set of registers, share a spilled pseudo: the reloads differ per copy, so crossjumping cannot merge them. Ours merges them while that value has a hard register (PDI_ParseLines). The rotation (`r7 r3 r0 r4 r1 r6 r2` for successive copies of a `mov #0` stored to the slot) is reload's spill-register round robin, so it identifies the spilled variable; the flags do not cause it.
- **Case stores to spilled flags in the wrong registers**: `case 'x': flag = 1; break;` with `flag` in a frame slot
  takes two reload registers (the slot base, the `1`), handed out by reload's round robin over the spill registers
  (r0-r2) in insn order, restarting after the `casesi`'s forced r0. Which registers a case gets, whether its store
  comes out `@(r0,r14)` or `@(disp,rB)`, and whether its tail crossjumps with an identical one (and so escapes
  regrename) all follow from the number of reloads in the cases before it in source order; `-dg` prints the
  sequence. The block layout barely depends on case order, so classify each firmware case by the round-robin slot
  its registers imply, enumerate every case order (a store is one pair, two flags two, `strtoul`/`exit` cases none)
  that gives those slots, and compile only those: srv-starter-ClientQNX's getopt loop matched with
  `p b e P c i I s v r h` out of 2808 candidates, where greedy and two-move order sweeps stalled.
- **`exit()` in the last case loaded after the call before it**: an insn right after a NOTE_INSN_LOOP_END is a
  scheduling barrier, so in `for (;;) { c = getopt(); if (c == -1) break; switch (c) { ... case 'h': printf(); exit(0);
  } }` the `exit` address cannot move above `printf`'s `jsr`. `while ((c = getopt(...)) != -1) { switch ... }` puts
  the rotated test between the last case and the loop end (srv-starter-ClientQNX).
- **A loop's struct base in a callee-saved register, the pre-loop stores through a second copy of it**: `mov r8,r6`
  for `&s` in the call of a `while (call(&s) == 0)` loop and `@(4,r8)` field reads, but `mov.w K,r7; add r14,r7`
  for the stores before the loop, is loop.c hoisting the frame address out of the loop with
  `-fno-rerun-cse-after-loop` keeping the two apart; a pointer local or an `interface_check *` for a member makes cse
  merge them. Plain `s.field` everywhere gives it, and a `&s.member` the original keeps in a spill slot comes from the
  same hoisting (srv-starter-ClientQNX).
- **A last call in a `void` function that is not a sibcall**: `jsr` and the plain epilogue, with the callee
  address in `r0` (an `int` callee), is a dead store after the call (`f(0, p, n); p = 0;` on a by-value
  parameter), which takes the call out of tail position (ndr `freeBuffer`). Callee types alone (variadic, `float`
  or `long long` return) keep the sibcall. With the address in `r0` and nothing after the call, the result was
  tested by an empty `if`, an assert compiled out: `int r = pthread_mutex_lock(m); if (r != 0) {}` (`(void)r` still
  tail-calls; srv_drivehandler `smallFunctions.cc`). A discarded result with the address in `r0` in a function
  that returns something else (`mov r8,r0` after the call, virtual calls too) is a `long long` callee.
- **A constructor whose last member constructor is a `jsr`, not a sibcall**: zero stores then `jsr` to the member's
  constructor at `this + K` is a class with a base that has a user-declared empty destructor (`struct B { ~B() {} };
  struct L : B { int a, b, c; M m; L(); }`): the base's cleanup keeps the call out of tail position. Without the base
  the call becomes `jmp` (dev-mv2trace `listCtors.cc`). A destructor's base or member destructor call is never a
  sibcall; in C the same body tail-calls, so write those as C++ destructors.
- **A template whose scalar instances keep a loop unrotated** (test at the top, `bra` back) while the class instances
  rotate it: the unit is built with cross-jumping (drop `-fno-crossjumping`), which merges the copied exit test
  back. Sweep the unit's flags before reshaping the loop; the copy loop then also needs the increments in the
  element access (`m_data[j++] = m_data[i++]`) to fix their order in both kinds (dev-mv2trace `CHBList::remove`).
- **Two pointer tests as `tst r1,r2` without `and`/`extu.b`** (`tst r4; negc -1 -> r2; tst r5; negc -> r1; tst r1,r2`),
  then a range test the next one makes redundant (`cmp/pz n` before `cmp/pl n`): a `bool` local, `bool ok = dst != 0
  && src != 0 && n >= 0; if (ok) { if (n > 0) ... }`. Testing the `&&` directly adds `and; extu.b` and folds `n >= 0`
  away (dev-mv2trace `hbListCopy`). A call result compared and materialised before the branch (`cmp/eq #1,r0; mov
  #-1,r1; negc r1,r1; tst r1,r1; bf`) is the same: `bool alive = f() != 1; if (!alive) ...`.
- **Two pointer tests before a tail call, taken as branches**: `if (p != x && p != 0) operator delete[](p);`
  folds into `negc`/`and`/`extu.b` and one test; `if (p == x) return; if (p != 0) ...` gives the two `bt`s
  (srv_drivehandler `FUN_080547c0`).
- **HB static initializers**: one statically constructed object per unit is
  `int k = 0xffff; int g = priority == k && initialize == 1; if (int c = g) init(&obj, name); g = priority == k &&
  initialize == 0; if (int c = g) fini(&obj);`, several objects share each `g`. An object without a destructor
  keeps the second `g = ...;` with no call after it, or the init call becomes a sibcall (srv_drivehandler
  `hb/staticInitObjects.cc`, generated from the asm's call sequence). Where the guard is recomputed every ten
  objects (cse's path length) or the compare sits in the call's delay slot, each object takes its own
  `if (int c = priority == 0xffff && initialize == 1)`; `(a) & (b)` or a plain `if (a && b)` recompute the `and`
  per object. An array of objects whose destructor is empty leaves `cmp/eq begin,p; bf.s; add #-size,p`, which is
  `T *p = arr + n; for (;;) { if (p == arr) break; --p; }`; a `while` loop is rotated into decrement-then-compare
  (`hb/staticInitGuards.cc`).
  Where the last init call has constant arguments (`f(obj, 1, 0)`) and the firmware fills its `bt.s` slot from the
  fallthrough (`mov #1,r5`) while ours steals the fini part's `tst` from the target, recompute `g` right before that
  last init (`MMI3GApplication/car/CDomain_staticInit.cc`); dev-irc has the same open case (`dev-irc.md`).
- **A final call that is neither a sibcall nor a C++ cdtor shape**: a call through a local function pointer
  (`void (*g)(void *) = f; ...; g(p + 12);`) is never a sibcall on SH, and cse turns it back into the same
  `mov.l`/`jsr` (dev-irc `ctorsDtors.cc`).
- **A stack-argument pop right after the call** (`add #4,r15` before the following stores) where ours defers it to
  the epilogue: a label after the call flushes the pending adjustment (`f(a, b, c, d, e); goto l; l: ...`), as a
  constructor's own labels do (dev-irc `ctorsDtors.cc`).
- **A flag stored by branches after the temporaries die** (`tst r12; bt; mov #1; bra; mov.l r1,@g` / `mov.l
  r12,@g`): `int v = a == CHBString(x) || a == CHBString(y); if (v) g = 1; else g = 0;`. The assignment form stores
  before the cleanups, `if (a == ... || ...)` keeps the condition as a `bool` in the frame, and only the
  declaration gives the conditional-cleanup flags of the later operands alone (dev-irc `CGIrcLog::read`).
- **Adjacent fields loaded from separate address registers** (`mov r8,r1; add #10,r1; mov.w @r1,r5`, then `add
  #12,r8; mov.w @r8,r5`) where ours loads `mov.w @r8+,r5`: the fields are members (`m_10`, `m_12`); writing them as
  `*(short *)((char *)p + 10)` lets flow merge the two addresses into a post-increment (dev-irc
  `GIrcLogEntryStreams.cc`).
- **Offsets of an argument pointer recomputed as `mov r8,rN; add #C,rN`** where ours steps one register with
  post-increments or `add #2,rN`: the pointer dies at its last offset, so regmove folds cse's `data + C` registers
  into it. `__asm__ volatile ("" : : "r" (data));` before the return keeps it live; only where the firmware needs it
  (dev-irc `GIrcLogDecode.cc`). `-fno-regmove` fixes these but breaks the rest of the unit.
  The keep-alive asm can leave a `bf` delay slot elsewhere unfilled (dbr is conservative across it); then the
  function alone in a unit with `-fno-regmove` matches (MMI3GApplication `COnOffDevCtrl_processSpecialMode.cc`).
- **An unaligned 32-bit load as `mov.w @r1+; mov.w @r1; extu.w; shll16; or`** is a field of a
  `struct { unsigned int v; } __attribute__((packed, aligned(2)))` (dev-irc decode's time record).
- **The swapped value passed on to a call is `extu.w` before its store**: assign it to an `unsigned short` local, store
  the local and pass the local, not the member re-read (dev-irc `CGIrcLog<E0804801c>::decode`).
- **A zero stored to a local from the register that later holds the result** (`mov #0,r9; mov.l r9,@r14`, then
  `mov r0,r9` after the first call): the result is initialised, `int n = 0; unsigned char b[4] = { 0, 0, 0, 0 };`,
  and cse reuses its zero (dev-irc `CGIrcLogEntry::read`).
- **A counter kept as `extu.w` of `size - 1` in another register** where ours decrements the argument register in
  place and allocates the loop registers in another order: the parameter is the `unsigned short` counter itself
  (`size--;` before the loop), not an `int` copied into a local (dev-irc `GIrcStream.cc` `readString`).
- **Two zero registers alternating over four word stores** (`mov #0,r3; mov #0,r2`, then `r3`, `r2`, `r3`, `r2`
  to `@r4`..`@(12,r4)`) are two `long long` fields set to 0, each a DImode register pair; `int` or pointer
  fields share one zero register and `float` fields go through the FPU (ndr `pairReset`).
- **`movt`/`or`/`tst` with or without `extu.b`**: fold turns `a == 0 || b < 1` into a bitwise or when the right
  side is simple. C++ then masks the `bool` with `extu.b`, C does not, which tells a file's language; nested `if`s
  keep the two branches.
  In C++ the same test without `extu.b` is `if ((a != 0 && b > 7) != 0)`: the comparison against 0 turns the
  `bool` back into the `int` test (ndr `CValue::setRaw`, `le`, 43 to 0 and 105 to 14). A side-effect call on one
  side (`this != &v && type() == 11` with `type()` evaluated first) is a local set before the test.
  `movt; movt; or; tst; movt` into a flag tested inside a later loop is `int f = (a > K || b == 4) == 0;`:
  `!(a > K || b == 4)` is rewritten to `a <= K && b != 4` (`negc`/`and`), and an `||` flag used as `!f` in the
  loop never materializes the negation (ndr `nmeaChecksum`, 52 to 0).
- **An array entry copied into a frame local, then compared against without a reload** (`mov.l @r2,r3; mov.l
  r3,@r14`, then `cmp/gt r3,r5`): the copy is member-wise (`e.key = d[i].key; e.obj = d[i].obj;`); a struct copy
  reloads the key from the frame. With three members the original went through a pointer (`p = &d[i]; e.key =
  p->key; ...`) where the indexed form added a `mov`. The test written as `d[j - 1].key > e.key` keeps the
  original's `cmp/gt` sense (ndr insertion sorts, 80 and 61 to 0).
- **`movt`/`neg`/`and` for `if (f() != 0) ok = 0; return ok;`** where the original branches to a shared
  `mov #0,rK`: the zeroing block has several predecessors, a `switch` case falling into `default: ok = 0;`
  (`case 2: ...; if (stage3() == 0) break; default: ok = 0;`). With a single predecessor ifcvt turns it into
  arithmetic (ndr `CStartup::run`, 102 to 0 with `s = 1;` ahead of the `assignInt(1)` call).
- **A virtual call's vptr loaded before a local the call takes by address** (`mov.l @r8,r4` ahead of `mov.l
  @r9,r5; mov.l r5,@r14`): the store is inside the argument, `o->onTimer((id = *h, &id));`; with `int id = *h;`
  as a statement the store comes first (ndr timer `tick`, 6 to 0).
- **A POD member's stores ahead of a later member's constructor call**: the member is initialized in the
  mem-initializer list through a constructor of its own (`mInvalid(&invalid, -1, &errorObject), mMutex(2)`);
  assignments in the body come after the `CMutex` call (ndr timer list, 21 to 0).
- **A base constructor or destructor called out of line**: a derived constructor or destructor that calls the
  intermediate base's C2/D2 (and not the grand-base's) means the base defined them out of class; an empty
  `CBase() {}` in the class body is inlined and the call goes one level further down. `ndrcheck` shows only the
  pool word as different, which is a real difference (ndr `CDrAdapter`, the `CSenProxy` C2/D2).
- **Base tail padding reused**: GCC 3.4 places a derived class's first members in the base's tail padding (a
  base ending in a `short` at 0x1054 is 0x1058 bytes, its derived members start at 0x1056); size filler arrays
  from the base's data size, not its `sizeof` (ndr `CDrAdapter`).
- **A call result stored to a record and a member**: `mov.l r0,@rD` then the member store in the next call's
  delay slot, with the two stores scheduled apart, is `d->x = f(); m = d->x;` (or a local stored twice); the
  chained `d->x = m = f();` and `m = d->x = f();` schedule both stores together and move every register after
  them (ndr `parseFix`, 145 to 0 of 488).
- **A loop index after a `doloop` in a call-clobbered register**: `mov #0,r3; cmp/hs rN,r3` before a counted call
  loop and `mov rN,r3` after it is an index the loop does not use: the fill loop runs on its own `j` and the index
  is set to the count after it (`if (i < n) { for (j = 0; j < n; j++) a[j] = f(); i = n; }`). With one `i` for
  both loops it lives across the calls in a callee-saved register (ndr `parseGsa`, 17 to 0).
- **`movnegt` (`cmp/eq; subc rN,rN; not`) for a flag cleared on a match**: `int u = 1; ... u &= -(a != b);`
  (a `bool` with `&=` branches). `if (u && keep == 0)` becomes `negc`; the original's two branches are nested
  `if`s (ndr timer `removeAt`, 61 to 0 with the copy loop in its own order).
- **Vtable temporaries rotating through r1/r3/r8/r10 across `switch` case bodies** that each make one virtual
  call: the order of the case bodies in the source sets regrename's choice even where the layout is the same;
  sweep the permutations (ndr `CSensorReplay::reconstruct`, one of 24 orders matched).
- **A result returned from a callee-saved register on both exits** (`mov r12,r0` after the fail arm's store
  too): the arms join before `return r;` (`if (r == 1) { ... } else mKind = 0; return r;`); a `return` in the
  success arm lets cse return the constant (ndr `CSensorReplay`).
- **A stack argument popped right after the last call** (`add #4,r15` before `mov #1,r0` and the epilogue):
  the call sits in an arm that joins the other one before a shared `return`; an early `return` in the arm drops
  the pop into the frame restore (ndr `CThreadSupervision::threadRun`).
- **Two reads of a 64-bit counter compared in a loop**: `do { ns = q->nsec; ns2 = q->nsec; } while (ns != ns2);`
  keeps the first read in the register pair the code after the loop uses; `do ns = q->nsec; while (ns !=
  q->nsec);` lets cse replace it with the second read (ndr `CValue` time stamp, 9 to 5; the last 5 are the
  `cmp/eq` operand order, which every condition order and declaration order ties to the register choice).
- **A `== 0` test at 50%**: a comparison with zero gets no opcode prediction, and when both successors start with a
  call the call heuristic marks both (30% and 70% in the `-db` dump), so the test ends at 50% and bb-reorder keeps the
  fall-through arm inline. An original that moves the call arm out of line had calls on one side only at `.bp` time.
- **A guarded call block kept inline**: a then-block whose first block calls a function is predicted not taken
  (`PRED_CALL`) and moved out of line. An original that keeps it inline behind a plain `tst` (so no `> 0`, which
  `PRED_OPCODE_POSITIVE` would outweigh it with) is `if (x == 0) goto skip;`: `PRED_GOTO` cancels it (ndr `main`).
  An unlikely arm laid out after the return instead (`bf.s body` with the return falling through) is
  `__builtin_expect(p != 0, 0)` (ndr `CValue::touch`). An error arm placed after the main path with its own
  epilogue copy is the `else` of a success-first test: `if (p != 0) { ... } else { error; }` (ndr `CValue::init`,
  4 to 0).
- **The same call sequence twice without cse between the copies** (each copy reloading the call addresses and
  constants that one block would share) is one tail that bb-reorder duplicated: write the paths as `break`s or
  `goto`s to a single tail (ndr `main`'s "process terminated").
- **Sibcall tails of different callees**: a sibcall is `jmp @r1` with the address loaded by a separate insn, so
  flow2 crossjumps the epilogue and `jmp` of any two sibcalls with the same argument registers, whatever they
  call; a later iteration then merges the address loads (1 common insn) of the same callee. The `-da` `.flow2`
  dump lists each step (`Cross jumping from bb 32 to bb 34; 10 common insns`); which arm keeps a call's address
  load follows from that order, not from the source order of the arms alone. Arm order, `return`/`break` and
  `goto` forms rarely change it; `nothrow` on a callee defined earlier in the original file does
  (`WHOLE-BINARY.md`): `outgoing_edges_match` refuses two sibcall blocks whose calls differ in their
  `REG_EH_REGION` note, so that callee's tails only merge among themselves (SermuxLink_RecvCtrl: `nothrow`
  MuxChan_SetF64, after b25-b32 tried arm orders and gotos). Sweep every subset of the prototypes first.
  It changes nothing in C++ with no cleanup or handler in the function: no call there carries a region note (seven
  io-media-nvidia drafts, each callee alone and all together); in SjLj functions it changes the call sites.
  A copy whose step is one register too far (`r3` then `r1` where the cycle gives `r0`) had a register live at its
  first reload: `cb = f(); ret = 0; stop = 0; if (cb != 0) {...}` keeps the call result in `r0` across the zero
  stores. `if (cb == 0) { ret = 0; stop = 0; } else { ret = 3; stop = 1; }` tests first and still compiles to the
  zero stores before the `bt.s` (`tst r0,r0; mov #0,r0; mov.l r0,@(40,r14)`), with `r0` free for the cycle; that
  kept two arms apart that had merged (libpdiparser, +132 lines, 21 `jsr` as the original).
- **Loop entry testing an earlier `movt` flag**: `cmp/pl r2; bt.s L` on the `movt` of an earlier `x == NULL` test, then the loop test's `negc` from that same `T` and an `and` with a register holding `1`, with `L` past the code after the loop, is a guard around the loop and that code: `p = x; if (p != NULL) { while (p != NULL && !found) {...} if (p != NULL && ...) {...} }`. cse makes the guard's test from the flag (a 0/1 register copied to `T` is `cmp/pl`) and drops the loop test's compare, so the `negc` reads the guard's `T`. Without the guard cse folds the `& 1` and branches once; pins and asms on the loop test only approximate it. Its `if (a == NULL || b == NULL)` entry then gives the `movt r2; movt r1; or r2,r1` pair as written (MemMgr_Free__).
- **Inner tests with out-of-line bodies**: `cmp/eq #9; bt.s L9; cmp/eq #10; bt L10` then the join's code, with both bodies after it, is `switch (v) { case 9: ...; break; case 10: ...; break; }`; an `if`/`else if` chain gives `bf` to the next test (bt_stepDiscovery).
- **Status returned in r0 without a copy**: a call result the original tests and returns straight from `r0` (`bf.s` to the epilogue, later a known-zero store from `r0`), where ours copies it to another register, is a nest: `if ((ret = f()) == 0) { ...; if (ready() == 1) { ret = g(); if (ret != 0) return ret; } ret = 0; } return ret;`. The final `tst; bf; mov #0,r0` after `g()` is that `ret = 0` (obex_clientRegister, obex_serverRegister).
- **Register freed for a later value**: when the original reuses a cse'd address's register (`&mutex` in r8) for a value loaded later (`path = hist_file`) and ours spills instead, that value is an inline helper's parameter (`db_backup(hist_file)` taking `path` and owning the 0x400-byte buffer, db_threadMain). A thread entry ending in `mov #0,r0` returns `int`.
- **Status kept on the stack and reloaded**: a spilled `ret` the original stores 1 into and reloads at a shared `return ret` block (`mov #1,r0; mov.l r0,@r14; bra; mov.l @r14,r0`) is `if (buf == 0) ret = 1; else { ... }` falling through to the final `return ret;`; `ret = 1; return ret;` folds to a constant (hci_monitorCmd).
- **Loop-invariant address kept inline**: `do { check } while (busy);` loops whose global address the original reloads per test where ours hoists it (loop.c; `-fno-loop-optimize` confirms) are `label: { check } if (busy) goto label;`: loop.c only sees loops with loop notes (oppserver_accept). A `for`/`while` at `-Os` is normally rotated by `expand_end_loop` (stmt.c), so a loop with its test at the top, a `bra` back and an unreduced index is `k = 0; top: if (k < len) { ...; k++; goto top; }`; a base the original computes once before it is a pointer local set before the label (sNetAccess_ProcessThread's ring log).
- **Byte counter updated through an address register**: `mov.w #off,r2; add r8,r2; mov.b @r2,r1; ...; mov.b r1,@r2` instead of `@(r0,r8)` means `r0` is busy at the store: a byte field read (into `r0` for `cmp/eq #imm`) comes before the store in the source. `char st = o->f22c; o->f240--; ...; if (st == 3)`; a plain `char` local keeps the `mov.b` sign extension and drops the `extu.b` (obex_serverTick).
- **Constant in a local**: a flag constant loaded into a callee-saved register before a branch and inverted with `not` for clearing (`int f = 0x200; if (has(f)) { ... clear(f); }`) comes from a local variable, not repeated literals.
- **`mov rA,rX; add #N,rX` is never a reload**: reload's `gen_reload` builds a `(plus reg const)` with the constant
  first, `mov #N,rR; add rA,rR` (as in a prologue's `mov #64,r0; add r14,r0`). An unallocated pseudo with
  `REG_EQUIV (plus r14 N)` is substituted by `eliminate_regs` before `find_reloads_address`, whose
  double-register path reloads only the displacement: `mov #N,r0; mov.l @(r0,r14),rX`. So `mov r14,rX; add
  #N,rX; mov.l @rX,rX` (N > 60) is an `addsi3` pseudo allocated to `rX`, with reload only copying the tied operand
  in. global.c `set_preference` gives a global pseudo used as `(set (reg rX) (mem P))` (or `(plus P c)`) a
  preference for rX, so the shape is a global address pseudo (referenced in more than one block) feeding a load
  into an argument register; a block-local one gets r1. A pseudo only gets such an equivalence when cse writes a
  `REG_EQUAL` on its set, which it
  does only if the address is already in cse's table in the same block (a copy of a call-argument temp); the first
  `p = &local` of a block gets none and, unallocated, goes to a stack slot (iofs-pfs pfs_get_object_info).
- **Address sum kept apart from its dying base (2.95)**: `mov r1,r4; add #124,r4; mov.l @(48,r4),r4` where ours
  ties the sum to the base (`add #124,r1`) is a pointer variable set to the sum before each use (`l = (T *)((char
  *)p->d + 124); x = l->f;`): set and dead several times, it is global, so local-alloc cannot tie it. global.c
  `find_reg` then takes the lowest-numbered preferred register (copy preferences first), not `REG_ALLOC_ORDER`: with
  the base's r1 and the loaded value's r4 among its preferences it gets r1 unless it conflicts with r1 somewhere
  (iofs-pfs MtpDevice_Disconnect, parked).
  The other side of preferences: in pass 0 `find_reg` skips every register some conflicting pseudo prefers, even
  one allocated later or spilled. A loop's pseudos that take a callee-saved register while a free caller-saved one
  sits unused (or skip `r8` for `r9`) are avoiding such a preference; the `-dg` dump's `N preferences:` and `N
  conflicts:` lines name the pseudo (libpdiparser: an inline's `room` copy tied to a constant in `r8` and an `r5`
  argument kept a loop's givs off both).
  A loop's variables that all skip the same caller-saved register, which the original's loop then uses only for
  reload temporaries, can also be avoiding a short pseudo inside the loop that global allocated first (high
  priority, `r1`/`r2` taken by other temporaries there). Any such temporary does it: `x == 1 & y == 1` for `x & y`
  copies `y` into a pseudo for the compare, which took `r3` and moved five variables and a spilled giv to the
  original's registers (libpdiparser `ScanName`). An `asm` clobber of the register inside the loop is the
  diagnostic; one at the loop entry misses the variables set later.
- **Frame block that is spill slots**: words after all locals, reached through one base below the first slot
  (`mov.w #0xbc,r0; add r14,r0; mov.l r5,@(16,r0)`), and reloaded right after a store (`i++`), are reload's spill
  slots in pseudo order, not a struct or volatile locals (those are allocated at their declaration, and cse keeps a
  struct's base in a register). A stack parameter copied into such a slot has a pseudo without its REG_EQUIV to the
  incoming slot; one that keeps the equivalence is read in place (sPCtrl_GetInstanceNames).
- **Spill slots and prologue stores in different orders**: spilled locals take their slots in declaration order,
  while the zero/constant stores at the top follow the order of their initialisations. When no declaration order
  gives both (and moving a declaration reshuffles the global allocation), declare the locals without initialisers in
  slot order and assign the constants as statements in store order (AppleIphone_PollLines: `call = -1` stored
  before `calls`/`lines` but slotted after `waiting` and `service`). A sweep over declaration orders that keeps the
  slot order fixed finds the order the allocation needs first.
- **Spill-slot load kept behind stores**: reload gives a spilled pseudo's stack slot a fresh alias set that conflicts only with alias set 0, so sched2 hoists its reload above any typed store. If the original loads it after a run of stores to a local message struct, those stores have alias set 0: the struct is reached through a union (`union { struct msg w; } msg; msg.w.type = 2;`, OPPCLIENT_callWriteCb). `-da` dumps show the set as the first number in a MEM's `[N ...]`.
  In C++ a class with a virtual base anywhere among its bases or members (recursively) has alias set 0, so every
  `this->` store of it keeps spill-slot loads behind it (`nv_navmain_ctor.cc`: a `CUop` member); a slot load that
  still moves above such stores is from a `const` parameter (`void *const o`), whose slot is unchanging memory.
  The same holds for loads: an interface with an empty virtual base (`struct INvSocket : virtual INvSocketBase`)
  gives its vptr loads alias set 0, so a store the original issues before a virtual call's vptr load stays there
  (`nv_conn_req_find_next.cc`, `nv_conn_req_file_copy.cc`).
  This is the shape behind a draft that needs `-fno-strict-aliasing` for nearly every memory order but where the
  original still hoists one load over one store: compile strict and give the object's class a virtual base, so its
  own fields conflict with everything while the pair outside it (a buffer's vtable load over the smart pointer's
  `m_pT = 0`) stays free to move (`nv_mpa_src_process.cc`, 126 to 0 together with dropping every sweep asm, found
  through its twin `nv_ac3_src_read.cc`, which has the same `: virtual` source class).
  A class that already has a vptr takes an empty virtual base with no layout change (the base shares offset 0 and
  its offset lives in the vtable), so no pad or field has to make room; only classes without one need a member.
  Its sibling `nv_mpa_src_speed.cc` went 74 to 0 once the twin search ran with registers masked (`MASKREG=1`,
  `TH=0.5`): the matched `nv_cdda_demux_set_speed.cc` gave the store order of each constant arm and the
  `mult * (...)` operand order, which put the multiplier load in `r0` off the shared field base. With the virtual
  base an expected-false rounding test (`__builtin_expect(a != q * b, 0)`, out-of-line `q + 1`) finally held,
  and the second speed read needed its own `float` local rather than reassigning the first.
  The two levers combine to place char stores between two groups: a char store conflicts with every later memory
  reference, an `-fshort-enums` enum byte field conflicts only with its own enum type and alias set 0. With the
  object's class given a virtual base (its fields alias set 0) and the struct's byte fields typed as an enum,
  the bytes still depend on the object's field store but no longer on the stores to unrelated locals
  (`nvti_atapi_wakeup.cc`: `cpt` bytes versus `x11c` and the `SETIOV` stores, 41 to 19; either lever alone 33/42).
- **Equal-priority ties in sched2 go to the insn with more dependents**: `-dR -fsched-verbose=9` prints each insn's
  priority and dependent list. Ready insns of equal priority are ranked by their relation to the last scheduled insn
  (independent first), then by how many insns depend on them, then by source order. Spill stores, `char` stores and
  stack-parameter loads often tie on priority, so the dependent counts decide. A non-`const` stack parameter's
  load (the `int` alias set) gets an anti-dependence on every later alias-set-0 store (`char` fields), which lifts it
  over reload's spill stores. `const` makes the load unchanging and drops those dependences. When dropping `const`
  makes an earlier typed field store conflict with the loads, declare that field `long`/`unsigned long`: g++ gives it
  a different alias set from `int`. `nv_spu_set_rect.cc` went from 6 to 0 with non-`const` `y`/`w`/`h` and
  `unsigned long` `start`/`end`.
- **Narrow zero taken from a variable**: a byte store of `0` that the original makes with a fresh `mov #0` while
  ours loads a spilled variable's slot (`mov.b @(r0,r15),r7`) is cse's wider-mode lookup: the `SImode` zero's
  class is replaced by its canonical reg, which is the register that lives longest among those set to that zero. A
  user `int z = 0;` declared first whose last use comes after every other zero's keeps the canonical; it is set once,
  so reload rematerialises `mov #0`. Under `-fno-strict-aliasing` types never separate a spill-slot load from a
  frame store: only MEM_EXPRs do, and a spill slot has one only for a decl's own pseudo, so `(void)&ret` (ADDRESSOF
  during cse) gives the zero but loses the slot's MEM_EXPR.
  A new cse block also gives the fresh zero, but only a label whose jump survives the block ends it: cse goes on
  past a label whose uses it folded to 0. A backward `goto` folded in the later block leaves no code, but values
  cse shared across the split (a frame address) get a second pseudo.
  What leaves no trace: a conditional no-op assignment of the variable between its initialisation and the narrow
  zero, `if (pageSize == 0) ret = eUpdateRunning;` (any unknown condition). cse's path skips around the block and
  invalidates `ret`, so the zero's class falls back to a set-once temporary; the fall-through variant ends at the
  block's label, deletes the assignment as a no-op, and jump removes the empty branch (srv-drvflsh
  `PanaYGFD13290::updateWithNewMechanism`, 9 halfwords to 0).
- **Size gap**: count mnemonics, `mov #imm` values and `jsr`/`bsrf` sites on both sides before looking for missing
  source. Extra `mov #104,r0`-style immediates are `@(r0,r14)` frame accesses past 60 (allocation); fewer call
  sites with the same callees are crossjumped tails (libpdiparser.md, `PDI_ParseLines`).
- **Frame 4 bytes short**: list every r15-relative offset each side touches (resolve `mov #n,rX; add r15,rX` bases)
  and diff the lists; the first offset where they part is the missing pseudo's slot, and the instruction using it
  names the value (`nv_conn_req_file_copy.cc`: a call's result reused `r` where the original has a second `int`).
  A frame 4 bytes larger in ours can be a `memcpy` into a small local passed by value: pass the dereferenced pointer
  instead (`inet_ntoa(*(struct in_addr *)p)`, io-media-nvidia `nv_socket_host_info.cc`, 70 to 0).
- **Store issued too late**: a store sched2 places later than the original (an independent compare goes first) gains priority from an output dependence: give it the alias set of a later store in the block (`void *arg` stored before a `void *` global field, bt_secModeSet). A global's address loaded in the compare block, before the branch, is a block-local `g = &glob` with a store in every arm. The reverse, a frame store issued before a constant load the original puts first, drops that priority with a type unlike the later stores (`void *type` among `int` fields, obsrv_putStart).
- **A field load the original keeps after a frame store** (the load last before the `jsr`, in a crossjumped tail):
  give the field the stored local's type, so they share an alias set: `void *srv` with `void *ptr` stored first,
  and an `int` field stored before them as `void *` (AC75_HandleLine's `SendData(d->srv, 9, &ptr, ...)`).
- **A field load hoisted above an `int` store in the original only**: the loaded field is an `enum` (its own alias
  set in C++), not `int` or `unsigned`; `may_alias` and `volatile` go the other way (nv_ps_parser_add_audio.cc).
  The same holds in GCC 3.4 C: an `enum` field of a local struct let sched2 issue its store first, where an `int` one
  sank below the other `int` field stores (GPhoneSrv_SyncLines' `GPhoneBlob.type`).
  When a fix elsewhere costs a base value (a `p = d` copy of the parameter placed where the original copies it),
  `enum` fields bring the lost order back: SapDrv_Process needed `p = d` after the `d == 0` test for the `bt.s` slot
  copy, then `enum` `state` (loaded before the `int` event zero stores) and `enum` `sub.f04` (stored before the
  `int` `ev2.f04`) for the two orders the copy and the source order got wrong.
  A parameter's field loaded ahead of the zero stores into an address-taken local struct (`mov.l @r4,r2` right
  after the register saves, before `ev.type = 0`) means the stored field is an `enum` (sdap_event's `ev.type`).
  The same holds for an out parameter: a load the original issues between two stores through `int *` parameters
  (`*a = 0; n = m->count; *b = 2;`) means the second points to an `enum` (`enum StorageInfo *storageInfo`,
  sDeviceData_CalcStorageInfoAndServiceType).
- **The same constant loaded twice into one register**: `mov #1,r1; mov.l r1,@(16,r2); ...; mov.l @r1,r1;
  mov.l r1,@(24,r2); mov #1,r1; mov.l r1,@(28,r2)`, where ours loads `1` once into its own register for both
  stores, is one local reused for every value stored: `v = 1; o->state = v; v = *h; o->handle = v; v = 1;
  o->pulling = v;`. Overwriting `v` drops it from cse's class of `1`, so the second `v = 1` stays a load, and the one
  pseudo puts every value in the same register. A field reload in between (`m->obj` reread after a store of the
  same pointer type) goes with a block-local `o = m->obj` (sDataAccess_Handle_OppPullEvnt).
- **`movt` stored where a constant 1 belongs**: after a `negc` store-flag (`x != k`) the T bit is known to be 1, so
  `a = x != 2; b = 1;` stores `b` with `movt` (io-media-nvidia stream parser Init draft); `b = x == 2` costs a
  second `cmp/eq`.
- **A pool word that reads 0 in the firmware column**: objmatch masks the firmware word wherever our object has a
  relocation, so when the pools are shifted the firmware's real constant shows as 0; read the bytes before chasing
  a symbol that resolves to 0. objdump's `! 108` after a `mov.w` is hex: a loop's `mov.w` multiplier read as decimal
  108 was a 0x108-byte struct, and with the real size a plain `while` loop matched (sOA_CmplxType_GetFields_SysCallResp,
  where a `goto` loop had been written to stop the strength reduction that `mov #108` invited).
- **Global's address loaded after the value stored into it**: `mov.l @(4,rA),r2; mov.l pool,r1; mov.l r2,@(4,r1)`
  where ours loads the pool word first is the field's pointer type: two `char *` fields where ours had `void *`
  and `char *` (sdap_write's `sdap_iter`).
- **`ret` and a cse base swapped in two callee-saved registers**: a failure test that sets `ret = -1` and falls into
  the shared `return ret` ranks `ret` above the base; `goto fail` into the `else ret = -1;` arm of the enclosing
  test lowers it without changing the blocks (sdap_write). A plain `return -1` there also swaps them, but crossjump
  then merges it with the early `return -1`s.
- **Reload register alternating r1/r2 between call sites**: a call through a spilled `REG_EQUIV` address pseudo
  takes the next spill register after the last reload (`last_spill_reg`), so one more or one fewer reload
  anywhere before it flips the register.
  First check that the original spilled that address at all: at `-Os` gcse's code hoisting merges an expression
  (a call's `symbol_ref` load too) that two or more blocks immediately dominated by one block compute, and the
  hoisted pseudo lives across the arm's calls, is spilled and reloaded per call. Two arms that both load the callee
  into r1, with other reloads alternating around them, were never hoisted: the arms were not `if`/`else` but a flag,
  `bool add = true; if (skip) { trace.info(...); add = false; } if (add) { ... }`. The second arm then hangs
  under the join block, hoisting does not see it, and jump bypassing after gcse threads the flag away without a
  trace (addReconnectTask, 2 to 0; list the reloads and the pseudo of each call from the `-dg` dump).
  The rotation runs over the spill registers in register order, and a register joins them only when `find_reg`
  picks it for some insn (`-dg`: `Using reg N`). If the original's reloads cycle through `r0` as well as `r1`-`r3`,
  `r7`, an output reload of class `R0_REGS` puts it there: `{ register int z __asm__("r1"); __asm__ volatile (""
  : "=z" (z)); }` before the final `return` reloads through `r0`, and flow2 deletes the dead copy into `r1`, so
  it emits nothing (eglMakeCurrent). A stack parameter tested with `cmp/eq #imm,r0` gives such a reload by
  itself when read plainly: it stays in its incoming slot and each test reloads it into `r0`. Read through
  `*(volatile int *)&p` the load is a pseudo that local-alloc puts in `r0`, and `r0` leaves the spill set
  (hgeglContextCreateNative).
  Identical `ret = 1;` arms of a spilled `ret` that crossjump in ours but stay apart in the original (stores
  through r0 and r1 in turn) are the same case: with only r1 in the spill set every arm's reload is the same
  insn. The `"=z"` dummy before the `return` gives the rotation (DA_vcExport_Encode_strcat, 9 to 0).
  A spilled `ret` whose `= 0` init the original stores through a reload register (`mov #0,r0; mov.l r0,@(12,r14)`)
  where ours stores another local's zero register (`mov.l r9,@(12,r14)`, cse found `data = 0` first) is declared
  before the other zero-initialised locals; that also restarts the rotation the later `ret = 2` arms follow
  (sVCardDyn_PDIParser_PropertyCallback).
  Before steering that rotation, count the `ret = -1` stores: each one is a reload, so one too many shifts every
  later arm. Two failure tests that share one `mov.l rN,@r14` block, the first entering it with `bt.s X; mov
  #-1,rN` (dbr) and the second falling into it, are one assignment: `else if (f12 > 1 || disconnect(...) != 0) ret
  = -1;`. A jump-table entry that points at the `mov #-1` whose store the range check reaches by dbr (`bra X + 2;
  mov #-1,r1`) is `case 6: default:` with one body, even when a sibling has its own `case 6:`. With both, the asm
  uses and `"=z"` dummies a draft needed are gone (sppcrd_write, 39 aligned lines to 0).
- **Spilled local loaded through its own address register**: a test of a spilled pseudo at a slot past the
  `@(disp,Rn)` range reloads the value and its `r14 + 64` base into one register, which reload_combine then folds
  into `mov #64,r0; mov.l @(r0,r14),r1`; the original's `mov #64,r0; add r14,r0; mov.l @(0,r0),r1` keeps the base
  in `r0` for the next slot's reload (`@(12,r0)`). Copy the local into a hard-register local first, `{ register
  int c __asm__("r1") = cr; if (c != 0) ... }`: the load is then a plain move into a live hard register, which
  reload cannot also use for the address. An asm copy (`"+r"`) gives the same code but adds 2 pre-dbr bytes
  (dproto_ParseNode's quoted-printable scanner).
- **Two arms' identical last store**: arms that both end by storing a reload register through `@(r0,r14)` (`cr =
  1;` and `ws++;`, different slots in `r0`) are crossjumped into one store, and dbr then jumps into the other
  arm's slot. The original keeps them apart when one arm ends with another statement: `ws++; lines = 0;` instead
  of `lines = 0; ws++;` (sched2 restores the order). A `cmp/hi` range test of a jump-table `switch` landing on
  another return path's `bra` to the epilogue is `default: return ret;` (dproto_ParseNode).
- **Pointer parameter folded to its frame slot by cse**: an inline's `int *out` parameter that the original keeps
  in a callee-saved register (`mov r14,r12; add #8,r12`, then `mov.l r1,@r12` per arm) while ours stores at
  `@(8,r14)`: an `__asm__ ("" : "+r" (out));` at the head of the arms that use it hides the address from cse1 and
  cse2. If cse then substitutes a spilled variable known equal to a stored constant (`*out = 1` becomes a `ret`
  reload while `ret == 1`), store from a hard-register local, `{ register int one __asm__ ("r1") = 1; *out = one;
  }` (PB_GcfMsgMgr_Call_GetPhonebookCB, 10 to 0).
- **Small leftovers of a long Ghidra draft** (sVCardDyn_PDIParser_PropertyCallback, 117 to 0):
  - Decode every jump-table entry and compare its body's string literals with the draft's case: a generated
    switch can drop a case, which then goes to `default` and moves every later body and the pool.
  - A loop index the original copies to another callee-saved register after the loop (`mov r8,r12`, then `r8`
    reused by the next loop) is a copy into its own local (`np = j;`) read later instead of the index.
  - The call address of a call whose result is ignored in `r0` where ours has `r1`: the callee returns a value
    (`char *sVCardDyn_ToUpper`, not `void`).
  - A conditional branch that takes its delay slot from the target (`bt.s out` with out's `tst r9,r9`, entering
    at out + 2) where ours takes the fallthrough insn: the original wrote the shared tail in both arms (`if (ret
    != 0) { Info; Disconnect; } else { ...; if (flags & 4) { Disconnect; } }`) and crossjumping merged them.
- **Shared tail of two arms at `-O`**: GCC 3.3 crossjumps at `-O` too. Code jumping from one arm straight into the
  middle of the other's test (the `none` arm into `t->context != 0`, skipping `c->vgContext`), or one call reached
  from two arms that each loaded its function pointer, is the full test or call written in both arms
  (eglMakeCurrent).
- **Copy kept in one arm, the original in the other**: cse (no `-fcse-follow-jumps` at `-O`) substitutes a copy
  only in the block that falls through from it. An inline parameter copy the original reads in the arm after the
  branch (`mov.l @(60,r14),r4` for `c >> 24`) while the one-insn other arm uses the outer variable (`mov r11,r0`
  between the compare and `bf`) means the arm with the work was the jump target in RTL: `if (!(a < 1.0f)) return
  c; return hwgColorAlpha(c, a);`. if-conversion moves the short arm into the test, so the layout is the same as
  `a < 1.0f ? ... : c`. The same goes for an outer `c = color;` kept as a `mov` before a call and masked later
  (HWGDrawable_updateShadow). There, an inline result passed straight to a call is a `?:` in the argument
  (`setColor(r, p ? hwgPremultiply(color) : color)`): through a shared local, its register moved the loop's
  results from `r0` to `r5`.
- **Copy between the compare and its branch**: `cmp/eq; mov.l @a,r1; mov.l r1,@b; bt` is if-conversion on
  `if (x != y) v = f(); else v = w;`; `v = w; if (x != y) v = f();` copies before the compare.
- **Two store-flags compared**: `negc` for `a != 0`, `movt` for `b == 0`, then `cmp/eq; bt` is `(a != 0) == (b
  == 0)` passed through an inline `same(int x, int y) { return x == y; }`; written in place, fold flips both
  tests and the branch (HWGDrawable_updateFade).
- **Stores in the reverse order of their addresses**: two zero stores to address-taken locals where the original computes `&value` before `&len` but stores `len` first: sched1 follows the source order of the stores, and each address is computed just before its store. Taking the first address into a pointer before the other store gives both orders: `{ const char **pv = &value; len = 0; *pv = 0; }` (VCardDyn_Init); `value = (len = 0)` evaluates `len` first.
- **Stack copy for a by-reference argument stored last**: a local's store into its stack slot (for `std::max(fd,
  m)`) that the original issues after the block's other stores, where ours stores it right after the load, is a
  second local: `int t = fd; m = std::max(t, m);` (io-media-nvidia `nv_socket_select_lists.cc`, 33 to 0).
- **`sett; movt` for a constant argument**: a 1 built with `sett; movt` is a store-flag whose compare cse folded to true, e.g. `!err` with `err` known to be 0 there (DataBase_Init's `Config_GetInt(..., 0, 0, !err, 0, &val)`). A plain `1` is `mov #1`, and other zero arguments then pick up a `movt` of an earlier test.
- **Byte store issued ahead of an address add**: a `mov.b` field store sched2 issues one slot early, with a later
  `*(T *)(p->buf + n)` store in the block, is that cast store: it has no field info, so it conflicts with the byte
  store and gives it a dependence chain. The original names the field (`btio_dev.ch` is a `struct bt_ch`, written
  as `d->ch.mtu`, btio_devWrite). A raw store that should conflict keeps a load behind it the same way.
- **Store order set by field types**: stores sched2 orders differently around a struct init (a spilled flag's zero, an `&val` local's zero) can follow from alias sets: `long val` with an `int` struct field let them settle where the original has them (DataBase_Init's `m->prio = 3` and `val = 0`); try `int`/`long`/pointer variants of the stored fields and locals (bt_stepDiscovery: `unsigned char *f8` for `void *f8` swapped two event stores). An event's `type` store the original issues before loading the value field (`evt.type = 9; evt.value = t->req;`) and a frame address add issued before a field store both came from `long type` in the event structs (fbusl2cTransport_Process, after every store order had been tried with `int`).
- **Entry zero-stores to `&x` locals**: locals whose addresses go to getter calls get their frame slots in the order
  of those `&x` uses, not by declaration, and their zero initialisations conflict in sched2 when they have the same
  pointer type, so they keep source order. One `void *` among several that the original stores out of that order
  (and whose address register setup delays a parameter copy past the first test) is another pointer type:
  `struct GcfResp *resp` among the `void *` FV lists, with the inits in slot order and the last list zeroed last
  (sPhone_ReadPhonebookEntryCallback, 2 to 0, after all 720 orders of the `void *` type were 10 at best).
- **Equal-priority insns after an empty asm**: after priority, rank_for_schedule ranks ready insns by their link to
  the last scheduled insn: one with no link (or a link costing exactly 1) beats an anti/output-dependent one, which
  beats a data-dependent one, before the dependent count and insn order. An empty laundering asm costs 0, so an
  add on its output loses to any independent constant load that follows it (bt_hciInitSeq's `add #49,r8` after
  `__asm__ ("" : "=r" (g) : "0" (&bt_glob))`). Read the class off `-fsched-verbose=6`'s ready lists (highest rank
  last) before sweeping orders. There the launder had become unnecessary: once the type store went through a cast,
  plain `bt_glob.f31 = 0; bt_glob.f30 = 101;` formed the same `bt_glob + 49` base and matched. After each fix,
  retry the draft without the workarounds added for earlier differences. That includes edits a greedy sweep kept,
  not only asms, pins and flags: a statement a both-arms sweep had copied into two arms cost 262 halfwords once the
  prologue was fixed (sDataAccess_Common_RespCB, 1321 to 1059 by undoing it).
- **Two insns freed by the one just issued, taken against rank (3.3 SH-4)**: insns an issue resolves join the
  ready list behind the existing ones in the order of its forward-dependence list, which runs from the latest insn
  back, and within the same cycle the list is not re-sorted: the later insn in RTL order goes first, whatever
  `rank_for_schedule` says (`-fsched-verbose=6` shows ready list `150 914` and `914` issued although `150` has more
  dependents). After `*w++ = v` the store frees both the `w` add and the `v >> 8` shift; the original's
  `add #1,r7; shlr8` wanted the shift first in the source: `*w = v; v >>= 8; w++; *w = v;`. A u16 field stored as
  two bytes with `mov.w`/`extu.w`/`shlr8` is a 32-bit temp (`unsigned v = e->a`); `*w++ = e->a` narrows to a
  `mov.b` load. When the field's last `w++` sits in a crossjumped tail with the next field's load ahead of it, the
  increment goes after that load in the source (`unsigned v = e->b; w++; *w = v; ...`): the next field's address
  reload otherwise sits between them and stops the crossjump (io-media-nvidia `nv_vp1_dxva2_build.cc`, 148 to 0
  with `acc->put4(b, o + n, 4); n += 16;` in the loop instead of a `p` pointer: strength reduction then keeps the
  original's `o + n` start in a register, where `n`'s known 0 folds `p = o + n` away).
- **Byte stores that sched2 reorders past each other**: char stores (alias set 0) conflict with every store, so
  each chain keeps source order and the priorities follow from it. When the original issues a constant or an
  address add before a store chain that no statement order gives, compute which dependences would produce its
  order and drop them with types: a packed enum (`enum __attribute__((packed)) E { ... }`, QImode with its own alias
  set) or `_Bool` for each byte field that must not conflict. Psc_FrameReadAck's `ack[2] = 4` (the `mov #4` of
  both arms in the `bf.s` slot) needed the ack length and status as two packed enums in a `struct PscAck` and the
  frame flag as `*(_Bool *)&f[0x209]`, written first in the mismatch arm (5 aligned lines to 0, after 144 store
  orders of the char form). A call adds only anti dependences (cost 0) on the stores before it.
- **Spill store ordered by an indirect byte store**: a spill of a variable's home pseudo carries the variable as its
  MEM_EXPR, so `nonoverlapping_memrefs_p` separates it from a store whose MEM_EXPR is another decl (`cs[0] = x`),
  not from one through a pointer (`pcs[0] = x`, which conflicts and chains the spill after it). That chain raised
  the priority of `slot`'s address load over the memset address in Psc_UrcPpbl's prologue; `pcs = cs; cs[0] =
  empty[0]; memset(pcs + 1, ...)` matched (6 aligned lines to 0).
- **Two independent loads issued in the wrong order**: with equal priority, rank_for_schedule prefers the insn with
  more forward dependences before falling back to insn order, and a load counts an anti dependence on every later
  store it may alias. An `int` array element loaded next to frame stores of `int` locals gains those stores and
  wins the tie; a `long *` (or enum) array drops them and lets the other load go first. Moving the loads in the
  source changes nothing (SMS_GcfMsgMgr_Call_DownloadCB's storage list, `-fsched-verbose=6` lists each insn's
  dependents). The same type on a struct's list let a field store pass an element load (GetPropertiesCB).
- **Zero stores to locals in the wrong order**: the stores that clear a helper's out-parameters (`value = 0; len =
  0; ...`, each through its own address register) chain only within one alias set (`int` and `unsigned int` share
  one; `long`, `unsigned long` and each `enum` have their own), and the chain sets their priorities in sched2. The
  greg dump shows the source order (which store reuses which reload register); when the registers match and only
  the issue order differs, sweep the locals' types, not their order. DeviceData_Init's `unsigned long len` and
  `int proto` gave 12 halfwords; `unsigned int len`, `int val` and an `enum` for `proto` matched.
- **Array base loaded before a call, indexed after it**: `@(r0,rN)` with the base in a callee-saved register loaded
  in the `jsr` slot and the call result moved to r2 is `l = ctx->list; r = f(x); if (l[i] == r)`. Written as
  `ctx->list[i] == f(x)` the base-plus-index add is expanded before the call, and combine never merges across a call,
  so it stays an `add`; `f(x) == ctx->list[i]` loads the base after the call (SMS_GcfMsgMgr_Call_GetPropertiesCB,
  one `l` per loop to keep the allocation).
- **Stack-parameter loads held behind field stores**: an incoming stack argument (`mov.l @(36,r15)`) the original
  loads before the register parameters' stores into a freshly allocated object, where ours stores first, has a type
  whose alias set differs from those stores; the caller passed pointers, so sweep `int`/`void *`/`char *` over the
  parameters and their fields (io-media-nvidia `nv_spu_render_open.cc`, 11 to 4). The reverse, a pointer-field load
  the original keeps behind an `int` store, is `-fno-strict-aliasing` (`nvdec_base2_close.cc`).
- **Address computed ahead of a tied load**: two ready insns that sched2 issues in the other order (ours `mov.l
  @r9,r7` before `add #60,r8`) where nothing in the block orders them: rank_for_schedule goes by priority, then the
  number of dependent insns, then insn order. A longer chain behind the original's first insn gives it priority:
  `&resp` feeds the `resp.result` store, and a later load that may alias that store (`p->svc` declared `int` with a
  cast at the use, sharing the `int` store's alias set) becomes a true dependence (PCtrl_SimServiceOpen_Call).
  Before the dependent count, rank_for_schedule prefers an insn that does not data-depend on the one just issued
  (or depends with latency 1): a reload address add (`mov r14,r1; add #64,r1` for a frame offset past 60) depends on
  its `mov` with cost 0 and loses an equal-priority tie to any independent store. Lower that store's priority
  instead: it got it from an output dependence on the store through the add, so a type with its own alias set there
  (`long flags` among `int` fields) and that store placed before it in the source give the original's order
  (sPhone_Callback; `-fsched-verbose=6 -dR` prints each insn's priority and the ready lists per cycle). In
  SMS_PhoneSMSPeekDetail_Call the `req` store issued before `add #96` lost its tie once `long storage` in the request
  struct dropped its output dependence on the later `resp.result` store.
  Insns made ready together in the middle of a cycle (both anti-dependent on the store just issued) are not
  re-sorted: the one later in RTL order issues first, whatever the priorities. A reload store address (`mov r7,r5;
  add #13,r5`, emitted right before its store) that ours issues ahead of the stored value's first copy, where the
  original starts the value first, is a pointer local set before the value: `unsigned char *p = &d[3][1]; unsigned
  v = ...; *p = v;` (io-media-nvidia `nv_pred4_vertical_left4.cc`).
  Two loads off one pointer issued in the wrong order (`lo` before `hi` of a 64-bit time built as `t = hi; t <<= 32;
  t |= lo;`) where reading `lo` first in the source reallocates the block: launder the later value with a
  non-volatile asm, `unsigned lo = f->lo; __asm__ ("" : "+r" (lo)); t |= lo;`. The asm hangs the `lo` chain off one
  more insn, so the `hi` chain issues first, and unlike an `asm volatile` it does not pin the zero constants below
  it (io-media-nvidia `nvma_layer_flush.cc`, 7 to 0).
- **Arms that differ in one constant, each recomputing an address**: `cmp/eq #1; bf.s L; mov r8,r9`, then `mov.l
  A,r11; bra J; add #124,r9` and `L: mov.l B,r11; add #124,r9` where ours if-converts the constant into one register
  is the following block written out in both arms with the constant inline; crossjumping merges the tails from the
  first differing insn on. Preset, ternary and `__builtin_expect` forms of a chosen variable stay if-converted
  (sDataAccess_SetEventDestinationCallback: the DeRegister/Register pair in each arm of `type == 1`).
- **A parameter adjusted in place in its incoming register**: `add #4,r5` on the incoming pointer where ours copies
  it to r3 first: global drops a pseudo's hard-register preference outside its preferred class, and one `cmp/eq
  #-4,r0` (`&ev->f == 0` folded to `ev == -4`) makes that class R0_REGS. A null test the original keeps on a pointer
  already dereferenced (`tst r8,r8`) means `-fno-delete-null-pointer-checks` in the file's flags; then `d = ev->f;
  if (h == 0) ...; if (d == 0) ...` keeps the add, and block-scoped `int *d` per case lets each take the original's
  register (smlp_Write). Its argument loads after the request struct stores needed `int val` (not `void *`) in that
  struct and the `h->pending = 0` store, issued after the next field load, a `long` field.
- **An inline's parameter copies used only after a join**: the original copies the outer `p`/`ev` into callee-saved
  registers at an inline's top, keeps using the outer ones (still in `r4`) up to the first call and the copies
  after a later join, where ours keeps the outer values in callee-saved registers for the whole function. cse
  replaces a parameter copy by the older pseudo wherever its path reaches, and a path follows every single-use
  label. `if (buf != 0 && f(buf) != 0) { free(buf); buf = 0; } if (buf == 0) ...` gets its `buf == 0` edge
  threaded straight to the failure arm, so all labels are single-use and the path covers the whole inline; the
  original's `bt` to the `tst` of `buf` means `-fno-thread-jumps` in the file's flags (oppsrv_event, the other
  oppsrv functions match with it too). A case whose test uses the outer register and whose stores after the
  `if`/`else` join use the `r4` argument copy is the same pattern: that case body is an inline taking `p`.
  Pointers into the event the original builds before the first call (`ev + 12` in r12) are locals set at the
  inline's top (`name = ev->name;`).
- **Store run out of source order**: a run of independent zero stores that sched2 issues with some offsets first
  (`@(4,r2)`, `@(12,r2)` ahead of `@(0,r2)`) while the original keeps source order has an extra dependent on those
  stores: a later store at the same offset from the same register after `add #60,r2` looks like the same address,
  and the dependent count breaks the tie. Array elements (`t->w[17]`, `t->w[33]`) don't tell them apart; named fields
  do (nonoverlapping component refs), which drops the dependences (fbusl2cTransport_Deinit: `int w[16]` then
  `int f40, f44, ...`). Two member arrays also count as distinct fields: a 30-entry table that schedules one
  element's store early is two arrays split there (io-media-nvidia `nv_ddsp_c_ctor.cc`, `ops[16]` and `pred[14]`).
- **Return block with an empty `bra` slot**: `mov #K,r0; bra L; nop`, or `mov #K,r0; bra; add #4,r14` with the slot
  filled from the epilogue, means dbr's backward fill of that `bra` stopped right away. A code label between the
  `mov` and the `bra` does that (backward scans stop at labels; forward steals pass them), so something enters
  between the value and the jump; a branch elsewhere carrying `mov #K,r0` in its slot to the epilogue started at the
  label before the `mov` (dbr copies it and follows the `bra`). An unfilled conditional branch in front of such a
  block means its fall-through was not owned (a label before the `mov`) or the value register counted as live at
  the branch target (sdp_deCheck, open). AT_Process's form: the other path sets the value before its own test and
  jumps to a label between the assignment and the return, `ret = 0; if (r == 0) goto out; ... ok: ret = 0; out:
  return ret;` (the `bt.s; mov #0,r0` is dbr's backward fill of that early `ret = 0`), and a third path entering
  at `ok:` (`AT_Ok(at); goto ok;`) keeps the label before the `mov` too, so the fall-through branch stays unfilled
  and move2add leaves the `mov #0,r0`; the third path's `bra` then copies `mov #0,r0` from `ok` into its slot.
- **Equal-priority stores in source order (luid)**: stores with the same priority, the same dependents (the next
  call and branch) and no link to the last issued insn go out in RTL order, and a spilled local's initial store is
  the output reload emitted right after its `x = 0;` insn. The order is then fixed by where each initialisation
  sits in the RTL, not by the store addresses; read the ready lists in `-fsched-verbose=6` before sweeping orders
  (sNetAccess_UpdateThread).
- **Exit with its own epilogue jump**: one failure test of a chain that returns through its own `add #4,r14; bra` into the epilogue instead of the shared `return` block is a `return` placed inline between `goto`s: `if (a > 667) goto bad; if (a > 22) goto ok; bad: return 18; ok:` (bt_chConnectReq; a switch with the `return` under `default:` gives the same).
- **Constant kept in a register**: a local constant the original loads in the prologue (`mov #20,r12`) and adds late after an if-then (`add r8,r12; add #33`) where ours folds the sum is cse following the path through the skipped block: `-fno-cse-skip-blocks` in the file's flags (sdps_rxPdu).
- **Byte loaded straight into the result register**: `mov.b @r1+,r8; ...; extu.b r8,r8` where ours loads into a
  scratch and extends into r8 is a signed load assigned first and narrowed at the use: `n = (signed char)*p++; n =
  (t | (unsigned char)n) << 2;`. Post-increment reads (`p = f->resp + 2; t = *p++ << 8;`) instead of `p[2]`, `p[3]`
  give the original's cursor register; the event code store that then took the wrong scratch register is pinned,
  `register int k __asm__("r2") = 6;` (btraw_event).
- **Shift built in place**: a value shifted and or-ed in its own register (`shll2 r3; or r2,r3`) where ours copies it to r0 for `or #3,r0` is a `unsigned char` local, not `unsigned int`; the type also dropped an asm hack on the call result (bt_dlcSendFrame).
- **Count copied out of a caller-saved register**: a loop count the original keeps in r6 and copies to the return register after the loop is an inline helper's own counter (`static inline int collect(T **const list)`, `n = collect(list);`); a zero stored before it from that return register is the caller's `int n = 0;` (btmgr_devList).
- **Conditional increment vs `+=`**: `n += (x == 7);` schedules the load of `x` before the increment of `n`, but `if (x == 7) n++;` schedules it after (sPhone_Callback's call-count loop).
- **Store left in a branch's delay slot**: a frame store the original puts in the `bf.s` slot after a field test is
  issued after the test's load, so sched2 must be free to sink it: an `&x` local whose type shares the field's alias
  set (`int empty` against an `unsigned` state) keeps it ahead of the load; `long empty` lets it sink. With an alias
  set 0 load the store goes after the load in the source (`int t = *(T *)((char *)vc + k); empty = 1; if (t & 1)`)
  (VCard_GcfMsgMgr_Call_RecvGetDataCB).
- **Constant for a spilled variable issued early**: a spill slot has a fresh alias set, so its store never orders
  against a field load and the constant feeding it gets a low priority (ours issues `mov #5,r2` after an
  independent `mov r8,r0`). A load in alias set 0 (a `may_alias` typedef) conflicts with every store before it,
  the spill store included, which puts the constant on the load's chain. The extra dependents it also gives to
  other frame stores can then win a tie against an earlier load: a `may_alias` type on that load too (anti
  dependences to the later stores) restores the order (VCard_GcfMsgMgr_Call_RecvGetDataCB: the state word and
  `ctx->maxLen`).
- **Zero stores issued after a constant store the original puts last**: frame struct stores (`ev.a = 0; ev.b = 0;`)
  that sched2 issues after `ev.type = 3` because the type store's register is reused for the callback address load
  get that load's priority with a `may_alias` type on the zeroed fields: they then conflict with the callback and
  userdata loads. The zero register that cse took from `ctx->error` lands in r2 once `ev.type = 3` comes first in
  the source (its constant occupies r1). The `r4 = &ev` / `r0 = m` argument moves came out in the original's order
  only with the callback declared `int (*)(...)`, its result unused (DataAccess_SCResponse_BssServiceWriteCB).
- **Zero-filled local copied with `memcpy` from .rodata**: a `memcpy(local, d_xxx, N)` from an all-zero constant at
  function entry is a struct with a `char` array initialised from a string, `struct { char s[96]; } m = {""};`
  (a string is never "mostly zeros", so the constructor goes to the constant pool); `char m[96] = ""` is a byte
  copy and a `memset` (sPCtrl_Connect).
- **Byte array initialiser: `memcpy` or clear and stores**: a local `unsigned char b[N] = {...}` is copied from
  .rodata with `memcpy` unless the *written* elements are at least 3/4 zeros (GCC 3.4's `mostly_zeros_p` counts
  the listed elements, not the array size); then it is cleared (word stores, or `memset` for a large one) and
  each non-zero byte stored. Pick the explicit element count to land on the original's side: up to the last
  non-zero byte for a copy, trailing zeros added until 3/4 for a clear. A string literal initialiser
  (`char s[32] = "..."`) is copied by words instead (ndr startup 0x804ba28).
- **1-byte locals packed after every array**: consecutive byte slots (0x938, 0x939, ...) that sit above the
  arrays declared later in the source are one-`char` structs (`struct Byte { char b; }`): a QImode record is not
  promoted, so its address goes through ADDRESSOF and it gets its slot only in purge_addressof; a plain `char`
  or `bool` is promoted and takes a word slot at its declaration. A pointer whose address is taken (`char *end =
  0; strtol(s, &end, 10)`) behaves the same: declared first, it is stored first but placed after the arrays.
- **One pointer per object block**: a function that creates many objects and spills only some of the pointers
  (a few `mov.l r0,@(N,rX)` after `new`, the rest in r8) declares each in its own block, `{ CSeAct *p = new ...;
  }`: one pseudo each, so reload spills only those live across a register-hungry stretch, in creation order. A
  single `p` reused through the function stays in one register throughout.
- **Constant built from a neighbouring offset**: ours `add #16,r1` turning a member offset already in r1
  (0x23c) into another (0x24c) where the original loads the second from the pool is an `if`/`else if` on a
  member the original wrote as a `switch`: cse no longer carries r1 into the case blocks (ndr `replayCh5`).
- **Loop counter started from a frame word**: `mov.l @(16,r14),rN` straight after storing 0 there, then a range
  test before a jump table, is a counter initialised from an array element (`unsigned i = w[3]`, no `extu.b` on
  the load) and stepped as `(unsigned char)(i + 1)` in a `do`/`while` whose `switch (i)` default falls through to
  the step; an `unsigned char` counter adds `extu.b` to the first load (ndr `processREV`).
- **Argument passed without `extu.b` to an `unsigned char` setter**: the caller's declaration took an `unsigned`
  (the callee forwards r5 untouched); declare the address a second time with that type.
- **Two separate `mov #0` registers storing adjacent frame words** at entry are one 8-byte field (`long long`) set
  to 0: the DImode move uses a register pair (bt_hciInitSeq's request struct).
- **Check a crossjumped tail's callee**: a `bra` into another arm's call where ours shares the error tail means the
  call is that arm's function: the unhandled-service message goes through `CDispatcher_SendInfo2Router`, not
  `SendError2Router` (DataAccess_SCResponse_BssServiceWriteCB, pool word at the target).
- **Field offset in a register other than r0**: `mov.w 0xf0,r1; mov r8,r0; mov #1,r2; mov.l @(r0,r1),r1` (the base
  copied into r0, the offset in r1) is `register int k __asm__ ("r1") = 0xf0; if (*(unsigned *)((char *)m + k) & 1)`.
  An `__asm__ ("" : "=r" (k) : "0" (0xf0) : "r0")` gives the same registers, but the asm sits between the offset load
  and the `mov r8,r0` reload (its r0 clobber orders them), so sched2 issues the `& 1` constant first
  (VCard_GcfMsgMgr_Call_RecvAcceptCB).
- **Read the original's data flow before trusting a draft's statements**: a list loop whose slot loads and stores
  don't pair up (one list read but never advanced, another stored twice) is a copy-paste bug in the original
  (`imeiL = imsiL->next;`), and only the buggy statement matches. A value one call site reloads after the call while
  the draft's `pure` prototype keeps it in a register needs a second, non-`pure` declaration of the callee under the
  same `__asm__` name for that call (RcssMsgReceive_AbProfileGetInfo, 15 aligned lines to 1). Its last line, a `bt.s`
  slot the original fills with the fall-through's first insn where ours steals one from the target, was dbr reading
  the branch as unlikely: `if (__builtin_expect(f(...) != 0, 1))` on that one error test.
- **A min kept as `cmp/gt rC,rT; bf.s; mov rT,rN; mov rC,rN`** (the doubled length in a temporary, `count` in its
  own register from the load on) is `if (maxLen * 2 <= count) n = maxLen * 2; else n = count;`. `n = 2 * maxLen; if
  (n > count) n = count;` builds `n` in place, and `count` gets another register, which also changes the zero cse
  takes for a store under `count == 0` and with it what crossjumps (VCard_GcfMsgMgr_Call_RecvGetDataCB, 28 aligned
  lines to 9 halfwords).
- **Parameter copied to a scratch register in the prologue**: `mov r4,r2` among the register saves, used once much
  later (one arm's first loop test, `@(16,r2)`) while the rest of the function reads the parameter from r4 or its
  spill slot, is a hard-register copy declared first, `register T *p __asm__ ("r2") = rc;`, used only in that test
  (`if (i < p->n) do { ... } while (i < rc->n);`). Declared after `unsigned int i = 0;` the `mov #0` is issued first;
  an ordinary `p = rc` copy is a pseudo held over the whole loop (RcCtrl_GcfMsgMgr_Ctrl_ResetCB).
- **Register taken by a later pseudo**: when ours gives a long-lived pointer the register of a parameter that died earlier and the original gives it the next one, a short-lived local that conflicts with the pointer must take that register first: an asm use of the local raises it (`reg` in btmgr_disconnect). Then check case order: a shared `ret = 5` block falls in after a case only when that case's label comes first in the switch.
- **Where an asm use goes**: an `__asm__` use added for register allocation is an insn sched2 sees, and it ends its
  cycle, so placed inside a block it can reorder the block's independent insns. The use counts the same anywhere in
  the function: sweep its position over every statement boundary (one compile each) and keep one that leaves
  scheduling alone; sPhonebook_DownloadViaFBUSMultiple matched with it moved from the reply block to right after
  `if (pb != 0) {`.
- **Clamp kept as a branch**: `mov rP,rN` before a `cmp/pz` and `mov #0,rN` on the fall-through is `if (len >= 0) n = len; else n = 0;` into a local; `if (len < 0) len = 0;` and ternaries become `movt`/`neg`/`and` (obsrv_putStart).
- **Slot picked with a mask**: `add #-1` on a counter and `and` with the slot pointer (`(i - 1) & p`, combine's form of `i == 1 ? 0 : p` when `i` is only ever 0 or 1) is an inline search ending `if (i == 1) p = 0; return p;` whose caller tests the result in a nested `if (p != 0) { ... }` with one `return p` at the end. A ternary, or an early `return` after the call, lets jump threading take the null test apart and the select stays a branch (simap_create).
- **Helper result re-tested on some exits only**: an inlined helper ending `if (fail != 0 && gcf != 0) { free(gcf); gcf = 0; } return fail;` whose `fail == 0` exit jumps straight past the caller's error test while the null-`gcf` exit and the fall-through after the free still run `tst rF,rF; bt` is the call written into an existing `int` local, `if ((r = helper(p)) != 0)`. `if (helper(p) != 0)` with an `int` return threads every exit to the error call; an `unsigned char`/`_Bool` return threads none (sPhone_ProcessNADPower).
- **Case result in its own register**: a `switch` arm that keeps its result in a separate callee-saved register (`mov #-1,r8` before its calls, `mov r8,r2` into the shared `ret` at the join) is an inline helper with its own `int ret = -1;`, called as `ret = helper(...)`. A `-1` loaded into `r0` in the prologue is an early `return -1;` ahead of the `switch` (btio_devCtl).
- **Minimum evaluated twice**: a nested minimum whose compare runs in each arm of the inner test and whose store arm reloads every field is the macro text written out with an `int`-typed inner `?:` (`*n < (b->n > (unsigned short)d ? d : b->n) ? *n : (...)`); with a `short` inner value the conversion hides the `?:` and fold makes one MIN_EXPR. A field load the original shares with an earlier store through a parameter (`*p = b->rd`) needs another pointer type for that store (`void **p`, bt_bufPeek).
- **Loop address not strength-reduced**: a loop that recomputes `base - i + k` every pass (`mov r6,r1; sub r2,r1; add #16,r1`) while a store pointer still steps is `-fno-strength-reduce` in the file's flags; no source form stops loop.c reducing the giv, and an extension that does (`info[(short)(16 - i)]`) changes the address arithmetic. Check that the module's other files still match with the flag (obsrv_pullVcard, obsrv_pullPhonebook).
- **Maximum computed into a temporary and copied in the `bt.s` slot** (`mov r9,r1; add #16,r1; cmp/hi r4,r1; bt.s;
  mov r1,r8` then `mov r4,r8`): `if (x + 16 > m) n = x + 16; else n = m;`. `n = x + 16; if (n <= m) n = m;` computes
  into `n` directly, and there cse also fed later `= 0` stores from a pointer a test had proved NULL where the
  if/else form gives the original's fresh `mov #0` (MemMgr_Malloc).
- **Zero stored from a call result**: ours stores 0 from the register holding a call result that a `!= 0` test proved zero (`mov r0,r9` in the delay slot, `mov.l r9,@(36,r1)` later) where the original loads a fresh `mov #0`. That is cse's jump equivalence carried along a followed path; `-fno-cse-skip-blocks` (or `--param max-cse-path-length=1`/`2`) in the file's flags may cut it. Fix the register allocation first: with the wrong allocation the flag changed nothing (SAP_abortReadCb, which also needed two `ret` uses). When the zero is a `case` default far down the path, keep the result in a variable the code reassigns before then (`r = f('('); if (r != 0) ...; r = GetState(job); if (r != 3 ...)`): the second set takes it out of the zero class, the store falls back to the class's next register (a prologue `type = 0`), and a path length that ends before the default (5) leaves a fresh `mov #0` (SieHfp_UrcSdbr).
- **`global.field` against `p->field` for cse bases**: with `p` known equal to `&global` (a jump equivalence or a REG_EQUAL note), cse relates `global.field` constants to `p` and addresses them as `p + K`; `p->field` gets no such relation across blocks. When the original addresses a field from a base register that ours recomputes, or the reverse, write the accesses through the global, and sweep `--param max-cse-path-length` with it: how far a path reaches decides which blocks share the base (BssGap_CallSendHCICommandCB).
- **One arm keeps a literal the others address from a cse base**: pass `g` to that arm through an inline helper (`self = g`), or alias that sub-object at its own `d_<addr>` symbol. A 0-displacement `@(0,rN)` for `g->field` at offset `64` (`0x40`) from a CSE base `r11` comes from `LEGITIMIZE_RELOAD_ADDRESS` splitting `64` into `high = 64, low = 0` when the field is written directly through `bssgap.field` (not a `T *const` param) with `arg` stored before `fn`. When a long `cse2` path (`--param max-cse-path-length=13`) reaches a later stack local read and substitutes a prologue-spilled `&local` pointer (`mov.l @(sp,r14),r0; mov.l @r0,r2`) where the original reads `@(r0,r14)` directly, reading `*(unsigned int *)((char *)buf + _off)` with `register unsigned int _off __asm__("r0") = sizeof buf + sizeof name;` keeps `_off` out of `cse2`'s constant-spilling table and emits the exact `mov.w; mov.l @(r0,r14)` (`BssGap_CallSendHCICommandCB`).
- **Jump table from 0 with leading default entries**: a table indexed without the `add #-N` when the lowest real case is N > 0 has explicit low cases that jump elsewhere than the switch end: `case 0: case 1: case 2: goto after;` with `after:` right behind the switch. Cases that only `break` are dropped as default (fbusTransport_Process).
- **Only jump-table bytes differ**: identical code with two entries of a `switch` table swapped means the two `case` labels are swapped in the source, not the bodies (sdps_l2Event's cases 5 and 6).
- **Parameter copied into two registers**: a parameter the original copies into two callee-saved registers in the prologue, one used only by a few calls and the other everywhere else, is `T *self = g;` with those calls taking `g` and the rest `self`. cse makes `self` the class head (it lives longer) and leaves `g` where its path stops; the rerun cse pass (`.18.cse2`) then merges them back into one, so the file's flags need `-fno-rerun-cse-after-loop` (BssGap_CallRadioStatusGetCB).
- **Some stores through an inline's pointer parameter, others at the frame offset**: `int *p` bound to `&local`
  stays a pseudo, and the local an ADDRESSOF slot, while any `*p = v` is left that no cse path from the pointer's
  set reaches; stores on such a path fold to `@(k,r14)`. Alike stores in several arms then crossjump into one
  `mov.l rN,@r12`. cse2 folds what cse1 left if its paths reach further (a test cse1 folded shortens them), and the
  pointer with one use left has its set moved to that use. Find the pass with `-da` and `grep '^(insn N '` per dump;
  `-fno-rerun-cse-after-loop` tells whether cse1 already splits the stores like the original
  (PB_GcfMsgMgr_Call_GetPhonebookCB, not matched).
- **A frame address recomputed in the loop preheader**: `mov r14,r10; add r6,r10` right before a loop for a local's
  address the code before already holds in the same register (and tests through it) is loop.c's hoisted copy that
  cse2 would merge: `-fno-rerun-cse-after-loop` in the file's flags (ndr `CNmeaOut::Read`).
- **`new` without a null test**: an inlined constructor run straight on `operator new`'s result where the original
  tests `r0` first (`tst r0,r0; bt.s` around the field stores) needs `void *operator new(unsigned) throw();`
  declared in the file; under `-fno-exceptions` the default declaration drops the test (ndr `CDrCore`).
- **Post-loop address tied to the wrong operand**: a `base + i * size` recomputed after a loop whose sum the original builds in the product's register (`mov.l =glob,r1; add r1,r2`) where ours adds into the base's is the cse pass rerun after loop.c: `-fno-rerun-cse-after-loop` in the file's flags (bt_connRemove).
- **Shared constant loaded first in a store run**: a `mov #2,rN` the original issues ahead of a run of field stores (and in a register above the one a spill reload takes) where ours loads it mid-run is a local assigned the constant well before the stores (`st = 2;` ahead of an earlier test, `*mode = st; o->f2ad = st;`): SH has no store of an immediate, so cse keeps the pseudo and its earlier birth changes local-alloc's pick (obex_srvSend).
  The same for a shift: `mov rv,r0; shld r1,r0; and #3,r0` with the count hoisted, where ours shifts the dying
  `v` in place and hoists the mask, is `w = v >> 6; __asm__ volatile ("" : : "r" (v)); if ((w & 3) == 1)`; the use
  must sit between the shift and the test (io-media-nvidia `nv_hmsf_bcd.cc`, 21 to 0).
- **Zero taken from the wrong register**: cse stores a later `= 0` from the oldest pseudo it knows is zero on the path, else from a call result a `!= 0` test just proved zero (ours `mov r0,r9` after the test, `mov.l r9,@r1` later). An original that uses a long-lived zero (`mov #0,r11` at the top, reused for `iter = 0`) has a zero variable declared first; one that is otherwise unused survives cse only through a self-use, so it is the sibling functions' `int ok = 0; ... iter = 0; ok = 1; while (...) { sent = 0; ...; ok = ok && sent; }` with the result dropped (flow deletes the rest). The same `ok` explains a fresh `mov #0,r2` where ours reuses a test result: with every callee-saved register taken, `ok` is spilled and reload rematerialises its constant (BssGap_BDMEventCB's inlined event senders).
- **Address-taken pair in declaration order**: an `int` slot zeroed with one `mov.l` that comes before an `unsigned short` and the arrays, where ours puts the `int` after them, is a struct of two `unsigned short` (`= {0}`): alignment 2 makes it BLKmode on SH, so it takes its slot at its declaration, while an address-taken `int` is an ADDRESSOF pseudo placed late. `volatile` gives the slot too but pins the store's order.
- **Constant address in a register of its own**: a string address the original keeps in an extra callee-saved register (one more save in the prologue) where ours reuses a register freed just before is an inline helper's parameter listed before the one whose computation frees that register (`copy(req, s_data, &g->list)`): the inliner initialises parameters in order, so the constant's pseudo is born while `g` is still live (BssGap_CallSendDataCB). The reverse holds too: a frame address (`msg.text`) the original rematerialises per use (`mov #4,r4; add r14,r4`) where ours gives it the register a copied parameter frees goes before that parameter (`dbg(d, number + 5, msg.text, level)`): born while the caller's `level` is live, it gets no register and reload rematerialises it (Mds_Dial).
- **Fresh zero after a call**: a `mov #0,rN` for a store after a call where ours stores from a register the block already set to 0 means the store comes first in the source: `destroy(*l); *l = 0; e = 0; ok = 0;` (sched2 still moves the later zeroes above the call) (BssGap_CallSendDataCB).
- **Copy before an add into the join register**: `mov r1,r0; add #3,r0` where ours loads straight into `r0` (or `extu.w` with a cast) is a loaded value regmove did not tie to the sum: `len = o->f29c; __asm__ volatile ("" : : "r" (len)); v = len + 3;` (obex_srvSend).
- **Flag built with `subc`**: `cmp/ge; subc rX,rX; add #1` is `if (a >= b) more = 0; else more = 1;` (ifcvt's store-flag constants); `x = a < b`, `1 - (a >= b)` and `!` give `movt; xor #1` or `negc`. With `more = 1` set earlier and only `if (a >= b) more = 0;`, ce1 gives `subc; not; and #1` (fbus_handleBtRx, SAP_callback). A local whose address is taken (passed as `const int &`) is not converted: assign a register local with the `if`/`else` and copy it (`int value = muted;`, MMI3GApplication 0x87f1604); the copy's store also ends cse of the tested load, so later tests reload it.
- **`movt; xor #1` against `negc`**: a count bumped by `movt; xor #1` where ours has `tst; negc` with a `-1` register is a C++ `bool` negated: `bool zero = x == 0; n += !zero;` (`n += x != 0`, `!!x` and `?:` give `negc`; `nv_h264_intra4x4_mode_mbaff.cc`). A `bool` computed before an unrelated statement and tested after it (`bool frame = is_frame(m); int top = (mb & 1) ^ 1; if (frame)`) keeps the original's `movt; tst` (`nv_h264_decode_c_dbk.cc`). `tst; movt; tst; movt` for `x != 0` is `bool z = !x; y = z == 0;` (`nv_h264_bsp_sps.cc`).
- **Constant reused by cse**: a mask the original loads fresh (`mov #-2`) where ours reuses a register holding the same value assigned earlier (`na = -2` then `& ~1`) moves away when the assignment sits in the `else` of the branch it was set before (`nv_h264_intra4x4_mode_mbaff.cc`).
- **Table index read from an unrelated zero** (GCC 2.95: `mov.l @(4,r14),r0; mov.l @(r0,r1),r4`, the first read of
  a rotated loop indexed through another local's spill slot that also holds 0): the table is an `extern` array
  symbol, not a cast constant address. cse folds `((T *)0x...)[0]` to `@rN`, but keeps the symbol address plus a
  register and swaps in the oldest pseudo known to hold 0. Its loop was `while ((p = tab[i++]) != 0)`
  (io-media-nvidia `aoi_load.c`).
- **`default:` on a case label**: a switch whose out-of-range values jump straight to case 0's block (no separate default block) is `default:` written on that case (`default: case 0: return 4;`, `nv_h264_ctx_mode16.cc`).
- **Null test after a store, then the copy**: `tst r0,r0; mov.l r0,@slot; bt out; mov r0,rS` (the new pointer copied into the variable after the test) is a temporary: `n = new T; slot = n; if (!n) return; s = n;`. `s = slot = new T; if (!s)` copies before the test. A lookup whose allocation block falls through instead of sitting out of line is `if (__builtin_expect(!s, 1))` (`nv_h264_bsp_sps.cc`).
- **Store kept before a load**: when the original keeps a store above a later load that ours schedules past it, the two may alias in the original: struct pointers of different types let sched2 swap them, `int *` for both keeps them in order (`nv_h264_mv_field.cc`, which also needed `-fno-cse-skip-blocks` to keep a re-test that jump threading folded).
- **Scan loop with its test at the top and a `bra` back**: a loop that tests `p + 4 > end` at the top, calls, tests the
  result and jumps back unrotated is the call inside the condition: `while (cur + 4 <= end && NV_FAILED(r = Find()))
  cur++;`. A `for (;;)` with `if (...) break;` also stays unrotated but loses the copy of `cur` that gcse reuses
  after the loop (`nv_ps_stream_sync.cc`). The same function's `mov r11,r0` placed after the last `bt` (where ours
  hoists it above) and shared by an out-of-line `return r` is one `out: return r;` reached by `goto out`.
- **Bitwise loop test on an error flag**: a rotated loop whose bottom test is `mov rE,r0; xor #1,r0; cmp/hi; movt; and; tst` is `(err != 1) & (count > i)` (or `!err & ...`); `(err ^ 1) & (count > i)` on an `int err` that is only set to 0 or 1 splits into two branches with a `cmp/pl rE` (VCardDyn_Init's PropertyFilter loop).
- **`flag & (x != 0)` as data**: `tst x; mov #-1,r1; negc r1,r1; and r1,rFlag; tst rFlag,rFlag; bt` with `rFlag` a
  0/1 local is `if (flag == 1 && x != 0)` (comparison operands both simple, so fold makes it a TRUTH_AND computed as
  data). `flag & (x != 0)` becomes `x != 0 ? flag & 1 : 0` in fold (a branch on `x`, then `and #1`), the operands
  the other way round branch, and a third `&&` operand joins the store-flag too, so put a further test in a nested
  `if` (DataAccess_GetPhonebookInfo, 86 to 2).
  When an `else` hangs off such an `&&` (`if (n < 100 && b) {...} else if (a) {...}`), nesting alone loses the
  `else`: nest the tests, end the inner block with a `goto` past the `else` part and make that part a plain `if`
  (ndr `CWheelSensor::CheckAxes`, 192 to 143).
- **`tst rA,rB` on two store-flags in C++**: `negc` into two registers and `tst rA,rB; bt` with no `and`/`extu.b` is
  `if (((a != 0) & (b != 0)) != 0)`; without the outer `!= 0` the C++ `bool` `&` adds `and` and `extu.b` (ndr
  `CWheelSensor::Jitter`).
- **`add #-4` after a delay slot that adds to a base**: `bf.s L; add #26,r1` with the fall-through fixing r1 by
  `add #-4` is reorg stealing the target's `add` into the slot of a `c ? &a[2] : &a[0]` pointer select. When the
  original rebuilds each arm from the base (`mov rB,r1; add #22,r1` on the fall-through), the source computed the
  value in each arm, `if (c) d = a[2] - a[3]; else d = a[0] - a[1];`, and crossjumping did not merge them (ndr
  `CWheelSensor::Process`, 83 to 0).
- **Two compares of the same field with the second jumping straight to a far block**: `cmp/eq #5; bt.s L` at the
  entry, then a call, then `cmp/eq #5; bt L` and a reload of the field for the next `if` chain is `if (m->t != 5)
  f(m); if (m->t == 5) {...}`: jump threading sends the first test to the block. A `goto` into the chain after the
  call gives the same entry but no reload and another block order (ndr `CSenGps::Handle`).
- **A varargs forwarder that copies its `va_list` twice**: `va_start` fills the list, which is copied field by
  field into a second 20-byte block and from there to the outgoing stack: the list went through an inline helper's
  by-value `va_list` parameter. Passing the target object as another helper parameter (`h(senPhalanx, fmt, ap)`)
  loads it at the entry as the original does (ndr `CSenGps::Log`, 65 to 23).
- **A varargs frame 4 bytes larger, `__va_next_o` set to its top word**: the word is an address-taken scalar local
  (an out-parameter whose value goes unused) handed to a call. Its slot is assigned when its address is first
  expanded, after the register save area, and CSE shares the address with `__va_next_o` (srv-hddmgr trace).
- **Greg ties by pseudo number**: global's priority is `floor_log2(refs) * refs / live_length`, and equal
  priorities go to the lower pseudo (allocno order). A local with 3 refs sorts against 2-ref parameter copies at a
  live length 1.5 times theirs; moving its last use earlier by one statement shortens it by one insn
  (DataAccess_GetPhonebookInfo's `v` at 3/88 against `args.a` at 2/58).
- **Set a local last in its block to shorten it**: a local overwritten in an `if` body is dead from the branch to
  its set, so `score++; found = 1; v = p->value;` is two insns shorter than `v = p->value; score++; found = 1;`, and
  sched2 still issues the load first. When only the live length is off (pri.py shows the local one or two insns too
  long against its neighbour), permute the statements of the blocks that set it, not only the ones that read it
  (DataAccess_GetPhonebookInfo 2 to 0: `v` 90 to 86 against `args.a` 2/58).
- **Raw flag in a non-short-circuit test**: `tst; negc` on one operand and an `and` with the other operand unnormalised is `x != 0 && flag == 1`, a flag only ever set to 0 or 1; `&& flag` and `& flag` normalise it or branch (fbus_handleBtRx).
- **Error block placed last**: a failure branch that loads its message in its own block next to the crossjumped error call, where ours hoists the load above the compare (ce3) and puts the shared call elsewhere, is the last `else` of the chain: `else if (n < max) { ... } else error(m, full);` instead of testing `n >= max` first (fbus_handleBtRx).
- **Wrong path shares a `flag = 1` tail**: when the original's `mov #1,r0; mov.l r0,@(4,r14)` is entered by a
  different `flag = 1` arm than ours (one falls into it, one jumps there with `mov #1,r0` in the delay slot), swap the
  outer `if`/`else` so the short arm comes first: `if (*q != sep) quoted = 1; else { ... }` (GPhoneParse_QuotedText).
- **Scan loop entered at its increment**: `q++; *q` test blocks with the last test placed above the loop head, the
  entry jumping to the `add #1`, are `for (q++; *q != sep && *q != 0 && (...); q++) ;`; `do q++; while (...)` and
  `while (*++q ...)` put the last test after the head (GPhoneParse_QuotedText).
- **Two flags from one compare**: `cmp/eq #-1,r0; movt r0; and #1,r0; movt r1; tst r0,r0; bt.s; add #-1,r1` with
  the `else if` testing `r1 & 1` is two variables set before the `if`: `c = h == -1; o = c - 1; if (c & 1) ... else
  if (o & 1)`. One flag tested `== 1` and `== 0` (any type, `~c & 1`, a switch) branches once; `o = h != -1` gives
  `mov #-1; negc` (PB_GcfMsgMgr_Call_DownloadCB).
- **Out-parameter cleared before the helper's copies**: `*out = 0` stored ahead of an inline helper's parameter copies (`mov r12,r6`) and of its loop counter, with the `m == 0` test after them, is a wrapper `{ *out = 0; return find(m, out); }` whose inner helper starts `int i = 0; ... if (m == 0) return 0;` (OPPCLIENT_callConnectCb, AUDIOPP_Init).
- **Zero taken from the wrong register**: a reloaded field tested `== 0` becomes the class head for 0 and its register stores the following zeros; the original stores them from an older known-zero (a helper's `fail`). Reading the field through `*(void *volatile *)&inst->io` keeps the reload out of the class (OPPCLIENT_callConnectCb). The reverse, a zero stored from a local's register (`mov #0,r9` into the pointer local, then `mov.l r9,@(48,r8)`), is the local cleared first: `call = 0; inst->calls[6] = 0;` (callFbusReadAbortCb). Sometimes an inlined trace init
  follows a null test, as in `else if (p == 0) trace; else call`, and stores `x4 = 0` from `p`'s register. If the
  original stores it from the guard byte's register, write the arms the other way round:
  `else if (p != 0) call; else trace` (`cd_readcd.c`, 88 to 58).
- **Zero from a spilled local's reload, without its store first**: stores of 0 the original makes from a fresh
  reload register (`mov #0,r1`, an input reload of a spilled zero local) need that spilled local to be cse's class
  head for 0, i.e. the latest last mention (`REGNO_LAST_UID`) of the zero locals set so far. When the only candidate
  that wins on its own (the returned `result`) would put its own store first, give another spilled zero local
  (`count`) a later last mention with a dead cycle at the function end, `{ int a, b; a = b + count; b = a; }`:
  `b` is uninitialised so neither cse pass folds it, the two insns use each other so `delete_trivially_dead_insns`
  keeps them through cse2, and life1 deletes both before reload. A plain dead copy or `z - count` is gone (or
  folded) before cse2 recomputes the last mentions, and an `"X"` asm use costs an address reload. Initialise the
  zero locals as statements after the declarations to set their RTL order without renumbering pseudos
  (sNetAccess_UpdateThread).
- **Returned variable as the class head**: the returned `ret` always has the latest last mention (the final `r0 =
  ret` copy), so a dead cycle placed before `return` cannot outrank it. Launder the return through a tied asm and
  put the cycle after it: `{ int r; unsigned za, zb; __asm__ ("" : "=r" (r) : "0" (ret)); za = zb + i; zb = za;
  return r; }`. `ret`'s last mention is then the asm and `i`'s the cycle, so the loop-entry compare cse2 rebuilds
  from loop.c's copied exit test reads `i`'s own zero (sDmlMgr_IdentifyDevice). A plain `r = ret` copy is merged
  back into `ret` by cse1, and `"+r" (ret)` keeps `ret` the returned pseudo. The `-da` dumps show which cse pass
  makes the swap: here cse1 already chose `i` with a plain copy, cse2 undid it.
- **Two callee-saved registers swapped between a result and a parameter**: `if (a == 0 || a->f == 0) ret = 1;`
  written as `if (a == 0) ret = 1; else if (a->f == 0) ret = 1;` compiles to the same code (the arms crossjump)
  but gives `ret` one more reference, enough to outrank a parameter in global allocation
  (sDA_Expand_PDIProperty_ParamList: `ret` r8, the parameter r9). A `register ... __asm__` pin a draft used
  for the same swap can also change unrelated reloads: there it kept the list pointer out of r0.
- **Redundant null test kept**: an inline helper's `if (m == 0) return 0;` the original still tests after `m` was dereferenced is `-fno-delete-null-pointer-checks` in the file's flags (AUDIOPP_Init; the other audiopp files match with it too).
  `p ? p->f : 0` ternaries the original still tests after an entry `p == 0` else-if chain need that flag and
  `--param max-cse-path-length=2` besides (cse's followed jump otherwise knows `p != 0`); writing the entry test as one
  `||` instead turns it into `movt`/`or` (ObjectAccessCore_DevGroup_Add).
- **Status setter skipped by one branch**: `mov #4,r9; bra L; <load from L>` where ours puts `mov #4,r9` in the `bra` slot: check where the branches into the block land. If one lands on the `bra` itself, that path keeps the callee's status and only the other sets 4 (`if ((ret = f()) != 1) ; else if (n != m) ret = 4; else ...`); the merged `f() != 1 || n != m` sets 4 on both (ObjectAccessCore_OICmplx_Add).
- **`ret` and a pointer parameter swapped between callee-saved registers**: `if (t == 0 || f(&x) == 1 || g() != 0)
  ret = 3;` sets `ret` once; the same tests as an `else if` chain with `ret = 3;` in every arm give it more sets and
  the higher allocation priority the original has (SAIPDevData_TracePALError). A list head loaded into a temporary,
  tested and copied to the cursor in the delay slot (`mov.l @r4,r1; tst r1,r1; bf.s; mov r1,r8`) is `if (l->head ==
  0) ret = 3; else { e = l->head; ...` with the cursor initialized to 0 before the other zeroed locals, whose stores
  then reuse its register (SAIPDevData_DevDataListFind).
- **A failure arm kept apart from a shared cleanup tail**: its own `free(e); e = 0;` and a `bra` to the store,
  where ours crossjumps it into the tail the other failures share, is the same statements in another order: `free(e);
  e = 0; ret = 3;` against the tail's `ret = 3; free(e); e = 0;` (SAIPDevData_DevDataInitAMX).
- **Which stack parameter gets the free callee-saved register**: of two stack-passed parameters each tested once and
  stored once into a new object, the one whose store comes first in the source has the shorter live range and the
  register; the other is reloaded from its slot at its test and store. When the original keeps the later-stored one
  in the register, its partner's store is last in the source and sched2 hoists that load/store pair to where the
  original has it (SAIPDevCBData_Init: `d->f72 = f72;` written after `d->f48 = f48;`, stored before it). The null
  tests there are an `else if` chain: an `||` chain folds pairs into `movt`/`or`, whose zero result cse then reuses
  for the zero stores.
- **A pointer copy in a delay slot after the null test**: when the original moves the parameter into another
  register in the delay slot of its null-test branch and works from that copy, write the copy as a comma in the
  next test, `else if (c = d, err == 0)`; a copy before the tests or none keeps the parameter's register
  (SAIPDevCBData_PALPacketCapturedCB).
- **A `mov #0` argument in a delay slot is a literal 0**: an argument register loaded with `#0` in the call's delay
  slot, not copied from a zero-holding register, means the source passes the constant there, not a local that is 0.
- **Return constant issued before a parameter copy**: a prologue `mov #1,r0` (an early `return 1`) that sched2 issues
  ahead of the copy of a parameter into a callee-saved register, where ours copies first, is a tie that insn order
  decides: ifcvt puts the if-converted `r0 = 1` right before the jump, after the entry copies. A hard-register local
  set before a copy of the parameter gives the original order: `register int one __asm__("r0") = 1; inst = inst0;
  if (inst0 == 0) return one;` (OPPCLIENT_callback).
- **Store into an inlined helper's parameter loads**: a global store at the top of an inline helper that the original
  issues between the helper's parameter loads, where ours issues those loads first, is a tie on priority that insn
  order decides: the parameter inits all come before the helper body. Put the store into an argument, between the
  inits it goes after: `exec(&g, (g.busy = 1, a), b, ...)` (BssGap_CallLinkPolicySetCB, whose zeroed message struct
  also needed alias set 0 through a one-member union).
- **Union member store blocking a load**: a store through a union member conflicts with loads of every type the
  union contains, so a pointer load the original hoists above an `int` store sits after it in ours when the union
  also holds that pointer type. Write the overlapping member as plain fields and reach the other view through a
  cast pointer (capture start's stats against its notifier, `nv_capture.cc`, 25 to 15).
- **An array modelled inside a header union**: a load through a member of an anonymous union conflicts with every
  store into the containing global, so ours reloads a table's pointer (`mov.l @r4,r4`) after a `short` store
  through it where the original reuses it. A file-local non-union view of the same symbol with the real nesting
  (`mux[m].dlc[j]` for btstack.h's union `dlc[m][j]`) fixes it, and GCC still folds `m * 0x760 + j * 16` into
  `(m * 118 + j) << 4` (bt_muxRxCmd).
- **Stores swapped by sched2**: a store to a `void *` field of a local event struct and one through an `unsigned
  char *` field of a packet have different alias sets, so the scheduler may swap them; giving the event field the
  same pointer type keeps the source order (bt_coreRun's `ev.p`).
- **One field in alias set 0**: when a stack struct's stores sit in the wrong order against neighbouring loads, a
  union around the whole struct can order all its stores too strictly. Wrapping only the one field
  (`union { void *p; } buf;`) puts just that store in alias set 0 (BssSppcrd_WT_CB_Reject, which also took a `zero`
  pinned to r10 that the io_write failure arm sets as a literal 0).
- **Function address in the wrong register**: under `-Os` every ref weighs the same, so global.c's priority is
  `floor_log2(refs) * refs / live_length`, readable from the `.lreg` dump ("used N times across M insns") and the
  `.greg` "regs to allocate" order. A callee address cse shares between two calls (3 refs) that the original allocates
  ahead of longer-lived locals needs more refs over a longer range: load it into a function-pointer local and add
  `__asm__ volatile ("" : : "r" (fp))` uses at the ends of the paths after the calls, not at their join (an asm at the
  join blocks dbr's delay-slot fill). An asm use naming the function directly gets a new pseudo (BssHspgw_Callback).
- **Inline result in its own register**: a spilled helper flag (`fail` set through its stack slot) whose test reloads
  it into a free callee-saved register that later zero stores reuse (`mov.l @(32,r14),r11; tst r11,r11`, then
  `mov.l r11,@r9`) is a caller local holding the result, initialised at the top: `int err = 0; ... else if ((err =
  helper(...), err) != 0)`. cse makes a register the class head when its first use lies before the cse block, so the
  test and the known-zero stores use `err` instead of `fail`; its short live range gets a register and leaves `fail`
  the lowest priority. `(err = helper()) != 0` tests the inliner's return variable instead (SAP_callback). It also
  reorders the global ranks of unrelated pseudos: try it before tuning a callee address's priority (fbus_handleBtRx).
- **Field load kept behind spill stores**: a field load the original issues after the stores of spilled locals
  (`mov.l r1,@(20,r14)` before `mov.l @(4,r9),r0`) where ours hoists it is a union member: alias set 0 conflicts with
  the spill slots' sets (`union { int arg; const void *data; } u;` in the event struct, SAP_callback).
- **Loop base taking the parameter's register**: a loop base `self + 104` that ours allocates to `r4` (global copies
  `self`'s r4 preference once `self` dies at the add) where the original computes it into another register from
  `self`'s callee-saved copy needs `self` kept live into the loop body: `__asm__ volatile ("" : : "r" (self));` after
  `t = &self->tgt[i]`. The store after the loop that sched2 then sank below later loads went back ahead of them
  through a one-member union (`union { unsigned int last; } u;`: alias set 0 makes the loads depend on it)
  (sml_HandleEvent).
- **Load issued between stores of the same width**: a field load sched2 lifts above some `int` stores to another
  struct (`mov.l @(8,r9),r0` between `state` stores) has a type with another alias set: `long type;` against `int`
  fields (DataAccess_Call_CloseCB). The same holds for a source field copied into an address-taken local struct:
  `long x0` in the source struct let its load pass the local's `int` stores (`nv_video_cfg_set.cc`
  `nv_set_display_mode`, after `may_alias`, union and pin tries on the destination had stalled).
- **Inline helper's spilled parameters**: reload gives spill slots in pseudo order, so the helper's parameter order
  decides which slot comes first (`helper(msg, handle)`). A parameter spilled only after the helper's null test is a
  `void *handle` copied into the typed local after it (`if (handle == 0) return 1; c = handle;`). A `= 0` the
  original stores from a fresh callee-saved register, where ours uses a call result proven zero, comes from that
  local initialised to 0 (`struct T *c = 0;`) (sRemoteCtrl_ResponseCallback).
- **Own zero for one store**: the original clears many zero-initialised locals from one `mov #0,r1` and then stores
  a field from a fresh `mov #0,r2`, where ours uses the init register for both. A hard-register local gives the
  store its own zero: `register unsigned int z __asm__("r2") = 0; p->f = z;`. It also fixed the pool layout
  (RcssMsgReceive_CallList, in out/wip).

- **Loop entry tested with `tst` on the bound**: a strength-reduced `for (i = 0; i < n; i++)` whose entry test is
  `tst rN,rN` on `n` (the accumulator's `mov #0` in the delay slot), where ours compares `n` with `cmp/hs` against the
  accumulator's zero register, is cse picking the class head for 0: the accumulator wins when it lives longer than
  `i`. Reusing `i` for a later loop and giving a second, later use of the result its own variable (`v =
  helper(...)`) keeps `i` the head; once loop.c removes `i` from the body, combine folds `i = 0` into `(gtu n 0)`.
  Two copies of the same loop that differ only here are different sources: the one with `tst` written inline, the
  other an inline helper (audiopp_cvc_callback).
- **Preheader order of a loop's pointer and counter**: `add #-8,rS` before `mov rN,rC` (or the pointer advanced in
  place) where ours interleaves them differently is the loop reading through the parameter (`ev->data[...]`) rather
  than a local copy (`data = ev->data`): loop.c's hoisted invariant changes the preheader insns (audiopp_cvc_callback).
- **Indexed loads from hoisted bases**: a copy loop loading `@(r0,r5)`, `@(r0,r6)`, `@(r0,r7)` with `r6 = p + 1`,
  `r7 = p + 2` set before it and `r0 += 3` is separate base pointers indexed by one counter: `p0 = p, p1 = p + 1, p2
  = p + 2; ... d[k + 1] = p1[k]; k += 3;`. `p[k + 1]` becomes a strength-reduced pointer with post-increments
  (nv_spu_render_pal.cc).
- **Value computed before the store address**: a byte store whose value (`shld`/`neg`) is computed before the
  `offsets[i]` address where ours computes the address first is a temporary: `b = v >> s; p[o[i]] = b;`. `<< 3`
  instead of `* 8` keeps `(n - i - 1)` as `sub; add #-1; shld` (fold distributes `* 8` into `-8`).

- **Global allocation order**: under `-Os` global.c ranks pseudos by `floor_log2(refs) * refs / live_length`
  (block frequencies are flat), and update_equiv_regs doubles the live length of a pseudo whose first set is a
  constant (cse'd function addresses, `int x = 0;` locals, even when set again later). The `.greg` dump lists the
  order after `regs to allocate:`, the `.lreg` dump each pseudo's refs and length; computing the ranks shows which
  source change can swap two callee-saved registers before sweeping (fbus_handleBtRx). Asm uses kept from an
  earlier greedy search add refs and live length too: dropping two of them in supervise (mmelauncher) put `mlog`,
  `fd` and `timeout` in the original's r11/r12/r13 at once, where every new block had been compensating.
  The ref count is the source's, so a flag set in two arms outranks one set once after their join: `mov #1,rN` in
  the delay slot of both arms' `bra` to a loop test is one `done = 1;` after the `if`/`else`, which dbr copies into
  each slot (MMI3GApplication `Ctemicscpapi::removeListener`, 53 to 0). An address pseudo's live length starts
  where it is set: `short &value = info.value;` taken before an earlier store (`info.connection = id; value = v;`)
  lengthens it, keeps the stores in order and ranks it below another pseudo (`CPSoundSettingsHandler`
  `responseLowerInfo`, 9 to 0).
- **Expect on an inline's lazy-init guard sinks its pointer**: under `-O2` a pseudo's rank weighs its refs by block
  frequency, so a `__builtin_expect(guard == 0, 0)` on an inlined init block (refs of the gcse'd object address in
  cold blocks) ranks that address last and permutes every callee-saved register after it. The plain `if` gave the
  original's order at once (io-media-nvidia `nv_ipc_zoom.cc`, 29 lines to 0); an expect on an error test inside a loop
  did the same to `mp4_track_dec_config.cc`, 31 to 0). Try dropping every `__builtin_expect` before parking a
  global-allocation order or a store order (`nv_ps_stream_seq_header.cc`: an expect on a by-reference read inline's
  bounds test, 46 to 11; a `long` result code, off the `unsigned` fields' alias set, then let sched2 sink its store).
  Two loop-carried values swapped between two scratch registers (`*pos`/`*len` copies) are the same rank question:
  dropping the expect on the header test and adding `__builtin_expect(*pos + 6 < *len, 1)` on the loop condition
  matched `pes_parse_sub` (`nv_pes_parse.cc`, 21 to 0) after operand orders, local copies and pins had stalled.
- **Constant-initialised local losing its register to a short pseudo**: a long-lived `char *cmd = 0;` whose
  callee-saved register the original keeps while a short-lived flag (`line == 0` across one call) takes the next
  one: update_equiv_regs doubles `cmd`'s live length for the constant first set, and no ref count makes up for it.
  `__asm__ ("" : "+r" (cmd));` right after the init (before the `switch`) hides the constant and gives the original
  order without emitting code (GPhoneCall_Start).
- **A statement repeated in both arms adds the ref a rank needs**: `if (c) { ...; p = buf + len; } else p = buf +
  len;` keeps both assignments until crossjump merges them after allocation, so `len` gets the extra ref that puts
  it in a register over a spilled parameter (MergePlugin_SplitWords, 8 lines to 4). It is the natural source of a
  ref that an `__asm__ ("" : : "r" (p))` use stood in for: bt_chCreditSend's trailing `flags |= 0x40` in both arms
  of the `f7a <= 0` test gave `pm` its rank, and the draft matched once the asm was dropped. A sweep that copies the
  statement after each join into both arms is cheap (out/wip/unpark-pss-a39/bothsw.py). A pointer reused in two loops
  that outranks its partner there lost to it after `__asm__ volatile ("" : : "r" (q));` (uninitialised on the first
  pass) at the top of the outer loop body: the use stretches `q`'s live length back to the loop head.
- **Priority tie between two address pseudos**: when two cse'd frame addresses (`&type` 6 refs over 54 insns,
  `&id` 7 over 64) take each other's callee-saved register and the ranks differ in the third digit, an empty
  `__asm__ volatile ("");` inside only the winner's range (after its first set, before the other's) adds one insn
  to its live length and flips the order without emitting code (MotHfp15_UrcClcc, Hfp10Clcc_UrcClcc).
  Larger gaps take a run of them: GCC 3.3's `allocno_compare` ranks `floor_log2(refs) * REG_FREQ / live_length`,
  and live length counts insns unweighted, so empty asms in a cold arm where the winner is live and the loser
  dead (after the loser's last use on that path) lower only the winner. Sweep the count: `this` over a hoisted
  `-31` flipped at 9-11 asms and flipped back past ~19 (`nv_asf_parser_object.cc`, 13 before a vtable call).
  GCC 3.4.4 (PSSBSSProcess) ranks the same way: 9 asms at the top of an `else` arm where `src` and `dst` are live
  and the 64-bit product is not put `src` between them (DA_vcExport_Encode_strcatFold). A scripted sweep of k asms
  after every statement (k in 1..16) is a cheap first pass over a parked draft whose diff is register choice:
  three at the top of a loop body swapped PB_GcfMsgMgr_FinishBgDlCB's `ctx` and array base into place.
  The `.lreg` dump's "used N times across M insns" gives refs and length; with `__builtin_expect` the cold-block
  refs weigh little, so a parameter used mostly in trace prints ranks below two locals with fewer refs. In
  `nv_vqueue_reconfigure.cc` 8-15 asms after the last trace print (where `w`/`h` live on and `name` is dead) gave
  `name`, `w`, `h` the original's r12/r13/r14.
  The same works under 2.95 `-O2`: a large frame offset (`&diter` at 0x8c0) the original keeps in a callee-saved
  register and adds the frame pointer to at each call, while ours rematerialises it and keeps a parameter instead,
  took two asms at the head of the outer loop body, before the offset's first use (`mm_format_negotiate.c`; one or
  three are 145 lines off). A `dp = &diter` local that holds the whole address is the wrong lead there.
- **Two float pseudos tied on rank**: two floats loaded together and stored together (`rate`, `aspect` in
  fr12/fr13 swapped) differ by a couple of insns of length; reordering the stores flips them but also the store
  order. `__asm__ ("" : "+f" (rate));` before the stores adds a ref (and a set) to the one that must rank first
  without moving any code (`nv_vqueue_reconfigure.cc`).
- **Renamed constants swapped across a call (regrename)**: constants set after a call that come out in r8/r10, one
  hoisted before the `jsr` by sched2, get their registers from `-frename-registers`, which renames chains in
  reverse closing order (the chain whose last use is latest picks first and takes the least recently used
  register). The original's register for the earlier store's constant means that store came last in the RTL:
  put it last in the source and give it a type of its own alias set (`long *st` among `int` fields) so sched2
  still issues it first (`nv_asf_parser_object.cc`: `x1b8 = 0; x120 = 1; *st = 3;`).
  Base-pointer locals initialised ahead of such a run (`sync = &g->sync`) open their chains before the first
  store, so a register the original reuses for the base (the hoisted constant's r8 after its store) stays busy;
  written in place at each store, the base starts after it (`nv_gr_init.cc`). A constant that must already be in
  a call-saved register before the call can't come from a `void *ld = f;` local before it: one set and one use
  make it `REG_EQUIV`, and `update_equiv_regs` moves the set back next to its use.
- **A global's address in a call-saved register across the call whose result it stores** (GCC 2.95, showtimes:
  `&progname` in r8 from the top, `mov.l r10,@r8` after `basename`): `g = f(x)` expands the call before the
  left-hand side, so the address loads after it into a scratch register and sched2 hoists the next constant into
  r8 instead. `char **name = &g; ... *name = f(x);` (or `g = ({ f(x); })`) takes the address first.
- **A second callee-saved copy of one address used on one path only** (GCC 3.4, rdhex: `mov r12,r13` beside the
  first `opts.verbose` test, `@r13` only after the devctl): cse1's path following (`skip_blocks`) reached that test
  with the first pseudo, and gcse's reaching copy kept the rest. The source was a library inline (`ret = devctl(fd,
  ..., &tmp, ...); if (ret == EOK) *value = tmp; return ret;`): its conditional store plus the caller's test of the
  result give the single-use labels the path needs, and its `fd` parameter loads before `tmp = 0`. Hold the result
  in a variable of its own (`int err = SysRegsRead(...)`): assigned to the `ret` another path also sets, the second
  test of the same value is not threaded away and stays as a redundant `bf/s`.
- **A store run whose base and constant registers swap (regrename) while sched2 sets the order**: same-alias-set
  stores through two bases keep their RTL order, so the order that gives regrename the original's picks (the
  constant's store after the last store through the other base, so the constant's chain renames first and takes
  r0) issues wrongly unless that store has an alias set of its own. `*(volatile long *)&x100 = 1` placed after
  `xf8 = 0` is issued before it, `volatile` casts on the later fields order them against each other and the float
  store. A cast-`volatile` store is not the same as a `volatile` field: the field form keeps a MEM_EXPR and
  schedules differently (15 against 0). Sweep store order jointly with per-store type (plain, `volatile`, `long`,
  `volatile long`): 12 orders x 1024 types found it after volatile-only sweeps over all 720 orders did not
  (io-media-nvidia `nv_mpa_src_start.cc`, 2 to 0).
- **GCC 2.95.3 SH4 `OPTIMIZE_MODE_SWITCHING` block shift (all later pseudos promoted to global-alloc)**: on SH4,
  `toplev.c` runs `find_basic_blocks` + `life_analysis` both before and after `combine_instructions`, and
  `flow.c:allocate_reg_life_data()` does not reset `REG_BASIC_BLOCK(i)`. When `combine` folds away a dead branch
  (e.g. a zero-extended `unsigned short` tested `< 0` via `nonzero_bits`: `{ int _t = rc; if (_t < 0) count = 0; }`,
  which folds cleanly with no `(use)` insns and no extra callee-saved register), one basic block disappears and every
  later block number shifts by `-1`. On the second `life_analysis` pass, every pseudo after that point sees
  `REG_BASIC_BLOCK(r) != blocknum` and is promoted to `REG_BLOCK_GLOBAL` (`-1`), routing it to `global_alloc` instead
  of `local_alloc`. Simultaneously, `update_equiv_regs` moves single-use `REG_EQUIV` constants outside loops next to
  their uses (`mov.w 0x2000,r5` loaded after the function pointer) and resets their `REG_BASIC_BLOCK` back to local,
  while `global.c:set_preference` and the `REG_DEAD` preference-merge loop put short-lived address pseudos directly in
  the load's destination register (`mov r1,r4; add #124,r4; mov.l @(48,r4),r4` and `mov r14,r4; add #84,r4; mov.l
  @r4,r4` instead of tied `r1`) (iofs-pfs `MtpDevice_Connect`, `MtpDevice_Disconnect`, `pfs_get_object_info`).
- **Parameter priority tie**: two parameters tied on refs and length (`heap`, `h`) flip when the later one's last use
  moves into a temporary computed ahead of the other's last store: `sz = s->pitch * h; s->mem.id = heap; alloc(...,
  sz, ...)` (nvma_obj6_create.cc).
- **Field-offset constants shared across repeated blocks**: in a run of per-object init blocks (`d = &devN;
  d->name = ...; d->flags = ...;`) cse loads each large offset (0x1bc, 0x13c) once, and its live length runs from
  its first use in the first block to its last use in the last block, so the statement order of those two blocks
  decides which offset gets which register. Sweep the blocks jointly with one order shared by all the middle
  blocks: per-block sweeps that fix one end move the other. The pointer `d` is added to in place at its last use,
  so which field comes last in a block picks the register that keeps `d` (btio_devInit).
- **Callee-saved register blocked for one pseudo only**: when two pseudos with ranges that start apart take each other's
  callee-saved register and no rank change flips them, a hard-register dummy live only where the earlier one starts
  (`register int x __asm__("r10"); __asm__ ("" : "=r" (x)); __asm__ ("" : : "r" (x));` at the head of the block,
  before the later pseudo's first set) makes r10 conflict with the first and leaves it to the second (supervise).
  The same dummy steers `-frename-registers`, which renames into the least recently ticked free register: set it
  after the last call the original's r10 is free across and use it at the head of the cold block, and r10 is live
  through the inlined assert block between, so its `fprintf` chain stays in r0, r10 keeps a low tick for a later
  block's `atexit` address, and the live dummy also moves a parameter into r11 (`dvd_open.cc`).
  A cascade that starts in a block where no dummy in the competing registers helps can still yield to an r0 dummy
  spanning the earlier blocks: sweep the dummy over every register and statement pair (`nv_asf_src_put.cc`, where
  r1-r7 did nothing and r0 from the first release to the `nv_queue_get` call matched all 352 halfwords).
  A pseudo that crosses no call but sits in r8 where ours takes a free scratch register (global's order is r1, r2,
  r3, r7, r6, r5, r4, r0, r8) takes a dummy in that scratch register. Three rules for its use: not after a call
  (the call clobbers it, flow deletes the `=r` def and nothing changes); not a volatile asm in the middle of the
  code (cse flushes its memory table there and sched2 can't cross it, so fields are reloaded); and not live in a
  later arm whose renamed chains the original puts in that register. An asm that ties it to a real value right
  after that value is computed, `__asm__ ("" : "+r" (e) : "r" (z));`, emits nothing and ends `z` there
  (`nv_ps_parser_set_time.cc`: the `this + 0x9bc` base from r5 to r8).
  The r0 form, `int zz; __asm__ ("" : "=z" (zz));` before a statement and `__asm__ ("" : "+r" (x) : "z" (zz));`
  after it, takes r0 out of regrename's pool for every chain inside (a constant that takes r0 by tick then goes to
  the next-oldest register) and leaves global alone, since no call-crossing pseudo can sit in r0. The tie adds an
  issue slot between `x`'s set and its next use, so sched2 may slip an independent insn in there
  (`nv_vp1_dxva2_open.cc`, 6 to 2: the `& 127` constant moved from r0 to r5 and the next block's picks followed).
  A call-saved dummy (r8-r14) over a short range makes global move every pseudo live there (cbuffers 67-83).
  In sched2 an asm (even an empty one) issues only as the first insn of a cycle, and an insn fed by it ranks below
  an independent ready insn of equal priority (cost-0 dependence, class 1 against 3 in `rank_for_schedule`), so a
  tie between two dependent insns lets an unrelated insn in between: the tie needs a spot where nothing else is
  ready (`nv_vp1_dxva2_open.cc` stays at 2 for this).
  An insn that becomes ready inside a cycle joins the ready list at its low end without a resort, so it loses to
  anything already ready that cycle. An extra `"r"` input loaded in the previous cycle delays an asm by one cycle
  (`: "r" (gl_media_b)` in `nv_vplay_span.cc` moves `add r15,r9` ahead of the store), but the store it feeds then
  waits a cycle and any free literal load takes the second slot first.
  A `register` local declared inside an inline function becomes a pseudo after inlining (`-dn` shows it as
  `rN [pseudo]`), so its dummy chain is renamed like any other: a dummy whose last use comes after another chain's
  end is renamed first and frees its register for that chain (qwords' r8 dummy over a call just moves to r9).
  Only an asm operand that was a hard register at expand time is never renamed.
- **Virtual call's vtable chain in the wrong register**: write the call through the vptr with a `register` local,
  `({ register void **vt_ __asm__ ("r5") = *(void ***)o; ((fn_t)vt_[slot])(o, a); })` (same code as `o->f(a)`). The
  pin sets the chain's pre-rename register, and regrename never keeps a chain in its own register, so the pin
  register drops out of that chain's choices and its rename lands elsewhere; sweep it per call site
  (`nv_vp1_dxva2_open.cc`: r2 on one `top_poc`, 9 to 8; r5 on `bottom_poc`, 8 to 6).
- **Loop pointer in r8 in a call-free loop**: an iterator the original keeps in r8 in a loop with no call, where
  ours takes a free scratch register and the loop constants shift along r1-r7, is one variable shared with a later
  loop past a call: declare it once and reuse it (`ustr::const_iterator it; for (it = u.begin(); ...)` twice), so
  its pseudo crosses the call and global gives it the first callee-saved register (`ustr_to_utf8.cc`).
- **Out-parameter zero stored ahead of field stores**: the `got = 0` store of an address-taken stack local that the
  original issues before some field stores ahead of the call, where ours issues it after them, has an output
  dependence on fields of its own alias set (`int`/`unsigned`; the slot has no MEM_EXPR). Fields of another type
  (`long first, last;`) drop the dependence. Read it off the `REG_DEP_OUTPUT` links of the store in the `.sched2`
  dump. A value pair whose registers swap around a cross-jumped load (`t`/`s` set in both arms) takes one
  hard-register local (`register unsigned t __asm__("r3");`) (`nv_asf_parser_payload.cc`).
- **Callee-saved register saved but never used**: an original that pushes and pops r13 with no other use of it
  (likely a reload spill register from an earlier pass) takes a dummy live through the whole body: `register int
  keep __asm__("r13");`, set by `__asm__ volatile ("" : "=r" (keep));` after the declarations and used by `__asm__
  ("" : : "r" (keep));` before the closing brace. A bare `"r13"` clobber also adds the save but shifts the
  allocation (2.95 `-O1`, `mm_text_swap.c`). Leave the `"=r"` def out when the head must schedule freely: an
  uninitialised `keep` with only the closing use is live from entry and still pushes the later pseudos up one
  register (GCC 3.3, `nv_sei_mcts.cc`: r12 saved unused, `un` r13 and `ue` r14; with the head def, 2).
  The separate `"=r"` and use asms are a scheduling barrier (the use has no output, so it is volatile) and dbr's
  slot search stops at them. Without a barrier: an uninitialised hard-register local as an input of an asm that
  already has a live output, `register int x __asm__("r9"); __asm__ ("" : "+r" (z) : "r" (x));`. `x` is live from
  the function entry to the asm and blocks r9 for every pseudo live there (SieHfp_AbortReq: `d` r9 to r8, the job
  pointer r8 to r9, with the hidden zero `z` as the output).
  For a span inside the body, a non-volatile pair: `__asm__ ("" : "=r" (r3)); __asm__ ("" : "+r" (p) : "r" (r3));`
  right after `p`'s set blocks r3 for `p` only, leaving it to a product that dies just before (bt_coreRxTask: `p`
  r3 to r7). An uninitialised dummy there would also block r3 for the product. Sweep the def and use lines.
  The pair works under GCC 2.95 too: a cyclic dev/base/n permutation in pstore_save_state went away with an r9
  pair on `n` after the first size check. Its `goto err` block comes last in the code but its string first in
  `.rodata`, where GCC 2.95 emits literals in first-use order: that string is an `extern ... __asm__("s_<address>")`
  left in the asm data and the object's `.rodata=` starts at the other string.
  A greedy search (one dummy per round, every statement, variable and candidate register) roughly halves a
  register-permutation draft in two or three rounds and then stops improving. At that plateau the shape is wrong, not
  the allocation, and more dummies only bury it. Before sweeping, rule out the causes that look like a swap: an
  operand type (signedness picks the division helper and its clobbers) and a missing struct (field stores that alias
  analysis cannot separate).
- **Float in a general register, an FP register saved but unused**: a `float` parameter copied to a callee-saved
  general register (`flds fr4,fpul; sts fpul,r11`) while the prologue saves `fr15` that the body never touches is
  reload kicking the float out of `fr15` and global alloc retrying it in a general register. A dummy holding
  `fr15` over the whole function (`register float z __asm__("fr15"); __asm__ ("" : "=f" (z));` first, `__asm__ (""
  : : "f" (z));` last) leaves the other FP pseudos `fr12`-`fr14` and the lowest-ranked one a general register
  (HWGDrawable_drawSelf, with a run of 16 empty asms after the colour to swap `opacity` and the renderer).
- **Constant kept unfolded in shifts**: `mov #-1,r8; ...; mov r8,r4; shlr16 r4; shlr8 r4` is a variable whose
  constant cse never saw: `color = -1; __asm__ ("" : "+r" (color));`. A second such asm raises its ref count when
  it loses its callee-saved register by a little (HWGDrawable_drawSelf).
- **Colour constant split into an `or`**: `mov.l =0xff108000,r6; mov.w =0x80,r2; or r2,r6` for `0xff108080` is a
  colour packed by an inlined helper, `nv_ayuv(0xff, 0x10, 0x80, 0x80)` returning `a << 24 | y << 16 | u << 8 |
  v`: the C++ tree inliner turns the arguments into initialised locals, and cse folds all but the last `or`. A
  local `unsigned v = 0x80` gives the `or` but not the registers (io-media-nvidia `nv_port_alloc.cc`).
- **Fresh address loads where gcse shares one pseudo**: classic gcse (`-Os`) replaces `&global` by the one reaching
  computation, so every later `cfg[K]` reads one long-lived pseudo that ends up spilled or in a callee-saved
  register. A block where the original loads the address fresh (into its own callee-saved register, or into the
  local registers r1/r2 with the shift count in r0) is a laundered copy: `__asm__ ("" : "=r" (pc) : "0" (&cfg));`.
  Launder all the addresses one statement needs in one asm (`"=r" (pk), "=r" (pcf) : "0" (&K), "1" (&cfg)`):
  separate asms are barriers that fix the load order (supervise).
- **Asm at the head of a branch's fall-through**: dbr's `stop_search_p` stops at any asm insn, so an asm use at the
  start of a conditional's then-arm keeps dbr from stealing the arm's first free insn into the `bt.s` slot. Put the
  use before the branch instead, after the last call of the condition:
  `({ int r = f (); __asm__ ("" : : "r" (n)); r; })` (supervise).
- **Allocated buffer spilled, parameter kept**: a `calloc` result the original spills while a less-used parameter
  keeps a callee-saved register is a pointer initialised to 0 (`T *list = 0;` declared in the block that allocates
  it): the constant first set doubles its live length and drops its priority, and flow2 deletes the dead zero store
  when it shares a block with the allocation's store. The same zeroes feed the counts stored next: a zero kept in a
  callee-saved register across the call and reused as the next loop's entry test is a second such pointer whose last
  use (its `free`) comes after the loop counter's, which makes it cse's class head for 0. Two search loops sharing
  one counter register are one variable reused (BssGap_DoneServiceDiscovery).
- **Fresh zero after a test proved a result zero**: locals zeroed with a fresh `mov #0,r0` where ours stores from a
  copy of a call result that a `!= 0` test just proved zero (cse's jump equivalence carried along a followed path that
  no file flag cuts without losing other cse) take their zero from a hard-register local: `register int z
  __asm__("r0") = 0; count = z; en = (void *)z; svc = (void *)z;`. cse does not canonicalise to a hard register, and
  the assignment order then sets the store order (BssGap_CallSupportedServicesGetCB).
  The tested value itself can be the hard register: `register int srv __asm__("r0") = d->flags & 1; if (srv)` gives
  `and #1,r0; tst r0,r0` and a fresh zero in the else arm, where `if (d->flags & 1)` keeps the `and` result in a
  callee-saved register for a later zero store (btio_devWrite). Pin only that value: a pinned `ret` there stopped
  cse from using it as the known zero of a loop's entry test.
  A zero set in `r0` before an unrelated load and stored after it (`mov #0,r0; ...; mov.l @(56,r1),r2; mov.l
  r0,@r14` for an address-taken `g`) is the same local with the load between: `{ register T *z __asm__("r0") = 0;
  len = t->length; g = z; }` (HWGTextElement_updateDrawList).
- **Diamond kept where ours hoists one arm**: an if/else choosing a call argument that the original keeps as two arms
  (`bf.s`, one load per arm, the next test duplicated into the `bra` slot) while another `?:` in the function is
  hoisted above its test: ce2 skips IF-CASE-1 when the arm sets a hard register (SMALL_REGISTER_CLASSES), so assign
  the argument to `register const char *what __asm__("r6")` in both arms, and `-fno-if-conversion2` stops ce3 from
  hoisting it after reload. Nothing may call between the assignment and the call (BssGap_SDAPEventCB).
- **Large-offset field read through a fresh base**: `mov.w #off,r0; mov.l =glob,r1; mov.w @(r0,r1),rN` where ours
  loads a `glob+off` literal is a read through a pointer local, `struct G *g = &glob; ... g->field`: the address
  `g + off` is not a legitimate SH address, so cse keeps the symbol in a register (bt_scoAdd).
- **Zero kept alive past its last use**: a known-zero register the original frees right after one store (the next
  address computation reuses it) where ours keeps it for a later `= 0` across calls is cse carrying the zero too
  far; an asm use that ends it also flushes cse's table (call addresses get reloaded). Sweep
  `--param max-cse-path-length` first (bt_scoAdd matched with 4). The same goes for a tested value (`l->started & 1`)
  that ours keeps in a callee-saved register as the zero for stores after a run of `if (f() != 0) ret = -N;` blocks,
  spilling `ret` (GPhoneLoader_Start, 4 to 7).
- **Base address recomputed per use, loads interleaved**: a large-offset field (`add #64,r1; mov.l @(20,r1)`) whose
  `p + 64` base the original rebuilds at each use, where ours keeps it in a callee-saved register for later
  fields, and where a volatile asm after the first load fixes the base but keeps sched2 from interleaving that
  load with the next ones: read the field through a hard-register copy, `{ register struct T *q __asm__("r1") =
  p; v = q->f; }`. cse records no expression over a hard register that a call clobbers, so the base is not
  shared, and there is no barrier (sDA_BssOppWrite_callDataComposeFunc, 5 aligned lines to 0; any of r1-r7 works).
- **Derived pointer copied before the test of its source**: `mov r2,r8; cmp/eq r1,r2; bf.s L; add #-36,r8`, where
  ours copies and adjusts after the branch, is the container pointer assigned before the `if` that tests the field
  it comes from: `l = (struct link *)((char *)ev->reg - 0x24); if (ev->reg == &mgr) { ...; break; }` (obex_l2Event).
- **Empty dispatch slot after an asm use**: a switch dispatch `bra` whose slot the original fills with the case's
  first load, where ours has a `nop`, can be an asm use (a barrier) at the top of that case; the use placed after
  the case's first call keeps its effect on allocation and frees the slot (obex_l2Event case 24).
- **Early return sharing the final constant load**: an early `return K` that branches to the function's last
  `mov.l =K,r0` block where ours returns from a register cse knows holds K (`mov r1,r0` after a `cmp/eq r1,r0`
  against K) is the rest nested under the inverted test with one `return K` at the end: `if (find(h) == K) { for
  ... return i; } return K;` (bt_connAdd).
- **Constant reused from a loop bound**: a store of 9 from the register that holds the `i < 10` bound (`cmp/hi r9`)
  is `flags = 1; ... flags |= 8;`: cse folds the known 1 into 9 and takes the bound's register; `flags = 9` loads
  its own (bt_connAdd).
- **Minimum in a narrow register**: a clamp that loads the field raw into the result register (`mov.w @rA,r2`, or
  `extu.b r1,r6` from a byte), compares a separate `extu.w` of it, overwrites it with a plain `mov rMax,r2` and
  extends once after the join (`extu.w r2,r9`) is a MIN_EXPR of `unsigned short` type: `max = max < o->f228 ? max :
  o->f228;`, `n = (unsigned short)(max < o->f242 ? max : o->f242);`. fold makes MIN_EXPR(field, max) and expands it
  in HImode (target = field, compare, target = max); an `if` or an inline min promotes the value and gives `exts.w`
  or folds the `extu.w` (obex_serverFill).
- **Parameter copied before its test**: a copy of a parameter into a caller-saved register in the delay slot of the
  branch testing it (`tst r8,r8; bt.s; mov r8,r7`), used only on one arm, is an inline helper with a `T *const`
  parameter taking a non-const caller variable: the inliner copies it once at the call, before the helper's test.
  A `T *const` parameter whose argument is itself `const` (a `const` local or another helper's `const` parameter) gets
  no copy at all, so nested helpers pass `const` pointers through and only the outermost copies
  (`btlink_finish(dev, cb)` with `struct btlink_dev *const dev = ...;` in the caller, btlink_infoOpen).
- **Zero made with `clrt; movt`**: a stored 0 built as `clrt; movt rN` is a comparison cse folded to false through a
  local known to be 0, not the T of a preceding branch (`= arg == 0` after `if (arg == 0)` reuses the live T):
  `int open = 0; ... c->state = open == 1;`. Stores to consecutive table slots through `add #60` steps are a pointer
  stepped between them (`c = tab; c->state = z; c++; c->state = z;`); storing the live T of the branch instead turns
  the same pointer form into `@(60,r1)` (btlink_init).
  A local array's address compared with 0 (`q[5] = m == 0;`) also folds only after reload, to `clrt; movt` with no
  register read (`nvma_rm_heap_create.cc`). A field compared after the same function stored a constant to it folds
  the same way (`as.valid = 0; ... cur_off = as.valid == 1;`, `nv_mpeg_ps_parser_init.cc`); sweep `f == 1`/`f == 0`
  over the fields set just before.
- **Loop entry tested against a fresh zero**: a loop whose entry test compares a fresh `mov #0,r1` with the bound
  while the counter already holds 0 in a callee-saved register, and whose back edge jumps to the shared `bt` with the
  counter's compare in the `bra` slot, is a guarded `do`/`while` testing a hard-register zero: `register int z
  __asm__("r1") = 0; i = 0; if (z < len) do { ... i++; } while (i < len);`. A plain `0 < len` folds to `cmp/pl`, and
  `for`/`while` share one compare on `i` (bt_genPin; its `tmp[strlen(tmp) - 1]` index is an `unsigned n` local).
  A path into a loop that ends in its own loads and compare and then `bra`s to the loop test's `bt` is a source copy
  of the test on that path, `if (n < size) goto body; goto out;`, crossjumped down to the branch (io-media-nvidia
  `mp4_object_desc_read.c`, 26 to 13).
- **Status in the second scratch register**: a loaded value the original keeps in r2 across a test, with the else
  arm's first insn in the `bf.s` slot, where ours gets r1, conflicts in the original with a block-local load that
  local-alloc gives r1 first: the source loads the other field before storing the value (`int st = ev->status; if (st
  == 0) { chan->f12 = ev->u.i; msg.type = st; ...`), and a temporary loaded before a field store keeps the load ahead
  of it (`a = ev->arg; chan->f4 = 0; msg.arg.i = a;`). A field load sched2 hoists above an `int` store the original
  keeps first is a read through a union (`ev->u.w.f2`, alias set 0); two stores the original issues against their
  source order (a constant load first, then a field store, then the struct store) need distinct alias sets (`long
  f28` against the message's `int type`, btlink_hciEvent).
- **Parameter copied twice, paths with swapped registers**: two callee-saved copies of one parameter (`mov r4,r8` at
  the top, `mov r4,r9` in a delay slot) where one path uses the first copy and another path the second, with the list
  and element registers swapped between the paths, is a local copy (`struct dl *e = &b->dl;`) used only on the path
  reached by a `goto` to a block placed after the shared tail. Arms that only pick a constant (`q = &list[0];`) and
  stay in their own blocks behind a `bra`, where ours loads them before the test, need `-fno-if-conversion` (ce1/ce2,
  not ce3) in the file's flags (bt_poolFree).
- **Zero and offset constant of one store swapped**: `mov #0,rA; mov.w K,rB; mov.l rA,@(r0,rB)` where ours has the
  two registers the other way round is local-alloc's tie: update_equiv_regs moves both constant sets next to the
  store in the order of its REG_DEAD notes, the one moved last is shorter-lived and gets the lower register, and no
  source order changes those notes. A hard-register local for the offset, with the index read first, gives the
  original's pair: `unsigned char x = h->idx; register int k __asm__("r1") = 0x678; *(T **)((char *)e + k + x * 4) =
  0;` (obapp_unregister).
- **Field address derived from another constant**: a global field address the original builds from a different
  pool constant (`mov r8,r9; add #-74,r9; mov.l @(56,r9),r5`) while a third address of the same block sits in a
  callee-saved register, where ours derives everything from that register, is two extern symbols: the register's
  struct declared at its interior address (`extern struct obapp_lsnc obapp_lsnConn __asm__("d_083d662c")`) and the
  other accesses through the enclosing object. cse relates constant offsets of one symbol only (obapp_lsnEvent).
- **Argument kept out of its argument register**: a length the original holds in r3 and copies with `mov r3,r6` for a
  call where ours computes it straight into r6 is a variable that also takes the call's result (`n = Read(r, p, n);
  p += n;`); a callee-saved copy of a parameter used by one later call only is a local assigned at the top of the
  block (`f = out;`, MuxChan_BuildUIHFrame).
- **Running index kept in steps instead of folded offsets**: `mov r3,r2; add #1,r3; mov.l r2,@(...)` chains, with a
  saved copy added after a length (`k = len + old + 2`), are post-increment stores with each byte read first: `b =
  buf[k]; p->oa = k++; k += (b + 1u) / 2 + 1; p->idx[8] = k++;`. `p->oa = k; k += 2 + (buf[k] + 1) / 2;` lets cse
  fold every later index into `base + K`. An index the original keeps in a call-clobbered register after the calls
  is a block-local, not the function's running variable (SmsPdu_EncodeDeliver).
- **Parameter kept twice**: the original copies a parameter into a callee-saved register and also spills a second
  copy (stored late, after other spills) read by one block only. That block reads a local copy (`m = arg;` after the
  early returns, `m` used only there); without gcse the copy stays a separate pseudo (sdap_write).
- **Field reloaded after an unrelated store**: when `-fno-strict-aliasing` fixes it, the load's type shares an alias
  set with the store in the original. An integer field (`unsigned int list`, cast at use) against an `unsigned` store
  made case 2 of sdap_write reload `m->list`.
- **Load sunk below the spill stores**: a field load the original issues ahead of the prologue's spill stores of
  initialised locals (`mov.l @(8,r5),r9` before `mov.l r2,@(48,r0)`), where ours sinks it to the call, is
  `-fno-strict-aliasing`: the spill slots then conflict with the load and keep greg's order. Under the flag, a
  `d->srv` argument loaded between two of the stores that set up the call (`msg.type = 0` before it, `msg.f2e0 = 15`
  and `p = &msg` after) is the stores written inside the argument: `SendData(d->srv, 9, (msg.f2e0 = 15, p = &msg,
  &p), sizeof msg)` (AC75_Dial).
- **Inline parameter that is the caller's register**: an inline helper that tests and stores the caller's own
  pointer register (`mov.b @r8`, `mov.l r8,@(12,r14)`) where ours copies it into a new register first is a
  `const` on both sides: the 3.4 inliner substitutes the argument for a `T *const` parameter only when the argument
  is itself a read-only declaration, so the caller's parameter is `const char *const address` too. A parameter the
  caller keeps using after the call (`self`) stays a copy (oppserver_reject, oppserver_accept).
- **Value loaded into an argument register, copied in a delay slot**: `mov.l @r1,r5; tst r5,r5; ...; bt.s; mov
  r5,r8` then a call with `nop` in its slot, where ours loads into r8 and copies `mov r8,r5` into the `jsr` slot, is
  two variables: a temporary read for the null test and the first call (`n`, allocated to the argument register
  because it dies there) and a copy for the later uses (`else if (name = n, m->scPull != 0 && strcmp(m->scPull,
  name) == 0)`; cse gives the first call `n`, the later blocks keep `name`). sDataAccess_Common_RespCB, 1548 to 1355.
- **List head read through the loaded pointer**: after `h->next == h`, a second test the original addresses from the
  loaded `next` (`mov.l @(8,r3),r1; mov r3,r2; add #8,r2`) where ours uses `h` is cse's class head: `h` is a
  block-local used only in that first test and the rest of the function names the global (`obex_lists->next`,
  `(obex_lists + 1)->next`), so `h` no longer outlives the loaded value. `obex_lists[1].next` (an ARRAY_REF) and a
  separate extern per list compile differently again (obex_schedule).
- **And tied to the call result**: `and rM,r0` with the result left in r0 (then `extu.b r0,r0`) where ours ties the
  `and` to the other operand: regmove skips the call-result copy (R0_REGS preference, a likely-spilled class) and
  ties to the operand that dies. An operand still live after the `and` leaves only the call result; an empty asm use
  of it later does that (obex_connect, which then needed asm uses to rank `mode` over `m` and `o` over `cfg`).
- **Narrow store from the shared zero**: a `short` field zeroed with `mov.w rZ,@rA` from the register the `int`
  zero stores use, its address built as `mov.w #off,r2; add r2,rP` where ours stores a fresh `mov #0` through
  `@(r0,rP)`, is a chained assignment with an `int` field: `p->cid = p->fa8 = 0;`. The value is the `int` zero's
  subreg, and reload then keeps the address add (btl2p_create).
  The same chain decides reload registers: `p->len = p->hlen = p->extra = 0;` (two `short`s and a `char`) puts the
  zero in r1 and gives each `short` address its own reload register, where separate stores chain the addresses with
  `add #12` (bt_l2pktGet; 120 store orders and pinned address pointers didn't get there).
- **Shared error exit after the back edge**: crossjumped `return 4` blocks that the original jumps to forward, placed
  after the loop body's `bra` back to the top, where ours branches over an inline `bra exit; mov #4` at the last
  test, come from the last test written as `if (i < *len) out[i++] = lo; else return 4;`: its `else` block is laid
  out after the loop body and the other `return 4`s crossjump into it (bt_utf8ToUtf16).
- **Else arm laid out before the statement after the `if`**: `if (x == 2) {A} ...` where the original puts the
  failure block between A and the update that follows A (`bra` from A over it) is `if (x == 2) {A} else {B;
  return;} C;`, with C after the `if`/`else`, not inside the `== 2` arm. A volatile asm that pinned a register in
  the wrong shape breaks the right one, so drop it when the block structure changes (bt_muxTxNext).
- **Counter decremented at the loop head**: a loop whose `else` arm ends `bra L` with `L` an `add #-1,rI` right
  before the loop test, fallen into from `mov rN,rI` (`i = n - 1`), is `i--` written last in that arm
  (`off += len + 8; i--;`), crossjumped with the initialiser's decrement; `i--` first keeps them apart
  (AT_ParamString). A local that cse uses as a register for `-1` or `0` is a spilled pseudo the original reloads
  (`negc` with `@(20,r14)` holding `id = -1`, AT_Parse).
- **Constants loaded in an interleaved order**: two narrowed sums whose constants the original loads in the order
  `0x3ff, 0xd800, 0xdc00` (the `and` of one between the parts of the other) are `int` partial sums added into the
  `short` results afterwards: `h = a + b; l = cp & 0x3ff; hi = h + 0xd800; lo = l + 0xdc00;`. One expression per
  result orders the constants by statement (bt_utf8ToUtf16).
- **Spill-store registers shifted by one**: constant stores into spill slots (`mov #32,rV; mov #64,rB; add
  r14,rB; mov.l rV,@(8,rB)`) whose value and base registers are one step further along r0, r1, r2, r3 in the
  original are reload registers: `allocate_reload_reg` picks them round-robin from the last fresh choice in the
  function, so an earlier reload that needed a new register (not inherited, not an equivalent register) is
  missing or extra. Two stores in one block also show their source order this way (sNetAccess_UpdateThread).
  The step can be one the original's code does not show: `__asm__ __volatile__ ("" : "=r" (v))` on a spilled
  variable whose value is dead there (overwritten before any read) takes a reload register for the REG_UNUSED
  output and emits no store; `"=z"` takes r0 first, which resets the round robin, then its address reload. Each
  empty asm still counts as one insn in `sh_reorg`'s pool range, so one ahead of a split pool moves the split.
  Insn order is also block order before bbro: a shared tail reached by `goto` from two paths goes where its
  `if (0) { dereg: ...; break; }` is written, and that position decides which reloads come before the blocks
  after it (mlb_tx_thread).
- **One load copied into a pointer and its `+64` base**: `mov.l @r4,r4; tst r4,r4; mov r4,r8; add #64,r8; mov r4,r9`
  where ours loads straight into the callee-saved register is `T *d = NULL;`, the test on `*handle == NULL` and
  `d = *handle;` in the else, with fields past the displacement range written `d->t.x` (the legitimized base gives
  `@(0,r8)` for offset 0; a `t = &d->t` pointer gives `@r8`) (StarRec_ANS_Decoder_DeInit).
- **`add #56; mov.l @(8,r1)` for a field at 0x40**: SImode legitimizing splits an offset as `off & ~60`, which gives
  `add #64; @(0,r)`; a split at another point is a sub-struct read through a pointer local (`ri = &q->info;
  ri->avail` with `info` at 0x38) (sNetAccess_RecvSermuxPorts).
- **`add #60,rN; mov.b @rN` off an SImode-split base** (`t + 0x9fc` shared with word fields, where a `char` field
  gives `mov.b @(r0,rN)` with the full offset): a narrow bitfield (`unsigned char f : 1`). The bitfield MEM is
  legitimized in the word mode first and narrowed to a byte after, so it keeps the word split (io-media-nvidia
  `nv_sei_film_grain_get.cc`).
- **Register copy of a pointer that cse should have dropped**: `mov r1,r3` with the old register reused right after
  is a copy `p = last;` whose source variable changes later (`last = e->next; p->next = last;`): cse keeps the
  older register as class head and substitutes it for every use of a plain copy, then deletes the copy. When the
  original's uses of the copy come before any such change, `__asm__ __volatile__ ("" : "=r" (last))` right after
  the copy ends the equivalence without code (libscp_core `MsgQueue_ReceiveMsg_by_Prio`).
- **Call result stored from a second copy**: `mov r0,r9; mov r0,r2` after a call, with the global store taking r2
  and the long-lived pointer r9, is a value tested and stored under its own name while a copy goes on: `q = f(n);
  p = q; if (q == 0) return 12; __asm__ ("" : "+r" (p)); g.head = q;`. Without the asm, cse makes `p` (the copy
  that lives longer) the class head and stores from it; the asm above the test instead lets ce3 hoist the `return`
  constant (smlc_LoadItems).
- **Load kept behind a store of another field type**: a `mov.w` load the original issues after a `char *` store
  into another struct, where ours lifts it, reads a bitfield: `unsigned short len : 16;` gives the access the
  containing struct's alias set, which conflicts with every member type (smlc_LoadItems, `smlc_sess.len`).
- **Load not hoisted above a `void *` store**: a field load the original schedules above `*msg = e->msg` (`void
  **msg`) where ours waits for the store is a field of another pointer type: the `void *` field shares the store's
  alias set. A PAL handle field declared `sem_t *` instead of the `void *` typedef (`MsgQueue_ReceiveMsg`).
- **Delay slot filled from the branch target**: `bt.s L+2` with a copy of `L`'s first insn in the slot, where ours
  leaves the slot empty, is a branch predicted taken. Testing a pointer variable (`p != NULL`) predicts the
  fall-through (pointer heuristic); testing the field itself (`if (q->last != NULL) { p = q->last; ...`) does not
  (`MsgQueue_Reset`). A call result tested directly (`else if (strstr(s, k) != 0)`) is 50% as well: the original
  filling from the fall-through is `else { char *b = strstr(s, k); if (b != 0) ... }` (SapDrv_Response).
- **A global pointer tested before a call through it**: `if (g) g->Trace(...)` on a global gets no REG_POINTER, so
  the call heuristic puts the call out of line; `T *p = g; if (p) p->Trace(...)` makes the call the fall-through and
  leaves the null path to bb-reorder's copy of the next block (ndr `CSensorPhalanx::SetParam`, 202 to 0).
- **The same `this + K` return value rebuilt in every arm** (`mov.w #K,r4; mov r9,r0; add r4,r0` before each
  epilogue jump) where ours returns the pointer cse kept from the arm's own call argument: the arms end in one
  `return mText;` after an `if`/`else` chain, and bb-reorder copied that small block into each arm (ndr
  `CSensorPhalanx::Info` and the SEB command handler).
- **Stack slots of address-taken locals in argument order**: locals whose addresses go to one call get their slots
  in the order the call evaluates the arguments (the stack argument first, then `r4`-`r7`), whatever the
  declaration order. Passing them through an inline wrapper assigns the wrapper's parameters in order instead; keep
  the call direct and reach the object through an inline accessor (`biasK(&mKalman)->GetCoeffs(&a, &b, &c, &d)`,
  ndr `CSensorPhalanx::Info`).
- **Two copies of a call result before its test** (`tst r0,r0; mov r0,r2; bt.s; mov r0,r9`), `r9` the zero a
  failure arm stores across a later call and `r2` the pointer of the success arm's loop, where ours copies the loop
  pointer late inside the arm: a hard-register local takes the result and the tested variable copies it,
  `register const char *p __asm__("r2") = f(); s0 = (char *)p; if (s0 != 0) n = parse(p);` (SapDrv_Response).
- **Copy of a parameter in the second test's delay slot**: `bt.s; mov r4,r12` after `d->open` where ours copies at
  the top of the else arm: the block-local copy is declared between the tests, `if (d == 0) ret = 2; else { struct
  X *dd = d; if (d->open != 1) ret = 1; else { ... } }`, so sched2 ends the test block with it and dbr fills the slot
  (SapDrv_Response).
- **Block-local zero in the first callee-saved register**: a call-crossing `mov #0` that local-alloc puts in r8,
  ahead of the global pointer the original keeps there, moves out of the way with the pointer pinned:
  `register MsgQueue *q __asm__ ("r8");` (`MsgQueue_DeInit`).
- **Pointer tested in `r4`, copied to a callee-saved register after the test**: `mov.l @r4,r4; tst r4,r4; bt fail;
  mov r4,r8` with the next load still through `r4` (`mov.l @(20,r4),r4` in the call's slot), where ours loads straight
  into `r8`, is a hard-register local assigned in the guard and a plain copy in the next test:
  `register T *t __asm__ ("r4"); ... else if ((t = *pp) == NULL) ... else if (s = t, f(t->m) != 0)`, `s` after the
  call. An `asm` barrier on `t` instead gives the copy but cse rewrites the `r4` load to the copy (libscp_core
  `IS*_DeInit`, `CDChannel_Send*2Router`, five parked rounds).
- **`ret` and a parameter copy swapped between two callee-saved registers**: when declaration orders, barriers and
  `ret` placement do not move them, pin the parameter's copy to the original's register,
  `register const char *n __asm__ ("r11") = name;`, and leave `ret` alone (pinning `ret` shifts everything). A plain
  copy `const char *n = name; T *cc = c;` instead fixes only the order of the prologue moves (`mov r5,r9` before `mov
  r4,r8`). libscp_core `ISCore_*`: five functions parked for the swap matched this way.
  Pinning `ret` is right when the swap is `ret` against a pointer the guards test (`register int ret __asm__
  ("r9");`, `PaCo_ReleaseSamplesForChannel`).
- **A fresh `mov #0,r1` for `p = NULL` in an error block where ours reuses `ret`'s zero register**: the source
  assigns `ret = 1;` before `p = NULL;` and the delay-slot filler moves the `mov #1` into the next call's slot.
  The same holds for `ret = 2;` written ahead of an error send (libscp_core `sEventMgr_GetEvtItem`).
- **A guard pairing two pointers, `x == NULL` needing `y != NULL` and the reverse** (`tst x; bt.s` to the `x == NULL`
  arm, each arm testing `y`, and with a following `do`/`while` the loop test copied into one arm): one `||` chain
  with a ternary, `if (p == NULL || (x != NULL ? p->cb != NULL : p->cb == NULL)) ret = 2;`. The `x == NULL ? ...`
  spelling flips the first branch; nested ifs, `&&` chains and `goto` give other orders (libscp_core
  `PaCo_ReleaseSamples*`, `sPaCo_Drain`).
- **Pointer reloaded after every narrow store**: a record pointer read from an `int` field (`(T *)ev->link`) that
  the original reloads before each `mov.w`/`mov.b` store through it, where ours keeps it in one register, means
  the stored fields are bitfields (`unsigned state : 16;`). A bitfield store takes the struct's alias set, which
  holds `int`, so it may clobber the field the pointer came from; `volatile` reloads are placed differently
  (btser_event).
- **Pointer load kept behind an `int` store**: a child-list pointer the original loads after `o->timeout = ...`,
  where ours schedules it first, is an `int` field cast at the load (`list = (struct Node *)n->value`); the `int`
  store then aliases it. `-fno-strict-aliasing` keeps that order too but moves call arguments elsewhere
  (SSSProcess `GDM_BuildResult.c`).
- **Out pointer stored as zero after freeing an address-taken local**: `mov.l @r14,r1` in the delay slot of the
  `ret` test, then `mov #0,r1` after the free call and one `mov.l r1,@rOut`, is `res = g; if (ret != 0) {
  Free(&g); res = 0; } *out = res;`. Assigning `g = 0` stores and reloads the slot, and separate `*out` stores in
  both arms give two blocks (SSSProcess `GDM_Create.c`).
- **Load lifted over byte stores**: a load sched2 issues before `mov.b` stores into a freshly allocated struct,
  where ours keeps it after them, needs the stores out of alias set 0: 8-bit bitfields (`unsigned cmd : 8;
  unsigned : 24;`) in a struct with no `char` members (one `char pad[]` makes the struct conflict with every load),
  and the loaded field typed unlike any member of that struct (`const unsigned char *` against its `const char *`
  fields, sml_HandleEvent).
- **Bitfield word stored before a spill reload**: a run of bitfield assignments whose final word store the original
  issues after a following stack reload, where ours stores first, goes through a whole-struct copy:
  `F fl = o->flags; fl.a = ...; fl.b = ...; o->flags = fl;` keeps the same and/or sequence but moves the store
  (CNvAsfParser extended stream properties).
- **Bitfield word built across calls in one spilled pseudo, then passed by address**: the original's field stores
  read-modify-write one frame slot and the last one goes straight into a second, addressed slot. `&n` keeps the word
  in memory (no second slot), and a C++ copy (`T m = n;`) takes `&n` in the trivial copy, so each field store goes
  through ADDRESSOF and leaves its stage in a new pseudo (one frame slot per call crossed, 28 bytes more frame).
  A union of the bitfield struct and an `unsigned`, copied through the `unsigned` member into a second union whose
  struct's address is passed, keeps the first word a plain register the stores modify in place:
  `union U { T n; unsigned u; } x; x.n.a = f(); ...; U y; y.u = x.u; g(&y.n);` (io-media-nvidia
  `nv_dev_fwd18.cc`, 213 to 0).
- **`extu.b` of a 0/1 flag the original keeps**: SH promotes `bool`/`char` scalar locals to SImode, so ours drops
  the zero extension of a flag set to 0/1 in two arms. A one-member struct local is a QImode register that is not
  promoted: `struct { unsigned char v; } f; f.v = a && b; o->bit = f.v;` gives `mov #0`/`mov #1` then `extu.b`
  (io-media-nvidia `nv_sei_film_grain_get.cc`).
- **`memcpy` calls the original makes for small fixed copies**: GCC inlines a 4- or 8-byte `memcpy` of locals as
  moves; when the original calls `memcpy` for them (argument setup around `jsr` per copy), compile with
  `-fno-builtin` (`nvma_surface_blit.cc`, rotating four 4-byte points through a temporary).
- **C++ `return` under a cleanup**: g++ 3.3 expands a constant `return K` in a scope with a destructor as the
  destructor call first and the result set after it; a non-constant expression is computed into a pseudo before
  the call (a call-saved register) and copied to the result after it. An original that loads the constant before
  the destructor call returned an expression cse could not fold, not a literal or a variable known constant
  (`park/nv_ts_packet_parse.cc`).
- **Flag test kept on one edge, folded on another**: a `found` flag test after a search loop that the original
  keeps for the loop's `found = 1` exit while the other arm jumps straight into the shared call, where ours folds the
  test on the loop edge too: cse follows a jump to a label used once and folds the test with the flag's constant.
  Route a second path to the test label so it has two uses: `if (want) { *out = want; set: f(*out); } else { if
  (key() >= 0) { for (...) if (...) { found = 1; ...; break; } } if (found) goto set; }`, where the `key()` failure
  also reaches the test; the label also puts the call's block ahead of the loop in insn order for regrename
  (io-media-nvidia `dvd_region.cc`).
- **Wait loop whose head test exits into the bottom test**: `while (x == 0)` gives a loop whose test sits only at the
  head; when the original's head test jumps to a second copy of the test at the bottom (which then reloads through a
  base register), the source is `do { if (x == 0 && wait() != 0) ...; } while (x == 0);` (sRcssSwDl_Run).
- **Values not carried past an inlined helper**: when the original recomputes addresses (`&s->swdl`, a frame
  buffer) after an inlined `if (p->buf) { sprintf(...); found = 1; } return found;` where ours keeps them in
  registers, the helper returns early instead (`if (p->buf == 0) return 0; sprintf(...); return 1;`): the return
  label's second use stops cse skipping the block (sRcssSwDl_Run).
- **Shift and extension kept apart**: `shar; shar; extu.w` for a `(x - 1) / 4` assigned to an `unsigned short`, where
  ours gets `shld 14; shlr16` (combine merges the shifts and the zero-extend into one and/shift pattern), is the
  quotient in a hard-register local: `register int k __asm__("r1") = (num - 1) / 4; cnt = k;`. combine does not
  substitute through a hard register under SMALL_REGISTER_CLASSES; any pseudo spelling (int/short temporaries, asm
  uses, inline helpers) is merged (bt_sdpSearchReq).
- **List walk entered through a copy**: a sorted-insert walk whose first element is loaded into one register and
  copied into the walk pointer in a delay slot (`mov.l @r2,r1; mov r2,r7; cmp/eq r2,r1; bf.s; mov r1,r4`), where ours
  loads straight into the walk pointer, is a separate first-element local assigned to the pointer in both arms:
  `f = h->next; if (f != h) { q = f; while ((n = q->next) != h) { if (!(...)) break; q = n; } } else q = f;`
  (bt_dlcAlloc). The asm-block search got there in steps (59 to 13 with a `"+r"` block, 10 with `n` pinned), and the
  blocks then fell away with the right shape.
- **`strerror(errno)` calls `__get_errno_ptr` again after an EINTR loop**: `do fd = open(...); while (errno == EINTR);
  if (fd == -1) ... strerror(errno)` where ours reuses the loaded `errno` is `-fno-rerun-cse-after-loop` (mmelauncher).
- **Priority raised by a fixed amount**: when the `.lreg` refs show how many references a pseudo lacks to cross the
  next `floor_log2` step (64 for 55 refs), one non-volatile asm adds them without a scheduling barrier: each extra
  `"r"` input of the same variable counts, `__asm__ ("" : "+r" (state) : "r" (state), "r" (state), "r" (state));`
  at the loop top (sDeviceData_DownloadViaFBUSMultiple). A `"+r"` hides a known constant, so place it where the
  value is unknown anyway (loop top, after a merge).
- **Comparisons merged or kept**: fold turns `(a == 0) & (b == 0)` into `(a | b) == 0` and joins a following `&& p
  != 0` into the bitwise test; combine turns `x == 0` into `x + 1` for a 0/-1 flag and `f != 1` into `f ^ 1` for a 0/1
  flag. An original with `add #1` and `xor #1` and a separate `tst` on the pointer is `((err == 0) & (found != 1)) && e
  != 0 && e->name != 0` (main's channel loop).
- **Option value passed from the tested load**: `if (!strcmp(argv[i], "-d") && argv[i + 1] != 0)` followed by a
  helper taking `argv[i + 1]` and `i++` after it reuses the tested register; `i++` before the call reloads through
  the stepped pointer. A value passed as `i + 1` (`add #1` with no pointer step) is not an increment of the loop
  variable (main).
- **`tst; subc r1,r1; add #1,r1`** for a 0/1 store is if-conversion of `if (x) h = 1; else h = 0; s->f = h;`; `h = 1; if
  (!x) h = 0;` gives `subc; not; and #1`, `x != 0` / `?:` give `negc` (mmelauncher's io_devctl). A counter
  `tst; subc r1,r1; add #1,r1; add r1,n` is `if (x != 0) n++;`; `n += x != 0` gives `negc` (GPhoneSrv_SyncLines).
- **A two-way `if`/`else if`/`else` whose tests sit together before both bodies** is a `switch` with two cases and a
  `default` (io_devctl's `DCMD_HDD_MODE`).
- **A `break` block that loop.c moved past the loop test** where the original keeps it inline: set the loop variable
  instead (`ok = 0; p = NULL;` for `do { ... } while (p);`, mkdir_p).
- **A shared `return 0` stub right after a loop, then the loop's error blocks in reverse order**: the blocks `goto
  fail` and the loop exits by a `goto` from inside, so no outer-depth barrier sits between loop and stub: `for (;;) {
  ... if (!(a || b)) goto ok; } fail: return 0; ok:` (`continue` paths become `goto` the test). `} while (a || b); goto
  ok;` or an inline helper's return value put loop.c's moved blocks or the stub elsewhere (mmelauncher's supervise).
- **`cmp/ge a,b; bt` against our `cmp/gt b,a; bf`** is the comparison written the other way round: `exp < v`, not
  `v > exp`; same for `!=` operand order (supervise).
- **Loop bound kept as `cmp/ge` against a register holding it**: an inner loop's top test left in (`mov #0,rJ;
  cmp/ge rN,rJ` before the body) and an outer bottom test `mov #13,r1; cmp/ge r1,rK` where ours folds to `cmp/gt`
  against 12: the bound is a variable set in the enclosing body (`n = 13;`), the outer test `k < (char)n`. An
  invariant load hoisted to that inner loop's preheader in the wrong register was assigned inside the test to a
  local pinned to the original's register (`if ((ty = *t) == tab[j])`, `register int ty __asm__ ("r5")`); a
  `k = 0;` statement of its own after the other per-iteration resets gave the counter its register
  (RcssAddrBookSend_Details).
- **A VLA's `r15` save after a call** means that call is outside the VLA's block: the save is emitted at the start of
  the enclosing `{` (supervise's "Starting QDB").
- **`x == 1` kept as `cmp/eq #1; movt`** where ours folds it to `and` (combine's nonzero_bits sees `x` only ever 0 or
  1) is a variable reused from a non-boolean value, e.g. the element count set by `count_tokens()` (supervise).
- **Frame slots of inline and block locals (GCC 3.4)**: a static inline's locals are freed when its body ends, and a
  later local of the same struct type takes the slot; one of another type (an anonymous struct of the same layout)
  never does. Per-state static inlines that take `t` give the original's `mov r9,rN` parameter copies in dispatch
  delay slots, and a shared tail reached from several states with such a copy is a small inline called in each,
  crossjumped (fbusTransport_Process: message and state-6 events share @12, the state-7 event sits last).
- **Extended twice: `extu.w` in an arm and again at the join** (`or #64,r0; bra j; extu.w r0,r0` ... `j: extu.w
  r0,r5` for an `unsigned short` parameter): a `short` local gives `exts.w` in the arm, an `unsigned short` one drops
  the join extension at expand, and an `int` one loses it in combine, whose nonzero_bits sees every set within 16
  bits. An `int` local stored through its address in that arm keeps both: `*&reason = le16_get(p) | 0x40;`
  (bt_l2chEvent, after sweeping 600 type and cast combinations).
- **An inline `<stdio.h>` `getc` emitted out of line** (`.gnu.linkonce.t`) while `std::strchr` still inlines needs a
  lower `-finline-limit` (26-34 for mmelauncher).
- **A global's address reloaded at a loop head while a callee address is hoisted above its exit test**, where ours
  keeps the address from the block before the loop and loads the callee in each arm: classic gcse replaced the
  head's loads with copies of earlier ones, which the original's CFG prevented. The block before the head ends in
  an `exit` that is not `noreturn` at expand time, so its edge into the loop carries no `&ctp`:
  `void (*quit)(int) = exit; quit(1);` (same `exit` literal; an `__asm__("exit")` declaration adds a second literal).
  gcse's code hoisting then hoists the callee address (mmelauncher's main).
- **A stack-argument store issued after reload's address add for spilled parameters** (`add r14,r1` before
  `mov.l rN,@r15`, then `mov.l @(44,r1),r6`), where ours stores first: the original's push does not depend on the
  spill-slot loads. Make the spilled parameters `T *const`. alter_reg copies the pseudo's RTX_UNCHANGING_P to its
  spill slot, and true_dependence ignores an unchanging read against a normal store, so the add wins the tie on
  dependent count (mmelauncher's check_mount; the mangled name does not change).
- **A `||` test kept as two branches**: `if (bad || file == NULL)` folds to `movt`/`or`; `if (bad) goto usage;
  if (file == NULL) { usage: ... }` keeps the branches.
- **A failure arm branching straight into a later shared `exit(1)`** is `ok = 0;` in that arm: jump threading sends
  it past the `if (!ok) exit(1);` test.
- **A search loop exiting on a flag test, then the bound** (`tst rF; bf.s out; add #1,ri; cmp/hi; bt`) is `for (i = 0;
  !found && i < N; i++)` with a C++ `bool found`; an `int` flag folds the condition to `movt; xor; and`, and `if
  (found) break;` reallocates the whole function. Two such loops over the same table use two counters (`i`, `j`)
  when the original gives each its own register (mmelauncher's cfg_read).
- **A dying parameter copied before a two-address op** (`mov r3,r0; shlr r0; and #1,r0` where ours shifts `r3` in
  place) is a `const` scalar parameter: regmove's `fixup_match_1` never rewrites an unchanging register into the
  result, so the result pseudo gets its own register (`const int flags`, mlog). Top-level `const` leaves the mangled
  name unchanged. The same holds for pointers: a field address built in a copy (`mov r5,r1; add #124,r1`) where ours
  adds into the parameter is `struct T *const p` (PCtrl_PhoneConnected_Event; it also fixed the allocation of
  PCtrl_SimServiceOpen_Call).
  The reverse: an add in place on the parameter's register followed by another field address taken from that sum
  (`add #52,r10; ...; mov r10,r9; add #-36,r9` for `p->id` and then `&p->sub`) is `fixup_match_1` rewriting two
  `p + k` adds, which a `*const` parameter forbids: drop the `const` (smlc_ItemCreate).
- **A conditional branch whose delay slot holds the target's `mov #-1,r0`** (target entered one insn later) is a
  branch predicted taken: a literal `return -1;` gets PRED_NEGATIVE_RETURN and fills from the fallthrough instead.
  Return a variable: `int ret = -1; if (ok) { ... if (p) return atol(p + 1); } return ret;` (db_version).
  The same prediction orders the cold blocks: an early error block that the original places before the other
  error blocks (or after them) where ours swaps them returns a variable in one of them and a literal in the other.
  vdev-flexgps's QueueElementCreate returns `e` (set `NULL` at its declaration) from its first check, and
  getAeltestes returns `ret` (`-1`) from its second check but a literal `-1` from its first.
- **Two arms storing a zero through one shared tail**: `mov #0,r8` in both arms of a test (before the call in one),
  then one `mov.l r8,@r5` they share, is a variable set to `NULL` before the test and stored after it:
  `e = NULL; if (full) msg(...); *out = e;`. `*out = NULL` in each arm stores the register cse knows is zero instead
  (vdev-flexgps getAeltestes).
- **Loop counter copied from another zero**: `mov #0,r4; cmp/hs r5,r4; mov r4,r0` (the counter in r0 copied from the
  status zero, and a skip branch that dbr moves past the epilogue's now redundant `mov r4,r0`) where ours has `mov
  #0,r0` is `i` initialised from a hard-register status: `register int rc __asm__("r4") = 0; for (i = rc; ...)`. cse
  folds a copy of a pseudo known to be 0 into the constant but keeps a hard register as the source (SmsPdu_Pack7bit).
- **Calls with a stack argument sharing one `jsr`**: two calls whose argument setups end in one crossjumped `jsr`
  (plus its `add #4,r15`), where ours keeps two calls and an `add #-4,r15` ahead of the inner call, take the inner
  call's result in a temporary first: `f = Psc_GetResp(d, 0); Psc_SendMsg(d, f, 1, 14, s);`. Written as an argument,
  the stack adjust is emitted before the inner call. The calls also need to fall through to the function's end (if/
  else arms, not `return`s): a pending pop that only one copy drops stops the crossjump (Psc_AbortReq).
- **Zero stack arguments from the last call's `r0`**: a run of calls whose zero stack arguments switch from the
  status register (`mov.l r10,@r15`) to `r0` (`mov.l r0,@r15`, the previous call's result, known 0 after its `tst`)
  part way through is a chain of separate `else if (f(...) != 0) { error(m); err = 1; }` arms with the same message,
  crossjumped into one error block, not one `if (a || b || ...)` test: the `||` form keeps `err` as the zero
  throughout (sPhone_CheckDefValues in Phone_Init).
- **A store the original keeps out of a crossjump**: two switch arms ending in the same store (`mov.w K,r0; bra;
  mov.l r1,@(r0,r8)`) where ours sends one to the other's store: in the original something followed the store in that
  arm, e.g. the `name = ...; compose = ...;` assignments written after the store and scheduled above it
  (sPhone_Callback case 0x1e).
- **An error call the original keeps out of a crossjump**: a failure arm with its own `jsr` (status `mov #5,rS` in
  front of it) where ours branches into the call other arms share sets the status after the call: `error(m); ret =
  5;`. sched2 still hoists the status store above the call, but crossjumping sees a different last insn
  (sSMS_SwitchTEStatus).
- **Sibcall epilogues the original keeps apart**: two one-argument sibcalls (`mov.l f,r1`, epilogue, `jmp @r1`) that
  ours crossjumps into one epilogue match in every insn and in CALL_INSN_FUNCTION_USAGE (`(use (reg:SI r4))`). A
  `short`/`char` parameter of one callee declared `__attribute__((renesas))` (no prototype promotion) makes its usage
  `(use (reg:HI r4))` and keeps the copies apart with the same code: `void f(unsigned short t) __asm__("FUN_...")
  __attribute__((renesas));` (smlc_OnEvent's StartTimer). `pure`/`const` delete a void call, int/void returns
  and varargs don't split them. Try `nothrow` on the same-file callees first (`WHOLE-BINARY.md`): it also covers
  pointer arguments, which can't take the `renesas` form (smltObex_Event: `nothrow` smlt_Next keeps
  obex_srvSendDone's tail apart; obex_l2Event: `nothrow` obex_linkRearm and obex_linkEvent give all four of its
  sibcall epilogues, where `renesas` on linkEvent gave one).
- **Two calls of one callee sharing the sibcall**: a later `if` arm branching into another arm's sibcall block
  (`bra` to its `mov.l @(4,r8),r4`), where ours reloads the argument from the incoming register and only joins
  after it, is one call reached by `goto` from the first arm: `... goto free; } else if (ev->type == 1) { free:
  f(ev->u.item); }`. cse then no longer follows the jump into the block and uses the callee-saved copy (smlc_OnEvent).
- **Branch into a neighbour's `jsr` delay slot**: a `bt.s` whose target is the delay-slot load of the next block's
  call (`mov.l @(28,r8),r6` before the shared tail), where ours targets the tail itself, comes from an empty asm use
  (`__asm__ volatile ("" : : "r" (fl))`) placed inside the arm's braces with its call, not after the `if`: `if (f()
  != 0) { g(); __asm__ ...; }` matched, the same statement one line later was 1 halfword off (AC75_AbortReq).
- **Status from a call result**: `tst r0,r0; bt.s; mov r0,rN` then `mov.w K,rN`, with no `mov #0` for the status
  anywhere earlier, is `ret = f(); if (ret != 0) ret = K;` with `ret` first assigned there (Psc_Create).
- **Stack argument stored right after a field load**: the outgoing-argument store issued directly after the `r4` load
  of `d->srv` (ours) where the original loads `r5` first is the parameter used directly; a local copy `struct T *d =
  h;` like the sibling Create functions gives the original's order (Psc_Create).
- **Test or sum repeated in each arm of a helper**: a helper whose caller's `tst`, `cmp/pl` or `add rH; extu.w` is
  duplicated into each arm, next to that arm's own result register (`bra; tst r2,r2` and `jsr; tst r0,r0`), is a `?:`
  macro, not an inline function: fold distributes `(a ? b : c) == 0` and `> 0` into the arms. A test byte the
  original reloads into the argument register in every use (`extu.b r1,r5`) is one variable assigned inside each use
  (`((st) = (c)->f20) == 0 ? 0 : ...`) and passed on as the call argument (obex_xfer).
  The same holds for a DImode select: a `cmp/eq` of one operand against the rearranged rest (`x17c != x174 - u`)
  where ours adds and tests the sum is `if (M(u))` on a macro `M(t) ((t) >= a ? b + ((t) - a) : 0)` with `u` a local;
  `__builtin_expect(f(), 1)` on a `long long` also tests only the low word (its argument is `long`). Fold
  distributes `x + (c ? y : 0)` into the arms too; a separate `q = c ? y : 0; x += q;` keeps one join
  (io-media-nvidia `nv_ps_stream_pes.cc`).
- **Call result compared without extension**: a function-pointer result clamped with `cmp/hi` and no `extu.w` after
  the call returns `unsigned short`; cast the pointer (`((unsigned short (*)(void *))ops->f4)(ctx)`) (obex_xfer).
- **Constant loaded before its store address**: `mov #16,r1` ahead of `mov rB,r2; add #3,r2` where ours computes the
  address first is a hard-register local: `register int v __asm__("r1") = 0x10; buf[3] = v;` (obex_xfer).
- **Constant stored in every failure test's delay slot**: `bf.s out; mov.l r2,@(ret_slot)` with `mov #5,r2` after
  each call of a chain, the success path storing 5 too, is `if (f() != 0) { ret = 5; goto out; }` per step with `ret`
  left uninitialised and spilled: dbr copies the arm's spill-slot store into the slot. An initialised `ret = 5` or
  nested `if`s let cse drop the arms, and an `else if` chain puts the success block behind a `bra`. A test without
  the store (`count == 0`) still sets `ret = 5`: dbr finds it redundant there (SMS_GcfMsgMgr_Call_SendCB/WriteCB).
- **SjLj spill store behind loads**: in SjLj code a value stored to its frame slot only after later field loads
  (and a slot store kept ahead of a field load) follows alias sets: spill slots conflict only with alias set 0, so the
  field read that must stay behind the store is a one-member union (`union { unsigned cur; };`) under strict
  aliasing. A `vector::at` there is libstdc++ 3.3's `_M_range_check(n)` plus `*(begin() + n)` through a
  `__normal_iterator` (nv_cdda_track_pos.cc).
  A field store the original keeps ahead of an unrelated load (`p->m = 0` before the vtable load of a following
  virtual call, or a float field store before a pointer field load) wants that store in alias set 0: a one-member
  union field, or a store through a union with a `char` member (`((U *)&m_pT)->q = 0` in an NvPtr reset;
  nv_cdda_open.cc, nv_cdda_set_speed.cc).
- **Struct-looking frame words after all locals**: frame words after all locals that the original
  stores parameters into right after the prologue and reloads before tests (`mov.l @(4,r1),r0; tst`) are spill
  slots of an inline helper's parameters and `ret`, not a struct.
- **One register chained through several sizes**: `r8 = n*16+32; new[](r8); r8 += 1; r8 <<= 3; new[](r8)` is one
  local (`sz = (n + 2) * 16;` then `new T[sz]`, `new U[sz + 1]`); writing each size out folds them apart
  (nv_h264_mb_alloc.cc).
- **Field reloaded after a chain of tests**: cse extends a path only through a conditional jump whose label has one
  use (around a block with no labels, or to a label after a barrier). `if (a && b) goto bad;` leaves one use (jump
  optimisation folds the second test into `bt bad`), so a field loaded before it is reused after it;
  `if (a && b) return 0;` in an SjLj or cleanup function keeps two uses and stops the path there, and the field is
  loaded again (park/nv_ts_packet_parse.cc).
  With one shared exit, an `__asm__ ("" ::: "memory")` before the test that must reload stops the path too: in an
  SjLj function `this` is reloaded from its frame slot after it, as in the original (nv_ts_packet_parse.cc, 225
  to 97 with the next item).
- **Launders on SjLj-resident locals cost stack round trips**: in an SjLj function a local live across a throwing
  call lives in a frame slot, and `__asm__ ("" : "+r" (x))` on it adds a reload and a store (two for a 64-bit
  local). Sweep-added launders that lowered a windowed count can hide this when the windowed scorer stops short of
  the shifted tail; drop them and rescore over the whole gap (nv_ts_packet_parse.cc's PCR block).
- **A loop counter the original keeps in a frame slot**: when the original reloads an offset from `@(n,r15)` and
  recomputes `base + off + K` per use where ours hoists `base + K` out of the loop into a spilled pseudo,
  `__asm__ ("" : "+m" (off));` at the top of the loop forces the slot and stops the hoisting (nv_spu_colcon.cc:
  frame and size then match).
- **SjLj error cleanup at `-O0`**: nested `if (!init()) { ...; } destroy();` blocks match where `if (init()) goto
  fail_x;` does not: the label after the `bf`/`bra` resets the call-site store and adds extra `mov #-1` stores
  (nVAudio_create, nvaudio_create.cc).
- **`delete` at `-O0`**: `delete p` already tests for null; an explicit `if (p) delete p;` gives a second test.
- **`-frename-registers` choices**: regrename (before sched2) walks blocks in index order and, per block, the
  chains in reverse order of their last use, giving each the lowest-numbered free register with the oldest tick
  (never its own); chains live across a block edge stay put. The first renamed chain of a function takes r0 (at tick 0, so r0 still counts as untouched for the next pick), and
  `-da` `.rnreg` lists every chain and its pick. A register that differs only there comes from an earlier block's
  chains or the reload registers, not from the statement itself.
  Chains close in insn order, so a store moved after another use flips which of two chains renames first:
  `int pw = d->w * h; int ws = d->w << 4; d->pwh = pw;` (nv_h264_decode_c_start).
  When moving either statement alone flips the order but also changes global/local allocation, sweep both
  statements over every pair of positions: putting another store between them can keep the allocation
  (`need = 6; len = 0; x138 = 0;` in nv_ps_stream_init.cc, where single moves and a greedy move sweep stayed at 8).
  The same pair sweep took CNvMpegPsParser Seek from 58 to 26, and after its `Reset()` callee became `void` (as
  in the matched siblings: an `int` callee keeps r0 live) a second pair sweep matched it (nv_ps_parser_seek.cc).
  Two arms renamed in each other's registers while tests and layout match: write them in the other source order
  with the tests unchanged, `switch (t) { case 1: A; case 0: B; default: C; }` or `if (t != 0) { if (t == 1) A;
  else C; } else B;` for `if (t == 0) B; else if (t == 1) A; else C;` (nv_ps_parser_put.cc).
  For a small block the rule is easy to model: list each chain's def/uses and the incoming-argument live ranges
  and replay it over candidate insn orders. Two values that share a register in the original but come in the
  other order in ours cannot be fixed by sched2 (the anti-dependence holds), so the model tells which pre-rename
  order gives every register; a load and store pair interleaved with its neighbour's (`gl hl gs hs`) is a DImode
  or 8-byte struct copy (io-media-nvidia `nedl_cmd22`).
- **Statement order read off the original's registers**: a run of independent `p.x = this->y;` copies (each a
  one-load, one-store chain, all in r1 before regrename) gets its registers from regrename's least-recently-used
  cycle, last statement first. List the cycle the draft's `.rnreg` shows, take the original's register for each
  copied value, and the statement order is the one whose reversed cycle hands out those registers; a register the
  cycle offers that the original never uses is one pick skipped because it was busy there (io-media-nvidia
  `nv_vp1_dxva2_end.cc`, whose ten copies had been hill-climbed to 23 before). With the registers right, sched2's
  order comes from which loads (those through a base set twice, so of unknown base) depend on which frame stores:
  give each field of both structs one of three alias sets, `int`, `long` or an enum (`enum E { E0, Emax =
  0x7fffffff };`, with casts at the stores), and sweep single and paired flips (two rounds, 3 to 0 there).
- **A call address in r0 with the result unused**: an indirect or virtual callee declared `int` makes the call a
  `call_value`; local-alloc ties the address pseudo, which dies in the call, to its r0 output, and regrename
  cannot move a chain that the call itself overwrites, so it stays `jsr @r0`. A `void` callee's address is
  renamed into the next free register. A direct callee whose address loop-invariant motion hoisted (spilled, then
  reloaded into r1 at the call) needs `-fno-function-cse` in the file's flags for the same r0 tie. The reverse
  holds too: a `void` callee's address renamed into r0 because r0 was the oldest free register; the `int` call
  sets r0 and keeps rename from picking it (`nv_h264_reflist_reorder_list.cc` matched that way, without the flag).
- **Two call-saved locals swapped by global's priority**: global ranks allocnos by `log2(refs) * freq /
  live_length`, so a loop variable updated in place in one arm (`pred -= d;` then `pred = no_wrap;`) is dead between
  the two and ranks above a counter live through the whole loop. `int t = pred - d;` keeps it live, lowers its
  rank and gives the counter the lower register (`nv_h264_reflist_reorder_list.cc`, 25 to 10, with `max_pic_num`
  set first in each arm of the field test). The `-dg` dump's `regs to allocate` line lists the allocnos in rank
  order.
- **Arms laid out in one order but renamed in another: a `switch`**: regrename walks the blocks in insn order
  before bb-reorder lays them out, so an arm whose picks need it renamed after a later arm, while the layout and
  the tests stay those of `if (x > 1) { if (x == 2) a(); } else b();`, is a `switch` with the `case 0: case 1:`
  body first: the compare tree is the same `cmp/pz`, `cmp/gt 1`, `cmp/eq 2`, and the case bodies follow in source
  order. `switch (ops[i].idc)` with the field re-read inside (`ops[i].idc == 0`) kept loop.c's givs; a local
  `idc` merged the address givs (84). The last pick was a call address in r0: an `int` callee's call sets r0, so
  rename can't give its address r0; its matched definition was `void` (`nv_h264_reflist_reorder_list.cc`, 10 to
  0, after the same order failed through `goto`, `if (0)` and expect-steered `if`/`else`).
- **Regrename ticks from an error block's place**: when every pick in a block is right but one register older or
  newer, count the blocks regrename visits before it: blocks go in insn order before bbro, so a cold failure arm
  that sits early in the source renames its chains first. A `goto fail` to a block at the end ran it last;
  `if (__builtin_expect(!a() || !b() || !c() || !d(), 0)) { destroy(f); return 0; }` puts it right after the
  tests, its call address takes r0 at a low tick, and the pushbuffer blocks after it get the original's picks
  (io-media-nvidia `nv_fifo_open.cc`, 4 to 0, replacing an r0 tie that only faked the extra tick). Without the
  expect the same `||` chain lays the arm out inline (78). Tests with work between them merge through a comma
  expression: `NV_FAILED(err) || (unsigned)(b = r->buf, b->x16 = b->x8, err = write(...)) >> 31` took
  `nvdec_base2_close.cc` from 9 to 3, where 915 `if (0)` placements of its error tails had not.
- **Split an `||` when only its first test speculates the result**: a return constant loaded into r0 before the
  first test, with the later tests branching to a block that loads it again, is the first test on its own and
  expected false: `if (__builtin_expect(c == 0, 0)) return K; if (n == 0 || n > cnt) return K;`. The first
  return block has one predecessor, so if-conversion moves its `r0 = K` above the branch; the `||` arm has two and
  keeps its load. The three tests in one `||` (or two plain `if`s, whose return blocks merge) are 40-60 against 19
  (io-media-nvidia `nv_seg_range.cc`).
- **Greg order from block frequency**: two pseudos with the same `floor_log2(refs)` swap their hard registers when
  one's refs sit in blocks the other doesn't reach. `__builtin_expect(n == 0, 0) || n > cnt` raises the frequency
  of the blocks after the `||`, so `cnt` (refs there) outranks `c` (refs in the entry block) and takes r3 first
  (`nv_seg_range.cc`, 15 to 0, after five rounds of shape and pin tries; check the `-dg` "regs to allocate" line).
- **Stores through two out-parameters in the other order**: when the original stores `*len` before `*addr` and the
  draft's source order (`*addr` first) is the natural one, give the pointers different types (`long *addr` for a
  `long` value, `int *len`): distinct alias sets let sched2 reorder them, where the swapped source changes the
  allocation (`nv_seg_range.cc`, 19 to 15; swapped 30).
- **Loop invariants hoisted in body order**: loop.c moves invariants to the preheader in the order they appear in
  the body, and one insn of live length is enough to swap two otherwise equal greg allocnos. A field the body reads
  only at its end (`table[i] = r & c->mask`) hoists after the `w - 8` shift and loses r2 to it; read into a local
  at the top of the body (`unsigned m = c->mask;`) it hoists first and the shift takes r2 (`nv_crc_init.cc`, 39 to
  16). It only hoists at all when the loop's store can't alias the field (`unsigned long table[]` against
  `unsigned mask`), and `mask & init` with `init` still live for a later `crc = init` store copies `mask` for the
  `and` (`mov r9,r8; and r7,r8`) where `init & mask` with `init` dead ands in place.
- **Same call sequence in two `else if` arms, renamed in each other's registers**: move the later arms inside the
  negated earlier test so they come first in insn order, tests unchanged: `else if (!a) { A } else if (b) { B }
  else if (c) { C }` as `else if (a) { if (b) { B } else if (c) { C } } else { A }`. A `"+r"` laundering of the
  call result the change pushed into another callee-saved register then restored the allocation
  (io-media-nvidia `nv_ats_speed.cc`, 41 to 9).
- **Inner loops loop.c must not see**: an inner `for (;;) { if (x) break; ... }` that loop.c optimizes gets its own
  preheader copy of a constant the outer loop also hoists (an `add #0x2fc` offset), and the outer copy loses the
  uses that set its allocation priority: two callee-saved registers swap. Inner loops written `l: if (!x) { ...;
  goto l; }` have no loop notes, keep the constant per iteration (`mov.l #0x10000000` inside the body) and use the
  one hoisted register. In the same function `max = r->max = expr;` gave the load into r0 copied to `max`, `int
  next = put + 1; r->put = next; put = next;` the `mov; add #1; ...; mov` back, `cur` read into a local before
  `max` the original's load order, and one `left` reused for `end - put` and later `max - put` the shared register
  two locals did not get (io-media-nvidia `nvma_ring_reserve.cc`, from the draft's 39 with pins and asm uses
  to 0 with none).
- **Conditional branch onto another `bt`/`bf`**: a `bf` whose target is the second test's `bt` (a label between a
  compare and its jump, T coming from two paths) is a crossjump: `flow_find_cross_jump` counts a matching
  conditional jump as an insn, so two blocks ending in the same jump with the same successors merge on the jump
  alone after reload, where no threading pass runs. A `bf` onto a `bra` after an inverted `bt` is the usual SH
  far-branch split (`split_branches`) instead (io-media-nvidia `nv_src_process.cc`).
- **Register copy that cse keeps (2.95)**: cse's `make_regs_eqv` makes a newer pseudo the canonical one only when
  it lives past the end of the current cse path and longer than the old one, and a later path over the same insns
  undoes an earlier one's replacement. Which uses keep a gcse copy (`mov r11,r9`) therefore follows from where the
  `-fcse-follow-jumps` paths (`;; Processing block from A to B` in the `.cse2` dump) start and end.
  A path ends at a used label, and an inline fail tail supplies one: `if (p == 0) { free(buf); return 0; }`
  ends with a jump and leaves its join label behind it, where `if (p == 0) goto fail_buf;` leaves none, yet
  crossjumping merges the tail back into the shared one so the layout is the same (io-media-nvidia
  `cdda_open.c`, 27 to 0, and without the `-fno-rerun-cse-after-loop` the old draft needed).
- **Index computed after the base load**: an array index (`add #-1; and #3`) the original computes after the
  base pointer's multiply and load, where ours computes it first, is evaluated inside the subscript, not passed in
  as an inline parameter (parameters are set up before the body): `p->map[y][(xl = x - 1) & 3]`, with `xl`
  reused later (nv_h264_dblk_mv_left.cc).
- **Arguments computed before a call they don't need**: an address and a sum kept in call-saved registers across
  a getter call whose result becomes the last argument of the next call are that call's other arguments, with the
  getter written inline as the argument rather than in a local before it (io-media-nvidia `nv_spy_send.cc`,
  `f(&s->order, n - 4, s->msg->Data())`, together with `*const s`).
- **1-based array index at `-O0`**: an element address built as base load (`mov.l @r15,r7`), index, the field
  offset `C` into its own register before the multiply, then `macl + base + C` and a small `add #k`, is `a[i - 1].f`
  with the array at `C + sizeof elt` (fold turns `(i - 1) * K + C'` into `i * K + C`). Check the array offset in a
  draft whose offsets look shifted by one element; `(a + i - 1)->f` gives the index-first `macl + base; add #C`
  shape on the same field (io-media-nvidia `discplayer_dvd_attr.cc`, `discplayer_title_attr.cc`).
- **Byte compare operand finished first at `-O0`**: `a->x != b->y` on two bytes where the original loads and
  `extu`s `a`'s byte before it loads `b` (a plain compare loads both pointers first) has `b` pointing to
  `volatile`: a `volatile T *b` parameter, with `a`'s field plain (io-media-nvidia `discplayer_volume.cc`).
- **Infinite loop at `-O0`**: `while (1)` emits a `nop` after its label, `for (;;)` does not (dp_shutdown,
  discplayer_shutdown.cc).
- **Lifting small GCC 3.4 `-Os` functions mechanically** (`tools/oslift.py`, SSSProcess): symbolic registers per
  basic block, one label per jump target and `if (c) goto L;` in address order, a variable per register that differs
  at a join (assigned on each incoming edge) and per register live into a loop header, match about one function in
  six up to 150 instructions without hand work. A constant set in a branch's delay slot and carried to the join is a
  variable initialised before the test (`r = 1; if (p == 0) r = 0; else ...; return r;`); assigned on the edge it
  flips the branch. A call whose result is unused needs its callee `void` (`jsr @r1` rather than `@r0`). Loads stay
  in registers only until the next store or call, else they move past it.
- **Loads scheduled above `sts.l pr,@-r15`** (and the `r14` push) come from pointer-typed parameters: an `int`
  parameter used as an address keeps no argument base in alias analysis, so sched2 cannot move its loads above the
  prologue stores. Declare it `void *` or a struct pointer (SSSProcess `oslift.py` tries both).
  A parameter that is also compared with `<`/`>` stays `int`: as a pointer the test turns unsigned (`cmp/hi`, and
  `p > 0` becomes `tst`). MMI3GApplication's `hmioslift.py` matched about 200 leaves this way that `int`
  parameters had missed (`mov.l @(44,r4),r0` between the `r14` and `pr` pushes).
- **`swap.b` and `swap.b; swap.w; swap.b`** are QNX's `ENDIAN_RET16`/`ENDIAN_RET32` (`<sh/cpuinline.h>`), inline
  asm with the value tied to the output (`"=r"(r) : "0"(x)`); a C rotate `(x << 8) | (x >> 8)` gives shifts and
  an `or` under GCC 3.4.
- **SH4 `-m4` float code**: the default mode is double precision, so single-precision arithmetic is wrapped in
  `lds.l @r1+,fpscr` switches through `__fpscr_values` (an import of libc), and float constants, `0.0f` included,
  come from the literal pool by `mova L,r0; fmov @r0+,frN` (no `fldi0`). Float arguments go to `fr5`, `fr4`,
  `fr7`, `fr6` (each pair swapped, little endian), the float return in `fr0`.
- **`mov #8,r0; mov.w @(r0,r14),rN`** after two pushes is a fifth parameter declared `short` (an `int` one is read
  with `mov.l @(8,r14)`); in frameless code the same slot is `@(d,r15)` past the pushes.
- **A call followed only by the epilogue that stays `jsr` + `rts`** instead of a `jmp` tail call has no known callee
  decl (`sh_function_ok_for_sibcall` wants one): call through a pointer value, `(fp = f)(a)`.
- **An inlined helper's `== 0` test of a `&local` argument** folds away only in RTL, after fold has paired the
  `||` operands around it: `a == 0 || b == 0 || p == 0 || c == 0 || d == 0` with `p = &local` gives one `or` of
  the `a`/`b` setccs and separate branches for `c` and `d` (SSSProcess `SAIPDevData_InitDevices`).
- **Lifting GCC 3.4 `-O0` code statement by statement**: every value goes through its frame slot, so a mechanical
  lift of each store matches once the control flow and slot layout are right (SSSProcess `srec/`). Locals take
  slots ascending in declaration order after the parameters (arrays 4-aligned, shorts 2-aligned); the return
  value pseudo and switch temps get spill slots after them. A field load `@(d,rN)` is a struct member
  (`((struct s *)p)->f`); `int`/`char *` arithmetic gives a separate `add`. A conditional branch straight to its
  target is a structured `if`; `bf skip; bra L` is `if (c) goto L`; a backward conditional branch is a do-while and
  a top-test loop is `L: if (c) { ...; goto L; }`. `return a && b` sets a temp to 0, then 1, then loads it.
  `p->f = g()` loads `p` into r8 before the call; `*p = g()` and a callee returning `unsigned short` call first.
  Switch dispatch is a compare tree or a bit test (`1 << v & mask` after `(unsigned)v > max`); a tree with
  `cmp/hi`/`cmp/hs` range tests switches on `(unsigned)v`. `mov #0; sub` is `x * -1` (`0 - x` and `-x` give `neg`),
  `add rN,rN` is `x * 2`, `mul.l` by a negative constant before an `add` is `p + i * -8` (a pointer minus an index
  shifts and subtracts). `add #4; add #2` on the frame pointer is `(int)&v4 + 2` (`&v4[2]` folds), and `add #16;
  mov.l @rN` is `*(int *)(p + 16)` where a struct field gives `@(16,rN)`. A store through a register followed by a
  load of the same operand is a chained `v = p->f = g()`. Operands go in the order their first load appears, not
  the order of the instruction that finishes them. Word copies from a `.rodata` string into a frame slot
  (`mov.l @r7,r1; mov.l @(4,r7),r2; mov.l r1,@r3; ...`, then a `mov.w`/`mov.b` tail) are `char buf[18] =
  "literal";` (the literal goes to `.rodata`, so the source takes a `.rodata=` address); after an early return the
  arrays and every later local sit in a nested block. A store whose value register is stored again without a
  reload is `*q = p->f = x`. Even at `-O0` a conditional branch to a `bra` is redirected to its target, so a
  branch out of a then-arm can land on the arm's final `goto` destination, and an out-of-range one takes a nearby
  `bra` to the same place as a trampoline (`bt skip; bra L` is then a plain structured `if`). `lhs = c ? x : y`
  saves the address of a non-trivial `lhs` in a temp slot, writes the arms to a second temp and stores it last;
  temps sit above every declared local and are reached with `mov #64,rN; add r14,rN` where a local is reached
  with `mov r14,rN; add #64,rN` (also the return-value slot, and a `register` local). `p[-6].f` keeps its `add
  #-24` before `@(4,rN)`, and `p->f = v = 0` loads `p` before the store to `v` and reloads the constant.
  A load copied to a second register (`mov.l @r2,r1; mov r1,r3; add #1,r1; mov.l r1,@r2`) whose copy is stored
  later is a post-increment `*q = v++`; `add #8; mov.l @(4,rN)` is `*(int *)(x + 8 + 4)` on an `int` sum (a
  pointer-typed `x` folds both into `@(12,rN)`). `return c ? x : k;` writes the arms to a temp after the
  return-value slot (a constant arm through `r3`) and copies it over; `if (c) v = x; else v = k; return v;` puts
  `v` among the locals. `tools/o0lift.py` does all of this but the `return c ? x : k` temp.
- **A byte loaded into a third register at 2.95 `-O0`** (`mov.b @r1,r3; mov r3,r2; mov r2,r1; add r3,r1` for a
  `short` table index): the source dereferences the array name, `isdigit(*ent->d_name)`; `ent->d_name[0]` loads into
  the address register (`mov.b @r2,r1; mov r1,r2; add r2,r1`, checkFreeMem).
- **A call result stored straight from `r0` at 2.95 `-O0`** where ours copies it to `r1` first: the variable is not
  `void *`; `void *p = malloc(n)` adds the `mov r0,r1`, `char *p` does not (MMI3GPerfLoad).
- **A conditional branch to an unconditional `bra` at 2.95 `-O0`** at a loop test: the loop condition is an `&&`,
  `while (!found && (ent = readdir(dir)) != NULL)`, whose false label jumps on to the loop exit (checkFreeMem).
- **Large field offset in r0**: `mov.w #off,r0; mov.l @(r0,rP),rN` repeated per use, where ours splits the offset
  into `add #K; mov.l @(d,rN)`, is an index the front end could not fold: `int k = 37; ((T **)p)[k]`. The address
  stays reg+reg and reload rematerialises the constant at each use (nv_h264p_nbr_nonaff.cc).
- **Frame address built in the load's destination**: `mov r14,r4; add #84,r4; mov.l @r4,r4` in GCC 2.95.3 SH4 comes
  from `global.c:set_preference` after an earlier combine-deleted branch shifts `REG_BASIC_BLOCK` (see the
  `OPTIMIZE_MODE_SWITCHING` rule above), not from reload. To keep an `&local` pointer in a callee-saved register for a
  subsequent read (`add #4,r8` then `@(12,r8)` instead of `@(40,r14)`), assign it in the call argument `(pval = &val)`
  and read through `pval`. To get `mov.w @r1,r6; extu.w r6,r6` into an argument register instead of loading through a
  temp, copy through a local `unsigned short f = *(unsigned short *)p;` (`SUBREG_PROMOTED_VAR_P`) (iofs-pfs
  `pfs_get_object_info`).
- **Field read through `add #N` where ours indexes**: objdump prints `#imm` operands in decimal and the `! N`
  pool comments of `mov.w`/`mov.l` in hex. An original `add #81,r2; mov.b @r2,r0` against our `mov.w 0x81,r0;
  mov.b @(r0,r4)` is the field at 0x51 misread as 0x81 (nvma_mixer_submit.cc).
- **Library inline called out of line in one place only**: GCC 3.3's tree inliner counts the statements inlined
  under one top-level call (`inlined_stmts`, reset when it returns to the caller) and past `max-inline-insns` (600)
  refuses callees above `min-inline-insns`. A second `basic_string` member whose lock/unlock and `~allocator` are
  calls while the first's are inline is one inlined constructor of a struct holding both, each string in a wrapper
  class (`struct S { S() {} std::string s; };`) for the extra nesting; `--param max-inline-slope` sweeps confirm the
  mechanism (io-media-nvidia `nv_desc_service_on.cc`).
- **Arms joining one insn later**: two arms calling one inline where the original keeps a base address set-up in
  each arm before the `bra` into the shared tail (ours cross-jumps it) compute that base before the arm's own load:
  pass the base as an inline parameter ahead of the loaded value, `f(&s->hdr.f, s->x1d0)`, not a member function
  that takes only the value (nv_mpa_src_time.cc).
- **Zero stores alternating between two registers**: a stack struct zeroed with one register for the words at
  `8k` and another for those at `8k + 4` (the last odd word too) is `__builtin_memset(this, 0, n)` from offset 0:
  SH4 clears by pieces in DImode, and flow2 deletes the piece words that later stores overwrite (the first field).
  That first field's store issued before the zeros, not after, needs a type unlike the other stores (`long idx`
  against `int` fields; nv_h264_dpb_output.cc).
- **Loop counter in a later register with a copy to r0**: an index the original keeps in r6 and copies out (`mov
  r6,r0; add r0,r0`) where ours keeps it in r0 (global alloc's preference from the tied return) is one variable shared
  with another loop whose index cannot be r0 (it is live across an `@(r0,rN)` load): declare it once at function
  scope for those loops only. A field the loops compare against (`k->pic`) read inside the loop test, not copied to a
  local first, gives its hoisted load the register the original uses (nv_h264_decode_c_refidx.cc).
- **Return constant loaded above a loop's exit branch**: `mov.l =K,r0; bf top` in the latch where ours falls into
  the `return K` block is ce3 (IF-CASE-1) hoisting that block, which needs it to end in a jump: the search loop's
  hit leaves with `goto found;` to a `return f(...)` written after `return K;`. `-fno-gcse` then lets the call
  there reuse the loop's hoisted callee register (dvd_css_disc_key.cc).
- **A shared `return K` block that sits inside a loop**: loop.c (`find_and_verify_loops`) moves the arm of `if (c)
  return K;` out of its loop to the end of the function, and crossjumping keeps the copy with the highest block
  index, so the merged block lands at the end. Kept in the loop between the store arm and the latch (`bt ret; ...;
  bra latch; ret: bra epilogue; mov #K,r0`), every loop's test is an else arm: `if (n < max) { ... } else return K;`.
  Only the arm after a conditional jump moves, not the one after the then-arm's `bra` (Base64_Encode, 25 to 0).
- **A found exit that falls into the SjLj return label behind the exception-spec code**: a `throw()` function's
  `__cxa_call_unexpected` block ends the body, so a found block placed after it at rnreg time (registers ticked
  after the landing pads) was written inside its loop (`if (hit) { *off = start + o; return 0; }`), where loop.c
  moves it to the end; the `else` arm keeps its own copy after the `if`, which crossjumping merges. The loop then
  must not end its then-arm: cse follows a jump only to a label preceded by a barrier, and a NOTE_INSN_LOOP_END
  right before the `else` label stops it, so the else test lost the shared `0xffff` and combine made it `extu.w`.
  One loop exit as `break` to a `return K;` after the loop puts a barrier there (`nv_pgci_ut.cc`
  `pgc_offset`, 6 to 0 after 9 rounds of register dummies).
- **A loop's first test scheduled among the prologue pushes** (`mov.l r8,@-r15; tst r5,r5; mov.l r9,@-r15 ...;
  bt.s; mov r15,r14`, where ours tests after `add #-N,r15`): sched-deps makes the insn after a NOTE_INSN_LOOP_BEG a
  barrier, so a do-while or `for` whose body starts with that test keeps it below the prologue. The original's loop
  has no loop notes: a `goto top` loop (`top: ... if (in) goto top;`). It also moved the parameter registers into
  place (sml_b64Encode).
- **Two tests merged into one `bf` to the same target**: crossjumping counts a conditional jump as one insn, so two
  blocks that each end in a jump to the same label (or its reverse) merge on that jump alone under `-Os`. An
  `__asm__ volatile ("");` before one of the `goto`s keeps that block apart (AT_Process).
- **An empty asm in a delay slot**: dbr fills a slot with any insn, including an empty `__asm__`, so a scored draft
  can have a following `bra` land in a `jsr` slot. Read the output around every asm before trusting a count
  (bt_l2chCfg).
- **Block-local registers shifted along r1..r7**: regrename takes the blocks in insn order and each fresh chain
  the free register with the oldest tick, so a failure block that the original renames to the lowest register
  (and the success block's chains one step later) comes before the success path in the insn stream: `if (a && b)
  goto ok; err = 3; } error = err; return 0; ok: ...; return 1;` (nvma_rgb_surf_map.cc). The same holds for a
  loop's exit block, which goes after an `if (0) { bad: ...; fail: return 0; }` placed ahead of it
  (park/utf8_to_utf16.c).
  A loop whose first block after a read call renames to a higher register than ours (r4 against r1, the
  character tests further on taking r1/r3) had its body ahead of the read in insn order: a `while (--n != 0 &&
  read(s, &c) >= 0)` loop, which `expand_end_loop` rotates so the test sits at the bottom, not `for (;;)` with
  the two tests as `break`s (io-media-nvidia `nv_file_stream_rd_line.cc`, 18 to 0).
  When no order of the draft's blocks gives the original's picks, replay the ticks over every block order and
  also with a chain left out: a call address that stays in r0 without a rename (an `int` callee whose result is
  ignored, with no call-saved register free) takes no tick. Two chains of one block both renamed into r0 put that
  block first (the first rename keeps tick 0). The order that fitted ran the switch, its arms, the count block
  and then the call and tests of the loop head: `while (NV_SUCCEEDED(r = Sync()) && (code = p->code) != A &&
  code != B) { switch ... }`, which `expand_end_loop` rotates, with an `int` Skip (io-media-nvidia
  `nv_ps_stream_parse.cc`, 18 to 0; the replay is `out/wip/unpark-iom-h8/rnpsp.py`).
  In SjLj C++ with an exception spec, a replay that needs an exit block renamed after the landing-pad and
  `__cxa_call_unexpected` blocks means it sat behind the spec's failure code at rnreg time, where only loop.c puts
  it: an in-loop `{ ...; return 0; }` block moved to the barrier after that code (`nv_pgci_pgc_offset.cc`, parked).
  `out/wip/unpark-iom-h9/rno.py` builds that replay from the `-da -dp` dumps of any single-function draft
  (flow2 RTL for liveness, rnreg for the chains, the insn uids for the original's picks) and sorts each differing
  chain into busy (a different register before regrename: fix local-alloc or reload, not the order), tick (an
  order or earlier-pick difference) or not renamed. A chain the original never renamed although ours does can sit
  in a store that crossjumping (flow2, before regrename) shared between two arms: that store is its own block, so
  its registers are the pre-rename ones and both arms must agree on them before regrename
  (io-media-nvidia `nv_vplay_span.cc`, still parked). Give both arms the same pinned locals for the store,
  `register T s __asm__("r1") = ...; register T *p __asm__("r0") = end; __asm__("" : "+r" (s)); *p = s;`: without
  the asm, cse and combine put the value back in its pseudo and the pin is gone. Any other value the original keeps
  in its pre-rename register can be held the same way (an asm-used pinned local is never renamed), which also
  takes it out of the tick order (44 to 8 there). When a chain the final code doesn't show (a reload copy that
  the copy propagation after regrename deletes) leaves the ticks wrong for a later block, pin that block's values
  to the original's registers the same way (to 2 there). The cost: sched2 issues each such asm in a slot of its
  own (SH-4 issues two insns a cycle), which can push a neighbour one slot later.
  A call address the original keeps in `r0` (`jsr @r0`) while ours is renamed and shifts every later pick: call
  through `register void (*k)(T *) __asm__ ("r0") = fn; __asm__ ("" : "+r" (k)); k(a);` right before the call
  (io-media-nvidia `nv_gr_init.cc`, 21 to 11, all registers then the original's). Set it after the block's last
  `@(r0,rN)` store, or reload has no `r0` left and the compile fails.
  An asm that only reads a value (`__asm__ ("" : : "z" (zz))`) has no outputs, so GCC treats it as volatile and
  sched2 as a barrier: nothing below it moves above it. To keep a pinned register live without a barrier, give the
  asm an in-out operand on a value of the block that is loaded before it and used after (the vtable pointer of the
  coming call), not on the call's argument, whose move then waits for the asm's cycle (`nv_vp1_dxva2_open.cc`).
  To find which unseen chain is missing, replay with one extra tick injected at a block's start, for each block
  and register (`out/wip/unpark-hp2/inj.py`): in `nv_vplay_span.cc` an r2 tick before the `a == 5` block gave all
  its picks. Then look for a chain in an earlier block that could take that register. A plain local laundered by
  `__asm__("" : "+r" (x))` stays a renamable chain, because only asm operands that were hard registers at expand
  time are fixed. A pseudo that local-alloc already put in the wanted register can never be renamed into it.
  The same rotation took `nv_ps_stream_mpeg1_header.cc`'s `for (;;)` stuffing loop with a `break` from 165 to
  93, and a long plateau walk from there (two `__builtin_expect`s dropped, 38) and `if (ok) x = off; else x = 0;`
  for `x = ok ? off : 0` matched it. Two details of GCC 3.3's regrename.c for such replays: `do_replace` leaves the REG_DEAD notes naming the
  old register, so a chain's new register counts as live from its def to the end of the block for every chain
  of that block renamed after it (those that close earlier); and a chain in r0 whose call writes r0 gets no
  REG_DEAD before the call marks it caller-save, so a call address tied to r0 can only move to a free call-saved
  register.
  Renames that differ in several later blocks at once can all come from one shared tail written in the wrong
  place: list the picks from `-dn` with a running tick per register and find the block order that gives the
  original's picks. The `goto out` notify tail placed inside the first `if` arm that reaches it (`Done(); out:
  notify(this, 0); return 1; }`), not at the end of the function, renamed its call address first and fixed five
  blocks after it; bbro still lays the code out the same (io-media-nvidia `nv_ts_process.cc`, 12 to 0).
  The `if`/`else` arms swap the same way: a call address the original renames to r9 where ours takes r8 (both
  untouched, so the lower number wins) had the other arm, whose own call address took r8, renamed first; write it
  as `if (!a || !b) { other arm } else { this arm }` (io-media-nvidia `mp4_rd_init.cc`, 12 to 0 with
  `-fno-strict-aliasing`, under which the frame load of a local waits for the struct stores written before it,
  so its store order follows the source).
  An `else if` error arm counts too, and the swap moves renames as far as a SjLj landing pad at the end: `else if
  (__builtin_expect(k == 1, 1)) { c.type = 35; } else return err;` where the draft had the `!= 1` error arm first
  (io-media-nvidia `nv_dev_fwd13.cc`, 14 to 0; without the expect 37). An arm-swap mutation in a generic sweep
  found it after many rounds of hand shapes had not.
  The opposite case: identical failure sibcalls (`return fail(t->get()->core(), r);`) where the original
  recomputes a base (`this + 0x33c`) after a call that ours keeps live from the entry are written out per site,
  not shared through `goto fail` (io-media-nvidia `nv_vplay_load.cc`, 53 to 0).
  When only a register differs in a store just before a jump to the shared fail block (`mov #2,r8` against
  our `r1`), give that arm its own copy of the tail (`nvma_error = 2; free(v); return 0;`): crossjump still merges
  it, but the rename pass then picks the original's register (io-media-nvidia `nvma_vip_alloc.cc`, 2 to 0).
  A shared fail block whose argument the original keeps in r0 from several calls: each call's result in its own
  local, copied into one r0-pinned `r` only on the failure path (`int r2 = f(); if (NV_FAILED(r2)) { r = r2; goto
  fail; }`), and an `out:` tail that sets the shared `ret` and jumps back to `return ret` (`mov #1,r1` before
  the `mov r1,r0` exit) instead of returning its own constant (io-media-nvidia `nv_ps_src_process.cc`, 77 to 0).
  The candidates exclude the chain's own register, every register live inside it and, for a chain still open at a
  call, every call-used one. A call address in r0 before regrename (local-alloc ties a single-use address load to
  the call's r0 result) is still open at the call, so it only moves to a free call-saved register (oldest tick) and
  stays r0 only when none is free; an address chain in r1-r7 dies at the call and can take any free register by
  tick, r0 included. A `jsr @r0` where ours renames to the one free call-saved register (r11) keeps r0 when that
  register is busy over the call: `register int k __asm__ ("r11"); __asm__ ("" : "=r" (k));` before the call and
  `__asm__ volatile ("" : : "r" (k));` after it, both inside the cold arm, emit nothing and leave no candidate
  (io-media-nvidia `nv_ts_put_audio.cc`, 2 to 0). Restarting the chain outside r0 instead (a `void`-typed alias of
  the callee) renames it into r0 and moves r0's tick for every later block; a `"+z"` launder of the address keeps
  r0 but costs the load its scheduling priority, since an asm consumer has dependence cost 0 (`insn_cost`), so
  sched2 no longer issues the address load first.
  The reverse, a `jsr` through a call-saved register where ours uses a scratch one (and a neighbouring chain
  the other way round), is a callee whose result is ignored but not `void`: declare its real return type
  (`NvHmsf &Set(...)`, io-media-nvidia `nv_vplay_sel.cc`).
  An empty then-arm, `if (err == 1002) ; else { trace; r = X; }` for `if (err != 1002) { ... }`, also reorders
  the pre-bbro blocks with the same final layout: it fixed a whole trace block's renames
  (`park/nedl_worker_idle.cc`, 220 to 192).
- **Scratch register skipped for an address chain**: a block-local chain renamed to a later register than the
  original's although an older-tick one looks free is blocked by a value live across its range (a `this +
  0x1fc` base loaded between the chain's def and its store). Store the fields that need no load first, so the
  chain closes before the base is set: `t.p0.x = 0; t.p0.y = 0;` ahead of `t.p1.x = self->lines;`
  (io-media-nvidia frame done, see its park entry).
- **Field copies issued in another order**: three pointer fields copied into a stack struct whose loads and stores
  sched2 issues last-first in the original take `long` fields with casts at the stores (`ev.bufs[i] =
  (long)c->buf`), which the original's alias sets kept apart from the `void *` loads (nv_h264p_ev_picture.cc).
- **Rename candidates that tell what crossed a call**: a store base (`this + 64`) the original renames into a
  call-saved register with an older tick than the free scratch ones was live across a call: take it before the
  call (`int *p = (int *)((char *)this + 64); lbn = f(); p[10] = lbn;`). A callee chain that then skips a register
  with tick 0 for a higher one with the same tick had the lower one busy: there `this` was still live, which an
  `__asm__ volatile ("" : : "r" (this));` after the stores gives (nv_ats_look.cc).
- **Cross-block base one register too high**: a base pseudo global-allocated to r2 because a block-local constant
  (a zero stored to an address-taken local) took r1 first in local-alloc: give the constant a hard register,
  `register u32 z __asm__("r3") = 0; u32 n = z;`, and regrename sorts the rest (mp4_edit_list_size.c).
- **64-bit value in a pair the global allocator wouldn't pick**: a `long long` compared twice across blocks that
  the original keeps in r5:r6 (loads reordered around it) where global gives r1:r2 is a hard-register local:
  `register unsigned long long p __asm__("r5") = pos; if (p == end) ...; if (p > end)` (nv_asf_parser_data.cc).
- **Two block-local values with swapped call-saved registers**: when a value set in one block keeps its own
  register but its partner's swaps, try declaring the partner at its first use instead of at the top of a nested
  block, and dropping single-use temporaries (`buf += *len + 4; u32 k = ...;` rather than `{ u32 s = ...; u32 k =
  ...; buf += s + 4; }`): pseudo order sets local-alloc's tie order (mp4_media_avc_config.cc).
- **Two flag tests ORed into `movt`/`or`**: `if (a != 0 && b != 0)` whose arms both return folds into a store-flag
  `or` the original doesn't have; nested `if (a != 0) { if (b != 0) { ... } } return 0;` keeps two branches
  (nv_ats_audio.cc). A tail call the original doesn't make goes away with `r = f(); return r;` after a
  `mode = 3; if (...) mode = 2;` select, and an empty asm use of a base-class cast of `this` after a call swaps
  `this` and a cached field between two call-saved registers (nv_ats_seek.cc).
- **Call result copied out of r0 before its tests**: an original that moves a call's result to another scratch
  register (`mov r0,r7`), compares there and moves it back to r0 to return wants a hard-register local for that
  result, used by the tests and the return: `register int s __asm__("r7") = f(); r = s; if (s != X) return s;`
  (nv_asf_parser_skip.cc).
- **Tested value in an argument register**: a flag loaded and tested in r6 (or r7) where ours renames it into a
  scratch register, with a call in the taken arm that sets r4/r5 only, is that call's next argument: the
  callee takes it (`sink->notify(0, c->pend0)`), local-alloc ties the load to r6, and regrename keeps it there
  (`nv_h264_pending.cc`).
- **Register copy ahead of a test, used by one arm**: `mov r3,r7` right after a flag load from `r3`'s struct, with
  one arm's loop addressing through `r7` and the other arm through `r3`, is a pointer local assigned after the
  load (`int m = x->dim.mbaff; fz_idim *dm = &x->dim; if (m) { ... dm->width ... }`): cse turns it into a copy of
  the load's base, and `-fno-gcse` keeps cprop from merging the two (`nv_h264_slice_mbinit.cc`).
- **Indexed load base in r0**: `@(r0,rI)` with the base pointer in r0 and the index elsewhere, where ours puts the
  index in r0 and copies the base, is a base pseudo without REG_POINTER: regclass gives a pointer-typed pseudo the
  base class and the other operand R0's index class. gcse's PRE reaching registers have no pointer flag, so under
  `-fno-gcse` the same comes from an integer local, `unsigned long d = (unsigned long)p->data; ((unsigned char
  *)d)[i]`, assigned where gcse would have loaded it (`nv_h264_bsp_more_data.cc`).
- **Two-byte big-endian store of a halfword field**: `p[0] = a[j] >> 8; p[1] = a[j];` loads the halfword twice;
  an original with one load and `extu.w` wants `u16 v = a[j]; p[0] = v >> 8; p[1] = v;` (mp4_track_dec_config.cc).
- **Spill reload issued before a constant after a call**: two ready insns tied on priority (a spill-slot reload and
  a rematerialised `mov #12`) where ours issues the reload first: rank_for_schedule then counts forward dependences,
  and a normal call makes every pending read depend on it. A `const`/`pure` callee only flushes writes, so the
  reload loses that dependence and the constant goes first (`__attribute__((const))` on a colour converter,
  nv_spu_render_fill_pal.cc). `-fsched-verbose=5` with `-dR` shows each insn's priority and dependents.
- **Loop bound loaded before an index's zero**: a preheader that sets the hoisted bound (`mov #15`) ahead of a second
  counter's `mov #0`, where ours inits the counter first, is that counter as a giv of the loop variable (`s0[i * 3]`):
  loop.c emits hoisted invariants before strength reduction's giv inits, while a counter of its own (`k += 3`) keeps its
  source init ahead of them (nv_spu_palette.cc).
- **Loop invariant copies spilled per use site (GCC 3.3 `-O`)**: two stack copies of one address (`r + 64`, one
  for some calls and one for others) and a third recomputed in the loop (`mov r10,r8` before an `if`, `add #64,r8`
  after it) are loop.c hoisting the computations cse left apart, and an inline helper whose parameter copy is set
  each pass (`hglTextureSetup(r, smooth)` around the `if (smooth)` calls and the ones after it). An element offset
  shared by two calls but recomputed for a third (`i << 4` kept in `r8`, then `mov r11,r2; shld`) is a local
  (`k = i * sizeof *p;` with `(T *)(k + (int)m->parts)`, the integer sum adding into `k`'s register) plus a
  pointer local for the third (`p = &m->parts[i];`), with the counter pinned (`register int i __asm__("r11")`) so
  cse does not reuse `k` there (hglDrawMesh).
- **Byte range test before a `switch`**: `add #-9; extu.b; cmp/hi` then the switch's own `cmp/hi` on the full
  value is an `unsigned char` variable tested `c >= 9 && c <= 12` before `switch (c)`. A failure test `cmp/ge;
  movt; neg; tst rM,rOk; bf` is `ok &= mask(a >= b); if (!ok)` with `mask` an inline `return -c;`; in one
  expression fold turns it back into `!ok | (a < b)`, and inside `!(...)` the `and` stays separate
  (A2DGPath_appendData).
- **A loop with its step in the `bt.s` slot and the inverse step after the exit** (`cmp/ge r2,r1; bt.s .-2; add
  #30,r2`, then `add #-30,r2` in the `rts` slot): reorg filled the slot from the loop's own target and compensated on
  the fall-through. The loop has its test at the top and is not rotated: `for (;;) { if (n < i) break; i += 30; }`
  with the bound read into a local first (`int n = f->len;`); a `while` gives a guard plus a rotated loop, and reading
  the member in the test loads it through another register (vdev-flexgps `GpsNormalizer::checkFrameLength`).
- **An `int` kept across a call as raw bits** (`lds r0,fpul` before the `jsr`, `fsts fpul,fr12` in its slot, `flds;
  float` after it): the conversion happens after the call, so the call result is read into a local first: `int deg
  = p->dec(2); float min = p->floatValue(); lat = deg + min * k;`. Written as `deg + p->floatValue() * k` the
  `float` comes before the call (vdev-flexgps `GpsNormalizer::parseGga`).
- **Per-case constants of a tail-duplicated `switch` in rotated registers** (each case's `mov #K,rN` and store a
  register off from the original's, the rest identical): the case labels are in another source order. Sweep the
  orders with `default` included; `parseGga` matched with `default:` first.
- **A clamp stored in both arms** (`cmp/gt; bf` to a store of the value, the other arm storing the constant) where a
  local clamp gives one store: the member is assigned and then clamped in place, `m = p->longValue(); if (m > 12) m
  = 12;`. The local or if/else forms also change which callee address is kept in a callee-saved register (vdev-flexgps
  `GpsNormalizer::parseSatCount`).
- **Constant loop bound kept in a register**: `mov #9,r9` with the loop's entry test `cmp/ge r9,r8` left in and the
  count converted with `lds r9,fpul; float` (not a `9.0f` literal), after the `fpscr` switch, is `n = 9;
  __asm__ ("" : "+r" (n));`: a pinned `n` gives the same code but its `lds` lands ahead of the `fpscr` switch
  (HWGDrawable_blurShadow).
- **Comparisons kept as separate branches (GCC 3.3 `-O`)**: `cmp/pl; bf; cmp/ge r0,r8; bt` for `end > 0 && start
  < w` where ours ands them with `movt` is the second test as an inline helper's result (fold_truthop only merges
  plain comparisons); the helper's own comparison picks the branch: `!hwgNotLess(start, w)` with `return a >= b;`
  gives `cmp/ge; bt`, `hwgLess` gives `cmp/gt; bf`. `movt; neg rK,r1; mov r1,rK; add #2,rK` with the flag in the
  result's register is `k = !flag; k = 2 - k;` (one expression folds to `negc`), HWGDrawable_fadeStops.
- **Indirect call through `r0`**: `mov.l @(36,r5),r0; ...; jsr @r0` with the argument in `r1`, where ours
  local-allocates the function to `r1` and pushes the argument to `r2`, is a function-pointer local pinned to `r0`
  (`register void (*f)(int, void *) __asm__("r0") = s->vg->release;`, hgeglSurfaceRemove).
- **Pinned loop bound set right before the loop**: a `mov #9,r6` the original issues after the counter's `mov #0`
  with no entry test is a hard-register bound (`register int n __asm__("r6")`) assigned next to a `do { } while
  (i <= n);`: initialised at its declaration the `mov` stays there, and in a `for` init cse does not fold the
  hard register, so the entry test stays (hgTargetManagerBind).
- **Loop result copied out at the exit**: an exit block `mov r7,r1; bra` (`i = j`) that ours drops by coalescing
  the two is the walk variable initialised before the test that guards the loop (`int j = c, i;`), so both live
  at once. A result the original builds in the parameter's register (`mov r5,r2` at entry, `sub r1,r2; add #1,r2;
  mov r2,r0`) is `c -= i; return c + 1;`, and a value set in the arm that skips the loop (`if (t != 1) i = c; else
  { ... }`) gets a register that the test block's local-alloc constants don't take (nv_pgc_angle_index.cc).
- **Switch whose range check jumps straight to the return with the error code preloaded**: the original's
  `mov.l K,r0` sits before the range `bt` and the return block comes right after the jump table. That is an explicit
  range test ahead of the switch whose arm ce3 speculates into the test block, with the shared return as a label
  inside the switch so it is laid out first: `if ((unsigned)state > 5) { r = K; goto out; } switch (state) { case 0:
  default: return K; out: return r; case 1: ... }`. Exits through `goto out` also keep the result in r0
  (nv_asf_parser_process.cc).
- **64-bit quotient stored through an index**: `entries[m] = (bv + off) / size;` schedules the `entries + m * 4`
  address ahead of the `addc`; a 64-bit local for the sum, `unsigned long long v = bv + off; entries[m] = v /
  size;`, gives the original's order. The `-1` test there wanted the arms flipped (`if (off != -1) ... else
  entries[m] = 0;`) for the zero's register, and `interval = ...; count = 0;` in that order (nv_asf_index_build.cc).
- **Clamp constant in its own register**: a clip whose `cmp/ge` reads a `1` loaded into another register than the
  result's `r = 1` (both loads present) compares against a local declared ahead of the computation (`int one = 1;
  ... int pre = 1; if (v >= one) { pre = v; ... }`); `ga_clip(1, ...)` or `v >= pre` share one register. An address
  sum built in the index's register (`add rC,rI` after `add rI,rI`) is the index written first, `(T *)(ctx * 2 +
  (long)c)`, with a `const` index parameter for the copy (nv_h264_cabac_init_one.cc).
- **One base copied into two loop pointers**: a parameter copied into two callee-saved registers that a loop steps
  by the same amount (`add #8,r11; add #8,r12`, each plus its own field offset inside the body), where ours keeps one
  induction offset, is `-freduce-all-givs` in the file's flags: loop.c reduces each giv on its own instead of
  deriving one from the other (nv_h264_flush_pending.cc).
- **Zero in a parameter's register after its store**: a zero the original builds in a parameter's register right
  after storing that parameter (`mov.l r5,@r4; mov #0,r5`) is the parameter reused as the zero: `c->mode = mode;
  mode = 0;` with `mode` in every later zero use. A separate `z`, `z` set after the store or a hard-register `z`
  lands elsewhere (nv_video_cfg.cc, which also needed `const int h` for its stack argument's load).
- **One inlined copy of a lazy init storing in another order**: field stores of an inlined singleton init that match
  in one caller's copy but not another's (a call-site store or another call nearby) come from a constructor, not
  member assignments: `new (&obj, place()) Init;` with an init list and a `const` field (`nv_spy_listener_run.cc`).
- **Loop blocks one frequency round off**: a `continue` gets PRED_CONTINUE, which overrides the loop-exit heuristic,
  so bb-reorder's threshold rounds split the body differently. The same `movt`/`or`, `cmp/pl` test written without
  `continue`, as `if ((a || npkt == NULL) && npkt == NULL) { ... }`, moved a whole allocate block inline
  (mlb_tx_thread).
- **A switch-case branch whose slot dbr fills from the target**: the branch was predicted taken. A `goto` out of
  the case puts PRED_GOTO (not taken) on it; `continue` puts PRED_CONTINUE (taken). When the goto target is not a
  loop's continue point, wrap the statements up to that label in `do { ... } while (0);` and `continue` there
  (obex_chInput: case 0's `goto next`, `next:` right after the `while (0)`).
- **A regrename block order that wants an `else` arm after the shared tail**: when rnsim's `--search` fits every
  pick by moving the fall-through tail's block ahead of the last `else` arm, write that arm after the tail. `else
  goto L;` with `L:` after the tail's `return` gets the order but also PRED_GOTO, which shifts block frequencies
  and with them greg's priority order (two pseudos with equal refs swapped). `do { if ... else if ... else break;
  tail; return ...; } while (0); arm` gives the same order with the draft's frequencies (io-media-nvidia
  `nv_ats_speed.cc`, 9 to 0; a full expect sweep over the `goto` form stayed at 28).
- **Spill slots of a big loop in the wrong order**: hoisted invariants and loop copies take slots in pseudo order, so a
  local declared in an inner block (`} else { unsigned len, niov; ...`) slots after invariants that were numbered
  before it. A wait loop as `for (;;) { ret = f(); if (ret == 0) { ... } else { ...; break; } }` and `ret != 0`
  tested first number the pseudos differently. `while ((ret = f()) == 0)` also changes which constants loop.c
  hoists. An inverted `if (call == -1) { if (errno == E) ... else ... } else { ...; break; }` retry loop fixed the
  frame size (mlb_tx_thread).
- **Out-parameter loaded ahead of the stores**: a pointer returned through `&local` that the original loads from its
  frame slot before an unrelated `x->flags |= 1` (ours loads it at its use) is the upstream cast copy
  `rec = (T *)movie;` written before the stores (`mp4_media_dref.cc`, MP4AddMediaDataReference's `movieRecord`).
- **Sign flag kept as a value**: `mov #-31; not; shld; tst` before a branch, where every spelling of `r >= 0` gives
  `cmp/pz` (combine folds the constant, the shift and the test, three insns), is the shift result behind an empty
  asm: `int t = (unsigned)~r >> 31; __asm__ ("" : "+r" (t)); return t;` in the inline test (`nv_conn_write.cc`).
- **`bra` into the middle of another path's tail**: a return path that loads its value and jumps to another
  path's store of the return slot is crossjumping, so a `-fno-crossjumping` in a parked file's flags is suspect
  even when it keeps other tails apart; with it dropped, those other tails needed source fixes elsewhere
  (`nv_conn_write.cc`).
- **`shld #-31` sign value stored as a zero**: `mov #-31; shld; tst; bf` followed by a store of that same register
  where the source stores the constant 0 is an inlined `if (r < 0) return r; f->mode = 0; return 0;`. cse reuses
  the known-zero sign value for the 0, which keeps combine from folding to `cmp/pz`; the single-exit form
  `if (r >= 0) { f->mode = mode; r = 0; } return r;` gets jump-threaded instead (`nv_file_stdio_read.cc`).
  A `shld` sign test of a later result can also come from the inline `NV_FAILED` on an earlier test, whose `-31`
  cse carries over: a draft with a plain `err < 0` there and asm uses stacked by sweeps sat at 15, while the
  plain form with `NV_FAILED` on both tests matched (io-media-nvidia `nvdec_base2_assign.cc`).
- **Live-length crossover via nested `do { } while (0)` (GCC 2.95 `-O2`)**: when two variables both appear in a block
  and the one with fewer refs (`r_a < r_b`) has a shorter live length (`L_a < L_b`), wrapping that block in deeply
  nested `do { } while (0)` blocks adds the same `+K` to both ref counts until `(r_a + K)/L_a > (r_b + K)/L_b`,
  swapping their `global_alloc` priority without adding scheduling barriers inside the block (`MmSetInputPosition`).
- **Ignored callee return type affects `r0` scheduling (GCC 2.95 `-O2`)**: declaring a callee whose return value is
  discarded as `int` instead of `void` emits `(set (reg r0) (call ...))` instead of `(call ...)`, adding an output
  dependence on `r0` that can delay moving an earlier call's `r0` result into an argument register
  (`cdda_streamer_read.c`).
- **SjLj spilled slot order of an inlined `operator->()` (GCC 3.3)**: when every pseudo lives across SjLj dispatch,
  `reload` assigns spill slots in pseudo-number order. In `smart->field`, the inlined `this` is numbered before the
  return value; binding the return value to a local (`T *p = smart.operator->(); ... p->field`) allocates `p`'s pseudo
  before expanding `operator->()`, putting the returned pointer at the lower stack slot (`nv_cmdq_play.cc`).
  Those spill slots sit above the locals, so an SjLj frame a slot too large may hold one stack pseudo too many, not
  a wrong local: list them (pseudos of the `.lreg` dump missing from the `.greg` "Register dispositions") and map the
  original's slot uses before moving declarations. A cse flag adds or drops such pseudos (`nv_vqueue_probe.cc`).
- **SjLj result slot above the inlined temporaries (GCC 3.4 `-O3`)**: when a wrapper's result sits in a higher slot
  than the temporaries of an inlined `getInstance()`, the result is a local declared after the call (`T *p =
  T::getInstance(); int ret = p->f(x); return ret;`); `return T::getInstance()->f(x);` numbers the result first
  (vdev-flexgps `GpsConfAdapt_SetBaudrate`).
- **A function the firmware inlines everywhere stays out of line (GCC 3.4 unit-at-a-time)**: the greedy inliner
  stops once the unit grows past `--param inline-unit-growth` (50%) of its starting size. `-dU` writes the cgraph
  dump (`Starting with N insns`, `limit reached`). The original unit was larger before inlining: static inline
  helpers in the class that every caller inlines and that then vanish count towards the start size and cost
  almost no growth (vdev-flexgps: `GpsConfiguratorAdapter_drvd::Configure()` and
  `GpsStreamDecoderAdapter_drvd::Reset()` let the decoder's `getInstance()` inline into its four wrappers).
  Don't raise the param; find the helpers.
- **`@(0,rN)` on a global struct field**: an SImode field of a global at offset `off` loads the literal `&g +
  (((off + 4) & ~60) - 4)` and uses the rest as displacement, so offset `0x17c` gives `&g + 0x17c` and `@(0,r5)`,
  where a plain global gives `@r5` (vdev-flexgps `g_FlexGPS.startTime`).
- **Balanced `regrename` conflict steering (GCC 3.3 `-frename-registers`)**: an empty `__asm__ volatile ("" : : : "rX")`
  inside a chain's live range forbids `regrename` from picking `rX` for that chain without emitting instructions. If
  `rX` is callee-saved, clobbering `rX` alone sets `regs_ever_live[rX] = 1` before `global_alloc` and biases its
  allocation; clobber all callee-saved registers already saved in the prologue (`"r8"`..`"r14"`) at a point where they
  are all dead (e.g., right before a cold `return`) to keep `global_alloc` invariant (`utf8_to_utf16.c`).
- **Breaking `reload` inheritance across a vtable call (GCC 3.3)**: when `if (p) p->Release();` reloads `p` from its
  stack slot into `r4` (`mov.l @(r0,r15),r4`) in the original where ours inherits the test's `r2` (`mov r2,r4`), the
  original's vtable function-pointer load clobbered `r2` while keeping `r0` (the frame offset) live. Pinning the
  function-pointer load to `r2` (`register int (*rel)(T *) __asm__("r2") = ...; rel(p);`) breaks inheritance on `r2`
  and inherits `r0` for the reload (`nvm_encode_audio_create.cc`).
- **Delay-slot `movt` reused as the `else` zero (`-fno-cse-follow-jumps`)**: `cmp/pl r7; bf.s L; movt r1` followed by
  `mov.l r1,@(16,r14)` at `L` (where `r1` is known 0 on the false path, without cse jump-following) is a comma
  expression saving the predicate before the test: `if (... || (f2 = U_FAILURE(err2), err2 > 0)) { ... } else {
  UErrorCode err = (UErrorCode)f2; ... }` (`libthirdparty_qdb_icu` `unicode_compare`).
- **C++ `delete[]` vs C `if (p) _ZdaPv(p)` in `bb-reorder` (GCC 3.4.4)**: C's explicit null check carries `PRED_POINTER`
  (85% non-null -> 64.6% call), so `bb-reorder` keeps `_ZdaPv` inline; C++ `delete[]` (under `$GCC_3_4_4_SJLJ`, which
  carries QNX SH's 32-bit `bool` patch so `bool` fields produce no `extu.b`) predicts the call at 30% and moves the
  cleanup blocks out of line (`libthirdparty_qdb_icu` `unicode_setup`).
- **Reordering `bb-reorder:connect_traces` equal-length `pred` ties without moving blocks before `regrename` (GCC 3.4.4)**:
  `connect_traces` breaks equal-probability, equal-trace-length ties by taking the first edge in `dest->pred` (last
  added). Forwarding an earlier `switch` arm and a second arm to a shared label after a later arm containing a
  CSE-folded dead branch (`_fwd: { int _k = 0; if (_k) return; break; }`) prevents `merge_blocks` from moving the arm
  (2 predecessors), then `try_forward_edges` after CSE prepends the arm's edge to the loop latch's `pred` list while
  preserving `regrename` order. Individual `switch` arms can also opt out of `ce2` (`IF-CASE-2`) while another arm
  converts by pinning the arm's value to a hard register (`SMALL_REGISTER_CLASSES`) or placing two empty `__asm__("")`
  insns before the store (`count_bb_insns > BRANCH_COST`), paired with `-fno-if-conversion2` (`libthirdparty_qdb_icu`
  `unicode_setup`).
- **MMI3GApplication media shapes** (`src/MMI3GApplication/media/CMedia4*.cc`):
  - Two stack arguments loaded back to back before their stores (`mov.l @(24,r14),r2` then `@(20,r14),r1`), or a
    trace call skipping `r7` and pushing a pair, are one `long long` parameter or member (a `long long` is never split
    between `r7` and the stack).
  - A value loaded into `r6`/`r7` before its test and never reloaded in the arms is passed as a variadic argument of
    the arms' trace calls (`trace.info(msg, err)`); `tst r7,r7; movt r1; tst r1,r1; bt` is `int err = *p; int ok = err
    == 0; if (ok)`, and `(m_16 == a) & (a != 0)` gives `movt; negc; and` without an `extu.b`.
  - A reverse search whose loop head tests `cmp/eq #-1` after the `add #-1` is the unrotated `for (;;) { i--; if (i ==
    -1) break; if (eq(key, d[i])) break; }`; `while (--i != -1)` and `for (...; i >= 0; i--)` rotate it.
  - A call whose result is unused but whose address sits in `r0` has an `int` (or pointer) callee, a call whose
    address sits in `r1` a `void` one; a function that ends in a `&local` call (sibcalls off) keeps the result in `r0`
    and returns it when callers use it (`return h(...)`).
  - `if (i >= n || cmp(...) != 0) i = -1; return i;` keeps one register for `i`; two returns give a second one.
  - Struct copies of 12 bytes are `__movstrSI12_i4` only for 4-aligned elements (`int m_d[3]`); `char m_d[12]` is a
    `memcpy` call.
  - A value loaded into `r7` before a test (`mov.l @r11,r7; cmp/gt r10,r7`) is an extra variadic argument of a later
    trace call on a path with no call in between (`trace.warning(fmt, i, n)`), not a spare register.
  - Two words stored into a frame local that is then passed by reference, all as `@(d,r14)` with the `&local`
    `add #4,rN` in the call's delay slot, are one 8-byte value, not two `int` stores (those get rewritten to
    `@(4,rN)` off the early `&local`): a by-value `struct { int a, b; }` parameter copied as a whole
    (`p.m_cb = cb`), or a zero high word, `unsigned long long r = (unsigned)m_c8` for a `const unsigned long long &`.
  - `i < l.count()` through an inline accessor gives `mov rA,r4; mov.l @rA` (the list address copied for the later
    `at(i)` call) where `i < l.m_count` folds the load into `@(r0,rN)`.
  - A 6-word argument split between `r7` and five stack words is six scalar arguments; a 24-byte struct by value goes
    to the stack whole.
  - Vtable loads `@(20,r12)` next to a `this + 20` register used for a non-virtual call are a second base class at
    offset 20 (`class X : public A, public B`); a `B *b = (B *)((char *)this + 20)` local loads them through `@b`.
  - `mov.w @r1,r0; shlr2 r0; and #1,r0` is `(m_8 >> 2) & 1` on an `unsigned short`; a 1-bit bitfield gives
    `mov #4; and`.
  - Loads that happen after several `at(l, i)` calls (pointer spilled or kept in `r11`, `@(16,r11)` read at push time)
    are `const T &r = *(T *)(at(l, i) + K);` locals handed to the varargs call; value locals (`+ 17` strings)
    are computed at the call.
  - `if (a) { if (b) { ..; goto end; } } else-block; end:;` keeps one shared epilogue where `return` duplicates it; a
    `CHBString` local needs its own `{ }` scope for the `goto` to compile.
  - Static initializers with mixed registration calls (trace infos, `0807c028`/`0807b720` pairs, `08078040`/`08077774`
    strings) are `tools/genstaticmixed.py` (groups from the `tst`/`bt` targets, a `bf` + `bra` pair for far ones).
- **Inline helper's result tested where it lives**: a helper result the original keeps in a callee-saved register,
  compares there (`mov r13,r0; cmp/eq #2,r0`) and copies to the caller's `ret` in the test's delay slot, where ours
  spills it and tests a copy, is the helper body written out in a block with its own result variable pinned to that
  register (`register int r __asm__("r13") = 0; ... ret = r; if (ret == 2)`). The inliner's retvar and the caller's
  variable each make the caller's pseudo cse's class head. One variable reused for the caller's temporary, the
  helper's parameter, its product and its later count (`room` in r8) gives that pseudo the refs to outrank the
  parameter that the original puts in the next register (GCFMem_PutMemBlock).
- **Minimum compared the other way round**: `mov rS,r1` (the bound) then `cmp/ge r1,rC; bt` with `mov rC,r1` on the
  fall-through, where every `?:` spelling gives MIN_EXPR's `cmp/gt rC,r1; bf`, is an `if` into a fresh local:
  `int m = size; if (count < size) m = count; count = m;` (eglChooseConfig).
- **A short-lived index sharing a loop counter's variable**: one `i` used for a call result inside one loop
  (`i = hgeglAttribIndex(attr)`) and as another loop's counter is one long pseudo that conflicts with everything
  between and takes a callee-saved register from a value the original keeps there; a block-local `int k` for the
  first use frees it (eglChooseConfig: 538 of 548 aligned from 368).
- **Spill slot order of a cse'd address**: a spilled frame address (`&attrs[16]`, made at expansion) slotted before
  a spilled counter means the counter is declared after the code that uses the address (a block opened after the
  loop), since spill slots follow pseudo order (eglChooseConfig).
- **Range check by an added negative constant**: `mov.w -lo,r1; add r1,r2; mov #k,r1; cmp/hi r1,r2; bf` is the
  comparison written out, `(unsigned)(v - lo) <= hi - lo` (fold makes `v + -lo`); an inline helper taking `lo`
  and `hi` gives `sub` and `cmp/hs`, and `v >= lo && v <= hi` after another `&&` operand is merged into it with
  `movt`/`and` (eglCreatePbufferSurface).
- **A value allocated and then used through a second register**: a fresh allocation stored to a frame slot and
  tested there, then reloaded into a callee-saved register for every later access, while the failure paths free
  the frame copy, is two variables: `mem = alloc(); if (mem == 0) ...; sf = mem;` with `free(mem)` in the
  cleanups (eglCreatePbufferSurface).
- **A bit test branched, the comparisons after it or-ed**: `and #1; tst; bt next` then `negc`/`negc`/`or` of two
  equality tests is `(r & 1) && (api == A && v == 1)` with the parentheses: written flat, fold first merges the bit
  test with `api == A` into `movt`/`and` and branches on `v` (eglCreateContext).
- **MIN/MAX operand order**: `x = a >= b ? a : b` expands as `x = a; if (a >= b) skip; x = b` (`cmp/hs b,a; bt`);
  `b < a ? a : b` tests `cmp/hs a,b; bf` and `a < b ? b : a` starts from `b`. For the minimum, `b < a ? b : a` gives
  `x = a; cmp/hi b,a; bf` (GCFMem_PutMemBlock's `low`/`high`).
- **Refs for a `ret` that lost its register**: a `ret` the original keeps in a callee-saved register where ours gives
  it to a parameter, with the priorities apart by about two, takes the refs from `__asm__ ("" : "+r" (ret));` at the
  top of the `else` that does the work. Right after `int ret = 0;` the asm is a barrier that pulls the zero ahead of
  the frame stores; sweep its position (GCFDecollator_GetGCFMsg, GCFDecollator_ReadGCFMsg).
- **An input-only asm in a later block to rank one pseudo**: GCC 3.3's `allocno_compare` weighs refs by block
  frequency, so `__asm__ ("" : : "r" (x));` in the hot path can push `x` past too many pseudos. Placed after `x`'s
  last real use, it also stretches the live length and lands between: `name` beat a stacked `size` copy for `r13`
  without overtaking the context, with the asm right before the `memset` that follows the call taking `name`
  (HWGFont_create). Sweep the position over every block from the last use to the end.
- **Parameters copied last first**: callee-saved copies of the parameters in reverse order (`mov r5,r10; mov r4,r9`)
  are locals initialised from renamed parameters, last one first: `void *src = src0; HGFDisplay *d = d0;`. A copy of
  only one parameter, local order or a K&R definition don't give it (hgfTargetCreate, hgfDisplayCreate).
- **Zero stored through `r0`**: a local's `= 0` the original stores with `mov #0,r0; mov.l r0,@r14` where ours
  takes `r1`, with no other shape moving it (`== 0` tests, later assignment, an inline), takes a pinned zero:
  `{ register const jchar *z __asm__("r0") = 0; end = z; }` (HWGContextImpl_createFont,
  HWGTextElement_setStringFromString).
- **Temporaries one register up**: an inlined read-modify-write whose temporaries the original puts in `r2`/`r3`
  where ours uses `r1`/`r2`, unmoved by temporaries, pointer copies or setter shapes, takes both pinned:
  `register int v __asm__("r2") = d->flags; register int k __asm__("r3") = 0x100; d->flags = v | k;`. Keep the
  inline's other parameters as locals (`int f = 0x10;`) or the `~f` folds (Composite_setGroupOpacityModeEnabled).
- **Two pseudos with their registers swapped**: when the original gives a local (`ctx`) the lower callee-saved
  register and a parameter the next one, and ours the reverse, with local order, temporaries and block scope not
  moving it, `__asm__ ("" : : "r" (ctx));` anywhere in its range adds the ref that ranks it first
  (GradientPaint_setStopList, Path_appendData, Path_getPointAndTangentOnPath). For a clamp bound against the
  result only some positions work; sweep variable, input or `+r`, and each statement boundary (hgeglConfigMaxSize:
  `w` before the first call). Two parameters swapped the same way take it on the one the original ranks first
  (vgiColorPack: `f`, while a use of `c` doesn't move them).
- **Constant argument loaded once per use**: a `0` the original loads again for each stacked call argument
  (`mov #0,r1` twice) where ours CSEs one register is a local set once at the top, `const void *pixels = 0;`: it
  spills, and reload puts its constant back at each use (hglTextureCreate).
- **Call's stack pop inside a multiply**: `mul.l; add #20,r15; sts macl` where ours pops after `sts macl` is a
  `?:` in the product: `size = w * h * (fmt != 3 ? 4 : 1);` flushes the pop before the result copy, which combine
  then merges (hglTextureCreate).
- **Address-taken local cached across a call**: `mov.l @r14,r8` for an address-taken `g` kept in a register across
  helper calls and reloaded only after a later one, means the helpers in between are `const`: declare them
  `__attribute__((const))` (HWGTextElement_updateDrawList: `hgFrac`, `hgFloor`). The same `const` lets cse share a
  float's bits (`sts fpul,r9; sts fpul,r4`) between two calls when both read one union, `ux.f = x; hgFrac(ux.i)` and
  later `hgFloor(ux.i)`.
- **Loop test `negc` then `and` with a flag**: `tst; negc r3,r1; and r6,r1; tst r1,r1` (`r6` the loaded flag, not
  turned into `!= 0`) is `c = x != 0, c & go` with an `int c`. Written `x != 0 && go`, fold makes it `(x != 0) &
  (go != 0)` (two `negc`, `tst r1,r3`); written `(x != 0) & go`, the jump expander branches on `x` and tests `go &
  1` (MemMgr_GC, MemMgr_Free__).
- **Float test through `negc`**: `fcmp/eq; mov #-1,r1; negc r1,r1; tst r1,r1; bt` is a float `!= 0` returned by an
  inline, `static __inline__ int nz(float x) { return x != 0; }`; a plain `if (f != 0)` branches on T directly. A
  store between `tst` and `bt` is the short arm of `if (!nz(f)) p = x; else ...` moved there by if-conversion
  (HWGTextElement_updateDrawList).
- **Call's stack pop right after the call**: an `add #4,r15` the original emits straight after the `bsrf` where ours
  holds it until after the next statements (a later label flushes it) is the call wrapped in a `static __inline__`
  function: the inline's return label flushes the pending pop (HWGDrawable_render).
- **Merge value built in `r0`, copied out**: a `?:`-shaped merge `t` the original computes in its own register (`mov
  r0,r7; shld r2,r7; or r8,r7` after the call) where ours shifts in `r0` and copies at the end is `register unsigned
  t __asm__("r7");` with the call result assigned first and shifted in a second statement, `t = f(x); t = t << 24 |
  c;` (HWGDrawable_render).
- **Array slot built as index plus base**: a loop pointer the original builds as `mov r1,r8; add r10,r8` (`i * 4`
  copied, then the base added) with the field offset left in the load, where `&p->a[i]` or a `char *` sum adds the
  base first, is integer arithmetic on a shifted struct pointer: `q = (T *)(i * 4 + (int)p); q->a[0]`
  (HWGPlatform_deinitDisplays).
- **Three callee-saved registers rotated**: when the parameters and a pointer local sit in `r8`-`r10` in a rotated
  order and no single asm use moves all three, pin the local to the register it has in the original
  (`register float *p __asm__("r10");`): the parameters then fill the rest in order (HWGDrawable_getScale).
- **Out-parameter reloaded after an `alloca`**: a count the original reads from its stack slot again after the
  `alloca` it sized, where ours reuses the register it computed the size from, is a volatile read:
  `i = *(volatile int *)&n;` (hgTargetManagerChooseConfig).
- **Two stores to one field kept**: `&= ~0x80` then `|= 8` the original stores twice, the second from a copy of
  the first result, where flow drops our first store as dead, takes a volatile first store:
  `*(volatile unsigned *)&u->flags = m & f; u->flags |= 8;`. Its registers then needed the pointer and the mask
  pinned, the mask set after the field load (`register HGTarget *u __asm__("r2") = t; unsigned f = u->flags;
  register unsigned m __asm__("r1") = ~0x80;`, hgTargetManagerRelease).
- **Parameter copied into a scratch register for an inline**: a leaf's `mov r4,r3` with the inlined setter's
  stores through `r3` (and the rest of the code shifted one instruction) is the argument pinned:
  `register HWGDrawable *e __asm__("r3") = d; hwgSetOpacity(e, a);` (HWGDrawable_setOpacity).
- **Difference into a fresh register**: `mov r2,r1; mov r5,r2; sub r1,r2` (`x - start` with `start` copied out
  first) where ours subtracts in place takes a laundered copy, `int s = start; __asm__ ("" : "+r" (s));
  ... (x - s)`. Fix the leftover registers with pins and an asm use swept over the function
  (HWGDrawable_fadeAlpha: `len` in `r3`, `x` used before the first test).
- **`mov #0; cmp/gt; movt; tst; movt; neg; and`** is `x & -!(0 > x)` with a laundered zero (`int z = 0;
  __asm__ ("" : "+r" (z)); return z > x;`); every plain form folds to `cmp/pz`. The `and` writing into a copy of
  the value (`mov r3,r2` first) is `e = s; e &= mask(e);` with `e` a variable set elsewhere; a parameter copied
  that way needs the copy laundered, `l = len; __asm__ ("" : "+r" (l)); l &= mask(len);`.
- **Register sets of two similar halves**: when one half of a function matches and the other swaps registers,
  map each register to the half's values: the original reused one variable for an unrelated value of the other
  half (`e` as the second half's maximum, `s` as its end) and a fresh local for the first half's maximum
  (HWGDrawable_intersect).
- **Pointer copied after its test, first field read through the original**: `mov r1,r3; mov.l @r1,r1` then every
  later access through `r3` is a laundered copy whose first read uses the uncopied pointer, `t = r; __asm__ (""
  : "+r" (t)); if ((t->refs = r->refs - 1) == 0)`. `r` in `r1` where other blocks' pointer sits in `r2` is its own
  block-only local, not the variable the other blocks share (vgiStateRelease).
- **Parameter copy in a test's delay slot** (`bf.s out; mov r5,r9` after the last argument check, where ours copies
  in the prologue): a local copy declared in the `else` before that test (`TcpCfg *c = cfg; if (c->port <= 0)`)
  and used after it, kept apart from the parameter by an empty `__asm__ ("" : : "r" (c));` placed past cse's path
  (in a later block of the success path). cse only makes the copy the canonical register if it lives beyond the
  path; otherwise it folds it into the parameter. The copy must sit before the branch: dbr moves it back into the
  slot, while one taken from the fall-through into a branch to the epilogue is annulled (`bf` and the copy after
  it), since `mark_target_live_regs` counts the registers the epilogue restores as needed (TcpCom_Init).
  A use before the path's start works too: the jump pass moves a `t = p` ahead of a `while` into the rotated loop
  test, and an asm use of `t` in the `while` body (laid out before the test) keeps it canonical, so the copy lands
  in the loop-entry `bra` slot (`bra; mov r4,r8`, PSSBSSProcess fbusTransport_Close). An asm with a `"m"` operand is
  volatile and flushes cse's whole table, so frame addresses computed before it are recomputed after it.
- **Argument constant loaded before the call address** (`mov.w 0x364,r1; mov.l f,r0; jsr @r0; add r1,r4` where
  ours loads `f` first): sched2 ranks the address load one above the constant, since sh_adjust_cost takes a cycle
  off an SImode load feeding a non-call and an argument's latency into a call is 0. Pass the address and the
  argument's base through one asm, `int (*chk)(T *) = f; T *b = t; __asm__ ("" : "+r" (chk), "+r" (b));
  chk(b->field);`: the address load then feeds a non-call too, and the `add` comes after the asm, so it still
  fills the `jsr` slot (an asm on `chk` alone keeps the `add` before it and out of the slot; fbusTransport_Close).
- **Loop pointer copied before its loop**: a typed pointer the original copies out of the parameter (`mov r4,r1`)
  ahead of a store loop, where ours coalesces it with the parameter, unmoved by local scope or indexed loops,
  takes the copy's register pinned: `register unsigned *q32 __asm__("r1");` (vgiPixelFill, both loop pointers in
  `r1`).
- **Indexed load with the base in `r0`**: `mov.l off,r1; mov r4,r0; mov.l @(r0,r1),r4` where ours loads the
  offset into `r0` is an inline helper with both pinned, the offset first: `register int o __asm__("r1") =
  (int)&((VGIQueue *)0)->tables[i]; register VGIQueue *r __asm__("r0") = q; return *(void **)((char *)r + o);`.
  A switch whose index the original tests in its incoming register (`tst r6,r6`) before copying it to `r0` for
  `cmp/eq #1`, where ours copies first, switches on the index pinned to that register:
  `register int k __asm__("r6") = kind; switch (k)` (vgiQueueAdd).
- **Field address built in place in two steps**: `add #20,rA; mov.l rA,@(..); add #16,rA; mov.w @rA,r1` on a
  parameter's register (where ours copies it, `mov rA,r1; add #20,r1`, and adds `#36` later) is postreload's
  move2add reusing `&p->u` for the reload of `p->f36`: it needs `p` dead once `&p->u` is formed, so every other
  read of `p` in that block comes first in the source (`d->f12 = p->f16; d->u = &p->u; d->n = p->f36;`, sml_Reset).
- **Byte field loaded into `r0` and extended at each use**: `mov.b @rS,r0; mov r0,r1; add #-1; extu.b; cmp/hi` then
  `extu.b r0,r0; cmp/eq #2,r0` is the field read twice (`s->state >= 1 && s->state <= 3`, later `s->state != 2`)
  with cse sharing the QImode load; a `char`/`unsigned char` local promotes to SImode and extends once (sml_Reset).
- **One early return with its own constant load**: a chain of null tests whose last one keeps `mov #18,r0` in its
  `bf.s` slot (the others branching to the `bra` with r0 already set in the prologue) is separate `if (...) return
  18;` statements; one `||` test shares a single return block (sml_Reset).
- **Flag read through the incoming register**: a flag computed at the top through `r4` (`mov.b @(r0,r4)`, before the
  `m == 0` test) while the rest of the function uses a callee-saved copy, where ours copies first and moves the
  second parameter out of `r5`, is the flag read through the parameter and everything else, the null test included,
  through a copy: `struct Modem *p = m; if (m->a[0] && m->b[0]) open = 1; if (p == 0) ...` (sModem_Start_SysCallCB).
- **SjLj call result in a frame slot**: a result the original spills (frame 4 bytes larger, reloaded for a second
  use) where ours keeps it in a register is live across a later throwing call. A callback that branches back to the
  next test (`bra` to the `x0` load) is `if (a) f(n); if (b) g(n);`, not `else if` (io-media-nvidia
  `nv_trace_vprint.cc`).
- **One return slot store for the try's success and the catch**: when the original stores the `0` of the success
  return and the caught value through one `mov.l rN,@(k,r15)` and ours keeps the 0 in a call-saved register with its
  own store, the success path falls out of the `try` and returns after it: `try { ...; *size = n + 10; } catch (int
  e) { return e; } return 0;` (io-media-nvidia `nv_mpa_src_id3.cc`, 26 to 0; a pinned `r1` zero only got 20 lines).
- **Nothrow libc import under its own name**: a hand `extern "C" int vsprintf(...) throw();` still gets a call-site
  store (the builtin's declaration wins); `int nv_vsprintf(...) throw() __asm__("vsprintf");` keeps it nothrow and
  links to the import (io-media-nvidia `nv_trace_vprint.cc`).
- **No `<set>` in the 3.3.5 headers**: wrap `std::_Rb_tree` from `<map>` with `std::_Identity` and `std::less`,
  and alias the emitted instantiations to the firmware's copies with `.set` plus `-linkonce=` (io-media-nvidia
  `park/nv_obj_routes_set.cc`).
- **Index arithmetic order**: `mul.l; sts macl; add base` (base added last) is `(T *)(i * sizeof(T) + (unsigned)p)`;
  `&p[i]` puts the base first.
- **Late call-address load (q3.3)**: a single-use symbol load for a call is moved next to the call by
  `update_equiv_regs`, so it takes a late luid and loses equal-priority sched2 ties to earlier constants. Check with
  `-dR -fsched-verbose=5`; function-pointer locals and argument forms don't keep it early.
- **Null test branching into another path's flag store**: a `buf == 0` test whose `bt.s` lands on the free path's
  `fail = 1` (one store, one reload for the test) is `if (buf == 0) goto err; if (...) { free(buf); err: fail = 1; }`;
  an `else` arm of its own stores from another register and is not cross-jumped. Once the blocks match, a callee-saved
  pair still swapped takes a pin on the member the playbook's sweeps leave wrong (`fmt` to r13, then the parameter copy
  `p` to r10), and a load the original issues first in its block is that assignment moved above the store before it
  (`num = number;` before `p->resp = resp;`, sModem_OpenDC_SysCallCB).
- **Retry a parked draft with its experimental asm removed**: empty `__asm__` statements left from an earlier round
  (a laundered zero, a volatile use of a pointer) can be what keeps a draft off; Ecall_Dial matched once
  `__asm__ ("" : "=r" (st) : "0" (0))` became `st = 0;` and the `__asm__ volatile ("" : : "r" (req))` was dropped.
- **A constant set in a callee-saved register long before its first use** (`mov #12,r12` ahead of a run of calls
  that never read it) is a local assigned at that point: `int n; ... n = 12;` before the calls, and every later use
  (`SetNumber(.., n)`, `h->fc94 = n;`) reads `n`; a literal at the uses loads it fresh each time (GsmSia_Create).
- **Two branches for `x == K && p != 0`** (`cmp/eq; bf.s; tst; bt.s`) where ours does `movt`/`negc`/`and` is a
  nested `if (x == K) { if (p != 0) ... }`; the `&&` form is if-converted into one test. A "far from the siblings"
  function is still worth starting from the closest matched sibling: AppleIphone_UrcClcc matched in three drafts
  from Hfp10Clcc_UrcClcc's source (its `pn = name; *pn = empty[0];` buffer init included).
  `-dR -fsched-verbose=5`; function-pointer locals and argument forms don't keep it early. In io-media-nvidia's
  trace init the original's early `_Znaj` load comes from a placement-new of a struct whose constructor initializes
  `buf(new char[0x2000])` after a `const int size` member (`NvTraceInit` in `nv_obj_start.cc`, `nv_obj_routes_set.cc`).
- **A store's far-field base set before an earlier branch** (`mov.w #0xabc; add` ahead of an `if (f < 0) f = -f;`
  test, the store `@(0,rN)` after it): `expand_assignment` legitimizes the target address before it expands the
  right-hand side, so the branch is inside the stored expression: `s->skip = (unsigned)(nv_fabs(s->speed) +
  0.99);` with an inline `fabs` written as an `if`. A pointer local gets the place but gives `@rN` (io-media-nvidia
  `nv_dmx_src_set_speed.cc`, which also needed `*(volatile int *)&` on a test and a store to keep them ordered
  against a `volatile` field).
- **Independent stores into a stack struct steer regrename**: sched2 reorders loads and stores that don't alias
  after renaming, so the source order of the field stores is free for the final schedule but sets the chain order
  regrename sees. When only rename picks differ in such a block, sweep the store orders (8! runs in minutes on
  devbox): the slot flushes filled the request `buf, buf2, idx, used2, ...`, nowhere near the load order
  (io-media-nvidia `nv_gdc_mem_flush.cc`, 13 to 0, where hard-register pins only reached 4). Member stores through
  `this` behave the same: a hill-climb of single-line moves and swaps (a few rounds of n^2
  variants) moved one `s64` zero after the whole `s124` block, which no order within either block finds
  (`nv_gm_ctl_init.cc`, 22 to 0).
- **Struct copy fields: types and order together**: a stack request filled field by field from a struct (`b.x =
  r->x;` seven times) with loads and stores interleaved in the original needed both the matched sibling's pointer
  types on two fields (type-based aliasing lets sched2 hoist those loads past the `int` stores) and the statement
  order that gives regrename's picks (chains rename in reverse statement order from the oldest-tick pool, so the
  order assigns the registers and the types then set the schedule). Single-line moves over the all-`int` struct
  never changed the count; a joint sweep of orders and field types did (io-media-nvidia `nv_vp1_get.cc`, 19 to 0).
- **A zero initialiser that cse reuses**: `int rc = 0; if (!x) { p->a = 0; ...; rc = f(); }` gives the zero a
  register that cse takes for the arm's zero stores, and a later `~rc` test can't fold to `-1` on the skip path.
  The original's arm storing through the register that its `tst` just proved zero, and a `mov #-1` on the other
  path, is `rc = 0;` in an `else` arm (`nv_vp1_get.cc`: 50 to 21, and an r8/r10 swap of two values went with it).
- **Reading a regrename pick (GCC 3.3 `-frename-registers`)**: `-dn` lists each block's chains; they are renamed in
  reverse order of closing, each to the lowest-numbered register with the smallest tick (a register renamed into
  gets the next tick; the first rename gets tick 0, like untouched registers), and a chain can't keep its own
  register. So a short-lived temporary in r2 where the original has r1 usually means the chain started in r1 before
  renaming, and the fix is upstream (reload/local-alloc order, which chain closes last), not in the statement
  using it.
  The direct fix is a hard register for the chain's own value, the one regrename then has to leave: a zero the
  original renames into r1 (ours r0, the first free) is `register int z __asm__("r0") = 0; *p = z;` with no asm
  laundering, which starts the chain in r0 and lets regrename pick r1 (`nv_capture_stop.cc`). A loop bound works
  the same way: `for (;;) { ...; i++; register int k __asm__ ("r5") = 7; if (i > k) break; }` keeps `cmp/gt` and
  `bf` while the `7` leaves r5 for r6 (`i <= k` or `i < k` in the `for` test swap the operands into `cmp/ge`;
  io-media-nvidia `nv_spu_render_open.cc`). A constant argument pinned to its own argument register
  (`register int op __asm__ ("r6") = 15; f(a, b, op, p);`) shifts the neighbouring picks too
  (`nv_minirm_gpio_set.cc`, 22 to 15). A constant `update_equiv_regs` moves next to its single use can't be pinned
  (cse folds the pin) and lives too briefly to be pushed off r1/r2; lengthen a neighbour instead so the constant's
  pseudo overlaps it: a flag passed raw into an inline constructor that negates it (`state(c == 0)`, with `off`
  pinned to r1) stays live across the zero, and the three chains then rename in the original's order
  (`nv_minirm_gpio_set.cc`, 4 to 0). A reload after a call that renames to r11 where the original has r1 (the
  chain sat in r1 before renaming, so it can't keep it) takes `register unsigned a __asm__ ("r2") = b->avail;`
  (`nv_fs_bits_get_b.cc`). Sweep the pins mechanically
  before reading ticks: every initialised declaration and plain assignment of the function rewritten as a pinned
  local (`register T v __asm__ ("rN") = ...;`, r0-r7), the best kept and the sweep rerun on it; three rounds pinned
  the same `read(3)` result in three case arms to r1 (`nv_sprm_proxy_cmd.cc`, 36 to 19 to 4 to 0). Pins to the target
  register itself or with an asm launder shift other chains. A masked temporary the original keeps in r0 (`and
  r4,r0; mov.b r0,@r15; mov r0,r4`) that ours renames to r1 matched as `register int t __asm__("r0"); t = c & -8;
  c = t; id = t;` together with an r0-pinned zero for the address-taken `char id` (`nv_pes_parse.cc`).
  In SjLj C++ a call that may throw ends its basic block, so the chains after it are renamed in a block of their
  own: two chains swapped across a call (the one before it in r5, the one after in r4 where the original has r4/r5)
  are a callee declared `throw()` that the original could throw from. Dropping `throw()` costs no code when the call
  already sits under the right call-site store (`CMediaVideoBase` C2/C1, `nv_render_signal()` in an initializer).
  A call address renamed into r8-r14 where the original takes a free low register (or the reverse) is the callee's
  return type: when the address sits in r0 before renaming and the call returns a value, the chain is still open
  when the call's write to r0 closes it, `build_def_use` marks it caller-save and regrename may only pick call-saved
  registers; a `void` callee lets it die at the call. Check vtable slots too: `void (*eos)(...)` matched
  `nv_src_process.cc` where every hard-register and asm trick had stopped at 10 halfwords.
  A hand-written vtable call (`fn = (*(fp_t **)p)[10]; fn(p, a);`) that only fakes the call-saved callee register
  loads the address before the arguments and rotates the neighbouring chains; the plain `p->f(a)` with the slot's
  real `int` return gives both (io-media-nvidia `nv_file_dvd_auth_open.cc`, 6 to 0).
  The same struct-of-pointers call also changes allocation before regrename: the vtable and slot loads are local
  pseudos live beside the object, local-alloc puts the slot in r0, and the object loses its r0 preference to the
  function's result variable. A result kept in r1 with `mov r1,r0` at the shared exit, the object left in r0 from
  the factory call, is a real `virtual void Release()` (io-media-nvidia `nv_obj_create.cc`, 16 to 0).
  Read the type off the callee's matched definition, not off sibling units' declarations (several CNvCss units
  declare `int dvd_select` as `void`). Fix all wrong ones together: a `void` call left in a call-saved register
  elsewhere can let crossjumping merge a now-`void` trace call into its tail and drop a pool entry, which looks
  worse until that call is fixed too (io-media-nvidia `dvd_open_title.cc`: `int` select, `void` trace print,
  `int` sink slot 13, 44 to 5; then `if (NV_SUCCEEDED(f()))` without the `r =` store, 5 to 0).
  A block whose picks are all right but handed out in the wrong order needs the chain the original renamed first
  to close last: a counter stored back early (`n = q->n; e = &q->buf[n]; q->n = ++n;`) with an `__asm__ volatile
  ("" : : "r" (n))` after the block's other stores keeps its chain open past the address chain, so it is renamed
  first and takes the register the address had taken (io-media-nvidia `nv_gdc_decode.cc`, 11 to 0).
  When every later pick skips one register that the original's earlier code never shows, replay the `.rnreg`
  ticks: one more rename into it is missing, from a chain a later pass removed (`cprop_hardreg_forward` runs right
  after regrename and deletes the copies it leaves dead, through `update_life_info` with `PROP_KILL_DEAD_CODE`;
  bbro crossjumps after it). Moving a statement so that some chain of
  that block takes the register confirms it. Such a vanished copy is a call result moved out of r0 before its
  store: `register char *b __asm__("r0") = (char *)_Znaj(0x2000); __asm__("" : "+r"(t) : "r"(b)); t->buf = b;`
  keeps r0 busy at the asm, so reload copies the result into r1, regrename ticks that copy into the register the
  later blocks skip, and cprop stores from r0 again (`nv_capture_start.cc`, trace init, 13 to 0); a tested bool result works
  the same way, `if (!ok)` after the tie: `nv_fifo_open.cc` 31 to 4). Find the block
  with an empty-asm dummy first: `register int z __asm__("r0");` with `__asm__("" : "=r"(z))` and `__asm__("" :
  : "r"(z))` swept over statement pairs; a `volatile` use (no outputs) is a sched2 barrier, so finish with an
  asm that has an output.
  The reverse, an extra tick from a copy cprop deletes: an always-inline template's parameter copied at entry
  (`r0 = r5; r12 = r0`) renames into r1 at tick 0, cprop leaves only `mov r5,r12`, and every later pick that
  ties on tick 0 goes one register further. The same body written out in the caller has no copy
  (io-media-nvidia `nv_asf_parser_qwords.cc`, 10 to 0, after rounds of pins and loop shapes). Such copies show
  in `.rnreg` as chains whose register never appears in the output. A vcall whose slot load sits in r0 before
  renaming (the call address tied to an `int` result) needs `this` copied out of r0 first, and that copy ticks
  too; declaring the virtual `void` when its result is unused removes it (`nvdec_base2_data.cc`, 3 to 0, where
  block-order replays found no fit).
  `out/wip/unpark-iom-b39/rnsim.py` replays regrename over the `.flow2` RTL (`-da`) exactly as `regrename.c`
  does (liveness from `merge_overlapping_regs`, REG_DEAD notes left naming the old register), in any block order
  with chains dropped or forced and extra renames injected at a block start for a copy only the original had
  (`--drop`, `--force`, `--dropsearch`, `--injsearch`, `--search`); `want.py` reads the
  wanted picks off the diff through `-dp` insn UIDs, and `diag.sh` runs both for a draft.
  An incoming argument register that no chain ever takes, with every `p + N` built from it where the original
  copies `p` to r8 and builds from r8: if no pseudo got that register in greg, postreload deletes the later
  `mov r8,r4` for a call as redundant, the entry copy gets no REG_DEAD, the register is live over the whole block
  and cprop then rewrites the r8 uses to it. The original's kept `mov r8,r4` means a pseudo of that block held r4
  in greg (io-media-nvidia `park/cd_readcd.c`, still parked).
- **Far stack slot as `@(r0,r15)` where the original keeps a base** (`mov.w #K,rX; add r15,rX; mov.l @(d,rX)`):
  postreload's `reload_combine` folds the base into an r0 index only when its constant load directly precedes the
  add and r0 is free up to the last use. An unfolded base in the original means r0 held a value across it: an
  r0-pinned constant for the stores there (`register int m __asm__("r0") = -1; b = m; a = m;`) brings the base
  back (io-media-nvidia `park/nedl_worker_idle.cc`).
- **Which register a reload takes (GCC 3.3/3.4)**: reload1.c `find_reg` gives each reload (a call's address
  scratch, the general register a constant goes through into `fpul`) the register with the lowest spill cost,
  the summed frequency of pseudos allocated there and live across or set by the insn; hard registers live there
  are excluded and ties go by `REG_ALLOC_ORDER` (SH: `r1`, `r2`, `r3`, `r7`, `r6`, `r5`, `r4`, `r0`). That only
  picks the spill set: `choose_reload_regs` then hands the registers out in turn, starting after the last one
  used. So a reload in `r0` where ours takes `r1` usually means some insn needed an `R0_REGS` reload (a
  `cmp/eq #imm` on a stack value), which put `r0` in the set; check the `.greg` dump's "Using reg N for reload"
  lines (hgeglContextCreateNative).
  The turn is function-wide: `last_spill_reg` runs over every reload of the function in insn order through the
  whole spill set (`r0`, `r1`, `r2`, ... by number), skipping registers a pseudo holds across the insn. So
  spilled-local stores (`x = 0` for a stack variable) that are each one register off rotate in step: list the
  `reload_reg_rtx` of every insn in the `.greg` dump and find where the original's sequence skips a register.
  An uninitialised local used only in an asm (`__asm__ ("" : : "r" (err));`) is live from the function entry and
  blocks its register for every reload before the asm; give it a `__asm__ ("" : "=r" (err));` just before. To skip
  a register for one reload, keep a pinned dummy live across it with the reloaded copy itself as the use, which
  is no barrier: `register int z __asm__("r2"); __asm__ ("" : "=r" (z)); ... __asm__ ("" : "=r" (svc) : "0"
  (service), "r" (z));` (PSSBSSProcess sDmlMgr_IdentifyDevice, 8 to 2).
- **Incoming argument register read late**: a load through the incoming register (`mov.l @r6,r2`) after a value
  ours allocates to that register is postreload reusing the parameter's copy; an uninitialised `register int *l6
  __asm__("r6")` as an input of an asm on that value (`__asm__ ("" : "+r" (n) : "r" (l6));`) keeps `r6` live
  over it (GCFMem_GetMemBlock, parked).
- **Loads grouped ahead of stores in a field copy**: an original that loads three fields, stores them, then loads
  the next three, where plain `d.a = s.x;` statements interleave load/store pairs, is sched2 moving loads past
  the stores that alias analysis lets it pass, not temporaries. Keep the plain statements in field order (their
  order sets regrename's chain order, and so the registers) and give the fields types that separate them: pairs
  as two-member structs, `int` for one pair and `long` for the other, a distinct struct type on each side of
  the copy (one shared pair type on both sides undoes it). Same-type fields of the same struct member still
  conflict, so the loads wait (`nv_video_configure.cc`, 16 to 0).
- **Index sum built in a copy of the index**: `mov r6,r1; add r7,r1; add #2,r1` (the running index copied, then the
  length added) where ours adds into the dying index or the dying length is a post-increment just before it:
  `p->oa = k++; p->idx[11] = k + (b + 1u) / 2 + 1;` rather than `p->oa = k; ... = k + (b + 1u) / 2 + 2;`
  (SmsPdu_InitString).
  The same holds for an address: `mov r8,r4; add r9,r4` (the dying length copied, the buffer added) where ours
  copies the buffer is a dead post-increment on the last use, `strcpy(buf + len++, ".")`; operand order in the
  source (`len + buf`, `&buf[len]`) changes nothing (srv-hddmgr connect path).
- **Packed nibbles built in `r0` from a copy**: `mov r11,r0; shld r7,r0; or r3,r0; mov.b r0,@r1` where ours shifts
  the callee-saved `hi` in place is the shifted operand pinned: `register int v __asm__("r0") = hi; buf[n] = lo |
  v << 4;`; `lo` kept apart from the call's `r0` (`mov r0,r3` before the sign tests) is `register int lo
  __asm__("r3")` (SmsPdu_InitString).
- **Loop counter copied from a status known to be 0**: `mov r11,r8` for `j = 0` (r11 the `ret` tested `== 0` just
  before) is `j = ret` with `ret` laundered right after the test, `if (ret == 0) { __asm__ ("" : "+r" (ret));`:
  without the asm cse folds the copy to `mov #0`. A frame store the original issues before a `*out` store where ours
  keeps source order is a local of another alias set (`long state3`, passed as `(int *)&state3`), and its zero from
  the next loop's counter register is `i = 0; state3 = i; ret = 0; for (; ...)` (GPhoneTask_Process).
- **A constant loaded after a call where ours loads it before**: `jsr; <slot>; mov.l X,r12` for `f(); v = K;` is an
  empty `__asm__ volatile ("");` between the call and the assignment. If the barrier then swaps callee-saved
  registers, separate `__asm__ ("" : : "r" (err));` statements after the assignment rank the other pseudo back:
  1-2 too few, 3-5 right, 8 too many (sNetAccess_SendVersionResponse).
- **Arithmetic on a constant zero**: `mov #0,r1; neg r1,r6; add #115,r6` for a length and `add #0,r5` on an address
  or a loaded count is a local initialised to 0 and never changed (`int pos = 0;` with `f(buf + pos, 115 - pos)` and
  `len = nread + pos`): without a hard register its REG_EQUIV constant is rematerialised at each use after combine
  has run, so the arithmetic stays (sNetAccess_ProcessThread draft).
- **`mov #1,rX; and rX,rY` in a loop's entry test** is `while (rc != 0 && err == 0)` with `err` known 0: fold turns
  the `&&` of two cheap operands into `&` (BRANCH_COST 2), and the rotated entry copy keeps the 1 in a register; the
  bottom test computes `err == 0` as `xor #1` (sNetAccess_ESCSequenceThread, ProcessThread).
- **A call made before an `||` test that does not need it** (`jsr GetTickCount` before `used > 15`, the result used
  by the second operand) is a local assigned before the `if`: `now = f(); if (x > 15 || now - t > 99)`.
- **Ghidra drafts of big switches**: lay the case bodies out in the original's block order (read the jump table:
  target = `braf` address + 4 + entry, group the case values per target) for every switch, nested ones too;
  invert Ghidra's `if (f() == 0 && g() == 0) { ok } else { error }` into the source's `if (f() != 0 || g() != 0)
  { error } else { ok }` (the error block falls through after the tests); give every callee its real prototype
  (a `void` free, the argument counts Ghidra got wrong); and write the sends as `if (Send(...) != 0)` without a
  result temporary: `r = Send(); if (r != 0)` swapped the registers of a `""`/0 constant pair among the stack
  arguments. Ghidra's per-case copies of a load after the first switch (`uVar2 = resp->type` in each arm) are one
  `switch (resp->type)`. sPhone_ProcessResponseNOK went from 1843 to 25 halfwords with these alone.
  Before rewriting a long draft for its block order, compare the order of the string and callback addresses its
  pool loads fetch with the firmware's (out/wip/unpark-pss-a40/border.py, which also prints where the code-size
  drift between the two changes): when they agree, as in sDataAccess_Common_RespCB, the raw count comes from
  section sizes, and diffing one drifting section at a time (`secdiff.py`) finds the cause faster than a rewrite.
- **A register argument loaded in the `jsr` delay slot after a nested call** (`add #-20,r15`, stack arguments
  stored, `jsr inner`, its result stored, then `mov.l @(36,r14),r7` in the outer call's slot): nested in the
  argument list, GCC copies a register argument whose value is a frame MEM (cost over one insn) into a pseudo
  before the inner call (`precompute_register_parameters`), which then lives in a callee-saved register; a
  separate statement for the inner call moves the stack adjust after it. Declaring the inner callee
  `__attribute__((pure))` (after the `__asm__` label) makes the copy REG_EQUIV to its frame slot, so it is reloaded
  in the delay slot instead (sPhone_ProcessResponseNOK, nested `sPhone_ReasonToString`).
  `pure` also keeps identical call blocks in different switch arms apart where flow2 would crossjump them
  (sNetAccess_GetStatCallback's three `ToString(&n->status)` arms, with `-fno-if-conversion` against ce hoisting
  the literal of the other arms above the range check).
- **Redo error-block shape and cse path sweeps under `-fno-if-conversion`**: it changes the block count cse's
  path following walks, so which `if (s != 0)` tests get threaded and which call address cse carries in a saved
  register moves with it. RcssMsgReceive_SmsReadStorages matched with the flag and `if (s != 0) Error(); ok = 0;`
  in the second of three GetNextFV4Name blocks (`ok = 0` first in the others).
- **Read `mov.w` pool constants from the firmware file**: objmatch's `!` comment can show a masked value; a
  `mov.w` of an offset that `add #imm` could encode means the constant is over 127. An `entry + 101` that was
  really `+ 0x101` kept DataAccess_DeviceData_PBEntryEvent parked for rounds.
- **A third address computed inside a pair store**: `v+4`, `v+8`, `v+12` built before the load for `v[1] = v[3] =
  y`, with `v+8` reused by the next statement's `v[2]`, is the far index through a local constant: `int two = 2;
  v[1] = v[two + 1] = y;`. The tree folds `v[3]` to one offset; RTL builds `v + 8` first and cse folds the `+ 4`
  but keeps `v + 8` for the later use. The constant has to be set in the same extended block (an `else` arm
  declares its own). A pointer set in both arms that the original keeps in `r3` is a block-scope local per arm,
  not one shared local: the shared one lands in `r6` and the reloads take `r3` (hglMeshCreate).
- **`movt; tst; movt; neg` then `tst r1,rOk`**: `if (ok) { m = f(); if (m == 0) ok = 0; } if (!ok) ...` with `m`
  still in `r0` on the success path; `ok = m != 0;` gives `negc` and a store (hglMeshCreate).
- **A spilled inline result reloaded straight into the argument register** (`mov.l @(52,r14),r7; tst r7,r7`
  before a call taking it in r7) where ours reloads into r0 and copies (`mov r0,r7`): `x = inline(...);
  __asm__ volatile ("" : : "r" (x));` right after the assignment. Without it the caller's copy merges with the
  inline's spilled local; a use after the call instead gives it a callee-saved register (sNetAccess_WriteCallback,
  73 to 2 halfwords, with the zero-initialiser order found by moving each statement once).
- **Global array of structs indexed by a parameter** (`conns[idx].f` with a `mul.l` per block): fields the original
  reaches as `mov.w #off,r0; mov.l @(r0,rC)` through an element base `rC` are still written `conns[idx].f`; cse
  rebases the indexed address onto a `c = &conns[idx]` pseudo, while `c->f` legitimizes to `add #124; @(28,r)` and
  lets sched2 swap two field accesses that the shared `r0` chain keeps in order. Use `c` only where the original
  adds a small offset to the base (`mov r9,r8; add #4,r8` for `&c->link`). A field address built as `base + off`
  then `add #4` (ours one `base+4` pool constant) is a pointer set before a call and its field taken after it:
  combine does not fold across the call (sdap_event).
- **A loop counter's `mov #0` at the top of a block, ahead of calls**, with the zero stores in between loading a
  fresh `mov #0`: a plain `for (i = 0; ...)` inside the later `if`; ce3 moves the one-insn `i = 0` into the test
  block and sched2 hoists it over the calls. An `i = 0;` written early lets cse take it for the zero stores. A
  counter the original keeps in the same register as another loop's is one variable for both (sdap_event).
- **Switch case bodies laid out in another order than the value tests**: bodies follow source order, so a `case
  2:` body before `case 4:` in the layout is written first; the case-value compare tree does not change.
- **`mov #-8; tst r2,r1` on a sign-extended byte, then `extu.b` for a `switch (x & 7)`**: `*(unsigned char *)p &
  ~7` and `switch (*(unsigned char *)p & 7)`; a `char` field with `& 0xf8` gives `and #248` (sdap_event).
- **A call's argument setup in another order, a callee address in a register the original reuses**: an
  argument written inline (`MsgSend(*c, &m, n, &r, rlen + 20)`) is expanded right before the call; as a local
  set after the preceding call (`int rn = rlen + 20;`) it is computed earlier, which reorders the setup and frees
  the register of a dead argument local for the call address (io-media-nvidia `dsp_ipc_send.cc`, 49 to 0). A
  `-fno-*` flag in a draft's cflags can hide the original's shape: `-fno-strength-reduce` dropped the `dt` count
  and pointer givs that `nv_crc_init.cc` needs. A stale `-fno-optimize-sibling-calls` hides the `jmp @r1` tails of
  an original that sibcalls (`nv_spu_render_ent.cc`); check the neighbours before trusting a draft's flags.
- **A body that repeats an earlier function of its TU, calls to the later ones**: the original inlined the earlier
  functions (GCC inlines a function defined above its caller). When one test spelling can't match both the
  out-of-line copy and the inlined one (`x < 0` against `gw_failed(x)` put the failure block on opposite sides),
  give the caller its own TU with `static inline` copies (io-media-nvidia `nv_conn_link_call.cc`).
- **The same `tst r0,r0` twice in a row, the first branching to a block placed after the function body**: an
  inline helper's `return r;` merging with the caller's own `if (r) return r;`. Jump threading would join the two
  tests if the caller wrote them; behind the inline's return the second test stays and the helper's tail goes out
  of line. Only `-fno-thread-jumps` gave that shape on the caller's flat code; the matched sibling's inline
  `set_attr2` (io-media-nvidia `nv_navctx_time_seek.cc`) gave it on the plain flags (`nv_dec_ctx_seek.cc`, 85 to 36).
  When a flag fixes one spot, grep the matched siblings for the same callees before keeping the flag.
- **An `err = 0` held in a callee-saved register across calls**: the first call's result is only tested (`if
  (failed(f()))`), not stored in `err`, so the initial 0 stays live across the calls.
- **A constant the original holds in a callee-saved register, ours stores straight into a stack argument**: a
  `flag = 0` written before the call is cse'd into the argument; written after it (sched2 still moves it above the
  `jsr`), loop.c hoists the 0 into its own register (`nvti_atapi_disable.cc`).
  When that still lands in the wrong callee-saved register, pin it (`register int zero __asm__("r13") = 0;`,
  declared after the call it must follow) and use `zero` explicitly: cse never puts a hard register in place of a
  constant, so each `= 0` the original takes from it (a stack argument, a member store, a field store inside an
  inline helper, through an extra parameter) has to name it (`nvti_atapi_disable.cc`, 14 to 2).
  The same pin splits one zero the original reuses from a fresh one: `nvrm_open.cc` stores a struct field from the
  first `devctl`'s zero argument (r9) but passes the second `devctl` a new `mov #0`; with `register int zero
  __asm__("r9") = 0;` before the first call, `zero` as its argument and in the field's initialiser, and a plain `0`
  for the second call, cse leaves the second constant alone (the zero block then matches).
- **A `nop` right after a load whose result is tested** (`mov.l @(4,r15),r0; nop; cmp/eq #2,r0`, none in the
  original): the high word of a `long long` read as `(int)(v.a >> 32)` is a DImode load split after reload, and
  the dead low half leaves a `nop` insn. Read the word itself, `((int *)&v.a)[1]` (`nvrm_open.cc`, 17 to 0 with
  the pin above).
- **A word load through `add rB,rI; mov.l @rI` where ours indexes `@(r0,rI)`, a zero register set ahead of it**:
  the low word was read as 64 bits and masked, `*ts |= *(unsigned long long *)&e[i] & 0xffffffffULL;`. A DImode
  address cannot be reg+reg, so the sum gets a register of its own, flow drops the dead high-word load and the
  `and` leaves a zero high word in its own register, which sched2 hoists. A zero-extended word (`*ts |= e[i].lo`)
  gives the indexed load with the zero after it. The high half there was `*ts = e[i].hi; *ts <<= 32;`, not
  `(u64)e[i].hi << 32` (io-media-nvidia `nvma_vip_next.cc`, 9 to 4 with no laundering of `*ts`).
- **`mov #N,rX; add r15,rX` where the original has `mov r15,rX; add #N,rX`**: the frame address `&local + N` was
  hoisted out of a loop by gcse's PRE (`-dG`: `PRE/HOIST: edge`), so its pseudo is a REG_EQUIV that reload
  rematerialises constant first; computed in place it is `mov r15; add #N`. Pinning the argument register or
  laundering the pointer does not stop PRE; a base pointer set inside the loop does (`struct timespec *t = ts;` at
  the top of the body, then `t + 1`): gcse's copy propagation skips hard-register sources, so `t + 1` is not
  transparent in the loop and is not hoisted, and reload later replaces the REG_EQUIV `t` with `r15` in place
  (`nvti_atapi_disable.cc`).
- **`mov.l C,r3; mov this,r8; add r3,r8` for a member at a large offset, where ours has `mov.l C,r8; add this,r8`**:
  the original's constant is a reload register, rematerialised from a shared spilled REG_EQUIV pseudo that does not
  die at the add, so regmove leaves it untied and reload copies `this`. One constant pseudo per use dies at the add
  and regmove ties it to the result. A hard-register constant per use fixes it: `register int k __asm__("r1") =
  0x8760; T *cp = (T *)((char *)this + k);` in each block keeps regmove from tying the sum to the constant, and
  reload copies `this` into the sum's register; the register name only steers allocation (the code uses r3 and r7),
  so try each. Laundering `this` instead (`T *p = this; __asm__ ("" : "+r" (p));`) gives the same copy and add but
  costs the asm insn a cycle in sched2, which then issues an argument load before the add (`nv_dec_ctx_seek.cc`,
  34 to 2 to 0).
- **A cold `if` arm with its own copy of a test, ending in a `bra` to the shared conditional branch**: the arms
  compute the same test in different registers, so crossjumping only merges the branch. Writing the same test in
  both arms gives the same registers and merges the whole arm; one operand read into a local in one arm keeps
  them apart, and bb-reorder puts the `id == 1` arm out of line by itself: `if (id == 1) { if ((e->mask &
  d->caps) != e->val) return 0; } else { id = 1; unsigned int c = d->caps; if ((e->mask & c) != e->val) return
  0; }`. Which arm holds the local and where the assignment sits decide which arm gets which registers (the local
  before `id = 1` lands in `id`'s register; 23, 17, 8 to 0 in `nvma_heap_alloc.cc`). Score such a function over
  every `R` range of its `.bodies` entry: `objmatch.py` stops at the end of a shorter object, so a draft without
  the cold block scores over fewer halfwords (28 of 112 there, really 28 plus the whole cold block).
- **Two constants of an indexed member load in swapped registers** (`mov #12,r4` and the member offset in r13
  where the original has them the other way round): an inline accessor that reads the member into a local first
  (`T &operator[](unsigned i) { T *p = b; return p[i]; }` instead of `return b[i];`) adds a pseudo ahead of the
  others and flips local-alloc's choice (`nv_ts_parser_set_program.cc`, 5 to 1). The `cmp/eq` operand order then
  follows the source's `!=` operands (`m_program != x`, 1 to 0).
- **Two loads into a message array in the wrong order**: with strict aliasing, a field load waits for an earlier
  store into an array of the same type. `m[0] = d->client; m[1] = d->handle;` into `int m[]` keeps the original's
  load, store, load, store only when both fields are `int`; a `long` field is free to move above the store, and
  no store order fixes it (`nvma_heap_alloc.cc`: 4 for the best of 5040 orders with a `long`, 0 with `int`). An
  existing draft's field types are guesses: try `int`/`long` per field before sweeping statement orders.
- **Registers that differ only in a block late in the function**: check the flow2 dump (`-da`, `.flow2`) first; if they are all r1-r7
  there, regrename picked them, and its least-recently-used ticks come from every insn renamed before that block
  in insn order (before bbro). Fix the earlier structure, not the late block (`nvma_ring_term.cc`).
- **A `short` field tested again from its register (`exts.w r7,r0; cmp/eq #-2,r0`) where ours reloads it**: under
  `-fno-force-mem` a compare expands as `sign_extend (mem)`, which cse can't match to the earlier HImode load, and
  a `short` local is promoted to SImode. A hard-register local is not promoted: `register short t __asm__ ("r0")
  = mb->type;` becomes a copy of the earlier load, and regrename moves it off r0. Declare it one block ahead of
  the test (before the preceding `if`): in the same block combine links the copy to the compare and drops the
  `exts.w` as redundant after a sign-extending load (`nv_h264p_mbpart.cc`, 14 to 0; the same local declared at
  the top of the function splits the value over two registers, 9-12).
- **A constant set in the taken arm where ours sets it before the branch** (`mov.w 288,r1; bt` against `bt X; bra
  fail; X: mov.w 288,r1`): ce3 (`-fif-conversion2`, after reload) hoists a cheap set into the test block when the
  other path kills the register. An empty `__asm__ volatile ("");` heading that arm stops it. In the failing arm
  instead it adds a `.align 5` before the next label (`barrier_align` counts the asm against its credit).
  An asm use of a parameter in a cold `return 0` block raises its refs for global's priority without touching the
  hot path's schedule, where the same use in a hot arm reorders its loads (`nv_dvd_vattr.cc`, `mode` r11 against
  the `v_format` address r12).
- **GCC 2.95 (QNX libimg in showScreen)**:
  - An `extu.w` after the first terms of a pixel expression comes from HImode narrowing: the pixel is `uint16_t v`
    and the expression one flat OR (`(v & 0xf800) >> 8 | (v & 0xe000) >> 13 | ... | 0xff000000`); parenthesised
    groups reorder the ORs. No `extu.w` and masks in shared `mov.l` pool words mean a `uint32_t` pixel variable,
    one for head, loop and tail alike.
  - A 2×16-in-32 pair store is one flat OR with the second pixel's shifts folded (`(v2 & 0xf800) << 10`), not
    `e(v1) | e(v2) << 16`, which computes the half and shifts it once.
  - An OR with a constant that comes first in the original (`or r7,r3` before the shifted terms) needs a cast:
    `(uint16_t)(v | 0x8000) | v << 5 | v << 10`.
  - Counter arithmetic before the first body with no entry test (`add #-1`, body, `add #-1; cmp/eq #-1; bf`) is
    `n--; ...; do { } while (n--);`. With a hoisted loop constant, `while (n--)` gives the same rotated shape
    (test duplicated at the top); without one it jumps to the bottom test.
  - A callee-saved register the original doesn't use, with otherwise equal code, can be a term that folds to zero
    (`(v & 0xff) >> 16`): its hoisted constant still takes a register. Drop the dead term.
  - A local stored to its stack slot once after a loop that keeps it in a register is `load_mems`: its address is
    taken (`*(uint16_t *)&v = ...`).
  - A rotate written on `uint16_t` becomes `swap.b`; the original's `shlr8; shll8; or` needs an `unsigned` value.
  - Switch case bodies keep source order while the compare tree follows the sorted values, and jump optimisation
    crossjumps identical `return f;` bodies between switches; an emulator over the getfunc
    (`out/showScreen-work/gfemu.py`) gives the case → body map. It misses some compare trees: check every
    function of the unit is reached.
  - A value computed into one register and copied (`mov r2,r7; and r1,r7`) where ours operates in place:
    `a & (a ^ b)` rather than `(a ^ b) & a` (img_decode_dflt_setup).
  - `x = bpp; x *= n;` keeps the product in `x`'s register (`mul.l r1,r10; sts macl,r10`), where
    `x = bpp * n` goes through a temporary.
  - A call result reused across later loops that the original keeps out of their callee-saved register: give it
    its own block-local (`unsigned index`), and `if (ok) { ... } else return index;` for the original's branch
    direction (img_decode_dflt_choose_format).
  - A long-lived variable that takes r0 from a short temporary wanting it (`and #imm,r0`): global ranks by
    `floor_log2(refs) * refs / live_length`, truncated; read the `.lreg` "used N times across M insns" lines (`-da`).
    Insns that vanish after allocation (`s++; s--;`) lengthen the variable's range and drop it below the temporary
    without changing the final code (img_cvt_argb1555oe_a8, 4*19/75 → 4*19/77).
  - `mov #1,rN; and r0,rN` where the original has `and #1,r0`: the `and` result's pseudo did not get r0. A variable
    reassigned from itself (`ia = ia * 2 | x`) is one pseudo with the later uses, so give the second value its own
    name (`int ia = ia0 * 2 | x`), and put the other use of the source value (`t >> 1`) before the `and` so the
    source dies there and the two can share r0. The operand order of a sum decides which value accumulates:
    `b * 2 + a + 101` adds into `b`'s register like the original, `a + b * 2 + 101` into `a`'s (io-media-nvidia
    `nv_h264_cabac_cbf_cac.cc`, 18 to 8 by ld.py, still parked).
  - A field reloaded (or a pointer kept in a copy) at the start of the block after a test with an early exit: cse
    forgot everything there. 2.95's `cse_end_of_basic_block` stops only at a surviving CODE_LABEL or a loop end, so
    wrap the test and exit in `do { if (n == s->bufsize) return 0; } while (0);`, keeping other loads outside the
    loop (they'd weigh more in allocation). A memory clobber gives the reload but not the copy (io_stream_ctl).
  - A one-statement read-modify-write (`d->flags |= alloc`) whose address/field/value registers come out permuted
    with no ordering fixing it: local-alloc ranks those block-only temporaries. Moving the operands into reused
    function-scope variables hands them to global-alloc, where the registers they hold in other blocks decide
    (`n = d->flags; f = alloc; n |= f; d->flags = n;`, img_decode_dflt_setup).
- **`sts macl,rP; add rBase,rP` (the sum in the product's register)** is an element address used in place
  (`c->s.mbs[i].tbl`); a named pointer (`T *m = &c->s.mbs[i];`) loads the base into the pointer's own pseudo and adds
  the product to it (`mov.l @(16,r7),r6; ...; add r4,r6`), which also reorders the entry's loads
  (`nv_h264_nbr_abc.cc`, 538 to 522).
- **A second frame slot holding the same address in SjLj code** (`this + 0x78` at both 60 and 64): an inline member
  helper whose body spans a throwing call (`void Copy(const Cfg &o) { buf.set(new char[o.size]); memcpy(buf.p, ...); }`)
  keeps its own `this` (and its argument) live across the call, so reload gives them their own slots; the same
  statements in the caller share one (`nv_video_ipc_thread_ctor.cc`).
- **Stores of sibling arms merged into one before regrename**: flow2's cfg cleanup crossjumps after global alloc and
  before regrename, so arms whose stored values all got the same local-alloc register (`*out = ...` in each arm,
  r1) share one store even when the original's renamed registers differ. The original's arms differed at greg time
  already; `-fno-crossjumping` exists in q3.3 but also stops the merges the original keeps (`nv_h264dec_pool_alloc.cc`).

- **Stream readers as inline functions returning 0**: a field reader whose callee-saved `err` register is reused as a
  temporary and set back with `mov #0` partway through a block, and whose 16-bit local read is two plain `mov.b`
  stores (ours an `and`/`or` read-modify-write of the stack word), is the upstream `err = read16(is, (u8 *)&val);
  if (err) goto bail;` pattern with an always-zero inline reader. Byte stores written straight into the local
  (`((u8 *)&v)[0] = p[1];`) hit purge_addressof's register path first; through the inline's pointer parameter they stay
  memory stores, and each `err = 0` ends `err`'s earlier life. io-media-nvidia `mp4_sl_config_read.cc` went 326 to 0
  halfwords with readers `gq_rd8/16/32` that re-read `is->ptr` per byte (a cached `u8 *p` is 151), after hp-rounds of
  prologue scheduling shapes.

- **An `iov_t` array filled base-then-length through a split frame base** (`mov r15,r10; add #64,r10; mov.l
  rX,@(8,r10); mov.l rY,@(12,r10)` for an array at sp+72, where ours builds `&iov[0]` into its own register and
  stores the lengths first): QNX's `SETIOV(&iov[n], addr, len)` macro, `((iov)->iov_base = (void *)(addr),
  (iov)->iov_len = (len))`. Each store's address then stays a frame offset that the SH legitimiser splits into a
  64-aligned base and a displacement, and cse shares that base with other locals near it (`sense[12]`).
  io-media-nvidia `nvti_atapi_command.cc`: 119 to 81 halfwords, 52 with the pins the old shape had needed dropped
  (matched as CNvAtapiQnx Command in `nvti_atapi_open.cc`, below). Once one function of a unit matches, port its
  statements wholesale to the unit's parked siblings before sweeping: Wakeup, Command without the data iov, went
  128 to 41 halfwords with Command's `SETIOV`s, `||` failure test, `int r` scoped in it and plain trace getter
  over a sweep-grown decompiler shape (`if (ok) return 0;`, direct iov stores, `r` at the top).
- **An indexed load with the index in r0** (`shll2 r0; mov.l @(8,r5),r7; mov.l @(r0,r7),r4`) where ours loads the
  base into r0 or adds the two (`add r5,r4; mov.l @r4`): regclass gives the index operand `R0_REGS` only when the
  other operand is marked as a pointer. Read the array pointer into a pointer local first (`T **pids = m_pids; if
  (pids[i]) { T *f = pids[i]; f->Call(); }`); `m_pids[i]` written directly, `*(i + m_pids)` or `i[m_pids]` don't
  change it (io-media-nvidia `nv_ts_parser_input.cc`).
- **Post-increment byte loads** (`mov.b @r2+` four times) where ours has `mov.b @r2; add #3,r2; ...; add #-3,r2`:
  the expressions read the bytes out of address order. Compute the values in the order of their bytes (`b = (p[1] <<
  8) + p[2];` before `c = (p[3] << 8) + p[4];`), and the loads become one walking chain (`nv_ts_parser_input.cc`'s
  PTS read, 83 to 68 normalized lines).
- **A `bt` straight to the loop tail** for a skip arm (`if (bad) { n -= 188; p += 188; continue; }`) where ours
  branches to a `bra` trampoline: our copy of the tail's two statements crossjumps into the real tail only partly,
  because reload gave the copies other registers. Write the arm as `goto next;` to a label before the one tail
  (`nv_ts_parser_input.cc`, 349 to 319 ld.py lines with the pointer local above).
- **A trace getter that is a function-local static**: a guard byte tested, an object's fields stored, `guard = 1`
  and `atexit(<unit's __tcf>)` is what g++ emits for `static T t;` inside an inline getter, with no expect on the
  guard test (g++ 3.3 adds none). Write it as the plain test, the stores through a pointer declared inside the
  `if` and the address taken again for the return: an `__builtin_expect(guard == 0, 0)` the drafts carried moves
  block frequencies and with them the register priorities of the guard, object and print-call pseudos (the print
  address in r13 against r14, the object hoisted over the wrong call). io-media-nvidia CNvAtapiQnx Command went
  52 to 29 that way (a real `static nv_trace t;` with a constructor gives the same code); its matched siblings did
  not care, so check the expect against every function of the unit that inlines the getter.
  The rest was regrename order: the memcpy address renamed into r10 because the `18` chain took r7 first, fixed by
  setting `parts = 3` (in r7 up to devctlv) before the `SETIOV` stores so r7 is busy for them (29 to 7), and three
  stores before the memcpy written in the order the original's registers give for the reverse closing order (7 to 0).

- **Soft-float bit code** (libhybrid `hgfloat.c`, `hgunittobyte.c`, `hgfloatclean.c`): `(x + x) >> 24` on an `unsigned`
  gives `add r1,r1; shlr16; shlr8` (the exponent; `(x >> 23) & 255` gives `shld` and `extu.b`). A `mov.w` constant
  such as `0xff00` is sign-extended, so the source value is `-256`. A mask-then-or on the parameter that goes through
  a temporary first (`mov r4,r3; and r1,r3; mov r3,r4; or r1,r4`) is `m = x & 0x7fffff; x = m | 0x800000;` with `x`
  the reused parameter. A constant used twice, loaded only after the first test and kept in a register, is a local
  assigned after that test (`inf = 0x7f800000;`); initialised at the top it is loaded ahead of the test. A
  parameter returned unchanged on the early path while the long path reuses its register is `if (c) return
  f(g(x)); return x;`, not `x = f(g(x));`. `cmp/hi` against a masked value needs the `(unsigned)` cast. Variable
  shifts by a possibly negative count (`m << e`, `shld`/`shad`) are written as plain C shifts. An exponent shifted in a
  temporary and then copied (`mov r4,r1; add r1,r1; shlr16 r1; shlr8 r1; mov r1,r4; add #-126,r4`) is one statement
  per step on an `unsigned` copy, `t = x; t += t; t >>= 24; e = (int)t - 126;` (`vgiFtoi`, `hgFloatScale`); and
  `cmp/pz; movt; neg; and` is `e &= -(e >= 0);` (a `pos` local gives `not; shld #-31`). A shift either way with the copy
  ahead of the test (`mov r7,r3; cmp/pz r2; neg r2,r1; shld r1,r3; bf; mov r7,r3; shld r1,r3`) is `m = a; if (sh <
  0) m <<= -sh; else m = a >> sh;` (`hgIntToFloat`, `hgFixedToBits`; both arms as `m = a ...` put the copy after
  the `neg`).

- **Status writers with a message buffer** (libtools SCF): `if (h == 0) rc = 2; else if (a == 0) { rc = 8; sprintf(...); } else if ...`
  as one chain gives the firmware's inline `h == 0` block ahead of the body and the status in a stack slot when the
  function is register-starved (`GetKeyInfo`); `if (h != 0) { ... } return rc;` is the other layout. An error block
  written `sprintf(...); rc = 17;` frees the status register for the `h + 64` pointer, `rc = 17; sprintf(...)` pins it
  across the call (`WriteOrgDataLine`). A status stored before a call that the firmware keeps in a callee-saved register
  is the sign of `rc = 9; sprintf(...)`; one stored in the `bsrf` slot may be either. A dead `mov.l r0,@r14` of a
  `realloc` result is a local whose address a later call takes (`SetKeyInfo`: one `buf` passed as `&buf` to
  `GetKeyInfo`). A `static` stub the caller ignores the result of must not be pure: give it an empty `__asm__ volatile`.
  `(unsigned)(kind - 2) > 1` and `x > len` on an `unsigned` pair give `cmp/hi`; `int` gives `cmp/gt`.
- **A shared string table as GOTOFF operands**: one `static const char s[N]` per firmware string (with `aligned(4)`
  and the firmware's padded size) gives `mov.l sym@GOTOFF` + `add`; one array indexed by an offset gives an extra add.
- **A 4-byte struct returned through r2**: a call that sets `r2` to a frame slot and ignores the result returns a
  BLKmode struct (`struct { char s[4]; }`); `struct { int code; }` is SImode and comes back in `r0`. The kept temp
  also keeps its slot, so the next temporary sits after it (`CPMMEDirectedSyncDetailTr::onResult`, `rs->row(0, row)`).
- **Constructor stores after the member initializers**: a field the firmware stores last (`m_id = -1` after the
  strings) is assigned in the member's inline constructor body, not its initializer list (`CPMediaTrackInfoCopy`).
- **One base register for a call and a field store**: `reset(); m_active = 0;` on a member that the firmware reaches
  through one `this + K` register (`mov r8,r4; jsr` then `@(52,r8)`) is an inline member function doing both; written
  out, the call and the store compute the address separately (`CPMMEFolderModeOwner::clear`).
- **Two zero registers for two adjacent words**: `mov #0,r1; mov.l r1,@(8,r14); ...; mov #0,r2; mov.l r2,@(12,r14)`
  next to other zero stores sharing one register is a `long long` field set to 0; a cast `*(long long *)&s.a = 0`
  splits the same but schedules the second store differently (`FolderKey` in `setActive`).
- **A loop test of two comparisons without `extu.b`**: `negc`/`movt` into two registers, then `tst r1,r2` (or
  `and r0,r1; tst r1,r1`), where 3.4 C++ gives `and; extu.b; tst` for `a != 0 && b != 0`, is the same test compared
  with 0: `while ((a != 0 && b != 0) != 0)` makes fold rebuild the comparisons in `int`. The register that gets the
  first `movt` is the first operand (`(!found && node != 0) != 0`). 3.3 gives the `tst r1,r2` for the plain form
  (`Ctemicscpapi::compareGCFAddr`).
- **A member reloaded after `strlen`**: the firmware reloading a pointer between `strlen` calls (`mov.l @r9,r4`
  before each) calls a non-builtin `strlen`; declared as `strlen` it is pure and the load is shared. Use an alias
  (`unsigned hbStrlen(const char *) __asm__("FUN_<plt>")`).
- **A field above 60 loaded without the split**: `add #60,r1; mov.l @r1,r9` after `@(48,r1)`, or `mov.w #128,r0;
  mov.l @(r0,r2),r1`, where a member access gives `add #124; mov.l @(4,rN)`, is an address computed as a value:
  an inline accessor returning `const int &` (`LEGITIMIZE_ADDRESS` splits only memory addresses), the same for a
  `const CHBString &` argument (`Ctemicscpapi::processEvent`). A local pointer copy (`T *p = m_p; p->x`) gives the
  same; a `long long` read through an accessor gives `mov.w K,r1; add rN,r1; mov.l @r1; mov.l @(4,r1)`, and values
  passed by `const int &` from such a field go through `int v = p->field();` copies (`CPSoundSettingsHandler`).
- **Device registers through `<hw/inout.h>`**: in C drivers the same unsplit `mov.w 0x220,r1; add r1,r3; mov.l @r3`
  is `in32(base + 0x220)`, while `mov.w 0x1c0,r0; mov.l r1,@(r0,r3)` is a direct `*(volatile uint32_t *)` store; one
  function can mix both. An `out32` whose address is built after the value comes from the value in a variable first
  (`v = ...; out32(addr, v);`). A 16-bit store of a constant loaded with `mov.l` (`0xfa60`, not `mov.w`) is
  `out16()`, whose promoted `_Uint16t` parameter keeps it positive (pci-sh7785 `hw_config.c`).
- **One register for several list walks**: three loops over the same list sharing one callee-saved register (and the
  firmware's `this` one register higher than ours) use one function-level iterator, not a `for` declaration each
  (`Ctemicscpapi::executeSACReading`, 168 to 5 halfwords).
- **Two separate zero registers among stack arguments** (`mov #0,r1; mov.l r1,@r15; mov #0,r2; mov.l r2,@(4,r15)`)
  are one `long long` parameter (`FUN_09027a18`). The same holds when two adjacent `int` arguments land in
  consecutive callee-saved registers ahead of `this` and earlier parameters (r6/r7 to r9/r10 while `this` gets r13):
  a DImode pseudo has twice the allocation priority (MMI3GApplication `0x90658e8`).
- **Callee-saved registers in the wrong order with identical instructions**: the allocator (`-dl`, `.lreg`: "used N
  times across M insns") ranks pseudos by `floor_log2(refs) / length` before sched2 runs, ties in pseudo order. When
  the firmware has the parameters in r8..r11 in order but its stores in another order, write the stores in parameter
  order (`this` first): sched2 moves the stores that share a base register with a later load ahead of the others
  afterwards. A stack parameter stored last loads ahead of an unrelated store when it is `const int`
  (MMI3GApplication `0x838deb4`, 116 functions).
- **A local's member stored fp-relative (`@(8,r14)`) while its address sits in a callee-saved register** for the
  constructor, later calls and the field at offset 0: the local is a member of a frame struct that starts at fp + 0
  (`struct { Trace trace; M m; } l;`, explicit `init`/`fini`), the calls go through `M &m = l.m;` and the stores
  through `l.m.field`. Member accesses of a struct at fp + 0 expand as `fp + n`; those of a local at fp + 4 expand
  as `(fp + 4) + n` and cse hands them the register that already holds `fp + 4`. The `.rtl` dump (`-da`) shows
  which form an access starts as (MMI3GApplication `0x9098b4c`, 21 functions).
- **`tst r1,r2` on two `negc` truth values** (no `and; extu.b; tst`): the pair is a named `bool valid = a && b;`
  tested in the next `if`; `a && b` inside the condition keeps the QImode `and` and its zero-extension. A flag
  cleared in a loop as `tst r0,r0; subc r1,r1; not r1,r1; and r1,rF` is `if (!call()) flag = false;`, not `flag &=
  call()` (MMI3GApplication `0x9063018`).
- **Each side of a 16-bit compare loaded before the other side's address is formed** (`mov r4,r1; add #2,r1; mov.w
  @r1,r2; mov r5,r1; add #2,r1; mov.w @r1,r1`, two scratch registers): the fields are read through inline accessors
  (`unsigned short b() const { return m_2; }`, `b() == o.b()`). Direct member compares form both addresses first
  and need a third register. An `&&` chain whose first mismatch jumps to a trailing `mov #0,r0` while the others
  use a preloaded r0 is `if (...) return true; else return false;` (MMI3GApplication `0x907b03a`, `0x836a704`).
- **One load stored to two places** (`mov.l @r12,r1; mov.l r1,@(0,r2); mov.l r1,@(4,r14)`) is a chained assignment
  `info.sink = m_state = sink;`; two statements reload the reference after the first store.
- **A byte loaded into the result and zero-extended only at the return** (`mov.b @r2,r10` in the arm, `extu.b
  r10,r8` before `mov r8,r0`): an `unsigned char` return type with an `int` local; an `unsigned char` local
  extends at the load (`CAudioTable::getPriority`).
- **A count loaded before the member's address** (`mov.l @(4,r4),r2; add #4,r3` ahead of `cmp/ge`): read the
  count into a local first, `int n = m_list.count(); if (index < n) return m_list[index];` (`CAudioVector::at`).
- **Two loop exits as branches** where `do { } while (c != -1 && b);` gives `negc`/`and` under `-Os`: write the exits
  as `if (c == -1) break; if (!b) break;`, and a test after the loop on one exit's value is threaded past the other
  exit. Dead `= -1`/`= 0` initializers of the loop's locals move an entry constant from r1 to r2
  (`CAudioManager::foregroundConnection`).

- **The table in r0 and the scaled index as base** (`mov.l @(r0,r2)`, r0 loaded with the table address): regclass
  gives a `REG_POINTER` address operand the base class and the other r0, so `table[i]` puts the index in r0. Read
  the table address into an `int` local first, `int t = (int)table; *(int *)(t + i * 4) = 0;` (an inline `(int)`
  cast is not enough; `CSGTelephonyDevice` destructor).
- **A getter called before `&member` is computed** (`jsr @r0` with the vptr store in its slot, then `this + 20` into
  a slot, where ours computes the address first): `m_name(name())` through an inline wrapper returning
  `const char *const &` (`inline const char *const &name() { return nameRef(); }`), not a `CHBString` returned by
  value or the bare getter (`CSGTelephonyDevice` constructor).
- **A pointer-to-member call with `and #1; tst; bt.s`** where GCC 3.4 gives `xor #1; and #1`: expand the call by
  hand, the virtual arm first: `if (pfn & 1) fn = *(Fn *)(*(char **)(obj + delta) + pfn - 1); else fn = (Fn)pfn;
  fn(obj + delta, ...)`, with `pfn`/`delta` read through a struct cast of the member. `fn = (Fn)pfn` before the `if`
  keeps it live across the vtable load and moves it from r0 to r8 (`CGcfApiCallback::invoke`).
- **Stack parameters copied into frame slots at entry** where the original reads them in place at the use (`mov #64,r3;
  add r14,r3; mov.l @(4,r3),r2`): a tail-call candidate makes the sibling-call pass clear `RTX_UNCHANGING_P` on the
  incoming argument slots, which drops their `REG_EQUIV`. `-fno-optimize-sibling-calls` keeps it.
- **Register parameters in frame slots from the prologue** (`mov.l r5,@r14; mov.l r6,@(4,r14); jsr; mov.l
  r7,@(8,r14)`) while a cse'd callee address takes the callee-saved register ours gives a parameter: the parameters
  are addressable in the original (bound to `const int &` of inlined member constructors). `__asm__("" : : "m"(a),
  "m"(b))` at the end of the function puts them in memory without a barrier at the start.
  A parameter that global alloc spills gives the same prologue store and differs only later: reload loads it into
  the next register of its round robin (r1, r2, r3 in turn across the function) where a memory variable takes a
  local-alloc register, so a value or constant one register off in a block of spilled pointers is a spilled
  parameter, not an `"m"` one. Declared `const`, its spill slot is unchanging and sched2 hoists the loads above
  stores through other pointers (a `mov.l @(4,r14),r3` before the store of a call result): locals only get that
  with constant initializers (folder controller constructor, about 40 instructions to 4).
- **`mov.l rN,@(0,rM)`** is a store through an inline accessor with a constant index (`int &at(char *p, int i) {
  return ((int *)p)[i]; }`, `at(p, 0) = 0`); a plain `*p` or a struct field gives `@rM`.
- **Constructor field stores through one base register per sub-object** (`r1 = this + 0x33c; @(28,r1) ...`) are
  inlined member constructors: write each sub-object's stores through its own `char *p = self + off`, and keep a
  pointer single-use where the original stores through `@(r0,this)` (`{ char *q = self + 0x3b4; *(T *)q = vt; }`).
  A member constructed with call arguments has its address computed before the calls: `char *m = self + off;
  ctor(m, f(), g());`. An out-of-line identity function in the same unit (`T *self() { return this; }`) is marked
  const and shared within a block: declare it `__attribute__((const))`.
- **A constant count loaded before the prologue**: a range check whose bound the firmware loads ahead of the register
  saves (`mov.l @rN,r1` above `mov.l r8,@-r15`) reads an `extern const unsigned`; a plain `extern unsigned` keeps the
  load in the body (`CAudioMixer` helpers).

- **GCC 3.4 `-O3` (PSP3 vdev-flexgps)**:
  - Register choices that differ only in late blocks (an error path's call addresses in r9/r11 against ours in
    r11/r8) come from regrename, which runs before block reordering, so the source order of the arms sets them:
    `if (out != NULL) { copy; return 0; } errno = E; return -1;` matched where `if (out == NULL) {...}` first did not
    (FlexGPS_GPS_HWStatusAbfragen, FlexGPS_Tx with `if (n != len)` first).
  - A short arm that reloads a spilled pointer into a dead callee-saved register (`mov.l @(12,r15),r11` for `ctp`)
    where ours takes r4 is last in the source: `if (nbytes > 0) { ... } else _IO_SET_READ_NBYTES(ctp, 0);` matched
    where the `nbytes <= 0` arm first did not. Reload's register choice follows insn order, so the arm order moves
    it although the block layout stays the same (vdev-flexgps `io_read`).
  - A clamp that tests `cmp/gt` against `max - 1` and jumps with the constant in the `bt.s` slot to the code after
    its `> 0` test (the clamped value is known positive) is `if (n > 54) len = 55; else len = n;` into a `short`;
    `len = n > 54 ? 55 : n` and `len = n; if (...)` compare against 55 and test both paths (RX task draft, 13 to 4).
  - A stack-argument pop deferred past a following struct assignment to the next branch's delay slot: the assignment
    sat in an inner block through a pointer, `{ T *d = &g.x; *d = *u; }`; a plain `g.x = *u` flushes the pop before
    the copy (FlexGPS_startUpdate).
  - A call in tail position that stays `jsr` + `rts` although the types allow a sibcall goes through a function
    pointer variable (`int (*get)(...) = GpsGetUbxConfig; return get(...);`): SH sibcalls need a callee decl
    (FlexGPS_GetUbxConfig).
  - A `memcpy` call from 1-aligned `.rodata` bytes into a small stack array is an array initializer
    `unsigned char a[4] = { ... };`; a string initializer becomes word immediates instead.
  - A field read before a `char` store into a `malloc`ed buffer and reused after it (no reload) needs the builtins
    on: `-fno-builtin` drops `malloc`'s attribute, so the store may alias the field (flexgps_io_write).
  - Case bodies of a `braf` table that end in `break` came out in reverse source order; read the case number from
    the table entry, not from the layout (FlexGPS_getUpdateStatus).
  - String literals of a function are emitted in the order of their first reference in the final code layout, so
    once the code matches the `.rodata` order follows; a literal that is not there came from an earlier function of
    the same unit and is an `s_<address>` extern. The function's name ahead of all its other literals, although
    the code uses it last, is `__func__` (GPS_SetGPSBootMode).
  - A pointer local the original keeps in a frame slot, stored at entry (`mov.l r0,@(4,r15)` with `r0 = 0`) above
    an `&end` slot, with no address taken: a spill. It spills because its initial value reaches the later test on
    every path; a draft that assigns it in a path where the original leaves it alone (`if ((ver = strstr(...)))`
    where the original tests a separate result and sets `ver = r + 8` only when found) lets gcse propagate the
    zero and keeps it in a register (FlexGPS_NMEA_HandleTXT, 332 to 112).
  - Two byte stores the original issues before a load of another field of the same struct are `strcpy(s->a, "")`:
    the builtin's byte store has no field info, so the load stays after it; `s->a[0] = 0` lets sched1 hoist the
    load above both stores (FlexGPS_NMEA_HandleTXT, 112 to 103).
  - A parsing tail with an early `goto done` from the success arm put the success print out of line where the
    original has the failure print out of line: a status value (`minor = -1;` before, `if (minor < 0) fail; else
    ok;` after) gives the original's layout (FlexGPS_NMEA_HandleTXT, 521 to 332).
  - A store to an address-taken local after a call that reads it (`ts.tv_sec = 1;` after `nanosleep(&ts, NULL)`)
    is in the source even when nothing reads it later: GCC 3.4 does not delete dead stores to memory
    (FlexGPS_Manager).
  - When every call passes the same globals (`DbgLvlOut(DbgFd, DbgLvlInfo + n, ...)`), the callee's address and
    `&DbgLvlInfo` get the same ref count, and a few insns of live length decide which one keeps a callee-saved
    register. The other one is reloaded at every call, and most of the function's registers follow from that
    choice. `-fno-function-cse` does not change it (FlexGPS_Manager, vdev-flexgps main, parked).
  - SjLj parameter homes: the entry stores of the parameters to their frame slots are ordered by sched2 priority.
    `this` (`T *const`) has an unchanging slot (`mem/u`). Any other parameter's slot has output dependences on the
    function-context stores (personality, LSDA, jbuf), which raise its priority. A parameter the original stores
    after those stores is declared `const` in the definition (`const UbxFrame *const f`). This matched
    `navTimeutc`'s prologue, and `handleMonHw` went from 12 to 5.
  - A flag-then-`switch` result: `if (fl & 1) { switch (t) { ...; default: v = 0; } } else v = 0;` where
    `int v = 0; if (fl & 1) switch ...` gives `v` another register. That one also lets postreload's move2add turn
    `d + 10` into `add #-1` on the `d + 11` register when both get the same hard register (`navSol`).
  - A bit the original tests and branches past the block on (`shlr2; and #1; tst; bf`), where ours computes an
    `xor #1` first, is a disjunction with an empty arm: `if (a == 0 || (x & 4)) ; else { ... }`, not
    `if (a != 0 && !(x & 4)) { ... }` (`navTimeutc`).
  - A field store whose address the original computes (and in SjLj code spills) before the call that makes the
    value, with a fixup of the value in between, is an inline helper: `m.f = fix(call());`. A local fixed up and
    stored after computes the address after the call (`navVelned`'s headings, `if (h < 0) h += 3600`).
  - loop.c runs twice (`-frerun-loop-opt`). An invariant `this + C` that the first pass leaves in the loop can be
    hoisted by the second, which costs a frame slot in SjLj code. The `-dL` dump lists each pass's `moved to`
    lines. When the original keeps such addresses in the loop, compare its frame against
    `-fno-rerun-loop-opt` (diagnosis only) to see which pass differs (`navSvinfo`, parked).
  - A load of a global the original schedules above a store to a field of another global, where ours keeps it
    below, means the two types have different alias sets: `int` and `long` do not alias, so the field is `long`
    (`FlexGPS_getGPSFlashStatus`: `DbgLvlInfo` loaded before the `flashState` store).
  - A field read right after it is stored (`mov.l r0,@(32,r8); mov.l @(32,r8),r0`) is not necessarily `volatile`:
    the stores in both arms of an `if`/`else` leave the join's read in place. A `volatile` read is never copied into
    a branch's delay slot, so a read the original duplicates into a `bra` slot is a plain one
    (`FlexGPSExtAntennaStateThread`).
  - A `cmp/eq` chain over one value (4, 3, 2) is an `if`/`else if` chain on a local; a `switch` on three cases
    gives a range test. A value compared and then stored elsewhere without a reload was read once into a local.
  - `and #255` after `shlr16` is `(x & 0xff0000) >> 16`; `(x >> 16) & 0xff` gives `extu.b`. When r0 holds the
    return value the same source gives `mov.w 255,rN; and rN,rM`. A sum in the mask's register (`add rX,rMask`)
    is a new variable `y = x + mask`, not `x += mask` (the seed helpers after `FlexGPSExtAntennaStateThread`).
  - A test that jumps straight to the final `return n` past the error check (`n` set to 0 in its delay slot) is
    an empty then-arm around the whole body: `n = 0; if ((a > l) & (l != 3)) ; else { ... if (n < 0) ...; }
    return n;`. An early `return n` or `if (!(...))` gives the `or` form or another layout. Arms that come out in
    the other order matched as `if (l <= 10) { if (fd != 0) A; else B; } else C;` where the `else if` chain did
    not; the last swap of two callee-saved registers (`n` against `fmt`) went with `register int n
    __asm__("r9")` (DbgLvlOutput).

- **Freeing a member**: a null path that stores only the other fields (`mCount`, `mCapacity`) while the `free` path
  stores the pointer as well, from a zero register of its own, is `if (p) { free(p); p = 0; } count = 0; cap = 0;`.
  Clearing the pointer after the `if` makes cse drop or share that store (ndr `TList::clear`, `CValue::~CValue`).
- **Two-way returns of a getter**: `if (a) return x; return y;` and the `?:` form lay out the blocks in opposite
  orders. A name getter whose fall-through returns the loaded pointer is `const char *n = info.mName; if (n == 0)
  n = "unknown"; return n;`; a type test whose fall-through returns 0 is `return t == &type ? this : 0;`. Try both
  forms (and a local) before anything else on a 10-20 instruction function. A `cast` that falls through to `return
  this` and reaches the base class's `cast` (a sibling call) last is `if (__builtin_expect(info == &cls, 1)) return
  this; return Base::cast(info);` (ndr `CIOSRoot::cast`, `CInGps::cast`); every plain `if`/`?:` order puts the
  base call first.
- **Error path through the common return**: a failed call whose path jumps to the shared `mov r11,r0` epilogue
  instead of returning the constant it was tested against (`fd == -1`) is `if (fd == -1) { ... } else { ... }
  return fd;`. An early `return fd;` makes GCC return `-1` from its own epilogue (ndr `CInGps::openDevice`).
- **Flags polled by a thread are `volatile`**: a flag store that stays ahead of a compare instead of filling the
  branch delay slot, and flag stores that keep their source order around the vptr store, mean `volatile` members
  (ndr `CThread::mRunning`).
- **A default set in a call's delay slot**: `mov #-1,rN` in the `jsr` slot of a call whose result is compared next,
  with only the other value assigned after the compare, is `if (r != size) n = -1; else n = l + 16;`: if-conversion
  turns the `else` pair into the default store ahead of the test. `n = -1; if (r == size) n = ...;` keeps the `-1`
  in its own register range, which changes the allocation of everything around it (ndr `CInGps::threadRun`).
- **A null test of an extern array's address**: `mov.l &x,r5; tst r5,r5; bt` before reading `x[0]` is a weak
  declaration (`extern char x[] __attribute__((weak))`); for a plain extern array fold drops the test (ndr
  `CInCh5::threadInit`).
- **A missing varargs argument**: pool words shifted by one slot through the rest of the function, with a register
  loaded just before a trace call and never used, is a printf-style call that passes that value.

- **Case blocks with a rotating register** (GCC 3.4 `-O3` turns on `-frename-registers`): regrename walks the
  blocks before bb-reorder, in source order of the cases, and gives each block's temporary the least recently
  picked free register. Six candidates make a period-6 cycle over the case bodies; group the cases by the
  register the firmware shows and put the groups in cycle order. That matched vdev-flexgps
  `UbxCreator::create` (18 CFG cases) after a greedy order search stalled at 26 halfwords.
- **Spilled flags stored as `@(r0,r14)` in some case blocks and as `mov.w X,rB; add r14,rB; mov.l rV,@(d,rB)` in
  others** (GCC 3.4 `-O2`, large frame): reload hands out its spill registers round-robin over the whole function in
  insn order, and postreload's reload_combine turns the base form into the `r0` form only where the stored value did
  not land in r0. So the pattern follows the cases' order in the source; bb-reorder keeps the firmware layout
  whatever that order is. A greedy move search over the case order found it (srv-starter-ClientQNX, 734 to 616).
- **A frame struct's address in the next callee-saved register (r10) where the original has the first (r8), with a
  block's call addresses and tables in r8/r9 instead** (GCC 3.4 `-O2`): the address pseudo is live from the block
  that fills the struct and calls with it into the block that prints it, so global-alloc gives it a register only
  after local-alloc handed r8, r9 to that block's own pseudos, in order of birth when the block is cold (every
  priority rounds to 0). The original reads the struct through a pointer variable that is initialised at its
  declaration and assigned in the printing block: `package_info *pInfo = 0; ... else { pInfo = &info; ...
  pInfo->name ...}`. cse's `make_regs_eqv` makes the copy's destination the canonical register when it is first
  used before the current path (the dead initialiser) or last used after it, so the block's accesses keep `pInfo`
  where a pointer declared in the block is replaced by the older address pseudo. Flow then deletes the
  initialiser, `pInfo` is local to the block and born first, takes r8, and the address pseudo dies at the copy and
  gets r8 by copy preference. One pointer assigned in two blocks is a two-block pseudo again: give each block its
  own (srv-starter-ClientQNX `main`, 65 to 0; every other block's r8/r9/r10 rotation came from regrename's ticks).
- **`(a == 0 && b == 0)` as `or`/`tst` versus two tests, or `!a && !b && c` grouped one way**: GCC 3.4's
  `fold_truthop` merges two compares only when both operands have the same type, and with BRANCH_COST 2 (`-m4`)
  `a && b` on simple operands becomes `&`. Flags of two types (`unsigned` and `int`) pin which pairs merge.
- **A struct's fields loaded from the frame after a call (`mov.w @(r0,r14)`) where ours keeps its address in a
  callee-saved register**: a 4-byte struct of two `unsigned short`s is BLKmode and its address gets CSEd; give it
  4-byte alignment, so it gets SImode and an ADDRESSOF, and its uses become separate frame addresses after the
  addressof pass. `-fno-rerun-cse-after-loop` keeps those apart where cse2 would merge them (address-taken `int`s).
- **`if (a) return 0; if (b) return 0;`** where the firmware's early returns branch into the shared epilogue with
  `mov #0,r0` in the slot; `if (a || b) return 0;` got a duplicated epilogue (`createFromString`, 179 to 9).
- **`*(p + n) = f();`** loads `p` before the call and adds `n` after; `p[n] = f();` indexes after the call.
- **A chained zero store** (`a = b = c = 0;`) gives three value stores then three zero stores where single
  statements interleave them (`getUbxConfigInfo`).

- **Case bodies that differ only in registers** (one body in r2/r1/r8, the next in r6/r0/r7, swapped against ours)
  want the `case` labels in another source order: regrename follows the order of the bodies, not of the dispatch
  tests. Sweep the label permutations (ndr `CDiagnosis::notify`).
- **One shared return block** that bb-reorder duplicates in ours (`if (a) { if (b) x(); else y(); } return 0;`):
  an early `if (!a) return 0;` for the outer test keeps the original's branch back to one epilogue (ndr
  `CServerSocketTask::setPort`).
- **A callee left in asm that is empty**: defined in C in the same unit it is inferred `const` and every call to it
  disappears. Keep it declared only, with its asm label, when the original calls it.
- **A `return -1` sharing the `negc` constant**: `mov #-1,r0` ahead of `negc r0,r1` with the early exit returning
  `r0` is an early `return -1;`, not an `int r = -1` returned at the end (ndr `CSocketBase::send`).

- **Frame setup ahead of a flag load** (`mov r15,r14` before the `mov.l @rG,r1; tst`, where ours puts it in the
  branch's delay slot): the global flag is `volatile` (ndr `CResMgr::loop`).
- **A join variable reached from several exits** (`return r` through one register, `r = EINTR` stored to it): nest
  the tests and put the positive arm first (`if (ocb != 0) { ... } else { err(); } return r;`); `&&` chains add
  `movt`/`negc`/`and` and an early `return` in the error arm gives its own epilogue (ndr `CResMgr` unblock).

- **A 64-bit field cleared low word first from two zero registers** (`mov #0,r6; mov #0,r5`, stores to `+40` then
  `+44`): the source assigns an `unsigned` zero (`x.nbytes = 0U;`); a plain `0` gives one register, high word first
  (ndr `CIDNode::openAttr`).

- **A short `if` body that ours moves out of line** (a `bf` to the end of the function and a `bra` back) where the
  original keeps it inline after a `bt` past it: the test is `__builtin_expect(p != 0, 1)` (ndr HFS `open_name` and
  `close_ocb`, the `v5()` node test).

- **Inline members called out of line**: a `jsr` to a class's linkonce D1 at the end of a function that only builds
  a local of that class, or a one-store setter reached by a call, where the rest of the unit is ordinary C++, means
  the unit was built with `-fno-inline`. Under it a large `m_data()` member is cleared through a `memset` call and
  a member written as `p->m_skip = 0` must stay a direct store (ndr NavLibs `GpsNormalizer.cc`).
- **A float constant reloaded from the pool after a call** where ours saves `fr12` in the prologue and keeps the
  constant there: cse2 merged the two loads, so the file's flags need `-fno-rerun-cse-after-loop` (ndr
  `GpsNormalizer` constructor). The same flag shows when an `int` or small struct local whose address goes to a
  call is read back through `mov.w off,r0; mov.l @(r0,r14)` where ours keeps the address in a callee-saved register,
  and when `&buf[i + 1]` of a global array loads `buf+1` from the pool where ours adds 1 to the register holding
  `buf` (ndr `COutDeadReckoning::notify`, `consoleInput`).
- **A float pool word one or two ulps from the textbook value**: the source wrote a rounded literal
  (`0.00981f` for g/1000, `57.2957764f`, `0.101936795f` for 1/9.81). Print the word with `%.9g` and use that
  (ndr `CSensorPhalanx::Msg27`).
- **A member array cleared by pairs of `mov.l` from two zero registers** (`mov #0,r5; mov #0,r2`, alternating, with
  the base re-legitimized at each array start): the array is value-initialized in the constructor's mem-initializer
  list (`m2c()`), cleared by pieces in DImode; element stores or a `long long` array put the base elsewhere (ndr
  `WheelData`).
- **`memset` calls at the head of a constructor followed by zero stores the body repeats**: the arrays are
  value-initialized in the mem-initializer list (`mP(), mPold(), mA(), mDx(), mQ()`): the large ones become
  `memset`, the small ones paired zero-register stores, all ahead of the body (ndr `CKalman<5>`/`<6>`). The order
  of the body's stores to members past the `add #imm` range decides which pool offset loads into which register.
- **A varargs trace whose `this` loads before the stack argument is pushed**: the call is a member call on the
  object (`tracer()->Trace(...)`), not a free function given the object as first argument (ndr `WheelData::Set`).
- **An error call reached by a branch while the success path falls through**, crossjumped with another copy
  of the same call: write the test positive with the error last, `if (p != 0) { ... } else err(...);`
  (ndr `CTransTel` constructor).
- **A store under `== 1` moved out of line to the function's end**: the equality is predicted false. Naming the
  test, `int m = x == 1; if (m) g = 0;`, keeps the store inline (ndr `CSensorPhalanx::Finish`). Likewise
  `int valid = a->flags & 1; if (valid == 0) return;` gives `and #1; tst; bt` where `if (!(a->flags & 1))`
  folds to `tst #1` (`Msg27`), and two separate `if (v > 999) return; if (v <= -1000) return;` keep the two
  compares that `||` folds into one range test.
- **A pool word that differs only in the import address** of a libc call: two PLT entries for related functions
  (`abs` and `labs`); look the address up in the link description (ndr `parseResiduals`, `labs`).
- **Temporaries of `const int &` arguments in reverse order** (the last argument's temporary at the lower frame
  offset, its store first): the call sits in an inline constructor that takes the values as `int` and passes
  references to its parameters; constructed in the mem-initializer list it also runs before the later members
  (ndr `TCollection(void *, int, int, int)` calling `init(..., const int &, const int &)`).
- **A cleanup call after a later member's destructor**: the call is that member's own destructor, not a statement
  in the owner's destructor body (ndr `CTransTelBuffer` and `~TCollection`).

- **A virtual call whose vtable load comes before the argument's call** (`mov.l @r9,r8` ahead of `jsr` for the
  argument, the slot loaded from r8 after it): the argument is a temporary built inside the call expression,
  `update2(CValue((long)state()), -1)`; a named local is built first and reloads the vptr (ndr `CDiagState`).
- **A field compared, then reloaded for the return** (`if (t == -1) t = start(&t); return t != -1;` gives one load
  on the early path and a reload after the join); two `return` statements cse the first load (ndr
  `CDiagState::startTimer`).
- **A function-local static object** is matched with the object, its guard byte and the `atexit` destructor
  `__tcf_0` mapped by address in `asmtree-syms` (ndr `CDebug::instance`).
- **A boolean return written as two returns**: `if (*out != 0) return 1; return 0;` where ours wrote
  `return *out != 0;` (or `?:`, or an `if (*out == 0)` form) moved the loop index and a parameter into each other's
  callee-saved registers over the whole function; the tail shape is worth a sweep even when the first difference
  is at the top (ndr `mcFindCommand`, 56 to 0).
- **A retry loop whose exit test is repeated after the wait** (`delay(10); r == 11; bt` back to the call, the
  error messages as tail calls `jmp @r2`): the `switch` on the result sits inside the `do { } while (r == EAGAIN)`
  with `return` in every other case; a `while` around the call with the `switch` after it gives the plain loop.
  The case order then picks the registers of the per-case call addresses (ndr `mcLockOut`, 120 to 0).
- **`add #imm` to a struct pointer before a far field load** (`mov.w #0xe8,r7; add r7,r8; mov.l @r8,r6`) where ours
  splits the offset into an add and an `@(disp,rN)`: the field is read through a pointer local
  (`unsigned *m = &b->marker; if (*m != ...)`). An `if (x > N) a++; else b[x]++;` laid out the other way round is
  the reverse condition (ndr `mcLogBuffer`, 87 to 0).
- **A `memcpy` call with a constant length in a C unit with builtins**: the length is a variable at tree level
  (`len = 19; ... memcpy(buf, s, len)`, folded by cse later); a literal 19 is inlined as moves (ndr
  `mcOpenChannel`). A destination of unknown alignment keeps a constant-length call too.
- **A `char` parameter in two registers** (`exts.b r4,r8; mov r8,r10`, r10 shifted for an index): a block reads
  an `int c = ch;` copy declared with the other locals (ndr `mcOpenChannel`).
- **Two calls differing in one argument kept apart** (`if (h == 0) log(.., "none"); else log(.., h);` with each
  call in its own block): crossjumping merges them into one call unless the test carries
  `__builtin_expect` (ndr `mcCmdHelp`, 43 to 12).
- **Three returns where ours if-converts**: `int r = A; if (!done) { done = 1; r = f() ? 0 : B; } return r;` turns
  into a branch-free select; the original's separate `return` blocks (`bt.s` to an out-of-line `mov.w B,r0`) are
  early returns, `if (done) return A; done = 1; if (f()) return 0; return B;` (ndr `streamFinish`, 14 to 0).
- **A character array initialised from a string literal in a block** (`char tmp[7] = "??????";`) copies from the
  literal (`mov.l @r9+`, `mov.w`, `mov.b`) where `strcpy` or `memcpy` with builtins store immediates (ndr `mcName`).
- **A 6-byte struct copied by a `memcpy(dst, src, 6)` call** whose element address is `extu.w idx; mul.l #6` is the
  struct assignment `a[i] = *p;` (BLKmode copy through `memcpy`); an explicit `memcpy(&a[i], p, 6)` scales the
  `unsigned short` index with `mulu.w` (ndr `GyroKalman::GyroMove`).
- **Three fields loaded before the first store into a local struct**: read them into locals first (`k = g->time;
  a = g->temp; b = g->rate; t.tick = k; t.a = a; t.b = b;`); assigned field by field, each store sits between the
  loads because the frame store may alias the source under `-fno-strict-aliasing` (ndr `GyroKalman::Gyro`; the
  load order decides the registers, sweep it).
- **`tst rX,rX; movt rN; add #1,rN`** is `x != 0 ? 1 : 2`; `(x == 0) + 1` and `!x + 1` give `subc`/`not`/`add #2`
  (ndr `GyroKalman::GpsCheck`).
- **`n++; if (n & 1) n++;` against `n += n & 1`**: rounding a length up to even with a branch is the `if` form; the
  `+=` form computes `n & 1` in a copy (ndr `CSensorPhalanx::Save`).
- **A field read as `@(off2, base + off1)` with both offsets unfolded** (`this + 0x5a4`, then `+ 0x4a0`, then
  `@(r0=0x200)`): the access goes through inline accessors, one per sub-object (`biasCount(&k->mBiasKalman)` from
  `biasCount(&mKalman)`): each inlined `this` is its own pseudo, so cse cannot fold the offsets (ndr
  `CSensorPhalanx::SetTemp`).
- **`neg` hoisted above the sign test** (`exts.w r10,r2; neg r2,r7; cmp/pz r2; bf.s; exts.w r7,r3; mov r2,r3`) is
  `short a = -d; if (d >= 0) a = d;`; `d < 0 ? -d : d` keeps the negation in its own block, and `abs()` is a call
  under `-fno-builtin` (ndr `CSensorPhalanx::SetTemp`).
- **Two values both computed before either is added** (`fr2 = valid ? x : 0; fr3 = valid ? y : 0;`, then both
  `fadd`s): assign the inline getters to locals first, then update the targets (ndr `CSensorPhalanx::Wheel`).
- **A member count reloaded after a byte store into the member array** (`mov.b r1,@r2; mov.l @(36,r4),r1; add #1`):
  `*(m_data + m_length) = c; m_length++;`. `m_data[m_length] = c` is a component reference that alias analysis
  keeps apart from `m_length`, so the count stays in a register (MMI3GApplication `TStaticString30::append`).
- **An empty out-of-line destructor called at the end of the function** (`jsr` to an `rts`-only function with a
  local's address): declare the destructor without defining it in the unit. Defined there, it is inlined away, the
  local's address is no longer live to the end and takes a higher-priority register, which renumbers every
  callee-saved register (MMI3GApplication `CRGWgtAudiManeuverDescriptor::setTurn`, 65 to 0).
- **Two adjacent `int` fields both loaded before either is stored** (`mov.l @(40,r1),r2; mov.l @(36,r1),r1`, then
  the two stores): a two-member struct assigned whole (`info.m_pair = m_pos.m_pair;`) or both read into locals
  first; field by field, each store sits between the loads under `-fno-strict-aliasing` (MMI3GApplication
  `CRGManeuver::getManInfo`).
- **`(c == 1) | flags` with the byte compare evaluated before the `int` load**: `int end = c == 1; x = flags | end;`
  as two statements; written as one expression, either operand order loads `flags` first (MMI3GApplication
  `CRGManeuver::getManInfo`).
- **`tst r6,r6; subc r1,r1; add #1,r1` into a temporary copied later**: `int i; if (x) i = 1; else i = 0;` gives
  `subc` and `add #1` (`x ? 1 : 0`, `x != 0` and `!!x` give `negc`), but computes in place in the variable's
  register (`mov r1,r9; subc r1,r9; add #1,r9`). The temporary is `register int t __asm__("r1");` set by the
  `if`/`else`, `int i = t;`, and an input-only `__asm__("" : : "r"(t));` after the code that first uses `i`
  (MMI3GApplication `setExit`). An asm without outputs is volatile: placed right after the copy it also pins the
  instructions around it, and dbr no longer fills the next branch's delay slot.
- **Identical case bodies in a switch under `-fno-crossjumping`** stay separate copies, one per source body, and
  jump-table entries that share a body are one body with several labels. A jump-table entry that points at a body
  storing the same value as the code before the switch, with the out-of-range test going past it, is an explicit
  `case` list (`case 4: case 24: ... case 31: action = 0; break;`), not `default` (MMI3GApplication
  `getManInfoKombiAndAction`).
- **A flag the firmware keeps materialized** (`mov #0,r8` before a call, `tst r8,r8` on a path where it is known
  zero, `mov #1,r8; tst r8,r8` on the other) is threaded away by cse and the `-Os` gcse jump bypass, which only track
  pseudos: declare it `register int ok __asm__("r8") = 0;` after the last use of the value r8 held
  (MMI3GApplication `CGBluetoothDevCtrl` 0x8f86624, 49 to 0).
- **Two zero registers for one store pair** (`mov #0,r1; mov #0,r2; mov.l r1,@(4,r14); mov.l r2,@(8,r14)`):
  - into a stack struct passed by reference with the object load after them, `P2 p = { 0, 0 };
    __asm__("" : : "m"(p));` keeps the stores ahead of the load (an output-less asm is a sched2 barrier) and the
    second zero (MMI3GApplication TestDefault sinks);
  - into a member pair, it is one `long long` member stored as 0 (0x8988890).
- **A switch with a decision tree** (`cmp/eq #1`, `cmp/gt`, `tst`) needs every case node to survive to expansion:
  an arm whose store cse later deletes (`case 0: b = 1;` after `int b = 1;`) keeps its node, and an arm that must
  keep a constant store needs a value cse cannot equate with the live constant (`case 2: b = a != 0;` stores
  `mov #1` fresh) (MMI3GApplication `setMICMuteState`).
- **Stores into two sub-objects come out in another order than the source**: when both sub-objects are the same
  struct type, stores to different fields of them do not depend on each other in sched2 (non-overlapping component
  refs), so it reorders them around the argument setup. Two distinct struct types pin the source order
  (MMI3GApplication 0x87ae884).
- **Stack-argument loads ahead of the payload stores** (`mov.l @(40,r14),r1` before the stores it follows in the
  source): the parameter is `const` (`const int d`, `const void *const key`). Its incoming slot is then an
  unchanging MEM, which no store conflicts with (MMI3GApplication 0x8f6455c).
- **`mov.l rN,@(8,r14)` where the build stores `@(4,r6)` through the argument register**: the two words are one
  `long long` parameter or field. cse does not fold `(plus (plus fp 4) 4)` (0x8771e3c). The same holds for copies:
  `mov.l @r5,r1; mov.l @(4,r5),r2; mov.l r1,@r4; mov.l r2,@(4,r4)` with r1/r2 alternating is a `long long` member
  assignment, not two ints, which reuse r1 (0x879da68).
- **Two callee-saved registers swapped between a pointer and a counter**: the allocator breaks the tie by live
  length. Move the statement that starts one of them (`r = 3;` before `Sub *s = &m_bc;`), or pass a by-value inline
  getter (`count()`) in a varargs call so its load sits before the stack pushes (0x87d2414, 0x87d1b98).
- **Varargs with a `long long` after two ints**: the `long long` does not fit r6:r7 and goes to the stack, and the
  next int still takes r7. Element references taken before a trace call (`const E &e1 = list[i];`) give the
  firmware's bounds-check order (0x87a63c8).
- **A receiver loaded before the arguments are built, with `&key` recomputed** (`mov #4,r5; add r14,r5` twice):
  the temporaries are built in the argument list (`f(CHBString(sql), ...)`, `find(x)->set(T(m_20))`), not in named
  locals (0x87d28d8).
- **Two stack words where the first is a field and the second a zero set early in its own register**
  (`mov #0,r2` at entry, `mov.l r1,@r15; mov.l r2,@(4,r15)`), with further zeros in fresh registers: one
  `long long` parameter given an `unsigned` value, the zero being its extension (0x879a700).
- **A 12-byte `remove` with the two `mul.l` in firmware order** is
  `while (i < m_count) m_data[j++] = m_data[i++];` (0x87b3674).
- **A value left in r6 before a two-argument call** is a third argument the callee ignores (0x879e794). A frame
  copy of an argument before a `const int &` call is a `const unsigned &` passed on (0x8793b60), and
  `mov.w off,r0; mov.l @(r0,rN),..` for a far field is a `const int &` inline getter (0x87857ac).
- **`jsr` + `rts` where every shape gives a tail `jmp`**: the unit was built with `-fno-optimize-sibling-calls`
  (0x87ae6d4, 0x8f630ec).

- **Float parameters kept in `fr12`-`fr15` in a rotated order** (`fmov fr5,fr15; fmov fr4,fr12; ...`): pass them
  on to a `static __inline__` helper that uses them (`vgiColorToQ14(c, r, g, b, a)`); the helper's parameter
  copies change the allocation order (libhybrid `vgiStateSetPaint`).
- **A pointer loaded into `r4` for a call where the firmware uses `r3`**: the local is reused later for another
  pointer; give each use its own (block-scope) local.
- **A float load whose address is built only after the other operand is loaded** (`add #4,r1; fmov @r1,fr2; mov
  r0,r1; add #4,r1; fmov @r1,fr1`): the comparison goes through an inline `feq(a, b)` (parameters loaded in order);
  written as `x[1] == y[1]` both addresses come first. Its `negc`-free branch stays as long as it is tested in an
  `if`.
- **An argument computed after the earlier argument's inline helper ran** (`flds` before a shift): inline calls in
  an argument list are evaluated first; the firmware's right-to-left order comes from a plain local assigned before
  the call.
- **A `return 0` block reached both from a test before the float code and from the float tests, placed before the
  rest**: `if (a && b) { ...; if (float tests) goto match; } return 0; match: ...` (libhybrid `vgiStateEqual`).
  Early `return 0`s merge with the later integer failures instead and move the block to the end.

- **A final boolean computed with a fresh `mov #-1` after `movt`/`tst`** (`movt r1; tst r1,r1; mov #-1,r1; negc
  r1,r0`): `if (cond) return 0; return 1;`. The store-flag sequence comes from if-conversion after CSE, so its
  constant is not shared; `return !cond;` reuses the earlier `-1` (libhybrid `hgeglConfigMatches`).
- **A constant reloaded at each group of tests** (`mov #-1,r3` at the start of some `||` chains only): each group is
  its own `if (...) return 0;`; one long `||` keeps the constant in one register throughout.
- **Two memory operands loaded after both addresses are built** (`add #64,r1; add #64,r3; mov.l @(40,r1),r2;
  mov.l @(40,r3),r0`) where single loads alternate: the two loads are operands of one binary expression (`a & b`
  passed to the helper), not separate helper parameters.
- **A call result changed in place on `r0` before it is passed on** (`xor r8,r0; mov r0,r5`): the calls are nested
  (`f(a, g(b) ^ k)`); with `t = g(b); t = f(a, t ^ k);` the `xor` writes the argument register.

- **`mov.l rX,@(0,rN)` where ours has `@rN`**: the store is through the original base with an offset past 60
  (`fmt[16]`), which legitimizes to `fmt + 64` plus `0` and shares the base register; through a pointer already
  built as `fmt + 16` it is `@rN`.
- **A stack argument read from its slot at every use** is a parameter pseudo that lost the last callee-saved
  register and lives in its incoming slot; the winner is decided by reference count (`floor_log2(refs) * refs`),
  so one extra use (a null test) keeps it in a register.
- **One pointer copied to a callee-saved register at a loop body's start while the others are used in place**
  (`mov r8,r11` and `r11` used throughout, but the outer parameter and the state stay in `r9`/`fr12`): the body is an
  `always_inline` helper; its parameters become fresh copies unless both the helper's parameter and the caller's
  variable are `const`-qualified (`HGEGLState *const s`), which substitutes the caller's variable.
- **Nested `if (a) if (b)` and `if (a && b)` differ**: the `&&` form lets jump optimisation share the failure
  target differently; keep each test its own `if` when the original branches to two places (libhybrid
  `hgeglContextDestroy`).
- **Zero stores alternating between two registers** (`mov #0,r1; mov #0,r2; mov.l r1,@r0; mov.l r1,@(8,r0);
  mov.l r2,@(12,r0)...`): `memset(p, 0, sizeof *p)` expanded inline as DImode pieces; field-by-field zeroing shares one
  register (libhybrid `hgeglDisplayFor`).
- **Two flags combined with `movt`/`movt`/`or` before one branch**: a non-short-circuit `(a == 0) | (b > 2)` test.

### HMI C++ classes (MMI3GApplication `CDataDisplayPresCtrl`)

- **Matching loop**: `tools/matchsrc.sh` cannot target MMI3GApplication (its `gen/layout.txt` has only `region`
  lines, and it reads only `asmtree-cflags:`); use `tools/clscheck.py` per file. `tools/match.py` on an object built
  with `-ffunction-sections` can compare an empty `.text` and report "identical": link with a script that puts
  `.text.FUN_x` first and compare that section's size. Units with function-local statics emit `__tcf_N` first.
- **Far member reads**: a field read as `mov.w #K,r0; mov.l @(r0,rThis)` or `add #100,rN; mov.l @rN` where a plain
  member gives `add #64; @(36,..)` goes through an inline `const int &` accessor; a constant store with the zero in
  another register likewise through an inline setter taking `const int &`. A store through a fully computed
  address instead of `@(r0,rN)` is `int z = 0; a[i] = z;`.
- **A member object's base kept in a register** (`add #56` to a copy of `this`, then `mov.w #K,r0; mov.l @(r0,rB)`,
  and a later store split as `add #0xfc; @(40,rB)` off the same base): the fields belong to an embedded object read
  and written through that object's own inline `const int &` getter and setter; plain `m_obj.x` folds the offset into
  `this` (COnOffFSMHandler `m_data` at `+56`).
- **A base conversion null-checked in one function and not in another** (`tst rT,rT; bf.s; add #24,r5; mov #0,r5`):
  `this` converts unchecked, a copy does not: `COnOffFSMHandler *self = this; f(self);`. When the checked pointer is
  formed before the callee object is loaded (`tst` first, then `mov.w #0x194,r0; mov.l @(r0,rT)`), pass it through an
  inline member helper (`void setReclaims(Base *l, int on) { m_sys->reclaims(l, on); }`).
- **`cmp/eq #1; movt; cmp/eq #6; movt; or; tst` with no `extu.b`**: `||` and `|` on the compares give a bool and an
  extra `extu.b`; an inline `int either(int a, int b) { return a | b; }` gives the firmware shape.
- **An if chain whose later test's block comes first** (`cmp/eq #A; bt far`, then `cmp/eq #B` falling into B's block)
  is a `switch` with `case B` written before `case A`: the tests follow the case values, the blocks the source order.
- **One callee, one declaration**: a callee reached through two declarations with the same `__asm__` label (a
  member constructor and a free function, say) gets two pool entries, since GCC compares the symbol strings by
  pointer. Call it through one declaration: write the constructor as a real class with `asmtree-syms`.
- **A field address CSE'd onto an earlier base**: when a later `self + K` load reuses the `add #64` base of an
  earlier store (`@(44,r10)` and an extra callee-saved register) and the firmware recomputes `add #K; mov.l @r1`,
  launder the pointer: `int *p = (int *)(self + K); __asm__ volatile ("" : "+r"(p)); ... *p`.
- **A narrow parameter spilled to the frame** (`mov.w r6,@r14` before the first call, `mov.w @r14,r1` reloaded
  for a store after it) is passed by `const short &` to an inline setter, which makes it addressable; a plain
  `short` store keeps it in a callee-saved register.
- **`__movstrSI12_i4` keeps r4-r7**: a message pointer held in `r7` across the 12-byte struct copy is GCC's own
  choice. A later `add #K,r4` on the copy's destination, or `r7 = m + 56` set before the copy, is a local base
  (`char *d = m + 56; *(S12 *)d = *b; set(d + K, c);`); `m + 56 + K` recomputes from `m`.
- **A small class returned through `r2`**: an 8-byte struct comes back in `r0`/`r1`; a declared destructor makes it
  non-POD and returned through the hidden `r2` pointer (`T f(char *p) { return T(p + 4, 1); }`).
- **`delete[]` of elements with a virtual destructor** calls vtable slot 0 on each element from the end
  (`mov.l @r8,r1; mov.l @r1,r1; jsr @r1`) before `operator delete[](p - 4)`; a CHBList destructor is
  `~L() { delete[] data; data = 0; }` with the default member's destructor after it.
- **A destructor that stores the vptr and walks a member array backwards** calling each element's slot 0 is an
  empty `C::~C() {}` of a class with a member array `E arr[N]` whose `E` has a virtual destructor. Map `_ZTV` to the
  stored vptr minus 8 and declare an undefined `virtual void k();` before the destructor: the first declared
  non-inline virtual is the key function, so the vtable stays external. The base
  and complete destructors share that vtable, so put each in its own file.
- **Consecutive loops over the same bound share one induction variable**: `int i; for (i = 0; ...) ...;
  for (i = 0; ...) ...;` lets GCC thread the exit of an empty first loop past the second loop's test and keep the
  bound's offset in `r0` (`mov.b @(r0,r8)` without a fresh `mov.w`); `for (int i ...)` per loop re-tests and reloads.
- **A handle zeroed after the trace object**: `int h; CHBTrace t(&ti); h = 0;` stores the zero after the trace
  constructor (often in a branch delay slot) and keeps `h` above `t` in the frame; `int h = 0;` before `t` stores it
  first.
- **A vptr store through `r0`** (`mov.l pool,r0; ...; mov.l r0,@r4` after the next pool load) is
  `register int v __asm__("r0") = VT; *(int *)self = v;`; a plain store uses `r1` and stores at once.
- **Which base a split field offset gets**: the base register of a field past `@(60,rN)` names the source spelling.
  GCC's own split (`add #64; @(52)`/`@(56)` for a 64-bit field at 116) comes from a plain member
  (`char pad[116]; long long m_f;`). A cast reference (`*(long long *)((char *)this + 116)`) gives a folded
  `add #116; @r1`. A base the compiler would not choose (`add #124; @(16,r1)`, `0xbc + @(12)`) is an explicit
  sub-struct: `((int *)((char *)this + 124))[4]`, `((Sub *)((char *)this + 0xbc))->v`. A `long long` written as
  `((long long *)((char *)this + K))[0] = *(const long long *)&v` keeps the DImode split
  (`((K + 4) & ~60) - 4` base, so `0xfc + @(40)` for 0x124 and `@(0,r1)` for 0x1fc). Member-wise
  `o.x = v.x; o.y = v.y;` reuses one register for both words where a struct copy loads both first (MMI3GApplication
  `hb/guardSetterObj.cc`).
- **A vcall with a constant `const int &` argument**: `o->run(4)` loads the vtable slot before the temporary's
  store (`mov.l @r4,r2; mov.l r1,@(4,r14); mov.l @(56,r2),r1`); a named `int v = 4; o->run(v);` stores first.
  Compute the object pointer into a local before the call either way.
- **Two-way bit update**: `if (!on) b &= ~K; else b |= K;` puts the clear in the fall-through and the set at the
  `bf.s` target; the positive test orders them the other way.
- **A three-way mapping** (`v == 1 ? 1 : v == 2 ? 2 : 0`) as an `if`/`else if` chain becomes `movt`/`add`; a
  `switch` with a `default` keeps the `cmp/eq; bt.s mov #k` chain.
- **`delete m; m = 0;` in a destructor** without an explicit `if (m)` matches the firmware's register use; the
  explicit test adds its own branch shape.
- **An `||` of compares in a loop condition** (`while (ret == -1 && (e == 4 || e == 11))`) gets an `extu.b` after
  the `movt`/`or`; an inline `int` predicate (`static inline int again(int e) { return e == 4 || e == 11; }`) does
  not.
- **Frame 4 bytes larger with every slot accounted for**: when the one unused word follows the last addressable
  scalar (a `time_t` passed to `time` and `localtime` at 120 of a 128-byte frame), that local is an 8-byte struct
  whose first field is the one used (`now.seconds`); an inline taking `const int &` does not add a slot.
- **`_ZN..D2Ev` reloc for a local's destructor**: a local of a derived class without its own destructor calls the
  base's D2, so map `_ZN<base>D2Ev` to the destructor address (the constructor stays the derived C1).
- **Locals and frame slots**: class-type locals get their slot at the declaration, addressable scalars when their
  address is first taken; temporaries reuse one slot, named locals keep their own. A POD local small enough for a
  register sits after locals with destructors unless it gets an empty inline `~T() {}`; the same empty destructor
  keeps a local's address in a callee-saved register across its out-of-line constructor and keeps the empty loop
  before `delete[]`. An 8-byte local whose address is used by several calls needs a declared, never-defined copy
  constructor to stay in memory.
  Objects of one class in sibling scopes share a slot unless the class has a `const` data member:
  `assign_stack_temp_for_type` reuses a freed slot only when `objects_must_conflict_p` holds, and that is false
  for any type with a readonly field. A frame with one slot per object in source order (three traces at 0, 4 and
  24 where ours put all three at 0) is a `T *const m_x` member, not a scope or lifetime shape; a `const` object of
  a class without one still shares. Check a header change like that against every source that includes it
  (`CHBTrace::m_info`, 890 sources unchanged, MMI3GApplication `087f11f4`).
- **A local stored once and reloaded from the last frame slot**: `const T &x = f();`. The reference's temporary
  gets its slot only when ADDRESSOF purges it after expansion, after all other temporaries. Use it when such a
  local takes the callee-saved register that a shared callee address needs: no priority tuning helps (a short,
  often-used scalar always wins), and check the `.lreg`/`.greg` dumps before assuming cse did not share the address
  (`processStatusFrameRequest`, 0x88c4220).
- **A repeated test on a local, the second through `const int &v = x;`**: the firmware's two blocks on the same
  validity keep the second test when it reads through a reference. A plain repeat lets gcse's jump bypass prove the
  flag along one edge, and the branch then jumps past the join instead of landing on it. The `.bypass` dump
  ("JUMP-BYPASS: Proved reg") and the `.gcse` dump ("GCSE: Replacing the source") name the pass.
- **An arm that jumps past `r6 = DEFAULT; bf` straight to `r6 = OTHER`** while the other arm keeps a `bf` that
  is never taken: gcse's jump bypass, which works only on a join block holding just the compare and branch. Put
  the default in the else arm (`if (k == 1) a = X; else { a = Y; n = D; } if (k == 1) n = C;`) and add
  `-fno-cse-follow-jumps` so cse2 keeps the redundant test (`processSetStateLine`, 0x88c14ec).
- **A store sched2 places too early or too late**: a `const int &` alias of a local read by a neighbouring store
  moves it. Try it before an asm barrier (`commonHandlingOfEvents`, 0x88c3440).
- **A virtual call whose argument is a call** loads the adjusted `this` and the vtable entry before the argument's
  call; when the firmware loads them after, the argument is a named local.
- **A stack-argument pop deferred past later calls**: every ordinary call flushes the pending `add #N,r15`
  (`must_preallocate` on SH), so a pop that waits past a helper call means the helper was `const`: a same-TU helper
  compiled first gets marked const by GCC 3.4 itself. Declare it `__asm__("FUN_x") __attribute__((const))`
  (`processStatusSitzHeizung`, 0x884444c, `toCode` 0x8844404).
- **A global's address loaded before the call that is stored into it** (`mov.l &g,rN` hoisted into a register that
  is free before the call, where ours loads it after into another): the right-hand side is not a bare call, so
  `expand_assignment` expands the left side first. A sign change does it: `unsigned int g; g = intCall();`.
- **Argument order**: a varargs argument loaded before the ones ahead of it comes from an inline by-value accessor
  (computed first by expand_call); a load after a by-value class copy is an inline ctor taking the scalar by
  `const &`; naming a struct returned by value (hidden pointer in r2) moves the stack-argument push after the call.
- **Conditions**: `bool b = false; if (x) b = true;` gives the `bt.s; mov #0; mov #1` shape (`x != 0` gives
  `movt`); a `bool` parameter, not `int`, keeps `a > 1 && (b == 0 || flag)` branchy; `&`/`|` of int compares drops
  the `extu.b` a folded `&&` leaves; a reference re-tested after a failed inner test is `if (k == 1 && ...) ...
  else if (k == 2)`; an int flag tested with `extu.b` after a `CHBString` temporary in the condition is `int ok = 0;
  { CHBString e(""); if (s == e || ...) ok = 1; } if (ok)`; dense cases 1..6 as a compare chain are an if/else chain.
  A call taking a `const int &` temporary at the head of an `&&` chain (`f(i + 1) == 1 && a == b`) leaves the same
  `extu.b` flag; the original nests the call's test in its own `if` (0x837a328).
- **Registers**: one `int` declared at the top and shared by all cases keeps one register in a tail-calling
  switch; a constant 1 in a callee-saved register used by later compares is a dead `int one = 1` used earlier as an
  index; one loop counter shared by successive loops; siblings that differ only in tail calls go to a `_nosib` file.
- **Frames and `new`**: with the HMI flags GCC 3.4 saves `r14` and `pr` even in a leaf; a leaf without them needs
  `-fomit-frame-pointer`, a `mov r15,r14` in a non-leaf `-fno-omit-frame-pointer` (most navigation code). A `new`
  whose constructor call is skipped on a null result while the stores after it are not is `-fcheck-new` with the
  stores written after the `new` expression; a placement constructor storing `p ? p : 0` is
  `T *t = 0; if (p) { ...; t = p; } *out = t;`.
- **Classes**: `mov.l @(20,rThis)` then `add #20,r4` is a virtual call through a second base at +20 (a member
  object there is called directly); GCC 3.4 devirtualises base virtuals on `this` inside a constructor; a virtual
  call on a static local that loads the vptr goes through an inline non-virtual member of the declaring base. Whole
  multiple-inheritance destructors match with dummy bases (virtual dtor plus enough virtuals for the `_ZTV+N` words),
  members at their offsets, `#pragma interface` in the `.cc`, and D0/D1/`_ZTV` in `asmtree-syms`.
- **A parked two-call function, read the callees first**: what looks like an allocation tie is often a wrong
  signature. Parameters in swapped callee-saved registers (`first(a, b); second(b, a)`, 0x91bb818): the first
  callee was a default constructor that reads only `this`, so `b` is not live into it and the function is a derived
  constructor `W::W(S &s) { s.read(*this); }`. A callee address in `r3` with `dst + N` in r4 and the parameter in r5
  is no member constructor: check the address against the imports (`layout/MMI3GApplication.hnav.link`).
  `__movstrSI12_i4` is a 12-byte struct member copied in the init list (`m_20(key)`), and the vptr store then
  lands in its delay slot (0x90b9940, 0x91181e8).
- **`add #K,rN; mov.l rM,@(40,rN)` with K a sub-object offset plus 124**: the member sits at +164 of a sub-object
  (here at 0x7f4, giving 0x870) and is written through an inline setter with a by-value parameter
  (`m_7f4.set(0)`): the address is the sub-object pointer plus 164, which the SH address legitimizer splits into
  124 + 40, and combine folds the 124 into the sub-object offset. A plain member store, a reference or pointer
  accessor and a parameterless inline `clear()` all fold to one `@(r0,rN)` store. The matching reads (`0x100`
  with `@(24)`/`@(28)` for members 148/152 of a sub-object at 0x84) are inline by-value getters; when two
  constants of one function differ by a multiple of the class's fields, they are two instances of one class
  (0x8362c50).
- **Array member destructor**: `tst this; bt end`, `q = this + n * size` and a top-tested loop `q -= size; dtor(q)`
  is the compiler's own loop for an array member: `struct A { ~A(); E m[15]; }; A::~A() {}` (0x9079524).
- **`mov rThis,rN; add #K,rN` where ours adds to the parameter register in place**: the pointer is `this` or a
  `T *const self` parameter. Its pseudo is `RTX_UNCHANGING_P`, and regmove's `fixup_match_1` returns before tying
  `self + K` to it. A free function with a plain `T *self` takes the tie (`0838553a`, `0837e258`); `-fno-regmove`
  giving the firmware's code names the pass, the flag is not the answer when the unit's neighbours need regmove.
  Only the parameter's own pseudo is unchanging: a `T *const e = (T *)msg;` local is not (a local is only when
  its initialiser is a constant), and cse keeps the local's pseudo. Give the parameter its real type, in the base
  class's virtual too, and make it `T *const e` in the definition (`083889ac`).
- **A loop exit that jumps past two tests** (`bf.s loop; bra end` with the found path at the callee in between),
  the call's argument address recomputed from the index: the flag is tested inside the loop body, `int found = 0;
  if (a) { if (b && c) found = 1; } if (found) { ret = f(e[i].x); break; }`. The join has several predecessors at
  cse1, so `e[i]` is not reused, and gcse's bypass then sends the set edge to the call. The same flag tested after
  the loop gets the recompute but leaves the `ret ? s1 : s2` test on the exit path: bypass turns the fallthrough
  exit into a new jump block, and edges from new blocks are not bypassed a second time (the `.bypass` dump shows
  the second "Bypass edge" for the dead block only). `break` with the call in the arm shares the address (`0837a328`).
- **`const T &` temporaries of two calls in one frame**: each temporary is an ADDRESSOF pseudo that gets its own
  slot in insn order when purged, stack arguments before register ones (`connect`'s six at 4-7, 8, 9, `refuse`'s
  two at 10, 11). Named `char` locals or `const char &` locals for a call's constants get theirs at the
  declaration, below every temporary. With the slots right and the callee address in `r0` loaded early against
  `r1` loaded late, the callee is `void` (`0837f98c`).
- **Range test loading the parameter before the global** (`mov.l @r5,r2; mov.l @r1,r3; cmp/hi r2,r3`): `unsigned i
  = a;` first, then `count > i`; flipping the operands does not move the loads. A zero result set once in the
  prologue with `mov #1,r0; mov #0,r0` at the end is `int r = 0; if (range) { if (x && y && z) r = 1; else r = 0;
  }`; assigning the `&&` chain's value to `r` does not match (`0837ddcc`).
- **`bt.s L; <copy of L's first insn>` against ours filling the slot from the fall-through**: reorg fills from the
  target first when the branch is predicted taken. Read the `.bp` dump: a null test on a named pointer local adds
  the pointer heuristic (19%), the same test on the expression (`if (tab[a][i]) { ... tab[a][i] - base ...}`) leaves
  the call heuristic alone and the skip is predicted taken (`083783dc`).
- **A result register cleared before a chain of calls and set to 1 after it** (ours) against `bt.s zero` per call
  and `mov #1,r0; mov #0,r0` at the end: an `&&`/`||` chain whose calls bind `const int &` temporaries is one
  full-expression with a cleanup point, which `do_jump` expands as a value. Nested `if (a(K1) != 6) if (a(K2) != 6)
  ... return true; return false;` gives each test its own statement, the jumps and one frame slot per temporary;
  early `return false` per test gives a `mov #0,r0` per test (`08379adc`).
- **Zero registers by store width**: within a block cse reuses a zero register only for stores no wider than it, so
  the registers follow the order of the first store of each width: a `char` first, then `int` (also taken by later
  `short` stores), then the `(reg:HI)` zero of the first `short` for all later `char` stores. Three `mov #0` in a
  constructor are plain member assignments in the firmware's order, not `const &` setters (`08384e78`: `m_10 = 0`,
  the words, `m_0 = 0`, then the bytes). Two zeros for adjacent words are a `long long` member (`08383a4c`).
- **A loop test `mov rOk,r0; xor #1,r0; movt r1; and r1,r0; tst r0,r0`** is an `int` built in two statements at the
  bottom of a `do` loop: `more = last >= i; more &= !ok; } while (more);`. `!ok & (last >= i)` and `&&` in the
  `while` both become two branches. The limit loaded before the counter and the table pointer is a local declared
  first (`unsigned last = 242;`), and `e = p; i++; p++;` gives the `add #12` in the first branch's slot (`08381d78`).
- **A store placed after the next call's argument load** (`jsr; mov.l @(24,r8),r4; jsr @r11; mov.l r0,@(20,r9)`)
  where ours stores first: sched2 keeps a store ahead of a later load it cannot prove apart. `*(int *)(self + k)`
  has no MEM_EXPR; the same accesses as members of one struct are disjoint, and the load, with the higher priority,
  goes first. Write a constructor that reads back its own fields as a class with members (`083700dc`), raw offsets
  only where the firmware reloads a byte it has just stored.
- **One store of a raw-offset run that sched2 places elsewhere**: a match under `-fstrict-aliasing` or
  `-fsched2-use-superblocks` alone, which the unit's flags rule out, points at alias sets: make some stores members
  of a struct and sweep which ones. `08374940` had its `self + 20` store off by four halfwords through every order;
  the four header words (16-28) as `AmpWidget` members with the `0xe8` and byte stores raw matched, and 16 of the
  256 member/raw mixes did (both of 20 and 24 members, `0xe8` and `0x1a8` raw).
- **`this`-relative byte addresses as `add #1,rN` steps with the last one from `this`**: regmove chains each
  `this + k` off the previous dead address register, and the last one takes `this`'s register where it dies. Plain
  member stores in order give it; a `p++` walk chains the last address as well.
- **A static local declared after a `1`-initialised local** shares that register with the guard store (`mov #1,r7`
  in the guard test's delay slot, `mov.b r7,@r5`). A static with a destructor emits `__tcf_0`: map it in
  `asmtree-syms` and drop its lifted copy from `leaf/`.
- **`clsdiff.py` printing `missing FUN_x`** means a relocation against a name that is no address (a destructor
  declared with `__asm__`, which GCC ignores: add it to `asmtree-syms`). Count a variant as matched only on `match
  FUN_x`: a sweep that counts `*` lines scores a missing function as 0.
- **Callee-saved register order in a straight-line function**: local-alloc ranks the block's quantities by
  `floor_log2(refs) * refs / (death - birth)` in insns, ties to the older one, and hands out r8 upward. A `this` used
  for two calls (three references) ties exactly with a parameter stored right after the first call, so one insn
  more or less between two stores decides where it lands. Count the insns in `.lreg` before trying flags, and
  change the access paths: a field written through the object pointer needs no base insn, one through a
  reference local puts its `add` where the reference is declared. Compiler-made pairs change the count too: a
  `long long` member is two references of one quantity where a two-`int` struct is one DImode move
  (MMI3GApplication `09191090`, `09186db4`).
- **Stores that sched2 reorders in the original but not in ours**: two stores through different base registers
  stay in source order unless their `MEM_EXPR`s are fields of one struct type, which are known not to overlap
  whatever `-fno-strict-aliasing` says. Write the stores as fields of one message struct, not as `*(int *)(p +
  n)` casts.
- **`const` on a by-value parameter that lives in a frame slot**: its slot is unchanging, so a read after a call
  is forwarded from the entry register (kept in a callee-saved register, the slot store left dead) and a load of
  a `T *const` stack parameter moves ahead of earlier stores. Without `const` the read comes back from the slot.
- **Generated families**: `fam2staticmixed.py` handles a unit's whole static initializer once the unit's own static
  object ctor/dtor are added as 1-argument init/fini; the assert file string after `_GLOBAL__I/D` names the next
  unit. `new` into a member with `hbAssertFailed(line, file)` on null is `m_x = new T; if (!m_x) ...` with a
  `throw()` `operator new`. Case bodies after a `braf` table are dumped as `.long` in `asm/seg0`: disassemble the
  firmware range instead.
- **`tools/liftauto.py` on a whole binary**: run it on every remaining `FUN_` of a ndr-layout binary's asm tree
  (srv_drivehandler: 191 of 251 branch-free candidates). Its `calls.cc` and `calls_nosib.cc` compile each function in
  a separate chunk, so one file needs the alias names made unique per function (`V1_FUN_x_<fn>`, prototypes
  differ) and `cflags:` in place of `asmtree-cflags:`; decimal image addresses read better as `d_`/`FUN_` names.
- **A local declared ahead of or behind a `CHBTrace` object** gets another register: the `bool ok = true` of a
  traced wrapper and a `Status &s = m_status` reference swap registers with a reference parameter when declared on
  the wrong side of the trace, though the code otherwise stays the same. Try both sides before anything else, and
  for three locals all six orders (srv_drivehandler `CPMldrWrapper.cc`, `CSPLoaderControlImpl.cc`).
- **A `mov #0,rN` in the prologue reused for constant zero stores to a local struct**: an `int err = 0` declared
  at the top and assigned a call's result later; cse substitutes the pseudo for the constants, the way it
  substitutes a still-true `ok = 1` for a stored 1 (`CPMldrWrapper::init`).
- **`mov.b @rN,r5` without `extu.b` for an `unsigned char &` argument** (the trace call next to it extends): the
  callee takes `signed char` (a function pointer's parameter type).
- **A sub-struct base (`this + K`) computed after a call, or reused by a store after a loop**: the field is reached
  through an inline accessor returning a reference (`s.getInfo().slots[i] = f(x)`): `expand_assignment` calls `f`
  before expanding the accessor, and cse hands the loop body's base register to the next `getInfo()` after the loop.
- **A struct copy loaded and stored at `+4`, `+8`, `+12` and then `+0`**: field assignments in that order; a whole
  `*this = t` copy goes to `memcpy` (srv_drivehandler `mldrMessages.cc`).
- **`fprintf(stream, s)` where the firmware passes the stream in `r4` and the literal in `r5`**: GCC folds a
  literal format without `%` into `fputs`; the string goes through a local (`const char *msg = "..."`) that the
  traced message next to it uses too (srv_drivehandler `CPollingThread::reopen`).
- **`tst r0,r0; bt.s A; cmp/eq #3,r0; bt B; bra C`** after a call is a `switch` on the result with `case 0`,
  `case 3` and `default` in source order, not an `if`/`else if` chain.
- **libc calls the firmware keeps that GCC would fold or CSE** (`sprintf(buf, "%s", "")` as a call, `strlen(s)` as a
  call where ours tests `*s`, the `memset` address reloaded per call): declare them under their own name with an asm
  label, `int guiSprintf(char *, const char *, ...) __asm__("sprintf")`, which takes them out of the builtins
  (srv_drivehandler `CPGui.cc`).
- **`tst a; movt r2; tst b; negc; and; tst; bf.s` without `extu.b`** guarding an `else` block placed after the
  `then` block: `if ((a == 0 && b != 0) == 0) { then } else { ... }`; `!(...)` and `||` forms give `or` and `extu.b`.
- **HB ClientBase `onMessage`**: `switch (id)` over the message ids, inner `switch (code)` calling the class's own
  virtuals. The three message words are loaded ahead of the `m_24` store, so they are locals (`id`, `code`, `status`
  in that order: other orders swap `r5`/`r6`/`r7`); a value passed as `const E &` from a broker word is one local
  assigned per case (one 4-byte frame slot; casts in the call give a slot each); the case bodies follow the source
  order, which need not be numeric (srv_drivehandler `CSPLoaderControlClientBase.cc`).
- **HB sorted lists** (`CHBSortedList<T, C>`: `hbLowerBound`, `find`, `indexOf`, `insert`; `CHBMap::indexOfKey` building
  a `T(key, 0)` temporary) port from MMI3GApplication's `bt/CBTSortedList.cc`. A `find` without the `CHBCompare`
  copy constructor call (still `add #-4,r15` for the local) is a comparator without a declared copy constructor;
  `m_compare`'s offset is `sizeof(T) + 16` (srv_drivehandler `hb/CHBSortedList.cc`).
- **A stack-argument `add #-4,r15` before an earlier call**: that call is evaluated inside the argument list of the
  later one (`f(a, b, g(x), c, d)`, its result a `const int &` temporary); written as a local first, the stack
  adjustment follows it (MMI3GApplication `087e7f28`).
- **An addressable local kept in a register across one call but reloaded after others**: the callee was defined
  earlier in the original unit and GCC 3.4's unit-at-a-time marked it pure, so cse and gcse keep frame memory
  valid across it. Declare it `__attribute__((pure))` after its `__asm__` label. `runMixerStepFading` (0837babc)
  holds the loop index `i` (in memory, its address passed to `calculateTargetVolume`) in r8 across the pure
  `isRunning(i + 1)` and reuses `i + 1` for the next trace; a `ch = i` copy only came within a register swap.
- **A backward search loop without strength reduction** (`i--; cmp/eq #-1; data[i << 2]` reloaded per pass) is a
  `goto` loop, `again: i--; if (i != -1 && v != m_data[i]) goto again;`; `for` and `while` forms get a moving
  pointer. The operand order of `!=` decides which load comes first (`087f159c`).
- **A parked function with no draft left**: write it again from the disassembly before working from the old note.
  A fresh draft takes other shapes than the parked one, and eight audio functions parked at 4-125 halfwords all
  matched that way.
- **Every exit of a traced function jumps to one shared destructor call** (ours repeats the `~CHBTrace` call per
  `return`): the loops leave with `break` and an `int found`, tested by `if (!found)` before the next loop and the
  final message; gcse's jump bypass removes the tests (`08386c94`).
- **`this + K` set before a loop's entry test** (`mov rThis,rN; cmp/ge; bt.s; add #K,rN`) where ours adds inside
  the loop: a reference local declared ahead of the loop and used for the call only, `CList &l = m_list; for (...;
  k < m_list.m_count; ...) l.at(k)`. A loop-hoisted address lands after the entry test (`08386f28`).
- **A later loop that recomputes an address the loop before it kept in a register**: ours reuses it once the jump
  pass threads `if (!found)` through the next `if (!found)`, which leaves the later loop with one predecessor.
  `thread_jump` needs both tests equal rtx: `if (found != 1)` for the first and `if (!found)` after keeps them
  apart, and bypass still removes both. `-fno-thread-jumps` matching names the pass (`083870a8`).
- **`a == K1 || a == K2` as two `cmp/eq; bt` with the second compare in the first branch's delay slot** where ours
  gives `movt; movt; or`: `fold_range_test` turns every `||` of tests on one operand into a non-short-circuit
  `TRUTH_OR`, whatever the type. The operand is a call, `f(x) == 2 || f(x) == 10`: calls are not `operand_equal_p`
  unless `const`, and cse merges them into the one `jsr` when `f` is pure. GCC marks a loop-free reader pure by
  itself once it is defined earlier in the same file, so the getter goes into the unit ahead of its caller. An
  inline `bool is(int s, int k)` gives the branches too, but 50% probabilities, and reorg then fills the delay
  slots from the targets (`08385880`).
- **`mov #K,r1; mul.l r1,rI; mov.l @(M,rThis),r1` where ours loads the base before the multiply**: a field read of
  `p[i]` loads the pointer first, an address (`&p[i]`, the `this` of an inline getter, a store) multiplies first.
  The read goes through an inline accessor of the element, `m_items[i].sink()` (`08385880`).
- **`(a == 1) | (b == 3)` still extended with `extu.b` before the test**: add `!= 0` to the `|` (`08379b4c`).
- **A `K * i` constant kept in a call-saved register through a chain of tests but loaded again in the block they
  guard**: each test is `if (f(K)) { active = e == 1; }` followed by `if (!active)`. cse's skip-blocks path goes
  around a guarded block only when the branch label has one use, which an inner `if (e == 1) active = 1;` takes
  away (`08379b4c`).
- **Two call-saved registers swapped through a whole function** (`this` r12 and a callee address r11): read the
  `;; N regs to allocate` line of `.greg`. A local right behind `this` in that order that takes the register
  `this` should have had is one variable in the firmware where ours has two: a clamp value declared once at
  function scope and used by two sibling blocks has twice the references and comes ahead (`08379b4c`).
- **A zero register set in the prologue and reused as loop counter and for byte stores** (`mov #0,r9` ... `cmp/hs
  n,i`): the counter is declared after the value it is compared with and before the zeroed locals, `n = size / 5;
  i = 0; a = 0; b = 0;`. Declared earlier it is live over the division's `DImode` product in r8:r9 and moves up a
  register; `while (i < n) { i++; ... }` gives the `add #0`, `add #-1` at the top and `tst` at the bottom
  (`0838318c`).
- **A register pair in the wrong callee-saved registers with stores to one local struct**: permute the stores
  first. The four fields of `sendCurrentEntertainmentSources`'s entry matched in 4 of 24 orders (`0838c234`).
- **Pointer-to-member call with `mov #1,r1; and rFn,r1`** (ours `xor #1; and #1`): GCC 3.4 marks the vtable arm
  constant, and fold then swaps the arms and inverts the test for every real member pointer. Written out on a
  `{fn, adj}` struct, `(fn & 1) ? *(F *)(*(int *)(obj + adj) + fn - 1) : (F)fn`, with the object a `char *`
  member, it is the firmware's code (`08389830`).
- **A search loop whose hit and result share one callee-saved register** (`mov.l @r0,r11; tst r11,r11` in the loop,
  `tst r11` again after it, the miss path straight to the not-found code) is one variable, `l = *at(i); if (l &&
  match) break; l = 0;`. A separate `c` copied to `l` on the hit leaves `l` a pseudo of its own that loses its
  register to a longer-lived local (`CSGAudioManagement::RegisterClientInterface`, 67 to 33).
- **Validity tests without `extu.b`**: `s == -1` and `s == -3` as `movt`/`movt`/`or`/`tst`, then `s == -2` and a range test
  on another value is an inline `int` helper over `const int &` (`int r = s == -1 || s == -3; return !(r || s ==
  -2);`). The reference keeps the caller's loaded value for a later call where a by-value parameter copy reloads
  it. A range test in its "invalid" form (`mov #1,r1; add #2,r2; cmp/hs r2,r1`) is `int r = s == -1 || s == -2;
  return !r;`; `!(s == -1 || s == -2)` folds to `cmp/hi` (33 to 0).
- **Pointer-to-member arguments loaded from `.rodata`** (`mov.l K,r1; mov.l @r1,r5; mov.l @(4,r1),r6`, `{fn, 0}`
  words in first-use order, one per distinct method) are `&Class::method` literals, which GCC 3.4 emits as shared
  constants. Declare each as `extern const Pmf k __asm__("d_<addr>")`; a null one (`mov #0,r5; mov #0,r6`) is a
  literal `0`. A state-machine constructor that `new`s a transition into each state's table is then plain
  statements, `m_a.m_trans[ev] = new ACTransition(k, &m_b);` (MMI3GApplication `audio/ACSinkCtor.cc`).

- **A `0` in a callee-saved register from the prologue**, later passed as `NULL` or stored (`running = 0`): a local
  `int ret = 0;` whose only set is the initializer, and cse uses its register for every later `0`. A second
  assignment on another path (`ret = insertDisc(fd);` before its `strerror(ret)`) keeps it live there and moves a
  global's address off its register (ejecthandler).
- **An `else if` that reloads a global's address and value** (`mov.l K,r13; mov.l @r13,r0; cmp/eq #1` after a `bra`
  with a `nop`): the arm repeats the outer condition, `if (s == 6 && f == 0) ... else if (s == 6 && f == 1)`, so its
  test is a join cse does not enter. Nested under one `if (s == 6)`, cse reuses the first load (ejecthandler).
- **One `tst`/`bf` per flag where ours ORs them**: `a == 0 && b == 0` folds to `(a | b) == 0`; nested `if`s keep the
  tests apart.
- **The second field of a test chain loaded in the first test's delay slot** (`cmp/eq r1,r2; bf.s out; mov.l
  @(28,r8),r3`, ours `bf out; mov.l @(28,r8),r2` after the branch): both fields were read into locals before the
  tests, so the second load sits ahead of the branch in RTL and gets a register of its own; dbr then moves it into
  the slot. Write the tests on the locals as nested `if`s, since `&&` on two locals is if-converted to
  `movt`/`and` (MMI3GApplication `COnOffPresCtrl_qMessage.cc`, `_parkingSystem.cc`).
- **Block-scope locals laid out out of order**: a buffer declared inside an `if` sits below an object declared
  before the `if` in the original's frame when it was declared first, ahead of the object, in the outer block
  (`CIODevice file; SAdjustData buf; CSPHPersistenceData data; if (file.open(...)) ...`); only the `mov.w` frame
  offsets differ, so check them with bdiff (`COnOffPresCtrl_adjustData.cc`).
- **A field loaded once and used in both arms** (`mov.l @(r0,r14),r1; mov r1,r0; and #4,r0` and `mov r1,r7` in the
  `else`): a local copy before the test, `mask = info.mask; if (mask & 4) ... else ... mask`.
- **An empty-string test with the struct pointer in r1 and the string in the next call's argument register**
  (`mov.l @(8,r14),r1; tst r1,r1; mov.l @(20,r1),r5; mov.b @r5,r1`, ours loads both into r5) is
  `strcmp(n->value, "") == 0`: GCC folds it to the same byte test, but `*n->value == 0`, `n->value[0]`, `strlen`, a
  path local or a cast pointer tie the node to the string's register (SSSProcess `GDM_GetDbVersion`, 3 to 0).

- **Every register of an inlined helper one higher than the original's** (a pointer the original loads into r8
  in r9, the caller's locals shifted with it): one status variable assigned by two calls whose ranges overlap a
  third value. A helper that tests `r = GetResult(...)` and later `r = GetNext(...)` gives `r` one pseudo whose
  first range crosses the pointer's, so the pointer can't share `r`'s register; a separate variable for each call
  frees it (SSSProcess `GDM_ParseResult`, 379 to 75). Read the conflicts in a `-dg` dump (`;; N conflicts:` in
  `.greg`) to find which pseudo blocks the register.
- **An inlined helper's copy of a caller argument in a register or slot of its own**: the tree inliner copies each
  argument into a new variable unless the argument is a `const` declaration that the parameter is also declared
  `const` for; then it substitutes it. `const int id` on both the outer function's parameter and the helper's
  dropped a frame slot and a move (SSSProcess `GDM_BuildEvent`, 291 to 279).
- **A status copy `ret = r` that makes later zero stores use another register**: `if ((ret = helper()) == 0)` and
  `r = helper(); if (r != 0) ret = r; else ...` give different pseudos for the result; with the second, `ret`
  keeps its initial zero, which `cse` reuses for later zero stores (`GDM_BuildEvent`, 279 to 153).
- **Crossjumped tails keep the later block**: when an error call and a success call share one `jsr @r0` and the
  original's error block loads its arguments inline and `bra`s into the success path's call, the error branch comes
  first in the source (`if (ParseHeader(...) != 0) Error(...); else {...; Free(...);}`); with the arms the other way
  round the success path jumps into the error's call instead (SSSProcess channel thread, 560 to 398).
- **Zero-initialised locals in a large inlined body**: address-taken locals take frame slots in the order their
  address is first taken, so a matching frame says nothing about the declaration order. The declaration order shows
  in which known-zero register cse stores from: the first initialised register variable (`int r = 0;`) becomes the
  zero source for every later `= 0` store, so order declarations by the original's store sequence and its zero
  registers (SSSProcess channel thread).
- **Spilled pointers stored right after the stores they address** (`mov.l r1,@r3; mov.l r3,@(28,r2)`), read back
  only for some calls while the code after a join uses `r14 + K` again: pointer locals (`char **pmsg = &msg;`) or
  an inlined helper's pointer parameters used in those calls, with the later code naming the locals directly.

- **QNX `alloca` behind a zero test**: `cmp/eq #-1` on a `strlen` (or `tst` on a size) before the `__stackavail`
  compare and the `sub` from `r15` is `((s) ? alloca(s) : NULL)` around `<alloca.h>`'s `alloca`, with `s = len + 1`
  folded to `len != -1`; a NULL result stays in the frame slot the later `&&` tests read (srv-starter-QNX
  `utils_spawnProcess`, `io_write_starter`).
- **Counting down with the old index**: a guard `cmp/pl len`, the index preset to `len - 1`, and in the loop a copy of
  the index before its decrement that the closing `cmp/pl` tests, is `while (i-- > 0) ... s[i] ...` with `i = len`;
  `for (i = len - 1; i >= 0; i--)` tests the new index with `cmp/pz`, and `s[i - 1]` with `i > 0` strength-reduces to
  a pointer (srv-starter-QNX `countArgs`).
- **Entry pointer and result in one register**: a guarded lookup whose loaded entry, field value and error constant all
  live in `r0` (`mov.l @(r0,r1),r0; tst r0,r0; bt L; mov.l @(28,r0),r0; bra out; nop; L: mov #-1,r0`) is one variable
  reused for all three: `ret = (int)db->cmds[id]; if (ret != 0) ret = ((struct Ent *)ret)->slot; else ret = -1;`. A
  separate `e` keeps `ret` live across it in another register. When the error value is 0 the `else ret = 0` is
  redundant after the zero test and cse's jump following drops it; the original's separate `mov #0,r0` then needs
  `-fno-cse-follow-jumps` in the file's flags (SSSProcess GdmDb accessors).

- **Spill slots name the variables**: reload lays out spill slots by pseudo number, and gcse temporaries are
  numbered after every user variable. A value whose slot sits after those of the original's locals is an
  expression, not a variable (`addr + fsize` written out instead of an `end` local); one numbered among the locals
  is a variable. A value the original keeps in a different register in two branches is a variable declared per
  branch (`unsigned addr = opts.addr;` in each), and a short-lived call result is a block-local `ret`.
- **Reload scratch registers that rotate against the original** (`r1`/`r2`/`r3` shifted by one through a loop)
  come from reload's round-robin spill choice, which follows the block order: test a result separately
  (`if (n != rawsize) { if (n == 0) return ENOSPC; } else if (...) { ...; continue; }`) instead of an `||` chain,
  so jump threading builds the original's blocks (flashit `etfs_verify`).
- **A function with phases is a row of static helpers**: GCC 3.4 `-O2` (unit-at-a-time) inlines every `static`
  function called once, except one that calls `alloca`. Three signs in the caller: a call that pops its stack
  argument right after the `jsr` (`tst r0,r0; add #4,r15; bt.s; mov r0,r8`, where a call in the function itself
  defers the pop into the branch's delay slot), since an inlined body is expanded with deferred pops off; a
  register copy of a caller variable ahead of the load of the next argument (`mov r0,r12` before `opts.verbose`),
  which is the parameter list in order; and a counter that is that copy, so the helper counts its `size`
  parameter down with no `left` local (flashit's `main`: the F3S phases are `f3s_erase`, `f3s_write`,
  `f3s_verify`).
- **A global's address reloaded where a callee-saved copy is live** (`mov.l opts,r2` at a block head while `r11`
  holds `&opts` in the blocks before it) marks a block cse did not reach on its path: a join. `if (a == NULL || b)`
  is a branch around one block, which cse follows; `if (a == NULL) flag = 1; else flag = b; if (flag)` ends the path
  at the block, and the dead flag leaves the same code. The shorter live range also reorders global alloc (the
  `&opts` pseudo and the `devctl` NULL zero swapped r10/r11).
- **An address computed ahead of a call's stack adjustment** (`mov r15,r9` before `add #-4,r15`, so `add #72,r9`
  where the draft has `add #76,r9`) is a pointer variable set before the call (`pf = &finfo; devctl(fd, cmd, pf,
  ...)`), and the fields after it go through the pointer (`pf->size`).
- **`a % b` for a multiple test**: `if (a / b * b != a)` tells cse the product equals `a` and the later uses take
  the product's register; `if (a % b)` gives the same `mul.l`/`cmp/eq` and keeps `a` in its own register.
- **A struct local set by an initializer**: `struct f3s_erase erase = { 0, 0, ss };` in the block that uses it,
  with the remaining member assigned in the `for` init, against three member assignments: same stores, but the
  address pseudo is made first, which swapped the `r2`/`r3` of `mov r15,r2; mov.w 0x100,r3; add r3,r2` and with it
  every reload scratch register in the next hundred instructions.
- **A loop the caller's test guards is a `do`/`while`**: `while (size != 0)` after `if (file != NULL && fsize != 0)`
  keeps its entry test, because the `&&` of two locals is expanded branch-free and jump threading has nothing to
  thread; where the guard is one jump it is removed, but the loop-header prediction it carried stays in the block
  frequencies.
- **Out-of-line block order is the branch prediction**: with the hot path identical and only the cold blocks
  (error calls, verbose `printf`s) in another order, compare frequencies, not source order. `bb-reorder` places
  what is left in its last round by descending block frequency (`-da`: `.bp` has the heuristics per branch, `.bbro`
  the `Trace N: bb [freq]` list), frequencies are small integers there, and a `noreturn` call's block gets 1% of its
  predecessor's, so two blocks swap when one rounds to another integer. List the original's order, find the pair
  ours has reversed and look for the branch above it that needs another probability: flashit's erase phase had to
  be likelier than the 50% of `if (flag) f3s_erase(...)`, and `if (!flag) goto program;` (the goto heuristic
  predicts the branch to a `goto` not taken) put every cold block in place. `__builtin_expect` on the condition
  is a quick way to test such a guess before looking for the source form.
- **An extra `extu.b` after a C++ `||` chain**: a `bool`-valued `a || b || c` used as a condition gets a zero
  extension the firmware lacks; `((a) || (b)) != 0 || (c)` drops it (statically linked xmlParser's
  `XML_isSPACECHAR`).
- **Two adds where ours folds one offset**: `add #64,rP; ...; add #48,rP` or `add #56; add #76` for a member of a
  sub-object comes from an inline accessor that returns the sub-object, `A *a(char *self) { return &o->m_44; }` or
  `const D &d() const { return *(const D *)&m_56; }`; the field read through it keeps both adds where a plain
  member path, a pointer local or a reference local fold to one (0x8364cc4, proxy handler 0x9082040).
- **Proxy notification handlers** (`setAttributeState` 0x8093098 and `dispatch` 0x8093a20): `switch (type)` with
  `case 0x202: valid = 1; case 0x203: setAttributeState(id, valid ? 2 : 1); if (valid) switch (id) ...`, the groups
  in the firmware's body order (0x202 before 0x200 when its bodies come first), `case 0x204: case 0x205:` the event
  map `e = map.m_ids[id]; if (e < 0xc0000000) { setAttributeState(e, 1); id2 = e; }`, `id` read before `type`.
  Id cases go in body order, not value order; `0xfffffffe` is `m_version = m.interfaceVersion();`. A body that
  stores `m_N = m.m_44` when not valid is `if (!valid) ... else switch`. A jump table that keeps an entry for an
  id with no body comes from a case whose code dies after expand (`{ int unused = m.f; break; }`); an empty
  `case: break;` is dropped from the table.
- **A run of word copies indexed by `r0`** (`mov.w #K,r0; mov.l @(r0,rS),r1; add #4,r0; ...`) whose source a field
  or struct copy addresses as base plus offset: `register unsigned int off __asm__("r0") = K;` and
  `*(const int *)(src + off)` with `off += 4` between the words; the destination stays a plain member
  (`@(0,r2)` comes from reload splitting it).
- **Member-wise assignment helpers**: a `void assign(const T &o)` that calls each member's out-of-line `operator=`
  and ends in `jsr; nop` before the epilogue needs `-fno-optimize-sibling-calls` in the file's flags; a 16-byte
  `char[16]` struct copy is `memcpy` (`asmtree-syms: memcpy=...`), a 12-byte `int` one `__movstrSI12_i4`, and a
  sub-struct `{ T12 t; X x; }` copies the POD part with the helper and then calls `X::operator=`.
- **Field copies grouped as `mov.l @a; mov.l @b; mov.l a; mov.l b`** among single load/store words (with
  `-fno-strict-aliasing`): each group is an 8-byte `struct { int a, b; }` member and each single an `int`; plain
  `int` fields copy strictly one at a time. Read the member layout off the grouping (0x90fc118).
- **Entry copy through a second register** (`mov r4,r8; ...; mov r8,r9` where ours has `mov r4,r9`): a local
  initialised from the parameter after a constructed local (`CHBTrace trace(...); char *ret = self;`), not before
  it (0x8424fc4).
- **Backward search loop tested at its head** (`add #-1,rI; cmp/eq #-1; bt out` at the top, the call, then `bt top`):
  `i = n; do { if (--i == -1) break; } while (!eq(d[i]));`; `while (--i != -1)` is rotated with the test
  duplicated before the loop (0x860ea70).
- **Array element as `(p + 4*i) + K` with `K` in a register** (`mov r2,r1; add #4,r1; mov r1,r0; mov.l @(r0,r8)`,
  `r8 = 0xa14`): an inline accessor taking the index, `int &done(int i) { return m_done[i]; }`, called with
  constants; `m_done[1]` folds `0xa18` into one offset. A last test as `tst; movt; tst; bt` is a `bool` local,
  `bool todo = !m_4->done(5); if (todo)` (0x835fe10).
- **Copy constructor `C(const C &o) { *this = o; }`**: the default member constructors run first, then the
  implicit `operator=` inlines member by member. GCC emits a `C2` and a `C1` copy: map the one at the address
  (`_ZN...C2ERKS_`); asm labels on template members are ignored, so map `CHBList<T>::operator=` by its mangled
  name too.

- **`mov.l @r6+,r0; mov r6,r1; mov.l @r1+,r3 ...; mov r1,r6` (the read pointer copied after the first post-increment
  and back before a loop)**: the reads go through an inline `static inline int rd(int *&p) { return *p++; }` and the
  unit has `-fno-rerun-cse-after-loop`, which leaves the copies of the reference's pointer and reloads a struct
  count (`t->n`) for the `dt` loop. When the store of the last header field lands in the branch's delay slot where
  the original copies the pointer there, read that field as `t->n = d[0]; d++;` (ndr `CBinaryParser` readers).

- **A zero store to an address-taken local that waits until after the argument tests, in `ret`'s register**: the
  original's `mov #0,r3; ... mov.l r3,@r14` after `movt`/`or` (then `r3 = 0x101`) comes from a dead `int ret = 0;`
  declared before `T *s = 0;`: cse gives the frame store `ret`'s zero. With `ret` uninitialised the zero is its own
  pseudo, loaded first, and the prologue schedule differs (libsse `cb_register.c`, 17 to 0).
- **An error arm that jumps straight to the final `mov rN,r0`** where ours lands on a later `tst rN,rN`: the follow-up
  `if (ret == 0) {...}` sits inside the `else` of that first test (`if (pp == 0) ret = 2; else { ...; if (ret == 0)
  {...} }`), not after it (libsse `spec_new.c`).

- **An error constant loaded right after a call into a callee-saved register** (`bsrf pool_free; ...; mov.w 0x304,r11`)
  where ours uses a caller-saved one and spills an argument differently: the assignment comes before the call in the
  source (`ret = 0x304; pool_free(m, buf); buf = 0;`); sched2 moves the load past the call, but the value then lives
  across it and claims a callee-saved register (libsse `read_table.c`, 25 to 0).
- **`mul.l` of a `short` element where ours emits `muls.w`**, and two `case` arms that the original cross-jumps on the
  product: read the element into an `int` temporary first (`t = ((short *)buf)[a]; c = t * 6 + 1;`) in every arm.
- **Non-virtual thunks** (`mov.l L,r3; jmp @r3; add #-4,r4; nop; .long target`) come from a class with two
  polymorphic bases: write the real hierarchy and map the `_ZThn4_...` names in `asmtree-syms`, even when the thunk
  sits in the previous function's literal pool. A virtual call that the firmware makes through the second base
  (`add #4,r4` and that base's slot) is a call through a pointer of the second base's type (`Q *s = &w.m4;
  s->q5(...)`); a call on the member object itself is resolved statically (dev-mv2trace channels).
- **A `.ctors` function with `clrt; movt` for a `false` argument and an `add #N,r15` pop right after the call**: the
  inlined `__static_initialization_and_destruction_0`, `static void init(int i, int p) { if (i == 1 && p ==
  0xffff) ctor(&g, ..., false, ...); }` called as `init(1, 0xffff)` (dev-mv2trace `FUN_08046540`).
- **A `bt.s` that hoists the join's first argument setup into its slot while the fall-through path calls a function
  that never sets it**: that callee is `noreturn`; declare it `__attribute__((noreturn))` (a `die(0, "corrupted
  memory block detected")` before the join).
- **A store the original puts in a call's delay slot and ours keeps before the call with a `nop` slot**: the field is
  `volatile` in ours; reorg never moves a volatile access into a slot. Keep the field plain and let the atomic helper's
  `volatile` parameter convert the pointer.
- **Unrotated count-down loop** (`add #-1; cmp/pz; bf out` at the top, the body's `bra` back to the `cmp/pz` with
  `add #-1` in its slot) is `for (;;) { if (--k < 0) break; ...; }`; `while (--k >= 0)` rotates the test to the
  bottom. A retry loop around `close()` with the same unrotated shape and one branch per `errno` value is
  `for (;;) { if (close(fd) >= 0) break; e = errno; if (e == 4) continue; if (e == 89) break; if (e != 0) err = 3;
  break; }`.
- **A global's address the original loads before a call's address, kept apart from the returned pointer** (two
  registers, `mov r9,r10`): name it in a local first (`P *g = &glob; pool = g; p = g; g->m4 = 0; flags = f();`).
  Stores through the global directly or `p = g` merged into one register put the call address first in the pool.
- **A pointer parameter the original stores through before copying it into the walking register** (`mov.l r5,@r4`
  then `add #4,r8` from `mov r4,r8`): keep the parameter and walk a copy (`int *p = block; if (block) { *block = n;
  p++; *p++ = ...; } return p;`). The same split moves the returned pointer into the parameter's register.
- **`short` field addresses from the object, the last one taking its register** (`mov r4,r1; add #2,r1; add #4,r4`
  for three `short` stores) where ours chains them (`add #2,r4` twice): the stores are a real member function
  (constructor, `operator=`), not a free function taking the struct pointer. The same held for a constructor's
  `+16`/`+18` stores after three stack arguments; a `char` parameter zero-extended in the callee (`extu.b r7`) before
  an `int` store is `m = (unsigned char)c` (dev-mv2trace `staticInits.cc`).
- **A pointer field reloaded right after it was stored** (`mov.l r5,@(8,r4)`, the count store, then `mov.l
  @(8,r4),r2`) where ours forwards the stored value: the field is `volatile` (`E *volatile tail`), dev-mv2trace
  `queuePush.cc`.
- **A destructor whose last call stays `jsr`/`rts` while its constructor tail-calls**: the destructor is `virtual`
  (map `_ZTV<class>` in `asmtree-syms`, drop the hand-written vptr stores in both). A base or member with an inline
  empty destructor also stops the destructor's tail call, but it stops the constructor's as well
  (dev-mv2trace `socketChannel.cc`). A static initializer whose constructor call is not a tail call although nothing
  follows it had an inline empty destructor: add `if ((prio == 0xffff) & (init == 0)) emptyInline();`
  (`staticInits.cc`).
- **A linear search that reloads the list's data pointer and the key every pass, its test at the top**
  (`add #-1; cmp/eq #-1; bt out`): `i = count; for (;;) { if (--i == -1) break; if (value == data[i]) break; }`
  inside `if (count > 0)` with `i = -1` before; a `for` with the test in its header hoists the loads
  (`CHBList::indexOf`, dev-mv2trace `hb/hbListFindInst.cc`). Which side of `cmp/eq` gets which register follows the
  `==` operand order; load order follows a local taken first (`short a = m_id; return o.m_id == a;`).
- **Two arms ending in the same tail call where only the `mov rN,r1`/epilogue/`jmp` is shared**, in a unit built
  with `-fno-crossjumping`: that function was built without the flag (`if (b) return f(fd, 4, f(fd, 3, 0) & ~m);
  else return f(fd, 4, f(fd, 3, 0) | m);`, dev-mv2trace `setBlocking.cc`).
- **A call to an empty member the firmware keeps** where ours inlines it (same-TU definition, even through a
  devirtualised `m.q2()`): call it by its `FUN_` name from a plain declaration.
- **A byte loaded straight into `r0` and `xor`ed with the running value there** (`mov.b @r4+,r0; xor r2,r0`) where
  ours loads into another register and copies the value into `r0`: the buffer is `const char *` and the byte comes
  first (`table[(*p++ ^ c) & 0xff]`, dev-mv2trace crc32).
- **A `mov rThis,r4` in a conditional branch's delay slot, each successor adding its own member offset**, where
  ours hoists the copy above the test (`for (;;) { if (list.count <= 0) break; delete *last(&list); }` then
  `resize(&list, ...)`): gcse's code hoisting; that function was built with `-fno-gcse` (dev-mv2trace
  `listClear.cc`).
- **A `range test` the firmware keeps as two branches** (`cmp/pz; bf`, then `cmp/eq #-1; bt`) where ours folds
  `ms >= 0 && ms != -1` to one: nest the tests (`if (ms >= 0) { if (ms != -1) {...} }`), dev-mv2trace
  `hbDeadline`.
- **A 64-bit product the firmware builds with the generic doubleword multiply instead of a widening one**: multiply by
  a local, `unsigned long long scale = 1000000; t = ms * scale;`; the literal folds to a widening multiply.

- **Stores through `this` against a pointer parameter**: three `short` stores at 0, 2 and 4 as `mov.w r5,@r4; r1 =
  r4 + 2; add #4,r4` are a constructor or member function (`V(int a, int b, int c) { major = a; ... }`, a copy
  constructor for loads from the source); the same assignments through a plain pointer parameter step `r4` by 2
  (srv_drivehandler `FUN_0805b324`, `FUN_0805b35a`).
- **Store before the next load**: a copy of three fields that stores each before loading the next goes to members
  of another type (`m48 = s.a; m50 = s.b;`); fields of one struct type on both sides (`v.a = s.a`, `v = s`) let
  the scheduler hoist the second load, since different fields of one type cannot overlap.
- **Stack-argument pop after the last call**: `jsr; ...; add #4,r15` before the epilogue, where ours leaves the
  pop to `mov r14,r15`, is the body of an inlined member function (`b->post(a, c, d)` with `post` calling
  `h.call(a, c, d, a->get())`), in a `-fno-optimize-sibling-calls` unit; a plain call, a block, a `return` or a
  local with a destructor do not emit it.
- **A temporary stored before the first call**: `h(g(b, a), b->m16)` that loads `m16` into a stack slot in the
  delay slot of `jsr g` passes a class temporary (`const Id &` with an inline `Id(int)`); an `unsigned` conversion
  temporary is created after `g`, a matching `const int &` binds the field directly.

- **Frame pointer set before a flag load**: `mov r15,r14` ahead of the global's load and a plain `bt` (ours puts
  the `mov` in the `bt.s` slot) is a `volatile` flag (srv_drivehandler `FUN_080462c8`).
- **`negc`/`negc`/`tst` null checks**: `a && b` tested as `tst r1,r2` on two `negc` results without `and`/`extu.b`
  is `int x = a != 0; int y = b != 0; if (x & y)`.

- **A store kept out of a call's delay slot**: `mov.l r8,@(20,r4); jsr @r0; nop` where ours puts the store in the
  slot is a `volatile` member (srv_drivehandler `FUN_08056638`).
- **Last call not a sibcall, `this` in the higher register**: a function ending in a plain `jsr` to a member's
  destructor (`add #12,r4` in the slot) is the class destructor with the member destroyed implicitly. If the
  loaded pointer sits in `r8` and `this` in `r9`, the body is an inline member called from the destructor, with the
  pointer local read after the field stores (`FUN_0805e7b0`).

- **Two `mov #0` for adjacent zero stores**: `mov #0,r1; mov.l r1,@(16,r8); mov #0,r2; mov.l r2,@(20,r8)` where ours
  shares one zero register is a `long long` member set to 0.
- **A counter updated through `r0`**: `mov.l @(8,r8),r0; add #1,r0; mov.l r0,@(8,r8)` at the end of a function is
  `return ++count;`.

- **A null test that skips only the constructor**: `tst r0,r0; bt.s` after `operator new` landing on the next call
  (not the epilogue) is `X *x = new X(...); x->run();` with `operator new` declared `throw()`; the new-expression
  tests for null, the later call does not.
- **A class whose vtable lives in data asm**: declare an undefined `virtual void key();` before the destructor so
  the TU does not emit the vtable, and map `_ZTV` to the vtable start (the vptr minus 8).

- **`not; cmp/pz` sign test**: `mov.l @(20,r4),r1; not r1,r1; cmp/pz r1` is `if (~s->m20 >= 0)`; `m20 < 0` and
  `m20 >= 0` give a bare `cmp/pz`.

- **A global's address split into `mov.l` of a lower symbol and `add #32`**: the global is a member of a struct
  global past the 30-byte `mov.w @(disp,Rn)` range (`gSenCfg.mHistSize`, `0x809a870 + 0x20`); a plain `extern`
  at the member's own address puts the member address in the pool instead.
- **One store at the join of an `if`/`else` constant**: a register preloaded with the else constant, overwritten in
  the then arm and stored once after (`fmov fr1,@r2`) is `x = c ? a : b;`; an `if`/`else` or a preset local stores
  in each arm.
- **Several new values stored only after all are computed**: when the firmware loads every field before the first
  store and the argument registers sit in another order, compute each result into its own local and store them
  afterwards (`float a = ...; float b = ...; mVar = a; mWScale = b;`).
- **A global's address loaded ahead of the `if` that guards every use**: `register T *t __asm__("r8") = &g;` at the
  top with `__asm__ volatile ("" : : "r"(t));` at the end keeps the load above the `bt.s` and its delay slot free;
  an asm barrier right after the load blocks the delay-slot fill, and without the trailing use a later local takes
  `r8` (srv_drivehandler's sentinel table init). Two such pins on `failed` flags also settled a pthread attribute
  chain whose `failed`/`failed2` locals shared registers with the attribute pointers.
- **`negc` then `xor #1` storing a negated compare**: `bool ok = f() != -1; g = ok ^ true;` (`!ok`, `ok == false`,
  `? 0 : 1` and `1 - (...)` give `movt` or `negc` alone).
- **`mov.w` constants in `ndrcheck`/fwasm comments are hex**: `! 300` is 768.
- **Constructor body reaching a secondary base through its spilled address**: when the firmware adds a field offset
  to the base subobject's pointer (`mov.l @r14,r4; add #108,r4`) rather than to `this`, the body called an inline
  method of that base (`reset()` doing the inits); written in the derived body, GCC folds `this + 20 + 108`
  (CSPLoaderControlImpl, whose eleven bases' vptrs all follow the last base constructor).
- **One load copied into a second register before a branch**: `mov.l @r5,r1; ...; mov r1,r8; bt` then `tst r1,r1`
  and `mov.l @r1,r1` in one arm is a value read in both arms of an `if`/`else` into different variables (`char *s =
  *src; r = s ? g(s) : 0;` against `r = *src;`); GCC hoists the common load. One variable for both gives a single
  load into r8.
- **`mov r13,r0` instead of `mov #0,r0` on an early exit**: the exit joins the final `return res;` (`if (!y)
  assert(); else if (...) { res = ...; }`); a `return res;` inside the arm lets CSE substitute the known zero.
- **Error arm first, sibling call last**: `if (a != X || b != Y) { ...; return def; } return g(p);`; the positive
  test `if (a == X && b == Y) return g(p);` puts the sibling call first.
- **`delete[]` loop calling a destructor at `e + K`**: the element has no destructor of its own; its member at offset
  K has one (`struct E { E(); char a[K]; M m; char b[...]; };`). `mov #0,r5` before the element constructor in a
  `new[]` loop is a constructor `E(int v = 0)`.
- **`mov r4,r8; mov.w #K,r1; add r1,r8`**: `this` copied first, offset added afterwards: `char *s = self;
  __asm__("" : "+r"(s)); s += K;`. Without the barrier GCC folds the offset into the copy.
- **`and r0,r1` with the constant as destination**: `int m = ~1; m &= x; x = m;`; `x &= ~1` puts the constant in
  the source operand.
- **vptr loaded above a temporary's constructor**: `O *o = *p; return o->get(T(a));` reads the object (and GCC
  hoists the function pointer) before `T` is built; `(*p)->get(T(a))` builds the temporary first.
- **`char` parameter spilled to a frame slot at entry**: it is passed by `const char &` to an inline helper
  (`static inline void put(char *p, const char &v) { *p = v; }`).
- **`tst; subc r1,r1; add #1,r1` counting**: `if (f()) n++;` with `f` returning `bool`.
- **One result register on a shared failure path**: `goto fail` arms ending in `fail: r = -1; out: return r;`;
  separate `return -1;` statements give each arm its own constant load.
- **Destructors of classes with member destructors** (`tools/gendtormembers.py`): write the real class with one
  member type per destructor callee (members sharing a type let GCC keep the callee's address in a register across
  calls) and a first `virtual void key();` so the vtable stays external.
- **`add r1,r0` keeping a call result as the sum**: `char *p = o + k; __asm__("" : "+r"(p));` before the load
  through `p`; without it GCC adds into `k`'s register (`add r0,r1`). In list copy loops an element `operator=`
  calling `memcpy` inline does the same. A field reached by copying `this` first (`mov r8,r1; add #16,r1; mov.w
  @r1,r1`) after a call is `char *q = self; __asm__("" : "+r"(q)); q += 16;`.
- **Two callee-saved registers swapped between a parameter and a call result**: an empty `__asm__("" : "+r"(r));`
  just before `return r;` raises the result's priority so it gets the lower register (`r8`).
- **`jsr @r1` vs `jsr @r0`**: a callee whose result is unused and that is called through `r1` is declared `void`;
  declaring it `int` makes GCC load the address into `r0`.
- **Temporary stored after the object pointer is loaded**: `p->f(2)` with a `const int &` parameter loads `p` (and
  its vtable) before the `mov #2` store to the frame slot; a named `int t = 2;` declared ahead stores first. Pass the
  constant straight to a `const int &` parameter.
- **A value tested zero reused as an argument**: after `tst r0,r0; bt` the taken path knows the register is 0, so a
  literal `0` argument on that path comes out as `mov.l r11,@r5` from the register holding the tested result.
- **Parameter register reused in place after a `switch`**: the original copies the parameter (`mov r8,r1; shll2 r1`)
  where ours shifts `r8` itself because it is dead after the switch; an empty `__asm__ volatile ("" : : "r"(x))`
  after the switch keeps it live.
- **Local sizes from the frame**: locals sit in declaration order upward from the frame pointer, and a parameter
  spilled to the frame takes the top slot, so the last local's size ends below the spill, not at the frame size.
- **Reading branches in `-fdelayed-branch` code**: a `bt.s`/`bf.s` tests the T bit set before it; the compare in its
  delay slot sets T for the branch at the target (`switch` compare trees chain them that way). Pair each branch with
  the last compare executed before it, not the one printed before it.
- **One counter over several loops**: three loops over the same array with the counter in one register and reset
  by `mov #0` each time can also be one `unsigned i;` declared once and reused (MMI3GApplication `0922bee0`); with a
  counter per loop the second and third got new registers. Try both against the ndr rule above.
- **A 0/1 flag chain with `mov #0; jsr; tst r0,r0; bt; mov #1`**: `int a = 0; if (f()) a = 1; int b = a && g(x);
  int c = b && h(x); return c;` (MMI3GApplication `092394c4`); `bool a = f() != 0` gives `negc`, and the argument
  needed an `r9` pin to land where the original keeps it.
- **An assert flag built with `negc` and tested with `tst`**: `bool ok = v != MIN; if (!ok) fail();`; a direct
  `if (v == MIN)` branches on the compare (MMI3GApplication `Fixed::operator-`).
- **A byte read-modify-write whose load sits above an unrelated store**: `mov.b @r1,r0` before a float store, `or
  #7` and `mov.b` after it, is the source order `char b = *f; *v = n; *f = b | 7;`; `*f |= 7` after the store keeps
  the load below it (`-fno-strict-aliasing`).
- **Both conversions before both stores**: `lds; float; lds; float; fmov; fmov` for two `int` to `float` members is
  `float a = p[0]; float b = p[1]; d->a = a; d->b = b;`; member-by-member assignment interleaves them.
- **A switch's range check comparing against a fresh constant** where ours compares against the register that holds
  the same initial value (`int rc = 11; switch (v) {... case 11: rc = 11; }`): launder the initial value,
  `__asm__ ("" : "+r" (rc));`, so cse cannot reuse it.
- **Float vector operators returned through `r2`**: a small `V2`/`V3` with a user copy constructor comes back
  through the hidden pointer; without it an 8-byte `V2` returns in `r0`/`r1`.
- **Leaf float helpers without `mov r15,r14`** need `-fomit-frame-pointer` in the cflags header; MMI3GApplication
  units default to a frame pointer.
- **Two locals in swapped callee-saved registers**: compile with `-dl -dg` and read `*.lreg` (`Register N used K
  times across L insns`) and the `;; Register dispositions` in `*.greg`. Locals that live in one block are
  local-allocated in order of `floor_log2(refs) * refs / life`; the first gets the lower register. A swap means the
  original had one more (or one less) reference to one of them, not a different statement order.
- **A virtual call's target in r1 where the firmware has r0** (`mov.l @(20,r1),r0; jsr @r0`): the return type is
  wrong; a `void` method returning `bool` or `int` moves the target to r0.
- **Generated sources: a compile error is not a match**: `clscheck.check` reports no `differs:` line when the source
  does not compile, so a generator that drops only the `differs:` functions keeps everything. Check its return value.

- **Sibling countdown loops with one shared `int i;`**: `for (i = n - 1; i >= 0; i--)` over several lists with a
  single `int i` lets jump threading send the first loop's failed entry check past every later loop; the original
  checks each loop on entry, which separate `int i` declarations per loop give (MMI3GApplication view destructors).
- **`bool t; if (f()) t = 1; else t = 0; return t;`** gives `tst; subc rX,rX; add #1`; `f() != 0`, `!!f()` and a
  ternary give `mov #-1; negc` (MMI3GApplication `086cedd8`).
- **A count stored and then passed to a call**: cse forwards the stored value into the argument register; storing it
  through `((char *)this)[off] = v` instead of the field reloads it, as the original does (MMI3GApplication view
  constructors).
- **Two `char` parameters copied to a frame array and then to fields**: `unsigned char v[2]; *v = b; v[1] = c; o[73] =
  v[0]; o[74] = c;` keeps the original's schedule; `v[0] = b` does not.
- **Two-step constant adds (`add` of `0x1f60`, then `0x1b0`)** stay unfolded when the second comes from an inline
  member `char *at(int k) { return (char *)this + k; }` of the first's type.
- **A stack argument at an offset one word higher than the parameters explain** is an unused parameter before it:
  add a dummy `int` so the later stack offsets shift (MMI3GApplication `086d0374`).
- **Setting a bit in a byte array (`add r4,r2; mov #1,r1; add #off,r2`)**: compute the mask as its own statement
  after the bound test, `if (i > 6) return; int m = 1 << (bit & 7); flags[i] |= m;`. The index register then takes the
  array address in place with `this` left in r4; `flags[i] |= 1 << (bit & 7)` or the mask computed before the test
  copies `this` instead (MMI3GApplication `08849808`, `08854cf0`).
- **An iterator-like value returned in memory whose header destructor stores dead values**: declare a local struct
  of the same size with an empty inline destructor and bind the callee to it with an `__asm__` label; the frame and
  the hidden return pointer stay, the stores go (`SStringRange::foundIn`, `bt/addressbookStringRange.cc`).

## 5. Sweep small hypotheses instead of guessing one by one

When a function is within a few dozen halfwords and 5–10 plausible C shapes exist (return/argument types, signedness, inline boundary, local scope), script a quick sweep in `out/` that compiles all variants and prints each variant's diff count from `objmatch.py`. Sweep the file flags too (`-fno-cse-skip-blocks`, `-fno-cse-follow-jumps`, `--param max-cse-path-length=1..30`, `-fno-crossjumping`, `-fno-if-conversion2`, `-fno-strict-aliasing`, `-fno-rerun-cse-after-loop`, `-fno-defer-pop` for SjLj frames with stack arguments): a tail the original keeps separate where ours is crossjumped matched with `-fno-crossjumping` (callOppCloseCb). When the flag also splits tails the original merges, an empty `__asm__ volatile ("")` after the one block's last store keeps just that block apart (io-media-nvidia `nv_gdc_decode.cc`). Sweep far-off drafts too: `--param max-cse-path-length=4` took avrcpdev_write from 1296 to 288 of 2148. Run the flag sweep before a statement-order sweep, and redo the order sweep under any flag that moves the count: AC75_SetAudioParam sat at 6 over all 5040 local orders, `-fno-strict-aliasing` took it to 3, and with the flag the plain `a, b, c, d, e` order of the argument loads matched (the field loads may then pass the spill stores). One 3-second sweep tells you immediately which lever moves the compiler in the right direction—and when none does, park the function with a concise note of what differs and what was ruled out (`CLAUDE.md`) and move on.
For a large function, settle the block layout before any register work. Two cheap checks show it without reading
the diff. String literals are emitted in first-reference order, so diff the original's strings in the function's
`.rodata` range against our object's `.rodata`: each string that moved names an arm laid out in the other order.
Then compare each jump table's targets as offsets from the function start. FlexGPS_Manager (6592 bytes) went from
0x60 bytes short with four misplaced strings to the original's size, tables and string order with three arm swaps
and one missing store. The register differences left are then real allocation differences.
A `-fno-*` flag a greedy sweep left in a draft can hide the right source: sweep statement shapes under the matched
neighbours' plain flags too, then combine the shapes. nv_ps_stream_deliver.cc sat at 43 with `-fno-regmove
-fno-expensive-optimizations`; on the plain flags `start = buf; p = buf;` (the store before the copy keeps `p` and
`buf` apart, so `end = buf + size` reuses `buf`'s register and `p` takes r8) gave 25, and with `n += (p - local) -
cnt` and the `__builtin_expect` dropped it matched, where each of those alone was 51-64.
Run the structural shapes as a generic mutation sweep too, not only by hand: one generator that swaps every
`if`/`else` and early-return pair (inverting a `__builtin_expect`), moves each loop test to the bottom behind a
`goto`, adds an asm use of each local after each statement, swaps adjacent non-call statements, hoists each
declaration and toggles each expect, applied greedily, costs a few minutes over twenty drafts. It matched
io-media-nvidia `nv_dev_fwd13.cc` with an arm swap no hand round had tried. Brace single-statement bodies first,
or a text-based generator misses the loops and arms written without braces.
Run it over far-off drafts too, scored over the whole `.bodies` entry: over eighty io-media-nvidia drafts it took
`nv_h264_pred_mv.cc` from 117 to 0 (the shared call as the then-arm of `if (w == h)`, plus one swapped pair of
stores) and `nv_ts_parser_set_program.cc` from 112 to 5 (the tail under `if (!=)` instead of an early `return`).
A count near the function size is often one structural choice, not a long tail of register differences.
Score over the original's whole body, not over the object: objmatch compares as many bytes as ours has, so a draft
shorter than the original leaves its tail (cold arms, the last blocks) unscored. Take the span from the function
start to the end of the last `.bodies` range before the next function, by address (a function can be missing its
`F` line and have its ranges listed under the next one), and count every halfword past either end as different;
eleven io-media-nvidia drafts were 10-208 bytes short.
When a greedy sweep stops, let it take a few plateau steps: accept the best variant that scores the same or up to
four halfwords worse as long as its object is one not seen before (hash the function bytes), and keep the best
seen. On io-media-nvidia drafts the greedy sweep had settled, that went on from 152 to 116, 141 to 118 and 204 to 172.
Hard-register mutations widen a settled sweep: a `register T x_h __asm__("rN") = x;` copy of a pointer before one
field access, a local's declaration made `register ... __asm__("rN")` in place of an asm use, a constant or member
offset (`(int)&((T *)0)->f`) in a hard-register local right before the statement that uses it, with N over the
registers the original function uses. The register name mostly steers allocation rather than fixing it. On the
41-150 io-media-nvidia drafts with plateau steps they took 49 to 19, 78 to 29, 59 to 36 and 86 to 40.
Each kept asm use, pin or `"+m"` laundering was the best choice when it was added, not necessarily after later
changes: once a draft is close, retry dropping each one (`nv_h264_cabac_resid8.cc`: replacing a `"+m"`-laundered
then r9-pinned `s` with a plain local went from 19 to 0). Drop them all at once too, and every `*const` a
parameter sweep added: single drops each cost a little when the pins hold each other up. io-media-nvidia
`nv_cmdq_open.cc` went 164 to 19 with all its pins and `"=z"` dummies dropped (the two `__builtin_expect`s kept) and
to 0 with the `*const` dropped from its string parameter, after seven rounds of sweeps on top of them.
`out/wip/unpark-hp17/jsweep.py` scores every subset of up to two drops and of all but up to two.
A swap sweep on the stripped draft can then pass the original, and moves of a declaration further than one line
(`out/wip/unpark-hp17/swsweep.py` with `MOVE=1`) find what adjacent swaps can't: `nv_spu_render_rle.cc` went 253
with its launder and expect, 295 stripped, 239 with three declarations moved down; the launder and expect re-added
on top were worse.
Keep statement swaps away from lines with `++`/`--`: two
`*q++` declarations swap the bytes they read and still lower a count.
A `-fno-*` flag an earlier flag sweep left in a draft can block the shape a later structural change needs: after
any source sweep, drop each extra flag once more. Without `-fno-strict-aliasing` a vptr load can move above a store
through an `unsigned *`. The original did that, so dropping the flag took io-media-nvidia `nv_vplay_span.cc` from 52
to 44 halfwords; under the flag it had made no difference.
An arm that should crossjump into another arm's store may need nothing more than the other block order. Putting
the `a != 5` path first (`if (!(a == 5)) { ... }`, then the `a == 5` arm) merged the title arm into the shared
`*start` store (84 to 52). Rewriting it as one store after a join, with a shared local, made it worse (102).
An operand-flip sweep is cheap and mechanical: flip each comparison in the draft alone (`a < b` to `b > a`,
`x != y` to `y != x`), keep the best and repeat. A chain of member-against-parameter tests written `n != arg ||
this->a != a || ...` against the original's `cmp/eq` order took io-media-nvidia's video player select from 47 to 6
once written `arg != n || a != this->a || ...`; one flip fixed one `cmp/eq` and pushed the others out of order, so
flip a whole chain together once one link moves.
An adjacent-statement swap sweep is as mechanical: swap each pair of neighbouring independent assignments
(`*grouplen = 0; *group = NULL;`, `ws++; nl = 0;`), keep the best and repeat. Their order sets the pseudo and insn
order that crossjumping, cse's choice of a shared constant and sched2 tie-breaks follow, so in a large function
near its limit of declaration and parameter-order sweeps it still finds a few halfwords per round (PDI_ParseLines,
4163 to 4229 aligned lines in twelve rounds).
A statement-swap sweep is the same for order: swap each pair of adjacent simple statements (same indent, no control
flow), keep the best, repeat. Run over io-media-nvidia's 30-150 parked drafts it moved a third of them, some far
(`nv_mc_luma.cc` 94 to 7 with `fx = mv[0] & 3` read before `ix`, `nv_h264_reflist_b_field.cc` 141 to 86): sched1
breaks ties by insn order and cse numbers pseudos in it, so a draft written in Ghidra's order is often one swap off.
A swap that crosses a call moves the call: objmatch masks pool relocations, so a halfword gain from swapping two
calls can be a wrong call order. Check the order of call targets (pool words and vtable offsets per `jsr`) against
the original before keeping one. A swap of a call with a memory access can also score better and still be wrong:
`nv_ps_stream_parse_direct.cc` went 175 to 174 with `x0e8 = 1` moved below a virtual call that Ghidra shows it
above, `nv_ps_demux_ctor.cc` 371 to 285 with the allocation call moved above two stores the original issues
first. Swap only pairs where both or neither statement calls, and skip pairs that write what the other reads
(through `&x` passed to a call too). An operand-flip sweep needs the same care with precedence: flipping
`4 & 15` in `*col >> 4 & 15` changes the value. Once the swaps settle, try the shapes they point at: in `nvma_bsurf_upload.cc` a
swap sweep (200 to 109, `r = &rc` before the default rect's stores) left a parameter adjusted in place (`src +=
...`) in the wrong callee-saved register; a new local for the adjusted pointer gave 11, flipping four `a * b`
operands 2, and the subtrahend field read into an `int` first (`int ry = r->y0; ... (rc.y0 - ry)`, its load
scheduled before the minuend's) matched.
Retry the shapes a draft's notes rule out once a sweep has moved it: `nv_mc_luma.cc`'s last 7 (two spilled values in
each other's frame slots) went with `int i, j;` declared at the top, which its notes had ruled out before the swap.
A greedy swap sweep can get stuck where two stores of an `r0`-indexed chain are in each other's places: the chain
(`mov.w K,r0; mov.x rN,@(r0,rB)`) keeps source order through sched2, so fix the chain's statements in the original's
order and sweep every interleaving of the other stores around it, then swap-sweep the best. A plain store order
that costs 100 because it moves the base and zero registers can be 13 with the other stores placed elsewhere and
0 after two swaps (io-media-nvidia `nv_spu_clear.cc`, parked at 4).
Before sweeping a swept draft again, put each store back on the side of each call where the original has it and
drop what an earlier sweep added to get around the misplaced store (`-fforce-addr`, a store through a
`__typeof__` pointer local): the two NVMA surface constructors had `type` after `nvma_object_init` and the
`fourcc2`/`w`/`h` copies before it, read back from the object where the original reads the parameters again.
With the stores on the right side of the call, `-fno-strict-aliasing` and a permutation of three or four
neighbouring stores matched them from 69 and 79 (`nvma_rgb_surf_create.cc`, `nvma_yuv_surf_create.cc`).
Audit a swept draft for mutations that change what it does, since a lower count can come from wrong code: a pin
to a register another pinned local still holds (a copy of `out` in `err`'s r7 returned `out`), an initialiser
moved into an `else` after a test that reads it, identical calls swapped (three `ge_byte` reads combined in
another order), a store moved past the call that reads it, and `throw()` on a callee in SjLj code, which drops
the call-site store the original makes (the LSDA then differs too). Have the generator reject the first two, and
check the casts it adds against the target: QNX GCC's `bool`/`_Bool` is 4 bytes, so a `_Bool` cast there is a
word store, not a byte store with its own alias set (use a packed enum, or `-fshort-enums` in C++).
An `if` arm moved behind a label after the function's `return` (`if (c) goto L; ... return; L: arm`) is a cheap
generic mutation: it makes the arm a jump target before reload, so reload stops inheriting into it, and bbro still
places it where the original has it (io-media-nvidia `nv_ts_section_packet.cc`, from the draft before its pins).
- **A pool constant only the firmware bytes show**: where our object has a relocation in the pool, objmatch masks
  both words, so a wrong constant there (a `return 0` the original writes as `0x8000000e`) shows only as a shifted
  pool. Compare the multiset of pool words each side loads, resolving our relocations to addresses
  (io-media-nvidia's TOC getter: 54 to 2 with the constant and crossjumping back on).

- **A callee address loaded before the loop's entry test** where ours loads it after (gcse placing it on the
  split entry edge): call through a local function pointer set before the test (`int (*snd)(...) = send;`); a
  trailing `continue;` in the `for (;;)` body and `__builtin_expect(n != 0, 1)` on the entry test then fixed the
  rest (io-media-nvidia `nv_socket_send_buf.cc`, 2 to 0). A sweep that calls each direct callee of a draft through such
  a local (`__typeof__(&f) pf = &f;` at the top) moved 4 of 97 io-media-nvidia drafts (`nv_dvd_vinfo.cc` 145 to
  117); a second pass over the next round's drafts moved none. A sweep that launders one local after one of its
  assignments (`__asm__ ("" : "+r" (x));` or `"+m"`, one variant per assignment) moved 12 of 92 (`nv_ts_open.cc`
  100 to 83, `nv_h264_cabac_coef.cc` 85 to 71 over two passes) and matched `nvma_layer_flush.cc`. Run greedily to
  convergence over 63 large drafts it moved 26, the large spill-heavy ones most (`nv_mpeg_ps_parser_process.cc`
  1358 to 1148 in four rounds). Check the frame of a `"+m"` winner: it puts the local in a slot, and a lower count
  can come with a frame larger than the original's (`nv_nav_spu.cc`). Parameters have no assignment to launder
  after: a variant per parameter with `__asm__ ("" : "+r" (p));` as the body's first statement took
  `nv_h264_mb_motion.cc` from 275 to 167 (`mv`). A greedy sweep keeps a lever that only pays without another one:
  after it, re-run the single levers it is blind to, dropping each added asm line and adding or dropping each
  `__builtin_expect`. `nv_vp1_get.cc` went 129 to 91 with its `"+m"` and one `"+r"` launder dropped and the failure test as
  `__builtin_expect(..., 0)`; dropping the `"+m"` alone was 151, the expect alone 135.
  Loop invariants (a field offset, a global's address)
  set above an early-return guard: write the loop as `while ((x = expr) < limit) body;` after the guard, not
  `for (;;) { x = expr; if (x >= limit) return; body; }` (`nvma_ring_wait_fence.cc`, 39 to 0); the operand order
  of `expr` then sets the `addc` order.
- **Case order**: `case` bodies are emitted in source order whatever the decision tree tests first, and the
  order moves register allocation in the whole function. Read it off the original's body layout (the targets of
  the decision tree's `bt`s, sorted by address; a case whose body is only a crossjumped tail has no position). A
  sweep over the permutations of each `switch`'s case groups is a weaker guide in a function far from matching:
  in PDI_ParseLines it found the layout's order for some scanners and scored others' wrong orders higher.
- **Decision tree pivot**: when all case values are in 0..127 and none is a control character other than `\0`,
  `\t`, `\n`, `\b`, `\f` or `\v`, GCC balances the tree by a character cost table, unless the index is an `enum` type. An original that splits at another pivot (`cmp/hi #49` first
  where ours tests 51) switches on an enum; an enum with no negative values is unsigned, so it also gives the
  `cmp/hi` compares (AC75_HandleLine).
- **A `bf` whose slot ours leaves to an annulled fall-through insn** (`bf; add #-8,r15` against the original's `bf.s;
  mov r10,r5`) can be ce1 hoisting the `return 1` arm's constant: `-fno-if-conversion` keeps that block apart and dbr
  then fills the slot like the original (Unidb_GetTable). Annul-true fills show as a plain `bf` with the insn after it.
- **A return constant the original sets between the compare and the branch** (`cmp/pz r0; bf.s fail; mov #0,r0`
  falling into the epilogue, where ours annuls the slot): ce3's IF-CASE-1 hoists a one-insn THEN block above the
  branch only when that block ends in a jump, not when it falls into the epilogue. Put another return after it in the
  source so the `return 0` block jumps: `if (t != 0) { ...; return 0; } return 4;` instead of an early `if (t == 0)
  return 4;` (fbusl2cTransport_Close; the `return 4` then hoists by IF-CASE-2). The same goes for a spilled flag set
  in a nested `if` (`mov #1,r1; bf.s; mov.l r1,@(20,r14)` against ours `bf.s; mov #1,r1` and the store after): an
  `else` on the outer `if` (`if (*p == 0) { err = f(); if (err == 0) flag = 1; } else err = 0;`) makes the flag block
  jump past it (sDmlMgr_IdentifyDevice).
- **Address-taken locals in the wrong slots (GCC 3.4)**: scalars whose address is taken get ADDRESSOF pseudos, and
  purge_addressof hands out their slots, lowest first, in the insn order of the first place each address escapes
  (a copy into a pointer, a call argument); stores to the local itself don't count. Call arguments are expanded
  stack arguments first, left to right, then the register ones, so `f(.., &result, &nrow, &ncol, pErr = &err)`
  orders `ncol, err, result, nrow`, where a `pErr = &err;` statement before the call puts `err` first. The
  zero stores' order then sets the prologue's address loads through sched2 output dependences between same-type
  stores, and an `__asm__ ("" : : "m" (x));` use next to a real insn in an arm (inside the arm's braces: an
  asm alone after an `if` leaves an empty join block that changes jump threading) raises one address pseudo in
  global allocation (prvObjectAccessCore_IntegrityCheck).
- **`&local` built straight into a callee-saved register** (`mov.w 0x2e8,r10; add r14,r10`, where ours builds it in
  r1 and copies, `mov r1,r10`): purge_addressof's `force_operand` temp for a frame offset that is no `add`
  immediate survives when cse2 rewrites a later use to it. Pass the address through a hard-register local of the
  original's register, `{ char **pp = &p; register PscUrcFn *hp __asm__("r10") = &handler; Psc_FindUrc(pp, hp);
  }`: no temp and no barrier, where the earlier fix (an asm use after the store) cost the `bra` slot. Taking `&p`
  in a statement before it keeps the slot order of the two locals, which the hard-register copy otherwise swaps
  (Psc_Process, 3 aligned lines to 0, with the callee fix below).
- **Check the pool words against the callees**: the compare masks relocations, so a call to the wrong function of the
  same signature (`memset` for `StarRec_PAL_memset`) is invisible in the code. It shows only when it makes two pool
  entries one (ours one word shorter, every later pool load shifted): read the firmware word of each pool slot and
  compare it with the relocation's `FUN_<address>` (out/wip/unpark-pss-b34/relchk.py also counts the code words of
  the firmware range against ours).
- **`mov rB,r0; mov.l @(r0,r1),r6` with a big offset constant in r1**: reload copies operand 0 of a `(plus reg reg)`
  address into r0, so the source has `(plus base k)` with the constant's pseudo `k` kept out of r0. A laundered
  `__asm__ ("" : "=r" (k) : "0" (0x92ec))` followed by an r0 dummy pair on `k`, read as `*(T *)((char *)base + k)`,
  gives it; arguments computed before it go in `register ... __asm__("r4")`/`("r5")` locals so their own constant
  reloads come before `k` is born and keep r1 (RcssSwDl_Read).
- **`mov.l =sym+K,rN; mov.l rX,@(d,rN)` for a far global field**: the original legitimised `g->f` (offset over 60)
  into a pool constant `sym + (off - d)` and a small displacement; ours, with `g` in a register, gets
  `mov.w off,r0; mov.l rX,@(r0,rG)` (postreload merges `g + (off - d)` into an index), and a laundering asm gives
  the pool load but its insn shifts sched2. A hard-register local for the base gives both: `{ register char *b
  __asm__("r1") = (char *)&bt_glob.tmrCb - 32; *(void **)(b + 32) = 0; }` (bt_scoConnRequest). That function also
  needed the stored zero from `fail = 0` (plain, so cse reuses its register for the stores), `l == (k = s->lnk)`
  for the `cmp/eq` order, two asm uses of `fail` after its last test to outrank the `l + 64` base, and none of the
  barriers earlier rounds had added.
- **A reload register one step off (r3 where the original has r0)**: reload hands out spill registers round-robin
  (`allocate_reload_reg` from `last_spill_reg`) over the set `find_reg` ever chose in the function. An insn with
  two reloads where a local's pseudo holds the preferred register (r2) adds another one (r3) to that set, and every
  later round-robin pick shifts. Initialise such a local after the insn (`int retry = 2; int state = 1;`, so `state`
  is not live at the `retry` spill store) and the set shrinks back; the `.greg` dump's `Using reg N` lines show the
  set (prvObjectAccessCore_Open, a by-value struct argument read from the incoming stack slots).
  Those lines are find_reg's picks, not the final registers: `finish_spills` lets each insn use every spill
  register not holding a live pseudo, and `allocate_reload_reg` walks them from `last_spill_reg`, which only fresh
  picks advance (inherited reloads don't). A reload register two steps off the original's is two fresh picks
  missing earlier in the function, not a register the insn could not use (PB_GcfMsgMgr_Call_GetStorageTypesCB).
  Each missing pick is a dummy: the `"=z"` dummy (`{ register int z __asm__("r1"); __asm__ volatile ("" : "=z"
  (z)); }`) adds one, and `__asm__ volatile ("" : "=r" (v));` on a spilled variable just before its next store
  (`found = 0`) adds another and keeps the base inheritance the store sets up. Sweep the `"=z"` dummy over every
  statement first, then try the `"=r"` one at the top of the block that is still off (GetStorageTypesCB: 11 to 5 to
  0 with one `"=z"` at the loop top, one `"=z"` plus `"=r" (found)` at the top of the else arm).
  The missing picks can also be a statement after an `if`/`else` that the original wrote in both arms: each copy
  reloads its spilled operand (a fresh pick per arm), and crossjumping after reload merges the two copies back into
  one tail when their registers agree. RingBuf_Write's `r->count += n;` in both memcpy arms put the split arm's
  `offset` reload in r3 like the then-arm's, with no barrier (7 aligned lines to 0).
  A constant stored to a spilled variable whose register is off the cycle while every later pick matches (`mov
  #1,r2; mov.l r2,@(24,r14)` against ours `r0`, the following reloads one step behind) is not a reload at all: the
  constant lives in its own pseudo, so the store takes no pick. `register int one __asm__ ("r2"); one = 1; __asm__
  ("" : : "r" (one)); ret = one;` (the asm stops combine folding the copy) gives it (DmlMgr_..._SysCallRegister
  DmlServiceCB, 2 to 0).
- **Lengthening a live range without code**: each empty `__asm__ volatile ("")` is an insn, so k of them where a
  variable is live add k to its `REG_LIVE_LENGTH` and lower its global priority (`floor_log2(refs) * refs /
  live_length` at `-Os`) without touching its refs. Put them where cse has nothing left to reuse (after an
  assignment that starts a fresh block, not between a constant and its reuse): three after `i = 0;` dropped `ret`
  (10 refs, 306 to 309 insns) below the spilled giv it had to lose to, where an asm use of the competitor had cost a
  cse'd constant (DmlMgr_..._SysCallRegisterDmlServiceCB).
- **An inline's result compared through its own register**: `ret` spilled and reloaded at the join into r0 for
  `cmp/pl r0`, where ours reloads into the cycle's next register: combine folds `retvar = ret; t = retvar > 0` into
  the compare when the inline has a single `return ret;`. Two returns keep the copy but let cse use the constant on
  the early path; `n = f(...); __asm__ ("" : : "r" (n)); if (n <= 0)` keeps a single exit and its own pseudo.
- **Greedy mutation sweeps stall on plateaus**: most single mutations leave the count unchanged, and many leave
  the code unchanged too. Keeping a beam of the best few variants, deduplicated by their generated asm rather than
  their source, explores the plateau without filling the beam with no-ops; over 16 io-media-nvidia drafts under 40
  it found nothing a greedy pass had missed, so treat a flat beam as a sign the fix is structural (block order
  before regrename, a missing reload pick), not a statement shape.
- **Slot sweeps for allocation-order misses**: put a marker after every statement and try, per slot, a run of N
  empty `__asm__ volatile ("")` (N in 1..19), a hard-register dummy set at one slot and used at a later one (every
  pair, each register), and an asm use or `"+r"` of each local. Each variant compiles in a tenth of a second, so a
  function takes a minute; `mm_format_negotiate.c` (two asms at the outer loop head) and `mm_text_swap.c` (a dummy
  over the whole body) matched at slots nobody would have guessed. Under 2.95 C the asms must follow the
  declarations.
- **A compare tree that splits at another pivot (GCC 3.4)**: `balance_case_nodes` counts nodes (ranges twice) after
  `group_case_nodes` merges consecutive values whose labels reach the same first insn and `strip_default_case_nodes`
  drops those reaching the default's. Run both trees over every value (a small simulator of `cmp`/`bt`/`bf`/`add #`
  on the switch register) and compare which arm each value reaches; then sweep one extra own arm (`case K: ret = 6;
  break;` that behaves like `default` but is a separate insn, so it is not stripped) over all K and score by the
  sequence of the tree's `mov.w` constants. Two arms with the same body (`ret = 4;`) stay separate nodes, where two
  labels on one arm form a range (Psc_HandleFrame: 0x158 its own `ret = 4` arm, plus own arms at 0x402 and 0x403).
- **Tree leaves that set the result before the compare's branch** (`cmp/eq r1,r2; bra L; mov #0,r11` with `L: bt
  end; mov #6,r11` for the default): each value is its own arm (`case K: ret = 0; break;`), not one arm with many
  labels. A single-predecessor arm lets ifcvt hoist its store into the leaf, and crossjumping then shares the
  leaves. The labels also count as cse path entries (a jump is followed only to a single-use label after a
  barrier, at most 9 per path with the default `max-cse-path-length`), so an arm past that depth stores fresh
  constants instead of a register cse knows to be zero (Psc_HandleFrame).
- **An `extu.b` kept before `cmp/eq #1,r0` on a reloaded byte**: the arm stores the constant (`if (f[7] == 1)
  d->x = 1;`), not the byte again; cse then reuses the compared, zero-extended register for the store.
- **An asm run that only works from N copies on**: cse flushes its hash table after every 1000 insns of a block
  (`cse_basic_block`), so in a long straight run of stores the count of RTL insns before a point decides where the
  constants and base addresses are rebuilt. When N empty asms help only for N at or above some k, the original has
  that many more insns earlier that die later: a store repeated in the source (flow deletes the first one). One
  duplicated default store in place of five asms matched `CMediaAudioBase`'s constructor (io-media-nvidia
  `media_audio_base_ctor.cc`, `m_ent[91].def = 1;` twice); sweep "duplicate one store statement" over the body
  and then fix the store order the scheduler leaves.
- **Two adjacent zero words each with its own `mov #0`** (in different registers, while other zeros share one):
  a DImode zero. cse shares one SImode zero pseudo among the int stores, but a DImode move splits after reload
  into one `mov #0` per word. Its type sets sched2's dependences: as `long long` it waits on every `long long`
  load from another base (a pair copy off the incoming-argument pointer), as a struct of `int`s on every `int`
  load; a `struct { long a, b; }` (or `void *`/`float` pair) conflicts with neither and schedules freely
  (io-media-nvidia `nedl_msgs.c` cmd 22).
- **A field store that sinks below later byte stores in ours** (an `int` flags store issued after the cdb bytes):
  member stores (`d->pt.cdb[0] = v`) carry a MEM_EXPR, so sched2 proves them disjoint from the field and lets it
  pass; raw byte stores (`((unsigned char *)d)[96] = v`) have none and stay behind it. With the order fixed by
  dependences, a non-volatile hard-register dummy (`__asm__ ("" : "=r" (z))` after the store, used after the bytes)
  steers the allocation without the scheduling barrier a volatile one adds (io-media-nvidia `cd_cmd_ea.c`).
- **A derived-class field store kept behind a base-class field store** (`self->time = val` issued after the
  `bytes_read +=` store before it, where the original hoists the high word above it): with `struct D : B` the base
  field's MEM_EXPR goes through the base subobject, so `nonoverlapping_component_refs_p` can't prove it apart from
  `D`'s own fields. The same fields in one flat struct are provably disjoint (io-media-nvidia `mp4_mdhd_read.cc`).
- **One group of stores all ahead of another, each group free inside** (three member-pointer entries of a
  sub-struct before six of the outer object): write the first group through a pointer to the sub-struct
  (`NvIpcNtf *n = &ntf; n->t1[i] = ...`). Its MEM_EXPRs then start from a different base, so sched2 can't tell
  them from the outer `t2[i]` stores, while the offsets inside each group still prove them disjoint
  (io-media-nvidia `nv_ipc_capture_init.cc`).
- **One `mov.w K,r1; add r8,r1` base for several far fields where ours rebuilds it per store**: with the object in a
  `register ... __asm__("r8")` local, each far field address is legitimized on its own and cse does not share the
  base. An `int *t = (int *)((char *)s + K);` local with `t[n] = 0` stores gives one base, and raw stores also keep
  their source order. A constant the original loads early into another register (`mov #1,r2` ahead of a run of zero
  stores) is a block-local `register int one __asm__("r2") = 1;` stored once (smlp_Init).
- **`not r0,rN; mov #0,r0; cmp/pz rN; bt` with the error return out of line** is the success test first:
  `if (__builtin_expect(NV_SUCCEEDED(r), 1)) return 0; return err;` (`NV_SUCCEEDED` a `bool` inline `r >= 0`);
  the failure test first with any expect puts the wrong constant in line (io-media-nvidia `dvd_read_sector.cc`,
  which also needed its `lba` `unsigned` before the cdb stores fell into source order).
- **A short loop unrolled in one instance of a template and kept in another**: GCC 3.3's loop pass only unrolls
  completely when the copies are no bigger than the loop (`(insns - 2) * n - 1 <= insns`), which a byte-copy loop
  never meets at `-O2`; an unrolled 2-byte case is a written-out specialization (io-media-nvidia
  `nv_asf_parser_wchars.cc`, `NvPutSwapped<unsigned short>` beside the generic loop the dword reader keeps).
- **A late store through a base rebuilt from a reloaded `this`** (`mov.l @(r0,r15),rN; add #124,rN; mov.l r8,@(40,rN)`
  where ours reloads a spilled sub-object pointer): write that one store as `((T *)((char *)this + K))->f = v`, with
  no pointer local and no MEM_EXPR path to share. Then drop the hard-register dummies that got the draft close: an r0
  dummy live across the store keeps reload off the `@(r0,r15)` slot load (io-media-nvidia `nv_ipc_capture_acquire.cc`,
  11 to 0 with both dummies gone).
- **A `clrt` on one path into a join that tests T without a compare**: gcse's jump bypassing. A join block holding
  only `T = (r == K); bt` whose predecessor sets `r` to a constant gets that edge redirected past it, with the
  compare copied onto the edge (folded to `clrt`). Write the test after the branch that sets the constant, not inside
  the other arm: `r = ERR; if (c) r = f(); if (r == 1) ...` (`-dG` prints `JUMP-BYPASS`; io-media-nvidia
  `nv_dmx_parse_hdr.cc`, 25 to 0).
  The same pass threads an inline's `return K` past the caller's `if (r < 0)` straight into the fail block, where
  the original keeps `r` in a call-saved register and returns through `cmp/pz`. The caller's success path inside
  `if (__builtin_expect(r >= 0, 1)) { ... }` with the failure after it keeps the join (io-media-nvidia
  `cbuffers_heap_get.cc`, 141 to 46; `cbuffers_ref_get.cc` matched that way).
  When the failure arm must come first (its block renamed before the success path's, so its ticks land earlier),
  launder the constant inside the inline instead, `int k = K; __asm__ ("" : "+r" (k)); return k;`: the bypass
  has no constant to thread, so `if (r < 0) { tail } ...` keeps the join and puts the tail first in block order
  (`cbuffers_heap_get.cc`, 2 to 0). A laundered `r` after the call hides the success path's 0 too (107).
- **Two call-saved pseudos swapped by global**: empty `asm volatile ("")` lines in a cold block where only the
  higher-ranked one is live lengthen its range and drop its priority without new refs; one asm use of the other in
  a hot block or three in cold ones overshoot (the log2 of its ref count steps up past a third pseudo). Two
  asms after the `r < 0` tail's unlock put `n` in r9 and `r` in r10 (`cbuffers_heap_get.cc`).
- **An arm's one-insn update hoisted above its own branch** (`sub r5,r7; bf L` where the original branches first,
  or `sub; bf end` with the clamp block as the fallthrough): ce2's IF-CASE-1/IF-CASE-2 move a cheap arm into the
  test block when what it sets is dead on the other path. An asm use of the variable on the other path keeps it
  live there and the arm in place: `if (s >= base) s -= base; else { __asm__ ("" : : "r" (s)); s = 0; }`. An
  asm volatile right after the store before the next compare keeps the store first. For an arm that falls through
  to the join, an empty `__asm__ ("")` at its top does the same without touching the other path, where an asm use
  there flips sched2's order of its loads: `if (e > last) { *end = ...; return 1; } __asm__ (""); e -= base;`
  (io-media-nvidia `nv_vplay_span5.cc`, 17 to 0).
- **A bitfield-word store the original issues after independent ALU work** (`and r10,r14` before `mov.l
  r10,@(12,r13)`, ours stores first): GCC 3.3's bitfield read-modify-write MEMs get alias set 0, so every later load
  depends on the store and raises its priority; a union with an `unsigned` word is still set 0. Write that store as
  a mask through a cast, `unsigned w = *(unsigned *)((char *)h + 12) & ~(1u << 25); *(unsigned *)((char *)h + 12)
  = w | v;` (io-media-nvidia `nv_ac3_hdr_parse.cc`, 30 to 0).
- **Two spill slots swapped between a local and a far-field base** (`s + 0xbc` spilled to @48 and a flag to @56 in
  the original, ours the other way round): reload gives the unallocated pseudos their slots in pseudo-number order,
  and a base held across a loop is the pseudo legitimized at its first use inside the loop body, numbered in
  expansion order. A `while (c)` expands its condition before the body (`if (c) do { } while (c)` expands it
  last), so the condition's base gets the lower number; a flag declared inside the body after that gets a higher
  one (`int found = 0;` in the loop, io-media-nvidia `nv_mpa_src_end.cc`, 5 to 0). Check per-file flags first:
  this draft had lost `-frename-registers` (64 to 8).
- **Every renamed register of one path off while the block layout matches** (an error path's trace init in
  call-saved r10-r14 in the original, ours in r0/r2/r4): regrename hands each chain the register renamed longest
  ago, walking the blocks in their pre-bbro order, so the order the arms were expanded in shows in the registers.
  `if (__builtin_expect(!x, 1)) { main; return 0; } error; return E;` and `if (__builtin_expect(x != 0, 0)) {
  error; return E; } main; return 0;` lay out the same after bbro but rename differently (io-media-nvidia
  `nv_video_ipc_create.cc`, 84 to 6; the last 6 were the `NvTraceInit` constructor shape).
- **A field reloaded right after its own store, or a flag byte reloaded at every test** (`mov.w 0x92c,r0; mov.l
  @(r0,r10),r11` after `mov.l r14,@(48,r9)`, where ours reuses the stored value): the read is a different rtx
  from the store, so cse doesn't forward it. A far field read as `int k = 0x92c; *(unsigned *)((char *)d + k)`
  keeps the `r0` index (the plain field goes through the `+0x8fc` anchor the store uses). A byte flag whose first
  load must still pass an `unsigned` store goes through a one-field bitfield struct, `struct B { unsigned v : 8; };
  ((B *)((char *)d + k8))->v`: a raw `unsigned char` load is alias set 0 and stays behind the store, the bitfield
  read takes the record's alias set, and neither form is cse'd into the later `d->x928` tests
  (io-media-nvidia `nv_dmx_parse_chunk.cc`, 198 to 0).
- **`mov #6,rN; shld rN,rX` for a constant shift**: the count is an `int` local (`int s = 6; cdb[10] = agid << s;`);
  a literal count expands to `shll8; shlr2` or `shll2` steps. Such a count local also moved the other cdb stores and
  a constant held in a callee-saved register across a `memset` call into place, once every cdb store sat after the
  call (io-media-nvidia `dvd_disc_key.cc`, 44 to 0).
- **A `return 0` block shared through a jump while ours repeats `mov #0,r0`**: sched2 slid our `mov #0,r0`
  between the early-return stores, so crossjumping could no longer merge the tails. One exit
  (`if (n != 0) { ... } else { ...stores... } return 0;`) puts the `mov #0,r0` in a join block of its own
  (`nv_asf_parser_wstr.cc`).
- **A field load ours hoists into the prologue, ahead of a frame-slot store** (`mov.l @(8,r5),r1` before `add #-36,r15`
  where the original loads it after the spill `mov.l r7,@(32,r14)`): sched2 lets a load pass a store of another
  alias set. `__attribute__((may_alias))` on the loaded struct (alias set 0) keeps it behind the store
  (GPhoneCpin_Start). A pointer to a struct member reused at a join (`mov r9,r4` for both `sprintf` targets where
  ours recomputes `c + 88`) is a local set after the early return and used for every access up to the join.
- **Two fields loaded before the first of two tests**: `int l = rd.len; if (rd.more == 0) if (l == 0)` loads both
  ahead of the first branch; `&&` on two plain locals folds to one `or` test.
- **Early-out before a destructible local (SjLj)**: when the block layout matches but the short path's registers
  don't (zero stores from other registers), write it as `if (ok) { T obj; ... } else { short path }` instead of
  `if (!ok) { short path; return 0; } T obj; ...` (io-media-nvidia `nv_vqueue_duration.cc`, 84 halfwords to 0);
  the `else`-first order is worse.
- **A call with no SjLj call-site store after a test on a call's result**: `sjlj_mark_call_sites` stores the
  call-site number again after every label, so a missing store means no label: the code is the fall-through of
  the test, `if (f()) { main } else { short }`, even when bbro later places it as a far-branch target. Check each
  call's store against `throw()` on the callees too (io-media-nvidia `nedl_worker_idle.cc`, 408 to 234 halfwords).
  The converse, a store the original repeats before a call in the fall-through of a test, needs a label there:
  an empty then-arm, `if (g()) { } else { f(); break; }`, puts `f` after the else label. A call reached by a jump
  with no store in front is `throw()` (io-media-nvidia `nv_file_dvd_auth_open.cc`, 667 to 328 halfwords).
- **A frame one slot larger in SjLj code** can be a `ret` local: SjLj keeps every pseudo on the stack, so `ret`
  gets a slot next to the return-value slot. Return the values directly (`return r;`, `return 0x8000000a;`) and
  the stores go to the return slot as in the original (`nv_file_dvd_auth_open.cc`, `add #-80` to `#-76`).
  An out-parameter local the callee fills can also be wider than it looks: `int v[2]` with `*out = v[0]` gives the
  original's extra 4 bytes and slot offsets where `int v` does not (io-media-nvidia `FUN_0818b4c0`, 88-byte frame).
- **`this + N` built in a test block and used only by a later out-of-line call** (`add #20,r5` before
  `mov.l @(20,r0),r6; tst`) is a reference or pointer local to the member: `NvPtr<T> &f = m_x14; if (f.m_pT == 0)
  r = open(&f.m_pT);` keeps the address pseudo while cse folds the test load back to `@(20,this)`.
- **Frame slots addressed off the unpopped `sp` after a call with stack arguments** (`add r15,rB` before the
  `add #12,r15`, with displacements 12 higher) mean the default deferred pop; `-fno-defer-pop` pops right after
  the call. The pending pop is emitted at the next inline call, jump or scope with cleanups, so an inline member
  setter (`set_dirty()`) or an inline test (`NV_FAILED(b)`) straight after the call pops early; write the store
  plainly and put the inline after the loads (io-media-nvidia `nv_render_frame.cc`).
- **A load the original hoists above an `int` store (or keeps below it)** is alias sets: `long` and `int` are
  distinct types to GCC's TBAA, so a field declared `long` no longer conflicts with an `int` local read through
  its address, and sched2 may move that read above the field store (`long dirty;` in `nv_render_frame.cc`, 11 to
  2 halfwords). Sweep `int`/`long`/`unsigned` per field and local.
  The same steers delay slots: a loop's `s = s->next` the original keeps in the back-branch slot behind the last
  field store waits for that store when the store's field is `__attribute__((may_alias))`; a store through a union
  member conflicts with every type in the union, where a cast to a plain struct view (`((struct put *)pkt)->meta`)
  conflicts only with its own field type, and pointer fields of different types (`void *` against `char *`) don't
  conflict. Sweep the field types and statement orders together (smlc_ItemCreate).
  Stores through a pointer local have no decl MEM_EXPR, so only their type separates them: two zero words written
  `int *rf = &c->req; rf[0] = 0; rf[1] = 0;` conflict with `c->inuse = 0` (an `int` field) and sched2 then issues
  that store ahead of the `c->state` byte; as the request's list pointers (`void **q = c->req.dl;`) they don't, and
  the byte goes first like the original (sppch_init).
- **A table filled by `memcpy` and then patched**: model it as an array of its element struct (`attrs[1].val = a;
  attrs[6].val = b;` for an 84-byte SDP list of seven 12-byte entries, its count 7 stored next). A pad-based struct
  with named pointer fields lets sched2 move the patches past the record's byte store; raw `*(T **)(buf + 16)`
  casts keep the source order but lose the shared `@(disp,base)` addresses (sppch_init).
- **`cmp/hs len,K; bt` where ours has `cmp/hi K,len; bf`**: the SH branch expanders turn any test of a register
  against a constant into GTU with `bt`/`bf`; the GEU form needs a non-constant operand at expand time, a local
  `unsigned int max = 0x1001; ... else if (max < len)` (sDA_BssOppWrite_callDataComposeFunc).
- **A shared tail store the original keeps in each case** (`bra end; mov.w r1,@r2` where ours jumps onto another
  case's identical store): crossjumping runs before sched2, so a case that ends with another statement in the source
  (`list = &pkt->alert.list;` after the store) does not match, and sched2 then moves that statement up again
  (smlc_ItemCreate).
- **Two independent loads in the other order at a join** (`mov.l @(8,r15),r4` before the `mov.w` offset constant
  of the store's address): a `volatile` read of the source field (`self->surf = *(volatile int *)&m.surf;`) moves
  it ahead.
- **A single-use base register that combine/cse folds into an r0 index** (`mov.w 0x4fc,r2; add r4,r2; mov.l
  r1,@(44,r2)` in the original, `mov.w 0x528,r0; mov.l r1,@(r0,r4)` in ours): launder the base,
  `char *b = (char *)self + 0x4fc; __asm__ ("" : "+r" (b)); *(int *)(b + 44) = 0;`.
- **`mov.l @(n,rP),r5; mov #0,r6` before a call is a 64-bit argument**: an `unsigned` field passed to an `unsigned long long` parameter (an `unsigned long long` member gives two loads), not a `P2 {a, 0}` struct (whose `mov #0,r6` is scheduled first and then fills the delay slot of a preceding `bf`).
- **A dead `mov.w r5,@r14` before a by-value argument call** is a reference bound to a temporary of another type: `const short &r = (unsigned char)x; op(r);` (`const signed char &r = <char &>`); a same-type reference binds the object and leaves no slot.
- **`mov.w K,r0; mov.l @(r0,rB),r5` for an int field past displacement 60**: write `int k = K; f(*(int *)(base + k));` with a plain local. A constant offset folds into `base + (K & ~60)` with a shared high part, and a pinned `register int k __asm__("r0")` plus empty asm keeps the index but stops sched2 hoisting the call-address pool loads and the `mov rM,r4` delay-slot filler. The asm form is only right for a second and later put in an arm (`mov.l @(56,rY),r1; mov.w K,r0` after the call).
- **`mov #0,r0` dropped after `tst r0,r0; bf`**: postreload move2add takes a conditional jump on `(ne rX 0)` as an
  implicit `rX = 0` on its fall-through and deletes a following `return 0`'s `mov #0,r0` (unless a label stands
  between). A label there (the return-0 block also reached by a `goto` from elsewhere) keeps the move, but flow2's
  crossjump then merges any other `tst; bf` whose two edges go to the same blocks, whatever register it tests
  (AT_Process: the `__asm__ volatile ("")` before the short path's `goto fail` stays in the matched form).
- **A loaded pointer copied right away** (`mov.l @(r0,r1),r1; add r1,r10; mov r1,r2`: the load feeds one sum and a
  copy that lives on) is a variable assigned twice, read after the sum: `parser = &ctx->inst->opp->parser; opp =
  ctx->inst->opp;`. With one set, cse makes the variable itself canonical and the sum moves away from the load; a
  dead `opp = 0;` later is enough for the second set, and costs no code. Where the original's copy register comes
  before the other pointer's, give the later uses their own variable so the twice-set one stays short and
  outranks it in global allocation (DataAccess_Call_ExportVCardCB).
- **`= 0` stores before and after a call each with a fresh `mov #0,r1`**, where ours shares one callee-saved zero
  (or takes a variable a test just proved 0): the success arms jump to a label at the block (`if (ret == 0) goto
  check;` per case, `check:` inside the `if (ret == 0)` block), which ends cse's knowledge of the tested zero, and
  the first store goes through `register int zero __asm__ ("r1") = 0;`, a hard register the call clobbers, so the
  second `= 0` is a new constant (DataAccess_Call_ExportVCardCB).
- **`add #-N,r0` between two `@(r0,rB)` loads** is postreload move2add of the second constant: both are plain `int k` locals in one scope, the second access just `*(char *)(y + 137)`.
- **A `char` parameter shifted in place in its callee-saved copy** (`extu.b r5,r8` at entry, `add r8,r8; or r0,r8`
  in the arms, one `extu.b r8,r8` at the join, then `mov r8,r5` into a call): the copy is an `unsigned int` local
  (`unsigned int dlci = dlci0;`) assigned in both arms and truncated once (`dlci = (unsigned char)dlci;`), and the
  callee's prototype in this file takes `unsigned int`, or the argument gets a second `extu.b` (bt_chConnect).
- **`tst r,r; subc r6,r6; add #1,r6` for a `bool` argument** is `int t = -(x == 0); f(.., t + 1)`; `x != 0` gives `mov #-1,r6; negc`.
- **A zero the firmware keeps in r2 while ours uses r1** can be pinned: `register int k __asm__("r2") = 0; store = k;` in the one arm that needs it.
- **Callee-saved pairs swapped after a declaration-order sweep**: pin one value of each swapped pair to its hard register and let the rest follow. A parameter is pinned through a copy, `f(void *handle, void *msg0) { register void *msg __asm__("r9") = msg0;`; RemoteCtrl_EvntTestServiceReq needed that plus `register void *gcf __asm__("r11");` after all 720 orders had failed. Pinning the wrong member of a pair, or a value that shares its register with another later, makes things worse: try each member alone first.
- **Constants held in callee-saved registers across a call chain** (`mov rN,r5` for some ids, a fresh `mov.l` for the others) follow the call count of each constant; when a hoisted set differs, recount the calls per block before pinning (a missing call in the second block moved the set).
- **A second operand written as `(char *)this + K` in every call** (no local) keeps `this + K` from being cached in a callee-saved register; the local `char *b` made the base registers swap.
- **A tail struct reached through an inline accessor, not a pointer local**: `T &tail() { return *(T *)((char *)this + K); }` shares one base register inside the first extended block and recomputes `mov.w K,r1; add` in a later arm, as the firmware does; a `T *tail = ...` local is a pseudo that every arm reuses (`mov r10,r5`), and an asm-opaque copy of `this` fixes that but changes the scheduling of the temp addresses (`087918e8`).
- **`@(0,rN)` for a 64-bit field at a big offset**: `((long long *)((char *)this + K))[0] = v` and the matching `[0]` read give the explicit zero displacement; `member.m_id = v` through a helper reference gives `@rN` (`08791624`).
- **`movt`/`or` of two compares, then a third `cmp/eq` with its own store**: `if (c == '\n' || c == '\f' || c == '\r')`
  with one body; the first two fold to `movt`/`or` and the third keeps a branch. Written as `else if (c == '\r')`
  with the same body, cse reuses the `or` result as the stored zero (`sGCFDecollator_Scan`).
- **A zero in a callee-saved register shared by a stack argument and a later store**: `n = f(a, b, 0, 0, z = 0);`
  then `__asm__ ("" : "+r" (z));` and `n->next = (T *)z;`. The assignment inside the argument list puts the
  `mov #0` after the stack adjust and the precomputed register arguments; a separate `z = 0;` hoists it. The zero's
  pseudo then outranked a parameter's; an empty `__asm__ ("" : : "r" (path));` at the top gave the parameter back
  its register and pushed the next one into `fr13` as in the original (`hgListScan`).
- **A stacked parameter held in a register, its sum computed into another parameter's register**: `add rH,rY;
  mov.l @(n,rG),r1; sub rY,r1; mov r1,rY` is `y += h; y = g->height - y;`. Written as one expression
  `y = g->height - (y + h)` the sum goes to a temporary, `h` stays in its stack slot and the float spill set shrinks
  (`A2DGGraphics2D_clearRect`).
- **An error block that falls into the loop after it** (`hgError` straight before `mov #0,rI; cmp/ge`) has no
  `return`: the original runs on after the cleanup (`A2DGGradientPaint_setStopList`).
- **Frame slots of spilled locals follow declaration order**, lowest address first. To move a slot without moving
  its zero store, declare the locals in slot order without initialisers and assign them in the original's order.
  An empty `__asm__ ("" : : "r" (ok), "r" (ok));` raises a flag's priority into a callee-saved register; put it
  inside the `if (ok)` it guards, since between two tests it stops jump threading past the second (the
  `bt` displacement changes while an aligned diff that normalises targets still shows a match).
- **A flag tested after its only setter** (`mov #0,r1` before a test, `mov #1,r1` in the copy path, then `extu.b
  r1,r0; tst`): the copy and flag are an inline `unsigned char load(void *dst, const void *src)` returning `ok`;
  `if (load(r->data, t->data)) update(r);`. Written in line, jump threading drops `ok`; the pointer arguments put
  the `dst` address ahead of the test (io-media-nvidia `nvma_recs_init.c`, 63 to 37).
- **A `while` entered through its test at the bottom** (`bra` to the test, loop-invariant addresses still hoisted):
  the condition is an inline helper with `if (...) return 1; return 0;`. The inlined `return` leaves a label in the
  exit test, so jump does not copy the test to the top; a plain condition, a statement expression or `?:` is copied
  (`hgAppendCmds`). A field read for a `cmp/eq #imm,r0` and reused (`mov r0,r8`) is a local (`unsigned i =
  c->numCmds;`); re-reading the field lets the return value take `r0` there.
- **A parameter an inline helper uses without a register copy**: declare it `T *const p` in both the helper and the
  caller. GCC 3.3's inliner substitutes an argument that is a read-only declaration instead of making a new
  variable; a plain parameter gets a `mov rA,rB` copy that the code after a join then uses (`hgeglSurfaceRemove`).
- **A `-1` kept in a callee-saved register for early `negc` tests** is a local initialised to `-1` at the top that
  is assigned again later (`int best = -1;`): cse uses its register for the store-flag constant (`hgTargetManagerBind`).
- **Loop-invariant loads hoisted ahead of a loop whose body reads them conditionally** come from locals read before
  the loop; when the copies of the parameters (`mov rT,r5`, a spilled `tm`) also show, the loop and what follows
  it are an inline helper, forced with `__attribute__((always_inline))` when it is too big for GCC 3.3's limit.
- **Move mutations alongside swaps**: an adjacent-swap sweep stops when a statement must pass several neighbours and
  every step on the way scores worse. A mutation that moves one statement to each other position in its run (same
  indent, no calls, neither statement writing what another reads) finds those: io-media-nvidia
  `nv_ps_stream_pes.cc`'s clearing stores with `x138 = 0` last of four (248 to 234 ld.py lines),
  `nv_ts_parser_input.cc`'s `m_x3c = 0` after `m_started = 1` and two declarations moved down (319 to 222). Keep
  swaps and moves inside function bodies: a swap of two struct members scored 10 lines better and changed the layout
  another unit fills (`nv_asf_src_ext_stream.cc`). `out/wip/unpark-hp12/gsw.py` runs swaps, moves, operand flips,
  expects, launders and `int`/`long`/`unsigned` declaration types greedily with plateau steps.
- **Score flag sweeps by structure, not raw halfwords**: a flag that fixes block structure can rename a long-lived
  register and raise the raw count. `-fno-if-conversion` took io-media-nvidia `nv_ps_stream_pes.cc` from 113 to 85
  register-normalised lines (`ld.py -n`) while raw rose 234 to 290 (`this` from r10 to r12), and opened the way to
  64; hp12 had dropped it on the raw number. Rank each flag by the `-n` count and the size gap first
  (`out/wip/unpark-hp18/fsw.py` prints raw, normalised and size delta per draft and flag).
- **Null checks of simple parameters that stay branches**: `if (a == NULL || b == NULL)` on two register parameters
  folds into `tst; movt; tst; movt; or`, and `while (n != NULL && rc == 0)` into the `negc` form. An original with
  `bt.s`/`bf` per test is `if (a == NULL) rc = 1; else if (b == NULL) rc = 1; else { ... }` (libtools'
  `StarRec_LL_*`), while the or-form is `StarRec_DynArray_Get`'s plain `||`: try both; a test through memory
  (`*out != NULL`) never folds. A `mov rX,r3` in the `bt.s` slot of a
  data compare, with r3 the result, is `if (n->data == data) res = n; else ...`, not `res = n` before an `!=` test.
- **`mov #-1,r3; negc r3,r1; tst r1,r1` for a single null test** (the `-1` then reused by the stores) is the test
  of a flag local, `int ok = h != 0; if (ok) {...}`; a plain `if (h != 0)` gives `tst r4,r4` (libtools
  `StarRec_CC_ChannelConfig_Normal`). A run of constant stores to one struct scheduled out of field order matched
  written in the firmware's store order.
- **A run of `negc` flag tests and early returns with no stack pop after the last call**: each test is its own flag,
  `int ok = h != 0; if (!ok) return 4; ok = out != 0; if (!ok) return 4; ok = 1 >= h->state; if (!ok) return 4;`
  (`ok = 1 >= x` gives `cmp/ge r2,r1` where `x > 1` gives `cmp/gt`), and the success path ends in its own
  `return 0;` after the `sprintf` with stack arguments, so the pending pop is dropped instead of flushed at the join
  of a status variable (libtools `StarRec_CC_FinalErrorString`).
- **A pointer reloaded into the argument register (`mov.l @(28,r4),r4`) and copied to a callee-saved one only right
  before a call**: an empty `__asm__ volatile ("" : : "r"(b))` right after the call on the first copy, with the
  later uses on a second local `q = b` (libtools `io_fmt_default`, `FUN_0001ab38`).
- **A const status mapper around a call with stack arguments (`rc = map(f(...))`) whose stack pop sits in the
  `bra` slot after both calls**: give the inner result its own block-scoped local, `{ int r = f(...); rc = map(r); }`
  in the `then` arm and `rc = 2` in the `else`; the nested call or early returns pop before the `bra` (libtools
  `StarRecSML_GetHeaderInformation`).
- **Several branches parked on block order matched once the `else` arm moved**: an Io writer's
  `if (full == 1) i++; else {...}` against the firmware's `if (full != 1) {...} else i++;`, and the error store
  `else *out = total;` after the success arm (libtools `StarRec_IoWrite`, `IoWriteUTF16`/`32`). When a parked note
  says "only the argument chain differs", redraft the whole function: the rest may be what moved.
- **A nested `switch` that keeps one register or block order wrong**: sweep the permutations of its case blocks (and
  `default` first or last) before touching registers; a function parked for a register swap matched with
  `case 1` written ahead of `case 4` in the outer switch (libtools `StarRec_IoFormatWriteBOM`, `HaveBOM`).
- **A wrapper that calls with `bsrf` and returns where ours sibcalls (`jmp` through the GOT)**: keep the result and put an empty `__asm__ volatile ("" : : "r"(rc))` before `return rc` (libtools' `*_Malloc` wrappers). A variadic caller also stops the sibcall; a variadic or unprototyped callee, a `void` wrapper and wider return types do not match.
- **A store the firmware puts in a later branch's delay slot, ours keeps ahead of a global load**: type-based aliasing blocks the move when the store and the global share a type. Give the global its real type (`void *` for a mutex handle instead of `int`): libtools' `ident_init` matched once `ident_mutex` was `void *`, `src_setup` once its config
  fields were `unsigned long` against the `unsigned int` result fields.
- **A conditional constant (`mov #0,r0` in a `bf.s` slot, the constant on the fall-through) with the branch sense flipped**: write the arms the other way round, `r = x <= K ? 0 : E` against `r = x > K ? E : 0` (libtools' `src_create`), and an `if (out != 0) { ... *out = h; }` wrap in place of an early `return` moves a store past the shared epilogue.
- **Two callee-saved locals that swap numbers in a function that is otherwise identical**: pin the one that should take
  the lower number with `register int rc __asm__("r9") = 0;` (libtools `FUN_0001d5a4`: status r9, direction r10;
  declaration order did not move them). A `switch` with `default:` first against last swaps which case block follows
  the `braf` table: write the cases in the order the firmware's blocks sit (`0/1`, `3/4`, `default`).
- **A shared `return i` tail that sits after the error returns**: when the firmware ends with `mov #-1,r0; bra epi`
  blocks and the `mov r9,r0` of the success return behind them, the success path is a `goto done;` to a label at
  the end of the function (libtools `uio_open_buffer` and `uio_open`), and an error block reached from two paths
  (`uio_error = 0x840e`) is written once inside the later path with a `goto` label from the earlier one.
- **A constant string used on several paths held in a callee-saved register from the entry**: a local
  `const char *nm = "Buffer";` set at the top (libtools `uio_open_buffer`: r11 loaded before the first test).
- **A loop counter that shares the register of the later scan index**: write the init loop with the same `i` the later
  code uses (`for (i = 1; i < 64; i++)`), not a macro-local `j`.
- **A status that doubles as a flag byte**: one `rc` initialised to the first error (`mov #2,r11` ahead of the entry
  test) that is also stored as `*p = rc` and tested as `st != 0 || rc != 0`, with one `return rc` at the end, gives the
  firmware's frame and register set; separate `flag`/`bad`/`st` locals add spills (libtools `StarRecSCF_SetHeaderInformation`).
- **A `for (i = 0; i < n && rc == 0; i++)` loop where the firmware's entry test is `cmp/hi rZ,rN`** with the zero kept in
  the status register: the `for` form folds `0 < n` into that compare, an explicit `if (n != 0)` ahead of a `do`-`while`
  gives `tst` (libtools `FUN_00017270`). An unused fifth word in a four-word local struct reproduces a frame one word
  larger.
- **A retry-loop pointer set-up that the firmware recomputes each pass** (`g = &h->g` as the first statement inside
  the `do`) with `register T *g __asm__("r10")` fixes the r9/r10 order of `h` and `g` when plain declarations give the
  reverse (libtools `FUN_00029e30`).

- **A first guard whose `mov r4,rN` sits in a later test's `bt.s` slot** (`mov.l @(16,r4),r4; tst r4,r4; ...; bt.s end; mov r4,r9`):
  `(t = s->d) == NULL || (d = t, t->reader == NULL) || ...` reproduces the slot; the copy is a comma expression
  inside the second test (libscp_core `FUN_000388cc`).
- **`register T x __asm__("rN")` on a variable that lives across calls** (`ret` pinned to `r13` in a function with a
  256-byte buffer) changes the code, not only the register: instruction count fell by 40. Pins are for
  variables whose uses are already straight-line.
- **Error-first nesting** (`if (rc != 0) {err} else {rest}` at every step) is not the way to get the original's inline
  error arms ending in `bra end`: GCC moves the arms to the tail and duplicates the return epilogue into
  some of them (libscp_core `FUN_00030b28`).


- **Parameters and `ret` kept in a frame block at `r14+12..` that every use reloads**: the state was a local struct
  (`struct { o; data; len; written; ret; p; } s;`), which GCC 3.4 never splits into registers; a plain-scalar draft
  comes out 20 insns short with a smaller frame (libscp_core `FUN_00039e60`, 14 diff blocks instead of 44). Declare a
  byte buffer ahead of the struct to get the original's buffer-first frame.
- **A `||` chain that the original compiles as separate `bt`/`bf` branches**: GCC joins two bare compares into
  `movt`/`movt`/`or`, but not a compare with a deref behind it, so `p == NULL || (name == NULL || *name == 0)`
  (right-nested) gives three branches and `p == NULL || name == NULL || *name == 0` gives `movt`/`or` for the first two.
- **`if (a == NULL) return k;` ahead of work that also ends in `return ret`**: the original's `mov #4,r10` / `mov r10,r0`
  pair is `ret = 4;` with the work in `if (a != NULL) { ... }` and one `return ret` (libscp_core `FUN_000399ac`).
  A `len + 1` computed before the guard is `len += x; len++;`, not `calloc(1, len + 1)`.
- **A `static const char k[] = "..."` array at file top lands in `.rodata` in definition order, ahead of the
  function-literal pool**: use it to fix two literals the firmware has in the opposite order to first use, and define a
  global `const char x[]` after them when it follows them in `.rodata` (`queue_pair.c`).

- **`if (ret == 0) {ok} else if (ret != 6) {err}` against `tst r0,r0; bt.s ok; cmp/eq #6; bt.s end; bra err; ok: ...;
  err: ...`**: the firmware's order (test 0, test 6, jump to the default block placed after the ok block) is a
  `switch (ret) { case 0: ok; break; case 6: break; default: err; break; }`; every if/else-if or nested form puts the ok
  block straight after the test with a `bf` and the err arm behind it (libscp_core `ISCore_CheckNeedVerStr`).
- **A function parameter in `r8` and `ret` in `r9` where plain code gives the reverse**: a parameter cannot carry the
  pin, so `register T *cc __asm__("r8") = c;` at the top and `cc` in the body; with the locals declared in the order
  of the firmware's zero stores (`ret` first, then the node pointers, then the `unsigned char` slots) the whole
  prologue matches. The pin is harmless here because every use is straight-line (libscp_core `ISCore_CheckNeedVerStr`,
  `ISCore_CheckDefVerStr`; the `__asm__ ("" : "+r" (ret))` barrier stays).
- **A guard chain whose arms all end `ret = 1`**: GCC cross-jumps identical `ret = 1` arms into one `bra end; mov #1,rN`;
  `||` instead gives `movt`/`or` (libscp_core `sISSpm_CheckComp`). A guard whose arms differ (each a different
  `SendError2Router` string) keeps its own `mov #1` per arm in the `bra` slot.
- **Loop-invariant loads the firmware hoists in a fixed order** (`mov.b @r14,r1; mov #3,r5; mov.l @(12,r14),r7;
  extu.b r1,r6` before the loop): copy the byte and the pointer into locals inside the guard,
  `if (n != NULL && *out != 3) { unsigned char m = maj; unsigned char *pm = pmin; do { ... } while (n != NULL && *out != 3); }`;
  the body `if (n->major != m || *pm < n->minor) *out = 3; else n = n->next;` gives `bf.s` to the set block and
  `cmp/hs; bt next`, where `==`/`<=` spellings give the inverted `cmp/hi` polarity.
- **`cmp/eq r1,r6` in the firmware against `cmp/eq r6,r1` from every spelling of `m != n->major`**: reading the loaded
  byte into its own local first, `unsigned char mj = n->major; if (m != mj || ...)`, flips the operand order; with a
  value loaded once and compared once, `maj == num->major` is the form that matches (`num->major == maj` swaps).
- **A frame slot the firmware reads back after every store** (`mov.l r0,@(12,r14)` ... `mov.l @(12,r14),r8` at the join):
  a `volatile int rc` for the inlined helper's result reproduces the reload but moves the other slots (`node`, `pmin`
  shift from 4/8 to 8/12 and `rc` takes 4): the firmware's slot order is not a declaration-order question
  (libscp_core `ISCore_SetDefVerStr`, parked).
- **A parameter the firmware keeps in the frame (`mov.l r4,@(4,r14)` at entry, tests load it back)**: `AliveIn **volatile pp
  = pp0;` and `__asm__ ("" : "+m" (pp));` both reproduce the spill, but the slot lands behind the address-taken local
  (`@0` against the firmware's `@4`); `(void)&pp;` and `*(&pp)` fold away and leave the parameter in a register.

- **`mov #20,r0; mul.l r0,r4` where ours loads the constant into `r1`**: the multiplier is a pinned local,
  `register int k __asm__("r0") = 20; return n * k + 0x2000;` (libhybrid `vgiUnk371e8`). A plain `int k = 20;`, the
  addend in a local and the reversed sum do not move it.
- **`dmulu.l r2,r2; sts mach,r0` read once, where ours reads `mach` twice and pads with a `nop`** (`(unsigned long
  long)m * m >> 32` uses the highpart pattern, which stores `nop` after `sts mach` and is re-read for every use):
  take the product through a union, `union { unsigned long long q; unsigned w[2]; } p; p.q = (unsigned long long)m
  * m; hi = p.w[1];`, which is the DImode pattern with the dead `sts macl` removed. Then pin the three values to
  the original's registers, `register unsigned m __asm__("r2")`, `register unsigned hi __asm__("r0")` plus
  `__asm__ ("" : "+r" (hi));` so the copy of `hi` is not made, and the pool constant `register unsigned k
  __asm__("r3") = 0x80000000u;` declared after `m = x << 8;` and or-ed in afterwards (`m |= k;`), or its load comes
  before the shift (libhybrid `hgFloatSquare`).
- **A float select inside a loop with `w = up; if (!(d > 0.0f)) w = down; y += w * d;` leaves `dst[i]`/`src[i]` r0-indexed**
  (`mov #4,r0; fmov @(r0,r5),fr2`): the ternary `w = d > 0.0f ? up : down;` followed by `y += w * d;` lets loop.c
  strength-reduce both arrays into post-incremented pointers with the pre-header after the `n` test (libsse
  `smooth2`). Folding the ternary into the product (`y += (d > 0.0f ? up : down) * d`) puts a multiply in each arm;
  reusing `w1` as the selected value (`w1 = d > 0.0f ? w1 : w2; y += w1 * d;`) gives the original's `fr` roles when
  two weights are chosen between (`smooth4`).
- **A loop whose counter also feeds a float conversion keeps its arrays indexed** (`mov #4,r0; fmov @(r0,r5),fr3`,
  the biv is needed anyway); the original's `add #4,r1; add #4,r5` after the `n` test is a hand-rotated loop,
  `i = 1; if (i < n) { q = dst + 1; p = src + 1; do { ...; d = *p++ - y; ...; *q++ = y; i++; } while (i < n); }`,
  with the two pointer initialisations in the order the original adds them (`q` first when `add #4,r1` is first).
  A smoother that stores `dst[0] = y` before the test has the load in the `bt.s` slot; one without that store
  (`smooth3`, `smooth4`) does not.
- **`*q++ = v` copies `q` into a scratch register for the store and bumps it early** (`mov r2,r1; add #4,r2; ...
  fmov fr1,@r1`): `*q = v;` at the end of the body with `p += 2; q++;` after it stores through `q` itself and puts
  the `add #4,r2` in the back-branch slot (libsse `0x27620`, first loop).
- **A load the original hoists above a store of the same `int` type** (`mov.l @(8,r9),r6` before `mov.l r1,@(12,r11)`,
  ours after it): declare the stored struct's fields `long` (`St { long f0, f4, f8, f12; ... }`); stores of another
  type no longer conflict, so sched2 may take the whole run of loads first (libsse `limits_create`, 840 B, after
  `unsigned` and a `long` on the loaded side only moved one load).
- **Two zeros in callee-saved registers whose stores share the first one**: the zero stored to frame slots (`n1 = 0;
  n2 = 0;`) is the register of whichever zero variable is declared before them, so `St *s = 0; Lim *o = 0; int n1 =
  0; int n2 = 0;` gives `o`'s register to the slot stores, `Lim *o` first gives it to `s` (`limits_create`).
- **A `p[0] = ret;` store the original issues after the float-mode switch** (`lds.l @r1+,fpscr` first, then `mov.l
  @(16,r11),r1; mov.l r7,@r1`): compute the float product the loop needs first, `float k = n1 * 0.05f; p = s->f16;
  p[0] = ret; for (...) p[i] = (int)(i * k + 0.5f);` (`limits_create`).
- **`mov r4,r1; add r1,r1; mov r1,r3; shlr16 r3` (a temporary for `x + x` copied before the in-place shifts)**:
  the sum has to stay live after the shift; `unsigned t = x + x; int e = (int)(t >> 24) - 126; __asm__ ("" : :
  "r" (t));` produces the copy (libhybrid `0x4306c`, not matched: the other registers differ).
- **The compare script's tail past the first literal pool is not code**: a diff hunk that starts with `mov rX,r1 /
  .word X` and continues with `stc`/`sts` lines is the pool decoded as instructions, but an earlier hunk with real
  instructions can sit just before it. Run `make <name> <name>-verify` before calling a draft matched.
- **`mov.l addr,r0` after `mov r0,r4` but ours loads `mov.l cmd,r5` first** (tail command family of `libhybrid`,
  `-Os -fdelayed-branch`): the object is GCC 3.4.4, not the QNX 3.3 of the rest of the library; 3.4 orders the
  call address first, and twenty more functions of the same object matched on the first draft. When one scheduling
  order resists every source change, compile the draft with the other compilers before tuning (the `.comment`
  version is a hint even where most objects match another).
- **An instruction the original places between two independent products** (`mul.l r4,r7; sts macl,r2; neg r0,r3;
  mul.l r5,r7`, ours `neg` after the second `mul.l`): declare it as a pinned local between the two products,
  `register int a __asm__("r2") = r * x; register int n __asm__("r3") = -s; int b = r * y;` and use `a >> -n`
  (libhybrid `vgiNormalize`).
- **PIC `bsrf` call address in the wrong register** (`mov.l pool,r2; bsrf r2` where ours takes `r1`): the register
  follows the callee's return mode, `void` gives `r0`, `int` `r1`, `long long` `r2` (libhybrid `hgFontRunWith`, whose
  interpreter returns `long long`; its caller `hgFontRunLocal` returns that on). When only one call site needs another
  mode, cast the callee at that call, `((void (*)(T *, void *, int))f)(t, n, k);` (`vgiTableDestroy`), and leave the
  declaration for the other callers.
- **A shared `mov #-1,r0` tail the original keeps in both arms** (crossjumped in ours: one arm branches into the
  other's last instruction): order the failure arm's statements so the tails differ before sched2, `r = -1; *out =
  0;` in one arm and `*out = 0; r = -1;` in the other (`hgResourceRead`).

- **A spilled parameter the firmware tests straight from its argument register (`tst r5,r5` where ours reloads `mov.l
  @(4,r14),r0; tst r0,r0`)**: the first test is on a pinned copy, `register void *t __asm__("r5") = buf;` and `else if
  (t == 0)`, with every later use on `buf`; the entry spill store stays and the test reads r5 (libtools
  `StarRec_BStrWriteInt32Array`).
- **A failure block (`rc = 12; bra end`) laid out between the test and the success body**: write the failure as the
  `then` arm, `if (IoWrite(...) != 0 || got != n << 2) rc = 12; else if (h->base != 0) {...}`; the `&&` form with
  `else rc = 12` puts it last. A trailing `if (endian != h->endian && p != 0) free(p);` that gives `negc` is the nested
  `if (endian != h->endian) { if (p != 0) free(p); }` in the original.
- **Two spilled locals whose frame slots come out swapped (`sz` at 20 and the loop counter at 24 in the firmware)**:
  spill slots follow pseudo creation order, so a counter declared at function scope takes the lower slot; declare it
  in the inner block after the other local (`unsigned int i;` right before its first use there), and keep it
  non-`volatile` (the firmware loads, increments and stores it once per pass). A pinned loop pointer's zero
  (`register int off __asm__("r10")`) is set after the entry test when written `i = 0; if ((i < n) & (rc == 0)) { off =
  0; do { ... } while ((i < n) & (rc == 0)); }`; in a `for` header it is hoisted above the compare (libtools
  `FUN_00017270`).
- **A byte the firmware loads twice in one loop (`mov.b @r0,r1; tst r1,r1; bt out; mov.b @r0,r0; cmp/eq #1,r0`) where
  cse shares one load**: read the second use through `*(volatile signed char *)&e->state`; a `char` field that is
  read once before the loop with `extu.b` is `unsigned char st = e->state;`. A mod step `idx = (idx + step) % n`
  with `mov r9,r7; add r11,r7 ... mov r7,r4; mov r3,r5; mov r7,r9` before the `jsr` is a pinned dividend and
  bound, `register unsigned t __asm__("r7") = idx + step; register unsigned n __asm__("r3") = h->n; idx = t; idx -=
  t / n * n;` with `idx` pinned too (libtools `FUN_00016fdc`).

- **`mov r8,r4` of a second call placed after the `fmov frN,fr5` argument move, ours before it**: declare the callee with
  the parameters in the other order, `int f(float v, int frac)`; the registers stay the same but the argument moves
  come out in the original's order (`vgiVec3Make`, `0x38a24`).

- **`rc & ((rc == 5) - 1)` after `rc == 0 || rc == 5` as `tst r0,r0; movt r1; cmp/eq #5,r0; movt r2; or r2,r1; tst r1,r1;
  bt.s; add #-1,r2; and r2,r10`**: the compare result is one value shared by the test and the mask. Write
  `z = rc == 0; e = rc == 5; if (z | e) rc = rc & (e - 1);` with `register int e __asm__("r2"); register int z
  __asm__("r1");` (without the pins combine duplicates `e` into the `add #-1` as a second `movt`; an `__asm__("" :
  "+r"(e))` barrier stops that too but moves the `mov r0,r10` out of the `bt.s` slot). Tail fields the firmware
  reloads (`mov.l @(28,r8),r1` before each store and each argument) are plain `h->b->w20 = save;` with no `b` local,
  except one `IoBuf *b = h->b` shared by the `save = b->w20` load and the first `memcpy` argument (libtools `io_bom_detect`).


- **Register copies of two parameters swapped (`mov r5,r8; mov r4,r9` against `mov r4,r8; mov r5,r9`)**: an empty `asm volatile("" :: "r"(a))` after the last use of the first parameter keeps its pseudo live to the end and gives the original order (MMI3GApplication `FUN_08062c44`). Try it per parameter and at the function start as well.

- **Call-target register order** is fixed with `register T x __asm__("rN")`; `int k = offset` locals force
  `@(r0,rN)` addressing; a void versus int callee return decides `jsr @r0` against `jsr @r1`.
- **Spurious `extu.b` in `||` conditions** disappears when the file is compiled as C instead of C++ (bool typing).
- **Array-delete loops** come from `delete[]` on a class whose element destructor has an empty body.
- **An 8-byte by-value struct argument whose original loads word 0 before word 1** (where ours splits a `DImode` load
  high-word first, overwriting the base register on the low word and shifting regrename ticks in the block and every
  following block): the caller passes two separate `int` arguments, not an 8-byte struct (`nv_frame_done.cc`:
  `nedl_aspect_fit(..., int m0, int m1)` plus `if (self->shown)` first and `short *` stores into `t.p0`/`t.p1`, 78 to 0).
- **A constructor whose late scalar fields are stored before `vptr`, `owner` and 64-bit zeroed sub-objects**: those
  scalars are in the initializer list while the 64-bit zero runs are inlined `memset`s in the constructor body
  (`nv_hli_ctor.cc`, 46 to 0).
- **Inlined `__builtin_memset` on a local struct gets the struct's alias set, not alias set 0** (under GCC 3.3.5 strict
  aliasing): if a store before the `memset` uses a type with a different alias set from the struct's fields (e.g. `long`
  against `int` fields), `rnreg` closes the preceding store's chain first (giving it the later/different register) while
  `sched2` freely reorders the `memset` stores ahead of it (`nv_ps_stream_audio.cc`, 5 to 0).
- **A `const unsigned char &` parameter passed an `int` loop counter** (`q.put(i, -1)`) creates a compiler temporary on
  the stack per call site (giving distinct `@(0,r15)` / `@(1,r15)` / `@(2,r15)` slots) and keeps `i` in `r8` ahead of
  `this` in `r9` under plain `-O2`, where an explicit `unsigned char c = i; put(&c, -1)` local shifts loop allocation
  (`nv_h264dec_buf_release.cc`, 104 to 0).
- **Stopping `flow2` cross-jumping from merging `*out = b[i].base` and `*out = b[i].base + (b[i].size >> 1) * k`**: in
  the single expression GCC evaluates the complex right operand first so `base` is loaded last and reuses `r1` (matching
  the first arm's `r1` store). Loading `unsigned char *p = b[i].base;` before `*out = p + (b[i].size >> 1) * k;` keeps
  `p` live across the multiply in a distinct register so the two stores differ and do not cross-jump
  (`nv_h264dec_pool_alloc.cc`, 451 to 0, also dropping spurious `memset` calls in pools 1 and 2).
- **Void vs `int` return type on callees whose return value is ignored** (GCC 3.3.5 `-frename-registers`): changing
  `calli` (`void`) to `call_valuei` (`int`, which writes `r0`) alters regrename's `r0` chain termination and can fix
  call-target register choices and `sched2` call-address hoisting across an entire function
  (`dsp_health_monitor_thread_proc.cc`, 122 to 0 with `virtual int Stop()` and `int dsp_boot_request_shutdown()`).
- **Expanding `goto nomem` / `||` error chains into separate `else if` arms (GCC 3.4.4 `-Os -fno-gcse`)**: each separate
  `else if` arm that sets `ok = 0` adds a reference to `ok` (raising it across a `floor_log2` priority boundary so it
  wins a callee-saved register without a pin) and breaks `max-cse-path-length` tracking for repeated base pointers like
  `s + 64`, while `crossjumping` merges the identical error arms back together after register allocation (PSSBSSProcess
  `sSimService_OpenCallback`).
- **Stopping a 2-insn `mov #0,r1; mov.l r1,@(4,r14); bra` leaf from crossjumping into a shared zero-store block (GCC
  3.4.4 `-Os -fno-gcse`)**: `volatile` stores still match in `flow2`'s `old_insns_match_p` (`rtx_equal_p` ignores
  `MEM_VOLATILE_P`). Hoisting `register int z __asm__("r1") = 0;` ahead of the preceding branch leaves only 1 insn
  (`mov.l r1,@(4,r14)`) in the fallthrough block, which `try_crossjump_to_edge` refuses to split out of a multi-insn
  target; `dbr` then moves `mov #0,r1` into the branch's delay slot and the store into `bra`'s delay slot (PSSBSSProcess
  `btmgr_onEvent`).
- **Prologue `mov #0,r10` reused for early zero stores before `r10` receives a later call result (GCC 3.4.4 `-Os
  -fno-gcse`)**: `cse` runs before dead-code elimination, so a local initialized to `0` at the top (`void *buf = 0;`)
  stays live and takes a callee-saved register when `cse` reuses it for earlier `0` stores across a call, even though
  its first explicit read is after a later `buf = calloc(...)`. Assignments tested inline (`if ((p->f = alloc(...)) ==
  0)`) compute `p` into a callee-saved base before the call and test `r0` directly without reloading `p->f`
  (PSSBSSProcess `DataAccess_Call_OpenCB`).
- **Local zero-init stores scheduled in the wrong order in `sched2` (GCC 3.4.4 `-Os -fno-gcse`)**: when `int tmp = 0;`
  is scheduled after `const char *value = 0; unsigned long len = 0; const char *value2 = 0; unsigned long len2 = 0;`,
  strict-aliasing gives `value`/`value2` and `len`/`len2` output-dependency chains of length 2 while `tmp` (`int`) has
  no output dependency on `unsigned long`; typing `len`/`len2` as `unsigned int` puts `tmp -> len -> len2` in one alias
  set so `tmp` has the longest critical path and schedules first (PSSBSSProcess `RemoteCtrl_Init`).
- **Stopping `cse` + `rnreg` from turning `mov #0,r7` into `mov r11,r7` after a redundant null check (GCC 3.4.4 `-Os
  -fno-gcse`)**: when an outer check `if (... || cfg == 0 || ...)` saves `(cfg == 0)` in `r11` and an inlined helper
  checks `if (cfg == 0) { err = 1; ... } else { call(..., 0, ...); }`, `cse` knows `t == 0` on the `bf.s` edge and
  replaces `(const_int 0)` with `(reg t)`, which `rnreg` turns into `mov r11,r7`. Writing `else if (err == 0)` keeps
  the same control flow (since `err` is folded as 0) while breaking `t == 0` propagation in `cse`, leaving `mov #0,r7`
  (PSSBSSProcess `RcCtrl_Init`).
- **Separate identical `switch` case bodies and `if (x != K) { big } else { v = 1; }` (GCC 3.4.4 `-Os -fno-gcse`)**:
  writing each `case` in numerical order with its own copy of a repeated body raises `n_refs` on outer variables
  (`ret`, `valid`) in `global.c` above short-lived inner pseudos before `flow2` crossjumps the identical arms back into
  one block. Writing `if (e->status != 2) { ... switch ... } else valid = 1;` puts `valid = 1;` at a distant label
  after the `switch`, so `split_branches` splits `bt else_label` into `bf +4; bra else_label` with a distinct
  `dest_uid` from the post-`if` join; a later far `switch` default then redirects forward to `case 0/1`'s `bra` instead
  of backward to `e->status == 2`'s `bra`, and `dbr` steals `mov #1,r11` into `bra`'s slot (PSSBSSProcess
  `sPDIPropertyEventComposeFunc`).
- **`extern const int` timeout globals and argument-list field stores in devctl wrappers (GCC 3.4.4 `-Os`)**:
  when a global timeout passed on the stack is `extern const int tmo`, its load is `RTX_UNCHANGING_P` so `sched2`
  schedules it ahead of local struct writes; writing the parameter-sourced field inside the first argument
  (`devctl((m.a = b, self), cmd, &m, 8, 0, tmo)`) places `mov.l rN,@(4,r14)` after the stack argument push or into
  `jsr`'s delay slot (MMI3GApplication `08430f14`, `08431350`, `08431558`, `08431b70`).
- **Avoiding `add #124; @(4,r1)` / `0xbc + 44` offset splits with `register int k __asm__("r0")`**: when the firmware
  loads or stores at offsets `0x80`–`0xf8` with `mov.w K,r0; mov.l @(r0,rN)` instead of splitting off `#124` or
  hoisting `base + 0xbc`, declaring `register int k __asm__("r0") = K;` and accessing `*(int *)(p + k)` produces the
  exact indexed load/store (MMI3GApplication `089bad70`, `08364308`).
- **Pre-loading the second condition operand for a `bf.s` memory-load delay slot**: when the firmware computes
  `add #100,r1; cmp/eq #2,r0; bf.s done; mov.l @r1,r1; tst r1,r1`, evaluating `char *q = o + 100; __asm__("" : "+r"(q));
  int v = *(int *)q;` ahead of nested `if (st == 2) { if (v) ... }` prevents `&&` from folding to `movt`/`negc`/`and`
  while letting `reorg` place `mov.l @r1,r1` in `bf.s`'s delay slot (MMI3GApplication `08426984`).
- **Jump-threaded flag override (`if (flag) { ok = 1; goto body; } if (ok) { body: ... }`)**: when `if (flag) ok = 1;
  if (ok)` skips the redundant `tst ok,ok` on the `flag != 0` path via `bt.s test; tst ok,ok; bra body; mov #1,ok;
  test: bt skip; body:`, writing the explicit `goto body;` inside `if (flag)` reproduces the exact branch threading
  (MMI3GApplication `08431350`, `08431558`).
- **Dead scalar write keeping a `BARRIER` through `09.loop`, and 3-case `switch` median fold (GCC 3.4.4 `-Os -fno-gcse`)**:
  a non-empty dead scalar write in an early-exit arm (`else if (cond) { i = 0; } else { ... }`) survives `04.jump` and
  `09.loop`, keeping `bf Lbody; bra Lret; BARRIER` before the following loop so `loop.c` hoists loop-exit blocks after
  that barrier instead of an earlier one; `19.life` then deletes the dead write and `dbr` steals the target's first
  instruction (`mov #0,r11`) into `bf`'s annulled slot leaving `bra Lret; nop`. A 3-case `switch` on an `unsigned int`
  (`case 0: A; case 1: B; case 2: B; default: B;`) emits `cmp/eq #1; bt; mov #1,r1; cmp/hs r1,r0; bf.s` even after
  `case 2` folds into `default`, whereas a 2-case `switch` (`0, 1`) collapses to `tst r0,r0`. Returning `int` vs `void`
  on an extern callee can also switch the call register between `r0` and `r1` (PSSBSSProcess `smlp_Process`).
- **Pre-`if` `register` init for `bf.s`/`bt.s` delay-slot filling and `cmp/ge` against a zero register (GCC 3.4.4 `-Os`)**:
  declaring `register int saved __asm__("r10") = state;` or `register int hit __asm__("r9") = 0;` ahead of `if (...)`
  lets `reorg` fill the branch delay slot with `mov r2,r10` or compare `if (hit < n)` via `cmp/ge r1,r9` instead of
  constant-folding `0 < n` to `cmp/pl r1` (MMI3GApplication `089b318c`, `08432bcc`, `08435624`, `08431994`).
- **Advancing the `GENERAL_REGS` spill-register round-robin by one step without emitting instructions**: alongside
  `{ register int z __asm__("r1"); __asm__ volatile("" : "=z"(z)); }` to include `r0` in the reload spill set,
  `{ register int d __asm__("macl"); __asm__ volatile("" : "=r"(d)); }` consumes one `GENERAL_REGS` reload slot at that
  point and is deleted by `flow2` because `d` is dead (MMI3GApplication `08431994`).
- **`int operator==` instead of `bool operator==` on 8-byte value structs**: returning `bool` from an inline
  `operator==` materializes a `0/1` register (`mov #0,r6; ... mov #1,r6; tst r6,r6`) in GCC 3.4.4 `-Os`, whereas
  returning `int` branches directly on both `cmp/eq` tests while keeping the exact struct base-pointer loads
  (MMI3GApplication `089bfc7c`, `089bf988`).
- **Preventing CSE from folding a post-write field reload without adding a scheduling barrier on the load**: when a
  function writes `*(int *)(p + 52) = 0` through `p = this + 0x17c` and then reloads `this + 0x1b0` via
  `mov.w 0x1b0,r0; mov.l @(r0,r9),r5`, laundering `p` (`__asm__("" : "+r"(p))`) instead of `k` stops CSE from proving
  aliasing while keeping `mov.w 0x1b0,r0` directly connected to the load for `sched2` (MMI3GApplication `089bfdb8`).
- **Pre-loading variadic trace arguments into locals**: when the firmware loads several `CHBTrace::debug`/`info`
  arguments into registers before `add #-N,r15` and pushing them (instead of interleaving field loads with stack pushes
  or extra `extu.b` reloads), reading each argument into a local (`int m0 = a->m_0; ... const char *cs = str.p + 17;`)
  right before the trace call reproduces the load-then-push schedule and callee-saved live ranges
  (MMI3GApplication `089b43f8`, `08431884`).
- **Tying an opaque launder to a later call's return value**: when `__asm__("" : "+r"(p))` on a pointer is hoisted by
  `sched2` above an earlier `jsr`, preventing `dbr` from placing `add rA,rB` into that `jsr`'s delay slot, adding the
  later call's result as an input (`__asm__("" : "+r"(p) : "r"(r))`) pins the launder after the second call so `dbr`
  fills the first `jsr`'s delay slot (MMI3GApplication `08429c48`).
- **Secondary-base multiple inheritance for `+20` virtual dispatch**: when a method calls virtual slots on `this + 20`
  without `this + 20` folding or devirtualization, model the class with multiple inheritance (`struct Base { virtual void
  b0(); char pad[16]; }; struct C : Base, Sub {};`) — the primary base must declare a `virtual` method so Itanium ABI
  keeps `Sub` at `+20` rather than promoting it to offset 0 — and bind `Sub *sub = this;` in the branch where the
  firmware keeps `this + 20` in a callee-saved register (MMI3GApplication `089bfdb8`, `089b7a94`).
- **Preloaded default `switch` inside a variadic trace argument**: an inline helper `const char *s = s_def; switch (v)
  { case 0: s = s_0; break; case 1: s = s_1; break; } return s;` called inside `t.info(..., nm(f(this)))` loads `s_def`
  before `tst r0,r0`, branches to `s_0`/`s_1` with `bt.s`, and lets `dbr` steal `add #-4,r15` into the branch delay
  slots (MMI3GApplication `08434a54`).
- **`bool found = false;` declared right before `for (unsigned char i = 0; i < N && !found; i++)`**: using C++ `bool`
  instead of `int` keeps the loop's bottom test as two branches (`cmp/hs; bt.s; tst; bt.s`) instead of `xor/movt/and`,
  declaring `found` after an earlier `t.info` shortens its live range so `global.c` places it in `r8` ahead of a
  parameter in `r9`, and `extern const unsigned char N` lets `loop.c` hoist the bound into `r7` from `r1`
  (MMI3GApplication `084271bc`).
- **Keeping a temporary alive across a deferred member-pointer call**: when `m_10->set(send(this, x, makeS()))` reloads
  `m_10` *after* `send(...)` while keeping the temporary `S` alive until *after* `m_10->set(...)`, wrap the inner pair
  in an inline helper `static inline void set(Self *self, int x, const S &s) { int r = send(self, x, s); self->m_10->set(r); }`
  so the caller owns `S`'s temporary lifetime while `self->m_10` is loaded after `send` (MMI3GApplication `08424798`).
- **Loop-bottom list-pointer recomputation (`mov.w K,r10; add self,r10`)**: when a loop over `self + K` computes
  `r1 = self + K; mov r1,r10; mov.l @r1,r1` at entry and recomputes `r10 = self + K` at the bottom instead of keeping
  one hoisted pointer, bind `register int *lp0 __asm__("r1") = (int *)(self + K); int *lp = lp0; if (... < *lp0)` at
  entry and reassign `lp = (int *)(self + K); __asm__("" : "+r"(lp));` at the loop bottom (MMI3GApplication `084381d4`,
  `0860dae0`, `0860dbf8`, `08439034`).
- **Declaring a `devctl` callee returning `int` vs `void` to order stack-argument stores**: when a callee's `r0`
  return value is unused but `mov.l r0,@(4,r15)` and `mov.l r13,@r15` are swapped (putting the wrong store in `jsr`'s
  delay slot), declaring the callee `extern int` instead of `extern void` attaches `r0` to `CALL_VALUE`, breaking the
  `sched2` tie so `mov.l r0,@(4,r15)` lands in `jsr`'s delay slot (MMI3GApplication `084320a4`).
- **`bool found = false;` + `break` + `if (!found)` instead of `goto next_i` to prevent CSE from hoisting a large
  array offset**: when an inner search loop over `m_arr[list[i]]` hoists the member offset (`0x11c`) into a
  callee-saved register and spills a parameter, replacing `goto next_i` with `bool found = false; for (...) { if (...)
  { ...; found = true; break; } } if (!found) m_arr[list[i]].add(s);` changes block domination enough that `0x11c`
  stays rematerialized per use while `&list` and the parameter keep their callee-saved registers (MMI3GApplication
  `089bd09c`).
- **`if (bad) { ok = false; log(...); } if (ok) { for (...) }` instead of `else` to prevent CSE from carrying a global
  byte load across an error check**: with `else`, GCC keeps the `mov.b` + `extu.b` of `extern const unsigned char N`
  live from the `||` test into the loop entry; writing a separate `if (ok)` after the `if` lets `t.error(...)` break
  CSE so the first test drops `extu.b`, the loop reloads `&N` into its own callee-saved register, and jump-threading
  still routes the error arm straight to the epilogue (MMI3GApplication `08426bf0`).
- **Inline byte getters steering `loop.c` Pass 1/Pass 2 hoisting and `extu.b + cmp/gt`**: in GCC 3.4.4 `-O3`
  (`-frerun-loop-opt`), each `loop_optimize` pass checks `(threshold * savings * lifetime) >= insn_count` with
  `threshold` starting at `33` (`1 + n_non_fixed_regs` on SH4A with a call) and decrementing by `3` per hoisted insn.
  When an invariant pointer is hoisted *after* the strength-reduced GIVs in the preheader (Pass 2, not Pass 1) and
  subsequent similar pointers stay in the loop, inline getters returning `unsigned char` (via a `getU8` helper) and
  `short` for signed-compared fields both keep `extu.b` + signed `cmp/pl`/`cmp/gt` (preventing front-end narrowing to
  `cmp/hi`) and add enough pre-`combine` RTL insns to push Pass 1 above `(33 - 3) * 8 = 240` and Pass 2 above
  `(33 - 6) * 8 = 216`. Also check for a single shared post-`if/else` increment (`m_x2c++` after `if/else`): CSE forces
  a reload in the join block (dropping `exts.w` inside both arms) and `bb-reorder` then duplicates the tiny join block
  back into both arms (vdev-flexgps `GpsNormalizer::navSvinfo`).
- **Pre-reorder CFG order of `if`/`else` arms steering `regrename` across a `switch`**: `regrename` advances its LRU
  register ticks in pre-reorder basic-block order even when `bb-reorder` lays out the blocks identically. An empty
  then-arm (`if (cond) {} else { body; break; }`) places `body` before the continuation in CFG order; writing the
  natural `if (cond) { continuation } else { body }` and ordering `if (len != 0)` ahead of `else` puts the ticks in the
  original order across the entire `switch` (vdev-flexgps `GpsStreamDecoder::decode`).
- **GCSE `symbol_ref` hash order breaking `global.c` ties**: when two GCSE-hoisted global addresses have the exact same
  `n_refs`, `freq`, and `live_length` (e.g. `DbgLvlOut` and `&DbgFd`), `global.c` breaks the tie by pseudo number, which
  comes from the hash-bucket traversal order of `symbol_ref` assembler names in `gcse.c`. Using `__asm__("d_xxxxxxxx")`
  gives a different hash bucket from the original C symbol name; exporting the symbol under its C name in the link file
  fixes the callee-saved swap without pinning registers (vdev-flexgps `doSelectRead`, 16 to 0).
- **QNX `ClockCycles()` in a `uint64_t` local**: reads of `0x7bff8014`/`0x7bff8018` followed by `sub` and a 64-bit
  shift are QNX's `ClockCycles()` inline from `<sys/neutrino.h>`, whose `__asm__ __volatile__` keeps the two loads and
  `sub` together. Assigning `uint64_t cc = ClockCycles(); return (cc >> 30) / div;` keeps `cc` in its own DI register
  pair instead of coalescing it with the shifted result in `r4:r5` (vdev-flexgps `TimeAccess_HiResTim`, 71 to 0).
- **Real struct fields vs cast-pointer indexing on a global struct**: `((unsigned char *)g.hw.w)[20]` folds into a
  single `(symbol_ref + 0x120)` pool literal, while accessing a byte member at that offset emits `mov.w #0x120; add
  rG` from the base symbol. Combining that with early return on the guard and `ret = f(); if (ret != -1 || errno != K)`
  keeps `__get_errno_ptr` from being hoisted into a callee-saved register across both `errno` accesses (vdev-flexgps
  `FlexGPS_GPS_AntennenStatusAbfragen`, 90 to 0).
- **`switch (select(...))` inside `while (1)` sharing the buffer size with `&rfds`**: `while (1) { switch (select(fd + 1,
  &rfds, NULL, NULL, &tv)) { case -1: ... return; case 0: ... break; default: ... } }` keeps `0x400` in one callee-saved
  register shared between `&rfds` (above a 1024-byte `buf`) and `read(..., sizeof(buf))` instead of spilling `nfds` or
  folding `r15 + 0x404` (vdev-flexgps `doSelectRead`, 147 to 0).
- **TBAA alias set (`long` vs `int`) breaking `sched2` `depend_count` ties**: when an address-taken `int` local (`&n`
  passed to `ioctl`) is loaded before a struct field (`g.f += n; g.g += n;`) where the original loads the field first,
  typing both `int` adds `REG_DEP_ANTI` edges from the struct stores onto the `n` load, raising `n`'s `depend_count` in
  `haifa-sched.c`'s `rank_for_schedule`. Typing the struct fields `long` (matching `%ld` print formats) puts them in a
  distinct alias set, removing the anti-dependences so `INSN_LUID` keeps the field load first (vdev-flexgps
  `FlexGPS_RxTask`, 4 to 0).
- **`-fno-builtin` and `PRED_CALL` around inlined helpers**: in GCC 3.4 `-O3`, builtin `strncmp`/`strlen` emit
  `call_insn/u` (pure), which suppresses `predict.c`'s `PRED_CALL` and pulls an inlined callee's branch out of its
  out-of-line position; compiling the unit with `-fno-builtin` restores normal calls and block layout
  (vdev-flexgps `0805a420` `Parser::expect`).
- **Output pointer type (`unsigned long *` vs `unsigned *`) under `-O3` strict aliasing**: on 32-bit SH-4,
  `unsigned long` has a separate strict-aliasing set from `unsigned int`/`int`, so writing `*out = v` through an
  `unsigned long *` lets `sched2` schedule `*out = v` ahead of `unsigned`/`int` struct field stores without forcing
  reloads (vdev-flexgps `0805a920` `bitRead`).
- **Nesting an upper-bound check inside a lower-bound `if`/`else`**: writing `if (c >= lo) { ... if (c > hi) return -1;
  ... } else return -1;` instead of two sequential `if`s reverses the pre-reorder order of the two error exits, shifting
  `regrename` ticks and register choices across the loop body (vdev-flexgps `0805a920` `bitRead`).
- **Two-byte case-folding loops (`(d != 0) | (ca == 0)`)**: loading both bytes into `unsigned char` locals before
  passing them through an inline `int` case-fold helper inside `for (;;) { ... if (d != 0 || ca == 0) break; }`
  avoids the `r0` conflict on the folded pair and produces `(d != 0) | (ca == 0)` (`negc`/`movt`/`or`/`bt.s`) rather
  than `(d == 0) & (ca != 0)` (vdev-flexgps `0805ab80`-`0805acc0` `stricmp`/`strnicmp`).
- **Post-increment index loads (`i++; ch = src[i++];`)**: advancing an index step by step instead of `src[i + 1]` /
  `i += 2` produces `@(r0,rBase)` indexed byte loads and matching register allocation (vdev-flexgps `0805aa40`
  `rleDecode`).
- **Stopping GCC 2.95 `loop.c` `load_mems` from hoisting address-taken locals**: moving a loop-exit check that calls a
  helper taking `&local` (`if (cl == NULL) return fn(&pl, ...);`) inside `for (pl = NULL; ; ...)` places a `call_insn`
  in the loop body, keeping `pl`/`cl` in stack slots and removing the post-loop null test (vdev-flexgps `0807c520`
  `_iofunc_lock_scoid`).
- **`mov.l @(0,rN)` (`0x1N00`/`0x5N00`) marks a high-offset field inside a larger global struct**: when the original
  loads/stores at displacement 0 using the 4-bit-displacement opcode `@(0,rN)` instead of `@rN`, the pool address is a
  non-zero offset into a larger global struct (`g + 0x1bc`), not a separate global at that address. Modeling it as real
  fields of the outer struct both restores `@(0,rN)` and stops GCSE from pinning that base in a callee-saved register;
  using `break;` instead of an early `return c;` inside a `while` loop also prevents `gcse` from constant-propagating
  `c = 0` at the post-loop `return c;` (vdev-flexgps `FlexGPS_ReadConfigFile`, 388 to 0).
- **Block-local crossing a call claiming `r8` in `local-alloc` and `reload1.c` `last_spill_reg` parity across `switch`
  cases**: a block-local variable kept across a call (e.g. `int baud = *(int *)data;` reused after a call) is allocated
  to `r8` by `local-alloc`, adding a hard-reg `r8` conflict to outer live variables (`msg`) so a shorter-lived parameter
  dead in that block (`ocb`) takes `r8` instead. Across `switch` cases, `reload1.c` cycles `last_spill_reg`
  round-robin (`r1`/`r2`) in pre-reorder CFG order, so placing an odd-reload case ahead of a parity-resetting case
  flips which reload register holds a spilled variable entering the join block — keeping a post-branch reload from
  being eliminated by `postreload`'s `reload_cse_regs_1`. Reconstructing the pre-reorder `switch` case order
  left-to-right by per-case byte match aligns both `reload` parity and `regrename` ticks (vdev-flexgps
  `flexgps_io_devctl`, 235 to 0).
- **Large duplicated post-`if`/`else` block with identical registers is `bb-reorder` duplication, plus `move2add`
  triggering on offset constants**: when two arms after a branch share ~80 bytes of identical code and registers, write
  one shared block after `if (...) x = 1; else x = 2;` (which fits `bb-reorder`'s `copy_bb_p` `8 * uncond_jump_length`).
  Ordering an earlier-offset field store (`+0x13c + 60`) ahead of a large-immediate store (`115200`) on a higher-offset
  base (`+0x17c`) prevents the immediate from clobbering `r1` between the `0x17c` and `0x13c` offset loads, letting
  `postreload`'s `move2add` fold `0x13c` into `add #-64, r6` (vdev-flexgps `initFlexGPS`, 537 to 0).
- **Pre-reorder `if`/`else` nesting depth from `regrename` LRU swaps (GCC 3.4.4)**: when two cold blocks or a cold error
  block and a post-branch tail use each other's exact `regrename` register sets, swap their pre-reorder CFG order by
  adjusting `if (p != NULL) { ... } else { err(); return -1; } tail;` nesting (`tail` after the `else` visits `else`
  before `tail` in `30.rnreg`). Wrapping a local guard (`if (cb != NULL) { ... } else { err(); return -1; }`) around
  only its dependent statements rather than the rest of the function puts its error block immediately after those
  statements in `30.rnreg` (vdev-flexgps `FlexGPS_Reset`, 653 to 0).
- **Disabling `PRED_CONST_RETURN`, avoiding post-`if` global reloads, and blocking `06.cse` across `else` (GCC 3.4.4)**:
  - Writing `ret = 3; return ret;` instead of `return 3;` avoids `predict.c`'s `PRED_CONST_RETURN` (95% not taken), so
    `PRED_CALL` (70% vs 30%) controls which arm `bb-reorder` keeps inline.
  - Assigning `g = expr; if (cond) g = 0;` instead of `if (cond) g = 0; else g = expr;` keeps the value of `g` live in
    a register across the join without reloading `g` from memory.
  - Flipping `if (a > 10 || b > 100) { use_globals(); } else { err(); }` to `if (a <= 10 && b <= 100) { err(); } else {
    use_globals(); }` places the call-clobbering `err()` block ahead of the `else` label in `06.cse`, forcing reloads
    of globals in `else` and dropping the `exts.w` that GCSE's `HImode` CSE otherwise introduces (vdev-flexgps
    `FlexGPS_Telegramm_observe`, 660 to 0).
- **Redundant `if (ret == 0)` feeding `06.cse` across a join, and one-block `bb-reorder` tail duplication (GCC 3.4.4)**:
  - When a block after a join uses a spilled `ret` (e.g. `mov.w @(r0,r15), r3`) where the source writes `0`, even though
    `ret = 0` was assigned before a loop/`if`/`else` whose join `CODE_LABEL` stops `cse_end_of_basic_block`, wrap the
    post-join body in `if (ret == 0) { ... }`. `06.cse`'s `record_jump_equiv` records `ret == 0` inside the body (turning
    `0` into `(subreg:HI (reg/v:SI ret) 0)`), and `08.gcse` (`cprop`/`bypass`) then folds the always-true `if (ret == 0)`
    away completely.
  - When `connect_traces` duplicates a tiny 1-block tail (`*out = ...`, <= `uncond_jump_length`) in one arm (`bb 16`)
    but jumps to it from another (`bb 18`), look at what immediately precedes the jump in `bb 18`: if `bb 18` and `bb 20`
    share a separate 1-block call (`strncpy`) with the same callee register (`r14`) right before `*out = ...`, hoist that
    call out of `if`/`else` (`if (cond) { f(); a = ...; } else { a = ...; } strncpy(...);`). `connect_traces` duplicates
    only 1 block (`strncpy`) onto `bb 18` and `break`s before `*out = ...`, leaving `bb 18` jumping to `*out = ...` while
    `bb 16` still duplicates `*out = ...` (vdev-flexgps `FlexGPS_GPS_VersionenAbfragen`, 131 to 0).
- **Virtual call on an embedded member through a pointer local**: `member.f(x)` on a polymorphic member object is
  devirtualized (its dynamic type is known); `T *p = &member; p->f(CHBString(s))` keeps the vtable call and loads the
  vptr before the argument temporary is built, as the original does (MMI3GApplication `COnOffPresCtrl`
  `requestStoreProfilePersistency`).
- **Base-pointer conversion with a null check** (`tst rS,rS; bf.s; add #K,rN; mov #0,rN` before each call): GCC 3.4
  skips the check when converting `this`, so the original converts a parameter: a free function taking `T *self`.
  To get the conversion ahead of the other argument loads, convert into a fresh local before each call (`Base *l =
  self; reg(self->notifier, id, l);`, or an inline helper doing that); reusing one local adds a `mov` copy
  (MMI3GApplication `requestSetHMIReady`, `requestFinalSystemShutdown`).
- **Copy constructor before the callee's `this + K`**: when the original calls the copy ctor of an argument object
  and only then forms the callee object's address into r4, write a named copy passed by `const &` (`T d(src->data);
  obj.f(id, d);`); a by-value parameter builds `this + K` first and keeps it in a callee-saved register
  (MMI3GApplication `COnOffPresCtrl::responseRead`).
- **A flag stored in a branch's delay slot** (`cmp/eq #2; movt r1; bf.s skip; mov.l r1,@(20,r7)`): store the compare
  into the member and test the member, `v.date = st == 2; if (v.date)`; an `int ok` local stored and then tested adds
  `tst; bt.s` (and here also moved the enclosing `switch` tests) (MMI3GApplication `COnOffPresCtrl` kombi clock).
- **`mov.b; extu.w; shll8` for a byte's high half**: a plain `char` widened through `unsigned short`,
  `((unsigned short)data[1] << 8) + (unsigned char)data[2]` with `operator[]` returning `char &`; an `unsigned char &`
  gives `extu.b`.
- **A `switch` default that reloads the switched field**: when the default's trace reloads `e->id` (in a delay slot)
  where ours reuses the switch register, read it there through an inline `const unsigned &id() const` accessor.
- **Named locals before varargs `trace.info`/`trace.debug` calls**: computing call arguments into named locals before
  a varargs trace (`int a = f(p + 0x1d0); ... trace.debug(fmt, a, b, c, d, e);`) evaluates them left-to-right ahead of
  `add #-N,r15` and occupies the remaining callee-saved registers across the block, which can force GCC's global
  allocator to spill a longer-lived pointer (`cfg`) and split a hoisted callee-address live range (`propValue`) instead
  of keeping the callee address in one callee-saved register for the whole function (MMI3GApplication
  `CCarParkingSystemCDEFHandler::processStatusEinParkHilfeConfig` `0886d7b8`).
- **`const T &` vs `const T *` message parameter on a single-case `switch` with a sub-object reference**: when
  `const Body &b = msg->body; switch (msg->body.id)` mutates `msg` in place (`add #26,r8`) after copying `mov r8,r2`
  into the branch delay slot, passing `const Msg &msg` keeps `msg` live across the `id` load (`mov r8,r1; add #26,r1;
  mov.w @r1,r1; mov r8,r2; extu.w r1,r6; ... bf.s; add #20,r2`) (MMI3GApplication `0886c62c`).
- **`const int &` callees in C++ `||` chains (`extu.b` vs short-circuit)**: in GCC 3.4 C++, calling a `const int &`
  callee with a literal inside `a(1) || b(1)` wraps the temporary in a `TARGET_EXPR`/cleanup, so GCC materializes a
  `bool` register (`mov #0,rN; ... mov #1,rN; extu.b`) instead of short-circuiting. Writing `goto` ladders avoids
  `extu.b` but triggers `PRED_GOTO` (30%) on the first branch and flips delay-slot fills (`mov r9,r4` instead of
  `mov #2,r1`). Wrapping the `const int &` callee in an `inline int f(int v) { return f_(v); }` keeps a distinct stack
  slot per call while letting `||` emit pure short-circuit branches with normal `PRED_CALL` probabilities. Likewise,
  `__attribute__((pure))` on a same-TU predicate suppresses `PRED_CALL` on its block, which can decide whether
  `gen_far_branch` fills `bt.s` from its target or leaves `bt` unfilled (`MMI3GApplication` `sendCancelPopup`).
- **Breaking `cse_skip_blocks` across a 2-arm `||` diamond with an `inline int` helper**: in `(a(2) || b()) && !c()`,
  `06.cse`'s `cse_skip_blocks` carries `#2` from `a(2)` through the 2-predecessor join into a later `d(2)` (putting
  `#2` in a callee-saved register instead of two local `mov #2,r1`). Factoring `a(2) || b()` into an `inline int`
  helper puts a return-value join ahead of `c()` during `06.cse` that stops `cse_skip_blocks` from propagating `#2`,
  while later passes collapse the join cleanly (`MMI3GApplication` `sendShowPopup`).
- **Out parameters decide stack slots**: a local filled by an inline getter (`const T &home(int &state) const`) stays in
  a register unless its address reaches a real call. A dead store of the state to the stack means a later call takes
  `&state`: look for its address in an argument register, even when the call seems to need one argument less.
- **Strings passed by value**: a caller that copy-constructs a `CHBString` for every call, and a callee that reads a
  stacked string parameter from its home slot, both mean the parameter is `CHBString`, not `const CHBString &`.
- **One counter for several loops**: a counter with the same register in unrelated loops is one variable declared
  outside them, which raises its allocation priority. The order of two expressions hoisted above a branch follows
  their first occurrence, so it shows whether the last loop has its own counter (`collectProfileInfo` `0883d84c`).
- **`continue` against `else if`**: duplicated destructor runs at the end of an arm are a `continue`. Temporaries of an
  `if` condition live to the end of the whole `if`/`else`, so frame slots reused by the next test mean separate `if`
  statements (`CBrowserMedium::readMetaFile` `08820350`).
- **A store in the delay slot of a constructor call** ran before that call: a member initialiser, not a body statement.
- **`movua.l` or byte loads of a PCI structure's fields**: `hw/pci.h` included first loses its own `#pragma pack(1)`
  (the nested `inttypes.h` resets it). Include `<inttypes.h>` before it for the packed layout. combine folds
  `movua.l` on `a[i]` into a plain `mov.l @(r0,rN)`; a volatile cast on the read keeps it (dev-mlb `fpgaAttach`).
- **Register bases and counters reloaded after every register write**: the access is a macro on an integer base,
  `*(volatile unsigned *)(base + off)`, not a struct field, which GCC assumes can't alias them (dev-mlb `hal.c`).
- **A member loaded for a call only after a store through a `void *` member**: the two have the same type. A
  `void *mutex` stays behind `e->data = data;`, a `pthread_mutex_t *mutex` moves ahead (dev-mlb `queueGetWriteDataExt`).
- **`cmp; movt; neg; and` for a wrap**: `next = x + 1; if (next >= n) next = 0; x = next;`; the ternary branches
  (dev-mlb `queueReadDone`).
- **Two copies of a long block that differ only before it** (GCC 3.4): not two calls in the source. `bb-reorder` copies
  a shared block of up to about 96 bytes. Write the block once after the `if` chain; only the differing call goes in the
  arms. The reference counts, and with them the callee-saved registers, then fit (dev-mlb `deviceRun`).
- **A shared `printf` tail split just before its `jsr`**: another tail ends in a call through the same register with
  the same argument and shares only the call. Check that callee's return type: a function pointer returning `int`
  merges with `putchar`, one returning `void` does not (dev-mlb `ioDevctl`).
- **Reload registers one step off through the end of a function** (GCC 3.4): they rotate `r0`, `r1`, `r2` in source
  order. Swap the arms of the last `if` before the first difference, or reorder the `case`s (dev-mlb `ioDevctl`).
- **A second loop's counter in another register**: it has its own variable (dev-mlb `deviceRun`).
- **`.data` order** (GCC 3.4): statics come out as they are first needed, after every non-static object, whatever the
  order in the source.
- **`r9 = &free` loaded after the pointer it frees** (GCC 2.95): `if (p) free(p); free(q);` loads it first. With the
  first statement in a `do { } while (0)` macro it comes after. An init macro moves registers the same way; an
  `inline` function does neither (dev-inic-flasher `ocbFree`, `ocbCalloc`).
- **Zero stores that later stores overwrite are still there** (GCC 2.95): the buffer pointer is `volatile`; `memset`
  then keeps every store (dev-inic-flasher `pulseHandler`).
- **`memset` called for a 4-byte local array** (GCC 2.95): the array has an initialiser, `= { 0 }`; `memset()` in the
  source is inlined (dev-inic-flasher `clearCrc`).
- **`tst; bt; mov #1` against `mov #-1; negc`** (GCC 2.95): `x = v ? 1 : 0` gives `negc`,
  `if (v != 0) x = 1; else x = 0;` into memory gives the branch (dev-inic-flasher `optionsParse`).
- **A loop test left at the top, entered by a jump past `i++`** (GCC 2.95): `if (c != EOF) a[i] = c; else break;` as
  the body; with `if (c == EOF) break;` first the loop is rotated (dev-inic-flasher `readBytes`).
- **A value tested twice in a row (`tst rN,rN; bt L; ...; L: tst rN,rN`)**: a dead store before the second `if`
  (`i = 0;` or `err = 0;`, overwritten later) stops jump threading from joining the tests; flow deletes it afterwards.
  A dead store between two copies likewise keeps a register copy (`mov r8,r11 ... mov r11,r8`) that cse would drop
  (dev-adjmanager `bcRestoreAdjustData`).
- **A register handed out against the global allocation priorities**: the variable is copied from a block-local
  temporary, whose local-alloc register it then prefers: `bios = biosFlash; ...; start = bios;` (dev-adjmanager
  `bcRestoreAdjustData`).
- **Every error path with its own epilogue**: `-fno-crossjumping` in the binary's flags (dev-adjmanager); check it on
  the small functions with several error returns first.
- **`clrt; movt rN` as the zero for some stores, `mov #0` for others**: an inlined helper's `if (p == NULL)` on a known
  address folds to that zero; stores before the check use the plain constant, stores after it the `movt` one
  (dev-adjmanager `main`).
- **Error block inline after `tst rN,rN` instead of moved to the end**: `== 0` on an integer; on a pointer the
  heuristic predicts it not taken and moves the block out of line. It tells an integer argument from a pointer one.
- **Loads scheduled around a call whose 64-bit result is a varargs argument**: store the result in a local first
  (`ms = uptimeMs(); slogf(..., ms);`) (dev-adjmanager `main`).
- **The allocation pointer's initialiser**: `p = NULL` at the declaration before `p = calloc(...)` loses the no-alias
  information of the result and so changes scheduling after it; try the declaration with and without it (dev-ipc).
- **Both bytes zero-extended before a `cmp/eq`** (`mov.b; mov.b; extu.b; extu.b; cmp/eq`) where ours compares the
  sign-extended loads: one side comes from an inline getter returning `unsigned char` by value, not `const unsigned char &`.
- **All arguments loaded before `add #-N,r15`, through one stepped pointer**: the fields are read by inline getters; plain
  member accesses are loaded one by one between the pushes.
- **`base + off` formed before a branch and loaded in its delay slot** (`v = p->validity(); a = p->value(); if (v == 2)
  m = a;`): both values are locals read before the test, validity first; a reference or a late read moves the load down.
- **`&obj.f` kept in a callee-saved register between a call that computes `f` and a later read**: the store goes through an
  inline setter (`obj.setF(call())`).
- **List `operator[]`**: declare only `const T &operator[](int) const` out of line and make the non-const one an inline
  `const_cast` wrapper. A non-const out-of-line `operator[]` changes the argument order (all references first, then the loads)
  and the register allocation of every loop over the list.
- **`add #off,r8; jsr ctor; mov r8,r4` with the object's address kept for later stores**: the constructor is an inline one that
  calls the out-of-line function (`T() { init(); }`); calling the out-of-line constructor directly recomputes the address.
- **`movt; movt; and; tst` before a branch**: both values are locals and the test goes through a flag
  (`int both = a == 2 && b == 1; if (both)`).
- **`T copy(getter())` and `T copy = getter()` differ in GCC 3.4** when `T` has a copy constructor and the getter returns a const
  reference: the stack address of the copy gets another allocation priority (`add #16,r4; add r14,r4` against a saved register).
  Try both, together with one or two levels of inline getters (`m_a->getX()` against `m_a->getX()` calling `m_b.getX()`).
- **`mov #1,rN; tst rN,rN` that is never folded**: a flag set to 1 in an earlier block, tested after a call block and
  spilled, so reload rematerialises the constant. `bool ok = false; if (a) error(); else if (b) ok = true; if (ok) {
  ...; if (!p) ok = false; } else error(); if (ok) ...` gives it; setting `ok = true` right before the test folds it.
- **Call through `r1` instead of `r0`** for a virtual call whose result is unused: the method returns `void`.
- **`int flag = a && b; if (flag)`** where the operands are calls taking temporaries: a plain `if (a && b)` orders the
  temporaries' destructors differently.
- `cmp/pl` on a 0/1 value (`movt rN; tst rN,rM; ...; cmp/pl rN`), or a loop index copied from such a value, is one
  condition written twice: `if (a != 0 && b == 0) return ...; if (b != 0) for (int i = 0; ...)`. `tst rN,rM` without an
  `extu.b` needs the `&&` inside an inline function returning `int`.
- Bit-field stores through a byte address recomputed for every field (`mov r11,r1; bf.s; add #10,r1`) come from
  an inline accessor returning the flag struct by reference (`getFlags().rds = 1`), not from `flags.rds` or a setter.
- **`this + K` of a base or member shared across the whole function where the original computes it again**: cse follows
  a path over `if (x) call();` blocks only while each skipped label has one use. A second test of the same value
  (`if (m_timer) delete m_timer;`, where `delete` tests again) gives the label two uses and ends the path, so later
  uses compute the address afresh (`CAMFMTunerPresCtrl_dtor.cc`: one explicit test among six deletes).
- **A list of plain `new T(this)` without a null test in ours, `tst r0,r0; bt.s` in the original**: `-fcheck-new`.
- **Stack slot of a `char` local whose address is passed**: a `char`/`short` variable (promoted by `PROMOTE_MODE`)
  gets its slot at its declaration, before every `int` whose address is taken; a one-byte struct is not promoted and
  gets its slot late, in order with the ints. A byte placed after ints declared before it is `struct S { unsigned
  char n; } s; s.n = cond ? a : b;` (`CAMFMTunerPresCtrl_additionalInfoHD.cc`).
- **`add #-N,r15` for the outgoing arguments only after all arguments are computed**: the arguments are locals. Calls
  or `?:` written in the argument list make GCC reserve the area first and store through a copy of `r15`.
- **A 64-bit field passed in registers is loaded before the stack arguments in ours, after them in the original**: the
  original reads it through an inline getter returning a reference (`const long long &getMediumId() const`). The
  address is then a plain pointer, so `expand_call` leaves the load until the registers are filled; a field access or
  a getter by value is copied first (`CMMEDSyncAutoplay.cc`).
- **A counter set to 6 before the first `get(0)`, live across all of them, and one register off in ours**: the original
  counts from 0 (`row.get(column++)` for the fixed columns too). cse turns the uses into constants and flow drops the
  dead sets, but the counter keeps the shorter life that wins it a register (`CPMMEBaseDBLCtrl_folderPath.cc`).
- **`mov #0,r1; cmp/ge` on a loop entry whose index is set to 0 separately**: a `found = false` flag set before the
  index. cse compares the older zero and jump threading then removes the flag (`CMMEDSyncAutoplay.cc`).
- **The first member copied from a stack parameter is loaded too early in a constructor, before the last stores**: the
  class parameters are passed by value. A reference parameter's slot is read-only to the scheduler, the invisible
  reference of a by-value class is not, so its load stays after the stores (`CPMMEBaseDBLCtrl_views.cc`).
- **A member re-read at a large offset where ours keeps its address in a callee-saved register**: read it plainly in
  one place and through a `const int &` accessor in the next, so the two address forms do not cse; with
  `-fno-cse-skip-blocks` a constant 0 is also loaded afresh after the join (MMI3GApplication `08893440`).
- **A spill slot loaded above the store of a call's temporary**: the parameter is a reference (or `*const`), whose slot
  is read-only to sched2; a plain pointer parameter keeps the store first. `-fstrict-aliasing` looks the same but
  stops stack temporaries from sharing slots.
- **Two loop or state locals taking each other's registers**: a zero-initialised local declared after a struct with a
  constructor, or one `unsigned i;` shared by all loops, changes which gets the lower register (MMI3GApplication
  `08890248`, `08886498`, `08883e58`).
- **`mov.l @(d,rn)` against `add #d,rn; mov.l @rn`**: a getter by value gives the displacement load, a `const T &`
  getter the split address. A devirtualised call through a secondary base becomes virtual again inside an inline
  helper that takes the base by reference.
- **`x = a.mid(m_len - old)` with the operands moved around**: put the new length in its own local before the member
  store (MMI3GApplication `08885d04`).
- **Reading inlined helpers off a big function (GCC 3.4 C)**: a base pointer copied again per loop iteration, a second
  config pointer that reload materialises late, and stack slots grouped by helper all mean `static inline` helpers taking
  the pointer. Writing the same statements in place never gives those copies. A block that ends in `return -1` is moved
  by loop.c to the last barrier before the label it jumps to, so where an error block's reload register falls in the
  rotation shows which helper's end is nearest (dev-videoctrl `main`: 1407 to 23 halfwords).
- **Reload registers rotate in RTL order**: call addresses in r1, r2, r3, r6 that are all off by a step from some point on
  mean one reload more or less before that point in source order, not at the first address that differs. `-da`'s
  `.greg` dump lists them (`Reloads for insn`); compare the sequence and find the first step that differs.
- **A call address hoisted or not depends on loop size**: loop.c moves constants while threshold * savings * lifetime
  exceeds the loop's insn count. One more local in the loop body can stop one address from being hoisted.
- **An error exit that must stay in its loop**: put the good path first (`if (ok) { ...; break; } error(); return -1;`).
  `if (!ok) { error(); return -1; }` is moved out of the loop, and `error`'s address is then not hoisted.
- **A loop variable reused for a later value** (`i` for the `getopt` result) gives the later value a callee-saved
  register and a copy back to r0 for each compare.
- **Same-file const/pure callees**: 3.4 learns const/pure only from a body compiled earlier in the same file, and the call
  heuristic skips such calls. A block layout that is off everywhere can mean the callees belong in the same source
  file (dev-videoctrl `handleDevctl`: 2100 to 47 halfwords).
- **`return EINVAL` against `ret = EINVAL; return ret`** changes block frequencies near the entry, and with them the whole
  bb-reorder layout.
- **`if (a || b) x; else if (c) x;`** keeps a separate register copy of `x` that one `||` condition loses; an if/else-if
  chain with equal bodies stays as separate compares where `||` folds to a range check.
- **Mirrored string order in `.rodata` with matching code** means the original tested the other polarity first.
- **Case order from reload registers**: spilled variables set in small `switch` cases (`init = 1`) take the next register of
  reload's rotation, so they show the source order, which the block layout does not (bb-reorder places cases by jump
  table label). Get the sequence from `.greg`, write down each case's entry and exit state, and chain the cases so that
  every state fits; that gave videotest `main` at once where searching orders at random had stalled.
- **One error check after the `switch`**: `default` and the bad-value arms only count the error, and `if (errors)` after the
  `switch` exits. Signs: cases that cannot fail skip the test (GCSE knows the counter is zero there), and a loop whose
  entry test jumps past the check.
- **`addressof` slots follow first use**: address-taken scalars and 8-byte structs get their stack slots in the order in
  which their address is first used in the code, not in declaration order. A gap in the frame is a variable whose
  code was removed later.
- **`a | b` in a condition** (`if (forceUpdate | init)`) is one `or` and one test; `||` always gives two.
- **`mov #0,r4` missing ahead of an error call for a null handle, and `@(4,rN)` loads scheduled later than in the
  original**: the `void *param` is passed on itself and the typed pointer is assigned only in the `else`
  (`struct uar *uar; if (param == 0) log(param, ...); else { uar = param; ...`). `struct uar *uar = param;` at the top
  gives the pointer a known base, which drops its alias conflicts with the pushed arguments
  (SSSProcess `uar_syscall_thread.c`).
- **Every error arm one reload register off**: look for one insn that needs an extra reload far away before steering
  the rotation. A field stored through a reloaded pointer before the other stores of its block added r1 and r3 to the
  spill registers and fixed 100 halfwords all over the function (SSSProcess `uar_init.c`).
- **An `int` out-parameter in a frame slot read with `mov.w @rN`** is `*(unsigned short *)&value`; declaring it
  `unsigned short` moves the slots.
- **Folded checks still count**: in an inlined function a null check of a local's address, or of something the caller
  already tested, leaves neither code nor its string, but its jump counts for cse's path limit (10). Constants or
  loads that ours reuses and the original reloads are the sign; gaps in the `__LINE__` arguments of the neighbouring
  error calls show where such a check stood (SSSProcess `recorder_encode.c`).
- **Callbacks with a `void *param`**: `struct x *rec = param;` as the first declaration decides where the first load
  through `rec` and the parameter copies go (SSSProcess `recorder_callbacks.c`).
- **Tail merging or threading that differs after an error arm**: test `if (ret == 0 && ...)` again instead of `else`
  (SSSProcess `recorder_encode.c`).
- **An extra register copy before a `switch` table (`mov r10,r2`)**: the result variable was initialised
  (`int result = 0; ... result = f(); switch (result)`); without the initialiser the copy is coalesced (SSSProcess
  `recorder_start.c`).
- Struct field types steer the scheduler through alias sets: each enum, each pointer type and `int` is its own set.
  When only the order of field loads and stores is off, try the real type (enum, function pointer, `struct X *`
  instead of `void *`) in the shared header before reordering statements.
- `*(const unsigned char *)s` comparisons share one zero-extended load and one `movt` flag across `== 0`, `== '*'` and
  a later `!= '*'`; plain `char` sign-extends again for each constant.
- Two switch cases with the same body written out twice give the `cmp/eq #2`, `cmp/hi`, `cmp/eq #1` tree; sharing one
  body gives the range test.
- **Registers of an inlined "add an entry" helper**: when an index or result copy sits in another register, give the
  helper the `const char *name` parameter its out-of-line twin has and pass 0. The folded `if (name != 0)` leaves no
  code, but its jump changes which copy cse keeps (SSSProcess `GdmDb_ReadCallTable.c`).
- **Loop with the field address computed again at the bottom only** (`mov r9,r8; add #64,r8` before the `bra` to a top
  test): a plain `for` nested in the `if (p->table != 0)` check instead of after an early return (SSSProcess
  `GdmDb_GetEnumValue.c`).
- **Out-parameter zeroes stored from r0 while the first local uses r1**: another local of the same block starts at 0
  in between (`int r = 0;`), and later zeroes reuse its register (SSSProcess `GdmDb_LoadTimeouts.c`).
- Two callee-saved registers swapped everywhere (`ret` in r11, the pointer in r10): the allocator ranks by reference
  count over live length, so change the number of assignments, not the declaration order. Split `if (a == 0 || b == 0)
  ret = 6;` into `if`/`else if` with the same body: cross-jumping merges the copies and only the ranking changes.
- Two error calls that stay separate although they look alike: put `ret = 9;` after the call in one of them and before it
  in the other. The same order in both gets them cross-jumped.
- A zero stored from the register of another variable: cse uses the equal variable whose last use comes latest, so
  declare the locals that are stored first before the long-lived `ret = 0`.
- A pointer reloaded after a store in ours only (`p->h[i].state = 0` then `p->h[i].data`): make the state an `enum`, whose
  alias set differs from the `int` index.
- `r = ""; if (cmp == 0) r = value;` in the original comes from `if (cmp != 0) r = ""; else r = value;`, not from `?:`.
- `a->x = b->y = 0` expands the outer address (`a`) before the inner store: use it when the load of `a` precedes the
  store to `b->y` while the store to `a->x` comes last and no order of two statements gives that.
- `not`/`and #1` of a carry mask (`ret &= -(len != 0)`) comes from `ret = 1; if (len == 0) ret = 0;`, not from
  `ret = len != 0`.
- Zero stores that reuse the register of a pointer just tested against 0, while `ret` is 0 too: `ret = 0` is set in each
  failing branch (`if (a == 0) ret = 0; else if ...`), not once at the top.
- When the order of independent stores ignores the source order, change the field types: the scheduler ranks a store by the
  later loads it may alias, so `void *`, `char *` and `int` fields sort differently.
- A call through r1 instead of r0: the callee is declared `void`; with an `int` result it goes through r0.
- `mov r4,r8` after `mov r5,r9` at entry: the parameter is `void *data`, copied by `struct X *x = data;`.
- A pointer reloaded after a store to an `unsigned short` field: the parameter is a union, which shares its alias set.
- A tail call the original leaves as `jsr`: the function returns `int` but has no `return` on that path.
- `x &= p != 0` as `mov #-1; negc; and`: `valid = p != 0; if (x & valid)` with `valid` a variable of its own; the test
  written inside the `&` gives a branch.
- `1 - (r == -1)` as `subc; add #1` comes from `if (r == -1) return 0; return 1;`, not from `return r != -1`.
- **Large frame offsets go through `r0` in ours, `r1`/`r2` in the original, over the whole function**: one insn's reload needs
  `R0_REGS` and that puts r0 into the spill set of every insn. The `-dg` dump names it (`Using reg 0 for reload`); it is mostly a
  `cmp/eq` with a spilled first operand, fixed by swapping the operands (`f() == i` for `i == f()`).
- **A constant stored once into the last stack slot and never read**: an address-taken scalar whose reference sits in a
  dropped temporary, `struct S { S(const int &v) : m(v) {} const int &m; }` passed to an inline helper. Unused variables,
  volatile ones and plain `const int &` parameters of inline helpers give no slot or an earlier one.
- **The same constant for calls and `const int &` temporaries reloaded each time** where ours keeps it in a callee-saved
  register: one `bool` local passed to all of them (`bool start = true; request(id, start); new T(this, start);`).
- **`mov rIdx,r0; mov.l @(r0,rBase)`** where ours has the base in r0: the pointer is to a struct with an array member
  (`p->m_params->m_values[i]`), not to the element type.
- **Flags of an `&&` with temporaries kept as ints around the destructor**: `if ((a == T(x) && b) != 0)`, or `ok = ok && f(T())`.
- **`cmp/eq` of two materialised conditions, no `extu.b`**: both sides come from inline helpers returning `int`;
  `(a >= 0) != (b != 0)` alone is compared as `bool`.
- **`add #N,r15` right after a varargs call that ends in a return**: the call is in a `do { ... } while (0)` macro; without
  it the pop is dropped.
- **GCC 3.4.4 crashes on a non-virtual thunk whose delta fits `add #imm`** when the overrider is defined in the file: declare the
  base's slot under another name, so that no thunk is emitted.
- **"differs" with an empty diff** is an unbound symbol or an extra data section, not a match.

- Two inlined calls whose stack buffers share one slot in the firmware but get a slot each in ours (frame too large by the
  buffer size): give each call a block with an initialised local, `{ int ret = f(...); }`. A bare call, a cast to
  `void`, plain braces or a separate assignment do not free the slot (vdev-logvolmgr `res_env_process_start`).
- A parameter starting in `r5` with `r4` unused is a 64-bit value after an unused 32-bit parameter.
- A parameter saved to a call-saved register before a store that ours moves into the next branch's delay slot: the field
  written by that store was `volatile` (vdev-logvolmgr `io_comm_dev_close`).
- `add #N,r15` after a call with stack arguments comes before the next statement's loads in the firmware, after them in ours:
  the call sits in a `do { f(...); } while (0)` macro, which flushes the pending pop (multicored `starter_run`).
- `movt; movt; or; tst` is `if (a == NULL || b == NULL) return`; `negc; negc; tst` is `if (a != NULL && b != NULL) {...}`.
- A second copy of the epilogue with `mov #0,r0` behind the main `return n`: the body is nested, `if (p != NULL) {...
  return n; } return 0;`, not guarded by early returns (multicored `multifile_receive`).
- Zero-initialised locals share registers in declaration order: permute the declarations, including the ones initialised
  from a parameter (multicored `cmd_parser`).
- `min` as `sub; mov; sub; cmp/hi; bf` with both values in scratch registers is one `?:` over the full expressions, not an
  assignment followed by an `if`.
- `cmp/hs n,i` is an `int` index against an `unsigned` count; `cmp/hi i,n` an `unsigned` index with `n > i`.
- `jsr @r0` calls a function that returns a value, `jsr @r1` a `void` one.
- **GCC 3.4 crashes in `_ZThn...` (segmentation fault, "In member function `void C::_ZThn116_...'")** when the first
  function of a unit is a virtual that needs a this-adjusting thunk, whatever its body. Put any function without a
  thunk before it; the original unit has one there.
- **`movt rA; cmp; movt rB; or rB,rA; tst rA` before a third compare, `rA` later stored as 0**: `bool f = x == a || x == b;
  if (f || x == c) return ...;`; one `if` with three terms adds an `extu.b` or a fresh zero.
- **The same loop repeated in several `switch` cases with its index in one register throughout** is one variable
  declared at function scope; a declaration per loop lets each pick its own register.
- **`X a = f();` against `X a(f());`** for a class with a copy constructor: GCC 3.4 allocates different callee-saved
  registers for the two. Try the other form when only registers differ around the copy.
- **State kept in a member next to a value (`get(state)`)**: `int x = get(state);` loads the value before the state test,
  often in its delay slot; `const int &x = get(state);` computes the address there and loads at the use.
- **An `if` with three `==` terms, registers apart in the rest of the block**: move two terms into an `inline int` helper
  and leave the third in the `if` (`isOff(s) || s == 10`); all three in the helper keeps the wrong registers.
- **A narrow value passed as `const int &`**: `int value = (unsigned short)get();` before the call extends it at once and
  stores it first. A narrow local moves the store to the end, the getter as argument splits the call sequence.
- **Flag tests**: `inline int` helpers give `movt`/`tst` without the `extu.b` that a `bool` helper adds.
  `(flags & mask) != 0` in an `int` helper gives `tst; negc`, `(flags & mask) > 0` gives `cmp/pl; movt`.
- **Stack slots show object sizes**: a gap between slots means an object is larger than modelled. Address-taken
  8-byte structs of plain scalars get a new slot per use, structs of an odd size share one.
- **A string constructed and destroyed with no use** is a named local; `CHBString(sName);` declares `sName` instead.
- **Constructors with an `__asm__` label**: the label is ignored. Bind `_ZN...C1E...` in `asmtree-syms`; an unresolved
  one shows as a missing function in the check.
- **A fresh `mov #0`/`mov #-1` where a register already holds the value**: cse reuses a known constant, so the original
  value was a variable assigned in two places whose second assignment folds away: `int pending = 0; if (opType) pending =
  opType; setPending(pending);`. This also frees the register that would have carried the constant and can fix a whole
  function's allocation (`RespSetAudioMatrix` `089d7e34`), and it keeps constant arguments in their place among the
  stack arguments (`EvntDeviceListChanged` `089d01f4`).
- **Fresh zero for a stack slot while a callee-saved register is 0**: declare the register variable after the slot's.
- **`subc r2,r2; not r2,r2; mov #1,r6; and r2,r6`** is a flag set to 1 at the top of the function and narrowed in a later
  block, `on &= x != 1`; set in the same block it gives `movt; xor` (`onHandsfree` `089e431c`).
- **Loop conditions without `extu.b`**: `movt; and; tst` and `movt; movt; or; tst` come from `inline int` helpers that return
  `a & b` or `a | b` of two comparisons. `cmp/hs count,i` instead of `cmp/hi i,count` means the count came through an
  inline accessor.
- **Kept or recomputed `&object`**: a named local's address is computed at each use, a temporary's is kept in a register.
  Slot order of address-taken locals follows first address use; an inline accessor with reference parameters fixes it.
- **Shared failure block after a switch**: several arms set `ok` and one `if (!ok)` follows the outer switch.
- **Trace object in its own scope** with `return 0;` after the closing brace changes when stacked arguments are popped
  and where the destructor lands.
- **Sibling call at the end of a constructor** disappears once the base and member classes declare destructors.
- **`mov; add #1; extu.b` at the top of a loop** is `(unsigned char)(i + 1)` in its body. `switch (i)` over the loop
  counter drops the jump table's bounds check.
- **A method reached through a `_ZThn` thunk as the first function of a source crashes GCC 3.4**: put another one first.
- **A `short` or `char` parameter kept in a register across a call and also written back to its slot**: the parameter
  is `const` (`const unsigned short x`) and goes to a setter taking `const T &` (`CSGTVHI01ProxyRequests.cc`).
- **Adjacent byte compares merged into one word compare in ours**: the original compares through accessors returning
  `const unsigned char &` (`CTVHI01Types.cc`).
- **Each compare of an equality chain writes `r0` with `movt` and branches to the end**: `bool equal = true; if (this
  != &other) { equal = a == o.a; if (equal) equal = b == o.b; ... }`. One `&&` chain, or `equal = equal && ...`, gives
  `mov #0/mov #1` instead (`CMmePlaybackTypes.cc`).
- **A switch case ends in `add #N,r15` before its `bra` to the epilogue**: the case returns from an inline helper. A
  `return` in the function itself drops the pending argument pop. A helper too big to inline needs
  `-finline-limit=2000` and direct field access (`CGDTCPClientMessages.cc`).
- **Which of a pointer and a value loaded through it keeps the parameter's register**: the last load through the
  pointer decides. Storing `m_sequence = msg->m_sequence` after reading the other fields keeps `msg` in `r5`
  (`CSGDriveControlClientMessages.cc`).
- **`this + N` computed again although a member constructor just took the same address**: that member is a later field
  of a small struct, so its address starts from another base and the two do not cse (`CSGMmeDVDStubCtor.cc`).
- **A separate temporary for the same `const int &` key in every call**: the variable has another type (`unsigned`), so
  each call converts it (`CGDTCPTimerManager.cc`).
- **Payload copy constructors that default-construct every member first**: the members are assigned one by one in the
  body, not in the initialiser list (`CSGMmePayload.cc`).
- **A 6-byte `memcpy` for a class of 8**: a class with a constructor is copied without its tail padding.
- **A function's own name ahead of its other strings in `.rodata`** (GCC 3.4): `log(__FUNCTION__)`, not a literal. The
  other strings follow the final block layout, so their order shows which block comes first (dev-i2c-hbfpga).
- **Functions in source order although an earlier one calls a later one** (GCC 3.4): `-fno-unit-at-a-time`; unit-at-a-time
  puts callees first. It can differ between the files of one binary (dev-i2c-hbfpga `init.c`, `master_funcs.c`).
- **Error blocks in another order after the main path** (GCC 3.4): `-da`'s `.bp` dump lists the predictions, `.bbro`
  the traces. A call result tested directly gets no pointer heuristic; assign it to a pointer variable first
  (dev-i2c-hbfpga `hb_fpga_i2c_pci_attach`). `if (...) { n++; continue; }` and `if`/`else` get different frequencies.
- **A jump table for a `switch` with few cases** (GCC 3.4): cases that share a body with `default` are not counted, a case
  with its own copy of that body is (dev-i2c-hbfpga `hb_fpga_i2c_irq_thread`).
- **A zero store that uses the loop counter's register**: `i = 0;` stands before the store (dev-i2c-hbfpga
  `hb_fpga_i2c_irq_trigger_write`).
- **Stack slots swapped with everything else identical**: shuffle the declarations of all locals at random; a compile
  takes a moment and several orders match (dev-i2c-hbfpga `devctl_recv`).
- **An error block inline instead of behind the main path** (GCC 3.4): `return CONST;` predicts the block as unlikely;
  `ret = CONST;` with one `return ret;` at the end does not. The two mix within a function (dev-nvram `io_devctl`).
- **A message loop's error block too late**: set `ret` in both branches and test it once, `do { } while (ret == 0)`
  (dev-nvram `main`). Error exits that each repeat `free(p); return -1;` also lay out unlike a shared `goto`.
- **Several calls that differ only in the format string, sharing one `jsr`**: a `format` variable and one call.
- **`x / p * p` compared with `x`** for a 64-bit `x`: the source is `x % p` (dev-nvram `map_nvram`).
- **A global's address loaded ahead of the branch around its use**: it is a pointer argument of an inlined function
  (dev-nvram `check_guard`).
- **64-bit sum in fresh registers**: one 64-bit local, `off = o->offset + 1; o->offset = off;`, not `+=`.
- **A store moved ahead of one through another pointer**: the two structs need different types, for their alias sets.
  Registers accessed through a struct pointer keep the base loaded, `in8`/`out32` on an integer base reload it.
- **No filled delay slot in a whole binary**: `-fno-delayed-branch` (dev-nvram, GCC 3.4).
- **`.data` in source order, `.comm` last, and the strings of an initialiser right at its definition** (GCC 3.4):
  `-fno-unit-at-a-time`, with everything between the first and last string in one object (dev-nvram).
- **Literals behind a `""` of the same function are in `.rodata`**, the ones before it in `.rodata.str1.4`:
  `tools/mergestr.py --empty` (dev-nvram `main`).
- **Whole epilogues and log calls repeated at every return** (GCC 3.4): `-fno-crossjumping`. Test it on a binary where
  many functions are off by merged tails before touching the source (devb-sdc-hbfpga).
- **Two registers swapped around a global read in a macro** (GCC 3.4): declare the global `extern const`. Its load is
  then an equivalence, which lengthens the copy's live range and changes its priority (devb-sdc-hbfpga's log macro).
- **A store kept before a load of a `const` global, with a branch delay slot filled otherwise** (GCC 3.4): the stored
  field is `volatile` (devb-sdc-hbfpga `dx->cur`).
- **One out-of-line block in the wrong place, all else identical** (GCC 3.4): `==` on pointers is predicted false, on
  integers it is not. Keep addresses `uint32_t` from the struct field to the comparison; a cast there is too late
  (devb-sdc-hbfpga `dx_from_CCB`).
- **`r0` against `r1` for an indirect call's address** (GCC 3.4): the function pointer returns `void`; with `int` the
  result register is preferred (devb-sdc-hbfpga `dx_cache_flush`).
- **A constant -1 of a test left in a callee-saved register** (GCC 3.4): the result variable starts as `int r = -1`
  (devb-sdc-hbfpga `dx_from_CCB`).
- **Identical code except that reload registers are rotated** (GCC 3.4): reload takes r0, r1, r2, r7 in turn, in source
  order, not in layout order. Write down the original's sequence: a register out of turn shows that its statement comes
  earlier in the source, as in `if (r != 0 || x > y) { if (r != 0) A; else B; return e; }` (`sdc_await_state`).
- **`extu.b` after `movt; movt; or` of `a == 4 || a == 7`, absent in the original**: compare the whole condition,
  `if ((a == 4 || a == 7) != 0)` (`CPMMEMediaRecorderDMS_deleteQueue.cc`).
- **Order of loads and calls in an argument list**: arguments that are inline calls are evaluated before plain fields. If
  the original evaluates a plain field first and loads it late, read it through an inline accessor returning
  `const T &`, a free function if the class is shared (`CPMMEMediaRecorderDMS_folders.cc`).
- **A stack temporary for a `const long long &` argument that should bind to the member**: the member is
  `unsigned long long`, or the accessor returns by value.
- **The address of a member list kept in a callee-saved register, but used once**: a reference local declared before
  the object that follows it (`CPMMEMediaRecorderDMS_enable.cc`).
- **`x + 0xfc` base kept in one register over two null checks**: write `if (!p) trace(...); if (!p) assert(...);`, not
  the assert nested in the first `if` (MMI3GApplication `08927664`).
- **`mov #-1,r1; mov #-1,r2` stored to two neighbouring words**: one `long long` member set to `-1`. A 16-byte copy that
  alternates `r1` and `r2` is likewise two `long long` members (MMI3GApplication `08905970`, `08928138`).
- **Inlined three-way comparison before a filled or empty branch slot**: `if (a > b) return -1; return b > a;` tested with
  `> 0` leaves the slot empty; `1`/`-1` results tested with `< 0` fill it (MMI3GApplication `088f40d0`).
- **One argument byte loaded once for two calls, or ahead of `this`**: a block-local `char id = data[0];` in front of
  the calls; without it cse keeps the function addresses in registers instead.
- **`tst r9,r9; bt.s; mov #0,r5; mov r9,r5; add #K,r5`** (null first, then the converted base): `T *b = 0; if (this) b =
  this;`. The implicit conversion loads the zero last (MMI3GApplication `0892f914`).
- **GCC 3.4 crashes** when the first function of a file is an override reached through a `_ZThn` thunk: put another
  member of the class first.
- **A compare scheduled after stores that follow it in the source**: a loop note is a scheduling barrier. The statement
  is the first one inside a one-pass `for (;;) { ...; break; }` (dev-ipc `pulseReceive`).
- **Two parameters swapped between their callee-saved registers**: global alloc ranks by `floor_log2(refs) * freq /
  live length`. A branch written out twice in the source gives one of them the extra refs, and the copies are merged
  again later (dev-ipc `ioRead`).
- **A guarded call laid out as likely in ours, unlikely in the firmware**: GCC marks a function pure once it has
  compiled it, and a later call in the same file loses the "guarded call is unlikely" prediction. The callee is defined
  earlier in the same source, so the two sources are one (dev-ipc `clientDestroy` after `commIsOn`).
- **A stored field forwarded in a register where the firmware reloads it at a join**: the paths reach the join through
  a loop latch. `int found;` is set in every arm (`found = 1` on a hit, `found = 0` to step on) and the loop is `do {
  } while (!found);`. gcse cannot forward across the latch and jump bypass threads the flag away afterwards
  (dev-adjmanager `bcGetAdjustInfo`).
- **One error return shared by several loop paths, each of the others its own copy**: the paths set the flag to a third
  value (`found = 2`) and `if (found == 2) return ERR;` follows the loop. A `return` in each path gives every path its
  own block, and bbro copies a block of `status |= X; return ERR;` whole where the firmware copies only the store.
- **A load moved above a store by sched2 only in the firmware**: `unsigned long` and `unsigned` fields have different
  alias sets. Try the other type for the struct fields and globals involved.
- **A zero register that stays live to the end of a devctl handler**: the variable that took the default handler's
  result is reused (`status = iofunc_devctl_default(...); ...; status = EOK;`). A second variable has too few refs to
  get a register and its zero is loaded again at the use.
- **A parked draft may simply be wrong**: check its semantics against the firmware (a missing `break`) before looking
  for codegen causes (dev-ipc `ioDevctl`).
- `x = x && f()` on an `int` keeps the unthreaded `mov #0 ... mov #1; tst` form; two separate `if (..) break;` at a loop's end keep two tests.
- `if (a || b)` with two plain values is merged into one `or`; an inline getter for the first (`if (isPending() || b)`) keeps two tests.
- A stack parameter loaded only where it is stored, not at entry, is `const` in the definition (`const char fill`); the mangled name is the same.
- Testing a byte as `(unsigned char)c == 0` and later `c >= 0` keeps one sign-extending load; `!c` adds an `exts.b`.
- **A far member stored through `@(r0,rB)` with the index stepped (`mov.w K,r0; mov.l r1,@(r0,r8); add #4,r0`)** where ours
  forms `rB + K - 44` and uses displacements: the members are set through an inline member function of their own type
  (`self->m_state.init()`), so the address is a pointer parameter and not a field of `self` (MMI3GApplication iPod control
  constructor 0x878a494).
- **Two sums over a common part in swapped registers** (`add r2,r1` against ours `add r1,r2`, every later use swapped): the
  original wrote both full expressions, `end = offset + index + count; start = offset + index - count;`, and cse found the
  common part; a running variable (`start = offset + index; end = start + count; start -= count;`) ties the user variable to
  the first load (`CPIPodFolderList::requestList`).
- **`mov r14,r4; add #K,r4` for a local's address in an early-return cleanup where ours has `mov #K,r4; add r14,r4`**: the
  second form is the address pseudo of the function entry, which classic GCSE (`-Os`) substitutes wherever only that one
  computation reaches. The firmware's block was reached, before jump bypassing, through a join behind other uses of the
  address: a `bool found` flag set next to `path = a;`/`path = b;` and tested by `if (!found) { error; return; }`, not an
  `if/else if/else` chain (`CPIPodDetailInfoCtrl::requestTrackInfo`).
- **`tst r0,r0; bt.s L; cmp/eq #2,r0; bf M` for two accepted values** where `a == 0 || a == 2` gives `movt`/`or`: a `switch`
  with two case labels and a `default` (`CPIPodFolderList::requestChangeFolder`).
- **A virtual call whose vptr load comes before the stores of a 64-bit argument temporary** where ours stores first and
  loads the vptr after: the temporary is an rvalue made in the argument itself, `find((unsigned long long)request.m_id)`.
  An inline accessor returning by value or a local fills its slot before the call is expanded
  (`CPMMEMediaRecorderPresCtrl::updateMediaFlags`).
- **A loop test `cmp/gt rI,rN; bt` with `cmp/pl rN` at entry** where `i < count` gives `cmp/ge rN,rI; bf` and no folded
  entry test: the condition is written `count > i`.
- **Member strings initialised inline instead of through the member's constructor call**: the member's class has no
  declared constructor in our header; give it the declared one and bind it by address.
- **Which register an `int` zero gets among zero stores**: 64-bit zero stores written before the `int` ones take the
  first registers; reorder the statements, not the types.
- **Large constructor whose body recomputes `this + N` for its bases while ours reuses the initialiser list's pointers**:
  cse was cut inside the initialiser list. An inline helper that converts a derived pointer other than `this` to a base
  (`static inline L *listenerOf(D *d) { return d; }`) has a null check whose label ends the cse path; an accessor on `this`
  has none (`swdl/CSWDLDevCtrl_lifecycle.cc`).
- **A constant reloaded for every call in a function without branches, ours keeps it in a saved register**: gcse, which copies
  the constant back into its uses, skips functions of one basic block. The original had a branch that if-conversion removed:
  `int x; if (a == 0) x = 1; else x = 0;` for `movt`; `x = a == 0` and `?:` leave one block (`0860a7d4`).
- **Destructor of a class with many bases**: use real multiple inheritance, one base per vptr group, with the number of virtuals per
  base taken from the vtable distances ((next - this) / 4 - 2) and the thunks bound through `_ZThnN_` symbols read from the
  vtable's first two slots. Base method calls written `Base::f()` compile as the former member calls did.
- A `switch` over an `enum` type gets another case tree than one over `int`, whose costs come from the ASCII table.
- A class with a `const` member never has its stack slot reused in GCC 3.4, nor does an addressable scalar. A temporary of an
  `if` condition keeps its slot through the block, one of a separate `int x = ...;` statement does not.
- `if ((a && b) != 0)` keeps the short-circuit result an `int` (no `extu.b`).
- `T name(arg()); f(name);` in its own block evaluates the object pointer of `f` after the argument, `f(arg())` before it.
- GCC 3.4 stops with an internal error on the thunk of a virtual method that is the first function of the file: put a
  non-virtual one before it.
- By-value parameters declared `const` (`int f(const int a, const bool b)`, as templates over `const T` give) are
  unchanging memory: a stack-passed one is loaded earlier than its neighbours, and a `const bool`/`const short` handed to an
  inline `put(T &dst, const T &value)` gives the home-slot spill plus the `extu.b`/register copy. Two register arguments
  that get the lowest call-saved pair ahead of an earlier argument are one 8-byte struct by value.
- Two member reads that share one computed base come from one inline getter that returns the object by reference and the
  other value through an out parameter. A constant base plus a rest at offsets of 128 and up is GCC's own split of a
  large offset and does not imply a nested struct.
- A 16-bit length stored high byte first, in order: written through a byte pointer (`unsigned char *b = &m_lengthHigh;
  b[0] = n >> 8; b[1] = n;`). Two field stores get reordered.
- Byte against constant as `mov.w #201; cmp/eq` instead of `cmp/eq #-55`: the constant is in an `int` local. Two bytes
  compared with both `extu.b`: the getter returns `int`.
- A list element read into a local before the call that takes it (`unsigned char c = list[i]; m_p->f(c, ...)`) frees a
  register over the whole loop; one `int i` declared outside several loops fixes a permutation of call-saved registers.
- `done = a(); if (done) done = b(); if (!done)` threads its jumps completely; `if (!(a() && b()))` with temporaries
  keeps a flag and an `extu.b`.
- Several failure exits sharing one tail in front of a success exit: `do { ...; if (ok) break; tail } while (0)`.
- A constant argument held in a call-saved register across an earlier call: its variable is assigned again later, mostly
  from the call itself (`int status = 0; status = f(..., status);`). A variable set once is moved down to its use.
- The last use of a parameter copies it to a scratch register where ours works on it in place: the parameter is `const`.
- **A counter in a callee-saved register though no call crosses it** is a variable shared with another loop that does have
  calls; giving it its own name also shifts every register allocated after it (multicored `options`, the name index is `i`).
- **Loop test copied to the end of the body** (`bf.s exit` at the top, the same test with `bt.s body` below, the other exit
  out of line): the counted exit must make a loop with a known iteration count, `for (;; p++) { if (end) {...; break;}
  a[i] = *p; i++; if (i == 5) {...; break;} }`. With `p++` in the body or `a[i++]` the layout or the index code changes.
- **Case order from two traces**: the spill slots of values built in every case (`&conns[n - 1]` across a call) follow the
  case order, and the reload registers give each case's position. Score single-case moves on the registers of a few
  fixed loads, not on the halfword count, which moves with the literal pools (multicored `options`, 24 cases).
- **Zeroed locals whose zero is loaded after scalar stores**: explicit `memset` calls after the assignments, not `= { 0 }`
  initialisers. The order of the calls and of the pointer stores between them picks `r3`, `r6` and `r7`.
- `mov #0,rN` in the delay slot of the branch over an `if` before a loop: `i = 0;` stands before that `if`.
- `mov.l @(r0,r15),r0; add #1,r0` on a spilled local is `x = ++port`, not `x = port + 1`.
- `memcpy(&a, &b, sizeof(fd_set))` and `a = b` pair the copy's loads and stores differently; try both (multicored
  `sloop_run`).
- A buffer address that wrongly gets a callee-saved register: use one success body, `if (ok) {...} unlock; return ret;`,
  instead of an early return (vdev-logvolmgr `res_if_show_package`).
- Two registers swapped where the rarer variable must win: give a tested pointer a dead `p = 0;` after its `free(p)`. The
  store is deleted, but its reference still counts (SSSProcess `SSDSR_GetConfigMMAPDirectory.c`).
- A parameter copied late, after `ret = 0` or after the null check: `int ret = 0; struct X *x = handle;` gives the first,
  `if (handle == 0) return 0; x = handle;` the second (SSSProcess `SttsJob_SetOutput.c`).
- `movt; movt; or` in ours where the original branches twice: split the `||` into `if`/`else if` with the same body. The
  other way round, the original's `movt; movt; or` needs the plain `||`.
- `ret = -2` preset in r0 while the call result sits in r8: two variables, `err = f(); ...; ret = err;` as the last
  statement of the block (SSSProcess `ShiftStream_Process.c`).
- An error code tested as `== 0` far jump, then `== 9`, with the success block sharing `ret = 0` with the `9` arm and the
  error call last: a `switch` with `case 0`, `case 9` and `default` in that order, not an `if` chain.
- Two stack locals zeroed in the wrong order: swap their declarations before trying anything else.
- One call per error message, all with the same arguments otherwise, are cross-jumped into one call: write a call per
  branch, not a `msg` variable.
- `movt; add #-1` is `*p ? -1 : 0`.
- `char name[] = "TEXT"` as a local is a `memcpy` from a constant in `.rodata`; it needs that address in the layout.
- `a->p[i] = f();` where the address of `a->p[i]` is loaded before the call: GCC evaluates the call first only when its type
  equals the target's. Declare `f` as returning `void *` (SSSProcess `RecogFile_OpenRead.c`).
- A call result tested in its own register after the store (`tst r0,r0` with `mov.l r0,@(24,r8)` in the delay slot):
  `if ((a->p = f()) == 0)`. A test of `a->p` in the next statement reloads the field.
- **`mov #1,r1; xor r1,rX; tst rX,rX` on a `bool` call result, across a temporary's destructor** (GCC 3.4 C++): `int failed =
  file.open(Name(x)) ^ 1; if (failed)`, one such variable per check. `!call()`, `!= 1` and `== false` give `extu.b` or test
  `r0` directly.
- **`if (a(Temp()) && b)` tested without `extu.b` while the temporary dies before the branch**: `int found; if ((found = (a(Temp())
  && b)))`. When later temporaries do not reuse its stack slot, their code is in the `else` of that `if`: slots of a
  condition's temporaries stay taken until the whole `if` ends.
- **A stack pop (`add #4,r15`) kept after the last varargs call where ours drops it at the function end**: that call sits in an
  inner block (`int r; { ...; trace(...); } return r;`).
- **Spilled loop counters sharing one slot over several loops**: one function-level `int i` for all of them.
- **The same pop kept in front of destructors and `return`**: the trace is a macro, `do { trace.error(...); } while (0)`.
- **Two failure messages sharing one cleanup and `return`, while each test branches straight to its message**: the first
  result is kept, `bool exists = f(); if (!exists || g() < n) { if (!exists) a(); else b(); return 0; }`.
- **A payload address computed ahead of a call that already gets `event + 28`**: an inline setter on the payload member.
- **`mov.l @(28,r8),r2` between the copies of plain members in an assignment**: one of them is a `long long`.
- **`mov.l @(r0,r14),r0` reloading a dividend after the division helper**: the division is unsigned (`__udivsi3_i4`
  clobbers `r4`, `__sdivsi3_i4` does not).
- **`a && b && c` where ours computes two of the tests without a branch (`negc; movt; tst`)**: bracket a pair, `a && (b && c)`.
- **A member store or its address `add` one slot off between other stores**: a one-field wrapper class with inline methods was
  used; a plain member assigned in the initialiser list or directly gives the original order.
- **Local addresses and callees recomputed after a loop or join where ours keeps them in a register**: try the function in its
  own file with `-fno-gcse`.
- **A large unused gap in the frame**: a temporary in a branch that is dead because its condition is a local set to 0
  (`int isReported = 0; if (isReported) Creator(kind).event()->send();`). A literal `if (0)` allocates nothing.
- **`CHBList<int>` calls bound to a twin copy of `operator[]`**: the element is an enum, which gets its own instance.
- **A stack object in its own slot where ours reuses a dead temporary's**: its class has a `const` (or `volatile`) field. GCC
  3.4 never shares a slot between two different types when one has such a field, so give the class a `const int` member.
- **A temporary at frame offset 0, over smaller dead temporaries, where ours puts it behind them**: an earlier temporary of the
  same type sat in a dead branch (`isReported` above); the freed slots are then merged into one before the next use.
- **`cmp/eq; movt; cmp/eq; movt; or; tst` without `extu.b` for pairs in an `||` chain**: each pair is an inline helper returning
  `int` (`isEither(error, 0x8d, 0x88) || isEither(error, 0x9b, 0x9c)`).
- **`add #-4,r15` for a stacked argument only after the call that gets the object**: the object is a local
  (`T *t = instance(); t->f(...)`), not a chained call.
- **A condition tested without `extu.b`, or an `xor #1` flag kept that ours folds**: write `(a && b) != 0`, or move part of the
  condition into an inline helper returning `int` (`inverted(int v) { return v ^ 1; }`).
- **`jsr @r0` where ours has `jsr @r1`, or the reverse**: the callee's return type (`void` or a value) decides.
- **`dt` loops**: `for (int i = 56; i != 0; i--)`; a reversed loop with `add #0` is `for (unsigned i = 0; i < (unsigned)n; i++)`.
- **Missing `add #4,r15` after a call with stacked arguments**: `-fno-defer-pop`, in a file of its own.
- **Addresses recomputed after a null-checked `new` in a straight function**: the `new` sits in the live arm of a dead
  `if` (`int isReported = 0; if (isReported) ...; else p = new T;`), which ends the common-subexpression scope.
- **A callee whose class is unknown takes `this + n` and has its own vtable store in the constructor**: it is a base class. The
  gaps between the vtables give the number of virtual functions of each base.

## Conditions kept in a register across a temporary's destructor (GCC 3.4 `-Os`)

- `mov #1,r1; mov r0,r8; <dtor>; xor r1,r8; tst r8,r8` without `extu.b`: `int missing = f(T(s)) ^ 1; if (missing)`. `!f(..)`
  gives `xor #1,r0; extu.b`.
- `or r2,r1; tst r1,r1` without `extu.b` between: the `a == x || b == y` result is a `bool` local, tested in the next statement.
- A failure flag set around an assertion inside the same full expression (the temporary dies after the assertion):
  `bool failed = !f(T(s)) ? (assertFailed(..), true) : false; if (failed)`.
- Parameter spills before the first call in declaration order, and `*a = 0; *b = 0` with one zero register: the parameters
  are references, not pointers.
- A small struct passed by value goes through one stack temporary before the push when it comes from an inline accessor
  returning a reference (`f(c.version())`, `const V &version() const`). A plain member is pushed directly; an accessor
  returning by value makes two temporaries.
- `cmp/eq #1,r0` on a `bool` result with the failure block first: `switch (f()) { default: ..; break; case true: ..; }`.
- A chain of calls whose result nobody uses but that still keeps cleanup flags and tests: an empty error branch,
  `if (!a() || !b()) { }`. `a() && b();` drops the flags.
- `mov r0,r12; mov #1,r1; xor r1,r12` (not `xor #1,r0`): the variable is written twice, `int x = f(); x ^= 1;`.
- `movt; movt; or; tst` without `extu.b`, followed by a separate compare for a third value, and the else branch storing a 0
  out of the tested register: `if (isEither(x, a, b) || x == c)` with `static inline int isEither`. Passing all three
  values to the helper loses the reuse of the known 0 and 1 (MMI3GApplication `CASWDLLogPostConditionReader.cc`).
- An argument slot that stays reserved through the `if` body: the condition goes through an inline int helper,
  `if (isTrue(a == b && c))`.
- A validity word loaded before the address of its value: a local for the word first, then the reference to the value, then
  `valid = isValid(valid, word)`.
- `mov.l @(0,rN)` instead of `@rN`: the field is reached through the outer object (`file.m_copy.m_x`), not through a
  local reference to the inner one.
- Fields loaded into registers ahead of a call in the same argument list, or a store scheduled later than a plain field
  store: inline accessors returning a reference, or an inline setter.
- An inlined comparison helper `isSame(a, b) { return b == a; }` evaluates its second argument first; that swap fixes
  the order of two calls inside a condition.
- `return i != -1 ? &at(i) : 0;` puts the null path out of line; `result = 0; if (i != -1)` keeps it inline.
- A final call that is not a sibcall although its `bool` result is unused: `bool ok = f(); if (!ok) return;`.
- The same `client`-like local in one register across all cases of a switch: one declaration outside the switch.
- Declaring `sscanf` under its own name loses the asm label (builtin); give the declaration another name.
- **`bf L; mov rA,rB` (annulled slot from the fall-through) where ours has `bf.s L` with the first insn of `L`**: the
  branch prediction differs, not the schedule: reorg fills from the side it expects to run. `__builtin_expect(!x, 1)` on
  the condition checks this in one try and matches (MMI3GApplication `CHBJobDU::handleMessage`).
- **A by-value byte or short parameter both stored in its frame slot and kept in a callee-saved register** (`mov.w r7,@(2,r14)`
  and `mov r7,r9`, or a stack byte loaded with `extu.b` and written back to its own slot), used from the register after a call:
  the definition declares it `const` (`const unsigned short length`) and hands it to an inline setter that takes a reference.
  Without `const` it is reloaded from the slot (MMI3GApplication `bt/CSGBluetoothRequests.cc`).
- **`a == 1 || a == 2` ahead of more `&&`/`||` terms**: `or r2,r1; extu.b r1,r1; tst r1,r1` where the firmware has no
  `extu.b` is `(a == 1 || a == 2) != 0 && ...`. `movt`/`or` operands follow the source order of the two compares.
- **Constant arguments passed as `const int &`** are plain literals in the source, also where the firmware stores a register that
  held the tested field (`if (m_x == 2 && ...) f(19, 2)`, `if (m_y == 0 && ...) f(4, 0)`): cse finds the known value itself.
  Writing the field there instead changes the register allocation of the whole function (`car/CPOnOffFSM_*.cc`).

Two loops in one function that index with the same counter: declare `int i;` once instead of `for (int i ...)` twice. When
the first loop is reversed into a count-down, the shared pseudo keeps the call-argument preference of the second loop, so
the start value lands in r5 and the incoming parameter is compared from its saved register.

Neighbouring byte members read through `add this,rN; mov.b @rN` around a store to the next byte: the members that are
loaded early are an array (`unsigned char m_size[2]`), the stored one is a separate member.

Static initialiser over many objects (`static_initialization_and_destruction`): write the whole condition for every object,
`if (int now = priority == 0xffff && initialize == 1) init(&x, ...);`. The `cmp/eq; movt; and` recompute that shows up every
ten or so objects is CSE's path limit and comes out by itself; no shared `run` variable has to be placed by hand
(`most/telephoneRanges_staticInit.cc`, 156 calls).

A `switch (msg->id)` whose default arm reloads the member for a trace argument: the accessor returns a reference,
`const unsigned &updateId() const`. A plain member or by-value accessor is reused from the switch register.

A stack-passed `int` parameter that is copied into the frame at entry (`mov.l @(r0,r14),r3; mov.l r3,@(52,r14)`) like a
reference is declared `const int` in the definition; a plain `int` is read from its incoming slot every time. Two tests
that stay separate branches (`if (a == 3) store = b; if (store)`, nested `if`s) are not one `||`/`&&`, which GCC merges
into `negc`/`or` when both sides are plain locals.

A swap of the two reload registers in a long trace argument list: take the value that is loaded first into a local
(`int size = data.size();`) before the call.

A result variable that gets a lower register than the parameters: declare it after the lookup call that decides it
(`int temporary = 0;` behind `client = findClient(...)`), the constant still moves up into the prologue. `mov #1,r1;
mov r0,r10; xor r1,r10` is `finished = f(); finished ^= 1;`, not `!f()`.

Wrong reload registers around a two-byte reference argument: it may be a plain `const unsigned short &`, not a class
with an accessor; the caller shows it (it stores one short per argument into its own slot). `const T name = member`
(also for value parameters) gives other registers than the non-const local.

`tst rN,rM` of two `negc` results at the start of a block is `int valid = a && b; if (valid)`; `if (a && b)` adds an
`extu.b` or branches twice. A small copy of two words that is also compared high word first is a `long long` (a union
with the struct when the parts are read alone). A `for` that only advances when an element is kept, with the element
passed to `remove(const T &)` from its own slot, is a by-value `erase(T value)` wrapper.

`add #n,r15` directly after a call, before stores that could go first, is a trace macro (`do { trace.error(...); }
while (0)`): the loop end flushes the pending stack adjustment. `strncmp`, `strlen` and other builtins ignore an
`__asm__` label on the declaration; bind them in `asmtree-syms`. `size > length ? length : size` as an `int size` with an
`if` and the name pointer taken first avoids the `@r0+` load. An `&&` loop condition stays two branches when one side
is an inline accessor call.

`a || b` on two int results that stays two branches (`tst; bf; tst; bt; mov #1`) is an inline accessor on each
(`isRead(a) || isRead(b)`). A loop index expression `m_items[to++] = m_items[from]` puts the element array, not the
index, in `r0`. A `node = node->next` that keeps the loaded value in a second register is an inline `advance(node)`.
Binding `CHBList<T>` against `CHBList<T *>`: `mov r0,rN` right after `operator[]` means the element itself, by reference.
- **Every call followed by `bra` to one shared epilogue** where ours ends in `jmp`: the file was built with
  `-fno-optimize-sibling-calls`; try that flag before restructuring the exits (HB `*ClientBase::handleEvent`).
- **State word loaded before the test of the previous flag** (`tst rF; mov.l @(n,rP),r0; bt.s; cmp/eq #2,r0`): read the state
  into a local, then nested `if (flag) { if (state == 2) next = 1; }`. `flag && state == 2` on two locals gives `movt`/`and`.
- **Body pointer computed in the delay slot of a `switch` jump**: each `case` has its own `const Body &body = message.m_body;`
  in braces and code hoisting moves it there; one reference ahead of the `switch` is computed before the range check.
  Fields read through `const int &x() const` accessors keep `r0`-indexed loads (`mov.w; mov.l @(r0,rB)`), plain members split the offset.
- `T x = T(args)` evaluates the destination address first, `T x(args)` after the arguments. Moving `int result = 0;` below
  the trace call changes its allocation priority.
- A virtual call on an object known by value or reference is devirtualised to `_ZTV+n`: pass it to an inline helper taking the base
  reference. A null check on `this` converted to a second base survives in an inline helper with a base-pointer local.
- Loop error exits placed ahead of the loop: `valid = 0; break;` in the body and `if (!valid) return 0;` after it.
- `if (flag) size++` with a named `int` flag gives `subc`; locals declared at the top and assigned later fix the spill slot order.
- **`cmp/pl` on a comparison result kept in a register** (`int same = equal(a, b); if (same > 0)`): the inner comparison returns
  `bool` and an outer inline returns it as `int`; an `int` helper alone is jump-threaded away.
- **`mov rBase,r0; mov.l rV,@(r0,rOff)`** instead of the offset in `r0`: the member is written through a pointer local set after the
  preceding call (`Stub *stub = &m_stub; stub->m_x = 0;`), not through `m_stub.` or a setter.
- **Constant stores that no statement order puts in place** (all permutations tried): one or two of them go through an inline
  helper `assign(int &field, const int &value)`; a member setter is not the same (MMI3GApplication `most/CMostMethod501.cc`).
- **Inline `operator==` whose arms branch straight to the caller's targets** where ours builds a flag and tests it: the operator
  returns `int`, not `bool`. Field compares with both sides extended (`extu.w; extu.w; cmp/eq`) use getters that return `int`,
  and two `mov #1,r0` with a `mov #0,r0` in front is `eq = 0; if (this != &o) { if (...) eq = 1; } else eq = 1;`.
- **A store through one parameter comes before the spills of the others** where ours spills first: a scalar parameter is
  `const` (`const int path`). The top-level `const` changes no mangling or type, only the scheduling dependences.
- **The last two fields of a parameter object read through `mov.w @rN+` / `mov.w @rN` with the pointer register
  itself advanced**, where ours forms each address separately: the class parameter is passed by value (non-trivial
  copy, so the callee gets a pointer), not by `const &`. The caller copies it into a temporary before the call.
- **`a && b` compiled to `movt; movt; and` without `extu.b` before `tst`**: an inline `int` helper whose limit is a
  parameter (`isRetryNeeded(int v, unsigned n, unsigned limit)`); a constant limit in the helper is folded first.
- **Callee address in `r0` or `r1`** before `jsr`: with this SH GCC `r0` goes with a callee that returns a value, `r1` with
  a `void` one. Declare the return type accordingly before trying anything else (`08543d64`).
- **Two block-scope objects of one class that do not share a stack slot**: the class has a `const` member (GCC 3.4 never
  reuses a slot for a type with read-only fields). 140 bytes of frame in `CMapConfiguratorQNX::initRenderer`.
- **8-byte temporaries that share slots between statements** have a user-written copy constructor; without one the struct is
  `DImode`, lives in a register and gets a slot of its own per temporary.
- **`x / 2` with `shlr`, or `x / 3` through `dmuls.l` without a sign correction**: `x` is an `int` GCC knows to be
  non-negative (assigned from `unsigned short` and positive constants), not `unsigned`.
- **Sorted list insert** (`lowerBound(first, count, item, compare)`): a named copy of the comparator passed by reference,
  `count` and `first = count > 0 ? pointer(0) : 0` as locals, `insertAt` returning `void`.
- **A callee-saved register differs in one switch arm although that arm's source is right** (large functions): when no register is
  free, `find_reg` in global allocation gives a global pseudo a register that local-alloc used in *all* blocks and drops every local
  pseudo out of it. An arm elsewhere that occupies one more local register changes who gets it. Fix the other arms first
  (`CGBluetoothDevCtrlTestListener::processEvent`: naming the arguments of one trace call in one arm fixed two device loops). A
  loop counter that keeps one register over several loops is one variable declared outside them.
- **Message payload fields at `msg + 120` with small displacements** (`add #56` and `add #124`, or `add #120,r1; mov.l r2,@(0,r1)`) where
  ours folds to `@(60,rX)`: the fields belong to a payload struct at 56 reached through `Payload &payload = msg->payload();`.
- **Default string stores that walk a pointer (`add #64,r2; mov.l r1,@r2; add #4,r2`)**: a real constructor with `CHBString` members
  and an empty body; bind its `C1Ev` symbol in `asmtree-syms`.
- **Static initializers with more than ten trace objects**: GCC recomputes each condition after ten guarded calls, counted
  separately per condition. `first = priority == k` is recomputed at entries 0, 10, 20 ... over initializers and finalizers together,
  `stopping = initialize == 0` at finalizers 0, 10, 20 ...; after either, `g = first & stopping;`
  (`media/externalMediaPlayerTraceInit.cc`).
- **`movt; movt; or; tst` without `extu.b` for `a == X || a == Y`**: two `int` locals combined with `|`.
- **An enum name switch whose text local is initialised after the switch value is loaded**: an inline helper returning `CHBString`.
- **A popped stack argument kept as `add #4,r15` before the epilogue**: `int result = X; if (...) { result = f(...); } return result;`
  and not `return f(...)`.
- **A big-endian short read low byte first**: `unsigned char low = *++p; unsigned char high = *--p; (high << 8) | low`.
- **Address-taken `int` locals whose frame slots follow no declaration order, with a callee's argument call before the
  `add #-4,r15` of its stack argument**: the call goes through an inline wrapper. The inliner evaluates the wrapper's
  arguments in order, each local gets its slot when its address is first taken, and the argument's own call runs before
  the real call is expanded. The wrapper's parameter order is the slot order; the object it is called on is what is loaded
  first (`mapper().splitEntryID(path.last().m_id, folder, offset, level)`, `CPIPodFolderList::onEntries`).
- **A local's address and a callee address in swapped callee-saved registers over the same calls** (`&name` in r9 and
  `operator=` in r8 against r8/r9): `name = list[i].values[0].text` computes `&name` before the argument's calls, so it
  lives longer and loses the tie. Binding the argument first (`const CHBString &title = ...; name = title;`) gives the
  address the shorter life and the first register.
- **`mov #0,rN` for later zero stores in the delay slot of an earlier branch than ours**: the register is a `bool` flag
  that jump threading removed; its declaration sits before that earlier test (`bool failed = false;` ahead of the abort
  check).
- **A zero in a callee-saved register from the function top, stored to a field and to a later `const int &` temporary,
  where ours stores the tested pointer's register** (`mov.l r8,@(40,r14)` with r8 the null `m_dmsFacade`): cse replaces a
  flag that is set once by any other register known to be zero. The original flag is assigned again further down
  (`int valid = 0; ... if (!p) { ...; update(int(valid)); return; } valid = 1;`); the dead store goes in flow, the flag
  keeps its register (`CPMMEMediaRecorderDMS::executeCopyQueueEntry`).
- **`mov #0,rN` in the delay slot of a branch between two trace calls, stored after them**: a block-local flag declared
  without a value and assigned `0` in both arms. A flag declared with `= 0` before the test is propagated as a constant,
  and one shared with an earlier zero variable loses the arm assignments in cse and lives across the whole function,
  which rotates the callee-saved registers.
- **Reload registers rotating (`r7` where the original has `r1`) after one 64-bit compare with swapped operand
  registers**: reload hands out spill registers round-robin, so fix the first difference; here the compare was written
  `entryID == folders[i].id`, and its left operand takes `r4`/`r3`.
- **One counter register cleared in the delay slot of the test that selects between two loops**: one variable declared
  before the `if`, the index of the first loop and the tally of the second.
- **Callee-saved registers of a one-block constructor rotated** (zero and a member pointer in r10/r11 against r11/r10,
  one far-member base address reusing a register where the original has two bases live at once): local-alloc hands
  out registers by priority (`floor_log2(refs) * refs / life`), each pseudo taking the lowest register free over its
  whole life, so the short-lived base addresses (`mov.w K,rN; add this,rN`) are placed first and everything else
  fits around them. Counting uses of the other pseudos does not move them; what matters is whether the two bases
  overlap. Write a store through the second base before the last store through the first (`m_10dc = 0; m_10e0 = 0;`
  ahead of the 64-bit zeros at `this + 0x10a4`), then order the remaining stores around the last call
  (`CPMediaPlayerPresCtrlDefaultImpl` constructor 0x87974c0). `Register N used R times across L insns` and
  `Register dispositions` in the `.lreg` dump give the numbers.
- **A stack-argument store scheduled later than ours, or no `add #N,r15` after the last call**: `-fsched-verbose=6`
  with `-da` prints each insn's priority and dependences in the `.sched2` dump. A store that sits just ahead of the
  loads of a by-value stack parameter depends on them only while that parameter is not `const`
  (`const long long entryID` in the definition); with the dependence gone its priority drops and it moves down. The
  missing pop is a call followed by the end of the function: the first arm ends in `return` and the call is written
  after the `if`, not in an `else` (`CPMMEMediaRecorderDMS::requestRootFolder` 0x87a7cd8).
- **`mov.l @(r0,rN),rM` with the object pointer in `r0` and the far offset in `rN`, ours the other way round**: a
  member read through a class pointer marks the pointer pseudo as the base, so the constant offset becomes the index
  and takes `r0`. When the address is a sum (`ptr + offset` before the dereference) neither is marked and the pointer
  takes `r0`. In C++ that sum is a conversion to a second base class: put the member first in its own base
  (`class CRecorderPresCtrl : public CRecorderPresCtrlBase, public CRecorderCopyState`) and read it through that
  base's inline getter (`CPMMEMediaRecorderDMS::updateSelectionState` 0x87a6870).
- **Callee-saved registers rotated and one of them holds a far member offset (`mov.w 0xac,r8`) used on both sides
  of a call**: `regs to allocate` at the top of the `.greg` dump gives global's order, and a pseudo that local-alloc
  already placed (`used N times ... in block B` in `.lreg`) takes the lowest callee-saved register before any of
  them. The offset is such a block-local pseudo when its second use sits in the block of the call, ahead of the
  test that ends it: read the tested member into a local, bind the reference, then test
  (`int validity = m_290->m_dc; const SDriveStatus &status = m_290->driveStatus(); if (validity == VALUE_VALID &&
  status.m_4 == ...)`). The address add then shows up in the branch's delay slot
  (`CPMMEPlayerPresCtrl::onUndervoltage` 0x877f038).

- A call whose target address is loaded into r0 instead of r1 returns a value, also when the caller drops it: declare the
  callee with a return type (`int insert(...)`, not `void`) when the firmware has `mov.l K,r0; jsr @r0` (0x87b4d90).
- An argument copied to the stack after the object pointer of a virtual call is loaded, although the callee takes it
  by pointer, is a temporary bound to a `const T &` parameter: a literal (`f(list, 0)` for `const int &`) or a member
  of another type (`long long` member to `const unsigned long long &`). A named local copies before the load
  (`CPMMEPlayerFolderCtrl::onExecuted` 0x87bc030).
- **`this` kept in a frame slot and reloaded per use, member base recomputed each time**: the max/min of two 64-bit
  members is a conditional expression on the members themselves, second operand read first
  (`x = m_b < m_a ? m_a : m_b`). An `if` that overwrites a local, a by-value inline or a reference `max()` lets cse
  share `this + K` across the calls, which gives it a register and takes it from `this`
  (`CPMMEPlayerFolderCtrl::onTimestamp` 0x87b8958). The same holds for a running max in a loop whose element comes
  from a call: two calls of the accessor in the firmware are `max = max >= list[i].stamp ? max : list[i].stamp`, not
  an `if` on a reference (0x87ba460).
- Several identical calls laid out after the main path in reverse order of their tests (no crossjumping keeps all of
  them) are the `else` arms of nested negated conditions: `if (a != .. || b != ..) { if (c ..) { main } else call; }
  else call;`, not an `if (..) call; else if (..) call; else main` chain (`CPMMEPlayerFolderCtrl::requestEntries`
  0x87bde28).
- A member store that lands between the vtable load and the argument setup of a virtual call on `this` is evaluated
  inside the argument list: `f((m_state = 3, m_file))` matched where `m_state = 3; f(m_file);` and an inline accessor
  doing the store both put it ahead of the vtable load (`CPMMEPlayerFolderCtrl::onFidResult` 0x87bd700).
- **A parked "large destructor" next to a matched one is usually its clone**: one destructor definition emits D2, D1
  and D0. When D1 of a class already matches, look for the deleting and base variants among the parked neighbours
  (same member destructor calls, one ends in `operator delete`) and give them addresses in `asmtree-syms`
  (`_ZN..D0Ev=`, `_ZN..D2Ev=`) instead of writing them (MMI3GApplication `mme/CPMMEPlayerFolderCtrl_updates.cc`).
- **`r5 = 0; if (m_b) r5 = 1` as a call argument right after `m_a = 1`** is `f(m_a && m_b)` with the first operand
  folded away, not `m_b != 0` (which gives `tst`/`movt`); the sibling arm after `m_a = 0` passes a plain `0`
  (MMI3GApplication `mme/CPMMEMediaRecorderCINH.cc`).
- **Member offsets loaded as separate constants** (`mov.w 0xe8,r13; mov.l @(r0,r13),r8`, `r11 = p + 0xec` read through
  `@r11`) instead of the folded `base + disp` split are inline getters returning `const T &`
  (`const unsigned &change() const { return m_change; }`); a by-value getter or the member itself gives the split
  form. A constant such a getter loaded is shared with a later `this + K` of the same value. A `cmp/hi #1` range
  test in front of a two-case `switch` is `if (x == 0 || x == 1)` around it. A list reference computed before an
  early-return test but after the tested load: read the state into a local, take the reference, then test
  An object address kept in a callee-saved register although it is only used after a call is the `this` of an
  inlined member (`m_list.clear()` building a zeroed element and calling `resize(0, element)`)
  (MMI3GApplication `mme/CPMMEPlayerLastModesManager_mediumChange.cc`).
- **A `mov #0,rN` that only feeds the first `0 < count` test of a search loop**, with the found arms jumping past a
  "not found" trace to the shared cleanup, is a `bool found = false` declared before the loops, set with `break`
  in each arm and tested once after them: jump threading removes the test and leaves only the zero
  (MMI3GApplication `mme/CPMMEPlayerLastModesManager.cc` `getLastMode`).
- **A member loaded into r0, tested, and copied to its callee-saved register in the branch delay slot**, with the
  fallback call's result copied the same way: `T *p; if (m_p) { p = m_p; } else { p = lookup(...); }`.
  `p = m_p; if (!p) p = lookup(...)` loads straight into the saved register and `m_p ? m_p : lookup(...)` also
  changes how earlier members are addressed (MMI3GApplication `mme/CPMMEPlayerDBLCtrl_updateTables.cc`).
- **Validity checks that load the state, then the value, then compare** (`mov.l @(56,r1),r1`, the value load,
  `mov r1,r0; cmp/eq #2,r0`): `int state = m->state; int value = m->getValue(); if (state != 2) { ...; return; }`,
  once per value. Several arms of two switches that jump to one shared call are a `bool update` set in the arms and
  tested after both switches (MMI3GApplication `mme/CPMMEPlayerDBLCtrl_processEvent.cc`).
- **A member object's address formed after the call that computes its argument** (`jsr list[1]`, then
  `r4 = this + 56`): take the argument into a local first (`int viewMode = (int)path[1].id; m_views.at(viewMode)`);
  written as one expression the object address is evaluated before the call and kept in a saved register. A
  `memcpy(.., 16)` call for a 16-byte struct of ints is an explicit byte copy, not a struct assignment
  (MMI3GApplication `mme/CPMMEPlayerDBLCtrl_tracksessionSql.cc`).
- **A value loaded into r1 and copied to its saved register in a `bt.s` slot before `add rN,rN`**
  (`rows = count`, doubled when an id is set) is the full `if (id == 0) { rows = count; } else { rows = count * 2; }`;
  `rows = count; if (id != 0) rows *= 2` and the `?:` forms load straight into the saved register
  (MMI3GApplication `mme/CPMMEBaseDBLCtrl_requestViewList.cc`).
- **A constructor parked as a C function with one register pair swapped** matched at once as a real C++ constructor:
  declare the bases with their real slot counts (vptr constants minus the vtable start give the slots per base),
  the members in store order with a member-initialiser list, map `_ZTV..`, the base `C2` constructors and the own
  `C1` in `asmtree-syms`, and leave the virtual destructor undefined so no vtable is emitted
  (MMI3GApplication `mme/CPMMEPlayerDBLCtrl_constructor.cc`).
- **A 64-bit member passed by `const long long &` through a frame copy**: the member loaded into a frame slot
  whose address is the argument is `f(..., (long long)m_id, ...)`, a cast temporary. A named local copy
  (`long long id = m_id; f(..., id, ...)`) builds the same frame but changes which scratch registers address the
  other far frame slots (`mov #64,r3` for the firmware's `r7`/`r1`) all through the function (zone folder
  `vcPlaylistInfo`).
- **A stack parameter copied to its own frame slot in the prologue** (GCC 3.4, SH: `mov.l @(home,r14),r2; mov.l
  r2,@(slot,...)`) is a reference parameter; a pointer parameter is read from its home slot each time.
  A top-level `const` on a value parameter (`const int device`) has the same effect as a reference, and also changes
  the order in which stack arguments are forwarded.
- **Binding a `T *const &` parameter to a local or a parameter forces that variable into memory.** When the original
  keeps it in a register and stores a copy right before the call, an inline wrapper takes the pointer by value.
- **Order of stack arguments**: plain member reads are evaluated while the arguments are stored, inline getters
  first, into temporaries. A trace call that pops its stack arguments at once sits in `do { ... } while (0)`.
- **Getters keep neighbouring field comparisons apart**: `a->x == b->x && a->y == b->y` on two shorts is merged into
  one word compare, `a->x() == b->x() && ...` is not.
- **`int x = f() ^ 1; if (x)`** gives `xor` and `tst`; `if (f() ^ 1)` is folded to `cmp/eq #1`.
- **Conditions with class temporaries**: `int x = a || b; if (x)` frees their slots before the branch,
  `int x; if (c && (x = f(temporary)))` keeps them live in it, and a plain `if (a || b)` makes a byte flag
  (`extu.b`) where the original has an int.
- **`flag = a && b; if (flag) {...}`** leaves the later `if (!flag)` test in place; `if (a && b) { flag = 1; ...`
  makes the value known, and jumps go past that test.
- **A `const char *const names[]` walked with `mov.l @r11+`** came from a plain `names[i]` loop; a pointer variable in
  the source swaps the registers of the counter and its neighbours.
- **`delete p` with a virtual destructor** instead of a `release()` call stops `this + N` from being shared across the
  blocks after it.
- **`&m_list` hoisted before a loop but worked out again after it** came from an inline `m_list.size()` in the loop
  condition: the getter is one more use of the address, so the loop pass moves it. A reference variable set before the
  loop is reused after it.
- **A local object that never shares a stack slot with other locals, not even with one of its own type in a disjoint
  block**, belongs to a class with a `const` data member: GCC gives a freed slot only to a type that agrees on having
  read-only fields. Strings still reuse the freed space. `const int m_0;` in the class is enough.
- **`int x; if ((x = f(T(...)) ^ 1))`** keeps the slot of the temporary taken for the whole branch.
- **Loop bound and compared value swapped in their registers**: `i = count;` (leaving the loop) written in both arms of
  the `if`/`else` instead of once after it. It adds one use of the bound, and GCC merges the two stores.
- **A result or counter swapped with a saved parameter (`r8`/`r9`) in a function with a trace object**: declare the
  initialised local after the `CHBTrace trace(...)` line, not before it. The scheduler still moves the `mov #0` to the top, so the
  asm does not show the order. The same goes for `size++` on a parameter. Solved a counter, two flags and a resize.
- **Vtable loaded before the call that computes an argument** (`mov.l @r9,r8; jsr f; mov.l @(12,r8),r0`) is the normal
  order. An inline helper inside the argument (even one that only casts) makes GCC evaluate the argument first and load the
  vtable after it: call the function directly.
- **`movt r1; tst r1,r1` on the first operand of an `&&`** came from a local: `int isUp = state() == 3; return isUp && ...`.
  Testing the comparison in the `&&` itself folds it into the branch.
- **A load that sits in the delay slot of the next call, where ours comes before the argument move** (`mov r9,r4; jsr f;
  mov.l @(20,r9),r8`): `f` is a small getter compiled earlier in the same unit, and GCC marked it pure on its own. Declare it
  `__attribute__((pure))` when it lives in another source here. Solved three functions no reshaping had moved.
- **`return a || !b` as two branches instead of `movt`/`negc`/`or`**: the second test was an inline call
  (`return a || isZero(b)`). GCC merges the operands of `||` only when both are plain variables.
- **`if (it == s.end()) return -1; else { int count = 0; ... return count; }`**: the `else` keeps the iterator's slot
  taken in the loop, and the counter declared inside the `else` keeps the block order. Either one alone does not match.
- **A static initialiser that tests the same flag before every object** (`tst r8,r8; bt.s` with the slot filled from the next
  call): write the whole condition for each object, `if (int isActive = priority == 0xffff && initialize == 1)`. One shared
  flag gives the same tests with the slots filled from the branch target.
- **`strlen`, `strcmp` or a pointer reloaded between two such calls** where ours keeps the first result: the string functions
  were not builtins (`-fno-builtin` for the file), so nothing treats them as pure.
- **`cmp/eq #17; movt; cmp/eq #18; movt; or; tst` for neighbouring constants**, which `a == 17 || a == 18` folds into a range
  test: an inline helper taking the two values, `isEither(type, 17, 18)`.
- **The end of an `if` branch placed far below, right before the block that tests a flag**: one `int isUnknown` set in every
  failing branch and one `if (isUnknown)` at the end. The other branches are threaded past the test and their stores vanish;
  `goto` or early returns keep the branch in place.
- **A second copy of a destructor call and epilogue**: an early `return` in that branch, not an `else`.
- A constructor's zero and one stores to the fields of a base and of its member interleave in source order: try the orders that
  the registers suggest (`m_valid = 1; m_c0 = 1; m_instance = 0;`) before calling the schedule unreachable.
- `quotient = a / b; rest = a % b;` as two named values, `range` computed after the product, gives the libcall once with the
  remainder by `mul.l`/`sub`.
- An overriding virtual of an `unsigned char` parameter passes it on without `extu.b`; an `int` parameter handed to one adds it.
- **A small clamp (`if/else`) breaking `06.cse` across the join**: `if (v > 1) *p = 0; else *p = v;` is a two-arm
  diamond that `cse_skip_blocks` cannot cross, so earlier `&global` and zero registers are lost after it (and `08.gcse`
  then merges `&global` across unrelated switch arms); writing `*p = v; if (v > 1) *p = 0;` gives a single-arm `if`
  that `cse_skip_blocks` skips while still emitting the same `bt/bra` pair afterwards (`dev-adjmanager` `ioDevctl`,
  1807 to 152 halfwords).
- **`shlr16; shlr8; xor #1,r0; and #1,r0; tst r0,r0`** where `!(flags & 0x01000000)` omits `xor #1`: the test is
  `(flags & 0x01000000) != 0x01000000` (`dev-adjmanager` `ioDevctl`).
- **A `shld` shift count taking `r0` instead of `r2` with identical control flow**: a dead `if (x == CONST) f(0); else
  f(0);` whose arms merge only after `25.greg` still forces an `R0_REGS` reload (`cmp/eq #CONST, rN`) that places `r0`
  in `spill_regs[]` ahead of `shld`, then vanishes after reload (`dev-ipc` `ipcSignal`).
- **A 2-use libcall address (`__udivdi3_i4`) kept inside a timeout block instead of hoisted out of a polling loop**:
  wrapping the post-poll body inside `for (;;) { p = poll(); if (p != NULL) { ... break; } if (timeout) ...; sleep(); }`
  lengthens the loop so `09.loop` marks the libcall address not desirable to hoist (`dev-mlb` `rxThread`).
- **Branch layout flipped on a NULL return check**: `void *h = f(); if (h == NULL)` sets `REG_POINTER` on `h` and
  triggers `PRED_POINTER` (81%/19%) in `12.bp`, whereas `if (f() == NULL)` does not (`dev-ipc`/`dev-mlb` `fpgaAttach`).
- **A trace initializer that also builds a static object and a string array** (`bt/CBthsHmiCtrlStaticInit.cc`): the constructor
  calls are further guarded blocks of the same group (the object one block, the array one block with all its strings). The array
  destructor loop is top-tested (`for (;;) { if (p == array) break; --p; destroy(p); }`) and ends the group: after it `k = 0xffff;`
  again and a fresh `first`/`stopping` pair, with the object destructor as block 0 of the finalizer tens.
- **Scratch scripts named like a standard module** (`out/dis.py`) shadow it for every script started from the same directory.
- **The stack-argument area is reserved (`add #-4,r15`) before a temporary's constructor call, ours after it**: the temporary is
  built inside the argument list of a plain call (`table[i].construct(name, a, b, c)` with `const CHBString &`). A placement
  `new (p) T(name, ...)` or a named local evaluates the constructor arguments first (`car/CCarKombiBaseHandlerStaticInit.cc`).
- **Static initializers of a presentation controller unit** (trace, request and parameter infos, in any number):
  `tools/genstaticreg.py` writes the source from the firmware's calls and recompute points; a string array, an object table or inline stores in the middle
  are added by hand (`bt/CBthsHmiCtrlStaticInit.cc`, `car/CCarKombiBaseHandlerStaticInit.cc`, `waveplayer/CWavePlayerPresCtrlStaticInit.cc`).
- A store sitting in the delay slot of a loop's entry branch runs on both paths: it is an unconditional statement before
  the loop, not the first one inside an `if`. If ours keeps it ahead of the branch, the field is `volatile`; drop the
  qualifier and pass the plain field to the atomic call.
- `cmp/eq #1; mov #-1; negc; tst` after an atomic decrement: `atomic_sub_value(..) != 1` in an inline int helper.
- An inline validator returning int with several `return 0` lets each failure jump straight to the caller's exit; `bool`
  or `unsigned char` adds a test.
- `jsr @r0` instead of `jsr @r1` on an unused result: the callee returns a value. The reverse means it is void.
- A field loaded and `extu.w`-ed before the vtable pointer of a virtual call: the argument comes from an inline accessor.
- A pointer kept in a register and also stored to its own stack slot for a `T *const &` argument: the variable has a
  derived type, so the conversion makes the temporary.
- A one-character buffer whose address is rebuilt at each use, `mov r14,r5; add #28,r5`: `char c[1]`, not `char c`.
- `min(a, b)` with `cmp/hs` and `bf.s`: an inline function with `if (a < b) return a; return b;`, not `?:`.
- `delete[] p; p = 0;` or one result variable at the exit stops a tail call.
- A temporary's destructor rebuilding the object's address (`mov r14,r4; add #76,r4`) and the field read through the frame
  (`mov r14,r1; add #64,r1; mov.l @(28,r1),r1`), where ours keeps the address in a callee-saved register from the call to the
  destructor: the object is a temporary inside `a && (b == f(x).type || c)`. Its cleanup is guarded by a flag at gcse time, so
  the address is not available there and is not shared; jump bypassing removes the flag afterwards. A named local in an
  `if` block shares it (`CPMMEPlayerFolderCtrl::vcGetFolderFromTrack`).
- `extu.b rN,r1; tst r1,r1` on a condition that holds temporaries, the firmware `tst rN,rN`: `bool ok = cond; if (ok)`, not
  `if (cond)`. `bool ok = false; if (cond) ok = true;` runs the destructors before the store.
- A far member's base (`mov.w 0x33c,r1; add r10,r1`) set up before the call that produces the stored value's argument, and
  spilled where ours gets a register: `m_x = f(value.toInt64());` with the result passed as the `const long long &` temporary.
  A named `long long` local for it computes the base after the call, shortens its life and raises its priority.
- The displacement base of a far member tells how it was reached: `0x3fc` with `@(20..28)` for members at `0x410..0x418` is
  `this->m_key.m_id` written in the function; `0x410` with `@(0..8)` is an inline member function of the sub-object.
- **A second field read as `add #-4,r1; mov.l @r1,r1` off the base the first read made (`add #124,r1; mov.l @(20,r1),r0`)**, where
  ours rebases (`add #-60`, `@(56)`) or keeps a second pointer: the second field is a member object read through its inline getter,
  both values go to locals first and the test is a nested `if` setting a `bool` (`addressbook/CAddressbookPresCtrl_serviceReady.cc`).
  The same getter on a base subobject taken as a local pointer (`Stub *stub = this; stub->m_mode.get()`) keeps `this + 20` in its own
  register with the field loaded unfolded through it (`usb/CSGMicrophone_errors.cc`).
- **A constructor whose zero register and store order no lifted C form gives** (`F(a, 8, int) = 0` stores around item
  constructors): write the class with the items as members and the base constructor as a real base; the member initialisers change
  the pseudo order (`most/CMostTelephoneFunctions.cc`).
- **Two words read as `@rN` and `@(4,rN)` into `r6`/`r7` (or tested high word first, `tst r2,r2; bf.s L; mov.l @rN,r1; tst r1,r1;
  L: bf.s`)** are one `long long` behind a `const long long &`, not a pair of ints: check the trace format for `%lld`. As a pair the
  registers of `this`, the reference and the queue permute and the zero test comes out as two plain tests
  (`addressbook/CAddressbookPresCtrl_entryRequests.cc`).
- **A stack argument copied to a new frame slot at entry (`mov.l @(48,r14),r1; mov.l r1,@(4,r14)`) and reloaded from there**, where
  ours reads the incoming slot each time: the parameter is `const` (a `const int`, or a reference, which is const by nature). A
  forwarder whose callee dereferences its arguments takes references (`addressbook/CAddressbookPresCtrl_spellerResult.cc`).
- **`mov.b @r4,r2; mov.b @r5,r1; cmp/eq r2,r1` (first operand loaded first, compared second)** in an equality of two records: the
  bytes go to `char` locals in load order and the test names the second one first (`if (otherFlag == flag && a.value == b.value)
  return true; return false;`, `audio/flaggedValueEquals.cc`).
- **A constant store that jumps ahead of later parameter loads**: `mov.l @(16,r14),r2; mov.l r11,@(4,r9); mov.l
  r2,@(52,r1)` where ours places the zero store after the next stack loads: the second scheduling pass keeps a store
  behind every load that may alias it, and a load of a `const` by-value parameter (stack argument or spill slot) is
  exempt. Declare the parameters loaded after it `const` in the definition (`T *const config, const unsigned size`);
  moving the store in the source instead changes the base register's lifetime and swaps the registers (MMI3GApplication
  `CGMmeRipJobDeleteMultiple` constructor).
- **A zero constant replaced by an earlier call's result register** where the original loads `mov #0` again: one
  `error` variable is reused for every call in the chain (`error = begin(); ... error = send(); ... if ((error =
  commit()))`), so its known-zero value ends at the next assignment. A later zero still comes from that register
  (`CQdbJobSetLocale::setCollation`).
- A last call left as `jsr` in a file whose other functions end in `jmp` can come from an inline setter called earlier in the
  function that takes a constant by reference (`void setMode(const int &mode)`): the temporary disables the tail call and
  leaves no other trace. A struct member read through a `const int &` getter keeps its address in a register across calls.
- `f(this)` converts to a non-primary base without a null check; `tst; bf; mov #0` before the call means the object went
  through a pointer parameter of an inline function first.
- **`mov.l @(n,rX),r5; jsr; mov rY,r4` against ours loading in the delay slot**, or a constant argument (`mov #3,r5`) after a
  call where ours reloads the member: the callee is a switch-to-string or code-mapping function from the same source file,
  which GCC found to be `const` on its own. Declare it `__attribute__((const))` (MMI3GApplication `CGMmeRipImpl` name helpers).
- One `jsr` tail shared by several error branches under `-fno-crossjumping`, with no flag left in a register: a
  `bool isFailed` set in the branches and tested once at the end; jump threading removes it.
- `movt; movt; or; tst` without `extu.b`: the comparisons sit in `int` locals. One `int result` declared at the top of a function
  that calls several API methods allocates registers differently from one per block.
- **A chain of request steps that keeps its flag across every test** (`mov #0,rN; jsr; tst; bt; mov #1,rN; tst rN,rN; bt err`):
  `int ok = 1; ok = ok && a(); ok = ok && b(); if (ok) ok = send(); if (!ok) error();`. `if (!(ok && send()))` and a `bool`
  flag are jump-threaded away.
- **A parameter copied before it is changed although it dies there** (`mov r9,r1; shll2 r1; add r8,r1` in each `switch` case where
  ours shifts `r9` in place): the parameter is `const int state`; regmove does not reuse a read-only register. It replaces
  an empty asm use after the `switch`.
- **A constant or address reloaded after an `if` where ours keeps it in a callee-saved register**: the condition is an inline
  `if (has(x)) return 1; return 0;`. A whole guarded block does the same as an inline helper with an early `return`
  (`~CGAMFMTunerDevCtrl`). Try both before `-fno-cse-skip-blocks`; when that flag fixes the function, one of them usually does too.
- **Object address and one operand loaded before a flag is computed** (`a.connect(x, state == 2 && ready)`, also a slot left
  empty in the branch before): take `int state = p->getState(); const Flag &ready = p->m_ready;` first and pass both to an inline
  `isAvailable(state, ready)`; a `const int &` callee gets an inline by-value wrapper so the result is stored once.
- A `== C` test in the `if` is predicted; `int valid = f(x) == 1; if (!valid)` is not, and dbr fills the slot differently.
- `x == -1 ? fallback : x` and `int v = x; if (v == -1) v = fallback;` differ in which base register is reused.
- `clscheck` does not compare jump tables: swapped `case` bodies of equal shape still "match". Check the table order by hand.
- cse follows at most 10 taken branches. A long `else if` chain or a redundant null check makes the code after it forget a known
  zero or a loaded address, so a value that the original loads again hints at more branches before it.
- Two failure arms that end in the same call stay separate in the original: write `strcpy(...); ret = 63;` with the assignment after
  the call. sched moves the constant above the `jsr`, and the different tails keep crossjumping off (SSSProcess `DsrF_StartTraining.c`).
- Two callee-saved registers swapped with `ret` too low: assign the constant first and pass the variable, `ret = -21; ret = f(ret);`.
  The constant is folded into the argument, but the references count (SSSProcess `DsrF_SetModel.c`).
- `shld #-31` on two values and an `or` is `a < 0 || b < 0` on locals; on struct fields the same test gives two branches.
- A function address loaded into r0 for a call without a used result: the callee returns `int`. A `void` callee is loaded into r1.
- `va_start` stores the `va_list` at its own place in the source. Called first it mixes with the prologue's register saves.
- **Static initialiser source**: `if (int now = priority == 0xffff && initialize == 1) f(...);` for every object; GCC's cse limits
  place the recompute points. If only the spill slots of the first comparison and `now` are swapped, write that guard as
  `int first = priority == 0xffff; int starting = initialize == 1; if (int now = first & starting)`.
- **A constant reloaded for each element of an object table** (`mov #1,r1` per call, ours keeps it in `r10`): GCC's own array
  initialiser counts down. `int remaining = <last index>;` with `--remaining;` after every element gives the same code
  (`video/CVideoInputStaticInit.cc`).
- **`mov r2,r3; add #16,r3` for a field of a global, ours loads its address from the pool**: gcse was off or skipped, which GCC does
  for very large functions. `-fno-gcse` matches (`mapviewer/CGMapViewImplStaticInit.cc`).
- **Two equal stores to neighbouring globals with `r1` and `r2` swapped**: pass one local to both (`int none = -1;`).
- **Temporaries of a call list**: an inline empty destructor makes the statements share one stack slot. Arguments built left to right
  come from an inline method that forwards to the real function; a direct call builds them right to left.
- **Object array loops**: `for (int i = N - 1;; --i) { if (i == -1) break; ... }` constructs, `for (;;) { if (p == array) break; --p;
  ... }` destroys. Two doubles loaded before either is stored come from an inline setter.
- **A class template with virtuals**: `extern template class T<1>;` before `template T<1>::T(...);` emits the constructor without
  the vtable (`nav/CPersistentNavItem.cc`).
- **HB I/O system library** (about 0x08f56000-0x08f5a000): `-O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing
  -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1`.
- **`cmp/eq` of two loaded values with the loads in the other order**, whichever way round `==` is written: `(a ^ b) != 0`
  (MMI3GApplication address book readers).
- **A `bt` delay slot filled from the target where ours fills from the fall-through, arms equal**: branch prediction. If
  `-fno-guess-branch-probability` matches, test through a value: an inline `bool isValid() const { return m_state == OK; }`
  (`CTelephonyPresCtrlDebug::traceActivationState`).
- **`this` plus an offset recomputed after the first timer of a large constructor**: pass the listener through an inline that
  returns the converted pointer; its null test ends the cse block there (`CTelephonyPresCtrl::CTelephonyPresCtrl`).
- **`add #K1; add #K2` for one member address**: nested inline getters that return references.
- **A local in a register ahead of the others**: initialise it once, `T name = c ? a : b;`, not `name = b; if (c) name = a;`.
- `const` on a by-value parameter (`const int enable`, `T *const p`) changes codegen. A stack argument gets its own slot
  copied in the prologue (`mov.l @(48,r14),r1; mov.l r1,@(4,r14)`); reference parameters get that without `const`. A
  register parameter that dies is no longer auto-incremented (`mov r9,r1; add #24,r1; mov.w @r1` instead of
  `mov.w @r9+`), and one whose address is taken keeps its value in a register across calls.
- Arguments loaded into registers before a nested call and stored to the stack after it, with the `add #-8,r15` late, were
  named locals (`source`, `sink`, `name`) in front of the variadic call.
- A calculation written after a constructor call can still be scheduled before it. If the original reads the saved copies
  (`r8`/`r9`) and not `r5`/`r6`, the statement stands after the call.
- `extu.b r0,r5` on a returned byte whose callee yields `int`: an inline wrapper
  `unsigned char value() { return rawValue(); }` around an `int` declaration.
- `cond && call(object)` with a by-value class argument gives the flag register that guards the destructor call.
- A large trace dispatcher (`switch` on the id, inner `switch` on the operation) is quickest generated from a table of its
  strings and then edited: `CAmpLC::fromAmp` (4 KB) came within three compiles.
- **C++ calls, what the load of the target tells** (GCC 3.4 `-Os`): `jsr @r0` with an unused result is a callee that returns a
  value, `jsr @r1` one that returns `void`; `r4` not set before a call to a member is a static member function.
- A member read through a getter that returns `const int &` is an indexed load `@(r0,rN)`; a plain `int` getter shares the
  computed base. A getter that returns `T *const &` keeps the member's address in a register.
- A literal passed to a `const int &` parameter takes a stack word per call. A stack word equal to a loop counter is a copy,
  `int copy = i; f(copy);`. An `int` passed to `const unsigned &` makes a temporary as well.
- `a && b` in an inline helper returning `int` is tested without `extu.b`; the order of the operands sets the order of the
  `tst; negc` and sign shift parts. `const bool x = a && b; if (x)` and the direct `if` give the two other forms.
- `length() == 0` written out against a `bool isEmpty()` helper decides whether the flag is kept over the destructor of the
  temporary string.
- `T *p = &m_x; clear(p); p->field |= v;` keeps the member's address in a call-saved register; `m_x` spelled out each time
  goes through `this`. `unsigned n = strlen(s) + 1; write(m_file, s, n);` loads `m_file` after the `strlen`, the nested call before.
- `if (m_x) delete m_x;` instead of `delete m_x;` stops the address of `m_x` from being hoisted.
- A "zero" register set at function entry and used much later is a variable set to 0 in the very first declaration.
- Two registers both loaded with 0 for adjacent words are one `long long m = 0;`.
- `id == 21 || id == 22 || id == 23` becomes `add #-21; cmp/hi`, a written range gives two comparisons.
- Constructor stores in an odd order: move one store of a group that shares a base register in front of the previous group. A
  base without a visible constructor call or vptr store is built by its neighbour's constructor (multiple inheritance).
- `T a = constantOfTypeT;` copies a named constant of the firmware and avoids the `.rodata` that `= {...}` emits.
- `memset(&x, 0, 8)` is expanded inline; declared under another name with the same address it stays a call.
- `new` of several classes keeps one address in a register only when they share one `operator new` (common empty base).
- `errno` read twice in one argument list with one call: declare `__get_errno_ptr` with `__attribute__((const))`.
- A loop index that is otherwise unused is reversed to `dt`; one variable used by two loops stays in one register.
- A store that must stay in front of the load of a global: the global is not `const`. A load from a `const` one moves up.
- `x = f(); x <<= 15; x += f(); x <<= 2; x %= n;` on a 64-bit member and the same in one expression allocate differently.
- `extu.w` right before the use, with the call typed `int`: an inline getter returning `unsigned short` around it.
- A `== 0` and a `== 1` test merged into one flag, where the original branches twice: read the first value through an inline
  getter.
- Two forwarded words that take the first callee-saved registers before `self` (`r8`/`r9`, or `r10`/`r11`), or a pair tested
  with `tst; bf; tst`, are one `long long` argument. One that no longer fits in the remaining argument registers goes to
  the stack whole and leaves `r7` unset (MMI3GApplication `CWindowController.cc`, `CHBFunctionPropMotherArrayMap_changes.cc`).
- A variable that takes `r8`/`r9` ahead of longer-lived ones, with several short lives in the same register: one variable
  declared at the top and reused (`status` for the result and later the error code, `index` for every lookup).
- `mov #0,r2` in the delay slot of the first compare of a `switch`, stored in only one case: a local such as
  `const char *data = 0;` declared before the `switch`. cse reuses its zero.
- A stored 0 that comes from a flag just tested as zero, where the original loads a fresh 0 (or the other way round): an
  `if`/`else` before it ends cse's block path, `x = a; if (c) x = b;` does not.
- A call address kept in a register across a loop only where a reference was bound first
  (`const T &source = list[i].m_x; i = 1; copy = source;`): the binding moves `&copy` behind the index's last use.
- The last scratch register of a function differs and nothing else: a spilled constant or call address was reloaded once
  more or less before it. `-dg` lists the reloads in order (`Reloads for insn`).
- A virtual call through `r1` drops its result in a `void` function; through `r0` the function returns a value.
- `shll2; shll2` for `<< 4` on a byte is `digit <<= 4;` on an `unsigned char`.
- **A stack object's address kept in one register where ours recomputes `mov r14,rN; add #K,rN` at each use** (and
  `-fforce-addr` seems to fix it): its class has a non-trivial copy constructor (declared, never called), which makes
  the type addressable in memory. A small class without one lives as an `ADDRESSOF` register (MMI3GApplication `SGPoint`).
- **Values loaded into `r4`/`r5` for a compare just before a call without visible arguments**: they are the call's
  arguments, `if (list.m_count > i) x = list[i];` (Ghidra shows the call with none).
- **`load; store; load; store` kept in order where ours moves the loads up**: source and destination are different
  struct types; two fields of one struct type are known not to overlap.
- **A zero stored through a base (`add #188,r1; mov #0,r2; mov.l r2,@(48,r1)`) where ours uses `@(r0,rN)`** (GCC 3.4):
  the zero goes through a local, `int state = 0; p->m_state = state;`. A literal zero takes the indexed address. The
  reverse (`@(r0,rN)` where ours splits the offset) is a read through a `const T &` accessor.
- `foo(int(x))` for a `const int &` parameter (an unnamed temporary) can match where a named local swaps registers.
- `or; tst; negc` accumulating a flag is `flag = (flag | f()) ? 1 : 0;`. `shlr; and #1; tst` for one bit where ours has `and #N`
  is an inline `int isSet(int bit) const { return (m_bits >> bit) & 1; }`.
- `add #64,r0; mov.l @(4,r0),r1` for a member at 68 is a direct member access; an inline method or a reference to the member
  gives `add #68,r0; mov.l @r0,r1`.
- `__asm__` labels on constructors and destructors are ignored (GCC 3.4): bind them with `asmtree-syms` (`_ZN…C1Ev=0x…`).
- `mov #0,r1; cmp/ge r2,r1; bt.s` in front of a loop whose index is set to its own 0: a flag cleared just before the loop
  (`int value = 0; int isFound = 0; for (i = 0; ...)`), set at the `break`, that jump threading removed.
- A null-checked conversion to a base class in the original: `X *self = this; Base *listener = self;`.
- `mov #0,rN; cmp/eq rN,r7; ... cmp/eq rM,r6` on two argument registers is one `long long` argument against a constant.
- `if (c == 13) continue; if (c == 10) {...}`: check where the first branch goes before writing `||`; a real `||` of two
  constants on one variable becomes `movt; movt; or`.
- Two reference arguments whose temporaries are stored last to first: an inline helper that copies its value parameters
  into locals before the virtual call.
- An 8-byte class returned through `r2` rather than `r0`/`r1` has a user-written copy constructor.
- A segfault in GCC 3.4 on a virtual thunk goes away when the overriding function is the last one in the file.
- **A `float` or a member kept in a register across a call, or a getter called once where the source reads it twice**: the getter is
  defined earlier in the same file. GCC marks a small getter `const`/`pure` after compiling it, and only for the calls that
  follow; define the class's getters in the same file in address order instead of declaring them (`most/CGRPMJob.cc`,
  `most/CRPMEvent.cc`).
- **`tst r1,r2` on two `negc`/`movt` results without `extu.b`**: an `int` local set from the condition
  (`int valid = size > 5 && data; if (valid)`), not the condition itself (`most/CGSyncResourceDescriptors.cc`).
- **The same range test twice in a row before a call that checks it**: `cond ? cond : check(0, line)`, the expansion of an assertion
  macro (`CRPMEventList::setAt` in `most/CHBRPMHeap.cc`).
- **`mov r12,r10; add r10,r10` for a doubled index that lives across calls**, where `i * 2` goes through a scratch register: `i + i`.
- **`-fcheck-new` constructors with a narrow argument stored unpromoted before the allocation**: the constructor parameter is
  `unsigned short`/`unsigned char` and the value is written directly in the `new`; the arguments become temporaries of the
  parameter's type (`most/CGRPMJob.cc`).
- **A constant stored in a member and loaded back in the same block**, where ours passes the constant: read it once through a
  `const volatile &` (`CMostEmptyRecord107` in `most/CMostRecordProperties.cc`).
- **An internal compiler error in the thunk of a class with several bases**: GCC 3.4 crashes on a file whose first function is a virtual with
  destructible locals and an adjusting thunk; put a non-virtual function first.
- Zero stored from two fresh registers, the higher offset first (`mov #0,r2; ... mov #0,r1; mov.l r2,@(16,r4); mov.l r1,@(12,r4)`):
  one `long long` field set to 0.
- A constant result stored in the delay slot before every nested test (`mov #0,r0; bf.s; mov.l r0,@(result)`): one result
  variable with `else { result = 0; }` at each level and a single exit. `result = -1` in the outer `else` alone keeps a
  failed call's own -1.
- `cmp/hs r1,r2; bf` where ours has `cmp/hi r2,r1; bt` for `x != 3 && x != 4`: negate an inline int helper that returns
  `x == 3 || x == 4`. Two equality tests stay apart (`tst`/`or`, no `extu.b`) when each value comes from an accessor and the
  helper returns int, not bool.
- A null or empty test whose zero result is reused as a stored constant (`movt`): write `length() != 0`, not `!isEmpty()`.
- Addresses recomputed after a test: the test is an inline helper with `if (...) return 1; return 0;`, its label ends cse.
- An address computed in every `switch` case is hoisted above the jump at -Os: write the member access in each case.
- The null check of an upcast to a non-first base stays only when the pointer comes from an inline accessor.
- No tail calls anywhere in a function: a constant passed to an inline accessor taking `const T &` leaves an address-taken
  value, which disables them.
- `add #off,r1; mov.l @r1` against `add r1,r0; @(48,r0)` for an indexed field: accessor by `const int &` against by value.
- A member address computed after the argument call: the store goes through an inline setter. Before it: plain assignment,
  or a `const int &` local declared ahead of the call.
- `extu.b` on a byte-field compare: the two sides differ in type or constness. When equal, adjacent byte compares merge.
- A load kept out of the delay slot of a far branch (`bra; nop`): the field is `volatile`.
- A double constant converted at run time (`mova`, `ftrc`): an inline constructor or function takes a `double`.
- Two calls to the same address with separate pool entries or registers: two symbols. Use one class with one destructor.
- One `int i;` shared by consecutive loops, or one per loop, decides the register numbers: try both early.
- **A library name at another function's address still matches**: the compare sees only bytes, so `memcmp=<strncmp>` or `__udivdi3_i4=<__divdi3_i4>` passes. Check names against the binary's own dynamic symbols; `__divdi3_i4`/`__fixsfdi` mean the source divides or converts signed, the `u` forms unsigned.
- **Order of `case` labels in a name or id map**: the address order of the strings the name function returns, which is the order
  of the enum in the original. Use the same order in the other maps of that interface (id kind, id conversion), one `return`
  per `case`; a map whose result goes through a stack slot returns an `enum`.
- `negc; negc; tst r1,r2` (two inequalities tested together without `extu.b`): `static inline int isNeither(int c, int a, int b)
  { return c != a && c != b; }`, one call per pair. `movt; movt; or; tst` without `extu.b`: the same with `==` and `||`.
- A call the firmware makes once although the source calls it twice: the callee is defined earlier in the same file and GCC found
  it to be pure. Move its definition there instead of adding a local.
- An inline helper that takes `const int &` of a local makes the local address-taken and stops sibling calls in the whole function.
- **Memberwise copies**: a member with its own constructor is copied by its size without tail padding (a 6, 7 or 10-byte `memcpy`
  at 4-aligned offsets). `long long`, an `{int, int}` struct and two `int` members each interleave loads and stores differently.
- Zero stores to a run of members split around another base register: separate `int` members, not an array.
- Attributes read again through their pointer in every statement: an inline accessor (`attributes()->m_x`), which also fixes `r0`/`r1`
  swaps on indexed loads.
- `add #N; mov.l @r1` where ours folds the displacement: the value passes through an inline template taking `const T &`.
- **Two conditions kept as two tests** although both operands are plain: one side comes from an inline getter (`!isInitialized() && msg`).
  Folded without `extu.b` before the `tst`: `(a == 1) | (b == 2)`, or inline helpers returning `int`.
- `mov #1,r2; xor r2,r8; tst r8,r8` around the destructors of a call's temporaries: `int failed = f(...) ^ 1; if (failed)`.
- A temporary event object costs its own stack slot and is destroyed after the whole statement: `{ Data data(...); post(data); x++; }`
  puts `x++` before the destructor, `post(Data(...)); x++;` after it. `a = f(temp().c_str()), b = 1;` stores before the
  destructor without a named object, which can decide the allocation of the whole function.
- An event class without data must be declared empty: with an `int` member its slot is not reused.
- A literal passed as `const int &` gets a slot of its own before the scalars; a named `int` lands with the other address-taken ones.
- The same variable for two successive lengths (`count = get(0); p = alloc(count + 1); count = get(p);`) keeps a register busy, so a
  function address used twice in between is loaded twice.
- A guard object that reloads its mutex holds a pointer member, not a reference.
- `!x ? s_a : s_b` as a vararg swaps which string is loaded first; by-value inline getters evaluate stack arguments early, and a
  local for an argument (`int c = msg->m_c; p->set(c);`) changes how a spilled object pointer is reloaded.
- Several asserts sharing one exit: `(!a && (hbAssertFailed(..), 1)) || (...)` and a return; with the exit at the function's end an
  `else if` chain.
- A function declared as `malloc` gets `noalias`, and `abs` or a 4-byte `memcpy` is inlined: declare it under another name with
  `__asm__`. `__builtin_memcpy(buffer, &shortConstant, 2)` copies a two-byte string without emitting data.
- Offsets above 64 are split (`mov.w =380; add; @(16)`): check the field's offset before looking for a codegen reason.
- A list member used through a reference local (`T &ids = m_ids;`) is spilled and kept like the firmware's.
- A by-value parameter that the callee changes looks like a non-const reference in the callee. In the caller the temporaries built after the
  vtable load give it away.
- Constructors and destructors with dozens of interface bases can be generated from the firmware's vtable stores: one template base per index.
- **A spill slot read moves above unrelated stores although `-fno-strict-aliasing` is on** (stack slots are shared between types): the
  parameter is `T *const p`. Its slot is read-only, so sched moves the load freely (`mapviewer/CGMapStyleStreet_drawNames.cc`).
- **Loads and stores of one struct ordered, others free**: with strict aliasing on, a union member has alias set 0 (`nav/CNavAreaTileSearch.cc`).
- **A field loaded twice around an assertion**: the check is an inline `isValid()` that asserts and returns; its join ends the cse path
  (`mapviewer/CGMapNamingTileCollection_append.cc`).
- **Store order inside an inline copy or constructor**: an inline `assign(T &field, const T &value)` for some of the fields moves their
  stores (`nav/CGdbMrdObject_dtor.cc`). Sweep which fields take it.
- `(byte ^ 1) & 1` before a branch: `!flag` returned as `bool` from an `unsigned char` bit field; a byte load needs a struct of byte
  alignment (`nav/CRoutePlanDriver_drive.cc`).
- `valid &= condition` keeps a start value of true when the first condition goes through a named `bool`.
- **A small temporary in a shared slot at the frame start, ours at the frame end**: its class has an inline empty destructor.
- **`bt.s; add #N,r14` followed by `add #-N,r14`** (or any target instruction pulled into the slot of a branch over a
  report call): the report function is declared `__attribute__((noreturn))`, although the code after the call is the
  normal epilogue. reorg treats the branch as very likely taken and fills its slot from the target (`CHBHeap.cc`).
- **CRC loop that loads the byte into `r0`** (`mov.b @r4+,r0; xor r2,r0; extu.b r0,r0`): the data pointer is plain
  (signed) `char`, with `(*data++ ^ crc) & 0xff` as the index; `unsigned char` data loads into `r1`.
- **Copy constructor load between the pushes** (`mov.w @r5+,r1` first): member initialisers from the other object
  (`: m_a(o.m_a), m_b(o.m_b)`), not assignments.
- **A global list whose data pointer has its own literal** (`count` at A, `data` at A+4, two pool entries) is two
  separate `static` objects, not a struct.
- **Which slot a small struct gets**: one without a declared copy constructor gets its slot last (highest); declaring a copy
  constructor puts the named objects in declaration order (GCC 3.4, HB sources of MMI3GApplication).
- **`add #64,r2; mov.l @(0,r2)` against `@r2`** for a member past offset 60: the first is a member directly in the class, the
  second one in a nested struct.
- **`cmp/pl` on a flag**: `int missing = data == 0;` tested as `missing <= 0`.
- **A result type mismatch blocks a sibcall**, and so does a base or member with an inline destructor at the end of a
  constructor. A builtin declared under another name with an asm label forces the real call.
- **`tst r2,r1` without a copy**: `((a) & (b)) != 0`. **`(short)a == (short)b`** flips the compare operands.
- **Two exit tests that must stay separate**: a `volatile` running flag, or `{ scoped body } if (error) break; } while (restart);`.
  `!error && restart` merges them into an `and`.
- **`jsr` results of `bool` calls combined with `&` or `|`** as separate `int` locals give `negc`/`movt` and one `tst`.
- **Two symbol names for one address** stop gcse from sharing it; a single name used twice gives the reload rotation r0, r1, r0
  when the callee is `void` and r1, r2, r1 when it returns a value.
- **Arrays of objects with constructor flags**: the array initialisation keeps a hidden count of remaining elements. An
  all-literal member initialiser (`m_instances(1)`) makes the entry where that count is 1 reuse the counter register, which
  looks like a separate constant.
- **A block of struct fields set from constants**: assign them in the firmware's store order first (`MMI3GApplicationMain.cc`).
- **Runtime-sized stack buffer with a check**: `n * size ? (n * size < __stackavail() ? __builtin_alloca(n * size) : 0) : 0`.
- **A store after the `negc` of its own test**: an inline function with a reference out-parameter that returns the comparison
  (`channel = ChannelCreate(2); return channel != -1;`).
- **Reading a field through an inline accessor** loses the variable's alias information, so earlier stores stay ahead of
  that load; a direct field access lets the scheduler move them.
- **Registers off in a long `-Os` function**: classic gcse reuses a value only when one earlier occurrence reaches it, so whether
  a branch far away is on the same cse path decides them. Try `bool started = !error && (loader = f()) != 0; if (!started)`
  against the direct test before touching the locals.
- **Chained status tests**: `if (error || (result = f()) != 0) second = 1;` with every status in the same later variable;
  `error || (error = result)` keeps the short circuit where `error || result` becomes an `or` (`HBTimerServerCreate.cc`).
- **`this` computed after a nested call**: put the call's result in a local first. A local for a call result before a
  varargs call keeps the stack adjustment after it.
- A parameter whose address is taken in one place but which sits in a register elsewhere: hand it to an inline member as `const int &`
  and copy it to a local there, or copy it to a local right before the use (`hb/CHBFunctionProperty.cc`).
- `movt; movt; or; tst` and `negc; negc; tst` over two compares of an enum: inline helpers returning `int`
  (`isEither(status, a, b)`, `isNeither(status, a, b)`), not `||` in the `if`.
- `if (c == 0 || c == 1) ... else if (c == 2 || c == 3)` gives other compares than a `switch` with the same cases; try both.
- An `and` of a stored flag with the last result (`subc r1,r1; not r1,r1; and r1,r2`): `if (!valid) allValid = false;` with
  `bool allValid` and `int valid`; with an `int` flag the test becomes a branch.
- The guard of a later loop jumps straight to the function's end, or an earlier loop's guard skips the later ones: the loops
  share one `int i` declared before them. With an `i` in each `for` header every guard only skips its own loop.
- `mov #0,r1; cmp/ge r11,r1` before a countdown `dt` loop: `int first = 0; if (first < count) do { ... } while (--count);`.
- **Stores of one constructor in an order no statement order gives** (a run of `this`-relative stores held back behind
  other stores, or member zeroing early where the firmware has it late): sched2 orders stores by what may alias, and
  that follows the member expressions, not the addresses. Two different fields of one class never alias; elements of
  one array reached through two base registers (offsets below and above 60) do, and so does anything reached through
  a reference, an inline member function of a sub-object or an integer cast. Model a table as one array instead of
  two structs, and fields zeroed "by a sub-object's constructor" as plain members in the initialiser list
  (`CSmsGenOAIfFSM`). Statement order then hardly matters.
- **A member far from the object start loaded indexed** (`mov.w .L,r10; mov.l @(r0,r10),r1` where ours adds a base and
  uses a displacement): the member is read through an inline accessor that returns a reference (`CSmsJob *&job()`).
- **Two addresses hoisted above an `if` in the other order** (`mov r9,r10; mov r8,r11 ... add #48,r10; add #28,r11`,
  ours with the pairs swapped): gcse hoists in the order the expressions first occur, and a call computes its last
  argument first. An object reached through an inline accessor is evaluated before the arguments:
  `objects().append(send->object())` for `m_objects.append(...)`. Declaration order of locals does not change it.
- **One register argument of a call loaded before the stack arguments** (`mov.l @(4,r9),r7` ahead of the pushes, the
  first argument still in the `jsr` slot): the argument is a member at a non-zero offset read directly from a
  reference (`first().m_facility`), which costs more than one instruction and is copied to a register early; a member
  at offset 0 is not. A getter returning `const int &` hides the offset and loads late, a getter returning by value
  loads before the next call. Calls made before the stack adjustment come from inline accessors
  (`const CPINRequest &first() const { return get(0); }`), not from `get(0)` written in the argument.
- **A register argument loaded into a callee-saved register after the last call instead of between the calls**
  (`mov.l @(4,r11),r10` just before the final `jsr`, `mov r10,r7` in its slot): the functions called for the other
  arguments are const (defined earlier in the same file, so GCC marked them), and sched2 moves the load past them.
  Declare the helpers `__asm__("FUN_x") __attribute__((const))` (`dumpServiceOil`, `typeName`/`unitName`).
- **`this` in the `jsr` slot and the value argument loaded before it, where ours has them the other way round**
  (`mov.l @r11,r5; jsr @r0; mov r10,r4`): the callee is a const function (a mapping `switch` defined earlier in the
  file), whose arguments are computed into registers first. Declare it `__attribute__((const))`
  (`sendSetAirSuspensionProfile`, `fromProfile`). Check for this before trying locals when only argument order or the
  slot differs around a small helper call.
- **A helper with a stack argument whose `add #4,r15` pop follows each call at once, with `name()` helpers around
  it**: the dispatch helper is `__attribute__((pure))` and the name helper `const`; a pure or const call pops right
  away, a plain one defers the pop and reuses the slot (`processAuxCapabilities`). `const` on a callee with stack
  arguments adds a dead `mov r15,rN`, so prefer `pure` there. Sweep const/pure over the helpers of a handler when
  only call set-up or register numbers differ; a function address that is reloaded at every call only shows register
  pressure, not the attribute.
- **A callee's address in r0 where ours loads r1 (or the reverse), nothing else off**: the callee's declared return
  type. A call whose (unused) result is an `int`/`bool` takes its address through r0, a `void` one through r1
  (`responseInitBrowser`: the settings setter returns a value nobody reads). Change the one declaration, not the flags.
- **A discarded struct result that still needs its frame slot and the callee through r1**: give the returned struct a
  declared copy constructor (`CHBJobId`), so the call returns into a temporary, and drop the result
  (`thread->add(job);`). A member loaded after `new` means the new object went into a local first (`mountJobExe`).
- **A jump table that starts at 0 although case 0 only returns**: a `case 0: return;` next to `default: return;` is
  dropped and the table then starts at 1 (`add #-1`). Let case 0 leave another way, `case 0: goto done;` with the
  label at the closing brace, and it keeps its table entry (`applyModeLevel`).
- **`mov rE,r1; add #26,r1; mov.w @r1,r6` in every arm of an event switch where ours adds into the event's own
  register** is the `*const` parameter again (`const SLogDevEvent *const event`): four `processLogDevInfoEvent`
  routers and `processIdentEvent` matched with nothing else changed. Try `const` on every scalar and pointer
  parameter before locals or flags whenever ours reuses a parameter's register and the firmware copies it
  (`setTime(const int seconds)`).
- **Two `short` compares kept apart, the constant loaded before the field** (`mov.w @r2,r2` through a hoisted
  address): the fields are `unsigned short` read through inline getters and compared with the plain constant
  (`getVendor() == 0xd901`); plain member reads fold both tests into one `mov.l`.
- **An address held in an argument register (r5, r6) with no visible use for it**: it is an argument of the next
  call that the decompiler dropped. `&status` kept in r5 up to a virtual call means the call takes it
  (`listener->updateStatus(status)`); read the registers live at each `jsr` before trusting a decompiled argument list.
- **A member base formed early and the stored value read back through it** (`mov r10,r3; add #56,r3` before the
  flag, `mov.l @(r0,r3),r1` for the trace after the store): store through the data object's setter and read through
  its `const int &` getter (`m_data.setPhoneActivity(a || b); trace.info(.., m_data.getPhoneActivity())`). A getter
  returning by value or a direct member read forwards the stored register instead.
- **A member just stored from a call's result is loaded again from memory, one arm through `@(r0,rS)` and the other
  through a fresh `this + K` base**: both arms convert the object to a listener base with a null check (`tst rS,rS;
  bf.s; add; mov #0`), and that check's label ends the cse path, so nothing is forwarded. Convert through a static
  inline helper taking the derived pointer (`m_proxy->addListener(id, listenerOf(this))`); a `self` local gets the
  check but keeps the forwarding (`setTelephonyNotification`).
- **An argument's load placed before a null-checked base conversion** (`mov.w @r8,r1; tst rS,rS; ..; bf.s; extu.b
  r1,r4`): the value went into a local of the parameter's type first (`unsigned char instance = device.m_fblock;
  create(instance, listenerOf(this), 0)`). A state read ahead of a list address (`mov.l @(r0,r1),r0` before `add
  r1,r12`) is the proxy getter `getDevices(int &state)`, which stores the state before it returns the list.
- **A destructor that computes a base's address again for the base destructor call** (`mov r9,r4; add #20,r4`
  where ours keeps `this + 20` in a saved register from the vtable store): the body converts `this` to a base
  through a null-checked conversion (`static inline Base *subSystemOf(Derived *self) { return self; }`). The test
  is still there in cse1 and ends its path, and goes away afterwards. `static_cast<Base *>(this)` has no test.
- **Two tests joined as `movt r2; ..; movt r1; tst r1,r2`**: two `int` flags and a bitwise and (`int valid = validity
  == 2; int ready = available == 1; if (valid & ready)`). `&&` branches, `(a == 2) & (b == 1)` adds `and; extu.b`.
- **Two loops whose counters share one register, with `extu.b` of the increment ahead of the stack pop**: one
  function-scope counter (`unsigned char i;`) and `i = 1; while (i <= count()) { ...; i++; }` twice. A counter per
  `for` gets two registers and pops first.
- A destructor parked as C with pinned registers is worth writing as the real class: bases with the right vtable slot
  counts and the body as plain member calls gave both `D1` and `D0` at once (`usb/CSGMicrophone_dtor.cc`).
- **`if (a->x && flag)` with an `int` local as the last operand** folds to `negc; negc; and; extu.b; tst` (no short
  circuit, the local is a simple operand). When the firmware branches on it (`tst r10,r10; bt`), the flag went through
  an inline function that returns it (`static inline int hasNetwork(int mode) { return mode; }`); a helper returning
  `mode != 0` leaves `negc; tst`.
- **An offset kept in a saved register and a member reached with a second small add** (`mov.w .L,r8` ... `add r8,r5;
  add #124,r5`, where a direct `a->b.c` folds both into one pool constant): the sub-object and its member came
  through inline getters (`m_phone->getDriverStub().getInfo()`), and the same sub-object is the `this` of a call
  nearby. A single use still folds to one constant (combine), so the first read of the same member may look direct.
- **A null-tested pointer in r1 with its field offset loaded to r0 afterwards** (`mov.l @(r0,r4),r1; tst r1,r1; bt;
  mov.w .L,r0; mov.l @(r0,r1),r1`, ours pointer in r0 and `add #90,r1` on a constant that was at hand): the pointer is
  a named local (`T *fsm = m_phone->getCallListFSM(); if (fsm && fsm->flag)`), not the member read twice.
- **A flag set between a call and a temporary's destructor and tested after it without `extu.b`** (`mov #0,r11` in
  the call's slot, `mov #1,r11`, destructor, `tst r11,r11`): an `int` local holds the condition (`int missing = a ==
  CHBString(text) && state == 2; if (missing)`); the condition straight in the `if` keeps a `bool` and extends it.
- **`tst r0,r0; bt` between `operator new` and the constructor call** is `-fcheck-new` on the file, not a test in the
  source; the flag changes nothing else in a file without `new`.
- **A member read as `mov.w .L,r0; mov.l @(r0,rN),r0` where ours splits the offset (`add #124,r1; mov.l @(12,r1)`)**:
  the read went through an inline getter that returns a reference (`getNetworkType() == 2`, `const int &`). The same
  getter form keeps a sub-object's address in a saved register for a run of member copies (`getIdentity().m_imsi`).
- **Firmware keeps a call address in a callee-saved register across two calls and loads a small constant twice (`mov #1,r2` ...
  `mov #1,r0`), ours keeps the constant and loads the address twice:** at `-Os` every block counts the same, so two pseudos with
  the same number of uses are ranked by live length alone (the `lreg` dump: `used 3 times across 44 insns`), shorter first. The
  constant was a local declared at the top of the block (`unsigned reasonSpan = 1;` before the references), which makes it live
  longer than the address. Either compare may then be written plainly, cse joins it to the local
  (`mme/CPMMEPlayerPresCtrl_playbackUpdate.cc`).
- **`mov.w K,r7; add r2,r7` once and then `@(36,r7)`, `@(40,r7)` beside r0-indexed loads from the same object:** a reference to a
  member struct taken first (`const SFolderStoreStatus &status = store->status();`) with plain member reads through it; the
  r0-indexed ones go through accessors returning `const T &`. A value loaded before the first test of an `&&` and copied to `r0`
  after it (`bf.s L; mov.l @(40,r7),r3; mov r3,r0; cmp/eq #2,r0`) is a local read before the `if`, with the other operand read
  inside the condition (`mme/CPMMEPlayerFolderCtrl_mediaStoreUpdate.cc`).
- **A local's members addressed off a kept register (`mov r14,r11; add #56,r11` ... `mov.l r0,@(16,r11)`) where ours builds
  `r14+64` for each store:** the stores go through a reference to the local (`CPlaylistEntry &track = entry;`). Inline setters
  do not give it, the inliner folds `this` back into the local. Members within reach of `r14` (`@(56,r14)`) still come out direct.
- **Loop entry test against a spilled variable that is only known to be zero (`mov.l @(r0,r14),r2; cmp/ge r1,r2`) and the index
  start (`mov #0,r9`) in its delay slot:** no extra test in the source. cse names the loop's own `i < n` entry test after the
  oldest register holding 0, here an earlier `count = 0` (`mme/CPMMEPlayerFolderCtrl_folderRows.cc`).
- **A result built in `r0` right after `cmp/eq #1,r0` on the value it replaces (`bf.s L; cmp/eq #2,r0; bra M; mov #32,r0`):** one
  variable holds both (`int flags = rowInt(row, 2); if (flags == 1) flags = 0x20; else flags = flags == 2 ? 0x40 : 0;`). With a
  second variable the result lands in `r1` and the constant is preloaded before the branch.
- **Varargs call whose arguments are loaded only as they are pushed (`mov r0,r11` kept, then `mov.l @(16,r11),r1` between the
  pushes):** each argument comes from its own reference local declared in argument order before the call
  (`const CPlaylistEntry &typeEntry = path[i];` ... `trace.debug(fmt, typeEntry.type, ...)`). `path[i].type` in the argument
  list or an inline getter loads the value at once into a register.
- **`mov.l @rN,r2` for a member container's count through the saved address that was passed to its own method:** the inline
  `size()` of the member (`m_path.size()`), whose `this` cse shares with the earlier call. `m_path.count` reads through the
  canonical far base of the outer object instead.
- **One vtable load ahead of a branch, used by a virtual call in each arm (`bt.s L; mov.l @r11,r3` ... `add #64,r3`):** gcse
  hoists the load only when the member stores in the arms provably miss it, and that needs the virtuals declared in the
  class of `this` itself. Called through the base class's declaration alone, the vptr MEM carries no path from the derived
  record, the store before each call kills it and every arm reloads. Redeclare the overrides in the derived class.
- **`add #64,rV` on the vtable pointer scheduled before the load of an argument value:** the argument is a temporary built in
  the call (`selectRoot((long long)(unsigned)m_medium.m_mediaID)`); the callee address is expanded before register
  arguments. A named local for the value is computed first.
- **`tst r0,r0; bf.s L; mov.l @(24,r12),r1; mov #4,r3; or r3,r1; L: mov.l r1,@(24,r12)` after a call (member read in the
  delay slot, one store at the join):** the call result and the member each in a local, in that order
  (`int synced = rowInt(row, 6); int flags = track.flags; if (synced == 0) flags |= 4; track.flags = flags;`).
  `if (rowInt(row, 6) == 0) track.flags |= 4;` loads and stores inside the branch with `or #4,r0`.
- **`a && b` stays a branch chain (`tst a; bt.s L; ...; tst b; bt L; mov #1,r3; L: store`) instead of `negc; negc; and`:** fold
  turns `&&` of two simple compares into `&` only when the right operand is a non-addressable decl. A by-value
  parameter whose address is taken earlier in the function (`const int &isSelected = selected;`) is not simple, so
  `m_flag = selectAll != 0 && isSelected != 0;` keeps the jumps, with the member address computed first and the 0 preset.
  Taking the address later in the function is too late: the flag is set while parsing.
- **An inline function or statement expression among call arguments is expanded before argument 0:** its body lands ahead
  of the `this` address of the call.
- **Flag or-ed in on a condition, which arm is the default:** `x | (c ? 0 : K)` loads `x`, jumps on `c` and ors after
  the jump; `x | (c ? K : 0)` computes `x | K` first, jumps on `c` and reloads `x` on the other path. With the test the
  other way round (`bt.s` on a zero call result where ours has `bf.s`) the source compares with zero:
  `flags | (v.toInt() == 0 ? 4 : 0)`, `entry.flags |= v.toInt() == 0 ? 0 : 2;`. `if (c) f |= K;` on a local copy keeps
  one register for the value before and after instead.
- **Two long-lived pointers in swapped callee-saved registers:** read the `.lreg` dump (`Register N used R times across
  L insns`) before trying shapes. With `-Os` global orders by `floor_log2(R) * R * 1000 / L`, so two pseudos can be within
  one instruction of each other; then only a change that adds or drops a pseudo instruction or a reference on one side
  can flip them, and renaming or reordering locals cannot. The diff does not show the value of a pooled `mov.w` offset:
  a wrong member offset only shows in `clscheck`.
- **A 64-bit value loaded into scratch registers and then copied to two word arguments (`mov.l @(20,r8),r2;
  mov.l @(24,r8),r3; mov r2,r5; mov r3,r6`):** the callee takes two words and the source copies an 8-byte struct of two
  ints first (`SWorkerId id = event->m_id; notify(id.low, id.high);`). The copy is one DImode pseudo with two uses,
  which combine cannot merge into the argument moves. A `long long` split with `id` and `id >> 32` gives the same
  registers but leaves a `nop` from the dead upper half of the shift.
- **Far conditional branch with a filled slot (`bt.s L; mov r14,r4; bra far; nop`) where ours has `bt L; bra far; nop`
  and the `mov r14,r4` behind `L`:** the test is a `bool` local (`bool isValid = m_model->mediaState == 2;
  if (isValid)`) or an inline predicate. A direct `if (x == 2)` leaves the slot unfilled with the same instructions
  otherwise (probably the `==` branch prediction, 29% taken in the dump; not verified in the delay slot pass).
- A store to one local struct scheduled between the field loads of another local object, where ours keeps it before or
  behind all of them: the loads went through inline accessors (`rect.x()`), so their address is `this`-based and may alias
  the store even with `-fno-strict-aliasing`. Reading the members directly (`rect.m_x`) names the variable and lets the
  store move freely (`CVideoControlInterface::setFeatureAtVP`). `-fstrict-aliasing` fixes the same spot and breaks others.
- `tst rA,rB` on two null tests (`negc; negc; tst`) with no `and`/`extu.b`: the tests were stored in `int` locals first
  (`int a = p != 0; int b = q != 0; if (a & b)`); `(p != 0) & (q != 0)` converts the result to `bool`.
- A call through `r3` with a pointer kept in `r7` across it is a struct assignment of 12 bytes (`__movstrSI12_i4`), not a
  function: write `a = b` and bind the helper's name in `asmtree-syms`.
- A constructor whose byte members are zeroed from the same register as the `int` members, with `mov r15,r14` scheduled
  between the two byte stores: the bytes are member objects with an inline constructor (`struct Flag { bool v; Flag() :
  v(false) {} }`), not plain `bool` members in the initialiser list.
- **A loop condition `i < n && !found` that tests with two branches**: `found` is a `bool`. With an `int` flag GCC merges the two tests into `xor #1`/`movt`/`and`/`tst` and one branch (`CVideoManagementDevCtrlConfig::getInOutMappingTableRow`).
- **A member load scheduled before the first branch of a two-branch `a && b`** (`tst rA,rA; mov.l @(d,rB),r0; bf.s;
  ...; cmp/eq #2,r0`), where ours loads it after the branch or merges the two tests into `movt`/`and`: `b`'s operand
  is a local read before the `if`, and the test of it goes through an inline helper (`a == 0 && isValid(status)`). A
  plain `status == 2` there is merged by fold; the member spelled in the condition is loaded after the branch
  (MMI3GApplication `CGTelCallHandler::handleResolveEvent`).
- **A `for` loop's counter and a value read inside the loop in each other's callee-saved registers**, all else equal:
  the counter is declared and zeroed at function scope ahead of the count (`unsigned char i = 0; unsigned char count
  = ...; for (; i < count; i++)`), not in the `for` header (MMI3GApplication `CPBTCallHandler::onCallInfo`).
- **A search loop's "found" block kept inside the loop** (`bt.s next; tst rI,rI; mov #1,rF; bra end; ...; next: bf
  loop`), where ours moves it behind the loop: with `break`, `return` or `goto` the block is a loop exit and is
  predicted cold. The original sets a `bool found` and tests it first in the condition, `do { ... if (hit) { found =
  true; out = i; } } while (!found && i != 0); if (!found) trace(...)`; jump threading then removes both flag tests.
  An `int` flag or `i != 0 && !found` leaves a test behind (MMI3GApplication `findLastActiveViewport`).
- **A constructor written with raw `this + N` pointers that keeps its sub-object pointers in the wrong registers**:
  write the class instead, with its base classes (one per base constructor call, each with the virtual count the
  vtable literal offsets give) and member objects in the initialiser list. A null-checked `p ? p + N : 0` argument is
  the implicit upcast of a returned derived pointer to a non-first base (MMI3GApplication
  `CVideoManagementDevCtrl::CVideoManagementDevCtrl`, equal on the first build after a parked raw form).
- **Outgoing stack space allocated before a call nested in the argument list** (`add #-4,r15` at the top, then the
  nested `jsr`, where ours calls first and adjusts after): the argument holding the nested call contains no inlined
  function. An inline getter inside it (`name(proxy->state(24))`) is a language tree code, which makes GCC evaluate
  that argument ahead of the argument block; plain member access (`name(proxy->m_states[24])`) leaves the call to be
  expanded after the allocation. Values the other arguments need ahead of that call (`mov.l @r8,r9` in its delay
  slot) are locals or references bound before the statement (MMI3GApplication
  `CBTelephonyNotificationConsumer::processEvent`).
- **A later block's temporaries in new stack slots although an earlier block's are free** (frame 8 bytes larger than
  ours, only the last `else` addressing the top): a class in the freed block has a `const` or reference member. GCC never
  reuses a slot whose type has a readonly field, and combined slots keep that type (`CHBSqlStatement` with
  `CHBSqlDatabase &m_database`).
- `if ((a < 0) & (b < 0))` as `shld #-31` on both and `tst` without `extu.b`: the two comparisons sit in `int` locals.
- `f(i + 1, list[i])` against `const T &value = list[i]; f(i + 1, value);`: the named reference moves the stack push after the
  function address load and the loop increment into the call's delay slot.
- **A loop count or index spilled to the frame while a callee's address sits in a call-saved register**: the index is
  declared before the count (`unsigned i = 0; unsigned size = count(list); for (; i < size && ok; i++)`). Swap the
  declaration order of index, count and flags before trying anything else: it alone decides which of them get registers.
- A zero kept in a register from the top of the function and stored into several locals is an error or result variable
  declared early (`int code = 0;`) and assigned much later.
- `movt; tst` with both arms' common work ahead of the branch: a `bool` local for the test (`bool isUnsigned = type == 4;`).
- **`tst; subc rN,rN; add #1` for a 1/0 argument** where `x ? 1 : 0` gives `mov #-1; negc`: the two values were
  locals (`int on = 1; int off = 0; f(x ? on : off)`), so the branch is only converted after constant propagation
  (MMI3GApplication `CHBSqlDatabase::configure`).
- **`memcpy(dst + n, src + n, 8)` that computes `index + base` where an `operator=` calling `memcpy` gives `base + index`**: the
  element has no copy assignment of its own; GCC's implicit one for a small struct with an anonymous union is that call.
  The same holds for a one-word element copied by `mov.l`: drop the hand-written `operator=`.
- **`mov r14,rN; add #off,rN` once and `rN` reused for a stack object passed twice**, ours recomputes the address: the class
  has an empty inline destructor.
- **`(x >> 7) & 0xffff` folded into `shld #9; shlr16`** although the firmware keeps `shld #-7`: quotient and remainder come
  from `x / 400u` and `x %= 400`, not from a stored count multiplied back.
- A stack argument copied to a local slot at entry, or an argument's register copy that comes later than expected, can be a
  by-value parameter declared `const` (`const int size`, `const char delimiter`). The mangled name does not show it, so only
  the definition has to change. Try `const` on every by-value parameter before parking a registers-only difference.
- The reverse, a stack argument that is only copied in our build, went away with `const T *` in place of `const T &`.
- `movt; xor #1` stored without `extu.b` is `!isEmpty(x)` with an inline predicate returning `int`; a `bool` one adds `extu.b`.
- `char last = *end; text = ++end;` keeps the post-increment load; `*end++ != 0; text = end;` folds to `text = end + 1`.
- Two pointers advanced together (`from++; i++;` against `i++; from++;`) decide which scratch registers the loop gets.
- A callee loaded into `r0` returns a value; `r1` means `void`.
- **Early addresses kept in the frame and passed to later calls in our build, recomputed as `this + offset` in the firmware**
  (long constructors): cse1 lost its table in between. It does so after 1000 insns and at a loop's end. To find the
  place, put a one-pass loop, `({ for (int i = 0; i < 1; ++i) { } 0; })`, in each member initialiser in turn; then give the
  matching one a source form, such as an inline helper that computes the initial value in a one-pass loop. An empty asm
  is no substitute: it empties the table in cse2 as well. A loop inside a member's own constructor moves the member's
  address ahead of the loop and gives other registers.
- A loop written out twice forms an argument address as `mov r14,r4; add #24,r4`; the same loop from an inline helper called
  twice gives `mov #24,r4; add r14,r4`.
- **Before searching registers, check which object each call gets** (`r4` against the stack layout): a `query.find()` written as
  `text.find()` or a temporary that dies before the next call looks like a register difference in a long diff.
- A register that holds 0 early and another variable's value later is that variable with an initial value (`int code = 0;`).
- **A constant used where ours uses an equal copy**: the original reads the variable again later (`if (j == next)` for
  `if (j == 0)`), which keeps it alive.
- An error block placed between the parts of the success branch: a flag set to a constant in both branches and tested
  afterwards. Jump threading removes the test, and the block before it moves down.
- A branch on a flag that is always false (`if (begun && ...) ... else if`) ends cse's block like a loop does and leaves no code.
- `subc; add #1; neg; and` for a clamp is an inline predicate with two `return`s; a plain `if` gives `subc; not; and`.
- A delay slot filled from the fall-through where ours takes the target's instruction: `__builtin_expect` on the condition.
- An empty asm counts as two bytes when GCC places a constant pool. If the pool moves by one instruction, put the asm
  after the pool, for instance in the loop's increment.
- A constructor or wrapper with a plain last call where ours has a tail call: `-fno-optimize-sibling-calls` for that file.
- Several narrow by-value parameters passed on by reference, the first reloaded from its slot and the others kept in a
  register across a call: declare the parameters `const` (the slot is then unchanging, so cse keeps the value).
- cc1plus 3.4 crashing on a `_ZThn...` thunk: reorder the functions (the thunk's target after a plain method).
- A destructor that unregisters `this` several times and recomputes `this + n` instead of keeping it in a slot: give each call its
  own block with a `self` copy (`{ C *self = this; proxy->remove(id, self); }`), as a macro would. One `self` for all is not enough.
- **Message classes with 20 to 40 members**: the proxy message handler, value copy constructor (every member default-
  constructed, then assigned in the body), stream constructor, reader and writer of one class share one offset table, so generate
  all of them from it (MMI3GApplication `CSNCNav*Proxy_events.cc`, `CSNCNav*Data_*.cc`). `jsr @r0` marks a callee returning a value.

- An `add #-4,r15` ... `add #4,r15` pair with nothing stored in between is an empty local object with an inline
  constructor and destructor (a compiled-out trace scope); `add #-8,r15` is one whose member stores were dead.
- A comparison that must not reuse its constant later in the function (`cmp/eq #2` followed by a fresh `mov #2`) is an inline
  `bool` helper (`isReady()`); written out, cse keeps the compared register as that constant.
- An inline helper returning `int` and one returning `bool` give different code when tested: a leftover
  `mov #1,rN; tst rN,rN` means the original returned `int`.
- A callee called through r0 (`jsr @r0`) returns a value even when the caller drops it; `void` callees go through r1.
- **A pointer or stack parameter that is copied to another register or stack slot where ours is changed in place or used where it
  lies**: the parameter itself is `const` (`T *const name`). GCC never reuses the register of an unchanging value, so
  `mov r9,r2; add #64,r2` stays instead of `add #64,r9`. Try this on every such difference before anything else.
- **Vertices, directions and matrices are arrays** (`float m_coordinates[3]`, `float quad[4][3]`): stores through named members get
  reordered, stores through elements keep the source order and the running address.
- `mov r4,r0` at the start with the last accesses through it: the function returns `*this`.
- A dead 8-byte stack slot: a small object whose stores were deleted, usually a point or size passed by value to an inline.
- A second induction variable for the same index: write the element expression out twice (`m_items[i].isA() || m_items[i].isB()`)
  instead of binding a reference to the element.
- **A test helper with several `||` or `&&` returns `int`** when no 0/1 is built; written into the caller's condition instead, the
  address of a member it compares gets shared with later code.
- `a && (b && c())`: the brackets keep GCC from folding the tests of `a` and `b` into one `and`.
- A point, size or colour class lives in memory from its declaration when it has its own copy constructor or a `char[4]` member; a
  trivially copied one or one with an `unsigned` member gets its stack slot late. Wrong slot order: change that.
- Fields stored in descending order before the rest are assigned in the constructor's body, not in its initialiser list.
- `add #N,r15` after the last call: that call sits in an inlined function or a nested scope.
- A `short` passed by `const short &` to an inline leaves a stack temporary; two neighbouring words in r6/r7 are one `long long`.
- An unused 4-byte slot behind a trace object is an empty scope object.
- "Internal compiler error" on the first function of a file: a virtual of a secondary base (with a thunk) cannot come first.
- After a header change compile every file that includes it: `clscheck.py` prints neither `differs` nor `match` for a compile error.
- **A member reloaded after `floorf` where ours keeps its value**: GCC knows `floorf` has no side effects. `-fno-builtin-floorf`
  makes it an ordinary call.
- **A null check the original keeps but ours folds, loads of a local that ours knows to be 0, or a spilled outer copy
  where ours uses the inner one**: cse in the original forgot what it knew, because it follows at most 10 taken jumps from the block that set
  the value. Count the checks in between: the original has more conditions than its code shows, folded later. Add foldable
  tests to the chain (`else if (*list == 0 || list[i] == 0)`, `i` still 0) and sweep which and how many; with two of them
  SSSProcess `dsrenroll/DSR_GetTEPPhonetic.c` matched. `delete_null_pointer_checks` removes a repeated test of the same
  pointer before cse, so that one does not count.
- **Which pseudo a copy leaves behind**: after `p = entry;` cse uses the name whose last use is later and outside the block. If the
  original keeps the other one, assign `p` only in the arm that needs it (`if (entry < end) p = entry + size; else p = entry;`).
- **Order of an inlined helper's locals**: spill slots follow pseudo numbers, so they give the declaration order of parameters and
  locals; the stores of the initial zeros give the order of the address-taken ones.
- **An assignment inside a condition keeps two tests apart**: `a != (n = x / size) * size || n != 2` gives two branches where `n`
  set beforehand gives an `or`.
- **A loop entered with `bra` to its bottom test, no copy of the test at the top**: the condition is an inline predicate.
- **GCC 3.4 `-O0` frames**: locals take slots in declaration order, a block's scalars reuse freed slots newest first, and
  temporaries come after all variables. `mov.l @..,r1; mov r1,r0` at the end is one `return var;`, a value straight in r0 is one of
  several returns.
- **`mov r9,r12` with one use of r12 left, though r12 should have gone to a busier variable**: the copy had more uses at
  allocation time; `cprop_hardreg_forward` turned them back into r9 and stopped only at a label with two predecessors. Give the
  copy its uses back: two error arms with the same message, cross-jumped later, instead of one `a == 0 || b == 0` (SSSProcess
  `dsrenroll/DSR_CheckConsistency.c`, 414 to 104).
- **A block of zero stores from one reload register whose own spill store is missing**: the first local set to 0 is a spilled one that is
  overwritten before it is read (`enroll = 0; resp = 0; ... ret = 0;`). An equal zero in a second register marks the next such
  local, there a loop counter with `= 0` in its declaration.
- **`movt rN` stored as a zero right after a null check**: an inlined helper tests the same pointer again as `p == 0 || q == 0`. The
  test folds, but its flag register stays behind as a known 0 and later zero stores use it.
- **`xor #1` with `movt; and` for `ret == 0 && !done`, ours `or`**: the source compares `done != 1`; `done == 0` and `!done` merge
  into `(ret | done) == 0` (SSSProcess `audiomatrix/AmxSvcComp_Init.c`, both).
- **`tst r0,r0; subc r1,r1; add #1,r1` for a flag passed to a variadic call**: `isX() ? 1 : 0` with `isX()` declared `bool`; with an
  `int` getter every spelling gives `negc`.
- `mov.l @rN` for the count of a member list, and the list address kept in a register over the loop: an inline `count()` on the
  list class instead of `m_list.m_count`.
- **Two arms of an `if` whose by-value `CHBString` copies sit in different stack slots**: one conditional expression,
  `insert ? s->a(id, path) : s->b(id, path);`; two statements reuse one slot.
- **A value stored twice after a call**: the firmware's `r0` store in a delay slot can belong to the previous
  call (`first = f(id, 1); last = f(id, 3);`), read the slots before assuming one value stored twice.
- **`tst; subc; add #1` for an `int` flag in a variadic argument**: `(m_x || false) ? 1 : 0`; the plain `m_x ? 1 : 0` and `1 - (m_x == 0)` differ.
- **`mov.l rN,@(0,rB)` with `rB = this + 188` and the next stores at `@(4..,rB)`**: plain members of the class itself, not a nested
  struct with its own constructor (that gives `@rB`).
- **Stack argument space (`add #-4,r15`) reserved before a local object's constructor call**: the object is a temporary in the argument
  list (`send(CList(), 0, 0, 0)`).
- **`mov r0,r2; mov.l @r2,r5` with the vtable loaded in between**: the argument is bound to a `const T &` local before the virtual call.
- **A member at the end of a class gets no destructor call although its base has a vtable**: the class has no virtual destructor (check the
  vtable's first two slots), so declare its virtual functions only.
- **A diff in secondary vtable addresses only (`add`/literal off by a multiple of 4)**: count the slots of every base's vtable from the
  firmware and declare them all, the callbacks of an action interface included.
- **`this + K` pointer in the first callee-saved register, the function addresses after it in reverse order**: the
  original's pointer has one reference more than ours at allocation (log2 of 16 against 15 in the priority). An
  inline member that forwards a reference parameter (`void addRule(const T &r) { m_rules.append(r); }`) gives it.
- **A conversion of `this` to a secondary base that separates a null test of a member from its use**: `T *self =
  this; Base *base = self; m_x->remove(base);` in the `else` arm ends the cse block before `m_x` is read again, so the
  test and the use each load it.
- **Library results in one shared local**: when only which callee-saved registers hold a call result and a pointer
  differs, assign every library call's result to the same `int result` and test that, also for the calls whose result
  is never used again (`requestDeviceDetails`: topology and detach in it too, 29 to 0).
- **An initialiser that is stored before a branch with the tested value still in `r0`** (`mov r0,r9; tst r0,r0; mov #0,r1;
  bt.s; mov.l r1,@slot`) stands after the `if (result) return;` in the source; if-conversion moved it up.
- **A data class with a hundred members whose constructor or copy sits inline in one function**: declare the fields flat in
  the class. An implicit constructor of a base or member aggregate that large is called, not inlined. A copy that
  first default-constructs every member is a copy constructor with `m_x = other.m_x;` per field in its body.
- **Large attribute switches (stub senders, proxy handlers)**: the base and displacement split of the member address depends on
  the accessor. Senders match with `message->data().m_x = x();`, handlers with `m_x = message.data().x();`; a
  `message.data()` that every case repeats is hoisted in front of the table jump.
- **An argument that contains a call, with the other arguments loaded after it**: evaluate it into a local first.
- **A register permutation over a whole function with several loops** (GCC 3.4): one function-scope `int i;` shared by the loops.
- `mov #1,rA; bt.s; and rA,rB; mov #0,rB` after a status test: `if (get()) isOk &= true; else isOk = false;` with an int getter.
- `add #off,rA; mov.l @(r0,...)` split in two for a member of a member object: the inline accessor of the inner object. One
  offset for both is direct access, `m_checker.m_isEnabled`.
- An assignment from a member of a call's result that computes the destination first: name the source,
  `const CHBString &path = list.at(i).m_path; m_path = path;`.
- GCC 3.4 crashes on a `_ZThn...` thunk when the virtual function is the first in the file; put a non-virtual one before it.
- Struct locals of disjoint scopes get separate stack slots; one slot means one variable at function scope that is cleared.
- `tst; negc` accumulating a bit field is `x = (x | bit) != 0`; `x = x || bit` branches.
- Two callee-saved registers swapped in a large function are a near tie in allocation priority (references over live
  length), and the cause can be far away: a clamp written out in place where the original called an inline helper has
  fewer pre-allocation insns, which shortens one range more than the other. Pad the ranges with `asm volatile("")` to
  find which stretch is too short, then look for helpers there.
- `return -1` marks its branch as a predicted-cold negative return and moves the block to the end of the function;
  `r = -1; break; ... return r;` leaves it in place.
- A constant loaded in the prologue and stored blocks later is a variable that starts with it and is assigned again
  further down (`int rc = 0; ... ccb->scsi_status = 0; ... rc = transfer();`): cse stores the variable's register. With
  a single assignment GCC moves the load next to its use.
- Stores through a hardware or protocol struct are scheduled and allocated differently from the same bytes through a
  `uint8_t *`: use the struct, with `__attribute__((packed))` when a word is written byte by byte.
- Error exits that share one block, with the conditional branch to it chosen as the likely one, can be `return -1` in
  an inline helper whose result the caller tests (`if (parse_args(argc, argv) < 0) usage`); a `goto` there is even.
  Two `if (...) return -1;` in a row also reload a global's address that one `||` chain would keep in a register.
- **The address of a member computed after an argument temporary** (`m_queue.append(CNavRequest(...))` loads the queue's
  address last): the call goes through an inline member helper, `void appendRequest(const CNavRequest &r) { m_queue.append(r); }`
  (`nav/CGNavRTX_requests.cc`).
- **Large member offsets taken from `this` instead of a sub-object's base**: attributes that a message keeps in a nested struct
  can be direct members of the stub class; nesting them adds a second base register to its constructor and destructor
  (`nav/CGNavAppStub_ctor.cc`).
- **The same constructor address in one register for two sub-objects**: both are members. A base and a member of one class call
  the C2 and C1 symbols, which GCC loads separately.
- **A redundant outer test around a counted loop** (`if (cond && list.count() > 0) { ... while (list.count() > 0) ...`) gives the
  list a second pointer register (`nav/CNavRequestQueue.cc`).
- **Base subobject recomputed for its destructor** (`mov rT,r4; add #20,r4` although the vptr was stored at `this + 20`), no branch
  in the body: pass `T *self = this;` to exactly one of the calls that take a base pointer. Its null-checked upcast ends the
  first cse path; two of them, or plain `this` everywhere, keep the address in a register.
- A parked function that differs in register reuse of one pointer (`@rN+` walk, one address stepped from another) deserves a sweep
  of single flags before more source variants: `-fno-regmove` on the function alone in a file matched two here, and
  `-fno-if-conversion` one whose constants sit behind branches where ours has `movt`.
- `i = 0` of a loop in the delay slot of the test around it, where ours has the return value: `__builtin_expect(test, 1)`.
- Calls as arguments belong inline in the call: the stack argument's `add #-4,r15` then comes before them, with locals after.
- A `void` function whose last call is not a tail call and that calls into `this + N` first is a constructor.
- A copy constructor that default-constructs every member and then assigns them is `{ *this = other; }`. An array member turns the
  assignment into `memcpy`; separate members do not.
- A last logging call wrapped in `do { } while (0)` keeps the final `add #N,r15` ahead of the return value.
- Zero in a register of its own next to literal zeros: a local declared at function scope (`int first = 0;` before the `switch`).
- Stack locals zeroed from a fresh `mov #0,r0` where ours stores a callee-saved register that is already 0: initialise the register
  variable after them. Reload reuses any register it finds holding the constant, and sched2 still moves the `mov #0` to the top.
- **`const` on parameters and pointer globals changes the code**: a parameter declared `const` at the top level (`T *const p`, `const int n`)
  is a read-only pseudo with its own stack slot, which moves spills and register order. `extern T *const g` makes the load independent
  of the register pushes, so it is scheduled above the end of the prologue. Try both before permuting declarations.
- Only the delay slot of a branch differs (ours takes the instruction from the branch target): the original predicts the branch the
  other way. `__builtin_expect` on that test, or `-fno-guess-branch-probability`.
- A constant used both as a size and as a frame offset is loaded twice with `-fno-rerun-cse-after-loop`. The same flag gives
  `movt; neg; add #0` for `if (x != 0) return 0; return -1;`.
- An `add #n,r15` kept in front of the epilogue: the body is inside `do { ... break; ... } while (0)`.
- `(!isLoaded & (ticks > 0)) && !isCancelled` in the guard and in the loop: `ticks` is known in the guard, which leaves an
  unfolded `xor #1; and #1; tst`.
- A flag declared after the call it follows (`int file = open(); bool written = false;`) is set in a delay slot and can reuse the register
  of the dying `this`.
- **Stack slots of class locals**: a small plain class goes to the stack after the other scopes' integers, a `volatile` one at its
  declaration, and one with a declared copy constructor or destructor reuses freed slots.
- A virtual conversion operator on a local object is called through the constant vtable address, a virtual method directly.
- A literal zero argument kept in a saved register that is set just before an earlier call: the result variable is preset
  (`int isSent = 0; ... isSent = send(..., 0, ..., 0);`) and cse shares its register.
- Registers of fields stored and then traced: assign them in the order of the trace arguments.

- **All compares up front (`tst; bt body; cmp/eq #9; bf default; bra nine`) against one compare per arm**: the first is
  `switch (err) { case 0: case 9: default: }`, the second `if / else if`.
- **`clrt` and `movt rN` for a stored 0**: the source stores a comparison that is known false on that path
  (`*created = ret == 0;` in the failing arm). A literal 0 takes the zero register; a compare equal to the guard just above reuses
  its T bit.
- **A jump that lands on a later `if (ret == 1)` test instead of being threaded past it**: that `if` stands after the whole
  `if / else` of the failing call, not inside its `else` arm.
- **Where the shared `Send(...); ret = 9; done = 1;` tail sits** tells which arm comes last in the source: the tail is the last arm's
  copy (`if (inst != 0) { ... } else { Send(no instance); ... }`).
- **`tst r0,r0` after `realloc` with the store only on success**: `grown = realloc(p, n); if (grown == 0) ... else { p = grown; }`.
  `p = realloc(p, n)` stores first and tests the stored register.
- **A member read back from memory right after the call that set it**: `(inst->name = calloc(n, 1), inst->name == 0)` or two
  statements; `(inst->name = calloc(n, 1)) == 0` tests r0.
- **A hill-climb over adjacent statement swaps and declaration moves** (score = aligned instruction differences) is worth one
  run on a first draft of a large function with inlined helpers: SSSProcess `SaopChain_Create` went from 493 to 363 and
  `prompterThread` from 184 to 148 in a few minutes. It does not move a pseudo into another register class, so it stalls where
  the left-over is a spill decision.
- A test on a value just set (`r = c ? 0 : -5; if (!r)`) is threaded away unless another statement, such as the loop index's `i = 0`,
  stands between the two.
- Block-mode locals (arrays, structs, objects with a vtable) take the frame in declaration order, address-taken scalars come after them: an
  object at the start of the frame that has no visible data probably has a virtual function.
- C, not C++: `tst r1,r2` on two `movt`/`negc` flags (`a && b` on comparisons) has no `extu.b` in C, C++ adds one because its comparisons are
  `bool`. Trace strings with C-style function names (`tmc_most_decoder_get_location`) point the same way.
- `const` parameters (`T *const x, const int y`) are never overwritten: a last use through a copy (`mov r9,r0; shld; and #1,r0`,
  `mov r10,r1; add #64,r1`) where ours works in place means the parameter was `const`.
- A character used as `p[i]` in every test, without a variable, is loaded without extension and extended at each comparison (`exts.b`); a `char`
  local is extended at the load.
- `x & BIT` in a condition folds to a shift and `and #1`, bitfield tests too; `mov.l mask; tst r1,r2` comes from an inline helper that takes
  the flag (`int hasFlag(const H *const h, const unsigned flag) { return h->m_flags & flag; }`).
- Three `movt` flags that are then tested by three branches (ours `or`s them) are the arguments of an inline helper with one `return 1` per flag.
- `subc r0,r0; add #1,r0` for `x != 0` is `if (x) flag = 1; else flag = 0;`; `x ? 1 : 0` and `x != 0` give `negc`.
- A pointer declared again in each block (`T *const header = ...`) instead of one function-wide variable changes the registers of short-lived values.
- Two arms calling the same function hoist its address into a saved register; an arm that is also reached by a jump from outside prevents it.
- A statement after a call (`trace(..., h->m_id); pending = 1;`) that lands in the call's delay slot still decides how the arguments are ordered.
- A constant the firmware keeps in a saved register from the prologue on (`mov #0,r10`) is a variable (`int reverse = 0;`) used twice; it stays
  apart from a counter that is also 0 only if the counter is set after the last use.
- An inline helper that gets the array and the index (`f(message, locations, i)`) loads the element after the other arguments; one that gets
  `locations[i]` loads it first.
- No instruction differs but the bytes do: two branches go to a jump instead of its target. `if (f()) return 1;` instead of returning
  the result in the helper.
- Incoming parameters stored to the stack in another order than ours: those that come first are not `const`.
- `a != b || flag` stays two branches when `flag` has its address taken (`&flag` anywhere in the function); it then also lives in its stack slot.
  With a plain `flag` GCC merges the tests (`negc`, `or`). An inline helper with one `return 1` per test is close, but moves the next constant.
- `x = total; x -= a; x -= b;` in steps clobbers the first load and reloads it later; `x = total - a - b` keeps it in a second register.
- A parameter reused for a later result (`reason = f(); reason |= g(); return reason;`) keeps both in one register and lowers its priority; a
  separate `state` variable takes the first saved register.
- `cmp/eq` with the operands in swapped registers: read the second operand into a variable first (`const int count = e->m_count; if (s->m_sent != count)`).
- A value extended into `r5` instead of a scratch register before a call is a hidden second argument.
- `shlr; and #1` and `xor #1; and #1` flags are inline `bool` helpers (`(x & p) != 0`, `(x & p) == 0`) joined with `&&` directly in the `if`.
- Stack objects come first in the frame, in declaration order, when their class has a virtual function or an inline empty destructor.
- `extu.b` between a flag and its `tst` means C++ (`bool`); without it the file is C, where a comparison is an `int`. Check this first: it moves
  every function of the file.
- A stack parameter read from its slot at every use, with `mov.b` for a cast to `unsigned char`, is a plain `int` parameter that is not `const`.
- `mapping->m_mode` passed to a function and used again after the call without a reload: the function is declared `__attribute__((const))`.
- Byte fields compared one at a time with `extu.b` on both sides: `isEqual(int, int)` helpers joined with `&&`. A plain `a.x == b.x && a.y == b.y`
  is merged into one word compare in C.
- `bt.s` over the next test with the delay slot filled from the target: the test is an `if (x == any) ...; else if (...)`, not `x != any && ...`.
- `memcmp` as a builtin is pure, so GCC keeps an array element's address over the call. When the firmware computes it again, add `-fno-builtin-memcmp`.
- `mov.l r1,@r2` with `while (i-- && ...)` compares with -1; the same register for the loop after it means one shared `i`.
- `mov.w @rN` straight from a stack parameter means C++; C loads the word and extends it (`mov.l`, `exts.w`).
- `switch` on a `short`: C++ extends the index with `extu.w` into a register that later switches share, C compares the variable itself.
- `if (((a == X) | (a == Y)) != 0)` gives `movt; movt; or; tst`; `||` in the argument for a `short` parameter gives `exts.w` of the 0/1 value.
- `tst mask` for one bit is a C++ bitfield or an inline helper returning `bits & mask`; a C bitfield shifts first. `(bits >> n) & 1` compared
  with `cmp/eq #1` is an inline helper returning `unsigned`.
- `data && index >= 0 && index < N` gives `negc; and #1; tst`. `int h = 1; if (x == 2) h = 0;` gives `subc; not; and #1`.
- `switch (kind) { case A: case B: return 1; default: return 0; }` gives `cmp/hi; subc; add #1`; a range `if` in a helper gives `cmp/hs`.
- `bf.s end; mov #1,r0; bra end; mov #0,r0` instead of `subc` or `movt`: the `return 0` is shared with other tests. Nest the tests and put one
  `return 0` at the end of the function.
- `if (a ? x > n : x <= n)` compares in each branch without `movt`; `(a && x > n) || (!a && x <= n)` does not.
- The last test before a shared `return 0` jumps over it (`bf.s next`) only if the tests are one condition: `if ((a && b) || (c && d)) return 0;`.
- Two calls that differ in constant arguments and share the code after them assign one index variable (`index = f(7, 1, i)` or `index = f(n, 0, i)`).
- A helper that ends in `if (x == y) return 1; return 0;` threads into the caller's branch; `return x == y;` leaves a `movt`.
- `volatile` on a global stops merging with the sign extension and keeps its store out of the delay slot. A `volatile` lvalue does it for one store.
- `T *const` or `extern const` globals let their loads move between the prologue's pushes.
- A constant argument that is multiplied (`cost(time, length * 42)`) is computed before the inline helper's own test.
- Division by a `short size = 148;` local keeps the call to `__sdivsi3_i4` and leaves `x + size - 1` unfolded.
- Frame slots whose addresses stay in saved registers are output parameters of an inlined finder (`find(link, end, &from, &to)`).
- `-fno-gcse` marks: `mov rN,r3; add #64,r3` again in every block, and loads both branches share that are not moved above the branch. It is a
  setting of the source file, so its neighbours tell.
- `longjmp` declared `noreturn` lets values survive in scratch registers over the call and lets the code after it move.
- `*block++ = i++` with a `short` counter copies the counter and stores after the compare.
- `while ((entry = *slot) != 0)` reads the slot once; a second variable for a later loop over the same type changes who gets the first saved
  register.
- `mov r1,rN` in the loop branch's delay slot is `do { next = b->m_next; b = next; } while (next);`.
- An initialisation right before the loop raises a pointer's priority over one made at the top of the function.
- Every path assigning one result variable puts `mov #0` in delay slots and keeps `add #N,r15` after calls; early returns drop both.
- A search loop inside an outer loop whose exits skip the tests after it: a flag set at every hit (`isHit = 1; break;`), cleared at the top of the
  outer loop, with `if (!isHit) break;` after the inner loop. The constant is known on every edge, so no test of it is left.
- Error results placed behind the success block: `if (f() >= 0) { ...; result = 1; break; } else { result = -1; break; }`.
- **Stack arguments not popped before an unrelated call** (`add #-8,r15` once for several calls, `add #8` at the end): the call in
  between is `const` or `pure`. GCC found that from its body, so define it earlier in the same file (`tmc/tmcData.cc`).
- **A shared result variable stops jump threading**: when an inline function returns constants and the firmware still tests the result
  at the join, assign it to a variable that is used again further down. A variable for that one call is threaded away.
- **Repeated masks** (`x & 0x7ffe` on a value that cannot have other bits): the variable is also assigned something wider elsewhere, so
  it is one function-wide variable. `<< 1` against `* 2` matters as well.
- **A value built in place** (`mov.w @,r12; swap.b r12,r12; extu.w; add r12,r12`): one statement per step on the same variable. The extra
  references also decide which of two variables gets the register and which the stack.
- **An unexplained `and`/`cmp` pair on the same word with a copy**: `if`/`else` that assigns in both arms, converted to one arm before the
  test.
- **Constant loaded before the other stores** (`-1` in a call): it is the argument of an inline function.
- **Compare long functions without register names and slots first**: that ratio shows structure; register names follow once the frame
  size is equal.
- **Which later block reuses an earlier value is decided by the block shape before gcse**: classic gcse only replaces
  a computation that one earlier computation reaches, and cse first merges whatever lies on one path from the entry. A
  small block that is jumped over stays on that path, the join of an if/else does not. So `int type = 0; if (state ==
  2) type = data().type();` lets the later `trace.info` address and the second `data()` load reuse the first ones
  (`jsr @r10`, one load), where `state == 2 ? data().type() : 0` leaves a fresh `mov.l .L,r1; jsr @r1` and a second
  load after the join. The reverse also holds: a value the original computes again was behind a join.
- **A local's destructor given a fresh `mov r14,r4; add #K,r4` where ours passes a saved register**: the saved
  register belongs to a reference or pointer local bound to the object (`CHBString &out = imei`); assign to the
  object itself. For a temporary, put it inside one `&&` chain (`valid = result == 1 && time >= CHBTime(1, 0) &&
  m_loaded == 0;`): a block-local `CHBTime limit(1, 0)` tested in an `if` shares the constructor's address register.
- **A member read back from memory after a call with its own `mov.w .L,r0; mov.l @(r0,rN)` where ours reuses the
  base register of the store before the call** (`mov.l r8,@(44,r10)` ... `mov.l @(44,r10),r1`): `-fno-cse-skip-blocks`
  on the file. The store sits after the join of `operator new`'s null test, so only the block skipping carries the
  base to the read.
- **A base conversion of `this` computed before `operator new`'s null test** (`mov.w .L,r9` before the call, `add
  r11,r9` after it, where ours forms `this + K` inside the tested arm): the argument came through an inline
  (`new CSmsDeviceController(listener(), names, 0)` with `CSmsDeviceListener *listener() { return this; }`). A
  pointer local declared before the statement puts the add before the target member's base instead.
- **A class argument copied before `operator new`** (`copy constructor; operator new; constructor(p, .., &copy, ..);
  destructor`): the constructor takes the class by value; a block-local copy passed by reference gives the same
  calls but another frame slot.
- **Slots of a multiple-inheritance vtable**: the distance between two sub-object vptrs in the constructor's stores
  gives the slot count of each base (less the two header words). The primary group also gets one slot per virtual
  the class adds or overrides from a non-primary base, so count the firmware table before declaring the class.
- **`mov #1,r1; mov r0,r8; xor r1,r8; tst r8,r8` around a temporary's destructor, in an `if` or loop condition**: an
  inline returning `int` with the `bool` call inside it (`static inline int rejected(Q &q, const int &id, const T &t)
  { return q.add(id, t) ^ 1; }`, `if (rejected(m_queues, 13, T()))`). The `^ 1` written at the call site folds to
  `cmp/eq #1`, a `bool` inline or `!` gives `extu.b`.
- **cse skips a block only when the label behind it has one use**: `if (!p) { trace.error(..); if (!p) fail(); }`
  jumps to the same label twice, so nothing computed before it is known after it (bases and addresses are formed
  again); `if (!p) trace.error(..); if (!p) fail();` has two single-use labels and carries everything across, and
  jump threading later makes both forms the same instructions.
- **A constant loaded afresh at each use (`mov #0,r0; mov.l r0,@(24,r14)` .. call .. `mov #0,r1; mov.l r1,@r0`) where
  ours shares one saved register across the call**: a local that holds the constant (`int first = 0;` used as
  `list->at(first)` all through the function). cse merges the later literals into that local's pseudo, its range
  conflicts with every saved register, it gets none and reload forms the constant again at each use (r0 first, r1
  when r0 is busy). Literals alone give a short-lived pseudo that takes the free saved register.
- **A loop counter kept in a frame slot (`mov.l @(r0,r14),r5` at each use, `add #1,r2; mov.l r2,@(r0,r14)`) with saved
  registers to spare**: one `int i;` at function scope shared by two loops; a counter per loop gets a register.
- **Calls made left to right for the arguments of one call, results held in registers and a spill slot, the stack
  adjusted only after the last one**: each argument is a local of its own (`const int &status = list.at(i).m_0;
  .. unsigned char cls = list.at(i).m_c;`), references for the ones whose load comes after the calls. As plain
  arguments the calls run in push order and the frame is 4 smaller. A member's result assigned after a call
  (`r4 = &item + 8` formed after `at(i)`) is the same: `const CHBString &number = numbers->at(i); item.m_8 = number;`.
- **A stored value taken from a register that is known to hold it** (`mov.l r12,@(4,r14)` with `value` in r12 inside
  `if (!value)`, `mov.l r6,@(r0,r1)` with `*error` in r6 inside `if (*error == 0)`, a `3` taken from the switch
  operand): the source has the literal; cse puts the register in. Passing the variable itself by reference takes
  its address and moves it to the frame.
- **The unknown-id block laid out before the handled one although the handled one has the lower temporaries**: a
  flag set by a switch and tested after it (`int known = 1; switch (id) { case 6: trace.info(..); break; default:
  known = 0; } if (known == 1) { .. } else { .. }`); `if (id == 6)`, `if (id != 6)` and a two-arm switch all
  leave one instruction out of place.
- **A temporary's slot numbers follow source order**, the stack argument of a five-argument call first: reading the
  `@(K,r14)` slots of `const int &` literals gives the order of the cases in the source, which the jump table hides.
- **`jsr @r0` with a `nop` where ours has `jsr @r1`**: the callee returns a value that is not used; declare it `int`.
- **`mov rB,r1; add #124,r1; mov.l @r1,r0` where ours has `add #64; mov.l @(60,..)`**: the member is read through
  an inline accessor of a sub-object at that offset (`m_7c.get()`); two such loads through one base in r2 with the
  offset in r0 need the base in a local (`CPhone804 *phone = m_1c;`).
- **An argument's call or load made before the object pointer of a virtual call is loaded** (`jsr at; mov.l
  @(52,r13),r4` where ours loads the pointer first and keeps it in a saved register): the argument is a local in
  front of the call (`const long long &key = m_queue.at(i).m_key; m_stub->responseWriteInt(3, key, 6);`). A value
  read from a call's result and stored to its temporary at once (`add #4,r0; mov.b @r0,r1; extu.b r1,r1; mov.l
  r1,@r7`) is an `int` local of the argument's own type (`int fallback = defaults.at(0).m_value;`): it is bound
  directly, and still gets the slot behind the earlier temporaries. `unsigned`, a byte or a reference to the
  struct load early and extend or store late.
- **`mov.b @r11,r5` ahead of `mov r12,r4` before a call** (ours has the two the other way round): the argument is a
  block-local in front of the statement (`char id = data[0]; m_stub->f(3, persistenceKey(id), ..)`). The load stays
  where the local is only when a store stands between it and the call (the temporaries of the outer call do that);
  with nothing in between combine folds it into the `r5` copy behind `r4 = this`, and sched2 breaks the tie of the
  two by that order.
- **A flag kept in the last frame slot and copied into a `const int &` temporary** (`mov.l @(r0,r14),r2; mov.l
  r2,@r1`): it is `unsigned` (or any type other than the parameter's), so each use makes a temporary.
- **Timers read as `@(32,rN)` .. `@(44,rN)` from `this + 0xfc`**: plain members at 0x11c .. 0x128; the base is
  `((offset + 4) & ~60) - 4`, no sub-object.
- **A member store in a call's delay slot where the original has an unrelated instruction there** (ours `jsr;
  mov.l r2,@(44,r10)`, original `jsr; add #4,r9` with the store further up): the globals loaded for the call's
  arguments are declared `const` in ours (`extern const char *const logPrefix`). A load from a `const` object is
  unchanging memory, so the delay slot filler moves the store down past it; from a plain `extern const char
  *logPrefix` it cannot, finds nothing before the call and takes a saved-register instruction from behind it.
  `-fsched-verbose=4 -dR` shows the scheduler's order to tell this from a scheduling tie.
- `tst r1,r2` of two flags without `extu.b`: an inline helper with `bool` parameters that returns `int` (`first & second`). A helper that
  returns `flags & mask` as `int` gives `and; tst` where the plain test gives `shlr8; and #1`.
- `a && b` on a `bool` and an `int` stays two tests; two `int`s are merged into an `and`.
- An address that the firmware computes again after a join although a register still holds it: the statement stands after the enclosing `if`,
  on a second test of the result, not inside the block.
- **`first`/`second` stored and reloaded in memory** at neighbouring offsets are elements of one small array.
- Four `short`s walked as two base registers with `+4` steps are two `{short, short}` pairs, not four members or `short[4]`.
- A local struct whose fields are addressed from the frame pointer, while ours keeps `&record` in a register: put it in one struct with its
  neighbour. A pointer local (`const T *first = &m_start;`) gives the opposite, a spilled address that is reused.
- `T &item = items[i];` inside the loop replaces separate offsets for each field by one base register.
- A counter reused by several loops and a counter declared in the `for` allocate differently: `for (int k = 0; ...)` for the one loop that differs.
- `isReverse = way & 1 ? 1 : 0` hides the known bit, so a later `isReverse != 1` or `^ 1` is not folded.
- `__attribute__((const))` on a helper lets the argument loads of the next call move across it.
- A `const T &` parameter's spill slot is read-only: a redundant reload may be skipped, which shows only as a branch displacement.
- `mov rN,r4` and the stack argument stores of a call in another order: the caller's spilled parameters are references (`T &receiver`), not
  pointers. Loads of a reference's slot are read-only and schedule across the stores.
- One scratch register rotated from a call on (`r0` for `r1`): the callee's return type, `int` against `void`. Change one callee at a time.
- Where a counter or flag is initialised decides its register: `length = strlen(a); kept = 2;` against `kept = 2;` first swapped two
  registers through a whole function (`xaclib/xacRepeatedName.cc`).
- A load placed between the register saves of the prologue comes from a `const` object; from a non-`const` one it waits for all the saves.
- `or r0,r1; mov.w r1,@r5` after a store of the same field: build the value in a local and store the local twice (`xaclib/xacPointKey.c`).
- `if (a && b)` of two `int` flags merges into `negc; negc; and`. Two `bool` locals keep both branches (`hb/CHBMOSTVersionBlock.cc`).
- A spilled pointer parameter that is written back after `add #n`: the original took it by `const &` or as `T *const`. A `const` pointer
  parameter also gives the slot copy of a stack argument (`hb/CHBThreadControl.cc`).
- `xor #1` is `flag ^ 1`, `tst; movt` is `!flag`.
- One variable reused for a second purpose (`length`, a loop `i`) can fix registers and schedule in a long function.
- A call through a member-function pointer whose target lands in another register than the original's: write it as a real `->*` call and try
  GCC 3.3 (`hb/CHBWDogCheck.cc`).
- **A 1-or-2 result kept as branches (`bf.s end; mov #2,r0` ... `bt.s end; mov #1,r0; mov #2,r0`) where ours computes it
  (`tst; subc; add #2`):** both tests lead to the same arm, `return (m_failed || m_error != 0) ? 2 : 1;`. The shared
  arm has two predecessors, so if-conversion leaves it alone, and the delay slot pass copies its `mov #2,r0` into the
  first branch. Nested `if`s, early returns or `!a && b == 0` give each test its own arm and get converted.
- **`bf <next part>; bra <end>` after the last test of a chain where ours has `bt <end>; bra <next part>`:** the failure
  arm sits between the test and the code that follows, and held a statement when the first jump pass ran, so the
  jump over it could not be inverted; flow deleted the statement later as dead. `if (!a || !b || !c) { failed = true; }
  else { while (..) ..; if (!failed) ..; }` with the flag never read after the `if`. An empty arm, `goto`, an early
  `return` or the `&&` form with the work in the then-arm all get the inverted pair.
- **Signed `/ 2` with the value copied away and the sign computed in its register (`mov r0,r2; shll r0; subc r0,r0;
  shld; add r2,r0; shar r0`, ours `mov r0,r1; shll r1; ..; add r1,r0`):** the add has the sign term first, which
  `x / 2` never expands to (`expand_divmod` emits `x + sign`, and regmove then ties the sum to `x`). Written out as
  `(isNegative(x) + x) >> 1` with `isNegative` returning `(unsigned)(x >> 31) >> 31` it matches; no flag or type of the
  operand changes the order of the division's own add.
- **A global stored from a call result and loaded back right after (`mov.l r0,@r1; ..; mov.l @r1,r6`), while the test
  on the result still uses `r0`:** the global is `volatile`, and the result went through a local first:
  `int file = open(..); m_file = file; if (file == -1) ..; trace.info(fmt, m_file);`. Its other readers then need a
  local copy where the firmware reads it once.
- **`tst r1,r1; mov r1,r8; subc r1,r8; add #1,r8` for "is not zero" where `!= 0` gives `mov #-1; negc`:** the value was
  assigned in an `if`/`else` with two constants (`if (x == 0) mode = 0; else mode = 1;`), which if-conversion turns into
  a store flag plus one. `x != 0`, a ternary or `!(x == 0)` are folded to the comparison by the front end and expand as
  `sne`; `mode = 0; if (x) mode = 1;` keeps the branch.
- **A comparison kept as `bf.s end; mov #1,r0; mov #0,r0` where ours is `subc`/`movt`, with the loop exits carrying
  `mov #0,r0` in their delay slots:** the `return 0` is one statement shared by the loop exit and the failed comparison
  (`while (..) { if (start()) goto started; index++; } goto done; started: if (index < count) return 1; done: return
  0;`), so its block has several predecessors and is not if-converted. When the arms then differ only in which register
  holds a value both load, gcse hoisted the load above the branch (a pseudo "dies in 2 places" in `.lreg`) after cse
  had followed the jump; `-fno-cse-follow-jumps` keeps one load per arm and the delay slot pass merges them.
- **The same constant loaded again after a call (`mov #0,r0; mov.l r0,@(4,r14)` before, `mov #0,r1; mov.l r1,..` in
  the error arm) where ours keeps one copy in a call-saved register:** cse gives the second store the first store's
  pseudo. In the original that pseudo was a variable that changes in between: `int result = 0; void *handle = 0;
  result = open(&handle, ..);` makes the first store use `result` (hence `r0`), which the call result then overwrites,
  so the second `handle = 0` needs a fresh constant. The declaration order matters: `handle` first keeps the shared copy.
- **Block order at `-O2`/`-O3` (a success path laid out after the first `rts`, ours inline):** block reordering follows
  the branch predictions, listed per branch in the `.bp` dump. A guarded block that contains a call is predicted not
  taken, a block with a `goto` likewise, and two arms that both call cancel out at 50%. To tip such a branch, give one
  arm a first block without a call: `if (result != 0) { result = -1; } else if (open() == 0) { ..; goto done; }` before
  the shared `*errorNumber() = 5; result = -1;` adds no code (the store is dead) but leaves only the `open()` arm
  predicted not taken (hbClockGetTime).
- **A 64-bit value loaded for a comparison sits in `r5`/`r6` where ours picks `r3`/`r4`, with only `r4` set before the
  call that follows:** the value is the callee's second argument (`readBlocks(m_position)`), global alloc prefers the
  argument registers for it and the copy disappears. Check the callee's entry for `mov.l r5,@..; mov.l r6,@(4,..)`.
- A second `exts.b` on a byte that `mov.b` just loaded means the variable is `unsigned char` and the use casts it to
  `char`; the cast also changes which instruction fills the delay slot of the test before it.
- Compare branch targets before chasing a scheduling difference: a guard that jumps to the call after the block, not
  past it, means that call is outside the `if`, and the smaller block schedules the argument loads the original way.
- A result that sits in a call-saved register in the original and in a stack slot in ours may just live too long:
  `mov #0,rN` in the prologue does not show where `int result = 0;` stood, sched2 hoists it. Declared right before the
  `if` that sets it, the shorter life raises its allocation priority over the parameters.
- The same holds for a parameter that swaps call-saved registers with `this`: when the function returns the
  parameter on one path, a separate `int result;` assigned on both paths and used right away (`result = size;
  m_usedSize += result;`) ends the parameter's life early (CPersistencyFileCache::insert).
- A flag cleared in a `break` path swaps registers with `this` depending on which side of that path's call the
  `isStarted = 0;` stands: after the trace call its zero is set later and the flag is allocated first.
- A by-value parameter whose address is taken (passed on as `const T &`) is stored to its stack slot at entry. When
  the original has that store later in the first block (in the delay slot of the first call, after the vtable store),
  declare the parameter `const` in the definition: the mangled name stays, the store moves
  (CPersistencyClientEntry constructor).
- Two zero stores into locals sharing one call-saved zero register (`mov.l r10,@r11` ... `mov.b r10,@r9`) show where
  each `= 0` declaration stands: a store in a call's delay slot was the statement right before that call.
- Three branches for `a && b && c` against `movt`/`negc`/`and` in ours: fold merged the last two tests because the
  third operand is a comparison of a plain local (`simple_operand_p`). A `bool` local or any non-variable operand
  keeps the branches.
- A constant the original loads twice while ours keeps it in a call-saved register can be a symptom, not the cause:
  look at what the original holds in that register instead. A reference parameter read in the delay slot of the
  first call (`mov.w @r9,r8`) is a local copy taken before the call (`unsigned short ack = value;`), and the operand
  order of the compare then follows the source (`ack != ackOf(...)`).
- "The original computes `p + 4` again for the second call" needs a look at the bytes: when the second call gets plain
  `mov r8,r5`, the two calls take different objects (the member at +4 and the object itself), and no cse lever applies.
- `cmp/pl rN` on a 0/1 flag that an inlined `operator==` built with branches is `(a == b) == true`; plain `if (a == b)`
  gives `tst`.
- **Blocks placed ahead of the condition that jumps to them**: the `if` chain sits in a real one-pass loop, `for (;;) { if (a) { ...; break; }
  ... break; }`. `do { ... } while (0)` has no loop notes and does nothing.
- **A redundant second test of the same value that survives**: the first test is an inline helper ending in `if (a && b) return 1; return 0;`.
- **A flag that must be set late, or a constant in the lower register of `tst`**: read the call result and the flag word into locals first
  (`int isFailed = query(&x); int flags = x.m_flags; if (!isFailed && hasFlag(flags, K))`), so the word is loaded before the mask
  (MMI3GApplication `updatePosition`).
- **`mov #0,rN` in the delay slot of every early exit and no exit block left**: the code is an inline helper with nested `if`s and a single
  `return 0;` at its end. Early `return 0;`s keep a `bra` and change the order of the last stores (MMI3GApplication `moveRestArea`).
- **A member loaded in the delay slot of the test before it**: both members are arguments of an inline helper (`isBehindEnd(p.m_twid,
  p.m_distance)`), not reads inside it.
- **One `int` member scheduled differently in a memberwise copy**: it is a struct of one `int` (MMI3GApplication `SManeuver::operator=`).
- **An address-taken object that gets no slot of its own in frame order**: a word-sized class gets its slot late, a `char[4]` member or a
  constructor gives it one in declaration order.
- **A global's load in the first call's delay slot while a zero is set up in the prologue**: the global is `T *const`.
- **`base + 252` with a displacement of 24 and up, or a second literal for `&table[1] - 24`**, where ours loads `&table[1]`: the table is an
  array inside a struct and the members are named directly in the condition; an inline method takes `this` and gives the plain address.
- **`m_member()` in the initialiser list**: a plain struct member that is cleared among the other initialisers, and again in the body, is
  value-initialised (`m_position()`); it needs no clearing constructor, which would disturb copies of the struct elsewhere.
- **`extu.b` after an `&&`/`||` value in C++** that the original lacks: write `if ((a && b) != 0)`. With `int x = a == 0;
  int y = b == 0; if (x & y)` GCC gives `movt; movt; and; tst` (MMI3GApplication `nav/*NumberSpeech.cc`).
- **A lookup's table base in `r0` and the index in the other register** when the index dies at the load: bind the base
  to `register const T *base __asm__("r0") = table;` (MMI3GApplication `nav/BritishNumberSpeech.cc`).
- **A jump-table slot that points at a separate copy of the default's target**: `case N: break;` alone is folded into the
  default; a dead store in the case keeps the slot (MMI3GApplication `nav/BritishNumberSpeech.cc`).
- **`mov #0,rI; ...; cmp/ge rN,rI` ahead of a loop** where ours tests the count alone (`cmp/pl rN`): the count is read
  through an inline accessor (`inline short countOf(const short &count)`), so cse does not fold the first test
  (MMI3GApplication `nav/navVectorLists.cc`).
- **A global's address kept in one register across calls and joins** where ours loads the literal again: a reference
  bound at the top (`Hooks *const &hooks = s_hooks;`) (MMI3GApplication `nav/navLoggerHooks.cc`).
- **`mov.w mask,r1; tst r1,rN` for one bit above 128 in C++** where ours shifts the bit down (`shlr8; and #1; tst`): the
  mask is an argument of an inline helper (`inline int flagsOf(const T *p, int mask) { return p->m_flags & mask; }`)
  (MMI3GApplication `nav/CRGMultipleManeuverCalc_list.cc`).
- **`add #N,r15` right after the last call of a function** that keeps a frame pointer: `-fno-defer-pop`
  (MMI3GApplication `nav/navTestPosition.cc`).
- **A constructor tail-called with `mov r2,r4; jmp @r1` on one path of a function that returns a struct**, a 9-byte
  `memcpy` on the other: `if (i < n) return items[i]; return T();`, in that order (MMI3GApplication `nav/CRGArmLists.cc`).
- **`mov #N,rX` at the top and `cmp/hs rX,rY` in later blocks** where ours loads the constant at each test: an ordinary
  local set at the top (`unsigned int back = 8;`) is not propagated past the first block (MMI3GApplication
  `nav/CRGJunctionCalcTurn.cc`).
- **An extra `exts.w rN,rN` on an argument just loaded with `mov.w`**: the value is read through a reference
  (`const short &angle = arm->m_angle;`) (MMI3GApplication `nav/CRGJunctionCalcTurn.cc`).
- **`add #4,rP; mov.l @rP,r4` with the count bumped in the call's delay slot**: the index is the parameter itself,
  incremented in the subscript (`while (n <= 7) f(slots[++n]);`) (MMI3GApplication `nav/CRGManeuverCalc_init.cc`).
- **A register skipped for no visible reason in a big `switch`**: one function-scope pointer or string variable shared by several
  cases conflicts with whatever is live in any of them. The same goes for loops: one counter declared once for all loops when each
  uses the same register (MMI3GApplication `nav/zfLaneConnections.cc`, `nav/zfSignPostTexts.cc`).
- **`add #-4,r15` ahead of the test that computes a stack argument**: the condition stands inside the argument list
  (`f(..., direction == 2, error)`); a local set right before the call allocates after the test (MMI3GApplication
  `nav/zfCounterPlaces.cc`).
- **One `exts.w` per return in a `short` function**: the body is a `static inline int` with plain returns, called as
  `return speak(...)`. `goto done` also flips the branch probabilities (MMI3GApplication `nav/*NumberSpeech.cc`).
- **A branch to a `bra`** at the end of each `switch` case: every case body is an inlined helper (`return markExit(...);`)
  (MMI3GApplication `nav/CRGMotorwayMarks.cc`).
- **`tst` of a flag word against shift and `and`**: the mask passed to an inline helper gives `tst`, a direct `flags & 512` the
  shift. Both forms in one function mean both spellings; likewise `_Ctype` tests (MMI3GApplication `nav/navTestCommands.cc`).
- **`xor #1; and #1` or `xor #1; tst #1` for a negated flag**: `(byte ^ 1) & 1` on an `unsigned char`, or an `int` local set to
  `(flag ^ 1) & 1` and then tested (MMI3GApplication `nav/zfArmSectors.cc`).
- **Tests evaluated without short circuit**: `if (((turn > 0) & (right & 1)) != 0)` (MMI3GApplication `nav/zfWannTurn.cc`).
- **A loop entered by `bra` into the test with the step on top**: `while (A || B) { i--; if (i < first) break; }`; with a call at
  the bottom, `while (isFirst = 0, (error = f()) != 0)` (MMI3GApplication `nav/navSimulationStart.cc`,
  `nav/CRGMultipleManeuverRun.cc`).
- **Stack slots of objects in two branches that are not reused**: function-scope locals with explicit create and destroy calls,
  not block-scope objects (MMI3GApplication `nav/zfLaneCalc.cc`).
- **A branch with its own exit block**: a separate `return 0;` at the end of that branch. Where an early `return 0` puts
  `mov #0,r0` too early, `goto` the shared final return instead (MMI3GApplication `nav/zfCounterWays.cc`).
- **One 12-byte temporary per call in the same slot**: a by-value class parameter with a copy constructor (MMI3GApplication
  `nav/zfCounterPlaces.cc`).
- **`or` of two conditions kept ahead of a `?:`**: `((!isPlain || mode == 2) != 0) ? 0 : f()`. `!flag ? a : !a` against
  `flag ? !a : a` decides which value is loaded first (MMI3GApplication `nav/zfLaneConnections.cc`).
- **`neg` before the shift**: `(7 - index) * 4 + 1` rather than `29 - index * 4` (MMI3GApplication `nav/zfManeuverStep.cc`).
- **An argument on the stack read one slot too far**: the function has an unused fifth parameter (MMI3GApplication
  `nav/zfArmSlots.cc`).
- **A stack variable's address kept in one register across a compare and a call** where the original recomputes `@(r0,r14)` each
  time (and a flag gets spilled for it): the flag is set by one `if` and tested again by the next (`if (a >= b) isLinked = 0;
  if (!isLinked && f()) ...`). The label between them ends the cse path; the second test itself is threaded away
  (MMI3GApplication `nav/zfMotorwayCross.cc`).
- **Scratch registers rotated by one from some point to the end of a function**: reload hands out spill registers in turn, so one
  extra or missing reload shifts all later ones. Fix the first real difference only; typically an `exts.w` after a call to a
  helper that returns `short`, declared as `int` (MMI3GApplication `nav/zfCrossWays.cc`).
- **`bt X; ...; bf OK; X: bra next`** where ours branches to the shared `bra` of an earlier `continue`: the test is a value
  compared once (`if ((wasRamp ? kind : 7) > 6) continue;`) (MMI3GApplication `nav/zfCrossWays.cc`).
- A temporary whose stack slot is never reused by the next one: its class has a `const` member and a destructor.
  A frame with 4 unused bytes holds an empty local with a destructor (`CGTraceMark`).
- A constant reloaded from the pool although a saved register holds it: an inline constructor takes it by `T *const &`.
- `movt; movt; or; tst` is an inline `int` predicate with `!a | !b`; written in place it leaves an `extu.b`.
- `tst` of a known global address that survives: the variable is `__attribute__((weak))`.
- A long sum passed to `operator new`: put it in a local first. Written in the call it can swap registers across the whole function.
- **Reload registers take turns**: addresses loaded alternately into r1 and r2 along a whole function are spilled constants. When ours always
  takes r1, no instruction needs two of them: look for the one place that does (often a wrong branch target or block) instead of
  the many lines that differ.
- Two registers swapped in a store like `mov #1,r1; mov.l r1,@(44,r2)`: the field is in a nested struct and set by its inline method
  (`tile->m_tile.setOutdated()`), not directly.
- **An argument of a variadic call that is loaded before plain members** comes from an inline accessor; one returning a `const int &`
  delays the load until after the other calls.
- Halves of a 64-bit value: `x >> 48` gives `shlr16; exts.w`, `x >> 32 >> 16` gives `swap.w; exts.w`; an inline getter taking the value
  by reference and a direct shift load the halves in a different order.
- `(a < b) & (c < 0)` as a loop condition drops the `extu.b` that `&&` leaves in the entry test.
- An empty countdown loop to -1 is a local array whose elements have an empty user-written constructor.
- One `int i` shared by several loops keeps one register; one per loop changes the allocation of everything else.
- `-fcheck-new` code without a null test around `delete` of a plain struct: write `if (p) delete p;` where the test is there.
- Key words stored last byte first: that member is in the initialiser list, the others are assigned in the body.
- `mov #1,r0; subc r1,r1; add #1,r1; neg r1,r1; and r1,r0` in a list comparison: a loop whose element test is always false
  (`while (isEqual && n-- > 0) isEqual = 0;`), reduced to one pass.
- A `const` array parameter with its size (`template <unsigned amount> f(const T (&items)[amount])`) keeps the loop bound as a constant
  where a plain amount parameter gets its own register first.
- A store that stays in front of a call and out of its delay slot, with the zero loaded right before it: write the store in the caller, not in
  an inline setter that takes the value.
- All values read before the first store: read them into named locals (`float x = values[2] * unit;`), then store.
- **A flag set in nested tests and tested again (`mov #0,r9; ...; mov #1,r9; tst r9,r9`)**: an inline function that returns a `bool`
  local. An `int` return is threaded to the final branch and the flag disappears.
- **Two range or equality tests that the firmware keeps apart**: read the value through an inline getter in each test. The compiler
  joins `m_type == 48 || m_type == 49` on a member into one range check, not on two getter results.
- **`a | b` or `a & b` tested without `extu.b`**: both operands come from `static inline int` helpers. One helper that takes all the
  values loads them before the first compare; separate helpers load each value at its own compare.
- **A loop condition that comes out as `movt; or`**: move it to an inline function of nested `if (...) return 0;`.
- **A member address as base plus two constants (`#off1; add; #off2; add`)**: the member of the member object is read through an
  inline getter of that object. Direct access folds both offsets.
- **`p ? a[1] : a[0]` with the whole index computed twice and one load**: write `a[p ? 1 : 0]`.
- **A light assert whose expression builds a temporary**: test it in an outer `if` and assert `false` inside.
- **A field read again after a call although nothing changed it**: the parameter is a non-const reference. Through `const T &` it
  stays in a register.
- **A loop entry test that compares a second zero** (`mov #0,r2; mov #0,r10; cmp/ge r1,r2` with the index in r10): another variable
  was set to zero in front of the index (`int isEnd = 0; for (int i = 0; ..) { isEnd = 0; ..`). cse uses the older register.
- **Two flags tested with separate branches where ours has `movt/negc/and`**: gcc folds `a && b` when both are plain locals. Nest the ifs;
  if the two else arms are then in the wrong order, use `do { if (a) { if (b) { ..; break; } } if (!a) .. else .. } while (0);`.
- **A second test of a condition that is already known, left as `bt.s end` behind the first store**: separate nested ifs per
  combination (`if (a) { if (!b) .. } if (a) { if (b) .. }`), not one if with two arms, which jump threading cleans up.
- **`cmp/gt #1; bf A; cmp/eq #2; bt B; bra end` on an unsigned shift result**: `switch (x) { case 0: case 1: A; case 2: B; }`; the test
  for 0 goes away because the value cannot be negative. Neighbouring cases with the same target always become one range.
- **An inline helper with parameters makes the operand addresses live before the other arguments**, which changes the registers and
  stops ours from sharing member addresses. `return (a == b) ^ 1;` in one gives a plain `cmp/eq; bt`, `a != b` returning `int` gives `negc; tst`.

## Types and declarations that steer GCC 3.4 `-Os` codegen

- **Loads and stores of two fields of one struct in a different order, or a reload after a store to another field**: GCC lets
  fields of the same struct type pass each other, also through different pointers. When the firmware keeps them ordered, one
  of the fields belongs to a derived struct (`struct STableItem : SItem { UInt32 m_total; }` reached by `static_cast`).
- **The address register of a parameter or pointer is reused (`add #64,r8`) where the firmware copies it first**: declare the
  parameter `T *const`; the reverse symptom has the same cure.
- **Callee-saved registers permuted in one loop**: an argument address computed before the call that yields another argument.
  Bind the call result first, `const CHBString &text = list[i].m_text; CHBString id(text);`.
- **Several `list[i].m_x` arguments whose loads all stand after the last call**: bind the elements,
  `const T &a = list[i]; const T &b = list[i];`, and select the members in the argument list.
- **A byte that is zero-extended again after a call although the extended value is still live**: it is a field of a one-byte
  header struct, not a plain local.
- **A pointer that is advanced in memory, not in a register**: a reader class with one pointer member and a (trivial) destructor.
- `x = (x + 7) / 8` on an unsigned short keeps the `extu.w` before the following test; `>> 3` lets combine drop it.
- `cmp/hs; bf` for a loop test `i < n`: the comparison is an inline predicate `i >= n` that the loop negates.
- `a && (base = item->m_base)` with a local gives another delay slot than testing the member twice.
- Two disjoint loops with the same callee-saved counter share one variable; a third with its own register declares its own.
- `movt; movt; or; tst` is `int isX = (a) | (b); if (isX)`; `bool` or `||` adds `extu.b` or branches.
- `if (d < 0 ? -d < best : d < best)` keeps the branches that `abs(d) < best` folds away.
- `goto retry` out of a nested loop keeps the outer loop from being rotated.
- An ignored `int` result puts the function address in `r0`, a `void` call in `r1`.
- `new T[n]` stores the element count only when `T` has a destructor; `~T() {}` also gives the destruction loop.
- A null check after `new` without `-fcheck-new`: redeclare `operator new(unsigned) throw()`.
- `mov #1,rA` missing before a status accumulation: the first getter is `if (!(get(x) && isValid)) isValid = 0;`.
- A compile error scores 0 differing lines in a script that counts diff markers: confirm every 0 with `clscheck.py`.
- **`mov #0,rN; tst rN,rN; bt` kept at a function's entry**: a retry flag tested at the `goto` target and cleared inside its own block
  (`again: if (isRepeated) { isRepeated = 0; ... }`) (MMI3GApplication `nav/CRGManeuverTimeCalc_times.cc`).
- **`cmp/ge` against a constant with a separate load of the result**: `x > 200 ? x : 200` folds to a maximum, `x < 200 ? 200 : x` does not
  (MMI3GApplication `nav/CRGManeuverTimeCalc_times.cc`).
- **A register loaded and never used before a call to a varargs function**: a missing argument; count the conversions in the format string
  (MMI3GApplication `nav/CRGManeuverTimeCalc_times.cc`).
- **Two registers swapped over a large function with everything else equal**: compare the priorities in the `.lreg` dump
  (`floor_log2(refs) * refs / live length`). Keeping a constant such as -1 in a function-scope variable is enough to tip them
  (MMI3GApplication `nav/CRGManeuverTimeCalc_times.cc`).
- **A field of a large stack object addressed from the frame** where ours goes through the object's base register: read it through a cast
  offset (`((const SPointKind *)((const char *)&maneuver + 3284))->m_exits`) (MMI3GApplication `nav/CRGManeuverTimeCalc_times.cc`).
- **One `mov #0` per store when several `unsigned short` members are cleared**: the inline method stores the constant directly instead of
  passing it through a parameter or local (MMI3GApplication `nav/CNavExDevice*.cc`).
- `extu.b` and a flag register around an `&&`/`||` with temporaries in it: `if ((a && b) + 0)` or `while ((a || b) != 0)` keeps the
  test an int, which turns into direct branches. `if (int isX = a | b)` does the same for `|`. The temporaries of such a condition
  keep their stack slots for the whole body.
- An operand loaded before a call that computes the other one (`a - f()` with `a` in a callee-saved register): the difference is an
  inline helper with by-value parameters, `separation(from, to)`.
- A counter reversed to `dt` where the original counts up: `do { ... i++; } while (i < n)` with the increment last.
- A function-local static in an inline accessor: a `static inline` function at file scope that takes the object keeps the static and
  its guard out of the other units. Two separate `return`s in place of `?:` then give the registers of the member version.
- Two class-typed variables cleared together: `x = y = T(0)` makes one temporary stored before both, two assignments share a slot but
  store in another order.
- **Two stores to one object in the other order, one of them a `char`** (ours `mov.l r0,@(44,r8)` before the
  address and constant of a byte store, original after them): the file was built with strict aliasing and the
  byte is not a plain `char`. Under `-fno-strict-aliasing`, or with a `char` member (alias set 0), every store
  depends on the one before and sched2 keeps them in source order; with a `bool`, or a full-width bit-field
  (`unsigned char m_bits : 8`, which takes its class's alias set), the pointer store is free of the byte store
  and is scheduled behind the byte's address. Drop `-fno-strict-aliasing` from the file's flags and try the type.
- **A stacked constant 0 loaded through `r0` next to the other stacked constant** (original `mov #25,r1; mov
  #0,r0; mov.l r1,@r15; mov.l r0,@(4,r15)`, ours stores the 25 and reuses `r1`): the 0 is a local preset at the
  top of the function (`int userData = 0;` before the `CHBTrace` object). It lives across calls, gets no
  callee-saved register, and reload brings the constant back in a spill register at its use. Declared in the
  block of the call it takes a callee-saved register instead; a literal gives the `r1` reuse.
- **A frame address as `mov #8,r4; add r14,r4` where ours has `mov r14,r4; add #8,r4`, at a destructor call at
  the end of a loop body**: the first form is a spilled pseudo that reload rebuilds from its equivalent, the
  second a direct `r4 = fp + 8`. The loop pass folds a single-use invariant address into the argument copy; it
  cannot when the object is a temporary bound to a reference (`const XMLNode &node = list.getChildNode(name,
  i);`), whose cleanup address is made at the declaration, with labels between it and the call.
- **`a && b` with a temporary in `b`: the result in a frame slot with the cleanup flag kept** (original `mov
  #0,r10; mov.l r10,@(r0,r14); ..; mov #1,r10; ..; mov.l r10,@(r0,r14); tst r10,r10; bt; jsr` destructor, ours the
  result in a register and the destructor called without a flag): the result is assigned to a variable that has
  other setters (`ok = ok && (text = node.child(tag).text()) != 0;` with `ok` reused from the statement before),
  not to a fresh `bool`. The copy to that variable stands first in the join block, which stops gcse's jump
  bypass; a fresh variable is the join's target itself and the flag is threaded away.
- **`mov #0,r9; ..call..; tst r0,r0; bt L; mov #1,r9; L: mov r9,r11` for a call result kept in a `bool`** (ours
  `mov #-1,r1; negc r1,r11`): a second flag set under an `if` (`bool written = false; if (db->write(..))
  written = true; ok = written;`), not `ok = call != 0` or `? :`. Its declaration point orders it against the
  other block-crossing pseudos of the case: one line up or down moved it between `r10` and `r11`.
- **A validity flag as `bf.s L; mov #0,r2; mov #1,r2` with the object pointer loaded again behind it** (ours
  either `movt`, or the branch form with the pointer and the trace function's address kept in callee-saved
  registers over the flag): `bool valid = false; if (status == 2) valid = true; else valid = false;`, preset and
  both branches. Three passes read the shape. cse1 skips over a lone `if` block and joins the code before and
  behind it into one path, which shares loads and function addresses across the flag; an `else` gives the join
  label a second entry and stops that. `valid = status == 2`, `? :` and a plain `if`/`else` are turned into a
  store-flag insn by the first if-conversion; the dead preset stands in front of the compare and stops it.
- **One call in an arm loading the function's address fresh into `r1` while the calls around it use the copy in
  a callee-saved register** (original `mov.l L,r1; jsr @r1` behind a flag, `jsr @r11` elsewhere): that call is
  reached from the arm's first call through a skipped `if` block (`bool valid = false; if (..) valid = true;`,
  no `else`), so cse1 gives both calls one address pseudo. gcse then moves the first call to the shared copy,
  the pseudo is left with one set and one use in another block, and local-alloc moves the constant load down to
  that use. A call in the same arm that uses the shared register lies behind a join: the condition in front of
  it went through a second flag (`bool done = false; if (valid && value == 1) done = true; if (done)`), which
  the jump bypass threads away later.
- **A local passed by reference sits one call's temporaries lower or higher in the frame than in the
  original**: it gets its slot where its address is first expanded. In a call with a stack argument the stack
  argument's temporary comes first, then the register arguments in order, so a reference to the local as third
  argument lands behind the temporaries of that call. An explicit `int *target = &value;` in front of the call
  places it before them. A store through that pointer keeps the address as a register computed where the
  pointer is declared (`mov.w L,r2; ..; add r14,r2; ..; mov.l r1,@r2`); stores to the variable itself use
  `mov.w L,r0; mov.l rN,@(r0,r14)`.
- **`value = 0` and `value = 1` under `case 0:` and `case 1:` store the switch register**: cse knows the
  operand's value on the taken branch and uses the register for the constant, so `value = state` and the
  literal give the same code. The order of the case bodies in the source is their order in the code, the
  default included.
- **A member loaded again in the `else` arm where ours loads it once ahead of the branch** (original `tst r0,r0;
  bt L; mov.l @(8,r8),r4; tst r4,r4; ..; L: mov.l @(8,r8),r1; tst r1,r1`, ours `bt.s L; mov.l @(8,r8),r4` and
  `tst r4,r4` in both arms): gcse's code hoisting lifts a load that both successors start with. It leaves a
  `volatile` member alone, and that member then needs one read per arm: `CHBTraceLink *link = m_link; if (link)
  link->connect();` in the arm that uses the value twice. Flags, early returns, an inverted test and a reference
  getter all keep the hoist. The member can be `volatile` in this function's view of the class alone: the
  tracer's other functions need it plain.
- **`mov.l @(12,r1),r0; jsr @r0` for a virtual call whose result is unused** (ours `r1`): the method returns a
  value. local-alloc ties the address pseudo to the call's `r0` destination; a `void` method has none.
- **A `switch` whose compare tree tests a value that only goes to the end, and one arm setting the variable to
  the value it already has** (original `cmp/eq #4,r0; bt L; bra L` and `cmp/eq #64,r0; bf L; mov #5,r9` after
  `mov #5,r9` at entry, ours one `bt` for `bf`): the labels that set the preset value again share one body
  (`case 4: case 8: case 64: severity = 5; break;`), and the body's place among the others is its place in the
  code. cse deletes a redundant set only on a path it can follow, so the shared body, entered through a label
  with several uses, stays, and the single tests that reach it keep their jumps. With six bodies the 720 orders,
  times merged or separate labels and an empty or assigning `default`, are a few seconds of compiles: search
  them instead of reasoning about the tree.
- **Two argument loads swapped before a call: move the result flag's assignment.** `changed = true;` between the
  virtual call and the two list calls that follow it is a delayed-slot filler for the first of them, and with it
  there the last call loads its function address before its `this`. Set after the last call the flag is still
  `mov #1` in the first slot (it is a register, the scheduler lifts it), and the last call's arguments come in
  the firmware's order. A flag's statement position is a free variable in a variant search: try it at every
  place between the test that guards it and the return.
- **A base address formed twice (`mov r2,r1; add #64,r1` again): the object pointer is a member read each time.**
  With `Data *data = m_data;` every field beyond the displacement range shares one `data + 64`. Written as
  `m_data->m_a`, `m_data->m_b`, ... the member is still loaded once (cse joins the loads), but the read after a
  join of two branches gets its own base. One case of a switch can use the member directly while its neighbours
  use a local: search the form per case.
- **Frame slots in the order of the success arm, code in the order of the failure arm: the assert is in the condition.**
  `if (!p) { assertFailed(line, file); postEvent(Error(...)); } else { p->f(); postEvent(Done()); }` expands the error
  temporaries first and gives them the low slots. The firmware had the `Done` temporary below the `Error` one while
  the error code still came first: `if (HB_CHECK(p, line)) { p->f(); postEvent(Done()); } else { postEvent(Error(...)); }`
  with `#define HB_CHECK(c, line) ((c) ? true : (assertFailed(line, file), false))`. The call sits in the condition,
  so its block and the `else` arm it jumps to are laid out before the `then` arm, which was expanded first. A frame
  4 bytes larger than ours with every later slot shifted is the sign.
- **Two temporaries stored in the reverse order (`f(0, 0)` taking `const int &` twice): one of them is a named local.**
  `int duration = 0; postEvent(Data(0, duration));` stores the local first and gives it the higher slot; two
  literals are stored in argument order.
- **Instructions that stay behind a call where ours float above it: a loop that never runs stood there.** The
  scheduler moves a register set (`i = 0` of the next loop, a load) up across calls inside one block. Loop notes are
  barriers for it, and they survive when the loop itself is deleted: `while (false) { }` or a `for` with a constant
  false condition between two statements leaves no code and pins everything after it. `do { } while (0)` and
  `asm volatile("")` do not: the front end expands the first without loop notes. Sign: with
  `-fno-delayed-branch` ours has the same instructions in one long block, only ordered differently around calls.
- **Two 16-bit compares as branches, each with its own `extu.w`: casts on `unsigned short` locals.**
  `if (current == 0x7fff || requested == current)` on two `unsigned short` locals becomes `movt; movt; or`.
  With the redundant casts written out, `(unsigned short)current == 0x7fff || (unsigned short)requested ==
  (unsigned short)current`, each operand is extended where it is compared, the first test branches and the
  second extension lands in its delay slot.
  The same never-running loop also ends the reuse of a computed test: `if (which == -1 || which == 1) ...;` three
  times in a row computes `which == -1` once into a saved register; with `while (false) { }` between the `if`s it is
  compared again in each (checked on a three-`if` sample: one `cmp/eq #-1` without, one per block with). A firmware
  function that recomputes a flag per block where ours shares it is a candidate.
- **Two pointer tests as `negc` pairs joined by `tst r1,r2`, then a plain test of a third** (GCC 3.4 `-Os`): `bool isValid =
  a != 0 & b != 0; if (isValid && c)`. Written in the `if` itself the `&` gets `and`, `extu.b`, `tst`; `a && b && c` with a
  `bool` for the third makes three `negc`. A `tst rN,rN` of an argument that the callee takes as `unsigned char` where ours
  has `extu.b` means the caller's own parameter is the narrow type already (MMI3GApplication `createView`).
- **A second `||` operand that is itself guarded** (`cmp/eq #64; bt body; cmp/gt; bf out; call; cmp/pl; bf out`): `a == 64 ||
  (a > 64 && count() > 0)`, not `(a == 64 || a > 64) && count() > 0` (MMI3GApplication `prepareRoads`).
- **The stack pointer copied to a register and the last stack argument stored through it** (`mov r15,r11` ...
  `mov.l r7,@(16,r11)`, the other arguments through `r15`; GCC 3.4): `expand_call` copies the argument block address to a
  pseudo and cse turns each store back into `r15` along its path. A conditional in that argument ends the path when it is
  expanded in the general shape with two labels, which needs arms that are not the tested operand: `int size = count;` ...
  `f(..., count ? size : 20)`. `count ? count : 20` (and `== 0 ? 20 : count`, `?:`) is expanded as "store, test, store" with
  one label that cse skips around. An inline function or a statement expression in the argument is computed before the
  block. The copy is one more call-saved pseudo, so it also shifts the registers of what lives across the call
  (MMI3GApplication `requestValueListByDevCtrl`).
- **Narrow arguments loaded and extended into registers of their own before the other arguments are set up** (`mov.l
  @(56,r14),r2; extu.b r2,r2` early, stored to the stack slot much later; GCC 3.4): each goes through an inline conversion
  function (`static inline unsigned char toByte(int value) { return value; }`), which is computed before the argument
  block. A plain narrowing argument is loaded, extended and stored in one go through `r1`. When some arguments of a call
  show this, try it on all the narrowing ones: the extra pseudos also decide which addresses get the call-saved
  registers (MMI3GApplication `requestRouteSegments`: four of eight).
- **`mov #-1,r1; and #2,r0; tst r0,r0; negc r1,r1` for one flag bit**: the mask came from an inline function's parameter,
  `int isSet(unsigned flag) const { return (m_flags & flag) != 0; }`. A mask written as a constant is folded to a shift and
  `and #1`; a `bool` return adds `extu.b` (`CGMapView::show`).
- **`cmp/pl` on a 0/1 result** (`mov #1,r3; cmp/pl r3`): an inline `bool` comparison tested as `(int)(a == b) > 0`. With an `int`
  return the test is folded away (`CGMapView::setArea`).
- **An argument kept in its stack slot or register across calls where ours reloads or copies it**: top-level `const` on the
  scalar parameter (`void send(const int id)`) (`CGMap2DProxy` requests).
- **`-fno-force-mem` for a swapped sum**: `mov index,r6; add base,r6` where ours adds the index to the base came from the flag, not the source
  (`CGNameImageTable`); 25 source forms had changed nothing. Run the flag sweep before varying the source.
- **Shared arms of a ternary**: a value assigned with `x = cond ? a : 0` keeps the subtraction in the variable's register and leaves the zero in the
  delay slot, `if (cond) x = a;` narrows it early (`CGMapView::setOrientation`).
- **`(a && b(T(x))) != 0`**: when a temporary with a destructor is in the condition, GCC keeps the result in a flag. Written plainly the flag is a
  `bool` (`extu.b` before each `tst`), compared with 0 it is an `int` (`CGMapView::findObject`).
- **Empty destructor on a small struct**: a temporary of a class with a destructor is copied member by member (load, store, load, store); without
  one all loads move ahead of the stores.
- **`const` on a by-value parameter** moves the spill of that parameter behind the first stores of the body, and keeps values cached across calls.
- **View taken inside the test**: `if (event.isFor(this)) { View *view = event.view(); ... }` keeps `this` and the equal pointer in two registers;
  a local compared with `this` merges them (`CGMapView::frameComplete`).
- **Nested structs in a big constructor**: members initialised flat are addressed from a shared `this + K` base, an inlined constructor of a nested
  struct uses its own base register. The base registers tell which members form a struct.
- **Chained zero**: `text[0] = i = 0;` shares one zero register between the store and the loop test (`cmp/hs` against it).
- **Increment before a destructor**: `while (i < n) { T x(...); ...; i++; }` runs the increment before the destructor of `x`, a `for` after it.
- **Point and size are two classes**: two members of the same class whose inline constructor or accessors run back to back can swap stores or hoist
  loads. A `Size` class next to `Point`, with the same two ints, matched both `CGMapRect` constructors after every initialiser order had failed.
- **`-fstrict-aliasing` shows in the schedule**: a `float` loaded ahead of pending `int` stores through another pointer needs it; with
  `-fno-strict-aliasing` the load stays behind them (`CGMapScaledArea`).
- A by-value class argument that contains an inline accessor call (`addJob(segment.id(), 8)`) is built before the vtable is read; a plain
  member (`addJob(segment.m_id, 8)`) after it. The same holds for the left side of an assignment: bind the call result to a reference first.
- A value read again before another argument's call sits in a local: `int id = event.m_function; trace.warning(f, name, id, text().c_str());`.
- `x == 1 || x == 3` behind an inline accessor gives `movt`/`or`, written out in the condition it gives two branches.
- An override of a secondary base's virtual needs a thunk, which crashes this compiler; give the base's virtual another name.
- A branch whose delay slot comes from the target instead of the fall-through side has the other prediction: `x > 0 || x == 0` gives the same
  `cmp/pz` as `x >= 0` but predicts the skip.
- `list[i]` as the argument of a virtual call: with the out-of-line `operator[]` called directly the vtable is read first, behind an inline
  accessor (`T *child(int i) { return m_children[i]; }`) the list call comes first. Use the accessor everywhere in the function.
- **`a && b` of two cheap comparisons gives `and; extu.b; tst`, the target only `tst`:** put the condition in a
  `static inline int` function. If the target has two branches instead, put only the second comparison in such a function.
- **A comparison leaves 0 or 1 in a register (`mov #0,r7 ... mov #1,r7; tst r7,r7` or `cmp/pl r7`):** an inline `bool operator==`;
  with `int` the compiler jumps straight. `cmp/pl` is `(a == b) > 0`.
- **A constant address is loaded again right after a loop that uses it too:** the loop is an inline function with `return` in the
  loop; written in place, the code after the loop shares the register.
- **Field arguments are read into registers before a call in another argument:** they come from inline accessors, not from the fields.
- **An index from an `unsigned short` field: `mulu.w` or `extu.w; mul.l`:** the second comes from an inline accessor that takes the index
  as `int`. The first is the plain `m_nodes[m_streets[i].m_first]`.
- **A loop that walks from element to element back to its start** reuses the parameter as the running index and keeps the start in a
  copy: `while (street != start && --i >= 0)` gives the test at both ends with the counter loaded in the delay slot.
- Two zero registers stored to a stack pair before a call are one 64-bit zero (`unsigned long long now = 0`): QNX `ClockTime` takes
  `unsigned long long *`, not a time structure.
- A callee kept in r0 rather than r1 returns a value, also when the caller drops it.
- An increment stored in the delay slot of the test (`bf.s; mov.l r5,@(28,r10)`) is `if (count >= ++m_index + 1)`.
- **A flag word read by shift and mask that matches except for registers** may be bit fields: the extraction then keeps its own copy.
- `const int hasAll = a && b; if (hasAll)` gives `negc`/`negc`/`tst r1,r2`; `if (a && b)` on the same operands adds `and` and `extu.b`.
- When only the order in which the prologue stores parameters differs, declare the by-value parameters `const`. Reference parameters on the stack are
  copied into the frame at entry, pointer parameters are read from their slot: a frame that is too small by 4 per parameter means references.
- **Several trace checks in one function that each get their own stack slots**: scope and check are two members of one class with an
  inline constructor, not two locals in the block (MMI3GApplication `nav/gdbCheck.h`).
- **A zero stored from the register of a pointer that was just found null**, instead of a fresh `mov #0`: the check and the exit are two
  tests, `if (!p) CHECK(...); if (!p) return;` (MMI3GApplication `nav/CGdbCoordinateRectSet.cc`).
- **A `double` difference computed in the register of the minuend's call result**: the start variable is reused,
  `start = now() - start;` (MMI3GApplication `nav/CGTerrainGetContainerTask.cc`).
- **The trace info address reloaded in every early check** where ours keeps it in a saved register: `const T *info = &x;` (not `const` itself)
  at the top, used by the scope, the early checks and the first loop. Later checks name the global again (`nav/CGTrailController_clearPoints.cc`).
- **A loop's start values computed from the argument register** (`mul r1,r7` against `r9`): copy the parameter into a local at the top
  (`int index = first;`) (`nav/CGdbRawRouteContent_moveAlong.cc`).
- **`bra X; mov #0,r0` once for several early returns**: one `if` with all conditions. An operand behind an inline `int` predicate keeps its own
  branch; plain comparisons joined by `&&`/`||` are folded into `movt; and`.
- **An unused `mov #0,rN` in a delay slot before a flag's test**: the flag is cleared again inside the outer `if`
  (`if (hasRight) { flag = 0; if (...) flag = 1; }`). This also shifts the register priority of the neighbouring flags.
- **`last - count + 1` kept in the loop condition** is not hoisted like `last -= count; ... <= last + 1` is.
- **`mov #1; cmp; bf.s; and; mov #0`**: `ok = isGood & x <= limit;` in one expression, with a separate variable for each stage of the check.
- **`(a | b) != 0 ? x : y`** drops the `extu.b` of a condition written in place, without an inline helper and its different frame.
- **A pointer passed as `p ? p + 28 : 0`** is a cast to the second base. The first base needs a virtual function to stay at offset 0.
- **A value reloaded after `strcmp`** although nothing changed it: `-fno-builtin-strcmp`, since the builtin is pure.
- **Arguments of a call evaluated after the stack is adjusted**: they are direct calls of declared functions. An inline call in an argument is
  computed before; to get that order for a real call, put it in a local.
- **Stack parameters copied to their own frame slots at entry**: they are declared `T *const p` or `const int n`.
- **A 4-byte gap at the frame's start**: an empty scope object with a destructor. A class with a user-declared destructor or copy constructor takes
  its slot where it is declared; an 8-byte class without one gets it late.
- **`jsr @r0` or `jsr @r1`** with no other pressure: through `r0` the callee returns a value, through `r1` it is `void`.
- **`movt; neg; and`**: `if (err) ok = false; return ok;`. **`mov #0; ...; mov #1; tst`**: `int ok = a() && b(); ok = ok && c();`.
- **Count and counter in two registers**: the loop variable is a copy (`for (int i = count; more(i); i--)`).
- **`names[n] = p; n++;` or `names[n++] = p`** decides which of the two gets the better register; so does a separate variable for each address
  step instead of one moving pointer.
- **A copied small class saved with `pr`**: its copy constructor calls an inline copy constructor of the base.
- "same text" with N-1 of N matching means a different pool entry, branch target or symbol, not a code difference.
- Pointer-to-member call that tests the virtual bit with `and #1; tst`: a hand-decoded call in one expression that reads the members again each
  time, `(cb.m_entry & 1 ? *(Function *)(*(char **)((char *)target + cb.m_delta) + cb.m_entry - 1) : (Function)cb.m_entry)(...)`.
- `if ((a || b) != 0)` keeps the condition in `int`: no `extu.b`, and temporaries in it keep their own frame slots. An `int` inline predicate
  (`isEither`, `isEmpty`) does the same where `bool` adds `extu.b`.
- Temporaries of small classes (two `int`s, two `double`s) reuse one frame slot only when the class has a declared copy constructor. Without
  one they start in a register and every use gets a new slot (frame too large).
- `memset` of a local table, then a constructor call for each entry with all temporaries destroyed at the end: the array is the member of a
  struct (`Table table = {{ Entry(...), ... }};`).
- A member address computed before a branch in an argument, and a constructor address shared between two members: the first member is a class
  that holds the object and has an inline constructor. A null check on the address of a member is an upcast inside such an inline function.
- One register holds 0 for a whole constructor and is stored in pairs on the stack: two `int` arguments, not a null member pointer, which is
  a register pair.
- `mov.b` without `extu.b` before `tst rM,rN`: the flags are `char`, not `unsigned char`.
- `base + 1636`, then `+ 188`, only for the first member of a part: that part is a base class at 188 and its first member is at offset 0.
- A second vtable pointer loaded from its own constant, not by `add`: more than 127 bytes between them, so declare all virtual functions.
- A `return` value or default that stands last: wrap the body in the positive test and return the default after it.
- **`mov rA,r5` before an indirect call where ours computes straight into r5**: when rA is r6 or r7 the value is probably passed twice,
  as a further argument (`filter(context, branch, branch)`, `xacScanFarTree`: 22 to 0, a callee-saved swap elsewhere went with it).
- **Swaps of two loaded words interleaved** (`swap.b r8; mov.l @r3+,r4; swap.w r8`): one asm statement per instruction, not one asm
  with three (`xacReadTmcPoints`).
- **Post-increment reads folded onto a base that stays live** (`@(8,r4)` for `@r3+`): cse knows the copy; an empty
  `__asm__("" : "+r"(position))` right after it keeps the walk.
- **A spilled local whose slot lies above that of an inlined helper's result**: declare it after the helper call (`xacGetName`, `mark`).
- **Two argument moves swapped before a call whose result is unused** (`mov r0,r6; mov r8,r5` for `mov r8,r5; mov r0,r6`, the
  last argument in the delay slot): the callee returns a value. Declare it `int`, not `void`
  (`CASWDLSvmManager::reportStatus`, the error data `write`).
- **A variadic argument read as `mov.l @(0,r8)` after the call that evaluates the next argument**, `r8 = object + 64` set before
  that call: the object is a reference local bound before the call (`T &packet = list.at(i);`) and the argument is the plain member
  (`packet.m_state.m_model`), with the argument before it in an `int` local. An accessor gives `@r8`, a plain `list.at(i).m`
  evaluates the last argument first (`CPNavDBChecker::checkVersions`).
- **A loop index and a list address swapped between two callee-saved registers, a temporary destroyed before the next call**: the
  call after the loop sits in its own block with a reference local for the indexed element and a named object built from it
  (`{ const CHBString &name = paths[i]; CSwdlString path(name); reader.setPath(path); }`); `reader.setPath(CSwdlString(paths[i]))`
  forms the receiver's address before the constructor call (`CSWDLDevCtrl::requestSetRelease`).
- **A constant passed by address loaded into `r2` where ours reloads it into `r0`**: ours shares one zero pseudo over the whole
  function, which gets no register and is reloaded per use. An empty `while (false) { }` in front of the call starts a block that
  cse does not follow into, so the constant gets its own block-local pseudo (`CPMMERecDBLCtrl::updateAfterFileSelection`).
- **A product kept in `r7` across the stores of its factors, the last store in the delay slot of the next call**: the product was
  assigned first, straight to its member, and read back for the second one (`g.m_width = a * b; g.m_chipWidth = b; g.m_interleave = a;
  g.m_total = g.m_width;`). A local or a chained assignment computes it after the factors are dead and takes `r1`
  (`CSWSecureSilicon::map`).
