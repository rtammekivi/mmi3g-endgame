# libpdiparser

`make libpdiparser hnav` is byte identical with the functions under Parked spliced in as bodies from
`layout/libpdiparser.park`; their near-miss C is in the units, and there is no asm tree left.

- Link: `crti crtbegin <units/objects> libpal_core.so libm.so.2 libasound.so.2 libsocket.so.2 libgcc.a libc.so.2
  crtend crtn`, ld 2.16.1 `-z now -z nocombreloc`, version script exporting `PDIParser_*` as `VERSION`,
  `mkifs_strip.py --size` of the original. Runtime as libpal_audio: `SHARED=1` crt objects and libgcc's
  `__set_fpscr` (`0x8b1c`, `__fpscr_values` at `0x19ebc`).
- Exports are only `PDIParser_GetVersion` (returns `"2.0.10"`) and `PDIParser_GetInterface`, which fills the
  ten-entry function table at `0xa2e0`. Everything else is static. Function entries come from `bsrf` targets, that
  table and a recursive-descent walk of the rest (`layout/libpdiparser.bodies`, one range per entry).
- `.data` holds the keyword tables (`0xa30c`-`0xaa40`, pointers into `.rodata`) and about 61 KB of plain tables
  up to `0x19ebc`. The GOT names seven `.rodata` globals at `0x9124`-`0x919a` (the GSM 7-bit alphabet tables).
