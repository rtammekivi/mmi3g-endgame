# pci-sh7785

## Parked: the config-file loader (`0x08042400`)

The loader that reads `/proc/boot/pci.cfg` (falls back to the EDOSK7780 IRQ map, tokenises each line into the
command table in `config.c`, then logs one `PCI IRQ slot %d` line per slot). It stays in asm behind `config.c`; its
literals follow the command strings (`0x0804f44c`-`0x0804f500`). The best candidate is 83 of 448 halfwords off,
same size and branch layout. It has these shapes:

- `if (file != NULL) { fopen, goto fail } else { file = default; fopen or memcpy the default map }`;
- `for (;;)` around `fgets`, with `feof` running the print loop inside it and `ferror` jumping to `fail`;
- the tokeniser uses its own index: `for (cfg_argc = k = 0, start = 1; cfg_line[k] != '\0'; k++)`;
- the init loop and the print loop share `i` and `j`.

What still differs:

- Default-file branch: the original loads the path into r0 and stores `file` through `r6 = sp + 124`,
  `@(36,r6)`, then fills the delay slot of the branch into it with `mov #124,r6`. Ours loads the path into r6 and
  stores through r0. These made no difference: `fopen(file = "...")`, `file = ...; fopen("...")`, and fopen
  outside the `if`.
- The `fclose` on the command-error path goes through r0 in the original and through r2 in ours.
- Print loop: the original keeps `any` in r12 and the bound 6 in r13, and reloads `snprintf` for each call. Ours
  hoists `snprintf` into r13 and keeps `any` in r1. These were worse:
  - `any = 1` before the call: it gets r12/r13, but `snprintf` moves to r14 and `i` is spilled;
  - `any++`, `any |= 1`, `any = 0` before the first call, `j <= 6`;
  - the print loop as a static function (inlined, but `i`/`j` no longer shared with the init loop);
  - the print loop after the main loop.

## Parked: `alloc_bus` (`0x08043480`)

Allocates a bus and its resource block (`calloc(1, 16)`, `calloc(1, 0x70)`), links it under `find_bus(pri)` or
as the root, matches it against the bridge list and names it `bus%02d`. Its literals are `0x0804f74c`-`0x0804f76a`.
The best draft is 62 of 320 halfwords off: everything matches except the walk to the last sibling
(`p = p->child; while (p->next) p = p->next; p->next = bus;`). The original keeps the entry test in its own block
(`mov.l @(8,r0),r1; tst r1,r1; mov r1,r0`) and jumps back to its `bt` from the body, with the exit block placed after
the not-found branch; every shape here gives the one-block loop `mov r0,r9; mov.l @(8,r0),r0; tst r0,r0; bf`. Tried:
`for`/`while`/`do`, `goto` loops, `for (;;) { if (...) break; }`, a separate `q`, `-fno-crossjumping` (worse
elsewhere). `p` is one variable for the root, the parent and the walk (r9), `last_bus + 1` is compared as
`(uint8_t)(pci_last_bus + 1) < sec` and stored by `pci_last_bus++`. `else { p = p->child; if (p->pri == pri) { while
(p->next) p = p->next; p->next = bus; } }` gives the original's first iteration and its `mov r1,r0`, but still not the
shared `bt`; about 450 shapes, inline helpers included, did not.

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
the variable shared with `i`, `type` or `pm` (worse).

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

## Parked: `scan_windows` (`0x08044f80`)

Sizes the six BARs (one for a CardBus header) and the ROM with `bar_size`, adds them to the bus totals in
`struct pci_bus` (`io_size` 0x18, `mem_size` 0x20, `pmem_size` 0x28), range-checks with `check_range` and either
writes the BARs back masked (`alloc == 0`, from the decode bits `pci_disable_decode` returned) or translates and
`alloc_resource`s them. Literals `0x0804fae0`-`0x0804fcac`: the IO and ROM checks pass `(uint64_t)bar & 0xfffffffc`
and `& 0xfffffffe` (the DImode constants at `0x0804fc9c`/`0x0804fca4`). The draft has the original's control flow
and literals but is ~1110 of 1296 halfwords off on register allocation: the original keeps `i` in r14, the `res`
pointer in r8, `bus` in r12 and `reg` in r13 with a 72-byte frame (spills `is64`, `alloc`, `nbars`, `cls`, `cmd`,
`b` at 48-68). Ours spills `i` as well (76 bytes): the high word of the DImode `addr & ~0xf` masks expands to a `-1`
pseudo that CSE shares across the `check_range` call, and global alloc gives it r8. No difference from `~0xf`,
`~0xfULL`, `-16LL`, separate variables for the ROM and the final dump loop, or `&dev->res[i]` instead of a pointer
induction variable. `addr = bar;` before the 64-bit test (not an else) and no `upper = 0` are what the original has.

## Parked: `sh7785_scan` (`0x0804dd80`)

The SH7785 module's bus scan (`hw_funcs` calls it after `sh7785_pcic_init`): probes 16 devices (and functions 1-3
when config byte 0x0e is nonzero) into `d_080525b8` (`uint8_t [16][4]`), writes all ones to every BAR, then assigns
I/O BARs downwards from `0x200000` and memory BARs downwards from `0xe0000000` (above `0xc0000000` plus the host
bridge's own BAR when `pci_default_board` is 0), largest first, and sets the latency timers from `d_080527fc`.
Literals `0x08050c58`-`0x08050d68`. The draft (in the drafts branch) is 595 of 736 halfwords off and 48 halfwords
short. What got it closer: the probe loop as `do { ... } while (++i <= 15)` (a `for` keeps the bound 15 in one
pseudo for the copied top test and the latch, and loop.c hoists it), the function loops breaking at the first absent
function, the memory test as `... && (v & 1) == 0` (gives the `xor #1`/`and #1` arm), `if/else` stores for the
function flags. What differs: the original keeps `dev` of the BAR loops in memory at `sp + 0` (and `dev << 11` in r13),
then top, best, best devfn/bar and the memory base at `sp + 4`-`sp + 20`; ours keeps `dev` in r2/r3 with
caller-saves around each call. Declaration orders, `(void)&dev` and a `uint8_t` copy of the probe index made no
difference.
