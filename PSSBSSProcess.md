# PSSBSSProcess

Build facts and open functions of the PSSBSSProcess whole link (`PLAN.md`). The procedure and the general source
shapes are in `WHOLE-BINARY.md`.

## Build

`make PSSBSSProcess` links the firmware file (ifs-root executable, 3.8 MB) byte for byte from real objects plus the
asm generated from the firmware file for the code not yet in C.

| Part | Source | Built with |
|---|---|---|
| SQLite 3.3.7 (two runs of objects: `legacy`..`where`, `analyze`..`date`) | GitHub tag `version-3.3.7`, generated files rebuilt; `opcodes.[ch]` from the 3.3.7 source zip (no awk reproduces their numbering) | GCC 3.4.4 **i686-hosted** `-Os -fno-gcse -ffunction-sections -fdata-sections -fdelayed-branch -DSQLITE_DISABLE_LFS -DTEMP_STORE=3`, QNX 6.3.2 headers, gas `--isa=sh4 --no-pad-data-sections` |
| Harman/Temic code in C | `layout/PSSBSSProcess.cobjects`, one C file per function with its `cflags:` comment | GCC 3.4.4 `-Os -fno-gcse` (`-gcc=3.4`) |
| io-char | `src/PSSBSSProcess/io-char/` | QNX's GCC 2.95.3 `-O -fno-delayed-branch` (`-gcc=2.95`) |
| QNX libpm/libps after io-char | `src/PSSBSSProcess/libpm/` | qnx-nto GCC 2.95.3 `-O -fno-function-cse`, delay slots on (`-gcc=nto2.95`) |
| libc's `_salloc.c` and `slog.c` (unit4, after `-lc`) | `src/PSSBSSProcess/libc/` (openQNX 6.4.0 source, unifdef'd for the threaded non-`__NEUTRINO__` build) | GCC 2.95.3 `-O2 -fno-delayed-branch -msmallpools` (`-gcc=2.95`); `-msmallpools` drops the label alignment after barriers |
| libgcc's `__set_fpscr` and `__fpscr_values` | `src/PSSBSSProcess/libgcc/set_fpscr.s`: `qnx/libgcc/lib1funcs-3.4.s` with `L_set_fpscr` (a `.s` in cobjects is assembled with its `asflags:` comment) | gas `--isa=sh3e` |
| `__ashldi3`/`__ashrdi3` (neither SDK `libgcc.a`) | `src/PSSBSSProcess/libgcc/ashldi3.c` (`libgcc2.c`) | GCC 3.4.4 `-O2 -fno-delayed-branch` |
| code not yet in C, remaining QNX static code and libgcc pieces | `tools/fwasm.sh` asm from the firmware file, assembled into an image, `tools/linkasm.py` units from it (`layout/PSSBSSProcess.link`) | gas `--no-pad-sections` |
| runtime | `crt1`, `crti crtbegin crtend crtn` with `SHARED=1` | ld 2.16.1 `-z now --gc-sections` |
| libraries | the firmware's own `.so` files with section headers put back (`tools/soshdr.py --sizes-from`) | |
| ifs-root form | `QNX_usage` from `src/PSSBSSProcess/PSSBSSProcess.use` | `tools/qnx_info.py --fill-bss --load-paddr --usage-raw` |

- Link order: `crt1 crti crtbegin unit0 sqlite1 unit1 sqlite2 unit2 -lpal_core ... -lsocket unit3 -lc unit4 crtend crtn`.
  unit3 is statically linked QNX code (32-byte aligned functions from `0x82321a0`, then libgcc's `__set_fpscr`,
  `__ashldi3`, `__ashrdi3`), unit4 the allocator pieces (`_Salloc_*`, `_curbrk`, `_mmap`) that come after `-lc`.
  This order is what `.dynsym`/`.dynstr` record: ld 2.16 numbers dynamic symbols in its hash order, the hash key of a
  symbol from a versioned library is `name@@VERSION`, and `.dynstr` follows the order symbols became dynamic, i.e.
  when the library defining them, or an object after it, was read.
