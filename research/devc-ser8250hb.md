# devc-ser8250hb

io-char, libpm and libps build from PSSBSSProcess's sources (`devc-ser8250hb.deps`, names mapped by
`layout/devc-ser8250hb.redefine`). The Harman driver (`src/devc-ser8250hb/`) is GCC 3.4.4 `-m4a -O2
-fomit-frame-pointer -fno-regmove -fno-crossjumping`; it follows QNX's published devc-ser8250 sources.

## Parked

- `io_write` (`0x0804bfe0`) is PSSBSSProcess's `0x082321a0`; see the entry in `research/PSSBSSProcess.md`. It is the only
  function left besides libgcc and the `_Salloc_*` allocator.
