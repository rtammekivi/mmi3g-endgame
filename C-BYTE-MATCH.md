# C/C++ Byte-Matching Playbook

Short field guide for turning a disassembled SH-4 function (or a parked near-miss) into byte-identical C/C++. Build mechanics, link layouts and compiler flags live in `WHOLE-BINARY.md`.

## 1. Keep the inner loop under one second

Never iterate through full binary links. Compile the single translation unit with the exact flags from `src/<name>/build.sh` (or the file's `/* asmtree-cflags: ... */` header) and compare the function directly against the firmware binary with relocations masked out:

- Executables with `.bodies` (`io-media-nvidia`, `PSSBSSProcess`, `mme-becker`): `tools/objmatch.py -v --bodies layout/<name>.bodies <firmware-bin> <unit.o> <addr> --dis <fn>` (or `tools/ccmatch.sh` / `tools/matchsrc.sh`).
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

- **`void` vs `int` return type**: declaring a `void` callee as returning `int` marks `r0` live/defined after the call, shifting register allocation and `-frename-registers` across the whole block (e.g. `CNvAudioNVTI::Tick` dropped from 40/192 diffs to 0 by changing `virtual int Notify(...)` to `virtual void Notify(...)`). On SH-4 an `int` callee whose result is unused gets its address loaded into `r0` early (sched2 hoists it); `void` loads it late into `r1` (obex_serverEvent, with obex_sendData a `void` wrapper around a tail call).
- **`long long` vs two `int`s**: on SH-4, 64-bit arguments change register/stack splitting and live ranges (e.g. `CNvAudioNVTI::a5` dropped from 25/192 diffs to 0 once its `(int, int)` pair became the real `long long` used by its sibling `Submit`).
- **Signed vs unsigned**: `cmp/hi` vs `cmp/gt` in a `switch` (`switch (d->flags & 7u)`) or loop bound, `shlr` vs `shar`, `extu` vs `exts`.
- **`static` linkage in the same TU**: GCC 3.3's `mark_constant_function()` automatically infers `pure`/`const` on already-defined `static` functions. Without `static`, `calls.c` assumes a nested call can clobber addressable stack locals (`&x, &y`) and hoists them into callee-saved registers before the call (e.g. making `HWGDrawable_getFadeWidth` `static` eliminated an extra `r13` save and matched `HWGDrawable_drawShadow` byte for byte).

## 4. Read C idioms directly from SH-4 patterns

- **Inline helpers**:
  - A small stack array written via a base pointer (`mov r14,r7; mov.l ...,@(k,r7)`) and read back via `r14` comes from an inline helper taking an array pointer (`hgeglDecodeConfig(idx, id)`).
  - Repeated bit/math sequences whose final step happens inside vs outside the helper (`return 32 - n;` vs `32 - clz(...)`, or `n += expr; return n;` vs `return n + expr;`) control whether the tail `neg`/`add` folds into the caller's register.
  - A global's address held in a callee-saved register and used once as `@(r0,rN)` while its other fields are stored through folded constants is an inline helper's pointer parameter (`helper(&g, ...)` with `b->field`). One store of several branch constants through that register (`mov rK,@(r0,rN)` after `mov #a,rK`/`mov.w X,rK` in each arm) is a store in every arm, crossjumped, not one store of a temporary (btmgr_start).
  - A parameter copy into a callee-saved register (`mov r4,r8` where the outer value stays live) is an inline helper's parameter; moving a block into a `static inline` taking the pointer fixes the copy (bt_l2chEvent, bt_hciDisconnComplete).
- **Initialization point**: initializing a flag/accumulator (`int flags = 0;`) at the top of a function can force a stack spill if earlier code uses all scratch registers; assign it right before its block instead.
- **Bitwise `|` / `&` vs `||` / `&&`**: `tst; movt; tst; negc; or; tst; bt` is a non-short-circuit `(a == 0) | (b != 0)`, not `||`.
- **`tst; subc rX,rX; not; and`**: ce1's store-flag mask on `if (test) x = 0;` (x keeps its old value otherwise), `x &= -(!test)`; `and #1` when x is known to be 1 (`ret = 1; ... if (memcmp(...) == 0) ret = 0;`, sdap_uuidCmp; `if (i == 2) l = 0;`, btlink_infoOpen). No `!= 0` or `?:` spelling gives it (those expand to `negc` with a `-1` register). The THEN block must belong to one test: a `default: return ret;` in the same switch shares the join with the other cases' `ret = 0` blocks and ce1 converts none of them (`0 IF blocks converted` in the `-da` `.ce1` dump).
- **`break` block inline vs after the loop**: loop.c (`find_and_verify_loops`, the `.loop` dump) moves a loop's `x = 5; break;` block to a barrier at the depth of the exit label, e.g. the one after a later `return`. The original keeping it inline before the increment means no such barrier: nest the rest under `if (ret == 0) { ... }` instead of `if (ret != 0) return ret;` (bths_deinit, hsp_deinit, sppcrd_deinit). `-fno-loop-optimize` confirms the pass.
- **Flag updates on a copied flags byte**: `mov rF,r0; or #4,r0; mov.b r0,@rP` (the original) after an earlier `f = l->flags;` is `l->flags |= 4;`: cse reuses `f` for the load and the result gets its own pseudo. `l->flags = f | 4;` ties the result to `f`'s register (`mov #4,r1; or r1,rF`, obex_linkConnect, obex_linkEvent).
- **Volatile globals**: a byte the original stores early and whose `bra` delay slot gets the next block's load instead (dbr skips a volatile store) is a `volatile` object: obex_connected's `*(volatile unsigned char *)&obex_btState = ev;`.
- **Struct assignment vs `memcpy`**: a call to `__movstr_i4_odd` or `__movstr_i4_even` with `r6 = bytes / 8 - 1` (plus 4 for `_odd`) is `*(Struct *)dst = src;`, not `memcpy`.
- **Constant argument set before a branch**: a call argument the original loads into its argument register before an `if`/`else` (and reuses as the value of a store in one arm) is a local assigned that constant before the branch (`code = 1; if (...) { state = 1; fail = 0; } else ...; cb(code, fail);`, btvnd_cmdDone). A parameter tested `ev == 1` gets substituted for that constant and kept in a callee-saved register; `(ev ^ 1) == 0` hides the equality.
- **Constant load hoisted above a branch**: ours `mov.l X,r1; bf L` where the original branches first and loads X in its own block is ce3 (`-fif-conversion2`, IF-CASE-1 in the `-da` dump) moving a one-insn THEN block, left after crossjumping, into the test. A `-fno-if-conversion2` build confirms it; in the source the failure path does something: `if (a == 0 || f(a) > 18) { ret = -1; break; }`, not two plain `break`s (bt_ctl).
- **Parameter spilled late**: a parameter the original copies to another register, or stores to its stack slot, only after the early `return`s means the body after those checks is an inline helper. Its parameters are new pseudos (`if (buf == 0) return 3; ... return helper(buf, &pos, out);`, sdpp_parseAttrs). Nested `ret = 0` reloads of a value already known to be 0 also point to inline helpers that each have their own `int ret = 0;`.
- **Separate compares for same-bodied cases**: case labels that share one body get merged into ranges (`add #-64; cmp/hi`). If the original tests every value with its own `cmp/eq` and then joins, each case stores its own constant (`case 0x40: a = 0x40; break;`); cse turns the constants into the switch value and crossjumping merges the arms. The same goes for an `else if` arm the original keeps that does the same thing as the `else`: write it as a `switch` with both labels.
- **Variable reuse for register conflicts**: a value in a later callee-saved register than ours conflicts in the original with the pseudo that holds ours. Reusing that pseudo's variable for an earlier result (`if (id != 0 && (c = lookup(id, l)) != 0) return;`) creates the conflict; two values the original keeps in one register back to back (`id`, then a length `n`) can be one variable, whose summed refs raise its global priority (bt_l2sigReq).
- **Last call returned with `jsr`, not a sibcall**: a final call whose result goes straight to `r0` and through the shared epilogue, with every other status loaded into `r0` in a delay slot, is plain early returns ending in `return ret = f(...);`. `return f(...)` becomes a sibcall, and a `ret` variable assigned on every path (`ret = f(...); return ret;`, `goto out`) lands in another register with a `mov rN,r0` at the exit (obsrv_getResp).
- **Constant in a local**: a flag constant loaded into a callee-saved register before a branch and inverted with `not` for clearing (`int f = 0x200; if (has(f)) { ... clear(f); }`) comes from a local variable, not repeated literals.
- **Spill-slot load kept behind stores**: reload gives a spilled pseudo's stack slot a fresh alias set that conflicts only with alias set 0, so sched2 hoists its reload above any typed store. If the original loads it after a run of stores to a local message struct, those stores have alias set 0: the struct is reached through a union (`union { struct msg w; } msg; msg.w.type = 2;`, OPPCLIENT_callWriteCb). `-da` dumps show the set as the first number in a MEM's `[N ...]`.
- **Store issued too late**: a store sched2 places later than the original (an independent compare goes first) gains priority from an output dependence: give it the alias set of a later store in the block (`void *arg` stored before a `void *` global field, bt_secModeSet). A global's address loaded in the compare block, before the branch, is a block-local `g = &glob` with a store in every arm. The reverse, a frame store issued before a constant load the original puts first, drops that priority with a type unlike the later stores (`void *type` among `int` fields, obsrv_putStart).
- **Exit with its own epilogue jump**: one failure test of a chain that returns through its own `add #4,r14; bra` into the epilogue instead of the shared `return` block is a `return` placed inline between `goto`s: `if (a > 667) goto bad; if (a > 22) goto ok; bad: return 18; ok:` (bt_chConnectReq; a switch with the `return` under `default:` gives the same).
- **Clamp kept as a branch**: `mov rP,rN` before a `cmp/pz` and `mov #0,rN` on the fall-through is `if (len >= 0) n = len; else n = 0;` into a local; `if (len < 0) len = 0;` and ternaries become `movt`/`neg`/`and` (obsrv_putStart).

## 5. Sweep small hypotheses instead of guessing one by one

When a function is within a few dozen halfwords and 5–10 plausible C shapes exist (return/argument types, signedness, inline boundary, local scope), script a quick sweep in `out/` that compiles all variants and prints each variant's diff count from `objmatch.py`. One 3-second sweep tells you immediately which lever moves the compiler in the right direction—and when none does, park the function with a concise note of what differs and what was ruled out (`CLAUDE.md`) and move on.
