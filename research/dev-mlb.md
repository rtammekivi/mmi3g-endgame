# dev-mlb

Harman's MLB resource manager (`usr/bin/dev-mlb`, `PLABEL` `PL_qnx_dev-mlb_08165A`), GCC 3.4.4 SH4A C, 144 functions
behind the asm-first link (ld 2.16.1, `hashorder split`). `src/devn-mlb` is the network driver, a separate binary.

- SH4A build (`e_flags` 0xc): every object is assembled with `--isa=sh4a`, C goes through `-m4a`.
- Link: `crt1 crti crtbegin <units> align.o <units> libc.so.2 slog-1.17-nopic crtend crtn`, crt objects with
  `SHARED=1`; libgcc is in the units.
- `.bss` is 8-aligned (`__bss_start` `0x08050764`, the copies from `0x08050768`) but ends off an 8-byte boundary:
  `units/align.o` (`align .bss 3`) goes in at `0x08050780` as `object @ALIGN`.
- `qnx_info.py --usage` (a `#ifdef __USAGE` file), no `--data-paddr`, no `--fill-bss`.
- C is `-m4a -O2 -fomit-frame-pointer -fno-regmove`. The binary is whole translation units, each with its own strings
  and with its uncalled functions, so a file goes in as one `layout/dev-mlb.cobjects` line. `mutex.c`, `thread.c` and
  `trace.c` are `src/devn-mlb`'s, as are the headers.
- Every application unit is in C. libgcc is from `0x0804c9a0`.
- `fpgaAttach` tests `addr == MAP_FAILED`, not `*addr`: a bug of the original.
