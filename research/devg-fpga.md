# devg-fpga.so

QNX graphics driver for the Basic's Harman/Becker FPGA (GHuber, 2007, PL_qnx_devg-fpga_07505A), QNX DDK 6.3.2 structure.
Every function is exported, so `.dynsym` names them all. `src/devg-fpga/build.sh` links it from `layout/devg-fpga.link`
with firmware asm for what is not in C yet.

- Link order: driver objects, `libffb.so.2`, disputil (`disp_*`, `cache_*`), libgcc, `libc.so.2`, slog. The `@ffb` and
  `@libc` marker objects put the libraries there, which orders `.dynstr`.
- disputil, libgcc and slog (12f20-16260) are stock QNX code and stay in asm.
- The copy in `ifs-emg` (`lib/dll/devg-fpga.so`) is the same file: only `p_paddr` of the two `PT_LOAD`s differs, which
  mkifs sets. The card build repacks `ifs-root` and `efs-system` only, so that copy stays with the stock image.

## Parked functions

- `fpga_vcap_program` (vcap.c): 772 for 760 bytes. The C version gets `props->srcHeight` for the interlace test from
  global CSE (a pseudo live over the clamps), the original loads it again, which frees a register for `maxX` and `endY`.
  Declaration order, packing order, test forms and separate register values were tried.
