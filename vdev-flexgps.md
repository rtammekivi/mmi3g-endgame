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
| QNX libc.a members | `0x08062d80`-`0x0807f4a0` | `$OPENQNX` `lib/c` with `$GCC_2_95_3` `-O2 -fno-delayed-branch -msmallpools`, `lib/c/public` after the 6.3.2 headers (`-libc` in the cobjects list; `-patch=<name>` applies `patches/openqnx/<name>.patch` to a copy; SH `.s` sources are assembled as is, `.S` ones preprocessed first), kernel-call stubs from `mkkercalls` (`kercall:<name>`), the rest asm |

- Sections (`layout/vdev-flexgps.link`): `.init .text .fini .rodata`, then the data segment
  `.gcc_except_table .ctors .dtors .jcr .data.rel.ro .data .got .bss`. The GOT (`0x0808e438`, 0x64 bytes) is the static link's
  for the PIC runtime objects (libsupc++ and crtbegin), laid out by ld (no `section` line): its slot order is ld's
  hash-table order and comes out as the original's. `.bss` is 8-aligned (`align .bss 3`).
- ld 2.17 `-static -e 0x080400c0` of `units/align.o` and the units/objects in text order, then
  `tools/qnx_info.py --paddr 0x0ce23000 --size 0x54000 --fill-bss --load-paddr --usage`.
- libc functions the C code calls by name are `export` lines in the link description (address only).
- libc's `memcpy` is not `string/sh/memcpy.s` but a variant of Linux's `memcpy-sh4.S` (backward copy, `movca.l`
  line loops, forward-copy tails for odd destinations ahead of the entry) with an SH4A `movua.l` path that bit 0 of
  `__cpu_flags` selects: `src/vdev-flexgps/libc/memcpy.s`.
- Functions still in asm that a libc member calls by name, and its COMMON variables, are `export` lines too.
- The Dinkumware C library core (stdio formatting and scanning, `_Mbtowcx`, string to float, `_Dscale`) is older than
  openQNX's V5.00; each unit is openQNX's file with a patch that brings the old code back. The old `_Sft` has no
  `prec`, `secure` or `sep`, `_Getint`/`_Getfloat` take no `pans` and `_Scanf` no `secure`: those patches include
  `xstdio.h` with the V5 names renamed and declare the old ones. `xstold.c` and `xldtento.c`, whose V5 bodies are
  template headers, get the old body inlined by their patch. The string-to-float path is the `long double` instance
  (`_Stoldx`, `_LDtentox`, `_LDscale`); the `double` ones are not linked.
