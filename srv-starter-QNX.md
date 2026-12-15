# srv-starter-QNX

Harman's process launch manager (`usr/bin/srv-starter-QNX`, `/dev/starter/*` resource manager), 93 functions behind
the asm-first link (ld 2.16.1, `hashorder split`).

- Link: `crt1 crti crtbegin <units> libsocket.so.2 libecpp-ne.so.4 libgcc.a libc.so.2 slog crtend crtn`, the crt
  objects with `SHARED=1` and without `.note` (no `PT_NOTE`), libgcc's `sdivsi3_i4`, `udivsi3_i4` and `set_fpscr`
  from `lib1funcs-3.4.s`, `slog-1.17-nopic` (`0x08048f40`-`0x08049380`). `mkifs_strip.py --fill-bss`.
- libsocket's stub drops `_DYNAMIC` (`soshdr.py --drop`): `.dynstr` has it after `libecpp-ne.so.4`, as
  srv-starter-ClientQNX, whose single function shows the compiler: GCC 3.4.4 C `-O2 -fno-omit-frame-pointer
  -falign-*=1 -fno-regmove -frename-registers -fno-gcse -fno-rerun-cse-after-loop` (`src/srv-starter-ClientQNX/build.sh`). The state-name tables in `.data` are the client's `hbsrvstr.h` arrays.
- The C units take those flags plus `-fno-cse-follow-jumps -fno-unit-at-a-time` (`layout/srv-starter-QNX.cobjects`);
  they compile the same without `-fno-cse-follow-jumps`. `utils.c` is one
  source in the original (`utils_*` strings from `0x08049720` to `0x08049a40`); its matched runs are separate objects
  for now, and `process.c` reaches spawnProcess's `"???"` as `s_08049888`.

## Parked

- `main` (`0x08041eb0`): 9 halfwords, the registers of the `-e` (`config.err = NULL`) and `-s` (`config.status = 1`)
  cases swapped (r3/r2 against r8/r0). The draft: `char cfgfile[1025]` cleared with `memset(..., 1024)`, `struct
  stat`, `TraceEvent(_NTO_TRACE_INSERTSUSEREVENT, 142, 0, 0)`, `malloc`/`memset` of the 0x148-byte info,
  `do { c = getopt(argc, argv, "c:dhop:vges"); switch (c) {...} } while (c != -1);`, `stat("/dev/starter/start")`,
  the verbose banner, `utils_blockSignal(SIGTERM, 1)`, `(SIGCHLD, 0)`, `signal`, and the four init calls
  (`FUN_08047554(info + 0xc8, cfgfile)`). Case order `c d h o p v g s e`. The SIGTERM handler after it
  (`0x08042158`: `if (config.verbose) utils_debug("%s", "Received SIGTERM"); FUN_08043570("signal_handler");
  FUN_08045050();`) matches and shares main's `"%s"`, so it waits for `main`.
  The case registers are regrename's, not reload's: it walks the blocks in source order and gives each chain the
  least recently used free register, so the firmware's registers fix the order `c d h o p v g e s`. bb-reorder then
  puts before the loop test the case block that comes first in the test block's predecessor list (equal
  probability, equal trace length), which is the last case in the source: `e` in the firmware, `s` with that order
  (48). So the original has `e` before `s` and still connects `e`: its edge to the test was made or redirected
  after `s`'s, or its trace is longer. Ruled out: all 40320 orders with `e` last (none gives all six store
  registers; the five-register ones are 159), `continue` for `e`, `s` or all others, `default: break;` in the
  middle or at the end, `e` falling into `default`, `e` first, and the loop as `int c = 0; while (c != -1)` or
  `for (;;) { ... if (c == -1) break; }`.
- `utils_debug`/`utils_error` (`0x080421b0`/`0x08042294`): 23 halfwords each with `-fcse-follow-jumps
  -fno-strict-aliasing` added (62 with the unit's flags), only in `va_start`: the firmware stores `next_o_limit` as
  the `__builtin_saveregs` pointer plus 44 (`add #44,r0` after the FP saves), ours CSEs it to `next_o` plus 12.
  `config.dbg != NULL` takes the fprintf path inline; `vslogf(_SLOGC_3RDPARTY_START, _SLOG_DEBUG1, fmt, ap)`.
- `utils_joinProcess` (`0x08042464`): 43 halfwords. Direct returns with success inline (`if (ret >= 0) { 0 <= %d;
  if (WIFEXITED && !WEXITSTATUS) { SUCCESS; return 0; } FAILURE; return 1; } -1; return -1;`) give the main path; the
  cold blocks come out `FAILURE, 0 <=, SUCCESS, -1` where the firmware (and its string order) has `0 <=, -1 test,
  FAILURE, -1, SUCCESS`. An `exitCode` variable with an if-chain or switch over it does not thread (95-103).
- `utils_spawnProcess` (`0x08042568`): 303 halfwords, all after one point: the firmware stores `argv[0] = pcopy` and
  then builds `argc` as `mov #0,r8` plus `add #1,r8` in the delay slot, unfolded, and every register after follows
  from it. Matching so far: `struct inheritance` declared before `int fd_map[3]` (frame order), the space count as
  `static __inline__ int countArgs(const char *s, int len) { int n = 3; if (s != NULL) while (len-- > 0) n += s[len]
  == ' '; return n; }` (its copy of `args` is the firmware's `mov r11,r3`), `ALLOCA(s) ((s) ? alloca(s) : NULL)`,
  `switch` on `utils_joinProcess` with cases 0, 1 and default. Tried for `argc`: `argc = 0` before the `if`, before
  `strcpy`, `argv[argc++]` through an inline `addArg(argv, &argc, ...)`; `-fcse-follow-jumps`, `-fno-cse-skip-blocks`.
- `io_read_starter`/`io_write_starter` (`0x08043a54`/`0x08043b54`, after `resmgr.c`, whose unit takes
  `-fno-strict-aliasing`: `resmgr_packageChanged` reloads `resmgr_info` after its field store): 95 and 106
  halfwords. `io_read_starter` keeps the firmware's flow (`nbytes` from the attr at 264 before
  `iofunc_read_verify`, `_RESMGR_NOREPLY` after the reply or the blocked `rcvid`, `MsgError(ENOSYS)` otherwise) but
  allocates ctp/status/ocb to r10/r11/r9 against the firmware's r9/r10/r11, which also keeps `ocb` in r5 before r11;
  a separate `pOcb` local did not change it. `io_write_starter` additionally lays the xtype failure and the
  `FUN_08045144` call the other way round.
