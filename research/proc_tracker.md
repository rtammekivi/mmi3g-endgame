# proc_tracker

The thread tracker over direct serial output (`usr/bin/proc_tracker`, `TOOLBOX_VERSION=T08.08`, `osp-trc`
toolbox: GCC 3.4.4 `-O2` with the frame pointer), SH4 against libecpp-ne, 16 functions behind the asm-first link
(ld 2.16.1, `hashorder split`), thogs' recipe without a slog.

- Link: `crt1 crti crtbegin <units> libecpp-ne.so.4 <libgcc units> libc.so.2 crtend crtn`, crt objects with
  `SHARED=1`; libgcc (`__sdivsi3_i4`, `__set_fpscr`, the `di` divisions with `__clz_tab`, `__udivsi3_i4`)
  behind libecpp-ne (`@ECPP`).
- usemsg'd headers: `qnx_info.py --usemsg --note-size 0x5c`, and `--usage-raw` (`QNX_usage` alignment 0).
