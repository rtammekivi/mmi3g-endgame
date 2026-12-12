# vdev-flexgps

Build facts and open functions of the vdev-flexgps whole link (`PLAN.md`). The procedure and the general source shapes
are in `WHOLE-BINARY.md` and `C-BYTE-MATCH.md`.

## Build

`make vdev-flexgps` links the ifs-root file (static executable, 344 KB, no section headers) byte for byte from C
objects plus the asm generated from the firmware file for everything not yet in C.

| Part | Address range | Built with |
|---|---|---|
| crt1, crti/crtn (`SHARED` form), GCC 3.4 crtstuff | `.init`, `0x080400c0`-`0x08040220`, `0x0807f4a0`- | asm |
| Harman C (`FlexGPS.c` and siblings, hblog, main) | `0x08040220`-`0x0804e360` | GCC 3.4.4 PSP3 (`$GCC_3_4_4_SJLJ`) `-m4a -O3 -fno-regmove -fno-crossjumping -fdelayed-branch -fomit-frame-pointer`, QNX 6.3.2 headers, gas `--isa=sh4a --no-pad-data-sections` |
| Harman C++ adapters (`GpsConfiguratorAdapter_drvd`, `CFlexGpsUpdaterDebug`, ...) | inside the Harman range | asm |
| libstdc++/libsupc++ pieces, NavLibs Sensors 4.14.0 and Util 1.40.4 (C++) | `0x0804e360`-`0x08062cc0` | asm |
| libgcc (`__set_fpscr`, `__movstr_i4_*`, ...) | `0x08062cc0`-`0x08062d80` | asm |
| QNX libc.a members | `0x08062d80`-`0x0807f4a0` | asm |

- Sections (`layout/vdev-flexgps.link`): `.init .text .fini .rodata`, then the data segment
  `.gcc_except_table .ctors .dtors .jcr .data .got .bss`. The GOT (`0x0808e438`, 0x64 bytes) is the static link's
  for the PIC runtime objects; `.bss` is 8-aligned (`align .bss 3`).
- ld 2.17 `-static -e 0x080400c0` of `units/align.o` and the units/objects in text order, then
  `tools/qnx_info.py --paddr 0x0ce23000 --size 0x54000 --fill-bss --load-paddr --usage`.
