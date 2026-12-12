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
| Harman C++ adapters (`FlexGps_NavLibUpdaterAdapt.cpp`, `GpsNavLibAdapter_drvd.cpp`) | `0x080480e0`-`0x08049400` | the Harman C flags as C++ (SjLj exceptions, RTTI on), QNX C++ headers |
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
- The C++ adapters are two units. `navlibs.h` models the NavLibs classes they use: their asm functions by asm label,
  their constructors and the runtime (`operator new`, the SjLj unwinder, typeinfo vtables) by `export` lines. The
  linkonce vtables, typeinfos and inline functions each unit keeps have their addresses on its cobjects line.

## Open

- Harman C still in asm: the large functions (`FlexGPS_Manager` at `0x08044ca0`, main at `0x0804d3a0`,
  `FlexGPS_NMEA_HandleTXT` at `0x080407e0`, the UBX receive at `0x08041ee0`, the devctl handler at `0x0804a9e0`,
  the read handler at `0x0804baa0`, the queue at `0x08049480`-`0x0804a1e0`, the hex dump at `0x0804a1e0`), the
  sysregs pin helpers (`0x0804be40`, `0x0804c2c0`-`0x0804c720`), option parsing (`0x0804c720`) and ldc
  (`0x0804d160`).
- NavLibs Sensors/Util, libsupc++ (from `operator delete` at `0x0804e360`), libgcc, libc: all asm.
- NavLibs Sensors `GpsUblox.cpp`/`GpsUBloxConfig.cpp` (`0x0804e720`-`0x08056f20`: `GpsConfigurator`, `UbxGps`,
  `GpsStreamDecoder`, `UbxCreator` and the `Ubx*` message classes), except `nmeaChecksumOk` at `0x08054340`. They
  are the Harman C++ compiler and flags; a non-virtual function compiles alone, one file each under
  `src/vdev-flexgps/Sensors/`.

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
- `FUN_08054280` (NavLibs checksum of a string by protocol version: XOR from the second character, or a sum for
  versions 200-399), 35 of 96: the original keeps `!(ver > 9999 || type == 4)` in a register and zero-extends the
  character before the `xor`; ours keeps the flag itself and extends the result. Tried the flag inside the loop, as
  a local (negated or not), `short i` before the loop, and `while`/`for` loops.