- Everything below `.text` (ELF and program headers, `.interp`, `.hash`, `.dynsym`, `.dynstr`, `.gnu.version*`,
  `.rela.dyn`, `.rela.plt`, `.init`, the 380-entry `.plt` at 080466f4..08049360), `entry` (crt1's `_start`) and
  `.fini` are what ld 2.16.1 and the SDK crt objects produce from the link; the unit sections start at 080493dc. The
  asm image has none of it: linkasm takes its segments from the `part` lines of `gen/layout.txt` when the image has
  no ELF header, and the import sizes `soshdr.py` puts into the libraries' `.dynsym` come from the firmware
  executable. Words in asm data that point at a PLT slot are `import` addresses in the link description. In seg1,
  `.ctors`, `.dtors`, `.dynamic` and `.got` are linker output too but still sit inside the asm data block
  `data_0839def0`.
- Five imports have `.dynsym` entries but no PLT slot (`puts`, `putchar`, ...): their only references were in code
  `--gc-sections` removed. A `gcref` line in the link description emits such references in a discarded section.
- Firmware code nobody references (io-char's `iochar_regdrv_power`) still has to stay: once C objects split the
  units finely, such a unit would be collected. Each unit section starts with a global `__unitN_<section>` label and
  the link passes `-u` for all of them and for every global function of the C objects that is not an export, which
  makes them GC roots. A `-u` enters its symbol into ld's hash table before any object, and an export that shares a
  hash chain with another dynamic symbol then swaps places with it in `.dynsym` (`StarRec_UTF8_strncmp` and `close`).
  The C objects go into the link order by their `.text` address, not by their first section.
- Linking against stubs reorders each library's `.dynsym` and changes `.dynstr`; the firmware libraries themselves
  (with section headers restored) reproduce it. The SDK's `libc.so.2` has other symbol sizes than the link-time one.
- Unused SQLite functions and their static data are gone (`--gc-sections` with function and data sections). The GCC
  and binutils changes SQLite needed are in `WHOLE-BINARY.md` section 3.
- To move Harman code into C, compile the object (`ccmatch.sh -g 3.4 ... -Os -fno-gcse`), add its cobjects line,
  and keep `cmp` clean.

## Gotchas

- A new C file is only built when `layout/PSSBSSProcess.cobjects` has its `address path` line (kept sorted). Without
  it the build stays identical from the asm and proves nothing.
- A load the original keeps behind a store of another type (the function matches with `-fno-strict-aliasing`) reads
  a union member, which has alias set 0: sml_SetSession's `s->u.d`.
- Data at its own firmware address can be an `extern ... __asm__("d_<address>")` instead of a `bt_glob` member; the
  original's constant loads show which. The RFCOMM loops run over 7 muxes and bt_muxAlloc touches a list at `mux[m] -
  8`, so the real array is probably `mux[7]` of 0x760 at 0xf0a8 with the 16 DLC slots at `mux + 8`; `btstack.h` still
  models a union at 0xf0b0 plus `mux[m - 1].lnk`.
- A function can start inside the asm data block before it (ATResp_CPMSRead at 0811a828 inside `d_0811a818`): drop
  those words from the data block, register the C at the real start, and delete the following `FUN_` stub by hand.
- A callee that `bodies` already names (StarRec_UTF8_strlen) links only under that name, not `FUN_<address>`:
  use the name in `__asm__`.
- MediaRm_io_devctl carries `__asm__ volatile ("" : : "r" (msg))` before the iofunc_devctl_default call: `msg` has 31
  references in the C and needs 32 (`floor_log2` steps from 4 to 5) to rank above the per-case base pointers in
  global allocation and keep r13. The use emits no code. Where the original's 32nd reference is has not been found;
  an inline wrapper around the call, `&msg->i` and a dead `msg->i.nbytes` read don't add one.
- BssIrmc_Callback and BssPbftp_Callback carry the same kind of use at the top of the ET_DATA_RECEIVED case: `fail`
  has 31 references and needs 32 to outrank the `inst + 0xafc` base (spilled in the original) and keep r12/r13;
  Irmc also needs one more `self` reference to rank above case 3's zero register (self r9, not r10). Where the
  original's extra references are has not been found; `fail = 0` stores and declaration orders don't give them.
- Two zero bytes before a 4-aligned function (an asm `d_` block of `.byte 0x00,0x00`) mark an object boundary: the
  C objects are one `.text` section each with 2-byte function alignment, so a function after such a gap needs its own
  C file (Unidb_Free after Unidb_MapResult). A `.byte 0x09,0x00` gap is padding inside one object.
- C code calls SQLite by its real names (`sqlite3_step`): `cplace.py --real` gets the names the SQLite objects define
  and leaves those references to the final link.
- An 8-byte local struct whose address is passed on is an ADDRESSOF candidate: GCC gives it a DImode pseudo and its
  stack slot only at the end of the frame, accessed through `r0` = frame + 64 style bases. The original keeping such
  a struct at a callee-saved base register (`r13` = frame + 104, VCard_DAOpen_Call) means BLKmode, which a flexible
  array member (`char end[];`) gives.
- `tools/fnrefs.py` lists the functions not yet converted. Not started in the channel code: 081f3950 (connect),
  081f4ba0.

## Names

The service table at 0x083b57b0 (28-byte rows) holds init, deinit and the profile name (A2DP_SOURCE, AVRCP_CONTROLLER,
BTHS, FBUS_RFCOMM, HSP, IrMC, OPP, SDAP, SPPCRD, ...); the io node list at 0x083b59fc names the devices (a2dpctrl,
avrcpdev, bthsctrl, fbus, ...). Name string-less functions from these two tables. The SDP database (literal 0x83e5728,
`@(12)`) is the `bt_glob` member at 0xe9c0, not a separate object at 0x83e572c.

Each phone driver's string pool ends with its `P001:<model>` string, which its Create logs. The functions named `Iphone_`
(08199750..0819bcc0) use the `P001:HFP10CCAP` pool; the IPHONE driver (Create 0819e78c) is `AppleIphone_`, the
ECALL one after it `Ecall_`.

## Parked functions

Functions tried and left in asm, with what differs and what was ruled out. Their near-miss C is in `out/wip/` unless
noted. Halfword and line counts are the size of the difference.

- DataAccess_Init (08061e24, C in out/wip/pss-low11, sDataAccess_CheckDefValues inlined): the field stores, the
  `cfg == 0` flag spill and the config reads match; the PropertyFilter part is a `switch (r)` with `case 9` first and
  a `filter = m->filter` pointer local (r8 with `add #1`/`add #37` stores). The loop is left: the original keeps `i`
  in r12 and reloads `str` as `@(r0,r14)`, ours cse's `&str` and `&slen` into callee-saved registers and spills `i`
  (frame 120, not 116). The bottom test `(ret ^ 1) & (count > i)` is computed bitwise in the original; ours splits
  it with `cmp/pl`, and `_Bool ret` with `!ret & ...` stops the rotation. `do`/`while`, `&&`, declaration orders and a
  cast `&str` tried.
- sDataAccess_Common_RespCB (08064738, C in out/wip/pss-low20, 1882 of 1906 halfwords, ~500 op lines): a strcmp
  chain over 13 system call names. Frame (`char buf[200]` at 0, the handlers' address-taken locals in chain order,
  `ret` spilled to 0x13c last) matches with the result handlers (IrmcPull, PbftpPull, the aborts, ServiceWrite,
  OppPush, PbapPull) written as blocks in the function that store `ret = 1`, and the four read handlers
  (ServiceRead, IrmcRead, OppRead, PbapRead) as inline helpers with their own `int ret = 0;` after `error`, the
  result ignored: cse stores that zero into `id`/`data`, and it keeps main's `ret` out of a register. Open: the
  three entry checks share one `ret = 1` store where the original has three (r2/r1/r0); `service == 1 ||
  service == 2` folds to a range test the original does not have; scheduling in most handlers. Helpers with
  `int *ret`, or `ret = H()` for every handler, put `ret` in a register or a slot at 0xc8.
- sPhonebook_DownloadViaAT (08056404, C in out/wip/pss-low14, the entry read loop an inlined static helper with
  `const` pb/type parameters, which gives the original's first/last/ppEntries/pNum frame copies; the Insert result a
  `switch`): 41 halfwords, `pb` and `state` swap r12/r11. Global allocation ranks `pb` (19 refs over 381 insns)
  above `state` (25 refs; 316 insns in life1, 600 by local-alloc); an empty `asm` use of `state` after any
  outer-loop statement does not flip them, seven (32 refs) move `state` to r8. The flat form, non-`const`
  parameters, `while` loops, the mode check without `else`, the call in the condition and merging case 5 into
  `default` tried.
- PB_GcfMsgMgr_Call_GetStorageTypesCB (08055c68, C in out/wip/pss-low18, sPhonebook_GetStorageTypes,
  sPhonebook_PhoneGetPhonebooks and sPhonebook_DAGetPhoneBooks inlined, `const` pb on all three): right size,
  register-insensitive 15 opcodes, all from `i = 0` of the storage loop. The original stores it after the support
  loop as `mov #0,r7; mov.l r7,@(r0,r14)` (index form, an output reload of the spilled `i`) and compares `r7`;
  `unsigned int i = 0` at the declaration stores it in the prologue and reloads it for the test, `for (i = 0;
  ...)` gives the base form `mov.l r0,@(8,r7)` with a fresh zero for the compare (19 opcodes). `i = 0` before the
  support loop, `i = k = 0`, `while`, `do`/`while` with an entry test and `i` as the support loop counter (index
  form after the loop, but `i` in memory inside it) tried. `storageList` has to be `long *` or an enum pointer
  so that the found loop's `storageList[i]` load is hoisted past the `int` stores. In ours the `for` form's
  `(set i 0)` gets its value reload in r0 and the base-form address in r7, and postreload turns the compare's
  reload of `i` into `mov #0,r2`; the original's value in r7 with an `r0` index address looks like `i` copied from
  another zero register. `i = 0; for (; ...)`, `while` with `i++` at the end, `i` declared in an inner block,
  `int i`, `numStorages > i`, and `k = i = 0`, `found = i = 0`, `queried = i = 0`, `numPhonebooks = i = 0`
  tried (15 to 31 opcodes).
- sPhonebook_DownloadViaFBUSMultiple (080551dc, C in out/wip/pss-low16, sPhonebook_DownloadViaFBUS inlined with
  `const` parameters on both, its init `ret = 5; memset(&st, ...)` and `pbData = 0` just before `l2c = 0`): 730 of
  732 halfwords, register-insensitive 38 opcodes. The inner `ret` and `pbData` swap r10/r12, which leaves an
  extra `mov r12,r10` after the inline. The state switch's default is folded into the dispatch (`bt.s; mov #0,r8`)
  where the original branches into case 2's `ret = 2; state = 0` tail, and that tail jumps to case 12's
  `state = 0` instead of keeping its own. Writing it `state = 0; ret = 2;` gives 732 halfwords but the same
  default. Moving `default:` and `case 12:` (first, after case 2, after case 17, as a label inside case 17), a
  ternary `pbData`, a `switch (ret)` in the outer, declaration orders and empty `asm` uses of `ret` tried.
- PB_GcfMsgMgr_Call_DownloadCB (0805823c, C in out/wip/pss-low15, sPhonebook_GetCachedStorages inlined): the
  k < 6 / k == 6 download is a `switch (k)` with `case 0 ... 5:`, the type loop walks `char *p` with `*p++`, and the
  SIM handle is loaded before the phone test. Left: the SIM branch. The original computes the flag twice from one
  compare (`movt r0; and #1,r0; movt r1; ...; add #-1,r1`, the else-if testing `(r1 & 1)`), where ours branches once.
  Flags typed `unsigned char`, `int`, `_Bool`, an enum and a bitfield, `== 1`/`== 0`, `& 1`, `~c & 1`, a switch on
  the flag and `(requested == 1) & (...)` conditions tried. `ctx` also lands in r10, not r11.
- sPhonebook_BckGrndDwnldStorage (08056cb4-080580a0, C in out/wip/pss-low23, 249 op lines, 2554 against 2550
  halfwords): a 5-state loop around sPhonebook_ProcessDownload, which inlines sPhonebook_InitPhonebook, the
  per-service loop over `svcOrder` (EvtModeMultiple/EvtMode, IRMCMultiple/IrMC, PBAP, RemovePhonebook; AT, Fbus and
  SyncML are calls) and the SyncML-shaped state machines. Frame (0x1c4), case order, jump tables and InitPhonebook
  match; every helper needs `*const pb`/`const` type and phone (non-`const` on any one is far worse), the inlines
  assign their locals after `memset(&st, ...)` like sPhonebook_DownloadViaSyncML, `msg->type` is unsigned, and
  `char addr[18] = ""` comes after PBAP's other initialisations. Left: pb lands in r9 and ProcessDownload's `ret` in
  r10 (the original r10/r9), and from that the zero-register choices of the IrMC/PBAP initialisations (the original
  stores the spilled flags from a reload register, `msg` from pbData's register); EvtMode's type-1 free/`msg = 0`
  is crossjumped into case 8's failure copy in the original, ours reuses `&msg` and the receive result's zero so
  it stays separate. Inlining ProcessDownload into the case by hand is worse.
- DmlMgr_GcfMsgMgr_SysCallRegisterDmlServiceCB (0804a364, C in out/wip/pss-low10, both helpers inlined): the
  vendor-table helper matches (non-`const` table); in sDmlMgr_InsertDmlService the original spills `ret` to the frame
  and keeps `freeSvc` in r12, ours the reverse (`ret` 10 uses over 306 insns, `freeSvc` 5 over 106). `(ret == 1) & (k
  < 8)` is closer than `ret & ...`; `long`, `const` parameters, a late `ret = 0`, the body written into the caller and
  `ret` declared at the callback top tried.
- DmlMgrDeviceList_Destroy (0804abcc, C in out/wip/pss-low): 9 halfwords with `pp == 0 || (l = *pp) == 0` and `l = *pp`
  again in the else (that gives the original's load into r4 and late copy); `ret` and `l` swap r9/r10 and reorg puts the
  copy into the `bf` slot. Declaration orders, return types, `void *` parameter, early returns and else-if heads tried.
- ObjectAccessCore_DevGroup_Add (08073f64, C in out/wip/pss-low2): the original reads `core->db` and `core->mutex`
  through `core ? ... : 0` for LastInsertRowid, GetTable and MutexSignal (after the entry `core == 0` test), and spills
  `id` and `q` where ours spills `&res`. Written as ternaries, GCC folds them; an inlined static helper for the rowid
  query and declaration orders tried.
- sOA_CmplxType_GetFields_SysCallResp (0806d2e4, C in out/wip/l4): the field loop is neither strength-reduced (`mul.l`
  by 108 and the constant load stay in the loop) nor rotated; its exit test runs `cmp/pl` on entry and `cmp/gt` at the
  bottom, sharing the `movt; and; tst` tail. `for`/`while` rotate and strength-reduce, a `goto` loop keeps one test;
  condition order and forms don't change it.
- sOA_OICmplx_Add_SysCallCB (0807162c, C in out/wip/l4): 11 halfwords; `call` and the `&sc->fields` base swap r10/r11.
  A `void *` call parameter and a `fields` local don't change it; an empty `asm` use of `call` (at the end, after
  the InsertSysCall chain) or of `&sc->fields` pushes `call` below `ret` instead.
- ObjectAccessCore_OICmplx_Add (08077254, C in out/wip/pss-low8): both field loops have the shape of
  sOA_CmplxType_GetFields_SysCallResp's (`mov.w` 108 and 104 loaded in the loop, `mul.l`, no reduced pointer,
  `cmp/pl` entry test). Ours reduces the giv, which also hands `object` r12 and spills `values`; a diagnostic
  `-fno-strength-reduce` build fixes the registers, leaving the `mov.w` loads, the first four zero stores from r1 and
  the count-mismatch branch. `while`, `goto`, `for (;;)` with `break`, `do { } while (0)` in the body, two
  increments, an offset local and `short i` tried.
- PB_GcfMsgMgr_Call_GetPhonebookCB (08055794, C in out/wip/pss-low8, sPhonebook_GetPhonebook and
  sPhonebook_GetSortId inlined): the original keeps `sortId` in a frame slot (@8, written through `&sortId` in r12
  for JAPAN/CHINA/KOREA, so the frame is 36 bytes) and spills GetSortId's `ret` (@32); ours turns `sortId` back
  into a register, drops the EUROPE store and puts `ret` in r12. A pointer local, a `const` parameter, a
  `sortId == 0` test and an `int[1]` tried.
- sPhonebook_DAPhonebookEntry_EvntCB (0805e5b8, C in out/wip/pss-low8): crossjump goes the other way; the original
  keeps the `m == 0` `ret = 1` block inline and the status==2 path jumps into it, ours the reverse. `goto`, nesting
  under `status != 2`, wrapping in `if (m != 0)` and `return 1` tried.
- sPhonebook_VCardNewPhoneookEntry_EvntCB (0805f2c0, C in out/wip/pss-low8): 2 halfwords; the `0x268` offset load and
  the `class_` frame load (@44) swap before the store. Store order, unsigned `class_`, declaration order, an empty
  `asm` and `+ 0` tried.
- DataAccess_Phonebook_PBEntryEvent (08062c1c) and DataAccess_DeviceData_PBEntryEvent (080697ec), C for both in
  out/wip/pss-low8: only `entry + 101` (the number after the 101-byte name) differs. The original loads 101 with
  `mov.w` into r1 and adds the base register to it (`add r10,r1`; in 080697ec `add r1,r5`); ours emits
  `add #101`. This looks like a pseudo equivalent to 101 that reload rematerialised. A struct field, `&name[101]`,
  casts to int and unsigned, `str += 101`, a `char (*)[101]` index, a local `off = 101` and an expression that cse
  folds from the case value tried.
- sDataAccess_Handle_OppPullEvnt (08067c50, C in out/wip/pss-low8): ev/e/evName get r9/r11/r10 (original
  r10/r9/r11) and the object fill stores in another order. Declaration permutations, an `int` `e` and one shared
  result check tried.
- VCard_GcfMsgMgr_Call_RecvGetDataCB (0804dc58, C in out/wip/pss-low8, sVCard_Action_RecvGetData inlined): the
  structure matches. Still different: the `state & 1` test (the original indexes with the base in r0 and ands
  with 1 in r2), `count` in r1 instead of r7, the second RingBuf_GetCount address hoisted into r7, and the
  `maxLen == 0` branch's `st = 1` crossjumped into the read path's tail. `!= 1`, a bitfield, a `const` `vc` and
  four forms of the `min(2 * maxLen, count)` tried.
- sDmlMgr_IdentifyDevice (0804a190, C in out/wip/pss-low8): 18 halfwords; at the first loop's entry cse takes `ret`'s
  zero in r9 for the `cmp/hi`, so `a` gets r10 and `i` r12 (original r9/r11) and the svc/found stores swap. An inline
  helper, `-fno-cse-*`, `ret`/`i` initialisers, `found ^ 1` and an `asm` `"+r"` on `i` tried.
- PB_GcfMsgMgr_FinishBgDlCB (08055ab8, C in out/wip/pss-low7, with sPhonebook_BackgroundDownloadFinished inlined):
  11 halfwords; `ctx` and the `&pb->a[i]` base swap r11/r12 (priorities 0.159 against 0.156 in `-dl`). Block forms,
  a `pb` local, pointer parameters for the inline, a `const` parameter and empty `asm` uses tried.
- VCard_GcfMsgMgr_Call_RecvAcceptCB (0804e000, C in out/wip/pss-low7, sVCard_Action_RecvAccept inlined): the original
  tests `state & 1` as `mov r8,r0; mov.l @(r0,r1),r1; and r2,r1` with `mov #1,r2` where ours uses `and #1,r0`, and
  sets the accept bit from `mov r11,r0; cmp/eq #1,r0; subc r11,r0; and #1,r0` (ours `movt`). Bit fields, a
  helper inline for the state test, the test inside the action inline and boolean spellings tried.
- sVCard_OppObject_ClearAll (0804d084, C in out/wip/pss-low7): all but the loop's null test match; the original loads
  `obj` twice (`mov.l @r14,r1; tst r1,r1; bt.s` with `mov.l @r14,r4` in the slot), ours once. The zero kept in r9
  across the loop only comes from reusing the MutexWait result (`obj = (void *)r`, `r = 0` in the body). A volatile
  or `void *` obj, int-typed tests, a temp and do/while forms tried; a memory clobber gives the reload but moves
  the store. Testing `obj` through another type (`*(int *)&obj`, `*(char **)&obj`), the getLast call in a `while`
  condition (rotated, still one load) and a label before the body don't give the second load either.
- VCard_ProcessThread (0804d7cc, C in out/wip/pss-low9, sVCard_OppObject_ReadData and _DeleteLast inlined with
  `const` parameters): about 120 of 483 lines, all register allocation. The original holds the `0xfc` of `vc + 0xfc`
  in r11 from the loop top to ReadData's MutexWait (`add r9,r11`) and spills `del` to the frame (44 bytes, ours
  40). `msg->cmd` must live in a callee-saved register that cse substitutes for the constant 1 of
  `disconnected = 1` and `empty = 1`; only a later use of `cmd` gets that (`disconnected = cmd` in the draft;
  cse makes a register canonical for a constant when its last use lies beyond the path). Switch, `cmd` variable
  forms and `max-cse-path-length` tried.
- PB_PhoneRegisterEvents_Call (0805c124, C in out/wip/pss-low7): the original gives `ret` r8, shared with the
  memset address of the prologue, so `ret` is born after the memsets and `m` lands in r9. With `ret = 2` in the
  `m == 0` arm if-conversion hoists it to the top and spills `device`; `return 2` avoids that but `ret` still loses
  r8 (61 of 142 halfwords). `ret` initialised or not, merged parameter tests and `= {0}` tried.
- nulldrv object (080aeaa4-080aebc6, C in out/wip/nulldrv.c): GetOps and the five Deinit..Abort functions match;
  Init (080aeae8, 17 halfwords) copies `d` to r2 before the null test and stores `self` through r2, the same copy as
  sOA_Ready_Event. A `p = d` local, a `&d->self` pointer, `if (p == 0)`, a `ret` variable and `p->self = p` all fold
  the copy away.
- DA_vcExport_Type_TERMINATE (080bd8c8, 15 halfwords): matches except that `ret` and the `self + 124` base for the
  SysCallMgr fields swap r11/r12 (the original gives `ret` r11). Declaration order, `register`, storing a literal 0 to
  the parser result, `gcf = ret` and an extra parser pointer tried.
- DA_vcExport_Encode_strcatFold (080be48c, 80 halfwords): appends src to dst, inserting "\r\n " every 75 characters. The
  original keeps `ret` and the character count in frame slots reloaded on every use (volatile-like), saves r9/r10
  without using them, and gives the two `ret = 1` arms separate registers (r1, r0); volatile locals reproduce the frame
  but not the prologue or the unmerged arms. Separate returns and volatile ordering tried.
- DA_vcExport_Key_ORG (080bef64, C in out/wip/pss-mid6): 2-5 values (`num < 2` errors but still emits the line,
  each Get past the second guarded by `num > i`, each later value appended only when non-empty). The original sets
  `ret = 1` again in the parser test's slot and the GetNum arm and loads a fresh `mov #1` for the `num` compare, so
  its CSE does not know `ret` is 1 there; with `ret = 1;` before the tests ours reuses it, without it the head
  changes.
- DA_vcExport_Key_SOUND (080bfa88, C in out/wip/pss-mid7): the rest matches; only the parser test's `bt.s` lacks the
  original's `mov #1,r10` slot, the same lost `ret = 1` as ORG and VCExportEvent. The `.cse` dump shows cse deleting
  the parser arm's `ret = 1` on the first path from the entry; `--param max-cse-path-length=1` keeps it but changes
  the frame. A run-once `do { } while (!done)` around the chain, no `ret = 1` in the pData arm, the VCARD-style
  `if (self == 0 || ...) ret = 1; else` head and a nested `if (pData != 0)` don't bring it back.
- DeviceData_GetAvailableStorages_SysCallResp (0808aca4, C in out/wip/pss-mid7): 9 halfwords, `pCallGCFStruct` and
  `count` swap r12/r13. Their `.lreg` priorities are 2*6/185 and 2*4/123 (0.0649 against 0.0650); an extra
  `pCallGCFStruct` use lifts it over the `str_systemError` pseudo too, and an extra `count` use after the loop
  changes the layout. Its SMS twin 08098868 matches with a different loop.
- DataAccess_SCResponse_BssServiceWriteCB (080b9f7c, C in out/wip/pss-mid9): 19 halfwords in the fbus/fbl2c ok arms;
  the original stores the error-zero r2 before the cb load and loads the fbl2c cb into r0. Event-store orders, an
  `err` local, sub-struct params, block-scoped events and `m = ctx->m` placement tried.
- DataAccess_Call_ExportVCardCB (080b8900, C in out/wip/pss-mid9): 166 halfwords; ours keeps a cse'd 0xfc base and a
  zero in r9/r11/r12 across the CheckSendVCardBuf call, the original recomputes 0x130 as 0x154-36 with fresh `mov #0`.
  Unsigned kind, a local opp, a switch on response, -fno-cse-follow-jumps and reordering tried.
- fbusl2cTransport_Close (080c19c4, 31 halfwords) and fbusTransport_Close (080c2820, same body at 0x58/0x364/0x8e0):
  the original sets `ret = 4` in a delay slot, then branches over an out-of-line `return 3` block that the failing
  close call jumps back to. Early returns, a single `ret`, nested ifs and a `for (;;)` with breaks all lay it out
  straight.
- fbusl2cTransport_ReadCb (080c1f70) and fbusTransport_ReadCb (080c2de4), 2 halfwords each: the original keeps `r` in
  r6 (`mov r4,r6`) for the MsgQ_Put arm, ours in r2. Early returns, `void *` parameters, a local copy, `&queue[0]` and
  cse/regmove flags tried.
- fbusTransport_Deinit (080c26cc, 3 halfwords) and fbusl2cTransport_Deinit (080c25cc, 34 halfwords): with a `void *`
  parameter copied into a zero-initialised local after the null test (as in the matched Open/Init functions) the fbus
  copy matches except that the original loads -1 into r2 and then reuses r2 for `t + 64`, while ours loads it into r1;
  the l2c copy still reorders its w[16..23] stores. Store orders, an unsigned -1 and storing through the parameter
  tried.
- fbusTransport_Write (080c2d58, 4 halfwords) and fbusl2cTransport_Write (080c1ed4, 9 halfwords): the original moves
  `len` into r0 in the delay slot before the `< 0` test and clears r0 on failure; ours clears `len` (r10) and copies
  it. The `fd` local is needed for the schedule and the `void *ctx` parameter for the registers; `return 0`/`return
  len` arms and a `ret` local swap len and t or break the layout. In the l2c copy an `fd` local fixes the schedule but
  swaps `t` and `t + 124` (r13/r12); without it the registers match and the stores of `cmd` and the states schedule
  differently.
- FbusPhonet_Request (080c3608, 4 halfwords): in case 4 the original keeps `msg` in r5 (`mov r5,r1; add #4,r1`) and
  the state byte in r3, moved to r5 at the call; ours loads the state straight into r5. State locals as char,
  unsigned char, int and unsigned, function-scope locals and inline helpers all keep ours.
- smlc_AddMapItem (080c5cd0, 2 halfwords long): with the uri chosen by an if/else on `s->tgt` the head matches; the
  original keeps `&smlc_map` (d_083d4ccc) in r11 and reloads the ArenaAlloc address before each call, while ours keeps
  ArenaAlloc in r11 and reloads the global's address. A local `struct *m = &smlc_map`, folding the length store into the
  memcpy argument and a `luidLen` reload tried.
- smlc_CmdMap (080c5f5c, 16 halfwords): body after ArenaGrow matches; the original computes `&it->src.len` and
  `&it->tgt.len` into r11/r13 at entry, spills `it` to the frame and adds the two aligned sizes as `(u16)(src + 12) +
  tgt + 12`. Inline size helpers give the sum but reload `it` from the frame for the pointers; `unsigned short *` locals
  give the pointers but drop the spill and move memcpy out of r11.
- wbxml_Feed (080c7a18, 7-17 halfwords, draft `wbxml_Feed_080c7a18_draft.c`): only `m` and the type-table base swap
  r10/r11. 080c7770 (DecodeTable, 536 bytes) is not started.
- sml_b64Encode (080d76dc): the original re-reads `in->len`/`in->pos` after the `len <= pos` return and computes the
  copy count as an int `min(len - pos, 3 - cnt)` before narrowing; ours keeps `out` in r8 instead of r9 and does not
  rotate the copy loop. Ternary, int temporary, MIN macro, `while (n)` and `for` loops all tried.
- Base64_Encode (08104fc4, C in out/wip): 25/164 halfwords, block layout only: the original places the shared
  `return
  4` block of the main and pad loops inside the pad loop and the pad loop's `dst++` in a delay slot before its
  latch;
  it also reloads the spilled `i` before `src` after the EncodeChar call. Pad-loop forms and tail nesting
  don't move
  it. Reading `*src` in each case instead of a `c` local and a `char *q = dst++` copy fixed the rest.
- Utf8_ToUtf16 (08106758, 14 halfwords, C in out/wip): only the surrogate arithmetic is scheduled differently (the
  original issues `t << 6` and `cp & 0x3ff` before the `(cp >> 10) & 63` part). Statement orders, `|` for `+`, types
  of `t` and all declaration orders tried.
- Utf16_ToUtf8 (08106834, 50 halfwords, C in out/wip): the original places the shared `return 4` block inside the copy
  loop (before its latch) and ORs the surrogate parts in another order. `else if`/early-return arms, incremental `|=`
  forms and `(char)src[1] >> 6` (gives the `exts.b`) tried.
- smlc_CmdAlert (080d8e74, 5 halfwords, C in out/wip): with `((src.len + 3) & ~3) + smlc_StrSize(&tgt) + 12` (a
  pointer helper) only the `&tgt.len` copy (`mov r5,r12`, ours `mov r11,r12`) and one `add #12` slot differ. Helper
  bodies and operand orders tried; the same form gives smlc_CmdMap 21 halfwords.
- smlc_BuildStatus (080c5a44, 4 instructions, C in out/wip): the original addresses `smlc+0x790` from the smlc base
  (`mov.w #0x790,r4; add r6,r4`); ours derives it from the `0x791` address in r0 (`add #-1,r0`) and is 2 bytes short.
  All 120 orders of the five stores, `volatile` and a byte-pointer form tried. The item reload after the challenge
  store needs the data field typed like the item pointer.
- sPhone_PeikerWriteThread (081335c4, 18 instructions, C in out/wip): only the registers of `p` (r10) and the
  `p+0xebc` base (r9) are swapped. The loop test needs `while ((quit ^ 1) & (err ^ 1))`. All 120 declaration orders,
  a `void *` parameter with a local `p` and a block-local copy tried.
- smlc_BuildChal (080d8b74, C in out/wip): the original spills the `code == 1225` flag (reused by the switch) to a
  frame slot and keeps `size` in r10; ours keeps both flags in registers, which shifts every register after it.
  Named flag variables and all declaration orders tried.
- smlc_ItemStatus (080d92d0, C in out/wip/pss-high11, 2 halfwords): only the `extu.w` of the locUri length for
  bt_memcpy, which the original schedules after the `uri.data` store and ours before it. `int`/`unsigned`
  length parameters, the length store before or after the copy, `it->uri.len` as the argument, a pointer local
  and an asm use of `uri.data` tried.
- sml_B64Decode (080d8738, 8 halfwords, C in out/wip): the original holds `in` in r0 before copying it to r8, and
  the final `out->len = p - out->data` has `data` in r1 and `&out->len` in r2 (ours the reverse). The quad store
  needs a `q = st->q` set inside the loop and the decode through `st->q`. Length casts, loop forms and declaration
  orders tried.
- sPhone_ReadSubscriberNumberListCallback (08126230, 4 halfwords, C in out/wip): only the order of the zeroing stores
  for `resp` (r12) and `&maxCount` (r11) in the prologue differs. `cmd.max` must be typed `void *` so that
  `p->respMgr` is loaded after it. All declaration orders of the zeroed locals tried.
- sPhone_ReadOperatorListCallback (081265c4, 34 halfwords, C in out/wip): same C shape as the subscriber list
  callback (no `max_count < 0` test, four lists, `result` in a frame slot); `err` and `msg` swap r9/r10, as in
  sRcCtrl_SysCallSwdlReqCallback. Moving any one declaration doesn't change it.
- StarRec_UTF8_strlen (08106a3c, 27 halfwords): the original copies `s` to r1 before the null test and enters the
  loop past a duplicated `mov.b @r1,r1`; ours loads `*s` from r4 directly. Declaration order, `p == 0` tests and
  for/while forms change nothing. StarRec_UTF8_strsize after it is in C on its own.
- bin2hex (081201ec, 31 halfwords) with hex2bin: the original keeps `-4`, `9` and `15` in r3/r2/r7 and branches
  `bt.s` over `add #48`/`add #55`, storing the high nibble before the low compare; ours CSEs the nibble arithmetic
  and computes both before storing. Inline helpers and unsigned char, int or char nibbles did not help. hex2bin
  (08120246, C in out/wip/pss-high4) has the CSet_UTF8hex_To_UTF8 move2add problem: each nibble's `c - 55` and
  `c - 48` arms become `add #32`/`add #7` on the `c - 87` register; `int`/`unsigned` nibble values, an `unsigned int`
  char and a nibble helper writing through a pointer don't avoid it.
- GRemoteCtrl_AbortCmd (08107394, 8 halfwords): `grc` (r9) and the `grc + 0x8ebc` base of `cmd` (r8) are swapped.
  Their `.lreg` priorities are 0.286 and 0.278 (6 refs over 42 insns, 5 over 36); declaration orders, an early
  return, a `cmd` local, a `void *` parameter and `abort = f() != 0` don't flip them.
- RcssMsgHandleResp (08107da0, C in out/wip/pss-high5, 4 halfwords): the RcssMsgReceive_Result part is an inline
  that starts with `GRemoteCtrl_SetCmd` through `g = &s->g` (that gives the r11 base). The original's SetCmd
  failure jumps straight to the exit and the end is `ok ? 3 : 0` with `mov #3` in the slot; ours shares one `ret =
  3` for both (or keeps `mov #3` on the failure path with `return ok ? 3 : 0`). SetCmd in the caller costs a copy
  of `g`; `ret`/early-return forms tried.
- RcssMsgHandleEvent (08107d0c, 5 halfwords): `s` and `msg` swap r9/r10; `void *` parameters copied into typed
  locals and declaration orders don't move them.
- RcssMsgReceive_ReadFile (081081e8): ends `tst r11; subc r0,r0; add #1` for `if (ok) return 1; return 0;`, where
  ours returns `ok` as is because combine knows it is 0 or 1; other types of `ok`, a `ret` local and a ternary give
  the same.
- RcssMsgReceive_SignalQuality (0810850c, 4 halfwords): sched2 loads `*ber` before `s->grc` where the original loads
  `s->grc` first; a `grc` local (needed: the byte stores would reload it), store order, a `ber` value local and a
  data pointer don't change it.
- RcssMsgReceive_PowerState (08108710, 2 halfwords): sched2 puts the `old` spill store and the enum-table load
  before the `mode` store, which the original does first. It needs `old` read before `mode` and `goto out` for the
  early exit. Declaration orders, operand order, casts and an unsigned `mode` don't change it.
- RcssMsgReceive_LockState (081089f0): matches except for `-fno-cse-skip-blocks`. The original recomputes `s->grc`
  after the GREMOTE_CMD_LockState error block and keeps the `s != 0` checks in the RegisterState and Network error
  paths. In ours, cse skips that block and keeps both. Already tried: `if (ok)` nesting instead of `goto out`, moving
  the body out of the else, and the error-block shapes (`!`, empty then, order of `ok = 0`, an `s` check).
- RcssMsgReceive_SmsGetStorageProp (081096bc, 2 halfwords): the original loads `*total` and the 0xa0 command after
  the `storage` store. Closest is stores in the order used, total, storage with `storage`/`mem` declared first. All
  six store orders, a pointer local, unsigned `mem`/`storage` and `x[0]` reads don't change it.
- RcssMsgReceive_SmsReadStorages (081098f8): the original reloads the GetNextFV4Name address for total_list instead
  of reusing the cse'd register, and its loop loads `usedL->next` before the stores. Closest: `if (s != 0)` checks
  in all three GetNextFV4Name error blocks and the rest after the first exit wrapped in `if (ok != 0)`, which fixes
  that exit's delay slot. Already tried: the order of the next-pointer updates, a `usedL->next` local, the lookups
  under their own `if (ok != 0)`, and `-fno-cse-*`.
- RcssMsgReceive_AbProfileGetInfo (0810cff8, C in out/wip): 146/652 off, only registers: the original gives the
  cse'd `&imeiL` frame address r11, `s` r12 and `ok` r13; ours has `s` r11, `ok` r12, `&imeiL` r13. A pointer loop
  (worse) and `ok` declared first don't change it.
- RcssMsgSend_CallBarring (08110318, C in out/wip): 73/192 off, registers only: the original has `ok` in r10 and
  `req` in r11 and copies `req` to r1 before adding 2 for the last field read; ours swaps them and adds to `req`.
  Declaration orders, a typed local for `req`, `||` vs per-append `else if`, nesting, a `cls` temp and other casts
  don't change it.
- RcssMsgSend_CallForward (08110498, C in out/wip): only the last read of `req->time` (offset 49): the original
  does `mov r9,r1; add #49,r1`, ours `add #49,r9`. In both functions the original keeps `req` live past its last
  visible use; casts and the CallBarring variants don't change it.
- AT_Process (08114d48, C in out/wip): control flow matches, 118/140 halfwords off in registers: the original has
  `at` r8, `len` r9, `line` r10 and builds `line+1` in a temporary on the `len <= 2` path, so `line` stays live; ours
  increments `line` in place. An if/else chain instead of the switch, a single return, goto vs nesting, line/len
  types, `*(line+1)`, a `line` copy and a hand-inlined helper don't change it.
- AT_strtoul (08117080, draft C in out/wip): unfinished, 180 of 222 halfwords differ; not yet worked on properly.
- Phone_Init (081206a0): not started, 2246 bytes, probably with sPhone_CheckDefValues and sPhone_RegisterCallbacks
  inlined (their log strings are in its pool).
- RcssAddrBookSend_Details (08118194, C in out/wip): the inner flag loop; the original keeps an unfolded top test
  `k >= 13` as `cmp/ge` against a register holding 13, ours folds it or uses `cmp/gt` against 12. `len` is unsigned,
  the table `d_083a0907+0xff69`. while/for/goto, const bound, inline helper, flag after the loop don't change it.
- RcCtrl_GcfMsgMgr_Ctrl_ResetCB (0811c670, C in out/wip; sRcCtrl_CtrlResetCallback.c calls it sRcCtrl_ResetEvent):
  the original copies the parameter to r2 in the prologue for the first `rc->nRcData` test in the closing==1 loop.
- RcCtrl_GcfMsgMgr_Event_ServiceConnectCB (0811c974): not started, 0x69c bytes, a 17-state jump table after the
  closing@8 check.
- sPhone_SMS_ReadStoragesCallback (08126c84, 5 halfwords) and sPhone_GetPhonebooksCallback (08133828, 6 halfwords, one
  list and a `short` command argument): the battery-charge callback template plus a paused test and three
  `GCFStruct_InitListFV` calls (the first failing one only reports; the other two set `err` in separate arms) matches
  except for the order of the entry stores: the original zeroes rd, wr, resp, respId, rx and computes `&respId` between
  resp and respId; ours (rd, wr, resp, rx, respId declared in that order) stores resp before computing `&respId`
  (GetPhonebooks: the original computes `&resp`, `&respId` and `&list` before any of the three stores). All orders of
  the five list/response locals and of err/cmd/result around them, a `void *list[3]` array and declaring the lists after
  `p` tried.
- sPhone_CloseCallback (08129280, C in out/wip): 6 halfwords after the 8-channel clear loop; the original loads the
  p+0xebc base before storing `p->notOpen = 2` (swapping the 0xebc/0xe0 pool entries). Loop forms, store order,
  temps, volatile and reading `p->diag` first don't change it.
- sPhone_SendGetRadioBandsResp (0812a470, C in out/wip): 5 halfwords in the last `bands & 4` test; the original keeps
  `bands` live (`mov r10,r0; and #4,r0`), ours does `and r1,r10`. Comparison forms, casts, copies and nesting don't
  change it.
- 081294f4 (~2680 bytes): not started.
- sPhone_SwitchOFFCallback (0813043c, C in out/wip): 8 halfwords of prologue scheduling (`mov #0,r10` before the
  handle `tst`, result store before `add #76,r5`); ~20 init-order variants don't change it.
- 0812b470 (4528 bytes), 0812c620 (~13 KB), 0812f964 (2644 bytes): not started.
- From an interrupted wave, C drafts in out/wip with no notes yet: sPhone_DummyCallback, ReadOperatorListCallback,
  ReadSubscriberNumberListCallback, SMS_ReadStoragesCallback, AbortCallback, GetPhonebooksCallback, GetWriteError,
  PeikerWriteFunc, PeikerWriteThread (19 halfwords), ReadPhonebookEntryCallback, AppendEvSignalQuality,
  CradleSelfTestCallback.
- sPhone_GcfMsgMgr_Call_DiagOpenCB (08135400, C in out/wip/pss-high14): 11 halfwords; in both GPhone_Execute paths
  the `cmd.type = 79` store lands before the `p + 0xefc` base add instead of after it. All 120 orders of the five
  stores around it leave 10 or more.
- sPhone_AppendEvSignalQuality (08137278, 24 halfwords): the original copies `ev` (r5) to r2 and adds 20 and 21 to two
  copies for the rssi and ber loads; ours reuses r5 for +21. rssi/ber locals as signed char, char or int, a `sq[2]`
  array, load order and cse/scheduling flags tried.
- sPCtrl_GetInstanceNames (0813f394, C in out/wip): far off; the original spills the two stack arguments into frame
  slots (frame 228 vs 220) and swaps err/context in r12/r10. Logic is complete.
- PhoneCtrl_Init (0813f644, ~3.1 KB): not started.
- sPhone_GetSupportedFeaturesCallback (0813bf14, C in out/wip): 6 halfwords of prologue scheduling of the zeroed
  frame slots (resp@76, respId@80, list@84; `mov.l r9,@r12` too early); init-order permutations don't change it.
- sPhone_ProcessNADPower (0813c9e4, C in out/wip, GetNADIODump and ProcessEvent inlined): EventMgr_Send argument
  scheduling in the OFF branch and r10/r11 swapped in the IODump part; FUN_0804855c named Timer_Stop is a guess.
- sPhone_ModemWriteDataCallback (0813e6e0, C in out/wip): `cmd.len = len` store lands after `add #76,r8`.
- 0813ce14 (~5.3 KB): not started.
- sPhone callbacks parked on frame-local store order or scheduling (C in out/wip): SMS_DeleteAllCallback (08139a00),
  SetRadioBandsCallback (0813b5b4) and ReadEmergencyNumbersCallback (0813b1f4) on the prologue zero-store order of
  four address-taken locals (all 120 declaration orders tried; WriteSCA matched with `result, resp, respId, number,
  numberType`); DeletePhonebookEntryCallback (0813a37c) and SetRingtoneCallback (0813afe0) on cmd stores around a
  call; SMS_WritePDUCallback (08139260) reloads `buf`/`statusVal` from the frame; EditPhonebookEntryCallback
  (0813a670) keeps `entry` in r13 and `result` on the stack where ours swaps them.
- sPCtrl_Connect (08141828, 3612 bytes): not started.
- PCtrl SysCall `*_Call` parked on scheduling (C in out/wip): SimServiceOpen_Call (081462fc, 2 halfwords; keep-alives
  for pInstData/pPhone fix allocation but block the `add #68,r14` delay-slot fill), PhoneConnected_Event (08146a58,
  `add #124,r5` in place where the original copies first).
- PCtrl_BssHfpRemoteFeaturesGet_Call (0814910c, C in out/wip): the original copies the 5th (stack) argument into a
  frame slot at entry (frame 56 vs 52), as sPCtrl_GetInstanceNames does; local copies, volatile and `+r` asm don't
  reproduce it.
- sNetAccess_GetStatCallback (0814e734, C in out/wip): the original has an 8-entry byte jump table and three separate
  NADStatusToString call blocks; ours has no table or merges the blocks. Case labels, distinct bodies, inline helper
  tried.
- sNetAccess_SendVersionResponse (0814ec28, C in out/wip): register allocation only (`err` r12 vs r9, function
  addresses shifted); pinning `err` to r9 breaks the shared zero.
- 0814c194 (1668 bytes): not started.
- AT parser (C in out/wip): AT_ArgsAppend (08158244, 11 halfwords) with `a == 0`/`a->buf == 0` as separate else-if
  arms and the `pos + 16 > size` failure first: `more` and `len` swap r11/r12; declaration orders, `more` types and a
  `len` copy don't move them. AT_ParamString (08158330) copies its stack argument `outlen` into a frame slot. AT_Parse (08157908) has a `negc id; cmp/eq #1` loop test. AT_ParseParam (08157a40) is a
  first draft (frame 16 vs 12); 08157e34 is its near-duplicate, not started. 08156f60 (2084 bytes) not started.
- sNetAccess_RecvSermuxPorts (08151234, C in out/wip): 3 instructions of scheduling in the descriptor fill (`q`
  reload early and `x->link.prev` before `x->port`; one or the other, not both).
- sNetAccess_WriteCallback (08150bb0, 1248 bytes, C in out/wip): partial; frame-init zeros and `ret = 1` tails split
  between r0 and r1 where the original uses r0 throughout, which also stops its crossjumping.
- Not started: 0814f688 (4956 bytes), sNetAccess_ProcessThread (08151344, 1768 bytes), 08151cb4 (~10 KB).
- GPhoneSrv_SyncLines (0815bbd8, ~1512 bytes): not started.
- MsgQ_Peek (08159640, C in out/wip): 11 halfwords of register numbering in `(head + idx) % count` (original r3 divide
  address, r7 sum, r2 count).
- SmsPdu_EncodeDeliver (08159848) and SmsPdu_InitString (08159bcc, first draft), C in out/wip: the original keeps
  copies of the PDU index (`mov r3,r2`) before storing `idx[4]`/`addrIdx` and adds `(len + 1) >> 1` to the saved
  index; GCC folds ours into constant offsets on one pseudo.
- SmsPdu_DecodeAddress (0815a568, C in out/wip): the BCD digit loop; the original keeps the nibbles in frame slots
  (16-byte frame), stores the low one only after the loop and reloads the converter address each iteration.
- SmsPdu_Pack7bit (0815a908, C in out/wip): acc/bits and src/-1 register swaps plus an `extu.b` before the store.
- TTYdev_Start (0815f874, C in out/wip): 15 halfwords of callee-saved register choice (original ret r11, strcpy
  r12, strlen r13; ours strcpy r11, strlen r12, ret r13); declaration orders and pins don't change it.
- SIMClient_callback (0815ebe8, C in out/wip): event/client swapped between r9/r8; local copies, comma form, flag
  and wrapper shapes don't change it.
- Sermux_Receive (0815cf18, 612 bytes, C in out/wip): the GSM 07.10 frame state machine; the original spills both
  `len` and `step` to frame slots (frame 200), ours keeps `step` in r13 (frame 196). Buffer sizes, volatile and
  address-taken `step` don't reproduce it.
- MuxChan_BuildUIHFrame (0815d3cc, C in out/wip, ring names swapped vs muxchan.h): frame length in r6 instead of r3,
  which moves the `extu.b` delay-slot fill and drops the original's `mov r3,r6` before MuxRing_Read.
- Sermux_HandleCtrl, Sermux_HandleResponse,
  Sermux_SetLinkState: drafts in out/wip from an interrupted agent, no notes.
- GPhoneLoader_Poll (08162d2c, 1148 bytes, C in out/wip): first drafts; the original frame (0x128) holds two
  128-byte trace buffers and address-taken `line`/`code` from an inlined ReadLine. Flat C gives 0x118, static inline
  helpers 0x144 with extra spills.
- GPhoneSrv_LookupOperName (0816233c, C in out/wip): one delay slot; ours fills the `bf.s` after the fread test with
  `mov r14,r1`, the original uses plain `bf`.
- GPhoneLoader_Start (0816265c, C in out/wip): partial; the `started` bitfield test (`and #1; tst` vs `cmp/eq #1`)
  and a `clrt; movt` zero.
- 08161f20 (AT+CGDCONT? parser, ~890 bytes): not started.
- GPhoneTask_Process (0816364c, C in out/wip): 2 halfwords; `state3 = 0` before the third loop is stored from i's
  fresh zero register (r10) in the original, from ret's (r11) or after the `*out` load in ours.
- GPhoneParse_QuotedText (08163c4c, C in out/wip): n/sep swapped and `quoted`/`ret` not spilled; backtrack loop test
  order and the `**p != '"'` fail path still open.
- ATResp_CPBRSet (08119b28, C in out/wip): 8 halfwords in the loop tail: the original stores the spilled `i` to its
  slot before reloading the limit (`e+40`), leaves the `bt` slot empty and zeroes `buf[0]` through r0; ours loads the
  limit first and puts the store in a `bt.s` slot. Declaration orders, loop forms, volatile and type variants don't
  change it.
- callA2dpAcceptCb (`fail` needs to outrank `ret` in global allocation; an empty asm use of `fail`, `ret`, `self`,
  `req` or `s` at any statement and dropping `ret = 0` don't),
  sap_getGcfParamCodec (081d2554) on the entry-block zero for `codec = 0` landing in r1 instead of r0 (7 halfwords),
  SAP_callback (081d3740, 159 halfwords) on its inlined sap_handle* helpers: the original keeps `inst` and
  sap_prepareStoreData's `fail` in stack slots (36-byte frame, ours 32), SAP_abortReadCb (081d3be0, 35 halfwords) on
  `ret` getting r8 ahead of `req` and `m`, AudioPP_callSetParamCb (081d4554) and AudioPP_callGetParamCb (081d46a4) on
  the `pending[] = 0` stores: only the `id > 8` one reuses the zero in `ret`'s register, ours share one tail. With
  `switch (r)` and an inverted `if (!busy)` (out/wip/*-switch.c) SetParam is one store off: case 3's `pending[1] = 0`
  takes `ret`'s r10 where the original has `mov #0,r1`; GetParam is 22 instructions off on the same zero (r10/r11 swap
  for `ret`/`m`). Case orders, fall-through, cse path lengths 2-10, `-fno-cse-skip-blocks` and opaque or pinned zeros
  don't move it.
- audiopp_cvc_callback (081d4d58, 153 halfwords) on its byte-accumulate loop: the original strength-reduces the shift
  to a register stepping by -8 after a `bytes != 0` guard and counts with `dt`; no source form tried reproduces both.
- AUDIOPP_Init (081d3e24, 216 halfwords, first draft): the original spills the free-instance `id` (16-byte frame, ours
  12).
- btlink_hciEvent (081d5074): all cases line up except case 1, where the original rematerialises the zero for the switch
  default (`mov #0,r1`) and ours keeps one zero register, a 2-byte shift that runs through the rest. A `status` local,
  `msg.type = 0` in the then-arm, the reason switch as if/else or `?:`, and an empty asm in the default don't change it.
- btlink_init (081d53c8) clears two table slots with a zero made by `clrt; movt` and stores through `add #60` / `add
  #16` pointer steps; no plain C store tried gives either.
- btlink_devctl (081d5550, 232 halfwords, first draft): frame matches with four function-scope message structs
  (block-scope ones share a slot), `ret` lands in r11 not r9.
- btlink_infoOpen (081d5a80, 20 halfwords): registers match with the listener fill in an inline taking `cb`; only the
  order of the close and fill arms after the search differs. Inverted `l != 0` tests in the caller, the fill moved into
  the caller, and `if (i == 2) return 0`-style exits in the inline are further off.
- bt_genPin (081d5fdc, 55 halfwords): the PIN loop sets `i = 0` in the prologue and its entry test compares a fresh
  constant 0 with `len`; ours tests `i`.
- hsp_init (081ddb80): the final `hsp_active = 1` loads a fresh `mov #1` where ours reuses the loop's hoisted constant
  register; the same source with one connection is opp_init, which matches.
- hsp_deinit (081ddc24), bths_deinit (081dd1b4) and sppcrd_deinit (081dff38, drafts in out/wip/h3c): the first
  loop's `ret = 5; break;` block sits inline before the increment in the original; ours moves it after the loop
  whatever the loop form (`for`/`do`, `continue`, `&& ret == 0`, an inline search helper). Nesting the body under
  `if (active != 0)` gets the entry right.
- irmc_open (081de30c, 13 halfwords): `h`/`cfg` swap r9/r10; statement and declaration orders and a `void *` parameter
  copy don't move it (the same shape matched for fbus_open, where `cfg` has fewer uses).
- sdap_uuidCmp (081df090): the memcmp result is turned into 0/1 with `subc; not; and #1` in the original; ours keeps
  the `-1` from the null checks in a callee-saved register across the call and uses `negc`.
- history_add_entry (081e1010, 11 halfwords): the search loop's counter and 50-byte offset swap r9/r10; the same loop
  in history_remove_entry matches. Loop spellings don't move it.
- db_threadMain (081e2398): ours spills `done` to the frame (0x404 instead of 0x400) because `path` doesn't share r8
  with the cse'd `&db_mutex`; all 720 declaration orders give the same.
- hci_monitorCmd (081e256c): ours spills the same locals but the switch/loop code differs; 360 orders tried.
- oppserver_reject (081e2c70): an inlined send helper; the original keeps the helper's `address` in the caller's
  register and its `ok` in r10, ours copies `address` into r4 and reuses r8. The parse call returns a 6-byte struct in
  memory (result pointer in r2) that is never used.
- obex_serverStart (081e4bf0, 15 halfwords): the two byte stores take a fresh zero register in the original where
  ours reuses the known-zero `ret`. Writing all four stores as literal 0 fixes that; left: the original loads the
  loop's store zero (r3) before the stores, puts the 0x1fc base in r1 and the byte zero in r2, ours r2/r3 with the loop
  zero after `i = 0`. Shapes with `ret` in the stores (an empty `if`/else, `i = 0` at the declaration or before the
  stores, `f22c = f242 = 0`, `(unsigned char)ret`, `i` as the byte value, a `r` copy of the setup result), a `do` loop
  and storing `ret` in the loop are further off.
- obex_serverTick (081e5008): the original decrements the 0x240 counter through an address register (`add r8,r2; mov.b
  @r2`), ours through `@(r0,r8)`; pointer variables don't reproduce it.
- obex_serverFill (081e5130): each `min(len, max)` keeps the raw value, compares its `extu.w` and widens again into
  the count (`extu.w r2,r1; cmp/hi; mov r9,r2; extu.w r2,r9`); u16/u32 temporaries, casts, an inline min and a u8 copy
  all fold the extensions. Also `o`/`dst`/`max` take r11/r10/r9.
- obex_connected/obex_disconnected (081e61b4/081e6208): the original loads the callback through a copy of `o` made
  early (`mov r4,r2` / `mov r4,r5`); inline event helpers reproduce the copy in obex_connected (left: the `f17 = 1`
  store is scheduled before the flags load), not in obex_disconnected.
- obex_clientRegister (081e6400): the original keeps the callback address in r10 from before the memset and bases the
  0xc0/0xe0 stores on `c + 0xbc`; ours bases them differently with or without a sink pointer.
- obex_linkEvent (081e7144): an if/else chain on the event (the original compares 5, 6, 8, 7, 4 in that order; a
  switch becomes a jump table); left: the flag update goes through r0 with `or #1`/`and #254` in the original, and
  both skip tests share one `next = l->next` block.
- obex_linkInit (081e7a44): sched2 puts the `f4`/`f0` zero stores before the callback store in the original; all 24
  orders of the first four stores and a shared zero variable give ours.
- obex_linkConnect (081e7e04): the `(f & 1) == 0` test of a char flags copy becomes `xor #1; and #1` in ours, and the
  `f & 1` form puts the `ret = 0` block first; the original tests `and #1; bf` with `ret = 0` last.
- sppch_sdpParse (081e88c8): the 0x111e/0x111f retry reproduces the stack copy of the first result, but the original
  keeps `ret = 1` live in r13 and loads the stack copy into r2, so both paths cross-jump at the length compare; ours
  loads it into r0 and merges only after the first store.
- sppch_open (081e9144): code and stack frame match; only the callee-saved registers are permuted (original r9
  `&ch[0].f1a8`, r10 `sppch`, r11 ret, r12 the 0x288 stride; ours r11, r9, r12, r10). Empty asm uses of `ret`, `idx`,
  `dev` or `param` at any statement don't fix the permutation.
- bt_connAdd (081eb924): with `g = &bt_glob` for the `cfgB` path and `nconn` as a `bt_glob` field the shape matches,
  but the loop invariants land in other registers and the `flags = 9` store does not reuse the loop bound register.
- bt_connRemove (081eba18): matches except that the `i * 28` product lives in r3 instead of r2, so the post-loop `base
  + product` lands in a fresh register. The original ties the post-loop sum to the product (`mov.l =bt_glob,r1; add
  r1,r2`), which frees r3 for the zero in the `bf.s` slot; ours ties it to the base. `(bt_glob.conn + i)->`,
  `(i + bt_glob.conn)->`, a `c = &bt_glob.conn[i]` pointer and `c = bt_glob.conn; c[i]` for the final stores are
  further off (54). `for (;;)` with a `break`, `while ((q = ...)->next != q)` and `q != q->next` don't move the
  product either.
- bt_timerHwInit (081ebb14): six list heads at `d_083d6d6c` are initialised with `prev` stored through a per-list
  pointer and `next` through the base (`@(8k,r2)`); direct `q[k]` stores use the base for both.
- bt_hciReqFind (081ec3c4): the inlined request compare keeps its result in r0 and loads both type bytes before
  extending them; ours keeps the result in r2, if-converts `a->f28 == b->f28` to `movt` and orders the cases
  differently.
- bt_hciInitSeq (081ed110): the original zeroes two frame words at entry from two separate `mov #0` registers and
  saves r10 for case 8; ours shares one zero and reuses it for later byte stores. Cases 2-4 share one `mov #0,r5`
  tail, and case 8's `cur` base differs. A separate initialised local and `a = b = 0` did not help.
- bt_lnkAlloc (081ee054): the original keeps the loop index twice (r3 for the `lnk[i]` multiply, r10 for the increment
  and the `lnkTbl[i]` multiply, `mov r3,r10; add #1,r10; ...; mov r10,r3`) and schedules the `dl.next = dl.prev = 0`
  stores after the `lnkTbl` multiply; ours has one index register and hoists the stores. Index types, an inline helper
  for the table pointer and do/while/continue loop forms do not change it.
- bt_lnkConnect (081f0514): two spots; the original stores `psm` from a fresh `mov #0` (ours reuses the zero `page`
  register, as both do for `clkoff`) and loads `&bt_glob.hq[1]` as its own literal (ours adds 8 to the bt_glob base
  still live from the `f2018[0]++`). Needs `f74`/`f75` in bt_lnk.
- bt_hciCmdSubmit (081f10d8): with a single `ret` exit the original keeps `&hq[1]` in one register and adds 16/24 in
  each call's delay slot, then reloads the literal after `bt_hciReqConn`; ours CSEs `&hq[3]`/`&hq[4]` into
  callee-saved registers. It also compares `hciState` (with `extu.b`) against the `ret` register holding 1.
- bt_scoLnkDown (081f2254): two spots. The original reloads `s->handle` for the flush call after the event stores
  (ours reuses the earlier load: `&bt_glob.sco1` against `bt_glob.scoF44` is disambiguated by offset), and the final
  `l->reg = 0` is `clrt; movt` (a comparison folded after reload), not `mov #0`.
- bt_scoConnect (081f2428): control flow matches (the counting loop over `bt_scos[1]` must be an `int j` loop so
  loop.c peels it, `same = 1`, `other == 1 && same`); allocation does not: ours puts `s` in r0 and the return value in
  r1, `i`/`same`/`other` one register off.
- bt_scoAdd (081f2568): same counting shape as bt_scoConnect (`s = &bt_scos[j]` in the peeled loop, `l == s->lnk`);
  global alloc ranks `pktType` first (ours r8, original r13), and the original reads `scoVoice` as `bt_glob` + `r0 =
  0x1c0` where ours loads a `bt_glob+0x1c0` literal.
- bt_secModeSet (081f3744): registers match with `op->busy` stored before `op->arg` (as in its twin bt_secOpQueue5),
  but sched2 puts `op->arg` after the `cmp/eq #4` and loads the `bt_glob` base for `f20d8` after the branch instead of
  before it. 480 orders of the four stores and the mode select, `g->` vs `bt_glob.`, did not change it.
  A ternary, stores in both arms, `v = 3; if (mode == 4) v = 1;` and the inverted test are 10-47 off.
- bt_chSendMsc (081f45f8): the original keeps the frame length (1, or 8 with a parameter block) in r11, set in the
  `dl_pop` and `le16_put` delay slots, and only afterwards takes r11 for `&c->f51`; ours folds the length into
  constants and holds `&c->f51` in r11 from the start. The length as char/short/unsigned, set before or after the pop,
  initialised at declaration, and early-return vs nested vs `goto` for the empty-queue test did not change it.
- bt_chConnectReq (081f3ca8): one spot; the `mtu <= 22` failure returns 18 through its own `add #4,r14; bra` into the
  epilogue after the `bt_chConnect` tail call, where ours shares the other `return 18` exit. Folding the two MTU
  tests, nesting the rest under `mtu > 22`, a `goto` to a trailing `return 18`, and a `ret` variable did not change
  it. Draft (header-adjusted) in out/wip/pss-park2.
- bt_chSendRls (081f4768): same pattern as bt_chSendMsc: the original reads `c->f51` for the empty-queue test through
  a scratch register and recomputes `&c->f51` and `0x760` after `dl_pop`, as if the test sat in its own extended basic
  block; ours CSEs both across the whole function and needs r13. A `volatile` read, a local copy, an inline
  `&mux[c->f51].txFree` helper and nested/`goto`/`do while` forms did not change it; an inline getter returning NULL
  when empty fixes the head but adds a `tst` on the popped pointer.
- bt_dlcSendFrame (081f5ea0): the bt_chSendRls pattern again: the original recomputes `m * 0x760` after the optional
  `dlc[m][j].ch->f53` load, ours keeps it from the empty-queue test in r11 and needs r12. if/else and ternary forms of
  the DLCI and the NULL-returning inline getter did not change it.
- bt_dlcAlloc (081f729c): the original keeps the `ret = 5` exit of the slot search out of line and computes the DLC
  list head late, just before the sorted insert, whose loop tests `q->next != h` before the priority compare. if/else
  orders, a `goto`, three loop shapes and an `h` variable versus direct `&mux[m - 1].lnk` left 43 lines.
- bt_muxFree (081f7cc4): only register choice differs; the original gives `&bt_glob + m * 0x760` r9 and the flags
  pointer r10, then reuses r9 for a copy of `m` in the DLC close loop, while ours swaps r9/r10. Loop index types, an
  explicit `m` copy, a block scope and `!= 0` nesting kept 30 lines.
- bt_muxTxNext (081f76a4): round-robin over the mux DLC list. A `while (!ready(m))` loop with a static inline
  readiness test (nested `?:`, `if (x) return 1; return 0;` for the credit check) gets the loop layout, but `m` lands
  in r11 instead of r10 and the original places the `txCnt--` block after the send-failure path; `!= 2` first was
  worse. 90 lines left.
- bt_chCreditSend (081f74bc): over 200 lines. The original zeroes r10 in the prologue and keeps it for the frame's
  `credits = 0` store far below, holds `&c->f51`/`&c->f52` in r11/r12 and indexes the DLC flags as `@(r0 = 0xf0b8,
  &bt_glob + (m * 118 + j) * 16)`; a zero-initialised local and a single flags load did not reproduce that plan.
- sdp_deCheck (081fa3d0): 48 lines. The nil/bool, UUID and text/URL cases share one `bf.s; mov #0,r0; bra; mov #1,r0`
  tail, the UUID test is a `movt`/`negc`/`and` flag, `p` sits in r9 and `len` in r8. Direct returns, `?:` returns, a
  `ret` variable with if/else and `!`/`<=` forms each fixed some cases but broke others.
- sdp_reqValid (081fa680): first draft at 212 lines. `p`/`len` sit in r10/r11 (ours swaps them), the failure exits
  share one `bra; mov #0,r0` block, and the original stores the attribute byte count into the same stack slot as the
  data-element header length.
- The enum lookup copy at 08102a88/08102ae8 (wrappers in GcfEnum.c): enumtab_fromStr/toStr (081fb798/081fb7f8)
  matched with nested `if (s != 0) { if (out != 0) { if (t != 0) {` checks around the indexed `while (t[i].name != 0 &&
  ret == 1)` loop and `v == t[i].val`; the copy is the same code.
- MediaCtrl_RegisterCallbacks (081fba90): 12 lines. The original reloads `cb->msg` from the table for the
  `CDispatcher_AddCallMsgListener` argument after the stack-argument stores; ours reuses the register loaded for the
  `while (cb->msg != 0 && !fail)` test. Index access, a const table, other field types, `for`, loop test orders and an
  explicit break did not force the reload.
- RcCtrl_RegisterCallbacks (08102cac, C in out/wip) is the same loop with the same miss.
- bt_muxSend (081f6a28): header written backwards with `((u8 *)f)[57 - n--]`, the original keeps `m` in r11, `dlci` in
  r9 and the frame in r10 where ours swaps them (r10/r11/r9), and its block layout differs after the length bytes.
  Declaration orders, `n` as ternary or `(len > 127) + 3`, and a `void *` frame parameter did not change it.
- bt_scanSet (081f00d4, twin 081f0264 for the next slot): size and layout match with
  `d_083d8d96`/`d_083d8d98`/`d_083d8d85` as separate externs; global alloc swaps `ret` and `mode` (original r8/r9,
  ours r10/r8), and `ret` pinned to r8 still leaves the busy branch addressing `bt_glob` from a fresh base.
  Declaration order, a widened `mode`, an initialised `ret` and an inverted filter did not change it.
- bt_lnkRelease (081f0674, needs `f74`/`f75`/`f94` in bt_lnk): all but the last test match; the original computes
  `(l->f94 == 0) | disc` with `movt`/`or` and one `tst`, ours branches on each operand. `force > 0` reproduces its
  `cmp/pl`. `f94` is `nch` and `f75` is `pad75` in btstack.h; with those the draft is 25 of 132 off, and a local for
  the count or its zero test is further off.
- bt_secModeSet (081f0ca0): the two calls (FUN_081f37c8, FUN_081f3744) stay apart in the original, ours cross-jumps
  them into one `jsr`.
- bt_secModeClear (081f0cfc): with a `g` base the 0x20d8 block is addressed right but `ret` lands in r3 instead of r0;
  early returns sibcall, and a sub-struct pointer changes the addressing.
- bt_ldevAdd (081ef818): the original places the three free-list pops (`dl_removeHead(&bt_ldevFree)`) side by side
  after the first one, each branching back to its pass; ours keeps them inside the two reclaim loops. Also has the
  bt_ldevRemove event-store order difference.
- bt_lnkReqDrop (081eed44): 38-case switch. The original saves r9 but never uses it and shares one `return 0` block;
  compare cases return through `bt.s`/`bra` pairs. An `int ret = 1` returned everywhere saves r9 but keeps it live;
  plain `return 1` drops the r9 save; a `ret` set per case uses it.
- obex_chLimit (081e4ba4): the original reloads the flags byte for each test.
- btmgr_disconnect (082024e8): the original uses five call-saved registers, `reason` r8 and `lnk` r9; ours puts `lnk`
  into r8 once `reason` is dead after the switch (four registers). One `reg` variable for both the release argument and
  the drop gives five registers but turns the argument into `movt`/`neg`/`and` and swaps `lnk`/`reg`. Empty asm uses of
  `reason` or `lnk` at any statement don't give the fifth register.
- btmgr_devList (08202afc): the original keeps the collected count in r6, copies it to the return register and to a
  `dt` counter and steps `out` itself; ours keeps count and index in call-saved registers and compares upward. A
  separate `ret`, an inlined collect helper, a `while (n--)` walk and `out++` did not give the reversal.
- btl2p_create (0820d1c4): the free-slot search as a static helper gives the right blocks, but the return code lands
  in r2 instead of r1 and the stores through the reloaded `*pp` schedule after the event pointer's load.
- btpc_listen (0820d8c4): same shape as btser_listen without the security registration; only the SDP channel byte's
  temporary gets r2 where the original has r3, for every order of the record stores.
- btio_open (0820dfdc): the original copies `cb` into a second register for the late `s->cb`/`s->ctx` loads and reuses
  the first for the slot; it also places the `s->used = 1` block after the `h_free` exit. Ours keeps one `cb`
  register, and the slot loop as a static helper is further off.
- simap_create (08211334): the one-slot allocator picks the slot with `(i - 1) & p` (if-converted store-flag mask);
  unsigned/signed counters, pointer walks, `i == 1`/`i < 1` and a `full` flag all keep a branch, likely because the
  inline's `return 0` is threaded into the caller's null check.
- bt_utf8ToUtf16 (0821281c): the original masks `cp & 0x3ff` before loading the 0xd800 constant and places the shared
  `return 4` after the loop's back edge; ours schedules the mask after the high-surrogate sum and puts the exit first.
  The high surrogate needs signed `int` arithmetic and `* 64` to get the original's `shld`. `lo` computed before `hi`
  and `goto err` to a `return 4` after the loop are 70-80 off.
- bt_bufPeek (08212b58, with bt_bufSkip in one object): the original evaluates the nested minimum twice (compare
  against `(unsigned short)(end - rd)`, store the unextended difference) and stores `*p` after loading `end`; every
  `MIN` macro form folds to one MIN_EXPR. bt_bufSkip only schedules the `end` load early.
- btvnd_cmdDone (08212c00): after `ev == 1` the original rematerialises the constant 1 for the state store and the
  callback's first argument; ours keeps `ev` in r9 across the calls whichever of the constant, `ev`, a switch or other
  state types is written.
- obapp_unregister/obapp_respond/obapp_setTarget (0822346c, 08223570, 08223610): the original keeps testing the handle
  register after `e->h[idx] == h` where ours substitutes the loaded table entry, and orders the `active` test the
  other way; out/wip/obapp_srv.c.
- obapp_cliSend (082239f0): 8 halfwords off; the original gives the return value r9 and the arguments r10/r11, ours
  the other way round; moving the `ret = 0` and declaration order don't change the priority.
- obapp_append (08223fa0): 12 halfwords off; the original loads `*pos` into r1 and the clamped length into r2 and adds
  the buffer offset in the branch delay slot, ours swaps those registers and adds after the call.
- obapp_lsnEvent (0822417c): the original keeps `&conn` (0x083d662c) in r11 and derives the peer pointer at 0x083d6624
  from the separately loaded 0x083d6636 (-74, then @(56)); every global layout tried derives one from the other the
  opposite way (needs `f64` in obsrv, kept in out/wip/obapp_lsnEvent.obsrv.h).
- obex_srvPut (08224c74): 10 halfwords off in the last call's `(nx.n != 0) | (nx.more != 0)` argument: the original
  loads `nx.more` into r0 before the call address and uses r1 for -1, ours the other way round.
- GRemoteCtrl_Process (081079b4, C and gremotectrl.h diff in out/wip/pss-high10): 6 halfwords off around the
  GRemoteCtrl_RxLine call: the original builds the `rx` argument (`add r0,r5`) before the terminating store and
  loads the call address into r0; ours keeps 0x8ee8 in r0 through the store, loads the address into r1 and puts
  the add in the delay slot. A `line` or `n` local, an inline wrapper and argument casts don't change it. The
  retry timer's `dt` needs `t = f28; if (t > 0 && (f28 = t - 1) == 0)` with `cfg.f24 = t`.
- btio_devWrite (08226c54, C in out/wip/pss-high10 with its btio.h diff): 9/230. Needs both branches as inline
  helpers (the server one's parameter copy is the original's r12), the attr search in a nested inline with an `a =
  rec->attrs` local, and `if (r == 2) return 0; return 1;` for the `subc` tail. Left is the flags test: with
  `d->flags & 1` cse knows the and result is 0 in the client branch and stores it for `sdp.f2e = 0`, which keeps it
  across a call (r8, `mov #1; and`); the original has `and #1,r0; tst` and a fresh `mov #0`. `(d->flags & 1) > 0`
  gives everything but a `cmp/pl`; `== 1`, casts, a `fl` local and a signed-char load don't.
- btio_sdpEvent (08226a9c, C and btio.h diff in out/wip/pss-high10): 5/128, only `ok` is in r2 where the original
  has r0. The `subc` form comes from an inline `if (bt_chAccept(...) == 2) return 0; return 1;` assigned to `ok`,
  `if (ok != 0) break; return;` gives the branch order and `link` read before `ch` gives their registers. `ok` as
  `int`/`char`/`short`, set before the link store, `r` reused, a ternary and the excl test inside the helper don't
  move it to r0.
- btio_rxCredit (082270c0): the original keeps `c > 0xff` on the sign-extended quotient byte (`exts.b`, `cmp/gt`
  against 0xff) and reloads lock/unlock from the pool each call; ours folds the test away (int or signed char `c`,
  macro or if forms) and CSEs the call addresses. Header copy in out/wip.
- btio_linkUp (0822744c): 5 halfwords off, `ret` and `addr` swap r10/r11. The goto shape that lets the stop and drop
  paths share one `jsr @r0` matches; declaration order, an extra `ret = 1` and the type of `ret` don't move the
  registers. Empty asm uses of `ret`, `addr`, `l`, `info` or `d` at any statement don't move them either.
- bt_poolFree (0822788c): the original keeps two copies of `b` (r8/r9) and a separate code path for the `& 2` pool
  with the list/element registers swapped, so the paths don't merge; ours merges them whatever the shape (decompiled
  pointer-preset form, nested else, separate `& 2` block).
- bt_l2pktGet (08229894): 20 halfwords. Using one variable for the free-list walk and the `dl_removeHead` result puts
  it in r0 like the original, and a separate `ret` set at each exit gives the final `mov r2,r0` shape. Still
  different: `q`/`ret` take r2/r1 instead of r1/r2, and ours chains the `len`/`hlen` addresses (`add #12` twice) where
  the original forms `p + 12` and `p + 24` separately and derives `&flags` from `&extra` (`add #-17`). Declaration
  order, a chained `len = hlen = 0`, a direct `&bt_glob.sigq` and all orders of the len/hlen/flags stores after
  `extra` don't fix it.
- rf_fcsCheck (08229cd0): 8 halfwords. The original keeps `fcs` in r6 and computes `f ^ fcs` into r0 (where the loop
  left `f`); ours copies `fcs` to r2 and xors into it, or (with `f ^ fcs`) keeps `f` in r2 for the whole loop. Operand
  order, `f ^= fcs`, a result variable, `int f`, `? 1 : 0` and an inlined static loop helper don't fix it. rf_fcsCalc
  next to it matches; there `f = ~f; return f;` is needed for the `not r0,r1` copy.
- sModem_Start_SysCallCB (08165154, C in out/wip): the original keeps `call` in r5 until GCFStruct_CreateRespHeader;
  ours moves it to r4 in the prologue. A `p = m` copy, `void *call`, declaration permutations, `char open`, a nested
  `if` and a static IsOpen helper don't fix it.
- sModem_OpenDC_SysCallCB (08165fb8, C in out/wip): matches up to the dial-script tail, where the original keeps `fmt`
  and `number` in r13/r12, spills `dial`, `mode` and `fail` to 32/36/40 and builds `line != 0` as `subc/not/and #1`;
  ours spills `fmt` and uses `negc`. A `num` copy, reusing `ret`, five `line != 0` spellings and dropping `fmt` don't.
- The SAP driver event state machine (08164984, 615 insns, 180-byte frame, jump table) and sChat_Run (0816584c, 517
  insns) are not started.
- sModem_Common_RespCB (0816635c, C in out/wip): ~80 diff lines of register allocation. The original keeps the spilled
  `ret` in r7 for the data/len zero stores and decode's 5th argument, and its `m == 0` path branches into the shared
  `ret = 1` tail. `SendError; ret = 1` order helps; declaration orders and the decode/calloc chain shapes don't.
- send_driver_rx_request (08166c34) and put_data (08166fe8), C in out/wip: the original reloads the
  GCFStruct_AppendIntFV address into r0 for each of its two calls; ours keeps it in a callee-saved register. put_data
  also loads `c->rxBuf`/`c->rxLen` in the other order.
- SapDrv_Response (081643bc, C in out/wip): 184/358 off and 6 bytes short; control flow, switch and strstr chains
  match. The two number-parse loops differ: the original keeps an extra copy of the found pointer, loads s[7] before
  s[8] and adds a redundant `exts.b`; its sap_role block does `mov r0,r2; add #9,r2`. A static inline parse helper
  (`SapDrv_Response_inline.c.txt`) gets the load order but swaps `str` and the strstr pointer (r8/r9).
- AC75_GetParam (0816813c, C in out/wip): 4 halfwords off with `-fno-optimize-sibling-calls` and strcpy declared
  `char *`; case 4 loads the strcpy address first into r3 (`jsr @r3`), ours late into r0 with `add #4,r4` / `mov
  r10,r5` swapped. Void/int/varargs/unprototyped callees, wide return types and a function pointer don't fix it.
- AC75_HangupDone (0816892c, C in out/wip): one delay slot; the original fills the `bf.s` after the
  `FUN_081673e0(d->hupAt) == 0` test with `mov #19,r5` from the target, ours with `mov r8,r0` from the fallthrough.
  Swapped if/else, `!f()`, a `void *` return, early return and switch/goto shapes for `status == 1` don't fix it.
- AC75_Poll (08168d8c, C in out/wip): 78-86/268 off, structure right (local frame struct, goto layout, dead `x = k`
  stores to keep the jump table). `n` and `held` swap r13/r12, `mov #-1,r1` is scheduled first in the original, and
  ours crossjumps the `timeout = 100` store with the 1000 one. Declaration and init orders don't fix it.
- AC75_ClearLastDialled (08169128, C in out/wip): 33 diff lines; the original saves r10 without using it, keeps the
  `recLen` pointer in r11 and shares less of the two FUN_081672e4 call tails (ours also merges the stack-argument
  stores). Locals for req/len/n/cmd/at, one call with a callback variable, early returns and declaration orders don't.
- AC75_AbortReq (081695ac, C in out/wip): 128 diff lines. The original zeroes r10 in the prologue and passes it as
  callback and argument on the code != 10 and req2 paths, copies `d` into r10 on the busy path, and keeps the req3
  tail (GetState in r10, zeros from r0) separate where ours merges req2/req3. Probably an inlined helper.
- AC75_GetImei (0816a834, C in out/wip): right block order and registers, but ours shares one epilogue (`bra`) between
  the Complete and SimCmd tail-call blocks where the original keeps one each, so `mov r11,r5` / `mov r12,r5` don't
  move into the `bf.s`/`bt.s` slots. ~14 control-flow shapes tried; early returns swap req/q (r11/r12). GetImsi
  (0816a908) and GetScid (0816aa1c) are the same template and not started.
- AC75_SetAudioParam (0816ac18, C in out/wip): 6 halfwords, the `d+0xfc` pointer setup against the argument loads
  before `jsr GPhoneJob_GetState`. ~16 declaration orders tried; the 2-argument sibling ResetAudioParam matches.
- AC75_Dial (0816a03c, C in out/wip): 258/1020 off, structure decoded (0x2e4-byte frame buffer, dial-code switch,
  inlined debug helper at case 28, final status switch). The original keeps a zero variable in frame slot 0x2f0 and
  reloads it for several stores (ours folds it), branches separately on `d == 0 || code == 0`, and builds
  `t->f8 != 0` with `negc`.
- AC75_CallForward (0816af44, C in out/wip): 44/190 off; the original loads a zero into r12 at entry for `a->time =
  0`, ours reuses r0 from the GetState `tst` and shifts r11/r12/r13. Zero locals, GetState return types and `else if`
  nesting don't fix it; `register int z asm("r12")` gets 16 off with req/sprintf and the cmd base still swapped.
- AC75_CallWaiting (0816b0c0, C in out/wip): 10/110 off, `d` and `cmd` (d+0x6ac) swap r8/r9. A `cmd` local in several
  positions, a cast parameter, `a->` vs `req->a.` and field types don't fix it; pinning `d` is worse.
- AC75_UrcCMSError (0816cf54, C in out/wip): 6/48 off, `d` and `status` swap r9/r8. Ternary, if/else temp, `c = 0;
  if (...) c = v;` (closest), declaration orders, an alias for `d`, casts and an explicit return don't fix it.
- AC75_UrcSCFG (0816d488, C in out/wip): 2/250 off, the `*10` product lands in r2 instead of r1 (`sts macl,r1`).
  `*=`, `10*x`, `* 10u`, a temp, statement orders, int/unsigned and an `unsigned char` array don't fix it.
- Hfp_IndCallSetup (0816f4b4, C in out/wip): 2/198 off, sched2 order of the `SetLine(srv, 1, "?", 0, "")` arguments
  (original r6, r5, then r4 = srv). Extern array types, a temp, prototype variants, an inline wrapper and declaration
  permutations don't fix it.
- AC75_HandleLine (0816e034, C in out/wip): structure right; a `static __inline__` response helper taking `ctx = {&p,
  &status}` by value gives the original frame (p@0x368 ... ctx@0x37c, `d` spilled) but registers and the else block
  order are off. `req->code` must be unsigned.
- GsmSia_Create (0817fca4, C in out/wip): keeps the constant 12 in r12. The other drivers' Create matched once the
  `this` parameter was copied into a local (`struct X *h = d;`); here that alone isn't enough.
- Hfp_Dial (0816fec4, 170/760), Hfp10_Dial (08172b4c, 90/806), N3230_Dial (0817491c, 254/470), GsmSia_Dial (0817e0ec, 3 halfwords with `register int st asm("r13")`:
  the memset size/`number` load order and an `extu.b` from `(st & 0xff) == 3`), Mds_Dial (0817bc08: the original keeps a separate zero
  in r10 for the `h->f588`/`dbg.a` stores, ours reloads `st`'s 0 from its slot) and N6310_Dial (08176e58, 682/770: `d` r9 vs r10,
  `st` spilled where the original keeps it in r13 and spills `req`), C in out/wip: structure decoded (0x2e4 debug frame,
  `*#06*` codes, AT+BLDN/ATD), `number + 5` written inline per strcmp. `d` sits in r9 where the original has r10, the
  param words are copied 8 before 4 (dbg2 before dbg), and a status-4 argument uses `movt r7`. Declaration orders, a
  `d` copy and pinning don't fix it.
- Hfp10_IndCallSetup (0817165c, C in out/wip): 3 halfwords, same SetLine argument order as Hfp_IndCallSetup.
- Hfp10_Poll (08171cc4, C in out/wip): 17/398, two delay slots filled differently (`bt.s end; mov #4,r0` in the
  profile 15 branch, `mov r3,r0` in the profile != 16 `bf.s`). Nested if/else instead of `?:` for the type > 5 test
  brought it from 275; inverted conditions, `goto`, store orders and bitwise forms don't.
- Hfp10_UrcClip (08172740, C in out/wip): the original loads separate `mov #0` for `clip = 0` and the `0, 0` call
  arguments; ours shares one zero in r8 and shifts registers (the same shape matches in Hfp10_UrcCcwa).
- Hfp10_UrcCscs (08173198, C in out/wip): the original keeps a zero in r9 from entry for the QuotedString separator
  and `h->charset = 0`; ours reuses r0 from GPhoneParse_Char. Zero locals and branch inversions don't fix it.
- Mds_CallForward (08179f48, C in out/wip): same zero problem as AC75_CallForward (original `mov #0,r11` at entry
  for `a->time = 0`, ours reuses r0 from the GetState `tst`). Pinned `register int zero asm("r11")` gets 4 halfwords,
  with the tail `d->cmd` in r11 instead of r9.
- Mds_PbDecodeUcs2Ext (081794c8) and Mds_PbDecodeUcs2 (08179590), C in out/wip: control flow right, registers off.
  The Ext decoder keeps the byte in a QI register (`exts.b` for `< 0`/`== 27`, separate `extu.b` before `& 0x7f`);
  ours folds the extu (4 bytes short). The UCS2 decoder uses three inline helpers for the parameter copies, but
  in/out/len/max sit in other registers and the "80" null check is laid out inverted.
- GsmSia_UrcCscs (0817f51c, C in out/wip): 25/118, the original loads a fresh `mov #0,r1` for the QuotedString
  separator in the `bt.s` slot; ours reuses r0 (same as Hfp10_UrcCscs).
- Psc_ReadParam (08180ad0, C in out/wip): 4 halfwords, only the case-4 strcpy address register/scheduling (as
  AC75_GetParam).
- Psc_IndChanged (08180c34, C in out/wip): case 5 (`Psc_SendParam(d, 21)`) is merged into the shared tail call where
  the original keeps its own epilogue. Case-group orders, callee int/void and explicit returns don't fix it.
- Psc_CpbsPollDone (08181178) and Psc_PbRead (081829fc), C in out/wip: register choice only (`d`/`&d->seq` swap
  r2/r3; req/d/`&req->pb`/`&d->seq` in r8-r11 in another order). Declaration permutations don't fix them.
- SieHfp_UrcCpin (08189f54, C in out/wip): the `add #-8,r15` of the SMS-type-1 call sits at the branch site in the
  original (`bf L; add #-8,r15; bra X`), ours schedules it into the call block. `==`/`!=` swaps, a goto to a shared
  call and a `cmds` variable don't move it.
- SieHfp_UrcSdbr (08189d14, C in out/wip): `default: e.type = 0` reuses the known-zero result of
  `GPhoneParse_Char(p, status, '(')` (one more spill slot, two delay slots change); the original loads a fresh
  `mov #0,r1`. Return types, casts, `> 0`, a saved result and an early `e.type = 0` don't fix it.
- Psc_UrcCscs (081854ac, C in out/wip): 2 halfwords, the else branch's `GPhoneParse_QuotedString(..., 0)` reuses r0
  (known 0 after `tst r0,r0`) where the original loads `mov #0,r1`. Same family as GsmSia_UrcCscs and SieHfp_UrcSdbr;
  callee return types, casts, `!!`, loop forms don't fix it. Rewritten in out/wip/pss-park2 (the old draft was gone):
  the 5th argument as a local `char sep = 0` behind `__asm__ ("" : "+r" (sep))` gets the load into r1 but as `mov
  r0,r1`, and the `mov.l r1,@r15` comes after `mov r10,r5` (3 halfwords). An `int` sep, `"=r" : "0" (0)`, a hidden
  call result, an empty asm in the else arm and an `== 0` first arm are further off.
- Psc_UrcPpbl (081855d4, C in out/wip): 16 halfwords, prologue order only: the original loads the memset address into
  r9 before computing and spilling `slot = d+0x94`. Pointer temps for the buffer inits got it from 213 to 16.
- Psc_FrameReset (08185c48, C in out/wip): scheduling only; the original computes the memset pointer `d+0x7c8` before
  the six long stores and loads 0x7c8 ahead of 0xffc. `d->pending = d->sync = 0` fixed the zero register; statement
  permutations, a frame-pointer local and a sub-struct don't fix the rest.
- Psc_FrameRead (08185da0, C in out/wip): 8 halfwords, the original loads `d->len` (0x1028) twice (range test and
  `len - 2`), ours CSEs it.
- Psc_FrameSend (08186868, C in out/wip): 6 halfwords, the original loads `f[1]` into r2 then `extu.b r2,r6`, ours
  loads straight into r6.
- Psc_SendMsg (08186a24, C in out/wip): register allocation only (d/f/len/send/type in r13..r9 in the original, one
  off in ours). `ret`/`p` as plain spilled locals and a separate `send = 1; break;` per case got the structure.
- Psc frame dispatcher 08185ec8 (2.2 KB), 08186c68, 08186d7c, 08186f6c, 081874d8 (Psc create): not attempted.
- SieHfp_Dial (08188d78, C in out/wip): register allocation only, like the other drivers' Dial: the original keeps
  `st` in r13, `d` in r10 and spills `req` to r14+0x324; ours spills `st` and keeps `req` in r13. Psc_Dial's shape
  (which matched) is the template; declaration permutations not finished.
- SieHfp_InitSeqDone (081883c8, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_UrcCpin. Needed so far: `while (cmds[i] && strncmp(cmds[i], s_cnmi, 7) != 0) i++;`, an int-declared
  GPhoneInd_QueryCIND and an unsigned `type`.
- SieHfp_AbortReq (08188bac, C in out/wip): same unsolved zero-register pattern as AC75_AbortReq.
- Hfp15_InitSeqDone (0818b5c4, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_InitSeqDone and SieHfp_UrcCpin.
- Hfp15_Dial (0818be24, C in out/wip): 92/744 halfwords, the Dial family's register allocation; `register int st
  asm ("r13") = 0`, inline param sending, int-returning memset and the second param word copied first got it there.
- MotV3Hfp_Process (08190394, C in out/wip): the Process family's leftovers: the `GPhoneJob_Start` zero (original
  `mov #0,r12` in GetCurrent's delay slot, ours reuses r0), `&status` as `mov #20,r6; add r14,r6`, one unfilled
  `bt.s`. The req.code 9/10 order is solved (`if (code != 9) {if (code == 10 && lineId == 0) ...} else ...`).
- MotV3Hfp_StartReq (0818eb78, C in out/wip): the Dial family: the original keeps `ret` in r13 and spills `req` to
  r14+0x324 (frame 0x328); ours spills `ret` (frame 0x324). Per-branch `ret = 3` is closest; all 24 orders of four
  declarations, a local copy of `h` and inline `cmd + 5` don't fix it.
- Mot_Poll (08190c10, C in out/wip): 1 halfword: the first loop's `i` is loaded from flag's frame slot
  (`mov.l @(12,r14),r8`), ours `mov #0,r8`. Declaration order is from a 720-way permutation; `for (i = flag`, `flag = 0`
  placements and the parameter copy don't fix it.
- Mot_Dial (08191118, C in out/wip): the Dial family (d in r10, st in r13, req spilled to 0x324).
- Mot_Process (08192be0, C in out/wip): `&status` as `mov #20,r6; add r14,r6` is fixed by moving the
  job-state/switch/FUN_081a5e30 part of the line handler into a `static __inline__` helper taking `char **line, int
  *status` (should carry over to the other `*_Process` drafts). Left: the `GPhoneJob_Start` zero (`mov #0,r12` in
  GetCurrent's delay slot, ours reuses r0) and one `bt` vs `bt.s`.
- MotHfp15_UrcCscs (081952e4, C in out/wip): zero register only: the original sets `mov #0,r9` in the prologue for
  the `sep` stack argument and `charset = 0`, ours reuses r0 (GPhoneParse_Char's zero). Same as Psc/GsmSia_UrcCscs.
- MotHfp15_UrcClcc (081949c8, C in out/wip): 10 halfwords, r8/r9 swapped for `&type`/`&id` from +0x2ae. A pointer
  for the second buffer and `if ((pnumber == 0) <= 0)` fixed the rest; 720 declaration orders don't fix the swap.
- MotHfp15_Dial (08193e60) and Hfp10Clcc_Dial (081973d8), C in out/wip: the Dial family, `d`/`number` swapped
  between r9 and r10. Pinning `number` to r9 halves the diff but moves `st`/`req`.
- MotHfp15_Poll (08193400, 1.5 KB): not attempted.
- Hfp10Clcc_Poll (08196ac0, C in out/wip): 8 halfwords: the `ret`/`flag` frame stores (and `mov #100`) come after the
  `h->pollCpas = 1` store in the original, before it in ours, in three branches. Statement orders, flag types,
  volatile and the parameter copy don't fix it; `unsigned active`, `(state != 0) & !busy` and statement-form
  `calls = 0; lines = 0;` got the rest.
- Hfp10Clcc_UrcCscs (08198640) and Iphone_UrcCscs (0819b2b8), C in out/wip/pss-high10: the UrcCscs zero-register
  family (as MotHfp15_UrcCscs). An `int sep = 0` also stored as `charset = sep` is folded away by cse; `sep = ','`
  in the loop and `register int sep asm("r9")` are worse.
- Iphone_IndCallSetup (08199860, C in out/wip): 2 halfwords: in the B SetLine block the original loads `"?"` into r6
  before `h->srv` into r4, ours after. A `g = h` copy and separate string symbols don't move it; the triple else-if
  busy form is needed to get this close. The `"?"` pointer behind a `"+r"` asm, an asm use of `h` after the call and a
  `srv` local tried.
- Iphone_IndLineId (08199bd8, C in out/wip): 2 halfwords, prologue order of `mov r7,r0` and `mov r4,r8`. Switch,
  if/else forms, passing `v` through and two separate ifs don't move it.
- Iphone_UrcClip (0819afd8, C in out/wip): the original stores `clip = 0` from its own `mov #0,r1` before the charset
  load; ours shares one zero (r2) with the call arguments, like Hfp10_UrcClip. Switch and a `g = h` copy don't fix it.
- MD5Transform (08231760, C in out/wip): Colin Plumb's MD5 (byteReverse/Init/Update/Final match), same size and
  instructions but other registers and spill slots; the original keeps `-21` in r7 from the top and c/d in r11/r12.
  `register` or not, declaration order, MD5STEP operand order and an RFC-style ROTATE_LEFT don't move it.
  `-Os`/`-O2`/`-O1` with and without `-fno-gcse`, scheduling, regmove, rename-registers and the 3.3.5 and QNX 3.3
  compilers stay at 950 or more of 1044 halfwords; ours rematerializes `mov #-21` at each `<< 11` step.
- RcssSwDl_Read (08100530, C in out/wip): 2 halfwords longer, only the `process` callback's arguments differ. The
  original loads `rxLen` as `mov r8,r0; mov.l @(r0,r1),r6` with 0x92ec in r1 (constant kept in a pseudo); ours folds
  it to `@(r0,r8)`. A local function pointer, a `struct RcssSwDl *` local, casts and a nested rx struct don't move it.
  A `&rc->rxLen` pointer, the 0x92ec offset or the swdl pointer behind a `"+r"` asm, an asm-used `len` local and a
  hidden function pointer tried (12 halfwords at best).
- RemoteCtrl_EvntTestServiceReq (080ffe40, C in out/wip): 47/200 off, only registers: the original has `c` in r8,
  `msg` in r9, `failed` in r10 and the GCFStruct_GetString address/`gcf` in r11; ours swaps both pairs. All 720
  declaration orders and the cse path-following flags leave it.
- sRemoteCtrl_CallClose (080fe078, C in out/wip): 2/344 off, one store pair after GRemote_Close: the original stores
  `readCallName` (+0x2c) before `pos` (+0x5a4); ours swaps them. All 24 orders of the four stores, int, pointer and
  nested-struct types for both fields don't move it (the second pair, `cur`/`m`, needed different types).
- sRcCtrl_SysCallSwdlReqCallback (08102f80, C in out/wip): 24/210 off. The original has `failed` in r10 and `msg` in
  r11 (ours swaps them) and zeroes the four stack locals in the order resp, remote, instance, mode. All 720
  declaration orders and explicit init statements leave it; its sibling at 08102e7c matched first try. Its twin
  sRcCtrl_SysCallSwitchAudioCallback matched with the same C (resp field typed apart from msgMgr, `remote` declared
  second); here those fix the scheduling but not the swap.
- sppch_init (081e81ac, C in out/wip/pss-high10 with its sppch.h diff): 166/266, structure right (`ret = 11; goto
  out`, a shared `fail: ret = 1`, `dl_init` inline, an `rf` pointer for the two zeroed words). Left is the channel
  loop's allocation: ours keeps `&sppch` in a callee-saved register that cse shares with the code after the loop,
  so the rfEvent address is rematerialised; the original loads `&sppch` into the base register (`add r4,r8`), keeps
  rfEvent in r12 and reloads `&sppch` after the loop. A `c` pointer, `break` with a test after the loop, an inline
  loop helper, a function-pointer local and do/while don't fix it.
- btser_listen (0820c1ec): the original reads the server channel byte through the first `&btser_flag` register before
  loading the registration's address and reloads the address for the SDP channel byte; ours keeps `&btser_flag` in r10
  across the calls. All 24 orders of the registration stores leave it there.
- btport_create (0820b774): the original stores 0x18/0x1c right after 0x10/0x14 (all through r0) before loading 0xe4;
  every order of the field stores (720 tried, writes through `*pp`) puts them elsewhere.
- cvc_parseHex (08200e38, 3 instructions): `for (;;) { if (!isHex(*s)) break; v = (v << 4) + hexValue(*s); s++; }`
  with an inlined digit search gets the registers (`s` r8, `v` r9) but increments after the search; `*s++` in the
  argument gives the original's `mov.b @r8+` and swaps the two registers.
- io_nextComponent (081d7fe4): the loop's entry test (`tst r1; bra L`) jumps onto the bottom test's branch (`L: bf
  loop`) and tests a different register than the bottom test (`tst r0`), so the entry check is on a different
  expression than the loop condition and cross-jumping merged the two `bf`. Not yet reproduced. The `*buf = 0` and
  `ret = path` exit blocks sit between the entry `bra` and the loop body (loop.c moves exit blocks to a barrier
  outside the loop), the loop's `c` shares r0 with the return value, and the entry tests a separately loaded `*path`
  in r1. `if (*path) do { ... return path; ... } while (c); return 0;` gets the registers (18 of 26) but keeps the
  exit blocks inline; `while (c)` and `while (*path)` forms with returns or `ret`/`break` are 20 to 22 off.
- sPB_PhoneGetSimStateV2_respDataDecompFunc (08059458, no draft kept: sDD_DAClose_respDataDecompFunc.c's shape with a
  second pair) and its shape siblings 0808490c, 08084ac4, 08095ea0, 08096054 (two identifier-enum pairs, second under
  `result == 1`): register allocation only (pResp r8, ret r9, gcf r10 in the original; ours gives gcf r8, pResp r9,
  ret r10). Declaration order, typed or void* params and the busy-register pair have no effect.
- OPPCLIENT_callConnectCb (081c7194): ours spills `ret` (frame 72, not 68); the original keeps `ret` in r13 and
  spills `value` and `sent` at 60/64. Separate `else if`s and an `||` condition don't change it.
- callOppCloseCb (081c5840): ours cross-jumps the append-failure SendError tail into the `inst == 0` reset-failed
  block, which the original keeps separate.
- opp_handlePullstartEvent (081c59e0): `inst` and `pull` swap r9/r10. A `void *` parameter copy, a nested `if`,
  statement order and an inline free helper don't change it.
- callFbusReadAbortCb (081c9c38): CSE keeps the checkGcfHeaderContent zero in r13, and the `value`/`ret` register
  roles differ. Dropping the fail-path `value` assignment makes it worse.
- DA_vcExport_Encode_strcat (080be534, C in out/wip): the original spills `ret` and `max` to frame slots and saves
  r12/r13 without using them. `volatile` ret/max gives the frame but not the r12/r13 saves, and swaps dst/src.
- AppleIphone 0819c6cc (GetJobDelay/Poll shape, 600 bytes) and AppleIphone_UrcClcc (0819d840, 924 bytes) are far
  from the sibling drivers' C; 0819e004 is the UrcCscs zero-register family and 0819cd3c the Dial family above.
- Ecall_Create (081a0d58, 5 halfwords, C in out/wip): only the `*cmds` argument of the first GPhoneJob_Start; the
  original loads the init-command table into r1 and Ecall_InitStep into r2, ours the reverse. `*h->cmds`,
  `Ecall_InitCmds[0]`, an assignment inside the argument, an inline start helper and other pointer types give the
  same. Ecall's Dial (0819fabc) and UrcClcc (081a05b4) are the parked families above, not started.
- GPhoneCall_Hangup (081a225c, 15 halfwords, C in out/wip): register rotation only (the original has the base
  `c + 64` in r10, `cmd` in r11 and `status` in r12; ours r11, r12, r10). Gotos into the switch, a `default`
  that jumps to the shared fail call and a `cmd = 0` inside the outer `if` don't change it.
- GPhoneCpin_Start (081a30a0, C in out/wip) and GPhoneDtmf_Send (081a56c0, C in out/wip): the original keeps the
  zero stored to `c->cmd[0]` / `d->idx` in a callee-saved register loaded in the prologue; ours reuses r0, known
  to be zero after the GPhoneJob_GetState test. A zero-initialised local (char or int, reassigned or not), a
  `cmd` pointer and an `if` around the whole body don't reproduce it. In GPhoneCpin_Start the extra pseudo also
  spills `delay` to the frame.
- GPhoneCpin_Parse (081a31b0, 15 halfwords, C in out/wip): `status` and the `c + 64` base / Parse_Literal pointer
  swap r10/r11. Status and the function pointer tie on priority (5 refs over 52 insns) and the lower pseudo
  number wins; a `feat` local fixes the registers but caches `c->feat`. Condition forms, a switch, statement
  order and a typed function-pointer local don't help.
- GPhoneDtmf_Step (081a5774, 6 halfwords, C in out/wip): only the GPhoneJob_Start argument order; the original
  loads `d->job` and `d->delay` before the stack-argument stores, ours after. Local copies don't change it.
- GPhoneLock_Set (081a62c4, 25 halfwords, C in out/wip): `req` and the strcat pointer swap r12/r13, and the
  epilogue orders `add #60,r14` and `mov r9,r0` the other way.
- GPhoneCbc_Parse (081a698c, 1 halfword, C in out/wip): the `level` default of 0 is loaded from `ret`'s frame slot
  in the original; ours loads `info->valid`, which is the only form that also gets the registers right
  (`line`/`info` r11/r10). `ret`, a literal 0, a ternary and an `info->level = 0` prefix all swap the registers.
  `level` has to be `unsigned long` for the store to sink below the `*status` load.
- GPhoneSms_Init (081a6a84, 3 halfwords, C in out/wip): the original loads `#64,r0` for the `mode` stack argument
  before `r2 = s + 64`; ours after. Store order, a `memcpy` for the task list and a task-list pointer don't move it.
- GPhoneSms_SetCenter (081a6c08, C in out/wip): the original keeps the zero for `s->err` in r10 from the prologue
  and loads `req->buf.buf` before the `num` initialiser; ours reuses the GPhoneJob_GetState result. Its `num[81]
  = ""` initialiser is the unit's `.rodata` at 0835ab94 (81 bytes).
- GPhoneSms_ParseList (081a6e04, C in out/wip): CSE reuses the folded `code != 57 && code != 55` value (known
  zero) for `e->alpha[0] = 0`, keeping it in r11 and shifting `line`/`s` to r12/r13; the original stores a fresh
  0 and tests with `tst r1,r2`. The `idx * 128` stride is `mulu.w`, which needs an `unsigned short` size local.
- GPhoneSms_ParseRead (081a6f0c, C in out/wip): the original adds the `length` offset 124 from a `mov.w`
  constant (also in GPhoneSms_ParseList); ours uses `add #124`, and everything after it shifts. An `unsigned short`
  offset local is folded back to the immediate. With a `struct GPhoneBuf *b = &r->buf` base the code before it matches.
- GPhoneSms_DeleteStep (081a75a8, C in out/wip): the original keeps a zero in r11 from the prologue for `s->f2b4 = 0`
  and spills `status` to the frame; ours merges the zero into `status` (known zero there) and keeps it in r11. The
  same class as GPhoneCpin_Start; a zero local doesn't help.
- GPhoneSms_Delete (081a7910, 19 halfwords, C in out/wip): the prologue zero in r9 that the original stores to
  `err`/`f18`/`f08`/`unexpected` only survives CSE in ours when `s->f14 = zero` uses it too; then `zero` and `req`
  swap r9/r10 and `f14` takes the zero instead of the known-zero `f08`. All 96 combinations of `zero`/0 at the
  store sites, `f14 = s->f08` and the declaration order were tried. The other GPhoneSms request handlers
  (081a7a18-081a8690) start with the same prologue zero.
- BssGap_CallLinkPolicySetCB (081acb20, 12 halfwords, C in out/wip/BssGap_LinkPolicySet.c): only the schedule
  around the inlined ExecLinkPolicySet. The original stores `f20` before loading the register-passed `inHold` and
  `inSniff` copies and loads `inMss` ahead of the `msg` zeroing; ours loads them first. `f20` set in the caller or in
  Exec before or after the zeroing, and `bssgap.` instead of `g->` don't change it.
- BSS_timerCb (081a90cc, 15 halfwords, C in out/wip): only the schedule. The original fills the `bt.s` slot with
  `mov r15,r14` and copies `t` to r8 after the GPhoneJob address load; ours puts `mov r5,r8` in the slot. Store
  order, a `struct BssMsg *` local, an inverted test and the operand order of `||` don't change it.
- BssHfp_WT_CB_ConnectSCO (081b6e1c, 2 halfwords; also DisconnectSCO 081b6eb0, BssSppcrd 081c2f88/081c301c, BssBths
  081c40e0/081c4174, C generator in out/wip/h2b-wtsco.py): only the first two insns after the null test. The original
  loads the `0x118` slot stride before `inst->id`; ours loads `id` first (sched2 tie, `id` has the lower LUID). All
  orders of the self/id/type/slots/io statements, both aliasing modes, five index spellings, `unsigned` and `long` ids
  and inline slot helpers tried. BssHfp_WT_CB_Connect/Disconnect (081b6cc4/081b6d70) have the same problem with the
  `mov r2,r9` copy of `inst` (2 halfwords). Rewritten from the BssBths_WT_CB_ChangeMode shape in out/wip/pss-park2:
  the sched2 ready list ranks the `id` load above the 0x118 pool load. `"+r"` asms on `id`, `slots` or a `&inst->id`
  pointer reorder more.
- fbus_handleBtRx (081c9814): the original tests `type == 0` and `type == 1` separately where ours folds them into
  one unsigned `<= 1`; `||`, a two-case `switch` and duplicated if/else-if bodies (not cross-jumped) don't keep
  both. `more` is `1 - (count + 2 >= max)` (subc) in the original and `movt` of `<` in ours; `!`, a ternary and
  `1 -` forms don't change it. inst is r11 there and r10 here.
- BssBths__WT_CB_ChangeMode (081c4574, 6 halfwords): the `io` load sits in the `_io_write` delay slot in the
  original and ahead of the `msg.a` store in ours; reading `id` first and ordering `msg.b`, the `io`/slot lookup
  and `msg.a` other ways don't move it.
- BssBths__WT_CB_SetSniffModeParams (081c44ac): the original reaches every field through the `inst + 0xbc` base
  (r9) and lets `inst` die in r2; ours keeps `inst` in r11 and addresses `sniffResp` at 240 via `@(r0,r11)` after
  the branches. A single call with a `?:` value and dropping `-fno-gcse` don't fix it.
- callOppOpenCb (081c5160, C in out/wip/h3b, 4 halfwords): the original copies the free instance's address to r8
  before the `config.ctx` store and stores `inst->id` before `config.callback`; ours stores ctx and callback first
  and copies later. All orders of the ctx/id/callback/inst statements, indexing the array instead of `inst` and a
  cast callback don't change it.
- Unidb_GetTable (080b4738, C in out/wip/pssl3/Unidb_GetTable.c, 4 halfwords): the original fills the last
  `bf.s` with the `sql` argument move; ours puts `add #-8,r15` first and leaves the slot empty. Parameter types, an
  `rc` temporary and cast arguments don't change it.
- DCtrl_GcfMsgMgr_Event_ServiceConnectCB (080b589c, C in out/wip/pssl3, 81 halfwords): crossjumping keeps the
  `hasHandle` error call as the shared one and merges the `notFound` info call with the final error; the original
  keeps the last check's error (`alreadyOpen`) and a separate tail for the final error. Its ServiceDisconnectCB
  sibling with the same shape but no info call in the chain matches. Nesting the last two checks either way doesn't
  fix it.
- DCtrl_SendData_Call (080b5c9c, C in out/wip/pssl3, 3 halfwords): sched2 stores `resp` after loading the router
  and compose-function pointers for SysCallMgr_InitSysCallRespData where the original stores it first. All 24
  declaration orders, `resp = 0`/`resp = ret`, the store order with `req` and where the `d` use goes don't move it.
- sDA_BssOppWrite_callDataComposeFunc (080bbde8, C in out/wip/pssl3, 57 halfwords): register allocation only; the
  `ret`, first-list and second-list locals rotate through r9/r10/r11 against the original.
- sDA_Expand_PDIProperty_ParamList (080bc568, C in out/wip/pssl3): the `@(12,r5)` null check loads into r0 and
  the error branch gets the `-1` constant early; the original loads into r1 and sets `ret = 1` in the slot.
- RingBuf_Write (08051bb8, 456 bytes): not started; the original keeps `ret`, the read offset and both parameters
  in frame slots.
- fbus_handleAppTx (081c95bc, C in out/wip/h3b, 3 halfwords): the original loads the codec name into r5 and copies
  it to r8 for the second encode; ours loads it straight into r8. An inline name helper (unsigned or int index), a
  `?:`, the assignment inside the first call, other declaration orders and block scope don't change it.
- OPPCLIENT_callback (081c7498, C in out/wip/h3b with its `oppclient_event` struct, 2 halfwords): the original
  sets the return `1` in r0 before copying `inst` to r8 in the prologue; ours copies first. Needs the case-3 body
  in an inline helper and the cases in 1, 2, 3, 9, 10, 4, 5 order. A `ret` variable, `||` or two `if`s, a
  `void *ctx` parameter and other helper signatures don't move it.
- obex_connect (081e62d8, C in out/wip/h3c): the original keeps `cfg->mode` twice (the raw `mov.b` in r9, its `extu.b`
  in r8, six callee-saved registers) and ands the raw byte with `obex_defaultMode()`; return and mode types and
  nested forms keep one register.
- obex_linkInit (081e7a44, 7 halfwords, C in out/wip/h3c): the original stores f4, f0 = 0 before f8 = obex_l2Event and
  f18 = 0 ahead of the bt_regAdd call; every statement order, a shared zero, chained assignment and an inline init
  helper schedule f8/f18 first.
- bt_regAuthOn/bt_regAuthOff (081f0ca0, 081f0cfc, C in out/wip/h3c): the original addresses bt_glob.f20d8/f20dc as
  base literal + mov.w 0x20d8 add then @r2 and @(4,r2), and keeps ret in r0 with no tail call; direct fields, a g
  pointer, a cast sub-struct pointer and an inline helper give a sym+K literal or @(r0,rn) indexing.
- tti_canon (082395a0, C in out/wip/h3c): the tail is `nbytes = cbp->cnt > nbytes ? nbytes : cbp->cnt; return
  nbytes;` (the original's `mov r9,r1; mov r1,r9; mov r9,r0`). Left: the original keeps the two `*done = 1; goto
  out` blocks (cbuf non-empty, tti_edit non-zero) separate where jump2 cross-jumps them, and a register permutation
  (original dev r10, nbytes r9, cbp r12, lock address r13; ours r9, r12, r13, r10). else/goto/return forms tried.
  jump.c only treats labels as different when a real insn sits between them (USE/CLOBBER and notes are skipped in
  cross-jump mode), and the two blocks are the same two insns before the same jump.
- io_write (082321a0, C in out/wip/h3c): blocks, frame slots and callee-saved registers match (dev r13, pmd r9, n
  r12, ctp/msg/ocb spilled). The copy loop needs `ctp->iov[i].iov_base`/`.iov_len` (GETIOV macros keep ctp in a
  register) and the tail needs a second copy of n (`len = n`) for head/wait_add while `cnt += n` keeps n. Left: 161 of
  688 halfwords, all reload register choices (the original loads dev via `@r6` straight from the incoming ocb and
  picks r0/r6 for spilled-pseudo reloads where ours picks r1/r3/r7); declaration order, an `off` local and inline
  offsets do not move them.
- tti_edit (0823a300, C in out/wip/h3c): logic is right (prefix keys, VERASE falls into the VDEL code by `goto`), 752 of
  992 halfwords. As in tti_canon, the original keeps every `kick(dev); return 0` tail separate where ours cross-jumps
  them into one; per-branch `return 0`, -fexceptions and the usual -f flags do not stop it. Before jump2 ours has
  all 9 kick calls like the original, jump2 leaves 5; `-gcc=nto2.95` and -fno-function-cse merge them too, and the
  insns compared (`mov r10,r4`, the address load, the call) are the same in every tail, so a different argument
  expression would show in the output.
- bt_bufPeek (08212b58, C in out/wip/h3c): `*n = MIN(*n, MIN((unsigned short)(end - rd), b->n))` is the logic, but the
  original evaluates the inner MIN twice (the compare uses the raw `end - rd`, the else arm reloads every field) and
  is 37 halfwords against our 24; cast, macro, inline and volatile forms tried
- btio_devCtl (0820e578, C in out/wip/h3c): a switch on r->op with n address-taken for btio_devPut gets the unsigned
  `cmp/hs` case tree but stores n and loads the -1 later; the original preloads -1 into r2 and r0 before the saves and
  shares the `mov.l @r14` tail. If chains are further off (74 of 90)
- obsrv_getResp (0820fde8, C in out/wip/h3c): the `(len != 0) & (buf == 0)` test and block layout match with a ret
  variable and `goto out`, but ret lands in r3 with a `mov r3,r0` at the exit where the original loads every status
  straight into r0 in the delay slots; early returns move the 3 path out of line
- obsrv_putStart (0820fd38, C in out/wip/h3c): the original clamps len with a branch on a copy in r7 and clears get.f4
  through `mov.w #0x240` + `mov.l r1,@(r0,r8)`; ours turns the clamp into `neg`/`and`, reuses the get base and
  allocates an extra callee-saved register
- crdser_listen (082121f8, C in out/wip/h3c): logic and block order match; the original keeps &crdser_flag and then
  &crdser_secReg in r8 with ret in r11, ours gives the flag address its own register (r11, ret in r12, one more save)
- obapp_srvRemove (08223900, C in out/wip/h3c): with ret = 0 before the init test and `ret = 11`/`ret = 0` ahead of
  the f24 and used tests, all that differs is the delay slot after the `e->h[i] != p` compare: ours fills it with `add
  #100,r1` on the loaded slot value, the original leaves the branch unfilled and reads f24 through p (r8)
- btser_event (0820c3c8, C in out/wip/h3c; crdser_event 082123b4 is the same code): the case dispatch matches with
  separate case 51/52 bodies, `ev->link` re-read per access and the shared `uev.code = 3` failure blocks, but in case 7
  the original loads s->dev through an `s + 124` base in r8 that the failure join reuses, and in case 50 it reloads
  ev->link after every store to the SDP record; ours keeps the link pointer and loads dev through a temporary (129 of
  180 halfwords differ)
- pstore_save_state (08239a80, io-char, C in out/wip/h3c): 24 of 160 halfwords, a register permutation only (the
  original has dev r10, the `dev + 0x1fc` base r9, n r8; ours dev r9, base r8, n r10). Getting there took nested
  `if ((ps = ...) != NULL && ...) { ... }` tests (an `||` early return puts a label in the way, so CSE cannot share
  the base and the first load goes through `@(r0,rN)`), a block-local `pd` for psdev, `goto out` with `return 0`
  last, and the incoming r4 passed to pstore_get as `dev`. Declaration order, `register`, unsigned/size_t n and an
  extra dev copy do not change the permutation.
- btpc_portEvent (0820dc7c, C in out/wip/h3c; btser_portEvent 0820c600 and crdser_portEvent 0821264c are the same code
  with sniff setup): control flow and case layout match; the original holds ev/s/dev/info in r11/r12/r9/r10, ours
  s/dev/info in r10/r12/r9, and all declaration orders and block-scoped locals give the same 74 of 184 halfwords
- obsrv_pullVcard (0820fbb4, C in out/wip/h3c): only the 8-byte reversed copy loop differs; original recomputes info - i
  + 16 each pass, ours strength-reduces the source to a decrementing pointer; tried pointer, cast, int-index and
  do-while forms
- obex_srvClose (08223c38, C in out/wip/h3c; returns int, obsrv.h declares char for obsrv_close): 8 halfwords; the
  original fills the n>1 branch's delay slot with the disconnect call's mov r9,r4, ours schedules that after the pool
  load and leaves bf without slot
- obex_srvAddHeader (08223d24, C in out/wip/h3c, needs out/wip/h3c/obapp_hdr.diff): best 66 of 114 with ret=0 init, goto
  fail and the || chain; the original re-sets ret=0 in the (len&1) and room-check delay slots and puts the store block
  ahead of the slot loop
- obex_serverRegister (081e651c, C in out/wip/h3c): stores, calls and the container pointer match; the original returns
  every result in r0 directly (mov #1,r0 in the delay slot), ours routes the sink-register result through a copy (mov
  r0,r3); early returns, nested ifs and goto-out shapes tried
- obex_srvSendDone (081e35d4, C in out/wip/h3c): the 2/3 test needs goto form (|| and switch fold to a range check); the
  original re-reads o->f2ad from memory after the f2a0/f124 stores, ours forwards the stored f2a4 value
  (reading f124 through a pointer brings the reload back but changes the register allocation)
- obex_srvSend (081e33e4, 6 halfwords): with `kind` passed as `int` the stores of f2a0, f2a2, f2ac, f298, f2a4, f2ad
  and f2b0 match in content, but sched2 interleaves the shared `#2` and the `f298` store differently; all 5040 store
  orders tried (with an `unsigned char kind`, 7 halfwords at best).
- irmc_ctl (081de450, C in out/wip/h3c): 12 halfwords, scheduling only; the original copies r to r2 in the switch
  range-check delay slot (ours in the prologue) and stores the stacked 0 argument of case 4 after the r6/r7 loads
- sPB_PhoneReadPbProperty_callDataComposeFunc (08058a10, C in out/wip/pssl5): the original keeps two copies of pData
  (r8 for the early owner loads, r11 for the last error arm) and fills the first `bf.s` slot with `ret = 2`; its DD
  sibling (one copy, unused r11 save) matches with the busy pair. A cast of pData in the last arm and an asm-made copy
  don't separate them.
- sDD_DAFlowControl_CallDataComposeFunc (08089388) and sVCardDyn_DAFlowControl_CallDataComposeFunc (0809fe90), C in
  out/wip/pssl5, 9 halfwords: `ret` and the GCF pointer swap r9/r10 (the original gives `ret` r9). The
  BssFbusOpen/ReadPbProperty compose shape with the busy pair; declaration orders, a typed parameter, a `gcf` local,
  `!= 0` and a pinned `ret` tried.
- sdps_rxPdu (081f9d80, C in out/wip/h3d; len is unsigned short): all matches except that the original loads `mov
  #20,r12` early and builds `conn + 20 + 33` with `add r8,r12; add #33`, where ours folds it to +53; header-variable
  forms tried.
- obsrv_pullPhonebook (0820f934, C in out/wip/h3d): the same unreduced `info[16 - i]` copy loop as obsrv_pullVcard; a
  goto loop gives the unreduced shape but leaves the `#7` constant unhoisted.
- obex_schedule (081e6074, C in out/wip/h3d): 39 halfwords; the round-robin over the client/server lists matches in
  logic, but next lands in r6 where the original has r3, which blocks the original's crossjumping.
- obex_serverEvent (081e66b8, C in out/wip/h3d, needs obexreg.h fb0 split as `unsigned short fb0; unsigned char fb2`):
  12 halfwords; only the obex_sendData address is loaded early into r0 where the original loads it late into r1. The
  client twin 081e68d8 has the same shape.
- sdps_l2Event (081f9f14, C in out/wip/h3d, needs out/wip/h3d/sdps_btstack.diff): the switch logic matches; the
  original gives case 1's bt_l2Respond sibcall its own epilogue and shares only the rxPdu/SendErr tail, while ours
  crossjumps Respond into the shared tail. An int return with `return bt_l2Respond(...)` gets 45 of 152 but leaves
  the other cases' calls as jsr. return/break, int/char and `else if` forms tried.
- SMS_Switch_SysCallResp (0809a1c8), DeviceData_Switch_SysCallResp (0808cf7c) and SMS_Download_SysCallResp
  (08099660), C in out/wip/pss2: 15, 15 and 21 halfwords, only `ret` and `m` swapped (the original gives `ret` r8,
  `m` r9). `const` on the stacked `count` gets the frame copy, and `int ret = 0;` followed by `ret = 1;` gets the
  zero from ret's register for the pointer locals. Local orders (all permutations), a `void *` parameter with a typed
  local copy, `T *const` and `const` parameters, `__builtin_expect` and extra `ret = 1` stores tried.
- sVCard_OppObject_ClearAll (0804d084, C in out/wip/pss2; StarRec_LL_getLast/removeLast are the 080488dc/08047d98
  PLT stubs): 38 of 100 halfwords; the original keeps the MutexWait result (0) in r9, stores it as the `obj = 0` of a
  failed getLast and reloads r9 with 0 at the loop end, and recomputes `vc + 0xfc` (list, mutex at +0x20) per
  iteration. A list/mutex sub-struct, `obj = r` and a reset `r = 0` tried.
- DataAccess_Call_SelectModelCB (080b7ab4, C in out/wip/pss2): 7 halfwords, r9 and r10 swapped between `str` and
  the 0xbc base constant. All orders of the locals and a block-scoped `str` tried.
- sDataAccess_Synchronize_AbortCB (080661e4, C in out/wip/pss2): 14 halfwords, `ret` and `str` swapped (the
  original gives `ret` r11, `str` r10). Local orders, `str = 0` and late `ret = 0` inits, `const` parameters, a
  `return 1` for the null tests and the order of `ret = 1` against the `str` stores tried.
- sVCard_SendAbort_SysCallCB (080510c4, C in out/wip/pss2): 16 halfwords, `ret` and `result` swapped (the original
  gives `ret` r10, `result` r9). A `void *` first parameter fixed the prologue; all local orders, `char *`/unsigned
  types and an if/else `result` init tried.
- PB_GcfMsgMgr_Call_SetProfileCB (08058664, C in out/wip/pss2): 81 halfwords, one register too many: `ctx->m` is
  loaded into r4 and copied for the inlined sPhonebook_SetProfile, where the original loads it straight into r9.
  The DeviceData twin with two profile names matches with the same shape; this one compares four. `const` and
  `void *` inline parameters, passing ctx, a local `m` and writing the body in the callback tried.
- sDeviceData_SetDeviceName (0807e0d0, C in out/wip/pss2): 38 halfwords, register allocation only: the original
  gives `name`/`m->model`/`m`/`len` r8/r9/r10/r11 and copies `len` for every strncat count, ours r8/r11/r10/r9 and
  consumes `len` in the last one. `int len`, `len - 1 - n`, a `model` local, a ternary strncat, a `void *` first or
  third parameter, a `len` copy and `volatile ret` tried.
- DD_DASetEventDestination_Call (080858e8, C in out/wip/pss2): 5 halfwords, `ret` declared first (it stays on the
  stack at 104 as in the original): the `name` base is r12 where the original uses r13 and saves an unused r12. A
  busy placeholder in r12 (around the whole body or only the calls) moves `ret` and grows the frame. A switch on
  `resp.result` (which fixes DD_DAFlowControl_Call) changes nothing.
- DD_PhoneRegisterEvents_Call (08087bf8, C in out/wip/pss2): 116 halfwords, register pressure: ours spills `prefix`
  to the frame and sets `ret = 2` in the prologue, where the original keeps `prefix` in r13 and sets `ret` (r8) in
  the null-test delay slot, reusing r11 (`events`) for `&resp`. A `||` null test gives movt/or; split tests, a
  switch on the Send result, a `void *` first parameter, an early `return 2` and other `ret` placements tried.
- PB_PhoneRegisterEvents_Call (0805c124, C in out/wip/pss2): 113 halfwords, the DD_PhoneRegisterEvents_Call shape:
  `device` spilled and `ret = 2` hoisted into the prologue. Split and `||` null tests, an uninitialised `ret` and
  all local orders tried.
- BssPbap_WT_CB_Authenticate (081bd684, C in out/wip/pss2): 4 halfwords, the original loads `inst->self` before
  `inst->id`, ours after. All orders of the msg/id/slots statements and the inner locals, a late `self = inst->self`,
  an inline slot index, no `self` local and -fno-strict-aliasing tried.
- BssSppcrd_WT_CB_Write (081c30b0, C in out/wip/pss2, -fno-strict-aliasing): 2 halfwords, `mov.l r1,@r14` (msg.type)
  comes before `mov #0,r6` where the original has it after. Without the flag it is 5. All statement orders, with and
  without a `slots` local, and a late `self` tried.
- BssSppcrd_WT_CB_RemoteFeaturesGet (081c3354, C in out/wip/pss2): 9 halfwords, the original loads `self->slots`
  after the 0x128 multiply, ours before it. A `zero` local (the original keeps 0 in r11 for every store) and a
  `feat` sub-struct pointer brought it from 64 down. All statement orders, an inline slot index, a late `self` and
  -fno-strict-aliasing tried.
- BssSppcrd_WT_CB_Reject (081c2cb4, C in out/wip/pss2): 84 halfwords. The original keeps 0 in r10 from the prologue
  (a threaded `fail`), reloads it after io_write and reuses `inst + 124` (adjusted by -60) for the resp at 0x78,
  where ours recomputes `inst + 64`. With `fail` or without it, and with a `zero` local, tried.
- BssHfp_WT_CB_RemoteFeaturesGet (081b7170, C in out/wip/pss2): 2 halfwords, the 0x118 constant and the `mov #6`
  (msg.type) are swapped. All orders of the statements and the inner locals, inline slot indexing and
  -fno-strict-aliasing tried.
- BssGap_CallRadioStatusGetCB (081b0bf4, C in out/wip/pss2): 108 halfwords, the original copies `g` into r8 and r11
  in the prologue and passes r8 only to BssGap_BusyRadioStatusGet, using r11 everywhere else; ours keeps one copy.
  A `void *` parameter with a typed local and an alias used only for the Busy calls are both copy-propagated away.
- BssGap_ExecSendHCICommand (081b1628, C in out/wip/pss2): 2 halfwords, the `msg.ctx = g` store and the io_write
  address load are swapped. The 5-byte copy at 0x5fc is an int opcode plus a char length (a 5-byte struct gives
  memcpy), and a `bdm` local fixed the rest. All orders of the six msg stores tried. An `io_write` function-pointer
  local (with and without a `"+r"` asm), asm uses of `g` around the `ctx` store and a hidden copy of `g` tried.
- PB_DataBasePluginExec_Call (0805b2c4, C in out/wip/pss2): 2 halfwords with `void *const paramList, void *const
  resultList`: the original stores `req.plugin` before `req.flags`, ours after. All 40320 orders of the eight req/resp
  stores, `const` on every parameter and `long`/`unsigned` fields tried.
- VCard_GcfMsgMgr_Call_RecvAbortCB (0804cf68, C in out/wip/pss2, VCard_Event_BssOppPullComplete written inline):
  2 halfwords, the original copies `mode` to r0 before pushing r14, ours after. The outer `result = 1` local
  (a static inline helper with its own `result` gives 13), all local orders, an `if (ctx != 0)` block and an
  unsigned `mode` tried.
- BssGap_BDMHCIEventCB (081b4d6c, C in out/wip/pss2): 66 halfwords, our error sibcall is cross-jumped into the
  `Resp(DEFAULT)` sibcall tail of case 2, where the original keeps three separate sibcall epilogues. An unsigned
  event type fixed the `cmp/hi`. Early returns, an if/else chain and a `void` error function tried.
- BssHfp_WT_CB_Reject (081b6b14, C in out/wip/pss2): 64 halfwords, only r10/r11 swapped: the original gives the
  `zero` local r10 and the `inst + 64` base r11, and reloads `mov #0,r10` in the io_write-failed branch. A `zero`
  local (without one the shape is far off), a separate zero for the second branch, other `zero` placements and a
  `fail` flag tried.
- rawlp_Init (080aeae8, C in out/wip/pss2): 17 halfwords, the original copies `h` to r2 before the NULL test and
  stores `self` through that copy, computing the `name` address in r3. A `p = h` local in every placement, a `void *`
  parameter, `strcpy(h->name, "")`, `memset` and other store orders tried.
- smlp_Deinit (080b1cc8) and smlp_Close (080b1d84), C in out/wip/pss2: 5 halfwords each, the original copies `h` to
  r8 after loading `h->self` (in the second block), ours at entry. Nested if/ret shapes, a `void *` parameter with a
  typed local (also assigned after the NULL test), `self` field types and both compare orders tried.
- RcCtrl_EnumLookup (08102ae8, C in out/wip/pss2): 19+ halfwords, the original keeps `ret` in r0 and tests the loop
  as `(e->value != 0) & ret` (`negc`/`and`), ours normalizes `ret` or keeps it in r3. `int`/`_Bool`/`unsigned char`
  `ret`, `&&`/`&`, early returns and nested NULL tests tried.
- bt_authPending (081f0cfc, C in out/wip/pss2): 22 halfwords, the original adds 0x20d8 to `&bt_glob` in a register
  and keeps `ret` in r0; ours folds the address into one constant and keeps `ret` in r3. Early returns, a `ret`
  local, a `switch`, a `struct bt_glob *` local and a cast struct pointer tried.
- rf_fcsCheck (08229cd0, C in out/wip/pss2): 12 halfwords, register allocation only: the original keeps `f` in r0,
  so one 0xff register serves both the `f` start value and the `len--` end test. Ours puts the 0xff in r2 and `f` in
  r3. Casts on the index, `unsigned char *p`, a table pointer local, the return type and the result written as
  `if`/`?:` tried.
- obapp_append (08223fa0, C in out/wip/pss2): 23 halfwords, the original loads `*pos` before the stack argument `n`
  and zero-extends the clamped length only after the `cmp/gt`; ours extends `n` first. An `int room` local,
  `?:` into an `unsigned short`, recomputing `max - *pos` and an `int len` with casts at the uses tried.
- BSS_DeInit (081a8b6c, C in out/wip/pss3): 4 halfwords, the original sets a zero register (r4) at entry, before
  the `bss_running == 1` test, and stores it to `bss_running` and the thread status; ours sets it inside the branch
  (r1), or in r2 with a `z = 0` local at entry. Status initialized at its declaration hoists the store too.
- BssHspgw_TimeoutRead (081b91b4, C in out/wip/pss3): 14 halfwords, `c->entry[6] = 0` reuses FindConn's zero
  result (kept in r9); the original loads a fresh `mov #0,r2`. Separate `ret = 1` arms (they fixed `ret`'s register),
  `&&` chains, a swapped final arm, a do-while wrap, -fno-cse-follow-jumps and an inline helper tried.
- BssIrmc_Init (081b9640, C in out/wip/pss-high5, 28 halfwords): `!fail & (p->msg != 0)` gives the loop entry's
  `mov #1`/`negc`/`and`; left are one instance-init store order and the call's `p->msg`, which ours takes from the
  condition's load (cse) where the original loads it again. `*(int *)p`, index loops, `while`, `long`/`unsigned`
  fields and operand orders tried. BssPbap_Init (081bb68c), BssPbftp_Init (081bea44) and BssBths_Init (081c0ab8,
  a loop over `count` instances with a message queue each) share the loop. The reuse is CSE's around-loop copy
  (`WHOLE-BINARY.md`); a `go` flag (`go = (p->msg != 0) & !fail;` before the loop and at the end of the body,
  `while (go)`, out/wip/pss-high6) reloads `p->msg` in the body and gives the original's loop tail, but the entry
  copy then gets its own pseudo and folds `!fail` into `and #1,r0` (51 halfwords) where the original has
  `mov #1,r2`/`and r2,r1`. `if (c) do ... while (c)` (both orders, `&&` and `&`), a separate `!fail` variable, an
  `nz` variable, `asm volatile` in the body, index loops and other `go` types and declaration orders tried.
- BssGap_NextEntry (081b1bbc, C in out/wip/pss3): the original does not strength-reduce the `mul` and keeps `*iter`
  in a copy register.
- smlp_Init (080b1c30), smlp_Open (080b1d0c, 10 halfwords) and smltObex_Send (080b3f90), C in out/wip/pss-mid: the
  same late copy as smlp_Deinit, the original copies `h` to r8 (r10) in the first call's delay slot or after the first
  field test, ours at entry. smlp_Init also shares one zero register for all its clears. `void *` parameters with
  typed locals, initialised locals, chained clears, nested and single-exit shapes and operand swaps tried.
- smlp_ReadCb (080b2018, C in out/wip/pss-mid): 4 halfwords, `h->len += ev->len` uses r1 where the original uses r2,
  and the `mov r5,r9` is not in the `bf.s` delay slot. `h->len = h->len + ev->len`, operand swap and inverted if tried.
- Map16_Find (080ab768, C in out/wip/pss-mid, unfinished): binary search over (code, value) pairs; the original pushes
  an unused r8 and loops as a do-while.
- Collation_KoreaMap (080ab9f8, C in out/wip/pss-mid): only r11/r12 swapped, the original gives the `Map16_Find`
  address r11 and `ret` r12. Collation_JapanMap, the same shape with two tables, matches. Declaration orders, a late
  `ret = 0`, flat or nested `found` tests and a function pointer local tried.
- ObjectAccessCore_GetColumn (08079aac, C in out/wip/pss-mid): 12 halfwords, register allocation only: the original
  gives `sql`/`nrow`/`ret` r10/r11/r12, ours r11/r12/r10, and branches `ncol > 1` the other way. `&&` and else-if
  argument checks, declaration orders, a late `ret = 4`, `?:` and nested `ret = 1; if (ncol > 1)` tried.
- dproto_Event (080ae9e4, C in out/wip/pss-mid2): 17 halfwords; the original copies `e` r4→r3 at entry and tests r3,
  ours tests r4 and copies later (the nulldrv Init copy). A `void *` parameter with a typed local and test orders tried.
- sml_NextTransport (080b3a04, C in out/wip/pss-mid2): 23 halfwords, all at the end; the original fills the `bt.s`
  slot before the `cfg->fail(cfg, r)` call with `mov r8,r5` from the fallthrough, ours leaves it empty. if/else
  polarities, return types and an early return tried.
- sVCardDyn_ParserInit (0809d4b4, C in out/wip/pss-mid2): one extra dead `mov r0,r2` before the void
  `PDIParser_GetInterface` call in the original. Local `pdi` forms and passing the version through the field tried.
- sDD_DmlMgrGetDeviceProperties_respDataDecompFunc (08085c54, C in out/wip/pss-mid2): the original copies `pData`
  into two registers (r8 for `&->result`, r11 for `->modelData`) and shares `ret`'s zero with the local clears; the
  success and "UNDEFINED" arms then store `version` from r2 and from `ret` without crossjumping. Ours keeps one copy and
  merges the tails. A cast per use, a struct-typed parameter and a `&pData->modelData` pointer local tried.
- BssGap_CallDeviceRemoveCB (081ae760, C in out/wip/pss-high2): matches only with `--param max-cse-path-length=20`.
  The original reuses the `g+0x27c` base for the final strcpy and message; ours recomputes it. A combined busy test,
  a nested else and an inverted strlen test tried.
- BssGap_CallSendDataCB (081b37c8, C in out/wip/pss-high2): 121 halfwords. The original keeps the "data" string in
  r12 (one more saved register), and `*list = 0` loads a fresh zero where ours reuses `ok`'s register. Reordered
  failure blocks and an inline copy helper that takes `g` tried.
- BssGap_CallSupportedServicesGetCB (081abb58, C in out/wip/pss-high2): 31 halfwords. The inlined
  ExecSupportedServicesGet zeroes its three locals with a fresh `mov #0,r0`; ours copies the CreateRespHeader
  result that the branch proved zero. Not the cse path length (4 to 8 tried). Local order, an explicit `== 0` arm
  and an Exec without the call pointer tried.
- GPhoneSms_WritePdu (081a7390, C in out/wip/pss-high2): 13 halfwords. `abort` and the cached GPhoneJob_GetState
  address swap r11/r12. All 120 orders of the locals, `register`, `unsigned`, per-site `abort = 1` and moving the
  init tried. The `goto fail` structure fixed the block layout.
- GPhoneSms_ParseCsca (081a7220, C in out/wip/pss-high2): 31 halfwords. The center pointer and `status` swap
  r9/r10. Loading `c = req->center` inside the condition, before the code test, is what gives the extra saved
  register. Local order, `&&` and a cast `&c->type` tried.
- BssGap_SDAPEventCB (081b4bb0, C in out/wip/pss-high2): 116 halfwords. The case-1 SetServiceList call is
  crossjumped into the case-2/5 tail in ours, and the ERROR/CANCELED choice is a branch where the original
  duplicates the `addr` test in both arms. An unsigned `type`, a block-local buffer, reading `type` before
  `addr`, and two sprintf calls tried.
- MergePlugin_StripNumber (080a8814, C in out/wip/pss-mid3): 15 halfwords, register allocation only: the original
  gives `j` r8 (its zero also starts `i`), ours gives it r11 behind `s`, `n` and `d`. The first test needs `s[i]`
  per comparison (on a `char` local, fold pairs `'/' || '-'`). Declaration orders, `j = 0` placement, `d[j] = ..;
  j++` and a fail-first if/else tried.
- sml_Abort (080b3078, C in out/wip/pss-mid3): the original keeps `ret` in r3 (never live across a call) and sets
  `ret = 0` after `smlc_Close()`; ours hoists the zero into the `jsr` slot and gives `ret` r9. A separate `r` for
  `smlc_Abort()`, case orders (2, 1, 0 matches the layout), a `default:` and `ret = 0` placements tried.
- SMS_PhoneSMSPeekDetail_Call (080956cc) and SMS_PhoneSMSReadDetail_Call (08095990), PeekDetail's C in
  out/wip/pss-mid4: with `int *const pResult` and `struct SMSEntry *const pSMSEntry` the entry copy and registers
  match; 55 halfwords from the resp stores on: the original stores `resp.entry` through `r12 = r14 + 96`
  (`mov r14,r12; add #96,r12`), ours through the `r14 + 64` base of the req stores and sets r12 by `mov #96; add
  r14`. Statement and declaration orders, `long` fields, a BLKmode resp and `pSMSEntry` for the clears tried.
- ObjectAccessCore_OICmplx_NormalizeNumber (08079264, C in out/wip/pss-mid4): 3 halfwords, only the order of the
  parameter copies at entry: the original copies `max` (r6) first, ours `src`, `dst`, `max`. `const` parameters, the
  null-test shapes and all orders of the six local declarations tried.
- prvObjectAccessCore_IntegrityCheck (08079c8c, C in out/wip/pss-mid4): 10 halfwords; the error path's
  `FreeResult(&err)` reuses the `&err` register only when the address comes from a `char **pErr = &err` local, and
  then `err` and `ncol` swap frame slots (0x200/0x204) and r10/r11. All orders of the five declarations and
  initialisations tried.
- 0807a04c (ObjectAccessCore database open, 0x274 bytes): one function; 0807a0a8 in `bodies` is its `braf` jump
  table (10 entries from 0807a0a2), and its code runs 0807a04c-0807a0a2, 0807a0bc-0807a1f8 and 0807a238-0807a2a8.
  Not started.
- SMS_GcfMsgMgr_Call_DownloadCB (080931d0-08093778, 0x5a8 bytes, frame 0x218): one function with sSMS_Download and
  the sSMS_ProcessDownload state machine inlined; `bodies` splits it at 080932fa, 08093518, 080935a0, 080936b4 and
  08093710. Not started.
- obex_chPump (081e48d8, C in out/wip/pss-high3): 38 halfwords, all register choice. `o` and `c = &o->ch` swap
  r9/r10: `c` has 17 references against 8 for `o`, so ours ranks `c` first. `&o->ch` at the close calls, `o->ch` in
  the first block, a `void *` parameter and an inline helper computing `&o->ch` itself tried.
- bths_connEvent (081dd64c, C in out/wip/pss-high3): 12 halfwords. Cases 6/10, 8/11 and 9/12 have identical
  `bths_connNotify` bodies that crossjumping merges; the original keeps the 8/11 copy (shift count in r1) first with
  the 6/10 (r0) and 9/12 (r2) stubs after it, ours places the 6/10 stub first. All orders of the three groups, and
  of the groups against the other cases, tried; putting case 14 before 13 fixed that pair.
- CSet_UTF8_To_UTF8hex (08106fd0, C in out/wip/pss-high4): 2 halfwords. The body is a static inline taking `&size`
  (the slot at r14). Its `in == 0` test comes out `cmp/pl` on the cse'd `movt` flag where the original tests that flag
  with `tst`/`bf`; `!in`, `in != 0` with `else`, `ret = 3` presets, other outer null-check orders and `char`/`void *`
  parameters don't change it. CSet_UTF8hex_To_UTF8 (08106eb0, same file set) is further off: postreload's move2add
  turns the second nibble arm into `add #32` on the first arm's register.
- bt_l2sigRsp (08228fcc, C in out/wip/pss-high4 with its btstack.h diff for the `sigLen`/`sigPkt` fields at 0xe5a6):
  code right, registers rotated: the original gives `code` r8, `c` r9 and `p` r10, ours `c`, `p`, `code`. All
  declaration orders of `code`/`id`/`c`, late assignments and an inline helper for the switch tried.
- MtagPlugin_PhonebookCheck (080a6e6c, C in out/wip/pss-mid5) and its clones 080a6774, 080a6d64, 080a818c and 080a84a8: 13 halfwords,
  registers only: the original gives `pbId`/`s_id`/`ret` r9/r10/r11, ours `ret` r9. The `subc; not; and #1` result
  needs `ret = 1; if (SelectInt(...) == 0) ret = 0;` and `ret` declared after the zeroed locals (declared first it
  shares their zero). `const`/`long` parameter and locals, `&&` chain or gotos and extra `ret` stores tried.
- sPhonebook_PhoneCallList_EvntCB (0805fd4c, C in out/wip/pss-low5): 12 halfwords, in both flag arms the original
  loads `m->owner` for the info call after the `m->flags` store, ours before it. `int`/`long`/`unsigned` owner and
  flags types, `volatile` and bitfield flags, `-fno-strict-aliasing`, one shared info call and `x = x | 4` tried.
- sDataAccess_SetEventDestinationCallback (080675fc, C in out/wip/pss-low5): 170 halfwords from a register swap:
  the original gives `ret` r10 and the event name r11, ours the reverse (and ours if-converts the event choice).
  A ternary, an inner-scope or earlier-declared `ev` and a `void *` parameter alias tried.
- BssBths_WT_CB_Read (081c42b8, C in out/wip/pss-high5, 13 halfwords): `inst = 0` declared first and assigned
  after the zero stores gives `fail` r12 and `inst` r13; left is the `inst + 0xbc` base against `buf` (r10/r11
  swapped). Their priorities are 3*8/126 and 2*7/71 refs per insn in the `.lreg` dump, so one more base reference or
  one less `buf` reference would flip them; `buf = 0` after the frees, one shared free, the `fail = 1` order in the
  arms and declaration orders tried. BssHfp_WT_CB_Read (081b6f7c) and BssSppcrd_WT_CB_Read (081c3160) are the same
  code with other offsets. Testing a temporary (`(t = calloc(len, 1)) == 0`, then `buf = t;` first in the else,
  out/wip/pss-high6) flips the two registers, but sched2 then moves the `buf` copy into the encode call's delay slot
  where the original has it in the `bf.s` slot after the test. With the copy before the test (comma forms,
  `buf = t = ...`, `char *buf = 0`) CSE makes `buf` canonical again and the swap returns. `-Os` makes `REG_FREQ`
  constant, so branch-prediction hints (`!buf`, a non-pointer `buf`) change nothing.
- SermuxLink_RecvCtrl (0815df0c, C in out/wip/pss-high6, 76 halfwords): the control-frame handler (`type` 0x63, 0x0f
  and 0xef switch, a `switch (ctrl)` for 0x2f/0x43 inside 0x63). Same instructions; cross-jumping keeps the first
  `SermuxLink_SetState` sibcall (after `Sermux_SendVersion`) and redirects case 0x0f's into it, where the original
  keeps case 0x0f's copy and the 0x2f path branches into it (as both do for `MuxChan_SetF64`). Inverted
  SendVersion tests, `return`/`break` arms, a shared state variable and a `goto` into case 0x0f's `state = 2` tried.
- sdp_attrList (081f93ec, C in out/wip/pss-high7, 19 halfwords): sums `sdp_attrMark` over an attribute id/range
  list. Same code; the original gives `total` r11 and `lo` r13, ours swaps them (and the inner loop index and its
  `* 12` giv). Reusing `off` for the clearing loop fixed `off`; declaration orders, `lo`/`hi` types, `>`/`>=`
  spellings and loop forms don't move the other two.
- bt_coreRxTask (081eb12c, C in out/wip/pss-high7, 20 lines): the stack's rx loop (pops `d_083d8eac`, offers it to
  `bt_coreRegs`, then credits the ACL queue or reports the command list `d_083d8ec4`). Two spots differ: the original
  loads the rx-list address again for `dl_removeHead` after the empty test (r2, then r8), ours keeps one register
  across both; and the queue head `l->next` / popped buffer sit in r7 where ours uses r3. `break`/`goto`/`while`
  forms of the empty test and other `l`/`p` spellings tried.
- btcli_chEvent (0820cce4, C in out/wip/pss-high7, 4 halfwords): `c->state = 3` before `btcli_release` gets the
  address in r1 and the 3 in r2, ours the other way round; btl2p_chEvent's identical store matches. Store via a
  pointer, `ch->owner`, comma forms and `return` instead of `break` tried. Needs `struct btcli_uev` with `void *a, *b`
  (btcli.h) for the case 5 store order. Also tried: a ternary or swapped `uev.code` arms, `btcli_release(ch->owner)`,
  a trailing `return`, `void` btcli_release, and closing the link through `c->pad18` without the `l` local.
- btraw_event (08210620, C in out/wip/pss-high8 with its btraw.h diff naming the frame's `cur`/`cnt`/`resp`): the
  structure matches (separate cases 51/52, a switch on the reason byte, `(unsigned)c->f24`, the SDP tail written in
  both arms of `*f->cur != 0`); left are the registers of the big-endian length reads (`(p[2] << 8 | p[3]) << 2` and
  `p[0] << 8 | p[1]`): the original loads the second byte straight into n's callee-saved register and adds 4 in
  place, ours puts the shifted first byte there and adds through r1. A separate `t`, int/unsigned n, `n += 4`, an
  inline be16 helper, swapped `|` operands and `*p++` reads tried.
- oppserver_accept (081e2df4, C in out/wip/pss-high8, first draft): three SCP checks (address, accept and disconnect
  callbacks), oppserver_new/open, an inlined listen (SCP_CHECK_SELF/STR at lines 440/441, `io_write` of `{0, address}`)
  and the twelve callback stores. Ours treats the `do { ... } while (oppserver_busy)` checks as loops: the
  `oppserver_busy` address is hoisted and the assert blocks move out of line, where the original keeps them inline
  and reloads the address per test (as in oppserver_close). Not yet tried beyond the plain macro form.
- BssSppcrd_Callback (081c34bc, C in out/wip/pss-high9, 14 halfwords): the BssHfp_Callback shape plus the mode-change
  events. GCC copies `p` for the ET_MODE_CHANGED `p != inst->modeResp` test into r3 where the original uses r4 (and
  so reads `ev->type` through r13, not r4), and the end of the inlined read schedules the free address after the
  `0xbc` base with the zero in r1 instead of r2. A `void *ctx = p` alias in either test and statement orders tried.
  BssBths_Callback (081c4620) is the same code with the Bths offsets and strings.
- DataAccess DataSync event callback (080b85a4, C in out/wip/pss-mid8, 9 halfwords): the original sets `ret = 1`
  (r10) after the address-type join, just before the `sprintf` call; ours hoists it into the `bf.s` slot of the
  test. A ternary, `ret = 1` in both arms or before the test, `sprintf` in both arms and declaration orders tried.
- DD_GcfMsgMgr_Call_DeleteStorageCB (0807d0ac, C in out/wip/pss-mid8, 2 halfwords): the two zero stores at entry
  come in the other order: the original stores `deviceId` (frame 0) before `phonebook` (frame 12), ours the reverse
  with the same slots. All orders of the three locals, statement initialisations, `long`/`unsigned` types and an
  inline helper taking `&phonebook` tried.
- DataAccess_Phonebook_PDIPropertyEvent (080bc34c, C in out/wip/pss-mid8, 14 halfwords): only the order of the
  event struct stores in the entry loop and the last-entry branch. An `int` `vc` field gets the closest (in
  DataAccess_DeviceData_PDIPropertyEvent a `const char *` data field fixed the same kind of swap); other field types,
  fill orders and a shared inline send helper tried.
- sDeviceData_PhoneGetPhonebooks (0807bcd0, C in out/wip/pss-mid10, 22 halfwords): the retry state machine of
  sPhonebook_GetATPhonebookProperties; only `m` and `state` swap r9/r10 (`state` has 13 references over 188 insns
  against `m`'s 9 over 105 and needs to outrank it but not the `m + 0x67c` base). Declaration orders, a `void *`
  parameter, `int state`, inverted tests, early return and `asm` uses of `state` tried.
- sDD_AnalyzeKeyPhoto (0808ee20, C in out/wip/pss-mid10, 4 halfwords): only sched2 placing the
  ObjectAccessCore_Blob_Add (080c0ddc) address load after the stack-argument stores instead of before `add #16`.
  Ternary vs if/else arguments, a local copy of `m->photo` or `*pObjectID`, `itemId` scope and parameter types tried.
- MergePlugin_SplitWords (080a8b48, C in out/wip/pss-mid10, 78 halfwords): register allocation only. The original
  spills `list`, keeps the word end as an `int` offset (`mov r14,r10; add r12,r10` per reset) and gives `p` r10,
  `q` r11. An `int` end spills the offset instead of `list`; a `char *` end spills `list` but swaps `p`/`q`. `||` vs
  separate null checks, declaration orders and `ret &=` tried.
- callA2dpAcceptCb (081cb53c, C in out/wip/pss-high12, 15 halfwords): callA2dpRejectCb's code with type 0 and the
  callA2dpConnectCb error tail (handle, codecType, feature, output appends); only `fail` and `ret` swap r11/r12
  (the original allocates `fail` first). Declaration orders, `int fail;`, `unsigned char`/`unsigned` flags, the
  msg/fail store order, `fail == 1 && resp` and empty asm uses of `fail`/`ret` tried.
- sdap_write (081dedc0, C and sdap.h diff in out/wip/pss-high12): the body matches up to registers; the original
  keeps two copies of `arg`, one in r9 for the switch cases and one spilled (stored after `slot`) that only the
  shared `sdap_poll(..., arg->addr)` block reads. Ours coalesces them into one register and spills only `slot`.
  `m = arg` at the declaration or after the tests, `arg` or `m` in the poll calls and the `type == 4` test tried.
- MtagPlugin_Start (080a6ac4, C in out/wip/pss-mid11, 20 halfwords): the system-table setup. The original loads
  `mov #0,r0` in the entry block (the early `return 4` overwrites it) and stores that register for `err = 0`, where
  ours stores `ret`'s zero; the tail picks the `MtagPlugin_state` value with `bf.s`/`mov #0`/`mov #1`. Statement and
  declaration initialisations of `ret`/`err`/`began`, gotos vs nested ifs and the state if/else orders tried.
  MergePlugin_Start (080a7cb8, C in out/wip/pss-mid19) has the same entry `mov #0,r0` and tail, plus the second
  `ObjectExists` test's `bt.s` slot; setting `err` before the state test, `err = ret` and a zero local don't help.
  The base plugin's Start (080acafc, `_PB_BASE_PLUGIN_CREATE_SYSTABLES`) opens with the same `mov #0,r0`; not started.
  Writing it as `ret = 0; if (state != 0) ret = 4; else { ... }` (out/wip/pss-mid20/MtagPlugin_Start_ifelse.c) moves
  a zero into the entry block, but as `ret` in r11 with `mov #4,r11` on the early path; the original's entry zero
  is a separate r0 value used only by the `err` store, with `return 4` in r0 and `ret = 0` loaded after the test.
  `ret = 0` before the state test (or `state != ret`) puts ret's zero into the prologue (r11) and the `err` and
  `began` stores both use it; `char *err = 0` or `err = 0` before the test are worse (30 ops).
- DataAccess_GetPhonebookInfo (080bd3e8, C in out/wip/pss-mid11, 86 halfwords): the table match with the struct
  argument. The original spills `args.model` (frame 116) and the `i * 11` giv and keeps `v`/`found` in r12/r4; ours
  spills `v` and `found`. Indexed loop (needed for the `bra` entry), declaration orders and `found` types tried.
- smlp_Write (080b1e44, C in out/wip/pss-mid11, ~150 halfwords): GCC copies `ev` into r3 at entry and uses it for
  the switch, where the original keeps r5 and reuses it for `&ev->f` (`add #4,r5`). Separate null checks and
  per-case `smlp_SetMode` calls (for the crossjumped tails) are right; a `void *` handle, an asm use of `ev` and a
  signed switch tried.
- sDeviceData_CalcStorageInfoAndServiceType (08080310, C in out/wip/pss-mid11, 87 halfwords): structure matches
  (`int i = 0` gives the entry zero reused for `*serviceType = 0`, single `goto out` exit, indexed count loop);
  `serviceType` and the case 0/2/3 `m->background` load swap r10/r11, which renumbers everything after. Declaration
  orders and a `bg` local tried.
- sSMS_CreateDevice (0809148c, C in out/wip/pss-mid12, 115 halfwords): control flow matches (`storage <= 3` with the
  unknown-storage error in the `else` at the end, `storage == 1 || storage == 2` range test); the original spills
  `storage` and keeps the SmsStorage_toStr result `e` in r13 for `dev.name[63] = 0`, ours the reverse. In `.lreg`
  `storage` has 7 refs over 91 insns (regmove folds the range test's `storage - 1` into it), `e` 3 over 26; an extra
  use of `storage` at the end flips it (all else then matches), but a `"g"`/`"r"` asm use costs a reload. No `e`,
  declaration orders, a `switch`, `int` storage and sequential `if (ret == 1)` blocks tried.
- dproto_Write (080ae710, Protocol_write, C in out/wip/pss-mid12, 2 halfwords): case 4 issues `add r4,r1` (the `h +
  0x16b8` buffer address) after the `ev.type = 4` store in the original, before it in ours. All orders of the four
  `ev` stores and `h->f24 = 0`, every position of `ev.type`/`ev.p` in the block, `break` vs a return per case, the
  buffer inside the 0x167c sub-struct, inline helpers for the sub-struct and the event, and field types tried. The
  buffer pointer behind a `"+r"` asm (before, between and after the `ev` stores), an asm use of `h` and `ev.type =
  ev.len` tried.
- dproto_Parse (080afaf8, C in out/wip/pss-mid12, 28 halfwords): layout matches with `if (0) { fail: return -2; }`
  after the `src == 0` block and locals copied from the parameters after the checks; `data`, `n` and `list` come out
  r10/r11/r9 against the original's r9/r10/r11, and the original stores the `src == 0` zeros from a fresh `mov #0,r0`
  (ours from `src`, or from `n` with `n = 0; *restLen = n;`, which is what fixes the size). Declaration and
  assignment orders and `data = src` before the test tried.
- dsdk_Start (080905f0, C in out/wip/pss-mid12, 11 halfwords): all but the success block after
  `r = StarRec_PAL_ThreadWait(...); if (r != 0 && r != 6)` matches. The original keeps the SemaInit result in r10
  (`mov r0,r10` in the `bf.s` slot) and stores `d->aborted = 0` from it, then tests the `&&` with `tst r1,r2`; cse
  gives ours the `and` result (known 0 on that edge) for the store, which keeps the `and`. `d->aborted = e` with
  `e` the SemaInit result, `long`/unsigned types, store orders, `||`/`&&` heads and empty asm uses of `e` tried.
  `*(d->name + 17) = 0` (not `d->name[17]`) fixes the scheduling before sml_Init.
- smlt_Flush (080b3e04, C in out/wip/pss-mid13, 1 halfword): with a `void *p` parameter, `struct smlt *t = p` and a
  block-local `o = t` for the bind part of the `connected == 0` arm, everything matches except the `more == 0` arm,
  where the original addresses `pending` from r4 (the incoming `p`) and ours from r10 (`t`). A typed parameter lets
  copyprop put r4 into the entry block as well (16 halfwords); casting `p` in that arm keeps `p` live and does the
  same. An inline helper for the arm, a `goto` to it, the arm order and `-fno-cprop-registers` tried. In the dumps the
  `t` pseudo is the one in r4 and cse2 rewrites the `pending` address onto the copy because the copy's last use (the
  `obex_srvSendDone` argument) comes later. Asm uses of `p` or `t` after the `pending` store, after the call, at the
  return, after `obex_srvSend` or at the end of the bind arm move r4 into the entry block; `if (pending == 1) { ... }
  return 2;`, `r = 2;`, a `u = t` local, casting `p` for `pending`/`more`/the argument and `o = p` tried too.
- sml_Reset (080b2b84, C in out/wip/pss-mid13): the layout matches with the `strcmp` tests as `type != 0 &&
  bt_os_strcmp(...) == 0` macros; `ret` has to outrank `s` for r8 (ours 9 refs over 46 insns, 0.59, against `s` 0.81)
  and the original loads the state byte once and zero-extends it at each use. An initialised `ret`, `ret = 1`
  inside the failing `if`s, `if (ret == 0) return ret;` at the end and `return 0` on success tried.
- sSMS_SwitchTEStatus (08093e7c, C in out/wip/pss-mid13, 4 bytes short): only crossjumping differs. The original
  keeps the GetDeviceID failure's own SendError2Router call; ours merges it into the call the sprintf, GetObjects and
  `count == 0` failures share. `ret` before or after the call, a `nothrow` prototype, `goto` after the first failure
  and the failure in a trailing `else` tried.
- DeviceData_Download_SysCallResp (0808aecc, C in out/wip/pss-mid14): 2 halfwords. `int *const protocols, const
  int count` give the frame copies and the registers; with `resStr` declared first only the order of the first two
  initialiser stores differs (the original stores `str` at frame + 12 before `resStr` at frame + 0). All orders of
  the five initialised locals and `resStr`/`ret` assigned as statements tried.
- _dss_io_write (080bd1a8, C in out/wip/pss-mid14): two instructions. The arms are `s->mode == N && (fbusCmd = buf)
  != 0` (the assignment keeps fold from making `&&` bitwise) and `busy = 1` is the jump-equivalence register. The
  original loads the fbus callback's context from `s + 0xfc` with its own `mov.w` (ours `add #4` from the callback's
  0xf8) and calls the l2c callback through r0, sharing the error call's `jsr`. A context local, a raw offset and the
  event fill in an inline helper (four frame slots) tried.
- DataAccess_Call_PhoneBookCancelCB (080b8120, C in out/wip/pss-mid14): the original keeps the final `if (ctx != 0)`
  before the free; ours loses it to `-fdelete-null-pointer-checks` (a diagnostic build without it keeps the test).
  Also `m` and the `m + 0xbc` base swap r3/r7. An early return, `ctx != 0 && ctx->m != 0`, nesting, `ctx = 0` after
  the free and testing `arg` instead tried.
- sppcrd_write (081e0088, C in out/wip/pss-high13): 252 halfwords. The original keeps more separate `ret = -1` tails:
  the switch range check and the case 9/case 1 `f12 > 1` arms each load -1 and branch to their own store, and the
  crdser call arms don't share one `jsr` tail. The counters are also rotated (`found` r9, `i` r10, offset r11; ours
  r10, r9, r12). Declaration orders and case 4 as `ret = -1; if (... == 0) ret = len` or an else-if chain tried.
- btvnd_cmdDone1 (08212de4, C in out/wip/pss-high13): the body matches but the function is 14 halfwords short, so
  the switch branches and the mid-function pool move. Ours crossjumps the `btvnd_setBaud(115)` sibcall epilogue into
  the `bt_coreOpDone(...)` one where the original keeps three separate `jmp @r1` epilogues, and compares
  `++btvnd_retry` against `ev` (known 1) where the original loads `#1`. Ternary, if/else and early-return forms of
  both tails, `< 2`/`<= 1` and `cmd[11] = 1` tried.
- VCardDyn_GcfMsgMgr_Event_BssOppServerPushDataCB (0809d750, C in out/wip/pss-mid15, the PushData event and
  sVCardDyn_ParserParseData inlined): 5 halfwords. The original stores `decLen = 0` from a fresh `mov #0,r0` after
  copying strlen's result to r9 and tests `len` in r9; ours loads the zero into r1 (SH allocation order), so postreload
  keeps `len` in r0. `const` on both inlined `vc` parameters (they kept a copy in a frame slot) and the flag tests
  through a `mask` variable were needed. Declaration orders, `decLen = 0` as a statement or in the else arm, `len` as
  a parameter and `int` types tried.
- sPDIPropertyEventComposeFunc of the phonebook (080bcdec, C in out/wip/pss-mid15/sPDIPropertyEventComposeFunc_Phonebook.c):
  6 halfwords; the category count (`num + 68`, reached through `num + 64` in r1) loads into r2 in the original and
  into r1 in ours. `n` and `int *` locals, nested ifs, `>= 1`, reversed tests, a ternary and an `else cat = 0` tried.
  The class value has no initial `cls = 0` (each arm and the else assign it, so it stays out of a callee-saved
  register), and the entry checks are `gcf == 0`, `e == 0` and `e->m == 0 || e->entry == 0` as separate `ret = 2`
  arms, which gives `ret` r11 over `gcf`.
- fbusTransport_Request (080c2878, C in out/wip/pss-mid15, name guessed): 10 halfwords. Case 0 stores the
  deadline into `t->x6c` after `ctl.cmd = 1` in the original, right after the call in ours; in case 4 (an inlined
  helper on `&r->cfg`, which gives the `r + 4` base and the `t` copy in r8) the original loads the mode selector into
  r3 (the dead `cfg` base), ours into r5. What brought it there: `void *h` and `t = h` after the null checks (moves
  the `t` copy out of the prologue), `< 0` → `return 3` after `_dss_io_ctl`, the event local in the case 9 block, and
  `a = c->a` before the `x40` store. Statement orders for case 0, `x20 = 2` inside the helper, a helper on `r` and
  splitting the helper around the inner switch tried.
- smlc_LoadItems (080d9ce8, C in out/wip/pss-mid16 with its `smlc.h`, 2 halfwords): needs `sess` at 0x38 as the
  item list type (a union with another pointer type there blocks hoisting the list loads) and the inline node list at
  `op + 0x18`. The two loops never advance (the original's bug); the link loop matches only as
  `if (smlc.sess->next->next) for (p++; smlc.sess->next; p = p->next) p->next = p + 1;`. Left: the original copies the
  malloc result into r2 for the `node.next` store and keeps `p` in r9, and in the default arm addresses `p->len` from
  `p` (`mov r9,r2; add #32`), not from the `&p->type` register. A separate malloc local, `p = q` copies, `if`/`else`
  for the switch and casts on the `len` store tried.
- sml_TransportEvent (080b3794, C in out/wip/pss-mid16, ~200 halfwords): a `void *p` parameter with `s = p` declared
  after the event local gives the prologue's two copies of `s` (r8, r11). Left: case 4 indexes the target table with
  a zero register (`mov #0,r3`, then `shld` by 4) for `targets[0]` and keeps that block before the case. A loop over
  the transports, an `int i = 0`, and storing `tgt` first tried.
- sml_SetCredData (080d84d8, C in out/wip/pss-mid16 as a tail for `sml_auth.c`, ~49 ops): the basic-auth arm returns
  through r1 (`ret` copied to r0 at one exit) while the md5 and plain arms set r0 directly, and keeps the malloc
  result in r0 for `out.data`. A `ret` variable, a static (inline) helper for the basic arm and store orders tried.
- smltObex_Event (080b4154, C in out/wip/pss-mid16, 51 halfwords): the OBEX client callback (`ev->obex - 52` is the
  transport). Matching shape: case order 1, 7, 6, 2 (`down:`), 5, 3, 4, 8, an `r` variable with `if (r != 2)
  smlt_Next(t)` after the switch, and case 4's else arm as `if (ev->rsp != 0x80) smlt_Next(t)`. Left: ours
  cross-jumps the case 8 `sub == 3` sibcall epilogue into the `smlt_Next` one (a `bra`), the original keeps both. A
  `switch (ev->sub)`, `if (r == 2) return`, int return types for the callees and different `obex` address forms
  tried.
- oppsrv_event (08210220, C in out/wip/pss-high14 with its `oppsrv.h`): the original keeps `ev` in r4 and copies p
  and ev to r11/r13 for case 7 (an inlined put helper) and to r5 for case 1; ours keeps ev in r8 for the whole
  function (p in r9), so most of it is a register shift. Inline helpers for cases 1 and 7, (p, ev) and (p, sub, ev)
  signatures, a local name pointer and the sub test outside the inline don't change it.
- GPhoneSms_UrcCpms (081a885c, C in out/wip/pss-high14): 36 halfwords, a register swap only: the original has
  `line` in r10 and alt, the quoted-loop index and `done` in r11 (the `(` loop index in r8); ours swaps r10/r11 and
  puts `done` in r8. One variable for alt/index/done, char types and the `cnt` forms don't change it.
- DeviceData_InsertExtendedData (0808fe34, C in out/wip/pss-mid17, sDD_AnalyzeTypeVCard inlined): right size, 48
  halfwords, register-insensitive 2 opcodes: `dd` and `pRecData->type` swap r8/r9. Every parameter `const` on both
  the outer function and the inline (dd, pRecData, pbType, device, pObjectID) is what gives the original's frame
  (pbType/device spilled at 48/52, pObjectID kept in r13); without it the inline's copies take the registers.
  Ours ranks the type pointer (4 refs over 16 insns) above `dd` (29 over 281); three `asm` uses of `dd` (35 refs,
  priority above the pointer's) still leave it in r9. A `type` local, `return` of the inline call, a struct by
  value for pbType/device and `if`/`else` orders tried.
- Iphone_Process (0819beac, C in out/wip/pss-high15, three inlined phases HandleReq/ReadLines/Poll, the URC lookup a
  helper `FindUrc(&p, &handler)` with its own `status`): right frame and request/poll parts; 61 register-insensitive
  lines left, all in the URC table loop. The original tests prefix and handler at the bottom with two pointers
  (`mov r9,r8` in the delay slot, `mov r8,r9; add #8,r9`), keeps `&p` in r12 and the ReadLines and HandleLine `d`
  copies in r13/r10; ours tests the handler at the top of the body or keeps one pointer, and swaps r12/r13.
  `for`/`while`/goto forms, an `e = u` copy in the test or body, index forms and a `prefix`/`h` local tried. The
  same Process function exists in 15 more phone modules (081993cc, 0819ee18, 081a11bc, 0816ec04..081960fc), all in
  asm.
- smlc_ItemCreate (080d8f44, C in out/wip/pss-mid18): 3 delay-slot spots. The 0x1c/0x21 case fills its `bt.s`
  with the `format.len` store where ours puts `pkt->meta` there, the 0x23 case keeps its last `len` store in its
  `bra` slot where ours retargets the branch onto the 0x19 case's identical store, and the item loop keeps
  `s = s->next` in the back-branch slot where ours hoists it between the `s->ref` load and store. Separate
  `case 0x1c`/`case 0x21` bodies with constant kinds (cross-jumped, kind stored from r0), case 0x23 first in the
  size switch and a `data` local for the 0x1c case are needed. Store orders, a meta pointer local, `while` loop,
  `void *`/`const` field types and `-fno-strict-aliasing` tried.
- SMS_GcfMsgMgr_Call_GetPropertiesCB (08092614, C in out/wip/pss-mid20, sSMS_ReadTEStorages inlined, 27 ops): needs
  `if (ctx->m != 0) { m = ctx->m;` (avail test and GetControlMode on `m`, the rest on `ctx->m`), the storage test as
  `!= 3` with the TE arm second, `phoneResult != 1` before the success arm and `i++, p++` in the loop. Left: `ctx`
  and the inner loop index swap r10/r11; the inner loops load `ctx->list` in the `jsr` slot and index it with
  `mov r13,r0; @(r0,r8)` where ours adds in the slot; the TE arm reloads `count` for the second store (ours
  if-converts the -1/count arms into one store pair). Swapped compare operands, `volatile`/`unsigned` count and
  declaration orders tried.
- 080c1a1c (the `write` slot of fbusl2cTransport_InitOps, a command handler: connect/disconnect/mode/data, C in
  out/wip/pss-mid20/fbusl2cTransport_Command.c, 15 ops): needs an `enum` send-message type (its store moves above
  the deadline store), an `enum` mode in the command arguments read through `args = &c->args`, a `switch` on the
  mode, `t->x5c = 1` and the send block in each sending case. Left: the original copies `t` to r9 only in the
  delay slot after the `t->x20` load (ours in the prologue), and register names and one store order in case 4.
  A `void *` parameter with a typed local and the state test as an inline helper or else-if chain tried.
- Psc_Process (0818778c, C in out/wip/pss-psc and out/wip/pss-park1): one block of 6 instructions, the rest of the 2.2 KB matches. Five
  inlined phases (HandleReq, ReadFrame with HandleLine/FindUrc/HandleInfo, Poll, Sequence with NextPhase). Before
  the URC loop the original computes `&handler` straight into r10 (`mov.w 0x2e8,r10; add r14,r10`) and loads the
  `1` for `st`/`status` into r1 after the `p = line` store; ours builds it in r1 and copies (`mov r1,r10`), which
  frees no register for the `1` (r3, hoisted to the top). The copy is purge_addressof's `force_operand` temp for
  FindUrc's `handler` parameter (0x2e8 is no `add` immediate); `p`'s copy (`mov r2,r13`) is in both. Tried:
  parameter order, `const` parameters, `PscUrcFn handler[1]`, `status`/`st`/`p` init orders, `status` or `st`
  passed in, `p = d->line` inside HandleLine, HandleLine written into ReadFrame (moves the `d` spill).
  Cause: cse2 rewrites the `*handler = 0` store to use the temp, because the parameter's last use in the insn stream
  is before it (loop moved the found block ahead), so the temp does not die at the copy and regmove can't merge
  them. An empty `__asm__ volatile` use of `handler` right after `*handler = 0` (out/wip/pss-park1) fixes that:
  3 instructions left, the loop's `psc_urcs` start load sits after the asm barrier instead of before the `p`
  store. The same use inside or after the loop raises `handler` above the loop pointer (r9/r10 swap);
  `handler = 0` in HandleLine instead swaps p/handler (r10/r13); a pointer loop, a non-volatile asm with a dead
  output (deleted by cse1) and `handler != 0` loop tests are worse.
- smlc_OnEvent (080d979c, the wbxml callback smlc_Open installs, C in out/wip/pss-mid21, 15 ops; needs a
  `struct smlc_doneEv done` member in the `smlc` union at 0x1b0: item, uri, cred, str, `unsigned int result`): a
  `void *` parameter with a typed local gives the original's r4 uses before the first call. Left: ours cross-jumps
  the `smlc_StartTimer(200)` tail into the `smlc_ItemFree` epilogue, the original keeps it inline; `ev` and the data
  pointer `d` swap r8/r9 (declaration orders tried), so the state > 13 `ItemFree` tail is not shared; the
  `d->flags &= ~0x40` store comes before the `userLen`/`userSent` loads (all 30 single moves of the six statements,
  a bitfield flag, `int` return of `ItemFree`, `switch`/`!= 4` forms of the timer test tried).
- BssIrmc_WT_CB_Read (081bad10, C in out/wip/pss-high16, 16 halfwords): only the register choice of `buf` and the
  `inst + 124` base in the read block (original base r10, buf r11; ours swapped) and the `mov #0,r11` of the
  `rxLen`/`readResp` stores scheduled after `mov r12,r10`. `buf = 0;` before the stores makes the zero `buf`'s
  register as in the original but keeps the swap. Declaration orders, block-scope `buf`, a nested calloc test
  and store orders tried. BssPbftp_WT_CB_Read (081c0114) is the same plus a `readCodec` free in the no-pull path;
  BssPbap_WT_CB_Read (081bd390) tests three pull responses (0x180, 0x1bc, 0x1f8) and resumes each, not started.
