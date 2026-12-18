# libtools

StarRec support library (`usr/lib/libtools.so`): linked lists, strings and character set conversion, the uio
reader/writer, SML/SCF/TEF stream formats, the ANS decoder and zlib 1.2.2. `make libtools` is byte identical; zlib
is built from its source, the PDI parser and character set code (`0x35e4c`-`0x3dbe8`) from C, as are the linked lists, bit and dynamic arrays, the memory and string pools, number, string and ident conversions, the SRC queue and parameter set addresses, CRYPTO, most of avn, the thin SML wrappers, the uio header writers and `ident_free`, most of the SCF cluster (one object), UniConv init and info
functions and the UTF8, Latin1 and UCS2 conversions; the rest is asm
generated from the firmware file.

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
- `mempool_newpool` (`0x22dc0`-`0x22e78`): matches except the two `movt` flags of `p == NULL || buf == NULL`, which
  take r2/r1 where the firmware has r1/r2, and the zero stores (`mov #0,r1` in the firmware, the r2 flag ours).
  `buf == NULL || p == NULL`, reordered stores and a nested `if` did not change it. It stays asm between the
  `mempool` and `mempool_alloc` objects.
- `FUN_000235b6` (skip whitespace, `0x235b6`-`0x235e0`): the loop tests at the bottom behind an entry `bra` with a dead
  `tst r0,r0` in the `bf.s` slot; `(c==' ')|(c=='\t')`, `for(;;)` and `while` forms give an inverted layout or `exts.b`.
  It stays asm between `str_case` and `str_edit`.
- `avn_ComputeMax` (`0x2978c`): the firmware spills `a` at entry, keeps the sum in r10 and the maximum in r13, and
  shares r7 between the sum and the constant 0; our locals allocate differently. It calls `clamp_abs` (dynarray.c).
- `avn_GetScaleFact` (`0x298dc`): the firmware forms `r4+8` and `r4+12` with separate `fmov @r1`/`@r4`; ours uses
  `fmov @r4+`.
- `avn_Scale` (`0x29920`): the firmware loads `0x7fff` inside the loop and forms -32768 with `not`; ours hoists the
  constant into r7.
- `ident_key2chars` (`0x2621c`) and `ident_chars2key` (`0x26346`): only the order of the constant loads and register
  numbers differ.
- `StarRecSML_GetSortedColumnCnt` (`0x1e9a0`): the firmware keeps the status in r3 and the count in r7 (`mov #0,r7` in
  the `bt.s` slot); ours swaps them. Declaration order, `*out = 0` for the count and an inner block did not change it.
- `StarRecSML_GetHeaderInformation` (`0x1f048`): the firmware ends the call with `bra` and the `add #12,r15` stack
  pop in its slot, `mov #2,r0` after it and the frame pop `add #4,r14` at the join; ours pops before the `bra` and
  duplicates `add #4,r14` into the slot. `return` and `rc` forms behave the same.
- `FUN_000209fc` (`convert_malloc`, `0x209fc`): firmware keeps src in r11, conv in r13 and the second status in r8;
  ours shares r8 between src and the second status. Its wrappers `UTF8_To_Latin1_Malloc`, `Latin1_To_UTF8_Malloc`,
  `UTF8_To_UCS2_Malloc` and `UCS2_To_UTF8_Malloc` (`0x20bb4`, `0x20be8`, `0x20e04`, `0x20e38`) call it with `bsrf` and
  no tail call; every `return f(...)` form ours tries ends in a GOT `jmp`, static or not.
- `CS_Trim` (`0x205c4`): the firmware keeps the length in r9 (callee-saved) and copies the tail pointer into r2 inside
  the loop with the constants 0 and 32 hoisted into r4/r5; ours keeps the length in r4 and the pointer in r3.
- `TF_Read_Line_Malloc` (`0x20660`): the firmware tests `(eof | c == 10) || c == 0` with `movt`/`or` and
  `(**out != 0) | eof` with `negc`/`or`; ours splits both into branches (`bt.s` on `c == 10`). The status doubles as
  the eof flag (`movt r10`), `*out = rc` on the ferror path.
- `StarRec_BStrReadInt16` (`0x199d8`): the firmware has one `rc = 12` block behind `bf` for the pool test, the
  `IoRead` status and `n == 2`, with the success block (`mov r14,r2`, the two byte loads) after it; ours puts the
  success block first. `&&` chains and nested `if` with `!= 0 ||` both gave ours.
- `UniConv_Normalization` (`0x21d08`): ours swaps r10/r11 (output pointer and the stack argument) and returns the
  constant 0 at the end where the firmware returns `r0`.
- `FUN_00011d6c` (crc32 with a lazily built table, `0x11d6c`-`0x11e0c`): the firmware keeps the table pointer in r3, the
  index in r7 and the bit counter in r2 and the inner `and #1`/`tst` has `shlr r1` in the `bt.s` slot; ours takes
  r7/r2/r3 and a plain `bt`. Declaration orders, signed counters and the zlib `c & 1 ? ... : ...` form did not change
  it. The table is `.bss` `0x9207c` (1 KB), the flag `.data` `0x7efa0`; its wrapper `FUN_00011e0c` is in C.
- `FUN_0001d6dc` (Io pipe close): the firmware keeps the handle in r9, the status in r11, the pipe copy in r8 and the
  pointer in r10; ours allocates three registers.
- `FUN_0001aa38` (Io format get): the firmware tests the mode as `cmp/eq #1`, then `cmp/hs` against 1 and `cmp/eq #2`
  and shares the `*out = r1` store of modes 1 and 0; `switch`, `if` chain and a single store all come out different.
- `FUN_0001ab38` (Io buffer alloc): the firmware reuses r4 for `h->buf` (`mov r4,r8` before the `calloc` call); ours
  loads it straight into r8. Reassigning the parameter did not change it.
- `StarRec_CC_ControlConfig_Normal` (`0x2a038`) and `StarRec_CC_ChannelConfig_Normal` (`0x2a474`): the firmware
  hoists `mov #-1,r3` and tests `negc r3,r1`/`tst r1,r1` for the pointer; ours is a plain `tst`/`bt.s` with the
  stores scheduled in another order.
