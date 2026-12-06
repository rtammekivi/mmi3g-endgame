# iofs-pfs

Working notes for the iofs-pfs.so whole link (`PLAN.md`); the `linkso.py` procedure is in `WHOLE-BINARY.md` section 6.

## Adding an object

- Add an `object` line with its section spans to `layout/iofs-pfs.link`, and grow it as functions of the same unit are
  added.
- `linkso.py --from-image` gives the addresses of the asm functions it calls; declare those names
  `__asm__("FUN_<address>")` in `pfs.h`.
- Park non-identical functions with `linkso.py --park`, run on freshly compiled objects, not the build's renamed ones,
  and add the bodies to `layout/iofs-pfs.park` with `tools/parkspec.py`.
- Then `make iofs-pfs`.

## Source conventions

- Static names follow the firmware's `Mtp<Dataset>_<Method>` (`__FUNCTION__` strings).
- Parsers use `DATASET_READ(x)` = `do { hr = (x); if (hr != 0) goto out; } while (0)`; getters test the success case
  first (`if (v != NULL) {...} else hr = 24`), string getters `return 24` early.
- `mtp_api.c` is generated: `out/pfs/gen_api.py` writes it from `out/pfs/api_body.c` and `out/pfs/enum.c`, and
  `mtp_datasets.c` is the concatenation of the per-dataset files there. `out/pfs/` is ignored, so those inputs exist
  only in the checkout that made them; where they are present, edit them and regenerate.

## Parked

- pfs_get_object_info (10e00, 175/992 aligned diffs): frame, layout, and all four callee-saved registers (`i` r8, `p`
  r9, `hr` r10, `flags` r11) match once `wchar_t *str` caches `list[i].val.u.str` across the test and `wcstombs` call
  in the `0xdc09`/`0xdc99` cases. Remaining diffs share one register-allocation pattern: the original builds the load
  address in the destination argument register (`mov r14,r4; add #84/92/100/104,r4; mov.l @r4,r4` and `r5` at all 11
  post-`&` stack-pointer loads — though not at `10e96` before `&list` is parsed, which uses `r1` — and `mov r1,r5; add
  r2/r3,r5; mov.l @(24,r5),r5` for `list[i].val.u.str`), loads `list[i].code` into `r1` vs our `r2` against the
  constant, and compares `cmp/hs r1,r8` at `10f04` where ours reuses known-zero `hr` (`r10`). Swapped compares,
  `switch`, split `&&`, `if (hr != 0) goto`, and 14 `-f*` flags were ruled out. In the whole 3GH firmware the
  `mov r14,rN; add #d,rN; mov.l @rN,rN` (r4-r7) shape occurs only at these 11 loads (and once in libstdc++). It is
  not a `(mem (fp + d))` reaching reload: `LEGITIMIZE_RELOAD_ADDRESS` would split that as `add #64,rN; mov.l
  @(d-64,rN)`, so in the original each address was a whole `fp + d` pseudo without a hard register, reloaded from a
  `REG_EQUIV`. A pinned `register struct mtp_objinfo **pi __asm__("r4") = &info; o = *pi;` at the four `info` calls
  reproduces those loads (323 to 314 halfwords off), but the code around them still differs in ways that look like
  wider cse of frame addresses: the original passes `&val` as `add #4,r8` on `&format`'s r8 and reads `val.u.raw`
  through `@(12,r8)` where ours uses `@(40,r14)`, and keeps `p + 0x43c` tied to the dying constant (`add r9,r1`).
  Also ruled out: `count`/`list` in one local struct (498 off), one-element arrays (they get SImode and take the same
  ADDRESSOF path, output identical), `__inline__` (deferred to the end of the unit, same shapes),
  `$GCC_2_95_3_QNX_NTO` on the function (same `r1` shapes), volatile locals.
