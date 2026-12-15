# PrintTime

The boot-time stamp printer (`usr/bin/PrintTime`, prints `PT <label> <time>` lines): a static SH4 executable with
QNX's libc linked in, 242 functions behind the asm-first link (ld 2.15, `hashorder split`). The Harman code is the
few functions at the start of `.text`; the rest is static libc and stays out of the conversion.

- Link: `ld -static -e 0x08040120 crti crtbegin <units> crtend crtn`, PIC crt objects with their note, no crt1
  (the entry is the first unit) and no slog.
- Header: `mkifs_strip.py --paddr 0x0d182000 --size 48996 --zero-rw-paddr --note-size 0x34`; the `PT_NOTE` is
  the note the final strip wrote over, at the first 4-byte boundary after the loaded data.
