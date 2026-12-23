# srv-starter-QNX

Harman's process launch manager (`usr/bin/srv-starter-QNX`, `/dev/starter/*` resource manager), 93 functions behind
the asm-first link (ld 2.16.1, `hashorder split`).

- Link: `crt1 crti crtbegin <units> libsocket.so.2 libecpp-ne.so.4 libgcc.a libc.so.2 slog crtend crtn`, the crt
  objects with `SHARED=1` and without `.note` (no `PT_NOTE`), libgcc's `sdivsi3_i4`, `udivsi3_i4` and `set_fpscr`
  from `lib1funcs-3.4.s`, `slog-1.17-nopic` (`0x08048f40`-`0x08049380`). `mkifs_strip.py --fill-bss`.
- libsocket's stub drops `_DYNAMIC` (`soshdr.py --drop`): `.dynstr` has it after `libecpp-ne.so.4`, as
  srv-starter-ClientQNX, whose single function shows the compiler: GCC 3.4.4 C `-O2 -fno-omit-frame-pointer
  -falign-*=1 -fno-regmove -frename-registers -fno-gcse -fno-rerun-cse-after-loop` (`src/srv-starter-ClientQNX/build.sh`). The state-name tables in `.data` are the client's `hbsrvstr.h` arrays.
- The C units take those flags plus `-fweb -fno-unit-at-a-time -fno-strict-aliasing -funswitch-loops
  -ffunction-sections` (`layout/srv-starter-QNX.cobjects`); the last shows in the zero padding after the 14-byte
  `childHandler`. `sconfig.c` also takes `-finline-limit=2000`: all its readers are inlined into `sconfig_init`.
