# dev-irc

The InfotainmentRecorder (`usr/apps/dev-irc`): reads slog and filters messages into a buffer, log files and clients
(`ircUSBSDReader`, `ircDRIVEReader`, `GIrc*`). Harman's HB framework C++, about 1800 functions. `make dev-irc hnav`
links firmware asm with the C objects of `layout/dev-irc.cobjects`.

## Build facts

- The link is ndr's: `crt1 crti crtbegin`, every Harman object (`0x8042f3c`-`0x806d5a0`), libsupc++'s `pure.o`,
  `libsocket.so.2 libecpp-ne.so.4`, GCC 3.4's libgcc (ndr's set), `libc.so.2`, libc.a's `slog.o`, `crtend crtn`.
- `.ctors`/`.dtors` (19 entries each) are link sections.
- Imports in `.dynsym` without a relocation (over 50), `__sdivsi3_i4`, `strcat` and `__cxa_pure_virtual` were first
  seen ahead of their first remaining reference: `namepos` lines at the first unit.
- Harman's C++ is GCC 3.4.4 `-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop` (frame pointer
  kept), srv_drivehandler's flags; a source's `/* cflags: */` line overrides them. HB framework sources under
  `src/MMI3GApplication/hb` port with only their addresses changed, minus the members dev-irc does not have.
  `tools/ndrcheck.py --bin dev-irc <source>` is the compare loop.
- The log template (`irc/GIrcLogs.h`, one entry struct per log type in `GIrcLogEntries.h`) is instantiated in
  `GIrcLogs.cc`; the `add` members of eight types come from other units (`dev-ircQNX`, `GIrcSLogFilters`,
  `ircUSBSDReader`, `ircDRIVEReader`), told apart by the source file string of their assert. Each type's `decode` (log vtable slot 0)
  is a specialization in `GIrcLogDecode.cc` (with `CGIrcLogEntryFields::set`, the 3-byte RU timer reader), which declares
  the ones it defines `extern template` at its end. Their data parameter is `const unsigned char *const` (a plain
  pointer lets regmove fold `data + C` into it), limits stand on the left (`if (size <= length)`), and the offset `n`
  advances per field. Decodes of slog records read the
  time as a packed 2-aligned word and the source from `d_08074d28`. `0804e8a0` is the watchdog handler
  (`ircTrigger<62>`), not a decode. A unit
  that sees a derived entry's `operator=` inline calls the base one (`E0804801c` in `GIrcLogs.cc`).
- The entries' `read`/`write`/`operator=` (a base call plus per-field stream calls or copies) are in
  `GIrcLogEntryStreams.cc` on per-type field structs; `char *` offset access gives post-increment loads. The stream
  primitives they call are in `GIrcStream.cc`. The entry constructors and destructors are in
  `CGIrcLogEntry.cc`, except `E08048bb0`. Their members are typed in `GIrcLogEntryStreams.cc`: a
  byte buffer (`IrcBuffer`, assigned by `FUN_08068824`) and an older `CHBList<unsigned short>` (`operator[]` assert
  line 353, `resize` 330), whose own members are still asm.
- `QNX_usage` is `dev-irc.use`, packed with `qnx_info.py --usage-raw`.
- `objend` lines list the functions that end an original object (zero fill after them).
- HB framework code ports from srv_drivehandler, dev-mv2trace and MMI3GApplication (`src/dev-irc/hb/hb*`, `mmi*`).

- Combined conditions are never truncated to a byte in this binary (no `extu.b` after `movt`/`or`): write `(a || b) != 0`
  or use an inline helper that returns `int`.
- `main` is the first function, so no asm unit precedes it: the `namepos` lines with its address are in `.dynsym` order
  and `build.sh` writes them into the empty first unit.

## Parked

- `CGIrcLog<E080489f4>::decode` (`FUN_08051970`, 7 diffs): the only decode not in `GIrcLogDecode.cc`. Written like its
  neighbours it matches up to the last field: the firmware loads `ircTraceLevel` and compares it before `m_16`'s `or`
  and stores `m_16` in the `bf.s` slot, ours stores first. Object or reference access, record pointers, value locals, a
  limit local and argument types did not move it.

