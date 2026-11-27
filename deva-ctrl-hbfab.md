# deva-ctrl-hbfab

- Built with `$GCC_2_95_3`. Parked: `find_version` (`pcidma_fpga.c`, `0xd7e0`-`0xd844`, `layout/deva-ctrl-hbfab.park`).
  The firmware's comes from QNX 6.3.2's shipped 2.95 `cc1`, which predates the branch's `loop.c` biv-chain fix and
  leaves `&tab->b[6]` unreduced (WHOLE-BINARY.md); no source shape reproduces it under the branch.