- MtpDevice_Connect, MtpDevice_Disconnect (4840, 4960; 89/144 and 57/112 off): same destination-register address
  pattern — where `dev->d->t` is loaded as a call argument (except the first `if (dev->d->t != NULL)` in Disconnect)
  the original keeps `d` in r1 and builds `d + 124` in r4 (`mov r1,r4; add #124,r4; mov.l @(48,r4),r4`), uses `mov
  r1,r2; add #124,r2` for `dev->d->t = NULL` in Disconnect, and picks `r4` for `dev->d` at `4914` (Connect) and
  `dev + 0xfc` at `49ec` (Disconnect). In Connect `48d6`, `dev->d->buf.alloc` is also loaded before `0x2000`. All 18
  other functions in `mtp_api.c` match `add #124,r1`. Local `d`/`t`, `do { ... } while (0)`, `static inline` helper,
  and `-f*` flags were ruled out, also as flags for the function alone (`ccsplice.py`): `-O2` (with and without
  scheduling), `-fschedule-insns2`, `-fregmove`, `-frerun-cse-after-loop`, `-fexpensive-optimizations`,
  `-fforce-mem`/`-fforce-addr`, `-fcse-follow-jumps`/`-skip-blocks` and `-g` leave Connect as far or farther off.
  In ours the `d + 124` is a pseudo from `LEGITIMIZE_ADDRESS` at expand time, which local-alloc ties to the dying
  `dev->d` pseudo (`addsi3`'s matching operand), hence `r1`; these loads have no reloads at all (gdb trace). The
  original's `mov r1,r4; add #124,r4; mov.l @(48,r4),r4` is the shape reload emits for an out-of-range
  displacement (`LEGITIMIZE_RELOAD_ADDRESS`, reload register = the destination), so in the original `d + 172`
  probably reached reload unsplit or its `d + 124` pseudo got no hard register. Also ruled out: the offset through
  a variable, the `0x2000` as the unused `mtp_limits[0]` (that one is loaded from memory). A local `unsigned size =
  0x2000;` set at the top of Connect and used once gives the original's alloc-before-`0x2000` order
  (`update_equiv_regs` substitutes the constant at its use) but leaves the count at 89 until the `t` loads match. The
  original's pool holds no `0xac`, so `d + 172` is not a constant in a register. A diagnostic cc1 that keeps `d + 172`
  unsplit until reload gets Disconnect to 105/112 identical, but reload still reuses the dying `d` register (`add
  #124,r1`): the original needs `d` live past the load. Also ruled out (none produce the `mov r1,r4` shape):
  `*&dev->d->t` in any combination of statements (indexed `@(r0,r10)` with `172` in a callee-saved register),
  `T *const`, volatile casts or member, `char *` arithmetic, `t` as an array or union member, inline getters,
  `-Os`/`-O3`/`-fcaller-saves`/`-fomit-frame-pointer`/`-fvolatile`/`-fexceptions`/`-fno-defer-pop`.
  Local-alloc cannot give the address register r4: it ties only through `p` operands, not a MEM's address, and
  r4 is seventh in SH's `REG_ALLOC_ORDER` (r1 r2 r3 r7 r6 r5 r4), so r4 is reload's pick of the output register
  for an input-address reload. Keeping `d` live with `__asm__ __volatile__ ("" : : "r" (d))` in a statement
  expression right after the `d->t` load gives `d` r2 and `d + 124` r1 (93); a dead-output asm on `d` before the
  `open` call, `$GCC_2_95_3_QNX_NTO` (ties the same way), a `d` reassigned before each use (a global pseudo: no
  tie, but both land in r1), `t` cached from `malloc` or for `open`/`close`, a `const` `d` member (2.95 marks only
  static readonly MEMs unchanging, so cse still reloads `dev->d` after calls), `t` in a nested struct or
  one-element array at 124 (same RTL: `get_inner_reference` flattens constant offsets) and `-ffixed-r1`/`-r2 -r3`
  were also ruled out. The original fits `d` being an inner reload register (pseudo unallocated, `REG_EQUIV`
  `dev->d`): no `REG_DEAD` for r1, and Disconnect's `mov r1,r2; add #124,r2; mov #0,r1` is inpaddr r1, address
  r2 and the `0` input reload reusing r1. But `validate_equiv_mem` drops a MEM equivalence at any call, and no
  source leaves a `d` pseudo unallocated (a local `d` across Connect's calls gets r9 and spills `b` instead).
  Disconnect's per-use `dev->d` pseudos already carry `REG_EQUIV (mem (plus dev+0xfc 4))` (`-dl`) and local-alloc
  still gives them r1; Connect's get none because the `256` index register dies in the load. 2.95 leaves a pseudo
  unallocated only under register pressure, across `setjmp` (`REG_LIVE_LENGTH` -1) or with nonlocal labels, so
  block-scoped `T *d = dev->d;` per use or a statement-expression getter changes nothing (57). Even unallocated,
  the expand-time split would reload as `mov.l @(4,r8),rP; add #124,rP`, not the original's `mov r1,r4`.
- The `mov rA,r4/r5; add X,same; mov.l @(d,same),same` shape appears in the whole binary only in these three
  functions; matched callers of `dev->d->t->fn(dev->d->t, ...)` (GetObject, mtp_execute) all use the tied shape.
  In pfs_get_object_info our `fp + N` address pseudos are created late by `purge_addressof` and carry no
  `REG_EQUIV`, so reload cannot rematerialize them into the argument register as the original appears to.
- Ruled out for all three: values computed once into a variable that lives across the calls and is left without a
  hard register because the call-saved registers are taken. Disconnect saves only r8 and r9 (with r12, r14), so
  r10, r11 and r13 are free and nothing in it is short of a call-saved register. In Connect all five are taken (`hr`
  r8, `dev` r9, `arg` r10, `a` r11, `b` r13, `opened` already on the stack); `struct mtp_transport **tp =
  &dev->d->t;` at the top takes r11 and spills `b` (107/128), a top-level `d = dev->d` gives 100/128. In
  pfs_get_object_info `struct mtp_objinfo **pinfo = &info;` at the top stays unallocated but has no `REG_EQUIV`
  (cse writes a `REG_EQUAL` only when the source is already in its table), so it gets a stack slot (466).
  `pinfo = &info;` right after the `OP_GET_OBJECT_INFO` call copies the argument pseudo and gets `REG_EQUIV (plus
  r14 92)`, but global-alloc gives it r11 (433): r11 and r13 are unused in the original's info section too. Forced
  unallocated (`-ffixed-r11 -ffixed-r13`, diagnosis only), reload substitutes the equivalence and loads it as `mov
  #92,r0; mov.l @(r0,r14),r4`, not the original's `mov r14,r4; add #92,r4; mov.l @r4,r4`, so an unallocated
  `fp + N` pseudo with a `REG_EQUIV` is not what the original had either.
- No reload produces the original's `mov r14,r4; add #92,r4` or `mov r1,r4; add #124,r4`. `eliminate_regs`
  substitutes an unallocated pseudo's `(plus r14 92)` equivalence into the MEM, and `find_reloads_address`
  reloads the displacement into r0. Reloading a whole `(plus reg const)` emits the constant first (`mov #N,rR; add
  reg,rR`, `gen_reload`). The same holds for
  LEGITIMIZE_RELOAD_ADDRESS's `d + 124` base. So in all three functions the address is an `addsi3` pseudo that
  the allocator put in r4, and `d` stays in r1 because it is not tied to that pseudo. A `static __inline__` helper
  holding the info section with `&info`, `&format` and `&ws` as pointer parameters changes nothing in the loads
  (integrate folds the constant address back in, `mov r14,r1; add #92,r1`; 433/1008 with a larger frame).
- The r4 comes from global-alloc, not from local-alloc or the passes after reload. Ours already has `mov r14,r1;
  add #92,r1; mov.l @r1,r4` in the `.greg` dump: the purge-created address pseudo is local (one block, one death)
  and local-alloc never ties a register used only inside a MEM address. `reload_combine` only forms `@(r0,rN)`
  addresses and `reload_cse_move2add` only turns constant loads into adds; neither renames r1 to r4. global.c
  `set_preference` strips one level from a SET source (`(mem P)` → `P`, `(plus P c)` → `P`), so `(set (reg r4)
  (mem P))` gives a global pseudo `P` a preference for r4. A test with `pi = &info;` set in one block and `*pi`
  loaded into an argument in the next, with no call between, gets exactly `mov r14,r4; add #80,r4; ...; mov.l
  @r4,r4`. So the original's address pseudos were global (referenced in more than one block or dying more than
  once) and short-lived. A pointer variable reassigned (`pi = &info;`) just before each use in the same block
  does not get there: cse replaces `*pi` with `info` and deletes `pi` (323, unchanged). Still open: which source
  shape keeps a per-use address pseudo global while its set stays right before the load, as in the original.
  The same preference would put Connect's `d + 124` in r4 only for a MEM whose address is that pseudo itself, but
  Connect's loads are `@(48,r4)`, so `(plus Q 48)` gives no preference.
- Global address pointers made opaque to cse reproduce all eleven loads. A `**pi`, `**pw`, `**pd`, `**pe` or
  `**pl` assigned just before each use as `pi = &info; __asm__ ("" : "+r" (pi));` and read as `*pi` gets r4 or r5,
  the load's destination. Argument addresses go in a statement expression, `get_filename(*pi, ({ pw = &ws; __asm__
  ...; pw; }))`, or cse ties `pw` to the argument's call-crossing pseudo. Each pointer needs its own variable per
  destination register, and a new assignment after every call, or it crosses a call and takes r8. With these,
  pfs_get_object_info drops from 323 to 304, and the info section differs only in pool offsets and the `&val`
  shapes. The first half still has `cmp/hs r1,r8` and `list[i].code` loaded into r2 instead of r1. Each
  `list[i].val.u.str` is built as `mov r1,r5; add r2,r5; mov.l @(24,r5),r5`, the same pattern one level deeper,
  where `(plus E 24)` gives `E` no preference. The asm is a probe, not the original source; `__asm__ ("" : "=r"
  (pi) : "0" (&info))` instead gives 448.
- Connect with an opaque global `d` per use (`({ d = dev->d; __asm__ ("" : "+r" (d)); d; })->t`) loses the tie:
  `mov.l @(r0,r9),r7; mov r7,r1; add #124,r1; mov.l @(48,r1),r4`. The `d + 124` pseudo stays local and takes r1
  (109/160, 118 when the first store also uses it).