- uio (`uio` object, `0x27504`-`0x28d64`): one object owns the 64-record table (`.bss` `0x92784`, 40 bytes), the
  256-byte skip buffer (`0x93184`), the last-error/verbose/init words (`.data` `0x81df4`) and the strings from
  `0x78dbc`. Functions still raw sit in the C file as `PARK(name);` stubs and `layout/libtools.park` holds one section per
  stub: `@half` ranges of the firmware body with every PLT `bsrf` word written as
  `.long <sym>@PLT-(<fn>+<bsrf address+4-fn start>-(.))` and every GOT slot load word as `.long <sym>@GOT`, because a
  raw word no C code references would drop its PLT entry or GOT slot and shift the image. Parked and unmatched:
  `FUN_00027568` and `read_ni1` (non-tail wrappers: the firmware calls through `bsrf` and returns, ours ends in a GOT
  `jmp` for every `return f(...)`, `void` caller, `volatile` or cast form tried), `FUN_0002773c` (trailing-space trim:
  the firmware enters the first loop through `bra` into its bottom test and copies with a separate `dt` counter;
  ours duplicates the loop header and shares the counter), `FUN_0002766c` (header writer: the firmware keeps a pointer
  to the stack struct in r4 from the start and adds 20 to it in place for `strncpy`; ours folds it into r14),
  `FUN_0002791c` (header reader: the magic is a `switch`, the error store and the `ok` flag share a tail; ours lays the
  `n != 84` error block and the register of the index copy out differently), `uio_open` and
  `openfile` (`0x27d68`, `0x27f38`, `0x2880c`: 236 to 304 lines each, the init loop over the 64 records, the string
  literals at `0x78dbc`-`0x78e88` and `FUN_0002791c`/`FUN_0002766c` calls; not attempted beyond reading). The
  `.rodata` span of the object grows with each function that gets its strings (`closed` so far).
- Channel controller (`0x29a00`-`0x2a038`): `cc_ring` object holds the ring buffer statics (`.bss` `0x93384`-`0x9339c`,
  the `DATA CUT` pointer at `.data` `0x81f00` and its string) with `FUN_00029ae4` (put) and `FUN_00029b94` (get) in C;
  the read and write cursors are `volatile` (the firmware reloads them after every store). `FUN_00029a00` (init) and
  `FUN_00029aa0` (free) stay parked: init has the flag in r10 and the size in r9 (ours the reverse) and keeps the
  cursor reload through one address register; free has `ring_rate = 0` in the `bsrf` delay slot after `mov.l @r8,r4`
  where ours stores before loading. `FUN_00029c08` and `StarRec_CC_InputGetProcessedSamples` (`0x2a800`, `cc_input_processed`) is in C; the rest (64-bit `dmuls.l`/`subc`, `__divdi3_i4`, function
  pointer calls, a 940 byte frame) are parked or not started. A 64-bit division is declared `extern long long f(long long, long long) __asm__("__divdi3_i4")`.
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
  prototype. Parked: `StarRecSCF_SetSeparator` (`0x1438c`), `StarRecSCF_RegisterKey` (`0x13384`),
  `StarRecSCF_SetColumnDefinition` (`0x1470c`), `FUN_000122f0` (`0x122f0`), `FUN_00012794` (`0x12794`),
  `FUN_0001285c` (`0x1285c`), `FUN_00012618` (`0x12618`), `FUN_00012958` (`0x12958`), `FUN_00012c10` (`0x12c10`).
- StarRec_CC_GetControlValue (0x2a788): table and case order match; the value register is r4 where the firmware uses r1 (case 2 stores through the slot). return, goto and rc forms tried.
- `FUN_00025734` and `FUN_00025780` (FIR dot products over a stored table, `0x25734`, `0x25780`): the firmware multiplies with `mul.l` (the two loads as separate `int` locals; a plain `short` product gives `muls.w`) and recomputes `tab + idx` at the bottom of the loop; ours matches the multiply but allocates r8/r9 for the constants and puts the accumulate in another slot. `FUN_000257cc` and `FUN_00025822` (`0x257cc`, `0x25822`) start with `sts macl,r3` before any multiply: their input is the caller's `macl`.
- `FUN_0001a21c` (Io get one character, `0x1a21c`): everything matches (size switch with the default block first, then cases 0, 2, 1) except the one-byte case, where the firmware keeps the pointer in r2 and the byte in r1 and ours swaps them (`*s->ptr++`, a pointer local and a value local all give ours).
- `ident_write` (`0x268b4`): same text as ours except the register numbers: the firmware keeps `n * 2` in r8, the handle in r9, the buffer in r10 and `n` in r11; ours puts `n * 2` in r10 whether it is a local or repeated (the first two functions before it, `ident_read_b`, `ident_getExtensionType` and `ident_putExtensionType`, are in C). It stays asm after the `ident_read_b` object.
- `FUN_00025530` (SRC sample rate setter, `0x25530`): body, branches and constants match; the status lives in r7 in ours where the firmware keeps it in r2 (it holds `0x38003` from entry, `sel` copy in r3). An extra unused fourth parameter and the `? :` form did not move it.
- `StarRec_CC_Deinit` (`0x2a3dc`): the loop and the close calls match; the firmware opens with `mov #-1,r1; negc r1,r1; tst r1,r1` for `h != 0` (the `&&` form of a null test) where ours is a plain `tst r4,r4; bt.s`; no condition with the extra operand was found.
- `FUN_00015a58` (TEF header getter, `0x15a58`, `SCF_GetHeaderInformation` with three stack arguments, six parameters): everything matches except the tail: the firmware ends the `rc = 2` path with `bra` and the `add #12,r14` frame pop in its slot, then the `rc = 3` block with its own pop before the shared pop; ours folds both. `if (h != 0) ... else rc = 3`, `return 3` and a leading `h == 0` block give the fold or a different preamble.
- `read_lex_header` (`0x27370`): untried; the same shape as `check_uio_ident` (four `free; return -1` tails ahead of
  the loop). The header writers before it are in C (`write_header`).
