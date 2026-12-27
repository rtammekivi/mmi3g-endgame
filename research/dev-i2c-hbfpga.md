# dev-i2c-hbfpga

Harman's I2C resource manager for the H/B FPGA (`usr/bin/dev-i2c-hbfpga`, `PLABEL` `PL_qnx_dev-i2c-hbfpga_08362A`,
QNX 6.3.0 SP2 PSP10), GCC 3.4.4 SH4A C, 71 functions behind the asm-first link (ld 2.16.1, `hashorder split`), multicored's
recipe.

- Link: `crt1 crti crtbegin <units> libc.so.2 slog crtend crtn`, crt objects without `SHARED`; the slog is `$QNX_SLOG/slog.c` as in multicored.
- Harman's driver files (`hb_*`, `recv`, `send`, `init`, `dump_fpga`) need `-fno-unit-at-a-time` (functions in source
  order); the resource manager library and `hblog.c` need unit-at-a-time (static callees inlined, `_QNX_info` first).
- `qnx_info.py --pack --no-final-newline` (`QNX_usage` ends without a newline).
- The Ghidra bodies went through `bodies_pools.py`: a swallowed pool word dropped the `InterruptAttachEvent`,
  `InterruptUnmask` and `setprio` imports.

## Parked: movua.l

- `devctl_recv` (`0x08045fc0`), `devctl_send` (`0x08046340`), `devctl_sendrecv` (`0x080466e0`): the C in
  `devctl_recv.c`, `devctl_send.c`, `devctl_sendrecv.c` is not in `layout/dev-i2c-hbfpga.cobjects`. It differs in
  147/448, 190/464 and 167/592 halfwords, all from how the compiler treats unaligned loads:
  `gcc-3.4.4-sh4a-movua.patch` models `movua.l` as `sign_extract:SI` of an SI mem, which cse and combine turn into a
  plain `mov.l`, a reused value or `movua.l @rN+`. The firmware loads the field again with `movua.l @rN` every time.
  A diagnostic build with the pattern as `(unspec:SI [mem:BLK])` compiles all three byte for byte.
- `devctl_read_serial_cdrom` (`0x080425a0`): the same loads. With the diagnostic build 52/224 differ: the zero stored
  into `len` after a failed `hb_i2c_recv` comes from the register that holds `dev->mode`, ours from the one that holds
  the result of `hb_i2c_set_slave_addr`. `bus_speed.c` and `ctl.c` become one file with it.
- Ruled out with the repo compiler: `movua.l` as inline asm (volatile or not, `r` or `m` operands, `r0` register
  variable, `memory` clobber), volatile packed reads. `Sua` operands are not recognised in asm.
- With the repo compiler `devctl_recv` gets down to 8 of 446 halfwords: `len` and `stop` of the `iov` branch read through a `const volatile`
  packed pointer, those of the `mhdr` branch and the two `slave` fields through an inline that holds the value with an empty
  `asm ("" : "+r" (v))`. Left is the `set_slave_addr` call: the function pointer in `r2` (firmware `r1`), and the `movua.l @r14` of `addr` two
  places late. Mixes of those read forms for the six fields and the argument order through locals give nothing closer.
