# dev-adjmanager

Harman's adjust data resource manager (`usr/bin/dev-adjmanager`, `PLABEL` `PL_qnx_dev-adjmanager_08182A`, QNX
6.3.2 PSP3), GCC 3.4.4 SH4 C, 24 functions behind the asm-first link (ld 2.16.1, `hashorder split`), dev-ipc's
recipe with `-m4` and `--isa=sh4` (`e_flags` 0x9).

- Link: `crt1 crti crtbegin align.o <units> libc.so.2 slog-1.17-nopic crtend crtn`, crt objects with `SHARED=1`;
  libgcc is in the units.
- `.bss` is 8-aligned (`__bss_start` `0x0804b4f4`, the copies from `0x0804b4f8`) and ends off an 8-byte
  boundary: `units/align.o` (`align .bss 3`) is linked ahead of the units.
- `qnx_info.py --fill-bss --data-paddr --crlf` (`QNX_usage` written on Windows).
