# libthirdparty_qdb_icu

`make libthirdparty_qdb_icu` is byte identical with the two collation functions parked as asm bodies from
`layout/libthirdparty_qdb_icu.park`; their near-miss C is in `collation.c`. Both conversion functions (`convert_setup`,
`convert_to_utf8`) in `convert.c` match byte for byte from C.

## Build facts

- Compiler: FSF GCC 3.4.4 (`$GCC_3_4_4/gcc/xgcc`), `-O2 -fPIC -fno-omit-frame-pointer -fno-builtin-strlen
  -fno-unit-at-a-time -falign-functions=1 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-regmove
  -frename-registers -fno-gcse -fno-rerun-cse-after-loop -fno-strict-aliasing`, keeping `-fdefer-pop` on.
- Compiled in C99 mode (`-x c -std=gnu99`) so compound boolean conditions lower to 32-bit `SImode` truthvalues
  (matching QNX SH's `BOOL_TYPE_SIZE = 32`) without `extu.b` (`QImode`) artifacts from FSF GCC 3.4.4's 1-byte C++
  `bool`.
- Linker: `$BINUTILS_2_16_1/ld/ld-new -EL -m shlelf_nto -shared -soname libthirdparty_qdb_icu_3_5.so -z now
  -z nocombreloc` against `libthirdparty_icu_3_5.so`, `libecpp-ne.so.4`, `libc.so.2`, and `$QNX_SLOG/slog-mux.s`
  (assembled `--isa=sh3e`).
- `qnx_info.py --no-trim --load-paddr --paddr 0x091d1000 --size 0x46c2 --usage-raw libthirdparty_qdb_icu.use
  --poke leftovers.txt`: `leftovers.txt` restores the `PT_NOTE` `p_offset` (`0x3578`) and `p_filesz` (`0x78`) that
  QNX's `usemsg` left pointing at the stripped section header table.

## Parked functions

- `unicode_compare` (`0x1140..0x1444`, exact size `0x304` in C): in the `cfg->collator == 0` fallback branch, GCC
  3.4.4's CSE records `cfg->collator == 0` across the two `len > 255` skip-blocks and substitutes `(subreg:QI reg)`
  for `0` in `p1[len1] = 0`, spilling `r1` to `@(36,r14)` and growing the frame from `-36` to `-40` (and likewise
  reuses `alloc2 == 0` at `@(32,r14)` for the `ulen1 = ulen2 = err1 = err2 = 0` stores in the ICU branch). In C mode,
  `(MAX(len, ulen) + 1) * 2` also folds to `add r4,r4; add #2,r4` instead of C++ `new UChar[...]`'s `add #1,r4;
  add r4,r4`. Ruled out: inverting `if (cfg->collator != 0)`, `-fno-cse-follow-jumps` (breaks `convert_to_utf8` and
  drops `r5` reuse at `cmp/gt r10,r5`), `-fno-cse-skip-blocks` (reloads `255` twice), single return, `len >= 256`,
  `p1[len1] = 0` before second `memcpy`, `alloc = 1` before `_Znaj`, inline `has_col`/`new_u`/`MAX`, the i686-hosted 3.4.4,
  C++ mode (`-x c++ -fno-exceptions -fno-rtti`, which still spills `r1` to `@(36,r14)` and adds `extu.b`; with
  `$GCC_3_4_4_SJLJ`'s 4-byte `bool` the spill stays). The substitution is CSE's fall-through equivalence, which it
  records without jump following: `-fno-cse-follow-jumps` for `collation.c` alone (`convert.c` is its own unit, or
  spliced with `ccsplice.py`) only gives fresh zeros in the ICU branch. With the test inverted (`!= 0`, ICU block
  first) plus `-fno-cse-follow-jumps` the frame is `-36` and the fallback block allocates as the original, except
  that its zero is a fresh `r3` after the second `memcpy` instead of `mov #0,r10` reusing 255's register; adding
  `-fno-cse-skip-blocks` reloads 255.
- `unicode_setup` (`0x1444..0x19c4`, `0x580` bytes): prologue, `data`/`nbytes` checks, VLA `buf[nbytes]`, `getsubopt`
  jump table, `Locale` ctor/dtor, `init_icu` mutex inline asm, `Collator::createInstance`, and all error `slogf` cold
  blocks match with `static inline int U_FAILURE(UErrorCode)` and `static inline void del_arr(void *)`. Remaining
  differences: (1) `bb-reorder`'s Fibonacci heap breaks the equal-key tie among the four `getsubopt` switch targets in
  favor of `case 3` (`datpath`) before `case 2` (`level`), whereas the original places `case 2` at `0x1574` while
  keeping its `r1`/`r8`/`r2`/`r3` allocation; moving `case 2` last in the source switch fixes `.rodata` string order
  but changes `case 2`'s registers to `r8`/`r9`; (2) `if (arg != 0)` loads `arg` into `r3` then copies `mov r3,r9`
  instead of loading directly into `r9`; (3) `switch (cfg->level)` if-converts `case 1` inline instead of jumping
  out-of-line to `0x18b2` and reuses `r4` from `cfg->collator != 0` across `case 2`. Ruled out: switch case
  permutations, `default: break`, per-case vs single `setStrength` calls, `if`/`else if` for `level`, nested
  `if (cfg) if (cfg->collator)`, inline `set_level`/`set_str`/`del_col`, moving `cfg` to top of function,
  `-fno-guess-branch-probability`, `-fno-reorder-blocks`, C++ mode (adds `extu.b` at `0x1470`), and as
  per-function flags none of 19 `-fno-*` (cse, if-conversion, scheduling, crossjumping, rename/cprop registers).
