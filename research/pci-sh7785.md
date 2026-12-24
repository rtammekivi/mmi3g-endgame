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

The best draft (`out/drafts/pci-sh7785/main.c`) has 2712 of 3483 instructions equal in order, 2945 without the registers, and
the right frame (`0x394`); 3207 halfwords off, 80 instructions short. Everything is inlined into `main`; the helper names are in the log texts. Shapes that hold:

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

- `find_ranges`: the original keeps `0x80000002` in r12 over the loop, ours the address of `pci_cpu_base`. Both are
  hoisted; the address wins in `global.c` with 4 references over 270 insns (2.07) against 3 over 216 (1.53). One reference
  less to the hoisted address, or one more to the constant, would turn it. Ruled out: statement orders, swapped operands,
  chained assignments, a local or an inline helper for the constant, a `while` loop;
- `find_bridges`: `and` with `0xff0000`, then `shlr16` on the same register (r8) in a branch's delay slot; ours merges
  the two or ends in r2. Ruled out: signed and unsigned types, a scratch copy of the register value, every order of the
  three bus numbers, `sub >>= 16` ahead of the log, `(v & 0xff0000) >> 16` in one statement (combine makes `extu.b` of it);
- the two copies of the "Low/High port" blocks are in another order (block frequencies), and the I/O and memory size
  slots are swapped (no order of the totals' declarations or of their initialisation changes that);
- mem setup: base, bus and devfn in r12, r10, r11, ours has base in r10; add and mask register pairs in the totals loop.

## Parked: message handler (`0x08047a80`)

The resmgr `io_msg` handler `(ctp, msg, ocb)`, about 3800 instructions with every helper inlined. A draft with the
structure below has the right frame layout for most slots and about two thirds of the instructions equal in order.

- Frame: `mgrid != _IOMGR_PCI` returns `ENOSYS`; `memcpy(&reply, msg, combine_len)`; locals in the order `bus, devfn,
  reply, data (msg + 16), d = pci_devices, err, ret, wr, last, version, hardware, size = 0`; `MsgReplyv` and
  `_RESMGR_NOREPLY` at the end. The reply's device info is packed: `pci_dev_info` with one reserved word, then the
  I/O, memory base and limit words, 0xf0 bytes.
- Subtypes: 0-5 config read/write by bus/devfn, 6 and 7 by device handle (the size switch is behind the search loop,
  `goto found`), 8 and 9 find device/class, 10 present, 11 address translation, 12 version, 13 attach, 14 detach, 15 map
  irq, 16 rescan, 17 routing, default `ENOSYS`.
- Inlined helpers: `PCI_attach_device(handle, flags, index, info, ocb, err)`, `addup_resources`, `pci_alloc_irq`, the
  power-up code, the flag check, the searches by handle, vendor/device and class, rescan and release.
- Shapes that hold in attach: the `default:` case of the search switch repeats the three searches (gives `d` r10,
  `info` r11, `ocb` r12, `i` r13, `cmd` r14); `*err = 0` after the handle search and in the search arm; the "Busy" log in
  the common `if (*err)`; `cmd = 0` after `addup_resources`; `flags >>= 28; if (flags & 1)`.
- `pci_opt_h ? -1 : 1` in the flag check; `if (parent class != 0x60700) { if (irq valid) free }` in release.
- Shapes that hold in `addup_resources`: `continue` for an unused BAR, one `i` for the BAR, sort and assign loops, and
  `for (i = 0, e = ent; i < n; i++, e++)` in the assign loop.
- Rescan: one variable is both the device count and the index of the match loop (r14, with `p` spilled), set to 0 in its
  declaration; the match loop leaves with `goto`.
- Differs: `addup_resources` has `n` in memory (0x3c0) and `bus` in r13, ours the reverse, which shifts the slots of
  the sums by 4. `n` has 9 references and `bus` 7. Splitting the BAR test, `noinit` tests, the ROM entry, loop and
  `bus` initializer forms do not change it. Also open: the order of the case blocks (17, 0-10, 13, 11, 15, 16, 14, 12
  in the firmware), register details of the address translation and size dispatch, the store order in `pci_alloc_irq`.
