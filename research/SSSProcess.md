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
lists (`0809f110`-`080b2e38`, `080fe7d4`-`08115bf0`), the spell matcher (`080cbd60`-`080d9d70`) and the larger SPM
functions (`08074c68`-`0807fa18`).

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
- `08078a0c` (`SPMGetPath`): one delay slot: the original fills the `bra` of the wrong type arm with `*path = file`, ours
  stores before the `bra`. The rest matches with an else-if chain that sets `ret = 0` per arm.
- `0808373c` (id of a list file, tag, value, CRC): 11 lines. `int bad = file == 0 || value == 0;` ahead of `int crc = 0;`
  gets the order; the zero takes r2 instead of r0 and `ret` is `movt` instead of 1.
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
  ternary tried), `0810d4e0` (10: `table` and `code` swap r4 and r9), `0810d5ac` (44), `081021c4` (8: the loop variable is copied
  once more), `08110470` (56, one shape tried), `080b2224` (9: `data` in r2 instead of r3), `080b239c` (86, one shape tried),
  `080fd600` (2), `080b2742` (34: HI and SI zero share r2), `081108a8` (6), `081130cc` (20), `08113438` (4).
- StarRec session (`DsrF_*`, `0809fde4`): `080a8f5c` `DsrF_CheckState` (3: the zero of the counter is loaded two instructions late),
  `080af980` (12: `srec` loaded in the slot of the mode 5 branch), `0809fde4` (15: value, `ret` and the `strcmp` address rotate).
- Dialog interpreter: `080a9ad8` (8, case order), `080a4c74` (1), `080a4d40` (jump table against bit test), `080a4a5c`, `080a72fc`
  (60), `080a4dd4` (36), `080a7fb4` (11).
- Spell matcher: `080cc228` (31), `080d23d4` (10), `080d2484` (26), `080d2670` (7), `080d309c` (6), `080d451c` (12), `080d987c`
  (15: r9 and r10 swap between the pivot and `last`).