- Compiler flags are libpal_core's: GCC 3.4.4 `-Os -fPIC -ffunction-sections -fno-gcse -fno-unit-at-a-time
  -fno-omit-frame-pointer -falign-*=1` (frame pointer and `pr` saved even in leaf functions), plus
  `-fno-zero-initialized-in-bss`: the init flag at `0xaa58` is a zero static in `.data` and the library has no
  `.bss`. `-funit-at-a-time`,
  `-O2` and `-fomit-frame-pointer` all match fewer functions.
- `codec.c` (`0x4e30`-`0x83a0`) holds the text codecs (base64, hex, GSM, Latin, quoted-printable, Shift-JIS, UCS-2, UTF-16); the functions other code calls
  are `static` (global ones would go through the PLT). The unit gap after it would get `.p2align 5` from
  linkso, which moves `.text`; `textalign 2` in the link file caps it. Patterns: `if (pos < *size) {...} else
  return 4;` (the early `return 4` places the block wrongly), converting a character in place (`hi -= 87`), a
  separate `err` with `ret = 0` in its own `else`. A `switch` arm that maps a value to itself is written with the
  constant (`case 0xbb: code = 0xbb;`) so GCC reuses the compared register; separate labels per value keep GCC
  off its bit-test lowering; a clamp is `if (x <= max) ch = x; else ch = repl;`. Calls into `utf8.c` need a `visibility("hidden")` prototype.
- The GSM tables at `0x9124`-`0x91a4` are `codec.c` globals reached through the GOT: `unsigned short` arrays get
  4-byte alignment from GCC, `short` arrays 2, so they are `short` (readers keep `unsigned short code`). linkso
  renames them for GOT order; `build.sh` applies `units/redefine.txt` to the objects.
- The Shift-JIS pair tables (`.data` `0xaa5c`, by UCS, and `0x1231c`, by code, four zero slots each) are `sjis.h`,
  generated from the image. A table scan matches as `p = &t[lo]; e = &t[hi]; for (; p <= e; p++)`; the plain `p <=
  &t[hi]` form swaps the two registers. An inlined single-caller helper is `static __inline__`. Two `return 4`s that
  share one block are one `return 4` reached by a `goto`; a function that advances `dst` copies it first (`char *d =
  dst;`).
- `utf8.c` (`0x83a0`-`0x8b1c`, `.rodata` from `0x91a4`) is the last unit: UTF-8 helpers, hex codec and the two
  trace callbacks. The uncalled functions there and elsewhere are globals hidden by the version script, not
  statics. `max` is written `lb < la ? la : lb`; the trace callback tests each failure in its own `else if`.

- `pdiparser.c` covers `0xf88`-`0x4e30` in address order (the parser is one unit owning the keyword tables);
  its calls into `codec.c` and `utf8.c` use `visibility("hidden")` prototypes. The context is one 0x14f0-byte struct; the six
  status words `GetInfo` copies are a nested struct at `0x1494`. Patterns that matched: else-if chains for argument
  checks (`||` gives `movt`/`or`), lookups indexing `p[i]` with `ret != -1` in the loop condition, `if (found ==
  1) break;` inside a `do`/`while (i < 10)`, and `GetInterface`'s check as `compatible = sscanf(...) == 3;` then
  one `if (...) compatible = 0;` per condition (if-converted to `and` with `-(cond)`).
- The keyword tables (`0xa308` object types, `0xa350` parameters, `0xa758` properties) are defined after
  `PDI_Reset`, so their strings follow its `""`; `0x21f4` fills the length fields at startup. Property 45's name
  is a separate empty string at `0x9080`, written `"\0"` so GCC does not merge it with `PDI_Reset`'s `""`.
  Whitespace tests are nested `if`s (`&&` gives `negc`/`tst`).
- Initialized statics are emitted where they are defined, so `pdi_initialized` follows the tables. The four zero
  bytes after `"02: multiple BEGIN detected"` (`0x90ac`, unreferenced) are part of that literal (`...detected\0`):
  an unreferenced literal is never emitted, and a separate `""` would merge with `PDI_Reset`'s.
- `PDI_ParseLines` (`0x249c`-`0x4e30`) is the line tokenizer `PDI_Parse` calls with `(ctx, state, buf, fill, tok,
  &pos, &len)`. The original has all its scanners in one body: they are `static __inline__` helpers, and
  `PDI_ScanLine` needs `always_inline` (it is over GCC's limit). The property table's fourth field is a hook called
  before each property's callback; the MIME headers (38-44) all call entry 40's.
- Argument checks that are all empty `else if` arms with the work in the final `else` (`PDI_ObjectLookup`) and
  `PDI_Status` as `switch (mode)` with cases in the order 2, 1, 3, 4 and an inner `switch (node->prop)` match.

## Parked

- `PDI_ParseLines` (4792 of 5322 halfwords): ours is 10128 bytes against 10644, with every callee called as often
  as in the original; register allocation and frame layout differ throughout, so nothing lines up. As flags for this
  function alone none of 20 tried (`-O2`, `-fomit-frame-pointer`, `-fno-*` for cse, crossjumping, scheduling,
  aliasing, renaming, reordering, if-conversion, loop, rerun, caller-saves, regmove) gets much closer.
  The original spills `ret` (slot 40, after `buf` 28, `fill` 32, `tok` 36) and keeps `room` in r10 and the copy
  destination in r13. Ours gives `ret` r13 and leaves both unallocated, and the seven copies of the callback tail
  (cases 31-37), whose reload registers rotate, need `ret` spilled. Shapes that move the control flow toward the
  original without fixing that: nested `if`s for the argument checks with `tok = t` copied after them (its own
  slot 36), the fold path first (`state1328 != -1`), `ScanFold` before `ScanQpFold`, `switch (ret)` in both
  property branches with `dst = ctx->name + rawlen`, and `pdi_properties[i]` instead of `[37]` (the `0x250`
  base). Ruled out for `ret`: `volatile`, taking its address, a separate callback result (flips the block layout)
  and a separate fold-path `space`. Also left: `QpFold`'s `'\n'` case, which the original branches with
  `lines++; cr = 0` in both arms where ours if-converts to `and`, and its `wait = 1` store before `wait = 1 - eq`.
  An `r13` dummy held over the whole body (`register int k __asm__("r13")`, set by an empty `asm` before the checks
  and used by one before the final `return ret`) spills `ret` to slot 40. With every argument check a nested `if`
  (`tok = t` inside them) it also gives the original's `bt`/`bt.s` chain, but the frame is `0x16c` against `0x150`
  and ours spills far more (`@(36,r14)` 102 uses against 43): still 4850 halfwords differ, nothing lines up.
  The extra spills are the stack arguments `pos` and `len`: ours copies each into a new frame slot and reloads it
  about 75 times. Their pseudos are set once with a `REG_EQUIV` to the incoming argument slot, cross 187 calls and
  get no hard register, yet reload still gives them fresh slots. `const` on `pos`/`len` in every inline helper and
  in `PDI_ParseLines` shrinks ours to 9824 bytes (4638 halfwords differ) but keeps the two slots.
  Checked against the dumps: in the plain draft `pos` and `len` themselves keep their `REG_EQUIV` and are read
  from the incoming slots (`0x174`/`0x178` off `r14`, as in the original); the extra slots belong to the
  inlined helpers' parameter copies (one pseudo per inline instance, never propagated with `-fno-gcse`). The
  inliner drops a copy only for a `const` helper parameter whose argument is a `const` decl; a `const` parameter
  gets a `/u` incoming MEM (`maybe_set_unchanging`), which reload refuses as an equivalence, so `pos`/`len` then
  get slots of their own. A `const` local copy (`char **const pos = pos_;`) gives the same 9828 bytes. All these
  shrink the frame to `0x108`; the plain draft's frame is the original's `0x150`, so the original has the copies
  too and was not written with `const`, a struct or varargs for them: what differs is the allocation of `ret`,
  `room` and the copy destination above. Declaring `ret` last or `room` as `register` changes no byte.
  The original stores `stop`, `add`, `first` (`@(44..52,r14)`) before `charset`, `encoding` and `ret` (`@(40)`);
  those six declared in that order (or `ret` first or last) move the count by 3 halfwords.
  The 516 missing bytes are not missing source: a per-mnemonic count of the two bodies (`objdump`, 5322 lines against
  5064) puts them in two places. The original has 21 `jsr @rN` to our 15: cases 31-33 each keep their own hook and
  callback calls (property hooks at `0x1fc`, `0x20c`, `0x21c`), where ours loads the hook offset and `bra`s into an
  earlier case's identical tail (crossjumped, because our registers there coincide; about 80 lines). The rest is
  frame traffic: the original has 129 more `mov #imm` (`#104`, `#108`, `#112`, `#116`: `@(r0,r14)` slots past 60,
  about 70 more of them) and 34 more frame stores. So the gap is register allocation, not an inlined helper, an
  unrolled loop or a doubled macro.
  Cases 31-37 are identical in the original but for the hook offset; cases 0-30 jump into their tails (crossjumped
  there too). Each tail is `tst r0,r0; mov #0,rN; mov.l rN,@(40); bt.s; mov.l rN,@(44); mov #3; mov #1; store;
  store; mov #0; bra; mov.l @(52)`, with `rN` rotating `r7 r3 r0 r4 r1 r6 r2`: reload's spill-register rotation, so
  the tails stay apart because `ret`, `stop` and `first` are spilled, not because the source or flags differ. The
  source shape is `ret = 0; stop = 0; if (r != 0) { ret = 3; stop = 1; }` (ours `stop = r != 0` gives `negc`);
  with the `r13` dummy that gives the tails exactly, rotation included (draft `out/wip/unpark-libs12/
  pdiparser-tails.c`, 1634 of 5322 lines aligned by `difflib` against 1577 as is, frame `0x168`), but the frame
  stays too large. Flags for the unit: `-O1` 724 aligned (6222 lines), `-fno-crossjumping` 1340 (6002 lines); the
  neighbouring functions all match with the unit's `-Os`, so the flags are not the cause.
  `ret`, `stop`, `add` and `first` are not address-taken or a local struct. The only frame addresses the original
  passes to calls are `&slot12`/`&slot16` (the decode pair) and `&id`/`&id2` (slots 20, 24), the same as ours.
  Slots 40-52 follow `buf`, `fill` and `tok` (28-36) in pseudo order, so they are reload spill slots; a memory
  local would get a slot when it is expanded, below 28. Written as `struct { int ret, stop, add, first; } s;`, the
  four lands at offset 0, the frame becomes `0x14c` and 1494 lines align against 1577.
  Not a source pointer either: the `ctx + 0x12fc` base the original keeps in `r8` across the first `PDI_DataLen`
  (`@(44..60,r8)` for `state1328` to `lastlink`) is SH's address split for `0x1328` (`((off + 4) & ~60) - 4`), and
  ours builds the same base. `r13` takes about 40 unrelated short-lived values in the original (`mov #0`/`add #1`
  counters of the inlined scanners), so no single long-lived local sits there to model.
  Nor `ctx->name` as a pointer local passed to every `PDI_DataLen`/`memcpy`/`memset`/`PDI_Decode` (`char *name =
  ctx->name;` at the top or after the argument checks): 1239 and 1249 lines align exactly, the draft 1632 by
  the same count.
  Recount: 109 `bsrf` each, `jsr` 21 against 15 (the crossjumped tails), 505 non-frame loads each, so no field is
  reloaded more often in the original and no helper is inlined differently; the extra is frame traffic (132 frame
  stores against 97). The draft in `pdiparser.c` is now 1771 lines aligned (from 1577): parameters `bf`, `fl`, `t`
  checked in nested `if`s, then `buf = bf; fill = fl; tok = t;` (declared in that order), and the fold path first.
  That gives the original's checks and its slot stores (`buf` 28 in the `bra` slot, `fill` 32, `tok` 36) with `ctx`
  in `r11`, but `ret` keeps `r13`, `stop`/`add`/`first` slide to 40-52 and the frame grows by 4. Diagnostic: an
  `r13` asm variable set and used once at the top only (so `r13` counts as used in global's pass 0) spills `ret`
  to slot 40 and gives the original's slot use (`@(40)` 33 against 34, `@(36)` 54 against 55; 1846 lines), but
  moves `ctx` to `r10`. So in the original some pseudo allocated before `ret` held `r13` briefly; the source for it
  is still unknown. With the new draft the tails' `ret = 0; stop = 0; if (r != 0) { ret = 3; stop = 1; }` drops to
  1723.
  Now 2054 lines aligned, frame `0x150` as the original, `ret` in slot 40 (30 uses against 34) and `ctx` in `r11`,
  without any asm: the property branch with the `memset` (`prop != -1`, written first) recomputes `room = 0x200 -
  rawlen;` after its `PDI_DataLen` and tests `(*tok)->len <= room` (1955; `room` then takes the callee-saved
  register `ret` had), and both branches are `switch (ret)` (cases 2, 0, 1 in the `memset` branch, 0, 1, 2 in the
  other). Left: the original also keeps the copy destination `ctx->name + rawlen` in `r13` from right after each
  `PDI_DataLen` (and the name offset in `r9`), but a `dst` local for it gets a frame slot (frame `0x154`, 1818-1896);
  `node->len = room - 1` for `0x1ff - rawlen` and the `ret = 0; stop = 0; if (r != 0) {...}` tails (1960-1995)
  score lower.
  Now 2076: the copy destination is `dst = ctx->name + rawlen;` right after each `PDI_DataLen`, a block-scope
  `register char *dst __asm__("r13");` per branch (a plain local, one per branch or shared, takes a frame slot:
  1850-1923; pinned in one branch only, 1690-2056). That gives the original's `mov r11,r13; add r0,r13; add
  r9,r13`. The `prop == -1` branch also as `room = 0x200; rawlen = PDI_DataLen(ctx->name, room); room -= rawlen;`
  and `if (room >= node->len) { room -= node->len; if (room < 0x50) ...} else { node->len = room - 1; ...}` (the
  original's `cmp/ge`, `sub r1,r10`); the same `room = 0x200` form in the `memset` branch or the loop-top
  `PDI_DataLen` drops to 1750-1865. Left there: `r9`/`r10` swapped against the original (ours `0x8d8` in `r10`,
  the cse'd `(*tok)->prop` in `r10`, the `0x200` constant in `r9` copied into `room` in `r8`; the original builds
  `room` in the constant's own `r10`).
  Now 2163: the `memset` branch also as `room = 0x200; rawlen = PDI_DataLen(ctx->name, room); ... room -= rawlen;`
  (alone 2074) puts `0x8d8` in `r9` and `room` in `r10` in both property branches as in the original; `PDI_Decode`
  takes the `0x800` limit as a parameter (`size`, the original's `r10` loaded before the `memset`), tests `dst` and
  `src` as nested `if`s and reads `ctx->charset`/`ctx->encoding` into locals before them (the original's loads ahead
  of the tests; the `enc` slot becomes its `0x118`), and the post-switch test is `if ((unsigned int)(prop - 0x26) >
  6) if (prop != -1)` (the original's branches, not `negc`). Left: the loop-top fold path loads `0x200` into a local
  (`r8`) copied to `room`, where the original builds it in `room`'s `r10` with the `0x12fc` base in `r8`; ours also
  keeps `ctx->state1328` in `r8` there. The same `room = 0x200` form there (or `room = 0x200; ...
  PDI_DataLen(ctx->name, 0x200)`) spills `room` and moves `ctx` to `r10` (1752); `int lim = 0x200; ... room = lim;
  room -= rawlen;`, a `const` `lim`, or moving the subtraction change no byte.
  Now 2292: `PDI_SkipBlankLines` tests `if (pos == NULL || len == NULL) {} else {...}` (the original's `movt`/`or`;
  ours gave `negc` on cse's `-1` from `ctx->state1328`'s register on the `ScanLine` path, which held `r8`), the
  `ScanLine` locals declared `node, p, n, ..., sep, qp, link, begin`, the fold path as `if (ctx->state1384 != 3)
  ScanFold else ScanQpFold` (the original falls into `ScanFold`), and both fold scanners take `(pos, len, room, buf,
  fill, text, textlen)` (the original's slots: `pos` 56, `len` 60, `room` 64; ours still keeps `pos` in `r8`).
  The fold-path `0x200` as an inline helper's parameter or return value (`room = PDI_FoldRoom(ctx, 0x200)`, with
  `room` a parameter, a local or `0x200 - rawlen`, or `rawlen` out through a pointer) changes no byte: the constant
  is a local-alloc pseudo that takes `r8` before global allocates the `0x12fc` base. A block-scope `fr = 0x200;
  ... fr -= rawlen;` gets `r9` but moves `ctx` to `r10` and `ret` to `r11` (1748).
  In the original the `ScanLine` and fold-scanner `pos`/`len` NULL tests read the incoming slots (`0x174`/`0x178`)
  while the bodies use the param copies (`ScanLine` 104/108, fold 56/60): the copies are spilled pseudos there,
  ours get callee-saved registers.
  Now 2337: `ScanFold`'s `'\n'` case as `if (cr == 1) { lines++; cr = 0; soft = 0; } else { lines++; cr = 0; }` (the
  original's branch with `cr = 0` in each arm; `if (cr)` if-converts) and its wait test as `if (lines > 0) { if (wait
  == 0) {...} wait--; }` (`tst`, `add #-1` in the slot, `add #1` back); `ScanMimeParam`'s whitespace test as `if
  (p[i] == ' ' || p[i] == '\t') {} else {...}` and `ScanLine`'s `'\t'` test as `if (c == ' ' || c == '\t') {} else
  break;` (`movt`/`or`, ours had `negc`); the MIME separator skip as `if (c == ':' || c == ';' || c == ' ') {} else
  if (c != '\n' && c != '\r' && c != '\t') break;` (the original's range test `movt`/`or`; it then branches on each
  of `\n`, `\r`, `\t`, which nested `if`s give but they move `n` out of slot 112 and lose 60 lines); and after
  `ScanGroup` a `switch (r)` with a separate `return r` for each of -2, -1, 1, 2 and default (the original's jump
  table at `0x2cdc`, `r` copied to `r10`; `case`s sharing one `return r` give no table). Left there: ours
  if-converts `ScanGroup`'s `if (nl == 1) return 2; return -1;` (`subc`/`not`/`or`) and rotates its loop
  differently (`nl` in a slot, `i`/`n` in `r13`/`r10` against the original's `r4`, `r5`/`r6`); `ret = -1` with
  `if (nl == 1) ret = 2;` branches but spills `ret`. `ScanQpFold`'s `'\n'` case in the `ScanFold` form, with
  `wait = 1; wait -= eq;` (the original stores 1, then `1 - eq`), drops to 2230-2236.
  Now 2532 (frame `0x148` against `0x150`): `ScanParam` and `ScanMimeParam` take `(p, n, v, &v->name, &v->namelen,
  &v->text, &v->len, pos, len)` and use the pointers after their `v->...` initial stores (the original's slots for
  `v + 4`, `+ 12`, `+ 16`, `r13` for `+ 8`; +100); the scanner loops are `for (i = 0; n > i; i++)` (`cmp/gt; bt`
  back, `i < n` gives `cmp/ge; bf`), as are `ScanParam`'s `if (n > i + 1)` and `NextParam`'s `while (n > i)`, but
  not the MIME separator loop (`i < m`, `cmp/ge` in the original too); the `;` parameter loop is `for (n--, p++; n >
  0; n--, p++)` (the original repeats `n--; p++; cmp/pl` at the bottom and keeps `ScanParam`'s `cmp/pl` entry test);
  `Utf8Clean` is a `switch ((unsigned char)text[i])` with `case 0xc0: case 0xc1: case 0xf5: ... case 0xff:` (`bad = 1;
  text[i] = 0;`) and the old test in `default`; `ScanGroup`'s `wait == 1` exit with `ws > 0` is a `goto found` to a
  block after the final return (the original's `pos`/`len` in `r10`/`r13` and one giv pair) and repeats `if (nl ==
  1) return 2; return -1;` there; `ScanMimeParam`'s separator test is `if (c == '\n') {} else if (c == '\r') {} else
  if (c == '\t') {} else break;`. Left: `ScanGroup`'s final `nl` test still if-converts (`nl` in a slot, the
  original's `r4`; a `ret = -1` variable branches but spills it, 2527); its loop bottom is `bf.s` out with a `bra`
  back where the original has `bt.s` back. `SkipBlankLines`' `other > 0` break block is moved before the loop in ours
  (`return`, `!= 0`, `else if`, or `other == 0` in the loop condition: none keep it inline).
  Now 2635, frame `0x150` as the original: the two missing slots were `NextParam`'s, its `last` pointer (`0xec`)
  and the byte at `0x14c`, which is `p[i]` as a QImode temporary (`switch (p[i])`, `*last = p[i]`; a `char c`
  local is promoted to SImode and shared `i`'s word slot). Its dead `cr` is `case '\r': if (esc == 0) cr = 1;` and
  `case '\n': if (i != 0) { if (cr == 1) { lines++; cr = 0; } else { lines++; cr = 0; } }`: flow keeps `cr`, and
  flow2's crossjump drops the test once both arms got the same registers. `NextParam` is now `ret = -2; if (p ==
  NULL) {} else if (n < 0) {} else { ret = -1; while (n > i) {...} }` with exits setting `ret` and its cases in the
  order `'\\'`, `'\r'`, `'\n'`, `';'`, `':'` (bodies are emitted in source order), which gives the original's loop
  exactly (every register); left there is the entry, where the original sets `ret = -1` first and jumps from both
  tests to one `ret = -2` block (`ret = -1` first in any form moves `ret` from `r8` and shifts the loop's registers).
  Every scanner's cases are now in the order of the original's case bodies: `'\\'`, `'\r'`, `'\n'`, then `' '`/`'\t'`
  and the rest (`SkipBlankLines` `'\r' '\n' ' '`, `ScanGroup` `'\r' '\n' ' ' '.' ':'`, `ScanName` `'\\' '\r' '\n' ' '
  ':'`, `ScanParam` `' ' ',' '/'`, `ScanMimeParam` `'\r' '\n' ' ' ';' '/'`, `ScanValue`/`ScanFold` `'\\' '\r'
  '\n'`, `ScanQpValue` `'\r' '\n' '='`; a `' '` whose body is only the shared `(*len)++` tail can sit anywhere),
  and the `memset` branch's `switch (ret)` is 0, 1, 2. Case-order sweeps scored up to 2663 with orders the layout
  rules out.
  Now 2888, every slot up to `0xcc` as the original (named from a `-dg` dump with `slotnames.py`, the original's
  read from its code): `ScanQpFold` is in its layout order `'\\' '\r' '\n' ' ' '='`. Its `len` copy spilled because
  ours moved the `eq == 1` return out of the loop (loop.c's `find_and_verify_loops`), so that block got no givs, the
  loop got shorter and loop.c hoisted the `'='` constant into `r2`; the original keeps the block inline. An internal
  branch with identical arms (`if (buf[i] == ' ') {A} else {A}` around the block's three stores) stops the move,
  but each arm gets its own giv pair (ours 4 pairs, the original 3); the same branch around only the `textlen`,
  `len` or `pos` store, or a shared `return 1` after an `if`/`else if` chain, scores far lower (2650-2718). Its
  `'\n'` case is `ScanFold`'s form with `wait = 1; wait -= eq;`. `ScanName`'s `wait == 1` exit is `if (ws > 0)
  {...return 1;} if (lines == 1) return 2; return -1;` (the `ws > 0` return then leaves the loop as in the
  original and loses its giv pair; `n`, `i` get registers). Locals declared in the original's slot order:
  `ScanLine` `n, node, p` and `link, begin, qp`, `ScanGroup` `i, cr, wait, ws, nl`, `ScanMimeParam`'s `lines`,
  `cr`, `wait` assigned just before its loop (as initializers cse used `wait` for every later zero, giving it 5
  more refs than `lines`, which then lost its register). The fold calls pass `&(*tok)->text, &(*tok)->len` (no
  `node = *tok` before the `if`; +86), `ScanParam`'s and `ScanMimeParam`'s `i + 1 < n` and `ScanMimeParam`'s second-loop `i >= n`
  are `n > i + 1` and `n <= i`, and `NextParam`'s `i++` follows the `colons` test (the original's `add #1` in the
  delay slot and `add #-1` on the exit). The argument checks end in `if (len != NULL) goto ok; ... return ret;
  ok:` so a barrier precedes the `do` loop and the `PDI_NewNode` failure moves out of it as in the original; the
  original also has `buf = bf; bra` before the moved block (`0x24fe`), which no shape tried gives.
  Now 3030: `ScanLine`'s MIME separator skip indexes the copy and advances `p` (`q = p; for (i = 0; i < m; i++) {
  c = q[i]; ... n--; p++; }`, then `ScanMimeParam(p, n, ...)`), so the skipped pointer is `ScanLine`'s `p` in `r8`
  up to the inline entry. That keeps `r8` from `ScanMimeParam`'s parameter copies and gives `i` `r8`, `namelen` `r9`,
  `p` `r10`, `textlen` `r13`, with `v` spilled to `0xd0` as in the original (slots up to `0xe4` match).
  `ScanMimeParam`'s `cr` and `wait` are initialized at their declarations (the original's two zero stores at its
  entry). The callback tails assign their own `cb` (in `r0`) instead of `r`, which took `R0_REGS` preference from
  them and passed it to the fold scanners' return variables; with both `FreeNodes` tests in the `r < 0` block as
  `if (PDI_FreeNodes(..) != 0) ret = -2; else ret = r;` the `ctx + 0x12fc` base there no longer crosses the call
  (the original's `r3`; `ctx->nodes` is reloaded `@(r0,r11)` after it) and `r` gets `r8`, so the fold scanners
  return as in the original (`mov #k,r1; bra; mov r1,r8`). The tails are `ret = 0; stop = 0; if (cb != 0) { ret =
  3; stop = 1; }` (+26 now that `ret` is spilled).
  Left: `ScanMimeParam`'s `wait` takes `r3` by caller-saves (17 refs, 2 calls) where the original spills it to
  `0xe8` and has `nl` in `r3`; every slot from `0xe8` on is one lower. With `nl` pinned to `r3` (diagnostic) `wait`
  takes `r6` and `lines` spills: `wait` outranks `lines` because cse makes it the holder of the later zeros (its
  last use is after `cr`'s). No init order (all 24 for the second loop; declaration or pre-loop for each of
  `lines`, `cr`, `wait`, in every declaration order) and no `if (wait != 0) wait--; else {...}` form changes it. A
  result variable in the fold scanners (`int r;`, one `return r`) changes 7 halfwords. `NextParam`'s entry as
  `ret = -1; if (p == NULL) ret = -2; else if (n < 0) ret = -2;` still rotates its registers (3007); with `return
  -2` for both tests 3032. Also left from before: `ScanQpFold`'s extra giv pair; cases 31-33 still share one tail
  (16 `jsr` against 21).
  Now 3043: `ScanMimeParam`'s second loop `break`s out of the `wait == 0` block and ends in `if (n <= i) r = -1;
  return r;` with `r` a function-level local (the original's loop exit is `mov #-1,r3` into the same `r` as the
  `0`/`2` results), and the blank-line branch sets `r = 0` right after the `continue` test, which gives `r` `r3`
  as in the original. `r` shares `r3` with `wait` (they never overlap), so `wait` keeps it; in the original `wait`
  is spilled, `n` has `r7` and `nl` shares `r3` with `r`. `r = 0` earlier (before `lines = 0`, before or at the
  top of the `wait == 0` block) or an initializer on `r` scores lower.
  Now 3050: `Utf8Clean` tests `if (text != NULL) if (len != NULL)` (the original's two `bt.s`; `&&` gave `negc`)
  with `bad` declared before `count`. Left there: the `len` pointer and the `count` zero swap `r10`/`r13`.
  Now 3079: `PDI_Unescape` takes two unused parameters and the call passes `encoding` and `charset` (the
  original's stack arguments), and the property test before it is `if (prop != 6 && prop != 30 && prop != 16) if
  (prop != 15)` (`negc` for the first pair, branches for 16 and 15). The stack-argument calls now agree.
  Now 3098: both `switch (ret)` arms that set `ctx->param` test `if (grouplen > 1) { if (grouplen < 0x40)
  strncpy } else if (param[0] != 0) memset` (the original calls `strncpy` before `memset`). The 109 calls now
  name the same callees in the same order as the original.
  Still left, tried this round: `wait` keeps `r3` (17 refs) against every init and declaration order of `lines`,
  `wait`, `cr` and `nl` (including `nl = 0` at its declaration, which makes `nl` the zero holder and drops `wait`
  to 14 refs but hands `r3` to `n`), splitting `wait`, `lines` or `cr` per loop, block-scoping either loop's
  `wait`, `for`/`while` and `n > i`/`i < n` for both loops, and `if (wait != 0) wait--; else {...}`. The callback
  tails hang on the same spill: their reload registers rotate through the function's spill registers 4 at a
  time, the original's 7 (`r0`-`r4`, `r6`, `r7`, so 7 distinct tails) against our 6 (no `r6`, so every third tail
  repeats and crossjumping merges it). The original's `r6` reload is the spilled `wait = 0` at `ScanMimeParam`'s
  entry (`mov #0,r6; mov.l r6,@(44,r4)`), so spilling `wait` should also give the 21 `jsr`. `NextParam`'s entry
  forms (`return -2` or `goto` for one or both tests, `ret = -1` first, nested or empty arms) all still score at
  or below the draft. `ScanQpFold`'s pairs are register choices, not an extra giv: `i + 1` parenthesized, an
  `i++` before the stores, or another test in the identical arms all score lower or the same.
  Now 3103: `i = 0;` last in the `!named` block (the original stores `named`'s zero to `*name` and `*textlen`), and
  the second loop's zeros as `cr, lines, wait, nl` with the `'\n'` arm `lines++; cr = 0; wait = 1; nl = 0;`.
  `wait` keeps `r3` because cse makes it the holder of the zeros stored to `v->namelen`, `v->len` and `v->text`
  after the checks (17 refs; 14 without them): it is the zero variable whose last mention is latest. In the original
  that holder is a register variable, `r3` stored to `cr`'s slot before the checks: `int r = 0;` (the result) does it,
  and with `lines`/`cr`/`wait` initialised at their declarations (`named, lines, cr, wait, nl, r`) global gives
  exactly the original's `n` r7, `lines` r6, `nl` r3, `r` r3, `wait` and `cr` spilled, `wait` at `0xe8`, every slot
  to `0x124` as the original, and `if (nl == 0) ... -= 3; else ... -= 1;` gives its branch. That draft
  (`out/wip/unpark-libs26/pdiparser-rholder.c`) scores 3090: the frame becomes `0x154`, since the slot `wait` gains
  was offset in the draft by an extra one in `ScanQpFold` (the loop-top fold path, seg 2), which spills four giv
  slots (three copies of `fill - 1`, one of `buf + 1`) where the original spills one pair: the identical-arms `eq`
  block gives a fourth giv pair (the original has three: `eq`, blank `soft == 0` spilled, blank `soft != 0`).
  Without the identical arms loop.c moves the `eq` block out; with them only around one store, or merged with the
  blank block, it drops to 2915-3051, on either draft. The original also moves `ScanMimeParam`'s blank-line exit
  (`r = 0; ...; break;`) before the second loop (after the `!named` block, which then ends in `bra`), which
  `find_and_verify_loops` does for a block whose conditional jump lands right after it when a barrier precedes the
  target; ours keeps it inline, and `if (textlen > 3) {...; break;} continue;` compiles the same. The callback tails
  stay at 16 `jsr` in both drafts: their rotation lacks `r6` because ours never picks `r6` as a spill register
  (`Using reg 6` never appears in the `.greg` dump), not because of `wait`.
  Global's order at `-Os` is `floor_log2(refs) * refs / live` with the `.lreg` lengths doubled once per leading
  same-constant set (C-BYTE-MATCH); for `nl` to take `r3` it must outrank `lines`, which it can only as the result
  variable's partner in `r3` (merging `nl` into `r` scores 3032-3063).
  Now 3120, from the r-holder draft: `ScanQpFold`'s exits in the `wait == 0` block are one chain, `if (eq == 1)
  {stores} else if (blank) {soft arms} else {...; return 0;} return 1;`. The `eq` block then ends in a jump to the
  shared `return 1` inside the loop, which `find_and_verify_loops` never moves (it only moves a block that jumps out
  of the loop); jump threading later points it at the return label, as in the original. That gives the original's
  three giv pairs: loop.c never combines single-use `DEST_REG` givs (`combine_givs`), so each written `buf + i + 1`
  / `fill - i - 1` is its own pair, and the identical arms were the fourth. An inner `for (;;)` around the `eq`
  stores keeps it inline too (same code). Its `len` copy then lost its register to the `soft == 0` pair (`len` 736
  against 754); `len` as `ScanQpFold`'s last parameter (its copy emitted last, live 186) gives it `r8`, frame
  `0x14c`. Left there: the original has `pos` `r8`, `len` `r9`, `i` `r4` (ours `pos` `r5`, `len` `r8`); a dummy
  `__asm__ ("" : "+r" (len))` after the checks (diagnostic) gives `pos` `r8` but swaps `len`/`i` (3106). The frame
  is one slot short because `ScanName` (`0x2dac`) keeps all four giv registers where the original spills its second
  `n - 1` to `0x130` (`i` in `r9`, `p` in `r6` against ours `r4`, `r7`).
  Now 3151: `ScanMimeParam`'s blank-line exit moves before the second loop as in the original. The blank arm ends
  `if ((*textlen) > 3) { (*textlen) -= 3; *pos = p + i; *len = n - i; r = 0; break; } lines = 0; continue;`: the
  `lines = 0` after it keeps the `> 3` test's target from being a bare forwarder (cleanup_cfg would thread it to the
  loop's continue label), so the insn after the block's jump is the test's target, which `find_and_verify_loops`
  needs; dbr then puts `lines = 0` in the `bf.s` slot (3125). The barrier it lands on is the one after the `!named`
  block, which needs `if (!named) {...; i = 0;} else i++;` (the original's `bf.s; add #1,r8` and `bra` around the
  moved block); `i++;` before `if (!named)` has no barrier there, so the block went before the first loop.
  `if (named) i++; else {...}` scores 3144. The second loop's zeros as `cr, lines, wait, nl` give the original's
  three `mov #0` (3153), and `ScanName`'s `lines` declared after the spilled zeros (`cr, nl, ws, esc, wait, lines`)
  3163; with `lines` after `cr, nl` only, ours stores two zero registers as the original does (`r3`, `r4`) but in
  `r4`, `r5`, and scores 3160.
  Now 3191: a greedy sweep moving one local declaration of a helper to the first or last place per round
  (`ScanValue` `esc` first and `cr` last, `ScanGroup` `wait` last and `cr` first, `SkipBlankLines` `wait` last,
  `ScanFold` `soft` first, `ScanQpValue` `lines` then `i` first, `NextParam` `lines` first), each +1 to +9.
  Now 3506: the same greedy over the helpers' parameter orders (one parameter moved first or last per round,
  callers reordered to match). `ScanParam` as `(p, n, name, pos, len, v, textlen, namelen, text)` alone gave +238
  (3191 to 3429, all over the function, `jsr` 16 to 18): its parameter copies are born in that order, which moves
  their global priorities. Also `NextParam(last, p, n)`, `ScanValue(p, text, textlen, pos, len, n)`,
  `ScanQpValue(len, p, n, text, textlen, pos)`, `ScanFold(textlen, pos, len, room, buf, fill, text)`,
  `ScanQpFold(textlen, pos, room, buf, fill, text, len)`, then another declaration-order round (`SkipBlankLines`
  `cr` first, `ScanMimeParam` `cr` first, ...). Adjacent swaps of parameters and declarations find nothing more,
  and reordering the helpers' NULL tests only +3 (against the original's test order, not taken). These orders are
  priority levers, not the original's source; the frame is still `0x14c` (the `ScanName` slot).
  The callback tails' `r6`: reload adds a register to the spill set only when `find_reg` picks it for some insn,
  which in `REG_ALLOC_ORDER` (`r1 r2 r3 r7 r6 r5 r4 r0`) needs `r1`, `r2`, `r3`, `r7` all held by live pseudos or
  other reloads of that insn while `r6` is free; ours never has such an insn (`.greg` picks only `r0`-`r4`, `r7`).
  The `mov #0,r6` before `ScanMimeParam`'s zero stores is `lines`' own set in both (stored for `wait` by
  inheritance), so it is not that reload.
  Now 3526: the same greedy over the void helpers, `ScanLine` and `PDI_ParseLines`' own declarations
  (`ScanValue(n, p, ...)`, `ScanQpValue(len, pos, p, ...)`, `PDI_Decode(cs, ctx, ...)`, `encoding` declared last).
  Now 3658, 21 `jsr` as the original: every callback tail is `if (cb == 0) { ret = 0; stop = 0; } else { ret = 3;
  stop = 1; }`. With the stores first, `cb` held `r0` at the first zero reload, so one tail skipped `r0` in the
  rotation and cases 31/32 merged with 36/37; the `r6` theory above is moot (ours had `r6` in the cycle).
  Now 3671: `ScanParam`'s second loop has the `' '` case first, `if ((*textlen) > 0) { (*textlen)++; break; }
  (*text)++; break;` (the original lays it out right after the dispatch). Its frame slots put the `text` and `textlen`
  copies below `pos` and `len`, which `ScanParam(p, n, name, text, textlen, pos, len, v, namelen)` gives (3630).
  Now 3684: `ScanQpFold`'s `i >= room` exit is `goto full;` with `full:` after the final `return -1` (the original
  places that block after the `lines == 1` one; loop.c had moved it before), and `ScanFold`'s exit stores in the
  order `textlen`, `pos`, `len`.
  Now 3711: the `esc` form of `ScanQpValue`'s `'\n'` case below (`int esc = 0;` declared last, `esc = 0;` before
  `eq = 0;` in `default`), then `ScanQpValue(textlen, len, pos, p, n, text)` and `ScanParam(..., text, pos)`.
  Now 3736: `ScanQpValue`'s `wait == 0` exits are `ScanQpFold`'s chain (`if (eq == 1) {...} else if (blank) {soft
  arms} else {...; return 0;} return 1;`, the original's block order), and `ScanParam(p, n, name, v, textlen,
  namelen, text, pos, len)`. Left there: the original keeps `ScanQpValue`'s `pos`/`len` in `r4`/`r8` and spills two
  givs; its loop test is `n > i` (`cmp/gt; bf`), which alone drops to 3696.
  Now 3755: `ScanName`'s `':'`/`';'` case is `if (esc == 0) { *pos = p + i; *len = n - i; return 0; }
  (*namelen)++; break;` (loop.c then moves the return block after the loop's returns, as the original has it), and
  `ScanQpValue` declares `lines` before `cr`.
  Now 3759: `ScanValue`'s `'\n'` case is `ScanFold`'s form (`if (cr == 1) {lines++; cr = 0;} else {lines++; cr = 0;}`)
  and its `lines > 0` exit is `if (lines > 0) { if (wait == 0) {...} wait--; }`, with the locals declared `i, soft, wait,
  lines, esc, cr`; `ParseLines` declares `ret = -1, stop, add, charset = 9, first, encoding = 5` (the init-order
  permutations span 3755-3756 alone).
  `ScanQpValue`'s `'\n'` case is `ScanQpFold`'s form in the original, with an `esc` that is only ever 0 (`tst r0,r0`
  on a `mov #0,r0` reload of its constant equivalence); that gives the original's blocks there but scores 3665 (the
  locals' slots then differ: the original's order is `cr, soft, lines, eq, wait`).
  Now 3892, frame `0x150` as the original: `ScanName`'s `'\n'` tests are `if (cr == 1 & nl == 1)` and `else if (cr
  == 0 & nl == 1)`. `nl == 1` makes a short copy of `nl` (its `mov.l @(48,r1),r3` in the original) that global
  allocates before `ScanName`'s variables; it takes `r3` (the old `*namelen` held `r2`), so `namelen`, `p`, `n`,
  `lines` and `i` get `r7`, `r6`, `r5`, `r4`, `r9` and the fourth giv spills to `0x130`, which gives the original's
  slots from there on. `cr && nl` (3848) or any `r3` clobber inside the loop (diagnostic, 3870) do the same; a
  preference for `r3` on one of `ScanName`'s spilled locals (diagnostic) moves the five but that local keeps `r3`.
  Now 3901: `ScanName` declares `i, cr, nl, lines, ws, esc, wait` (the original's two zero registers at its entry,
  `r3` for `cr`/`nl`, `lines`' `r4` for the rest).
  Now 3923: `PDI_Decode`'s default arm is `if (cs == 8) { if (PDI_SjisToUtf8To(...) != 0) copy = 1; } else copy =
  1;` and its final test `if (copy == 1 && size >= srclen)` (the original's shared `tst r0,r0; bt.s; mov #1,r9;
  cmp/eq #1,r0; cmp/ge` tail; ours had `negc`). The other arms keep `copy = f(...) != 0;` (as `if`s: 3916).
  Now 3956: the callback switch has `case 38: case 39: case 42: case 43: case 44:` after `case 41` (the original's
  block order, right before `default`).
  Now 3962: `ScanLine`'s `"VCARD"` test is `if (r == -1) { if (begin == 2 && PDI_Equal(...) == 0) {...; return 0;}
  } return r;` (the original's `cmp/eq #-1; bf.s` and `cmp/eq #2; bf.s`; `r == -1 && begin == 2` gave `movt`/`and`).
  Now 3975: a greedy sweep of declaration and inline-parameter moves (`ScanValue`, `ScanQpValue`, `ScanFold`
  parameter orders, `ScanFold`'s `cr` first, `Utf8Clean`'s `count` last), each one to five lines. Moving the
  `ret`/`stop`/`add` initialisers to give the original's entry stores (`0` in `r1` to three slots, `-1` in `r2`)
  scores lower (3883-3892).
  The fold scanners' givs avoid `r5` and `r8` in pass 0 because their `room` copies prefer them (`room = 0x200 -
  rawlen` ties `room` to the constant's local `r8` and its `r5` argument copy), which is why `pos`/`len` and the
  givs there shift (`ScanFold` givs `r9`/`r10` for `r8`/`r9`). `room = 0x200; ... PDI_DataLen(ctx->name, room);
  room -= rawlen;` builds the constant in `room` as the original does but scores 3155: its leading constant set
  doubles `room`'s live length (`update_equiv_regs`), so `ctx` outranks it, takes `r10`, and `ret` gets `r11`;
  a separate fold-path `fr` the same (3172).
  Rechecked at 3901: that form now scores 3362 (`room` refs 22, live 484 after the doubling: priority 1818 against
  `ctx`'s 3078). Only a set to a constant before the first non-constant set in insn order doubles (`no_equiv` stops
  it), so the doubling comes from the fold path's `room = 0x200` being `room`'s first set; `room = -rawlen; room +=
  0x200;` and `room = rawlen; room = 0x200 - room;` compile as the draft. In `ScanFold` the original's givs take
  `r8`/`r9` and `wait` `r10`, ours `r9`/`r10` and `wait` `r8`: the givs outrank `wait` and skip `r8` for `room`'s
  preference. In `ScanQpFold` `pos` (refs 7) and `len` come after the givs and land in pass 1 (`r5`, `r8`); an
  extra use of either (diagnostic) moves it ahead of the givs but into `r4`, taking `i`'s register.
  Now 3984: `ScanGroup` ends `if (nl == 1) return 2; goto fail; found: ...; return 1; fail: return -1;` with the
  in-loop `return -1` also `goto fail`. The `-1` block is then the last before the inline's return label, so the
  after-loop test's arms are not adjacent and ce1 leaves them as branches (no `subc`/`not`/`or`), and flow2 crossjumps
  the in-loop test into it (`bra; cmp/eq #1,r0`): that stretch now matches exactly. The `ws > 0` return written
  inline (loop.c moves it to the same place) scores 3983.
  Now 4042: `ScanName` ends the same way (`if (lines == 1) return 2; fail: return -1;`, the in-loop `return -1` a
  `goto fail`), the `memset` branch tests `room >= (*tok)->len` (the original's `cmp/ge`), and the three
  `ctx->state12dc = PDI_DataLen(ctx->name, 0x200);` after the copies are `rawlen = PDI_DataLen(...); ctx->state12dc
  = rawlen;` (+56): the original stores `mov r0,r1; mov.w #0x12dc,r0; mov.l r1,@(r0,r11)`, where the direct store
  built the `ctx + 0x12bc` base in a callee-saved register before the call.
  Now 4073: `PDI_Decode`'s UTF-16 BOM skip is two arms, `if (srclen > 1 && fe ff) {src += 2; srclen -= 2;} else
  if (srclen > 1 && ff fe) {...}` (cse keeps each arm's loaded `src`/`srclen` and flow2 crossjumps the two adjust
  blocks into the original's one, +15); every decoder arm is `if (f(...) != 0) copy = 1;` (the original branches
  all of them to the `SjisToUtf8To` arm's `tst r0,r0; bt.s; ...; mov #1,r9`, no `negc`; alone -8 on the score but
  the right shape); and both `values.e[k].type = -1` loops use a block-scope `unsigned int k` (the original's
  `add #1; cmp/hi #9` counter in `r2`, where `int i` gave a `dt` loop on the callee-saved `i`, +16).
  Now 4107: `ScanParam`'s `i` has no initializer (cse used `i`'s zero for the `v->text`/`namelen`/`len` stores;
  the original reuses the `or`ed NULL-test result, known zero on that path, +8), case 40 loads `v = (*tok)->values`
  before `id = -1`, and `ScanQpValue`'s `wait` and `ScanGroup`'s `nl` are set to 0 right before their loops (a sweep
  moving each helper's zero initializer there, `out/tools/geninit.py` in the unpark-libs30 tools; +21, +3).
  Now 4108: `ScanValue`'s `soft` is declared one line later (greedy; a second greedy round found nothing more).
  Now 4114: `NextParam` is `ret = -1; if (p == NULL) ret = -2; else if (n < 0) ret = -2; else {...}` with the loop
  exits as `return 0;` / `if (lines > 0) return 0; return 2;` (the original's entry branches; 4111), then `i`
  declared after `cr` (greedy). Its registers still rotate: `ret` is `r9`, `colons` `r8`. In `x1b.c` `ret` got `r3`
  because its live length is doubled only once (first set `-1`, then `-2`: priority 0.18, allocated early); the
  draft's `ret = -2` form was quadrupled by the two moved `ret = 0` exit blocks, which precede it in insn order. A
  sweep of 80 entry, exit and `ret` declaration forms (`out/tools/gennp.py` in the unpark-libs31 tools) found none
  with `ret` in `r8` and the original's entry.
  Now 4153: `SkipBlankLines`' `other > 0` block stores in two identical arms (`if (nl == 0) {stores} else {stores}
  break;`), so `find_and_verify_loops` no longer moves it and flow2 merges the arms; any test there scores the same.
  A `goto` to a label at the loop body's end (`continue; brk: ...; break;`) is threaded or merged before loop.c.
  Now 4159: its `'\n'` case sets `cr = 0` before `wait = 1` (with `cr = 0` last, crossjumping shared the `cr++`
  case's store and jump); the `SkipBlankLines` stretch now matches.
  Now 4163: the `prop == -1` branch's `case 2` sets `add = 1` first (the original's `mov #1,r0` stored ahead of
  the `prop` store, with its own `#1` for `state12e4`).
  Now 4201: a greedy sweep swapping adjacent simple statements (`out/tools/genswap.py`, unpark-libs31 tools):
  `ScanMimeParam`'s `(*name) += 3;` before `(*namelen) = 0;` and `(*text) += 3;` before `(*textlen) = 0;`,
  `ScanValue`'s `soft = 0;` before `cr = 0;`, and the MIME separator copy as `q = p; m = n;`.
  Now 4229, eight more rounds of it: `ScanName` and `ScanGroup` count `ws++` before the `lines = 0`/`nl = 0` reset,
  `ScanGroup` stores `*group` before `*grouplen`, `ScanMimeParam` sets `v->type = -1` before `(*name) = NULL` and
  `lines++` before `wait = 1`, `ScanValue`'s `'\r'` case counts `(*textlen)++` before `cr = 1`, and `ParseLines`
  restores `ctx->cur.id` before `stop = 1` and sets `add = 1` before `node = *tok` in case 1.
  Now 4236 (the sweep then stops): `ScanLine`'s `'.'` skip and MIME separator loop step `p++` before `n--`, the
  `memset` branch's case 1 sets `add = 1` before `node = *tok`, and the other branch's case 0 before `state12e4 = 1`.
  Now 4245: the declaration and parameter greedy again, `NextParam(p, n, last)` with `lines` declared last and
  `ScanQpValue(n, textlen, pos, p, text, len)`.
  Tried without gain:
  - The entry. The original stores `buf` (`mov.l r6,@(28,r14)`) in a `bra` delay slot before the moved `return -2`
    block. The `goto` forms of the NULL/size checks all compile the same as ours, as do `buf = bf;` inside the last
    check's arm and an explicit `buf = bf; goto start; nomem: return -2; start:` with the fold path's `goto nomem`:
    cfgcleanup's `merge_blocks_move` joins a block and its single-predecessor jump target before loop.c, so a jump
    there survives only if it appears after the last expensive cleanup.
  - Fold `room` built from 0x200. `room = 0x200; ... room -= rawlen;` loses about 1300. A block-scope
    `fr = 0x200` is neutral.
  - The Decode `enc` slot (X+28 in the original, X+32 in ours) is not Decode's pseudo order: `ScanQpValue`, earlier
    in the body, spills one pseudo more than the original (its `pos` and `len` copies, where the original spills
    `wait` and keeps `pos` in r8, `len` in r4, and spills one of its three giv pairs instead). `int wait = 0;` at
    its declaration spills `wait`, but `pos`/`len` (6 refs, live 147/161) stay below the giv pairs; moving both
    parameters last, `n > i`, or both together do not change that.

- Park files are generated from the original image (`linkso.py ... <original .so> ... --park`), not the rebuilt
  one, which has no bytes for removed asm. They lose the `.align 2` a constant pool gives the function's section; add it before the GOT word.
