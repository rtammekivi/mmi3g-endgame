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
- A table-walk loop whose body reloads the entry field (`cb->msg` for the call argument) is `if ((cb->msg != 0) &
  !fail) do { ... } while ((cb->msg != 0) & !fail);` (MediaCtrl_RegisterCallbacks): the second test keeps cse from
  reusing the first load.
- A file's `asmtree-cflags` may carry `--param max-cse-path-length=N` (BssGap_CallDeviceRemoveCB 20, AudioPP_call
  Set/GetParamCb 3): it decides which zero registers cse reuses across an `else` chain. A sweep of path lengths
  1-50 and the `-fno-cse-*` flags on a parked draft is a one-minute check. AudioPP_callSetParamCb/GetParamCb then
  differ only in the `ret`/`m` registers (r10/r11 swapped), fixed by `__asm__ volatile ("" : : "r" (ret));` in the
  first `ret = 1` block.
- obapp_srvChEvent carries `__asm__ volatile ("" : : "r" (ev));` in case 15: `ev` needs one more reference to outrank
  `e = ev->e` (ev r8, e r9). A volatile asm is a scheduling barrier, so it goes in a case body, not at the top where it
  holds the `e` load out of the dispatch delay slot.
- BssGap_NextEntry: a loop over `*iter` (`while (*iter < n)`, `(*iter)++`) keeps the loaded index in a register
  without strength-reducing the `mul`; `__asm__ volatile ("" : : "r" (*iter));` before the first increment raises that
  pseudo's priority above the table base (r2/r3 swap).
- AC75_GetParam: a call address the original loads into r3 instead of r0 is `register char *(*f)(...) __asm__("r3")`,
  with an empty `__asm__ volatile ("")` after the call to get the argument order.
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
- ObjectAccessCore_DevGroup_Add (08073f64, C in out/wip/pss-low2): the original reads `core->db` and `core->mutex`
  through `core ? ... : 0` for LastInsertRowid, GetTable and MutexSignal (after the entry `core == 0` test), and spills
  `id` and `q` where ours spills `&res`. Written as ternaries, GCC folds them; an inlined static helper for the rowid
  query and declaration orders tried.
- sOA_CmplxType_GetFields_SysCallResp (0806d2e4, C in out/wip/l4): the field loop is neither strength-reduced (`mul.l`
  by 108 and the constant load stay in the loop) nor rotated; its exit test runs `cmp/pl` on entry and `cmp/gt` at the
  bottom, sharing the `movt; and; tst` tail. `for`/`while` rotate and strength-reduce, a `goto` loop keeps one test;
  condition order and forms don't change it.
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
  helper, `-fno-cse-*`, `ret`/`i` initialisers, `found ^ 1` and an `asm` `"+r"` on `i` tried. Two blocks from a
  scripted search of occupy and asm-use blocks at every statement get 10 halfwords (out/wip/pss-low-b). The remaining
  10 are the r0/r1/r2 choice of short-lived values; a three-round block search finds nothing more (out/wip/pss-low-c).
  Pinned r0/r1/r2 constants and a pinned service test change nothing.
  Ordering the four loop-setup statements `svc = service; a = addr; found = 0; i = 0;` gets 13 halfwords (all 24
  orders swept); `while` over `nServices > i` or a `&m->services[i]` pointer local keep 13, `for` forms, `do`/`while`,
  `&&` and an explicit `ret = 0` in each error branch are far worse. Left: the loop-entry `cmp/hi` still uses `ret`'s
  zero (r9) where the original compares `i`'s own, and `mov #1,r1` is hoisted above `bf.s` in the Acquire tail.
- PB_GcfMsgMgr_FinishBgDlCB (08055ab8, C in out/wip/pss-low7, with sPhonebook_BackgroundDownloadFinished inlined): 11
  halfwords; `ctx` and the `&pb->a[i]` base swap r11/r12 (priorities 0.159 against 0.156 in `-dl`). Block forms, a
  `pb` local, pointer parameters for the inline, a `const` parameter and empty `asm` uses tried. Two blocks from a
  scripted search of occupy and asm-use blocks at every statement get 6 halfwords (out/wip/pss-low-b). A
  function-pointer local for the two PB_Availability_EventV2 calls gives the original's `jsr @r8` pair without the
  blocks (out/wip/pss-low-c); left is the original r11/r12 swap, and a full block search on that base finds nothing.
  A local copy of `ctx`, a pinned base and a pinned `ctx` tried; pinning `ctx` loses the loop hoisting (168 halfwords).
- VCard_GcfMsgMgr_Call_RecvAcceptCB (0804e000, C in out/wip/pss-low7, sVCard_Action_RecvAccept inlined): the original
  tests `state & 1` as `mov r8,r0; mov.l @(r0,r1),r1; and r2,r1` with `mov #1,r2` where ours uses `and #1,r0`, and
  sets the accept bit from `mov r11,r0; cmp/eq #1,r0; subc r11,r0; and #1,r0` (ours `movt`). Bit fields, a
  helper inline for the state test, the test inside the action inline and boolean spellings tried.
- sVCard_OppObject_ClearAll (0804d084, C in out/wip/pss-low7): all but the loop's null test match; the original loads
  `obj` twice (`mov.l @r14,r1; tst r1,r1; bt.s` with `mov.l @r14,r4` in the slot), ours once. The zero kept in r9
  across the loop only comes from reusing the MutexWait result (`obj = (void *)r`, `r = 0` in the body). A volatile or
  `void *` obj, int-typed tests, a temp and do/while forms tried; a memory clobber gives the reload but moves the
  store. Testing `obj` through another type (`*(int *)&obj`, `*(char **)&obj`), the getLast call in a `while`
  condition (rotated, still one load) and a label before the body don't give the second load either. Repeated rounds
  of the scripted occupy/asm-use/constant-use search get 31 halfwords (out/wip/pss-low-c).
- VCard_ProcessThread (0804d7cc, C in out/wip/pss-low9, sVCard_OppObject_ReadData and _DeleteLast inlined with
  `const` parameters): about 120 of 483 lines, all register allocation. The original holds the `0xfc` of `vc + 0xfc`
  in r11 from the loop top to ReadData's MutexWait (`add r9,r11`) and spills `del` to the frame (44 bytes, ours
  40). `msg->cmd` must live in a callee-saved register that cse substitutes for the constant 1 of
  `disconnected = 1` and `empty = 1`; only a later use of `cmd` gets that (`disconnected = cmd` in the draft;
  cse makes a register canonical for a constant when its last use lies beyond the path). Switch, `cmd` variable
  forms and `max-cse-path-length` tried.
- PB_PhoneRegisterEvents_Call (0805c124, C in out/wip/pss-low7): the original gives `ret` r8, shared with the memset
  address of the prologue, so `ret` is born after the memsets and `m` lands in r9. With `ret = 2` in the `m == 0` arm
  if-conversion hoists it to the top and spills `device`; `return 2` avoids that but `ret` still loses r8 (61 of 142
  halfwords). `ret` initialised or not, merged parameter tests and `= {0}` tried. Repeated rounds of the scripted
  occupy/asm-use/constant-use search get 49 halfwords (out/wip/pss-low-c).
- DA_vcExport_Encode_strcatFold (080be48c, 3 halfwords, C in out/wip/sc7.c): `ret` and `n` need no volatile; plain
  locals already get the frame slots, and r9/r10 are pushed for the 64-bit `n % 75` product. A `const char *q = src`
  copy for the loop's `*q++`, set after `p = dst + strlen(dst)`, and `__asm__ volatile ("" : : "r" (p))` after
  `len = strlen(src)` bring it to 5 (src and dst swapped in r11/r12: src and dst tie in priority and dst has the lower
  pseudo number). An asm use of `src` before `len = ...` gets 3 but src then takes r9 ahead of the 64-bit product
  (needs a priority between the two). Pair searches of asm uses on src/dst/ret/n at every statement of the else block
  (out/wip/pair.py) find nothing below 3; `q = src` earlier or later, a function-pointer local for strlen and a
  `while (len--)` loop are worse.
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
- DataAccess_SCResponse_BssServiceWriteCB (080b9f7c, C in out/wip/pss-mid9): 19 halfwords in the fbus/fbl2c ok arms; the
  original stores the error-zero r2 before the cb load and loads the fbl2c cb into r0. Event-store orders, an `err`
  local, sub-struct params, block-scoped events and `m = ctx->m` placement tried. Repeated rounds of the scripted
  occupy/asm-use/constant-use search get 18 halfwords (out/wip/pss-low-c). The fbl2c callback returns a value (`jsr
  @r0`): `int (*fbl2cCb)` takes it to 17 halfwords (out/wip/pss-low-f); left is the `ctx->error` zero in r1 where the
  original has r2 (and `m` r3). A pinned `err` in r2 (23), occupying r1 around the error load and every a/b/type store
  order with `m = ctx->m` inside or before the test tried.
- DataAccess_Call_ExportVCardCB (080b8900, C in out/wip/pss-mid9): 166 halfwords; ours keeps a cse'd 0xfc base and a
  zero in r9/r11/r12 across the CheckSendVCardBuf call, the original recomputes 0x130 as 0x154-36 with fresh `mov #0`.
  Unsigned kind, a local opp, a switch on response, -fno-cse-follow-jumps and reordering tried.
- fbusl2cTransport_Close (080c19c4, 31 halfwords) and fbusTransport_Close (080c2820, same body at 0x58/0x364/0x8e0): the
  original sets `ret = 4` in a delay slot, then branches over an out-of-line `return 3` block that the failing close
  call jumps back to. Early returns, a single `ret`, nested ifs and a `for (;;)` with breaks all lay it out straight.
  `for (;;)`, `while (1)`, `do while (1)`, `while (state != 99)`, `do while (0)`, a goto layout and the call inside a
  `while` condition do not give the out-of-line `return 3` block after the `bra`.
- fbusl2cTransport_Deinit (080c25cc, 34 halfwords): with a `void *` parameter copied into a zero-initialised local
  after the null test (fbusTransport_Deinit's form) it still reorders its w[16..23] stores. Store orders, an unsigned
  -1 and storing through the parameter tried. One block from a scripted search of occupy and asm-use blocks at every
  statement gets 15 halfwords (out/wip/pss-low-b).
- sml_b64Encode (080d76dc): the original re-reads `in->len`/`in->pos` after the `len <= pos` return and computes the
  copy count as an int `min(len - pos, 3 - cnt)` before narrowing; ours keeps `out` in r8 instead of r9 and does not
  rotate the copy loop. Ternary, int temporary, MIN macro, `while (n)` and `for` loops all tried.
  The draft in out/wip is 157 of 192 halfwords; `break` instead of the early `return 1` (the `return 1` after the
  do-while serves both) gives the original's `bt`/`bra` over the return and an `__asm__ volatile ("" : : "r" (in))`
  at the top brings it to 61 (out/wip/be2.c). Still ours reuses the compare's loaded `len`/`pos` (cse follows the
  taken branch) where the original reloads them, and keeps `in` in r5 where the original copies it to r4; single asm
  uses of every variable at every statement change nothing more.
- Base64_Encode (08104fc4, C in out/wip): 25/164 halfwords, block layout only: the original places the shared
  `return
  4` block of the main and pad loops inside the pad loop and the pad loop's `dst++` in a delay slot before its
  latch;
  it also reloads the spilled `i` before `src` after the EncodeChar call. Pad-loop forms and tail nesting
  don't move
  it. Reading `*src` in each case instead of a `c` local and a `char *q = dst++` copy fixed the rest.
  `goto fail` to a `fail: return 4;` kept in any one of the four places (so the others merge into that block) is
  worse (59-83), and single asm uses of every variable at every statement give nothing below 25.
- Utf8_ToUtf16 (08106758, 4 halfwords, C in out/wip/Utf8_ToUtf16-4.c): with the surrogate parts in locals (`w = (cp & 0x1f0000)
  >> 16; t = ((w - 1) & 15) << 6; x = (cp >> 10) & 63; y = cp & 0x3ff; hi = t + x + 0xd800; lo = y + 0xdc00`, in that
  order) and an `__asm__ volatile ("" : : "r" (dst))` before `hi`, only the `tst r10,r10` of the surrogate `dst == 0`
  test sits after `shlr2`/`and #63`/`add` where the original issues it after `shlr8`. Other asm positions and
  variables, pairs of asm uses, swapped `dst` arms and expression forms of `hi`/`lo` tried.
