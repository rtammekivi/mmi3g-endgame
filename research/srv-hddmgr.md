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
- The process-name cache lookup (`0x8044f60`): all but `mgr` and the result name match, which swap `r12` and `r11`.
  Ruled out: declaration order (it does set the stack slots: `ppid`, `pflags`, `parent`, `slot`, `oldest`, `cache`),
  a late `name = NULL`, one exit through `name`, a separate hit variable, `register`. The cache loops index
  `cache[i]` (a pointer walk keeps the slot address in a call-saved register).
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

- The partition mount loop (`0x8045cd8`): all but the first `continue` branch (`mode == 1 && (*mask & bit)`)
  matches, with `mgr = &hddMgr` for the `@(r0,r1)` `0x4b4` load and `bit <<= 1` in each branch. The original leaves
  that branch's `bt` slot empty and fills its `bra` from the target (`add r11,r11; bra; mov.l @r8,r8`); mine fills
  the `bt.s` with `mov r8,r1` and puts the `add` in the `bra` slot. Ruled out: `goto next`, `continue` after
  `p = p->next` in either order, a `for` with `p = p->next, bit <<= 1`, `while` instead of `do`.
- The partition unmount loop (`0x8045e9c`): all but the reload of `unmounted` for the final `if (unmounted)` (and the
  same load in the "No paths" delay slot) match; the original loads it into `r0`, mine into `r1`. `strerror(*e)`
  with `e = &errno` before the `?:` arguments gives the original's early `__get_errno_ptr` call. Ruled out: a `char`
  return, swapping the two out-param stores, dropping the `head` copy.
- The blocking check (`0x8046370`): the switch body matches (the `_IO_CONNECT` arm, `(ioflag - 1) & 3`, the ocb arm
  as `if (ocb != NULL) {...} else { log; break; }`). The head doesn't: the original sets `r0 = 22` first, the
  argument checks fall into a `bra` trampoline right after them, and the `> 26` range check branches back to it with
  `mov #0,r0` in the slot. An `int ret = EINVAL` with an empty then-arm gives the early `r0`, but the range check's
  `ret = 0` arm becomes its own `bra` block that the argument checks reuse. Ruled out: separate `return EINVAL`s, one
  `||` chain with `return`, `return ret`, `ret = 0` before the range check (that `ret` gets `r9` as the zero source
  for the `*block = 0` stores), the in-range arm first.
- The per-thread buffer (`0x8046e44`): the logic matches (the `if (buf == NULL) size = 0;` mask, `e1 || e2` as
  `or`), but the original keeps `size` in `r10`, `buf` in `r11` and the result in `r1` with `cur` left in `r0`;
  mine swaps `r10`/`r11` and puts the result in `r0` (`cur` moves to `r2`). A `ret = NULL` initialiser makes `ret`
  live across the calls (`r9`); early returns put each value straight in `r0`. Ruled out: `if (mgr == NULL) ret =
  NULL; else`, declaration order.
- The mount open handler (`0x8047188`): the checks, `ocb_calloc`, the `_connect` arguments (`(ioflag & ~3) |
  ((ioflag - 1) & 3)`, `extra_type ? extra_len : 0`) and the trace match. `if (_connect(...) == -1) err = errno;
  else err = EOK;` puts `err = 0` in the call's delay slot as in the original, but then the testcancel argument
  reuses the null check's `||` result (known zero) as its zero, which keeps it live in `r13` and spills `dev`. The
  original gives every zero argument its own `mov #0,r1`. With `err = 0` before the call, the argument reuses `err`
  instead and `handle`/the name buffer swap `r11`/`r12`. Ruled out: `err = 0` before the `strdup`s, the
  `ocb_calloc` or the checks, `?:`, a separate `fd`, `int err = EOK`, splitting the null check, no `mgr` local,
  declaration order.
