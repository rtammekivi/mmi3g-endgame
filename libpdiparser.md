# libpdiparser

`make libpdiparser` is byte identical with the functions under Parked spliced in as bodies from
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

- `PDIParser_GetInterface` (45 of 146): the original recomputes `&pdi_none` for the second copy and keeps the
  struct-return pointer in `r13`; ours keeps `&pdi_none` in `r13` and spills the return pointer. `= {{0}}` and a
  second zero local are worse.
- `PDI_Create` (70 of 100): the original copies the user pointer and the two stack arguments (`encoding`, `out`)
  into frame slots of its own; ours reads the incoming argument slots. Local copies of them coalesce away.
- `PDI_Parse` (275 of 322): register allocation differs throughout (the original keeps `data`, `size`, `used` and
  `result` in frame slots and tests `data`/`size` from memory); the control flow follows the original.
- `PDI_PropertyName`, `PDI_ParamName` (31 of 56 each): only the loop differs; ours hoists `-1` into a register and
  tests `ret - r` where the original does `add #1`. `~ret`, `ret + 1 != 0`, `for` and an unsigned index don't help.
- `PDI_NewNode` (14 of 42): `ret` and the `-1` field value swap `r1`/`r2`. Moving the `-1` store, the `ret = 0`
  and the declarations doesn't change it.
- `PDI_ParamValues` (238 of 424): the decision tree of the `switch` matches; the original cross-jumps the
  stores of the `strncmp` chains differently (the `VALUE` arm stores through one shared `bra`) and fills delay
  slots differently.
- `PDI_Unescape` (128 of 166): the original computes `len > 0` once into a frame slot and uses it as the
  precheck of the copy loop, sign-extends the character for the `switch`, and keeps unused `switch` constants.
- `PDI_SplitValue` (227 of 264): the original keeps `ret` and `type` in frame slots; control flow follows it.
- `PDI_ToUpper` (28 of 40): the original keeps a pointer and a counter and carries the loaded character in a
  register across iterations; `text[i]` gives one index register, a pointer walk reloads the character.

- `PDI_ParseLines` (4792 of 5322 halfwords): ours is 10128 bytes against 10644, with every callee called as often
  as in the original; register allocation and frame layout differ throughout, so nothing lines up.

- `PDI_Utf8Length` (29 of 44 halfwords): the original copies `text` to r1 before the null test and reads the first
  character through it, which shifts the rest by one instruction.
- `PDI_Utf8CharsInBytes` (9 of 48): `(c > 0xef) + 3` comes out as `subc`/`not`/`add #4` instead of `movt`/`add #3`,
  and the original keeps a `sub r1,r4` compensation after the delay slot. The `?:` chain gets the registers right;
  nested `if`s, a separate `len` and a static inline helper are worse.
- `PDI_Utf8BytesOfChars` (44 of 64): the original reloads `prev` from the stack slot of `pos` each iteration and
  copies `chars` inside the loop entry; ours keeps `prev` in a register.
- `PDI_Utf8IsValid` (6 of 62): the invalid-lead path jumps straight to the shared `return 0`; with `ok = 0`
  after the loop everything else matches. `break` with `ok = 0` in the loop is much worse.
- `PDI_HexDecode` (123 of 149) and `PDI_HexEncode` (66 of 92): the original keeps the size through a pointer to
  the stack argument and a second copy of `dst` for the loop, which points to an inlined helper; a static inline
  helper taking `&size` did not reproduce it.
- `PDI_Base64Encode` (145 of 176): control flow and block order match; the original keeps `src` and `len` in frame
  slots and `state`/`carry`/`i` in `r13`/`r2`/`r3`. Declaration order and `int`/`char` types don't change it.
- `PDI_GsmToUtf8` (148 of 224): the original strength-reduces `dst + pos` into pointers whose setup sits after the
  loop's entry test (`out` for the whole loop, a second one in the UTF-8 copy loop); explicit pointers set up
  before the loops, plain `dst[pos]` and a mix of the two all differ. `PDI_GsmToUtf8N` (141 of 234) is the
  length-bounded copy of it and differs the same way.
- `PDI_Utf8ToGsm` (202 of 242) and `PDI_Utf8ToGsmZ` (223 of 258): the table searches match; the original reloads
  `*src` for the plain-ASCII arm where ours reuses the first load, and keeps the character in one register where
  ours splits signed and unsigned copies. A shared `src++` with a `goto` past it is closest.
- `PDI_Utf8ToUtf16` (14 of 118): only scheduling in the surrogate arithmetic; the original masks `code & 0x3ff`
  before adding `0xd800` to the high unit. Splitting the expressions, a `plane` temporary and operand order don't
  move it.
- `PDI_Utf16ToUtf8` (11 of 134): the original keeps the lead byte in `r2` and copies it for the arithmetic; ours
  computes in place. Separate or reused byte variables, their types and declaration order don't change it.
- Park files are generated from the original image (`linkso.py ... <original .so> ... --park`), not the rebuilt
  one, which has no bytes for removed asm. They lose the `.align 2` a constant pool gives the function's section; add it before the GOT word.
