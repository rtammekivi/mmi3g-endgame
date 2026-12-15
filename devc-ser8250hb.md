# devc-ser8250hb

io-char, libpm and libps build from PSSBSSProcess's sources (`devc-ser8250hb.deps`, names mapped by
`layout/devc-ser8250hb.redefine`). The Harman driver (`src/devc-ser8250hb/`) is GCC 3.4.4 `-m4a -O2
-fomit-frame-pointer`; `ser8250hb.h` holds the device structure as far as it is known (debug ring at `0x3bc`).

## Parked

- `dbg_get` (`0x08042a20`): one extra `mov r2,r1` before `shll2` in the original; the ring index is otherwise
  identical (`tail = r->tail; if (++tail == r->size) { tail = 0; r->tail = ret; } else r->tail = tail;`).
- `dbg_start` (`0x08042b80`): the original adds `0x3bc` as `mov r4,r8; add r1,r8` (ours loads the constant into r8)
  and returns `movt r1; mov r1,r0; add #-1,r0` (ours `movt r0`). Nested `if (r != NULL) { ... if (buf == NULL)
  free(*d); else {...} } return -1;` gives the block order.
- `fpga_modify` (`0x08042ee0`): the original zero-extends the loaded byte and builds `val & mask` in a copy
  (`mov r6,r2`); `in8()` gives the extension but adds one before the store.
