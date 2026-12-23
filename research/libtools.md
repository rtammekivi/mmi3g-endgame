# libtools

StarRec support library (`usr/lib/libtools.so`): linked lists, strings and character set conversion, the uio
reader/writer, SML/SCF/TEF stream formats, the ANS decoder and zlib 1.2.2. `make libtools hnav` is byte identical; zlib
is built from its source, the rest from C except the functions listed under Parked, which are asm generated from the
firmware file.

- Link: `crti crtbegin <units/objects> libpal_core.so libm.so.2 libasound.so.2 libsocket.so.2 libgcc.a libc.so.2
  crtend crtn`, ld 2.16.1 `-z now -z nocombreloc`, version script exporting the 513 functions as `VERSION`,
  `mkifs_strip.py --size` of the original. Runtime as libpdiparser: `SHARED=1` crt objects and libgcc's
  `__set_fpscr` (`0x3dbe8`, `__fpscr_values` at `0x91bbc`). `e_flags` 9: the units are assembled `--isa=sh4`.
- `.text` `0x11d6c`-`0x3dbe8`, `.rodata` `0x3dcac`-`0x7de80`, `.data` `0x7efa0`-`0x91bbc`, `.bss`
  `0x9207c`-`0x9339c`; `textalign 2` keeps `.text` 4-aligned. Function entries in `layout/libtools.bodies` are the
  exports, `bsrf`/`braf` targets, `R_SH_RELATIVE` and GOTOFF code addresses and frame-pointer prologues; each body
  runs to the next entry.
- Dynamic relocations: after crtend's and crtbegin's words come the four at `0x81dcc`-`0x81dd8` (the uio record
  type names `write_fix_header` reads), then all other `.data` in address order, zlib's included. So those four
  words were plain `.data` and every other relocated datum one `.data.rel.local` section kind: `@fixtypes` and
  `@fixtypes_end` split the units around them, `datakeep`/`dataname` name the unit sections, and the build renames
  the C objects' `.data`/`.data.rel*` to `.data.rel.local`.
- zlib 1.2.2 (`adler32` at `0x2e4cc` to `zcfree`, `.rodata` `0x79724`-`0x7d7d8`, `.data` `0x81f04`-`0x81fe0`) is
  the upstream source with the Harman flags plus `-funit-at-a-time` (`crc32_little` inlined into `crc32`, functions in
  callee-first order). `zlib-1.2.2.patch` wraps inftrees' four `unsigned short` tables in structs: the firmware
  keeps them at 2-byte alignment, which the repo's GCC 3.4.4 word-aligns.
- `.dynsym`: `strcpy` and `UTF8_Decode` are tails of longer `.dynstr` names, placed by `strafter`. The GOT is one
  hash walk over hidden and imported names (`gotwalk single`). `__divdi3_i4` takes the SDK's 104 bytes
  (`layout/so/sdk2.sizes`).
- Code is GCC 3.4.4 `-Os -fPIC -ffunction-sections -fno-omit-frame-pointer` like libpal_core (`mov #3,r0` scheduled
  ahead of the first `bt.s`, frame pointer and `pr` saved in leaves).
- `pdiparser.c`, `codec.c` and `utf8.c` are libpdiparser's sources under the names libtools exports. Exported
  functions are called through the PLT, so the converters libpdiparser declares hidden or static (`hex2bin`) are plain
  globals here. `utf8.c` adds `StarRec_DataBase_GetDataBaseFctPtr` ahead of the trace functions.

## Parked