- The Ghidra bodies (`layout/vdev-flexgps.bodies`) miss small functions after a literal pool and start some
  functions at the second instruction (a `mov.l` of the first callee's address comes first); fix an `F` line when a
  function is converted.
- Harman functions are one C file each; a function that an earlier one inlines (`-O3`) is either in the same file
  (`FlexGPS_setUpdateMode.c` with `FlexGPS_startUpdate`) or a static copy whose literals are `s_<address>` externs
  (`FlexGPS_ReadConfigVersion.c`). Literals another function of the same original unit emitted first are
  `s_<address>` externs too.
- NavLibs Util splits around its parked functions: `parser.cpp` ends with `peekChar`, `parser-strings.cpp`
  (`quoted`, `token`, `compare`) defines `skipDelims`/`skipToken` again as `inline` for the copies it inlines, and
  `parser-pos.cpp` takes the delimiter literal as `s_08089614`. C calls into the parked asm function by asm label
  (`FUN_0805a920`). Ghidra misses `compare` (`0x0805a3a0`), the
  bit reader's constructor pair (`0x0805a620`/`0x0805a640`), the byte swaps (`0x0805a6a0`/`0x0805a6c0`), the bit
  stream's init and ok (`0x0805a8e0`/`0x0805a900`), the decoder wrapper (`0x0805ab60`), the two `stricmp` copies
  (`0x0805ab80`/`0x0805abc0`), the hook setter (`0x0805ad00`) and the parser's default constructor pair
  (`0x08059760`/`0x08059780`); `layout/vdev-flexgps.bodies` has them.
- The C++ adapters are two units. `navlibs.h` models the NavLibs classes they use: their asm functions by asm label,
  their constructors and the runtime (`operator new`, the SjLj unwinder, typeinfo vtables) by `export` lines. The
  linkonce vtables, typeinfos and inline functions each unit keeps have their addresses on its cobjects line.

## Open

- Harman C still in asm: the large functions (`FlexGPS_Manager` at `0x08044ca0`, main at `0x0804d3a0`, the UBX
  receive at `0x08041ee0`, the devctl handler at `0x0804a9e0`) and the parked ones below.
- NavLibs Sensors still in asm: the `GpsNormalizer` unit
  (`0x0804f0c0`-`0x08054280`, static init at `0x080541c0`; its linkonce tail is `UbxGps`'s D1/D0 and `vf5`,
  so `UbxGps`'s vtable and typeinfo at `0x08086158`/`0x08086178` are its `.rodata`, up to `0x08086360` with the
  NMEA sentence names and `GpsUpdate`'s typeinfo name), except its first members at `0x0804f0c0`-`0x0804f5c0`
  (`GpsNormalizer.cpp`, `-fno-builtin`: the constructor calls `memset` for a 32-byte clear that
  the builtin expands; Ghidra misses `0x0804f240`, `0x0804f260` and `setTime` at `0x0804f3e0`). `sendNmea` calls the
  NMEA checksum through an `int`-returning declaration (no `extu.b` after the call), `checksum` through the
  `unsigned char` one. `GpsNormalizer_parseFix.cpp` (`0x0804f5c0`), `GpsNormalizer_rmc.cpp` (`0x0804fa60`), `GpsNormalizer_version.cpp` (`0x08050280`), `GpsNormalizer_nmea.cpp` (`0x080505c0`-`0x080514a0`:
  GGA, GSA, GSV, accuracy, antenna, format), `GpsNormalizer_sats.cpp` (`0x08051960`-`0x08051e20`, Ghidra misses
  `0x08051e00`), `GpsNormalizer_mon.cpp` (`0x08051fa0`, also missed), `GpsNormalizer_nav.cpp`
  (`0x08052000`-`0x080525e0`: NAV-POSLLH, NAV-DOP, NAV-SOL), `GpsNormalizer_navTimeutc.cpp` (`0x080525e0`), `GpsNormalizer_velned.cpp` (`0x08052920`),
  `GpsNormalizer_median.cpp` (`0x08052d40`, which Ghidra starts at `0x08052d48`), `GpsNormalizer_navSvinfo.cpp`
  (`0x08052e20`), `GpsNormalizer_ubx.cpp`
  (`0x08053380`-`0x080539c0`: the NAV dispatcher `handleNav`, which Ghidra misses and the UBX dispatcher after it
  inlines, the UBX dispatcher with `0x08051fa0` inlined, and GRS with `median` inlined on a stack array) and
  `GpsNormalizer_compare.cpp` (`0x080541a0`) are later runs
  compiled alone with the same flags: they define `inline` copies of the members they inline (`setTime`, `sendNmea`)
  and take the literals of earlier runs as `s_<address>`. The SjLj UBX handlers each have a 6-byte LSDA
  (`0x0808d006` + 6 per handler, in address order) on their object's cobjects line. `GpsData`'s shorts at
  `+0x198`-`+0x1a8` are NAV-VELNED's validity and velocities and NAV-SVINFO's satellite counts per quality. The rest is NMEA and UBX parsing with floats (`fpscr`
  switched per function). The unit was built with unit-at-a-time: under it the static `qsort` comparator comes
  after the last member and `__static_initialization_and_destruction_0` is inlined into the static init at
  `0x080541c0` (`static const char *s = FUN_080593c0();`, matched as a draft), which `-fno-unit-at-a-time` emits as
  two functions; every other run matches either way. The comparator is a global in its own file for now. The static
  init stays asm. It stores the libsensors `version.cpp` ident string (`FUN_080593c0`) to `0x0808e6e0`, and nothing
  else reads that word. GCC emits the file-static as `.local s; .comm s,4,4`, which gas puts in the object's own
  `.bss`. In the firmware the word is the last of three, after libcpp's data-only `_New_hand`/`_Raise_handler`
  members (`0x0808e6d8`/`0x0808e6dc`, their own `.bss`, not commons) and ahead of `GpsConfigurator`'s `.bss`
  (`0x0808e6e4`). Every object loaded after `GpsConfigurator` has its `.bss` after `0x0808e6ec`, and this link
  allocates commons at the end of `.bss` (the Harman C globals from `0x08092a7c`). So no split of the unit, a
  single object included, puts the variable there. A constructor-attribute function writing the asm word gets a
  `_GLOBAL__I` wrapper of its own in GCC 3.4 C++ (7 of 32). The unit cannot be one object anyway while any of
  its functions is parked: unit-at-a-time emits every function of an object in its own order, and top-level asm
  comes out ahead of them. In `0x0804f0c0`-`0x08054280` every member function is now in C++ (only the static init and linkonce tail stay asm).
  `UbxGps`'s linkonce D1/D0 (both store the vptr and return: the deleting one inlines the empty `operator
  delete`) and `vf5` (`return 0`) sit at `0x080541e0`-`0x08054240` after the static init in the same asm run, then
  two empty functions at `0x08054240`/`0x08054260` that nothing references (no pool word or vtable slot holds
  their address). A C run for `0x080541e0`-`0x08054280` has to emit the three UbxGps functions without the
  vtable, the typeinfo or any code of its own that uses them, and the two empty functions after them. The static
  init reads `GpsConfigurator::s_tx`/`s_rx` (`0x0808e6e8`/`0x0808e6e4`, public static members). They are the
  Harman C++ compiler and flags; a non-virtual function compiles alone under `src/vdev-flexgps/Sensors/`.
- `Sensors::AtmelGpsUpdate` (`0x08056de0`-`0x080593c0`): the constructors, `waitString` and `send`/`command`
  are in C++ (`src/vdev-flexgps/Sensors/AtmelGpsUpdate*.cpp`); `start`, `getProgress`, `waitBytes`, `writeBlock`
  and the state machine `run` stay asm (Parked). The adapter models the class as `GpsUpdater` in `navlibs.h` and
  binds its C1 constructor by an `export` line; the C constructors reference the vtable (`0x08089158`, in the asm
  run's `.rodata` with the typeinfo `0x0808916c`, base `GpsUpdate` typeinfo `0x08086340`, and the `UPD:` strings
  `0x08089194`-`0x08089534`) by an `export` line too. Once `start` (the key function) is in C, the
  `0x08056de0` object takes `.rodata=08089158` and the vtable export goes. The whole unit must end up in one
  object: `run` inlines `send`, `command` and `waitString`/`waitBytes`.
- `ubxFrame.cpp` (`ubxChecksum`, `ubxFrameOk`, `ubxPack`, `ubxPackPoll`, `0x08054400`-`0x08054680`) is built
  `-fno-unit-at-a-time` like `GpsConfigurator.cpp`. `UbxFrame` has the checksum bytes at +6/+7 and a 256-byte payload.
- `GpsConfigurator.cpp` is a whole unit built `-fno-unit-at-a-time` (functions in definition order, its non-virtual
  `poll`/`ubxReceived` between `setMessageList` and the other virtuals).
- `GpsUblox.cpp` and `GpsUBloxConfig.cpp` are whole units. `navlibs.h` declares the message classes in
  `UbxCreator::create`'s case order (linkonce text order); `getName` is defined in vtable order. The CFG case order
  in `create` is one that reproduces regrename's register cycle, not necessarily the original's. The asserts take
  their `__FILE__`/`__LINE__` from `#line`.
- libc: every member builds from source.

## Parked

- `Sensors::AtmelGpsUpdate` drafts are in `src/vdev-flexgps/park/AtmelGpsUpdate.cpp` (the whole unit, not built;
  the matched members are the committed ones).
  - `start` (`0x08056f20`), 7 of 96: the stores after the print in the order `m_loader`, `m_loaderLen`, `m_state`,
    `m_fw`, `m_result`, `m_pos`, `m_fwLen`, `m_lastPos` and the chunk minimum as `n = 1024; if (m_txSize - 12 < n)
    n = m_txSize - 12;`. Left: sched2 puts the `m_lastPos` store after the `+28`/`+16` stores ahead of the
    `getTxBuffSize` call. A sweep over all 40320 orders of the eight stores found nothing better; the `if (n >
    1024)` form is 17.
  - `getProgress` (`0x08056fe0`), 10 of 32 with `if (m_state == 0 || m_fwLen == 0) return 0; return m_pos * 100 /
    m_fwLen;`: only registers (the original has the result and call address in r7, `this + 64` in r3, `m_pos`
    in r2). Tried a `p` local (25), nested ifs and ternaries.
  - `waitBytes` (`0x080570a0`), 10 of 64 with the deadline in a local stored last: sched2 order of the last three
    stores. Tried every order of those stores (best 14), `waitString` inlined plus the count, and if/else for the
    deadline (32).
  - `writeBlock` (`0x08057280`, 1.4 KB), 210 of 736: erase, write and magic paths in that order, `n + 12 <= left`
    with the NOWRITE print in the else, the magic checksum loop over `unsigned int i`. Left: register allocation
    (the loop index in r13 vs ours r11, `m_dbg` in r2 vs r4) and 32 bytes less code. Tried the write path ahead of
    the magic one, and the percentage computed ahead of the `m_dbg` test.
  - `run` (`0x08057820`, the 26-state machine), 2628 of 3488: same size and case contents; all `send`s inline only
    with unit-at-a-time. The original's frame is 128 with every array and char local in its own slot; ours is 100
    because the block-scoped arrays of different cases share temp slots. `sendByte(const char &)` puts the byte
    temporaries in the late slot group interleaved with `command(int)`'s and `sendInt`'s address-taken ints, in the
    original's order (`92`-`124`). `const` arrays change nothing for the sharing.
- NavLibs Util drafts are in `src/vdev-flexgps/park/navlibs-util.cpp` (not built).
- `0x0805a920` (Util bit stream read of `n` bits, 7 per character from `%`), 46 of 144: block layout matches with
  `for (;;) { if (have >= n) break; ... }` (a `while` duplicates the test and hoists `s->p`) and
  `s->nbits = have + 7; have = s->nbits;`; the draft's order (`s->p++` first at the end of the body) puts `have`
  in the original's r7. Left: `shift` and `s->p` swap r3/r0, and the constants 36/127 swap r8/r9. A sweep over the
  orders of the refill block, the body's tail and the final stores (1584 builds) found nothing better; also tried
  the declaration orders, `unsigned`/`int` types, a `p` local, `c <= 36` and one `||` range test.

- Harman C drafts of the parked functions below are in `src/vdev-flexgps/park/` (not built).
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
- `FUN_08046b00` (RX task, `park/FlexGPS_RxTask.c`), 4 of 864: inlines a static copy of
  `FlexGPS_GPS_TestStoergenRxModifiz` (`s_08080b10`.. literals, its NULL test folded away); the 55-byte clamp is
  `if (n > 54) len = 55; else len = n;` with `short len` (a `?:` or `len = n; if (...)` compares against 55). Left:
  in both copies of `sioCnt += n; sioSinceTel += n;` the original loads `sioCnt` before `n` and gives
  `sioSinceTel` r7; ours reuses r1, so sched2 loads `n` first. Tried the `+=`, `x = x + n`, `n + x`, cast, swapped
  and `-= -n` forms, a `struct FlexGPS *` local, `k = n` and temporaries (these renumber pseudos and move registers
  all over), and the adds duplicated into both arms of the blocked-flag `if`.
- `FUN_08042940` (version query, `park/FlexGPS_GPS_VersionenAbfragen.c`), 131 of 448: inlines static
  `getCoreVersion`, the version request (`s_080804d4`) and the UBX config read (`s_080804f8`); `int v` with
  `if (v < 0) print; else {...} return ret;`, the `x7c == -2` arm first, the cfgVersion/`strncpy` tail duplicated
  with `else if (cfgUser == 1)`, and a 148-byte struct copy from `x78` (`__movstr_i4_odd`). Left: the original
  stores the mode-6 zero fields from the spilled `ret` (cse across the join); a forced `ret` gives 97. Tried one
  shared cfg tail (157), `ret = 0` at the join, arm-order and statement-swap sweeps.
- `FUN_080433a0` (`FlexGPS_Telegramm_observe`, `park/FlexGPS_Telegramm_observe.c`), 660 of 880: commands 0/3/4 and
  the periodic check over statics `d_0808e4b0`-`d_0808e504`, an inline static `FlexGPS_Timestamp`, `if (mode == 6)
  ObsDiff = 0; else ObsDiff = diff;`, elapsed computed after the `nmeaDiff`/`ubxDiff` stores. Left: the original
  keeps two copies of the `g_FlexGPS + 64` anchor (r13/r11). Tried other mode-6 store forms (673) and a
  statement-swap sweep.
- `FUN_08043b80` (`FlexGPS_Reset`, `park/FlexGPS_Reset.c`), 653 of 1136: the sim-reset tag, the hot/cold start
  messages (`d_08080bf6`/`d_08080bfa`) and the PPLMG writes inline over one `buf[256]`, a separate `w` for the write
  results, `n` as the FIONREAD target, `return ret == 0 ? 0 : -1;`. Left: callee-saved register choices from the
  first call on. Tried static helpers per message (737), a `switch` on the reset kind (764) and a swap sweep.
- `FUN_08047700` (config file reader, `park/FlexGPS_ReadConfigFile.c`), 388 of 496: decodes into
  `d_08092c4c {buf, ok, len}` with the seed `d_0808d6d8`. Left: the original keeps `c` live in r13 and returns it
  sign-extended; ours const-propagates it. Tried `int c`, the `(r & 0xff0000) >> 16` mask and `c` initialisations.
- `FUN_08047ae0` (`initFlexGPS`, `park/initFlexGPS.c`), 537 of 768: `(fd, setBootMode, resetCb, x160, cfg)`, the
  state-reset block duplicated for mode 6 (`verX20 = 1`) and the rest (`verX20 = 2`), thread errors through
  `s_08081820`/`s_08081854`/`s_08081894`. Tried a static helper for the duplicated block and a swap sweep (its gains
  all reorder calls or stores).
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