- `LexCols_Create` (`08105564`, starrec: 68-byte index with the three `LexCols_Grow` columns, fields copied from the info block, then a walk over the 4-byte step records up to the first one with `more == 0`): 103 of 148. Known: `info->f28` is a short; the walk is `for (;;) { if (pos >= count) break; if (step->more == 0) { ...; break; } ... }` with the single-step case inside (after the loop the blocks come out in the wrong order); the code index is built on the pointer, `codes + offset`, `+ mid`, `+ 2`, `+ right`, `[left]`. Left: the original shifts the context byte with `shad` by -4 and masks it in r0, ours gets `shlr2` twice even through `int` locals; it keeps the step pointer in two registers (r7 stored, r5 walked); it reloads the index from its stack slot in the single-step case where ours keeps a copy.
- `Spellm_FreeMatches` (`080d3458`, spellm: tail call to `TtsBuffers_Free` when `f744 == 2`, else free `f780`, clear one cell per row of `f760` and refill the 20-byte match records at `f772`; `f44`, `f160`, `f744`, `f748` and `f752` are in `spellm.h` for it): 3 of 142. Needs `if (f744 != 0)` byte store first, `if (i <= f44)` record first, and the record stores as `f0 = 32000 - (i >> 8); f2 = 32000 - (i >> 8); f4 = -i & 31; f8 = 0xffffff; f12 = 0; f16 = 0;` with the expression written twice. Left: the loop preheader loads `0xffffff`, 0, 32000, then the offset's 0 and -8 last; ours loads -8 second and the zero after 32000. Not moved by: all orders of the six stores, a `short` or `int` local for the value, chained assignments of the value or the zeros (all worse).
- `DSR_GetVersion` (`080ee0cc`, dsrservice: the `ret` chain of `DSR_StartTraining` around an inlined `SSDsr_GetVersion(dsr, &version, &info)`: guards on the router, `*version`, `*info` and `handle >= 0`, `DsrF_Initialize` (`080ac104`), `DsrI_Info` into `*info` with version `1.5.6`, `DsrF_Abort`, `handle = -1`, both freed on failure; then `080edc90(dsr, response, version, info)` and `getversion_error` `SSS_ERROR`/`SSS_OK` in two arms): 242 of 370, all of it one cse difference. The original's cse path ends after the second guard arm, so from the third on it reloads the `SSDsr_SetErrorMsg` address and uses the helper's own `dsr` (r8) and `info` pointer (r13); ours keeps the outer `dsr` and r12 to the end of the guards, which also swaps r8 and r10. Ruled out: early returns in the guard arms, `dsr == 0 ||` and pointer checks in the first guard, extra foldable `handle == 0`/`dsr == 0` arms ahead of the helper (744, any number of them). As a diagnosis `--param max-cse-path-length=6` gives the size (748) with 65 left, registers only (`msg` r9 for r8, `dsr` r8 for r10, `ret` r12 for r11), so four path entries are missing in ours; the firmware also stores the helper's `value = 0` from `ret` (r11) where ours uses r0, the `GCFStruct_CreateRespHeader` result, so its path does not know that result as zero. Draft in the handoff as `DSR_GetVersion.c`
- `080ea360` (dsrservice: the service handler in front of `DSR_GetRecogResult` (`080ea25c`); message type 3 aborts under `audioLock`, type 1 creates the response and, unless a result is already active, takes `respLock` (now in `dsrservice.h`), calls `080ea25c` and parks the response in `dsr->response`): 1 insn of 388. The `getrec_error`/`parseres` reply is sent from two places (result active, and `080ea25c` failing after the unlock) and crossjumped into the second; as an inline helper `(dsr, &response, &fv)` or written out twice it gives the same code. Left: after `CDispatcher_SendGCFStruct2Router` the original has a plain `bt` to the final `mov #0,r0`, ours `bt.s` with that `mov` stolen into the slot. Ruled out: `== 0` test with `return 0` first, clearing `response` on success, testing the helper's result, an r0 keep-alive asm in the failure arm (worse), empty asm statements after the branch, the same test in the caller. Sending through a result variable
  (`ret = Send(); if (ret != 0) { ...; ret = 1; } return ret;`) gives the right size with the branch one insn further,
  past the `mov`. Not a redundant insn (a call lies between) and r0 is not live on the fall-through. A plain
  branch to an insn reorg could have copied is what is left when reorg undoes a far-branch split
  (`gen_far_branch` hides the slot with `stuff_delay_slot`), so the branch was out of range when `sh_reorg`
  shortened branches; lengthening the tail (as a test) never gives it, the branch then goes to another stub's near
  label and still takes the `mov`. Draft in the handoff as `DSR_GetRecogResultService.c`

### Near misses

Drafts with the right calls and blocks, by differing lines of the disassembly. For most of them only declaration
orders and split conditions were tried; "swap" is two callee-saved registers exchanged throughout.