- The mount readlink handler (`0x80476f8`): everything but the `r12`/`r13` choice matches, with `if (readlink(...)
  == -1) err = errno; else err = EOK;` and `SETIOV(ctp->iov, &msg->link_reply, sizeof(msg->link_reply) +
  (msg->link_reply.path_len = n) + 1)`. The original gives `handle` `r12` and `err` `r13`; mine swaps them. Ruled
  out: no `mgr` local, `mgr == NULL` in the check, declaration order, `?:` for `err`, `if (err == EOK) {...}` at the
  end, `err = EOK` before `hddMgrClientCred` or at the declaration (that also unspills `ctp`).
- The mount handler (`0x80479c8`): the head matches with `ctp`/`msg`/`handle` in one `||` and `extra` in its own
  `if` (four in one `||` pairs `handle | extra` instead), every exit through `ret` with `goto out`, and a separate
  `err` for `mount` (`ret = err` after the trace), which puts `ret` in `r1`. The original spills `ctp` and keeps
  `dir` in `r12` and `err` in `r8`; mine keeps `ctp` in `r13`, `dir` in `r8` (after `ocb` dies) and `err` in `r9`
  (the null check's zero). Ruled out: no `mgr` local, `special` set after `close`, `err` declared first, `if`/`else`
  for `err`, `dir` assigned in an `else`, `&&` checks.
- The mount read handler (`0x8047b30`): a first draft is far off (308 of 328) in register allocation. The original
  keeps `ctp`, `msg`, the header pointer, `hlen` and the `MsgSend_r` result in registers and spills `ocb`, `mgr`,
  `nbytes`, `done`, `chunk` and `buf` (`r14+76`..`r14+96`, frame `100`); the draft spills `ctp` too (frame `104`).
  The callee `0x8046eec` maps `_IO_XTYPE_*` to the xtype header size and takes an `unsigned` (the caller doesn't
  `extu.b`).
- The mount stat handler (`0x80480b8`): all but two registers match (`err = fstat(ocb->fd, &msg->o)`, the trace,
  `SETIOV(ctp->iov, &msg->o, sizeof(msg->o))`, `_RESMGR_NPARTS(1)`). The original keeps `ocb` (then `ocb->name`)
  in `r8` and `err` in `r9`; mine swaps them. Ruled out: declaration order, an `if (err == EOK) {...}` tail, a dead
  `err = EOK`, `err = EINVAL; return err;` for the check.
- The mount unblock handler (`0x8048344`): the loop matches as `for (;;)` with `ret == EOK` breaking out to
  `state = 3; err = ret;` and the `-5` arm setting `err = MsgError_r(...)` and `where = "msg queue"` and jumping
  straight to the trace. The original keeps an unsigned `state` (1 or 3) in `r0` and runs the label `switch`
  (`case 1`, `case 3`, default) at run time, and puts the `-5` block between the argument checks and the
  `iofunc_unblock_default` call; mine threads each constant `state` through the `switch` (no compare left) and
  keeps the `-5` block in the loop. Ruled out: a signed `state`, `switch (ret)` in the loop, a `do`/`while`.
- The mount fdinfo handler (`0x80488d4`): all but one delay slot matches, with `if ((n = iofdinfo(...)) == -1) err
  = errno; else err = EOK;`, `_IO_SET_FDINFO_LEN(ctp, n)` and `pathlen < n ? pathlen : n` for the reply length.
  The original fills the `bf.s` after `cmp/eq #-1,r0` with `mov r0,r9` (the copy to `n`) and keeps the argument pop
  `add #4,r15` before it; mine swaps the two. Ruled out: `n = ...; if (n == -1)`, `err = n == -1 ? errno : EOK`,
  `unsigned n`, `err = EOK` before the call, declaration order.
- The mount space handler (`0x8048a44`): all but the `msg`/`combine` registers match (`MsgSend(ocb->fd, msg,
  sizeof(msg->i), &msg->o, sizeof(msg->o))`, the combine flag as in lseek). The original keeps `msg` in `r10` and
  `combine` in `r11`; mine swaps them. Ruled out: `err = EOK` before the call, before `mgr` or before the checks
  (the lseek and lock shapes), `combine` before `mgr`, declaration order.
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
