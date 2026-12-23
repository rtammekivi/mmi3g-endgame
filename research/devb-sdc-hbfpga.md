# devb-sdc-hbfpga

Harman's code is built with `-O2 -fno-regmove -fno-crossjumping -fno-unit-at-a-time` and a frame pointer; the PCI DMA
library is `-O2 -fpic`, the FPGA version code (`fmod.c`) the same plus `-fno-unit-at-a-time`. `-fno-crossjumping` shows as repeated epilogues and log calls,
`-fno-unit-at-a-time` as tables and strings in definition order.

In C: `bitmask.c`, `dx.c`, `module.c`, `info.c`, `sdc_hw.c`, `sdc_init.c`, `sdc_card.c`, the identification object (`sdc_ident.c`,
also `-fno-trapping-math`), the driver
object (`main.c`, `sdc_enumerate.c`, `attach.c`, `sim.c`, one file in the original) and the PCI DMA library. The driver
object sees `options` writable (`OPTIONS_OWNER`), every other object `const`.

## Address ranges

| Text | Origin |
|---|---|
| `0x080423e0`-`0x08052e00` | Harman |
| `0x08052e00`-`0x08056120` | PCI DMA library, shared with deva-ctrl-hbfab/hbfacb (`_pcidma_setup_fpga` is asm) |
| `0x08056120`-`0x08056660` | FPGA version code (`fmod.c`) |
| `0x08056660`-`0x08056e00` | libgcc: `__set_fpscr`, `__ashldi3`, `__divdi3_i4`, `__udivdi3_i4`, `__udivmoddi4` |

## Parked: `_pcidma_setup_fpga` (`0x080540c0`)

`pcidma_fpga_init.c`. Only the unaligned loads (`movua.l`) differ, as in dev-i2c-hbfpga's parked functions: a
diagnostic compiler that models `movua.l` as an unspec on block memory gives the original.
