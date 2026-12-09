# libtools

StarRec support library (`usr/lib/libtools.so`): linked lists, strings and character set conversion, the uio
reader/writer, SML/SCF/TEF stream formats, the ANS decoder and zlib 1.2.2. `make libtools` is byte identical; zlib
is built from its source, the PDI parser and character set code (`0x35e4c`-`0x3dbe8`) from C, as are the linked lists, bit and dynamic arrays, the memory and string pools, number, string and ident conversions, the SRC queue, CRYPTO and most of avn; the rest is asm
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
- uio (`0x27504`-`0x28ee0`, about 50 functions): the 64-record table at `.bss` `0x92784` (40 bytes each) and the flags
  at `.data` `0x81df4`-`0x81dfc` are GOTOFF-reached, so the region is one object or none. Not started.
- Untried: SCF (`0x12d54`-`0x15d74`), TEF, the BStr and Io functions, SML (`0x1e09c`-`0x1f640`, the thin wrappers
  around SCF are `tst`/`negc` null checks then `FUN_0001ddec`), UniConv and UTF8 (`0x1fa04`-`0x22cac`), the
  remaining SRC functions (`getInfo`, `*_process`) and the `FUN_*` in `0x29a00`-`0x2e000`.

## Build facts for C objects

- `@fixtypes`/`@fixtypes_end` (`.data` `0x81dcc`/`0x81ddc`) sit after every object whose `.data` is below `0x81dcc`
  and before any above it; listing them first adds two RELATIVE relocs and shifts everything.
- A C function called from asm or another object is global with `__asm__("FUN_xxxxxxxx")`; asm callees are declared
  `extern ... __asm__("FUN_xxxxxxxx")`.
- Statics in `.data` need an explicit `= 0`; `.bss` ones stay uninitialised. Objects with float code need
  `provide __fpscr_values`.
- `int rc = err; if (h) rc = f(h); return rc;` keeps the `bsrf` instead of a GOT sibcall.
