# PrintTime

The boot-time stamp logger (`usr/bin/PrintTime`, sends `PT <label> <time>` lines to slog): a static SH4 executable with
QNX's libc linked in, 242 functions behind the asm-first link (ld 2.15, `hashorder split`). Harman's only function is
`main` (`src/PrintTime/main.c`, GCC 3.4.4 `-O0 -fno-builtin`); `_start`, libgcc and the static libc stay in asm.

- The `export` lines of `layout/PrintTime.link` name the libc functions `main` calls.
- Link: `ld -static -e 0x08040120 crti crtbegin <units> crtend crtn`, PIC crt objects with their note, no crt1
  (the entry is the first unit) and no slog.
- Header: `mkifs_strip.py --paddr 0x0d182000 --size 48996 --zero-rw-paddr --note-size 0x34`; the `PT_NOTE` is
  the note the final strip wrote over, at the first 4-byte boundary after the loaded data.
