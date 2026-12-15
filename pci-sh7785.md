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

## Parked: the config space accessors (`0x08042ac0`-`0x080432a0`) and `find_bus` (`0x080433c0`)

These are `PCI_read_config8/16/32`, `PCI_write_config8/16/32` and `find_bus`. Their literals (`0x0804f6b0`-`0x0804f74c`)
are each function's `__FUNCTION__` followed by its format (`"%s: status %x"` once, after `PCI_read_config8`).
`pci_command.c` sits between them, so they become two C files around it, or one once both match. The accessors call
`pci_hw->funcs->read/write` (`d_080525f8`, offsets 16 and 20) with the handle `d_080524dc`, `4` and a buffer or
value on the stack. They return `PCI_BUFFER_TOO_SMALL` when more than 256 bytes are asked for, and
`PCI_BAD_REGISTER_NUMBER` for a misaligned offset.

- `PCI_read_config32` is 9 halfwords off: `status` and the buffer pointer swap r8/r9, and the pointer increment
  falls after the `cmp/hs` instead of before it. The closest shape is `&buf[i]` with `offset += 4` in the `for`.
  These were worse: `buf++` in the header or the body, a local pointer, `offset + i * 4`, a signed `count` and
  `unsigned` bus/devfn.
- The 8- and 16-bit accessors need `int words = (count + 3) >> 2` (`shlr2`, then signed compares). The original
  then jumps to the loop test at the bottom (`bra`). Ours duplicates the test in front of the loop. Moving the
  `offset & ~3` into the `for` init or before the clamp made no difference, and neither did a `while` loop.

## Parked: `alloc_bus` (`0x08043480`)

Allocates a bus and its resource block (`calloc(1, 16)`, `calloc(1, 0x70)`), links it under `find_bus(pri)` or
as the root, matches it against the bridge list and names it `bus%02d`. Its literals are `0x0804f74c`-`0x0804f76a`.
The best draft is 62 of 320 halfwords off: everything matches except the walk to the last sibling
(`p = p->child; while (p->next) p = p->next; p->next = bus;`). The original keeps the entry test in its own block
(`mov.l @(8,r0),r1; tst r1,r1; mov r1,r0`) and jumps back to its `bt` from the body, with the exit block placed after
the not-found branch; every shape here gives the one-block loop `mov r0,r9; mov.l @(8,r0),r0; tst r0,r0; bf`. Tried:
`for`/`while`/`do`, `goto` loops, `for (;;) { if (...) break; }`, a separate `q`, `-fno-crossjumping` (worse
elsewhere). `p` is one variable for the root, the parent and the walk (r9), `last_bus + 1` is compared as
`(uint8_t)(pci_last_bus + 1) < sec` and stored by `pci_last_bus++`.

## Parked: `configure_bridge` (`0x080443e0`)

Sets up a PCI-PCI bridge: bus numbers in config dword 0x18, bus master, then the I/O, memory and prefetchable windows
(0x1c/0x30/0x32, 0x20, 0x24/0x28/0x2c) into the bus's `io_*`, `mem_*` and `pmem_*`, checked with `check_range` and
reserved with `reserve_resource`. Literals `0x0804f9bc`-`0x0804fa8f` (the last 8 bytes are the DImode
`0xfff00000ULL` mask from the constant pool). The draft is 242 of 1024 halfwords off with the same block layout:
the whole header-type-1 part is inside `if (hdr == 1) { ... } return 0;` (an early `return 0` moves the verbose
block), the window compares are `limit >= base`, and the prefetchable upper dwords go through a separate `tmp`
(`upper = 0; if (dw & 0xf) { read(&tmp); upper = tmp; }`). What differs: the `else` branches that zero a window
store registers the original takes from the window's own value registers (`mov #0,r6..r9` for the memory window,
r6/r7 for I/O), where ours loads a fresh zero pair into r1/r2 and fills the `bf` delay slot with it; the register
choice for `upper` follows from that. `b->x = b->y = 0`, two statements in both orders, `memset` and `0ULL` gave
the same code.

## Parked: `detach_device` (`0x080474c0`)

