# dev-sysregs

Harman's FPGA register set resource manager (`usr/bin/dev-sysregs`, `PLABEL` `PL_qnx_dev-sysregs_08392A`, QNX
6.3.2 PSP3), GCC 3.4.4 SH4A C, 93 functions behind the asm-first link (ld 2.16.1, `hashorder split`), dev-ipc's
recipe.

- Link: `crt1 crti crtbegin <units> libc.so.2 slog-1.17-nopic crtend crtn`, crt objects with `SHARED=1`.
- It carries devb-sdc-hbfpga's PIC DMA code (`pciDma_alloc_opts`, `_pcidma_conf`; `.data.rel.ro` tables
  between `.dtors` and `.dynamic`, three GOT slots after the PLT's): `linkasm.py --pic`. The GOT relocations
  put `_pcidma_conf`, `pciDma_alloc_opts` and slog's `slogf` in `.dynsym`, after `_end` in `.dynstr`.
- `qnx_info.py --fill-bss --data-paddr`.
