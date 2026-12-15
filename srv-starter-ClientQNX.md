# srv-starter-ClientQNX

`make srv-starter-ClientQNX` is byte identical with `main` spliced in from `layout/srv-starter-ClientQNX.park`; its
near-miss C is `src/srv-starter-ClientQNX/srvStarterClient.c`, the only function of the program.

- C, `$GCC_3_4_4_SJLJ` `-O2 -fno-omit-frame-pointer -falign-*=1 -fno-regmove -frename-registers -fno-gcse
  -fno-rerun-cse-after-loop -fno-strict-aliasing -fno-unit-at-a-time -fdata-sections`, linked `--gc-sections`
  (the unused name tables go while their strings stay in `.rodata`; it also drops `.note`). `SHARED=1` crt objects,
  libgcc's `sdivsi3_i4`, `udivsi3_i4` and `set_fpscr`, own declarations in `qnx.h` (`putchar` is a call).
- The libsocket stub is linked by ld 2.17, which leaves `_DYNAMIC` out of its `.dynsym`: the original's `.dynstr`
  has `_DYNAMIC` after `libecpp-ne.so.4`, so the SDK's libsocket did not define it.
- The string literals follow the C body's layout, so `strorder.py` puts them in the firmware's order. The park's
  `.long .LCn` words name the draft's literal labels: a draft that emits its strings in another order needs them
  renumbered.

## Parked: `main`

The draft has the firmware's size, frame, block layout, jump table and string order; 83 halfwords differ (74
normalized disassembly lines), all after the option loop:
- `&info` in the getInfo block (`mov r14,rN; add #12,rN`, a pseudo live from the devctl call into the success
  body) gets r10 where the firmware has r8: local-alloc first gives the body's `printf` address r8 and
  `stateNames` r9, so global-alloc finds both taken. Every later difference follows from it: the iface pointer is
  computed early (`mov r14,r8` before the Exit Action printf in the firmware, ours at the top), the getInfoBlk,
  waitAll, getConfigId, getVersion and getCount blocks have r8/r9/r10 rotated (firmware r8, r9, r10 = ours r10, r8,
  r9) by regrename's ticks, and so do the flag tests at `0x1b0`/`0x1c8`.
What it took to get there (927 bytes before):
- `-fno-cse-follow-jumps` was wrong (the srv-starter-QNX units compile the same with or without it);
  `-fno-strict-aliasing` takes 4 more halfwords.
- getInfo's success body out of line: `if (devctl(...) != 0) puts(...); else { ... }`, as in the waitAll block.
- The interface loop with plain `iface.` fields: loop.c hoists `&iface` (r8, also the devctl argument), `devctl`,
  `printf` and `interfaceStateNames`, spills `&iface.check` to the extra frame slot `0xbac`, and
  `-fno-rerun-cse-after-loop` keeps the pre-loop stores on their own `&iface` copy (r7).
- `while ((c = getopt(...)) != -1)`: with `for (;;) { ... if (c == -1) break; ...}` the loop end follows `-h`'s
  `exit` and keeps its address load after `printf`.
- Case order `p b e P c i I s v r h`: the case stores take reload registers round-robin over r0-r2 (two each, `-v`
  four, `-p`/`-h` none); the order sets each case's registers and which tails crossjump (C-BYTE-MATCH.md). Seven
  other orders tie (`pbePciIvsrh`, `pbePsiIcvrh`, `pcePbiIsvrh`, `pcePbiIvsrh`, `pcePsiIbvrh`, `pesPbiIcvrh`,
  `pesPciIbvrh`).
- `execute`/`shutdown` are `unsigned` and tested `execute & shutdown`: `fold_truthop` merges `!a && !b` only for
  operands of one type, which fixes the other flags as `int`. `config_id` is 4-byte aligned, so the struct gets
  SImode and ADDRESSOF.
Ruled out for `&info`: a `package_info *` local (in the block, the else arm, or at function scope), a
`static inline` helper for the two info printouts (identical RTL), a `ret` variable for each devctl, `switch
(action)` case order or a `default:`, declaration order, adjacent-statement swaps over the whole function, the
interface loop's index and pointer shapes, single and paired flag changes (`max-cse-path-length`, `-fno-cse-skip-
blocks`, `-frerun-cse-after-loop`, `-fmove-all-movables`, scheduling and reorder flags), and a `register ...
__asm__("r8")` `&info` (88, other blocks move). GCC 3.3.5 and QNX 3.3.6 were ruled out before.
