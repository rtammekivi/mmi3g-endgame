# devb-sdc-hbfpga

Harman's code is built with `-O2 -fno-regmove -fno-crossjumping -fno-unit-at-a-time` and a frame pointer; the PCI DMA
library and the FPGA version code are `-O2 -fpic`. `-fno-crossjumping` shows as repeated epilogues and log calls,
`-fno-unit-at-a-time` as tables and strings in definition order.

In C: `bitmask.c`, `dx.c`, `module.c`, `info.c`, `sdc_hw.c`, `sdc_card.c`, the identification object (`sdc_ident.c`,
also `-fno-trapping-math`), the driver
object (`main.c`, `attach.c`, `sim.c`) and the PCI DMA library. The driver object was one file; it is split around the
parked `sdc_enumerate`. It sees `options` writable (`OPTIONS_OWNER`), every other object `const`.

## Parked: `sdc_enumerate` (`0x08050340`)

`sdc_enumerate.c`, 634 of 768 halfwords by position; the instructions are mostly the same, the blocks are placed
differently. The original treats the card-changed branch (`if (async)`) as unlikely and puts the removal code far away
at `0x08050520`; ours takes it as even and falls into it, which also swaps the registers of `ext` and `slot`. Ruled
out: all orders and nestings of the `changed` and `present` tests, `continue` against `else`, one inline helper for
the slot, for creation and for removal with every return value, `__builtin_expect`.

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
