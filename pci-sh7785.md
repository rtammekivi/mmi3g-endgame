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