- libc functions the C code calls by name are `export` lines in the link description (address only).
- The Ghidra bodies (`layout/vdev-flexgps.bodies`) miss small functions after a literal pool and start some
  functions at the second instruction (a `mov.l` of the first callee's address comes first); fix an `F` line when a
  function is converted.
- Harman functions are one C file each; a function that an earlier one inlines (`-O3`) is either in the same file
  (`FlexGPS_setUpdateMode.c` with `FlexGPS_startUpdate`) or a static copy whose literals are `s_<address>` externs
  (`FlexGPS_ReadConfigVersion.c`). Literals another function of the same original unit emitted first are
  `s_<address>` externs too.

## Open

- Harman C still in asm: the large functions (`FlexGPS_Manager` at `0x08044ca0`, main at `0x0804d3a0`,
  `FlexGPS_NMEA_HandleTXT` at `0x080407e0`, the UBX receive at `0x08041ee0`, the devctl handler at `0x0804a9e0`,
  the read handler at `0x0804baa0`, the queue at `0x08049480`-`0x0804a1e0`), `TimeAccess_HiResTim`
  (`0x0804c2c0`) and option parsing (`0x0804c720`).
- Harman C++ adapters for NavLibs (`0x080480e0`-`0x08049400`, typeinfo names `CFlexGpsUpdaterDebug`,
  `GpsConfiguratorAdapter_drvd`, `GpsStreamDecoderAdapter_drvd`).
- NavLibs Sensors/Util, libsupc++ (from `operator delete` at `0x0804e360`), libgcc, libc: all asm.

## Parked

- `FUN_08040220` (`DbgLvlOutput(fd, lvl, fmt, va_list)`), 114 of 224: the `fd == 0` (puts/vprintf) and `lvl > 10`
  (vsyslog) arms come out in the other order and `(DbgLvl > lvl) & (lvl != 3)` takes the other `and` operand order.
  Tried eight if-chain shapes and a `goto` to the common `return n`.
- `FUN_080417a0` (`FlexGPS_NMEA_HandleTelegramm`), 6 of 272: loop-invariant motion keeps `memcmp`'s address in r14
  where the original keeps `strlen`'s. Tried while/for/do loops, `k = n + 1`, `n++`, `size_t n`, `-fno-builtin*`
  and a flag sweep.
- `FUN_080419c0` (`FlexGPS_NMEA_TelegrammEmpfangen`), about 20: the load of `d_08092a80` is scheduled above the two
  statistics stores (the original keeps it after them, as if they could alias); `volatile` does not move it.
- `FUN_08043140` (`FlexGPS_GPS_TestStoergen`), 6 of 64: the 12-byte struct copy loads all three words before the
  stores and keeps the destination in r2; ours interleaves and uses r3. Tried `memcpy`, fieldwise, other if orders.
- `FUN_080499e0` (`FlexGPS_TelegrammQueueElement_ShowAll`), 60 of 112: loop-invariant motion hoists the
  `timespec` constants and `nanosleep` in the original, ours the `DbgLvlInfo` address and the `Show` callee. Tried
  while/for/do loops and the `timespec` inside and outside the loop.
- `FUN_08046720` (state to public driver state), 51 of 96: the original tests `s <= 3 || s == 7` as one `or`, then
  10, 12 and the other groups as separate branches; a `switch` gives a jump table and the `||` chains pair other
  comparisons. Tried the orders and groupings of the first chain.
- `FUN_0804c160`/`FUN_0804c220` (`qtime` nanoseconds divided by an argument or 10000000), 17 of 96: the two loads of
  `qtime->nsec` in the re-read loop come out in the other registers.
- `FUN_0804e260` (reopen the debug device in a loop), 47 of 128: `DbgLvl`'s address is hoisted out of the loop and
  the retry counter gets r8 instead of r12.
- `FUN_0804c2c0` (`TimeAccess_HiResTim`), 71 of 128: the two timer registers (`0x7bff8014`/`0x7bff8018`) come from
  two literals into r0/r2 in the original; ours loads one and reads `@r1+`, `@r1` (local-alloc moves the second
  address next to its load, so both share r1). The init path matches with `(qt->cycles_per_sec >> 30)` and the read
  as `(unsigned long long)d << 32 >> 30`. Tried locals, `in32()`, non-volatile pointers, `<< 2` (dmulu).
- `FUN_0804c720` (option parsing, getopt), 78 of 544: structure matches (cases in ASCII order, nested
  `while (optind < argc) while ((c = getopt(...)) != -1)`, `-t` with one `hb_error` after the if/else); global
  alloc gives `&opts` r12 and `getopt` r11 where the original has r11/r12, and regrename follows. Tried the init
  store orders, `ret` placement, a local struct pointer, the `-r` assignment inside the call.
- `FUN_080407e0` (`FlexGPS_NMEA_HandleTXT`), 4 of 2016 (draft `src/vdev-flexgps/park/`, not built): the
  else arm of the mode test advances `msg` in place (`add #2,r1; mov.b @r1+,r0; mov r1,r7; add #5,r1`); web
  splits the in-place updates and cse2 folds them onto the parameter. A `"+r"` launder after `msg += 2` gives the
  post-increment but on a copy (`mov r1,r7; mov.b @r7+,r0; add #6,r1`); a second launder after `msg++` or before
  `msg += 5` moves the chain out of r1 (295). Tried every one and two of eleven launder places, `p`/`t`/index
  locals, a shared `+5` after the join, and `msg + 3` before the test. The rest matches: `latchAntennaState`
  inlined five times as a static copy, `switch ((unsigned)model)` with 4/5, 6 and default, `strcpy(x, "")` for
  the two version-string bytes, `ver` set only from the ROM/EXT results (it then spills to `@(4,r15)`).
- `FUN_0804d3a0` (main, 3776 bytes), `FUN_08044ca0` (`FlexGPS_Manager`, 6592 bytes): no draft yet. main inlines
  `hb_process_started`, three copies of usbPowerMonitor's `hb_get_info` over `_QNX_info` (`0x08085458`, 256 bytes,
  `strncmp` at `0x0806d8a0`) and the signal loop of proc_scriptlauncher's main (table `0x0808d724`,
  `hb_signal_handler`), then `calloc`/`malloc` of the four 128-byte name buffers, option parsing, the debug device
  and the resmgr/thread-pool setup. The Manager (`void *(void *mode)`, frame 0x10c: a 24-byte `$PPLMN`
  buffer at 0, `struct timespec` at 0x100, a wait-tick counter at 0x108) is a `for (;;)` over the state
  `d_0808e4a4` (0-13, `FlexGPS_StateName`), storing it in `g_FlexGPS` +8 first: a `switch` of nanosleeps
  (1: `d_08092c58`+4 ms, 3/4/11: 1 s, 8: 5 ms, default 10 ms; 1/3/4/11/8 print `errno` on failure), the action
  `switch` 0-13 (default: state 0 and `$ERR ... default`), then, when +8 differs, the `Statechange` print with
  both names inlined (bbro copies the print into every name arm). `FlexGPS_setUpdateMode`'s mode-change print
  (`s_080815c8`) is inlined in cases 8 and 9 and in the reboot checks of case 7; cases call
  `FlexGPS_ReleaseFwBuffer`, `FlexGPS_PrintStats`, `FlexGPS_ReadConfigVersion`, `FlexGPS_StartAntennaThread`,
  `0x080433a0`, `0x08043b80`, the SIO timing/baudrate setters and the updater adapters
  (`0x08048640`-`0x08048cc0`, `0x08049140`).
