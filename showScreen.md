# showScreen

Harman's splash-screen tool from the 3GP firmware (`MU9498/tools/showScreen`), run from the SD card. Target is the SD
copy, sha256 `033174eb41f30a6197aac7fafcfbe22adcdeb0c637e9a43937ee90d20fd9bdd5`. The 3GP copy keeps its symtab, so its
FILE order and names guide the split: showScreen.c, GLayermanagerClientQNX.c, GLayermanagerClientResourcemanagerClient.c
(3.4.4), then QNX libimg statically linked (2.95.3, `-O -fno-delayed-branch -fno-function-cse`). SD libimg addresses
are the 3GP ones + 0x4e0.

Sources live in `sdcard/showScreen/`: it is SD-card only, so it stays out of `src/`. `make showScreen
showScreen-verify` builds it byte for byte; the original is the input `orig/sdcard/showScreen`.

## Build

- `layout/showScreen.units` lists the link in order with each unit's SD section ranges and flags: a unit whose C file
  exists is compiled, otherwise `tools/unitasm.py` writes it from the original. `layout/showScreen.parked` lists
  functions spliced in from the original (`tools/splicefn.py`); delete a line to unpark.
- Harman units, GCC 3.4.4: showScreen.c `-O` (source order, no unit-at-a-time), the two lmgr units `-Os
  -fno-rerun-cse-after-loop -fno-zero-initialized-in-bss` (puts `initialized` in `.data` before `mutex`); gas pads
  them. libimg units: 2.95.3 `-O -fno-delayed-branch -fno-function-cse`, `--no-pad-sections`, each with its `$IQ`
  `__SRCVERSION` (the cvt units have none).
- Link: ld 2.16.1 `-z now -z nocombreloc -s`, `crt1 crti crtbegin`, the Harman objects, `libgf.so.1`, libimg (behind
  libgf, or its imports land elsewhere in `.dynstr`), `libc.so.2 crtend crtn`. Every object is assembled
  `--isa=sh3e` for `e_flags` 8.

## Parked

- `io_stream_ctl` (io.c), 30/146: the original copies `arg` to r2 and reloads `bufsize` before `*size = s->bufsize`.
- `img_decode_dflt_setup` (decode.c), 6/310: at `d->flags |= alloc` the original loads the field into r2 and `alloc`
  into r3 off an address in r1; ours swaps them. Tried operand orders, a temp, `int` types, rc split.
- `img_cvt_argb1555oe_a8` (cvt_a8.c): same code, but `n` gets r0 instead of r3, so the head test can't use
  `and #128,r0`. Tried `(*s & 0x80)` casts, the swapped-16 form `(*s << 8) & 0x8000` (leaves a shll8).
