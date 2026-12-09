# showScreen

Harman's splash-screen tool from the 3GP firmware (`MU9498/tools/showScreen`), run from the SD card. Target is the SD
copy, sha256 `033174eb41f30a6197aac7fafcfbe22adcdeb0c637e9a43937ee90d20fd9bdd5`. The 3GP copy keeps its symtab, so its
FILE order and names guide the split: showScreen.c, GLayermanagerClientQNX.c, GLayermanagerClientResourcemanagerClient.c
(3.4.4), then QNX libimg statically linked (2.95.3, `-O -fno-delayed-branch -fno-function-cse`). SD libimg addresses
are the 3GP ones + 0x4e0.

Sources live in `sdcard/showScreen/`: it is SD-card only, so it stays out of `src/`. No build yet.

## Parked

- `io_stream_ctl` (io.c), 30/146: the original copies `arg` to r2 and reloads `bufsize` before `*size = s->bufsize`.
- `img_decode_dflt_setup` (decode.c), 6/310: at `d->flags |= alloc` the original loads the field into r2 and `alloc`
  into r3 off an address in r1; ours swaps them. Tried operand orders, a temp, `int` types, rc split.
- `img_cvt_argb1555oe_a8` (cvt_a8.c): same code, but `n` gets r0 instead of r3, so the head test can't use
  `and #128,r0`. Tried `(*s & 0x80)` casts, the swapped-16 form `(*s << 8) & 0x8000` (leaves a shll8).
