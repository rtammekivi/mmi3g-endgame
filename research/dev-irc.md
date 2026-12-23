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
  line 353, `resize` 330).
- A log type that only derives from another (`E08051b08`, `E08051cbc`) inherits `read` and `operator=`; its log then
  calls the base entry's directly.
- Static initializers match as `if (int c = priority == 0xffff && initialize == 1)` per object (`hb/hbStaticInitGuards.cc`).
- `QNX_usage` is `dev-irc.use`, packed with `qnx_info.py --usage-raw`.
- `objend` lines list the functions that end an original object (zero fill after them).
- HB framework code ports from srv_drivehandler, dev-mv2trace and MMI3GApplication (`src/dev-irc/hb/hb*`, `mmi*`).

- Combined conditions are never truncated to a byte in this binary (no `extu.b` after `movt`/`or`): write `(a || b) != 0`
  or use an inline helper that returns `int`.
- `main` is the first function, so no asm unit precedes it: the `namepos` lines with its address are in `.dynsym` order
  and `build.sh` writes them into the empty first unit.

## Parked

- `CHBBacktrace::report(directory, extension)` (`FUN_0806a724`): opens `directory/name.extension`, holds the threads and
  writes the stack as checksummed `*!B` / `*!C` hex blocks. `caller` (`__builtin_return_address(0)`) is never merged with
  the saved `pr`, both only land in r13 in ours; the open point is the register of the scan pointer `p`. In the firmware
  `p` is r13 (it is also the `*!B` block's start: `p = start;` after the scan), `caller` and `end` are spilled and `write`
  is reloaded per use in the header block. What gets closest (4 differing instructions besides register names; everything
  up to the scan matches): `char *text = line;` for the line buffer, declared before `p = start`; `unsigned width = 70;
  if (width >= strlen(line) + strlen(word))`; one `int a = -1` for the three `-1` arguments; and a cse barrier
  (`while (0) { }`) after the `description` text and another before `strcpy(text, "*!C")`. With `p` pinned to r13 the
  saved `pr`, `strlen` and the line pointer fall into place, `caller` still takes r11: the `s_file` and `strlen` addresses
  must be live before the `sprintf` of the header. Ruled out: volatile, struct or by-reference `caller`/`start`/`end`, a
  flag around the scan, `put` as macro, by reference or with a barrier of its own, `s_file` bound early, the header built
  in an inline helper or with a nested `hbCrc32`, separate `-1` variables, run-once loops (the loop pass calls them phony
  and hoists nothing).
