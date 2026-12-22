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

- `ioDevctl` `FUN_0804a920`: `iofunc_devctl_default`, then on/off (`0x503`, `0x504`) on channel 0, nothing on 1 and 0xff,
  `0x40010501`, `0x80010502`, `0x40040505`, `0x40040506`, `0x80010507` on the rest. Code is the same, the blocks are laid
  out differently: theirs falls from the channel 0 compares into the shared `return ENOSYS`, ours starts that trace
  elsewhere (171 halfwords). The zero stored in `ret_val` stays in a register, so it is a variable set more than once
  (the `iofunc_devctl_default` status reused). Ruled out: if-chain for `0x503`/`0x504`, an error variable tested once
  after the switch, nested guards.
- `clientDestroy` `FUN_0804a0a0`: remove from the client list, drop the reader, `flowUpdate`, `handlerWake(0)` for ids 2 to
  0xfe while on, free. Block layout around `commIsOn`: a `switch (id)` with empty cases 0, 1 and 0xff gives their
  layout but three compares instead of their `id - 2 > 0xfc`; the range test as an `if` gives the compare but moves the
  call out of line.
- `ipcSignal` `FUN_08047680`: looks the name up in `signals`, warns, `ipcExit(0)` unless `SIGBUS`/`SIGSEGV`, else `SIG_DFL` and
  `handlerExit`. 7 halfwords, only the scratch register of the first trace's shift count (theirs r0, ours r2; the second
  trace's is r2 in both). The count is a reload register, handed out round-robin over the function's spill registers:
  theirs has r0 among them, ours only r2 (`Using reg` lines of `-dg`), so some insn after the first shift needed an r0
  reload that left no code behind. Ruled out: switch, early return, other loop forms (pointer walk, `int` index), an
  inline name lookup, the `signal` result in a variable or as `int`, `unsigned id`, `char *name`, the arms swapped, a
  one-pass loop around the tail, another function ahead of it in the file.
