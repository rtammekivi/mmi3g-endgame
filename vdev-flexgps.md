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
| QNX Dinkumware libcpp, no-exceptions build (`delop`, `newop`, `throw`, `gccex`) | `0x0804e360`-`0x0804e720` | `src/libcpp` with `$GCC_3_3_QNX` `-fno-exceptions -D_NO_EX` (`-libcpp`) |
| NavLibs Sensors 4.14.0 (C++) | `0x0804e720`-`0x08059420` | asm |
| NavLibs Util 1.40.4 (C++): the string parser (`navlibs-util/parser.cpp`) | `0x08059420`-`0x080597e0` | Harman's flags as C++ |
| NavLibs Util 1.40.4, the rest | `0x080597e0`-`0x0805adc0` | asm |
| libsupc++ (PIC), cp-demangle, eh_type | `0x0805adc0`-`0x08062d00` | asm |
| libgcc `lib1funcs` (`movstr_i4`, `sdivsi3_i4`, `set_fpscr`, `udivsi3_i4`) | `0x08062d00`-`0x08062d80`, `0x08063fe0` | the SDK's `lib1funcs-3.4.s` (`lib1funcs:<L_name>`, `--no-pad-sections`) |
| libgcc `divdi.c` (`__divdi3_i4`, `__udivdi3_i4`) | `0x08062d80`-`0x08062e20` | QNX's 3.3 branch `config/sh/divdi.c` with `$GCC_3_4_4_SJLJ` `-O2 -fno-delayed-branch` (`-divdi`) |
| GCC 3.4.4 `unwind-sjlj.c` (non-PIC) | `0x08062e20`-`0x08063960` | `$GCC_3_4_4_SJLJ` with srv-drvflsh's runtime flags (`-gccrt`) |
| QNX libc.a members | `0x08062d80`-`0x0807f4a0` | `$OPENQNX` `lib/c` with `$GCC_2_95_3` `-O2 -fno-delayed-branch -msmallpools` (`-libc` in the cobjects list; `-patch=<name>` applies `patches/openqnx/<name>.patch` to a copy) and kernel-call stubs from `mkkercalls` (`kercall:<name>`), the rest asm |

- Sections (`layout/vdev-flexgps.link`): `.init .text .fini .rodata`, then the data segment
  `.gcc_except_table .ctors .dtors .jcr .data .got .bss`. The GOT (`0x0808e438`, 0x64 bytes) is the static link's
  for the PIC runtime objects; `.bss` is 8-aligned (`align .bss 3`).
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

## Open

- Harman C still in asm: the large functions (`FlexGPS_Manager` at `0x08044ca0`, main at `0x0804d3a0`,
  `FlexGPS_NMEA_HandleTXT` at `0x080407e0`, the UBX receive at `0x08041ee0`, the devctl handler at `0x0804a9e0`,
  the read handler at `0x0804baa0`, the queue at `0x08049480`-`0x0804a1e0`, the hex dump at `0x0804a1e0`), the
  sysregs pin helpers (`0x0804be40`, `0x0804c2c0`-`0x0804c720`), option parsing (`0x0804c720`) and ldc
  (`0x0804d160`).
- Harman C++ adapters for NavLibs (`0x080480e0`-`0x08049400`, typeinfo names `CFlexGpsUpdaterDebug`,
  `GpsConfiguratorAdapter_drvd`, `GpsStreamDecoderAdapter_drvd`).
- NavLibs Sensors: asm. NavLibs Util (`0x08059420`-`0x0805adc0`, no RTTI; `version.cpp` at `0x0805acc0`) uses the
  Harman flags; Ghidra misses the parser's default constructor pair at `0x08059760`/`0x08059780`.
- libsupc++ (PIC, `0x0805adc0`-`0x08062d00`: eh_personality, eh_terminate, eh_throw, pure, tinfo, eh_alloc, eh_catch,
  eh_exception, eh_globals, vterminate, cp-demangle, eh_type). srv-drvflsh's runtime recipe (`layout/srv-drvflsh.runtime`)
  gives eh_personality, eh_throw, pure, eh_alloc, eh_globals, vterminate, cp-demangle and eh_type identical at these
  addresses. The other four lack functions nothing references (`set_terminate`, `set_unexpected`,
  `uncaught_exception`, the `bad_cast`/`bad_typeid` destructors and more of tinfo, most of eh_exception), as if built
  with `-ffunction-sections` and linked with `--gc-sections`; `-ffunction-sections` matches the remaining functions.
  The GOT (`0x0808e438`, 22 slots) belongs to these objects only and asm reaches its slots by raw offset, so the
  group moves to C in one step, with ld laying out the GOT (drop its `section` line) and the unused function
  sections and their vtables removed from the four objects.
- `__udivmoddi4` (`0x08063960`, 0x680 bytes): QNX's 3.3-branch `libgcc2.c` with `$GCC_3_4_4_SJLJ` comes out 0x600,
  with `$GCC_3_3_QNX` 0x520. GCC 3.4.4's own `libgcc2.c` needs a `tm.h` shim that includes `config/sh/sh.h` and the
  rest (`auto-host.h`, `BITS_PER_UNIT`); not tried further.
- libc members still in asm differ from openQNX's 6.4 source (only `nanosleep` is backported so far):
  malloc and the pthread, stdio (`_Printf`, `_Fspos`, ...) and string
  routines (`memcpy`, `strcpy`), `div` (its unreferenced `fixneg` word in `.rodata` not yet placed), `ioctl` (`-O1` in libc's `common.mk`), and the stubs `atomic_*` (6.3.2 has no
  `mov.li` path). The members at `0x08064020`-`0x08064280` take a third argument from two wrappers.

## Parked

- `0x080597e0` (Util parser `skipDelims`), 39 of 48 halfwords: the original tests `found` in the compare's delay
  slot and leaves the inner loop on `found` before testing the next delimiter, and keeps the byte in `r3` across the
  outer loop. Tried a `while` with `&& !found`, `for` with `break`, a `char c` local, a `do`/`while` on `m_skip` and a
  `bool` assignment.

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
