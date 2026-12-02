# libsse

`make libsse` is byte identical: the functions in `src/libsse` are C objects placed by the `object` lines of
`layout/libsse.link`; everything else is asm generated from the firmware file.

- Link: `crti crtbegin <units/objects> libpal_core.so libtools.so libm.so.2 libasound.so.2 libsocket.so.2 libgcc.a
  libc.so.2 crtend crtn`, ld 2.16.1 `-z now -z nocombreloc`, version script exporting `sse*` as `VERSION` (helper
  names must not start with `sse`), `mkifs_strip.py --paddr 0x08fcf000 --size` of the original. Runtime as
  libpdiparser: `SHARED=1` crt objects, libgcc's `__set_fpscr` (`0x3314c`, `__fpscr_values` at `0x3eafc`, which the C
  objects' float mode switches reach through `provide __fpscr_values`). The units are assembled `--isa=sh4`
  (`e_flags` 9).
- GOT: hidden slots and imports share one hash walk (`gotwalk single`); imports from libpal_core and libtools hash
  as `name@@VERSION`.
- Bodies are entries from exports, `bsrf` targets and `.data` pointers into `.text`, each running to the next
  entry; some entries are mid-function (`0x1a48` is part of `0x1a14`'s switch).
- Compiler: GCC 3.4.4 `-Os -fPIC -ffunction-sections -fno-gcse -fno-unit-at-a-time -fno-omit-frame-pointer
  -falign-*=1`, as libpdiparser. Functions called only by `bsrf` from asm still compile as globals (the asm keeps
  its raw offsets); a `braf` sibcall means a static callee, a sibcall through a GOT slot a global one.
- `0x1f9f4`-`0x1fecc` (`mstream.c`): the memory stream reader under the BSD config parser (`0x1e6xx`-`0x1f4xx`).
  Shapes: a `ret` variable assigned in each arm where the original stores the error before returning; swap loops
  as `for (i = 0; i < cnt; i++)` over a pointer recomputed from `i`; header reading and magic check are
  `static __inline__` helpers of `mstream_open`.
- `0x26b80`-`0x2702c` (`mempool.c`, `memarray.c`): the memory pool, static (caller's buffer, bump pointer) or heap
  (`calloc` per block). The bump allocation is a `static __inline__` helper of `mem_alloc`.

## Parked

- `sseGetErrorMessage` (`0x1834`): the original keeps `buf == 0`'s `return 0x101` in its own block with a `bra`
  and stores `*buf = 0` from an `r0` set in the `bf.s` delay slot; the `h == 0` test is if-converted and
  `0x105` is `0x101 + 4`. Early returns, a `ret` variable, nested `else`s and a `static __inline__` handle check all
  if-convert the first test too or move the zero to `r1`; `-fno-if-conversion` fixes the first block but breaks
  the second.
- `mem_create` (`0x26dac`): the original keeps `size2` (5th arg) in its stack slot and `buf2` in `r7`, `pad` in `r8`
  for both alignments and computes `cur` as `buf + 48 + pad`; ours folds `cur` to `m + 48` and moves `buf`, `m` and
  `size2` to other registers. Tried `char *` and `unsigned` buffers, `pad = 0; if (x & 7) pad = 8 - (x & 7)`, a
  separate `avail` for `size2 - pad`.
- `mem_array2` (`0x2702c`): the original copies the 5th argument (`count`) from its stack slot into a frame slot at
  entry (frame 24 bytes, ours 20); the rest matches. `unsigned`/`short`/`register` count, K&R definition, a
  `static __inline__` row helper and `res[i] + j` did not make the copy.