- `FUN_00035390` (the ANS encoder bit packer, `0x35390`, 148 lines with a two-level carry loop) and `FUN_00029e30` (CC time helper, 64-bit `dmuls.l`/`__divdi3_i4`) were read and not drafted.
- `StarRec_IoFormatWriteBOM` (`0x1c96c`): matches except the kind and mode registers (ours r2/r3, firmware r3/r2).
- `StarRec_IoFormatSet` (`0x1c744`): matches except the range test copies `a` into r2 (`mov r5,r2; add #-1,r2`) where ours decrements r5 in place; unsigned, temporary and two-sided compares gave the same.
- `StarRec_NoneCodecEncode` (`0x2e198`): the `n == 0` block and the shared `rc = 4` block lay out like the firmware, but the firmware forms `n + 1` for `*outlen` in r1 from a copy of n (ours adds in place on r8) and tests `cmp/hi r1,r2` where ours is `cmp/hs r2,r1`. `NoneCodecDecode` is in C.
- `FUN_0002e394` (codec table lookup by name, `0x2e394`, 12-byte records, `StarRec_PAL_strcmp`): the head matches with `else if` null tests; the firmware lays the `p == 0` block (`cont = 0`, branch past the `mov r11,r0`) ahead of the `strcmp` call, ours puts it after; `p != 0` nesting and swapped inner tests did not move it.
- `FUN_00017ca4` (byte swap of a buffer by element size 4 or 2, `0x17ca4`): the firmware tests `cmp/eq #4,r0` on `size` copied to r0 at entry, advances the buffer register r5 in place and swaps through r0; ours copies the buffer to r11 and orders the compares 2 then 4 (`switch` with `default` first, `if` chains and `for` or `do` loops tried).
- `FUN_00016ee8` (hash table size: next odd prime at or above `(n * 11 + 22) / 10 | 3` stepping 4, trial division through `__udivsi3_i4`, `0x16ee8`): the prologue and the divide loop are close; the firmware enters the loop through a `bra` into its middle with the function pointer copied to r8 and the result flag in r0, ours keeps the flag in r8/r9 and does not rotate the loop; `for`, `do`-`while` and a `static inline` primality helper all differ in layout.
- `FUN_00029ed8` (CC time accumulate, `0x29ed8`, calls `FUN_00029e30` and `FUN_00029c08` with a `long long` stack argument): block order and the stack argument match; the firmware loads `@(52,r8)` after the `@(24,r3)` test and stores `@(48,r8)` in the `bt.s` slot, ours loads and stores it ahead of the test (a sub-struct pointer local pins r9 instead of the temporary r3; moving the store into both branches changes the layout).
- `StarRec_ANS_Encoder_DeInit` (`0x34f54`): the free cascade (fields 56, 52, 64, 0, 8, 60, then the record) matches; the firmware tests `*h` in r4 and copies it to r8 afterwards (the first field load is `@(56,r4)`), ours loads `*h` straight into r8 (`||`, `else if` and a separate `e = *h` tried).
- `StarRec_BStrWriteInt16Array` (`0x193fc`; `WriteInt32Array` `0x19548` is the same shape, not tried): every instruction matches except the status and the `n * 2` copy swap r9/r10 (firmware status r9, length r10; ours the reverse; declaration order and a `len` local did not move them) and one `bf` where ours has `bf.s` after the `IoWrite`; it calls `FUN_00017ca4` (swap, parked asm), `internStarRec_PAL_malloc`, `StarRec_PAL_memcpy`, `internStarRec_PAL_free`.
- `StarRecSCF_SetSeparator` (`0x1438c`): the firmware keeps the status in r1 and forms `h + 64` afresh for `wbuf`; ours keeps it in r0 and reuses `h + 12` (`add #52`). `if (h == 0) rc = 2; else` and a nested `e` did not change it.
- `StarRecSCF_RegisterKey` (`0x13384`): matches except the key and status registers (firmware key r10, status r9; ours the reverse); an `if (h == 0)` chain and a `key` copy did not move them.
- `StarRecSCF_SetColumnDefinition` (`0x1470c`): the firmware keeps `idx` in r10 and `flags` in r13 and forms `flags & 1` late into r10; ours spills `flags` and holds `h + 64` in r10.
- `FUN_000122f0` (`0x122f0`): matches except the column table walk: the firmware loads `tbl + off` into r6 and `@r6` where ours uses `@(r0,r10)`; a `name` local did not change it.
- `FUN_00012794` (`0x12794`): matches except `rc = res != 0 ? 4 : 0`, which the firmware forms as `subc`/`not`/`and #4` and ours as `subc`/`add #1`/`shll2` (`res ? 4 : 0`, `res == 0 ? 0 : 4`, `-(res != 0) & 4` and an `if` gave the same or a branch).
- `FUN_0001285c` (`0x1285c`): matches except the delay slots: the firmware loads `h->e.msg` into r4 in the `bsrf` slot of each error `sprintf`, ours before the format address; the realloc, convert and `FUN_00012794` calls are as the firmware's.
- `FUN_00012958` (`0x12958`): the firmware duplicates `tst r11,r11` into the `bra` slots of the error blocks and tests the character size 1, then below 1, then 2; ours differs in both (`switch` with `default` first tried).
- `FUN_00012c10` (`0x12c10`): the firmware keeps the `added` flag and the key array pointer in stack slots and the count pointer in r13; ours uses registers and a smaller frame.
- `FUN_00012618` (`0x12618`): the table growth with `add = (idx - cols) * 20` computed ahead of the `realloc` matches; the firmware keeps `idx` in r8, the table pointer in r9, `cols` in r10 and 20 in r11 with a 16-byte frame, ours r11/r8/r9/r10 and 20 bytes.
- `FUN_0001f810` (UTF-8 encode one character, `0x1f810`): firmware keeps the shift in r3 and the lead byte in r7, status r8, mask r9; ours swaps shift/lead (r7/r3) and the status/mask pair whatever the declaration order.
- `StarRec_IoFormatHaveBOM` (`0x1c9c4`): the `kind` switch (default, 1, 4) and the unsigned mode compares match; the firmware loads `mode` into r4 in the kind 4 block and puts `*out = 0` on the shared `mov #0,r1` ahead of the mode load, ours orders the `*out` stores and the r1/r3 call register differently.
- `StarRec_HexCodecEncode` (`0x2e008`) and `Decode` (`0x2e0cc`): Encode matches except n/outlen in r8/r9 (firmware r9/r8); Decode needs the digit test in its own order (`and #223`, `-65`, `cmp/hi 5`, then `-48`, `cmp/hi 9`) and keeps `i` in r3 with `rc` in r8; ours pushes r9 and uses r4/r5. The 16-byte digit table is a stack copy from `"0123456789ABCDEF"` at `0x79714`.
- `FUN_0001a2f4` (Io write loop with retry, `0x1a2f4`): matches except `done += *outn` and the `msleep(0)` pointer load schedule (ours loads the PLT offset ahead of `mov r0,r9`); a separate temporary for the call result did not move it.
- `FUN_00017368` (hash insert with rehash, `0x17368`): the firmware keeps `h` in r13 and unrolls the probe loop once with the divide function in r9/r11; `if (h == 0) return` chains give the stack layout but `do`/`while` probes allocate r8-r11 differently.
- `FUN_0001adcc` (Io init, `0x1adcc`): the `1 << mode` tests (`tst #19`, `tst #108`) match; the firmware lays the `rc = 2; return` block ahead of the calloc block with the status in r10, ours reverses them (`return rc` early forms made it worse).
- `StarRec_BStrEndBlock` (`0x186f0`): everything but the flag `h->f20 <= 0` (the firmware forms it as `cmp/pl`, `subc`, `not`, `and r0` with `mov #1,r0` in the delay slot of the seek test; ours is `movt`).
- `StarRec_IoSeek` (`0x1c000`): the firmware keeps the offset in r10 and the whence in r9 and shares the single `seek` call of the buffer-adjust and plain paths; ours swaps r9/r10 and orders the `sub` before the call.
- `StarRec_IoReadUTF16` (`0x1b144`) and `IoReadUTF32` (`0x1b240`): the body matches with a `volatile int done` (the firmware keeps the flag at `@(4,r14)` and the character at `@r14`; ours swaps the slots whatever the declaration order) and `i`/`buf` in r10/r9 (ours r9/r10).
- Untried (the SCF cluster is down to `FUN_000123c4`, `FUN_00012e2c`, `StarRecSCF_CheckNextLine`, `SetHeaderInformation` and `WriteDataLine`): `FUN_00014f94`,
  `FUN_00015e00`, the BStr and Io readers/writers (`IoRead`, `IoLine*`, `IoHeader*`, `FUN_0001ce84`,
  `FUN_0001a6a0`, `FUN_0001ab94`, `FUN_0001a440`, `FUN_00018264`), the big SML functions (`Open`, `OpenEx`, `Close`, `CheckNextLine`,
  `GetColumnScripts`, `SetSortedColumns`, `SetColumnScripts`, `SetHeaderInformation`, `Set11HeaderInformation`,
  `GetColumnSubentries*`), UniConv `Init2`, `XToUTF8`, `UTF8ToX`, the Hangul and normalization functions, the Unicode
  data functions (`0x21fa8`-`0x22690`, `Unicode_Data_Compactize`, `Unicode_Data_Load`), the remaining SRC functions (`*_process`, `FUN_00024244`,
  `FUN_0002480c`, `FUN_000255d0`, `FUN_00025124`, `FUN_00025bb4`), `FUN_00015644`, `FUN_00015afc`, `FUN_000180b4`, `FUN_000345f8`,
  the ident functions `ident_check` and `ident_copy`, the channel controller (`CC_Start`, `CC_InputData`, `CC_OutputData`,
  `CC_ChannelAdd`, `CC_Init`, the two `*Processing`, `CC_FinalErrorString`), `ANS_Encoder_Init`, `Encode`, `Decoder_Decode`, `Base64Decode`,
  `write_selected_IDs` and `check_uio_*`.
