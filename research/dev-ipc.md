# dev-ipc

Harman's IPC resource manager (`usr/bin/dev-ipc`, `PLABEL` `PL_qnx_dev-ipc_08165A`), GCC 3.4.4 SH4A C, 173 functions
behind the asm-first link (ld 2.16.1, `hashorder split`).

- SH4A build (`e_flags` 0xc): every object is assembled with `--isa=sh4a`, C goes through `-m4a`.
- Link: `crt1 crti crtbegin <units> libc.so.2 slog-1.17-nopic crtend crtn align.o`, crt objects with `SHARED=1`;
  libgcc is in the units.
- `.bss` is 8-aligned (`__bss_start` `0x08051f5c`, the copies from `0x08051f60`): `align .bss 3` in `units/align.o`,
  linked last.
- `qnx_info.py --usage` (a `#ifdef __USAGE` file), no `--data-paddr`, no `--fill-bss`.
- C is GCC 3.4.4 `-m4a -O2 -fomit-frame-pointer -fno-regmove`, the build's default. `split <source>` lines in `layout/dev-ipc.cobjects`
  place each function of a file at the address in its `FUN_` name, so a module can be partly in C.

## Parked

- `fpgaAttach` `FUN_08042c60`: `ThreadCtl`, `pci_attach`, `pci_attach_device`, `mmap_device_memory`, one trace per error (4, 1, 2, 3; 6 for a
  NULL base). `BaseAddressSize[bar]` needs a read through a `volatile struct pci_dev_info *`: combine otherwise folds the
  address into the `movua.l` and leaves a plain `mov.l @(r0,r1)`. What differs is the place of the first trace's printf
  block (ours sits behind the attach trace, theirs before it), 141 halfwords. Ruled out: nested if/else, one error
  variable, integer compares, an inverted map or attach test.
