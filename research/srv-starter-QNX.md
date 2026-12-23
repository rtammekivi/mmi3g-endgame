# srv-starter-QNX

Harman's process launch manager (`usr/bin/srv-starter-QNX`, `/dev/starter/*` resource manager), 93 functions behind
the asm-first link (ld 2.16.1, `hashorder split`).

- Link: `crt1 crti crtbegin <units> libsocket.so.2 libecpp-ne.so.4 libgcc.a libc.so.2 slog crtend crtn`, the crt
  objects with `SHARED=1` and without `.note` (no `PT_NOTE`), libgcc's `sdivsi3_i4`, `udivsi3_i4` and `set_fpscr`
  from `lib1funcs-3.4.s`, `slog-1.17-nopic` (`0x08048f40`-`0x08049380`). `mkifs_strip.py --fill-bss`.
- libsocket's stub drops `_DYNAMIC` (`soshdr.py --drop`): `.dynstr` has it after `libecpp-ne.so.4`, as
  srv-starter-ClientQNX, whose single function shows the compiler: GCC 3.4.4 C `-O2 -fno-omit-frame-pointer
  -falign-*=1 -fno-regmove -frename-registers -fno-gcse -fno-rerun-cse-after-loop` (`src/srv-starter-ClientQNX/build.sh`). The state-name tables in `.data` are the client's `hbsrvstr.h` arrays.
- The C units take those flags plus `-fweb -fno-unit-at-a-time -fno-strict-aliasing -funswitch-loops
  -ffunction-sections` (`layout/srv-starter-QNX.cobjects`); the last shows in the zero padding after the 14-byte
  `childHandler`. `sconfig.c` also takes `-finline-limit=2000`: all its readers are inlined into `sconfig_init`.
- `resmgr.c` (`0x080435f0`) and `resmgr_io.c` (`0x08044420`) are one original file around `io_devctl_starter`; join
  them when it matches. The tables, `.data` and `.bss` still come from asm.

## Parked

- `io_devctl_starter` (`0x08043c74`, 1964 bytes), the only Harman function left in asm. The closest draft is 8 bytes
  long with about 110 halfwords off: the prologue, argument checks and the switch's compare tree match, the case bodies
  differ in scratch registers and in which cases share their `status = ...` tail.
  - Best case order: PACKAGE_COUNT, INTERFACE_COUNT, GET_CONFIGID, WAIT_INTERFACES, GET_PACKAGE_INFO, COMMAND, VERSION,
    GET_PACKAGE_INFO_BLK, WAIT_ALL_PKG_STATE, GET_PKG_INTERFACE_INFO, `default`. GET_PKG_INTERFACE_INFO behind the others
    is what counts (166 to 120).
  - Best local order: `pOcb info res cfg changed dcp interface processes itab packages status ret ptab`; `status`
    is spilled. `changed`, `interface` or the three tables declared inside their case are worse.
  - The "Package not avail" debug block of GET_PACKAGE_INFO_BLK stands inline in the firmware and out of line in ours:
    forcing that one branch to 50% or less in a diagnosis compiler gives the exact size. The spelling is not found.
  - No effect or worse: swapped `if`/`else` arms, `EOK` against `status` for `ret_val`, store order of the wait state,
    `i++` in the `startmgr_updatePackage` argument, an early return for the NULL checks.
