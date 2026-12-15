# snoopy

SPOT group's filesystem activity monitor (`usr/bin/snoopy`, `TOOLBOX_VERSION=T08.05`), GCC 3.4.4 SH4 C++ against
libecpp-ne, 60 functions behind the asm-first link (ld 2.16.1, `hashorder split`), thogs' recipe.

- Link: `crt1 crti crtbegin <units> libecpp-ne.so.4 <libgcc units> libc.so.2 slog-1.17-nopic crtend crtn`, crt
  objects with `SHARED=1`; libgcc (`__sdivsi3_i4`, `__set_fpscr`) behind libecpp-ne (`@ECPP`).
- `QNX_LABEL` holds a Windows path: single-quoted in `build.sh`.
