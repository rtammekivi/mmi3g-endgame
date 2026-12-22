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
- `ioDevctl` `FUN_0804a920`: `iofunc_devctl_default`, then on/off (`0x503`, `0x504`) on channel 0, nothing on 1 and 0xff,
  `0x40010501`, `0x80010502`, `0x40040505`, `0x40040506`, `0x80010507` on the rest. Code is the same, the blocks are laid
  out differently: theirs falls from the channel 0 compares into the shared `return ENOSYS`, ours starts that trace
  elsewhere (171 halfwords). The zero stored in `ret_val` stays in a register, so it is a variable set more than once
  (the `iofunc_devctl_default` status reused). Ruled out: if-chain for `0x503`/`0x504`, an error variable tested once
  after the switch, nested guards.
- `ioRead` `FUN_0804a380`: 39 halfwords, r8 and r10 (`client`, `ctp`) swapped, and the watchdog arm copies `ctp` to a new
  register before adding 64. Ruled out: `min` inline, an if for the clamp, `queueIsEmpty ||` inverted.
- `clientDestroy` `FUN_0804a0a0`: remove from the client list, drop the reader, `flowUpdate`, `handlerWake(0)` for ids 2 to
  0xfe while on, free. Block layout around `commIsOn`: a `switch (id)` with empty cases 0, 1 and 0xff gives their
  layout but three compares instead of their `id - 2 > 0xfc`; the range test as an `if` gives the compare but moves the
  call out of line.
- `resmgrRun` `FUN_08049640`: theirs keeps `&stats` in r13 from the first time stamp on, ours reloads it, which shifts the
  callee-saved registers (171 halfwords). Ruled out: a `stats_t *` local, inline helpers taking `&stats` or a field.
- `scriptRun` `FUN_0804b0a0`: `fopen`, a `do` loop over `fgets` and `scriptExecute` while `state` is 1, `fclose`, `file = NULL`,
  `state = 3`, a trace at each end. 5 halfwords: theirs loads `trace` before the zero for `file`, ours after. Ruled out:
  other loop forms, an inline close helper, the two stores swapped.
- `pulseReceive` `FUN_0804ca40`: `TimerTimeout` when `ms` is not 0, `MsgReceivePulse`, `ETIMEDOUT` and `EINTR` returned
  silently as an if/else-if chain, else `EINTR` for a pulse of one of the thread's own events. 7 halfwords: theirs tests
  `ms` after the time-out and `sigev_notify` stores, ours before the multiply. Ruled out: other tests of `ms` or `timeout`,
  store order, `SIGEV_UNBLOCK_INIT`, a `do {} while (0)` around the stores.
- `handlerWake` `FUN_08046fc0`: for 0 sets the flow flag (`atomic_set`) and wakes when it was clear, else counts `pending` up under
  its mutex and wakes when `pending` was 0 or `idle` was 1 (`idle` cleared in both arms). `if ((flags & 1) == 0) {...; wake = 1;}
  else wake = 0;` gives their first half. In the second half theirs keeps `wake = 0` (r9) apart from the zero stored in
  `idle` (r1), ours stores `wake`'s register, 28 halfwords. Ruled out: `wake` as char, `idle` volatile, `wake = 0` in the last
  else, one shared arm, inline helpers.
- `ipcSignal` `FUN_08047680`: looks the name up in `signals`, warns, `ipcExit(0)` unless `SIGBUS`/`SIGSEGV`, else `SIG_DFL` and
  `handlerExit`. 7 halfwords, only the scratch register of the first trace's shift count (theirs r0, ours r2). Ruled out:
  switch, early return, other loop forms, an inline name lookup.
