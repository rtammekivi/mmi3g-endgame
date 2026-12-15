# srv-starter-ClientQNX

`make srv-starter-ClientQNX` is byte identical with `main` spliced in from `layout/srv-starter-ClientQNX.park`; its
near-miss C is `src/srv-starter-ClientQNX/srvStarterClient.c`, the only function of the program.

- C, `$GCC_3_4_4_SJLJ` `-O2 -fno-omit-frame-pointer -falign-*=1 -fno-regmove -frename-registers -fno-gcse
  -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-unit-at-a-time -fdata-sections`, linked `--gc-sections`
  (the unused name tables go while their strings stay in `.rodata`; it also drops `.note`). `SHARED=1` crt objects,
  libgcc's `sdivsi3_i4`, `udivsi3_i4` and `set_fpscr`, own declarations in `qnx.h` (`putchar` is a call).
- The libsocket stub is linked by ld 2.17, which leaves `_DYNAMIC` out of its `.dynsym`: the original's `.dynstr`
  has `_DYNAMIC` after `libecpp-ne.so.4`, so the SDK's libsocket did not define it.
- The string literals follow the C body's layout, so `strorder.py` puts them in the firmware's order.

## Parked: `main`

Left differing (1164 bytes, 472 lines of normalized disassembly before parking): register names from
`-frename-registers` throughout, reload register choices in the flag tests after the option loop (the firmware
keeps the slot offset in r0 and reaches `fd` with `add #-8,r0`), sched2 order in the `-h`, `-v`, getCount and
getVersion blocks, and the constant pool after the waitAll block (the firmware's comes one barrier later, after the
getInfo head).
What it took to get there:
- `execute`/`shutdown` are `unsigned` and tested `execute & shutdown`: `fold_truthop` merges `!a && !b` only for
  operands of one type, which fixes the other flags as `int`.
- `config_id` is 4-byte aligned, so the struct gets SImode and ADDRESSOF: its halves load from the frame
  (`mov.w @(r0,r14)`) instead of through a pointer kept across the call. `-fno-rerun-cse-after-loop` keeps
  addresses that only appear after the addressof pass apart in the same way (the counts).
- `switch (action)` keeps the loaded `action` for the second compare; `if (devctl(...) != 0) puts(); else printf();`
  for the waitAll block puts the success arm out of line.
- The case order in the source (`p e b I c s P i v r h`) sets reload's round-robin over r0-r2, which decides whether
  a flag store is `@(r0,r14)` (reload_combine) or `@(disp,base)`; bb-reorder keeps the firmware layout regardless.
Ruled out: GCC 3.3.5 and QNX 3.3.6 (1052/1142 lines), `-O1` plus O2 flags, `-fno-strict-aliasing` (which
srv-starter-QNX's `resmgr.c` takes; same 927 differing bytes), `-O3`/`-fweb`, dropping
`-frename-registers` or `-fno-regmove`, `_Bool`/`int` for execute/shutdown, `volatile` or block-scoped counts,
`while ((c = getopt()) != -1)`, greedy searches over case order and over single flags.
