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
  with the entries of `FUN_0807a78c`, `FUN_0807a7f4`, `FUN_0808287c`, `FUN_080828b0`, `FUN_080828e4`,
  `FUN_08091fb4` and `FUN_08093e28` put back (the cut took their first halfword as a pool word) and `FUN_0808eec4` and
  `FUN_0808eeec` moved back from 0808eec8 and 0808eef0.
  `tools/ghidra.sh` refuses a project under a path with a `.` component (`.t3` worktrees): run
  `ghidra-analyzeHeadless` with a project directory elsewhere.
- `main` (`0804b2ac`, 1072 bytes) and the `.rodata` that starts with the `#-- HOSTAGENT` text have the shape of
  PSSBSSProcess's `main.c`.
- `080b3308`-`080cbb2c` (156 functions, the speech recognizer engine) is GCC 3.4 `-O0` (`rts; nop`, all
  arguments stored to frame slots); its C files in `srec/` carry `-gcc=3.4 -O0`, named `Srec_NNN` by ordinal in
  the region. `tools/o0lift.py --region 080b3308 080cbb2c Srec src/SSSProcess/srec` lifts the rest statement by
  statement, tries its option variants and writes the runs that match; `tools/accessorgen.py` does the same for
  small `-Os` getters, setters and constant returns; `tools/oslift.py` lifts small `-Os` functions with forward
  branches and calls (the `<topic>_<index>` sources). A generated source that ends before a zero halfword rather
  than a `nop` takes `-nopad`. Of the asm functions up to 150 instructions it leaves about 600 that compile but
  differ (register choice, branch layout, loads it keeps in registers too long) and about 400 it skips: variable
  shifts (`shld`/`shad`), `negc`/`subc`, the FPU, `dmuls`, `mova` jump tables, a T bit set in another block,
  incoming stack arguments read through other registers, and argument registers live across a join. A function whose size plus 2 fills its slot ends its file, and a file followed by a zero halfword
  rather than a `nop` takes `-nopad`.
- `080cbb78`-`080cca24` are helpers of the recognizer, `080cd2bc`-`080cd38c` its parameter access and `080cda00`-`080da518`
  Harman's spell matcher library (`Spellm_*`, `StarRecSML_*`): the callers' error strings give the real names. The `Tts*`
  file names there are guesses. `080fe304`-`0810f96c` is Harman's StarRec recognizer. None of it is third-party.

## Parked

About 250 functions outside this list are still in asm and untried (`out/build-hnav/SSSProcess/asm`): most of the
recognition service handlers (`080e963c`-`080f1aa4`), speech output (`080dab34`-`080e442c`), the StarRec session and
lists (`0809f110`-`080b2e38`, `080fe7d4`-`08110d28`), and the spell matcher (`080d19f8`-`080d9d70`).

- `GcfGdmData_Create` (`0804dd7c`, malloc 80, mutex, params, timer, pending list): ahead of its own failure
  blocks the original keeps `*out` (known zero), `d` and the `MutexInit` result in r10, r9 and r8 and loads the
  `malloc` address afresh for each call. Early returns per failure give a different allocation; nesting the success
  path inside the tests (one shared cleanup tail) gets the registers (104 of 156, exact size `0804deb4`) but `cse` keeps
  `malloc` in r13 and the tail moves. A `goto` cleanup ladder also fails to match (114 of 152).
  Nesting from the timer on gets r8/r9/r10 right too, with the blocks moved. The original stores its zeros after `TimerInit` from
  the `MutexInit` result, ours from the `TimerInit` one; not the cse path length, a named result or an inlined timer helper.
  Early returns with one `err` assigned by all three init calls are closest (23 aligned lines, exact size): only the zeros after
  `TimerInit` (ours `r0`, copied to r8) and the placement of the last cleanup differ. No help there: `err` for some of the calls only,
  an inlined list or timer helper, the success path nested, a shared `fail` label, `err |=`.
  Best now 7 lines. Ruled out on top of it: folded `d == 0`/`out == 0` guards in every place with and without
  `-fno-rerun-cse-after-loop` (792 forms), early return, flag and `else` styles with one `err` (2592), a result variable per call (375).
- `sRecorder_Thread` (08087ccc): the code shape matches, register allocation does not. The original keeps the main
  `rec` in a stack slot (`@(28,r14)`) and gives r12/r13 to `pause`/`blocks` of the inlined `sRecorder_SegInit`; ours
  gives r12 to `rec` (65 refs, live over the whole function) and spills `blocks`. Settled: `if (param == 0)` passes
  `param` to the error call, `rec = param` after it, `type`/`msg`/`size`/`start`/`stop` with `ret` before `msg`,
  the maximum of `count` and `pause` as an `if`/`else`, `rec->segBlockSize * 500` for `blockMs`, states 0, 3, 5 and 7
  as an explicit empty case. Ruled out: `rec` as the parameter, `const`/`register`, `for (;;)`, other types or
  splits of `blocks` and `pause`.
