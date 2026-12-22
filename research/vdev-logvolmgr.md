# vdev-logvolmgr

Harman's logical volume manager (`usr/bin/vdev-logvolmgr`): serves `/dev/lvm` and `/mnt/lvm`, installs, checks and
mounts the navigation database packages. `make vdev-logvolmgr` links firmware asm with the C objects of
`layout/vdev-logvolmgr.cobjects`.

## Build facts

- Link: ld 2.16.1, `hashorder split`; libgcc's objects sit between `libsocket.so.2` and `libc.so.2` (`@SOCKET`,
  `@LIBC`), QNX's static slog behind `libc.so.2`.
- Harman's C is GCC 3.4.4 `-O3 -fno-regmove -fomit-frame-pointer` (`lvmflags` in `src/vdev-logvolmgr/build.sh`). Without
  `-fno-regmove`, functions of any size keep a wrong copy or two (`mov r9,r3; add #21,r3` against `add #21,r9`).
- `layout/vdev-logvolmgr.cobjects` holds `split` lines: one source per original file, one object per function, so
  `-O3` inlines static helpers as the original did. A function gets its address from its `__asm__("FUN_<address>")`
  declaration; one without an address is compiled but dropped.
- Every function starts on 32 bytes; `layout/vdev-logvolmgr.bodies` has the real starts (Ghidra had put many behind
  their first pool load).
- `LVM_TRACE(level, line, ...)` is the original's debug macro with its source line; `__FUNCTION__` gives the names.
  `lvm_loglevel` is an enum: its load moves over `int` stores, which an `unsigned` would not.
- `LVM_BADPTR` compares with `NULL` and `-1`.
