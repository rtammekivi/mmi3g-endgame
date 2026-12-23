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
- The C++ is srv_drivehandler's: GCC 3.4.4 `-Os -fno-strict-aliasing -fno-rerun-cse-after-loop` (frame
  pointer kept, `-fno-crossjumping` only where a source has it: retry a mismatch without it), `split` sources in
  `layout/dev-mv2trace.cobjects`; `tools/ndrcheck.py --bin dev-mv2trace <source>` is the compare loop. ndrcheck masks pool words that name no address: the `(0|1, 0xffff)` tail calls
  (`_GLOBAL__D`/`_GLOBAL__I`) pass an `int`, not a `d_0000ffff` object, which only the link catches.
- Every symbol the C objects define, exports aside, is a `-u` root: some matched template instances (`CHBList`
  members) are unreferenced in the firmware, and `--gc-sections` would drop them.
- HB's `CHBList` (`hb/CHBList.h`) is a release build: the check helpers return without asserting, with other line
  numbers than srv_drivehandler's. Its units build without `-fno-crossjumping`, as do `hb/CHBSortedList.cc` (for
  `hbLowerBound`) and `channelDtors.cc` (the channel reads share one `jsr @r0` between `memcpy` and `memset`).

## Parked

- `FUN_08045b28` (the backtrace writer, 836 bytes): twin of dev-irc's `CHBBacktrace::report` and srv_drivehandler's
  `0x080553f4`, parked there with what was tried.