- `SSDsrEnroll_StorePattern` (`080655f4`): 5 lines at exact size. `path == 0 || strcpy || strcat || strcat` in one test, `path` tested before its
  free, the prompt removal written three times (after `lastPattern == 0`, a failed compare, `rulename == 0`) and two folded guards
  after `GetFileName4Rule` (they end the cse path, so `enroll + 64` is computed again). `path` must have a doubled life to be spilled:
  with `path = 0` in the `len == 0` arm and the free after both arms everything fits except that store itself (and the arm's jump),
  and `strcpy` takes `path` from `r0` where the original reads the slot, as if a label stood before the call. No help: `&path` helpers for
  the allocation or the free, a copy for the free, `path = 0` at the top, the removals merged with `goto`.

- `Spellm_TwoListMatch_Step2` (`080d9d70`, spellm): exact size (1960, down to 154 of 980 halfwords). Chaining `tlm->positions = tlm->rows = tlm->bitPositions = 0;`, `row = -1; bitpos = 0; value = -1; first = 1; scores = tlm->scores;`, `if (tlm->nrows == tlm->maxRows)`, and splitting `bitpos += bits[code];` before `skipLow2` fixes `row` (r13) and `bitpos` (r12) at exact size; remaining are `code`/grown-list bases r8/r9 swap (`code` has 26 refs vs 32 needed), `Step1` `spellm` r8->r11 copy, store order at `0x48a`, and row compare at `0x59c`. Ruled out: duplicating `add` tail or whole `add` block, `for (;;)` skip/outer loops, `Step1` local `sp` copy/`void *` arg, `u32`/`u8` `code`, duplicating `readHigh`/`readLow`. Draft in the handoff as `Spellm_TwoListMatch_Step2.c`

### Near misses

Drafts with the right calls and blocks, by differing lines of the disassembly. For most of them only declaration
orders and split conditions were tried; "swap" is two callee-saved registers exchanged throughout.

- `Wbd11Stream_Create` `080dab34` (17 lines by plain diff, size right, only sched2 order). Two `calloc`s, then a run of constant stores into a
  3540 byte state: `int` at 3404, four 28 byte band records from 3408 (`short mode[5], low, high, shift; int step; short f16, f18,
  f20, f22`), three table pointers at 3520, two `int`s, the stream's `in`, `out` and `state`. The order of the `short` stores is
  settled (per band f16, f20, f18, f22, low, high, shift; then all modes, each band's after its table pointer). Left: the places
  of the word stores among them. Tried: 4600 random placements, the two `0x590b2` stores adjacent, the stream stores ahead of the
  last band's modes. Climbing over the word store positions gives 13: `stream->f0` among the modes of band 2, `tables[2]`, `f3532`, `f4`, `state`,
  `f3536` at the end. Left: the two `0x590b2` stores come out apart (the original has them around the `=252` load), the load of
  `tables[0]` and `tables[2]`. `long` or pointer types for the word members make no difference.
  The original stores `bands[3].f20` early through r2, `tables[0]` after band 1's first modes, `tables[1]` near band 2, `tables[2]` last.

### Drafts with the right structure

Every call and block is in place; what is left is register allocation. Priorities are greg's `floor_log2(refs) * refs /
live length` from a `-dl -dg` dump.

- `prompterThread` (`0805ecb8`): 145 of 1387. `void *prompterThread(void *arg)` with `inst = 0`, `msg = 0`, `queue`,
  `done = 0` and a queue status, nested `if (arg != 0) { inst = arg; if (inst->cdispatcher != 0) {` with one exit; message
  ids 2, 3, 4, 6 play, 5 prepare, 7 abort, 8 stop, 9 exit. It inlines the prompt loop (`switch` on the action: 0 file,
  8 value, 1 id, 12/13 TTS begin/end, 3 TTS id, 2 TTS, 4 TTS value, 5 voice enrol, 6 wait, 7 phone, 9 marker, 10 end),
  a wait loop `while (done != 1 && err == 0 && end != 0)` and a result `switch` (1, 8, 14, 15, 16). The TTS buffer grows
  through `grown = realloc(...)`; the drain loop reads `ret = GetStatus`, `err = ReceiveMsg`. Left: `result = 6` is not
  loaded early (`mov #6,r0` in the init block), which arm holds the master copy of `Send(...); ret = 9;` in the action
  switch, the store order in case 13 and a register rotation in the stopped-state stores.
- `prompterCheckOTD` (`0805a1a0`): 139 of 1531. Six helpers inlined (project, CPD, language and country version data, the
  prompt file check and the file prompt check); frame 144 against the original's 152. In the CPD helper the original spills
  its `cpd` copy to `@(116,r14)` and keeps the addresses of `StarRec_BStrReadChar`, `itostr`, `strlen` and `strcat` in
  r13/r8/r9/r8; ours keeps `cpd` in r12 and reloads the first address, which moves every later frame offset by 4. The
  `\\` and `/` scan needs an `(unsigned char)` cast; the section length test is `if (n == 11) ... else if (n == 12)`.
- `DSR_TextEnroll` (`08067f50`, 4 KB): a first draft has the calls in order and nothing aligned (2030 instructions against
  1995, a larger frame). GCC does not inline the tail helpers of that draft at `-Os` (they compile only with `always_inline`), so
  the original has the tail written out at each site, and its failure paths share exits (`SS_FreePath` and `DSR_ERROR`)
  where the draft returns early. Frame 124. Outer part: null checks, error
  message reset, type check, response header, `te_descript_ref`, then one inlined worker whose result string (`DSR_OK` or
  `DSR_ERROR`, slot 108) goes out as `te_error`. The worker resolves the path (`SS_GetCatFilePath`, then `SS_GetMemoPath`),
  sets the phonetic code (parameter 527, `SAMPA`), opens the file (`StarRec_IoFileCRCInit`, `StarRecTEF_OpenUniversal`), reads
  the header (a helper that builds the key `Recognizer_LocaleTEFCharsToIgnore_<language>[_<territory>]` and copies its value
  into a `malloc` string, slot 104) and loops over `StarRecTEF_GetTEF33Data` and `StarRecTEF_GetTEFExtraData("Ortho4G2P")`.
  Per entry it picks the code (`UTF8PseudoSAMPA`, `SAMPA`, or `Ortho4G2P` with parameter 530 for the ignore string) and runs
  one of three copies of an add-pattern helper (the call at `080afb14`, on failure a `dynstring` message
  `%s. Line %d: %d` and `SSDsrEnroll_EvaluateTEError`). Every failure site carries its own copy of the tail (code back to
  `SAMPA`, `SSDsr_SetErrorMsg("DSR ", ...)`, TEF and file close, free, parameter 530 reset), with different messages.
- `081119aa`-`08112fe4`, `08114cbc`, `08114d70` and `081160b0`-`08117a20` (with its pulse search `08115bf0`, called only from there) are an LPC/LSP speech codec, not Harman's: skip.
  `080dad38` (unpacks one coded frame into 29 `unsigned short` parameters with `080dad0c`) and its caller `080daef0`
  (decodes the frame through `081119e4`, `08112208`, `08111d1c` into 240 samples) sit outside those ranges but are
  the same decoder's entry: skip.
- `StarRecNet_Activate` (`081023b4`): the draft has the calls in place, registers and loop shapes far off (183 aligned).
- `08114e14`, `08114f90`, `0811511c`, `08115390` and `081144a0` call each other and the codec (`08114cbc`, `081164e8`)
  and do its LPC arithmetic: part of it, skip.
- `PNet_AddPhases` (`08109a2c`): 1336 for 1328 bytes, frame and flow match. The original spills through r0-r3 and r7, ours
  through r0-r2, which turns the reload rotation everywhere; the pronunciation loop ends `mov.l; bra test; tst` where ours
  has the load in the slot. Ruled out: for/while/do forms, volatile, a separate loop variable (closest), types of the mask.
  A hill climb over declarations took it from 164 to 147 lines, size unchanged.
- `MatcherGetResult` (`0807d9cc`, inlines the text and TEF store helpers): 115 lines at exact size; main body and text helpers
  match but for four scratch registers. Left are the entry zeros of the two TEF helpers. Their order in the firmware is `i`, `count`, the two
  strings, `ortho`, `pho`, `list`, `language`, `charset`, `io`, `region`, `separator`, `ret`, `stop`, `noPho`, `tef`, `marked` (multi: `i`, `count`,
  `nparts`, `pseudo`, `pho`, `parts`, `id`, `list`, `language`, `dbid`, `charset`, `io`, `region`, `separator`, `ret`, `stop`, `noPho`, `noPseudo`,
  `marked`, `empty`, `line`, `tef`); stack slots follow the first use, not the declaration. With that order the `matcher + 64` pointer
  gets r12 (8 refs, 192 insns, 0.125) where the original spills it (slot 320) and gives r13 to `&ortho` (0.075), so it has a reference less or
  `r8` in the header block is a copy of it. Ruled out: a sub-struct pointer as parameter or local, `||` chain, nested and two-step open tests,
  switch, ternary, helper and local forms of the `f112` test, folded `matcher == 0` guards, a shared open helper, parameter orders.
- `Phonetizer_Start` (`0810a508`): 1 halfword, size right: `0810a9c6` is `mov r5,r9` where ours has `mov #0,r9`: the
  index of the lookup helper starts as a copy of its `err` (r5), set to 0 just before. cse folds any copy written in
  the same block (`index = err`, chained assignments, a zero pinned to r5); `err` itself pinned to r5 keeps the copy
  but swaps `index` and `last` (r8/r9, 167 off). postreload leaves a register copy alone, so the copy must reach
  reload. Doubling the two loads of `count` and `phases` in both arms of `if (whole != 0)` between `err = 0` and `index = err`
  keeps the copy and its register r5, but swaps `index` and `last` (r8/r9, 36 lines): `index` then has priority 0.46 against 0.40,
  and in the plain form 0.23, because a set known to be zero doubles its life. So the original's copy still carries the zero as a
  note. Ruled out: about 50 forms of the zeroes around it, null checks of `self` and `net` as breaks (the tests stay),
  declaration, statement and helper parameter orders.
