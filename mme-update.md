# mme-update

Harman's MME database updater client (`usr/bin/mme-update`, vdev-medialaunch's project and `PLABEL`), behind the
asm-first link (ld 2.16.1, `hashorder split`). The Harman code is C (`layout/mme-update.cobjects`, GCC 3.4.4 `-O0
-fomit-frame-pointer`); QNX's qdb client is mme-becker's `src/qdb`. Behind `libc.so.2` (`@LIBS`) comes
libc.a's slog from `$QNX_SLOG/slog.c` (2.95 `-O2 -fno-delayed-branch -msmallpools`, `-nopad`).

- Link: `crt1 crti crtbegin <units> libc.so.2 <units> crtend crtn`. The crt objects are the 6.3.0 ones, without
  `SHARED=1` (crtbegin's `.fini` is 68 bytes, `.data` 4). libgcc is GCC 3.4's: `lib1funcs-3.4` for
  `__sdivsi3_i4`, `__set_fpscr`, `__udivsi3_i4`, ndr's recipe for `divdi.c` and `libgcc2.c`'s `__udivmoddi4`/`__clz_tab`.
- `qnx_info.py --data-paddr --fill-bss`; `QNX_usage` has no final newline (`--no-final-newline`).
- The `.bss` variables are still the asm's (`__asm__("d_<address>")` in `mme-update.h`): statics and
  zero-initialized ones from `0x0804a458`, the commons after slog's mutex from `0x0804a47c` (`progname`, the
  link limits, `link_map`, `db`, `fd`, the symlink list head at `0x0804a4a8`).
