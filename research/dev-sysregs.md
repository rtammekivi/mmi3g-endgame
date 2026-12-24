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
- `dma_error_thread` (`0x08044180`, `dma_error.c`): 916/1360 by position, because the blocks move; the code of most
  blocks is equal. The CPU lookup is an inline function returning the entry, and the mapping code stands once per CPU.
  Open: the lookup loop keeps an index and a pointer (`@(r0,r6)` and `r7`), the order of the error blocks. A local
  pointer to the state, which matched `dma_error_isr`, changes little here (906).
  The lookup: `for (i = 0, p = cpus; cpus[i].pvr != 0; i++, p++)` with the masks and `prr` through `p`, the first
  comparison as `(pvr & p->pvr_mask) == (cpus[i].pvr & p->pvr_mask)` and `cpu = p` gives the firmware's loop body
  and found block. Left there: ours reduces the test's address to a second pointer (`@r6`, `add #36,r6`), the firmware
  keeps `i * 36` in `r0` and reads `@(r0,r6)`. loop.c lets an address giv join the `i * 36` giv only when that
  register has more than one use (`single_usage` in combine_givs). `cpu = &cpus[i]` behind the loop or
  `cpus[i].name` in the print give the index, and the firmware's unused `add #-36,r0` behind the second test, but
  cost a third register for `cpus + i * 36`. Ruled out: `p = &cpus[i]` in the body or the step (the pointer alone),
  the `pvr` in a local, unsigned and narrower index types, `while` forms, the found test behind the loop.
- `parse_line` (`0x08045340`, draft `src/dev-sysregs/parse_line.c` in commit `606a8be6b1`, 5568 bytes): about three quarters of the instructions line up, the frame is
  116 bytes for 112. Found so far: the keyword table is a `const` list in `.rodata` (id, opening tag, closing tag, next)
  and the loop keeps the id for a `switch`; the frame gives the declaration order (name buffer, three 4-byte word
  buffers, `p`; then type, vendor, version, access, init, negate, visible, ack, shift, value, error and last the three
  results preset to `NULL`); the word reader is written out per use with a buffer pointer, a `char` and the name-length
  counter as index, and its first use in each case stores `*p` where the later ones store the `char`; the device type
  is a `switch`; the range checks share one `width * 8`; the area test is `pci != NULL && type == DEV_PCI`, from which
  GCC makes the `xor`; each failed check has its own "format error" statement. Open: one spill slot too many (the BCMU
  interrupt line is in a register in the firmware, which reuses the registers of the device case: offset/base `r14`,
  bits/irq/mask `r11`, name/retry/reg `r10`, prio/size `r9`, so the cases probably share variables), the name copy
  loop (index in `r0`, `p` reloaded after the store), `function[n]` indexed the other way round, the block order of the
  `dlsym` part. An inline word reader taking `&p` is worse: `p` is then read through a pointer.
