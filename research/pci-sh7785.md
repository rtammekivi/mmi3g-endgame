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

The best draft compiles to about 3300 instructions, of which 2700 equal the original in order and 2865 without the
registers; the original has about 3480. The frame is right (`0x394`). Everything is inlined into `main`; the helper names
are in the log texts. Shapes that hold:

- options in the order `B b c d h m p v w x default`; `rattr.msg_max_size = 0` after `nparts_max`;
- `find_ranges`: `pci_cpu_limit = pci_mem_limit = 0; pci_cpu_base = pci_mem_base = 0xffffffff; pci_io_base =
  pci_io_limit = 0; pci_io_alloc_base = pci_io_alloc_limit = 0;` (read from the reload registers 6, 7, 0, 6, 7, 0, 1, 2);
- `find_bridges` is the first statement of `scan_all`. It tests `hdr & 0x80` on a `uint8_t hdr` and has `switch (hdr &
  0x7f)` with `case 2` before `case 1` and a `default` that computes the three bus numbers too; `br->pri` is stored
  before `br->class`. `case 1` is `sub = v; pri = sub & 0xff; sec = (sub >> 8) & 0xff; sub = (sub & 0xff0000) >> 16;`
  with one `uint32_t sub` for the function: `sub` in r8 and `br` in r9 as in the original;
- `scan_all`: `v = (v >> 8) & 0xffff00; if (v == 0x60000 || v == 0x60400 || v == 0x60700) continue;`, `v` in the inner
  block;
- `PCI_Startup`: every error is `goto fail` (`fail: return -1;`); `pci_mech = i = 0;` before `if (pci_verbose > 3)
  dump_devices();`; one loop variable for the bridges (r9), another for the buses (r10); `if (!pci_verbose) return 0;`
  before the bus dump;
- the totals loop has a block-scoped `uint64_t` per window: `s0 = b->io_size; if (s0) { if (s0 < K) { io += K; s0 = K;
  b->io_size = K; } else if (s0 & (K - 1)) { s0 = (s0 + K) & ~(K - 1); b->io_size = s0; } io += s0; }`, K 0x1000 for I/O
  and 0x100000 for the two memory windows;
- `setup_pci_io`, `_mem`, `_pref`: `int attached = 0; int i;` first, `size = b->x_size` read again after the `if
  (!attached)` block, `if (pci > b->base) limit = pci + size - 1; else base = pci;`, 64-bit masks from the literal pool.
  The mem version takes `int bus, int devfn`, the other two `uint8_t`.

What differs, from the top:

- `find_ranges`: the original keeps `0x80000002` in r12 over the loop, ours the address of `pci_cpu_base`; forced into
  r12, everything up to `0x0804ac74` matches. The constant has 3 references over 216 instructions and loses to the
  addresses of `pci_cpu_base` (4 over 266) and `pci_cpu_limit` (4 over 276). Ruled out: statement orders, swapped
  operands and compares, chained assignments, a local for the constant (before, in or in the head of the loop), inline
  helpers around `xlate`, a window pointer, casts, a `while` loop. A variable shared with the I/O part gives r12, but the
  I/O part then uses it where the original loads the literal;
- the zero of the loop entry test at `0x0804ad88`: r13, ours r9 or r10;
- `find_bridges`, `case 2`: its config word and masks. Writing it like `case 1`, or changing the `default`, takes r6 out
  of the function's spill registers (the original has it) and some 600 instructions change register. Ruled out for
  `sub`: signed and unsigned types, declaration places, every order of the three numbers, `sub >>= 16` ahead of the log
  or in its argument, the forms of the list insertion;
- `scan_all`: same instructions, but `bus`, `&v`, `dev << 3` and the copy of `&v` are r13, r10, r11, r12, ours r10,
  r11, r12, r13. `bus` has 10 references over 218 instructions and is allocated first. Ruled out: loop forms, declaration
  orders and places, a function-wide `v`, `int bus` (150 instructions worse);
- the two copies of the "Low/High port" blocks (`0x0804b200`) are in another order (block frequencies);
- the rest of the totals loop (`0x0804b558` to `0x0804b6f0`) is the reload rotation carried over from above;
- mem setup (`0x0804c4e0`): base, bus and devfn in r12, r10, r11, ours has base in r10.

The spill set and the rotation run through the whole function, so work from the top and judge a change by the first
difference, not by the count.

## Waiting for the compiler: message handler (`0x08047a80`)

`src/pci-sh7785/io_msg.c` is committed but not in `layout/pci-sh7785.cobjects`. Built with a compiler that models
`movua.l` as an unspec on block memory, the whole binary is identical for both firmwares. The line for the layout is
`08047a80 src/pci-sh7785/io_msg.c .rodata=08050078 -O2 -fomit-frame-pointer`.

- With the repo's compiler only the two reads of `info->Class` (`0x080495a2`, `0x08049684`) differ, and the registers of
  the few reloads behind them: `movua.l` becomes `mov.l`. A read through a volatile packed pointer gives `movua.l`, but the
  one at `0x08049684` sits in the delay slot of a `bra`, where reorg puts no volatile reference. Plain reads are folded by
  the rescan in `C-BYTE-MATCH.md` ("`movua.l` that is a plain `mov.l`"): the function has six address-taken `uint8_t` and
  `uint16_t` locals. As arrays or structs they do not trigger it, but change the frame.
- `"%s: Header Type %x"` (`0x0804f940`) is a literal of `pci_free_resource.c`, referenced as `s_header_type`. It needs a
  global symbol before the handler can be linked, for the test build
  `objcopy --add-symbol s_0804f940=.rodata:0x30,global,object` on that object.
