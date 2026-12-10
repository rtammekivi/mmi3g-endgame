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
- A global in `.data`/`.bss`/`.rodata` that the original reaches through a GOT slot is `extern T x __asm__("d_<address>")` with the address the slot's relocation points at (`index_get.c`); `FUN_<address>` for functions.
- `0x272d0` is `call_27180(a, b)`: it frees `b` only when `a` is a heap pool; callers pass both arguments (`release_obj7.c`, `release_obj8.c`). A call to a global C function is a `bsrf` through its PLT stub, so release families call `fn_27180` as `extern`.
- Release functions (`release_obj*.c`): `p`/`q` double-pointer pairs, `t = *p; if (t == 0) return 0; o = t;` and a trailing `return 0` for the `mov #0,r0` delay slots; nested `struct` members stand for the `add #64,r1` bases; the 32-entry loops are `i < 32` over `sub.f[i]`.
- Reset and export functions (`reset_*.c`, `clear_*.c`, `init_ramp.c`, `export_*.c`): `int ret = 0; if (o == 0) ret = 0x102; else {...} return ret;` (`0x101` when two pointers are tested). Callers declare `fill_one`/`fill_float` as `(float *p, float v, int n)`, the order of the original's argument loads. The export functions store field by field in the order of the asm; a stored constant shared by several fields comes from a local (`int a = 18;`) set at the top of the arm; `0.5f`/`1000.0f` and the like sit in the function's own pool.
- Data the original keeps in `.rodata` or `.bss` and reaches through `@GOTOFF` is defined `static` in the C object,
  with its span on the `object` line (`table_lookup.c` `.rodata`, `slot_free.c` `.bss`); an `extern` to the asm label
  makes a `@GOT` slot and grows `.got`.
- Float loops run in single precision through `__fpscr_values` (`lds.l @r1+,fpscr` around the loop). Pointer-walk
  sources (`*dst++ = *a++ * *b++`, `while (n > 0)`) reproduce the original; indexed ones (`dst[i]`) do not, except the
  `dst[2 * i]` pairs of `copy_complex.c` and `fill_float.c`.
- C objects assemble `--isa=sh4` (double conversions such as `fcnvsd` need it); a C object's range runs to the next
  function entry (its literal pool included), not to the end of its code: a shorter range shifts every later symbol.
- A GOT slot word `w` in an asm pool is the slot at `0x3eb08 + w`; its `R_SH_RELATIVE` target `t` (`readelf -r` of
  `out/build/libsse/libsse.elf`) is the global `d_<t>`. A wrong `d_` address drops a `.got` slot: the symptom is every
  later symbol shifted by 12 bytes (`.rela.got` one entry shorter) with the function itself identical.
- The `init_types*` functions (`init_types.c`, `init_types3.c` ... `init_types20.c`): `(void *a, char *name, int type,
  int d, void *e)` check `a`, `name`, `e` (`0x101`), `StarRec_PAL_strcmp(name, g_name*)` against one or two name pointers
  (`0x118`), `type` (`0x302`), then `set_type(i, t, v, types, vals)` per entry (`char types[off]; int vals[(frame - off) / 4]`)
  and `call_1f750(a, (void *)n, types, vals, e)` (`n` is the entry count); the file name is that count.
- `init_types_multi.c`, `init_types_dispatch.c`: the `init_types*` shape with several name arms (`else if (strcmp(name, g_nameN) == 0)`, `||` of two names per arm, `type != K` gives `0x302`, `d != 4` gives `0x304`, final `else ret = 0x118`); arms that call `0x1d3f8`/`dispatch_call`/`dispatch_call2` with `a + off` or `&tmp` and a `1` or `6` take `(out, 6, d, 1, e)`; the arrays of different arms are separate locals (`char types[8]; int vals[8]; char types2[8]; int vals2[6]; int tmp;`); the `mov #N,r6` after a `bsrf` is that call's delay slot (its `val`).
- `check_match.c`: a function that copies message strings into the caller's buffer owns the string literals: the object line carries `.rodata <first string> <end>` (the strings in order of use, each padded to 4); `StarRec_PAL_strcpy` is the PLT stub at `0x1770`; compares of two `unsigned short` fields come out as `b->f != a->f`.
- `mode_update.c`: a `switch` whose blocks sit in the order `case 2`, `case 3`, `case 4` in the asm needs that order in the source; the `0x1a228` callee takes `(void *dst, int a, int b, int c)`.
- `reset_levels.c`: a loop over `o->fN` pointer fields reads them in the loop (`o->f180[i] = v` per array), not through locals copied before the loop test (locals moved the loads in front of the guard).
- `0x30e94` holds `fill_one` and, from `0x30eb4`, a second function that runs on into `0x30ed0`; the object ends at
  `0x30eb4`.

