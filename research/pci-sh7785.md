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
