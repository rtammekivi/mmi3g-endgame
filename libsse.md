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
- `0x26b80`-`0x270f4` (`mempool.c`, `memarray.c`): the memory pool, static (caller's buffer, bump pointer) or heap
  (`calloc` per block). The bump allocation is a `static __inline__` helper of `mem_alloc`.
- Leaf and small C objects (`numeric.c`, `vec_*.c`, `field_ptr_*.c`, `release_*.c`, `dispatch_call*.c`): a function
  still in asm that C calls or tail-calls is `__asm__("FUN_<address>")`, `extern` (PLT call, GOT-slot sibcall) or
  `static` (`braf` sibcall); a static callee must sit in the same object as its caller (`numeric.c`).
- Data the original keeps in `.rodata` or `.bss` and reaches through `@GOTOFF` is defined `static` in the C object,
  with its span on the `object` line (`table_lookup.c` `.rodata`, `slot_free.c` `.bss`); an `extern` to the asm label
  makes a `@GOT` slot and grows `.got`.
- Float loops run in single precision through `__fpscr_values` (`lds.l @r1+,fpscr` around the loop). Pointer-walk
  sources (`*dst++ = *a++ * *b++`, `while (n > 0)`) reproduce the original; indexed ones (`dst[i]`) do not, except the
  `dst[2 * i]` pairs of `copy_complex.c` and `fill_float.c`.
- `0x30e94` holds `fill_one` and, from `0x30eb4`, a second function that runs on into `0x30ed0`; the object ends at
  `0x30eb4`.

Parked (a few tries each; drafts matched the structure, not the registers or schedule):
- `0x30f44` scratch size: `(n + 2) / 2 * 8 + 16` always compiles to `shar` + `shld 3`; the original is `shll2` then
  `and #-8` after the sign fix-up (`((n + 2) + sign) << 2 & -8`).
- `0x1e6c4` reader allocation (`mem_bytes(m, 0xf8, pp)`, then `ff0 = 0x30e`): the original loads the constant `0x30e`
  into `r1` before the offset `0xf0` in `r0`, GCC loads `r0` first.
- `0x27bf4` and `0x11f8c` buffer clearing (`fill_one` twice, `0.0f` in `fr12`; `clear_vec` between stores): the
  delay slot of the last `fill_one` call and the register of the `clear_vec` address (`r1` in the original, `r0` here
  unless `clear_vec` returns `int`, which then reorders the first call) differ.
- `0x11344` state reset (`fill_one`, byte store at `+0x4c`, `clear_vec`, `init_limits(o + 48)`): the original loads the
  `clear_vec` argument before the byte store; any source order puts the store first.
- `0x18974` loop over `a[i]`, `b[i]` pairs calling `0x30b50`: the original keeps `a` in a stack slot and indexes
  `@(r0,r9)`; `*(void **)(a + j)` with `j += 4` spills `a` but loses the loop rotation.
- `0x198f8` ring loop (`b[d]`, `*c++`, `d` wraps through `n`) calling `0x30cb4`: `ring_call` with an `int k = e` copy
  matches the first function but not the `b` spill; both parked functions need `e` and `a` spilled with `b` in `r13`.
- `0x30bc0` complex add: the original loads `b[2 * i + 1]` before the store of the first sum and `a[2 * i + 1]` after;
  operand order and temporaries do not move the load.
- `0x1e7d8` table release (40 entries from `+0x50`, `*p++`): same shape, registers rotated (`pp` in `r8` in the
  original, `r9` here); the declaration orders tried did not move them.
- `0x28514` rational (`o->f4 + o->f12 / (o->f16 * (t * t) + 1.0f)`, `t = o->f20 * x`): every operand order gives the right
  loads but `fr1`/`fr2` swapped for the first product and the `1.0f` register.
- `0x30c30` complex multiply (`dst[2i] = b0*a0 - b1*a1`, `dst[2i+1] = a0*b1 + a1*b0`, indexed): the original loads `b`
  first into `fr1`, `a` into `fr2`, `b1`/`a1` into `fr3`/`fr4` and reloads `a0`/`b0` for the second sum; all 64
  operand and name orders give the pointers in the other registers.
- `0x2815c` three-point smoothing (`a[i] = (prev + p[0] + p[1]) / 3`, ends `(c + a[k]) * 0.5f`): matches except the
  first load sits in the delay slot of the `n > 2` test and `r7 = k - 1` comes after the constant load.
- `0x1c448` double release (`0x1e7d8(a, p + 44)`, `0x27180(a, p)`, then four `0x27180` calls of the second pointer's
  fields): the original puts `tst r11,r11` in the delay slot of the first pointer's `bt.s`; every nesting tried emits
  a plain `bt`.
- `0x200b8` hex byte (`"0123456789ABCDEF"` at `0x3b1f4`, `p = out; *p++ = d[b >> 4]; *p++ = d[b & 15]; *p = 0`): the
  text matches, but the string's `.rodata` follows `table_lookup`'s while the function sits before it, so no unit order
  places both.
