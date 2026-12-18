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
  numbers than srv_drivehandler's. Its units build without `-fno-crossjumping`.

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
