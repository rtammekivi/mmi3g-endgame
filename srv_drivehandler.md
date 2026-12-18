# srv_drivehandler

The disc drive handler (`usr/bin/srv_drivehandler`, CAM drive through `libmldr.so`): Harman's HB framework C++
(`HBOperatingSystemQNX`, `HBServices`, `CSGDriveHandlerStub`, `CSPLoaderControl*`), about 2300 functions. `make
srv_drivehandler` links firmware asm with the C objects of `layout/srv_drivehandler.cobjects`.

## Build facts

- The link is ndr's: `crt1 crti crtbegin`, every Harman object (`0x804375c`-`0x80743e0`), libsupc++'s `pure.o`
  (`src/ndr/supc++`), `libsocket.so.2 libecpp-ne.so.4`, GCC 3.4's libgcc with `_floatdisf` between `set_fpscr` and
  `divdi` (its two constants in `.rodata` ahead of `__clz_tab`), `libc.so.2`, libc.a's `slog.o`, `crtend crtn`.
- `.ctors`/`.dtors` (80 entries each) are link sections: every static constructor is in the Harman objects.
- Imports in `.dynsym` without a relocation (`clock_gettime`, `waitpid`, `spawnlp`, ...) and `__cxa_pure_virtual`
  (first seen through a vtable ahead of `SyncMutexLock_r`) take `namepos` lines at the first asm unit (`FUN_0804378c`; the first function is C).
- Harman's C++ is GCC 3.4.4 `-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop` (MMI3GApplication's
  HB flags, frame pointer kept), not ndr's `-O2`; some units add `-fno-regmove` like their MMI3GApplication twins. A
  source's `/* cflags: */` line overrides the default. The HB framework sources under `src/MMI3GApplication/hb` port
  with their cflags and only their addresses changed. `tools/ndrcheck.py --bin srv_drivehandler <source>` is the
  compare loop. A ported `asmtree-syms` line names no import and no libc.a function (`slogf`): the link has no
  unit at those addresses.
- `QNX_usage` is `srv_drivehandler.use`, packed with `qnx_info.py --usage-raw`.

## Parked

- `FUN_0804c32c`, `FUN_0804c964` (8-byte struct copied from a global into `*r4`) and `FUN_0805aea4` (table lookup
  forwarded to `FUN_08055810`): the firmware loads the pool word ahead of the `r14` push; ours after it. A
  constructor member init, a by-value return and a local temporary did not move it.
- `FUN_08061400` (`CSPLoaderControlImpl::processEventSlotInfo`, slot loop between the two status loops of
  `CSPLoaderControlImpl.cc`): the second loop and the `changed` store match with an inline `LoaderInfo
  &getInfo()` on the status (`status.getInfo().slots[i] = lookup(si.status[i])`, the exit store reusing the loop's
  `r12`). The first loop keeps `i` in `r8` unreduced (`shll2; add si; @(4,r1)`, `add #1` before the print); ours
  either copies `i`/`i + 1` through `r2` (`for` with `i + 1`, `int i`, a `slot` local) or strength-reduces to
  `@r10+` (`i++` before the print, `do`/`while`, `++i` argument, a `const int *` walk).
- `FUN_08065554` (`CPollingThread` constructor: `CHBWorkerThread` base, `m_state(0)`, `m_frequency(cfg.frequency)`,
  `m_wrapper(CPMldrWrapper::instance())`, `m_count(0)`, retries `1000 / f * 180` and `* 3` or 1000 and 5, a local
  `MldrSettings` from the config passed to `configure`, then `reopen()`): the firmware computes `&cfg.mode` into `r11`
  in the prologue and `this + 64` into `r7` only before the branch; ours hoists `this + 64` into `r11` and `&cfg.mode`
  into `r12` (one more saved register). A `const unsigned char &` for the mode and a pointer local for the second
  retry count change nothing.
- `FUN_08060908` (`CPTracePersistence::read`: `m_size = 0`, `sprintf` the path, `fopen "rb"`, a `for (;;)` loop of
  `fread` into a 256-byte buffer, `break` on 0, the buffer's `CHBStream` base `write(data, n) != n` traced as an
  error, `fclose`): the code is the same but the firmware also saves `r12`, which nothing uses. A `char *p = data`
  pointer, `n` outside the loop, `while`/`> 0` forms and a `written` local do not add it.
