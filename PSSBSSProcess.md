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
- `tools/fnrefs.py` lists the functions not yet converted. Not started in the channel code: 081f4ba0.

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

A sweep of k empty `__asm__ volatile ("")` (k 1-16) after every statement, two greedy rounds, ran over the drafts from
DmlMgr_GcfMsgMgr_SysCallRegisterDmlServiceCB to GPhoneTask_Process. Gains (raw halfwords) are noted per entry, with
the drafts in out/wip/unpark-a4; no change for DmlMgr_..._SysCallRegisterDmlServiceCB, sDmlMgr_IdentifyDevice,
sNetAccess_UpdateThread, PCtrl_BssHfpRemoteFeaturesGet_Call, PB_GcfMsgMgr_Call_GetStorageTypesCB,
RcssMsgReceive_SmsReadStorages, sPhone_Callback, SIMClient_callback and Sermux_Receive, and at
most 1-4 for AT_strtoul, PB_GcfMsgMgr_Call_GetPhonebookCB, sNetAccess_RecvSermuxPorts, sPhonebook_BckGrndDwnldStorage,
AbProfileGetInfo and GPhoneSrv_SyncLines.

Round a6 ran gen.py's `usek:` mode (k = 1-6 uses of one variable, with and without a barrier, after every
statement, each parameter and top-level local in turn; out/wip/unpark-pss-a6/usek) over the closest drafts. No
change for sDmlMgr_IdentifyDevice, PCtrl_BssHfpRemoteFeaturesGet_Call, PB_GcfMsgMgr_Call_GetStorageTypesCB,
DataAccess_SCResponse_BssServiceWriteCB, RcssMsgReceive_SmsReadStorages, sPhone_Callback and Sermux_Receive;
sNetAccess_UpdateThread (lines up to the msleep) only refinds the stored 2-halfword `result` use. Gains in aligned
lines, none a match: AT_strtoul 14 to 10 (uses of `base` and `nptr`, but 224 halfwords), SIMClient_callback 11 to 10,
PB_PhoneRegisterEvents_Call 31 to 25 (raw 61 to 75), GRemoteCtrl_Process raw 96 to 25 at the same 24 aligned.

Round a7 checked the close drafts for a signedness-swapped division and alias-set orders: of
sNetAccess_UpdateThread, GRemoteCtrl_Process, SIMClient_callback, Sermux_Receive, AT_strtoul and
PB_PhoneRegisterEvents_Call only AT_strtoul divides, and its `jsr` target is the `__udivsi3_i4` import (0804760c)
in both; the others' remaining differences are reload registers, delay-slot fills and allocation, with no store/load
pair in the wrong order for a struct-field or `may_alias` change. The five unstarted functions below have
Ghidra-derived C drafts in out/wip/unpark-pss-a7 (decompiled with `DecompileOptions.grabFromProgram`, which makes the
pool loads and `braf` far jumps constant; `gh3c.py` turns that output into compilable C with the callee names).