Parked (a few tries each; drafts matched the structure, not the registers or schedule):
- `0x30f44` scratch size: `(n + 2) / 2 * 8 + 16` always compiles to `shar` + `shld 3`; the original is `shll2` then
  `and #-8` after the sign fix-up (`((n + 2) + sign) << 2 & -8`).
- `0x1e6c4` reader allocation (`mem_bytes(m, 0xf8, pp)`, then `ff0 = 0x30e`): the original loads the constant `0x30e`
  into `r1` before the offset `0xf0` in `r0`, GCC loads `r0` first.
  delay slot of the last `fill_one` call and the register of the `clear_vec` address (`r1` in the original, `r0` here
  unless `clear_vec` returns `int`, which then reorders the first call) differ.
- `0x11344` state reset (`fill_one(o->f24, 0.0f, o->f16)`, byte store at `+0x4c`, `o->f20 = 0`, `clear_vec(o->f36)`, `init_limits(o + 48)`): the original loads `o->f24` into `r4` first and `o->f16` into the delay slot; ours loads `o->f16` first and `o->f24` into the slot with `(p, v, n)` and `(p, n, v)` alike.
  `clear_vec` argument before the byte store; any source order puts the store first.
- `0x18974` loop over `a[i]`, `b[i]` pairs calling `0x30b50`: the original keeps `a` in a stack slot and indexes
  `@(r0,r9)`; `*(void **)(a + j)` with `j += 4` spills `a` but loses the loop rotation.
