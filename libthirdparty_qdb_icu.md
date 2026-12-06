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

- `unicode_compare` (`0x1140..0x1444`): 13 instructions off in C, built with `-fno-cse-follow-jumps` for
  `collation.c` (`convert.c` is its own unit). Matched: the fallback block's `p1[len1] = 0` zero as `register int z
  __asm__ ("r10") = 0` (cse otherwise stores the `cfg->collator == 0` register and spills it), the ICU branch's
  fresh zeros from the flag, and `new UChar[n + 1]`'s `add #1,r4; add r4,r4` as `({ int n = MAX(...) + 1; __asm__
  ("" : "+r" (n)); _Znaj(n * 2); })` (C folds `(n + 1) * 2` to `n * 2 + 2`). Left: the original's `err = 0` before
  the collator call is `movt r1` in the delay slot of the `U_FAILURE(err2)` branch (cse's jump-following
  equivalence, which the flag turns off), and the alloc flags' reloads take `r4`/`r1` where ours take `r1`/`r7`.
  With jump following on, cse stores the ICU branch's four zeros from the spilled `alloc2` slot instead. Ruled out
  besides: a pinned `r5` zero for those stores (merges with the call's `0` argument, also with a hiding asm after
  the stores, which is deleted as dead), an `"+r"` asm on `alloc2` (at entry it moves the prologue store; in the
  branch cse picks `alloc1`), `err = U_FAILURE(err2)` (recomputes the test), a flag variable set in the condition
  (`movt`/`tst`), inverting `if (cfg->collator != 0)`, single return, `len >= 256`, inline helpers, C++ mode, the
  i686-hosted 3.4.4, `-fno-cse-skip-blocks`. The alloc-flag reload registers are -frename-registers' choice (`.rnreg`:
  the chains at the two `tst`s renamed `r2`->`r1` and `r1`->`r7` by tick order), not reload's: a dead
  `__asm__ __volatile__ ("" : "=r" (dummy))` at each of the 71 statement positions never moves them (best
  16 halfwords, before `void *col`); also ruled out: `int alloc[2]`, and the entry zero hidden from cse behind an
  `"=r"`/`"+r"` asm (on a shared `z` or on `alloc1`/`alloc2`), with either cse flag.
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
  per-function flags none of 19 `-fno-*` (cse, if-conversion, scheduling, crossjumping, rename/cprop registers). Insn order of `case 2`'s body
  does not move it either: `case 2: goto level;` with `if (0) { level: ... }` after `case 3`, after the switch, or
  `case 3` nested in `case 2`'s `if (0)` all build the same code as the baseline.