- Tenth pass: drafts compiled and parked (one difference each; the C is not kept):
  - `FUN_00022690` (`ud_find`, binary search of 16-byte ranges, `0x22690`): with the tail tests nested under
    `if (e->first != code)` the registers and the loop match; the firmware ends with `bt` to a separate `mov #0,r0`
    block (from the `>=` and `flags & 2` tests) behind a `bra; mov r7,r0` for `return e`, ours returns 0 through the
    `bt.s` slots. `return e` placed first, `e = 0` and a result variable flip hi/e to r7/r3.
  - `FUN_0001f988` (UCS2 string to UTF-8 length): matches except `s++` (`add #2,r8`) lands after `mov r0,r3` in the `bf.s` slot in ours; a result temporary was worse.
  - `FUN_0001f6a0` (strict UTF-8 decode returning `0x594`): the firmware copies `pos` to r8 and keeps the minimum in r4; ours keeps `pos` in r4 and the minimum in r8 (a `pos` copy coalesces).
  - `FUN_0001f73c` (line and column count over UTF-8): the firmware keeps the cursor in r6 with `&p` spilled to the stack; ours keeps it in memory.
  - `FUN_000170a4` (hash probe by key, 12-byte entries, `__udivsi3_i4` through the GOT): same shape; the firmware has the table in r10 and the state byte through `mov.b r1` then `extu.b r0`.
  - `FUN_000175c0` (hash insert): the firmware keeps `h` in a register copy with the key and value spilled to `@r14`, `@(4,r14)`; ours spills `h` too.
  - `FUN_0001a5b0` (Io read one character with CR handling): the character-size switch lays out 1, 0, 2 differently and the status/ok flags differ.
  - `FUN_00025414` (SRC setup, divides by `__udivsi3_i4`): matches except the `d12` store, which the firmware puts in the `bf.s` slot after the `@(12,r11)` load (ours stores first); a mode local was worse; `shld` shift constants pinned to r1 with `register ... __asm__("r1")` moved the whole allocation and was worse. Nested sub-structs at 28 and 64 (`SrcT *t = &s->t`) give its base registers.
  - `FUN_00017990` (file CRC with a 1 KB buffer, calls `FUN_00011d6c`): the firmware keeps `&got` in r9 and the handle in r10; ours the reverse.
  - `FUN_00023f94` (SRC set rate with ceil division): matches in shape; the firmware keeps `which` in r0 (`mov r5,r0` in a slot) where ours uses r3.
  - `ident_delete` (`0x26af8`), `ident_get` (`0x269f4`), `ident_init` (`0x263f4`): the 12-byte ident table at `.bss` `0x9247c` and the mutex/count/error words at `.data` `0x81de0`-`0x81dec` as hidden externs (`d_0009247c`, `d_00081de4`) give the firmware's GOTOFF; the loops differ in register numbers and `ident_init` shares the zero in r9 between the mutex reset and `i = 0`.
  - `FUN_00011e38` (path split), `FUN_00012164` (extension check), `Files_MakeFileName` (`0x22224`): the firmware spills `name` to the stack in the split, orders the frame set-up of `FUN_00012164` differently and keeps `dir` in r9 and the length in r10 (ours reversed); the strings `""` (`0x3dcac`) and `"/"` (`0x3dccc`) stay unowned.
  - `StarRec_IoFormatGet` (`0x1c670`): the firmware keeps one status in r3 and returns through a shared `mov r3,r0`; ours returns directly.
  - `StarRec_IoMemInit` (`0x1d364`): the firmware chains the four argument tests with `bt.s` to one `rc = 2` and holds the status in r9; ours folds them to `movt`/`negc`. The five handler addresses need `visibility("hidden")` externs to get GOTOFF.
  - `StarRec_CC_Reset` (`0x2a2ec`): the firmware forms `cc + 64` and `chan + 64` base pointers (nested sub-structs) and orders the zero stores differently.
  - `StarRec_BStrFindBlock` (`0x19760`): the firmware has a 16-byte frame with the list cursor inlined and the status in r3.
  - `StarRec_SRC_getInfo` (`0x23d34`): same shape; register choices differ around the `+64` pairs (`r9` base against `r10`/`r13`).
  - `StarRec_IoWriteUTF16` and `StarRec_IoWriteUTF32` (`0x1b4a0`, `0x1b5e0`): the firmware tests the arguments with an `else if` chain (`bt.s`, `mov #n` in the slot) where a `&&` chain gives `movt`/`negc`.
  - `StarRec_Base64Encode` (`0x2ddf4`): the base64 table is a 68-byte static (`0x796cc`) shared with the decoder; the firmware forms `(in == 0) | (outlen == 0)` with `movt`/`or`.
  - `StarRec_StrCodecMgrInit` (`0x2e2ac`): the firmware spills the arguments and keeps only the status in r11; the duplicate-name loop and the else-if nesting come out longer in ours.