- `FUN_08049010`: the lifted twin's body list has stray extra ranges; the port diffs throughout.
- `FUN_0804c9a4` (`S(short s, int id)`: zero the word at 4, store the short there, `id`, `-1` for `0x7fff`): the
  firmware zeroes through `r2`, ours `r1`; a union, an `int` field with a `short` cast, a function form, a `P()`
  value-initialized member and a zero local all give `r1`.
- `FUN_08050f36` (`a == o.a && b >= o.b` on two `unsigned short`): the firmware computes `this + 2`, loads, then
  `&o + 2` into the same `r1`; ours computes both addresses first. Member and free forms, `short` casts, `!(b <
  o.b)` and an asm barrier after the first load do not change it.
- `FUN_08062980` (ctor: base `FUN_080718cc(name, 13)`, vptr, `m2f8 = 0`, an 8-byte member zeroed): the firmware
  stores the second member's low word as `mov.l r2,@(0,r1)`; two `int` stores, a pair struct with an inline ctor
  give `@r1`, a `long long` member gives `@(0,rN)` but its own zero registers and the high word first.
- `FUN_0806cafc` (`this == &o` or `a == o.a` and `memcmp(b, o.b, 0xbc) == 0`): the firmware returns the `bf.s`
  slot's `movt r0` with `a` in `r2`; `bool r = a == o.a; if (!r) return r;` gives the `movt` with `a` in `r1`, an
  `int r` the registers with `mov #0,r0`.
- `FUN_0804a708`: the firmware spills a global's address to a stack slot across the calls; a struct with an inline
  destructor holding it gives 25 differences.
- `FUN_0804ea9c`: one difference, the `cmp/eq` operand order of `(unsigned short)e->m8` against `m120`; swapped
  operands, a local and member forms don't flip it.
- `FUN_0804aeb0` (`if (!*find(reg.list)) add(&reg, v)` with a `const int &` temporary): the firmware's `bf.s` takes
  `add #4,r14` from the epilogue and the fall-through undoes it with `add #-4,r14`, so its fall-through was not
  ownable; an early `return`, a block-scoped temporary and `long`/`unsigned` reference types fill it from the
  fall-through.
- `FUN_08058a78` (`if (p && --p->ref == 0) { empty count-down loop over p->n; FUN_08054dcc(p); }`, member at 96, no
  sibcall): the firmware's loop has its exit test copied in front (`n - 1 == -1` once, then the loop on `n - 2`);
  `while (n--)`, `while (--i != -1)`, an `i < n` loop and a loop over an element array with an inline empty
  destructor all give the single-block loop.
- `FUN_0804b8ec` (`h = *find(reg.list)`; `use(h, v)` or `hbAssertFailed(89, file)`, both sibcalls): the firmware
  fills the `bf.s` with the target's `mov r8,r5` and loads the file before the line; ours leaves `bf` unfilled and
  loads the line first. `if (*p)`/`if (!*p) return`/`if (h == 0) ... else` forms all give ours.
- `FUN_0805d42c` (`int Q::append(N *n)`: assert `*tail == 0` at line 60, `n->next = *tail; *tail = n; tail =
  &n->next; return ++count;`): matches except that the firmware keeps `this` in `r8` and `n` in `r9` and builds
  `&n->next` in `r1`; ours swaps them and steps `r8`. A free function, a `nx` local and statement orders keep ours.
- `FUN_08047084`, and the same shape at `FUN_08046bac`, `FUN_080490b8`, `FUN_0804adac` (`hbListCopy` through `memcpy`: return on a null pointer, assert line `0x9f` on `n < 0`,
  `memcpy(dst, src, n * 4)` on `n > 0`): one difference. `int a = dst == 0; int b = src == 0; if (a | b) return;`
  gives the code, but our null branch goes straight to the return while the firmware's lands on the later `bf.s`
  (`n > 0`) that falls to it. A shared `bad` flag and nested `if (dst && src)` are far off.
- `FUN_0805de5c` (`e = at(t, i)`; unless `e` is the `d_080807a4` sentinel store three bytes at 4..6; return
  whether it stored): the firmware builds the flag in `r0` as `movt; xor #1`, tests it and stores through a copy
  in `r2`; `e != &none`, `!(e == &none)`, a `bad` flag, an `ok = true; if (...) ok = false;` flag and an inline
  `valid()` give `negc`, a branch or worse.