- `CGIrcTextFile::CGIrcTextFile(const char *)` (`FUN_08046020`, 12 diffs, `irc/GIrcTypes.cc`): opens (retried on
  `EINTR`), `fstat`s, reads the whole file into `new char[size]`. Structure and schedule match; the firmware keeps `fd`,
  `size` and the read count in r10, r11, r9, ours in r9, r10, r11. Declaration order, inline retry helpers for `open`
  and `read`, swapped compare operands and `&data[size - 1]` do not move them.

- `CHBBacktrace::report(directory, extension)` (`FUN_0806a724`): opens `directory/name.extension`, holds the threads and
  writes the stack as checksummed `*!B` / `*!C` hex blocks. `start` has its address taken, `end` is spilled after it. The
  firmware keeps `__builtin_return_address(0)` in r13 and copies it to a spilled `caller`; ours merges both into one
  register, which moves the rest. A volatile `caller`, a struct with `start`/`caller`/`end`, asm and separate declarations
  were ruled out. The line test is `70 >= strlen(line) + strlen(word)`, with the 70 on the left.

- `CGIrcLog<E08051b08>::read` and `CGIrcLog<E08051cbc>::read` (`FUN_08061370`, `FUN_080616a0`): they call an `add`
  of another ring buffer template (`FUN_080612c4`, `FUN_080615f8`, assert line 131 instead of 305); `GIrcLogs.cc`
  declares the two specializations so the template does not emit them.

- Static initializers `FUN_08052eb8`, `FUN_08069364`, `FUN_0806cc08`, `FUN_0806b434` (their `_GLOBAL__I/D` thunks are
  in C): the last init call has constant arguments (`FUN_0806b4fc(obj, 1, 0)`, `FUN_0806bc90(obj, 1, 0, 0)`,
  `FUN_0806b270` with stack arguments) and the firmware fills its `bt.s` slot from the fallthrough (`mov #1,r5`, or
  leaves a plain `bt`), where ours steals the fini part's `tst rI,rI` from the target: dbr predicted that branch
  not taken. `bool`/`int` return or parameter types, default arguments and an `if (g == 0) goto` did not move it.

- `HBHashTable::init` (`FUN_0806b790`, `hb/hbHashTable.cc`): `m_mask = size - 1; m_size = size; m_shrink = size >
  0x400 ? size >> 1 : 0; m_grow = m_size * 2;` then `new HBHashNode[m_size]` and a `next = 0` loop to a hoisted end
  differs only in `m_grow`'s copy: the firmware takes `mov r5,r1` (the parameter), ours the reloaded `m_size` in r8.
  `size * 2`, `size << 1`, `2 * size`, a `grow` local, `if`/`else` and reordered stores reschedule the whole block.

- `HBColorTable::read` (`FUN_0806ca3c`, next to `write`/`set` in `hb/hbColorTable.cc`): a `CHBTrace`, a
  `V08076fb8 buf(n * 3 + 1)` filled by the source's third virtual, then `buf >> valid` and `buf >> r >> g >> b` per
  entry into `set`, `hbLog` plus `trace.info`/`trace.error` on a size of 0 or a wrong size. The firmware keeps
  `this` and `id` in r12/r13 and spills `n` (`mov.w @(32,r14)` for the `mulu.w`); ours spills `this` and `id`.
  `int`/`unsigned`/`unsigned short` `n` and recomputing the size did not change the allocation.

- `CGIrcControlJob::sendLogFile` (`FUN_080663e4`, `irc/CGIrcControlJob.cc`, 16 diffs): `for (int i = 0; !found && i <
  ircLogCount(); i++) { log = ircLogAt(i); if (log && function == log->type()) { found = log; trace; fileName =
  found->fileName(instance); } }`, then open, seek by 2048-byte blocks and a read loop into `&reply.data + length`.
  Everything matches but the loop's registers: the firmware makes the virtual call through `found` (r10), ours through
  `log`, because GCSE's copy propagation replaces it (`-da` shows it). Other loop forms, a reused `log`, `while (0)`
  notes and testing `found` again did not stop that.
