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
- `bcmu_thread` (`0x08041ca0`, `bcmu.c`): 68/480, the flow matches, reload registers rotate. Ruled out: loop forms,
  return variables, `errno` temporaries, declaration order.
- `fpga_attach` (`0x08046d00`, `fpga_attach.c`): 7/208 around the unaligned BAR read, 2 with the diagnostic build.
- `parse_options` (`0x08044f00`, `options.c`): 2/496, one delay slot after the failed `malloc`: `bra; nop` to the loop
  end against `mov r9,r4` in the slot. Ruled out: order of the error statements, forms of the allocation and the loop.
- `dma_error_thread` (`0x08044180`, `dma_error.c`): 916/1360 by position, because the blocks move; the code of most
  blocks is equal. The CPU lookup is an inline function returning the entry, and the mapping code stands once per CPU.
  Open: the lookup loop keeps an index and a pointer (`@(r0,r6)` and `r7`), the order of the error blocks.
- `dma_error_isr` (`0x08044c00`, `dma_error.c`): 76/224. The second loop reaches `chcr`, `sar` and `error` through one
  pointer and `dar`, `tcr` through base plus offset; ours loads the base again after the `switch`.
- `parse_line` (`0x08045340`, configuration file line parser, 5568 bytes): not started.
