# Branches

- `source` holds only binary-identical builds: everything it builds matches the firmware byte for byte. All source
  conversion work (asm or firmware-derived code into C/C++, matching, its build and docs) is committed on `source`,
  never on `main`.
- The emulator (`emu/`, `research/EMULATOR.md`) is developed on `source` too. It boots stock and changed firmware alike;
  the firmware sources on `source` stay stock.
- `main` is `source` plus improvements: functional changes to the firmware (A2DP, adblink and the like) are committed
  on `main` only. Merge `source` into `main` after every `source` commit; never merge `main` into `source`.

# Java

`research/JAVA-BYTE-MATCH.md` is the procedure for rebuilding firmware Java byte for byte: the components (HMI and libraries in
`lsd.jxe`, `DSITracer.jar`, the 3GP images and jars), targets per form, the verify loop and the decompiler shapes with
what the original was. Read it before matching Java code, and add anything general a component teaches to it.

# Whole-binary rebuilds

`research/WHOLE-BINARY.md` is the procedure for rebuilding a firmware binary byte for byte from source: Harman/Audi binaries
by decompiling, stock QNX binaries from openQNX (section 7). Read it before starting one, and add anything
general that a binary teaches to it. It holds no per-binary write-ups: a finished binary is its build script and
sources, and a partly finished one gets its own file (`research/PSSBSSProcess.md`) for build facts and parked functions.

`research/C-BYTE-MATCH.md` is the playbook for matching one function in C/C++: the compare loop and the source shapes that
steer GCC's codegen (register allocation, scheduling, cse). Read it before matching or retrying a parked function,
and add anything general a function teaches to it. Build mechanics, layouts and flags stay in `research/WHOLE-BINARY.md`.

# Scope and conventions

- Rebuild Harman/Audi binaries and QNX's MME code only. Skip stock QNX utilities (fdisk, vi, qconn, touch, mmecli):
  `/home/pspbuild/` build paths and `$Rev: N $` `.ident` strings mark them; `QNX_usage` alone does not (Harman tools
  use usemsg too). Java matching is 3GH only; the 3GP images and jars are out of scope.
- Skip QNX's own shared libraries (`lib*.so` with `QNX_info` `HOST=ccbuild`: libmmedia and the like). Our binaries
  may use their headers (`qnx/include`, `$QNX_INCLUDE`) and link against the firmware copy. QNX code statically linked into a Harman binary (mme-becker's MME, io-media-nvidia) stays in scope.
- Don't patch a compiler to make a function match. Adjust the C source, or keep the binary on the compiler that
  already matches it. A patched build for diagnosis only is fine when said so.
- The QNX 6.3.2 SDK is not publicly downloadable: no build reads it and the repo does not reference it.
- Park a function after a few tries instead of grinding on it, and record what differs and what was ruled out.
- Notes on a binary that is still partly in asm (build facts, gotchas, parked functions) go in
  `research/<binary>.md` (`PSSBSSProcess.md`, `mme-becker.md`, `libhybrid.md`), not under `src/<dir>/`,
  where any file retriggers that component's build. Drop an entry when its function is in C.
- `research/PLAN.md` is open work only: goal and method per binary. No finished binaries and no progress or parked lists; the
  asm a build generates from the firmware file (`out/<name>/asm`) shows what is left.
- `src/README.md` gives each finished binary one line: its name and a 3-5 word description. No build commands,
  sources or open work there; what is unfinished goes in its `research/<binary>.md`.
- Name C sources after their function or topic, grouped by origin (`src/PSSBSSProcess/io-char/timer_tick.c`); load
  addresses belong only in `layout/`. Check that a file name is free before creating it: names guessed from callers
  often already belong to another matched function.
- Sources of a component whose firmware builds differ: shared files in `src/<name>/`, the rest in folders named after the
  firmware id (`src/config/hnav-us/`), or after the unit when its regions share them (`src/srv-hddmgr/hnav/`,
  `src/srv-hddmgr/bnav/`), counterparts under the same file name.
- After changing a class in `src/lsd/` or `src/lsd-harman/`, check for its `.override` in `src/lsd-hnav-cn/` and `src/lsd-hnav-us/`:
  bring the change over where needed and set the new checksum (`research/SOURCE.md`), or that firmware's build stops.
