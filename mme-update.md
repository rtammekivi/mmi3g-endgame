# mme-update

Harman's MME database updater client (`usr/bin/mme-update`, vdev-medialaunch's project and `PLABEL`), behind the
asm-first link (ld 2.16.1, `hashorder split`). The Harman code is C (`layout/mme-update.cobjects`, GCC 3.4.4 `-O0
-fomit-frame-pointer`); left in asm are QNX's qdb client code, libgcc and slog.

- Link: `crt1 crti crtbegin <units> libc.so.2 <units> crtend crtn`. The crt objects are the 6.3.0 ones, without
  `SHARED=1` (crtbegin's `.fini` is 68 bytes, `.data` 4). libgcc (`__sdivsi3_i4` to `__udivsi3_i4`,
  `0x08047a40`-`0x080481d0`, with `__divdi3_i4`/`__udivdi3_i4`/`__udivmoddi4`) is in the units. Behind `libc.so.2`
  (`@LIBS`) comes a slog that is neither SDK copy (`0x080481e0`-`0x08048600`, `"/dev/slog"` at `0x080491e4`,
  `_slogfd` at `0x0804a2e0`, its mutex in `.bss` at `0x0804a474`), kept as asm; `export` lines name its `slogf`,
  `slogi`, `slogb` and `vslogf` for the C.
- `qnx_info.py --data-paddr --fill-bss`; `QNX_usage` has no final newline (`--no-final-newline`).
- qdb client (`0x08043f00`-`0x08047a40`, `.rodata` from `0x08048e04`): `qdb_connect` (`0x080440a0`),
  `qdb_statement` (`0x08044560`), result printing (`Rows: %d  Cols`, the HTML table) and SQLite's `printf.c`
  (`%q`, `0123456789ABCDEF...`). QNX's 2.95 `-O2` library style: 32-byte aligned functions, `nop`-filled
  `.align 5` after `bra`, `r14` frame pointer under `alloca`. No source; the Harman code calls it by `export` names.
- The `.bss` variables are still the asm's (`__asm__("d_<address>")` in `mme-update.h`): statics and
  zero-initialized ones from `0x0804a458`, the commons after slog's mutex from `0x0804a47c` (`progname`, the
  link limits, `link_map`, `db`, `fd`, the symlink list head at `0x0804a4a8`).