- At none of the 11 sites does the original have a label or branch between `mov r14,rN; add #N,rN` and the load:
  the only branch targets there are the first instructions (`11346`, `11400`, `11550`, `1156c`). The info section
  has no backward branch either, so no loop and no block boundary at the site makes those pseudos global. Wrapping
  the info section in `do { } while (0)` or `for (;;) { ...; break; }` gives 323. A reassigned pointer read as
  `pi ? *pi : 0` gets folded by cse (412).
- global.c (`global_alloc`, the `REG_DEAD` loop after `set_preference`) also merges preferences between two global
  pseudos when one dies in any insn that sets the other, not only in copies. An address pseudo `E` dying in `(set
  X (mem (plus E 24)))` therefore takes the r5 or r4 preference of a global `X` copied into that argument
  register. That route covers the `(plus E 24)` loads of `list[i].val.u.str` and Connect's `(plus Q 48)`, but
  only if both the address and the loaded value are global pseudos.
- local-alloc leaves a single-block pseudo to global-alloc when it dies more than once, or when its preferred class
  is likely spilled (size 1, e.g. R0_REGS) and it has an alternate class. Neither applies to our address pseudos:
  the `-dl` dump lists each `fp + 92` pseudo as `used 2 times ... in block N; set 1 time; GENERAL_REGS or none`.
  purge_addressof runs after cse and creates a fresh pseudo per use with `force_operand`, so nothing reuses or
  re-sets one within a block. A local that never goes through ADDRESSOF (a promoted `short`, so stack from the
  start) is in cse's view from expand on. cse then keeps its address in one pseudo across every call in the block:
  `mov r14,r8; add #80,r8` once, then `mov r8,r4` and `mov.w @r8,r4` around two calls. That is the original's
  `&format` in r8, not the per-use rebuild. On SH, locals' frame offsets are final at expand time (no
  outgoing-argument area), so an SImode stack local above 60 would also be split by LEGITIMIZE_ADDRESS into
  `fp + 64` and `@(d - 64)`.
