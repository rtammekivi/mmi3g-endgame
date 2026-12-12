# ndr

Navigation dead reckoning (`usr/bin/ndr`), the only client of `/dev/flexgps`; it serves `/dev/ndr`. C++ against
libecpp-ne (no exceptions, no RTTI). `make ndr` links firmware asm with the C objects of `layout/ndr.cobjects`.

## Build facts

- Harman's C and C++ are FSF GCC 3.4.4 `-O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps
  -fno-align-functions -fno-strict-aliasing` (the `ndrflags` default in `src/ndr/build.sh`; without strict aliasing
  a store to an address-taken local stays ahead of later struct loads). regrename after reload moves call addresses
  into any register free at that point, including callee-saved ones the function already saves, and sched2 then hoists
  their loads above earlier calls: the rotating `jsr @rN` registers are the sign. Values used twice in one block
  (a call address, the `1400` trace id) that the original reloads at each use were in different blocks at cse time,
  such as a shared tail that bb-reorder duplicated later.
- Link order (from `.dynstr`): `crt1 crti crtbegin`, the `main` object (`0x80430dc`-`0x804358c`), `libsocket.so.2
  libm.so.2`, the rest of Harman's objects, libsupc++'s `pure.o`, `libecpp-ne.so.4`, libgcc, `libc.so.2`, libc.a's
  `slog.o` (`slog-1.17-nopic`, `MsgSendv` and `__stackavail` behind libc), `crtend crtn`.
- libgcc is GCC 3.4's: `lib1funcs-3.4.s` (`movstr_i4`, `sdivsi3_i4`, `udivsi3_i4`, `set_fpscr`), QNX's
  `config/sh/divdi.c` (`__divdi3_i4`, `__udivdi3_i4`) and `libgcc2.c`'s `udivmoddi4` and `clz`, all compiled by FSF
  3.4.4 at `-O2 -fno-delayed-branch -fno-regmove` (the non-PIC twin of `libgcc-3.4-fpic.s`).
- `pure.o` is QNX's GCC 3.3.5 `-O2 -fno-delayed-branch -fPIC` with libsupc++'s `pure.cc` as it is (its `std::fputs`
  becomes `fwrite`, `terminate` is `noreturn`); its `_Stderr` GOT slot and `terminate` PLT entry are the only PIC
  pieces. `__cxa_pure_virtual` is weak.
- `htonl` sits in `.dynsym` without any relocation; `namepos htonl` gives it its `.dynstr` position, and `namepos
  strcmp` moves `strcmp` ahead of its only references (symbol-table order of the original object).
- The object at `0x8081258` (tokenizer, pair list, id encoding) is C, not C++: `a == 0 || b < 1` comes out as
  `movt`/`or`/`tst` without the `extu.b` a C++ `bool` adds.
- `.ctors` (32 entries) and `.dtors` (30) are link sections: every static constructor and destructor is in the
  Harman objects.

## Parked

- `main` (`0x80432c0`): structure matches (the loop exits `break` to one shared tail, `if (gCreateLink == 0) goto
  skip;` keeps the symlink block inline), 144 of 338 halfwords differ, all regrename register choices from the two
  `debugPrint` calls on (`r6`/`r0` in the original, `r10`/`r6` ours). Local copies of the arguments and `if`/`else`
  calls instead of the `?:` did not change them.
- `getTime` (`0x804370c`, qtime `nsec` divided, `ClockTime_r` fallback): 41 of 72 with `-fno-regmove` (27 without):
  the torn-read loop compares `(ns2, ns)` where ours compares `(ns, ns2)`, and sched2 puts `mov r8,r6` after the
  `bt.s` and `mov #0,r7` in the `jsr` slot. `p = qtp` local, nested `if`s instead of `||` (which folds to
  `movt`/`or`), both assignment orders of the syspage pointer and both loop compare orders were tried.
- `encodeId` (`0x8081600`, 6- or 13-bit id with a tag bit): 34 of 44. The original copies `v` into `r0` and `r2`
  before the first branch and builds `(v & 63) << 7` before `(v >> 6) & 63`; `if`/`else if` chains, a single
  return and the operand orders tried all came out longer.
- Tokenizer readers in the `0x8081000` object (`tokReadHex` and `tokReadLong` are C objects of their own):
  `tokReadChar` 22 of 32 with an early `return 0` (the original is 36 halfwords: its char path branches back to the
  shared epilogue), `tokPeekChar` 11 of 17 (the char sits in its own register and is copied to `r0` in a delay
  slot; `t->mValid = c = 0` did not help), `tokSkip` 71 of 76 (a found flag, `pos + 1` spilled to the frame),
  `tokReadFloat` 41 of 50 (the `0.0f` result comes from a pool constant kept in `fr12`).
