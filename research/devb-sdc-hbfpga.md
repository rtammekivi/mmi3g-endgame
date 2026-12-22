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
differently. The cause is the slot loop, not the `async` test: the firmware has the loop rotated by block reordering
(entry, the `changed` test, the latch, then the loop header at `0x08050398`, with a second copy of the latch behind the
identification error path), and GCC rotates only a loop it expects to run four times or more. Ours is counted as one
iteration (`loop iterations heuristics: 0.0%` in the `-db` dump), so the back edge gets no weight and the trace runs
entry, header, `async` test, `changed` test and stops. The original compiler therefore did not know the iteration
count when it predicted branches, although the final code tests the counter against zero like ours.

Rotation and the firmware's first trace come out with any of: a second assignment to the counter inside the loop
(`while` with `slot++` before each `continue`), a bound read from a `const` array or struct, a test that is not on the
counter itself (`slot + 1 <= 1`, a `next` variable), or a branch between `slot = 0` and the loop. All of them leave
extra code (16 to 48 halfwords): a `cmp/hs` against 1 for the `tst`, or more latch copies. No rotation: `do`/`while`,
`slot == 0`, `!slot`, `slot <= 0`, a signed or narrower counter, a `static const` scalar bound or start, `sizeof` as
bound, a start value from an inline function, the counter preset at its declaration.

Ruled out before: all orders and nestings of the `changed` and `present` tests, `continue` against `else`, one inline
helper for the slot, for creation and for removal with every return value, `__builtin_expect`.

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