- `0x198f8` and `0x10940` ring loops (`fill_float(c, 0.0f, e)`, then `n` times `0x30cb4(c, a[d], *b++, e)` with `d = (d == 0 ? n : d) - 1`): the original spills `a` and `e` (copied from the stack argument into a slot) and keeps `b` in `r10`, `n` in `r11`; ours spills `a` and `b` and keeps `e` in `r11`. `int k = e`, `int m = n`, pointer copies of `a` and ternary forms of the wrap did not move it.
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
- `0x1e8c8` header reader with checksums (`check_params(c, 1, 0)`, magic `0x0a0d0a00` test, `read32`/`skip4`/`read32n`, byte checksum over the 36-byte info and the name, `memcpy(c + 4, a, 36)`): every arm assigns `ret` and the original keeps it in `r10`, `s = c + 48` in `r13`, `sum` in `r11`, `count` in `r9`; all 5040 declaration orders of the locals leave `ret`/`s` in other registers.
- `0x1ec34` magic and version check (`read32`, `l & 0xffffff00 == 0x0a0d0a00 && l == m`, second `read32`, `ver != l[1]` gives `0x308`, errors `0x309`/`0x30c`): the original lays the second `read32` error block inline and the first one out of line; the nested `if` forms emit both out of line.
- `0x1edb4` array reader (`1ecc0`, `1ed44`, callback `cb(&c->s, p, n)`, `1ead4`): matches except that the original copies the second call's result `r0` to `r2` before testing it (`mov r0,r2; tst r2,r2; bf.s; mov r2,r0`) and tests the first directly; `t`/`ret` splits and early returns all give the direct test twice.
- `0x215d8` has no `r4`: it takes its argument in `r0` (bit tests of `r0` against constants, returns 0 to 2); not a C function.
- `0x25c24` rms of shorts (`e += p[i] * p[i]`, `e / n` through `__sdivsi3_i4`, bitwise integer sqrt, clamp to `0x7fff`): the original keeps `e` in `r8` (the divide result lands in `fpul`); ours leaves it in `r6`; an inlined `isqrt`, a separate quotient local and a count-down loop did not move it.
- `0x21580` (second function of the `0x2153c` file) (`index_find`: scan `g_table` for `key`, store the index byte, `i = g_count` to stop): the original keeps the count pointer in `r6` and the bound in `r3`; `n = g_count`, `cp = &g_count` variants leave the table pointer in `r6` instead of `r8`.
- `0x270f4` second-buffer allocation (`mem_alloc` when `f0c == 0`, else `f1c >= n` test, `f14` max and `f18` sum): matches except that the original loads `m->f0c` after the `*out = 0` store, ours before it.
- `0xf568` call of `0x10710` with nine arguments (fields `0x214`, `0x120`, `0x14c` ...): the original loads `0x214` first and walks `r0` upward (`add #44`, `add #112`); ours loads in the argument order of the call.
- `0x137bc` float clamp to `short` (two loops, the second over `a` itself): matches except that `q = s++` lands in `r1` and the value in `r2` (swapped in the original); declaration orders do not move them.
- `0x1b028` release function with a 12-byte entry loop: the original spills both `p` and `q` and keeps `a` in `r10`; the same source as `release_obj5.c` keeps `p` in a register here.
- `0x13da4` release function (`free_all` calls with `r5`/`r6` from the object, `0x252` array, `0x188` block): matches except for the branch layout around the second pointer test (`tst r13,r13` in the delay slot of the first `bt.s`, `bt` straight to the final `mov #0,r0`).
- `0x20010` integer to string (uses the digit string of `table_lookup`'s `.rodata` through `@GOTOFF`): needs the string in the same object, which `0x20b7c` and this function (`0x20010`) cannot share; same constraint as `0x200b8`.
- `0x30b50` complex subtract `o[i] = a[i] - b[i]` over `n` pairs: loads in the original run `b0`, `a0`, `b1` before the first store; ours stores earlier or swaps `r2`/`r3` for the two pointers; temporaries and operand order tried.
- `0x30dc0` complex multiply-accumulate with conjugate (`o += a * conj(b)`): the original keeps `a`, `b`, `o` in `r8`, `r9`, `r4`-`r7` with two row pointers per iteration; ours keeps a single index and a different register assignment.
- `0x10668` min-follow smoother (`t = x[i] > y[i] ? y[i] : x[i]`, `s[i] += (t - s[i]) * b` for `mode <= 9`, else
  `d = t - s[i]; s[i] = d > 0.0f ? s[i] * a : s[i] + d * b`, indexed, one loop per arm): matches except that `x[i]` loads into
  `fr2` and the minimum lands in `fr3` (`fr3` and `fr2` in the original); seven spellings of the minimum did not swap them.
- `0x1363c` ring multiply-accumulate (`a[k] = a[0]`, `start = pos - cnt` wrapped by `m`, `do { if (start == m) start = 0;
  n = min(k, m - start); vec_mac2(dst + start, a + 1, b + done, n); ... } while (done < cnt)` with a second `vec_mac2` for the
  rest): the structure matches including the `a + 4` slot; the original keeps `m` in `r13` and spills `k`, ours the reverse.
- `0x2f404` table init (15 entries of `{0.0f, -1.0f, 0}` from `+0xac`, `short` count at `+0x160`, then constants): the original
  compares `cmp/ge r7,r6` against its zero `ret` register; ours turns the test into `cmp/pl` and keeps `ret` in `r8`.
- `0x2e6e8` window init (`init_window`: `f56` doubled while `v + w <= f0`, 16 float stores, three `clear_vec`): the store order
  matches in address order; the original loads `0.0f`/`1.0f` into `fr2`/`fr3` and `10000.0f` into `fr1` (ours `fr1`/`fr3`,
  `fr2`), and keeps the loop's `w` in `r3` with `f0` in `r7`; ours merges `w` into `v`.
- `0x109c0` envelope follower (`x = |a[0]|`, `y = a[1]`, `x = y > 0 ? x + y : x - y`, `d = x - *b`, `d > 0` adds `d * up`, `d < 1e-15f` adds `d * down`, pairs of `a`, one `b` per step): the original loads `*b` into `fr3` in the delay slot of the `y` test and merges the two arms' subtractions; ours loads `*b` per arm and puts the constants in other registers; five spellings tried.
- `0x264f4` sine-table pair generator (`s` doubled while `t > b` from 256, `idx = i * s * a`, `(1 - ((idx & 256) >> 7))` signs, `g_sin` at `0x3d12c`): the original hoists `r8 = s * a` into `macl` then `mul.l r6,r7` per iteration; ours keeps `i` and a running sum, `idx` and `idx + 128` do not share one product.
- `0x24698` log approximation (`x == 1.0f` gives 0, `x > 0.001f`, exponent field `((hi & 0x7f80) >> 7) - 126` times `301.03f`, mantissa with `0x3f00` exponent through `m * (1228.8f - 422.2f * m)`), `0x2482c` exponent (`x * c`, truncate to `short`, `n-1` for negatives, `(n + 127) << 7` into the high half) and `0x2474c` (the same log over an array with a `0.0f` store for `x <= 0`): the original moves each float through `fpul` and a core register (`flds`, `sts`, `lds`, `fsts`); a union with a `unsigned short h[2]` member keeps that for the first move, but the second mantissa copy, the exponent add (`shld` before the final `or`) and the constant loads schedule differently; unions with `unsigned`, int-only and mixed variants tried.
- `0x1bb20` parameter size query (`g_entries[idx]` of 44 bytes at `0x3b2a0`, type at `+32`, `+36` through `0x20b7c`, `*cnt = w * size`, errors `0x102`/`0x101`/`0x119a`/`0x10e`, type `0x6200`/`0x6000`/`0x6201` picking the halfword at `o + 28`/`26`/`30`): matches except that the original fills the delay slot of the `0x6201` `bt.s` with `add #30,r8` and ours emits a separate `add #30` block after `bra`; case orders (all six), a single store after the switch and an `if` chain did not move it.
- `0x7a10`, `0x5770`: mid-function entries (they branch to `0x7cc4`, `0x7aba` and `0x586a`, inside the large sse* API functions); they need the whole function around them.
- `0x266a8` table DFT bin (`scale = 1.0f / n`, `s` from `512 > size`, `step = 1 << s`, per bin `o = out + k`, inner `idx >= 256 ? -g_cos[idx - 256] : g_cos[idx]` at `0x3d530`, `idx += w` wrapped above 512, `*o *= scale`): the original spills `in` and the table address to stack slots (`@r14`, `@(4,r14)`) with `w` in `r8`, `step` in `r9`, `end` in `r13`; ours keeps them in registers with a smaller frame; pointer-walk and indexed inner loops tried.
- `0x32000` size sum (`mask_b(x)` per entry, `mask_range` pair arm taking `(signed char)` of the next entry, `sum += mult * m`, `n`/`i` loop, `err` 8): matches in structure; the original keeps `m` in `r13` and spills `err`, `sum`, `mult` and `out`; ours keeps `err` in `r13` and spills `m`; declaration orders and an extra `m` use did not move it.
- `0x281e4` blend ramp (`x = (e - s) * step + 0.0f`, `(e - s - 1) * step + 0.5f` for `shift == 0`, `y = min(x, 1.0f)`, `c = y * g1 + (1 - y) * g2`, negated when `a < b`, pulled to `hi` by `k` when `lo > b && hi > c`): the loop matches; the original loads the `0.0f` constant before `lds r2,fpul` and the stack argument `c` after the fpscr load; ours loads the constant after the `float`; four spellings of the first sum tried.
- `0x2b14c` rate export (`out->s6 = in->s20`, `s12 = in->s22`, `s14`/`s8`/`s10` from `+0xde`/`+0xe2`/`+0xe0` through `@(r0,r4)` with `r0` stepped `add #4`, `add #-2`, `add #-20`, `s18 = 2 * e2 - 2` from the `r3` already holding `e2`, `i0 = (int)(f * 1000.0f)`, `s4 = (int)(f + 0.5f)`, two constant sets of halfwords for `mode == 2`): the stored values and branch layout are right; the original keeps `e2` in `r3` (loaded once, stored, then `extu.w`) and indexes `0xde`/`0xe2`/`0xe0` from one `r0`; ours reloads `e2` through a separate address register and steps `r0` by 2; a temporary `unsigned short t` extends before the store.
- `0x147e8` complex mean over row pointers (copy_complex(dst + 2k, src[0] + 2k, n), 1.0f / cnt, cnt - 1 times complex_add(d, d, *src++ + 2k, n), complex_scale(d, d, n, inv)): structure and loop match; the original spills only n into a fresh slot and keeps cnt in r9 with the counter in r8; ours spills dst and swaps r8/r9.
- `0x100d0` peak follower (pointer-walk over rows of complex pairs, |x| + |y| maximum index, `d = best - v` stepped by `g` when |d| > 1e-15f, ring index `p` wrapping to `start`): the outer loop and the maximum search match with `for (c = 0; c < n; c++)` and `ax = x > 0 ? x : -x`; the original puts `mov #0,r7` (best) as a plain instruction after the wrap and keeps the row pointer in `r0`; ours puts it in the `bf.s` slot as `r0` with the pointer in `r7`; declaration orders and an explicit pointer walk did not move it.
- `0x10858` ring complex multiply-accumulate (zero `c` pairs, per `m` rows `c[2j] += x0*u0 - x1*u1`, `c[2j+1] += x1*u0 + x0*u1` with `x = a[idx] + 2 * d[j]`, `idx = (idx == 0 ? m : idx) - 1`): loops and arithmetic match; the original copies `b` to `r2` at entry (the stack argument `idx` overwrites `r5`), keeps `n` in `r9` and spills `a`, `c`, `d` and the row pointer; ours spills `b` and keeps `n` in `r8`.
- `0x2f8b8` peak test (`x = v[a] - v[b]`, `y = v[a] - v[c]`, both above `(float)d`, `k = c - b` within `2 < k <= h`, `a - b` and `c - a` at most `(h + 1) >> 1`, curvature `2 * v[a] - (v[a + 1] + v[a - 1]) >= 600.0f`, `(x + y) * 0.5f * s->f108[k] > e`): every comparison and constant matches; the original loads the `short` stack argument `e` at its use (`mov.w @(r0,r14),r1` before `float`), keeps `a`/`c` in `r9`/`r8`, `h` in `r10` and `(h + 1) >> 1` in `r5` ahead of the first compare; ours loads `e` into `r10` at entry and numbers the other locals differently.
- `0x1a850` parameter query (`g_entries[idx]` of 44 bytes at `0x3b2a0`, errors `0x102`/`0x101`/`0x119a`/`0x10e` with an unsigned `cmp/hi`, `switch` on type `0x6804` (three halfwords: two `(f * 1000 + (r >> 1)) / r` through `__sdivsi3_i4`, one clamp to `short`) before `0x6800` (`*out = o->f36 != 0`), `0x701` when the byte at `+116` is 0, else `0x10b`): the branch layout and constants match with the cases in that order; the original keeps `o`/`cnt` in `r8`/`r9` and the count in `r11` with the limit in `r10` (ours `r9`/`r8`, `r10`/`r11`), clamps with `r1` holding `-32768` and the compare reversed, and steps `out` once with the third halfword through `r7 = out + 2`; declaration orders and `q = out + 1` spills the frame.
- `0x1ead4` (through `0x1ec1c`, with the entry `0x1eafe` inside it) is one checksum function over the 36-byte info (word loop with four byte adds per word, then a byte tail; a second arm multiplies the count by `0x32`-sized entries); read only. `0x4168`, `0x1d3f8`, `0x28c8c` and `0x18888` were read only: long error-code ladders and ring loops of the parked kinds.
- `0x28b74` rate export (`out->f0 = in->fe2`, floats from `+0xd4`/`+0xd0`, halfword runs at `+32`, `+48`, `+76`, three `mode == 2` tests): the original loads `mode` before the first constant store and keeps `ret` in `r7` with `0x1800` in `r3`; ours loads `mode` after them, `ret` in `r3`; a shared `int a = 0x1800` did not move it.
- `0x483c` sseDeRegisterCallback (`id` as `int`, `0x4258(h, (unsigned short)id)`, `cnt--`, 20-slot loop with `i = 20` after the release, free the array at `cnt == 0`): matches until the loop; the original has `mov #0,r9` (`i`) before the `0x4258` call with `r11 = i << 2` copied in the loop and `p + 0x2bc` in `r8`; ours puts `i` in `r11` and the offset in `r8`; `int i = 0` at the top did not move it.
- `0x19964` ring apply (`0x30dc0(*a++, c, b[d], e)` `n` times, `if (d == 0) d = n; d--`): matches except that the original copies the stack argument `e` into a second frame slot (`@(4,r14)`, 8-byte frame); ours reads it from the caller slot (4-byte frame); same as the `0x198f8` ring loops.
- `0x2d444` rate export (`out->h0 = in->h22`, `h6 = in->h20`, four `!= 1` flags, `f32` the float table at `0x3d048` through `@GOTOFF`): the table is inside the shared `.rodata` blob at `0x3d020`, which no object span can own.
- `0x3096c` parameter query for type `0x4000` (`g_entries[idx]` at `0x3b2a0`, `size * table_lookup(e->f36)` stored to `*cnt`, errors `0x102`/`0x101`/`0x119a`/`0x10e`, `*out = o->f8`, else `0x10b`): body and registers match; the original pushes `r13` after the `sts macl,r2`, ours before it; operand order of the product and the order of the `type`/`size` loads did not move it.
- `0x3dfc` field pointer dispatcher (`x & 0xfc00` switch over 19 case values calling the `field_ptr_*` objects, `(x & 0x3c0) >> 6` index below a `ushort` count, `0x10c`/`0x102`/`0x200`/`0x201` errors, `*out = 0` first): every call, offset and constant matches and the code is the same size; the original keeps `out` in `r8` (saved) and `ret` in `r7`, ours keeps `out` in `r7` and `ret` in `r3`, with the prologue and the first compare scheduled differently; `ret = *out = 0`, `*out = ret` and the unsigned `x & 63` test did not move it.