Drops one attach of a device (the `0x114` count, an ocb's `nattach`), and when the last one goes: zeroes its BARs
and ROM in config space, frees the bridge windows (`0xf8`, `0xc8`, `0xe0` through `pci_free_resource`) and the IRQ
(unless the parent bus is a CardBus bridge, class `0x60700`), clears the ocb's slots, turns off decoding
(`pci_disable_decode`, `0x08043340`) and powers the device down through its PM capability (`0x11d`/`0x11e`, logs
`"Powered down bus %x - devfunc %x"`, `0x08050000`). It returns `0x86` (`PCI_DEVICE_NOT_FOUND`) when `dev` is not in
the device list. The draft is 501 of 608 halfwords off with the same registers and frame (16 bytes: two command
copies, the PM word, the zero word, the prefetch accumulator). These shapes fixed parts of it:

- the body inside the search loop (`for (d = ...) { if (d != dev) continue; ...; return ret; } return ret;` with
  `int ret = 0x86;` and `ret = 0` before the ocb clear), which gives the duplicated entry test and the shared exit;
- `!d->r119 && cls && ...` (the right operand plain, so fold merges the first two into `movt`/`negc`/`and`), the same
  for `!d->r119 && !keep` and `(pm & 3) && (!d->r119 && cls)`;
- a `struct pci_res *` walking `d->res` beside `i` and `reg` in the BAR loop.

What differs is block placement: the original keeps the `attach == 0` path inline and moves the other arm, the BAR
clearing body (from `zero = 0`), `d->attach--`, the IRQ free, the decode-disable call and the ROM write out of line
behind the main path; ours keeps the BAR body inline. Swapping the `if (n)` arms and nesting the four conditions
differently did not move it.

## Parked: `setup_pci2pci_bridges` (`0x080464c0`)

Walks the devices on `bus`, and for each PCI-PCI bridge (class `0x06`, header 1) finds or adds its entry in the bridge
list (`d_08052450`, count `d_08052454`, 12-byte entries with the class at 8), calls `configure_bridge` with the
secondary bus (the entry's, else `pci_last_bus`), or for a CardBus bridge (header 2) reads it from config byte 0x19
(zero: `pci_cur_bus ? (func > 1 ? d_0805246a : pci_cur_bus) : pci_last_bus`), then `scan_device` and a recursive
call; when that returns 0 it runs `traverse_back` (a static function inlined here: its `__FUNCTION__` is
`0x0804fe74`), which fixes the parent bridge's bus numbers in dword 0x18 and the `sub` of every bus up the chain.
Literals `0x0804fe5c`-`0x0804feee`; the traverse log format is `s_0804f9e8`, shared with `configure_bridge`. The
draft is 102 of 720 halfwords off with the same frame, block layout and spill slots; what is left is register choice
alone: the original loads `pci_verbose`'s address into r1 and the constant 2 after it, keeps `dev` in r0 across its
increment and compare, and uses r2/r6/r7/r0 for the stack-address and zero temporaries where ours picks r1/r6/r7.
These made no difference: declaration orders, `traverse_back` after its caller or `inline`, the `dev` loop as
`do`/`while (++dev < 32)` or `<= 31`, and `return ret` for the bus-count exit. `unsigned` locals in `traverse_back`
or a `uint8_t devfn` are worse. Shapes that got it there: `if (br->sec) secbus = br->sec; else secbus = pci_last_bus;`,
the ternary for the CardBus default, `cur` declared after `pdevfn`.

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

## Parked: `errmon_thread` (`0x0804e680`)

The PCI error monitor thread `errmon_start` creates: attaches `errmon_isr` to IRQ `0x2035`, pushes `errmon_finish` as
a cleanup handler, unmasks the PCIC error interrupts (`0x43ff` at `regs + 0x118`, `0x380f` at `+ 0x134`) and loops on
`InterruptWait`, reading IR/AIR/CIR (`+ 0x114`/`0x11c`/`0x120`) and AINT/BMIR (`+ 0x130`/`0x138`) and logging them
through `bitmask_snprintf` with the tables at `d_08050bf0`, `d_08050bd4`, `d_08050bac`, `d_08050b80`. Literals
`0x08050ec4`-`0x08050f77` follow `errmon.c`'s. The draft is 2 of 368 halfwords off: after `InterruptAttach` the
original has `cmp/pz r0; add #4,r15; bt.s; mov.l r0,@(8,r12)` (the `em->id` store in the delay slot), ours `cmp/pz;
mov.l r0,@(8,r12); bt.s; add #4,r15`. Ours expands the store before the deferred argument pop; the original's pop
comes first. No difference from `em->id = ...; if (em->id < 0)`, a `ret` local, a block-local `id`, `?:`/`&& 1`
around the test or `errno != EOK`; storing `em->id = ret` after the failure block moves it past the cleanup push.
What matched the rest: `char bits1[256], bits2[256], msg[512]` declared inside the `for` (the cleanup handler sits
at `sp + 0`), `bmir = cir = air = 0;`, and AIR and CIR read before IR is written back.

## Parked: `sh7785_read` and `sh7785_write` (`0x0804d720`, `0x0804d820`)

The SH7785 module's config space `read` and `write` hooks (`pci_hw_funcs` slots 16 and 20): reject `bus > 0xff`,
device `(devfn >> 3) & 31 > 15` and function `devfn & 7 > 7` with -1, write `0x80000000 | bus << 16 | dev << 11 |
func << 8 | reg` to PCIPAR (`regs + 0x1c0`) and read or merge PCIPDR (`+ 0x220`) per size 1/2/4; `write` takes the
value itself as its last argument, shifts it for every size and masks with `0xff`/`0xffff` or all ones. The draft
has the original's control flow but not its registers (32 and 90 of 128 halfwords): the original computes the
device in the `devfn` register (`r6`, read) or a copy (`r3`), the function in `r0` with `and #7,r0` in the first
branch's delay slot, keeps `0xff` in `r8` for both the bus test and the byte mask (write, one saved register where
ours needs two), and addresses PCIPAR as `@(r0,r2)` with `regs` in `r0`, PCIPDR through one `regs + 0x220` pointer
(write) or `@(r0,r3)` (read). No change from `in32`/`out32`, separate `func`/`dev` declarations or the function
number assigned first.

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
