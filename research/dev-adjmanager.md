# dev-adjmanager

Harman's adjust data resource manager (`usr/bin/dev-adjmanager`, `PLABEL` `PL_qnx_dev-adjmanager_08182A`, QNX
6.3.2 PSP3), GCC 3.4.4 SH4 C, 24 functions behind the asm-first link (ld 2.16.1, `hashorder split`), dev-ipc's
recipe with `-m4` and `--isa=sh4` (`e_flags` 0x9).

- Link: `crt1 crti crtbegin align.o <units> libc.so.2 slog-1.17-nopic crtend crtn`, crt objects with `SHARED=1`;
  libgcc comes from `libgcc34:` lines.
- `.bss` is 8-aligned (`__bss_start` `0x0804b4f4`, the copies from `0x0804b4f8`) and ends off an 8-byte
  boundary: `units/align.o` (`align .bss 3`) is linked ahead of the units.
- `qnx_info.py --fill-bss --data-paddr --crlf` (`QNX_usage` written on Windows).
- C units: `-O2 -fomit-frame-pointer -fno-regmove -fno-crossjumping`. Without `-fno-crossjumping` the error paths
  share their epilogues, the firmware repeats them. One `split` line per source in `layout/dev-adjmanager.cobjects`.
- Two original sources by their trace strings: `dev-adjmanager.c` and `Flashio_iface.c`.

## Parked

- `flashRawIo` `08042ca0`: 1956 of 3008 halfwords (815 with registers masked), the block structure mostly agrees. It
  is one function, `(int dev, int function, unsigned arg0, unsigned arg1, unsigned arg2)` (`arg2` is an integer: its
  error blocks sit inline after the `== 0` tests; `flash.h` still declares `void *`). `switch` on the function code everywhere,
  `if`/`else if` on the data width in write and erase. The firmware's frame is 96 bytes, ours 92: in both 16-bit and
  32-bit write loops `06.cse`'s `cse_around_loop` creates duplicate pseudos for `&flashDst` and `&val16`/`&val32`,
  taking `r13`/`r14` and starving `&flashDst`'s GCSE pseudo of `r7` (which the firmware keeps in `r7` alongside
  `r6 = &flashBase` across all four direct loops, caller-saving both across `delay(50)` in the erase loops for the
  96-byte frame). Avoiding `cse_around_loop` (`while (retries < 3) { if (*DST == val) break; ... }` -> 1818/2976
  halfwords, first diff `+0x154`, or `unsigned char * volatile flashDst` -> 1854/3024, first diff `+0x146`) recovers
  the exact 96-byte frame, `r6`/`r7`, and the 32-bit erase loop, though the firmware's write loop still tests
  `*DST == val` before the loop and reloads `@r7`/`@r10` inside `if (i++ > 3000)`. Separately, in FFS `FLASH_WRITE`
  (`+0x4c4`) the firmware keeps `src = (unsigned char *)arg2` in `r9` into `fwrite`, whereas our `18.cse2` replaces
  `src` (4 refs) with `arg2` (9 refs) while keeping `dst` (18 refs) in `fread`. Ruled out: wait loop forms, sharing
  of the counters, timeout and source pointers, types of `flashBase`/`flashDst`, store orders, `switch` for the width.

