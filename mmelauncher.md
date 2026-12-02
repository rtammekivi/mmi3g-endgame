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

- `cfg_read` (`0x080446f8`, config unit), still asm with its strings (`.rodata` from `0x0804644c`); `config.h` names it
  `FUN_080446f8`. A near-miss C version has the same control flow and calls, but the original spills `ret`, `fp`
  and `lineno` to frame slots past the three 200-byte buffers and keeps `found`/`i`/`strcmp` in r13/r11/r12.
- `supervise` (`0x08042570`, 0x1274 bytes, the QDB/MME start state machine): control flow and frame (836) match;
  2348 against 2362 halfwords, 317 normalized diff lines, all register allocation and scheduling. fd and the hoisted
  `mlog` pseudo swap r11/r12 in the HDD wait (a shared function-wide `fd`, extra `asm` uses and moving its declaration
  change nothing; pinning it to r12 grows the frame). Classic gcse carries the device loop's `usleep` address into the
  `busy` sleep (r13) and keeps `&is`/`&in` in r10/r9 where the original reloads them and copies `mlog` (`mov r11,r9`).
  `hdd_mode = hdd == 2; if` gives one `movt` (original two). No file flag helps (`-fno-loop-optimize`,
  `-fno-cse-follow-jumps`, `-fno-thread-jumps`, `-fno-gcse`, max-cse-path-length and the rest are all worse).
- `mlog`: the `flags & 1` / `flags & 2` tests copy `flags` into r0 on both arms of the `& 1` branch (`mov r3,r0` in
  the slot and after the `doit = 1`); ours shifts r3 in place. An `unsigned char` copy of `flags` after `va_start`
  gives the rest.
- `db_version`: the original returns `-1` and `atol()` in r0 directly from each path; ours merges them in r1.
  Early returns, one `ver` variable, `long` and `const char *` do not move it.
- `make_dirs`: `ok` in r10 and the hoisted `mlog` in r11 are swapped; declaration order does not move it.
- `check_mount`: one scheduling difference in the `sprintf(cmd, "%s %s %s", exe, params, mp)` argument stores.
- `main`: the getopt result test `bad || file == NULL` is two branches in the original (ours `or`s them), `argc`/`bad`
  registers swap, and the dispatch loop's `mlog` address is hoisted above the `dispatch_block` test.
