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
  writes the stack as checksummed `*!B` / `*!C` hex blocks. The best source has 4 differing instructions besides register
  names, and everything up to the scan matches except where `start`'s address is loaded:
  - `p = start;` again after the scan for the `*!B` block, `char *text = line;` ahead of the `hbCrc32` call, `unsigned width =
    70; if (width >= strlen(line) + strlen(word))`;
  - a cse barrier (`while (0) { }`) after the `description` text and one before `strcpy(text, "*!C")`;
  - lengths and crc held in shared variables (as `result` in `CGIrcTextFile`'s constructor) move the registers further
    towards the firmware's.

  What differs is `p`: r13 in the firmware, r11 in ours. `caller` (`__builtin_return_address(0)`) is only a neighbour of
  that, no pass merges it with the saved `pr`. In the firmware `p` and the spilled `caller` conflict with the registers of
  the `strlen` and `s_file` addresses (r10, r11) of the header block, and the line pointer (r12) kicked out the
  `write` address, which is reloaded per use. `p` does get r13 when its variable also takes the header's `strlen`, but
  then `caller` lands in r11. Ruled out: volatile, struct or by-reference `caller`/`start`/`end`, a flag around the
  scan, `put` as macro, by reference or with a barrier of its own, `s_file` bound early, the header built in an inline
  helper or with a nested `hbCrc32`, separate `-1` variables, run-once loops, `caller`'s variable reused for a length.

  The firmware's code is srv_drivehandler's backtrace writer in the same shape (`research/srv_drivehandler.md` has the
  frame facts and what gcse does to the header loads): a source for one ports to the other. The `start = sp + 1` form
  drops the `mov.l r8,@r8` store of `start = &start`; the `asm volatile` form of srv_drivehandler keeps it.

  Further: everything outside the header block matches, registers of the dump loop included, with the `asm volatile` form and `while (0) { }`
  behind `ThreadCtl(_NTO_TCTL_THREADS_HOLD, 0)` instead of behind the `description` text. In the header block (`p = start` to `text[0] = 0`)
  the firmware shares `strlen` (r10) and `&s_file` (r11) over both outputs but loads `write` for each, and `p` conflicts with r11. With empty
  `asm` references (`"+m" (s_file)`, dead compares on `p`) 40 of about 420 instructions still differ, all in that block or `p` itself. An output helper
  `put(text, bool echo) { if (echo) write(1, text, strlen(text)); write(s_file, text, strlen(text)); }` called with a constant `int echo = 0` gives
  the exact size and the reloads in the "not found" output without any trick, because the `int` to `bool` test only folds behind gcse; its
  `-1` is then shared with the header's and takes r8, which shifts the rest by one. Ruled out for the folded test: 170 conditions, 16 other
  bodies of its arm, both orders, the length in a local.
