# srv-hddmgr

The hard-drive resource manager (`usr/bin/srv-hddmgr`): intercepts the HDD paths, mounts and checks the partitions,
and parks or detaches the drive by temperature, height and SMART state. C, built on Windows
(`Q:\\platform\qnxapp\collect\srv-hddmgr\src\...`). `make srv-hddmgr hnav` links firmware asm with the C objects of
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
  -fno-crossjumping -fno-rerun-cse-after-loop` (the `hddflags` default in `src/srv-hddmgr/build.sh`): functions in
  source order, `va_list` copies through `memcpy`, without strict aliasing the `va_start` stores wait for the
  register save area, IoInit's identical `return errno` blocks stay apart, and Attach keeps `&hddMgrCfg` and the
  constant 1 out of long-lived registers. Functions carry their address as
  `__asm__("FUN_<address>")` in `hddmgr.h`.
- `layout/srv-hddmgr.cobjects` `split` lines compile one object per function (as ndr), so C functions can sit
  between asm ones. `main` is an export: `splitfuncs.py` names a split function after the export at its address.
  `namepos` must point at a function still in asm (now `0x80455c4`: move it when that one goes to C).
- A local table of pointers (`const char *names[] = {...}`) fails the literal check of the link: declare the
  firmware's table `extern` and `memcpy` it into the local array, which gives the same code.

## Parked

- `hddMgrFindServer` (`0x80455c4`, the `/proc/mount` server lookup): both `sprintf` prefixes, the head and the tail match
  (`if (strlen(path) < size) { strncpy(...); return EOK; } return ENAMETOOLONG;` after the loop). The original's loop pass
  moves "Linked name is too long" and then "Hasn't found server" into the barrier between the two arms of the last
  `sprintf`'s `?:`, so both sit in the loop, in that order, and no barrier may follow the `?:`. Closest: `while (!found)`
  with `if (entry == NULL) { if (count == 0) {error; return errno;} } else count++;`, then `if (entry != NULL) { if (name,
  sscanf and pid fit) found = 1; if (found) { *server = pid; length check } } else { hasn't found; return ENOENT; }`,
  which keeps the length error in place and computes `entry->d_name` again after the loop. With the `count != 0` error
  first and `if (found)` at the end of the loop both errors move, but in the wrong order, and the hoisting pass shares
  `hddMgrLogError` and `closedir`. Ruled out: `for (;;)` with `break`s, `entry = NULL` for rejected names, a name pointer.
- `hddMgrMountUnblock` (`0x8048344`): all matches but `ctp` and `err`, which swap `r10` and `r9`. The shape is `int err =
  EOK;`, one `||` check, a `for (;;)` over `hddMgrQueueForEach` with `ret != EOK` first (`-5`: `state = 2; err =
  MsgError_r(...); break;`, not `EINTR`: log and count) and `state = 3; err = EOK; break;`, `else state = 1`, then a
  `switch` on an unsigned `state` picking the trace text. `err`'s first set is a constant, which doubles its live length,
  so it loses to `ctp`; `err = EOK` after the check gives the registers but not the delay slot at the top. Ruled out:
  split checks, `err` in a struct, union or by pointer, copies of `ret`, `err = EOK` or `err = ret` in each arm.
