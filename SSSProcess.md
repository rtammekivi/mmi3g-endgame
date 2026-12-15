# SSSProcess

Build facts and open functions of the SSSProcess whole link (`PLAN.md`). The procedure and the general source shapes
are in `WHOLE-BINARY.md`.

## Build

`make SSSProcess` links the firmware file (ifs-root executable, 1.3 MB) byte for byte from the asm generated from the
firmware file plus the C objects in `layout/SSSProcess.cobjects`.

- Link order: `crt1 crti crtbegin unit0 libpal_core libpal_audio libtools libparsercreator libsac libscp_core unit1
  libsvox libsse libm libasound libsocket libc crtend crtn`, ld 2.16.1 `-z now --gc-sections`. unit0 is `main.c`
  (`.text` up to `0804b700`) with its config tables (`.rodata` up to `0811b8d0`, `.data` up to `0817f4d0`): only its
  names stand in `.dynstr` before the libraries' blocks. Everything else is unit1, whose imports follow
  `libscp_core.so` in reference order (`hashorder split`).
- Five imports without a PLT slot (`read_nr4`, `write_ni[124]`, `write_nr4`) had their only references in sections
  `--gc-sections` dropped: `gcname` lines place them.
- `layout/SSSProcess.bodies` is Ghidra's function bodies (FindFunctions, FuncBodies) cut by `tools/bodies_pools.py`,
  with the entries of `FUN_0808eec8` and `FUN_08093e28` put back (the cut took their first halfword as a pool word).
  `tools/ghidra.sh` refuses a project under a path with a `.` component (`.t3` worktrees): run
  `ghidra-analyzeHeadless` with a project directory elsewhere.
- `main` (`0804b2ac`, 1072 bytes) and the `.rodata` that starts with the `#-- HOSTAGENT` text have the shape of
  PSSBSSProcess's `main.c`.

## Parked

- `GcfGdmData_Create` (`0804dd7c`, malloc 80, mutex, params, timer, pending list): ahead of its own failure
  blocks the original keeps `*out` (known zero), `d` and the `MutexInit` result in r10, r9 and r8 and loads the
  `malloc` address afresh for each call. Early returns per failure give a different allocation; nesting the success
  path inside the tests (one shared cleanup tail) gets the registers but `cse` keeps `malloc` in r13 and the tail
  moves, 115 of 154 halfwords off. Not tried: a `goto` cleanup ladder.
- `GcfGdmData_Open` (`0804ea54`, reads the gdd/gdb files through an inlined helper whose own `d == 0` test reuses
  the entry test, then `GDM_Create` and the error text): all but the registers of `err` and `ds` (r11 and r12 in
  the original, swapped in the draft), 14 of 210 halfwords. Launders on `err` before the lock, at `*err = 4` or at
  the end, a local copy of `err` and `*err = r = ...` did not move them.
- `GDM_SetScope` (`080505e8`, the "scope" handler: GLOBAL/DIALOG/STEP/EVENT/FUNCTION by `strncmp`, then
  "position" and "type", `FUN_080a52b0` and the reply): the original keeps `pool`, `scope` and `type` in frame
  slots 16, 20 and 24 with zero stores at entry, `scope = n` merged into one store, and `out` in r13. Plain locals
  give `scope` r13 and spill `out` instead, 244 of 312 halfwords. Ruled out: declaration orders, `volatile` (reloads
  `pool` for the null test), a struct of the three (memset or slot 0), `(void)&x` and an inlined helper taking
  `&scope` (both leave the code unchanged), and `-fno-strict-aliasing`, `-O2` or gcse on.
- `GDM_BuildRequest` (`08051f5c`, `GCFStruct_Init`, an inlined fill of id, to/from addresses and type 3,
  `GCFCreator_Create`, `FreeGCFStruct`): all but the registers of the fill's error code and `target` (r10 and r9 in
  the original, swapped in the draft), 12 of 118 halfwords. That needs a launder on the error code before its
  return; without it `ret`, `err` and `id` permute too (18 off). Not moved by: declaration orders, parameter orders
  of the helper, splitting its `||` tests, a launder on `target` (66 off) or on `ret`, store order.
- `GDM_AppendValues` (`08051b9c`, recursive: per value a `switch` on `GdmDict_GetType` appending an int,
  true/false, enum name, UTF-8 string, ranges or a nested list): all but the true/false and enum-name pointer,
  which the original builds in r5 (the call's argument) and the draft in r2 with a `mov r2,r5` at the shared call,
  21 of 254 halfwords. The draft is a `for (i = 0; i < n && ret == 0;)` with `i++` at the body end (the `-1` entry
  `continue`s past it), cases 0, 4 and 7 written out, and `name = str_false; if (v) name = str_true;` sharing `name`
  with the enum case. Not moved by: a ternary or `if`/`else` (155-157 off), a second local for true/false, a shared
  `goto` label for the append, `register`, declaration order.
