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
  the read handler at `0x0804baa0`, the queue's `getLeer` at `0x08049600`), `TimeAccess_HiResTim`
  (`0x0804c2c0`) and option parsing (`0x0804c720`).
- Harman C++ adapters for NavLibs (`0x080480e0`-`0x08049400`, typeinfo names `CFlexGpsUpdaterDebug`,
  `GpsConfiguratorAdapter_drvd`, `GpsStreamDecoderAdapter_drvd`).
- NavLibs Sensors/Util, libsupc++ (from `operator delete` at `0x0804e360`), libgcc, libc: all asm.

## Parked

- `FUN_08040220` (`DbgLvlOutput(fd, lvl, fmt, va_list)`), 114 of 224: the `fd == 0` (puts/vprintf) and `lvl > 10`
  (vsyslog) arms come out in the other order and `(DbgLvl > lvl) & (lvl != 3)` takes the other `and` operand order.
  Tried eight if-chain shapes and a `goto` to the common `return n`.
- `FUN_080417a0` (`FlexGPS_NMEA_HandleTelegramm`), 6 of 272: the shape is `do { p = TxtPrefix(i); n = strlen(p);
  if (memcmp(p, msg, n) == 0) { ...; handled = 1; } i++; } while (i < 2 & !handled);` with `handled = 1` after
  each error message and `n++` before the second HandleTXT call. GCSE's PRE hoists both callee addresses to the
  preheader in expression order, strlen's first, so memcmp's pseudo lives two insns less and wins r14 (the
  original's goes to strlen). Tried while/for/do loops, `k = n + 1`, `size_t n`, `-fno-builtin*`, a flag sweep,
  the declaration and include order of `strlen`/`memcmp`, dead initialisers and four `TxtPrefix` shapes.
- `FUN_080419c0` (`FlexGPS_NMEA_TelegrammEmpfangen`), 57 of 272: the hex dump path ends in the shared
  `FlexGPS_RxSioCnt = 0;` (no `return`), which also keeps the `d_08092a80` load after the statistics stores. The
  original keeps memcpy's address in r0 per path and the setDataValid address and the zero for `x1c` and
  `sioSinceTel` in r10/r13 (PRE hoists the other one in ours). Writing the element fill in both arms of the
  HandleTelegramm test gives the original's r10 for setDataValid but moves the parameters to other registers.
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
- `FUN_0804d3a0` (main, 3776 bytes), `FUN_08044ca0` (`FlexGPS_Manager`, 6592 bytes), `FUN_080407e0`
  (`FlexGPS_NMEA_HandleTXT`, 4032 bytes): no draft yet. main inlines `hb_process_started`, three copies of
  usbPowerMonitor's `hb_get_info` over `_QNX_info` (`0x08085458`, 256 bytes, `strncmp` at `0x0806d8a0`) and the
  signal loop of proc_scriptlauncher's main (table `0x0808d724`, `hb_signal_handler`), then `calloc`/`malloc` of
  the four 128-byte name buffers, option parsing, the debug device and the resmgr/thread-pool setup.
- `FUN_08049600` (`FlexGPS_TelegrammQueueElement_getLeer`), 20 of 192: found by `goto found` out of the loop (so
  loop.c hoists the `100`), `nr = g.telNr + 1; e->flags |= 0x10;` with `unsigned long` counters. The original
  sends the `nr != 0` edge through a cold `bra` block whose slot holds the join's `telNr` store and keeps
  `&g_FlexGPS` in r9 in the join; ours falls through to the join or reloads the address. Tried both arm orders,
  `++g.telNr`, a single store after `if (nr == 0) nr = 1;`, a `struct FlexGPS *` local.
- `FUN_0804a9e0` (`flexgps_io_devctl`), 235 of 784: block layout and the decision tree match with `switch
  ((unsigned int)msg->i.dcmd)` (empty cases `break`, FIONREAD and `0xc0040516` sharing one body), `memset(&msg->o,
  0, sizeof(msg->o))` before the `ret_val`/`nbytes` stores, `ret = nbytes = status = 0;` before `data =
  _DEVCTL_DATA(msg->i)` and the iofunc result in its own local (spill slots `data` 4, `status` 8, `ret` 12,
  `nbytes` 16 as in the original). The original has `ocb` in r8 and `msg` in r9 (ours swapped; dropping `data`
  fixes that but loses its slot), its `4` for GET_INT_DRV_STATE in r8 across the first print, and its epilogue
  reloads in r10-r14. Tried `__builtin_expect` on both early returns, `register`, the `ocb->attr->nbytes` forms,
  declaration orders, a statement-swap sweep and the cse/gcse flags.
- `FUN_08041ee0` (`FlexGPS_UBX_TelegrammEmpfangen`), 361 of 1024: same size and block layout. It inlines
  `getCoreVersion` (static copy) and switches on it (`case 300: expLen = 60; hw.w[15] = 0;`, `304`, `500: model
  == 5 ? 72 : 64`, default 72 with the warning). It reuses one address-taken `tmp` for every call result (the
  `Aeltestes_read(&tmp, 4)` buffer) and needs `hwVersion` at `0x7c` and the four MON-VER strings at `0xa8` in
  `struct FlexGPS`. Ours keeps the `g_FlexGPS + 0x13c` anchor as `r9 + 0x13c` from the inlined version read to
  case 300, which takes r10 and spills `expLen` (frame 16, not 12); the original loads the anchor from the pool
  twice. Pinning `expLen` to r10 gives 285. Tried `switch` on the class, the `sioNotInTel` update forms, the
  HW-status length arms, `max-cse-path-length` and the gcse flags (`-fno-gcse-lm` 330), and a statement-swap sweep.
- `FUN_0804baa0` (`io_read`, the read handler), 61 of 304: `__func__` is `io_read`; one return at the end with
  `if (nbytes <= 0) _IO_SET_READ_NBYTES(ctp, 0); else { ... }`, `iofunc_read_verify(..., &nonblock)`, `if (total
  == 0) nanosleep(...)` for an empty queue and `total += n` after the `Telegramm_Show` test. Left: reload
  registers (the original reuses dead callee-saved r11/r8/r10 for `ctp`, `nanosleep` and `free`), and the
  `resmgr_msgwrite` error block placed before the `iofunc_attr_lock` one.