Round a8 shaped the large Ghidra drafts into house-style C (out/wip/unpark-pss-a8; C-BYTE-MATCH.md "Ghidra drafts
of big switches"): sPhone_ProcessResponseNOK matched, sNetAccess_ProcessThread went from 311 to 229 aligned lines.

Round a9 tried `__attribute__((pure))` and `const` on every non-void callee of each draft (one at a time, then
greedily combined, with and without `-fno-if-conversion`) and a two-flag sweep over the drafts under 120
halfwords. Besides the matches, only RcssMsgReceive_AbProfileGetInfo moved (below); a `pure` that helps by deleting
an unused call does not count. `-fno-if-conversion` alone lowers fbusTransport_Process (210 to 144 aligned),
VCard_ProcessThread (163 to 155), PB_GcfMsgMgr_Call_GetPhonebookCB (102 to 95) and AT_Process (56 to 50, 36 with
`-fno-regmove`).

Round a10 rescored every draft from the start of this list to bt_l2chEvent with `-fno-if-conversion` (aligned lines)
and re-ran the flag/expect/asm sweeps under it (drafts and `.best.flags` in out/wip/unpark-pss-a10). Gains, flag
alone then with the sweep: AT_Process 50, 28 (`-fno-regmove` and asm runs); bt_lnkReqDrop 82 to 68, 46; sdp_reqValid
105 to 79, 64 (`-fno-cprop-registers`); bt_hciReqFind raw 69 to 47; bt_scoConnRequest raw 261 to 156;
fbusTransport_Process 199 to 137, 133 (`max-cse-path-length=3`); PB_GcfMsgMgr_Call_GetPhonebookCB 102 to 95, 88
(`-fno-rerun-cse-after-loop`); VCard_ProcessThread 168 to 164, 145 (path length 5);
RcCtrl_GcfMsgMgr_Event_ServiceConnectCB 247 to 242, 221 (path length 2); sPhone_OpenCallback 683 to 654; small aligned
gains for NetAccess_Init, sPhone_ResponseCallback and sPhone_ProcessResponseOK. No change for btlink_devctl and
fbusl2cTransport_Close. Every `mov.w` pool constant of the drafts was checked against the firmware words: none is
misread (the apparent differences are pool shifts and computed constants), except sVCard_OppObject_ClearAll's 0xfc
base, which led to its match. Per-function tries: sml_b64Encode to 21 aligned / 35 raw with volatile reads of
`in->len`/`in->pos` in the test only and `int d = in->len - in->pos; ... if (d > l) d = l;` (left: the prologue `tst
r5,r5` schedule and the cnt/pos address registers); bt_hciReqFind to 15 aligned / 51 raw with the compare inlined in
the loop (`int m`, `goto next`); sNetAccess_UpdateThread asm-output forms on `n`, `arg`, `err` and `result` stay at 2
halfwords; btlink_devctl with `return` in case 0 fixes its tail but breaks the `c == 0` crossjump; AT_Process
`len - 2`/`line + 2` placements do not help; DataAccess_SCResponse_BssServiceWriteCB with an r1 clobber on the
`ctx->error` load gets r2 but moves the stores.
Round b9 rescored the drafts from SapDrv_Process on against the current headers (out/wip/unpark-pss-b9/bscore.py
with list.txt): apart from those noted per entry, all are where their notes put them.

Round a11 (drafts in out/wip/unpark-pss-a11): RcssMsgReceive_AbProfileGetInfo 76 to 20 aligned (98 halfwords) with an
index loop `info.entry[i]` over the list instead of an entry pointer and `int r = 3; if (ok == 0) r = 0;` at the
tail; left are the loop's constant registers (the original makes 0x35c in r9 early, `add #16` for 0x36c, r8+8 for
0x360), a `mov r14,r6` slot and a pool nop; flags, asm runs, asm uses of the `&xxxL` locals and volatile accessL do
not help, dropping `pure` costs 144. sPhone_Callback 8 to 4 halfwords with a laundered zero shared by the dial stores
(`int z = 0; __asm__ ("" : "+r" (z));`); left the pos/arg store order and the count loop's `add #1,r4`.
VCard_GcfMsgMgr_Call_RecvGetDataCB 48 to 40 aligned with the `(plus base k)` state test. btlink_devctl: two 13-aligned halves, case0.c (no `return ret` in the pair connect arm, an
`__asm__ ("" : : "r" (ret))` before the final return: case 0 right, the loop's `return -1` block misplaced) and
case1.c (the connect arm keeps `__asm__ ("" : : "r" (ret)); return ret;`: case 1 right, but case 0's join no longer
crossjumps into case 2's `mov r0,r9` tail); no form found that has both. No gain for sNetAccess_UpdateThread
(`o`/`m` copies, asm placements on `n`), sDmlMgr_IdentifyDevice (`acquired = 1` forms) and bt_hciReqFind (type byte
locals: raw 41 but aligned 29). NetAccess_Init, sPhone_ResponseCallback and sNetAccess_NADPowerThread were not
reached.

Round a12 (drafts in out/wip/unpark-pss-a12, with psweep.py: a greedy pair-move sweep over every brace block, scored
by aligned opcode lines). Gains: DmlMgr_..._SysCallRegisterDmlServiceCB
47 to 45 (the syscall strcpy after `ret = 1`), SmsPdu_DecodeAddress 47 to 45 (`hi = b >> 4` after the first
converter call), PCtrl_BssHfpRemoteFeaturesGet_Call 7 to 5 (`resp.pData` after `resp.pHfpResult`),
RcssMsgReceive_AbProfileGetInfo 16 to 15 (`imsiL` advanced after the name strncpy), VCard_GcfMsgMgr_Call_RecvGetDataCB
40 to 28 (`k` as `register int k __asm__ ("r1") = 0xf0;`, declared after `count`). PB_PhoneRegisterEvents_Call's
only win moved the resp memset after the resp stores (wrong). No change for Base64_Encode, bt_l2chCfg, bt_hciReqFind,
PB_GcfMsgMgr_Call_GetStorageTypesCB, sPhonebook_DAPhonebookEntry_EvntCB, fbusl2cTransport_Deinit,
sDmlMgr_IdentifyDevice, sPhone_ProcessNADPower, sPhone_ReadPhonebookEntryCallback, SIMClient_callback, sdp_deCheck,
AT_strtoul, Sermux_Receive, AT_Process, bt_lnkReqDrop, sdp_reqValid, sml_b64Encode, btlink_devctl (both halves), bsw
and sNetAccess_UpdateThread.

- DataAccess_Init (08061e24, C in out/wip/pss-low11, sDataAccess_CheckDefValues inlined): the field stores, the
  `cfg == 0` flag spill and the config reads match; the PropertyFilter part is a `switch (r)` with `case 9` first and
  a `filter = m->filter` pointer local (r8 with `add #1`/`add #37` stores). The loop is left: the original keeps `i`
  in r12 and reloads `str` as `@(r0,r14)`, ours cse's `&str` and `&slen` into callee-saved registers and spills `i`
  (frame 120, not 116). The bottom test `(ret ^ 1) & (count > i)` is computed bitwise in the original; ours splits
  it with `cmp/pl`, and `_Bool ret` with `!ret & ...` stops the rotation. `do`/`while`, `&&`, declaration orders and a
  cast `&str` tried. `(ret != 1) & (count > i)` with an `int ret` (VCardDyn_Init's loop test) keeps the top-tested
  loop and the 120-byte frame in both drafts.
- sDataAccess_Common_RespCB (08064738, 1882 of 1906 halfwords, ~500 op lines): a strcmp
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
- DeviceData_Init (0807a6b4, 0x1160 bytes, sDeviceData_GetConfigParams inlined; unfinished draft in
  out/wip/pss-r1c/DeviceData_Init.c: struct, externs and the inline up to PreferredServiceOrder written, not yet
  compiled). Shape of the rest, from the asm: it is Phonebook_Init's pattern with `calloc(1, 0x748)` instead of
  malloc+memset, `strcpy(m->region, "EUROPE")`, `m->f80 = m->f84 = 0`, an int `val` at frame 96 for most
  Config_GetInt reads, the flow thresholds `m->inQueueSize * val / 100` (unsigned, DImode spills at 184..196),
  Cfg{AT,IRMC,PBFTP,FBUS,SYNCML,AccAT} count blocks with block-local `n`/`v[]` (CfgSYNCML is a `switch` whose
  `case 9:` sets 3/30), then the GetBuf/GCFMsgMgr/SharedMem x4 (sizes 4,4,4,8)/SysCallMgr/EventMgr/MsgQueue/
  StrArray x2/RegisterCallbacks/RegisterOpenedCB x2 else-if chain; pp, owner, ret, m spilled at 168..180.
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
- ObjectAccessCore_DevGroup_Add (08073f64): the original reads `core->db` and `core->mutex`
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
- sDataAccess_Handle_OppPullEvnt (08067c50, C in out/wip/pss-low8): ev/e/evName get r9/r11/r10 (original
  r10/r9/r11) and the object fill stores in another order. Declaration permutations, an `int` `e` and one shared
  result check tried.
  Asm-run sweep: 154 to 106.
  Flag/expect sweep: no change.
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
- VCard_ProcessThread (0804d7cc, C in out/wip/pss-low9, sVCard_OppObject_ReadData and _DeleteLast inlined with
  `const` parameters): about 120 of 483 lines, all register allocation. The original holds the `0xfc` of `vc + 0xfc`
  in r11 from the loop top to ReadData's MutexWait (`add r9,r11`) and spills `del` to the frame (44 bytes, ours
  40). `msg->cmd` must live in a callee-saved register that cse substitutes for the constant 1 of
  `disconnected = 1` and `empty = 1`; only a later use of `cmd` gets that (`disconnected = cmd` in the draft;
  cse makes a register canonical for a constant when its last use lies beyond the path). Switch, `cmd` variable
  forms and `max-cse-path-length` tried.
  Asm-run sweep: 466 to 438.
  Flag/expect sweep: `max-cse-path-length=5` with an expect on the MutexWait test gives 151 aligned lines but 466
  raw.
- PB_PhoneRegisterEvents_Call (0805c124, C in out/wip/pss-low7, an older 113-halfword draft in out/wip/pss2): the
  DD_PhoneRegisterEvents_Call shape. The original gives `ret` r8, shared with the memset address of the prologue,
  so `ret` is born after the memsets and `m` lands in r9. With `ret = 2` in the `m == 0` arm if-conversion hoists it
  to the top and spills `device`; `return 2` avoids that but `ret` still loses r8 (61 of 142 halfwords). `ret`
  initialised, uninitialised or declared first, merged, split and `||` parameter tests, `if (m == 0) ret = 2; else
  if` chains, all local orders and `= {0}` tried. Repeated rounds of the scripted draft with every cse/ifcvt/crossjump
  flag and path lengths 1-11 gives 106 at best (`-fno-cse-follow-jumps`), and a greedy asm-block search on
  `o`/`kind` (two rounds) 76: the shape is still wrong, not the allocation.
  Asm-run sweep: 61 to 58.
  Flag/expect sweep: no change.
- DataAccess_SCResponse_BssServiceWriteCB (080b9f7c, C in out/wip/pss-mid9): 19 halfwords in the fbus/fbl2c ok arms; the
  original stores the error-zero r2 before the cb load and loads the fbl2c cb into r0. Event-store orders, an `err`
  local, sub-struct params, block-scoped events and `m = ctx->m` placement tried. Repeated rounds of the scripted
  occupy/asm-use/constant-use search get 18 halfwords (out/wip/pss-low-c). The fbl2c callback returns a value (`jsr
  @r0`): `int (*fbl2cCb)` takes it to 17 halfwords (out/wip/pss-low-f); left is the `ctx->error` zero in r1 where the
  original has r2 (and `m` r3). A pinned `err` in r2 (23), occupying r1 around the error load and every a/b/type store
  order with `m = ctx->m` inside or before the test tried.
  Asm-run sweep: 17 to 14.
  Round a5: store orders and asm positions stay at 14.
- DataAccess_Call_ExportVCardCB (080b8900, C in out/wip/pss-mid9): 166 halfwords; ours keeps a cse'd 0xfc base and a
  zero in r9/r11/r12 across the CheckSendVCardBuf call, the original recomputes 0x130 as 0x154-36 with fresh `mov #0`.
  Unsigned kind, a local opp, a switch on response, -fno-cse-follow-jumps and reordering tried.
- fbusl2cTransport_Close (080c19c4, 31 halfwords) and fbusTransport_Close (080c2820, same body at 0x58/0x364/0x8e0): the
  original sets `ret = 4` in a delay slot, then branches over an out-of-line `return 3` block that the failing close
  call jumps back to. Early returns, a single `ret`, nested ifs and a `for (;;)` with breaks all lay it out straight.
  `for (;;)`, `while (1)`, `do while (1)`, `while (state != 99)`, `do while (0)`, a goto layout and the call inside a
  `while` condition do not give the out-of-line `return 3` block after the `bra`. Neither do a `fail: return 3;`
  label placed before the body (`goto start; fail: ...; start:`) nor a `switch (0)` case holding it (31-41).
- fbusl2cTransport_Deinit (080c25cc, 34 halfwords): with a `void *` parameter copied into a zero-initialised local
  after the null test (fbusTransport_Deinit's form) it still reorders its w[16..23] stores. Store orders, an unsigned
  -1 and storing through the parameter tried. One block from a scripted search of occupy and asm-use blocks at every
  statement gets 15 halfwords (out/wip/pss-low-b).
- fbusTransport_Process (080c2e68, draft out/wip/fbusTransport_Process.c; fbusl2cTransport_Process at 080c2008 is its
  sibling, not started): MsgQ_Get, a switch on the message type, then a switch on `state` (3..7) with the
  `GPhoneTimer_Pending(x6c)` timeout tail shared by three paths. The inner `switch (state)` of message 2 needs
  `case 0: case 1: case 2: goto after;` for the original's 0-based table (plain `break` cases are dropped). The
  original keeps a copy of `t` in r2 across the message switch, which a static inline message helper gives
  (`-helper.c`, its `evt` as a pointer parameter, 409/492) but its evt pointer is cse'd into r4; with a local `evt`
  in the helper the frame is 0x16a8 against 0x16bc (`-scoped.c`). Unsolved: the stack layout (msg @0, evt @12, a
  0x1668 block @32 of which 0x988 is copied for fbusTransport_Close, req @0x1688, req @0x1698, evt @0x16a8).
- sml_b64Encode (080d76dc): the original re-reads `in->len`/`in->pos` after the `len <= pos` return and computes the
  copy count as an int `min(len - pos, 3 - cnt)` before narrowing; ours keeps `out` in r8 instead of r9 and does not
  rotate the copy loop. Ternary, int temporary, MIN macro, `while (n)` and `for` loops all tried.
  The draft in out/wip is 157 of 192 halfwords; `break` instead of the early `return 1` (the `return 1` after the
  do-while serves both) gives the original's `bt`/`bra` over the return and an `__asm__ volatile ("" : : "r" (in))`
  at the top brings it to 61 (out/wip/be2.c). Still ours reuses the compare's loaded `len`/`pos` (cse follows the
  taken branch) where the original reloads them, and keeps `in` in r5 where the original copies it to r4; single asm
  uses of every variable at every statement change nothing more.
  Asm-run sweep: 61 to 58.
  Flag/expect sweep: no change.
- Base64_Encode (08104fc4, C in out/wip): 25/164 halfwords, block layout only: the original places the shared
  `return
  4` block of the main and pad loops inside the pad loop and the pad loop's `dst++` in a delay slot before its
  latch;
  it also reloads the spilled `i` before `src` after the EncodeChar call. Pad-loop forms and tail nesting
  don't move
  it. Reading `*src` in each case instead of a `c` local and a `char *q = dst++` copy fixed the rest.
  `goto fail` to a `fail: return 4;` kept in any one of the four places (so the others merge into that block) is
  worse (59-83), and single asm uses of every variable at every statement give nothing below 25.
- WBXML decoder (080da84c, the input feed after wbxml_InExt in wbxml_out.c's object, no gap: append it there; draft
  out/wip/pss-r3d/wbxml_InFeed.c, 673 of 776 halfwords, control flow first pass only): the loop over
  `wbxml_g.sub->type` (7, 8, 9 tested first, then a 1..6 `braf` table). The original's loop base is `0x83d4550 + 0x87c`
  built in registers, which `wbxml_g` declared as a member at 0x87c of an object at `d_083d4550` (smlc) reproduces;
  other paths load the 0x83d4dcc literal. The frame pointer (`mov r15,r14`) comes out of GCC unasked. Tags table rows
  are `{page, tag, pad[2], const char *name}`.
- RcssMsgReceive_AbProfileGetInfo (0810cff8, C in out/wip/unpark-pss-a9, 167 of 648 halfwords, 76 aligned lines):
  `RcssEnum_ToValue` `pure`, `-fno-if-conversion` and `if (msg->type == 4) { ok = 0; Error } else { Info; return
  3; }` fix the registers (`&imeiL` r11, `s` r12, `ok` r13) and the first 394 lines. Left: the list loop. The
  original keeps the cse'd list addresses (`&profileL` in r3, two in r11/r10, two spilled at 0x378/0x37c) for the
  `L = L->value` updates, tests `profileL` at the top, and walks `info.entry` from a base register advanced by the
  entry size each iteration (fields at +12, +13, +63, +103, +0x90, +0x94).
- AT_Process (08114d48, C in out/wip/unpark-a): control flow matches, 113/140 off in registers: the original has
  `at` r8, `len` r9, `line` r10 and builds `line+1` in a temporary on the `len <= 2` path, so `line` stays live; ours
  increments `line` in place. An if/else chain instead of the switch, a single return, goto vs nesting, line/len
  types, `*(line+1)`, a `line` copy and a hand-inlined helper don't change it. In the rewrite `len`, `ret` and `&cmd`
  share r9 and `&args` is r11 in the original.
  Asm-run sweep: 113 to 94.
  Flag/expect sweep: `-fno-regmove` gives fewer aligned lines (46) but more raw halfwords.
- AT_strtoul (08117080, C in out/wip/unpark-a2/AT_strtoul.c, 131 of 222 halfwords, all from one register choice): a
  24-bit BSD strtoul with `flags` (1 unsigned, 2 neg, 4 overflow, 8 any), `unsigned base`, a `switch` AT_isblank,
  `(base == 1) | (base > 36)`, nested `if`s for the `0x` skip and `(char)x - 55` for letters; everything up to the
  loop matches. The original keeps 25 in r12 and the `& ~0x40` mask in r3 (both hoisted by loop.c), reloading the
  in-loop `__udivsi3_i4` address into r7; ours hoists the udiv address too and gives it r3 (2 refs over 90 insns
  against the mask's 2 over 94), so the mask is rematerialised and every register after it shifts. 25 needs a local
  `lim = 25` set after `cutoff` (a plain constant is not hoisted); a `mask` local, an asm use of it (too strong:
  it outranks `acc`/`flags`), `%` for the limit, inline is*/toupper helpers and the loop/cse flags don't fix the mask.
- RcCtrl_GcfMsgMgr_Event_ServiceConnectCB (0811c974, first draft in out/wip/unpark-a3, 6 halfwords short, 48
  opcode blocks off): a `do { mutex; switch (closing); switch (state) } while (state)` loop over 17 states, with
  sRcCtrl_GetServiceDataPtrByName and RcCtrl_CopyRcModel inlined. The local RcModel is copied from an all-zero
  68-byte constant at 08309530 (an initializer GCC doesn't count as zero, likely `{""}`), and the zero stores to
  the other locals come before that memcpy, so the draft assigns it after the declarations. `renamed` is a
  `_Bool` (`!renamed` is `xor #1`) spilled to frame 92. Left: e/cmd swapped (r9/r10), the zero stores take a fresh
  r2 instead of `failed`'s r12, and the state bodies' delay slots and shared tails differ.
  Asm-run sweep: 692 to 581.
  Flag/expect sweep: `max-cse-path-length=2` gives 216 aligned lines but 686 raw.
- sPhone_OpenCallback (081294f4, 2680 bytes, first draft out/wip/unpark-pss-a6/sPhone_OpenCallback.c, 1324 vs 1340 halfwords,
  683 aligned lines): sPhone_RegisterNADEvents and sPhone_GetNADPower inlined; the event registrations fall through
  to the GPhone_Open part on error, the early GetString/GetInteger failures return 0 without freeing `resp`.
- sPhone_ProcessResponseOK (0812c620, 6562 halfwords): this entry is really sPhone_ProcessResponse (its own
  `sPhone_ProcessResponse(): ...` strings: NULL checks, ResponseMgr_GetRespStruct/Remove, NOK call when
  `resp->reason != 0`) with sPhone_ProcessResponseOK inlined (`sPhone_ProcessResponseOK(): ...` strings and its
  own NULL checks); `p` is spilled (frame 0x4bc, the Ghidra draft's 0x4a0). The a7 draft with real prototypes,
  the main switch in block order and the NOK inversions is out/wip/unpark-pss-a8/sPhone_ProcessResponse.c (5280
  of 6626); it still needs the outer/inner split written as two functions. Annotated asm (`*.an`) is in
  out/wip/unpark-pss-a6.
- sPhone_Callback (0812f964, 2644 bytes, C in out/wip/pss-r4d, 6 halfwords; sPhone_ProcessEvent and
  sPhone_ProcessInfoEvent inlined). Both helpers take `void *handle` and the callback passes `handle` to
  ProcessInfoEvent/ProcessResponse but its copy `p = handle` (set after `if (handle == 0) return;`, the spill at 84)
  to ProcessEvent; ProcessEvent's inits are statements `err = 0; compose = 0; name2 = 0; compose2 = 0; name = 0; p =
  handle;`; `flags` is a bitfield struct (`handsfree : 1` at bit 20, which keeps the `cmp/eq #1`); the call-list tests
  are `else if` chains repeating the condition (jump threading, not cse, drops the second test); case 0x1e sets
  `name`/`compose` after the strncpy and the `pbState` store (otherwise its store is crossjumped with case 0x20's).
  Left: the dial command's stores. The original loads the calloc address (`mov.l 0x81301d4,r0`) and zero (`mov #0,r2`)
  after `mov #24,r1` and stores type, id, arg, pos, flags in that order with the 1 (`mov #1,r3`) live before the pos
  store. Our code hoists `mov #0,r2` and the calloc load above the stores, and the pos/flags store order differs. All
  source-order permutations (with and without the union), `long pos`, field-type variants (int/long/pointer), separate
  zero variables, pointer-based stores, union wrappers, and temp variables for the calloc result don't change this.
  Zero and one pinned to r2/r3 without a barrier still leave the 0/24 and add/store order (8).
  Round a5: asm runs and asm uses of `p`/`err` (1-6, with and without a barrier) around the dial stores don't move
  them (8).
  Round a12 (2 halfwords, out/wip/unpark-pss-a12): the count loop as `if (state == 7) n7++;` fixes the `add #1,r4`;
  the dial block is `int z = 0; __asm__ ("" : "+r" (z)); cmd.id = z; cmd.type = 24; p->dial.pos = z; cmd.flags =
  1; cmd.arg.i = z;`. Left: the original stores arg `@(8,r14)` before `mov r14,r1; add #64,r1` and the pos store;
  ours stores pos first. Pair and full 720-order sweeps of the six stores, 131 int/long/pointer store-type
  combinations, volatile and `long` pos stores, and z/one pinned to r2/r3 (also 2, the `add #64` moves instead) don't
  change it.
  Round a13 (out/wip/unpark-pss-a13): the stores carry output dependences in source order (pos is an `int` through
  `p`, which alias analysis can't separate from `cmd`, and `arg.i` is alias set 0), so the order is the source's;
  `id, type, arg.i, pos, flags` with z pinned to r2 and the one to r3 gets the stores right. Left: the original
  issues `add #64,r1` before the pos store. Both have priority 19 (pos feeds the flags store by an output
  dependence), and sched2's tie-break prefers the store, which does not depend on the `mov r14,r1` just issued; the
  original's order needs pos not to feed the flags store. Raw `int`/`long`/pointer lvalues and sub-struct pointers
  for pos, arg and flags, a `long` pos, `cmd` through a pointer, `&p->dial` pinned to r8, and all 120 orders of the
  five stores over these forms stay at 2 or worse.
- sPhone_GetWriteError: named by an interrupted wave, but no draft exists in out/wip.
- sPhone_ReadPhonebookEntryCallback (081339e8, C in out/wip/pss-r4): the Edit callback's shape with a read arm in
  the cmd union (`type = 41`, book/first/last/entries/count). Frame and entry stores match with `respId` and the five
  lists declared first. Left: crossjumping keeps the InitList failure's `Err; err = 1` tail and sends the msg==0 and
  type arms to it, where the original keeps the msg==0 copy (0x8133a52) and also points handle==0 at its
  `bra; mov #1,r11` tail. `return 1` on that arm fixes the early code but gives `mov #1,r0` and an extra epilogue
  path; `if (err == 0 && Send(...))` after the InitList arm (the -thr draft, 106 halfwords) fixes it too but leaves
  the arm unthreaded. goto, nesting, inverted `if (err == 0)` and `return 1` everywhere don't.
- sPCtrl_GetInstanceNames (0813f394, C in out/wip/pss-r4, logic complete, plain parameters): the block at 0xcc-0xe0
  holds reload spill slots in pseudo order (the `bc` base on every access is reload's legitimised offset), not a
  struct. Ours spills only the r5-r7 parameters (frame 220). The original also spills the loop index and copies both
  stack parameters into slots of their own (frame 228), so their pseudos lost the REG_EQUIV to the incoming slot.
  A struct parameter, a local struct copy, volatile parameters or copies, and address-taken parameters don't give
  that.
- PhoneCtrl_Init (0813f644, C in out/wip/pss-r4e, first draft, 1594 vs 1554 halfwords): sPCtrl_CheckDefValues with
  sPCtrl_GetPhoneProperties and sPCtrl_GetModemProperties inlined, `err = 1;` before every error call, `void
  *const cfg` and `struct PhoneCtrl *const c` on all three helpers (gives the frame of 76). The prologue, the field
  init and the CheckDefValues entry match. Open: in the original the helpers' first `else if` chain (c, cfg, inst,
  name, InitInstData) is threaded to the return and crossjumped with the last error call (version too long), while
  the Name arms stay before an unfolded `if (err == 0)`; ours sends the chain to the Name/InitInstData error call
  (with `else { inst->type = 0; ... }`) or threads all but the fall-through InitInstData arm (`if (err == 0) {
  inst->type = 0; ...}` after the chain). `max-cse-path-length` 2-30 does not change it. Init store order
  (types, 5000, f58, f50, f54, info, owner, stop) not checked yet; the zero for them comes from reloaded `ret`.
- sPhone_ProcessNADPower (0813c9e4, 170 halfwords, C in out/wip/pss-r4, GetNADIODump inlined with split
  AddGCFAddr else-if arms): registers and the IODump part match; `union { int v; }` for the event value orders its
  store. Left: the OFF branch's `r != 0 && r != 3` error is inline in ours where the original jumps out (`bf` to the
  error, `bra` to the shared `tst r13`), which shifts every block after it; the CHECK arm's `nadPower = 1` store is
  crossjumped with ON's (`-fno-crossjumping` splits it but breaks the error tails). Inverting the test, swapping
  `err = 1` with the call and a goto to the dump test are worse. FUN_0804855c named Timer_Stop is a guess.
- sPhone_ResponseCallback (0813ce14, 2678 halfwords to the next entry; Ghidra-derived draft out/wip/unpark-pss-a7,
  2408): annotated asm in out/wip/unpark-pss-a6. Round a12: aligned, the draft is 1740 of 2040 lines off; the frame is
  0x2a4 (the draft's 128), with eight int locals at 0x210-0x234 and a flag at 0x238 zeroed in the prologue before the
  `param == 0` tests. The strings name the inlined helpers: sPhone_ParsePeikerFrame (calling
  sPhone_ProcessPSCFrame), sPhone_ParseBTPCFrame (sPhone_ProcessBTPCFrame), sPhone_SendGetHWVersionResp, and a
  `strcmp` chain over the response names (PhoneCtrl_SetHandsfree, _SetPhonePower, NetAccess_RegisterEvents,
  _GetPhonePower, _GetIODump, _StartUpdate/_TransferData/_FinishUpdate/_GetVersion) answering through
  SysCallMgr_RecvResp and sPhone_SendGCFResp. It needs a rewrite in that shape, not edits to the Ghidra draft.
- sPCtrl_Connect (08141828, 3612 bytes, first draft out/wip/unpark-pss-a6/sPCtrl_Connect.c, 1902 vs 1806 halfwords): a 27-state
  machine re-entered through the mode check under the mutex each round; sPCtrl_GetServiceByName inlined. The
  errors of states 1-4 share one Error + PCtrlDump tail, the others one Error tail; ours is 96 halfwords long.
- PCtrl_BssHfpRemoteFeaturesGet_Call (0814910c, 8 halfwords, C in out/wip/pss-r4): one address-taken local struct
  `{ req; void *arg5; int ret; } l` gives the frame (56) and the entry copy of the 5th argument; `switch (r)` with
  `case 0: { register int z __asm__("r1") = 0; l.ret = z; }` gives the `bt.s; mov #0,r1`, and `__asm__ ("" : "+r"
  (pVersion));` at the top the r10/r11 order. Left: `&l.req` is `mov #40,r4; add r14,r4` (reload of a REG_EQUIV
  pseudo that cse shares with the `l.result`/`l.ret` stores at the top) where the original has `mov r14,r4; add
  #40,r4`, and the `pVersion`/`pData` stores swap with it. Separate `req` and `{result, ret}` objects break the frame
  (102); `&l`, pointer stores and the cse flags don't change it. The `&l.req` form is cse sharing `frame + 40` because
  `req` is BLKmode in memory; an 8-byte `req` alone is an ADDRESSOF candidate and gets the direct `mov r14,r4; add
  #40,r4` (purge_addressof runs after cse), so the original probably has `req` separate with the 5th argument and
  `ret` as spilled pseudos (slots 48/52 in pseudo order). That needs a copy of the stack argument without its
  REG_EQUIV: a typed local copy (`int *pHfpResult = pResult;`), a wrapper around a `static inline` body (also with a
  `void *const` parameter) and the `max-cse-path-length`/`-fno-cse-*` flags don't keep it (cse merges the copy;
  path length 3 keeps it but breaks the rest). `{ result; ret; char end[]; }` after `req` puts `req` at 48.
  Round a5: flag, expect, asm-run and asm-use (1-6 per parameter, with and without a barrier) sweeps stay at 8.
- sNetAccess_UpdateThread (0814c194, 7 halfwords, C in out/wip/pss-r4b): everything matches but the stores after
  the `msleep(1000)`: the original loads `remain`'s 32 into r0 with the spill base in r2 (state's 1 in r3), ours
  takes base r1 and values r2/r3, and sched2 then hoists the strlen address into r0. These are reload registers,
  picked round-robin (`last_spill_reg` in reload1.c) over the spill regs, so the original made one more fresh
  reload register choice before this point. With `state = 1;` first and `written`/`nread` declared after `count`
  (their zero then comes from spilled `result`, reload r1) the stores match, but `result`'s own zero store moves
  ahead of them (2 halfwords). Declaration orders (all 720 of the six initialised locals), statement orders around
  the msleep, dead initialisers, `n`'s placement and the file-flag sweep don't give both. Getting here took
  `end` merged into `ret`, the `K\r` TryWait result in `left`, a `switch (state)`, `if (n->updDone == 0) if
  (timeout > 0)` nested, `Info(...); err = 1;` order and the final loop as `if ((sema = n->updSema) != 0) for (;;)
  { if (TryWait(sema) != 0) break; ...; sema = n->updSema; }`.
  Round a5: `state = 1; remain = 32;` in that order with one `__asm__ ("" : : "r" (n));` at the top of the MutexWait
  failure block gives the stores (2 aligned lines, out/wip/unpark-pss-a5/ut/UpdateThread.best.c), but that block then schedules the
  pool load of the message before `mov.l @r8,r4`, which dbr moves into the `bra` slot (the original keeps the r4
  load first and a `nop`). A use of the spilled `result` there instead costs a reload insn (3-6); typed `owner`
  copies, a pinned r4 and barriers bring back the 7.
- AT parser (C in out/wip): AT_ParamString (08158330) copies its stack argument `outlen` into a frame slot (try an
  address-taken local struct, WHOLE-BINARY.md section 8). AT_Parse (08157908) has a `negc id; cmp/eq #1` loop test.
  AT_ParseParam (08157a40) is a first draft (frame 16 vs 12).
- sSimService_ResponseCallbck (08156f60, 2084 bytes, first draft out/wip/unpark-pss-a6/sSimService_ResponseCallbck.c, 1000 vs 1042
  halfwords, 402 aligned lines): a strcmp chain over the eight call names at 0x2c-0x48 with the HnWr/HnRd
  SIMSrvr/SIMClnt and HnStrt/StopSimAP handlers inlined.
- sNetAccess_RecvSermuxPorts (08151234, C in out/wip): 3 instructions of scheduling in the descriptor fill (`q`
  reload early and `x->link.prev` before `x->port`; one or the other, not both). The draft behind that count is lost;
  the rebuild in out/wip/smsat/rs8.c (107 halfwords) has the frame right (24 bytes, `i`, `port`, `&queue` in slots 12/16/20
  from one local struct with the `MsgQueueStatus`; in the original those three are probably spill slots, see
  C-BYTE-MATCH.md) but allocates the port pointer and `rxq` pointer (r12/r13 in the
  original, swapped here) and the `rb` pointer (r10) differently; declaration orders of the pointers don't change it.
- sNetAccess_WriteCallback (08150bb0, 1248 bytes, C in out/wip): partial; frame-init zeros and `ret = 1` tails split
  between r0 and r1 where the original uses r0 throughout, which also stops its crossjumping.
- sNetAccess_ProcessThread (08151344, 1768 bytes, draft out/wip/unpark-pss-a9/sNetAccess_ProcessThread.c, 222
  aligned lines, 654 of 886 halfwords): the loop is the house `while (running != 0 && err == 0)`, the rx check
  calls GetTickCount before `if (rx->used > 15 || now - rx->tick > 99)`, the locals are declared without
  initialisers and zeroed as `err = 0; nread = 0; msg = 0; n = 0; running = 0; enc = 0; encLen = 0;` (`encLen`
  last gives the index-form store at 0x88), the memcpy goes through a block-local `b = n->rx`, and `k = 0` sits
  before `len = nread + pos`. Returns `arg`; the read length is `115 - pos` with an `int pos = 0` never changed
  (its REG_EQUIV constant is rematerialised as `mov #0; neg; add #115` and `add #0`). The ring log is a `goto`
  loop over a `{ pos; buf[256]; } *rg` reading `buf[k + pos]` (the address is reloaded as a sum, `mov r6,r1; add
  r14,r1`, like the original); the received data goes `if (running != 0) { Sermux or memcpy } else Info`, and
  Sermux_Receive is `void` here. Left: the original's reload registers rotate over r0-r3 (`err = 1` stores `mov
  #1,r3` through `@(r0,r14)`, `i++` uses base r3 and value r0), ours never spills into r3 (`-dg`: only `Using reg
  0/1/2`), so every round-robin choice after the first differs, and the crossjumped error tails follow. 600 random
  declaration and zero-statement orders, ring-body temporaries and multi-output asms on dead spilled locals don't
  add r3.
- NetAccess_Init (0814f688, 2478 halfwords, sNetAccess_CheckDefValues and sNetAccess_RegistrCallbacks inlined;
  draft 2414) and sNetAccess_NADPowerThread (08151cb4, 5200 halfwords, RunIOPort, writeCustomerID,
  CheckNADRecovery and StartSermux inlined; draft 5984): Ghidra-derived drafts in out/wip/unpark-pss-a7, annotated
  asm in out/wip/unpark-pss-a6. NetAccess_Init's field stores after `calloc(1, 0x904)` are Phone_Init's shape
  (`ret`, `if (pp == 0 || ...) ret = 1; else if ((n = calloc(..)) == 0) ...`).
  Round a12: NetAccess_Init rewritten (out/wip/unpark-pss-a12/NetAccess_Init.c, 764 of 2160 aligned lines off, the
  Ghidra draft 1455): `struct NetAccess` 0x904 with four `struct NADLine { char name[44]; int polarity; }` at 0xa8,
  the sermux ports and channel tables typed, `_Bool` fail flags (`xor #1`), both helpers `static inline`, the
  NADOpen call taking the four lines by value (four 48-byte `memcpy` libcalls) and one return. Left: `ret` spilled
  and `power` in r13 (the original the reverse), frame 0x1b4 against 0x1b8, and the main errors sharing one `Err;
  ret = 1` tail in the original. sNetAccess_NADPowerThread was only surveyed: frame 0x434, `arg` spilled at 0x3b8
  and three locals zeroed and one set to 1 in the prologue, 347 calls; its error strings repeat (16 MutexWait, 13
  MutexSignal, 9 EventMgr_Send sites), so the inlined helpers are called from several places.
- SimService_Init (08154834, 1KB, C in out/wip/unpark-a3, 568 vs 572 halfwords, ~40 op lines off, all strings
  and callees named): control flow and the field-init stores follow; the helpers' errors are `Err(...); fail = 1;`.
  Left: registers. The original keeps `owner` r13, `info` r12, CheckDef's `fail` r10, `s + 124` r9 and the
  CheckDef copy of `s` in r8, and spills the calloc result to frame 28 (reloaded only for the strcpy error) besides
  the address-taken `s` at 12; ours has one pseudo for the calloc result and the helper's `s` (cse knows `s` in
  memory equals it), keeps it in r12 and spills `owner` (frame 36 instead of 40). `const`/`void *` helper
  parameters and a separate `m` register local (worse, 317) don't split them. MediaRm_Init's shape (`ret` r11, `calloc(1, 0x704)`, field
  inits, `SimService_DeInit(&s)` on a local `s` at frame+12, `*pp = s` at the end) with sSimService_CheckDefValues
  (fail r10; `cfg == 0` kept as a spilled `movt` flag reused by the helper, else-if chain StringListSize/Name/calloc
  `buf88`/strcpy) and sSimService_RegCallbacks (fail at frame+32, Phonebook_RegisterCallbacks' loop over the
  16-byte table at 083b1934 with `name + "_" + msg` built by calloc/strcpy/strcat, then RespMsgListenerSrc
  08156f60 and EvntMsgListener 08156d80) inlined; then ThreadCreate of the timer and process threads.
  Asm-run sweep: 428 to 357.
  Flag/expect sweep: no change.
- GPhoneSrv_SyncLines (0815bbd8, 1508 bytes, C in out/wip/unpark-a3, 756 vs 754 halfwords, ~50 op lines off,
  registers right): compares `lines[7]` (0x3684) with `prev[7]` (0x2c90) into a per-line `changed` mask, counts
  lines per `used` state into `cnt[10]`, copies lines to prev, updates `active`, sends one 0x174-byte message per
  changed line (`GPhone_SendBlob` type 6, `more = --n != 0`), packs `cnt` into the bitfield word at 0x40a0 (with an
  empty `for (i = 0; i < 10; i++);` before NotifyParam(2)) and notifies the current line and `lineUsed[i]`. The
  lines are `d->lines[i].x` throughout (a line pointer local adds `+124` bases); `f4078`/`f164` need a type other
  than `int` so the `f4078` load hoists over the field stores. Left: scheduling in the prologue (`active`'s `and #1`),
  the first loop's `i++`/`cnt[]++` interleave, the changed-count loop (`tst; subc; add #1` in the original; `!= 0`,
  `? 1 : 0`, `!(== 0)`, `1 - (== 0)`, `> 0` give `negc`), the message fill order and the bitfield masks' order.
  Retry: `{ int t = changed == 0; n += 1 - t; }` gives `movt; sub` (fewer diffs, 276 raw) but not the original's
  `tst; subc; add #1`; `-(changed == 0) + 1` in a temporary gets the `subc` but moves `i` to r13.
- SmsPdu_DecodeAddress (0815a568, C in out/wip/smsat/SmsPdu_DecodeAddress.c, ~115 halfwords): the BCD digit loop; the
  original keeps the nibbles in frame slots (16-byte frame: pointer 4, loop counter 8, low nibble 12, high nibble 1),
  stores the low one into slot 0 only after the loop, reloads the converter address each iteration and indexes `out`
  with the separate `idx` (`out[idx]`, `out[idx + 1]`, `idx += 2`). The `toa` switch needs `int t` (signed `cmp/gt`).
  volatile `lo`/`hi`, a `nib[2]` array, and separate arrays for the low (slot 12) and high nibble (slot 1) with
  `d[0] = e[0]` after the loop tried.
- SIMClient_callback (0815ebe8, C in out/wip/pss-r5b/SIMClient_callback.c, 13 halfwords): two
  `__asm__ volatile ("" : : "r" (c));` (before `if (ev == 0)` and before the `switch`) give the original's ev r9 /
  c r8 (c needs 8 refs to outrank ev's 7 over a shorter range). Left: copyprop (`-fcprop-registers`) rewrites the ev
  reads before the first call to r4 (`tst r4,r4`, `@(8,r4)`), the original reads r9 throughout while its c arguments
  are still `mov r5,r4`; `-fno-cprop-registers` fixes ev but turns those into `mov r8,r4`. The asm before the test also
  hoists `mov r5,r8` into the prologue (the original copies c in the range test's delay slot). A `self = c` copy for
  the callback, pins, `void *` parameters, local copies, `default` first, an unsigned switch and wrapper shapes tried.
  Retry: one asm use of `c` before the `switch` alone already gives ev r9 / c r8 (15: the c copy goes to the
  prologue and ev's reads to r4). Two uses over 11 positions (cases, default, end) are no better, and a `self = c`
  copy for the callback, with or without `-fno-cprop-registers`, is 59-60. Runs of empty asms after every statement
  don't move it.
  Round a5: a laundered or copied `self`, `k` pinned to r5, `const` parameters, a copy of `e`, asm uses of `ev` and
  `-fno-cprop-registers` with each: none below the stored 13.
- Sermux_Receive (0815cf18, 612 bytes, C in out/wip/unpark-a3, 19 of 306 halfwords, right size, all registers
  right): one `n` for the case 3/4 length, the FCS header length (`n = f->len > 127 ? 4 : 3`) and the frame length
  (computed before the FCS compare) gives the spilled `len`/`step` (frame 200 with `out[0xc0]`); `*f->wp = c;
  f->wp++;` as two statements, case 1's `d` block-local with the good path first, cases 3/4 as nested `if (n != 0)
  { if (n > 180) err else 5 } else 6`, `step = len >= left ? left : len`, and `unsigned long errors` (alias set
  apart from `state`, which schedules the `mov #5` first). Left: the loop-exit `bf.s` takes `mov #6,r1` in its slot
  where the original takes the step's `mov #1,r0` (also the return value, so the epilogue's own `mov #1,r0` goes).
  sched2 orders the epilogue `add #100` before `r0 = 1` by fixed priority; the original's return set probably sits
  in a block of its own (a second jump to the return label). `for`/`do`/`goto out`/`for (;;) if (len == 0) return
  1`, `int ret`, `step = 1` initialisers and the file-flag sweep don't give it.
  Retry: the RTL exit is one `bt` to the epilogue that SH's machine reorg splits into `bf/s top; bra epilogue`.
  dbr fills the `bra` first (simple pass, the epilogue's leading `add #100`), then the `bf/s` from the loop top,
  where it skips `mov #1,r0` and takes `mov #6,r1`; the original takes `mov #1,r0` there, after which the
  epilogue's return set is redundant. sched2 orders the loop top the same in both. A return value pinned to r0
  behind a volatile asm puts `mov #1,r0` in the `bra` slot (19), `return step` with `step = 1` before the exit test
  (296), `char`/`unsigned` returns and barriers at the loop top/bottom don't help.
  Round a5: `__builtin_expect` on the loop, switch, FCS, error and `left` tests, do-while and goto exits,
  `ret`/`one` variables and `return step` forms leave the `bf.s` slot on `mov #6,r1`.
- DialUp_GetGPRSContext (08161f20, C in out/wip/pss-r5c, 323 of 440 halfwords, 12 bytes short): `AT+CGDCONT?`
  over `/dev/<device>`, then two passes per `+CGDCONT: ` line (pass 1 sizes and reallocs the 24-byte entry array
  with its strings behind it, pass 2 fills it). Control flow and the two `switch (field)` (jump table for the field
  pointer, then the 3.4 case bit test `0x31`/`0x0e`) are right; register allocation is not: the original keeps `p`
  in r9 with `device`/`fd`, `sp` r10, the bit-test value r11 (also its known zero for `strs[n] = 0`), `strs` r12,
  `ip` r13, and `field` in r3 through caller-saves (`@(36)` around the calls), with `total`, `pass`, `start`,
  `strl`, `stop` on the stack. Ours gives `field` and `p` callee-saved registers and spills `strs`. Flag sweep moved
  nothing.
  Asm-run sweep: 323 to 260.
  Flag/expect sweep: `-fno-crossjumping` gives 211 aligned lines, raw no better.
- GPhoneLoader_Poll (08162d2c, 1148 bytes, C in out/wip): first drafts; the original frame (0x128) holds two
  128-byte trace buffers and address-taken `line`/`code` from an inlined ReadLine. Flat C gives 0x118, static inline
  helpers 0x144 with extra spills.
- btlink_devctl (081d5550, C in out/wip/btlink_devctl.c): reshaped. Case 0 and case 1 are inline helpers whose
  results go to `ret` through one shared `mov r0,r9` (write(c, ptr, arg) with `ret = -1; if (r == 2) ret = n; else if
  (r == 11) ret = 0;`, pair(c, ptr) owning `a` with nested `if (c->f4 == 0)`, `if (e) {...} else {...; return ret;}`),
  the messages are block-scoped per case (`case 4: { struct btlink_msg m4; ...`, that gives the frame), case 6 sets
  `ret = 0` after its `if`. With `-fno-if-conversion` only case 0's ifcvt'd `subc r9,r1; not` and case 1's first exit
  differ (29 of 278); with if-conversion case 0's tail is `mov r1,r0; bra; mov r0,r9` against the original's `bra;
  mov r1,r0` and the shift runs on (207). An asm block after case 0's assignment gives 41; a second block search, the
  result shapes `-(r != 11)`, `(r == 11) - 1`, `ret = n; if (r != 2) ...` (12 forms) and the flag sweep don't move it.
  The connect arm returns `r9` in the original where ours folds `mov #1,r0` (an `"+r"` asm on `ret` fixes that alone).
- sppch_sdpParse (081e88c8): the 0x111e/0x111f retry reproduces the stack copy of the first result, but the original
  keeps `ret = 1` live in r13 and loads the stack copy into r2, so both paths cross-jump at the length compare; ours
  loads it into r0 and merges only after the first store.
- bt_hciEventIn (081ea838, C in out/wip/rp2-btcore with its btstack.h diff naming `aclMtu`/`scoMtu`/`bufCmd`/`f241e`,
  86 of 386 aligned lines): HCI event dispatch. Case order 19, 3/44, 5, 15 (`q++`, falling into) 14, 16/26, 0xff; the
  completed-packets loop as `for (j = 0; j < n; j++)` over `q + j * 4` (loop.c makes the `dt` counter and pointer);
  the Read Buffer Size reply as a helper with an `if (*r == 0) { ... } else kick` body; the tail's event struct in a
  one-member union (keeps the `len` spill reload behind its stores) and `params = q - (ev == 15)`. Left: `q`/`ev`
  in r10/r11 (original r11/r12); cse keeps the 0xc33 opcode in r13 for the later `bt_coreQueue(0xc33, ...)`
  (`--param max-cse-path-length=3` stops it, 93) and folds the helper's `r + 4` into `q + 7` where the original keeps
  `r = q + 3` in r13 and computes `&bt_glob.aclMtu` before the call (a `g = &bt_glob` pointer, `T *const` and a
  `(q, r)` helper don't change it). The flag sweep is no closer.
  Round a5: flag and `__builtin_expect` sweeps with the header diff applied stay above the stored draft.
- bt_hciReqFind (081ec3c4): the inlined request compare keeps its result in r0 and loads both type bytes before
  extending them; ours keeps the result in r2, if-converts `a->f28 == b->f28` to `movt` and orders the cases
  differently.
  Retry (draft in out/wip/bt_hciReqFind.c, 67 of 86): a static match helper with explicit returns and case 17/38
  before case 26 gets the dispatch and block layout; left are `r`/`list` in r10/r9 (original r9/r10), the result in
  r1 (original r0) and a copy of `r` used for case 26 where the original uses `r` itself and copies it only into r4
  for bt_memeq. An inline bt_memeq helper, `const` parameters, `inline` and one `||` type test don't change it.
  Asm-block search: bare uses of `b` and `r` take 22 to 14, 4 rounds to 11 lines, no match: the shape is off.
- bt_hciInitSeq (081ed110): the original zeroes two frame words at entry from two separate `mov #0` registers and
  saves r10 for case 8; ours shares one zero and reuses it for later byte stores. Cases 2-4 share one `mov #0,r5`
  tail, and case 8's `cur` base differs. A separate initialised local and `a = b = 0` did not help.
  Asm-block search: a `step` use and a bare `0` use take 41 to 28, 4 rounds to 27 lines, no match: the shape is off.
- bt_muxTxNext (081f76a4, C in out/wip/pss-bt2, 84 of 198 halfwords): round-robin over the mux DLC list. The loop
  matches with the empty-queue test written in the `while` condition (`while (txq empty || !ready(m))`, threaded
  straight to the advance) and the rest of the readiness test as a static inline that returns a materialised flag
  (`if (x) return 1; return 0;` for the credit check, `?:` for the 0x10 bit); an `__asm__ volatile ("" : : "r" (m))`
  before the `dl_pop` puts `m` in r10. Left: after the loop the original computes `&bt_glob.mux[m].f104` once into
  r11 before the state tests and reloads `*r11` after the calls, and its two failure tests share the `flags &= ~8`
  tail; ours indexes `@(r0,base)` and recomputes the base after `dl_pop`. A `struct dl **cur` local, the after-loop
  expressions without `d`/`c` and the asm elsewhere are 90-128.
  Retry: a `struct dl **cur = &bt_glob.mux[m].f104` after the loop (the original's r11) folds into one
  `G + 0xf1b4` constant and loses the shared `G + m * 0x760` base (r9) that f13c and the flags use after the calls;
  the volatile asm on `m` flushes cse there. if/else, `goto out` and nested forms with `cur` are 112-175; the
  asm-block search (two rounds, m/start/c/d/f/cur) reaches 85 from the plain draft, so the shape is still wrong.
- bt_chCreditSend (081f74bc): over 200 lines. The original zeroes r10 in the prologue and keeps it for the frame's
  `credits = 0` store far below, holds `&c->f51`/`&c->f52` in r11/r12 and indexes the DLC flags as `@(r0 = 0xf0b8,
  &bt_glob + (m * 118 + j) * 16)`; a zero-initialised local and a single flags load did not reproduce that plan.
  `-fno-optimize-sibling-calls` gives 188 of 195; the other flag sets (cse path lengths 1-30 too) do nothing.
- sdp_deCheck (081fa3d0, C in out/wip/sdp_deCheck.c, 13 of 152 halfwords): `p += hl` in the container loop puts `p`
  in r9; `if (c) goto yes; goto no;` with shared `yes`/`no` returns keeps the nil/UUID/text tests branchy (plain
  `return 1/0` pairs become `movt`/`subc` store-flags; the original has none). Left: the original returns straight
  into the epilogue with `r0` in delay slots (`bt.s; mov #0,r0; bra; mov #1,r0`) and gives the loop's `return 0`
  its own `mov #0,r0; bra; add #4,r14` block; ours routes through the label blocks. Return types char/short, label
  orders, `goto` for each of the loop and length exits, a `ret` variable and `-fno-if-conversion` don't fix it.
  Retry 2: plain returns with `-fno-if-conversion` (143), `goto no` for the loop's `return 0`, `yes`/`no` label order
  (33) don't separate the loop's `return 0` block.
  Retry 3: the postreload RTL already has the original's blocks; flow2's crossjumping merges the loop's `return 0`
  into `no` and the default `return 1` into `yes`. `--param max-crossjump-edges=5`..`7` (no crossjumping into the
  epilogue) with `goto yes` after the switch keeps both (13): left is the shared case test, `bt yes` falling into
  `no` where the original has `bf no; bra yes` with the loop's `return 0` block between (loop.c puts it after `no`).
  The 1024 `goto`/`return` forms of the four case tails, label orders and the loop exit as `goto no`/`return r`/
  `break` don't move it.
  The asm-block search on the 13 (all statements, p/len/depth/n/i/hl) does not move it.
- sdp_reqValid (081fa680): first draft at 212 lines. `p`/`len` sit in r10/r11 (ours swaps them), the failure exits
  share one `bra; mov #0,r0` block, and the original stores the attribute byte count into the same stack slot as the
  data-element header length. Draft in out/wip/sdp_reqValid.c; the cse flags reach 196 of its halfwords at best.
- bt_muxSend (081f6a28): header written backwards with `((u8 *)f)[57 - n--]`, the original keeps `m` in r11, `dlci` in
  r9 and the frame in r10 where ours swaps them (r10/r11/r9), and its block layout differs after the length bytes.
  Declaration orders, `n` as ternary or `(len > 127) + 3`, and a `void *` frame parameter did not change it;
  `-fno-cse-follow-jumps -fno-cse-skip-blocks` is 149 of 196 and still has the register swap. The original's address
  and control bytes are if/else arms each storing `[57 - n--]` with `dlci` shifted in place (`shll2 r9` per arm, `or`
  at the join); written that way (also `dlci = dlci << 2 | 3`) it is 167 plain, the swap unchanged.
  Retry: the draft in out/wip/pss-bt2 is 196 plain, 149 with the cse flags; the asm-block search reaches 141 (an
  `n` block after the length bytes) or 144 (`"+r"` on `dlci` at the top, which moves the frame to r9 but not to r10),
  so the if/else-arm shape is still the thing to rebuild.
- bt_lnkReqDrop (081eed44): 38-case switch. The original saves r9 but never uses it and shares one `return 0` block;
  compare cases return through `bt.s`/`bra` pairs. An `int ret = 1` returned everywhere saves r9 but keeps it live;
  plain `return 1` drops the r9 save; a `ret` set per case uses it.
  Retry: `nothrow` on the earlier callees and the flag sweep (`-fno-if-conversion2` 146 of 198) don't change it.
  Asm-block search: no block improves it (51 lines).
- GRemoteCtrl_Process (081079b4, C in out/wip/GRemoteCtrl_Process.c, gremotectrl.h changes in
  out/wip/GRemoteCtrl_Process.gremotectrl.h.diff): the first draft (6 halfwords, out/wip/pss-high10) is lost; the
  rewrite has the right control flow (single `ret` exit, `rx` as `char`, `f92ec` unsigned) but is 157 halfwords
  off, 91 with a block-local `struct GRemoteCtrl *g = grc;` used for every access after the `swdl` test
  (out/wip/GRemoteCtrl_Process-alias.c). What is left there is allocation: the original gives r9 to `grc` and r10
  to the copy (rx, `f92ec`, RxLine link) and reloads 0x8ee8 for each use (r1 for the read argument, r0 for the
  `rx[0]` test and the terminating store), ours keeps 0x8ee8 in r10 across the read call and the copy in r9. Single
  and pair flips of which accesses use `grc` or `g`, the read and the timers as inline helpers, and the retry
  timer's `t = f28; if (t > 0 && (f28 = t - 1) == 0)` with `cfg.f24 = t` are in that draft.
  Round a5: `void` Poll/Step and `two = 2;` before the else arm's SendError2Router give 24 aligned lines
  (out/wip/unpark-pss-a5/grc4.c). All 512 `grc`/`g` combinations compile alike (cse merges them); an inline read helper and flag,
  expect and asm-run sweeps don't move the 0x8ee8 held across the read call.
- bt_l2chCfg (0822891c, C in out/wip/btcore, 51 of 340 halfwords): the configuration events (4 request, 5 response,
  18 done, 23 retry). Case 4 and 5 bodies are static helpers (their parameter copies are the original's spilled `c`
  and the `mov r4,r12` copy for bt_l2discReq), the option writes go through `o = c->opt` (alias set 0, so `c->reg` is
  reloaded). `p = bt_glob.sigPkt + 8` before `n = bt_glob.sigLen - 4` gives case 4's r8/r9 registers, and case 18
  inline in the switch with `c->flags |= 2` gives its `f & 0x30` in r2. Left: a `ret`/`o` register tie, case 5's
  `a & 1` constant in r0 (ours r1, which move2add turns into 0x80) and the `mov r12,r4` schedule, and the
  bt_l2sigSent tail, which ours crossjumps with case 23. Callee return types (void/int for sigSent, confRspSend,
  confReqSend, chDeliver) and three case 23 if/else shapes (48 variants) don't separate the tails.
  Retry: the asm-block search brings it to 51 (draft refreshed): `__asm__ ("" : "+r" (c));` after `bt_l2cfgRsp(c);`
  in case 5 and a bare `__asm__ volatile ("" : : "r" (p));` after the option loop in bt_l2cfgReq. Left is the
  case 18 `bt_l2sigSent` tail crossjumped with case 23's (the original keeps three sibcall epilogues);
  `-fno-crossjumping` is 212, and a function-pointer `?:`, an `f` local and nested/early-return forms of cases 18
  and 23 stay at 51.
- bt_scoConnRequest (081f17a0, C in out/wip/btcore, 75 aligned lines): the link search keeps `l` in r2 where the
  original computes it in r0 and reloads it from the frame for bt_os_memeq, which shifts the loop exit and the
  `fail`/`l + 64` registers (r9/r8, original r8/r9); the abort block stores `tmrCb` through the `bt_glob` register
  (`@(r0,r3)`) where the original loads `bt_glob+0x13c`. Loop forms, index types and a `g = &bt_glob` pointer at
  function or block scope don't fix it.
  Retry: `nothrow` on the earlier callees and the flag sweep don't change it.
  Asm-block search: a `fail` occupy and an r1-pinned `l` block take 50 to 34, 4 rounds to 26 lines, no match.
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
  Retry: the asm-block search on `c`/`ev`/`r`/`why` gets 179, but its best block (an asm after case 5's
  `bt_l2chCfg(c, 4)`) turns the original's sibcall into a call, so it only points at the case 5/6 region.
- The SAP driver event state machine (08164984, 640 halfwords with pools, frame 180; C in
  out/wip/unpark-pss-b6/SapDrv_Process.c, 600 halfwords, 556 differ): `d == 0`, then `open = d->open` (kept in r12 for
  the `link.cause == 30` store) `!= 1` return 0; MsgQ_Get(`d->q`, &msg) with `n < 0` and `n > 0` tested apart; the
  message handling is an inline taking `d` and `&msg` (the original copies both): `result != 6` goes through a byte
  jump table (0: codes 22/23 with SendDisconnect/SendConnect and `f28 = 2`, 2/3: SetLinkState by `code == 23`, the
  rest SetLinkState 3), `result == 6` with `simapResult == 16` takes the `link` bit-fields (role, conState, cause)
  and a byte table on `d->state` 2..6. Then a halfword table on `d->state` 2..6 (Receive while idle, the
  discPending/discImmediate timers at `sub + 0xc`/`0x10`, the retry count `f28`, callbacks with a `{3, 0}` event).
  The frame is event 0, msg 16 (144 bytes), a second event 160, the Receive length 176, as in the draft. Left: the
  register naming (`d` r10 with its copy r9 in the original, the reverse in ours) and the arm layout after the
  first table.
- sChat_Run (0816584c, 562 halfwords, C in out/wip/unpark-pss-b6, 552 of them, 468 differ): the chat-script
  interpreter. Decoded: `m->rxBuf`/`rxLen` (0x100/0x108) cleared, `timeout = 10000`, the line buffer is a 50-byte
  local whose address and size go into `m` (0x10c/0x110), GCFStrArray_Init of the ABORT list and TimerInit(`&c->timer`,
  1000) (`ret = 1` on failure), `c->state = 1`, a SemaTryWait drain loop (`rc != 1` fails, the original builds it with
  `negc`), then the token loop: TIMEOUT (`atoi * 1000`), ABORT (list add), WAIT (FUN_08049180, a sleep), ESCAPE
  (PutItem without CR), `""` and a matched expect send the next token with PutItem(…, 1). The expect is TimerStart
  with sModem_RxTimeoutCB, a read-line loop (CR ends the line, a byte comes from the rx buffer or after an inlined
  modem copy of send_driver_rx_request plus SemaWait), ABORT strings and the expect string matched by strstr,
  TimerStop. The end is `if (ret == 0) c->state = 1; else if (c->state == 1) c->state = 5; return c->state;`. Left:
  the frame (original 116, ours 108: the original spills more of the expect's values) and register allocation; the
  original uses one register for `tok` and the 0/1 result and its zero for the entry clears.
- sModem_Common_RespCB (0816635c, C in out/wip/unpark-pss-b2, 110 of 222 halfwords): register allocation. The
  original keeps the spilled `ret` in r7 for the data/len zero stores and decode's 5th argument, and its `m == 0`
  path branches into the shared `ret = 1` tail. It has two error tails storing `ret = 1`, one from r1 (busy,
  getError, calloc, `m == 0`) and one from r7 (getData, error, both decodes). `SendError; ret = 1` order,
  `error = 0` set before `ret = 0` and reusing `buf = rx->buf` give the best. Declaration orders, the
  decode/calloc chain shapes and all 128 before/after placements of `ret = 1` around the SendError calls don't.
  Retry: ours groups decode1 with busy/getError and calloc with decode2 (reload picks r3 for one tail, r7 for the
  other), not fixed.
  Retry (unpark-pss-b6, out/wip/unpark-pss-b6/g_modem.c): a greedy search of barrier-free hard-register dummies
  (an uninitialised input or a def/use pair per statement, variable and register; r1/r3/r7; `sweep.py`/`greedy.py`
  there): 110 to 51 halfwords (an r3 `in` dummy on `len` before `rx->len = len`, an r1 pair on `buf`), then flat.
  Retry (unpark-pss-b9): left is the `"+r" (len)` dummy writing `len` back to its slot (`mov.l r1,@(8,r14)`) where
  the original only reloads it into r3 in the `bf.s` slot; the same dummy on a copy of `len`, `"r"` inputs and an r3
  local holding `len` lose the allocation it buys (37-46).
- SapDrv_Response (081643bc, C in out/wip): 184/358 off and 6 bytes short; control flow, switch and strstr chains
  match. The two number-parse loops differ: the original keeps an extra copy of the found pointer, loads s[7] before
  s[8] and adds a redundant `exts.b`; its sap_role block does `mov r0,r2; add #9,r2`. A static inline parse helper
  (`SapDrv_Response_inline.c.txt`) gets the load order but swaps `str` and the strstr pointer (r8/r9).
- AC75_Dial (0816a03c, draft lost): 258/1020 off, structure decoded (0x2e4-byte frame buffer, dial-code switch,
  inlined debug helper at case 28, final status switch). The original keeps a zero variable in frame slot 0x2f0 and
  reloads it for several stores (ours folds it), branches separately on `d == 0 || code == 0`, and builds
  `t->f8 != 0` with `negc`.
- AC75_HandleLine (0816e034, draft lost): structure right; a `static __inline__` response helper taking `ctx = {&p,
  &status}` by value gives the original frame (p@0x368 ... ctx@0x37c, `d` spilled) but registers and the else block
  order are off. `req->code` must be unsigned.
- Mds_Dial (0817bc08, C in out/wip/unpark-pss-b3, 283 of 782 halfwords): `IsCode == 0` dials, else
  `GPhoneSrv_GetType`, `flags &= ~8`, `if (t->f8 != 0 && level == 0) ss.code = 0; else { sprintf; GPhoneSs_Parse;
  if (ss.code == 28) { ss.code = 1; st = 3; dbg(...); } }`, `if (ss.code == 0) st = 2;`, `Mds_SendParam(d, 26)`,
  then `switch (st)`. The debug block is a `static __inline__` helper with `if (p == 0) return; if (code == 0)
  return;` (an `||` merges them), which also gives `st`/`req` frame slots and the `level == 0` reuse in r12.
  Left: the original keeps a separate prologue zero in r10 for the two `dialing` stores and `ss.code = 0`, ours
  reloads `st`'s 0 from its slot, so level lands in r10 instead of r13 and the sprintf address is cse'd into r13.
  A `zero`/`lvl = 0` local (before or after `st`), `st` assigned later, volatile `st`, the 28 check after the
  join and the file-flag sweep don't give it.
  Retry (unpark-pss-b10, out/wip/unpark-pss-b10/Mds_Dial_pb.c): the pair-move sweep gets 272.
- Mds_PbDecodeUcs2 (08179590, C in out/wip/unpark-pss-b4, ~200 of 232 halfwords): `"80"` (strstr `"FFFF"` then
  FUN_08046bc4, else gsm0_To_utf8), `"81"`/`"82"` (malloc `len / 2`, hex decode, Mds_PbDecodeUcs2Ext with base
  `buf[2] << 7` or the u16 at `buf + 2`) and a gsm0_To_utf8 fallback, each a `static __inline__` helper; strncmp's
  address is cse'd into r12. The original keeps in r8, out r9, len r10, max r11, copies `in` to r12 (and `out` to
  r13 in 81/82), shares one gsm0_To_utf8 call between the `"80"` path and the fallback and computes `end - p`
  from a `p = in + 2`. Pinning in/out/len/max (all 16 subsets) gets the prologue but not the helper copies.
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
  Retry (unpark-pss-b6): no `slot` local (`d->slot.code` twice, 202) and `slot` from a `static __inline__` getter
  (205 or 16) don't give the late spill.
- Psc frame dispatcher 08185ec8 (2.2 KB, first draft out/wip/unpark-pss-b8/Psc_HandleFrame.c, 295 of 1034
  aligned lines): `(struct Psc *d, unsigned char *f)` returning `res`. `ret = 4`, the
  Psc_FrameType result as `unsigned int` (the tree compares unsigned), `f104c` cleared (and `f1040 = 8`) unless
  type 0x180; with `d->state` (0x1034) set, a switch on `(unsigned int)f[2]` copies the reply bytes into
  `d->info` (0x58) through a `p = f` copy and a running index `i`; otherwise a switch on the type sets the
  0x104c..0x1055 flags, the SIM state, Psc_SetParam3/9 and `ret` (0 done, 1-3, 4 pending, 5/6 none); the tail
  completes (0-2), restarts (3) or re-arms the timer (4) of the current GPhoneTask job and sets `f104d = 1`. Ours
  is shorter; left is the type tree, which balances differently from 0x116 down (the original splits at 0x110, ours
  at 0x111), and the register order (original d r10, ret r11, state r9).
  Retry (unpark-pss-b9): the remaining difference is the case set: balance_case_nodes counts ranges twice and picks
  the pivot by count, so the original has one more case node below 0x110 or one fewer above. Reading the original's
  compare constants per tree node gives the missing or extra label.
  Retry (unpark-pss-b10, out/wip/unpark-pss-b10/Psc_HandleFrame.c, 312 to 44 aligned lines): the tree matches with
  `case 0x158: ret = 4; break;` as its own arm before 0x159's (also `ret = 4`), and two own arms `case 0x402: ret =
  6; break;` and `case 0x403:` (any value above 0x401 works) that behave like `default` but are not stripped; `info`
  declared after `p`. Left: crossjump/layout of the `ret = 0` tails (the original's case 9 and 0x117 branch into a
  `mov #0,r11` block placed between the 0x219 and 0x400 arms; moving the `ret = 0` group there is worse), 0x127's
  `f[7] == 1` with an `extu.b` the original keeps, 0x219's `f[10 - j]` loop that ours strength-reduces (int/char `j`
  and index forms don't change it), and 0x400's zero bytes stored from the type register (r2) where ours uses `state`
  (r9).
- Psc_FrameReadAck (08186d7c, C in out/wip/pss-r5, 11 halfwords): the ack-frame arms after the checksum compare
  only. The original issues `mov #4,r1` before the `r14+6` address of `ack[2] = 4` (so dbr takes it from both arms
  into the `bf.s` slot) and `r14+7` for `ack[3]` before the `f[0x209]` store; ours computes each address first.
  Statement orders of the three stores (36 tried, best 8), a value local, a hard-register value and the
  cse/crossjump/sched flag sweep don't give it.
  Retry (unpark-pss-b6): `d->frame[0x209]`/`[0x207]` instead of `f[...]` (84-88).
- SieHfp_InitSeqDone (081883c8, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_UrcCpin. Needed so far: `while (cmds[i] && strncmp(cmds[i], s_cnmi, 7) != 0) i++;`, an int-declared
  GPhoneInd_QueryCIND and an unsigned `type`. Best draft (out/wip/unpark-pss-b3, 98 halfwords, mostly a 2-byte
  shift): `struct SieHfp *p = h;`, `if (type != 1) { loop; Cnmi call } else Sms1 call`, a case 2/0/3 switch. The
  original's `bf loop; add #-8,r15; bra X; mov r11,r4` against our `bt.s X; mov r11,r4` looks like a far-branch
  stub; inline helpers, goto/ternary forms and the flag sweep don't give it. The stub occurs only in these three
  functions, in the same inlined block (type test, Cnmi loop, the two FUN_081a588c calls), so it is one shared
  helper or macro. It is no far branch: the sms1 call is split after its push and the `r4 = p` copy (stub `add
  #-8; bra D; mov r11,r4`), D (the rest of its arguments) sits after the Cnmi call and falls into the call both
  share, so the two halves were separate blocks before sched2. A `t == 1 ? SmsCmds1 : CnmiCmds` argument to one
  call does evaluate the test after the push (`add #-8; cmp/eq #1`), but nothing threads it (draft
  `SieHfp_InitSeqDone_tern.c` in out/wip/unpark-pss-b4); `cmds` locals, an early `return` and `== 1` order
  don't either, and `-ftracer`/`-fsched2-use-superblocks` only move other blocks.
  Retry (unpark-pss-b5): the ternary with the Cnmi loop as an inline returning `CnmiCmds` (153), `do { if (t == 1) {
  sms; break; } ... } while (0)`, `for (;;)` with breaks, gotos in both directions and `switch (t)`/`switch (t == 1)`
  (98-162, out/wip/unpark-pss-b5) don't split the sms1 call.
  Retry (unpark-pss-b7): the stub is dbr output: before dbr the sms1 arm is `add #-8,r15; bra X` with X (`mov r11,r4`,
  the rest of its arguments) laid out after the Cnmi call's arguments, falling into the shared `jsr` tail, and dbr
  steals `mov r11,r4` into the `bra` slot and retargets it. So the sms1 block was split at the push before dbr, which
  ours never does; `-freorder-blocks`, `-fno-crossjumping` and both together are 117-183.
- Hfp15_InitSeqDone (0818b5c4, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_InitSeqDone and SieHfp_UrcCpin.
  Retry (unpark-pss-b8): the matched SieHfp_/Hfp15_ neighbours all build with plain `-Os -fno-gcse`, and ours
  never splits the sms1 block, so there is no `bra` target for an empty asm to act on.
- MD5Transform (08231760, C in out/wip): Colin Plumb's MD5 (byteReverse/Init/Update/Final match), same size and
  instructions but other registers and spill slots; the original keeps `-21` in r7 from the top and c/d in r11/r12.
  `register` or not, declaration order, MD5STEP operand order and an RFC-style ROTATE_LEFT don't move it.
  `-Os`/`-O2`/`-O1` with and without `-fno-gcse`, scheduling, regmove, rename-registers and the 3.3.5 and QNX 3.3
  compilers stay at 950 or more of 1044 halfwords; ours rematerializes `mov #-21` at each `<< 11` step.
  Retry: the F and G rounds are Plumb's xor forms (`((c ^ d) & b) ^ d`, `c ^ (d & (b ^ c))`), not RFC 1321's
  `(x & y) | (~x & z)`, so the RSA md5c.c is not the source. `unsigned long` types, a non-const `in`, `a`-`d`
  declaration orders and the MD5STEP spacing stay at 950.
  Retry (unpark-pss-b5): the function is one basic block, so the original's `mov #-21,r7` at the top is sched2
  hoisting the load of the round-3 `-21` pseudo, which got r7 there (and r7 again for round 4's `-11`); ours leaves
  that pseudo unallocated and reload rematerializes it. The original's frame is 44 against 40 (one more spill), so it
  is global-alloc order, not source.
  Retry (unpark-pss-b6, out/wip/unpark-pss-b6/g_md5.c): a greedy search of barrier-free hard-register dummies
  (an uninitialised input or a def/use pair per statement, variable and register; r7/r11/r12 on a-d; `sweep.py`/`greedy.py`
  there): 950 to 673 (r7/r12 pairs on `a` in rounds 3/4), then flat.
- sppch_init (081e81ac, C in out/wip/pss-high10 with its sppch.h diff): 166/266, structure right (`ret = 11; goto
  out`, a shared `fail: ret = 1`, `dl_init` inline, an `rf` pointer for the two zeroed words). Left is the channel
  loop's allocation: ours keeps `&sppch` in a callee-saved register that cse shares with the code after the loop,
  so the rfEvent address is rematerialised; the original loads `&sppch` into the base register (`add r4,r8`), keeps
  rfEvent in r12 and reloads `&sppch` after the loop. A `c` pointer, `break` with a test after the loop, an inline
  loop helper, a function-pointer local and do/while don't fix it.
  The out/wip/pss-high10 draft is gone.
- DA_vcExport_Encode_strcat (080be534, C in out/wip): the original spills `ret` and `max` to frame slots and saves
  r12/r13 without using them. `volatile` ret/max gives the frame but not the r12/r13 saves, and swaps dst/src.
- sDA_BssOppWrite_callDataComposeFunc (080bbde8, C in out/wip/pssl3, 57 halfwords): register allocation only; the
  `ret`, first-list and second-list locals rotate through r9/r10/r11 against the original. Retry (out/wip/unpark-pss-b):
  without the draft's `asm ("" : "+r" (da))` it is 32 aligned lines: ours then keeps `da + 64` in r13 and spills
  `srcLen`, the original recomputes `da + 64` per use, keeps `srcLen` in r13 and tests the length as `0x1001 >= len`
  (`cmp/hs`). With the asm, `ret` pinned to r9 is 42; pinning `da` or `parser` is worse, and the asm at other statements
  changes nothing.
  Retry (unpark-pss-b5): an uninitialised hard-register dummy (r9-r11) on `ret`/`da`/`parser`/`len` at every statement
  changes nothing.
- sDA_Expand_PDIProperty_ParamList (080bc568, C in out/wip/pssl3): the `@(12,r5)` null check loads into r0 and the
  error branch gets the `-1` constant early; the original loads into r1 and sets `ret = 1` in the slot.
  `pPropertyParam` for the List tests, a `while` loop and `i < 10` first tried; the block search finds nothing.
- RingBuf_Write (08051bb8, 456 bytes, C in out/wip/pss-r1/RingBuf_Write.c): 136 of 232 halfwords. The original
  keeps `src`, `n`, `ret` and the write offset in frame slots and holds `n` (memcpy) or the wrapped length (memmove)
  in r10 across the first of the two split copies, subtracting the first part after the call. Written plainly
  (`n - first` as the argument) ours has the same size but keeps the offset in r13; a `rest = n - first` local
  spills the offset like the original but computes `rest` before the call. A `rest = n` copy is folded into `n`,
  and static inline move/copy helpers change nothing. Count and new size also swap r6/r8 after the realloc.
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
- obex_srvAddHeader (08223d24, C in out/wip/h3c, 48 of 118): `ret = 0` before `if (p != 0)` (no barrier there for
  loop.c), `len > obex_room(e)` and a `for` search loop with `break` and `if (i < 3)` stores give the original's
  registers, header tests and loop body. Left: the original re-sets `ret = 0` in the (len&1) and room-check delay
  slots (ours: cse drops them; with `if (p == 0) ret = 0; else` the first is kept but postreload deletes it after
  ce hoists the p==0 store) and puts the store block, using the loop's slot address registers, ahead of the loop
  behind a `bra` to `i = 0`. `goto fail` exits, do/while, `goto`-built loops and the cse/ifcvt flags don't do it.
  Retry: the original's store block is the search loop's own `if (id == 0) { ...; ret = 1; goto out; }` (it reuses
  the loop's r2/r3 addresses, 66 as a draft): loop.c moves such a block only to a depth-0 barrier before `out`, which
  the copied entry test `i > 2` leaves before the loop until cse folds it with `i = 0`. Labels or gotos between
  `i = 0` and the loop and `while` forms don't keep it; `register int ret __asm__("r11")` keeps the room-check
  `ret = 0` (not the `len & 1` one).
- obex_srvSendDone (081e35d4, C in out/wip/h3c): the 2/3 test needs goto form (|| and switch fold to a range check); the
  original re-reads o->f2ad from memory after the f2a0/f124 stores, ours forwards the stored f2a4 value (reading f124
  through a pointer brings the reload back but changes the register allocation) Reading `f2ad` through a volatile
  pointer everywhere gives the reloads (79 of 142, the address is still cse'd where the original recomputes it per
  block); volatile only in the two tests or the cse path flags don't get below 101. Retry 3: a non-volatile
  draft with every cse/ifcvt/crossjump flag and path lengths 1-11 gives 106 at best (`-fno-cse-follow-jumps`), and
  a greedy asm-block search on `o`/`kind` (two rounds) 76: the shape is still wrong, not the allocation.
- DD_PhoneRegisterEvents_Call (08087bf8, C in out/wip/pss2): 116 halfwords, register pressure: ours spills `prefix`
  to the frame and sets `ret = 2` in the prologue, where the original keeps `prefix` in r13 and sets `ret` (r8) in
  the null-test delay slot, reusing r11 (`events`) for `&resp`. A `||` null test gives movt/or; split tests, a
  switch on the Send result, a `void *` first parameter, an early `return 2` and other `ret` placements tried.
  Retry (unpark-pss-b6, out/wip/unpark-pss-b6/g_ddreg.c): a greedy search of barrier-free hard-register dummies
  (an uninitialised input or a def/use pair per statement, variable and register; r8/r11-r13; `sweep.py`/`greedy.py`
  there): 116 to 50 (r8 on `prefix` and `m`, r12 on `ret`, r13 on `events`), then flat.
- smlp_Init (080b1c30, C in out/wip/pss-mid; smlp_Open and smltObex_Send are in C with a late block-local copy):
  the same late copy as smlp_Deinit; the original copies `h` to r8 (r10) in the first call's delay slot or after
  the first field test, ours at entry. It also shares one zero register for all its clears. `void *` parameters with
  typed locals, initialised locals, chained clears, nested and single-exit shapes and operand swaps tried.
  Retry (unpark-pss-b10, out/wip/unpark-pss-b10): the pair-move sweep gets 45 of 66 (`f64 = 0` after `mode = 2`,
  `state = 1` after `pending = 0`; smlp_Init_pb.c). A block-local `register struct smlp *s __asm__("r8") = h` after
  the `h == 0` test, all stores through `s` (si1.c), gives the prologue and the delay-slot copy; left: the original
  sets `mov #1,r2` before the f64 clears and stores `state` through r1, and the 0x14fc-based store order.
- SMS_PhoneSMSPeekDetail_Call (080956cc) and SMS_PhoneSMSReadDetail_Call (08095990), PeekDetail's C in
  out/wip/pss-mid4: with `int *const pResult` and `struct SMSEntry *const pSMSEntry` the entry copy and registers
  match; 55 halfwords from the resp stores on: the original stores `resp.entry` through `r12 = r14 + 96` (`mov
  r14,r12; add #96,r12`), ours through the `r14 + 64` base of the req stores and sets r12 by `mov #96; add r14`.
  Statement and declaration orders, `long` fields, a BLKmode resp and `pSMSEntry` for the clears tried. Repeated
  rounds of the scripted occupy/asm-use/constant-use search get 53 halfwords (out/wip/pss-low-c).
- prvObjectAccessCore_IntegrityCheck (08079c8c, C in out/wip/pss-mid4): 10 halfwords; the error path's
  `FreeResult(&err)` reuses the `&err` register only when the address comes from a `char **pErr = &err` local, and
  then `err` and `ncol` swap frame slots (0x200/0x204) and r10/r11. All orders of the five declarations and
  initialisations tried. Retry: all 120 orders of the four zero initialisations with every `pErr = &err` position, and
  `pErr` set in the `else` arm or inside the call, stay at 10 or worse.
  Retry (unpark-pss-b7, out/wip/unpark-pss-b7/prvObjectAccessCore_IntegrityCheck.c, 21): the slots follow the order
  the locals become addressable; `pErr = &err` makes `err` first (0x200), the original has `ncol` 0x200 and `err` 0x204,
  i.e. declaration order. `__asm__ ("" : "=m" (ncol));` before `pErr = &err` gives the original slots, but the four
  address registers then rotate (ncol r11, result r9, nrow r8; original r8, r11, r9); all 24 declaration orders times
  the statement orders of the asm, `pErr` and the four clears stay at 12 or worse. A `pNcol = &ncol` pointer gives the
  slots too but keeps a copy.
  Retry (unpark-pss-b8): `nrow > 0`/`ncol == 1` test forms (nested, inverted, `<= 0 ||`) are 21-55, and a sweep of
  `__asm__ ("" : : "m" (x))` uses of each local at every statement (raising one address pseudo's priority) gets 13
  at best: the rotation of the four address registers stays.
  Retry (unpark-pss-b9, out/wip/unpark-pss-b9/ic4a.c, 8 halfwords): `__asm__ ("" : "=m" (ncol));` both first and
  after `result = 0; pErr = &err;`, plus `__asm__ ("" : : "m" (ncol));` at the head of the `r != 0` arm, gives the
  original's slots and all four registers. Left: the prologue computes `&ncol` (r8) before `pErr` (r10) and stores
  `nrow` before `err`; all 720 orders of the init statements and `"=m"`/`"m"` uses of `err` don't change it.
  Retry (unpark-pss-b10): the address loads come out in the order of each local's first use, and the `"=m"
  (ncol)` asm is the first use of `ncol` (ours: ncol, result, err, nrow; original: nrow, err, result, ncol). A
  pair-move sweep (every two of the 12 top statements, window 8) stays at 8; `"=V"`/`"+m"`/`"=g"` constraints, an
  asm on `ncol` and `err` together, the asm after `nrow = 0`, and no `pErr` (`&err` twice) are 8 to 73.
- SMS_GcfMsgMgr_Call_DeleteEntryCB (08094920, early draft in out/wip/pss-r2, 452 halfwords differ, 606 against 610):
  sSMS_DeleteEntry and sSMS_CheckObject inlined (strings name both), frame 80: obj 0, storage 36 (`unsigned`), count
  40, items 44, index 48, result 52, value 56, str 60, spills objectId/mode 64/68 and CheckObject's ret/ok 72/76.
  `struct SMS *const m` on both inlines gives the original's prologue, the m copies (r8/r10) and the frame; the
  first difference is the items/count zero stores (the original stores them from the outer `str = 0` register, index
  from `i`'s), then the CheckObject storage branches and the literal pool position. Its loops test
  `(i < count) & (ret == 1)` at the top, `mode == 0` jumps straight to the Object_Delete block. One session of work.
- SMS_GcfMsgMgr_Call_DownloadCB (080931d0-08093778, 0x5a8 bytes, frame 0x218): one function with sSMS_Download and
  the sSMS_ProcessDownload state machine inlined; `bodies` splits it at 080932fa, 08093518, 080935a0, 080936b4 and
  08093710. Not started.
- sDataAccess_SetEventDestinationCallback (080675fc, C in out/wip/pss-low5): 170 halfwords from a register swap:
  the original gives `ret` r10 and the event name r11, ours the reverse (and ours if-converts the event choice).
  A ternary, an inner-scope or earlier-declared `ev` and a `void *` parameter alias tried. Retry (out/wip/unpark-pss-b):
  `register const char *ev __asm__("r11")` gives 16 lines: `call` then takes r11 (the original r9, reused for `m +
  124`), `m` is copied at entry instead of in the `call == 0` test's delay slot, and the event choice stays
  if-converted. `call` pinned to r9, `switch`/inverted/preset forms of the choice and the body as an inline helper don't
  fix that.
  Retry (unpark-pss-b6, out/wip/unpark-pss-b6/g_sdec.c): a greedy search of barrier-free hard-register dummies
  (an uninitialised input or a def/use pair per statement, variable and register; r9-r11; `sweep.py`/`greedy.py`
  there): 170 to 89 from the pss-low5 draft, then flat.
  Retry (unpark-pss-b10, out/wip/unpark-pss-b10/sdec_pb.c): the pair-move sweep on the pss-low5 draft gets 99
  (`int ret = 0;` declared after `dest`); `call` pinned to r9 on top of that doesn't fix the rest.
- SermuxLink_RecvCtrl (0815df0c, C in out/wip/pss-high6, 76 halfwords): the control-frame handler (`type` 0x63, 0x0f
  and 0xef switch, a `switch (ctrl)` for 0x2f/0x43 inside 0x63). Same instructions; cross-jumping keeps the first
  `SermuxLink_SetState` sibcall (after `Sermux_SendVersion`) and redirects case 0x0f's into it, where the original
  keeps case 0x0f's copy and the 0x2f path branches into it (as both do for `MuxChan_SetF64`). Inverted SendVersion
  tests, `return`/`break` arms, a shared state variable and a `goto` into case 0x0f's `state = 2` tried. Repeated
  rounds of the scripted occupy/asm-use/constant-use search get 46 halfwords (out/wip/pss-low-c).
- bt_coreTxFill (081eac48, ACL/SCO segmenter called from 081eb2cc, C in out/wip/r6d/bt_coreTxFill.c, first
  draft, 576 of 628 halfwords against 564; opcode-level match ratio 0.875): counts the packets (`left / mtu`
  through `__udivsi3_i4`), clamps by `acl` and `d_083d8f58`, then fills pool buffers from `d_083d8ecc` segment by
  segment. Established: `n` is an `unsigned short` whose address goes to an inline count helper (`&n`; a promoted
  mode gets no ADDRESSOF, so its slot is at frame 0 before the helper's event struct at 4); `idx` is `int`
  (`mul.l`); the SCO quotient is an `int q` (`mul.l` in the `q * room != left` test); `i` is unsigned; the fill
  loop addresses `bt_glob.conn[idx].field` (row base plus 0x23xx, loop.c hoists the field addresses into spill
  slots 44..68), not a `c` pointer, while the count helper reads flags and handle through `c = &g->conn[idx]`.
  Left: ours is 64 bytes longer and keeps fewer values spilled (frame and register allocation not yet aligned,
  `handle` r11 against r13).
- obex_l2Event (081e7508, the obex link manager's L2CAP event handler, C in out/wip/a2s/obex_l2Event.c; it needs
  `unsigned short f84` after `f7c` in `struct obex_link`): 98 lines in a text diff of 652 halfwords. Established:
  the cases are in source order 4, 6, 14, 7, 27, 5, 24, 16, 15, 19, 18, 9, 99; the list head is the constant
  `(char *)&obex_mgr + 16`, not `&obex_mgr.links` (base register plus 16) or `obex_links` (cse can't relate it to
  `ev->reg`); the loops load `next` before the end test (`l = head->next, next = l->next`); case 4 keeps `ev->reg`
  in `l` and uses `obex_mgr` by name (cse turns it into `l`); case 9's `f0c != 0` arm is the `else`; case 99 tests
  a `d = ev->dev` local and ends `if (p == LINKS) p = 0;`. Left: the original keeps `f` (r10) live through cases
  4, 6, 27 and 24, so `next` takes r11 and case 24's result r8; ours reuses r10 for them. Making `r` a function
  local (out/wip/a2s/obex_l2Event_r.c) gives `next` r11 but swaps `ev`/`f` (r9/r10). Declaration orders, `f`
  types and updates, `f` passed to the case-4/6 callbacks, and an asm use of `ev` at every statement don't fix it.
  The original also has four sibcall epilogues (timerStart+bt_scoReject, linkEvent, linkRearm, devUnpark+devResume)
  where ours crossjumps them into two (all are `sibcalli`, result unused); `return f(...)`, int and void return
  types and the crossjump params don't split them.
  Rescored (unpark-pss-b8, out/wip/unpark-pss-b8 with its obexlink.h): 49 aligned lines of 598.
  Retry (unpark-pss-b9, out/wip/unpark-pss-b9/l2g.c): `__attribute__((renesas))` on obex_linkEvent (its `unsigned
  char` argument then leaves the call usage HImode) keeps the timerStart sibcall epilogue apart: 40. A greedy search
  of empty asm uses then gets 17 (`f` at the top and after case 7, `next` after case 5's linkEvent: an uninitialised
  use makes `next` live from the entry, so it conflicts with `f` and takes r11); the case 5 use also turns two
  sibcalls into calls, so the real source has some other reason for `next` to conflict with `f`.
  Retry (unpark-pss-b10, out/wip/unpark-pss-b10/l2h.c): case 9's `obex_linkSetup(...) == 2` leaves the loop (`if (r
  == 2) break;`, the original's `bt` goes to the epilogue), which the address-normalising diff hid; it changes no
  allocation (still 40 without the asm uses, 17 with them). Uses of `f` after
  the case 4/6/27 loops are 39-49, passing `f` to their callbacks 77.
- sDD_AnalyzeKeyPhoto (0808ee20, C in out/wip/pss-mid10, 4 halfwords): only sched2 placing the
  ObjectAccessCore_Blob_Add (080c0ddc) address load after the stack-argument stores instead of before `add #16`.
  Ternary vs if/else arguments, a local copy of `m->photo` or `*pObjectID`, `itemId` scope and parameter types tried.
- MergePlugin_SplitWords (080a8b48, C in out/wip/pss-mid10, 78 halfwords): register allocation only. The original
  spills `list`, keeps the word end as an `int` offset (`mov r14,r10; add r12,r10` per reset) and gives `p` r10,
  `q` r11. An `int` end spills the offset instead of `list`; a `char *` end spills `list` but swaps `p`/`q`. `||` vs
  separate null checks, declaration orders and `ret &=` tried.
- sdap_event (081df560, 2392 bytes, C and a sdap.h copy in out/wip/sdap_event; the SDAP search-result callback
  `(struct sdap_msg *m, unsigned idx)`, a switch on `m->type` 1..6: 1 link setup (the btcli_chEvent link block) and
  first search, 2 timeout/retry, 3 close and free of the `f4dc`/`f51c` UUID copies, 4 the result PDU walk per `f98`
  state (`sdp_parse` 08210e70, a collect loop for type 1 and 9 items inlined twice, `sdp_parse2` 08210910,
  `sdap_sendNext`/`sdap_sendRequest`), 5 error, 6 appends `m->len` bytes to `padcc` up to 0x400). The draft's
  frame (36, `ev` a 24-byte struct), case order, call sequence and case 1 match in shape; 1000 of 1180 halfwords
  differ, mostly register naming. The original holds `m` in r8 and `idx` in r12 and mixes `sdap_conns[idx].x`
  recomputation (`mul.l` per access) with a `&sdap_conns[idx]` pointer in r10 plus the offset in r13 in case 4; the
  draft writes `sdap_conns[idx]` everywhere and ends up with `m` in r11 and info/link/addr one register high.
  Not tried: pointer locals per case, `m` copies, asm uses for allocation priority.
- MtagPlugin_Start (080a6ac4, C in out/wip/pss-r2d-MtagPlugin_Start.c, 1 halfword): the table setup is an inline
  helper with its own `ret` (r11), called from `int ret = 0; if (state != 0) ret = 4; else { ret = helper(); if (ret
  != 0) state = 0; else state = 1; } return ret;`. The outer `ret` is the prologue's `mov #0,r0` that the helper's
  `err = 0` stores, and `ret = 0; err = 0; began = 0;` in that order lets postreload store the spilled `began` from
  r11. Left: the `bt` after `ObjectExists(..) == 103` jumps to the `db == 0` block's `bra` with an empty slot in the
  original; dbr fills ours with the next block's `mov r8,r6`. Not branch prediction (the block is at 48.8% nested,
  29% with the goto, `__builtin_expect` fills it too); nested `!= 103`, `goto` forms and the cse/ifcvt flags tried.
  The `bt` target is the near label sh.c's `split_branches` puts in front of the `db == 0` block's `bra end` (with a
  zero-length `block_branch_redirect`, not slot-eligible), so the slot stays empty only if dbr rejects the
  fall-through's `mov r8,r6`: r6 live at that target per `mark_target_live_regs`, or the fall-through not owned (a
  label there). The base plugin's Start (080acafc) shows it more often: each `bf` to its near `bra` leaves a
  fall-through `mov #0,r6` out of the slot. An asm use of r6 at `end` changes nothing, `__asm__ volatile ("")`
  before the BEGIN Exec reorders the fall-through (2 halfwords), and none of 25 `-fno-*` file flags helps.
  MergePlugin_Start (080a7cb8, C in out/wip/pss-r2d-MergePlugin_Start.c) takes the same helper shape (161 to 90
  halfwords, two bytes short): its `if (ret != 0) goto end;` before the delete-trigger block is `bt` over `bra end;
  nop` in the original where dbr steals the target's `mov #1,r6` into ours, then only literal offsets differ. That
  `bt` over `bra` is `gen_far_branch` output with a zero-length `stuff_delay_slot` after the `bt`: dbr leaves the
  slot empty by filling it with that insn from the fall-through, which it tries first only when the jump is not
  predicted taken (REG_BR_PROB below 5000; ours is exactly 5000, so it fills from the target first). The original
  also schedules the target's call-address load before `mov #1,r6`. The
  base plugin's Start (080acafc) opens the same way; not started.
  Retry (unpark-pss-b6): r6 dummies (in/pair/occupy on `ret`/`began`) at every statement of the helper stay at 1.
  Retry (unpark-pss-b7): the `bt` is a conditional branch to the near label, so dbr fills it from the fall-through
  thread unless that thread has a label (`own_thread_p`) or r6 is live at the label (`mark_target_live_regs`); a named
  C label before the BEGIN Exec becomes a NOTE_INSN_DELETED_LABEL (also with `&&label` in an asm), early-return and
  `ret = 0`/`began = 0` arms of the `== 103` test are 240+, and a 45-flag file sweep finds nothing under 14.
  Retry (unpark-pss-b8): `--param max-delay-slot-live-search=N` with N below 140 leaves this `bt` slot empty like the
  original but also empties the three `bf end` slots the original fills (3 halfwords): the backward search from
  `end` then finds no barrier and treats every register as live. The original's `bt` alone sees r6 live, so its
  near label's block lookup (`find_basic_block`) fails where ours succeeds, not the search limit.
- DataAccess_GetPhonebookInfo (080bd3e8, C in out/wip/pss-mid11, 86 halfwords): the table match with the struct
  argument. The original spills `args.model` (frame 116) and the `i * 11` giv and keeps `v`/`found` in r12/r4; ours
  spills `v` and `found`. Indexed loop (needed for the `bra` entry), declaration orders and `found` types tried.
  Retry (unpark-pss-b6, out/wip/unpark-pss-b6/g_gpi.c): a greedy search of barrier-free hard-register dummies
  (an uninitialised input or a def/use pair per statement, variable and register; r4/r12/r13; `sweep.py`/`greedy.py`
  there): 86 to 56 (r4 pairs on `d` and `v`), then flat.
- smlp_Write (080b1e44, C in out/wip/pss-mid11, ~150 halfwords): GCC copies `ev` into r3 at entry and uses it for
  the switch, where the original keeps r5 and reuses it for `&ev->f` (`add #4,r5`). Separate null checks and
  per-case `smlp_SetMode` calls (for the crossjumped tails) are right; a `void *` handle, an asm use of `ev` and a
  signed switch tried.
- sDeviceData_CalcStorageInfoAndServiceType (08080310, C in out/wip/pss-mid11, 87 halfwords): structure matches
  (`int i = 0` gives the entry zero reused for `*serviceType = 0`, single `goto out` exit, indexed count loop);
  `serviceType` and the case 0/2/3 `m->background` load swap r10/r11, which renumbers everything after. Declaration
  orders and a `bg` local tried.
  Retry (unpark-pss-b5): hard-register dummies on r10/r11 (uninitialised or as a def/use pair) are 71 at best.
  Retry (unpark-pss-b6, out/wip/unpark-pss-b6/g_calc.c): a greedy search of barrier-free hard-register dummies
  (an uninitialised input or a def/use pair per statement, variable and register; r10/r11; `sweep.py`/`greedy.py`
  there): 87 to 44 (r10 on `ret` before the exit, on `serviceType` after the first test), then flat.
- sSMS_CreateDevice (0809148c, C in out/wip/pss-mid12, 115 halfwords): control flow matches (`storage <= 3` with the
  unknown-storage error in the `else` at the end, `storage == 1 || storage == 2` range test); the original spills
  `storage` and keeps the SmsStorage_toStr result `e` in r13 for `dev.name[63] = 0`, ours the reverse. In `.lreg`
  `storage` has 7 refs over 91 insns (regmove folds the range test's `storage - 1` into it), `e` 3 over 26; an extra
  use of `storage` at the end flips it (all else then matches), but a `"g"`/`"r"` asm use costs a reload. No `e`,
  declaration orders, a `switch`, `int` storage and sequential `if (ret == 1)` blocks tried. Repeated rounds of the
  scripted occupy/asm-use/constant-use search get 65 halfwords (out/wip/pss-low-c). Retry (out/wip/unpark-pss-b):
  `__asm__ volatile ("" : : "X" (storage));` as the first statement of the last `if (ret == 1)` block flips the
  allocation with no register reload; left is the address reload of its stack operand (`mov #100,r0`, 2 halfwords).
  `"r"` there costs a load, two uses or `"+X"` overshoot, uses inside the tests are worse and `e` pinned to r13 is 73.
  Retry (unpark-pss-b5): natural extra uses (`ret == 1 && storage <= 3`, `!= 4`, `(int)storage >= 0` on the last
  block) are not folded (109-133), and hard-register dummies on `ret`/`e`/`swStr` from r8-r13 stay at 114 or worse.
  Retry (unpark-pss-b6): with the current headers the `"X"` use is 80, not 2; before `if (ret == 1)` (after the
  btaddr/imei block) it is 32 (out/wip/unpark-pss-b6): left are the `mov #100,r0` address reload of the asm operand and
  the dbr fill of the `ret == 1 && (storage == 1 || storage == 2)` test it disturbs. `"g"` is the same, `"+X"` and
  `"r"`/`"+r"` uses anywhere don't flip it.
- _dss_io_write (080bd1a8, C in out/wip/pss-mid14): two instructions. The arms are `s->mode == N && (fbusCmd = buf)
  != 0` (the assignment keeps fold from making `&&` bitwise) and `busy = 1` is the jump-equivalence register. The
  original loads the fbus callback's context from `s + 0xfc` with its own `mov.w` (ours `add #4` from the callback's
  0xf8) and calls the l2c callback through r0, sharing the error call's `jsr`. A context local, a raw offset and the
  event fill in an inline helper (four frame slots) tried.
  In the RTL the original's context address is `(plus C s)` with the 0xfc constant as the base: regclass then gives
  the constant no r0 preference (r1) and reload copies `s` into r0. Ours is `(plus s C)`, the constant in r0, and
  postreload makes its load `add #4`. Cast, array and `s->mode`-indexed forms of the context read tried.
  Rescored (unpark-pss-b7): the out/wip draft is 139 of 288 halfwords against the current headers.
- DataAccess_Call_PhoneBookCancelCB (080b8120, C in out/wip/pss-mid14): the original keeps the final `if (ctx != 0)`
  before the free; ours loses it to `-fdelete-null-pointer-checks` (a diagnostic build without it keeps the test).
  Also `m` and the `m + 0xbc` base swap r3/r7. An early return, `ctx != 0 && ctx->m != 0`, nesting, `ctx = 0` after
  the free and testing `arg` instead tried.
  Retry (unpark-pss-b5): a file flag `-fno-delete-null-pointer-checks` keeps the final `ctx != 0` test (allowed, not a
  compiler patch), then the r3/r7 swap is left (114 lines); a hard-register dummy pair on r3/r7 doesn't fix it.
  Retry (unpark-pss-b6, out/wip/unpark-pss-b6/g_cancel.c): a greedy search of barrier-free hard-register dummies
  (an uninitialised input or a def/use pair per statement, variable and register; r1-r3/r7, `-fno-delete-null-pointer-checks`; `sweep.py`/`greedy.py`
  there): 237 to 83 from the pss-mid14 draft (an r1 pair on `ctx` in the mode-1 arm); `m + 0xbc` is still recomputed where the original reuses r7, and r11/r12 swap.
- sppcrd_write (081e0088, C in out/wip/pss-high13): 252 halfwords. The original keeps more separate `ret = -1` tails:
  the switch range check and the case 9/case 1 `f12 > 1` arms each load -1 and branch to their own store, and the crdser
  call arms don't share one `jsr` tail. The counters are also rotated (`found` r9, `i` r10, offset r11; ours r10, r9,
  r12). Declaration orders and case 4 as `ret = -1; if (... == 0) ret = len` or an else-if chain tried. Retry: the
  remaining blocks are crossjump/layout: the original's call arms branch to one shared `bt`-and-store-`-1` block with
  the `tst r0`/`cmp/eq #1` in the delay slot. Asm-block search: occupying `found` after case 0's `f28 = slot`, a
  use of `ret` before case 1's ctlOff and occupying `j` after case 0's `j == 2` test give 91, so the case 0/1 shapes are
  off. No flag moves it.
- obsrv_event (0820f0f4, the OBEX server event handler, C in out/wip/btprof, 864 of 852 halfwords, ~270
  register-exact ops off): the outer switch on `ev->type`, its case order (2, 4, 9, 10, 11, 12, 14, 3, 5) and the
  inner switches match. `p` is a local because `obsrv_destroy(&p)` takes its address. Uses its own `struct obsrv_e`
  view (fields at 0xb0-0xe4, 0x124-0x248) rather than obsrv.h. Type 10 sub 5 needs one constant per case
  (`case 0x40: a = 0x40;`), which keeps the compare tree; type 10 sub 6 is the byte-table switch in that order.
  Left: the type 4 app-parameter loop (the original computes `i + 1` and `i + 2` up front and addresses the local
  through `&s`), the type 10 sub 1 branch order and its tails, which the original crossjumps into type 11's
  `state = 3; obsrv_close(p)`, and the scheduling in type 3. Not yet swept.
- sml_TransportEvent (080b3794, C in out/wip/pss-mid16, ~200 halfwords): a `void *p` parameter with `s = p` declared
  after the event local gives the prologue's two copies of `s` (r8, r11). Left: case 4 indexes the target table with
  a zero register (`mov #0,r3`, then `shld` by 4) for `targets[0]` and keeps that block before the case. A loop over
  the transports, an `int i = 0`, and storing `tgt` first tried.
- sml_SetCredData (080d84d8, C in out/wip/pss-mid16 as a tail for `sml_auth.c`, ~49 ops): the basic-auth arm returns
  through r1 (`ret` copied to r0 at one exit) while the md5 and plain arms set r0 directly, and keeps the malloc
  result in r0 for `out.data`. A `ret` variable, a static (inline) helper for the basic arm and store orders tried.
  Rescored (unpark-pss-b8): appended to the current sml_auth.c it is 63 of 268 aligned lines.
  Retry (unpark-pss-b9, out/wip/unpark-pss-b9/scd_d.c, 59): the arms as `if (basic) {...} else if (md5 || mac)
  {...} else {...}` with one `return ret;` at the end (the md5 and data arms keep their own `return`s) gives the
  original's `ret` in r1 and the shared exit. Left: the original keeps `&in.len` (r14+8) and `&in.size` (r14+12) in
  r9/r10 and sml_b64Encode in r11 (n's register) across the three encode calls; ours stores `in.len` through
  `mov #8,r0; @(r0,r14)`. Inline helpers for either arm are worse (105-114).
  Retry (unpark-pss-b10): every HImode field store gets its own address pseudo at expand and cse shares them, so
  `&in.len` is a pseudo (4 refs over 56 insns) that loses global allocation: ours gives sml_b64Encode's address r10
  and `n` r11 apart, the original shares r11 between `n` (dead after the first stores) and the encode address and so
  has a register left for `&in.len`. A function-pointer local for the encode calls (set at each point before the
  first call), an asm use of `&in.len`, `in.len = in.size = n` chains and a pair-move sweep of the arm's 22
  statements (window 4) don't give it.
- smltObex_Event (080b4154, C in out/wip/pss-mid16, 51 halfwords): the OBEX client callback (`ev->obex - 52` is the
  transport). Matching shape: case order 1, 7, 6, 2 (`down:`), 5, 3, 4, 8, an `r` variable with `if (r != 2)
  smlt_Next(t)` after the switch, and case 4's else arm as `if (ev->rsp != 0x80) smlt_Next(t)`. Left: ours cross-jumps
  the case 8 `sub == 3` sibcall epilogue into the `smlt_Next` one (a `bra`), the original keeps both. A `switch
  (ev->sub)`, `if (r == 2) return`, int return types for the callees and different `obex` address forms tried. Two
  constant uses after the case 8 `sub == 3` call stop the cross-jump (7 halfwords, out/wip/pss-low-c) but also the
  sibcall; any asm before the call, or a use of `t`, keeps the cross-jump. `char`/`long long` callee returns, a
  function-pointer local (loses the sibcall), a volatile pointer and an explicit `return` in the arm tried. Retry:
  `int`, pointer, varargs and K&R prototypes for obex_srvSendDone, an `int` smlt_Next, an explicit `return` and
  `-fno-crossjumping` (309) all keep the cross-jump: both sibcalls are `jmp @r1` with one argument in r4, so their insns
  and call usage match (smlt_Notify's three arguments keep its copy apart).
- oppsrv_event (08210220, C in out/wip/pss-high14 with its `oppsrv.h`): the original keeps `ev` in r4 and copies p
  and ev to r11/r13 for case 7 (an inlined put helper) and to r5 for case 1; ours keeps ev in r8 for the whole
  function (p in r9), so most of it is a register shift. Inline helpers for cases 1 and 7, (p, ev) and (p, sub, ev)
  signatures, a local name pointer and the sub test outside the inline don't change it.
  Retry (269 of 292): cse folds the inline's parameter copies back into the outer `p`/`ev` (make_regs_eqv keeps the
  older pseudo canonical unless the copy outlives it), so ev crosses case 7's calls. A dead `ev = 0`/`p = 0` at the
  end of the put helper, `p0`/`ev0` parameters copied into locals, a separate `p` copy in the connect helper and
  `*const p` all compile identically; case 7 moved last in the switch is 266, and with `-fno-cse-follow-jumps` 244.
- smlc_ItemCreate (080d8f44, C in out/wip/pss-mid18): 3 delay-slot spots. The 0x1c/0x21 case fills its `bt.s`
  with the `format.len` store where ours puts `pkt->meta` there, the 0x23 case keeps its last `len` store in its
  `bra` slot where ours retargets the branch onto the 0x19 case's identical store, and the item loop keeps
  `s = s->next` in the back-branch slot where ours hoists it between the `s->ref` load and store. Separate
  `case 0x1c`/`case 0x21` bodies with constant kinds (cross-jumped, kind stored from r0), case 0x23 first in the
  size switch and a `data` local for the 0x1c case are needed. Store orders, a meta pointer local, `while` loop,
  `void *`/`const` field types and `-fno-strict-aliasing` tried.
  Rescored (unpark-pss-b7): the out/wip draft is 167 of 338 halfwords against the current headers.
- SMS_GcfMsgMgr_Call_GetPropertiesCB (08092614, C in out/wip/pss-mid20, sSMS_ReadTEStorages inlined, 27 ops): needs
  `if (ctx->m != 0) { m = ctx->m;` (avail test and GetControlMode on `m`, the rest on `ctx->m`), the storage test as
  `!= 3` with the TE arm second, `phoneResult != 1` before the success arm and `i++, p++` in the loop. Left: `ctx`
  and the inner loop index swap r10/r11; the inner loops load `ctx->list` in the `jsr` slot and index it with
  `mov r13,r0; @(r0,r8)` where ours adds in the slot; the TE arm reloads `count` for the second store (ours
  if-converts the -1/count arms into one store pair). Swapped compare operands, `volatile`/`unsigned` count and
  declaration orders tried.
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
  output (deleted by cse1) and `handler != 0` loop tests are worse. Also no better: `"+r"`/`"=r"` non-volatile asms on
  `handler` (163), `return`/`goto found`/flag/label/`for` forms of the search loop without the asm, asm uses of `t`
  with or beside `handler`, and asms on `&handler` in HandleLine. Retry (out/wip/unpark-pss-b): `__asm__ volatile ("" :
  "+r" (t) : "r" (handler));` after `*handler = 0` (`t` the table pointer) loads `psc_urcs` where the original does;
  only the `bra` delay slot differs (dbr cannot take the store past the asm and fills the slot from the loop instead).
  The same asm before the store, a non-volatile one, and the `handler` use in or after the loop are worse.
- SermuxLink_Receive (0815e268, C in out/wip/pss-low-g/SermuxLink_Receive.c, UIH handling as a static
  `SermuxLink_RecvUIH(l, f, kick)`, EA test `(f[2] & 1) ^ 1`): 13 lines differ. The original rematerialises the `1`
  for the C/R mask (`not r1,r3; mov #1,r1; and r1,r3`) and keeps the buf copy in r4; ours holds the 1 in r4 and the
  copy in r3, which also loses the delay-slot fill at `cmp/eq #99`. cr/pf types, declaration orders, `int cr = 1`,
  if/else and ternary forms of cr and the orders of the address/control statements tried.
  Retry (unpark-pss-b5): the out/wip draft is 92 lines against src headers, not the 13 noted.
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
  SetValues and SendKey switch body order. Retry 3: `--param max-cse-path-length=4` takes the draft from 1296 to 288
  of 2148 (the size matches; 1-3 and 5+ are worse), and Connect's locals ordered items, streams, found, typeOk, dev to
  284. Left first: Connect's zero stores (the original stores `dev` from r0 and its slots are swapped).
- sppch_chEvent (081e8d88, C in out/wip/r6b): about 241
  lines. Cases 7, 45 and 51/52 are close. In case 50, on the `sdpParse == 0` path, cse reuses the result as the
  zero for `evt.f14 = 0` and the f8 value for `type = 1`, which spills it and `st` (frame 8). The original uses
  fresh constants. A switch on the result, narrower return types, and each of `-fno-cse-follow-jumps`,
  `-fno-cse-skip-blocks` and `-fno-rerun-cse-after-loop` tried. The two cse-path flags together, or
  `max-cse-path-length=2`, drop the frame but break other blocks. Case 6's status switch default recomputes the base
  and uses a fresh zero.
- StarRec_utf8vsnprintf (080fc834, C in out/wip/pss-r3b, 152 of 588 halfwords with `--param max-cse-path-length=3`):
  the control flow, frame (`fmt` and `size` as address-taken local copies of the parameters at @0/@4, `start` @8
  assigned after the `size == 0` test, `go` @12) and the `c`/`s` helpers match. Left: register allocation of the main
  loop's `left`/`pad` (original r6/r5, ours r5/r8) and of the inlined `%d` helper (original `val` r10, `pad` copy r8,
  width copy r6, 0x66666667 kept in r7 and the digit table in r11 across the digit loop; ours `val` r6 and both
  constants reloaded). Helper parameter orders, declaration and init orders of width/left/pad, `pad` types, a local
  for the `va_arg` value, `n++` placement and `-fno-*` flag sweeps tried.
- DataBase_AddPhonebookEntries (080ac2c0, C in out/wip/pss-r2b, 434 of 464 halfwords): the inserts loop of 7
  GCFStrArray_Get calls per entry and `INSERT INTO` per row. Control flow and the stack layout (address-taken
  `n`, `ncol`, `err`, `table`, `nrow`, then `s0`..`s6` as separate scalars, not an array) match; `ret` is spilled to the
  frame where the original keeps it in r13 and spills `q3` (the Unidb_Quote results `q0`..`q3` are in the frame,
  `q4`..`q6` in r11/r10/r9). `register int ret __asm__("r13")` gets the frame size but loses the original's zero
  stores from r13 and spills `&nrow` instead of `&err`. `n != n / 7 * 7` is the original's `cmp/eq` order. A use asm
  on `ret` in the loop and separate `else if` chains for the entry checks don't change the allocation.
- bt_onStackEvent (081d7044, C in out/wip/r6c/bt_onStackEvent.c): the stack event dispatcher that fills the step
  table and notifies the handlers. Case order is 1, 2-4, 5-6, 7, 15, 16, 17, 8, 11-12, 9-10, 13-14, 18-20; case
  17's reason switch stores its own constant per case (one `cmp/eq` each, root 20), the 1/2/0 mode is a `switch` into
  a local, and case 7's name request is an inline taking the event by value (two 24-byte frame copies) around
  `bt_setReq(&bt_nameReq, ...)` and the slot loop, returning `bt_nameRequest(...) == 2 ? 0 : -1`. Its dead
  `tst #0,r0` test is `if (ret & pin)` with `int pin;` set to 0 only inside `if (idx < bt_devGetCount())`. 534 vs
  524 halfwords; left is allocation: the original keeps the inlined name lookup's result (r9) and the outer `name`
  (r12, copied at the join) apart, uses that r12 for `clkoff` and the slot loop's `i = 0`, keeps `ev` in r13, cse's
  malloc into r12 and spills the slot pointer (frame 76); ours has one `name` pseudo, `ev` in r12, the slot pointer
  in r13 and malloc reloaded per call (frame 72). The lookup inline (with and without an out parameter), direct code
  and `i` seeded from `name` tried.
- dproto_ParseNode (080af39c, C in out/wip/pss-r2c/dproto_ParseNode.c, 944 against 942 halfwords, ~209
  register-insensitive opcode lines): the vCard line parser called by dproto_Parse, with four inlined scanners (group,
  name, value, quoted-printable value) of the shape `(data, len, &out, &outLen, rest, restLen)`. These match the
  original's flow: one `out == 0 || outLen == 0 || rest == 0 || restLen == 0` test, the in-loop fold exit as `return
  lines != 1 ? -1 : X` and the after-loop one as `lines == 1 ? X : -1` (so crossjumping merges them), a 5-case
  `switch` with one `return ret;` per case for the group result (jump table, not bit tests), and a nested `if (ret ==
  -1) if (beginEnd == 2 && ...)` at the end. Left: in the group scanner the original copies `rest` to r13, keeps
  `lines` in r5 and builds `len - i - 1` in r10 in place (`add #-1,r10`); ours copies len to r5, puts `lines` in r13
  and spills the `rest` copy (frame 84 instead of 80, every later slot 4 off). In the LF cases the original loads `cr`
  after the `(*outLen)++` store, ours before it. `break` instead of the in-loop return, `i < len`, `const`
  parameters and separate locals for the second half (frame 76) tried.
- MtagPlugin_Exec (080a7354, C in out/wip/pss-r2d-MtagPlugin_Exec.c, 573 of 1184 halfwords, frame 0xc7c matches):
  the Mtag plugin's `exec(handle, cmd, params, values)`, a `switch` with the cases in the order 8 (remove all), 7
  (phonebook ids), 0 (create), 5 (remove), 3 (entries), 4 (count), 1/2 (`ret = 4`), 6/default (`ret = 1`); 0 and
  3 have inline helpers (creation type, insert phonebook, create with the temp table and trigger, select). Control
  flow is close: separate `if`s per parameter check, `values` `const` (else the select helper spills a copy), the
  BEGIN failure in a trailing `else`, `!= 1` then `else if (ObjectExists() == 103)`, `cnt != nrow`, `i < nrow + 1`,
  the range test as `total <= from`. Left: register allocation (create's `ret` r11 instead of r10, ranked below
  `&err` of the insert helper; the select's `&total`/`&to`, and `&err`/`&nrow` which tie at 6 refs over 124/126
  insns). The original reloads `to` through a fresh frame address and stores the select's zeros from the last
  GetAsInteger result (r6), where ours uses the `&to` register and `ret`. In case 8 the loop index starts as a copy
  of the `values` register (`mov r7,r8`) and the loop's count load sits in the preheader and the latch with the
  compare at the head; ours loads 0 and the count at the head. `for (;;) { if (i >= count) break; ... }` is the
  closest; `for`, `while`, a `goto` loop, `i = pbId` and file-flag sweeps (cse path length, cse/crossjump/ifcvt/
  loop flags) are not better.
