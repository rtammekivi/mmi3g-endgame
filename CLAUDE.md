# Reference sources

Optional checkouts for reading; no build uses them (the flake fetches its own openQNX and GCC sources).

- `../openqnx` — openQNX, QNX Neutrino 6.4.0 source (`git clone https://github.com/vocho/openqnx ../openqnx`). Newer than the 6.3.2 on the MMI, so use it as a reference, not for byte-exact matching. Covers procnto (`trunk/services/system/ker/sh/`), libc (`trunk/lib/c/`, SH builds in `trunk/lib/c/1/sh/`), core services and utils. No io-pkt, io-media, filesystems, graphics, libgcc or Harman code.
- `.cache/qnx-bsp` — QNX BSP and driver packages from the Foundry27 "BSP and Drivers" group, unpacked (gitignored). The
  Renesas SH7785 SDK/EDOSK7780/SH7723 BSPs (6.4.0) have startup and IPL with libstartup, mtd-flash, devc-sersci, SPI
  master and sample deva/devg/i2c drivers; also 6.5.0 devb-eide and devf. No io-char, libdrvr or libcam source.
- `../qnx-gcc` — QNX's own GCC trees from Foundry27 (`gcc_2_95_branch`, `gcc_3_3_branch`), the same trees as `$GCC_2_95_QNX_SRC` and `nix build .#gcc-3_3-qnx-src` (GNU releases plus `patches/gcc/qnx-branch/`). The 2.95 branch is `$GCC_2_95_3`, unpatched.

# Java

`JAVA-BYTE-MATCH.md` is the procedure for rebuilding firmware Java byte for byte: the components (HMI and libraries in
`lsd.jxe`, `DSITracer.jar`, the 3GP images and jars), targets per form, the verify loop and the decompiler shapes with
what the original was. Read it before matching Java code, and add anything general a component teaches to it.

# Whole-binary rebuilds

`WHOLE-BINARY.md` is the procedure for rebuilding a firmware binary byte for byte from source: Harman/Audi binaries
by decompiling, stock QNX binaries from `../openqnx` (section 7). Read it before starting one, and add anything
general that a binary teaches to it. It holds no per-binary write-ups: a finished binary is its build script and
sources, and a partly finished one gets its own file (`PSSBSSProcess.md`) for build facts and parked functions.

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
- Notes on a binary that is still partly in asm (build facts, gotchas, parked functions) go in a root-level
  `<binary>.md` (`PSSBSSProcess.md`, `mme-becker.md`, `iofs-pfs.md`), not under `src/<dir>/`,
  where any file retriggers that component's build. Drop an entry when its function is in C.
- `PLAN.md` is open work only: goal and method per binary. No finished binaries and no progress or parked lists; the
  asm a build generates from the firmware file (`out/<name>/asm`) shows what is left.
- `src/README.md` gives each finished binary one line: its name and a 3-5 word description. No build commands,
  sources or open work there; what is unfinished goes in its root-level `<binary>.md`.
- Name C sources after their function or topic, grouped by origin (`src/PSSBSSProcess/io-char/timer_tick.c`); load
  addresses belong only in `layout/`. Check that a file name is free before creating it: names guessed from callers
  often already belong to another matched function.
