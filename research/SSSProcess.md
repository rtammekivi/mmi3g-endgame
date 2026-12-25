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
lists (`0809f110`-`080b2e38`, `080fe7d4`-`08110d28`), and the spell matcher (`080cbd60`-`080d9d70`).

- `uarSysCallPlayCallback` (`0809dcf8`, `uniaudioreader/`, between `uar_syscalls.c` and `uar_syscalls_wait.c`): 17 of
  496 halfwords. The original stores the zeroed locals from two zero registers in another order, and has the list
  element in r9 and `&msg->u.play.count` in r10 where the draft swaps them. Not moved by: all 60 declaration orders,
  `for` against `while`, the order of the `count` and `virtualChannels` stores, `elem = 0` in both arms.
- `uniAudioReaderStop` (`0809b9c0`): the original keeps the constant 1 in r11 (range test and `stopRequest = 1`) and
  shares r10 between `ret` and the message; 148 of 190 halfwords. Not moved by: `switch` on the status, a `stop = 1`
  local, `switch (mode)`, `1 == mode`.
- `uarLocal` (`080f9b18`, with inlined `uarLocalExistFiles`, `uarLocalInit`, `uarLocalPlay`, `uarLocalDeInit`; `play`
  is `struct uarPlay *const` in all of them): about 40 instructions of 840 once aligned, all from the counter of
  `uarLocalExistFiles`. The original compares it in r0 and stores it to its slot in the delay slot of the exit branch,
  which looks like a rotated `for` whose two tests were cross-jumped; `cse` replaces the counter of our entry test by
  the zero in r11. A second variable for the body (`idx = i; ... i = idx + 1`) gets the layout with the counter in r2.
  Also open there: `size = 0` in `uarLocalPlay` takes r10 instead of r11.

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
- `GdmDict_GetEntry` (`08053b08`, the entry of a type 8 variable, -1 otherwise): 4 of 28 halfwords, the variable
  pointer in r1 instead of r4, and only with `-fno-cse-follow-jumps -fno-cse-skip-blocks`; without them the -1 is kept
  in r1 or r2. Tried early returns, nested ifs, `?:`, a `ret` variable, a local for the pointer and a `switch`.
- `GDM_BuildRequest` (`08051f5c`, `GCFStruct_Init`, an inlined fill of id, to/from addresses and type 3,
  `GCFCreator_Create`, `FreeGCFStruct`): all but the registers of the fill's error code and `target` (r10 and r9 in
  the original, swapped in the draft), 12 of 118 halfwords. That needs a launder on the error code before its
  return; without it `ret`, `err` and `id` permute too (18 off). Not moved by: declaration orders, parameter orders
  of the helper, splitting its `||` tests, a launder on `target` (66 off) or on `ret`, store order.
- `GDM_AppendFvList` (`08051640`, recursive over a node list: an inlined name resolver (UTF-8, "INVALID" test,
  inlined atoi, `GdmDict_GetName`) fills the dynstring, then an ident list, a string list or a child list per node
  type): all but the resolver's `ds` and `GdmDict_IsNumeric` result (r11 and r10 in the original, swapped in the
  draft), 8 of 450 halfwords. The draft has `char *s`, `fv`, `ds` declared in that order, `vl = n->values` reloaded
  at the bottom of the string-list loop, a `for (...; i < n && ret == 0;)` with the reset failure in an `if`/`else`
  for the ident list, and `FreeFV(fv); ret = 4;` for the attribute and child failures. Not moved by: launders on
  either, a local copy of `ds`, passing `&ds`, parameter or declaration orders, `num == 1` folded into the local.
- `GDM_BuildEvent` (`08052048`, `GCFStruct_Init`, `GdmDb_GetCommandName`, an inlined header fill, then by command
  name an inlined prompt, recog or recog_ex builder or the field builder, `GCFCreator_Create`): 111 of 1098
  halfwords. The header's `from == 0` test reuses the flag the entry test stored at frame 48: the original tests it
  with `tst`/`bt`, the draft with `cmp/pl`/`bf`. In the field builder the original coalesces its `ret` with the
  outer `ret` (r9) and its value c‍ursor with `target` (r12); the draft keeps `ret` in r13 with a copy out and copies
  `target` to r10. The draft (local branch `t3/sss-gdm-buildevent-draft`) needs `const int id` on the outer and on
  the field builder and `r = header; if (r != 0) ret = r; else if ...`. Not moved by: header test orders, `id == 0`,
  `!from`, a `const` `from` or `slot`, helper parameter orders, field builder declaration orders, an early-return or
  single-exit field builder, the field builder written inline in the outer (170 and 285 off), a `void` helper with
  `int *pret` (640).
