# pci-sh7785

## Parked: `detach_device` (`0x080474c0`)

Drops one attach of a device (the `0x114` count, an ocb's `nattach`), and when the last one goes: zeroes its BARs
and ROM in config space, frees the bridge windows and the IRQ (unless the parent bus is a CardBus bridge, class
`0x60700`), clears the ocb's slots, turns off decoding (`pci_disable_decode`) and powers the device down through its PM
capability. It returns `0x86` (`PCI_DEVICE_NOT_FOUND`) when `dev` is not in the device list. The draft is 5 of 608
halfwords off: the first copy of `d->attach` (`n`) is in r2, the original has it in r7 (`extu.b r1,r7; tst r7,r7` ...
`cmp/eq r7,r1; mov r7,r3`). Everything else matches with:

- `for (d = pci_devices; d; d = d->next) if (d == dev) { ...; goto out; } return ret; out: type = ...`: the attach count,
  the release and the ocb clear are inside the search loop, the class test and the power-down behind it (two separate
  `-1` registers, frame addresses not hoisted);
- `static inline int release(d)` for the BARs, ROM, windows and IRQ, returning 1 for a CardBus parent, else the prefetch
  flags; the BARs through `struct pci_res *r = &d->res[i]` declared in the loop body, the ROM through a pointer;
- `static inline int power_down(bus, devfn, cap, pm)` with `uint16_t cmd2, cmd, ctl = pm;`, and a signed 16-bit `pm`;
- `if (n) { if (ocb && ocb->nattach) { if (force && ocb->nattach == n) dec = n; else dec = 1; ... } else d->attach--; }
  else if (d->r11b) d->r11b = n;`, `if (type != 0x30000 && type != 0x60000) { if (type == 0xb0000) return ret; ... }`.

No difference for `n`: `d->attach` written out, `uint8_t`/`int`, the count update as an inline helper, `dec = 1` first (worse),
the variable shared with `i`, `type` or `pm` (worse), `n` reused for the later
tests, the ways to write the decrement and the update (about 1,400 combinations).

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
