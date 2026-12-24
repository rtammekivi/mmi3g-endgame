# dev-sysregs

Harman's FPGA register set resource manager (`usr/bin/dev-sysregs`, `PLABEL` `PL_qnx_dev-sysregs_08392A`, QNX
6.3.2 PSP3), GCC 3.4.4 SH4A C, 93 functions behind the asm-first link (ld 2.16.1, `hashorder split`), dev-ipc's
recipe.

- Link: `crt1 crti crtbegin <units> libc.so.2 slog-1.17-nopic crtend crtn`, crt objects with `SHARED=1`.
- It carries devb-sdc-hbfpga's PIC DMA code (`pciDma_alloc_opts`, `_pcidma_conf`; `.data.rel.ro` tables
  between `.dtors` and `.dynamic`, three GOT slots after the PLT's): `linkasm.py --pic`. The GOT relocations
  put `_pcidma_conf`, `pciDma_alloc_opts` and slog's `slogf` in `.dynsym`, after `_end` in `.dynstr`.
- `qnx_info.py --fill-bss --data-paddr`.
- The DMA code is the audio drivers' `pcidma` library, built `-O2 -fpic`: `pcidma_7751.c`, `pcidma_7780.c` and
  `pcidma_7785.c` of `src/deva-ctrl-hbfacb`, `pcidma_bitfield.c` of `src/deva-ctrl-hbfab`, and newer `pcidma.c` and
  `pcidma_fpga.c` here. Their `.data.rel.ro.local` parts come first in `.data.rel.ro`, so the link description's
  range for it starts behind them.
- libgcc's `_ashldi3` is compiled from GCC 3.4.4's `libgcc2.c` with `-fno-delayed-branch`.

## Open functions

The C is committed but not in `layout/dev-sysregs.cobjects`.

- `bcmu_attach` (`0x08041b60`, `bcmu.c`): 1/160, `movua.l @r3+` for `movua.l @r3`, the compiler's `movua.l` pattern
  (`dev-i2c-hbfpga.md`). Identical with the diagnostic build. Packed views, bit-fields and 64-bit locals are worse.
- `fpga_attach` (`0x08046d00`, `fpga_attach.c`): 7/208, 5 with the result set behind the loop (`vaddr = MAP_FAILED`
  first and `if (vaddr != MAP_FAILED) ret = 0;` after it, or a `goto` past `ret = 0`): the firmware's `mov #0,r12`
  comes behind the loop end note, so the scheduler does not hold `mov r12,r0` back behind the `pci_handle` load.
  Left: the loop keeps three hoisted values, the address of `mmap_device_memory` and of both BAR halves (the high one
  unused). The firmware gives them `r9`, `r10`, `r14`, function first; ours the function last (`r14`). gcse's PRE puts
  all three on the loop's entry edge, cprop puts the two constants back into the loop (local copy propagation skips
  uses inside the `movua` `sign_extract`, but rewrites the call), and loop.c hoists them again behind the function
  address, which then lives longest and is allocated last. The firmware's order needs loop.c to hoist all three (body
  order: halves, then function), so the function address was not anticipated at the loop header during gcse.
  `for (;;) { if (area == NULL) break; ... }` gives the firmware's registers: the loop keeps its continue note at
  the top, so PRE's block lands behind the loop start note and loop.c puts the two halves in front of it. But there
  the hoists stand before the entry test and the `ret` test stays (92). The firmware has the entry test first, then
  low half, (high half,) function, then the loop with its test at the bottom and both exits threaded: the stream
  of `if (area != NULL) { for (;;) { ...; if (area == NULL) { ret = 0; break; } } }`. With ours that loop is "phony"
  in loop.c (PRE's function address insn sits between the loop notes and the header label), so nothing is hoisted
  (143). Open: what keeps PRE's insn out of that place, or keeps cprop from putting the halves back.
  Ruled out: a cast, operand order, two statements, no `phys`, `-g`, locals declared in the loop, for/do/while with
  the test rolled to the end (all the same), the guarded `for (;;)` as `while (1)`, `do ... while (1)`, with
  `continue`, in an else branch, the call in the loop condition.
- `parse_line` (`0x08045340`, draft `out/drafts/dev-sysregs/parse_line.c` in worktree `t3-0382d8a3-53df48a2ced04629`):
  44 halfwords off, one place. The BCMU case loads `error` for `if (!error)` behind the priority check as `mov #64,r2;
  add r15,r2; mov.l @(32,r2),r2`, ours as `mov #96,r0; mov.l @(r0,r15),r2`; the rest is the 4 bytes this moves.
  `reload_combine` makes ours because `r0` is free there; in the firmware `r0` (the `sched_get_priority_max` result)
  still counts as used behind the test, by an insn that is gone in the final code. `prio > max ? max : prio` as the
  last argument of `bcmu_attach` keeps the pair but leaves its own compare. Ruled out: another variable for the
  maximum, its type and scope, the types and scopes of the case's other variables, a local for the result or the
  level, the other nestings of the attach and its messages, repeating any of the checks in the condition.
  The order of the cases (device, cpurange, fpgaid, bcmu, rsrcdb, remark, default) and which of them test `key != NULL`
  first follow from the reload registers and are certain.
