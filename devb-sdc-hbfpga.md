# devb-sdc-hbfpga

Built with `-O2` and a frame pointer (`mov r15,r14` in every function): cobjects lines take `-O2` without
`-fomit-frame-pointer`.

## Parked: `bitmask_snprintf` (`0x080423e0`)

pci-sh7785's `bitmask.c` with `-O2` has the original's shape and size (432 halfwords) but 335 differ on register
allocation: the original keeps `val` in the frame (`mov.l r4,@(12,r14)`, reloaded for `snprintf`) with `p` in
r12 and `buf` in r13, ours keeps `val` in r13. Its literals start the `.rodata` (`"%o"` at `0x08056e8c`).

## Parked: `dx_init` and `dx_fini` (`0x08042780`, `0x08042840`)

`dx_init(dx, a, b, c)` zeroes `dx` fields 0, 12-28 and stores `a`/`b`/`c` at 4, 8, 32; `dx_fini` frees the region
array at 12 and zeroes 12 and 16. Both start with Harman's inline assert on `dx != NULL` against the log block at
`d_0805beac` (`{code, level, -1, -1, id}`): module number 99 when `id` is -1, else the byte sum of `id`'s nibbles
(`sh < 32`, step 4); when `level >= 0`, `slogf(((mod + 0x898) << 20) | 0x4e22, code | 2, "%s: assert",
__FUNCTION__)`; then `abort()`. The function name is the first literal of each (`"dx_init"` at `0x08056e98`).
Drafts are 30 and 16 of 96 halfwords off: the original zeroes through two `mov #0` registers alternating (r1 at 0,
16, 24; r2 at 12, 20, 28) before the three argument stores; `dx->r00 = dx->nregion = dx->r18 = 0;` and a second
chain get the stores but ours schedules the argument stores first. In the nibble loop the original copies the sum
(`mov r4,r1; add r0,r1; extu.b r1,r4`) with `id` in r7 and 31 in r3, ours adds into the nibble (`add r4,r0`) with
the two swapped; `mod += x`, `mod = mod + x` and `mod = x + mod` give the same.
