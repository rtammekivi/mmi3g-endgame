# libtools

StarRec support library (`usr/lib/libtools.so`): linked lists, strings and character set conversion, the uio
reader/writer, SML/SCF/TEF stream formats, the ANS decoder and zlib 1.2.2. `make libtools` is byte identical; the code
is asm generated from the firmware file.

- Link: `crti crtbegin <units/objects> libpal_core.so libm.so.2 libasound.so.2 libsocket.so.2 libgcc.a libc.so.2
  crtend crtn`, ld 2.16.1 `-z now -z nocombreloc`, version script exporting the 513 functions as `VERSION`,
  `mkifs_strip.py --size` of the original. Runtime as libpdiparser: `SHARED=1` crt objects and libgcc's
  `__set_fpscr` (`0x3dbe8`, `__fpscr_values` at `0x91bbc`). `e_flags` 9: the units are assembled `--isa=sh4`.
- `.text` `0x11d6c`-`0x3dbe8`, `.rodata` `0x3dcac`-`0x7de80`, `.data` `0x7efa0`-`0x91bbc`, `.bss`
  `0x9207c`-`0x9339c`. Function entries in `layout/libtools.bodies` are the exports, `bsrf`/`braf` targets,
  `R_SH_RELATIVE` and GOTOFF code addresses and frame-pointer prologues; each body runs to the next entry.
- Dynamic relocations: after crtend's and crtbegin's words come the four at `0x81dcc`-`0x81dd8`, then all other
  `.data` in address order. So the objects owning the rest of `.data` had no `.text`: `@tables` ends the unit of
  `.data` below `0x81dcc`, `@code` the unit with all code, `.rodata` and those four words, and the units without code
  lose `.text`.
- `.dynsym`: `strcpy` and `UTF8_Decode` are tails of longer `.dynstr` names, placed by `strafter`. The GOT is one
  hash walk over hidden and imported names (`gotwalk single`). `__divdi3_i4` takes the SDK's 104 bytes
  (`layout/so/sdk2.sizes`).
- Code is GCC 3.4.4 `-Os -fPIC -ffunction-sections -fno-omit-frame-pointer` like libpal_core (`mov #3,r0` scheduled
  ahead of the first `bt.s`, frame pointer and `pr` saved in leaves). zlib 1.2.2 (`adler32` at `0x2e4cc` to
  `zcfree`) has the same prologues.
