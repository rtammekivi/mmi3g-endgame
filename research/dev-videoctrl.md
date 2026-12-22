# dev-videoctrl

Harman's video input resource manager (`usr/bin/dev-videoctrl`, `PLABEL` `PL_qnx_dev-videoctrl_08152A`, QNX 6.3.2
PSP3), GCC 3.4.4 SH4A C against libgf.so.1, 24 functions behind the asm-first link (ld 2.16.1, `hashorder split`),
videotest's recipe with `--isa=sh4a`.

- Link: `align.o crt1 crti crtbegin <units> libgf.so.1 libc.so.2 crtend crtn`, crt objects with `SHARED=1`. No
  static slog or libgcc: `vslogf`/`slogi`/`slogb`, `__set_fpscr` and `__movstr_i4_*` come from libgf.so.1.
- `.text` starts 32-aligned (`_btext` `0x08041760`, the PLT ends before it): `align .text 5` in
  `units/align.o`, linked first.
- `qnx_info.py --fill-bss --data-paddr`.
- C flags: `-O2 -fomit-frame-pointer -fno-regmove -m4a` (`build.sh` default), functions and loops 32-aligned. The log unit is readsmart's `hblog.c`.
