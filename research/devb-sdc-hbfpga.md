# devb-sdc-hbfpga

Harman's code is built with `-O2 -fno-regmove -fno-crossjumping -fno-unit-at-a-time` and a frame pointer; the PCI DMA
library and the FPGA version code are `-O2 -fpic`. `-fno-crossjumping` shows as repeated epilogues and log calls,
`-fno-unit-at-a-time` as tables and strings in definition order.

In C: `bitmask.c`, `dx.c`, `module.c`, `info.c`, `sdc_hw.c`, the start of the card object (`sdc_card.c`) and the PCI
DMA library. Left: the card object from `sdc_await_state` (`0x08047bc0`) on, that is the state, OCR, geometry and
identification functions, `sdc_sense`, `sdc_read_write`, `sdc_io`, the driver thread, the trace code and `main`.

## Parked: `sdc_await_state` (`0x08047bc0`)

56 of 464 halfwords in `sdc_state.c`, all of them the reload registers of the two error logs and of `timeout` in `ms >
timeout`: the original's rotation over r0, r1, r2, r7 is one step further after the assert. Same result with other
loop forms, an inline elapsed-time helper, a separate `now`, other types for `ms` and the comparisons, and other
orders of the error tests. `sdc_state.c` continues `sdc_card.c`: both are one object in the original and share `"%s:
assert"`, so the rest of it (`sdc_txf_mr`, `sdcInitCrStruct`, `sdcGetState`, `sdcCheckOcr`, all identical) can only be
linked once this one matches. Then join the two files, with `.data=0805b958`.

## Parked: `sdc_init` (`0x08046ce0`)

654 of 1472 halfwords in `sdc_init.c`, by position; the instructions are mostly the same. Two causes: the original
loads the PCI base address into r3/r4 and copies it to r8/r9, and it places the `pciDma_init` branch (DMA channel up
to 255) far away at `0x080473a0` with the invalid-channel log near at `0x08046fa0`. Ruled out: both `if`/`else`
orders, range tests, signed casts, a switch with ranges, gotos and a single-pass loop. Unchecked: which value of
`known->status` is deprecated, problematic and buggy.

## Parked: `_pcidma_setup_fpga` (`0x080540c0`)

`pcidma_fpga_init.c`. Only the unaligned loads (`movua.l`) differ, as in dev-i2c-hbfpga's parked functions: a
diagnostic compiler that models `movua.l` as an unspec on block memory gives the original.

## Parked: `fmod_check` (`0x08056280`)

2 of 496 halfwords in `fmod_check.c`: the original copies with `mov r0,r1` where ours has `mov r8,r1`. About 17
variants of the assignment and the test tried; `-fno-crossjumping` is worse.
