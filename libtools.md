# libtools

StarRec support library (`usr/lib/libtools.so`): linked lists, strings and character set conversion, the uio
reader/writer, SML/SCF/TEF stream formats, the ANS decoder and zlib 1.2.2. `make libtools` is byte identical; zlib
is built from its source, the PDI parser and character set code (`0x35e4c`-`0x3dbe8`) from C, as are the linked lists, bit and dynamic arrays and the memory and string pools; the rest is asm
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