- Without asm, a pointer to the `d + 124` block reassigned at each use gives Connect's and Disconnect's load shape:
  `struct mtp_tsub { char pad[48]; struct mtp_transport *t; int xb0; } *l;` and `l = (struct mtp_tsub *)((char
  *)dev->d + 124); t = l->t; t->close(t);` with one `l` and one `t` for all sites. `l` sets and dies several
  times, so it is global, and cse cannot fold it as it folds `pi = &info`. Its preferences are the dying local
  `d`'s r1 (`set_preference` sees `d` already allocated) and `t`'s r4 (merged on the death in `t`'s set).
  `find_reg` takes the lowest-numbered preferred register, so `l` lands in r4 only when it also conflicts with r1.
  In Disconnect that happens when `l` also serves `l->t = NULL`, where the zero takes r1 (57 to 12 off).
  What remains: the original's store uses another pseudo (r2), and the tail's `dev + 0xfc` is in r4 with the zero
  in r3. That is the `B` of MtpDevice_ResetSession (`5d00`, the same three stores with `dev` in r4), which looks
  global: `dev`'s r4 copy preference merged on its last use. A 192-way sweep (each site's `dev->d`, `d + 124`
  and `t` direct or through `d`/`l`/`l2`/`t`) found nothing below 12, and the tail as a `static __inline__`
  helper changes nothing. Connect with the same `l`/`t` and `unsigned size = 0x2000` is 46 off (from 89): `l`
  takes r3 (preferences 3 and 4), and the original's end store has both `dev->d` and `d + 124` in r4.
- `-ftest-coverage`, `-fgcse`, `-fpic`, `-f[no-]strength-reduce`, `-f[no-]thread-jumps`, `-fno-cse-skip-blocks`,
  `-fstrict-aliasing`, `-fno-peephole` and `-fschedule-insns` leave all three functions as far or farther off.

## pfs_mtp.c

- Check a function without a full build with `out/pfs/cm.sh src/iofs-pfs/pfs_mtp.c ef20` (text) and
  `out/pfs/ro.sh` (strings in `.rodata` order).
- `TRACE((...))` is `if (0) fs_log(...)`: the original was built with its traces compiled out, but their format
  strings are in `.rodata`, so each one has to sit at its place in the source. The option table strings carry their
  usage hint behind an embedded NUL (`"debug\0?=<level>"`), and both option tables are static locals of
  pfs_options, declared after the three default DRM file names.
