# dev-mv2trace

Harman's MV2 trace resource manager (`usr/bin/dev-mv2trace`), C++ (libecpp-ne), 601 functions behind the asm-first
link (ld 2.16.1, `hashorder split`, `--gc-sections`).

- Link: `crt1 crti crtbegin <units> libsocket.so.2 <libsupc++ __cxa_pure_virtual> libecpp-ne.so.4 <libgcc>
  libc.so.2 slog crtend crtn`, crt objects with `SHARED=1`. `__cxa_pure_virtual` (`0x0804d160`, its string at
  `0x0804ed80`) is PIC: `linkasm.py --pic` names its `_Stderr@GOT` and `fwrite`/`_ZSt9terminatev` PLT words.
- `.ctors`/`.dtors` hold static constructors and destructors, unit sections of their own.
- 43 imports were referenced only by collected code (`gcname`; `wait` shares `pthread_cond_wait`'s string).
- slog's globals are `-u` roots: the units reach it through raw addresses, so `--gc-sections` would drop it.
- `qnx_info.py --load-paddr --fill-bss`, `QNX_usage` only (`--usage-raw`).
- The C++ is srv_drivehandler's: GCC 3.4.4 `-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop`
  (frame pointer kept), `split` sources in `layout/dev-mv2trace.cobjects`; `tools/ndrcheck.py --bin dev-mv2trace
  <source>` is the compare loop. ndrcheck masks pool words that name no address: the `(0|1, 0xffff)` tail calls
  (`_GLOBAL__D`/`_GLOBAL__I`) pass an `int`, not a `d_0000ffff` object, which only the link catches.
- Every symbol the C objects define is a `-u` root: some matched template instances (`CHBList` members) are
  unreferenced in the firmware, and `--gc-sections` would drop them.
- HB's `CHBList` (`hb/CHBList.h`) is a release build: the check helpers return without asserting, with other line
  numbers than srv_drivehandler's. Its units build without `-fno-crossjumping`, as do `hb/CHBSortedList.cc` (for
  `hbLowerBound`) and `channelDtors.cc` (the channel reads share one `jsr @r0` between `memcpy` and `memset`).
- The `_GLOBAL__I`/`_GLOBAL__D` pairs at `0x08046df8` and `0x080475dc` tail-call an out-of-line
  `__static_initialization_and_destruction_0` that starts at `0x08046d9c`/`0x08047580`, 4 bytes ahead of the
  layout's `FUN_08046da0`/`FUN_08047584` label; matching them needs that function start fixed in the layout first.

## Parked

- `CHBList::insert` for `char` (`FUN_08048558`) and for the 8/16/64-byte element classes (`FUN_08044a20`,
  `FUN_08044d9c`, `FUN_0804885c`): the class ones put the `new[]` cookie store ahead of the count copy (ours after
  it), the `char` one rotates the shifting loop differently. The template matches the `int`/`unsigned` instances.
- `FUN_080442a4`, `FUN_08049fd4` (append to an intrusive queue): the firmware reloads `tail` after storing it and
  before the count store; ours forwards the stored element. Statement orders not tried.
- `FUN_08043d1c` (three-`short` assignment with a self test): the firmware reads the third field through a fresh
  `src + 4`; field-wise copy reuses `src`, a struct copy differs more.
- `FUN_0804637c` (constructor with three stack arguments): the last two `short` stores use `p + 16` and `p + 18`
  separately with the last value in `r0`; ours chains the addresses.
- `FUN_08047b00` (`CHBList<char>` copy constructor): the firmware keeps the `hbListCopy` call as `jsr`/`rts`, not a
  tail call, and loads `m_count` after the `m_data`/`m_default` stores. Tried `m_count > 0`, `count()`, an explicit
  `return;`.
- `FUN_08047ebc` (the server constructor): ours keeps the zero constant in callee-saved `r12`, which pushes the
  64-bit `x->f9() * 1000000000` product into a stack frame; the firmware uses `mov #0` locally and `r12`/`r13` for
  the product. `m211c` needs `x->f8() ^ 1` (int) for `xor` without `extu.b`. Tried `!x->f8()`, a ternary,
  `== false`, an inline nanosecond helper, member structs with inline constructors.
- `FUN_08046574` (`C08046574` constructor: 32-byte default `memcpy`, then the `init(a != 0, true, b)` tail call):
  the firmware builds `a != 0` as `tst; subc r5,r5; add #1`, ours as `mov #-1; negc`. Tried `a ? 1 : 0`, `!!a`,
  `1 - (a == 0)`, a `bool` parameter.
- `FUN_08049b54` (`put32` through `Q::q5`): the firmware computes `v >> 8` in a temporary, then `v >> 16` into `r8`
  and shifts that by 8; ours chains the `>> 8` shifts. Tried `unsigned short` halves, `v >>= 16`, a `hi` local, an
  inline `put16` called twice (that also stops `FUN_08049b10` being emitted).
