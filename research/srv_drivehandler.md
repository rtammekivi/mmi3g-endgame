# srv_drivehandler

The disc drive handler (`usr/bin/srv_drivehandler`, CAM drive through `libmldr.so`): Harman's HB framework C++
(`HBOperatingSystemQNX`, `HBServices`, `CSGDriveHandlerStub`, `CSPLoaderControl*`), about 2300 functions. `make
srv_drivehandler` links firmware asm with the C objects of `layout/srv_drivehandler.cobjects`.

## Build facts

- The link is ndr's: `crt1 crti crtbegin`, every Harman object (`0x804375c`-`0x80743e0`), libsupc++'s `pure.o`
  (`src/ndr/supc++`), `libsocket.so.2 libecpp-ne.so.4`, GCC 3.4's libgcc with `_floatdisf` between `set_fpscr` and
  `divdi` (its two constants in `.rodata` ahead of `__clz_tab`), `libc.so.2`, libc.a's `slog.o`, `crtend crtn`.
- The two firmwares' files differ in one constant besides the load address: the checksum `main` passes to
  `hbRunProcess`, which `build.sh` defines for bnav.
- `.ctors`/`.dtors` (80 entries each) are link sections: every static constructor is in the Harman objects.
- Imports in `.dynsym` without a relocation (`clock_gettime`, `waitpid`, `spawnlp`, ...) and `__cxa_pure_virtual`
  (first seen through a vtable ahead of `SyncMutexLock_r`) take `namepos` lines at the padding after `FUN_080437f4`, the first unit that no C fills.
- Harman's C++ is GCC 3.4.4 `-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop` (MMI3GApplication's
  HB flags, frame pointer kept), not ndr's `-O2`; some units add `-fno-regmove` like their MMI3GApplication twins, `CHBProxyBase`'s constructor needs
  `-fstrict-aliasing` and the trace scope list `-fno-cse-follow-jumps`. A
  source's `/* cflags: */` line overrides the default. The HB framework sources under `src/MMI3GApplication/hb` port
  with their cflags and only their addresses changed. `tools/ndrcheck.py --bin srv_drivehandler <source>` is the
  compare loop. A ported `asmtree-syms` line names no import and no libc.a function (`slogf`): the link has no
  unit at those addresses.
- `QNX_usage` is `srv_drivehandler.use`, packed with `qnx_info.py --usage-raw`.
- Code hidden in literal pools (a function only a vtable or a pool word names) counts as part of the unit before it;
  each one is named at its own address.

## Parked

One Harman function is still asm; the other asm units are runtime and libgcc code.

- `0x080553f4`, the backtrace writer (836 bytes, twin of MMI3GApplication `0x0807ea8c`): opens the file, prints reason
  and context, freezes the threads (`ThreadCtl(2)`), searches the caller's address on the stack and dumps the stack in
  lines of 70 characters with a `hbCrc32` each. Best source differs in 33 instructions, registers aside:
  - Right so far: one `unsigned *entry` first holds `__builtin_return_address(0)`, then walks the stack, then is the
    first argument of the checksum; `cursor = (unsigned *)&cursor;` and then `asm volatile ("mov r15,%0" : "=r"(stack));
    cursor = stack + 1;` without clobbers; the line is written through a `char *`; `fits(70, strlen(line) +
    strlen(word))` as an inline `size >= length`; a do/while whose body ends in `continue` before the flush.
  - What differs: the "not found" output loads `strlen` and `write` again, and the header block has its own `strlen` (r10)
    and file address (r11), where ours shares them through gcse. `entry` is in r13 there and in r10 in ours.
  - Never-taken blocks with `strlen`/`write` calls before the output and at the top of the dump loop give the firmware's
    code for the first difference and `strlen` in the second, so at gcse time there was a second computation there. No
    real source for it is known.
  - Ruled out: all optimisation flags singly and in pairs, output helpers as function, macro, member or with a checked
    result, `pure`/`const` `strlen`, search and dump as inline helpers with copied parameters, flags for the open
    result tested again with and without `-fno-thread-jumps`, loop shapes, `asm` clobbers.
  - Frame facts: `cursor` at `0x214` (address taken), `caller` at `0x218` and `end` at `0x21c` are spilled; the saved `pr`
    is in r13 until it is stored into `caller`, then `entry` has r13. The header block keeps `strlen` (r10) and the file
    (r11), the context block `strlen` r9, `write` r10, file r12; the dump loop loads `strlen` inside the loop.
  - A `while (0) { }` after the context output or a never-taken `if (echo) write(1, ...)` on a constant local ahead of
    the "not found" output gives that block the firmware's code (classic gcse only replaces a load that one block
    reaches), but `caller` is then stored at the entry and `sprintf` takes r13.
  - Also ruled out: the locals in one struct (frame offsets move), `(void)&caller` and reference parameters (no
    effect), `volatile` `caller`/`cursor`, `do { } while (0)` around the output (no barrier in C++), empty `asm` as
    barrier, `caller` as an `asm` memory operand, `-fno-gcse`.
  - Untested lead: a `strlen`/`write` address that is loaded again per use can also be one gcse pseudo that global alloc
    left without a register (it is `REG_EQUIV` to the symbol, so reload loads it at each use). Then the blocks differ by
    allocation priority, not by what gcse saw: compare the `Register N used R times across M insns` lines of the lreg
    dump (26 pseudos compete in the draft) with the firmware's registers before looking for a second computation.
