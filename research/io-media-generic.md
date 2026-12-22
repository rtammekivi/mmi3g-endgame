# io-media-generic

Working notes for the io-media-generic whole link (`PLAN.md`): QNX's io-media with its stock graph modules, shipped by the
3G Basic only (`io-media-generic.fw := bnav`, `make bnav io-media-generic-verify`). `io-media-nvidia` is the High's.

## Build facts

- Old link layout, ld 2.15, with mme-becker's runtime objects (same build tag, `TAGID=2039@210807`): `crti crt1 crtbegin`
  without `SHARED`, `slog` at `08083400` behind libc. `src/io-media-generic/leftovers.txt` holds the linker memory in the
  `-z now` jump slots, as for io-media-nvidia.
- Link line from `.dynstr`: `A libasound B libsocket C libaoi libc slog`. The markers in `layout/io-media-generic.link` are not
  exact: libasound can sit anywhere between the first use of `strncpy` (`0804a774`) and of `sprintf` (`08050974`),
  libsocket between `send` (`0806db00`) and `itoa` (`0807b680`), libaoi after `select` (`08081964`).
- The link-time libasound lacks `strcat`, `__movstr_i4_odd`, `__movstrSI12_i4` and `__udivmoddi4` (`soshdr.py --drop`), and has the
  names libc defines as undefined.
- `layout/io-media-generic.bodies` comes from tracing the code from every pointer into `.text` and from each aligned start
  left over, with the `braf` tables (word and byte entries, relative to `braf` + 4) read as data. It covers every
  instruction. Ghidra's auto-analysis had not finished after ten minutes.
