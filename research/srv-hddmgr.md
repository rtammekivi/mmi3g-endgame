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
  `namepos` must point at a function still in asm (now `0x8050224`: move it when that one goes to C).
- A local table of pointers (`const char *names[] = {...}`) fails the literal check of the link: declare the
  firmware's table `extern` and `memcpy` it into the local array, which gives the same code.

## Parked

- `hddMgrRcvidListMark` (`0x8043ee4`), `hddMgrRcvidListCleanup` (`0x8043fa8`): the logic matches, but register
  allocation doesn't, with the current flags too. Mark: the original counts in `r6` and keeps the last flags in `r12`,
  while mine counts in `r9` and starts with `mov r4,r8`. Cleanup: the same kind of register difference.
- The device array grow (`0x80454cc`): the original's second loop strength-reduces `&devs[i].id` and
  `&devs[i].ocbList` into two pointers (`@r3`, `@r2`, `@(4,r2)` for `attached`), and `realloc`'s result and `idx`
  sit in `r9` and `r10`. Mine either multiplies every pass (`devs[i]`) or walks one `dev` pointer with `dev + 64`
  bases; a `head = &devs[i].ocbList` pointer does match the original's `+ 92` stores in the first loop and the
  in-range path.
- The `/proc/mount` server lookup (`0x80455c4`): the original puts "Hasn't found server" after "Linked name is too
  long", far from the `readdir` test, and the success `sprintf` behind both; it loads every call address from the
  pool. Mine keeps the error blocks in source order and holds `hddMgrLogError` and `closedir` in `r9`/`r10` (a
  `for (;;)` or `goto` loop; `while` rotates the `readdir` test to the bottom). The strings and argument order
  match (`*path != '/' ? "/" : ""`).

- `hddMgrMountUnblock` (`0x8048344`): all matches but `ctp` and `err`, which swap `r10` and `r9`. The shape is `int err =
  EOK;`, one `||` check, a `for (;;)` over `hddMgrQueueForEach` with `ret != EOK` first (`-5`: `state = 2; err =
  MsgError_r(...); break;`, not `EINTR`: log and count) and `state = 3; err = EOK; break;`, `else state = 1`, then a
  `switch` on an unsigned `state` picking the trace text. `err`'s first set is a constant, which doubles its live length,
  so it loses to `ctp`; `err = EOK` after the check gives the registers but not the delay slot at the top. Ruled out:
  split checks, `err` in a struct, union or by pointer, copies of `ret`, `err = EOK` or `err = ret` in each arm.
- The remount request (`0x8049818`, `op`, `unsigned *val`, `path`): the branch shape matches with `if (path !=
  NULL) if (val != NULL) { ...; return ret; } return EINVAL;` (a `||` becomes `movt`/`or`), a `for` over the
  partitions setting `ret = EOK` on a match behind `if (mgr->parts != NULL)` (the `mov r1,r9` copy), and the
  rest under `if (ret == EOK)` with one `return ret` (an early `return ret` turns the not-found load into
  `mov #2`). Still differs: the original reaches the spilled `ret`/`bit` slots (`72`/`76`) with `mov #72,r0;
  @(r0,r14)` everywhere `r0` is free, mine through a shared `r14+64` base; the stat retry loop calls
  `__get_errno_ptr` again for `ret = errno`, mine reuses the first pointer; `val` sits in `r11`, mine `r12`.
  Ruled out: `volatile` (worse), `(void)&ret` (addressof is purged), `while`/`do` loop forms, a `for` stat loop,
  declaration order (only swaps the slots).
- The persistency store (`0x8050224`): all but the last write's error block matches, with `total`/`written` set by the
  first `snprintf`/`write` directly and `written += n` before each `n == -1` check. The code hoisting pass shares
  one `close` pointer (`r1`) between that block and the `close(fd) == -1` test after it; the original loads it twice.
  Ruled out: `else`/`switch`/`do while (0)`/`goto` forms of the last check, a status flag, one exit through `ret`.