- Channel thread (`0804ce84`, 2.6 KB: receive loop, an `INTERNAL_` handler with a call timeout scan, the message
  handler with the response and event checks, then the command step loop): 166 structural differences (opd) out of
  about 1300 halfwords; the draft is `GcfGdm_ChanThread.c` on `t3/sss-gdm-buildevent-draft`. The frame layout and
  block order match. Left: the `INTERNAL_` handler stores `reply`/`mode` from the receive status register where
  the original uses the `strncmp` result; the timeout scan returns its result through `c` on the null path (the
  draft's `if (c != 0) {...}` lets GCC fold `done == 1 ? 2 : 1` into `done + 1`); the step keeps `ret` in a frame
  slot and `d` in r12 where the original spills `d` and keeps `ret` in r11. Ruled out for the step: an inlined helper
  with pointer parameters for all eight outputs (the `ret = 2` stores sit before the `r` test in the original, which
  needs one function), every position of `d`, `ret` and `r` among the locals, and `default:`/`case 5:` arms.
- `SAIPDevCBData_OpenPAL` (`080f9120`, fills the 40-byte `StarRec_PAL_AudioIn_Open_Device` parameter block from the
  device data, mode 0/1 from `flags`, else 6): the original stores the mode-0 value from r9, a register set to 0 in
  the entry block and live across the `memset`, and so keeps `ret`, `cb` and `out` in r10-r12; the draft stores the
  zero-tested `flags` register and has `ret`, `cb`, `out` in r9-r11 (77 of 90 halfwords). Not moved by: a `mode = 0`
  local (before or after `ret`, or as the `memset` value), a `switch`, `p.mode = d->flags` in both arms.
- `SAIPDevCBData_AMXPacketCapturedCB` (`080f88ec`, AMX capture callback: switch on the message type, case 0 dumps,
  demultiplexes and stores samples, cases 4/5 walk the source list, case 2/3 set the capture state): the structure
  matches (the PAL twin `SAIPDevCBData_PALPacketCapturedCB` shows the shape); only `ret`, `size` and `msg` sit in
  r12/r10/r11 where the original has r10/r11/r12 (24 of 438 halfwords). Not moved by: declaration order of `ret`
  and `c`, setting `ret = 1` before `c = 0`, a local copy of `size`, `return ret` in the null tests (an `||` of the
  null tests breaks the structure).
- `sRecorder_AmxMsgGetAudio` (08085ad0): 3 of 254 halfwords. The original divides twice (`size % channels != 0`, then a
  second `__udivsi3`). `size /= channels; *audio = msg + header + (channel - 1) * size; *audioSize = size;` gives that
  code, but keeps the quotient in the register of `size` (r7) where the original has r2. Any separate local for the
  quotient is folded into the first division. Ruled out: other spellings of the remainder check, an inline helper,
  `if (ret == 0)` after the check, dividing in place in a copy or in `*audioSize`.
- `sRecorder_Thread` (08087ccc): the code shape matches, register allocation does not. The original keeps the main
  `rec` in a stack slot (`@(28,r14)`) and gives r12/r13 to `pause`/`blocks` of the inlined `sRecorder_SegInit`; ours
  gives r12 to `rec` (65 refs, live over the whole function) and spills `blocks`. Settled: `if (param == 0)` passes
  `param` to the error call, `rec = param` after it, `type`/`msg`/`size`/`start`/`stop` with `ret` before `msg`,
  the maximum of `count` and `pause` as an `if`/`else`, `rec->segBlockSize * 500` for `blockMs`, states 0, 3, 5 and 7
  as an explicit empty case. Ruled out: `rec` as the parameter, `const`/`register`, `for (;;)`, other types or
  splits of `blocks` and `pause`.
- `Recorder_MemoAccessRequest` (0808c0b4): 2 halfwords. In the inlined `sRecorder_PersDataGetMemoAttributes` cleanup
  the original stores `*group = 0` from a fresh `mov #0,r1`, ours reuses r8, known 0 from the loop condition
  (`while (ret == 3 && end != 1)`). Ruled out: more folded parameter checks, a split `if (ret != 0)`, `do/while (0)`,
  declaration order. Only an extra store after it moves it.
- `0805a150` (76 bytes, reads a BStr int32 into a type and value pair): 4 of 40 halfwords, type and value registers (r9,
  r8) swapped. Not moved by: store order, temporaries, bitfields, split returns, casts.
- `playerStartPlayPreProcTTS` (`08062d7c`, with `playerPlayPreProcTTS` inlined, `{data, len}` by value): 36 lines; the
  outer `ret` takes r10 instead of r9 and the instance r11 instead of r10. Not moved by: split conditions, `rc`
  temporaries, `ret = 0` in the else.
- `playerStartVoiceMemo` (`080628f4`): 424 of 588 halfwords; the instance takes r9 instead of r10 and the decoder name
  is not kept in r9. Tried argument orders and a struct by value.
- `SSVERulePatternList_GetFileName4Rule` (`080703f0`): 283 of 356 halfwords; the original spills the rule name, file name
  and dot index, ours keeps them in registers. Probably an inlined helper builds the "@voice:" name. `080706d4`
  (`LookUp4IncompleteEncodedVEPrompt`): 3 of 352 halfwords, the "@voice:" text is in r8 instead of r11.
- `0806fee4` (free list of the rule patterns, 15 lines), `08070994` (`SetIncompleteEncodedVEPrompt`, 31 lines, r8/r9
  swapped) and `08070e54` (`ReadFileToBuffer`, 17 lines, the read result and `ret` swapped): declaration orders,
  early returns and nested ifs tried.
- `prompterInitConceptPrompting` (`080584cc`): the frame is 24 bytes in the original and 20 in the draft: the constant 6 of
  the `inst == 0` arm and the zero of the stack arguments (r3, saved at `@(20,r14)`) are separate values there. The delay
  computation reads `f184` and `f188` in the other order. The calls and blocks match. Only one draft was tried.
- `SSDsrEnroll_StorePattern` (`080655f4`): the original spills `path` to `@(12,r14)` and has `ret` in r10; the draft keeps
  `path` in r10 and `ret` in r11, and moves `enroll + 64` to r12 one block early. Only one draft was tried.
- `prompter_GetAction` (`08061094`): 2 halfwords at +0x34e: the original has `bt.s` with `mov #1,r7` in the slot, ours a plain
  `bt`. Ruled out: default arms, a done flag per arm, the order of value and `ret`, case order.
- `prompter_StartPrompt` (`08060ef4`): 27 lines, registers only.
- SAIP and SAOP: `08097f58` (26 of 256: cases 6 and 7 share `options` and `options->elem` in r1, ours in r2), `080998f4` (77: the
  original spills `type` and has two copies of the configuration), `08093890` (95).
- `0806d624` and `0806d3c0` (file path builders): two registers swap and the third `strcat` block is not crossjumped.
- StarRec lists and scores (`starrec/`): `0810c9e0` (48: address of the second table copy kept in r10; struct copies, `memcpy` and a
  ternary tried), `0810d4e0` (10: `table` and `code` swap r4 and r9), `0810d5ac` (44), `08110470` (56, one shape tried), `080b2224` (`SearchTask_Create`, 3: the window fills from `data += size; a = *--data; ...` after
  `window->data = data`, which makes the reload of `window->data`, and `search = task->search` before each error test;
  left is the `Chart_Start` call, where the original loads `count` (`@(32,r14)`) behind the store of the last stack
  argument and has it in the delay slot, ours loads it one cycle earlier, while the store waits for its value, and
  puts `mov r9,r5` in the slot. sched2 has no dependence between that load and the store (different base registers);
  pointer, struct and function pointer types of the parameter change nothing; draft
  `out/drafts/SearchTask_Create.c`), `080b239c` (86, one shape tried),
  `080fd600` (`GdmResStream_ReadInfo`, 2: sched2 puts the `add #1,r8` for `version[6]` ahead of the `minVersion[1] = 0` store, ours behind it; a pointer walk, a loop for the version bytes and twelve orders of the three constant stores around a held seventh byte tried; draft `out/drafts/GdmResStream_ReadInfo.c`), `080b2742` (34: HI and SI zero share r2), `081130cc` (20).
- StarRec session (`DsrF_*`, `0809fde4`): `080af980` (12: `srec` loaded in the slot of the mode 5 branch), `0809fde4` (15: value, `ret` and the `strcmp` address rotate).
- Dialog interpreter: `080a4d40` (jump table against bit test), `080a4a5c`, `080a72fc`
  (60), `080a4dd4` (36), `080a7fb4` (`GdmRes_GetInfo`, 11 lines, only the three `minVersion` stores 5, 0, 4 after the memset: the original leaves `info` in r8, takes `info + 13` into r2, adds 2 to it for the third byte and takes `info + 14` into r1; ours adds to r8 in place, `info` being dead there. `v = info->minVersion; *v = 5; v += 2; info->minVersion[1] = 0; *v = 4;` gives r2 and its `+ 2` and still adds the 14 in r8; plain index stores in any order, a packed 16-bit field for the last two bytes and the `ret == 4` test behind the join do not keep `info`; draft `out/drafts/GdmRes_GetInfo.c`).

- `DsrF_Initialize` (`080ac104`, starrec: takes a free slot of `DSR_handles`, fills the config defaults, declares 73 recognizer parameters, then `Srec_Create`, `DsrLists_Create`, `SearchTask_Create`): size right but for 4 bytes, one difference. The original loads the type `0x10000001` from the pool at each of its six uses, ours keeps it in r13. The declarations are `while (error == 0) { error = Declare(...); if (error != 0) break; ...; break; }` after `error = Rps_Alloc(param)`: that puts the point where cse clears its table (1000 insns) in the right place for everything else; `if (error == 0)` chains and `do {} while (0)` move it and copy the address of `Rps_DeclareParameter`. Needs `param = &dsr->param` and `config` in that order, `int error = 0` before the defaults, pointers for `computePitch` and `volumeScale`, an `unsigned` `ret`, `id = k + 0x2001` ahead of `int2dezstr`. The type as a local (`unsigned int type = 0x10000001;`, anywhere from the function top to the head of the `while`) gives those six loads and the right size (1982); left are the six late `StarRec_PAL_strcpy` calls, `jsr @r13` in ours where the original loads the address for each call (r1, r2). How it comes about: cse sees the chain twice, once as its own block from the loop label (flush after 1000 insns, at the first late `strcpy`) and once behind the defaults through the followed loop-entry jump (flush near the 42nd declaration), so the late `strcpy` address and the `""` string are new pseudos there; cse2 has one block from the config test and turns each into a copy of the pseudo of the defaults, but its flush one declaration later leaves the calls after it on the copy, which finds r13 free. With the copy taken away (function pointer) the `""` string takes r13 instead: the original gives r13 to nothing between the `0x30000002` pair and the `id` loop, so either all its late uses are on the pseudos of the defaults (cse2 flush at least 110 insns later) or r13 is held by something that leaves no code. Ruled out: a real loop (nothing is hoisted), a run-once flag, `continue` for `break`, locals for the other types, the copy through a function pointer, at the block or inside the `while` (the calls match, 8 bytes more for the string; `out/drafts/fable8/DsrF_Initialize.copy-pointer.c`), 1 to 39 empty `__asm__("")` insns at the head of the `while` to move the flush earlier (worse at every step; they also lengthen the live ranges, so a later flush cannot be tested that way). Draft `out/drafts/fable8/DsrF_Initialize.c`
- `Spellm_TwoListMatch_Step2` (`080d9d70`, spellm): size right (1960), 123 aligned. The original has the code in r8, the grown list's bases in r9, `row` in r13 and `bitpos` in r12; ours r9, r8, r12 and r13. The code needs 32 references (has 26) to come before the bases, so one decode step is probably written twice and merged by cross jumping; writing the skip step twice puts `row` and `bitpos` right but lets cse share the loaded byte (16 bytes more). The spelling of the nibble reads does not matter. Also open: a copy of `spellm` in r11, the store order at `0x48a`, the order of the row compare at `0x59c`. Draft in the handoff as `Spellm_TwoListMatch_Step2.c`
- `DSR_GetVersion` (`080ee0cc`, dsrservice: the `ret` chain of `DSR_StartTraining` around an inlined `SSDsr_GetVersion(dsr, &version, &info)`: guards on the router, `*version`, `*info` and `handle >= 0`, `DsrF_Initialize` (`080ac104`), `DsrI_Info` into `*info` with version `1.5.6`, `DsrF_Abort`, `handle = -1`, both freed on failure; then `080edc90(dsr, response, version, info)` and `getversion_error` `SSS_ERROR`/`SSS_OK` in two arms): 242 of 370, all of it one cse difference. The original's cse path ends after the second guard arm, so from the third on it reloads the `SSDsr_SetErrorMsg` address and uses the helper's own `dsr` (r8) and `info` pointer (r13); ours keeps the outer `dsr` and r12 to the end of the guards, which also swaps r8 and r10. cse follows at most 9 jumps and ours reaches `*info` as the ninth, so the original has one more jump before it that is still there in cse2 and gone at the end (or its third guard is no single-use label after a barrier). Ruled out: early returns in the guard arms, `dsr == 0 ||`, null checks of `dsr`/`version`/`info` in either function as own arms (all folded before cse2), a dead assignment behind a test, `if (ret == 0)` between the guards (right registers, but 16 bytes longer: the tests stay); extra foldable `handle == 0`/`dsr == 0` arms ahead of the helper (744, any number of them). As a diagnosis `--param max-cse-path-length=6` gives the size (748) with 65 left, registers only (`msg` r9 for r8, `dsr` r8 for r10, `ret` r12 for r11), so four path entries are missing in ours; the firmware also stores the helper's `value = 0` from `ret` (r11) where ours uses r0, the `GCFStruct_CreateRespHeader` result, so its path does not know that result as zero. A `self = dsr` copy in the helper for the guards before or after the split, with and without `-fno-rerun-cse-after-loop`, `-fno-cse-follow-jumps` or `-fno-cse-skip-blocks`, changes nothing (242 to 255). Draft in the handoff as `DSR_GetVersion.c`

### Near misses

Drafts with the right calls and blocks, by differing lines of the disassembly. For most of them only declaration
orders and split conditions were tried; "swap" is two callee-saved registers exchanged throughout.

- Speech output (`stts/`): `STTS_SynthToBuffer` `080df28c` (23 halfwords: `ret` and the engine base swap; `text` at 6 refs across 52 insns ranks below both and needs 8, or 7 on a shorter life: `text = 0;` in the failing ConvertText arm gives every register and leaves that one `mov #0,r8`, 2 halfwords, draft `out/drafts/STTS_SynthToBuffer.c`; one `||` of the three null tests and the two null tests as separate arms change the code; a second variable for the converted text, copied at four places, is 16 to 60 off),
  `ExportChannel_SendMsg` `080e38e8`
  (6: the original keeps the first load of `ref->chan` in r4 up to the queue read and passes a copy in r8 to
  `ExportChannel_Send`; ours has one register, because cse's first path runs from the copy to that call and rewrites
  all three uses to the load; the assignment in the condition, a `goto` to the shared `ret = 4`, an empty `== 0` arm
  and the inverted state test all give that; draft `out/drafts/ExportChannel_SendMsg.c`).
- `080dcd74` (registers the configured decoders with the decoder manager and SVOX; 1: the second `mov #1,r8` ahead of
  the `SttsConfig_GetNumDecoders` call is missing). Structure: `ret = 0` and `i = 0` at the declarations, `stts == 0`,
  count query, block size query, `StarRec_DecoderMgr_Init`, `itostr`, then `for (; i < count && ret == 0; i++)` with an
  inlined helper (`stts == 0 || code == 0` gives 1, type not 2 gives 2, else `Svox_AddDecoder`). ce2 hoists `ret = 1` of
  both failed checks above their branches and postreload drops the second as redundant; the firmware keeps it. Tried:
  `else if` arms, `ret = 1` before the call, an early `goto`, both checks joined with `||`, `ret == 0` guards, the count
  query in an inline helper with its own result, the `stts != 0` arm first with `ret = 1` in the else (ce2 hoists it
  as IF-CASE-2), `ret = 1` ahead of `stts != 0 && ...`, `int ret = 1` (344), `(ret = 1, call != 0)` inside the `||`
  (the set is dead, 344). Without the `stts` test sched2 puts the surviving set exactly where the firmware has it, so
  both sets were hoisted by ce2 and postreload did not know r8 was 1 at the second: its cselib forgets only at a code
  label, so a label stood between the `stts` branch and the count call whose jump went away later. An unused named
  label there is a deleted-label note from the start and changes nothing; ce3 does not try IF-CASE.
- `Wbd11Stream_Create` `080dab34` (26 aligned, size right, only sched2 order). Two `calloc`s, then a run of constant stores into a
  3540 byte state: `int` at 3404, four 28 byte band records from 3408 (`short mode[5], low, high, shift; int step; short f16, f18,
  f20, f22`), three table pointers at 3520, two `int`s, the stream's `in`, `out` and `state`. The order of the `short` stores is
  settled (per band f16, f20, f18, f22, low, high, shift; then all modes, each band's after its table pointer). Left: the places
  of the word stores among them. Tried: 4600 random placements, the two `0x590b2` stores adjacent, the stream stores ahead of the
  last band's modes.
- Recognizer lists, lexicon and signal code (`starrec/`): `08100bbc` (`StarRecPhone_IsClass`, registers only, size right: the
  original has the result in r0 from the hoisted `mov #-1,r0` on, `cls` in r3 and a copy of it in r0 (`mov r3,r0`)
  for the `== 11` test and the table index, with the pointer walk in r0 as well; ours gives r0 to `cls` and r1 to the
  result (`cls` 6 references across 17 insns, the result 6 across 20). An `int index = cls` is folded by cse, as is a
  `switch`; the search or the whole tail as an inline helper puts the result in r0 but shifts `cls` in r3 and breaks
  the loop; the table indexed inside the loop keeps the copy and loses the walk; a result variable takes r3. Also
  open: the original keeps `code` in r4 in the class 11 arm (`mov r4,r1; add #-40,r1`), ours adds in place; draft
  `out/drafts/StarRecPhone_IsClass.c`),
  `08100c18` (`StarRecPhone_ParseAll`, 10 halfwords: the original tests `*text` once ahead of the loop through r4 and again at the bottom through r8, with one `exts.b` at the loop top for the blank compare. Ours merges the two tests after reload into a top test whenever both load through the same register (plain while/for, a guarded do-while, with or without a `char c`); a walking pointer assigned inside the guard, `c = *text; if (c != 0) { p = text; do {...; c = *p; } while (c != 0); }`, keeps them apart and leaves the copy `mov r4,r8` behind the guard for the original's function top and no `exts.b`; draft `out/drafts/StarRecPhone_ParseAll.c`), `08103440` (`StarRecNet_ResetFlags`, 15 halfwords, registers only: `i = net->nlocal; end = net->nglobal + net->nshared + i;` gives the original's loads; left is `i` in r11 for r9, `net` in r9 for r10 and the loop offset in r10 for r11; while and guarded do loops, a range pointer, `flag = 1` at the loop and 60 declaration orders tried; draft `out/drafts/StarRecNet_ResetFlags.c`), `081080e4` (`PNet_AddNode`, 7 halfwords: an `int i = net->count - 1;` index keeps the `add #-1` ahead of the multiply and `if (err == 0) {...} return err;` gets everything but the `mov #0,r0` the original has after the stores, which use r0 as their zero. `return 0;` after an early `return err;` gives the constant, but IF-CASE-1 in ce2 then hoists `ret = err` over the test and `err` moves to r7 (32); `err = 0;` at the end is deleted by cse; an inline initialiser changes nothing; draft `out/drafts/PNet_AddNode.c`),
  `08108144` (`PNet_GetLastChild`, 11 of 21 shifted, one insn more: the loop is unrotated, `for (;;) { if (i < 0) break; ... }`, and the original has one `mov #84,r3` for the multiply ahead of the loop and the one in it, ours a second for the hoisted one; cse2 keeps the cheap constant, so the first multiply has to come behind the hoisted load to be canonicalised to it; a `do {} while (0)` around both does not do it; draft `out/drafts/fable8/PNet_GetLastChild.c`), `0810c910` (`MelBank_Free`: the original saves r8 without using it and has `bank` in r9 and `handle` in r10, the plain form has them in r8 and r9; an `int` result returned uninitialised is two insns longer; draft `out/drafts/MelBank_Free.c`), `0810c950` (`MelBank_Create`, 45 halfwords, one insn short, all in the `(size - 6) / 7` block: the original has `rest` in r3, the quotient temporaries in r6 and r7, `bands` in r2 by `mov r6,r2; sub r7,r2`, and for the range test copies it (`mov r2,r3; add #-1,r2`, r3 stored); ours has `rest` in r2 and the quotient in r3 in place. `rest % 7 == 0`, the divisor in a local (a real division, shorter), a second variable for the stored count and all declaration orders give the same code; draft `out/drafts/MelBank_Create.c`).
- SAIP: `0809ae5c` (`SaipEventLists_Remove`, 7 halfwords: `lists` in r9 and the strcmp address in r10, swapped; the parameter copied into a local (`lists = self`) gives the original's order of the entry copies and leaves the priorities at 2*5/64 against 1*3/20, so `lists` needs a sixth reference or three insns more of life, or the address one less; the order of the `prev` arms, a conditional expression for the reload and the local declared anywhere do not change them; while/for/guarded do loops, the null tests split and all declaration orders and inits are further off; draft `out/drafts/SaipEventLists_Remove.c`), `0809a570` (`SAIPDbgData_SetSSECallback`, 14 halfwords: the original has `prev` in r9, `id` in r10 and `dbg` in r11, ours `dbg`, `id`, `prev`; `prev` at 7 refs across 156 insns needs an eighth to pass both, and `id` has to pass `dbg`, 2*6/84 against 2*6/82; draft `out/drafts/SAIPDbgData_SetSSECallback.c`), `08098dbc` (22).
- SAOP: `0808f500` (18: the loop guard of the output conversion compares its own zero counter,
  ours the caller's cse'd zero, and two parameter registers swap; counter placement, `||` against `else if` tests and a
  40 s permuter run tried).
- SPM and DSR: `08071dd4` (`SPM_ConvertListCB`, 2 halfwords: the entry stores `ret = 0` (`@(44,r14)`, output reload) and `threadMsg = 0` (`@r14`) come in the other order. Found: the seven SPMMsgAdd*Param failures are seven `else if` arms with the same body, which puts the shared tail ahead of the chain and fixes the registers. Ruled out: `threadMsg` declared or assigned ahead of `ret` (the zero then gets a pseudo in r1 and the `msg == 0` flag is reloaded through r0, 501 off), all 24 declaration orders, `threadMsg = (struct SPMMsg *)ret`; draft `out/drafts/SPM_ConvertListCB.c`), `080793c4` (`MatcherReadSCT`, 5 halfwords: the IoFileCRCInit result sits in r8 and the GetColumnDataByName result in r11, swapped in the original, because the two zero stores of the first-node arm take `res` where the original takes the GetColumnDataByName result, so that one cannot share r8 with `res`. Found: the config allocation is written out in the function, the second test is `matcher != 0 && ret == 1`, the locals are declared `str`, `node = 0`, `path`, and the loop is `while (res = CheckNextLine(scf), res != 1)`. Ruled out: `res` for the GetColumnDataByName result, flipped `if (res == 0)` and `== 0` arms, the store order in the first-node arm, declaration order of `err`, `res`, `node`, `next`; draft `out/drafts/MatcherReadSCT.c`),
  `08077d68` (`SPMConvert_Create`, 13 halfwords, only the order in the run of field stores: the original loads `f96` into r1 first and stores it third, with the constant 1, `f100`, `f104` and `f108` going through r2; ours puts all of them through r1. Best order f100, f104, f96, error, lists, then the zero stores; the firmware's own store order gives 22 and `f108` ahead of the zero stores 38; 240 orders of the first five tried; draft `out/drafts/SPMConvert_Create.c`),
  `08083934` (`SCLFile_GetCollation`, 10 lines: the original zeroes a register of its own after the null tests (`mov #0,r12` in the `bf.s` slot) and stores it as `str = 0` after the failed ReadString8, and copies `collation` early; ours takes the zero from the StrLen result (`mov r0,r11`). An extra zeroed local assigned there is folded back to the result register by cse; `if (ret != 1)` after StrLen moves it to the FindTag result; sequential `if (ret == 1)` blocks are further off; a local zeroed at its declaration or at the head of the else arm and stored as `str = (char *)zero` is folded the same way (cse takes the register tested last on the path); draft `out/drafts/SCLFile_GetCollation.c`).
- Speller (`spellm/`): `Spellm_AddMatch` `080d4f70` (15 of 338 halfwords, size right: r9/r11 swap in the sift-down of
  the heap. The original allocates `child` before the two heap values; ours has `child` at 7 references across 83
  insns (0.169), `a` 7 across 78 (0.179) and `b` 4 across 39 (0.205), so `b` takes r9. Ruled out: the comparison as
  inline function, the swap repeated in one arm per comparison (not cross-jumped, 16 to 48 bytes long), a `next`
  variable, the break as else arm), `Spellm_LoadData` `080d90fc` (16 aligned, size right: the original has `start` in r6 and computes the size
  argument there, ours r5. `start` has 3 references across 167 insns (0.018) and comes after the constant 1 that cse
  shares between the two range tests (3 across 140, 0.021), which takes r6; the original allocates `start` first,
  so it has a fourth reference there. cse removes any use written while `p` still equals it: `p = start + 4`,
  `&start[4]`, the size through a local, integer casts).
- Speech output (`stts/`): `STTS_SynthesizeText` `080defdc` (21 of 274, size right: registers of the UTF-8
  loop: the first byte's pointer and its zero-extended value are in r4 and the `&c` argument of the inlined reader in
  r8, ours r2, r2 and r4, although both pseudos lead the allocation order and r2 is free), `STTS_PlayFile` `080e322c`
  (size right: `stts` r9, the inlined helpers' error code r10, `ret` r11, ours r11, r9, r10. One `else if (...) ret =
  STTS_ERROR;` arm per call gives the second helper its own `mov #0`, as the firmware has; left are the order of
  those three (`stts` 21 references across 750 insns, the error code 7 across 92, `ret` 24 across 800) and the zero of
  `status`, which the firmware loads on its own and ours shares with the `playing` flag).
- DSR (`starrec/`, `dsrservice/`): `DsrF_LoadParams` `080aaf0c` (16
  aligned, 4 bytes long: the address of the switch parser is in r2, ours r0), `DsrF_GetAdaptedModel` `080b1628` (7 of
  254, size right: schedule of the loads of the pointer arguments. It is alias sets: in the found arm the `short`
  store `*id` must conflict with the load of `scores[index]`, which reading the score through a union member
  (`union { int value; short half; } *scores`, alias set 0) gives: 5 left, all in the not-found arm, where the
  original loads the `id`, `last` and `score` pointers before the first store and stores `*last` before `*id`.
  That needs the `id` store above the `last` store in priority while `last` is stored first; no order of the four
  statements with `score` as `int *` or as the union gives it, `first`/`last` through the union is worse (88).
  Ruled out before: all 576 statement orders of the two arms, the id through a union (94), a `for (;;)` body), `Phones_AddLength` `081026ec` (6 of 136, size right: the index of `trans[k]` is in r2 and
  its factor 6 in r1, ours r1/r2 with the table in r0. In ours loop moves the 6 out of the inner loop (47 insns,
  the threshold is about 67, 3 less per moved insn) and reload brings it back into the free r2; a longer loop
  keeps it inside but the index still takes r1. A `for (;;)` with `break`, a label loop: no change), `Feat_Compute` `0810e4fc` (25 aligned, 4
  bytes short: the original loads the shift count 3 twice, for `first[i]` and for `count[i]`, ours once. Combine
  folds a count into its shift only when it has one use, so cse did not share the two in the original: a block
  boundary stands between the two statements).

### Drafts with the right structure

Every call and block is in place; what is left is register allocation. Priorities are greg's `floor_log2(refs) * refs /
live length` from a `-dl -dg` dump.

- `SAIP_InitDevice` (`080962d8`, the channel source creation inlined): 74. The original keeps a zero for `config.f12` and
  `config.parent` in r11 across the calls and spills `channels` to `@(144,r14)`; ours gives r11 to `channels` (4 refs over
  140 insns). An outer `int zero = 0;` passed to the helper has the right priority and the frame only when a test
  `if (ret == 1)` after `StarRec_CC_ChannelConfig_Normal` ends cse's block, which adds a `cmp/eq #1` the original does not
  have. Tried: zero locals and parameters, repeated stores, flat and nested `ret == 1` chains, foldable null checks,
  `max-cse-path-length` 1 to 13, and a hill-climb over statement and declaration orders (95 to 74, r11 stays with `channels`).
- `GdmResHeap_Alloc` (`080fe080`, a best fit search, block link and new block, all inlined): 26 of 215. It needs
  `if (found == 0) return 0;` in the search, `entry` advanced only in the arm below the end, `best = cur + 16` before the
  other fields of a new block and `size` set before `owner`. Left: the search result and its copy sit in r1 and r7 and the
  new block's data pointer and `best` in r2 and r4, where ours merges each pair: the original tests r1, uses r1 in the first
  `if` and r7 in the second. Tried: a separate result variable, assignment orders, a 55 s permuter run, a `result` variable
  with one return in the search helper (37), a result variable for the final `best` only, copies of the helper's result in
  the caller in four forms, a hill-climb (all 28 or worse).
- `GdmRes_LoadCode` (`080fd95c`): 35. After the string table's allocation the original tests r0, ours r10, and in the UTF-8
  reader it keeps `b1` out of the `& 0x1f` and `& 0xf` results, which ours computes in place in r8. Tried: `const`,
  parameters, byte types (`unsigned char` gives the masks and an extra `extu.b`), operand orders, helpers, a hill-climb over
  statement and declaration orders (no gain on the 35 shape).
- `prompterRegisterCallbacks` (`08054ee0`, `prompterCheckSystemcallConfiguration` inlined): 52; `err` r13, `ret` r12, the
  helper's result r11, configuration manager and name r10, component copy r9. Tried: declaration orders, `do while`, a
  permuter run, a hill-climb (no gain).
- `prompterInit` (`0805963c`): 48 of 1191. It inlines `prompterCheckDecoderConfiguration` (two `switch (err)` with cases 0, 9,
  default) and `prompterPrepareDecoding`. What got it from 112 to 48: dead `ret = 1;` arms on the three guards at the top
  (they give cse its path and the shared return), and the locals of `prompterPrepareDecoding` in the order `isDefault`,
  `name = 0`, `started = 0`, unsigned `err = 0`, `section = 0`, `inst = 0`, `domain = 0`, `ret = 1`, `rate = 0`, `size = 0`,
  `sectionLen = 0`, `noTts = 0`, `initialized = 0`, `found = 0`, `i`. Left: `ret`, `name`, `err` of the first helper in
  r10/r12/r11 against r11/r10/r12, and the second helper's entry zeros stored from r8 against r1. Tried: all orders of the
  first helper's locals (three sets of up to 6720), `err` zeroed late, a separate zero variable.
- `uarRemote` (`080fa714`, the remote state machine of `uniaudioreader/`): 85. `while (state != 7)` around an
  `if / else if` chain in the order 0, 2, 1, 4, 5, 3, 6, default, `struct uarPlay *const play`, `type` an `unsigned char`;
  `struct uarCom` needs a `send` function pointer after its last member. Left: reload rotates r0 to r3 where ours uses r0 to
  r2, `msg + 2` not folded and a fresh `mov #0,r3` for the loop test in the sample block response, `clrt`/`movt` for
  `msg->data = 0`, and the pool placement in the receive arm. `max-cse-path-length` 4 to 14 does not help.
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
- `SaopChain_Create` (`0808fa64`): 363 of 1579. `if (bad argument) ret = 1; else { ... final block }`, the chain allocated
  inside the `else`; seven helpers inlined in this order: format (`SaopChain_ParseFormat`, `SaopFormat_Set`), PaCo, devices
  (name copy, `SaopDevice_Create`, end callback), channel binding (`found != 1` loop), converter (two `calloc`, a three
  field parser with limits 50000, 2000 and 1, `StarRec_CC_Init`, a per channel input search and `StarRec_CC_ChannelAdd`),
  latency (`double` maths, `chain->f16 = (unsigned int)(...) + 1`). The helper at `08091e38` creates the format, the one at
  `08092624` returns a device's channel ids. Left: every helper's `err` is on the stack in ours and in a register in the
  original, the zero inits read `ret` back from its slot in another order, and the first `ret = 7` arms are not shared.
- `SAIP_SyncThread` (`08095158`): 746 of 1702, structure only. Helpers inlined: start message (data and reference
  channel, four header setters each), recognition data, hands-free data (takes the 16 byte header the thread got from
  `StarRec_CC_InputProcessing`), the `switch (saip->state)` over them, AMX packet reset and release, packet handling. The
  inner loop is `do { ... } while (ret == 1 && more != 0 && last == 0)`. Left: the original has `saip`, `done` and the
  overrun counter of the thread in stack slots 112 to 120 and gives every helper's `saip` copy a register; ours keeps the
  thread's `saip` in r11 and spills the helpers' copies and results, eight bytes more frame. A parameter typed
  `struct Saip *`, a `const` local, `while` and `for (;;)` loops change nothing.
- `SAIP_InitMode` (`08096a64`): 199 of 1983, long runs identical. Inlined: SSE setup (BSD file loader into a 28 byte
  table of up to three files, recognition and hands-free mode setters, the post configuration file loader with the SSE
  message helper), converter setup (three channel control parameters with limits 50000 and 2000) and the result buffer.
  It needs early `return ret;` with `ret = 6;` set once before the eight configuration reads (an `else if` chain with
  `ret = 6` in each arm is 550), `(rec | ref)` for the echo switches, `size != fread(...)`, and
  `saip->f148 = saip->f140 == 22050 ? (unsigned int)saip->f144 >> 1 : saip->f144;` (a temporary is 398). Left: the original
  loads `ret = 5` and `ret = 4` into r9 and jumps to one exit, the zero inits of the SSE setup and the converter setup use
  other registers and orders, `ret` and the file handle of the post file loader are r10/r11 against r11/r10.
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
- `DecoderTts_SetOption` (`080dc37c`, options `VoiceID`, `OutputSampleRateID`, `TTSScrapTimeID`, `Mode` and `Reset`): 105
  aligned, 4 bytes long; the prologue and the first half match. In the reset part the original stores `f80 = 0` and
  `callbackArg = 0` from fresh zeros in r0/r1, ours from r13, known 0. The inlined request helper has its own copy of the
  codec in r13, used only to signal the text mutex, and loads the name again for `*name`; passing the handle and copying it
  in the helper changed nothing. `codec = handle` has to follow the initialisation of the text buffer. The `SampleRate`
  string lies in the `.rodata` of `DecoderTts_Create.c`, so the two need one file or the `extern` form.
- `SSDsr_RecogFromFile` (`080ea6c0`): 72 aligned, 16 bytes short.
- `DSR_SetInfoMessage` (`080eeacc`, 84 aligned, 4 bytes short) and `DSR_CheckDSR` (`080ee68c`, 263 aligned): the search
  loops of the original are entered with a `bra` to a bottom test on `found ^ 1`, a shape ours does not give. Untried there: the entry test as an
  inline helper with two returns in the loop condition, which gave that shape in `SttsConfig_GetDecoder`.
  `DSR_GetRecogInfo` (`080f002c`, no draft) has the same loop.
- Drafts with the calls in place but registers or loop shapes far off, by aligned lines: `DecoderAns_Decode` `080a1954`
  (134), `Spellm_SortUnits` `080cd3f4` (47), `Spellm_UnpackLanguage` `080d2aa8` (113), `Spellm_FindLanguages` `080d4024`
  (50), `Spellm_SortMatches` `080d4b8c` (27), `Spellm_GetParam` `080d4cfc` (52, size right), `StarRecFile_Open` `080ffda0`
  (69), `StarRecFile_Skip` `08100468` (90), `StarRecTree_MergeNodes` `08101940` (57, size right), `StarRecNet_Activate`
  `081023b4` (183), `LexFile_BuildMasks` `08105f20` (75), `Lexicon_Create` `08107ec0` (68, size right),
  `Srec_ComputeFeatures` `0810d29c` (220, size right), `Decoder_Transform` `0810d7b0` (104), `Agenda_Push` `081131f8` (49,
  size right), `Chart_FindPath` `08113b40` (35, size right).
- `08114e14`, `08114f90`, `0811511c`, `08115390` and `081144a0` call each other and the codec (`08114cbc`, `081164e8`)
  and do its LPC arithmetic: part of it, skip.
- `PNet_AddPhases` (`08109a2c`): 1336 for 1328 bytes, frame and flow match. The original spills through r0-r3 and r7, ours
  through r0-r2, which turns the reload rotation everywhere; the pronunciation loop ends `mov.l; bra test; tst` where ours
  has the load in the slot. Ruled out: for/while/do forms, volatile, a separate loop variable (closest), types of the mask.
- `StarRecTree_Remove` (`08101af4`): 14 halfwords, size right, only the loop that renumbers the free links (`0810205c`):
  the original holds `i + 1` in r1 and the link pointer in r2, ours r11/r0 and r1. Ruled out: own variable, sharing it
  with every other index, `links[i].next` as successor, do-while, pointer local, block-local successor, explicit loop
  exits (about 35 forms, none under 14). In ours the successor is copied to `i` and so prefers r0 in regclass pass 2;
  the original has it in r1, loads the rule into r0 first and compares on the temp, and shifts with `mov #3,r0; shld`.
  `j` is one pseudo for all its loops (9 references across 36 insns, 0.75) and loses r1 to the link pointer; fresh
  variables for the loop change the code after it (167).
- `DsrParam_ScanValuesV` (`080aa4e4`): 1984 for 1996 bytes. The original holds the result in r12 and the list pointer of
  the pattern query in r13, ours swapped (the list pointer's allocation priority 0.157 must fall below the message
  pointer's 0.143), and case 7 of the static switch keeps its own va_arg head at `080aabf4`. Ruled out: error variables
  per arm, `ret = 0` per case, order of the two stores, ident lookup as inline helper (any
  parameter order), `switch` or one result variable in the inlined helpers, a second `Text_Join` arm that cross-jumps.
- `SPMConvertThread` (`08078398`): 98 halfwords, size and flow right. The languages case zeroes `resp` and the helper's
  first four locals through two registers, cse shares one across the `== 1` branch in ours; `ret`/`state` of the two abort
  cases are in r8/r9 and the reset helper's `msg`/`conv` copies in r9/r11, ours swapped (equal priority). Ruled out:
  switch, inverted test, own flag, one variable per case, declaration order. The 98 is with a dead
  `state = 1; while (state == 0) result = 0;` in front of the helper call, which must not stay: without it (268, 4
  bytes long) cse1 gives the helper's first four zero stores the pseudo of the case's `resp = 0`, that zero then
  lives over the call in r8 and the helper's `resp` copy is spilled. The original has a fresh zero in r0 there, so
  the path from `resp = 0` into the helper was cut for cse1 and cse2 (a label with two uses in front of the helper,
  gone later). The call result through a variable, two separate `if`s and a flag all keep the path.
- `Svox_LoadLingware` (`080e1b48`): 31 aligned, 8 bytes short. `value = 0` of the numeric id is built in r0, ours r1 (load
  and reload case); in the reload arm the original reads `player->pool` through the outer `player` and keeps the
  `item == 0` test cse drops in ours. Ruled out: types of `value`, shared parse helpers, a zero passed as parameter,
  extra conditions on the outer `if`, the reload as inline function.
- `MatcherGetResult` (`0807d9cc`, inlines the text and TEF store helpers): size right (6184), main body and text helpers
  match. In the two TEF helpers the original spills the `matcher + 64` pointer (slot 320) and keeps `&ortho` in r13,
  `&language` in r12 and `&region` in r9; ours keeps `matcher + 64` in r12 (priority 0.125, must fall below about 0.08).
  `stop = 0` is declared first. Ruled out: a sub-struct pointer as parameter or local, `||` chain, nested and two-step
  open tests, switch and ternary forms of the `f112` test, a shared open helper, declaration orders, parameter orders of
  the TEF helpers.
- `Phonetizer_Start` (`0810a508`): 1 halfword, size right: `0810a9c6` is `mov r5,r9` where ours has `mov #0,r9`: the
  index of the lookup helper starts as a copy of its `err` (r5), set to 0 just before. cse folds any copy written in
  the same block (`index = err`, chained assignments, a zero pinned to r5); `err` itself pinned to r5 keeps the copy
  but swaps `index` and `last` (r8/r9, 167 off). postreload leaves a register copy alone, so the copy must reach
  reload: a label stood between the two assignments through cse and combine. Ruled out: about 50 forms of the zeroes
  around it, declaration, statement and helper parameter orders.
- `SpeakerStats_Adapt` (`0810bd30`): size right, registers differ (554 aligned). The original has the offset pointer in
  r11, `score`, `ret` and the line pointer in r12, the shift in r7 (ours r5) and the line in r6.
- `080d5784` (14712 bytes, spell matcher): untried.
