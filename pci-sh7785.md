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