- `PDI_ParseLines` (`0x37360`-`0x39cf4`): the function parked in libpdiparser, same C and same difference.
- uio (`uio` object, `0x27504`-`0x28d64`): one object owns the 64-record table (`.bss` `0x92784`, 40 bytes), the
  256-byte skip buffer (`0x93184`), the last-error/verbose/init words (`.data` `0x81df4`) and the strings from
  `0x78dbc`. Functions still raw sit in the C file as `PARK(name);` stubs and `layout/libtools.park` holds one section per
  stub: `@half` ranges of the firmware body with every PLT `bsrf` word written as
  `.long <sym>@PLT-(<fn>+<bsrf address+4-fn start>-(.))` and every GOT slot load word as `.long <sym>@GOT`, because a
  raw word no C code references would drop its PLT entry or GOT slot and shift the image. The
  `.rodata` span of the object grows with each function that gets its strings (up to `openfile`'s `opened`). The
  trace helper `FUN_00027568` is `static`: `closefile` matches either way, `openfile` only with it.
- Channel controller (`0x29a00`-`0x2dcf4`): `cc_ring` holds the ring buffer globals (`.bss` `0x93384`-`0x9339c`, hidden and
  `nocommon` in the firmware's order, because `microsec_diff` and the log macro read `log_level` and `log_clock`). `cc.h`
  has the full layouts with the `volatile` fields, `cc_log.h` the log macro. A 64-bit division is declared
  `extern long long f(long long, long long) __asm__("__divdi3_i4")`.
- A local `struct uio_rec *base = uio_tab; r = &base[n];` per lookup gives the firmware's constant in r2 and table
  address first; `&uio_tab[n]` directly puts the 40 first. A second lookup after a call needs its own base variable.
  A struct field at offset 64 or more reads as `mov.l @(0,r1),r4` after `add #64,r1`; a plain `*(int *)(p + 64)`
  gives `@r1`. A `for (i = 0; i < n; i++)` over `short *` with `*buf = ((unsigned short)*buf >> 8) | (*buf << 8);
  buf++;` is the byte swap with `extu.w r1,r2`; an `unsigned` inner counter keeps `cmp/hi` instead of `dt`.
- A global callee in the same object is called through `bsrf` with a PLT reloc (the caller sets up r12 even when it has no
  other GOT use); `static` makes it pc-relative. A switch whose last blocks are `default` then `case 5` keeps the
  firmware's block order (`StarRec_IoFormatSetEndianess`, `SetCharSize`, one object each).
- Functions that pass `.rodata` strings through GOTOFF (the SCF cluster, the TEF `*Data2`, the Unicode-data users such as
  `UC_NORMSUPPORT_LNOC`, `FUN_00021f64`): the linker merges identical strings, so `state violation` (`0x3dd10`) and the
  16-byte property table at `0x3eb70` have one copy shared by many functions. One object can own the span; while
  none does, every user reads it as a hidden `s_<address>`/`d_<address>` extern (`write_header`'s `LEX`/`SDF`), which
  linkso labels in its unit.
- SCF (`scf` object, `.text` `0x122f0`-`0x14f94`, `.rodata` `0x3dcd0`-`0x3e4b4`; the charset name switch `FUN_00014e78` and `FUN_00014ed4` are its last functions): one object owns every string the
  cluster shares. Each string is its own `static const char s_<text>[N] __attribute__((used, aligned(4)))` array of the
  firmware's padded size, in address order; `""` is the 4 bytes behind `*`. A single array indexed by offset gives
  `GOTOFF + add` where the firmware has one `sym@GOTOFF` word. `struct SCF` is in `scf.h` (the part from offset 64 is
  a nested `e`: `h->e.msg` then reads `add #64` + `@(8,rN)` like the firmware). Functions not yet in C are stubs the
  build replaces with their `layout/libtools.park` bodies; a parked callee reached by direct `bsrf` is a `static`
  stub with a `noinline` declaration and an `__asm__ volatile ("")` body (without it GCC drops calls whose result
  is unused); one called through the PLT (`StarRecSCF_CheckNextLine`, `GetKeyInfo`) is a global stub with the real
  prototype.
- `StarRec_SRC_Write_process` (`0x23b6c`): 2 halfwords differ: at `0x23c10` the firmware loads `h->out` through r2
  (`mov.l @(16,r8),r2; mov.l r2,@(28,r14)`), the draft through r1. The draft reads `b = h->out` at its declaration
  and `a = h->in` inside the first test (`(q->filter != 0) & ((a = h->in) > b)`), with both smoothing calls written
  out. Reload hands its registers out round robin (r1, r2, r3), so the firmware read `a = h->in` (r1), then `b =
  h->out` (r2), then tested the filter (`-1` in r3). Written that way (both at their declarations) 52 differ, for one
  reason: the `-1` of the two `!= 0` tests is one pseudo (5 references over 46 insns) that then outranks `in` (6 over
  56) and takes r13. One more insn between the first test and the second `negc` gives the firmware's allocation (an
  empty `__asm__("")` ahead of the convert call leaves 6, all from the asm itself). An inline `smooth(filter, a, b,
  buf, n)` for both calls has it (the count is read ahead of the second test) and leaves 14: that read then sits in
  the `bt.s` slot, where the firmware has the `add #4,r15` and reads the count at the call. Ruled out: all `&`/`&&`
  and declaration spellings of the two tests, the helper for the first call only or with the count or buffer by
  pointer, the filter in a local, the convert result through a local, the compare ahead of the filter test (4 bytes
  longer), `volatile` or `int` rate fields.
- `FUN_00012c10` (SCF): 126 of 158 halfwords differ, 8 bytes short, and only by allocation: with `return 7` in all
  three failures (`*cnt = 0; return 7;` after the `realloc`, no `else`) the blocks, branches and the shared `mov #7`
  tail are the firmware's. The firmware has `cnt` in r13, `v` in r9, `k` r10, `h` r11 and `value`, `rc`, `added` and
  the array pointer in the frame (0, 4, 8, 12); ours has the array pointer in r13, `cnt` and `v` both in r11, `k` r9,
  `h` r10 and a 12-byte frame. Global alloc takes ours in the order `k`, `h`, `v`, `cnt`, array pointer (priorities
  450, 422, 416, 387, 275). For the firmware's result `v` is taken first and conflicts with `cnt` and the array
  pointer, so it is live from the entry although r9 is not written before the second `stringpool_add`. Ruled out:
  `v = value` or `v = 0` in the declaration, `value` reused for the result, `v` declared ahead of `k`, a `volatile`
  array pointer, a second `if (rc == 0)` block for the insert.
- `StarRec_IoHeaderGet` (`0x1c134`): the draft is 485 halfwords off (93 real lines). Read from the firmware: frame of
  284 bytes with `line[200]` at 0, `major[20]` at 200, `minor[20]` at 220 (`= {0}`, plain `memset`), `c` at 240, the
  three out-parameters at 244/248/252, the inlined copy of the handle at 256 and the parser's `line`, `n`, `rc`, `hd`,
  `pos`, `state` at 260..280; `k` in r8, the read result in r9. The buffer fill and the BOM detection come after the
  stores of the handle copy and `c = 0` and before `(rc == 0) & (h != 0)`; `done` is a `_Bool` (`(c == '\n') & !done`,
  loop `(rc == 0) & !done`); the parse loop is `while (state != 5 && rc == 0 && pos < n)`. Ruled out: the preparation
  merged into the header reader, or called from it as a nested inline (both near 290 real lines, the handle stays in
  r13 and the `name` slot is reloaded).
- `StarRec_ANS_Encoder_Encode` (`0x3559c`): a draft has the right size and 745 of 1112 halfwords off. Settled: the
  argument checks are an `else if` chain like the decoder's; four inlined helpers, the frame-count writer (an `else if`
  chain on `h`, `dst`, `n`, then `found`, `rc`, `bit` and `nbits = bit + 1`, the test as `m = 1u << bit; if (n & m)`),
  the common shift (`if (buf != 0) if (n > 0)`, `_Bool odd`), the predictor choice (`abs()` sums, an inlined
  `min(a, b)`, nested `if (s0 >= min(min(s1, s2), s3)) { mode = 1; ...`, results through `int *best, int *first`) and
  the estimate (`int *width, int *shift`, the five divisions written plainly); a signed copy of `n` is made before
  the pre-shift and used from there on; the coding loops are indexed and call through `r = ...; if (r != 0) rc = 3`.
  Open: the zero stores of `width` and `shift` at the entry use the reload register of `allocated = 0` (r0); with
  `int width = 0` they get a pseudo in r1 and the `rc = 1` arms merge differently. `shift = width = allocated;` gives
  the firmware's chain but the stores in the order 36, 40, 8, 12 instead of 8, 12, 36, 40. In the predictor loop the
  firmware keeps `s0`, `s1` and the walking pointer in the frame, the counter in r0, `s2` r4, `d1` r5, `s3` r8, `p0`
  r9, `d2` r13; the natural statement orders give a frame of 112 instead of 116 for every declaration order, only
  scrambled orders reach 116.
- `StarRec_CC_InputProcessing` (`0x2b54c`): a draft from the firmware with `cc.h` and `CC_LOG` has the firmware's
  frame (1472 bytes) and 2722 of 2620 halfwords; nothing in it is matched yet. Read from the firmware: an empty
  `for (i = 0; i < c->n; i++)` loop ahead of the first log line; `ch = c->ch` and `n = c->n` are locals in the frame;
  the overrun count, the loop indices `i`, `j`, `k` and the eight out-parameters of the SRC calls live in the frame;
  the reference channel is found by an inlined helper that returns -1 when no channel has `w56` set; the reinit and
  the adjustment passes walk the channels downwards (`for (j = n - 1; j >= 0; j--)`) and the first one leaves both
  loops with `i = 2; j = -1`; the frequency retry is a `do { ... } while (rc != 0)` around `StarRec_SRC_Read_setParam`.
  The frame has the locals in the order `i`, `k`, `j`, `ch`, `n`, the overrun count, `rc` (948 to 972) after the four
  register parameters (932 to 944); the counter read loop ends on `(v != h->t.w4) | (h->b4 != 0)`; the overrun passes
  test `k != 0` first (discard) and take the maximum in the `else`. Open from there: the firmware addresses the frame
  through r11 and r13 where the draft uses r7 and r8.
- `StarRec_CC_OutputProcessing` (`0x2c9c4`): not drafted again; an early draft had 2479 of 2584 halfwords, made before
  the `volatile` and `long long` fields of `cc.h` and the function-scope log buffers of `cc_log.h` were known.

## Build facts for C objects

- A `.data`/`.bss` datum or function address the firmware reaches with GOTOFF (`add r12,r1`) and that no C object owns is declared `extern T x[] __asm__("d_<addr>") __attribute__((visibility("hidden")));`; without `hidden` it is a GOT load (`io_fmt_sync`). The pool constant of the frame release (`mov.w ...,r7; add r7,r14`) gives the exact local sizes (`Files_CheckDir`: 20 + 256, Ghidra says 260).
- A PLT callee in Ghidra output is the 28-byte PLT entry address minus `0x10000`; the name is the `.rela.plt` slot named by the `.long` at entry + 20 (GOT offset from `0x91bc8`).
- A status preset to 0 and compared with a count (`if (rc < len)`) keeps the firmware's `cmp/ge r1,r8`; `len > 0` gives `cmp/pl`. An out-parameter pre-set to -1 (`int len = -1`) and a pointer declared ahead of a flag (`char *node = 0; int empty = 1;`) fix the order of the stack stores (`FUN_0001de6c`, `FUN_00017ac8`).
- `int id = 0; int len = 0; int rc = 0;` (stack values declared ahead of the status) share the first `mov #0,r1` the way the firmware does (`FUN_00017f70`).

- `@fixtypes`/`@fixtypes_end` (`.data` `0x81dcc`/`0x81ddc`) sit after every object whose `.data` is below `0x81dcc`
  and before any above it; listing them first adds two RELATIVE relocs and shifts everything.
- A C function called from asm or another object is global with `__asm__("FUN_xxxxxxxx")`; asm callees are declared
  `extern ... __asm__("FUN_xxxxxxxx")`.
- Statics in `.data` need an explicit `= 0`; `.bss` ones stay uninitialised. Objects with float code need
  `provide __fpscr_values`.
- `int rc = err; if (h) rc = f(h); return rc;` keeps the `bsrf` instead of a GOT sibcall.
- Data still in asm is reached with `extern T x[] __asm__("d_<address>")`: `StarRec_SRC_AddrOf*ParamSet` return the GOT slot
  of `d_00081c90` and the like, and the GOT slots come out in the right buckets.
- A callee that is a pure status mapper (`FUN_0001ddec`) needs `__attribute__((const))`: nested in a call with stack
  arguments, the pop of the inner call is then deferred past the outer call like the firmware does.
- `(c & 0xc0)` on a byte loaded through `@(r0,rn)` gives `and #192,r0` only with `(unsigned char)` on the load; `unsigned
  char lead, mask` (not `unsigned int`) fixed the register numbers of `UTF8_Code`.
- `(a == 0 || b == 0)` gives `movt`/`or`, `(a != 0 && b != 0)` the `negc` form; the result shape depends on whether
  the status is set in an `else` (`rc = 2` in a separate block, `bra` over it) or preset (`mov #2,r0` in the slot).
- `(found == 0) & (n > i)` in a `do`-`while` gives the bitwise `xor #1`/`and` loop test.

- `a == 0 || b == 0 || c == 0` gives `movt`/`or` for the first two and a branch for the third; spelled as a chain of
  `else if (x == 0) rc = 2;` each it gives the firmware's `bt.s` chain with `mov #2` in the slot (the Io file and
  memory functions). A `||` in the head where the firmware has the chain adds the `movt`/`or`.