- bin2hex (081201ec, matches alone in out/wip/bin2hex_alone.c) with hex2bin (08120246): the object is 90 bytes, so
  bin2hex alone as a C object makes the whole binary differ (the 90-byte object probably gets 4-byte padding); it has to
  land together with hex2bin. hex2bin (C in out/wip/h2b2.c, 70 of 90 halfwords) is closer than the helper form: with
  the nibble as a macro and no `n` pointer there is no frame, the layout matches, and what is left is the original
  extending the nibble once after the join (`extu.b` in the delay slot after the `src == 0` test, hi/lo in r2/r1)
  while ours extends in each arm and keeps constants in other registers (r10/r9/r8/r0/r6/r7 against r9/r8/r0/r6/r7/r3).
  `int`/`unsigned` temporaries and `hi`/`lo`/`c` types tried (62 at best).
- RcssMsgReceive_PowerState (08108710, 2 halfwords, C in out/wip/pss-rcss): the original stores `old310` (frame @12)
  and then the `old308` spill (@24) before loading the first RcssEnum_ToValue table address into r4; ours loads the
  table first and stores @24 before @12. The C reads `old308` before `old310` (the other order rotates
  r8/r9/r10 for 20 diffs), declares `ok` first (frame @16), `flag` (@20) after the pointers, and needs `goto out` for the
  early `ok == 0` exit. Permutations of the five read/assign statements, declaration orders, a memory-clobber asm
  and the diagnostic reference asm (s, msg, ok, flag, old, power, `&s->grc->data` and its fields) at every statement,
  singly and in pairs, don't change it.
- RcssMsgReceive_SmsReadStorages (081098f8, C in out/wip/pss-rcss): 22 of 304 halfwords off, only the third
  GetNextFV4Name block: the original loads the call address into r0 for total_list (cse did not carry r11 past the
  second error block, and its `if (s != 0)` check survives) and the early exit is `bf; bra; mov #0,r0` instead of a
  filled delay slot. The loop body matches with the order storage, used, `next = usedL->next`, `usedL = next`, total,
  `totalL = totalL->next`, `i++` (`(usedL != 0) & (i < 3)` as the while test, unsigned `i`, `storage` and `flag`
  declared first). Error block shapes (`ok = 0` before/after, `if (s != 0)` in any block), `do {} while (0)` around
  any block, exit forms (`return 0` vs `goto out`, tails), `-fno-cse-*` and the reference asm don't change it.
- RcssMsgReceive_AbProfileGetInfo (0810cff8, C in out/wip/pss-rcss): 270 of 646 halfwords off, the body matches
  and only registers differ: the original gives the cse'd `&imeiL` frame address r11, `s` r12 and `ok` r13; ours has
  `s` r11, `ok` r12, `&imeiL` r13. The diagnostic reference asm on `&imeiL`, `&profileL`, `s` and `ok` at every
  statement (pairs too) and `ok` declared first don't change it; a pointer loop is worse.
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
- 081294f4 (~2680 bytes): not started.
- 0812b470 (4528 bytes), 0812c620 (~13 KB), 0812f964 (2644 bytes): not started.
- From an interrupted wave, C drafts in out/wip with no notes yet: sPhone_GetWriteError, ReadPhonebookEntryCallback.
- sPCtrl_GetInstanceNames (0813f394, C in out/wip): far off; the original spills the two stack arguments into frame
  slots (frame 228 vs 220) and swaps err/context in r12/r10. Logic is complete.
- PhoneCtrl_Init (0813f644, ~3.1 KB): not started.
- sPhone_ProcessNADPower (0813c9e4, C in out/wip, GetNADIODump and ProcessEvent inlined): EventMgr_Send argument
  scheduling in the OFF branch and r10/r11 swapped in the IODump part; FUN_0804855c named Timer_Stop is a guess.
- 0813ce14 (~5.3 KB): not started.
- sPCtrl_Connect (08141828, 3612 bytes): not started.
- PCtrl SysCall `*_Call` parked on scheduling (C in out/wip): SimServiceOpen_Call (081462fc, 2 halfwords; keep-alives
  for pInstData/pPhone fix allocation but block the `add #68,r14` delay-slot fill), PhoneConnected_Event (08146a58,
  `add #124,r5` in place where the original copies first).
