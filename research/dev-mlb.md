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
- Units not in C yet: main `0x080457c0`-`0x08046040`, resource manager `0x08047780`-`0x0804a880`. libgcc is from
  `0x0804c9a0`.
- `handler.c` starts at `txThread` while `rxThread`, the unit's first function, is asm: the two literals they share
  are pointed at the asm copy with `tools/extstr.py` in `build.sh`. Drop that when `rxThread` is in C.
- `fpga.c` has only the functions after `fpgaAttach`; its two statics are in the asm.
- `fpgaAttach` tests `addr == MAP_FAILED`, not `*addr`: a bug of the original.

## Parked

- `fpgaAttach` `0x080423e0`: 141 of 560 halfwords from `+0x74`, all from the order of the out-of-line blocks: the
  original has the "I/O privity" trace ahead of the "locate" one and the "map" trace ahead of the "locate" one. Ruled
  out: every early-return and nested-else combination, a `ret` variable, the comparison's types, an unsigned return.
  `BaseAddressSize[bar]` is read through a volatile cast there.
- `rxThread` `0x08043d60` (1744 halfwords; same calls and strings, frame `-60` or `-64` against `-56`). The original
  keeps two copies of `dev` in r13 (inner loop, tag, error traces) and r14 (enable, trigger count, "Error waiting");
  ours keeps one of them on the stack. Closest shape: `for (;;)` with `if (ret != 0) break;` after the wait and the
  "Error waiting" trace after the loop, the timeout leaving through a `goto` to the loop end, `size += 100` in the
  taken arm of `max_size <= size`. Ruled out: run and stop flags, `do` loops on `ret`, `msg == NULL` with `continue`,
  a variable for `tag & TAG_COUNT`, every order of the first/active tests.
