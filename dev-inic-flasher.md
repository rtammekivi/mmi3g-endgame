# dev-inic-flasher

Harman's INIC flash resource manager (`usr/bin/dev-inic-flasher`, 6.3.0 SP2, GCC 2.95.3), 58 functions behind the
asm-first link (ld 2.15, `hashorder split`), inic-flasher's crt recipe.

- Link: `crti crt1 crtbegin <units> libc.so.2 slog-nopic <units> crtend crtn`. libgcc (`__sdivsi3_i4`,
  `__set_fpscr`) is in the units; the units after slog are only commons (`.bss` `0x08048610`-`0x080486e8`).
- slog is assembled `--no-pad-sections`: the text segment ends at `"/dev/slog"`'s NUL.
- libc is soshdr'd from the firmware copy, whose `.dynsym` order the link-time libc shared.
- `qnx_info.py --pack`, `QNX_usage` through `--usage` (section alignment 1).
