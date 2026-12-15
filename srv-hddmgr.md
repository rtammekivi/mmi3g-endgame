# srv-hddmgr

The hard-drive resource manager (`usr/bin/srv-hddmgr`): intercepts the HDD paths, mounts and checks the partitions,
and parks or detaches the drive by temperature, height and SMART state. C, built on Windows
(`Q:\\platform\qnxapp\collect\srv-hddmgr\src\...`). `make srv-hddmgr` links firmware asm with the C objects of
`layout/srv-hddmgr.cobjects`.

## Build facts

- Link order (from `.dynstr`): `crt1 crti crtbegin`, every Harman object (`0x804319c`-`0x8051180`), `libsocket.so.2
  libecpp-ne.so.4` (nothing imported from it: a C++ driver link), libgcc (`lib1funcs-3.4.s` `movstr_i4`,
  `sdivsi3_i4`, `udivsi3_i4`, `set_fpscr`, as ndr), `libc.so.2`, libc.a's `slog.o` (`slog-1.17-nopic`), `crtend
  crtn`.
- `pthread_cond_destroy` is in `.dynsym` without any relocation: `namepos` gives it its `.dynstr` place.
- `QNX_usage` holds Windows-1252 dashes (`0x96`): `srv-hddmgr.use` is its bytes, packed with `qnx_info.py
  --usage-raw`.
- Harman's C is GCC 3.4.4 `-Os -fno-omit-frame-pointer -fno-strict-aliasing -fno-unit-at-a-time
  -fno-crossjumping` (the `hddflags` default in `src/srv-hddmgr/build.sh`): functions in source order, `va_list`
  copies through `memcpy`, without strict aliasing the `va_start` stores wait for the register save area, and
  IoInit's identical `return errno` blocks stay apart. Functions carry their address as
  `__asm__("FUN_<address>")` in `hddmgr.h`.
- `layout/srv-hddmgr.cobjects` `split` lines compile one object per function (as ndr), so C functions can sit
  between asm ones. `main` is an export: `splitfuncs.py` names a split function after the export at its address.
  `namepos` must point at a function still in asm.

## Parked

- `hddMgrRcvidListCheckRemove` (`0x8043e18`), `hddMgrRcvidListMark` (`0x8043ee4`), `hddMgrRcvidListCleanup`
  (`0x8043fa8`): the logic matches, but register allocation doesn't. CheckRemove: the original keeps `rcvid`/`id`/`flags` in
  `r12`/`r11`/`r13` with no stack slot and `prev` in `r8`; mine spills one local (54 of 100 words differ with
  `prev = NULL` after the lock). Mark: the original counts in `r6` and keeps the last flags in `r12`, while mine counts
  in `r9` and starts with `mov r4,r8`. Cleanup: the same kind of register difference.