- Speech output (`stts/`): `SttsJob_Send` `080dc0ac` (19: `ret` and `job + 64` swap; the job copied after `ret = 0` and the
  split state test bring it down from 29), `STTS_FireText` `080dcc70` (13: a second zero register), `STTS_FindVoice`
  `080dde8c` (11: `*voice = 0` from r1 instead of r0), `STTS_SynthToBuffer` `080df28c` (25: `ret` and the engine base swap),
  `SttsConfig_GetDecoder` `080e05bc` (14: shape of the search loop), `Text_Escape` `080e07c0` (2: r11/r12 swap, with the
  matcher as an inlined helper), `Tag_FindSpace` `080e0874` (1: `bt` against `bt.s`), `ExportChannel_SendMsg` `080e38e8`
  (6: a second copy of the channel in r8), `ExportChannel_Close` `080e3be4` (7: r8/r9 swap), `ExportChannel_DeInit`
  `080e482c` (3: the order of the two copies of the channel; not moved by reading it through `(*ref)->chan`).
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
- `080e6b40` (builds the path of a memory-mapped file from a directory and a file name and probes it with `fopen`;
  size 528 against 516). Structure: `volatile int ret = 3`, an `else if` chain of `CDispatcher_SendError2Router` for
  the missing arguments, both lengths, `malloc`, `strcpy`, then four `strcat` arms on whether the directory ends and
  the file starts with `\` or `/`, each with `ret = 0` on success. The firmware stores a constant 0 at one shared
  `ret = 0`, reloads `file[0]` into r0 once and has a 4 byte frame; ours stores registers cse knows to be zero (the
  `*path` test and the two separator tests), which keeps them alive over the calls and spills one. Tried: `file[0]`
  read in each arm instead of a local, `|` for `||`, `unsigned char` locals; `--param max-cse-path-length` 1-20 as a
  diagnosis moves the stores but gives no matching length.
- `0810f2d4` (adds a rule entry to the chart: skips the optional symbols, looks the entry up with `Chart_Find`,
  allocates it in the `do ... while (d_0817fe64)` loop, fills it and inserts it; size 364 against 360). The head up to
  the allocation loop matches with the skipping written in place on the `symbol` parameter (helpers inlined for it
  copy the pointer). The firmware then fills the entry through r0, the call result, while r9 holds the copy used after
  the next join; with r0 taken, `left` is loaded once through an `r14 + 64` base and reused for the weight test. Ours
  stores through r9 and reloads `left`. Tried: the stores in an inline helper, a second variable for the call result
  (copied in the loop before or after the error check, or after the loop), `for (;;)` with `break`, a `while` form,
  reading `left` back from the entry, a backward `goto` for the loop, all of these with the stores through the second
  variable. Known: the first weight as `if (entry->f24 != 0) ... else weight = 1000;` gives the firmware's read-back of
  `entry->f28` (with the weight preset and one arm cse skips the block and forwards `right`), though the count rises
  because the entry then outranks `symbol` (12 refs over 66 against 14 over 78) and takes r8; in the firmware the six
  stores are not the entry's refs. cse1 turns `p = call; entry = p` into `entry = r0; p = entry` and cse2, which
  follows the path out of the loop, replaces `p` by the longer lived `entry`; copied after the error check the copy
  sinks below the loop and `p` stays in r0, but the stores still go through the copy.
- `StarRecPhone_Parse` `08100a00` (14 of 176, size right). Structure: `[x]` and `[xy]` codes searched in the table
  from index 1, an unterminated bracket copied to the error buffer, then `=x`/`x:`/`x~` pairs searched through the
  index table, `x\` escapes at `x | 0x80`, and single characters. Matches up to the pair loop with one `short` for
  the bracket code and a second for the pair, and `i = 0` ahead of the pair. Left: the pair sits in r7 and the index
  byte in r2 (firmware r2 and r7), and the escape arm lacks the firmware's `exts.b` of the first character and builds
  the doubled index in an extra register. Tried: one variable for all codes (r7 in the bracket arm too), a third for
  the escape, an index variable per loop, a local for the index byte (`unsigned char`, `int`), a signed index table,
  `int` and `char` copies of the first character, the index computed before the pair.
- `GdmRes_RemoveList` `080a74d8` (first draft only, size 380 against 384). Structure: the empty list for a missing or
  untyped value, a negative position clipped into the count, the value itself when nothing is removed, else a new
  list of the remaining length filled by two loops (head up to `pos`, tail from `pos + count`; with `GdmRes_AddRef`
  for type 4), `GdmRes_Release` of an address-taken copy of the value. The firmware keeps the value in r0 from the
  start, reads its type again from the stack copy for `GdmRes_NewList`, and has `pos` in r10 and `count` in r8; ours
  keeps the type from the first test in r7 and has `pos`/`count` in r8/r9. Tried: the copy for the later part only,
  the body nested under the first test with one result variable (both forms worse).
- `GdmRes_CreateStatic` `080a83e4` (147 of 220, size right). Structure: a `struct GdmRes` header on the stack
  (cleared, magic `0x473a2d29`, `GdmRes_ReadHeader`), a heap from its two sizes at 52/56, the resource allocated
  from that heap and copied over, `GdmRes_LoadCode`, then the chain stack, reference bits, value, node and call
  pools, empty value, temp, argument list and break pool, each stored and tested; any failure frees and gives 1, a
  load error gives the error. Early returns with the error code in its own zero-initialised variable give the
  firmware's size; a single result variable keeps it in r11 over the calls. Left: the firmware has that zero in r8
  only for `*out = 0` and reuses r8 for the `r14 + 124` base, a second zero in r9 for `header.ready` (r9 later holds
  the resource) and `out` in r13; ours keeps one zero in r11 over the first calls and spills `out`. Tried: `res = 0`
  behind the first test (444), `*out` and `ready` stored from the two variables, a separate result for the error.
- Recognition service (`dsrservice/`): `SSDsr_SetId` `080e650c` (2) and `SSDsr_SendEvent2Router` `080e8954` (3): the
  position of one parameter copy; `DSR_GetErrorMsg` `080ec914` (17); `SSDsr_SetTimer` `080e6698` (16: how the
  `call == 0`/`arg == 0` flags combine; `&`, `&&` and `<= 0` forms tried).
- Recognizer lists, lexicon and signal code (`starrec/`): `080dad0c` (5: the pointer in r0), `08100b60` (8), `08100bbc` (21),
  `08100c18` (23), `08103440` (13), `081040ec` (24), `0810793c` (6), `081079c8` (10), `08107ab0` (18), `081080e4` (11),
  `08108144` (6), `08109f5c` (6), `0810c910` (12), `0810c950` (23), `0810dbc8` (20), `0810e2d8` (20), `0810e6e0` (6).
- Dialog interpreter (`gdmres/`): `080a6fa8` (9), `080a7110` (12), `080a7658` (8), `080a7694` (41), `080a7774` (76),
  `080a78b0` (8), `080a7a4c` (2), `080fc144` (20), `080fc404` (4), `080fc6e8` (4), `080fca40` (6), `080fcf88` (41).
- SAIP: `0809ae5c` (10), `0809af90` (29), `0809b258` (12), `0809a570` (12), `0809a98c` (6), `080981b8` (8), `08098a3c` (2),
  `08099f0c` (30), `08098dbc` (22), `08099e88` (3).
- SAOP: `0808e518` (5), `08091990` (7), `08091d44` (35), `08092658` (6), `0809283c` (15), `08092db4` (6), `08092cf0` (6),
  `08092f20` (3), `08093080` (18), `0808f500` (18: the loop guard of the output conversion compares its own zero counter,
  ours the caller's cse'd zero, and two parameter registers swap; counter placement, `||` against `else if` tests and a
  40 s permuter run tried).
- SPM and DSR: `08072758` (2), `08072c70` (3), `08071dd4` (61), `08073b50` (56), `080743ec` (64), `080793c4` (44),
  `0808306c` (70), `08082918` (28), `0806a3c4` (9), `08078c64` (6), `080812a0` (5), `08077d68` (14), `08082768` (34),
  `0807d830` (52), `08083934` (10).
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
- `081119aa`-`08112fe4`, `08114cbc`, `08114d70` and `081160b0`-`08117a20` are an LPC/LSP speech codec, not Harman's: skip.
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
  loops of the original are entered with a `bra` to a bottom test on `found ^ 1`, a shape ours does not give.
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
  per arm, `ret = 0` per case, order of the two stores, ident lookup as inline helper, parameter order.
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
- `Spellm_MatchWord` (`080d5214`, scores one spelling against the rule graph row by row; `Spellm_SetSpellings.c` calls it
  `Spellm_AddSpelling`): 356 aligned differences, frame right. All callee-saved registers are right except that the
  original holds the previous row in r8 and the cell pointer in r9, ours swapped (allocation priority of the cell pointer
  0.364, has to fall below the row's 0.329); the first row's rule index is in r4, ours r5. Needs `short f66; int f68;` in
  `spellm.h`. Ruled out: indexing the first row through the row pointer, `MIN` against written-out arms, the order of the
  statements at the head of the row loop.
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