- PCtrl_BssHfpRemoteFeaturesGet_Call (0814910c, C in out/wip/smsat/rf4.c, 37 halfwords): the frame (56) and the entry copy of
  the 5th argument are reproduced by one address-taken local struct `{ req; void *arg5; int ret; } l` with `&l.req`
  passed (WHOLE-BINARY.md, section 8); sPCtrl_GetInstanceNames likely needs the same. Left: `pVersion`/`pData` take
  r11/r10 where the original has r10/r11 (store orders of the six field assignments, all 720, don't fix it); the
  original keeps `&sc` in r12 (`mov r14,r12; add #16,r12`) and takes `&req` as `mov r14,r4; add #40,r4`, ours forms
  `mov #40,r4; add r14,r4`; `ret = 0` is a `mov #0,r1` in the `bt.s` delay slot, an `if (r == 0)` chain gives it, a
  `switch (r) case 0` reuses r0.
- sNetAccess_GetStatCallback (0814e734, C in out/wip): the original has an 8-entry byte jump table and three separate
  NADStatusToString call blocks; ours has no table or merges the blocks. Case labels, distinct bodies, inline helper
  tried.
- sNetAccess_SendVersionResponse (0814ec28, C in out/wip): register allocation only (`err` r12 vs r9, function
  addresses shifted); pinning `err` to r9 breaks the shared zero.
- 0814c194 (1668 bytes): not started.
- AT parser (C in out/wip): AT_ArgsAppend (08158244, 11 halfwords) with `a == 0`/`a->buf == 0` as separate else-if
  arms and the `pos + 16 > size` failure first: `more` and `len` swap r11/r12; declaration orders, `more` types and a
  `len` copy don't move them. A diagnostic `asm volatile` use of `len` at the top of the loop gets `len` to r10 and 10
  halfwords left (original: ret r10, len r11, more r12; the use lifts `len` over `ret`), a second use on `ret` in 38..70
  places and `break` for `more = 0` don't fix it. AT_ParamString (08158330) copies its stack argument `outlen` into a frame slot (try an address-taken local struct, WHOLE-BINARY.md section 8). AT_Parse (08157908) has a `negc id; cmp/eq #1` loop test. AT_ParseParam (08157a40) is a
  first draft (frame 16 vs 12); 08157e34 is its near-duplicate, not started. 08156f60 (2084 bytes) not started.
- sNetAccess_RecvSermuxPorts (08151234, C in out/wip): 3 instructions of scheduling in the descriptor fill (`q`
  reload early and `x->link.prev` before `x->port`; one or the other, not both). The draft behind that count is lost;
  the rebuild in out/wip/smsat/rs8.c (107 halfwords) has the frame right (24 bytes, `i`, `port`, `&queue` in slots 12/16/20
  from one local struct with the `MsgQueueStatus`) but allocates the port pointer and `rxq` pointer (r12/r13 in the
  original, swapped here) and the `rb` pointer (r10) differently; declaration orders of the pointers don't change it.
- sNetAccess_WriteCallback (08150bb0, 1248 bytes, C in out/wip): partial; frame-init zeros and `ret = 1` tails split
  between r0 and r1 where the original uses r0 throughout, which also stops its crossjumping.
- Not started: 0814f688 (4956 bytes), sNetAccess_ProcessThread (08151344, 1768 bytes), 08151cb4 (~10 KB).
- GPhoneSrv_SyncLines (0815bbd8, ~1512 bytes): not started.
- SmsPdu_EncodeDeliver (08159848) and SmsPdu_InitString (08159bcc, first draft), C in out/wip: the original keeps
  copies of the PDU index (`mov r3,r2`) before storing `idx[4]`/`addrIdx` and adds `(len + 1) >> 1` to the saved
  index; GCC folds ours into constant offsets on one pseudo.
- SmsPdu_DecodeAddress (0815a568, C in out/wip/smsat/SmsPdu_DecodeAddress.c, ~115 halfwords): the BCD digit loop; the
  original keeps the nibbles in frame slots (16-byte frame: pointer 4, loop counter 8, low nibble 12, high nibble 1),
  stores the low one into slot 0 only after the loop, reloads the converter address each iteration and indexes `out`
  with the separate `idx` (`out[idx]`, `out[idx + 1]`, `idx += 2`). The `toa` switch needs `int t` (signed `cmp/gt`).
  volatile `lo`/`hi` and a `nib[2]` array tried.
- SmsPdu_Pack7bit (0815a908, C in out/wip/smsat/p7swapB.c, 2 halfwords): only the loop-entry `mov r4,r0` (`i` copied from
  the zero in r4) against `mov #0,r0`, which also moves the skip branch from 0x815a982 to 0x815a980. What got the rest:
  `i == len - 1 && bits != 0` (swapped), `unsigned char b = acc;` before each test (gives `extu.b r7,r1`), the
  `bits != 0 { ... n < max ... } else bits = 7` orientation (blocks in the original's order), declaration order
  `i n acc bits rc`, and one `asm volatile` use of `bits` at the top of the loop. `i = rc`, `i = n/acc/bits`, `rc = i = 0`,
  `i = rc; return i`, early `return` forms, `int`/`long` index, while form and a do-while with `if (len != 0)` don't.
- SIMClient_callback (0815ebe8, C in out/wip/pss-low-f, 15 halfwords with `asm volatile ("" : : "r" (c));` after
  `m.c = 0;`, which gives the original's r8/r9; 18 without): the original copies `ev` to r9
  before the null test and tests the copy (and reads every field from r9), and copies `c` to r8 in the range test's
  delay slot; ours tests r4 and reads r4. Pinning either or both (the pins leave r4 uses), a `void *` parameter, local copies of either, `if (ev != 0)`
  around the body, `default` first, an unsigned switch, a per-case callback and `asm` uses of `c` around the call tried.
  So did a comma form, a flag and wrapper shapes.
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
- SAP_callback (081d3740, 159 halfwords) on its inlined sap_handle* helpers: the original keeps `inst` and
  sap_prepareStoreData's `fail` in stack slots (36-byte frame, ours 32). The file-flag sweep (cse path length 1-30,
  `-fno-cse-*`, `-fno-crossjumping`, `-fno-if-conversion2`) doesn't help. Retry 2: `switch ((unsigned int)ev->arg)`
  fixes a `cmp/gt` and the disconnect case's two terminateCalls (with the `pending[4]` test) belong at the top of its
  inline helper, where the original copies `inst` to r8 and keeps `key_error` in r13: 132 (out/wip/SAP_callback.c). Left
  is the data-received case's frame (`inst` stored at @16).
- audiopp_cvc_callback (081d4d58, 153 halfwords) on its byte-accumulate loop: the original strength-reduces the shift to
  a register stepping by -8 after a `bytes != 0` guard and counts with `dt`; no source form tried reproduces both. The
  file-flag sweep (cse path length 1-30, `-fno-cse-*`, `-fno-crossjumping`, `-fno-if-conversion2`) doesn't help. Retry
  2: `n = p->bytes; for (i = 0; i < n; i++) value |= data[p->offsets[i]] << ((p->bytes - i - 1) * 8);`
  (out/wip/audiopp_cvc_callback-n.c) gives the preheader shift, the -8 step and the `dt` count: 146. Left at the loop
  entry: ours tests `cmp/hs` against `value`'s zero register, the original `tst` on `bytes` with the zero set in the
  delay slot; `value` initialised later, `!=` loops, an explicit guard, do/while and `int`/`unsigned` counters don't
  change it.
- AUDIOPP_Init (081d3e24, 216 halfwords, first draft): the original spills the free-instance `id` (16-byte frame, ours
  12). The file-flag sweep (cse path length 1-30, `-fno-cse-*`, `-fno-crossjumping`, `-fno-if-conversion2`) doesn't
  help.
- btlink_hciEvent (081d5074, C in out/wip/btlink_hciEvent.c): all cases line up except case 1, where the original
  rematerialises the zero for the switch default (`mov #0,r1`) and ours keeps one zero register, a 2-byte shift that
  runs through the rest. A `status` local, `msg.type = 0` in the then-arm, the reason switch as if/else or `?:`, and an
  empty asm in the default don't change it. With one constant per reason case (`case 4: msg.arg.i = 4; break; case 19:
  msg.arg.i = 19;`) the jump table and most cases line up: 127 of 402. Left: case 1's status test and zero register
  (`bf.s; mov #0,r1` in the original), and later a `movt r1` zero (a stored comparison cse resolved to false, as in
  btlink_init) where ours has `mov #0,r1`.
- btlink_init (081d53c8) clears two table slots with a zero made by `clrt; movt` and stores through `add #60` / `add
  #16` pointer steps; no plain C store tried gives either. `clrt; movt` is a stored comparison cse resolved to false (`=
  arg == 0` gives `movt` of the live T); loops, a reset inline with `T *const` params and pointer-variable stores don't
  give the `add #60`/`add #16` steps (40-52 halfwords).
- btlink_devctl (081d5550, 232 halfwords, first draft): frame matches with four function-scope message structs
  (block-scope ones share a slot), `ret` lands in r11 not r9. An `__asm__ volatile ("" : : "r" (ret))` after each
  statement: 215 at best.
- btlink_infoOpen (081d5a80, 20 halfwords): registers match with the listener fill in an inline taking `cb`; only the
  order of the close and fill arms after the search differs. Inverted `l != 0` tests in the caller, the fill moved into
  the caller, and `if (i == 2) return 0`-style exits in the inline are further off. The listener search alone as the
  inline (no `cb`, fill in the caller after `if (l == 0) { close; return 0; }`) gives the original's block order but
  loses the `mov r8,r7` copy of `cb` (53); an inline doing the close too copies `dev` as well (57). Helper endings
  (`return 0`, `goto`, `if (l)` fill) with plain or `const` `cb` all stay at 20 or worse. Retry: an inline taking `dev`
  and `cb` that also stores `dev->chan` (returning `dev` or a flag, with the close inside or in the caller) copies `dev`
  too: 56-58. Retry 2: inline exits `if (l == 0) return 0/l`, `goto out`, `if (l) fill` and an empty then-arm
  against four caller shapes (`!= 0` nest, `dev = 0` join), `const` `cb`, and the flag sweep: 20 at best
  (`-fno-thread-jumps` 38).
- bt_genPin (081d5fdc, 55 halfwords): the PIN loop sets `i = 0` in the prologue and its entry test compares a fresh
  constant 0 with `len`; ours tests `i`. `for`, `while`, guarded `do`/`while`, a goto loop and `tmp[n - 1]` index forms
  (separate `n`, `(int)` cast) with `i` set at the declaration or before the loop: 54-59. `n = strlen(tmp) - 1; buf[i] =
  tmp[n];` with `int`/`unsigned`/`u8`/`u16` `n`, `(tmp - 1)[len]` and `n[-1]` forms: 55-58.
- oppserver_reject (081e2c70): an inlined send helper; the original keeps the helper's `address` in the caller's
  register and its `ok` in r10, ours copies `address` into r4 and reuses r8. The parse call returns a 6-byte struct in
  memory (result pointer in r2) that is never used. `const` qualifiers on the inline's `self`/`address` parameters
  change nothing (92 of 194).
- obex_serverFill (081e5130): each `min(len, max)` keeps the raw value, compares its `extu.w` and widens again into the
  count (`extu.w r2,r1; cmp/hi; mov r9,r2; extu.w r2,r9`); u16/u32 temporaries, casts, an inline min and a u8 copy all
  fold the extensions. Also `o`/`dst`/`max` take r11/r10/r9. Retry: the min is an inline `unsigned short min16(unsigned
  short a, unsigned short b) { if (a > b) a = b; return a; }` with `int n, t`: 33 halfwords (from 138). Left: `max`/`n`
  swapped (r9/r8 in the original) and the original tests the raw byte before `extu.b`; `?:` bodies, `short`/`int`
  parameter types and 32 declaration type/order pairs don't change it. Retry 2: 8 halfwords. The second and third
  mins assign `max = min16(o->f228, max)` (the result lives in `max`'s r9), `min16(short a, unsigned short b)` with
  `(unsigned short)a > b` keeps the raw `mov.w` in `a` and compares a separate `extu.w`, and an `__asm__ volatile` use
  of `max` after `o->f22a = 0` puts `max`/`n` in r9/r8. Left: `a = b` sign-extends (`exts.w r9`, the original `mov
  r9,rN`), and the first min tests the `extu.b`'d byte where the original tests the raw one; `int`/`unsigned` `a`
  drops the `extu.w`s altogether and a `char` `t` or `(short)` field casts reorder the arm.
- sppch_sdpParse (081e88c8): the 0x111e/0x111f retry reproduces the stack copy of the first result, but the original
  keeps `ret = 1` live in r13 and loads the stack copy into r2, so both paths cross-jump at the length compare; ours
  loads it into r0 and merges only after the first store.
- sppch_open (081e9144): code and stack frame match; only the callee-saved registers are permuted (original r9
  `&ch[0].f1a8`, r10 `sppch`, r11 ret, r12 the 0x288 stride; ours r11, r9, r12, r10). Empty asm uses of `ret`, `idx`,
  `dev` or `param` at any statement don't fix the permutation. `ret` pinned to r11 (86 off, 2 bytes shorter) and a
  plain or r10-pinned `&sppch` base pointer (74-112) are worse.
  Retry: `--param max-cse-path-length=2` puts `ret` in r11 and the stride in r12 as in the original (60 of 142,
  first diff at the f1a8 base); left are `&sppch`/the `f1a8` base in r9/r10 (original r10/r9) and `&f1a4`, which the
  original derives as `f1a8` base - 4 where ours loads a literal. `(char *)&f1a4 + 4`, `f1a8 - 4` and store orders
  don't change it.
- bt_connAdd (081eb924): with `g = &bt_glob` for the `cfgB` path and `nconn` as a `bt_glob` field the shape matches,
  but the loop invariants land in other registers and the `flags = 9` store does not reuse the loop bound register.
  Retry: `int`/`unsigned` index (80 of 120), `unsigned char` index, an `i = bt_connFind(h)` copy and a `do`/`while`
  loop; `-fno-loop-optimize` with an `int` index is 63 of 122, not closer in shape.
  Retry 2 (draft in out/wip/bt_connAdd.c, 49 of 122): `-fno-rerun-loop-opt` is 62; with the type test as
  `switch (type) { case 0: case 2: flags = 9; }` it gets the original's invariant registers (r4 `bt_glob`, r5 `nconn`,
  r6 28, r7 0x2300) but branches per case where the original has `movt`/`or`, and neither hoists the 9 into r9 for
  both the loop bound and the store. A local `n = 9` (any type) for both, `i <= 9`, `flags |= 8` and separate
  `else if`s don't; the h/`bt_glob` registers (r11/r10, ours r10/r11) stay swapped.
- bt_hciEventIn (081ea838, C in out/wip/rp2-btcore with its btstack.h diff naming `aclMtu`/`scoMtu`/`bufCmd`/`f241e`,
  86 of 386 aligned lines): HCI event dispatch. Case order 19, 3/44, 5, 15 (`q++`, falling into) 14, 16/26, 0xff; the
  completed-packets loop as `for (j = 0; j < n; j++)` over `q + j * 4` (loop.c makes the `dt` counter and pointer);
  the Read Buffer Size reply as a helper with an `if (*r == 0) { ... } else kick` body; the tail's event struct in a
  one-member union (keeps the `len` spill reload behind its stores) and `params = q - (ev == 15)`. Left: `q`/`ev`
  in r10/r11 (original r11/r12); cse keeps the 0xc33 opcode in r13 for the later `bt_coreQueue(0xc33, ...)`
  (`--param max-cse-path-length=3` stops it, 93) and folds the helper's `r + 4` into `q + 7` where the original keeps
  `r = q + 3` in r13 and computes `&bt_glob.aclMtu` before the call (a `g = &bt_glob` pointer, `T *const` and a
  `(q, r)` helper don't change it). The flag sweep is no closer.
- bt_hciReqFind (081ec3c4): the inlined request compare keeps its result in r0 and loads both type bytes before
  extending them; ours keeps the result in r2, if-converts `a->f28 == b->f28` to `movt` and orders the cases
  differently.
  Retry (draft in out/wip/bt_hciReqFind.c, 67 of 86): a static match helper with explicit returns and case 17/38
  before case 26 gets the dispatch and block layout; left are `r`/`list` in r10/r9 (original r9/r10), the result in
  r1 (original r0) and a copy of `r` used for case 26 where the original uses `r` itself and copies it only into r4
  for bt_memeq. An inline bt_memeq helper, `const` parameters, `inline` and one `||` type test don't change it.
- bt_hciInitSeq (081ed110): the original zeroes two frame words at entry from two separate `mov #0` registers and
  saves r10 for case 8; ours shares one zero and reuses it for later byte stores. Cases 2-4 share one `mov #0,r5`
  tail, and case 8's `cur` base differs. A separate initialised local and `a = b = 0` did not help.
- bt_scoConnect (081f2428, C in out/wip/pss-bt2, 9 halfwords): the loop reads `s = *ps` once before it (`s->st`,
  `s->custom`) and `__asm__ volatile ("" : : "r" (s));` before the `bt_scoAlloc` call gets the rest of the layout.
  Left: the original loads `*ps` through the callee-saved copy (`@r10`, ours `@r4`) and keeps `s` in r2 with
  `&s->st` in r3 (ours swapped). A separate pointer for the loop, `-fno-cse-*` flags and a second asm sweep
  (every statement, every local, use and `+r`) did not change it.
  Retry: `l == bt_scos[j].lnk` fixes the `cmp/eq` operand order (9 halfwords). Separate/`||`/negated forms of the
  entry test, `s = *ps` inside the loop, a `"+r"` asm on `ps` before the load (loads through r9 but swaps `l`/`ps`),
  the cse path lengths and single `-fno-*` flags don't fix the `@r4` load or the r2/r3 swap.
  Retry 2: `-fno-cprop-registers` (16) shows the `@r4` is cprop_hardreg following the single-predecessor chain from
  the entry; the original's load block was not chained. An asm clobber of r4 around the load, `T *const`
  parameters, a separate loop pointer with the asm use on either (83+) and `-fno-rerun-*` are no closer.
- bt_scoAdd (081f2568, C in out/wip/pss-bt2, 35 halfwords): the counting loop shape of bt_scoConnect; an asm use of
  `other` after the loop gets the frame and call layout right. Left: global alloc ranks `pktType` first (ours r8,
  original r13: `l` r11, `ps` r12, the zero `(other == 1) & same` r8 that `parm.retrans = 0` reuses), `same`/`other`
  one register off, and the `scoVoice` read: the original is `mov.w 0x1c0,r0; mov.l bt_glob,r1; @(r0,r1)`, ours a
  `bt_glob+0x1c0` literal (a laundered `g` base made the first divergence worse).
  Retry: an asm use of `other` or `same` after every other statement is worse; the volatile asm also flushes cse, so
  `bt_featTest`'s address is reloaded where the original keeps it in r10 from the first call. `s->lnk == l` and the
  flag sweep don't help.
- bt_dlcAlloc (081f729c, C in out/wip/pss-bt2, 54 of 180 halfwords): the slot search matches with `goto dup` to a
  `dup: ret = 5; goto chk;` block placed after the sorted-insert loop inside an `if (0) { }` (`chk:` labels the
  `if (ret == 0)`), and the insert loop as `q = head->next; while (q != head) { if (q->next == head) break; if
  (!(prio > ...)) break; q = q->next; }` with the head written out as `&bt_glob.mux[m].dlcList` each time (an `h`
  local is computed early, 101). Left: ours spills the head to the frame (`add #-8`) where the original keeps it in
  r7, and enters the loop at the compare instead of at the `q->next` test. `while ((nx = q->next) != h)`, `&&` loop
  tests, a block-local `h` and the walk as an inline helper with `struct dl *const h` are 59-106.
- bt_muxTxNext (081f76a4, C in out/wip/pss-bt2, 84 of 198 halfwords): round-robin over the mux DLC list. The loop
  matches with the empty-queue test written in the `while` condition (`while (txq empty || !ready(m))`, threaded
  straight to the advance) and the rest of the readiness test as a static inline that returns a materialised flag
  (`if (x) return 1; return 0;` for the credit check, `?:` for the 0x10 bit); an `__asm__ volatile ("" : : "r" (m))`
  before the `dl_pop` puts `m` in r10. Left: after the loop the original computes `&bt_glob.mux[m].f104` once into
  r11 before the state tests and reloads `*r11` after the calls, and its two failure tests share the `flags &= ~8`
  tail; ours indexes `@(r0,base)` and recomputes the base after `dl_pop`. A `struct dl **cur` local, the after-loop
  expressions without `d`/`c` and the asm elsewhere are 90-128.
- bt_chCreditSend (081f74bc): over 200 lines. The original zeroes r10 in the prologue and keeps it for the frame's
  `credits = 0` store far below, holds `&c->f51`/`&c->f52` in r11/r12 and indexes the DLC flags as `@(r0 = 0xf0b8,
  &bt_glob + (m * 118 + j) * 16)`; a zero-initialised local and a single flags load did not reproduce that plan.
  `-fno-optimize-sibling-calls` gives 188 of 195; the other flag sets (cse path lengths 1-30 too) do nothing.
- sdp_deCheck (081fa3d0, C in out/wip/sdp_deCheck.c, 32 of 152 halfwords): `p += hl` in the container loop puts `p`
  in r9; `if (c) goto yes; goto no;` with shared `yes`/`no` returns keeps the nil/UUID/text tests branchy (plain
  `return 1/0` pairs become `movt`/`subc` store-flags; the original has none). Left: the original returns straight
  into the epilogue with `r0` in delay slots (`bt.s; mov #0,r0; bra; mov #1,r0`) and gives the loop's `return 0`
  its own `mov #0,r0; bra; add #4,r14` block; ours routes through the label blocks. Return types char/short, label
  orders, `goto` for each of the loop and length exits, a `ret` variable and `-fno-if-conversion` don't fix it.
  Retry 2: plain returns with `-fno-if-conversion` (143), `goto no` for the loop's `return 0`, `yes`/`no` label order
  (33) don't separate the loop's `return 0` block.
- sdp_reqValid (081fa680): first draft at 212 lines. `p`/`len` sit in r10/r11 (ours swaps them), the failure exits
  share one `bra; mov #0,r0` block, and the original stores the attribute byte count into the same stack slot as the
  data-element header length. Draft in out/wip/sdp_reqValid.c; the cse flags reach 196 of its halfwords at best.
- bt_muxSend (081f6a28): header written backwards with `((u8 *)f)[57 - n--]`, the original keeps `m` in r11, `dlci` in
  r9 and the frame in r10 where ours swaps them (r10/r11/r9), and its block layout differs after the length bytes.
  Declaration orders, `n` as ternary or `(len > 127) + 3`, and a `void *` frame parameter did not change it;
  `-fno-cse-follow-jumps -fno-cse-skip-blocks` is 149 of 196 and still has the register swap. The original's address
  and control bytes are if/else arms each storing `[57 - n--]` with `dlci` shifted in place (`shll2 r9` per arm, `or`
  at the join); written that way (also `dlci = dlci << 2 | 3`) it is 167 plain, the swap unchanged.
- bt_ldevAdd (081ef818): the original places the three free-list pops (`dl_removeHead(&bt_ldevFree)`) side by side
  after the first one, each branching back to its pass; ours keeps them inside the two reclaim loops. Also has the
  bt_ldevRemove event-store order difference. `f28`/`f2c` in the draft are `rank.next`/`rank.prev`.
  Retry: draft compiles again with `rank.next`/`rank.prev` (131 of 170); `nothrow` on the earlier callees and the
  flag sweep don't change it.
- bt_lnkReqDrop (081eed44): 38-case switch. The original saves r9 but never uses it and shares one `return 0` block;
  compare cases return through `bt.s`/`bra` pairs. An `int ret = 1` returned everywhere saves r9 but keeps it live;
  plain `return 1` drops the r9 save; a `ret` set per case uses it.
  Retry: `nothrow` on the earlier callees and the flag sweep (`-fno-if-conversion2` 146 of 198) don't change it.
- btl2p_create (0820d1c4): the free-slot search as a static helper gives the right blocks, but the return code lands
  in r2 instead of r1 and the stores through the reloaded `*pp` schedule after the event pointer's load. `ret` pinned
  to r1 is 44 off (C in out/wip/btl2p_create.c is 24). Without a `ret` variable (plain `return 3/4/0` at each exit,
  nested early returns) the return code is r1 and 16 halfwords are left: p lands in r2 with p+124 in r1 where the
  original has p r1 and p+124 r7; statement order permutations and asm uses don't move it. Not moved either: all
  720 orders of the field stores, `(*pp)->` for every store, an init helper with `*const` parameters,
  `-fno-strict-aliasing` (the original keeps source order, ours reorders; the p+124 add is reload's in ours).
  Retry 2 (draft now in out/wip/btl2p_create.c, 16 of 86): a separate `ret = 3` per test (`if (pp == 0) ret = 3; else
  if (*pp != 0) ret = 3; else if (cb == 0) ret = 3; else { ... }`) matches the head and puts `ret` in r1; two
  `__asm__ volatile ("" : : "r" (p))` after the `slot` store give p r1 and source store order. Left: the original
  computes p+124 into r7 at the top and the cid address as `mov.w #0xb0,r2; add r2,r1` (reload-like), ours puts p+124
  in r2 after the event store and indexes cid off r0. Every position of the far-field group and of `cid` among the
  stores, asm uses of p/s/cb/ctx/pp after each store and the flag sweep don't move it.
- btio_open (0820dfdc): the original copies `cb` into a second register for the late `s->cb`/`s->ctx` loads and reuses
  the first for the slot; it also places the `s->used = 1` block after the `h_free` exit. Ours keeps one `cb`
  register, and the slot loop as a static helper is further off. With a separate loop pointer and
  `s = p; if (i == 3) s = 0;` the slot loop and the `(i == 3)` mask into r8 match (39 halfwords,
  out/wip/btio_open.c); left are the second `cb` register and the block placement. A `hd = cb` copy, an asm use of
  `cb`, the body as an inline helper (`*const` parameters, `h_alloc()` as its argument), do-while and goto loops and
  the slot search as a mask-returning helper don't give them.
- bt_utf8ToUtf16 (0821281c): the original masks `cp & 0x3ff` before loading the 0xd800 constant and places the shared
  `return 4` after the loop's back edge; ours schedules the mask after the high-surrogate sum and puts the exit first.
  The high surrogate needs signed `int` arithmetic and `* 64` to get the original's `shld`. `lo` computed before `hi`
  and `goto err` to a `return 4` after the loop are 70-80 off. A sweep of the `hi` sum orders, `lo` forms
  (`cp &= 0x3ff` first) and `hi` types (75 variants) leaves the first difference at the mask.
- obapp_unregister (0822346c, C in out/wip/obapp_unregister.c, 3 of 130 halfwords): `-fno-cse-skip-blocks`, the
  failure test first (`if (idx > 6 || ... || e->h[idx] != h) ret = 18; else {...}`) and two `ret` asm uses at `out:`
  (ret/i r8, h r9, e r10 like the original). Left: the `e->h[idx] = 0` store gets the zero in r1 and 0x678 in r2
  (original r2/r1). local-alloc's update_equiv_regs moves both constants before the store, 0x678 first; a `z = 0`
  local, `(void *)0`, an index local, an `hp = e->h` pointer and loop shapes don't swap them.
- obapp_lsnEvent (0822417c): the original keeps `&conn` (0x083d662c) in r11 and derives the peer pointer at 0x083d6624
  from the separately loaded 0x083d6636 (-74, then @(56)); every global layout tried derives one from the other the
  opposite way (needs `f64` in obsrv, kept in out/wip/obapp_lsnEvent.obsrv.h).
- GRemoteCtrl_Process (081079b4, C in out/wip/GRemoteCtrl_Process.c, gremotectrl.h changes in
  out/wip/GRemoteCtrl_Process.gremotectrl.h.diff): the first draft (6 halfwords, out/wip/pss-high10) is lost; the
  rewrite has the right control flow (single `ret` exit, `rx` as `char`, `f92ec` unsigned) but is 157 halfwords
  off, 91 with a block-local `struct GRemoteCtrl *g = grc;` used for every access after the `swdl` test
  (out/wip/GRemoteCtrl_Process-alias.c). What is left there is allocation: the original gives r9 to `grc` and r10
  to the copy (rx, `f92ec`, RxLine link) and reloads 0x8ee8 for each use (r1 for the read argument, r0 for the
  `rx[0]` test and the terminating store), ours keeps 0x8ee8 in r10 across the read call and the copy in r9. Single
  and pair flips of which accesses use `grc` or `g`, the read and the timers as inline helpers, and the retry
  timer's `t = f28; if (t > 0 && (f28 = t - 1) == 0)` with `cfg.f24 = t` are in that draft.
- btio_devWrite (08226c54): 9/230; the draft is lost (out/wip/pss-high10 has no copy), so a retry starts over. Needs both branches as inline
  helpers (the server one's parameter copy is the original's r12), the attr search in a nested inline with an `a =
  rec->attrs` local, and `if (r == 2) return 0; return 1;` for the `subc` tail. Left is the flags test: with
  `d->flags & 1` cse knows the and result is 0 in the client branch and stores it for `sdp.f2e = 0`, which keeps it
  across a call (r8, `mov #1; and`); the original has `and #1,r0; tst` and a fresh `mov #0`. `(d->flags & 1) > 0`
  gives everything but a `cmp/pl`; `== 1`, casts, a `fl` local and a signed-char load don't.
- bt_poolFree (0822788c): the original keeps two copies of `b` (r8/r9) and a separate code path for the `& 2` pool
  with the list/element registers swapped, so the paths don't merge; ours merges them whatever the shape (decompiled
  pointer-preset form, nested else, separate `& 2` block). A `bt_poolPut(q, n)` inline (also `T *const`, taking
  `b`, either argument order) in four if/else/early-return shapes and a pointer-preset with an `& 2` arm stay at 34
  of 56. The original's copy `mov r4,r9` sits before the `& 4` test (delay slot of the `& 8` branch).
  Retry 2: the original's `mov r4,r9` copy is set before the `& 8` test (dbr took it from before the branch), which
  also keeps ce3 from hoisting `q = pool8` into the test block as ours does. Inline helpers over the `& 4`/`& 2` arms
  (with `T *const` parameters, the loaded flags passed in), a `c = b` copy used only in the `& 2` arm (also behind an
  `"+r"` asm) and the cse/crossjumping/ifcvt flags stay at 34 or worse.
- bt_l2pktGet (08229894): 20 halfwords. Using one variable for the free-list walk and the `dl_removeHead` result puts
  it in r0 like the original, and a separate `ret` set at each exit gives the final `mov r2,r0` shape. Still
  different: `q`/`ret` take r2/r1 instead of r1/r2, and ours chains the `len`/`hlen` addresses (`add #12` twice) where
  the original forms `p + 12` and `p + 24` separately and derives `&flags` from `&extra` (`add #-17`). Declaration
  order, a chained `len = hlen = 0`, a direct `&bt_glob.sigq` and all orders of the len/hlen/flags stores after
  `extra` don't fix it. Pinning `q` to r1 (`register struct dl *q __asm__ ("r1")`) fixes the `q`/`ret` swap (8 off);
  the store addresses then need `len`/`hlen` pointers pinned to r7/r3 and a pinned r1 zero to get the `add #-17` flags
  address, which leaves 13 off in sched2 order for every statement order. That draft is
  out/wip/pss-high-r5/bt_l2pktGet_pinned.c, the r1-pinned `q` one out/wip/pss-high-r5/bt_l2pktGet.c. One occupy/asm-use block (any local, r1-r7) after each statement of the
  unpinned draft, and all 120 orders of the stores, get no further than 8. The cause is local-alloc: the original's
  `u16` zero takes r1 and keeps r2 (the `extra` address) free, so reload's move2add derives `flags` from it; ours
  gives the zero r2. Pointer locals for len/hlen/flags in all 72 declaration and store orders (15) and a block-local
  zero (`int`/`unsigned short`/`unsigned`, unpinned or pinned to r1/r2/r3/r7) in all store orders (10) don't fix it.
  Unpinned, `q`/`ret` is a global-alloc priority tie (`ret` 4 refs over 24 insns beats `q` 4 over 28): one
  `__asm__ ("" : : "r" (q))` after the loop's `ret = 0` fixes it without a pin (8 off,
  out/wip/pss-high-r5/bt_l2pktGet_quse.c); `ret = 0` at the declaration gives 17. On top of the `q` use, pointer
  locals for any subset of len/hlen/flags/extra in every address and store order, `extra` first or last, with a
  literal or a `z` zero (1560 variants) stay at 8 or worse.
  Retry 2: the stores in a `static inline` init helper (`T *const` or not, all store orders) stay at 8. `lp = &p->len`
  assigned right after `dl_removeHead`, before the data/extra stores, gives the original's r7 for the len address,
  but with `hp`/`fp` pointer locals in every position and store order (1050 variants) the best is 10; the cse,
  loop, regmove and scheduling flags don't move the unpinned draft below 8.
- bt_l2chCfg (0822891c, C in out/wip/btcore, 70 of 340 halfwords): the configuration events (4 request, 5 response,
  18 done, 23 retry). Case 4 and 5 bodies are static helpers (their parameter copies are the original's spilled `c`
  and the `mov r4,r12` copy for bt_l2discReq), the option writes go through `o = c->opt` (alias set 0, so `c->reg` is
  reloaded). `p = bt_glob.sigPkt + 8` before `n = bt_glob.sigLen - 4` gives case 4's r8/r9 registers, and case 18
  inline in the switch with `c->flags |= 2` gives its `f & 0x30` in r2. Left: a `ret`/`o` register tie, case 5's
  `a & 1` constant in r0 (ours r1, which move2add turns into 0x80) and the `mov r12,r4` schedule, and the
  bt_l2sigSent tail, which ours crossjumps with case 23. Callee return types (void/int for sigSent, confRspSend,
  confReqSend, chDeliver) and three case 23 if/else shapes (48 variants) don't separate the tails.
- bt_scoConnRequest (081f17a0, C in out/wip/btcore, 75 aligned lines): the link search keeps `l` in r2 where the
  original computes it in r0 and reloads it from the frame for bt_os_memeq, which shifts the loop exit and the
  `fail`/`l + 64` registers (r9/r8, original r8/r9); the abort block stores `tmrCb` through the `bt_glob` register
  (`@(r0,r3)`) where the original loads `bt_glob+0x13c`. Loop forms, index types and a `g = &bt_glob` pointer at
  function or block scope don't fix it.
  Retry: `nothrow` on the earlier callees and the flag sweep don't change it.
- bt_sdpSearchReq (081f908c, C in out/wip/btcore, 24 halfwords): the SDP service search request. `n = sdp_deLen(..)
  + hl` with `e = p + n`, `MIN` for the total and the MTU, one `num` for the MTU, the count copy and the reply count,
  and the `recs` list as `(&bt_glob.sdp.recs)->next` match the rest. Left: the continuation count `(num - 1) / 4` keeps
  `shar`/`shar`/`extu.w` in the original, ours combines the shift and zero-extend into `shld 14`/`shlr16` (u16/short/int
  `cnt`, an `int` temporary, casts, `& 0xffff` and `--num` don't stop it); `f` reloads take r1/r2 where the original
  has r0/r2 (declaration orders don't move them). Also ruled out: an `int k` for `(num - 1) / 4`, `int num`, asm uses
  of `cnt`, `(short)` casts and the cse flags (`--param max-cse-path-length` 3+ is the same 24, lower is worse).
  Retry 2: an `int`/`short`/`long` `k` for `(num - 1) / 4` before or after the bt_sdpNextSeq call, `k` also assigned
  to `num`, an asm use of `k`, `(short)` divisor or dividend, inline helpers returning the quotient (int or u16), a
  pointer-out helper and a ternary shift all leave the `shld 14`/`shlr16` (24 at best).
- bt_l2chEvent (08228bd8, C in out/wip/btcore, 196 of 490 halfwords, 53 aligned lines): the L2CAP channel state
  machine, `switch (ev)` with cases 16/17, 21, 1, 6, 22 in that order and `switch (c->st)` as default. The
  wait-for-connect-response state is a static inline (the original's `c` copy in r8) with one `bt_l2chClose(c,
  reason)` for its failures (`short reason`), and the closing state tests `((c->flags >> 13) ^ 1) & 1` (the original's
  `xor #1`). The three outer closes share one `close: bt_l2chClose(c, why)` reached by `goto` (the original's `mov
  r9,r4` close tail), `c->lnk` goes through a block local, and `n = ev.n; if (n == 0) n = 1;` for case 6. Left: sibcall
  tails crossjump differently (the original keeps separate epilogues for `bt_l2confReqSend` and `bt_l2chCfg`), case
  6's `n == 0` path (the original branches to the shared `mov #1,r5`), and the le16 error reason is `exts.w` where the
  original has `extu.w r0,r0` then `extu.w r0,r5` (unsigned/int/char `reason` and `(unsigned short)` casts move it to
  r5 or don't change it). Callee return types (void/int/char), if/else and `?:` forms of `ev.n` don't fix them.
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
- AC75_AbortReq (081695ac, C in out/wip/pss-high-r5): Mds_AbortReq's shape with a third and fourth request (`cur2`
  at 0x74, `cur3` at 0xbe4, per-channel jobs at 0xb9c + ch * 32) gets the USSD path exactly, but the original
  zeroes r10 in the prologue (`fl`, set to `&d->fl` on the USSD path) and passes it as callback and argument on the
  mode != 10 and `cur2` paths, which keeps them apart from the `cur3` copy (zeros from r0); ours merges `cur2` and
  `cur3`. An inline helper per request, three written-out copies and `(void *)fl` arguments are 130-189 off.
- AC75_SetAudioParam (0816ac18, C in out/wip/pss-high-r5): 6 halfwords, the `d+0xfc` pointer setup against the
  argument loads before `jsr GPhoneJob_GetState`: the original loads `e`, then `c` and `d`, and fills the call's slot
  with `mov r11,r4`; ours loads `c` last into the slot. A void return with a sibcall Dispatch, all 5040 orders of
  the seven locals (best `a, p, b, d, e, c, job`), `long` for any subset of the arg fields, `c`/`dd` pinned to
  r12/r13 in all orders with `c` before `dd`, an arg-struct pointer, a `cmd` local, early return, the `*p = 8`
  store moved, and one occupy/asm-use block (r8-r13) after each statement leave it at 6; the 2-argument sibling
  ResetAudioParam matches. An `asm` use of each local after each statement (1-2 copies) and the cse/crossjump/
  sibcall flag grid (`--param max-cse-path-length` 1-50 included) don't change it either.
- AC75_Dial (0816a03c, draft lost): 258/1020 off, structure decoded (0x2e4-byte frame buffer, dial-code switch,
  inlined debug helper at case 28, final status switch). The original keeps a zero variable in frame slot 0x2f0 and
  reloads it for several stores (ours folds it), branches separately on `d == 0 || code == 0`, and builds
  `t->f8 != 0` with `negc`.
- AC75_HandleLine (0816e034, draft lost): structure right; a `static __inline__` response helper taking `ctx = {&p,
  &status}` by value gives the original frame (p@0x368 ... ctx@0x37c, `d` spilled) but registers and the else block
  order are off. `req->code` must be unsigned.
- GsmSia_Create (0817fca4, C in out/wip): keeps the constant 12 in r12. The other drivers' Create matched once the
  `this` parameter was copied into a local (`struct X *h = d;`); here that alone isn't enough.
- Mds_Dial (0817bc08): the original keeps a separate zero in r10 for the `h->f588`/`dbg.a` stores, ours reloads
  `st`'s 0 from its slot; not retried with the matched Dial template (`Iphone_Dial.c`).
- Mds_PbDecodeUcs2Ext (081794c8) and Mds_PbDecodeUcs2 (08179590), C in out/wip: control flow right, registers off.
  The Ext decoder keeps the byte in a QI register (`exts.b` for `< 0`/`== 27`, separate `extu.b` before `& 0x7f`);
  ours folds the extu (4 bytes short). The UCS2 decoder uses three inline helpers for the parameter copies, but
  in/out/len/max sit in other registers and the "80" null check is laid out inverted.
- Psc_ReadParam (08180ad0, C in out/wip/pss-high-r5): 4 halfwords, only the case-4 strcpy address register/scheduling
  (as AC75_GetParam). Case bodies in 4, 16, 20, 21, 22, 3, 9 order with direct `p->u.v` stores; a strcpy pointer
  pinned to r3 with dst/src temps in any order is 2 off at best. Inline copy helpers (void or returning the
  pointer), a `(char *)p + 4` destination and a `__typeof__(strcpy) *` local (function-wide or in the case) stay at 4.
- SieHfp_UrcCpin (08189f54, C in out/wip): the `add #-8,r15` of the SMS-type-1 call sits at the branch site in the
  original (`bf L; add #-8,r15; bra X`), ours schedules it into the call block. `==`/`!=` swaps, a goto to a shared
  call and a `cmds` variable don't move it.
- SieHfp_UrcSdbr (08189d14, C in out/wip): `default: e.type = 0` reuses the known-zero result of
  `GPhoneParse_Char(p, status, '(')` (one more spill slot, two delay slots change); the original loads a fresh
  `mov #0,r1`. Return types, casts, `> 0`, a saved result and an early `e.type = 0` don't fix it.
- Psc_UrcPpbl (081855d4, C in out/wip/pss-high-r5): 16 halfwords, prologue order only: the original loads the memset
  address into r9 before computing and spilling `slot = d+0x94`, and stores the spill after the `cs[0]` byte. The
  `slot` assignment at every position before the `(` parse (plain or through a block-local) is 16 or worse (after
  `pcs[0] = ...` `slot` takes r10 and `pcs` spills), a `__typeof__(memset) *` local changes nothing, and one
  occupy/asm-use block search (r0-r2, r8-r10) gets 14 (`Psc_UrcPpbl_occ.c`).
- Psc_SendMsg (08186a24, C in out/wip/pss-high-r5): 5 halfwords, the scheduling of the mux-path header stores only:
  the original computes `q = f + 2` before `len + 2` and stores `f[1]` after `tst len`; ours stores `f[1]` first.
  Needed so far: a separate `send = 1; break;` per case, one `q` for `f + 2` (mux path) and `f + 4` (the sequence
  byte) pinned to r8. All six orders of the three stores, `q` set first or through `q++`/`q[-1]`, `2 + len`, an
  `int len`, a `+r` asm on `f` and the occupy/asm-use block search (f, q, len, d over r1-r3, r8) leave it at 5 or worse.
- Psc frame dispatcher 08185ec8 (2.2 KB), 08186c68, 08186d7c, 08186f6c, 081874d8 (Psc create): not attempted.
- SieHfp_InitSeqDone (081883c8, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_UrcCpin. Needed so far: `while (cmds[i] && strncmp(cmds[i], s_cnmi, 7) != 0) i++;`, an int-declared
  GPhoneInd_QueryCIND and an unsigned `type`.
- SieHfp_AbortReq (08188bac, C in out/wip/pss-fam1): 75/134 off. A `static __inline__` helper taken twice (job
  0x2d0 and 0x354) gets the prologue and registers; the hidden zero (r10) feeds only the first copy's
  GPhoneJob_Start, the second's zeros come from r0. The original shares that GPhoneJob_Start call between
  the copies (the first branches into the second after its stack stores), ours keeps two.
- Hfp15_InitSeqDone (0818b5c4, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_InitSeqDone and SieHfp_UrcCpin.
- MotHfp15_UrcClcc (081949c8, C in out/wip/pss-high-r6): 10 halfwords, r8/r9 swapped for the cse'd `&type`
  (frame + 0x15c) and `&id` (+0x148) after the switch. Global priority `floor_log2(refs) * refs / live_length`:
  `&type` 6 refs over 54 insns (0.222) narrowly beats `&id` 7 over 64 (0.219) and takes r8; one more insn in the
  `&type` range or one fewer in the `&id` range would flip it. `&dir` is a cse'd address spilled to +0x178 (no
  pointer variable), `name` is cleared through `char *pn`. Operand orders of the `type == 0x80 || pnumber == 0`
  test, `?:` for AttrA, `none` variants, `int type`, asm uses of `id` and an r8 occupy block don't flip it.
- MotHfp15_Poll (08193400, 1.5 KB): not attempted.
- Hfp10Clcc_Poll (08196ac0, C in out/wip/pss-high-r6): 8 halfwords: the `ret`/`flag` frame stores (and `mov #100`)
  come after the `h->pollCpas = 1` store in the original, before it in ours, in three branches. The `.sched2` dump
  shows ours dual-issues the spill-slot store with the `or #4`; in the original the frame stores wait for the
  `h` store, i.e. depend on it, which neither spill slots nor fixed scalars do (`(void)&ret`, flags in a union
  don't change it; a local struct for the frame counters moves the whole layout). Needed so far: unsigned
  counters, separate `in`/`out` flags zeroed before the GetState call, `void` FUN_081a2554/FUN_081a289c,
  `SetLine(.., empty, 0, empty)`, `(unsigned int)c5 > 1`, `(state != 0) & !checked` and `calls = 0; lines = 0;`.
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
- sppch_init (081e81ac, C in out/wip/pss-high10 with its sppch.h diff): 166/266, structure right (`ret = 11; goto
  out`, a shared `fail: ret = 1`, `dl_init` inline, an `rf` pointer for the two zeroed words). Left is the channel
  loop's allocation: ours keeps `&sppch` in a callee-saved register that cse shares with the code after the loop,
  so the rfEvent address is rematerialised; the original loads `&sppch` into the base register (`add r4,r8`), keeps
  rfEvent in r12 and reloads `&sppch` after the loop. A `c` pointer, `break` with a test after the loop, an inline
  loop helper, a function-pointer local and do/while don't fix it.
  The out/wip/pss-high10 draft is gone.
- OPPCLIENT_callConnectCb (081c7194): ours spills `ret` (frame 72, not 68); the original keeps `ret` in r13 and spills
  `value` and `sent` at 60/64. Separate `else if`s and an `||` condition don't change it. Now 100 halfwords
  (out/wip/OPPCLIENT_callConnectCb.c): two `asm` uses of `ret` and one of `req` give the frame and registers,
  getFreeInstance has an `if (m == 0) return 0;` early return and a `m->count > i + 1` loop. Left: the io == 0 failure
  stores `inst->buf = 0` from the reloaded io (r8) where the original uses `sent` (r11), so ours crossjumps it into the
  connect failure. Retry 2: `nothrow` on each prototype in `oppclient.h` doesn't change the 100.
- callFbusReadAbortCb (081c9c38): CSE keeps the checkGcfHeaderContent zero in r13, and the `value`/`ret` register roles
  differ. Dropping the fail-path `value` assignment makes it worse. The out/wip draft no longer compiles against
  `bssfbus.h` (no `readCall` member).
- DA_vcExport_Encode_strcat (080be534, C in out/wip): the original spills `ret` and `max` to frame slots and saves
  r12/r13 without using them. `volatile` ret/max gives the frame but not the r12/r13 saves, and swaps dst/src.
- AppleIphone 0819c6cc (GetJobDelay/Poll shape, 600 bytes) and AppleIphone_UrcClcc (0819d840, 924 bytes) are far
  from the sibling drivers' C.
- GPhoneCpin_Start (081a30a0, C in out/wip/pss-high, 71 halfwords): the prologue zero for `c->cmd[0]` is the hidden
  zero (`int z = 0; __asm__ ("" : "+r" (z));`) pinned to r10, with `mode` pinned to r11 (GPhoneDtmf_Send, in C, needed
  only the hidden zero, a `goto` to put the status-4 dispatch before the send path and a `union { char *arg; int i; }`
  request field so the `arg` load stays behind the `idx` store). Left: the `req->arg` load is scheduled before the
  frame setup, and the original keeps `c + 88` in r9 for the sprintf argument; a `cmd` pointer local gets r9 but drops
  the `mov r8,r5` in the mode-1 `bf.s` slot (90).
- BssGap_CallLinkPolicySetCB (081acb20, 12 halfwords, C in out/wip/BssGap_LinkPolicySet.c): only the schedule around the
  inlined ExecLinkPolicySet. The original stores `f20` before loading the register-passed `inHold` and `inSniff` copies
  and loads `inMss` ahead of the `msg` zeroing; ours loads them first. `f20` set in the caller or in Exec before or
  after the zeroing, and `bssgap.` instead of `g->` don't change it. The inlined call's argument loads precede the
  callee's `f20` store in program order; `__asm__ volatile ("" ::: "memory");` right after the store gets 9
  (out/wip/BssGap_LinkPolicySet-barrier.c), more barriers, volatile stores, passing `g` instead of `&bssgap` (63) and
  150 random orders of the eight zero stores don't get lower. In sched2 the `f20` store ties with the inHold/inSniff
  reloads (priority 18), which come first as inline parameter inits; `f20` has no dependence on the msg stores (symbol
  vs frame base). The file-flag sweep (cse path length 1-30, `-fno-cse-*`, `-fno-crossjumping`, `-fno-if-conversion2`)
  doesn't help. Retry 2: local-alloc's update_equiv_regs moves the inMss inline-parameter load (`@(36,r14)`) down to the
  first strcmp call, behind the msg zeroing; the original loads it ahead of the zero stores. An empty `asm volatile`
  after the zeroing keeps it there but gets 17 (with `"memory"` 145); alias-set-0 `f20` stores (one-member union,
  `may_alias`, a union field), `f20` set in the caller with barriers or volatile (48-197), a later inMss parameter and
  `nothrow` on every callee don't get below 9.
- fbus_handleBtRx (081c9814): the original tests `type == 0` and `type == 1` separately where ours folds them into one
  unsigned `<= 1`; `||`, a two-case `switch` and duplicated if/else-if bodies (not cross-jumped) don't keep both. `more`
  is `1 - (count + 2 >= max)` (subc) in the original and `movt` of `<` in ours; `!`, a ternary and `1 -` forms don't
  change it. inst is r11 there and r10 here. The draft needs `#define fbus_handleBtRx fbus_handleBtRx_hdr` around the
  include (the header now declares `int **ev`); 136 of 180 halfwords, and the file-flag sweep (cse path length 1-30,
  `-fno-cse-*`, `-fno-crossjumping`, `-fno-if-conversion2`) doesn't help. Retry 2: `if (ev->type == 0) goto rx; if
  (ev->type == 1) { rx: ... } else error` keeps both tests, and `full = status[0] + 2 >= status[2]; more = 1 - full;`
  the compare (99, out/wip/fbus_handleBtRx.c, `subc` still `movt; xor #1` there). Left: inst r10 not r11, the zero/fail
  registers r12/r13 swapped, and ce3 hoists the queue-full message load above its `cmp/ge` where the original jumps to a
  block that loads it; the flag sweep doesn't help.
- Unidb_GetTable (080b4738, C in out/wip/pssl3/Unidb_GetTable.c, 4 halfwords): the original fills the last `bf.s` with
  the `sql` argument move; ours puts `add #-8,r15` first and leaves the slot empty. Parameter types, an `rc` temporary
  and cast arguments don't change it. `sql` pinned to r5 (before the tests or at the call) and a `"+r"` on it tried
  (4-11). sched2 ranks the function address load (38) and `add #-8` (36) above `mov r10,r5` (35), and reorg only takes
  a slot insn ahead of the stack stores, so the original's move was probably set before the `ncol`/`err` test; an r5
  pin between the two tests gets 10.
- sDA_BssOppWrite_callDataComposeFunc (080bbde8, C in out/wip/pssl3, 57 halfwords): register allocation only; the
  `ret`, first-list and second-list locals rotate through r9/r10/r11 against the original.
- sDA_Expand_PDIProperty_ParamList (080bc568, C in out/wip/pssl3): the `@(12,r5)` null check loads into r0 and the
  error branch gets the `-1` constant early; the original loads into r1 and sets `ret = 1` in the slot.
  `pPropertyParam` for the List tests, a `while` loop and `i < 10` first tried; the block search finds nothing.
- RingBuf_Write (08051bb8, 456 bytes): not started; the original keeps `ret`, the read offset and both parameters
  in frame slots.
- OPPCLIENT_callback (081c7498, C in out/wip/h3b with its `oppclient_event` struct, 2 halfwords): the original sets the
  return `1` in r0 before copying `inst` to r8 in the prologue; ours copies first. Needs the case-3 body in an inline
  helper and the cases in 1, 2, 3, 9, 10, 4, 5 order. A `ret` variable, `||` or two `if`s, a `void *ctx` parameter and
  other helper signatures don't move it. In sched2 the if-converted `mov #1,r0` and the r8 copy tie (same priority and
  dependence count), so insn order decides. The body as an inline helper (with or without the tests, `const`
  parameters), `ret` as a helper parameter and the file-flag sweep (cse path length 1-30, `-fno-cse-*`,
  `-fno-crossjumping`, `-fno-if-conversion2`) don't help. Retry 2: in the sched2 dump both insns have priority 1 and one
  dependent, so INSN_LUID decides, and the parameter copies always come before the if-converted `r0 = 1` (ifcvt puts it
  before the test insn); `nothrow` on every callee in the header doesn't change it.
- obex_connect (081e62d8, C in out/wip/h3c): the original keeps `cfg->mode` twice (the raw `mov.b` in r9, its `extu.b`
  in r8, six callee-saved registers) and ands the raw byte with `obex_defaultMode()`; return and mode types and nested
  forms keep one register. Retry: `(c == 0 || o == 0 || cfg == 0)` (the `movt; movt; or` test), then `m = cfg->mode;
  mode = m;` with an `int m` and `mode != (obex_defaultMode() & m)`: 17 halfwords. Left: the original zero-extends the
  `and` result in r0 (`and r9,r0; extu.b r0,r0`) and keeps `mode` in r8, `m` in r9; a `(unsigned char)` cast, an
  `unsigned char` temporary, `char`/`int` `m` and the return type of obex_defaultMode give the `extu.b` but put the
  result in `m`'s register (63). Retry 2: the draft now gives 28 (the 17 is not reproducible with the current
  headers). regmove ties the `and` to whichever input dies, and with any cast it picks `m` (or a `(subreg:QI)` of the
  call result makes `m` the first operand); casts, a typed temporary for the call or the sum, `m & f()` order,
  `__attribute__((const))` on obex_defaultMode (lets cse reuse the load across the call) and the flag sweep: 28 at best.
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
  s/dev/info in r10/r12/r9, and all declaration orders and block-scoped locals give the same 74 of 184 halfwords;
  empty asm uses of dev or info add code.
- obex_srvAddHeader (08223d24, C in out/wip/h3c, 48 of 118): `ret = 0` before `if (p != 0)` (no barrier there for
  loop.c), `len > obex_room(e)` and a `for` search loop with `break` and `if (i < 3)` stores give the original's
  registers, header tests and loop body. Left: the original re-sets `ret = 0` in the (len&1) and room-check delay
  slots (ours: cse drops them; with `if (p == 0) ret = 0; else` the first is kept but postreload deletes it after
  ce hoists the p==0 store) and puts the store block, using the loop's slot address registers, ahead of the loop
  behind a `bra` to `i = 0`. `goto fail` exits, do/while, `goto`-built loops and the cse/ifcvt flags don't do it.
- obex_srvSendDone (081e35d4, C in out/wip/h3c): the 2/3 test needs goto form (|| and switch fold to a range check); the
  original re-reads o->f2ad from memory after the f2a0/f124 stores, ours forwards the stored f2a4 value (reading f124
  through a pointer brings the reload back but changes the register allocation) Reading `f2ad` through a volatile
  pointer everywhere gives the reloads (79 of 142, the address is still cse'd where the original recomputes it per
  block); volatile only in the two tests or the cse path flags don't get below 101.
- obex_schedule (081e6074, C in out/wip/h3d): 39 halfwords; the round-robin over the client/server lists matches in
  logic, but next lands in r6 where the original has r3, which blocks the original's crossjumping. The original's first
  test uses `h->next` (r3) as the base for `h[1].next` after `h->next == h` (cse picks the loaded value), ours `h`;
  `obex_lists[0]` spelled directly, a separate `&h[1]` pointer, `obex_rr.clients` and `h` hoisted out of the loop don't
  change it. Retry 2: all 64 operand orders of the six list-empty tests (`h == h->next`) and the two heads
  loaded into locals at the loop top (with and without asm uses) don't move it: 39 at best.
- sVCard_OppObject_ClearAll (0804d084, C in out/wip/pss2; StarRec_LL_getLast/removeLast are the 080488dc/08047d98
  PLT stubs): 38 of 100 halfwords; the original keeps the MutexWait result (0) in r9, stores it as the `obj = 0` of a
  failed getLast and reloads r9 with 0 at the loop end, and recomputes `vc + 0xfc` (list, mutex at +0x20) per
  iteration. A list/mutex sub-struct, `obj = r` and a reset `r = 0` tried.
- DD_PhoneRegisterEvents_Call (08087bf8, C in out/wip/pss2): 116 halfwords, register pressure: ours spills `prefix`
  to the frame and sets `ret = 2` in the prologue, where the original keeps `prefix` in r13 and sets `ret` (r8) in
  the null-test delay slot, reusing r11 (`events`) for `&resp`. A `||` null test gives movt/or; split tests, a
  switch on the Send result, a `void *` first parameter, an early `return 2` and other `ret` placements tried.
- PB_PhoneRegisterEvents_Call (0805c124, C in out/wip/pss2): 113 halfwords, the DD_PhoneRegisterEvents_Call shape:
  `device` spilled and `ret = 2` hoisted into the prologue. Split and `||` null tests, an uninitialised `ret` and all
  local orders tried. `if (m == 0) ret = 2; else if` chains with split or `||` device/events tests, `ret` uninitialised,
  `= 0` or declared first: 114-121 halfwords.
- BssSppcrd_WT_CB_Reject (081c2cb4, C in out/wip/pss-wtcb): 72 halfwords with `zero` pinned to r10 at the top
  (BssHfp_WT_CB_Reject's fix; 84 without). The original keeps 0 in r10 from the prologue (a threaded `fail`), reloads it
  after io_write and reuses `inst + 124` (adjusted by -60) for the resp at 0x78, where ours recomputes `inst + 64`. With
  `fail` or without it, and with a `zero` local, tried. The file-flag sweep (cse path length 1-30, `-fno-cse-*`,
  `-fno-crossjumping`, `-fno-if-conversion2`) doesn't help. Retry 2: in the original both arms set `r8 = inst + 124` for
  `rejBuf` (128) and turn it into `inst + 64` with `add #-60` for `rejArg` (124), which the join reuses for `rejResp`
  (120); ours builds `inst + 64` in r1 per arm and again at the join.
- BssGap_CallRadioStatusGetCB (081b0bf4, C in out/wip/pss2): 108 halfwords, the original copies `g` into r8 and r11 in
  the prologue and passes r8 only to BssGap_BusyRadioStatusGet, using r11 everywhere else; ours keeps one copy. A `void
  *` parameter with a typed local and an alias used only for the Busy calls are both copy-propagated away. File flags:
  `--param max-cse-path-length=3` 96, the rest no better. Retry 2: an inline helper called as `exec(g, req, g)` (Busy
  gets the third parameter, `const` or not, either order), a helper taking only `g`, and a `self` parameter copied into
  a local `g` keep one copy (108; 96-114 with path length 3).
- smlp_Init (080b1c30, C in out/wip/pss-mid; smlp_Open and smltObex_Send are in C with a late block-local copy):
  the same late copy as smlp_Deinit; the original copies `h` to r8 (r10) in the first call's delay slot or after
  the first field test, ours at entry. It also shares one zero register for all its clears. `void *` parameters with
  typed locals, initialised locals, chained clears, nested and single-exit shapes and operand swaps tried.
- BssGap_CallSendDataCB (081b37c8, C in out/wip/pss-high2): 121 halfwords. The original keeps the "data" string in
  r12 (one more saved register), and `*list = 0` loads a fresh zero where ours reuses `ok`'s register. Reordered
  failure blocks and an inline copy helper that takes `g` tried. File flags: `-fno-cse-follow-jumps` 98, the rest no
  better.
- BssGap_CallSupportedServicesGetCB (081abb58, C in out/wip/pss-high2): 31 halfwords. The inlined
  ExecSupportedServicesGet zeroes its three locals with a fresh `mov #0,r0`; ours copies the CreateRespHeader result
  that the branch proved zero. Not the cse path length (4 to 8 tried). Local order, an explicit `== 0` arm and an Exec
  without the call pointer tried; a result local for the `CreateRespHeader` test, zeroing the locals after the
  declarations (orders and chained) and `noinline` don't remove the copy. The copy is cse replacing `reg = 0` by the
  CreateRespHeader result, known 0 from the jump. 744 orders of the locals and their initialisation and the file-flag
  sweep (cse path length 1-30, `-fno-cse-*`, `-fno-crossjumping`, `-fno-if-conversion2`) don't help. Retry 2: the copy
  appears in the first cse pass (`.06.cse`). A hidden zero (`int z = 0; asm ("" : "+r" (z));`) gets the result register
  as its input (170), `"+m"` on the three locals, `__builtin_expect` on the test, a `const` CreateRespHeader prototype,
  `ok = 1` set later and `nothrow` on every callee don't help; `-fno-cse-follow-jumps` loses the `g + 0x5bc` base (189).
- BssGap_SDAPEventCB (081b4bb0, C in out/wip/pss-high2): 116 halfwords. The case-1 SetServiceList call is crossjumped
  into the case-2/5 tail in ours, and the ERROR/CANCELED choice is a branch where the original duplicates the `addr`
  test in both arms. An unsigned `type`, a block-local buffer, reading `type` before `addr`, and two sprintf calls
  tried. The file-flag sweep (cse path length 1-30, `-fno-cse-*`, `-fno-crossjumping`, `-fno-if-conversion2`) doesn't
  help (`-fno-crossjumping` 170). Retry 2: 127 against the current headers; `nothrow` on every subset of the callees
  doesn't change it.
- BssGap_CallSendHCICommandCB (081b1760, C in out/wip/bss-src): structure right. The original keeps the cse bases
  `g + 0x5bc` and `g + 64` across blocks; cse path 10 drops them (384/540 halfwords differ), 14 and up keeps them
  but also merges `&len` (frame 0x118, not 0x114), 13 and below give frame 0x110. All 48 orders of the buffer
  init statements and the cse follow/skip and rerun flags tried.
- BssHspgw_Callback (081b8e08, C in out/wip/bss-src): 12 halfwords, all in the data-received case (an inline helper):
  the original gives `len` r8 and the shared calloc address r11, ours swaps them. All 720 orders of the helper's locals,
  `data`/`len` as helper parameters in both orders, and assignment-in-condition forms of the calloc tests tried.
  Initialising `data` before `len` gives len r8 (15 halfwords, out/wip/bss-src/BssHspgw_Callback-datafirst.c), but
  c/fail/calloc then get r11/r12/r13 where the original allocates the calloc address first (c r12, fail r13, calloc
  r11). `asm` uses of `len` or of the calloc address, `const` and order of the DataReceived parameters, and 720
  declaration orders on that base don't. Retry 2: 1-5 `asm` uses of `len` or `data` at four places in the helper (12-40)
  and `nothrow` on every callee don't change it.
- BssGap_DoneServiceDiscovery (081b2474, C in out/wip/bss-src): structure and both inline conn-list helpers right
  (386 halfwords differ, all register allocation). The original keeps `address` in r13 and spills the profile list
  pointer (@20); ours spills `address` and keeps the list in a register. A volatile list pointer gives the
  original's registers (so it is the allocator's priority, not the shape), a helper taking `&profileList`,
  declaration orders (120 sampled), `i = 0` before `bt_devGet` and loop/zero-init forms tried. File flags: `--param
  max-cse-path-length=2` 356, the rest no better.
- BssGap_BDMEventCB (081b3cb4, callers name it `BssGap_BdmCallback`): not started, 2778 bytes. A 39-entry `braf`
  switch on `ev->type - 1` after a NULL-event and a handle check against the second parameter, with a 160-byte frame
  and most cases inlined handlers on the GAP sub-structs at 083b7fd0, 083b80d0, 083b8110, 083b8190 and 083b81d0
  (service-list walks over FUN_081b1bbc, conn-request records through FUN_08047fe4).
- SMS_PhoneSMSPeekDetail_Call (080956cc) and SMS_PhoneSMSReadDetail_Call (08095990), PeekDetail's C in
  out/wip/pss-mid4: with `int *const pResult` and `struct SMSEntry *const pSMSEntry` the entry copy and registers
  match; 55 halfwords from the resp stores on: the original stores `resp.entry` through `r12 = r14 + 96` (`mov
  r14,r12; add #96,r12`), ours through the `r14 + 64` base of the req stores and sets r12 by `mov #96; add r14`.
  Statement and declaration orders, `long` fields, a BLKmode resp and `pSMSEntry` for the clears tried. Repeated
  rounds of the scripted occupy/asm-use/constant-use search get 53 halfwords (out/wip/pss-low-c).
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
- CSet_UTF8_To_UTF8hex (08106fd0, C in out/wip/pss-high4): 2 halfwords. The body is a static inline taking `&size`
  (the slot at r14). Its `in == 0` test comes out `cmp/pl` on the cse'd `movt` flag where the original tests that flag
  with `tst`/`bf`; `!in`, `in != 0` with `else`, `ret = 3` presets, other outer null-check orders and `char`/`void *`
  parameters don't change it, nor do `(in == 0) != 0`, an `unsigned long` cast, an `else` return or a non-inline body. CSet_UTF8hex_To_UTF8 (08106eb0, same file set) is further off: postreload's move2add
  turns the second nibble arm into `add #32` on the first arm's register. The outer test is `(in == 0) | (out == 0)`
  either way; `"+r"` on `in` or `out` at the top and split or reversed outer tests are further off. Draft in
  out/wip/pss-low-c. The `cmp/pl` is movsi_ie loading T from the flag register (cse replaced `(eq in 0)` by the movt
  pseudo); the original's `tst` is a compare of that pseudo with 0. `(unsigned long)in` compares, `<= 0`/`< 1` forms
  and `!in || !out` change nothing.
- sDataAccess_SetEventDestinationCallback (080675fc, C in out/wip/pss-low5): 170 halfwords from a register swap:
  the original gives `ret` r10 and the event name r11, ours the reverse (and ours if-converts the event choice).
  A ternary, an inner-scope or earlier-declared `ev` and a `void *` parameter alias tried.
- SermuxLink_RecvCtrl (0815df0c, C in out/wip/pss-high6, 76 halfwords): the control-frame handler (`type` 0x63, 0x0f
  and 0xef switch, a `switch (ctrl)` for 0x2f/0x43 inside 0x63). Same instructions; cross-jumping keeps the first
  `SermuxLink_SetState` sibcall (after `Sermux_SendVersion`) and redirects case 0x0f's into it, where the original
  keeps case 0x0f's copy and the 0x2f path branches into it (as both do for `MuxChan_SetF64`). Inverted SendVersion
  tests, `return`/`break` arms, a shared state variable and a `goto` into case 0x0f's `state = 2` tried. Repeated
  rounds of the scripted occupy/asm-use/constant-use search get 46 halfwords (out/wip/pss-low-c).
- bt_coreRxTask (081eb12c, C in out/wip/pss-high7, 20 lines): the stack's rx loop (pops `d_083d8eac`, offers it to
  `bt_coreRegs`, then credits the ACL queue or reports the command list `d_083d8ec4`). Two spots differ: the original
  loads the rx-list address again for `dl_removeHead` after the empty test (r2, then r8), ours keeps one register
  across both; and the queue head `l->next` / popped buffer sit in r7 where ours uses r3. `break`/`goto`/`while`
  forms of the empty test and other `l`/`p` spellings tried.
  Retry: `*(struct dl **)&`, reversed and loop-note spellings of the empty test don't split the list address into
  two pseudos; `-fno-expensive-optimizations` is 95 lines off (163 plain).
- btraw_event (08210620, C in out/wip/pss-high8 with its btraw.h diff naming the frame's `cur`/`cnt`/`resp`): the
  structure matches (separate cases 51/52, a switch on the reason byte, `(unsigned)c->f24`, the SDP tail written in
  both arms of `*f->cur != 0`); left are the registers of the big-endian length reads (`(p[2] << 8 | p[3]) << 2` and
  `p[0] << 8 | p[1]`): the original loads the second byte straight into n's callee-saved register and adds 4 in
  place, ours puts the shifted first byte there and adds through r1. A separate `t`, int/unsigned n, `n += 4`, an
  inline be16 helper, swapped `|` operands and `*p++` reads tried.
- oppserver_accept (081e2df4, C in out/wip/pss-high8, first draft): three SCP checks (address, accept and disconnect
  callbacks), oppserver_new/open, an inlined listen (SCP_CHECK_SELF/STR at lines 440/441, `io_write` of `{0, address}`)
  and the twelve callback stores. Ours treats the `do { ... } while (oppserver_busy)` checks as loops: the
  `oppserver_busy` address is hoisted and the assert blocks move out of line, where the original keeps them inline and
  reloads the address per test (as in oppserver_close). Not yet tried beyond the plain macro form. Retry:
  `-fno-loop-optimize` confirms loop.c hoists the `oppserver_busy` address; the three outer checks as `chkN: { ... } if
  (oppserver_busy) goto chkN;` keep it inline (164), the listen's two as well with `return io_write(...) == 1` 154 of
  244. Left: the original tests the outer `address` (r9) in the listen checks where ours copies the inline parameter to
  r4, and keeps one more pseudo (frame 20, `start` spilled); argument order, `ret` forms and local order don't change
  it.
- sDD_AnalyzeKeyPhoto (0808ee20, C in out/wip/pss-mid10, 4 halfwords): only sched2 placing the
  ObjectAccessCore_Blob_Add (080c0ddc) address load after the stack-argument stores instead of before `add #16`.
  Ternary vs if/else arguments, a local copy of `m->photo` or `*pObjectID`, `itemId` scope and parameter types tried.
- MergePlugin_SplitWords (080a8b48, C in out/wip/pss-mid10, 78 halfwords): register allocation only. The original
  spills `list`, keeps the word end as an `int` offset (`mov r14,r10; add r12,r10` per reset) and gives `p` r10,
  `q` r11. An `int` end spills the offset instead of `list`; a `char *` end spills `list` but swaps `p`/`q`. `||` vs
  separate null checks, declaration orders and `ret &=` tried.
- sdap_write (081dedc0, C and sdap.h diff in out/wip/pss-high12): the body matches up to registers; the original keeps
  two copies of `arg`, one in r9 for the switch cases and one spilled (stored after `slot`) that only the shared
  `sdap_poll(..., arg->addr)` block reads. Ours coalesces them into one register and spills only `slot`. `m = arg` at
  the declaration or after the tests, `arg` or `m` in the poll calls and the `type == 4` test tried. Retry: the shared
  poll as an inline `sdap_start(slot, arg)` (four return/argument shapes) stays at 218-225 of 262.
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
  declaration orders, a `switch`, `int` storage and sequential `if (ret == 1)` blocks tried. Repeated rounds of the
  scripted occupy/asm-use/constant-use search get 65 halfwords (out/wip/pss-low-c).
- sml_Reset (080b2b84, C in out/wip/pss-mid13): the layout matches with the `strcmp` tests as `type != 0 &&
  bt_os_strcmp(...) == 0` macros; `ret` has to outrank `s` for r8 (ours 9 refs over 46 insns, 0.59, against `s` 0.81)
  and the original loads the state byte once and zero-extends it at each use. An initialised `ret`, `ret = 1`
  inside the failing `if`s, `if (ret == 0) return ret;` at the end and `return 0` on success tried.
- sSMS_SwitchTEStatus (08093e7c, C in out/wip/pss-mid13, 4 bytes short): only crossjumping differs. The original
  keeps the GetDeviceID failure's own SendError2Router call; ours merges it into the call the sprintf, GetObjects and
  `count == 0` failures share. `ret` before or after the call, a `nothrow` prototype, `goto` after the first failure
  and the failure in a trailing `else` tried.
- _dss_io_write (080bd1a8, C in out/wip/pss-mid14): two instructions. The arms are `s->mode == N && (fbusCmd = buf)
  != 0` (the assignment keeps fold from making `&&` bitwise) and `busy = 1` is the jump-equivalence register. The
  original loads the fbus callback's context from `s + 0xfc` with its own `mov.w` (ours `add #4` from the callback's
  0xf8) and calls the l2c callback through r0, sharing the error call's `jsr`. A context local, a raw offset and the
  event fill in an inline helper (four frame slots) tried.
  In the RTL the original's context address is `(plus C s)` with the 0xfc constant as the base: regclass then gives
  the constant no r0 preference (r1) and reload copies `s` into r0. Ours is `(plus s C)`, the constant in r0, and
  postreload makes its load `add #4`. Cast, array and `s->mode`-indexed forms of the context read tried.
- DataAccess_Call_PhoneBookCancelCB (080b8120, C in out/wip/pss-mid14): the original keeps the final `if (ctx != 0)`
  before the free; ours loses it to `-fdelete-null-pointer-checks` (a diagnostic build without it keeps the test).
  Also `m` and the `m + 0xbc` base swap r3/r7. An early return, `ctx != 0 && ctx->m != 0`, nesting, `ctx = 0` after
  the free and testing `arg` instead tried.
- sppcrd_write (081e0088, C in out/wip/pss-high13): 252 halfwords. The original keeps more separate `ret = -1` tails:
  the switch range check and the case 9/case 1 `f12 > 1` arms each load -1 and branch to their own store, and the crdser
  call arms don't share one `jsr` tail. The counters are also rotated (`found` r9, `i` r10, offset r11; ours r10, r9,
  r12). Declaration orders and case 4 as `ret = -1; if (... == 0) ret = len` or an else-if chain tried. Retry: the
  remaining blocks are crossjump/layout: the original's call arms branch to one shared `bt`-and-store-`-1` block with
  the `tst r0`/`cmp/eq #1` in the delay slot. Not reworked further.
- obsrv_event (0820f0f4, the OBEX server event handler, C in out/wip/btprof, 864 of 852 halfwords, ~270
  register-exact ops off): the outer switch on `ev->type`, its case order (2, 4, 9, 10, 11, 12, 14, 3, 5) and the
  inner switches match. `p` is a local because `obsrv_destroy(&p)` takes its address. Uses its own `struct obsrv_e`
  view (fields at 0xb0-0xe4, 0x124-0x248) rather than obsrv.h. Type 10 sub 5 needs one constant per case
  (`case 0x40: a = 0x40;`), which keeps the compare tree; type 10 sub 6 is the byte-table switch in that order.
  Left: the type 4 app-parameter loop (the original computes `i + 1` and `i + 2` up front and addresses the local
  through `&s`), the type 10 sub 1 branch order and its tails, which the original crossjumps into type 11's
  `state = 3; obsrv_close(p)`, and the scheduling in type 3. Not yet swept.
- btio_devInit (0820e0e0, C and its btio.h diff in out/wip/btprof, 21 halfwords): fills the nine device slots
  (sDialup..cSerial), their SDP service/record structs and the rx/tx rings. Needs a pointer `d` per device set from
  a separate `extern` per slot (`d_083d1d80`...; the original loads each slot address as its own literal, a
  `btio_devs[n]` or one array lets cse address them off one base), the srv and rec structs as separate externs,
  `btio_devs[i].f1dc` (not `d->`) for the loop test, `{ for (i = 0; i < 9; i++) ; return; }` for its empty loop,
  `if (btio_inited == 0) { ... }` and `i = 0` after the server devices. Left: the 0x1bc/0x13c constant registers
  (r6/r5) swap with the dev0 `name, flags, srv` order, and with `name, srv, flags` the scheduling around the dev0
  stores and the hoisted 0x160 load differ. Single-line moves and group permutations of the first two devices,
  flags/srv swaps per device and inline per-device helpers tried; flag sweeps (`--param max-cse-path-length` 1-30,
  `-fno-cse-*`, `-fno-strength-reduce`) do not help.
  Retry 2: with btio_recDun's stores in the other devices' order (`attrs, nattr, f10` before `d = &btio_devs[0]`,
  then name, srv, flags, `srv.rec`) the dev0 block's first half and the 0x1bc/0x13c registers match (26 halfwords, 7
  ops: draft and btio.h/diff refreshed in out/wip/btprof). Left: d+0x13c lands in r1 and d+4 in r11 (original
  swapped), and the 0x160 load is hoisted into dev0 in the original. All 720 orders of the dev0 block, asm uses of
  `d`, a union byte store for `flags` and the flag sweep tried; `-fno-strict-aliasing` is 20 halfwords but 16 ops.
