# vdev-flexgps

Build facts and open functions of the vdev-flexgps whole link (`PLAN.md`). The procedure and the general source shapes
are in `WHOLE-BINARY.md` and `C-BYTE-MATCH.md`.

## Build

`make vdev-flexgps` links the ifs-root file (static executable, 344 KB, no section headers) byte for byte from C
objects plus the asm generated from the firmware file for everything not yet in C.

| Part | Address range | Built with |
|---|---|---|
| crt1, crti/crtn (`SHARED` form) | `.init`, `0x080400c0`-`0x08040140`, `.fini` | asm |
| GCC 3.4 crtbegin/crtend (PIC) | `0x08040140`-`0x08040220`, `0x0807f4a0`-`0x0807f500` | srv-drvflsh's crtstuff recipe (`crtstuff:BEGIN`, `crtstuff:END`) |
| Harman C (`FlexGPS.c` and siblings, hblog, main) | `0x08040220`-`0x0804e360` | GCC 3.4.4 PSP3 (`$GCC_3_4_4_SJLJ`) `-m4a -O3 -fno-regmove -fno-crossjumping -fdelayed-branch -fomit-frame-pointer`, QNX 6.3.2 headers, gas `--isa=sh4a --no-pad-data-sections` |
| Harman C++ adapters (`FlexGps_NavLibUpdaterAdapt.cpp`, `GpsNavLibAdapter_drvd.cpp`) | `0x080480e0`-`0x08049400` | the Harman C flags as C++ (SjLj exceptions, RTTI on), QNX C++ headers |
| QNX Dinkumware libcpp, no-exceptions build (`delop`, `newop`, `throw`, `gccex`) | `0x0804e360`-`0x0804e720` | `src/libcpp` with `$GCC_3_3_QNX` `-fno-exceptions -D_NO_EX` (`-libcpp`) |
| NavLibs Sensors 4.14.0 (C++) | `0x0804e720`-`0x08059420` | asm |
| NavLibs Util 1.40.4 (C++, `navlibs-util/`): string parser, bit reader, byte-order helpers, version, assert hook | `0x08059420`-`0x0805adc0`, the parked functions in asm | Harman's flags as C++ |
| libsupc++ (PIC), cp-demangle, eh_type | `0x0805adc0`-`0x08062d00` | `$GCC_3_4_4_SRC` with srv-drvflsh's runtime flags (`-supcxx`): the `.cc` files with `-ffunction-sections -fdata-sections`, `-drop=<section>` for what the original's `--gc-sections` removed |
| libgcc `lib1funcs` (`movstr_i4`, `sdivsi3_i4`, `set_fpscr`, `udivsi3_i4`) | `0x08062d00`-`0x08062d80`, `0x08063fe0` | the SDK's `lib1funcs-3.4.s` (`lib1funcs:<L_name>`, `--no-pad-sections`) |
| libgcc `divdi.c` (`__divdi3_i4`, `__udivdi3_i4`) | `0x08062d80`-`0x08062e20` | QNX's 3.3 branch `config/sh/divdi.c` with `$GCC_3_4_4_SJLJ` `-O2 -fno-delayed-branch` (`-divdi`) |
| GCC 3.4.4 `unwind-sjlj.c` (non-PIC) | `0x08062e20`-`0x08063960` | `$GCC_3_4_4_SJLJ` with srv-drvflsh's runtime flags (`-gccrt`) |
| GCC 3.4.4 `libgcc2.c` (`__udivmoddi4`, `__clz_tab`) | `0x08063960`-`0x08063fe0` | ndr's libgcc2 recipe (`libgcc2:<L_name>`) |
| QNX libc.a members | `0x08062d80`-`0x0807f4a0` | `$OPENQNX` `lib/c` with `$GCC_2_95_3` `-O2 -fno-delayed-branch -msmallpools`, `lib/c/public` after the 6.3.2 headers (`-libc` in the cobjects list; `-patch=<name>` applies `patches/openqnx/<name>.patch` to a copy; SH `.s` sources are assembled as is), kernel-call stubs from `mkkercalls` (`kercall:<name>`), the rest asm |

