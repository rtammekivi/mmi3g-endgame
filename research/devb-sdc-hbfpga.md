# devb-sdc-hbfpga

Harman's code is built with `-O2 -fno-regmove -fno-crossjumping -fno-unit-at-a-time` and a frame pointer; the PCI DMA
library is `-O2 -fpic`, the FPGA version code (`fmod.c`) the same plus `-fno-unit-at-a-time`. `-fno-crossjumping` shows as repeated epilogues and log calls,
`-fno-unit-at-a-time` as tables and strings in definition order.

In C: `bitmask.c`, `dx.c`, `module.c`, `info.c`, `sdc_hw.c`, `sdc_init.c`, `sdc_card.c`, the identification object (`sdc_ident.c`,
also `-fno-trapping-math`), the driver
object (`main.c`, `attach.c`, `sim.c`) and the PCI DMA library. The driver object was one file; it is split around the
parked `sdc_enumerate`. It sees `options` writable (`OPTIONS_OWNER`), every other object `const`.

## Parked: `sdc_enumerate` (`0x08050340`)

`sdc_enumerate.c` has the right instruction count (598) and every register right up to the last block. Two things are
left:

- The "Card has been removed" arm (`0x08050920`) lands one block too early. Block reordering puts a block off to its last
  round when its frequency is under 50 (5% of the loop header). Ours is 62 with the `goto` (prediction 30%), 103 without,
  51.7 with `goto` and `continue`; `sdcCardPresent() > 0` (21%) gives 43 and the firmware's order, but compares with
  `cmp/pl` where the firmware has `tst`. So the arm needs a prediction between about 15% and 24%.
- After the second `sdc_notify_launcher` the reload registers are off by one: `async` is in `r2` and the zero for
  `xpt_async` in `r1`, ours the other way round, and the scheduler then orders the block differently. An
  `asm("" :: "r"(0))` in front of the `max_path` line fixes the whole block, so the firmware's source has one more
  constant or spilled value there whose load is deleted after reload.

Ruled out: helpers for registration, `max_path` and the notification with every parameter list, locals for the path, the
event, `data` and `count`, other prototypes of `xpt_async`, a pointer to `sdc_ext`, all forms of `max`; for the arm every
mix of `goto`, `continue`, `break`, `switch` and `do`/`while (0)`, either order of the arms, an inline helper with
`return`, and `__builtin_expect` (too rare).

## Parked: `_pcidma_setup_fpga` (`0x080540c0`)

`pcidma_fpga_init.c`. Only the unaligned loads (`movua.l`) differ, as in dev-i2c-hbfpga's parked functions: a
diagnostic compiler that models `movua.l` as an unspec on block memory gives the original.