- simap_dispatch (08211884, the SIM access profile queue callback, C in out/wip/btprof, ~62 halfwords): the case
  shapes match with `if (m->status == 0)` first in cases 2 and 4, a `switch` on the notify result in case 5, the
  case 6 f474 store as if/else stores (a ternary becomes `subc`), the queue cancel through `p->f10` (not the `q`
  parameter, which case 6 uses), and `register ... __asm__("r3")` for the two strcpy calls (the original's cse'd
  address is rematerialised into r3, which also stops case 5's credit call crossjumping into case 6). Needs an
  empty `asm` use of `lk` after `btmgr_getLocalInfo()` to get lk r8 / info r10. Left: case 4's link pointer lands
  in r11 (the original r8; a separate local there swaps `m` and `l`), and the scheduling of the event code store
  and the `bt_addrToStr` arguments at the three report sites. Statement permutations at each site, the buffer
  inside the event struct, an inline report helper and an initialised event struct tried; the same flag sweeps do
  not help.
  Retry 2: `nothrow` on every single callee and every pair of callees changes nothing (62).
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
  smlt_Next(t)` after the switch, and case 4's else arm as `if (ev->rsp != 0x80) smlt_Next(t)`. Left: ours cross-jumps
  the case 8 `sub == 3` sibcall epilogue into the `smlt_Next` one (a `bra`), the original keeps both. A `switch
  (ev->sub)`, `if (r == 2) return`, int return types for the callees and different `obex` address forms tried. Two
  constant uses after the case 8 `sub == 3` call stop the cross-jump (7 halfwords, out/wip/pss-low-c) but also the
  sibcall; any asm before the call, or a use of `t`, keeps the cross-jump. `char`/`long long` callee returns, a
  function-pointer local (loses the sibcall), a volatile pointer and an explicit `return` in the arm tried.
- oppsrv_event (08210220, C in out/wip/pss-high14 with its `oppsrv.h`): the original keeps `ev` in r4 and copies p
  and ev to r11/r13 for case 7 (an inlined put helper) and to r5 for case 1; ours keeps ev in r8 for the whole
  function (p in r9), so most of it is a register shift. Inline helpers for cases 1 and 7, (p, ev) and (p, sub, ev)
  signatures, a local name pointer and the sub test outside the inline don't change it.
- DeviceData_InsertExtendedData (0808fe34, C in out/wip/pss-mid17, sDD_AnalyzeTypeVCard inlined): right size, 48
  halfwords, register-insensitive 2 opcodes: `dd` and `pRecData->type` swap r8/r9. Every parameter `const` on both the
  outer function and the inline (dd, pRecData, pbType, device, pObjectID) is what gives the original's frame
  (pbType/device spilled at 48/52, pObjectID kept in r13); without it the inline's copies take the registers. Ours
  ranks the type pointer (4 refs over 16 insns) above `dd` (29 over 281); three `asm` uses of `dd` (35 refs, priority
  above the pointer's) still leave it in r9. A `type` local, `return` of the inline call, a struct by value for
  pbType/device and `if`/`else` orders tried. Repeated rounds of the scripted occupy/asm-use/constant-use search get
  16 halfwords (out/wip/pss-low-c).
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
- SermuxLink_Receive (0815e268, C in out/wip/pss-low-g/SermuxLink_Receive.c, UIH handling as a static
  `SermuxLink_RecvUIH(l, f, kick)`, EA test `(f[2] & 1) ^ 1`): 13 lines differ. The original rematerialises the `1`
  for the C/R mask (`not r1,r3; mov #1,r1; and r1,r3`) and keeps the buf copy in r4; ours holds the 1 in r4 and the
  copy in r3, which also loses the delay-slot fill at `cmp/eq #99`. cr/pf types, declaration orders, `int cr = 1`,
  if/else and ternary forms of cr and the orders of the address/control statements tried.
- sVCardDyn_PDIParser_PropertyCallback (0809dde0, not yet written; asm, string labels and a generator for the
  declarations and the 38-case id switch in out/wip/pss-low-g/: FUN_0809dde0.s, genpc.py, labs.txt). Shape read
  from the asm: `(VCardDyn *vc, PDIEvent *ev)`, ev = {int, char *name, id, int *params (-1 ended), charset (0..8),
  encoding (0..4), PDIList *list}, items {type, value, len, x}. Frame: `ret` 12, param-name out 4, item count out 8,
  min values 16 (`= 1`), `vc` 20, the debug loop's second `i*16` IV 24, debug name out 0. `data = malloc(80)`
  {vc, name[32], count, group[32], paramList, valueList}; a debug block (`ev->name && ev->params && ev->list &&
  vc->parser`, buf1 0x401/buf2 0x101 with `malloc && memset` chains, freed after) prints the property; then
  GCFStrArray_Init of both lists, a switch on the id doing `strcpy(group, "PROPERTY"); strcpy(name, X); count =
  1` (NOTE, SOUND, PHOTO, LOGO, KEY take `list->item[0].x`; CLASS, X-CLASS upper-case the value first), the
  param-name loop (`i < 10 && params[i] != -1`, GetPropParamName failure sends an error without `ret = 2`), the
  value loop, a second switch giving the minimum value count (N 5, ORG 5, ADR 7, SOUND 5 if no params, else 1),
  `""` padding, then InsertExtendedData with the 0x4/0x40/0x80 flags and the disconnect tail, `flags |= 0x800`.
- avrcpdev_write (081db620, the avrcpdev write op, C in out/wip/avrcpdev_write, generated by its gen_body.py):
  a2dp_streamWrite's shape, 16 inline helpers each with its own 96-byte event (frame 0x5bc: 15 events, the 2-byte key
  at 0x1e0, Connect's `dev` at 0x5a4, five spill slots) calling avrcp_conn*. The frame matches; 2142 against 2148
  halfwords. Needed so far: Connect's locals in the order found, typeOk, streams, dev; ChanClose tests `ref == 0`
  first; SendKey and InformBattery set `ret = 1` again when the call returns 0 (their `ret` is r2/r0, not kept across
  calls), SendKey keeps `msg->press` in a local and `avrcp_keyFromName(name, &key)` nests `if (key) if (name)`; key
  0x8390050 serves both FORWARD and ANGLE. Left: the zero registers and spill-slot order of Connect's and SendKey's
  initialisations (streams before press puts the stores in order but swaps their slots), Disconnect's `case 12`
  (stored from r0 in the original) merging with `case 1` (r9), the RELEASE mask (`add #1; neg` against `not`), the
  SetValues and SendKey switch body order. Retry 2: the draft compiles to 1296 differing halfwords against the
  current headers; not reworked.