- Sections (`layout/vdev-flexgps.link`): `.init .text .fini .rodata`, then the data segment
  `.gcc_except_table .ctors .dtors .jcr .data.rel.ro .data .got .bss`. The GOT (`0x0808e438`, 0x64 bytes) is the static link's
  for the PIC runtime objects (libsupc++ and crtbegin), laid out by ld (no `section` line): its slot order is ld's
  hash-table order and comes out as the original's. `.bss` is 8-aligned (`align .bss 3`).
- ld 2.17 `-static -e 0x080400c0` of `units/align.o` and the units/objects in text order, then
  `tools/qnx_info.py --paddr 0x0ce23000 --size 0x54000 --fill-bss --load-paddr --usage`.
- libc functions the C code calls by name are `export` lines in the link description (address only).
- Functions still in asm that a libc member calls by name, and its COMMON variables, are `export` lines too.
- The Ghidra bodies (`layout/vdev-flexgps.bodies`) miss small functions after a literal pool and start some
  functions at the second instruction (a `mov.l` of the first callee's address comes first); fix an `F` line when a
  function is converted.
- Harman functions are one C file each; a function that an earlier one inlines (`-O3`) is either in the same file
  (`FlexGPS_setUpdateMode.c` with `FlexGPS_startUpdate`) or a static copy whose literals are `s_<address>` externs
  (`FlexGPS_ReadConfigVersion.c`). Literals another function of the same original unit emitted first are
  `s_<address>` externs too.
- NavLibs Util splits around its parked functions: `parser.cpp` ends before `getChar`, `parser-strings.cpp`
  (`quoted`, `token`, `compare`) defines `skipDelims`/`skipToken` again as `inline` for the copies it inlines, and
  `parser-pos.cpp` takes the delimiter literal as `s_08089614`. C calls into the parked asm functions by asm label
  (`FUN_0805ac00` for `strnicmp`, `FUN_0805a920`, `FUN_0805aa40`). Ghidra misses `compare` (`0x0805a3a0`), the
  bit reader's constructor pair (`0x0805a620`/`0x0805a640`), the byte swaps (`0x0805a6a0`/`0x0805a6c0`), the bit
  stream's init and ok (`0x0805a8e0`/`0x0805a900`), the decoder wrapper (`0x0805ab60`), the two `stricmp` copies
  (`0x0805ab80`/`0x0805abc0`), the hook setter (`0x0805ad00`) and the parser's default constructor pair
  (`0x08059760`/`0x08059780`); `layout/vdev-flexgps.bodies` has them.
- The C++ adapters are two units. `navlibs.h` models the NavLibs classes they use: their asm functions by asm label,
  their constructors and the runtime (`operator new`, the SjLj unwinder, typeinfo vtables) by `export` lines. The
  linkonce vtables, typeinfos and inline functions each unit keeps have their addresses on its cobjects line.

## Open

- Harman C still in asm: the large functions (`FlexGPS_Manager` at `0x08044ca0`, main at `0x0804d3a0`,
  `FlexGPS_NMEA_HandleTXT` at `0x080407e0`, the UBX receive at `0x08041ee0`, the devctl handler at `0x0804a9e0`,
  the read handler at `0x0804baa0`, the queue's `getLeer` at `0x08049600`), `TimeAccess_HiResTim`
  (`0x0804c2c0`) and option parsing (`0x0804c720`).
- NavLibs Sensors still in asm: the `GpsNormalizer` unit
  (`0x0804f0c0`-`0x08054280`, static init at `0x080541c0`; its linkonce tail is `UbxGps`'s D1/D0 and `vf5`,
  so `UbxGps`'s vtable and typeinfo at `0x08086158`/`0x08086178` are its `.rodata`, up to `0x08086360` with the
  NMEA sentence names and `GpsUpdate`'s typeinfo name), except its first members at `0x0804f0c0`-`0x0804f5c0`
  (`GpsNormalizer.cpp`, `-fno-builtin`: the constructor calls `memset` for a 32-byte clear that
  the builtin expands; Ghidra misses `0x0804f240`, `0x0804f260` and `setTime` at `0x0804f3e0`). `sendNmea` calls the
  NMEA checksum through an `int`-returning declaration (no `extu.b` after the call), `checksum` through the
  `unsigned char` one. `GpsNormalizer_rmc.cpp` (`0x0804fa60`), `GpsNormalizer_version.cpp` (`0x08050280`), `GpsNormalizer_nmea.cpp` (`0x080505c0`-`0x080514a0`:
  GGA, GSA, GSV, accuracy, antenna, format), `GpsNormalizer_sats.cpp` (`0x08051960`-`0x08051e20`, Ghidra misses
  `0x08051e00`), `GpsNormalizer_mon.cpp` (`0x08051fa0`, also missed),
  `GpsNormalizer_median.cpp` (`0x08052d40`, which Ghidra starts at `0x08052d48`), `GpsNormalizer_ubx.cpp`
  (`0x080534e0`-`0x080539c0`: the UBX dispatcher with `0x08051fa0` inlined, and GRS with `median` inlined on a stack
  array) and `GpsNormalizer_compare.cpp` (`0x080541a0`) are later runs
  compiled alone with the same flags: they define `inline` copies of the members they inline (`setTime`, `sendNmea`)
  and take the literals of earlier runs as `s_<address>`. The rest is NMEA and UBX parsing with floats (`fpscr`
  switched per function). The unit was built with unit-at-a-time: under it the static `qsort` comparator comes
  after the last member and `__static_initialization_and_destruction_0` is inlined into the static init at
  `0x080541c0` (`static const char *s = FUN_080593c0();`, matched as a draft), which `-fno-unit-at-a-time` emits as
  two functions; every other run matches either way. The comparator is a global in its own file for now. The static
  init stays asm: its variable at `0x0808e6e0` precedes `GpsConfigurator`'s `.bss` (`0x0808e6e4`), which a later
  object's `.bss` cannot reach in this link's object order; it comes with the unit's single-file build. It
  reads `GpsConfigurator::s_tx`/`s_rx` (`0x0808e6e8`/`0x0808e6e4`, public static members). Then the NMEA checksum
  `0x08054280`, `ubxPackPoll` (`0x08054600`) and `GpsStreamDecoder::decode` (`0x08054680`). They are the
  Harman C++ compiler and flags; a non-virtual function compiles alone under `src/vdev-flexgps/Sensors/`.
- `ubxFrame.cpp` (`ubxChecksum`, `ubxFrameOk`, `ubxPack`, `0x08054400`-`0x08054600`) is built
  `-fno-unit-at-a-time` like `GpsConfigurator.cpp`. `UbxFrame` has the checksum bytes at +6/+7 and a 256-byte payload.
- `GpsConfigurator.cpp` is a whole unit built `-fno-unit-at-a-time` (functions in definition order, its non-virtual
  `poll`/`ubxReceived` between `setMessageList` and the other virtuals).
- `GpsUblox.cpp` and `GpsUBloxConfig.cpp` are whole units. `navlibs.h` declares the message classes in
  `UbxCreator::create`'s case order (linkonce text order); `getName` is defined in vtable order. The CFG case order
  in `create` is one that reproduces regrename's register cycle, not necessarily the original's. The asserts take
  their `__FILE__`/`__LINE__` from `#line`.
- libc members still in asm differ from openQNX's 6.4 source. Compiling every `lib/c` file (with the backport
  defines below) and comparing each function against every asm address finds the members that need only small
  patches; what is left differs more:
  - malloc (`alloc/malloc.c`, `dlist.c`, `band.c`: 6.3.2 has other functions and layouts; `flist.c` is done),
  - the Dinkum stdio core (`_Printf`, `_Fspos`, `_Frprep`, `fclose`, `xsyslock.c`, ...) and `xmbtowc.c`,
    `xgetstr.c`, `xstod.c`, `xdtento.c`: an older Dinkumware than openQNX's,
  - `dispatch/message.c`, `dispatch/resmgr.c`, `confstr.c`, `poll.c`, `fcntl.c`, `_connect_ctrl.c`: some functions
    identical, others reordered or changed,
  - `memcpy` (`0x0806d210`): another algorithm than `string/sh/memcpy.s`,
  - `ioctl` (`-O1` in libc's `common.mk`): needs `sys/dcmd_ip.h`, which neither openQNX nor the 6.3.2 headers have.
- `_iofunc_lock.c` (`0x0807be00`): every function but `_iofunc_lock_scoid` matches. There the original keeps `pl`
  and `cl` (both address-taken) in their stack slots across the scan loop; ours keeps `cl` in a register until the
  break. Same control flow; not tried further.

## Parked

- NavLibs Util drafts are in `src/vdev-flexgps/park/navlibs-util.cpp` (not built).
- `0x08059de0`/`0x08059e80` (Util parser `getChar`/`peekChar`), 45 of 80 and 7 of 16: on the empty-character path
  the original stores `m_ok = 0` and returns 0 from a fresh `mov #0`; ours stores the tested byte (cse's jump
  equivalence), and `peekChar` loads `m_buf` into r0 where ours loads `m_pos`. Tried if/else and early-return
  shapes, `int`/`char`/`unsigned char` locals and return types, a second read for the return, `*(m_buf + m_pos)`,
  `m_pos[m_buf]`, an inline accessor, a `bool` end flag, `return m_ok = 0`, a hard-register zero (`register int z
  __asm__("r0")`) and a pinned byte register.
- `0x0805a420` (Util parser `expect`: compare a word at the position with `compare`, skip it and the delimiters),
  55 of 128: the original keeps the `compare` call out of line and falls through on a null position. Tried early
  returns, one nested `if (s)`, a result local, `compare(...) == 0`, `m_buf + m_pos &&` in the caller and four
  `compare` shapes.
- `0x0805a920` (Util bit stream read of `n` bits, 7 per character from `%`), 49 of 144: block layout matches with
  `for (;;) { if (have >= n) break; ... }` (a `while` duplicates the test and hoists `s->p`) and
  `s->nbits = have + 7; have = s->nbits;`. The original has `have` in r7, `shift` in r3 and `s->p` in r0, and the
  constants 36/127 in r8/r9; ours rotates them. Tried the declaration and final store orders, `unsigned`/`int`
  types, a `p` local and four forms of the character range test.
- `0x0805aa40` (Util RLE decoder: `0xa8` repeats the next byte 3 times, `0xa9` n times, `0xaa`.. that many `%`),
  103 of 144: the original zeroes `n`, `i` and the result before the null tests, compares `0xa8`/`0xa9` signed and
  the rest unsigned, and rereads `src[i]` for the `%` count. Tried `while (cnt-- > 0)` loops, early returns and a
  result local.
- `0x0805ab80`-`0x0805acc0` (Util `stricmp` and `strnicmp`, two copies each), 20 of 32 and 28 of 48: the first
  character is folded as `int` and narrowed to `unsigned char` after the `xor` (`extu.b r0,r2`), the second not, and
  the loop leaves on `d != 0 || c == 0` as `negc`/`movt`/`or`. Tried `unsigned` and `unsigned char` locals, an
  inline fold helper and `do`/`for` loops with both exit tests.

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
- `FUN_080407e0` (`FlexGPS_NMEA_HandleTXT`), 4 of 2016 (draft `src/vdev-flexgps/park/`, not built): the
  else arm of the mode test advances `msg` in place (`add #2,r1; mov.b @r1+,r0; mov r1,r7; add #5,r1`); web
  splits the in-place updates and cse2 folds them onto the parameter. A `"+r"` launder after `msg += 2` gives the
  post-increment but on a copy (`mov r1,r7; mov.b @r7+,r0; add #6,r1`); a second launder after `msg++` or before
  `msg += 5` moves the chain out of r1 (295). Tried every one and two of eleven launder places, `p`/`t`/index
  locals, a shared `+5` after the join, and `msg + 3` before the test. The rest matches: `latchAntennaState`
  inlined five times as a static copy, `switch ((unsigned)model)` with 4/5, 6 and default, `strcpy(x, "")` for
  the two version-string bytes, `ver` set only from the ROM/EXT results (it then spills to `@(4,r15)`).
- `FUN_08044ca0` (`FlexGPS_Manager`, 6592 bytes), 1424 of 3296 (draft `src/vdev-flexgps/park/FlexGPS_Manager.c`, not built): same
  size, jump tables, case-body order and string order as the original. It inlines static copies of
  `FlexGPS_Timestamp`, `FlexGPS_StateName`, `FlexGPS_setUpdateMode`, `getCoreVersion` and `FlexGPS_Prepare` with
  `s_<address>` literals. The arm orders that place the out-of-line blocks are `restartCnt <= 4` first in case 7,
  the `StartAntennaThread() != 0` print first, and in case 4 the reset print before `state = 6`. After both
  case-0 nanosleeps the original stores `ts.tv_sec = 1`. Left: global alloc gives r14 to `DbgLvlOut`'s address
  and rematerialises `&DbgLvlInfo` at every call; the original does the reverse (r14 `&DbgLvlInfo`, r13 `&DbgFd`,
  r12 `ret`, r11 the state). Both pseudos have 56 refs and differ by 4 insns of live length; most other register
  differences follow from it. `-fno-function-cse` and `-fno-loop-optimize` change nothing. The cse/gcse flags and
  an asm use of `&DbgLvlInfo` are worse. A statement-swap sweep over call-free statements gained one swap.
- `FUN_0804d3a0` (main, 3776 bytes), 1178 of 1904 (draft `src/vdev-flexgps/park/main.c`, not built; 32 bytes
  long): same string order. It inlines static copies of `hb_process_started`/`hb_process_terminated`,
  `hb_version`, `hb_exit` and usbPowerMonitor's `hb_get_info` over `_QNX_info` (`s_08085458`), and
  proc_scriptlauncher's signal loop. Arm order: `if (*cfgName == 0) hb_error(...); else { fopen ... }`. The
  version strings print as `for (i = 11; v[i] != NULL; i++)`; a pointer loop goes out of line. `FILE *cfg = NULL`
  at its declaration spills `cfg` to the original's frame slot (`0xc0`, frame 200); `cfg = NULL;` after `hb_info`
  keeps it in r14. Left: callee-saved register choices from the first call on. The original reloads `DbgLvlOut`
  at every call, and `&DbgLvlInfo`/`&DbgFd` live in r13/r14 (the Manager's tie again). Some blocks are 2-34 bytes
  off from that.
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
- `FUN_08050320` (`GpsNormalizer::parseTxt`, GPTXT: ROM/EXT CORE version, ANTARIS chip, ANTSTATUS), 21 of 336: in the
  three arms of the chip `switch` (case order `'0'`, `'x'`, default; the shared reset of `m_version`, `m_quality`,
  `m_prevQuality`, `m_flags` tail-duplicated into each) the original loads the `0x1bc` anchor before `0x1e4` and
  stores `m_version` before `m_type` in the `'0'`/`'x'` arms; ours loads and stores `m_type` first. Tried the
  reset's 24 store orders, the reset before the `switch` or written into each case (`this` then moves to r11), an
  if/else chain, a `char`/`int` local, a conditional expression and the six case orders.
- `FUN_0804f5c0` (`GpsNormalizer::parseFix(Parser *, GpsData *)`, a whole fix record: draft
  `src/vdev-flexgps/park/GpsNormalizer_parseFix.cpp`, not built), 334 of 592: control flow, constants and call
  order match (`d->clear()`, two quality `switch`es, time, date, lat/lon with the hemisphere read first, the
  date/time range check, `m_flags = 63`); global allocation gives the parser r9, the record r10 and `dec`'s address
  r11 where the original has r10, r11 and r9. Tried the orders of the clear and the quality statements.
- `FUN_0804fec0`/`FUN_08050060` (`parseZda`, `parseGst`: `parseTime` inlined with quality 15/3; draft
  `src/vdev-flexgps/park/GpsNormalizer_zda_gst.cpp`, not built), 51 of 208 and 24 of 272: in GST only the
  tail-duplicated copy after `setTime`'s bad path differs (the original stores the time shorts before `m_quality`); in
  ZDA the `1000`/`60000` constants and the `fpscr` pointer take other registers. Tried the orders of the valid-flag
  store, `skipToken` and `parseTime`. With them, `GpsNormalizer_version.cpp` would start at `0x0804fec0`.
- `FUN_080514a0` (`GpsNormalizer::getData(GpsData *out)`: draft `src/vdev-flexgps/park/GpsNormalizer_getData.cpp`, not
  built; it belongs at the end of `GpsNormalizer_nmea.cpp`, which inlines `sendFormat` into it), 6 of 608: in the
  `< 5` arm of the threshold chain (`out->m_x54 = 1; m_x1fc = 0;`) the original loads the `__fpscr_values` address
  before the two stores; ours after the first. Shapes that got there: a `bool ok = false` returned at one exit with
  the day check's own `return false`, `int v = out->m_x0` kept for the `v > 0` test, `v = m_version; out->m_x0 = v;`,
  the satellite branch as the then-arm, the thresholds as `>=` with `4` first, the average read from the members
  (`(m_x1f8 * m_x1fc + max) / (m_x1fc + 1)`). Tried an adjacent-swap sweep, a `q` local, a `float` local, the store
  order in the arm.
- `FUN_08051e20` (`GpsNormalizer::handleMonHw`, UBX MON-HW through a stack `UbxMonHW`, SjLj frame: draft
  `src/vdev-flexgps/park/GpsNormalizer_handleMonHw.cpp`, not built), 12 of 192, 7 with `GpsData::m_status` as `long`
  (its zero store then passes the message's `m_len` store): the antenna map is a `static const int[5]`
  (`0x0808628c`), the status a `switch` on `getData()[21]` reading the data through the message each time. Left:
  sched2 stores `f`'s frame slot before `this`'s right after the prologue; the original homes `this` first, as in
  all six SjLj UBX handlers (`0x08052000`-`0x08052e20`). Without sched2 our order is the original's. Tried the
  status store before the message, a `GpsData &` local, a static two-pointer form.
- `FUN_080539c0` (`GpsNormalizer::parseNmea`, the NMEA dispatcher: draft
  `src/vdev-flexgps/park/GpsNormalizer_parseNmea.cpp`, not built), 14 of 1008: the `expect` chain, the parser calls and
  the `getData` tail calls match, with `parseSatCount` and `parseZda` inlined and the checksum-failure clear written
  out (not `GpsData::clear()`); the 14 are the inlined `parseZda`'s time code, the same registers as the parked
  `parseZda`. Tried the four-term orders of the time sum and the `setTime` condition shapes.
- `FUN_08052be0` (`convertV1`, a version-1 record into `GpsData`: draft `src/vdev-flexgps/park/GpsNormalizer_convertV1.cpp`,
  not built), 34 of 176: the field copies after the `memset` match from the `+44` word on; the original issues the
  `m_status` and `m_timeQuality` copies first and interleaves the `m_x0`/`m_x8`/`m_x4` words differently. Tried an
  adjacent-swap sweep, a single-move sweep over all 28 copies, the 720 orders of the first six and a `ret` local.
- `FUN_08054280` (NavLibs checksum of a string by protocol version: XOR from the second character, or a sum for
  versions 200-399), 35 of 96: the original keeps `!(ver > 9999 || type == 4)` in a register and zero-extends the
  character before the `xor`; ours keeps the flag itself and extends the result. Tried the flag inside the loop, as
  a local (negated or not), `short i` before the loop, and `while`/`for` loops. Fresh drafts with
  `if (ver == 0 || ver > 399 || type == 4) { ... } else if (ver >= 200 && ver <= 399)` scored 65-88 (`bool`/`int`
  flag, `while`/`for`, `c` local or `*s` cast): the entry copies `type` to r3 where the original keeps r5.
- `FUN_08054600` (`ubxPackPoll(buf, size, cls, id)`, a UBX poll message), 48 of 64: `return ubxPack(buf, size,
  cls, id, 0, 0);` gives the original's tests and stores, but cse makes `buf + 2` from the `buf + 1` register
  (`add #1`) where the original builds both from `buf` in r5. Tried the parameter types, a local for the result,
  `&buf[2]` and the zeroing order in `ubxPack`, a hand-written body (70) and the cse/gcse/loop flags.
- `FUN_08054680` (`GpsStreamDecoder::decode`), 168 of 736 (draft `src/vdev-flexgps/park/GpsStreamDecoder_decode.cpp`,
  not built; it heads `GpsStreamDecoder.cpp`'s unit, which then needs `-fno-unit-at-a-time`): the jump table and
  block layout match with the cases in order 0-10, `m_plainMode` `unsigned short`, the `<=` arms first (plain-mode
  store, UBX payload store) and the NMEA end test written as one `||` chain with an empty then-arm. What is left is
  regrename's register choice per case (the original's `c` reloads and field addresses in r8/r10, `this + 21` built
  in r4 itself); `-fno-rename-registers` gives 433. A greedy case-order sweep got 136 with an unnatural order
  (regrename's ticks follow the pre-reorder block order); statement swaps found nothing that keeps each store on
  its side of the calls. The file flags (gcse, cse, scheduling, if-conversion, reorder) are no better.
