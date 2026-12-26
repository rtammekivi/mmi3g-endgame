# ircCtrl

Command line client of the InfotainmentRecorder (`efs-system/usr/bin/ircCtrl`). `make hnav ircCtrl` and `make bnav ircCtrl`
build it from the same sources.

## The two firmwares

Same size, same loaded part, same `.symtab`. The files differ in 80 bytes: ten copies of the hash GCC puts into the name
of `CHBTraceScopeManager.cpp`'s unnamed namespace in `.debug_info` (`_258E388B_F0D0B6CD` on the High,
`_258E388B_D9298C71` on the Basic; the second half is the CRC of a random seed).

## Build facts

- One object per original `.cpp`, `-ffunction-sections`, linked with `--gc-sections` (ld 2.16.1, `-z now -z nocombreloc`):
  `crt1 crti crtbegin <objects> libsocket.so.2 pure.o libecpp-ne.so.4 <libgcc> libc.so.2 slog.o crtend crtn`.
  `layout/ircCtrl.units` lists the objects in link order (that of `.debug_info`) with their section starts.
- Not in the list: 13 objects of which the link kept nothing (`CGIrcControlJob.cpp`, `dev-ircQNX.cpp`, `HBTimerQNX.cpp`, ...).
  They only show in `.symtab`, `.dynsym` (names without a relocation) and the debug info.
- `.rodata` is one section per object, so the literals of functions the link removed are still there.
- crt objects as HDDSpinDown (QNX 6.3.2), libgcc and `pure.cc` as ndr, slog 1.17.
- libsocket's link-time copy had no `_DYNAMIC` in its table and does not import `fwrite` or `MsgSendv`.
- `tools/symunit.py` merges GCC's output for a source with the functions and literals it lacks; its output line says what
  is still from the firmware. It fails nothing by itself: read its messages (`out of order`, `literal ... is not next`).

## Non-loaded sections

`.comment`, `.debug_*`, `.ident`, `.symtab`, `.strtab`, `QNX_usage` and `.shstrtab` are copied from the firmware file behind the
linked part (`tools/elftail.py`), which also zeroes the physical address of the headers that are not `PT_LOAD`.
