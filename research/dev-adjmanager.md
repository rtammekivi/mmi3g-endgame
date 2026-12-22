# dev-adjmanager

Harman's adjust data resource manager (`usr/bin/dev-adjmanager`, `PLABEL` `PL_qnx_dev-adjmanager_08182A`, QNX
6.3.2 PSP3), GCC 3.4.4 SH4 C, 24 functions behind the asm-first link (ld 2.16.1, `hashorder split`), dev-ipc's
recipe with `-m4` and `--isa=sh4` (`e_flags` 0x9).

- Link: `crt1 crti crtbegin align.o <units> libc.so.2 slog-1.17-nopic crtend crtn`, crt objects with `SHARED=1`;
  libgcc is in the units.
- `.bss` is 8-aligned (`__bss_start` `0x0804b4f4`, the copies from `0x0804b4f8`) and ends off an 8-byte
  boundary: `units/align.o` (`align .bss 3`) is linked ahead of the units.
- `qnx_info.py --fill-bss --data-paddr --crlf` (`QNX_usage` written on Windows).
- C units: `-O2 -fomit-frame-pointer -fno-regmove -fno-crossjumping`. Without `-fno-crossjumping` the error paths
  share their epilogues, the firmware repeats them. One `split` line per source in `layout/dev-adjmanager.cobjects`.
- Two original sources by their trace strings: `dev-adjmanager.c` and `Flashio_iface.c`.

## Parked

- `devAdjGetInfo` `08044ca0`: 4 halfwords, the zero stored to `start`/`length` after the access mode is r1 before
  `verbose` is loaded, the firmware loads `&verbose` into r1 first and has the zero in r0. The access mode store goes
  through a pointer (an inlined setter taking `&accessMode`). Ruled out: arm orders, initialisers, struct/array/long
  locals, inlined zeroing.
- `bcGetAdjustInfo` `08042220`: 45 of 928 halfwords. The block search and the crc check are inlined helpers taking
  `&adjVars`, each with its own null check. The firmware reloads `status` from memory where the found-block paths join
  (`mov.l @(44,r11),r0`), gcse forwards the stored value here, which also moves the status constants between r0 and r1.
  Storing the unformatted block's `addrAct` through the global instead of the pointer is the nearest. Ruled out: every
  single pointer/global swap, a tail helper of its own, ternaries for the status, result variables.
- `flashRawIo` `08042ca0`: 1956 of 3008 halfwords (815 with registers masked), the block structure mostly agrees. It
  is one function, `(int dev, int function, unsigned arg0, unsigned arg1, unsigned arg2)` (`arg2` is an integer: its
  error blocks sit inline after the `== 0` tests; `flash.h` still declares `void *`). `switch` on the function code everywhere,
  `if`/`else if` on the data width in write and erase. The firmware's frame is 96 bytes, ours 92: it saves
  `&flashDst` on the stack across the `delay(50)` calls of the write loops, ours loads it again, and the
  displacements and many registers follow from that. Ruled out: wait loop forms, sharing of the counters, timeout and
  source pointers, types of `flashBase`/`flashDst`, store orders, `switch` for the width.

## Untried

- `08045700`, the devctl handler (about 2400 halfwords): it inlines the `DevAdj_*` functions.