- `FUN_00024598` (SRC pad-after-read, `0x24598`): body and branches match; ours loads the `v` fill value after the `@(4,r1)` counter update and ends the fill loop on `cmp/ge`/`tst` where the firmware has `cmp/hi` with a copied counter and `r4 = s` for the counter base. It calls `FUN_00024f88(p76, in, n, &cnt)`.
- `FUN_000258c0` (SRC buffer create, `0x258c0`): registers and flow match (`q` for the first calloc result, `r` for the second block); ours holds `b = a->src` in r7 where the firmware uses r4, which moves the loads of the `@(8,b)`/`@(12,b)` stores.
- `StarRec_CC_FinalErrorString` (`0x2a220`): the firmware tests `h` and `out` with the `mov #-1,r2; negc r2,r1; tst r1,r1` idiom (as `StarRec_CC_Deinit`), `1 >= state` as `cmp/ge`, and counts the channels with a `dt` loop that has `mov @r7+` and a copied counter; ours is `tst`/`bt`, `cmp/gt` and a `cmp/pl` loop. The summary string (`.rodata` `0x78f10`) is shared with the CC functions.
- `StarRec_CC_FinalErrorString`: see above. `FUN_0001770c` (table resize, `0x1770c`): flow, frame (`P` and the loop index live in the 7-word local with the copy at `@(0,r14)`) and `rc` in r13 match; ours loads the second `FUN_00016ee8` pool address and the calloc argument in another order (scheduling around `P`/`q`) and ends one instruction short.
- `StarRec_Base64Decode` (`0x2df04`): the firmware copies `in` to r3 first (`mov r4,r3` before the null tests), keeps `n`/`out` in r5/r6 and the error code and index in r4/r7 (both zero at entry), with `*outlen = cnt` in the `bf.s` slot of the loop test `(i < n) & (rc == 0)`; ours moves `n` and `out` to r4/r5 and adds a callee-saved register. The table is `.rodata` `0x795cc` (signed bytes, -1 invalid).
- `check_uio_old_uio` (`0x26cf4`): the draft (calloc of `2 * id_tab[id].a` ints, `uio_hasExtensions`, then a `ident_getExtensionType` loop: type 2 reads with `read_ni4` and checks with `ident_check`, anything else `skip_ni4`) differs in layout: the firmware has five separate `free; return -1` tails placed ahead of the loop body (`mov #1,r1` flag in the `ident_check` slot, `cmp/eq #1` then `#2` chain), ours inlines them behind the tests and shares or reorders the blocks; the error store is `d_00081de0 = 2`.
- `StarRecSML_GetColumnSubentriesByIndex` (`0x1f4f0`): the draft (status `st` apart from `rc`, whitespace split loops, `rc = 7` on a failed `realloc` that keeps looping) has the firmware's frame and arguments; the firmware puts the `st != 0` error block (`FUN_0001ddec`) at the end behind a `bf` and merges the split test with the first character load, ours puts the error block inline and uses `negc` for the token end test where the firmware does `movt`/`or`.
- `StarRecSML_GetColumnSubentries` (`0x1f344`): same body as `GetColumnSubentriesByIndex` with the column looked up by name and the split flag set by `strcmp` against the `.rodata` names at `0x3e9f0`/`0x3e9f4`; the firmware keeps `out` and the status in the stack struct next to the two `GetColumnDataByName` results and reloads them, ours keeps them in registers (a `volatile` `out` field did not move it) and the frame loads/ stores come out in another order.
- `StarRecSML_SetSortedColumns` (`0x1ec7c`): frame (`h`, `n`, `i`, `cap`, `len` in the 20-byte stack struct), calls and constants match; ours is one instruction longer: the firmware enters the loop at the `strlen` call with the first test inverted, ours keeps an extra `tst r10,r10`, and the `realloc` result is only tested (buf is not updated), which both do.
- `StarRec_CC_Init` (`0x2a094`): the validation chain (ranges of the config words as unsigned subtract-and-compare, the 64-bit `c->l44 - 2000 <= *(u64 *)0x78f08` test, `w0 == 0 || w24 <= 1000000`, two pointer tests) and the 360-byte object fill are in the draft; the firmware tests `out`, `c` and the two pointers with the `mov #-1,r2; negc r2,r1; tst r1,r1` idiom and compares `cmp/hs` where ours emits `cmp/hi` with swapped constants; ours is 15 instructions shorter and orders the object stores otherwise.
- `StarRec_SRC_Write_process` (`0x23b6c`): calls (`FUN_00024e44`, `FUN_000259cc`, `FUN_00025124`, `FUN_00025e58`), the `0x10003`/`0x18002` statuses and the `h->w60`/`q->w0` update are in the draft; the firmware tests `in`, `n` and `h` in an interleaved order with the `mov r1,@r4` store of the zero/one flag in the `bt` slot, and keeps `res` and the two counts in separate stack words (`@(12,r14)`, `@(0,r14)`, `@(4,r14)`); ours is 5 instructions shorter and reorders the entry tests.
- `check_uio_ident` (`0x26bb0`): the same body as `check_uio_old_uio` (draft above compiles for it unchanged apart from the name); here the firmware puts the loop head (`ident_getExtensionType`) after the three-way flag test and the seven `free; return -1` tails after the loop, with `uio_hasExtensions` jumping straight into the loop head; ours inlines the tails and is 23 instructions shorter.
- `StarRec_ANS_Encoder_Init` (`0x35014`): the draft (calloc of 72 bytes, seven callocs for the tables and buffers, the 33-entry mask table, `DeInit(&h)` on failure with `h` on the stack) has the firmware's calls and constants; the firmware keeps `rc` in r9 with one exit (the early `rc = 1` and `rc = 2` fall to the common `add #4,r14` return) and reloads `h` from the stack slot after every `calloc`, ours returns early and keeps `h` in r8, ending 7 instructions shorter.
- `StarRec_UniConv_HangulDecomposition_UCS2` (`0x212b0`): the draft (scan for a syllable `(c + 0x5400) <= 0x2ba3`, `realloc` to `6 * n * 5 / 4 + 20`, L/V/T split with `/ 588`, `% 588 / 28`, `% 28`) is two instructions longer; the firmware does the division by the `0x92492493`/`0x6f74ae27` multiply-high pairs (`dmuls.l`, `shad`) and keeps the scan counter in r0 with the table constants `0x2ba3`/`0x5400` loaded before the loop, ours uses `cmp/ge` on a separate counter.
- `StarRec_BStrClose` (`0x188d8`): the draft (read close: drain the block list with `LL_isEmpty`/`getFirst`/`free`/`getNext` (status `!= 0 && != 3` gives 12) then `LL_deInit` and `free`; write close: `BStrWriteInt32` of the length, `IoTell`, `IoSeek` 20/32/24 with `FUN_00017bac`/`17ac8`/`17990` in between, status 12 on a failed call) compiles with the firmware's calls; the firmware keeps `rc` in r8 and the handle pointer in r9 (ours the reverse) and puts the write path ahead of the read path.
- `StarRec_BStrOpen` (`0x18eb4`): the draft (calloc of 56, `LL_init`, endianess flag, the `BSTR` header writes for mode 1 and the `BStrReadInt32` checks with statuses 3/4/5 for mode 0, cleanup with `LL_deInit` and `free`) is within 5 instructions; the firmware tests `out` and `io` as two separate `bt.s` branches into the status 2 return and copies `io`/`mode` into r11/r10 in the other order, with a 16-byte frame (ours 20: the spill of `out` sits at `@(16,r14)`). `BStrOpenEx` (`0x18bd4`) is the same with a sixth argument (`<= 2`, status 12 otherwise) and a 16-byte header block.
- `StarRecSML_GetColumnScripts` (`0x1eac0`): the draft (mode 2 check, `GetColumnDefinitionByName`, `FUN_0001df24`, `FUN_0001de6c` for the script count, capacity growth by `realloc`, `GetKeyInfo` and the whitespace split into `arr`) compiles with the firmware's calls but is 15 instructions shorter: the firmware keeps `n`/`str`/`len` in the 24-byte frame (`@(8..16,r14)`) and rewrites the split with `negc` end tests and its own tail for the last token; its `cnt` argument is spilled at `@(20,r14)` and `out` kept in r11.
- `StarRec_UniConv_HangulDecomposition` (`0x210ac`): the UTF-8 form of the UCS2 function above (lead bytes `0xea`-`0xed` found by `(c + 22) <= 3`, `strlen * 3 + 1` bytes needed, `realloc` to `need * 5 / 4 + 20`, jamo written as 3-byte sequences); the draft is 47 instructions short: the firmware decodes the three bytes inline with `shld` and the `0x6f74ae27`/`0x92492493` multiply-high division, ours calls a helper for the 3-byte store and the compiler folds the division differently.
- Twelfth pass: drafts compiled and parked (the C is not kept):
  - `ident_copy` (`0x2691c`): ours 105 against 108; the firmware keeps the source record pointer in r4 across the copy loop.
  - `write_selected_IDs` (`0x26e28`): ours 115 against 122; the firmware tests `*names` at the bottom of the loop with the test duplicated at entry, ours rotates it.
  - `StarRec_IoHeaderSet` (`0x1c5a0`): ours 109 against 104 in a single status chain; the firmware nests the `a`/`d`/`e` tests, keeps the status in r10 and forms `h + 124` with the field at `+60`.
  - `FUN_000255d0` (SRC create, `0x255d0`): ours 167 against 178; the firmware keeps the partial range-check status in r0 and the final status in r8 (`0x30003` is loaded at entry).
  - `FUN_0001a440` (Io read one character with refill, `0x1a440`): ours 173 against 184; entry register assignment of `h`, `out` and `n` (r10/r11/r8 against r9/r10/r8) and the zero constant register.
  - `FUN_0001a6a0` (Io put one character with newline modes, `0x1a6a0`): ours 241 against 240; entry argument copies and the size switch schedule differ.
  - `FUN_0001ab94` (Io text header writer, `0x1ab94`, strings `#%s V%d.%d`, ` %s`, `;`): ours 267 against 284; the firmware keeps the last-line flag in a stack slot (frame 108 against 104).
  - `StarRec_IoLinePut`, `StarRec_IoLinePutUTF16`, `StarRec_IoLinePutUTF32` (`0x1bc04`, `0x1bd54`, `0x1beac`): ours 165/167/167 against 168/172/170; the firmware loads the zero constant before `mova` and puts `h` in r8 and the output pointer in r10 as ours, the rest of the entry differs in order.
  - `StarRec_IoLineGetUTF16` and `StarRec_IoLineGetUTF32` (`0x1b97c`, `0x1bac0`): ours 155 against 162; the firmware tests `kind != 1` (the `rc = 4` block) before the string and size tests.
  - `StarRec_IoLineGet` (`0x1b71c`): ours 299 against 304 with `s == 0` and `n < 2` as two `else if` arms; the firmware keeps `s` in r10, the index in r9, `n` in r13 and the last flag in r11 (ours spills `n`); pinning the four gives 311 and a different entry, direct `h->q->` accesses instead of the `q` local change nothing. Fifteenth pass: not retried.
  - `StarRec_BStrOpenEx` (`0x18bd4`): ours 345 against 368; `r5`/`r6` swapped at entry and the output pointer lives at `@(8,r14)` in the firmware.
  - `FUN_00035390` (ANS encoder bit packer, `0x35390`): ours 149 instructions against 144; the firmware spills `a` to `@r14` and keeps the status in r13 (zero loaded at entry), ours keeps the constant 0 in r1.
  - `StarRec_CC_InputData` (`0x2b064`, log strings at `0x79004`/`0x78ee4`, level at `.bss` `0x93384`): ours 249 against 260; same flow, the 64-bit counter increment (`addc`) and the `@(32,r1)` load are scheduled in another order.
  - `StarRec_CC_OutputData` (`0x2b26c`): ours 343 against 368; the firmware spills `out`, `delta` and `done` to stack slots and keeps the finished flag on the stack (`@(4,r14)`-style slots), ours keeps them in registers.
  - `StarRec_CC_ChannelAdd` (`0x2a4b0`): ours 345 against 364; the firmware tests `m` with the `mov #-1,r2; negc r2,r1; tst r1,r1` idiom (`&&` of the three pointer tests) and keeps `m` and `cfg` in r10/r9 where ours has r11/r9.
  - `StarRec_CC_Start` (`0x2a8a4`, 996 bytes, strings `%s:\\n`, `- conQR = %d`, `- conIOL_SOD = %d`, `- QueueSize[%d] = %d`, `Start Fail: SRC returns %d`): ours 1015 instructions against 992; the prologue differs (frame size `mov.w` constant ahead of the GOT load) and the log macro's two `sprintf` calls schedule differently.
  - `FUN_000180b4` (BStr block reader, `0x180b4`): ours 205 against 216; the firmware zeroes `pos`/`done` through r1 at entry and keeps the end offset in a stack slot, `@(12,r14)` frame 20 against 16.
  - `FUN_000345f8` (ANS bit reader, `0x345f8`): ours 239 against 238; same shape, the zero constants and the status flags take other registers (`mov #0,r8` early in ours, r1 first in the firmware).
  - `FUN_0002480c` (error code to name string, `0x2480c`, 16-byte records at `.data` `0x81b64`, string pointers `0x81b50`-`0x81b60`): ours 351 against 362; the firmware forms `neg` after loading the stack locals (frame 24 against 28) and keeps the zero extension pointer in r1 first.
  - `FUN_0001ce84` (file backed Io open, `0x1ce84`, modes `rb`/`wb`/`wb+`/`rb+` at `0x3e998`-`0x3e9b8`): ours 215 against 264; the firmware's mode switch yields GOTOFF string pointers shared with the empty string `0x3e990` and a frame-offset table, which a plain `?:` does not reproduce.
  - `StarRecSML_CheckNextLine` (`0x1e46c`, strings `Script_`/`Sort` at `0x3e9c4`/`0x3e9d4`): ours 287 against 310; the firmware keeps more locals in stack slots (frame 40 against 36: the key array, its count and the column pair) and zeroes the status first.
  - `StarRecSML_SetColumnScripts` (`0x1ede8`, strings `%s%d`, `Column`, `` ` ``): ours 309 against 304; the firmware tests `(h == 0) | (scripts == 0) | (name == 0)` with `movt`/`or` ahead of the GOT set-up where ours branches on each.
  - `FUN_00015afc` (TEF header setter, `0x15afc`, strings `TEF`, `ID`, `Ortho`, `Pho`, `Pseudo`, `PhoneticAlphabet*` at `0x3e714`-`0x3e7d8`): ours 301 against 316; the strings are local literals here (the firmware shares `SAMPA`/`PseudoSAMPA` with other functions) and the callee-saved registers load in another order.
  - `UTF8_Lower_Hashed` (`0x22aa4`, lower-case byte table `.data` `0x7efd4`): ours 240 against 260; the emit loop after a hash hit is laid out differently (the firmware shares the `param_4 < 2` capacity tests in one tail) and the frame is 12 against 4 bytes.
  - `StarRecUniConv_XToUTF8` (`0x1ff60`): ours 295 against 302; the firmware zeroes `need` and the status through r8 after copying the arguments (`r5`->r9, `r7`->r11, `r6`->r13 order), ours zeroes first.
  - `StarRecUniConv_UTF8ToX` (`0x201bc`): ours 351 against 368; the firmware spills `out` to a stack slot (`piStack_24`) at entry and keeps `n` in r13, ours keeps both in registers.
- Thirteenth pass: first drafts compiled and parked (the C is not kept; counts are halfwords including the literal pool):
  - `FUN_00029e30` (CC clock sample, `0x29e30`, calls `StarRec_SRC_getUsedEntries` and `__divdi3_i4`): complete draft, ours 85 against 87; the sub-struct fields are at `+32`, `+36`, `+40`, `+52`, `+56`, the `g = &h->g` set-up sits inside the retry loop, and `register CCG *g __asm__("r10")` gives the firmware's r9/r10 and the `negc`/`or` test; the remaining difference is scheduling: the firmware loads `h->w28` for the call first and puts the `g->w32` store in the `bsrf` slot, keeps the two compared values in r7/r8 for the stores, and loads `g + 52` and `g + 56` ahead of the compare. Fourteenth pass: reading the two `(a, b)` pairs as 8-byte struct copies (`s.p = g->p52`, `*out = h->p20`, a `struct { int s0; P8 p; }` for the callee) gives the firmware loads-then-stores in r1/r2; left is the call-argument load `h->w28` hoisted ahead of the `stop` byte load, the late call-address load and the post-call compare (`v1`/`v2` locals as the compared values give r7/r8); 120 statement orders do not move it. Fifteenth pass: `register CCG *g __asm__("r10")` with the two `(a, b)` pairs as 8-byte struct copies is 88 against 84 (57 differ); `stop != 0 || s[2] != g->w56 || s[1] != g->w52` as the loop test is 82 (52 differ); neither moves the `h->w28` argument load or the `bsrf` slot store.
  - `Unicode_Data_Compactize` (`0x2252c`, 16-byte records, run flags 1/2): complete draft, ours 139 against 144; the firmware keeps the run state and the advance flag in stack slots (a struct with the two 16-byte `memcpy` buffers reproduces the slots) and spells the run-state test as `bVar & !st` with `negc`, ours branches differently from the second test on.
  - `FUN_00025bb4` (low-pass biquad cascade design, `0x25bb4`, tables at GOT `0x454`/`0x49c`, constants `0.9`, `pi`, `0.25`, `4.0`, `6.0`): complete draft, ours 271 against 280; the prologue, the three callocs and the checks match; the firmware converts `min(a, b)` and `2 * max(a, b)` in the other order (`fsts` into fr6 before the second `float`) and loads the `fdiv` operand after the fpscr switch.
  - `FUN_00025e58` (cascaded biquad on 16-bit samples, `0x25e58`, 5 float coefficients per stage, `n == 1` and `n > 1` paths): complete draft, ours 355 against 336; the firmware spills the four arguments to a 32-byte frame (ours 48 and a saved `fr12`) and tests `(stages - 1 <= 2) & (n != 0)` with `movt`.
  - `FUN_00015e00` (TEF open core, `0x15e00`): complete draft, ours 1323 insns against 1332; the prologue and calloc chain match from the start, the column-definition checks are written out per column (ID, Ortho, Pho, Pseudo) and differ in branch layout and error-text order, and the phonetic charset blocks are shared differently.
  - `FUN_00018264` (BStr header reader with block list scan, `0x18264`): complete draft, ours 483 against 494; inlines the block-list reader and `FUN_00017990`/`17bac`/`17ac8` calls as the firmware; the firmware keeps `h` in r9 and `mode` in r13 with the shared `mov #0,r8`/`mov #48,r11` constants (ours r10/r11, zero in r3), the frame (44) matches.
  - `FUN_00015644` (TEF line writer, `0x15644`: joins the two word lists with spaces into `h->buf`, `illegal space in %d. phonetic description (%s) detected`): complete draft with the join loop written twice as a macro, ours 503 against 522; the firmware's frame is 24 bytes (ours 16: `n1`/`flag` are spilled at `@(8,r14)`/`@(12,r14)`) and the arguments take r10/r8 where ours has r8/r11.
  - `StarRecUniConv_Init2` (`0x1fa68`, name tables `ISO_8859-1:1987`...`UCS-2`, iana file lookup through the vtable at `+24`): complete draft, ours 571 against 576; the firmware's frame is 24 bytes (ours 20) with `name` in r9, `ver` zero-extended into r8 and `vt`/`logf` loaded into r11/r13 from the caller's frame slots; the `strcmp` chains match.
  - `Unicode_Data_Load` (`0x21fa8`, UnicodeData.txt parser: `;` field split, `First>`/`Last>` range flags, category flags 4/8/0x10/0x40/0x80, simple case maps in fields 12/13): rough draft of the filter merge against the second table, ours 609 against 634; the range/filter tail is the part not understood.
  - `uio_open` (`0x27f38`): flat draft with the init loop on `i` and the `done:` tail at the end of the function (`goto done` from both paths, `bad:` before it) matches the firmware to the write path's `FUN_0002766c` call, where the firmware loads the call address into r0 after the `fd` store and ours uses r1 (ours 261 against 262); `kind` is tested as `if (kind != 1) { m = "wb"; if (kind != 2) goto bad; } else m = "ab";`. `openfile` (`0x2880c`) is not retried.
  - `openfile` (`0x2880c`): same draft with the header skip loop (`read_i4`/`skip_ni4` while the version byte is above 1) and the `write_i4` header for writing, ours 295 against 300; same difference.
  - `StarRecSCF_WriteDataLine` (`0x14a54`): complete draft (column check loop with the two status 6 messages, join with the separator into `wbuf` growing by `((len + n) * 12 + 24) / 5 >> 1`, then `FUN_0001285c`, clear of the column strings), ours 263 against 258; the firmware forms `h + 64` once into r1 and compares the column count with `cmp/hs` in the loop head, ours keeps the count in r1 and orders the pointer set-up otherwise.
  - `StarRecSCF_SetHeaderInformation` (`0x1448c`): the firmware uses one variable for the status and the encoding flag (`rc` r11 starts at 2, `*p = rc`, `rc = 4` on a BOM failure) and ends every path with one `return rc`; written that way the frame (20) and the entry match (311 against 320), but ours keeps `h + 64` in a register for the whole function (firmware: r8 `h`, r9 `h + 64` only up to the `CharsetWidth` call, `mov r8,r1; add #64,r1` after) and puts `st` in r8 where the firmware has r10; declaration orders do not move them.
  - `FUN_000123c4` (SCF column value store, `0x123c4`: quoting test, buffer growth by `realloc` with pointer rebase of the column table, quoted copy): complete draft, ours 309 against 298; the firmware keeps `h` in r10 and the value in r13 (ours r11/r13 and an extra copy), and shares the `h + 0x80` offset load.
  - `FUN_00012e2c` (SCF open core, `0x12e2c`: 0x90-byte record, `IoModeGet`/`IoFormatGetCharSize`/`IoHeaderGet`, the `_` split of the first header word, `UniConv_Init`): complete draft with the firmware's error messages, ours 561 against 520; the firmware returns through one `StarRecSCF_Close` tail with the status flag recomputed (`bVar = rc == 0`) at each join, ours duplicates several of the joins.
  - `StarRec_ANS_Decoder_Decode` (`0x347d4`, state word at `h[13]`, bit reader `FUN_000345f8`): complete draft as a `for (;;) switch (state)` with the four predictor cases (order 0..3) written out with one macro, the header cases 4/5/7, the shift case 6 and the zero block case 8, then the block flush with `realloc`, the 16-bit clamp and the `GetEndianess` swap; ours 819 against 828; the firmware tests the entry arguments with a `movt`/`or` chain ahead of the GOT set-up (`mova` first), ours branches.
  - `StarRec_ANS_Encoder_Encode` (`0x3559c`, packer `FUN_00035390`): complete draft (short block header, rounding shift, trailing-zero shift, order 0..3 residual sums and the best-order pick, the Rice parameter from `0x3e1`/`0x3f5` and `0x27c`/`0x1a4` scaled divisions, the four residual writers, history copy); ours 1061 against 1112; the early argument checks (`h`, `in`, `h[15]`, `h[12]`) compile to a branch chain where the firmware uses `movt`/`or`, and the status values of the early returns are guesses.
  - `UniConv_Normalization_First` (`0x21410`, 16-byte records at `.rodata` `0x3eb70`, four-level trie at `0x76e2a`/`0x7f054`, decomposition table `0x7146c`, compose tables `0x6c91c`/`0x6bfb0`): complete draft (UTF-8 packed decode, record flags 8/0x10/0x20, Hangul split by `/ 588`, `% 588 / 28`, `% 28`, optional compat map, ccc bubble sort, compose with Hangul LVT merge); ours 786 against 928; the firmware inlines each trie walk with its own `+ 0x8f054` GOT-relative base, ours shares one load per level, and the early return statuses (`0x502`, `0x503`) are guesses.
  - `StarRecSCF_CheckNextLine` (`0x136b4`): complete draft (line read in 8/16/32-bit form with the 1 KiB buffer growth on status 6, UTF-8 conversion into `wbuf`, `#` header lines with `Separator`/`Column<n>` keys, data lines split on the separator with quote and backslash handling, the end-of-stream column check), ours 1175 against 1286; the firmware lays the quote/escape state machine out with `goto`s into shared tails (`LAB_00023db8`, `LAB_00023f26`) and keeps the column offset counters (`+ 0x14` stride) as four separate stack words, ours uses the table pointer and one index.
  - `StarRec_CC_InputProcessing` (`0x2b54c`, 5240 bytes): complete draft with the log macro (`cc_level` at `.bss` `0x93384`, clock through the pointer at `0x93394`, `" VL%d %6d.%06d %s"`), overrun detection, equalise and init passes, the 2000 us margin cut, init frequency, and the per-channel adjustment loop with the hard/soft rate correction and the retry loop; ours 2541 against 2620; the prologue differs first (the firmware zeroes `r2` ahead of the callee-saved pushes) and the channel loops keep `iStack_*` counters in stack slots where ours uses registers.
  - `StarRec_CC_OutputProcessing` (`0x2c9c4`, 5168 bytes): complete draft (same log macro; pending/reference tests over the channels, discard after init, the 64-bit discarded-sample accounting by `addc` forms, correction/underrun detection, hard and soft frequency adjustment through `StarRec_SRC_Write_getParam`/`setParam`, the used-entries minimum tracking, final `Write_process` with the retry), ours 2479 against 2584; the two log strings for the used-entries minimum (`.rodata` `0x7955c`, `0x79594`) are not read and the status of the early flags is approximate.
  - `FUN_00024244` (SRC open, `0x24244`, calls `FUN_00024b94`, `FUN_000255d0`, `FUN_00025bb4`, `FUN_000258c0`, `FUN_00024148`): complete draft including the filter branch (`SrcQ` for `FUN_000255d0` with rin, rout, the length and a 1/2 direction word, `FUN_00025bb4(&h->w88, rin, rout)`, `SrcR` for `FUN_000258c0` with the `flt + 16` pointer and the `rout / rin * rin` check); ours 351 against 426 halfwords. The parameter check is an inlined helper returning `v` in r0 (`rc = check(p)` copies it to r13), the firmware also copies `p` into r3 for it where ours uses r8 directly, and the first `cmp/hi` takes r1/r2 where ours has r7/r1; the status/`ok` pair after the allocations is not yet laid out as the firmware's branches.

- Sixteenth pass: drafts compiled and parked (the C is not kept):
  - `FUN_00016d9c` (TEF key info with the phonetic alphabet fallback, `0x16d9c`): single exit with
    `if (h != 0) {...} else rc = 3;` and `rc = 12` ahead of the `p != 0` test gives the layout and frame (`out`, `len`
    and `*len` in the 12-byte frame); 21 of 166 halfwords differ: the firmware keeps `rc` in r10, `key` in r13 and the
    `GetKeyInfo` result in r11, ours r13/r11/r10 (all 120 declaration orders, `register`, a key copy and `goto` forms
    give the same), and one `mov r12,r5` lands in the first `strcmp` test's `bf.s` slot in ours.
  - `StarRec_IoWrite` (`0x1b33c`, modes 3/5/6 call `h->fn`, mode 4 writes through `FUN_0001a6a0`/`FUN_0001a3c8`):
    `int rc = 0;` declared ahead of the zeroed stack words gives the firmware's shared `mov #0,r3`, and the put loop
    with `while ((i < n) & (rc == 0))` matches; the firmware sends the four argument tests to one `bra exit` block
    placed right after them (`tst r7; bf body`), ours jumps straight to the exit (`else if` chain, `||`, `goto` and
    early-return forms tried; `||` places the block but gives `movt`/`or`).
  - `FUN_000259cc` (4-channel float FIR on 16-bit samples, `0x259cc`): `(rc == 0) & (n != 0)`, the conversion loop as
    `for (i = 0; i < n; i++)` (threads the `n == 0` path to the `memmove`), the `x * c` operand order of the last tap
    and `&f->buf[f->pos + i]` give 129 of 196 differing halfwords; the firmware's tap loop is rotated (entry test plus
    `bf.s` at the bottom), ours tests at the top with a `bra` back (a `taps` local and `cf[k]` indexing made it worse).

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
