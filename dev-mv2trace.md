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
- Every symbol the C objects define, exports aside, is a `-u` root: some matched template instances (`CHBList`
  members) are unreferenced in the firmware, and `--gc-sections` would drop them.
- HB's `CHBList` (`hb/CHBList.h`) is a release build: the check helpers return without asserting, with other line
  numbers than srv_drivehandler's. Its units build without `-fno-crossjumping`, as do `hb/CHBSortedList.cc` (for
  `hbLowerBound`) and `channelDtors.cc` (the channel reads share one `jsr @r0` between `memcpy` and `memset`).

## Parked

- `CHBList::insert` for `char` (`FUN_08048558`) and for the 8/16/64-byte element classes (`FUN_08044a20`,
  `FUN_08044d9c`, `FUN_0804885c`): the class ones put the `new[]` cookie store ahead of the count copy (ours after
  it), the `char` one rotates the shifting loop differently. The template matches the `int`/`unsigned` instances.
- `FUN_08047b00` (`CHBList<char>` copy constructor): a base with an inline empty destructor gives the `jsr`/`rts`
  ending and `o.m_capacity` read twice gives the capacity reload, but the firmware still loads `m_count` after the
  `m_data`/`m_default` stores where ours schedules it ahead of them. Tried `m_count > 0`, `count()`, `int n`, a
  `volatile` read, an explicit `return;`.
- `FUN_08047ebc` (the server constructor): ours keeps the zero constant in callee-saved `r12`, which pushes the
  64-bit `x->f9() * 1000000000` product into a stack frame; the firmware uses `mov #0` locally and `r12`/`r13` for
  the product. `m211c` needs `x->f8() ^ 1` (int) for `xor` without `extu.b`. Tried `!x->f8()`, a ternary,
  `== false`, an inline nanosecond helper, member structs with inline constructors.
- `FUN_08042d5c` (read reply listing the attached devices): the firmware keeps the loop test at the top (`bra` back
  with the count load in its slot) and still holds `&count` in `r11` from before the loop; ours either keeps the test
  at the top and reloads `&count` every pass (`for (;;) { if (i >= count) break; ... }`, `while (1)`, a `goto` loop),
  or rotates the loop and hoists it (`for`/`while`). Tried `int`/`unsigned` index and count, a `volatile` count,
  a local count copy, the index declared in the block, and the file flags.
- `FUN_08043698` (getopt loop counting `-v` into the verbose byte): the firmware enters the `optind < argc` loop
  with a `bra` to its test at the bottom and keeps `&verbose`/`&optind` hoisted in `r9`/`r11`; ours copies the
  test ahead of the loop (`while`, `for`, C or C++), and a `goto test` loop drops the hoisting. Tried `c` declared
  outside, a `switch`, `continue`s, a `volatile optind`, the inner loop as `while (c != -1)`.
- `FUN_080466d4` (`CHBSemaphore` init: clamp, mutex/cond attrs, mutex and cond init): the firmware keeps an `ok`
  flag (`mov #1,r9` in `pthread_mutex_init`'s delay slot, `tst r9` after a successful `pthread_cond_init`) and
  recomputes `&condattr` as `r14+32` for `pthread_cond_init`. Ours folds the flag away (cse knows it is 1) and keeps
  `&condattr` in a callee-saved register. The `pshared` argument needs an inline `if (s) return 1; return 0;`
  helper per call (the `tst; subc; add #1` idiom, not cse'd). Tried a plain `bool ok` cleared on each failure,
  `int ok = 0` shared with the zero stores, `else if (ok)` after the cond init, and the helper.
- `FUN_080465cc` (`hbLogV`: `"pid %d: "` prefix, `vsnprintf`, `slogf`, `fprintf` to stderr on failure): 8 of 132
  halfwords. The source (`int n = sprintf(buf, "pid %d: ", getpid()); if (n >= 0) n = vsnprintf(...)`, the two
  `fprintf(&_Stderr, ..., getpid(), strerror(errno))` tails crossjumped, so no `-fno-crossjumping`) matches except
  the `slogf` code `module << 20 | 10000`: the firmware loads the count into `r0` (`mov #20,r0; shld r0,r10`) ahead
  of the `slogf` address, ours into `r1` after it. Tried `+`, operand order, `unsigned`, the code in a local (in the
  branch or at the top), `module <<= 20`, a non-variadic `slogf`, `-fno-schedule-insns`/`-fno-regmove`.
- `FUN_0804a04c` (`M08049f30::post`: types 17/38 go to the bounded low queue, the rest to the high one, a full low
  queue overwrites its oldest entry and counts a loss): a `switch` with `default` first gives the firmware's tests,
  and the two `if (enqueue(this, new W(*w), &q)) post(&m36);` calls crossjump. The firmware keeps the merged call
  after the loss path at the end of the function, with `this+4` for the loss path in `r12`; ours merges it into the
  `default` arm. Tried the enqueue as an inline helper, `goto send` with locals, the queue pointer as a local
  (it then shares the register with the enqueue's queue argument).
