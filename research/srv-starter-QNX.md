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
  them when it matches. Until then `resmgr` is a global of `resmgr.c` (`-fno-common` puts it in the file's `.bss`),
  and `resmgr_io.c` takes the function's `"%s"` literal by address.
- `sconfig.c` also takes `-fdata-sections` (its `static const` name tables stand behind all its literals, the client
  has the flag too) and `-fno-zero-initialized-in-bss` (its four `= NULL` table pointers are in `.data`). The
  cobjects entries `.rodata.@=`, `.data.@=` and `.bss.@=` lay the per-variable sections out in object order.
- `starterMount` stands ahead of the `iofunc_funcs_t` it points to: the funcs are declared first and defined after it.

## Parked

- `io_devctl_starter` (`0x08043c74`, 1964 bytes), the only Harman function left in asm. The closest draft has the exact
  size and 97 differing lines: the prologue, argument checks and the switch's compare tree match, the case bodies
  differ in scratch registers and in which cases share their `status = ...` tail. With r0-r13 masked 112 of 982
  lines differ, and no kept draft is below 110: what is left is mostly regrename's tick order, which every chain
  before a block shifts.
  - Best case order: INTERFACE_COUNT, PACKAGE_COUNT, GET_CONFIGID, WAIT_INTERFACES, GET_PACKAGE_INFO, COMMAND, VERSION,
    GET_PACKAGE_INFO_BLK, WAIT_ALL_PKG_STATE, GET_PKG_INTERFACE_INFO, `default`. GET_PKG_INTERFACE_INFO behind the others
    is what counts (166 to 120).
  - Best local order: `pOcb info res cfg changed dcp interface processes itab packages status ret ptab`; `status`
    is spilled. `changed`, `interface` or the three tables declared inside their case are worse.
  - The scratch register of each `status = -1` store shows the renamer's ticks: the firmware has `r2` in INTERFACE_COUNT,
    VERSION and GET_PACKAGE_INFO and `r1` in GET_PACKAGE_INFO_BLK and GET_PKG_INTERFACE_INFO, that draft `r3 r1 r1 r3 r2`.
  - The "Package not avail" debug of GET_PACKAGE_INFO_BLK stands inline in the firmware, so its branch has even odds:
    `if (config.verbose > 5) { utils_debug(...); } else goto wait; wait:` gives that and the exact size.
  - `mov #-1,r2` for `status` right after another use of `r2` was not renamed, so its store was already a shared tail
    before regrename: PACKAGE_COUNT, VERSION, GET_PACKAGE_INFO and one EINVAL of GET_PKG_INTERFACE_INFO reload `status`
    in `r2`, `default` in `r1`. Ours differ in PACKAGE_COUNT (`r3`), VERSION (`r1`) and `default` (`r0`).
  - No effect or worse: swapped `if`/`else` arms, `EOK` against `status` for `ret_val`, `SETIOV` against `_RESMGR_PTR`,
    any order of the stores behind the `memset`s and of the wait state, `i++` in the `startmgr_updatePackage`
    argument, an early return for the NULL checks, another probability for any single branch.
  - The firmware's `_RESMGR_PTR` tails keep the pre-rename registers (`ctp` in `r2`, the length in `r1`) in five of
    its seven copies and `r3` in the other two: their last stores were one crossjumped
    block at regrename, copied back into each case by bbro. Ours shares only the two COUNT cases from
    `mov.l @(20,r14),r2` on and renames the rest.
  - In renaming order (chains of the `.rnreg` dump against the firmware's registers) `VERSION` is the first case body
    and `WAIT_INTERFACES` the second: with `INTERFACE_COUNT` first the first chain of the first body already differs
    (ours `r3`, the firmware `r7`), with `VERSION` first all its nine chains take the firmware's registers, and the
    firmware's next picks in the oldest-first order (`r0 r11 r13`) are those of `WAIT_INTERFACES`. A climb over single
    moves and swaps on the count of chains with the firmware's register ends at `VERSION, WAIT_INTERFACES,
    INTERFACE_COUNT, PACKAGE_COUNT, default, COMMAND, GET_CONFIGID, GET_PACKAGE_INFO, GET_PACKAGE_INFO_BLK,
    WAIT_ALL_PKG_STATE, GET_PKG_INTERFACE_INFO`: 89 of 205 chains and 147 lines differ, three instructions short,
    the first wrong chain is the 29th. Behind it the order cannot help before the tails merge as in the firmware: the
    two COUNT cases there share the tail from the `dcp->count` store on (`mov.l @(16,r5),r1`, `mov.l @(44,r14),r2`
    unrenamed), ours only from the `ctp` load on, because the reload of the spilled `status` for `ret_val` is in `r0`
    in one and `r3` in the other before renaming (the reload registers rotate with every reload ahead in source
    order). Draft `out/drafts/srv-starter-QNX/io_devctl_starter.c`; the exact-size draft named above was not kept. That draft with the
    best case order from above and `memset; status = EOK; ret_val; nbytes` in WAIT_INTERFACES has the exact size again, but 678 halfwords
    differ (mostly renaming); a climb of 10000 case, arm and store orders found nothing closer.
