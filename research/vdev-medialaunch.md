# vdev-medialaunch

Harman's USB media device launcher (`usr/bin/vdev-medialaunch`, `PLABEL` `PL_qnx_vdev-medialaunch_08371A`), 98
functions behind the asm-first link (ld 2.16.1, `hashorder split`).

- SH4A build (`e_flags` 0xc): every object is assembled with `--isa=sh4a`, C goes through `-m4a`.
- Link: `crt1 crti crtbegin <units> libusbdi.so.2 libsocket.so.2 libgcc.a libc.so.2 slog crtend crtn`, the crt
  objects with `SHARED=1`. libgcc (`__sdivsi3_i4`, `__set_fpscr`) is a real archive behind libsocket; the slog is the
  SDK's `slog-1.17-nopic`.
- `qnx_info.py --data-paddr --fill-bss`.
