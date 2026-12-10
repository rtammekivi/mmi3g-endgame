# libtools

StarRec support library (`usr/lib/libtools.so`): linked lists, strings and character set conversion, the uio
reader/writer, SML/SCF/TEF stream formats, the ANS decoder and zlib 1.2.2. `make libtools` is byte identical; zlib
is built from its source, the PDI parser and character set code (`0x35e4c`-`0x3dbe8`) from C, as are the linked lists, bit and dynamic arrays, the memory and string pools, number, string and ident conversions, the SRC queue and parameter set addresses, CRYPTO, most of avn, the thin SML wrappers, UniConv init and info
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
- `UC_LetterNumberOther` (`0x22704`): the firmware ends with `mov #64,r2; and r2,r1; tst; movt r2; add #1,r2`;
  ours folds `(flags & 64) == 0` into `shld`/`xor #1`/`and #1`, also with a signed `flags`.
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
  `n != 84` error block and the register of the index copy out differently), `uio_open_buffer`, `uio_open` and
  `openfile` (`0x27d68`, `0x27f38`, `0x2880c`: 236 to 304 lines each, the init loop over the 64 records, the string
  literals at `0x78dbc`-`0x78e88` and `FUN_0002791c`/`FUN_0002766c` calls; not attempted beyond reading). The
  `.rodata` span of the object grows with each function that gets its strings (`closed` so far).
- Channel controller (`0x29a00`-`0x2a038`): `cc_ring` object holds the ring buffer statics (`.bss` `0x93384`-`0x9339c`,
  the `DATA CUT` pointer at `.data` `0x81f00` and its string) with `FUN_00029ae4` (put) and `FUN_00029b94` (get) in C;
  the read and write cursors are `volatile` (the firmware reloads them after every store). `FUN_00029a00` (init) and
  `FUN_00029aa0` (free) stay parked: init has the flag in r10 and the size in r9 (ours the reverse) and keeps the
  cursor reload through one address register; free has `ring_rate = 0` in the `bsrf` delay slot after `mov.l @r8,r4`
  where ours stores before loading. `FUN_00029c08` and the rest (64-bit `dmuls.l`/`subc`, `__divdi3_i4`, function
  pointer calls, a 940 byte frame) are not started.
- A local `struct uio_rec *base = uio_tab; r = &base[n];` per lookup gives the firmware's constant in r2 and table
  address first; `&uio_tab[n]` directly puts the 40 first. A second lookup after a call needs its own base variable.
  A struct field at offset 64 or more reads as `mov.l @(0,r1),r4` after `add #64,r1`; a plain `*(int *)(p + 64)`
  gives `@r1`. A `for (i = 0; i < n; i++)` over `short *` with `*buf = ((unsigned short)*buf >> 8) | (*buf << 8);
  buf++;` is the byte swap with `extu.w r1,r2`; an `unsigned` inner counter keeps `cmp/hi` instead of `dt`.
- A global callee in the same object is called through `bsrf` with a PLT reloc (the caller sets up r12 even when it has no
  other GOT use); `static` makes it pc-relative. A switch whose last blocks are `default` then `case 5` keeps the
  firmware's block order (`StarRec_IoFormatSetEndianess`, `SetCharSize`, one object each).
- Functions that pass `.rodata` strings through GOTOFF (SCF `GetColumnCnt`, `GetOrgDataLine`, `GetNextOrgDataLine`,
  `GetHeaderInformation`, `SetSeparator`, the TEF `*Data2`, the Unicode-data users such as `UC_NORMSUPPORT_LNOC`,
  `FUN_00021f64`): the linker merges identical strings, so `state violation` (`0x3dd10`) and the 16-byte property
  table at `0x3eb70` have one copy shared by many functions and no `d_<address>` symbol (those exist only where a
  data word points). One object can own the span; the others would need a label.
- Untried: the rest of SCF (`CheckNextLine`, `SetHeaderInformation`, `SetColumnDefinition`, `FUN_00014f94`,
  `FUN_00015e00`), the BStr and Io readers/writers (`IoRead`, `IoWrite`, `IoLine*`, `IoHeader*`, `FUN_0001ce84`,
  `IoMemInit`, `FUN_0001d5a4`), the big SML functions (`Open`, `OpenEx`, `Close`, `CheckNextLine`,
  `GetColumnScripts`, `SetSortedColumns`, `SetColumnScripts`, `SetHeaderInformation`, `Set11HeaderInformation`,
  `GetColumnSubentries*`), UniConv `Init2`, `XToUTF8`, `UTF8ToX`, the Hangul and normalization functions, the Unicode
  data functions (`0x21fa8`-`0x22690`), the remaining SRC functions (`getInfo`, `*_process`, `FUN_00024244`,
  `FUN_0002480c`), `FUN_000258c0`-`FUN_00025e58`, the CC functions and the Base64/hex/codec manager `FUN_*` in
  `0x2ddf4`-`0x2e4cc`.

## Build facts for C objects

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
- A wrapper that tail-calls a function in the same object needs that function `static` to get `braf`; an extern or
  global callee gives the GOT `jmp` (`StarRec_SRC_Write_close` and `Read_close` call `FUN_000241dc`).
- A `switch` with a jump table puts the table in `.rodata` when the object also holds other functions: a compiled
  function outside the object's `.text` range still adds its table to the link (`.rodata` grows). One switch per
  object when its range is smaller than the file.
- Library `PipeClose` and friends are truncated in `.dynstr` (`StarRec_PAL_PipeC[...]`): the name is
  `StarRec_PAL_PipeConnect`; resolve a PLT slot through its `.rela.plt` entry, not the string.
- `.rodata` of a string-returning function: `object ... .rodata <start> <end>` with the end rounded up to the next
  string (`ident_strerror`: `0x78d38`-`0x78d50`).
- A C object name equal to a zlib object (`crc32`) is compiled from the zlib source: use another name.
