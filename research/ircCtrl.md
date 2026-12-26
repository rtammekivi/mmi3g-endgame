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
- `tools/symunit.py` merges GCC's output for a source with the functions and literals it lacks, placed by firmware
  address; its output line says what is still from the firmware. It fails nothing by itself: read its `... is not in the
  executable` messages.
- Harman's objects come from the GCC 3.4.4 with the 4-byte `bool` (`$GCC_3_4_4_SJLJ`, `-fno-exceptions`) at `-Os
  -finline-limit=47`; unit-at-a-time then gives the original function order.
- `-fno-zero-initialized-in-bss`: `gi32VerboseLevel` and other zero pointers with an initializer are in `.data`.
- `dev-irc.h`'s wire structures are under `#pragma pack(2)`; `pack(push)` is not supported by this compiler.
- `HB_CHEAP_ASSERT` passes `__LINE__` and the source's file name (`HB_SOURCE_FILE`, also inside headers). Headers whose
  asserts are used have `#line` so that the numbers in the code are the original ones.
- `CGIrcCommandGetLogFile::getResponseFileData` is out of line in the original though it is one `add`; it has the
  `noinline` attribute, no body tried kept it out otherwise.

## Non-loaded sections

`.comment`, `.debug_*`, `.ident`, `.symtab`, `.strtab`, `QNX_usage` and `.shstrtab` are copied from the firmware file behind the
linked part (`tools/elftail.py`), which also zeroes the physical address of the headers that are not `PT_LOAD`.
