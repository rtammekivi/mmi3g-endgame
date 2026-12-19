# if-test

The conditional command runner (`usr/bin/if-test`: runs a command when board, PCI device, flash size, file or DIP
switch tests pass, with `$IP`/`$SERVER` substituted), SH4A against libsocket and libc, 19 functions behind the
asm-first link (ld 2.15, `hashorder split`).

- Link: `crti crt1 crtbegin align.o <units> libsocket.so.2 <libgcc units> libc.so.2 crtend crtn`, crt objects with
  `SHARED=1`, no slog; libgcc (`__sdivsi3_i4`, `__udivsi3_i4`, `__set_fpscr`) between libsocket and libc
  (`@SOCK`/`@LIBC`), `align .text 5` for `main` on a 32-byte boundary.
- libsocket's versioned `getifaddrs`, `freeifaddrs` and `inet_ntoa_r` come from the soshdr stub's `.gnu.version_d`.
- Header: `qnx_info.py --e-flags 0x11`.
