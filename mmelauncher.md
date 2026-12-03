# mmelauncher

Harman's MME launcher, supervisor and database checker (`usr/bin/mmelauncher`). Build: `src/mmelauncher/build.sh`,
asm-first with C objects from `layout/mmelauncher.cobjects` and parked bodies from `layout/mmelauncher.park`.

## Build facts

- ld 2.16.1, QNX 6.3.2 crt objects (`SHARED=1`), no `.note`, `.bss` stored in the file (`mkifs_strip.py --fill-bss`).
  `DT_NEEDED` libgf, libFF-T2K, libsocket, libecpp-ne, libc: the libraries come from the firmware via `soshdr.py`.
- Objects: the main unit (`0x0804165c`-`0x08044358`, `main.cc`), the config unit (`0x08044358`-`0x08044ac0`,
  `config.cc`), then libc.a's `popen.o` linked behind `libc.so.2` (`object @LIBS`; its names follow the `libc.so.2`
  block in `.dynstr`).
- Harman's units are C++, GCC 3.4.4 `-Os -ffunction-sections -fno-exceptions -fno-builtin -fno-strict-aliasing
  -fno-crossjumping -fno-rerun-cse-after-loop -finline-limit=30`, unit-at-a-time. `-fno-builtin` shows as `*cfg`
  reloaded after every store into the `malloc`ed block; gcse stays on (it hoists the common `*cfg` and `i * 8` above
  a `braf`). `-fno-rerun-cse-after-loop` is what makes `strerror(errno)` after a `do ... while (errno == EINTR)` loop
  call `__get_errno_ptr` again. `-finline-limit=30` (26-34 all work) keeps `<stdio.h>`'s inline `getc` out of line
  (`.gnu.linkonce.t`, first in the unit) while `std::strchr`/`std::strstr` still inline.
- Unit-at-a-time emits each unit's variables before its functions in reverse definition order: that is how
  `main.cc` defines its `.data`/`.bss` globals and the `{3, 4, 2, 1}` worker codes. `main.cc` has `.data` because the
  zero-initialized globals need `-fno-zero-initialized-in-bss`. The state names are char arrays at the start of
  `main.cc`'s `.rodata` while their table `state_names` and the 31 config key indices `K_*` (loaded from memory in
  `main.cc`) open `config.cc`'s `.rodata`.
- `(a && b) != 0` / `(a || b || c) != 0` give the original's `movt`/`or`/`tst` without `extu.b`, the third operand
  still a branch.

## Parked

- `supervise` (`0x08042570`, 0x1274 bytes, the QDB/MME start state machine): control flow and frame (836) match,
  2360 halfwords (original 2362), 995 differ. Global alloc orders pseudos by `floor_log2(refs) * refs / live length`
  (`-Os`: every ref weighs the same), so `-dl`/`-dg` give the order directly. Without the old `"+r"` on `timeout`
  and the `fd` use, `mlog` (gcse's single reaching pseudo) gets r11, `fd` r12, `timeout` r13 as in the original,
  and the HDD wait matches. `hdd_mode = hdd == 2; if` is a second `hdd == 2` that cse must not merge but
  postreload deletes (its hdd reload advances the round robin: `mov #3,r7` next); no source shape found (bool/int
  locals, `?:`, if/else store, `(void)&hdd`, register locals, `hdd_mode` reread): the draft keeps a `timeout` use
  and `"+r"` on `q`, which leaves one extra `cmp/eq`. `hdd >= 2` matches the whole symlink block but is
  `cmp/gt`. Left: the QDB start's retry stores and later reloads are one round-robin step off (one reload missing
  between the `hdd_mode = ok` store and the retry stores); the first `check_integrity` call keeps its address in
  r13 (original rematerializes it in r2) and the `&cfg` pseudo (8 refs over 660 insns) is spilled where the
  original keeps `&cfg` in r11 through the custom-version block (`&K_DB_CUSTOM_VERSION` r12, `good` r13). The `n`
  use in the integrity arm and the r3 occupy before "Starting MME" are still needed. Searches of single `"r"`
  uses and r0-r7 occupies over the rest of the function only reach error-stub tweaks.
  Reload's spill set is r0 r1 r2 r3 r7 (`.greg` "Reloads for insn"): `hdd_mode = ok` reloads `ok` into r2 in both,
  then the original has one fresh reload more (it takes r3) before the retry stores, whose addresses then get r7
  and the zero r0; ours has only optional reloads there (the `hdd_mode` load, the `state = 3` stores). Tried for
  the `hdd == 2` pair: `q = 0; if (hdd == 2) q = 1;` before the store (2362 halfwords, but a branch);
  `int q = 0;` at the top, `q = hdd == 2;` after the store and `if (q)` after the HDD block gives the exact
  `movt r1; tst` (q copied from T) with `mov #3,r3` for r7 after it, but moving the symlink block out breaks the
  shared `ok` tail of `make_dirs`. `(void)&custom_retry` alone: 488 halfwords off, other block order.
