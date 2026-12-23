# pci-sh7785

## Parked: `scan_device` (`0x080459a0`)

Reads one function's config header into a new `struct pci_devinfo`, walks its capabilities, sizes its windows
(`scan_windows`), sets up a CardBus bridge and assigns the interrupt. Literals from `0x0804fcac`. The best draft is 65 of
1440 halfwords off and cannot reach 0 with the compilers here: both copies of the bandwidth division call
`__sdivsi3_i4` through a pattern that clobbers neither r0/r1 nor r2/r3 (the original loads the address of `pci_verbose`
into r0 and `bandwidth` into r1 before the `jsr`). The `-m4a` pattern clobbers r0/r1, `-m4-single` clobbers r2. Shapes:

- `static inline` helpers for the CardBus bridge and the capability walk; the walk returns -1 itself, starts at
  `(hdr_type & 0x7f) == 2 ? 0x14 : 0x34` and loops `if (cap != 0) for (;;) { ...; if (cap == 0) break; }`;
- `dev->vendor = vendor = dw; dev->device = device = dw >> 16; index = 0;` and a `uint8_t index` in the search for an
  earlier device with the same ids;
- `if (cls == 0xb0000) return 0; if ((hdr & 0x7f) || (cls == 0x60000 && sub != 0x500 && (pci_force_other == 0 || sub !=
  0x8000))) return 0;` before the interrupt part, `rsrc_alloc_t` declared in its inner block.

What differs besides the division: `extu.b r1,r14; add #1,r14` for `index` (ours adds first), and the registers of
the zeroed `rsrc_alloc_t` fields (original: name in r2, both high words in r4, value in r7).

## Parked: `main` (`0x0804a660`)

The best draft has 2768 of about 3250 instructions equal in order and the right frame (`0x394`), but is about 100
instructions longer. Everything is inlined into `main`; the helper names are in the log texts. Shapes that hold:

- options in the order `B b c d h m p v w x default`; `rattr.msg_max_size = 0` after `nparts_max`;
- `find_bridges` is the first statement of `scan_all`. It tests `hdr & 0x80` on a `uint8_t hdr` and has `switch (hdr &
  0x7f)` with `case 2` before `case 1`; `br->pri` is stored before `br->class`;
- `scan_all`: `v = (v >> 8) & 0xffff00; if (v == 0x60000 || v == 0x60400 || v == 0x60700) continue;`, `v` in the inner
  block;
- `PCI_Startup`: every error is `goto fail` (`fail: return -1;`); the totals are `if (b->x_size) { if (b->x_size < K) {
  total += K; b->x_size = K; } else if (...) ...; total += b->x_size; }`; `if (!pci_verbose) return 0;` before the bus dump;
- `setup_pci_io`, `_mem`, `_pref`: `int attached = 0; int i;` first, `size = b->x_size` read again after the `if
  (!attached)` block, `if (pci > b->base) limit = pci + size - 1; else base = pci;`, 64-bit masks from the literal pool.
  The mem version takes `int bus, int devfn`, the other two `uint8_t`.

What differs:

- `find_ranges`: the original keeps `0x80000002` in r12 over the loop, ours the address of `pci_cpu_base`. Ruled out:
  statement orders, swapped operands, chained assignments;
- `find_bridges`: `and` with `0xff0000`, then `shlr16` on the same register (r8) in a branch's delay slot; ours merges
  the two or ends in r2. Ruled out: signed and unsigned types, a scratch copy of the register value, every order of the
  three bus numbers;
- the two copies of the "Low/High port" blocks are in another order (block frequencies), and the I/O and memory size
  slots are swapped;
- mem setup: base, bus and devfn in r12, r10, r11, ours has base in r10; add and mask register pairs in the totals loop.

## Not started: message handler (`0x08047a80`)

About 3950 halfwords. The attach path is inlined with its 64-bit arithmetic in stack slots.
