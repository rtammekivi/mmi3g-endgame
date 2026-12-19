# dev-nvram

Harman's NVRAM resource manager (`usr/bin/dev-nvram`, `PLABEL` `PL_qnx_dev-nvram_07225A`, QNX 6.3.2 PSP2b),
GCC 3.4.4 SH4A C, 30 functions behind the asm-first link (ld 2.15, old layout, `hashorder split`).

- Link: `crti crt1 crtbegin align.o <units> libc.so.2 slog-1.17-nopic crtend crtn`, crt objects with `SHARED=1`;
  libgcc (`__set_fpscr`, the `di` divisions, `__udivsi3_i4`) is in the units.
- `.rodata` is 8-aligned (`0x08045350`, after `.fini` ends at `0x0804534c`): `align .rodata 3` in `units/align.o`,
  linked ahead of the units.
- `e_flags` 0x11 (sh4a-nofpu): assembled `--isa=sh4a`, written by `qnx_info.py --e-flags`.
- The data segment carries its `.bss` and keeps its physical address: `qnx_info.py --fill-bss --data-paddr`.
