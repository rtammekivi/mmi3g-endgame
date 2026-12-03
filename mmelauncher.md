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

- `supervise` (`0x08042570`, 0x1274 bytes, the QDB/MME start state machine): control flow, frame (836) and length
  (2362 halfwords) match; 716 halfwords differ (161 normalized diff lines). Four asm blocks found by the greedy
  search are in the C: `"+r"` on `timeout` after its load, uses of `fd` after the `hdd_mode` store, of `timeout`
  in the symlink block and of `n` in the integrity success arm. No source shape for them found yet (function-wide
  `fd`/`timeout`, `n` reused as `good`/`v`/`i`, declaration moves: no effect). Left: `timeout`/hoisted `mlog`
  swap r11/r13 in the HDD wait; `hdd_mode = hdd == 2; if` repeats `cmp/eq` (original `movt; tst`); device-loop `n`/`i` in r10/r9 (original r9/r10); custom version's `cfg` base and
  `custom_retry = 0` store (original `mov #0,r0` with an `r7` base); "Starting MME" mlog/count_tokens scheduling
  (any volatile asm at the MME block's start gets 157 but leaves `mlog` in r3, original r0). Single-block searches
  keeping the length at 2362 (uses, `"+r"`, occupying r0-r7) find nothing better.
