# thogs

SPOT group's top CPU thread monitor (`usr/bin/thogs`, `TOOLBOX_VERSION=T08.11`), GCC 3.4.4 SH4 C++ against
libecpp-ne, 73 functions behind the asm-first link (ld 2.16.1, `hashorder split`).

- Link: `crt1 crti crtbegin <units> libecpp-ne.so.4 <libgcc units> libc.so.2 slog-1.17-nopic crtend crtn`, crt
  objects with `SHARED=1`. libgcc (`__sdivsi3_i4`, `__set_fpscr`, `__floatdisf`, the `di` divisions with
  `__clz_tab`, `__udivsi3_i4`) sits behind libecpp-ne (`@ECPP`), as in srv-starter-QNX: its `__sdivsi3_i4` is
  in libecpp-ne's `.dynstr` block.