- Where the firmware has `movt`/`or` for two null tests write `||` (`Unicode_Data_Copy` with early `return` statuses); where it has two `bt.s` branches to one status write two `else if` arms (`NoneCodecDecode`, `FUN_0001d2ac`'s `t > end` then `t < 0`). A positive test first (`if (*outlen >= n) copy; else rc = 4;`) gives the firmware's block order. A multiply written `size * count` or `count * size` picks the `mul.l` operand order; swap it before touching anything else.
- A wrapper that tail-calls a function in the same object needs that function `static` to get `braf`; an extern or
  global callee gives the GOT `jmp` (`StarRec_SRC_Write_close` and `Read_close` call `FUN_000241dc`).
- A `switch` with a jump table puts the table in `.rodata` when the object also holds other functions: a compiled
  function outside the object's `.text` range still adds its table to the link (`.rodata` grows). One switch per
  object when its range is smaller than the file.
- Library `PipeClose` and friends are truncated in `.dynstr` (`StarRec_PAL_PipeC[...]`): the name is
  `StarRec_PAL_PipeConnect`; resolve a PLT slot through its `.rela.plt` entry, not the string.
- `.rodata` of a string-returning function: `object ... .rodata <start> <end>` with the end rounded up to the next
  string (`ident_strerror`: `0x78d38`-`0x78d50`).
- A shared string needs one object: its `.rodata` span on the object line covers the strings that object defines
  (`read_cmr_header`: `CMR-FILE`, `SDF-FILE` at `0x78d70`-`0x78d88`; `tef_data`: the empty string `""` at `0x3e6b4`-
  `0x3e6b8`, used by `GetTEFData2`, `GetTEF33Data2`). A second object using the same literal fails the link
  (`.rodata has no span`), so every user of a shared string lives in one object, and the neighbouring functions
  between them are merged into it (`tef_data` owns `0x16afc`-`0x16d9c`). The SCF cluster shares `state violation`,
  `unable to read in write mode` and others across 30 functions: the `scf` object holds them all.
- `if ((a != 0 && b <= 3) || Io(...) != 0 || n != 4) rc = 12; else { ok }` gives the BStr readers and writers' single
  `rc = 12` block ahead of the success block (`BStrReadChar`, `ReadInt32`, `WriteInt16/32`, `WriteInt8Array`: write
  side `base != 0 && pos > 0 && pos < n + k`).
- A static or global callee in the same object that the firmware calls directly (`FUN_00027778`, `FUN_00027a80`) stays
  where the uio object keeps it; functions that call them (`readstring`, `FUN_00028f20`) must join that object.
- `f(g(x), ...)` with stack arguments pushes the outgoing space before the inner call: write the inner calls and the
  clamps inline in the argument list (`FUN_00028f20`); with temporaries the push comes after them.
- `free(h->a); h->a = 0; free(h->b); h->b = 0;` in that order gives the firmware's stores in the `bsrf` delay slots.
  A field stored before a call and read after it is reloaded (`h->f16 = 0x500; free(p); calloc(h->f16, 2)`).
- `i = 0` after a loop, stored as `h->n = i`, makes the firmware's `mov #0,r2` on the loop counter's register
  (`ans_put_word`); a copy of the length in a local that the test and the loop share keeps the load once
  (`ANS_Encoder_GetFooter`).
- `x * y` of two `short` loads is `muls.w`; the firmware's `mul.l` appears when both are `int` locals.
- A mask of `0xff00` loads with `mov.w` and sign-extends: the firmware's `mov.w ff00,r11` is `0xffffff00`.
- A `switch` with the `default:` block first and the cases in the firmware's block order reproduces the compare
  chain (`io_get_char` order 0, 2, 1); a tail shared by cases is written with `goto` labels (`io_put_char`: size 2 does
  its first two bytes, then jumps into the size 1 big/little endian halves).
- Declaration order of locals decides the register of a copy of a parameter: `const char *p = s; short n = 0;` puts
  `p` in r2 ahead of `r4` (`BStrWriteString8`).
- A C object name equal to a zlib object (`crc32`) is compiled from the zlib source: use another name.
