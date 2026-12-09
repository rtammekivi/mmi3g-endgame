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

A sweep of k empty `__asm__ volatile ("")` (k 1-16) after every statement, two greedy rounds, ran over the drafts
from DmlMgr_GcfMsgMgr_SysCallRegisterDmlServiceCB to GPhoneTask_Process. Gains (raw halfwords) are noted per entry,
with the drafts in out/wip/unpark-a4; no change for DmlMgr_..._SysCallRegisterDmlServiceCB, sDmlMgr_IdentifyDevice,
sNetAccess_UpdateThread, PB_GcfMsgMgr_Call_GetStorageTypesCB, RcssMsgReceive_SmsReadStorages,
SIMClient_callback and Sermux_Receive, and at most 1-4 for AT_strtoul, PB_GcfMsgMgr_Call_GetPhonebookCB,
sNetAccess_RecvSermuxPorts and sPhonebook_BckGrndDwnldStorage.

Round a6 ran gen.py's `usek:` mode (k = 1-6 uses of one variable, with and without a barrier, after every
statement, each parameter and top-level local in turn; out/wip/unpark-pss-a6/usek) over the closest drafts. No
change for sDmlMgr_IdentifyDevice, PB_GcfMsgMgr_Call_GetStorageTypesCB,
RcssMsgReceive_SmsReadStorages and Sermux_Receive;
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
greedily combined, with and without `-fno-if-conversion`) and a two-flag sweep over the drafts under 120 halfwords. A
`pure` that helps by deleting an unused call does not count. `-fno-if-conversion` alone lowers fbusTransport_Process
(210 to 144 aligned), VCard_ProcessThread (163 to 155), PB_GcfMsgMgr_Call_GetPhonebookCB (102 to 95) and AT_Process
(56 to 50, 36 with `-fno-regmove`).

Round b12 checked every callee prototype in the drafts from the SAP driver entry on against its matched definition.
The mismatches are all deliberate or neutral: sSMS_CreateDevice tests the result of the `void` sSMS_DevPropSet (an
`int` that returns its callee's r0), avrcpdev_write passes a third `press` argument the 2-parameter
avrcp_connSendKey ignores (the 2-argument call is 1392), `void *` returns for bt_memcpy/bt_memset worsen scd_d, and the
SieHfp_InitSeqDone callees as `void` go from 98 to 104-112.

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
`len - 2`/`line + 2` placements do not help.
Round b9 rescored the drafts from SapDrv_Process on against the current headers (out/wip/unpark-pss-b9/bscore.py
with list.txt): apart from those noted per entry, all are where their notes put them.
Round b13 swept `*const` on every parameter (including static inline helpers', singles and pairs) of the
drafts from SapDrv_Process on: only smlc_ItemCreate (167 to 50) and SapDrv_Process (556 to 529, `const d` in
both it and its message inline) improve.

Round a11 (drafts in out/wip/unpark-pss-a11): btlink_devctl: two 13-aligned halves, case0.c (no `return ret` in the pair connect arm, an
`__asm__ ("" : : "r" (ret))` before the final return: case 0 right, the loop's `return -1` block misplaced) and
case1.c (the connect arm keeps `__asm__ ("" : : "r" (ret)); return ret;`: case 1 right, but case 0's join no longer
crossjumps into case 2's `mov r0,r9` tail); no form found that has both. No gain for sNetAccess_UpdateThread (`o`/`m` copies, asm placements on `n`),
sDmlMgr_IdentifyDevice (`acquired = 1` forms) and bt_hciReqFind (type byte locals: raw 41 but aligned 29).
NetAccess_Init, sPhone_ResponseCallback and sNetAccess_NADPowerThread were not reached.

Round a12 (drafts in out/wip/unpark-pss-a12, with psweep.py: a greedy pair-move sweep over every brace block, scored
by aligned opcode lines). Gains: DmlMgr_..._SysCallRegisterDmlServiceCB 47 to 45 (the syscall strcpy after `ret =
1`), SmsPdu_DecodeAddress 47 to 45 (`hi = b >> 4` after the first converter call). PB_PhoneRegisterEvents_Call's only
win moved the resp memset after the resp stores (wrong). No change for bt_l2chCfg, bt_hciReqFind,
PB_GcfMsgMgr_Call_GetStorageTypesCB, sPhonebook_DAPhonebookEntry_EvntCB, sDmlMgr_IdentifyDevice,
sPhone_ReadPhonebookEntryCallback, SIMClient_callback, sdp_deCheck, AT_strtoul,
Sermux_Receive, AT_Process, bt_lnkReqDrop, sdp_reqValid, sml_b64Encode, btlink_devctl (both halves), bsw and
sNetAccess_UpdateThread.

Round a14 (out/wip/unpark-pss-a14/protochk.py) compared the callee prototypes of every draft from the start of this
list to bt_l2chEvent with the matched definitions at the same address: apart from function pointers and
unprototyped Ghidra declarations, only bt_hciInitSeq and GRemoteCtrl_Process differ (noted there, no gain).
sPhone_ResponseCallback's Ghidra draft declares `int sPhone_ResetPeikerFrame()`, which is `void` (one argument).

Round a16 (drafts and the sweep script cs.py in out/wip/unpark-pss-a16) swept `*const` on every pointer parameter
(singles and all at once, helpers included) of every draft from the start of this list to bt_l2chEvent. Aligned
lines only: AT_Process 47 to 22 (`const char *const line`, raw 113 to 121), sPCtrl_GetInstanceNames 157 to 113
(all, raw 273 to 283). Raw only, aligned worse: PhoneCtrl_Init 1216 to 198 (all, aligned 107 to 1056) and
sPhone_OpenCallback 1060 to 961. No other draft moves.

Round a17 (out/wip/unpark-pss-a17: ft.py and its output ft.out) swept the type of every struct field a draft
stores to (fields defined in the draft only: `enum`, `may_alias`, `long`, flipped signedness, one at a time) and
the `n += x != 0` / `if (x) n++` forms over every draft from the start of this list to bt_l2chEvent. Aligned-line
gains only: bt_chCreditSend 106 to 104 (`credits` enum), fbusTransport_Process 149 to 134 (`x2c` long), SimService_Init
74 to 73; raw only: sppch_sdpParse 405 to 381.
The drafts that need their own header diffs (DeviceData_Init, GRemoteCtrl_Process, bt_hciEventIn) did not compile
standalone and were not swept. Round a18 gave GRemoteCtrl_Process (grc4.c, grc2.best.c) and bt_hciEventIn
copies of their headers with the diffs applied (out/wip/unpark-pss-a18/ft3, `ft.py ft3`): no aligned gain
(bt_hciEventIn raw 369 to 359 with `len` an enum, aligned 86 to 91). DeviceData_Init stops at
PreferredServiceOrder and does not parse yet.

Round a19 (out/wip/unpark-pss-a19: wc.py, cmpsw.py, fs.py) compared every draft's `mov.w` words with the firmware's
(objdump prints them in hex: two field loops read `108` for 0x108, which matched sOA_CmplxType_GetFields_SysCallResp
and fixed ObjectAccessCore_OICmplx_Add's loops; no other draft has a misread constant), then swept, on every draft
from the start of this list to bt_l2chEvent, each relational compare with its operands swapped (`i < n` against
`n > i`) and each static helper's return type (`int`, `unsigned char`, `void`). Aligned-line gains only:
DmlMgr_..._SysCallRegisterDmlServiceCB 45 to 42 (the vendor-table helper `unsigned char`), sdp_reqValid raw 196 to
180 (aligned 73 to 75); btlink_devctl's write helper as `unsigned char` is raw 101 but aligned 37 (and wrong for its
-1). A one-flag sweep (including `--param max-crossjump-edges=5`) over bt_l2chCfg, bt_hciReqFind, sdp_deCheck,
Sermux_Receive, SIMClient_callback, sDmlMgr_IdentifyDevice and
sPhonebook_DAPhonebookEntry_EvntCB moved none of them. No draft existed for sDataAccess_Common_RespCB, sNetAccess_WriteCallback and
GPhoneLoader_Poll (round a20 drafted the last).

Round a20 (out/wip/unpark-pss-a20) swept every flag pair over the drafts of this list on top of each draft's best
flags. No match; aligned-line gains: bt_muxSend 99 to 89 (`-fno-delete-null-pointer-checks -fno-cse-follow-jumps
-fno-cse-skip-blocks`), VCard_ProcessThread 110 to 77 (`-fno-if-conversion --param max-cse-path-length=4`),
sdp_reqValid 73 to 60 (`-fno-delete-null-pointer-checks -fno-if-conversion`), DialUp_GetGPRSContext 161 to 137
(`-fno-if-conversion --param max-crossjump-edges=5`), fbusTransport_Process 149 to 115, bt_hciReqFind 10 to 9;
raw only: sPhonebook_DAPhonebookEntry_EvntCB 212 to 78, DataAccess_Call_ExportVCardCB 166 to 113.

Round b22 swept 26 file flags (the cse/crossjump/ifcvt/regmove/sched/loop flags, `max-cse-path-length` 1-8 and 12),
each alone, with `-fno-strict-aliasing` and with `-fno-delete-null-pointer-checks`, over the 35 compiling drafts
from SapDrv_Response to the end of this list (drafts and `fsweep2.sh` in out/wip/unpark-pss-b22). Aligned-line gains:
Mds_PbDecodeUcs2 61 to 48 (`-fno-if-conversion`, see its entry), sppcrd_write 104 to 92 (`-fno-strength-reduce`),
sppch_chEvent 93 to 85 and bt_onStackEvent 94 to 88 (`-fno-strict-aliasing` with path length 3 and 4), g_calc 22 to
20 (`-fno-rerun-cse-after-loop`); no change for the others, the six near-misses included.

Round a28 (out/wip/unpark-pss-a28: pc.py over list.txt, pcopy.py, addr.py) swept, over the 35 compiling drafts from
the start of this list to bt_scoConnRequest, a local copy of each pointer parameter (`T *p = p_0;`, singles and all)
and `*&x = ...` on each assignment to a local. Gains (raw/aligned, drafts in that dir): VCard_ProcessThread 438/109
to 433/97 (`vc` copied), DataAccess_Init 598/111 to 593/106 (`*&i`), sNetAccess_RecvSermuxPorts 45 to 39 aligned
(`*&rb`), bt_scoConnRequest 56 to 50 aligned (raw 266 to 268), AT_strtoul raw 131 to 124, sPhonebook_BckGrndDwnldStorage
497 to 491 aligned. GCSE's hash-table size can't order anything here: every Harman file builds with `-fno-gcse`, and
gcse_main never runs (no `-dG` dump).
Round b26 (scripts in out/wip/unpark-pss-b26: `flip.py` swaps the arms of each `if`/`else`, `tern.py` splits each
`x = c ? a : b;` into an `if`/`else`, one change per variant) ran over the 3.4 drafts from sChat_Run to the end of
this list (136 variants). Gains: sppch_chEvent 93 to 91, DataBase_AddPhonebookEntries 123 to 122; none for the
others. Not retried this round: MD5Transform (one basic block), sppch_init (no draft, now in C), the 2.95 io-char drafts
(tti_canon, io_write, tti_edit), sVCardDyn_PDIParser_PropertyCallback and SMS_GcfMsgMgr_Call_DownloadCB (not
written), sml_SetCredData and the `add #-8` trio.
Round b27 (scripts in out/wip/unpark-pss-b27: `allgen.py` puts one `__asm__ ("" : : "r" (v))` use of every parameter
and local after every statement of every function in a draft, `runman.sh` scores a manifest, `greedy.sh` moves one
statement at a time) swept the 3.4 drafts from sChat_Run on. No gain for smltObex_Event, Psc_Process (all its inline
phases), Psc_UrcPpbl, SermuxLink_RecvCtrl, _dss_io_write, obex_srvAddHeader, sSMS_CreateDevice and
Psc_FrameReadAck; gains are noted per entry.
Round b28 (scripts in out/wip/unpark-pss-b28) ran three checks over the drafts from sChat_Run on: `tools/callsibs.py`
for matched functions with a similar call sequence, `protos.py` for callee prototypes that differ from the matched
units' declarations, and each function's own Ghidra signature. Two DataAccess functions matched with types from a
matched sibling; the other gains are noted per entry. Ghidra's return types agree with every draft; the prototype
mismatches besides obsrv_close are the known sSMS_DevPropSet and avrcp_connSendKey ones. `int` instead of `void`
callbacks change nothing for bt_coreTxFill, smltObex_Event, Psc_Process, avrcpdev_write and bt_onStackEvent.
Round b29 (scripts in out/wip/unpark-pss-b29: `sibs.py` runs `tools/callsibs.py` and names each sibling's C file,
`var.py`/`flags.py` build variants, `wrn.sh` compiles a draft with `-Wall -W`) ran callsibs over every entry from
sChat_Run on, compiled each latest draft with warnings and reran b28's `protos.py`. Matched siblings at 0.45 or more
exist only for obex_srvAddHeader (obex_srvClose and the obapp_ calls, whose obsrv.h/obapp.h the draft already
uses), SMS_GcfMsgMgr_Call_DeleteEntryCB and DataBase_AddPhonebookEntries (both tried in b28),
SMS_GcfMsgMgr_Call_GetPropertiesCB (GetSupportedStoragesCB), DA_vcExport_Encode_strcat (the CreateSysCallName
family), sDA_BssOppWrite_callDataComposeFunc (DataAccess_BssFBusServiceWrite_SendCall) and
DataAccess_GetPhonebookInfo (Sms_FlagString and the `_Common_EvntCB`s, which share only the sprintf/send calls);
the rest score 0.42 or less. The warnings found sppcrd_write's uninitialised loop index, protos.py the
one-argument Device_Delete in SMS_GcfMsgMgr_Call_DownloadCB; gains are noted per entry. Psc_Process's FindUrc in
Mds_FindUrc's statement form (`*handler = 0; status = 1; t = ...; i = 0;`) is 7 without the asm, 11-20 with it.

Round a29 (out/wip/unpark-pss-a29: lt.py, greedy.py over list.txt) swept `long`/`int` and an enum on every integer
declaration of every draft from the start of this list to bt_scoConnRequest (fields read or stored, locals,
parameters, and the fields of included headers the draft names), then greedily combined the winners. No match;
gains: sDataAccess_Common_RespCB 478 to 462 `diff --minimal` lines (`long type` in `struct DataAccess`, `long id` in
`DA_call`), sPhone_GcfMsgMgr_Call_DiagExecuteCB 173 to 164 aligned, sPhonebook_BckGrndDwnldStorage 491 to 484,
DataAccess_Init 106 to 104; drafts in that dir. The aligned-line score (difflib) swings on long functions: the
RespCB change reads 1336 to 759 with the same 1518 raw halfwords. GRemoteCtrl_Process, bt_hciEventIn (a18 header
copies), NetAccess_Init, PhoneCtrl_Init and the WBXML decoder compile standalone and did not move.

Round a30 (out/wip/unpark-pss-a30: lt.py/sd.py scoring, us.py asm-use sweep) rewrote the twelve closest drafts
from a fresh Ghidra decompile and their matched neighbours. Matched: SIMClient_callback, Sermux_Receive (`void`) and
PB_PhoneRegisterEvents_Call (DD_PhoneRegisterEvents_Call's body). GRemoteCtrl_Process went from 96 to 18 halfwords
(AT_Process takes the line length). Ghidra's return types and parameter counts were checked against every draft of
this list: no other is off. sDmlMgr_IdentifyDevice was not retried.

Round a31 (out/wip/unpark-pss-a31: sib.py, argc2.py, konst.py) compared every entry of this list with all 8905
firmware functions (normalised opcode sequence and callee order): no near-identical sibling beyond the
Phonebook/VCard `_DAPhonebookEntry_EvntCB` pair (0.66, the rest 0.52 or less). A per-`jsr` comparison of the
argument registers and stack stores set before each call found no wrong argument count, only crossjump and
scheduling moves. Matched: GRemoteCtrl_Process (`g->rx[g->f92ec - 1]` under `f92ec == 1`) and
sPhonebook_DAPhonebookEntry_EvntCB (`status == 2` returns 0), both by reading the original's branch targets and
constant loads instead of the draft's.

Round a32 (out/wip/unpark-pss-a32: pk.py, ea.py, ix.py over the `.o`/`.map` that lt.py keeps) scanned every draft
from DataAccess_Init to bt_scoConnRequest for three patterns: pool constants (by firmware word, matched to ours by
alignment) the original loads more often than ours, a `bt`/`bf` into another arm's `bra` past its `mov #k`, and
`mov.w K,r0` index-form accesses only the original has. Pool reloads: bt_chCreditSend (`&bt_glob`, fixed by its
rewrite), AT_strtoul's in-loop `__udivsi3_i4`, call addresses of bt_hciEventIn, PB_GcfMsgMgr_Call_GetPhonebookCB,
RcCtrl_..._ServiceConnectCB, SimService_Init and sDataAccess_Common_RespCB (one each), and frame-offset words of
the spill-heavy drafts (sPCtrl_GetInstanceNames, sDataAccess_Common_RespCB, sPhonebook_BckGrndDwnldStorage). Empty
arms: none real; the DataAccess_Init, VCard_ProcessThread and sNetAccess_UpdateThread hits are branches past a `mov
#0` into a register the test already proved 0. Index forms: DataAccess_Call_ExportVCardCB (fixed), the `i = 0`
store of PB_GcfMsgMgr_Call_GetStorageTypesCB (known) and one 0x564 access of sNetAccess_RecvSermuxPorts.

- DataAccess_Init (08061e24, C in out/wip/pss-low11, sDataAccess_CheckDefValues inlined): the field stores, the
  `cfg == 0` flag spill and the config reads match; the PropertyFilter part is a `switch (r)` with `case 9` first and
  a `filter = m->filter` pointer local (r8 with `add #1`/`add #37` stores). The loop is left: the original keeps `i`
  in r12 and reloads `str` as `@(r0,r14)`, ours cse's `&str` and `&slen` into callee-saved registers and spills `i`
  (frame 120, not 116). The bottom test `(ret ^ 1) & (count > i)` is computed bitwise in the original; ours splits
  it with `cmp/pl`, and `_Bool ret` with `!ret & ...` stops the rotation. `do`/`while`, `&&`, declaration orders and a
  cast `&str` tried. `(ret != 1) & (count > i)` with an `int ret` (VCardDyn_Init's loop test) keeps the top-tested
  loop and the 120-byte frame in both drafts.
  Round a19: a block-scoped `i` in `case 0`, `(ret != 1) & (count > i)`, `i < count`, a `while` with `i++` at the
  end, no early `i = 0` and `-fno-strength-reduce` stay at 103-118 aligned.
- sDataAccess_Common_RespCB (08064738, 1882 of 1906 halfwords, ~500 op lines): a strcmp
  chain over 13 system call names. Frame (`char buf[200]` at 0, the handlers' address-taken locals in chain order,
  `ret` spilled to 0x13c last) matches with the result handlers (IrmcPull, PbftpPull, the aborts, ServiceWrite,
  OppPush, PbapPull) written as blocks in the function that store `ret = 1`, and the four read handlers
  (ServiceRead, IrmcRead, OppRead, PbapRead) as inline helpers with their own `int ret = 0;` after `error`, the
  result ignored: cse stores that zero into `id`/`data`, and it keeps main's `ret` out of a register. Open: the
  three entry checks share one `ret = 1` store where the original has three (r2/r1/r0); `service == 1 ||
  service == 2` folds to a range test the original does not have; scheduling in most handlers. Helpers with
  `int *ret`, or `ret = H()` for every handler, put `ret` in a register or a slot at 0xc8.
  Round a23 redrafted it from Ghidra (out/wip/unpark-pss-a23/sDataAccess_Common_RespCB.c, 1880 of 1906
  halfwords): the chain tests 0x108 (pull, type 0 IrMC / 6 PBFTP), 0x110 (abort), 0x114 || 0x120 (service write),
  0x130 (SysCallMgr_RecvResp when opened and `opp->state == 1`), 0x12c (OPP push), 0x118 || 0x124 (service read),
  0x10c, 0x128, 0x13c (IrMC/OPP/PBAP read), 0x134 (PBAP pull), 0x140 (PBAP abort), 0x11c (`fbus->f4 = 0`), else the
  sprintf/Info; the callbacks are the matched DataAccess_SCResponse_* functions. IrMC abort, PBAP abort and PBAP pull
  share the "InsertSysCall(BssIrmcPullCB) failed" string, which crossjumping merges. With plain helper parameters
  `ret` spills to 0x13c like the original but the helpers' `m`/`call` copies spill to 0x140/0x148 (frame 0x150);
  with `*const` parameters on the helpers and the function (`-const.c`) the frame is 0x13c but `ret` takes r13 and
  `call` r12 (the original: `call` r13, `ret` spilled). The original loads the call name into r5 and copies it to
  r8 in the first strcmp's `bt.s` slot; ours loads it into r8.
  Round a24 (`-dg` on the `-const.c` draft, 1411 of 1784 halfwords): `call` (160) and `ret` (161) are the last of
  86 pseudos in global's priority order, so they take what the handler pseudos leave: `call` r12, `ret` r13. The
  original's `call` in r13 with `ret` spilled means one more call-crossing pseudo held r12 before them: its
  handlers keep frame addresses (`r14 + 0x100`, `+ 0x11c`) in r12 across their calls. The draft is also 122
  halfwords short, so the handler bodies come first.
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
  Round a19: block-scoped counters for the support loop and the inner `k` loop (67 aligned) and
  `pb->numStorages > i` (21) are worse.
  Round a30: the Ghidra decompile has the draft's structure; not rewritten.
  Round a33 (out/wip/unpark-pss-a33): `i` uninitialised and set from a pinned zero before the storage loop,
  `{ register unsigned int z __asm__ ("r7") = 0; __asm__ ("" : "+r" (z)); i = z; }`, gives the original's index-form
  store and r7 compare: 15 raw, 13 aligned (from 98/19). Left: the `mov #5` and `mov #3` blocks take r3/r7 where the
  original uses r2/r1, and the found block's `i = 0` store uses the index form where the original has `mov #0,r7`
  and the base form via the r3 address it keeps for the `@(8,r3)` load.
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
  Round a30: the Ghidra decompile has the draft's structure (the free-slot tests compare against the loop
  bound recomputed at the end of each iteration); not rewritten.
- PB_GcfMsgMgr_Call_GetPhonebookCB (08055794, C in out/wip/pss-low8, sPhonebook_GetPhonebook and
  sPhonebook_GetSortId inlined): the original keeps `sortId` in a frame slot (@8, written through `&sortId` in r12
  for JAPAN/CHINA/KOREA, so the frame is 36 bytes) and spills GetSortId's `ret` (@32); ours turns `sortId` back
  into a register, drops the EUROPE store and puts `ret` in r12. A pointer local, a `const` parameter, a
  `sortId == 0` test and an `int[1]` tried.
  Round a19: `volatile int sortId` (and a `volatile int *` helper parameter) keeps it in the frame and takes aligned
  lines from 79 to 54 (raw 305; out/wip/unpark-pss-a19/PB_GcfMsgMgr_Call_GetPhonebookCB-volatile.c), but stores it
  at @4 directly where the original goes through `&sortId` (r12 = frame + 8) and still keeps GetSortId's `ret` in a
  register (the original spills it to @32 and reloads it). `sortId[1]`, a `noinline` GetSortId and the call in the
  `if` change nothing.
  Round a20: a `sortId == 0` pointer test in the inlined GetSortId keeps `sortId` at @8 without `volatile`: 38
  aligned; with `-fno-delete-null-pointer-checks --param max-cse-path-length=12` 25 (raw 316;
  out/wip/unpark-pss-a20/PB_GcfMsgMgr_Call_GetPhonebookCB.c, test after the profile check). Left: the original keeps
  `&sortId` in r12 for the JAPAN/CHINA/KOREA stores and spills `ret` to @32; ours puts `ret` in r12 (frame 32, not 36).
  Round a21, read from the original: `ret` starts at 5, `from = start - 1; to = end - 1;` swapped when `start >
  end`, `start` spills to @16 and `end` sits in r13, EUROPE stores through `@(8,r14)` from the `to` reload, and
  there is no `sortId == 0` test. Written that way it is worse (42 with the a20 flags, 110 with the `ret = 5` start).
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
  Round a23 (out/wip/unpark-pss-a23, 8 halfwords): `if (*dev == 0) { err = Acquire(...); if (err == 0) acquired =
  1; } else err = 0;` with no `err = 0` before it makes the `acquired = 1` block end in a jump past the `else`, so
  ce3 IF-CASE-1 hoists it above the branch and the store fills the `bf.s` slot as in the original; the `r12` occupy
  block is no longer needed. Left: only the r0/r1/r2 choice for `fail = 1`, the `*dev` reload and the two `found`
  stores.
  Round a24 (out/wip/unpark-pss-a24, 2 halfwords): those choices are reload's function-wide round robin over
  r0/r1/r2 (C-BYTE-MATCH.md). The `err` asm use kept r0 busy from the entry; `__asm__ ("" : "=r" (err));` before
  `found = 0` frees it for `fail = 1`, and an r2-pinned dummy defined first in the block and used by an asm that
  does the `svc = service` copy (`"=r" (svc) : "0" (service), "r" (z)`) moves that reload to r0. Left: `found = 1`
  in the loop takes r1 (the next in turn) where the original's r2 means r1 was skipped there; `found++`, `|= 1`,
  a reversed if/else, an r2-pinned `found = y` (loses the `xor #1` loop test) and r1 dummies around the store
  (a volatile use stops the `bra` slot fill, `"+r" (i)` shifts `i` to r10) don't give it.
  Round a25: an asm use of a `one = 1` local stored to `found` changes nothing; `"+r"` on it is 181.
  Round a27: `*&found` and a volatile `found` change nothing.
  Round a28: the draft with no asm at all (`svc = service; a = addr; found = 0; i = 0;`,
  out/wip/unpark-pss-a28/sDmlMgr_IdentifyDevice-plain.c, 11 halfwords) already gets every reload register (svc r0,
  `found = 1` r2). What it misses: cse1 puts `ret`'s pseudo into the loop-entry `cmp/hi` for `i`'s zero (the zero
  class's first register is the one used last, and `ret` lives to the return), so `ret` stays live into the loop and
  `a`/`i` take r10/r12 for r9/r11. The 24 setup orders, cse path lengths 1-6, the cse flags and `ret`/`acquired`
  zeroed per branch don't change it.
  Round a29: `i = 0` joins the qty of `ret`'s zero, and `make_regs_eqv` keeps `ret` canonical because its last use
  (the return) is the latest, so the compare reads `ret` wherever `ret = 0` is on cse's path. A second result
  variable, a block-scoped `r` (assigned or returned), early returns, `ret` set only per branch (the compare then
  takes `acquired`'s zero, 200 halfwords), `i` set before `ret`, an r9-pinned `ret` (then `acquired`), asm-hidden
  zeros for `i` or `ret`, `"+r"`/`"+m"` asms ending `ret`'s equivalence, and path lengths 1-3 or
  `-fno-cse-skip-blocks` with all 24 setup orders (103+) don't give `i` its own zero.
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
  Round a25 (out/wip/unpark-pss-a25, 25 aligned lines): volatile reads of `len`/`pos` for the test and the int
  `min` form give the reloads; `-fno-rerun-cse-after-loop` recomputes both `&pos` and `&cnt` where the original
  recomputes only `&pos`. `out` r8 and 3 r9 are still swapped; an asm on a `lim` local reshuffles every register.
  Round a26 (out/wip/unpark-pss-a26/sml_b64Encode.c, 151 raw, 8 aligned lines, all in the copy loop's preheader):
  the outer loop is a `goto top` loop (`if (in) goto top;` at the end, `goto out` to the final `return 1`), not a
  do-while. A do-while's LOOP_BEG note makes its first insn a sched2 barrier, so the `in == 0` test stays after the
  prologue; with no loop notes it moves up between the pushes like the original's, and `out`/`in`/3 take r9/r4/r8
  (with an `__asm__ volatile ("" : : "r" (in))` in the copy loop instead of the top, and an empty asm after the
  `goto out` that keeps the `bt; bra; mov #1,r0` slot). Left: cse2 turns both hoisted copy-loop addresses into copies
  of the earlier `in + 10` and `sv + 4` pseudos, so `sv + 4` takes r7 and `&pos` is `mov r0,r8`; the original copies
  only `sv + 4` (`mov r0,r5`) and recomputes `in + 10` into r7. Flushing asms after the test or after `d`, volatile
  struct fields, a `&sv->cnt` pointer local (with and without `-fno-rerun-cse-after-loop`), six copy-loop forms and
  the flag sweep don't separate the two. Base64_Encode is no sibling (other signature, no shared return block in a
  loop).
  Round a27: `in + 10` and `pos`-pointer forms of the copy loop are unchanged; `"+r" (in)` is worse.
- WBXML decoder (080da84c, the input feed after wbxml_InExt in wbxml_out.c's object, no gap: append it there; draft
  out/wip/pss-r3d/wbxml_InFeed.c, 673 of 776 halfwords, control flow first pass only): the loop over
  `wbxml_g.sub->type` (7, 8, 9 tested first, then a 1..6 `braf` table). The original's loop base is `0x83d4550 + 0x87c`
  built in registers, which `wbxml_g` declared as a member at 0x87c of an object at `d_083d4550` (smlc) reproduces;
  other paths load the 0x83d4dcc literal. The frame pointer (`mov r15,r14`) comes out of GCC unasked. Tags table rows
  are `{page, tag, pad[2], const char *name}`.
- AT_Process (08114d48, C in out/wip/unpark-a): control flow matches, 113/140 off in registers: the original has
  `at` r8, `len` r9, `line` r10 and builds `line+1` in a temporary on the `len <= 2` path, so `line` stays live; ours
  increments `line` in place. An if/else chain instead of the switch, a single return, goto vs nesting, line/len
  types, `*(line+1)`, a `line` copy and a hand-inlined helper don't change it. In the rewrite `len`, `ret` and `&cmd`
  share r9 and `&args` is r11 in the original.
  Asm-run sweep: 113 to 94.
  Flag/expect sweep: `-fno-regmove` gives fewer aligned lines (46) but more raw halfwords.
  Round a17 (out/wip/unpark-pss-a17/AT_Process.c, 5 halfwords with `-fno-if-conversion`): the short path's result is
  its own block-local `r` (it shares r9 with the dead `len`, `&args` then gets r11), and the AT_Parse result is a
  `switch` with `case 0`, `case 5` and `default` (the original's `tst; bt.s; cmp/eq #5; bt.s; bra` dispatch). Left:
  the two "zero returns 0, else `goto fail`" tails come out with swapped shapes: ours jumps to `fail` on nonzero in
  the short path and lets postreload move2add drop the cmdTable path's `mov #0,r0` (`r0` is known zero on the
  fall-through of a `(ne r0 0)` jump); the original jumps to the return-0 block on zero in both. 30 source forms of
  the two tails, `ret` for `r`, narrower cmdTable return types and a 704-combo flag sweep (singles and pairs) leave
  it at 5.
  Round a18 (out/wip/unpark-pss-a18/at): the `mov #0,r0` goes in postreload's move2add, which reads the `bf` on
  `(ne r0 0)` as `r0 = 0` on the fall-through (C-BYTE-MATCH.md). In the original the short path's `bt.s; mov #0,r0`
  is dbr stealing from the cmdTable path's return-0 block, so the short path jumps to that block, and the label in
  front of it keeps the move. Written that way (`goto ok` from the short path, from AT_Ok, or the return-0 block
  at the end), flow2 crossjumps the short path's `tst r9; bf fail` into the cmdTable path's `tst r0; bf fail`
  (87 halfwords). 22 combinations of the two tails and the `ok:` position, `__builtin_expect`, a `"+r"` asm on the
  returned 0 (the move is still dropped) and `-fno-crossjumping` (113) don't give both.
  Round a25 (out/wip/unpark-pss-a25): the short-path crossjump is a condjump merged on the jump alone (both `bf`s
  reach `fail`); an `__asm__ volatile ("")` before the short path's `goto fail` keeps it apart, and an r0-pinned zero
  used by a volatile asm in the `ok` block keeps its `mov #0,r0` out of the bra slot (AT_Process.c). Then the short
  `bt` is left unfilled and the cmdTable `bf.s` steals `mov r8,r4` (44 raw). `--param max-crossjump-edges` breaks
  other merges.
  Round a26: in the original the `ok` block is `mov #0,r0; bra; nop` and the short path's `bt.s` steals that `mov
  #0,r0`, which the r0-pinned asm forbids; without it, a plain `return 0`, a `"+r"` zero and the per-file flags
  stay at 44-87.
  Round a30: Ghidra's structure (everything under `if (AT_ArgsInit(...) == 0)`, a shared `code = 100; err:
  AT_Error(at, code); return 1;` tail, the short path as `if (SendCmd(...) != 0) return 0; AT_Error(at, 100);`
  or an AT_Hangup helper, an if-chain or a switch on the parse result) is 83-122. The short path really calls
  AT_Error(at, 100) twice.
- AT_strtoul (08117080, C in out/wip/unpark-a2/AT_strtoul.c, 131 of 222 halfwords, all from one register choice): a
  24-bit BSD strtoul with `flags` (1 unsigned, 2 neg, 4 overflow, 8 any), `unsigned base`, a `switch` AT_isblank,
  `(base == 1) | (base > 36)`, nested `if`s for the `0x` skip and `(char)x - 55` for letters; everything up to the
  loop matches. The original keeps 25 in r12 and the `& ~0x40` mask in r3 (both hoisted by loop.c), reloading the
  in-loop `__udivsi3_i4` address into r7; ours hoists the udiv address too and gives it r3 (2 refs over 90 insns
  against the mask's 2 over 94), so the mask is rematerialised and every register after it shifts. 25 needs a local
  `lim = 25` set after `cutoff` (a plain constant is not hoisted); a `mask` local, an asm use of it (too strong:
  it outranks `acc`/`flags`), `%` for the limit, inline is*/toupper helpers and the loop/cse flags don't fix the mask.
  Round a33 (out/wip/unpark-pss-a33/AT_strtoul-goto.c): a goto loop (no loop notes) keeps the in-loop udiv
  address reload like the original but loses the mask/25 hoists, 153 raw.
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
- sPhone_GcfMsgMgr_Call_DiagExecuteCB (08135668, 1294 halfwords; listed before as sPhone_GetWriteError, which has
  no symbol or string): sPhone_GcfMsgMgr_Call_DiagOpenCB's shape (C in
  out/wip/unpark-pss-a21/sPhone_GcfMsgMgr_Call_DiagExecuteCB.c) with a `switch (diagOpened)` (case 1 first; the
  original's `cmp/hs r12,r0` is cse's `status` for the 1 of the decision tree), a strcmp chain into a spilled `which`
  and a `switch (which)` whose cases add result pairs `if (Add(values, buf) != 0 || Add(names, key) != 0) { result =
  SYSERR; err = 1; }` behind `if (err == 0)`. The case bodies match; left is allocation: the original has err r9
  (its zero also stores the four locals), d r10, result r11, status r12, `&names` r13 and `which` spilled (frame
  124). Ours at the default path length cse's `&str` into a register from its `str = 0` store and spills `result`
  (682 aligned); `--param max-cse-path-length=5` gives the original size and 196 aligned, but `which` gets r13 and
  the `cmp/hs` takes `mov #1`.
  Round a22 (out/wip/unpark-pss-a22/sPhone_GcfMsgMgr_Call_DiagExecuteCB.c, `-DV=9`, plain flags): `__asm__ ("" : :
  "m" (which))` before the strcmp chain spills `which` (frame 124, the `cmp/hs` on `status`); `case 2` before `case
  0` in the diagOpened switch gives the original's body order; the locals declared bare and zeroed `err = 0; names =
  0; values = 0; str = 0; which = 0;` share err's zero for the four stores. Left: status r9, err r11, `&names` r12,
  result r13 (the original err r9, result r11, status r12, `&names` r13), 1030 raw (2 halfwords short), aligned 183.
  A greedy asm-use sweep over 144 statements x 6 variables (out/wip/unpark-pss-a22/greedy.py) reaches 174 (uses of
  `err` in the notOpen arm and `status` in the diagF38 arm), raw 250; a parameter renamed and copied after the
  locals, `d` assigned late, declaration orders, end-of-function uses and the cse/ifcvt flags don't reorder the
  four.
  Round a23: the original reads `str` as `mov #116,r0; @(r0,r14)` and stores `which` through reload's `r14 + 64`
  base, so both are pseudos without a hard register (reload substitutes the address's REG_EQUIV). Ours keeps the
  chain's `&str` pseudo (5 refs over 44 insns, priority above `d`) in r9: the `"m" (which)` asm is a volatile asm,
  which flushes cse's table, so the entry `str = 0` store's `fp + 116` is not reused there. Without the asm (or with
  it at the top or end) `&str` joins the entry store and `which` spills like the original, but `result` spills too
  (`d` r9, `status` r10, `err` r11). With `status` and `&names` uses at the end, a `switch (status)`, `str`/`which` as
  one-element arrays or structs and max-cse-path-length 1-30 the allocation stays off. The original's order (err r9
  before status, the case 2 call-address pseudo in r9 pushing `d` to r10) needs `err` and `result` allocated before
  `status`.
- sPhone_ReadPhonebookEntryCallback (081339e8, C in out/wip/pss-r4): the Edit callback's shape with a read arm in
  the cmd union (`type = 41`, book/first/last/entries/count). Frame and entry stores match with `respId` and the five
  lists declared first. Left: crossjumping keeps the InitList failure's `Err; err = 1` tail and sends the msg==0 and
  type arms to it, where the original keeps the msg==0 copy (0x8133a52) and also points handle==0 at its
  `bra; mov #1,r11` tail. `return 1` on that arm fixes the early code but gives `mov #1,r0` and an extra epilogue
  path; `if (err == 0 && Send(...))` after the InitList arm (the -thr draft, 106 halfwords) fixes it too but leaves
  the arm unthreaded. goto, nesting, inverted `if (err == 0)` and `return 1` everywhere don't.
  Round a31: one `fail:` block shared by the msg==0, type and InitList arms (message in a local, at the end or in
  the type arm) is 370-410; `return 1` on the InitList arm alone is 124.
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
- sPhone_ResponseCallback (0813ce14, 2678 halfwords to the next entry; Ghidra-derived draft out/wip/unpark-pss-a7,
  2408): annotated asm in out/wip/unpark-pss-a6. Round a12: aligned, the draft is 1740 of 2040 lines off; the frame is
  0x2a4 (the draft's 128), with eight int locals at 0x210-0x234 and a flag at 0x238 zeroed in the prologue before the
  `param == 0` tests. The strings name the inlined helpers: sPhone_ParsePeikerFrame (calling
  sPhone_ProcessPSCFrame), sPhone_ParseBTPCFrame (sPhone_ProcessBTPCFrame), sPhone_SendGetHWVersionResp, and a
  `strcmp` chain over the response names (PhoneCtrl_SetHandsfree, _SetPhonePower, NetAccess_RegisterEvents,
  _GetPhonePower, _GetIODump, _StartUpdate/_TransferData/_FinishUpdate/_GetVersion) answering through
  SysCallMgr_RecvResp and sPhone_SendGCFResp. It needs a rewrite in that shape, not edits to the Ghidra draft.
  Round a16 started it (out/wip/unpark-pss-a16/sPhone_ResponseCallback.c, 354 halfwords compiled): `struct Phone`
  offsets, the entry checks, the SysCallMgr branch, the data branch's GetString/GetIdentifier/error tests and an
  inline sPhone_ParsePeikerFrame up to the header bytes; the frame body, ParseBTPCFrame, the HW-version reply and
  the response-name chain are still to be written from the Ghidra draft.
- sPCtrl_Connect (08141828, 3612 bytes, first draft out/wip/unpark-pss-a6/sPCtrl_Connect.c, 1902 vs 1806 halfwords): a 27-state
  machine re-entered through the mode check under the mutex each round; sPCtrl_GetServiceByName inlined. The
  errors of states 1-4 share one Error + PCtrlDump tail, the others one Error tail; ours is 96 halfwords long.
  Round a15 (out/wip/unpark-pss-a15): `StarRec_PAL_memcpy` is FUN_08048e38 (the draft had the libc `memcpy`
  slot), and `model` is `struct { char s[96]; } model = {""};`, which copies the 96 zero bytes at d_08337ad1
  with `memcpy` like the original (`char model[96] = ""` is a byte store and `memset`).
  Round a16: `*const` parameters are 742 aligned lines (751 plain) but more raw halfwords.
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
  Round a30: a rewrite in sNetAccess_RestoreThread's shape (`if (state == 1) ... else if (state == 2)`, `while (ret
  != 0 && !err)`, the resetNAD/Wakeup/PowerState tests as one `else if` chain, out/wip/unpark-pss-a30) is 681.
- sSimService_ResponseCallbck (08156f60, 2084 bytes, first draft out/wip/unpark-pss-a6/sSimService_ResponseCallbck.c, 1000 vs 1042
  halfwords, 402 aligned lines): a strcmp chain over the eight call names at 0x2c-0x48 with the HnWr/HnRd
  SIMSrvr/SIMClnt and HnStrt/StopSimAP handlers inlined.
- sNetAccess_RecvSermuxPorts (08151234, C in out/wip): 3 instructions of scheduling in the descriptor fill (`q`
  reload early and `x->link.prev` before `x->port`; one or the other, not both). The draft behind that count is lost;
  the rebuild in out/wip/smsat/rs8.c (107 halfwords) has the frame right (24 bytes, `i`, `port`, `&queue` in slots 12/16/20
  from one local struct with the `MsgQueueStatus`; in the original those three are probably spill slots, see
  C-BYTE-MATCH.md) but allocates the port pointer and `rxq` pointer (r12/r13 in the
  original, swapped here) and the `rb` pointer (r10) differently; declaration orders of the pointers don't change it.
  Round a29 rewrite (out/wip/unpark-pss-a29/sNetAccess_RecvSermuxPorts.c, 70 raw, 34 aligned): plain `i`, `port`
  and `qp` locals (spill slots 12/16/20) give the rotated loop; `s = &n->sermux` with `s->port[i + 1]` gives the
  `n + 0x3d4` then `+ 60` giv base with offsets 32/68; `avail` is in a sub-struct at 0x38 read through `ri =
  &(*qp)->info` (`add #56; @(8)`); `rb`/`len` in r10/r9 with `rb` set before `qp`. Left: the `n->rxq[i]` giv (4
  refs over 73 insns) loses to `qp` (3 over 19) and is spilled where the original spills `qp`. `q = *qp` and
  statement orders, `__builtin_expect` on every test, the type sweep and a flag-pair sweep don't move it.
  Round a30: written in sNetAccess_XmitSermuxPort's shape (block locals, `h = &q->rxq`, both link store orders) it
  is 111-117.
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
- SmsPdu_DecodeAddress (0815a568, C in out/wip/smsat/SmsPdu_DecodeAddress.c, ~115 halfwords): the BCD digit loop; the
  original keeps the nibbles in frame slots (16-byte frame: pointer 4, loop counter 8, low nibble 12, high nibble 1),
  stores the low one into slot 0 only after the loop, reloads the converter address each iteration and indexes `out`
  with the separate `idx` (`out[idx]`, `out[idx + 1]`, `idx += 2`). The `toa` switch needs `int t` (signed `cmp/gt`).
  volatile `lo`/`hi`, a `nib[2]` array, and separate arrays for the low (slot 12) and high nibble (slot 1) with
  `d[0] = e[0]` after the loop tried.
  Round a32 (out/wip/unpark-pss-a32/SmsPdu_DecodeAddress.c, 77 raw, 28 aligned): rewritten from Ghidra. The case
  bodies go 0xf0 (strcpy), 0xd0, 0x90 like the original's blocks, with `break`s to one `out[idx] = 0`; an `unsigned
  char i` declared before `lo` gives the frame slots (p 4, i 8, lo 12), `hi = b >> 4; nib[1] = hi;` in the loop and
  `nib[0] = lo` after it the slot 1/0 stores, and `out[idx]`/`out[idx + 1]`/`idx += 2` with two separate `== 0xf`
  breaks the converter reload per iteration. Left: the original spills `lo` as a byte (`mov.b` to slot 12, reloaded
  and `extu.b` into r9 for the call and the test) where ours spills the promoted SImode `lo`; `out + idx + 1`
  becomes a loop giv in ours (`out[idx++]` twice instead puts `out + idx` in r8 across the call, 82). An `lo[1]`
  array, a volatile `lo` and `nib[0]` as the low nibble are 84-133.
  Round a33 (out/wip/unpark-pss-a33/SmsPdu_DecodeAddress.c, 13 raw, 9 aligned): `struct { unsigned char v; } lo;`
  is a QImode pseudo (records are not promoted), which spills as the byte; `{ char c = conv(x); out[idx++] = c; }`
  gives the `@(r0,r12)` stores; the original skips `nib[0] = lo` on a zero-trip loop, so the loop is `i = 0; if (i
  < n) { do { ...; i++; } while (i < n); nib[0] = lo.v; }` (`-noasm.c`, 78 raw, 12 aligned). The byte reload of
  `lo` after the `nib[1]` store needs `__asm__ ("" : : "r" (hi))` after that store (ours otherwise inherits it from
  r0). Left: the loop-top `p` reload in r1 and the load in r0 (original r0/r1), and the converter-address load after
  the asm instead of at the loop top.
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
  Round a27 (out/wip/unpark-pss-a27): an inline query helper gives 250 of 251 halfwords off; the `free` address is
  cse'd into r12 where the original rematerialises it.
- GPhoneLoader_Poll (08162d2c, 1148 bytes, C in out/wip): first drafts; the original frame (0x128) holds two
  128-byte trace buffers and address-taken `line`/`code` from an inlined ReadLine. Flat C gives 0x118, static inline
  helpers 0x144 with extra spills.
  Round a20: out/wip/unpark-pss-a20/GPhoneLoader_Poll.c, ReadLine inlined after the matched GPhoneSrv_ReadLine, a
  bitfield flag struct and the handler table at `d_083a0907+70061`: raw 498 of 554, aligned 117.
- btlink_devctl (081d5550, C in out/wip/btlink_devctl.c): reshaped. Case 0 and case 1 are inline helpers whose
  results go to `ret` through one shared `mov r0,r9` (write(c, ptr, arg) with `ret = -1; if (r == 2) ret = n; else if
  (r == 11) ret = 0;`, pair(c, ptr) owning `a` with nested `if (c->f4 == 0)`, `if (e) {...} else {...; return ret;}`),
  the messages are block-scoped per case (`case 4: { struct btlink_msg m4; ...`, that gives the frame), case 6 sets
  `ret = 0` after its `if`. With `-fno-if-conversion` only case 0's ifcvt'd `subc r9,r1; not` and case 1's first exit
  differ (29 of 278); with if-conversion case 0's tail is `mov r1,r0; bra; mov r0,r9` against the original's `bra;
  mov r1,r0` and the shift runs on (207). An asm block after case 0's assignment gives 41; a second block search, the
  result shapes `-(r != 11)`, `(r == 11) - 1`, `ret = n; if (r != 2) ...` (12 forms) and the flag sweep don't move it.
  The connect arm returns `r9` in the original where ours folds `mov #1,r0` (an `"+r"` asm on `ret` fixes that alone).
  Round a33 (out/wip/unpark-pss-a33/btlink_devctl.c, 127 raw, 6 aligned): the pair loop's `return -1` is a `goto
  fail` to a `fail: return -1;` after the helper's `return ret`, which puts its block after the connect arm like the
  original's. Left: the original's second `bra; mov r9,r0` tail after that block (the respond path's join), which
  ours shares with the connect arm's; the connect arm's own `__asm__; return ret;` gives the tail but breaks case
  0's crossjump again (`-connret.c`, 207).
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
  Round a33: pk.py shows the original reloading the le16_get address where ours keeps it in a register; not fixed.
- bt_hciReqFind (081ec3c4): the inlined request compare keeps its result in r0 and loads both type bytes before
  extending them; ours keeps the result in r2, if-converts `a->f28 == b->f28` to `movt` and orders the cases
  differently.
  Retry (draft in out/wip/bt_hciReqFind.c, 67 of 86): a static match helper with explicit returns and case 17/38
  before case 26 gets the dispatch and block layout; left are `r`/`list` in r10/r9 (original r9/r10), the result in
  r1 (original r0) and a copy of `r` used for case 26 where the original uses `r` itself and copies it only into r4
  for bt_memeq. An inline bt_memeq helper, `const` parameters, `inline` and one `||` type test don't change it.
  Asm-block search: bare uses of `b` and `r` take 22 to 14, 4 rounds to 11 lines, no match: the shape is off.
  Round a30: Ghidra's static match helper (out/wip/unpark-pss-a30/bt_hciReqFind-helper.c: `unsigned char t =
  a->type`, case 17/38 before 26, early returns) is 52: it gives the original's loop-top `mov r9,r4`/`mov r8,r6`
  argument copies, but uses them for case 26 too, where the original reads `r`/`e` (r9/r8) and the copies serve only
  bt_memeq; `r`/`list` also come out in r10/r9.
  Round a31: the copies win cse's canonical choice because `r`'s only use is the copy (`make_regs_eqv` keeps the
  register used last), so the original's `r` must have a use after the helper's last use of `a`. Case 26 first,
  `const` on the helper's and the caller's pointers (8 combinations) and an `int m` result are 54-75.
  Round a32 (out/wip/unpark-pss-a32/bt_hciReqFind.c): `return e;` in the loop, `return 0;` after it with an
  `__asm__ ("" : : "r" (r))` before it, and case 26 as one `&&` test give `r`/`list` in r9/r10 and the `bt.s; mov
  #1; mov #0` result (57 raw, 15 aligned); with `-fno-regmove` (no neighbour uses it) the `a` copy takes r4 at the
  loop top like the original's (35 raw). Case 26 still reads the copies: the dispatch block starts at a label that
  is also a fall-through target, so cse's jump following (it needs a BARRIER before the target) never carries the
  `a == r` equivalence from the loop top into case 26. `const` on all four pointers (16 combinations), an inline
  address-compare helper, a `struct dl *` helper parameter, swapped helper arguments, a `while` loop and the cse
  flags don't change that.
- bt_hciInitSeq (081ed110): the original zeroes two frame words at entry from two separate `mov #0` registers and
  saves r10 for case 8; ours shares one zero and reuses it for later byte stores. Cases 2-4 share one `mov #0,r5`
  tail, and case 8's `cur` base differs. A separate initialised local and `a = b = 0` did not help.
  Asm-block search: a `step` use and a bare `0` use take 41 to 28, 4 rounds to 27 lines, no match: the shape is off.
  Round a14: the draft calls FUN_081e1ef8 as `bt_devInitAddr(bt_glob.f20f4)`, but that is the matched
  `int db_load(void)`; with it the draft is still 176 of 222 halfwords (the case 3 jump table differs).
  Round a15 (out/wip/unpark-pss-a15, 121 halfwords, 105 with the old asm uses): the two entry zeros are one
  `long long` field (`r.fc = 0` at 12..19 is a DImode store from a register pair), the call passes
  `bt_glob.f20f4` in r4 (declare `int db_load()` unprototyped), and `bt_hciSend(op, len); return;` sits in case
  7's success block under a `send:` label that the other cases `goto` (the original's send block follows case 7).
  Round a16 (117 halfwords, 21 aligned lines): cases 2 and 3 of the inner switch as `bt_hciSend(op, 0); return;`
  (the others keep `goto send`) make cases 3/4 crossjump into case 2's tail like the original; all 256 mixes of
  direct calls and `goto send` were tried. A `p = &bt_glob.f31` pointer stepped with `*--p` for f30 is 115/20,
  laundered and volatile-copied `g` pointers 82-115 raw but 25-27 aligned.
  Left: case 8 addresses `f31`/`f30`/`cur` from a plain `bt_glob` register (`mov r8,r10; add #49,r8; add #64,r10`,
  so r10 is saved) where ours loads `bt_glob + 49` from the pool (a `g = &bt_glob` pointer at block or function
  scope folds the same; laundering it through `__asm__("" : "=r" (g) : "0" (&bt_glob))` still
  loads the pool word, 119), the prologue order, and cases 3/4 crossjumping into case 2's `bra; mov #0,r5`.
  Round a17 (out/wip/unpark-pss-a17/bt_hciInitSeq.c, 74 halfwords, 20 aligned): case 8 as `p = &bt_glob.f31; c =
  &bt_glob.cur; *p = 0; *--p = 101; *c = &r; ...; *c = 0;` keeps r10. Left: the prologue order (ours issues `extu.b`
  and `cmp/eq #1` before the entry zeros) and case 8's base: the original loads `bt_glob` itself and forms `+49`
  (r8, pre-decremented) and `+64` (r10, for `@(20,r10)`) from it; a laundered `g` gives the base but then postreload
  turns `g + 64` into `p + 16` in the same register (115).
  Round a18 (out/wip/unpark-pss-a18/hs): with a laundered `g`, `p = &g->f31` and `g->cur`, combine still has
  `p = g + 49` and a separate `g + 64` base; regmove then turns `p` into `g` itself (`g += 49`, pre-decrement, `g +
  16` for the base), because `g` dies at the `g + 64` add after `p`. The original's `mov r8,r10` before `add
  #49,r8` means its `g + 64` came first. Direct field stores, `g->f31`/`g->f30`, post-decrement and `c` before or
  after `p` are 74-117; `-fno-regmove` fixes nothing else (177).
  Round a30: the Ghidra decompile shows the draft's structure (its per-case `f17b` stores are the one `++` store
  before the switch); not rewritten.
  Round a31: an `int` or `char` parameter with a cast at the switch, or an `unsigned char` copy, leave the
  prologue order (74).
- bt_chCreditSend (081f74bc): over 200 lines. The original zeroes r10 in the prologue and keeps it for the frame's
  `credits = 0` store far below, holds `&c->f51`/`&c->f52` in r11/r12 and indexes the DLC flags as `@(r0 = 0xf0b8,
  &bt_glob + (m * 118 + j) * 16)`; a zero-initialised local and a single flags load did not reproduce that plan.
  `-fno-optimize-sibling-calls` gives 188 of 195; the other flag sets (cse path lengths 1-30 too) do nothing.
  Round a32 (out/wip/unpark-pss-a32/bt_chCreditSend.c, 30 halfwords, 24 aligned; `-noasm.c` 32): rewritten from
  the original's branches. `&c->f51`/`&c->f52` are pointer locals (`pm`/`pj`, read as `*pm`), which keeps them in
  r11/r12 across the joins; the credits zero is `int ret = 0` that also takes both bt_chSendMscSig results and the
  bt_muxSend result (8 references put it in r10); `h = &bt_glob.mux[*pm].txFree; if (h->next == h) return;` gives
  the `bt_glob + 0xf1f0` base; `df` is read after the mux test (its `extu.b` lands in that branch's slot); each arm
  of the `f7a` test has its own `if (!busy) ... &= ~2`. Left: `pm`/`pj` in r12/r11 unless an
  `__asm__ ("" : : "r" (pm))` follows `pm = &c->f51` (no natural extra `pm` reference found: per-use `c->f51`
  spellings, `pj = pm + 1`, declaration orders and `ret` types don't move it), the `0xfd` argument mask in r0
  instead of r1 in the `f7a > 0` arm, and the last block's schedule (`mov #118,r0`, `mov #4,r2` late). Spellings of
  the `&= ~2` and `|= 0x40` statements don't change them.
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
  Round a30: Ghidra's form (`return (*p & 7) == 0;` and the like per case, `default: return 1;`) with `int`,
  `unsigned char` or `_Bool` returns, `-fno-if-conversion` and `max-crossjump-edges=6` is 82 at best.
- sdp_reqValid (081fa680): first draft at 212 lines. `p`/`len` sit in r10/r11 (ours swaps them), the failure exits
  share one `bra; mov #0,r0` block, and the original stores the attribute byte count into the same stack slot as the
  data-element header length. Draft in out/wip/sdp_reqValid.c; the cse flags reach 196 of its halfwords at best.
  Round a21: 51 aligned with `-fno-if-conversion` (out/wip/unpark-pss-a21/sdp_reqValid.c): if/else `n = len - 3` /
  `len - 2`, an asm use of `p` after case 6's `sdp_deLen`, and the tail `if (len < off) return 0; switch (mode)
  ...; return 1;`. Left: case 4's `p + 6` is cse'd into r8 where the original adds 6 twice, case 6 keeps `p + off`
  in r9 and recomputes `+ 2`, and case 2's success `bf.s tail; add #2,r8` layout.
  Round a22 (out/wip/unpark-pss-a22/sdp_reqValid.c, `-DV=n`): case 4 written as a nested success arm, `&p[6]`,
  a block-local `q = p + 6`, and `off = 6` with `p + off` keep the shared `p + 6` (31-33 by out/wip/unpark-pss-a22/al.py's
  aligned count, 161 raw); the cse path flags and `-fno-delete-null-pointer-checks` don't change it either.
  Round a33: callers declare `unsigned char nattr`, but the firmware's `extu.w` makes `unsigned short hdr` right;
  no rewrite closer.
- bt_lnkReqDrop (081eed44): 38-case switch. The original saves r9 but never uses it and shares one `return 0` block;
  compare cases return through `bt.s`/`bra` pairs. An `int ret = 1` returned everywhere saves r9 but keeps it live;
  plain `return 1` drops the r9 save; a `ret` set per case uses it.
  Retry: `nothrow` on the earlier callees and the flag sweep (`-fno-if-conversion2` 146 of 198) don't change it.
  Asm-block search: no block improves it (51 lines).
  Round a27: appended to bt_lnkConnDone.c (same-file callees, implicit nothrow) it is 97 aligned lines.
- bt_scoConnRequest (081f17a0, C in out/wip/btcore, 75 aligned lines): the link search keeps `l` in r2 where the
  original computes it in r0 and reloads it from the frame for bt_os_memeq, which shifts the loop exit and the
  `fail`/`l + 64` registers (r9/r8, original r8/r9); the abort block stores `tmrCb` through the `bt_glob` register
  (`@(r0,r3)`) where the original loads `bt_glob+0x13c`. Loop forms, index types and a `g = &bt_glob` pointer at
  function or block scope don't fix it.
  Retry: `nothrow` on the earlier callees and the flag sweep don't change it.
  Asm-block search: a `fail` occupy and an r1-pinned `l` block take 50 to 34, 4 rounds to 26 lines, no match.
  Round a27: appended to bt_scoAlloc.c (same-file callees) it is 90 aligned lines.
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) is 219-222
  aligned lines at best (`-fno-rerun-cse-after-loop`), no structural change.
- Mds_PbDecodeUcs2 (08179590, C in out/wip/unpark-pss-b22/Mds_PbDecodeUcs2.c, 33 aligned lines): `"80"` (strstr `"FFFF"` then
  FUN_08046bc4, else gsm0_To_utf8), `"81"`/`"82"` (malloc `len / 2`, hex decode, Mds_PbDecodeUcs2Ext with base
  `buf[2] << 7` or the u16 at `buf + 2`) and a gsm0_To_utf8 fallback, each a `static __inline__` helper; strncmp's
  address is cse'd into r12. The original keeps in r8, out r9, len r10, max r11, copies `in` to r12 (and `out` to
  r13 in 81/82), shares one gsm0_To_utf8 call between the `"80"` path and the fallback and computes `end - p`
  from a `p = in + 2`. Pinning in/out/len/max (all 16 subsets) gets the prologue but not the helper copies.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing
  (84 aligned lines).
  Retry (unpark-pss-b18): dropping the `len` pin (`register int len __asm__("r10")`) alone takes the draft from 84
  to 64 aligned lines (out/wip/unpark-pss-b18/Mds_PbDecodeUcs2.c); dropping any other pin with it is worse. The
  original has no sibcalls: the "80" path's fallback and the final gsm0_To_utf8 share one `jsr` and the
  FUN_08046bc4 call `bra`s into it, which `int ret; if ... ret = Dec80(...); else if ... else ret = gsm0(...);
  return ret;` gives (Mds_PbDecodeUcs2_ret.c, shared tail right, registers further off: 92 lines of a full compare
  against 90).
  Retry (unpark-pss-b19, out/wip/unpark-pss-b19/pb_c2.c, 61): the original copies Dec80's `in` (r12) but uses
  `out`/`max` directly, and copies both `in` and `out` in Dec81/82. The tree inliner substitutes a parameter only
  when it and the argument are both `const`, so `char *const out, const int max` in Dec80 with the pinned outer
  locals `const` gives the `mov r8,r12` copy; left in Dec80 are the `len` copy (ours r13, the original reuses r10)
  and `p` in r12 instead of r8. A sweep of `const` on in/out/max of each inline, pinned or not, chain or `ret`
  form (256 variants) is 61 at best; Dec81/82 in single-exit form (`ret = 2` first) is 64-83.
  Retry (unpark-pss-b20, out/wip/unpark-pss-b20/Mds_PbDecodeUcs2_ret.c): the `ret` form of pb_c2 with in/out/max
  pinned is 72 against pb_c2's 61; Dec80 still copies `len` (r13) where the original reuses r10.
  Retry (unpark-pss-b22, 33): with `-fno-if-conversion` in the file flags that `ret` form is 35 (pb_c2 48), and
  Dec82 as `if (in == 0 || out == 0) ret = 2; else { ...; if (buf == 0) ret = 1; else { ... } } return ret;` 33.
  Left: Dec80's `len` copy and its `p = in + 2` computed before the null test (the original builds it after the
  strlen, `mov r12,r8; add #2,r8`), and Dec81, where the original keeps `ret` in r9 (`mov #2,r9` in the null
  test's slot, `mov #1,r9` before the malloc) with `out` copied to r13. All 16 pin subsets times the
  original/`ret = 2`-first/nested single-exit forms of Dec81 and Dec82 are 33 or more, the Dec80 parameter order
  (24 orders) changes nothing, and `p` set after the strlen is 45.
  Retry (unpark-pss-b23): `p` declared and set after the strlen with or without a `register ... __asm__("r8")`
  pin (pins in inlines change nothing), each of the 8 outer pin subsets, an outer `in` copy pinned to r12/r8 for the
  Dec80 call (114-136), and `-fno-rerun-cse-after-loop` with the cse path flags (33-86) do not beat 33.
  Retry (unpark-pss-b24): the three strncmp results and Dec80's strstr result in block-locals, and Dec81's `out`
  copied between the `in`/`out` null tests (all 32 combinations) stay at 33.
  Retry (unpark-pss-b27): one-use sweeps over every variable of the draft and its three helpers: only `ret` after
  Mds_Dec81's last store moves it (33 to 30).
- SieHfp_UrcCpin (08189f54, C in out/wip/unpark-pss-b20/SieHfp_UrcCpin.c): the `add #-8,r15` of the SMS-type-1 call sits at the branch site in the
  original (`bf L; add #-8,r15; bra X`), ours schedules it into the call block. `==`/`!=` swaps, a goto to a shared
  call and a `cmds` variable don't move it.
  Rebuilt (unpark-pss-b20): 3 aligned lines, the SieHfp_InitSeqDone Cnmi block inside `pin == 2 && pin != st`,
  else `TestBit(flags, 19)` clears it and cancels the CLCC query; then SetParam7(pin) and SetParam27(1).
  Retry (unpark-pss-b23): the firmware has the push-then-`bra` stub in only one other place,
  BssGap_CallServiceListGetCB (matched): `mov.l str,r4; add #-4,r15; bra X; mov.l r12,@r15`, where three identical
  BssGap_RespServiceListGet calls differing only in `r4` are crossjumped and the `add #-4` of each copy stays at its
  site. So the stub here probably marks the sms1 call's remainder as a crossjump target shared with a second,
  identical call; no such second call was found. No varargs, alloca, 64-bit or struct-return local is involved.
  Retry (unpark-pss-b24): only the stub enters X in all three originals, so no second call site survives. A second
  sms1 call on the not-found path (4 aligned lines, merged fully into one block), one in a `default:` of the
  Cnmi switch (19), `if (sms == 1)` first (11) and `t = sms; if (t != 1) {loop} Fn(t == 1 ? SmsCmds1 : CnmiCmds)`
  (24: one push before the test, not threaded) do not split it. A partner whose code from `mov r9,r4` on is
  identical but has no `add #-8` before it would give the stub: a 6-argument call right after another one has none
  (the deferred pop cancels the push; seen with the sms1 call written after the Cnmi call), but that leaves two
  `jsr`s.
- Psc_UrcPpbl (081855d4, C in out/wip/pss-high-r5): 16 halfwords, prologue order only: the original loads the memset
  address into r9 before computing and spilling `slot = d+0x94`, and stores the spill after the `cs[0]` byte. The
  `slot` assignment at every position before the `(` parse (plain or through a block-local) is 16 or worse (after
  `pcs[0] = ...` `slot` takes r10 and `pcs` spills), a `__typeof__(memset) *` local changes nothing, and one
  occupy/asm-use block search (r0-r2, r8-r10) gets 14 (`Psc_UrcPpbl_occ.c`).
  Retry (unpark-pss-b6): no `slot` local (`d->slot.code` twice, 202) and `slot` from a `static __inline__` getter
  (205 or 16) don't give the late spill.
  Retry (unpark-pss-b13): the sched2 dump gives the `slot` spill store an output dependence on the `cs[0]` byte
  store with priority 52 against 51. `const` on `d`, `p`, `status` and `slot`, `char cs[10] = ""` (198) and `slot`
  set after the cs/raw inits (191-205) don't.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing
  (6 aligned lines).
  Retry (unpark-pss-b21): the file-flag sweep (17 flags and `--param max-cse-path-length=1..10`, each with and
  without `-fno-strict-aliasing`, `-fno-delete-null-pointer-checks` among them) changes nothing.
  Retry (unpark-pss-b22): `slot = &d->slot` written inside a call argument or an assignment before the parse (each
  argument of both memsets and of GPhoneParse_Char, the `pcs`/`praw` stores) is 6-23 aligned lines, and the
  `cs[0]`/`raw[0]` stores inside the memset arguments (one, the other or both) stay at 6.
  Retry (unpark-pss-b28): Mds_UrcCusd's direct `raw[0] = empty[0]; memset(raw + 1, ...)` without the `pcs`/`praw`
  pointers is 21-58 against 6.
- Psc_FrameReadAck (08186d7c, C in out/wip/pss-r5, 11 halfwords): the ack-frame arms after the checksum compare
  only. The original issues `mov #4,r1` before the `r14+6` address of `ack[2] = 4` (so dbr takes it from both arms
  into the `bf.s` slot) and `r14+7` for `ack[3]` before the `f[0x209]` store; ours computes each address first.
  Statement orders of the three stores (36 tried, best 8), a value local, a hard-register value and the
  cse/crossjump/sched flag sweep don't give it.
  Retry (unpark-pss-b6): `d->frame[0x209]`/`[0x207]` instead of `f[...]` (84-88).
  Retry (unpark-pss-b11): pre-sched2 order already matches (`mov #4` first); sched2 ranks the `r14` copy at
  priority 4 over the constant's 3 (the `add #6` costs 1), so a tie needs one more store in each arm's chain.
  `ack` as a struct (`ack.len`, `ack.status`), an asm-pinned `int`/`char` value, and `ok = cmp; n = 4; if (ok)`
  (gives the shared `mov #4` slot but keeps `movt; tst`) don't.
  Retry (unpark-pss-b12): `ack[2] = ack[1] + 3`, a separate `fp = f` for the `f[0x209]` stores stay at 11; an
  `a = ack` pointer for `a[2]`/`a[3]` and the checksum in a local first are 103-228.
  Retry (unpark-pss-b13): `const` parameters change nothing; `__attribute__((malloc))` on Psc_FrameBuf gives 43.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) and
  `-fno-strict-aliasing` change nothing (5 aligned lines).
  Retry (unpark-pss-b21): the file-flag sweep (17 flags and `--param max-cse-path-length=1..10`, each with and
  without `-fno-strict-aliasing`, `-fno-delete-null-pointer-checks` among them) changes nothing.
  Retry (unpark-pss-b25): the arms swapped (`!=`), `f[0x207] == d->csum`, `ack[2] = 4` before the `if` and all
  144 orders of the arms' stores and `ret = f` are 4 aligned lines at best (the mismatch arm's `ack[3]` before
  `f[0x209]` gives the match arm's order but breaks its own).
  Retry (unpark-pss-b26): the arms as an inline `Psc_AckSet(ack, f, ok[, st])` (13-38), the match arm's stores through
  `ret` (`ret = f; ret[0x209] = 1;`, 7) and `f` assigned after the declarations (5) do not reorder the arm.
  Retry (unpark-pss-b27): one-use sweeps of `c`, `d`, `done`, `f` (`"r"` and `"X"`), `ret` and `type` stay at 5.
  sched2 gives `mov r14,r2` priority 4 and `mov #4,r1` 3 because both chains end in the same `ack[2]` store and
  only the address chain has the `add #6`, so no extra store in the arm can tie them.
- SieHfp_InitSeqDone (081883c8, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_UrcCpin. Needed so far: `while (cmds[i] && strncmp(cmds[i], s_cnmi, 7) != 0) i++;`, an int-declared
  GPhoneInd_QueryCIND and an unsigned `type`. Best draft (out/wip/unpark-pss-b3, 98 halfwords, mostly a 2-byte
  shift): `struct SieHfp *p = h;`, `if (type != 1) { loop; Cnmi call } else Sms1 call`, a case 2/0/3 switch. The
  original's `bf loop; add #-8,r15; bra X; mov r11,r4` against our `bt.s X; mov r11,r4` looks like a far-branch
  stub; inline helpers, goto/ternary forms and the flag sweep don't give it. The stub occurs only in these three
  functions, in the same inlined block (type test, Cnmi loop, the two FUN_081a588c calls), so it is one shared
  helper or macro. It is no far branch: the sms1 call is split after its push and the `r4 = p` copy (stub `add
  #-8; bra D; mov r11,r4`), D (the rest of its arguments) sits after the Cnmi call and falls into the call both
  share, so the two halves were separate blocks before sched2 (unpark-pss-b21: X is not the C/S crossjump, `r5 =
  SmsCmds1` is in it; in the pre-sched2 RTL the push and the `r4` copy are not adjacent, so the split is likely
  made by sh_reorg/dbr). `-freorder-blocks`, `-fsched2-use-traces`/`superblocks`, `-ftracer`, `-fno-crossjumping`,
  a duplicated Sms call (fully merged) and ternary/cmds/local forms stay at 3. A `t == 1 ? SmsCmds1 : CnmiCmds` argument to one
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b19): GPhoneInd_QueryCIND, GPhoneClcc_Query (081a23e0) and GPhoneCpin_Query (081a3048) are
  `void` in their C units but this caller needs them `int`: any of the 7 `void` combinations is worse (8-21 aligned
  lines against 3), as is `void` for FUN_081a588c, 081a3538, 081a3800 or GPhoneAtReq_Set (5-8).
  Retry (unpark-pss-b23, b24): see SieHfp_UrcCpin's notes (a crossjump stub like BssGap_CallServiceListGetCB's).
- Hfp15_InitSeqDone (0818b5c4, C in out/wip/unpark-pss-b20/Hfp15_InitSeqDone.c): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_InitSeqDone and SieHfp_UrcCpin.
  Retry (unpark-pss-b8): the matched SieHfp_/Hfp15_ neighbours all build with plain `-Os -fno-gcse`, and ours
  never splits the sms1 block, so there is no `bra` target for an empty asm to act on.
  Rebuilt (unpark-pss-b20): the SieHfp_InitSeqDone draft with Hfp15 offsets is 3 aligned lines (the sms1 stub
  only); the `sms == 1` call first is 15.
  Retry (unpark-pss-b23, b24): see SieHfp_UrcCpin's notes (a crossjump stub like BssGap_CallServiceListGetCB's).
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b18): removing any one of g_md5.c's four dummies is equal or worse (618-687).
- DA_vcExport_Encode_strcat (080be534, C in out/wip): the original spills `ret` and `max` to frame slots and saves
  r12/r13 without using them. `volatile` ret/max gives the frame but not the r12/r13 saves, and swaps dst/src.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing;
  `if (room != 0) if (room > slen)` and `slen < room` are 20-25 aligned lines.
  Retry (unpark-pss-b25): an asm clobbering r12/r13 gives the saves (16-17 aligned lines with `volatile`
  ret/max); dst/src stay swapped, also with parameter copies in either order.
  Retry (unpark-pss-b27): an asm use of `dst` at the head of the final `else` is 15 aligned lines (r12/r13 still
  unsaved); no other variable or position helps.
  Retry (unpark-pss-b28): Ghidra gives four parameters (`self, dst, max, src`). The callee-sequence siblings
  sSMS_/sDeviceData_/sPhonebook_CreateSysCallName (matched, same calls) keep `ret` on the frame only because r8-r13
  all hold values; here four values need callee-saved registers, so the original's r12/r13 saves still point at two
  more.
  Retry (unpark-pss-b29, out/wip/unpark-pss-b29/DA_vcExport_Encode_strcat.c, 9): with plain (non-volatile) `ret`
  and `max`, two uninitialised hard-register dummies `register int kr12 __asm__("r12"), kr13 __asm__("r13");` used
  by `__asm__ ("" : : "r" (kr12));` and `(kr13)` before the `return` give the saves, and with r8-r13 taken `ret`
  and `max` spill to the original's frame slots; an asm use of `dst` before the first strlen puts dst/src in
  r10/r11. Left: the original stores `ret` through r0 in the init, the owner and the src arms (ours r1) and lets
  the `self == 0` arm fall through. ret types (long, unsigned, short, char), `ret = 0` as a statement, the first two
  tests merged with `||` and `return (int)ret` stay at 9.
- sDA_BssOppWrite_callDataComposeFunc (080bbde8, C in out/wip/pssl3, 57 halfwords): register allocation only; the
  `ret`, first-list and second-list locals rotate through r9/r10/r11 against the original. Retry (out/wip/unpark-pss-b):
  without the draft's `asm ("" : "+r" (da))` it is 32 aligned lines: ours then keeps `da + 64` in r13 and spills
  `srcLen`, the original recomputes `da + 64` per use, keeps `srcLen` in r13 and tests the length as `0x1001 >= len`
  (`cmp/hs`). With the asm, `ret` pinned to r9 is 42; pinning `da` or `parser` is worse, and the asm at other statements
  changes nothing.
  Retry (unpark-pss-b5): an uninitialised hard-register dummy (r9-r11) on `ret`/`da`/`parser`/`len` at every statement
  changes nothing.
  Retry (unpark-pss-b17): without the asm the draft is 24 aligned lines with the current headers
  (out/wip/unpark-pss-b17/sDA_BssOppWrite_noasm.c). Separate `req == 0`/`req->da == 0` tests, `0x1001 < len`,
  `len >= 0x1002`, `!(len <= 0x1001)` and the flag sweep change nothing; `srcLen` set later is 42.
  Retry (unpark-pss-b21): the file-flag sweep (17 flags and `--param max-cse-path-length=1..10`, each with and
  without `-fno-strict-aliasing`, `-fno-delete-null-pointer-checks` among them) changes nothing.
  Retry (unpark-pss-b25): `!(0x1001 >= len)`, `len < 0x1002 ? 0 : 1`, `(int)len` and a signed `len` stay at 24.
  Retry (unpark-pss-b27, out/wip/unpark-pss-b27): the length test as `max < len` with a local `unsigned int max =
  0x1001` gives the original's `cmp/hs; bt` (20); with the statements before the first append ordered `handle`,
  `len = 0`, `srcLen`, `coded`, `codec`, `more` it is 15 (`sda6.c`, best of all 720 orders). An asm-use sweep finds
  any asm after `codec = da->codec` flips the allocation (6, `sda5.c`): the volatile asm flushes cse's table, so the
  `da + 64` base is not shared with the encode calls; left is the barrier keeping the `handle`/`codec` loads apart
  from the strlen setup.
  Retry (unpark-pss-b28): the asm works because cse_insn flushes its whole hash table at a volatile asm, so the codec
  load's `da + 64` base starts a new cse path; the matching path-length param (1-8) breaks other blocks. At the asm's
  place `do { } while (0);`, empty `while`/`for`/`switch`, `if (opp == 0) goto out;`, `(void)opp;` and `opp =
  req->opp;` are 20-25; `more` as an if/else or a ternary 57-63; the append chain split into `if (ret == 0)` blocks
  25-83. `codec = req->da->codec` keeps the bases apart (5 aligned lines at the best of 120 statement orders) but
  loads `req->da` again.
  Retry (unpark-pss-b29, out/wip/unpark-pss-b29/sDA_BssOppWrite_callDataComposeFunc.c, 5): `codec = da->codec;`
  first, then `__asm__ ("" : : "r" (opp));`, then handle, srcLen, coded, len, more (best of 264 orders and asm
  places); left is the sched2 interleave of the codec load with the handle load and the `parser + 4` copy, which the
  asm barrier keeps apart. An asm before the encode call, asms taking `parser->data`/handle/codec as inputs (8-10)
  and the sibling DataAccess_BssFBusServiceWrite_SendCall's `int` length, `int *outLen` and `(unsigned int)len >`
  test (15) do not help.
- RingBuf_Write (08051bb8, 456 bytes, C in out/wip/pss-r1/RingBuf_Write.c): 136 of 232 halfwords. The original
  keeps `src`, `n`, `ret` and the write offset in frame slots and holds `n` (memcpy) or the wrapped length (memmove)
  in r10 across the first of the two split copies, subtracting the first part after the call. Written plainly
  (`n - first` as the argument) ours has the same size but keeps the offset in r13; a `rest = n - first` local
  spills the offset like the original but computes `rest` before the call. A `rest = n` copy is folded into `n`,
  and static inline move/copy helpers change nothing. Count and new size also swap r6/r8 after the realloc.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) is 46 aligned
  lines at best (`-fno-regmove`, but 175 halfwords), no fix.
  Retry (unpark-pss-b26, out/wip/unpark-pss-b26/RingBuf_Write.c, 44 aligned lines against 53): the realloc failure arm
  stores the three zeros before `ret = 2`, so they come from the spilled `ret` (0) like the original's. Left:
  `newSize` and the `count` load swap r8/r6 in the size update, which renumbers the copy arms. `newSize` in the final
  modulo (65), `offset` uninitialised (80), `offset` declared before `ret` (90) and the arms of `newBuf == 0` flipped
  (55) are worse.
- tti_canon (082395a0, C in out/wip/h3c): the tail is `nbytes = cbp->cnt > nbytes ? nbytes : cbp->cnt; return
  nbytes;` (the original's `mov r9,r1; mov r1,r9; mov r9,r0`). Left: the original keeps the two `*done = 1; goto
  out` blocks (cbuf non-empty, tti_edit non-zero) separate where jump2 cross-jumps them, and a register permutation
  (original dev r10, nbytes r9, cbp r12, lock address r13; ours r9, r12, r13, r10). else/goto/return forms tried.
  jump.c only treats labels as different when a real insn sits between them (USE/CLOBBER and notes are skipped in
  cross-jump mode), and the two blocks are the same two insns before the same jump.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) (2.95) changes
  nothing.
- io_write (082321a0, C in out/wip/h3c): blocks, frame slots and callee-saved registers match (dev r13, pmd r9, n
  r12, ctp/msg/ocb spilled). The copy loop needs `ctp->iov[i].iov_base`/`.iov_len` (GETIOV macros keep ctp in a
  register) and the tail needs a second copy of n (`len = n`) for head/wait_add while `cnt += n` keeps n. Left: 161 of
  688 halfwords, all reload register choices (the original loads dev via `@r6` straight from the incoming ocb and
  picks r0/r6 for spilled-pseudo reloads where ours picks r1/r3/r7); declaration order, an `off` local and inline
  offsets do not move them.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) (2.95) changes
  nothing.
- tti_edit (0823a300, C in out/wip/h3c): logic is right (prefix keys, VERASE falls into the VDEL code by `goto`), 752 of
  992 halfwords. As in tti_canon, the original keeps every `kick(dev); return 0` tail separate where ours cross-jumps
  them into one; per-branch `return 0`, -fexceptions and the usual -f flags do not stop it. Before jump2 ours has
  all 9 kick calls like the original, jump2 leaves 5; `-gcc=nto2.95` and -fno-function-cse merge them too, and the
  insns compared (`mov r10,r4`, the address load, the call) are the same in every tail, so a different argument
  expression would show in the output.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) (2.95) changes
  nothing.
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b26): the `bf.s out; mov #0,r11` after `len & 1` looks like dbr taking the `fail` block's `ret =
  0` into the slot, but `goto fail` there leaves the slot empty (28); `__asm__ ("" : "+r" (ret)); ret = 0;` before the
  room check gives the original's `jsr` slot `mov #0,r11` but loses the `len & 1` one (28, out/wip/unpark-pss-b26).
- SMS_GcfMsgMgr_Call_DeleteEntryCB (08094920, early draft in out/wip/pss-r2, 452 halfwords differ, 606 against 610):
  sSMS_DeleteEntry and sSMS_CheckObject inlined (strings name both), frame 80: obj 0, storage 36 (`unsigned`), count
  40, items 44, index 48, result 52, value 56, str 60, spills objectId/mode 64/68 and CheckObject's ret/ok 72/76.
  `struct SMS *const m` on both inlines gives the original's prologue, the m copies (r8/r10) and the frame; the
  first difference is the items/count zero stores (the original stores them from the outer `str = 0` register, index
  from `i`'s), then the CheckObject storage branches and the literal pool position. Its loops test
  `(i < count) & (ret == 1)` at the top, `mode == 0` jumps straight to the Object_Delete block. One session of work.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b28): DD_GcfMsgMgr_Call_DeleteEntryCB's nested `SmsResult_toStr(sSMS_DeleteEntry(...), &str)` is
  unchanged (108 aligned lines).
- SMS_GcfMsgMgr_Call_DownloadCB (080931d0-08093778, 0x5a8 bytes, frame 0x218): one function with sSMS_Download and
  the sSMS_ProcessDownload state machine inlined; `bodies` splits it at 080932fa, 08093518, 080935a0, 080936b4 and
  08093710. First draft (unpark-pss-b27, out/wip/unpark-pss-b27/SMS_GcfMsgMgr_Call_DownloadCB.c, from Ghidra and the
  SwitchStatusCB shape): 150 aligned lines, same size, with the CreateDevice test written `if (ret != 1) error; else
  {...}`; the control flow up to the download loop matches, the rest is register allocation (the original keeps the
  download state in r13, ours on the stack). sSMS_Download takes `(m, count, storages, &results)` (the count is loaded first).
  Retry (unpark-pss-b28, out/wip/unpark-pss-b28/SMS_GcfMsgMgr_Call_DownloadCB.c, 62): `struct SMS *const m` on both
  inlines (sPhonebook_DownloadViaAT's style) is 150 to 64 (either one alone changes nothing); case 3's end test as
  Ghidra shows it, `(total != 0 && used == 0) || (total != 0 && used != 0 && read >= used)`, 62. Left: case 3's
  registers (the original zeroes r8 before the two frame tests) and the result arms after sSMS_ProcessDownload.
  Retry (unpark-pss-b29, out/wip/unpark-pss-b29/SMS_GcfMsgMgr_Call_DownloadCB.c, 2): case 3's end test as two
  `else if` arms (`total != 0 && used == 0`, then `total != 0 && used != 0 && read >= used`, each `ret = 1; state =
  0;`, 45); the result arms as `switch (r) { case 1: ... case 2: ... default: ... }` (16); the address-taken locals
  zeroed by statements in the order entryId, objectId, st, total, used, with `case 5: state = 0; break;` and a
  separate `default:` after it (8); ObjectAccessCore_Device_Delete takes `(db, devId)` as in its matched callers
  (7); case 4's sSMS_Insert result in its own `r` (`ret` stays unless `r == 7`, 2). Left: sched2 loads the
  inlined parameters storage then devId, the original devId first. Swapped parameter order swaps their frame
  slots (12); `const`, int/unsigned/long types, a `d = devId` copy, decl orders in sSMS_Download and the flag
  sweep stay at 2.
- SermuxLink_RecvCtrl (0815df0c, C in out/wip/pss-high6, 76 halfwords): the control-frame handler (`type` 0x63, 0x0f
  and 0xef switch, a `switch (ctrl)` for 0x2f/0x43 inside 0x63). Same instructions; cross-jumping keeps the first
  `SermuxLink_SetState` sibcall (after `Sermux_SendVersion`) and redirects case 0x0f's into it, where the original
  keeps case 0x0f's copy and the 0x2f path branches into it (as both do for `MuxChan_SetF64`). Inverted SendVersion
  tests, `return`/`break` arms, a shared state variable and a `goto` into case 0x0f's `state = 2` tried. Repeated
  rounds of the scripted occupy/asm-use/constant-use search get 46 halfwords (out/wip/pss-low-c).
  Retry (unpark-pss-b17): an empty then-arm for `SendVersion != 0`, `return` after either SetState sibcall,
  `!SendVersion()` and the flag sweep with `-fno-thread-jumps` stay at 10 aligned lines.
  Retry (unpark-pss-b25): case orders (0x0f or 0xef first, 0x43 before 0x2f) and inverted `if`/`else` arms
  around the SetState calls (`version == 0` first, `dlci != 0` first in case 0x0f or 0x43) are 10-35.
  Retry (unpark-pss-b26): in the original every SetState sibcall shares case 0x0f's tail after its `mov #7,r5` (the
  0x2f arm enters it with `bf.s X; mov #5,r5` and `bt.s X; mov #2,r5`); ours keeps the 0x2f arm's copy. Arm flips
  change nothing.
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) on l2h.c changes
  nothing (17 aligned lines).
  Retry (unpark-pss-b18): removing any one of l2g.c's/l2h.c's three asm uses is worse (34-47 aligned lines).
- DataAccess_GetPhonebookInfo (080bd3e8, C in out/wip/pss-mid11, 86 halfwords): the table match with the struct
  argument. The original spills `args.model` (frame 116) and the `i * 11` giv and keeps `v`/`found` in r12/r4; ours
  spills `v` and `found`. Indexed loop (needed for the `bra` entry), declaration orders and `found` types tried.
  Retry (unpark-pss-b6, out/wip/unpark-pss-b6/g_gpi.c): a greedy search of barrier-free hard-register dummies
  (an uninitialised input or a def/use pair per statement, variable and register; r4/r12/r13; `sweep.py`/`greedy.py`
  there): 86 to 56 (r4 pairs on `d` and `v`), then flat.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b18): removing any one of g_gpi.c's three dummies is worse (38-44 aligned lines against 36).
  Retry (unpark-pss-b27): asm-use sweep, a use of `best` after line 51 gets 41 to 38.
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
  Retry (unpark-pss-b17): without the `"X"` asm, `storage == 1 | storage == 2`, a split `ret == 1` test,
  `3 >= storage`, `1 != storage`, `storage - 1 <= 1` and swapped `||` operands are all 27 aligned lines; the asm
  before the unknown-storage `else` is 9; the flag sweep changes nothing.
  Retry (unpark-pss-b18): the b6 draft without its `"X"` asm is 27 aligned lines against 3.
  Retry (unpark-pss-b19): `storage` renamed as a parameter and copied at the top or after the locals is 23-41.
  sSMS_DevPropSet (08091010) is `void` in its unit but ends in a sibcall, so the `int` here is right.
  Retry (unpark-pss-b25): without the asm, the storage-dependent property block as a `static __inline__` taking
  `storage` (78), a copy `st = storage` for it (41) and `e` declared first (27) do not flip the allocation.
  Retry (unpark-pss-b26): a one-asm-use sweep of `storage` puts the missing reference at the head of the last `if (ret
  == 1)` block: an `"X"` use there is 1 aligned line (the `mov #100,r0` address reload, out/wip/unpark-pss-b26/
  sSMS_CreateDevice_X.c), `"r"` 2. Natural forms there flip the allocation but keep a test cse cannot fold: `(ret ==
  1) & (storage <= 3)`, `ret == 1 && storage < 4` or `!= 4` (10, `_bitand.c`); `storage <= 3 && ret == 1` 11. Moving
  the switch-state block after the `storage <= 3` if/else (32), `!(storage > 3)` (27) and `storage != 1 && ret == 1`
  (32) do not.
  Retry (unpark-pss-b27): the `.lreg`/`.greg` dumps show three pseudos for r12/r13: `storage` (7 refs over 91
  insns, 0.154), the `&storageStr` base (4/60, 0.133) and `e` (3/26, 0.115); the original spills `storage`, so it
  ranks last. The `"X"` use works by stretching `storage` to 125 insns (regmove can no longer fold the range test's
  `storage - 1` into it). A fifth `e` reference instead pushes the `&storageStr` base out (44); `__builtin_expect` on
  the `e` test changes nothing (`-Os` frequencies are flat). One-use sweeps of `e`, `ret` and `sw` stay at 27.
- sppcrd_write (081e0088, C in out/wip/pss-high13): 252 halfwords. The original keeps more separate `ret = -1` tails:
  the switch range check and the case 9/case 1 `f12 > 1` arms each load -1 and branch to their own store, and the crdser
  call arms don't share one `jsr` tail. The counters are also rotated (`found` r9, `i` r10, offset r11; ours r10, r9,
  r12). Declaration orders and case 4 as `ret = -1; if (... == 0) ret = len` or an else-if chain tried. Retry: the
  remaining blocks are crossjump/layout: the original's call arms branch to one shared `bt`-and-store-`-1` block with
  the `tst r0`/`cmp/eq #1` in the delay slot. Asm-block search: occupying `found` after case 0's `f28 = slot`, a
  use of `ret` before case 1's ctlOff and occupying `j` after case 0's `j == 2` test give 91, so the case 0/1 shapes are
  off. No flag moves it.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b23): 92 aligned lines with `-fno-strength-reduce`; no new shapes tried.
  Retry (unpark-pss-b24): every `if (crdser_x(...) != k)` with the result in a block-local first (all, each alone,
  all but each) stays at 92; `default:` first (111), `return -1` (92), `case 6:` with it (92).
  Retry (unpark-pss-b27): asm-use sweep, the use of `ret` before case 1's ctlOff is still the best single use (104 to
  69 aligned lines on the current draft).
  Retry (unpark-pss-b28, out/wip/unpark-pss-b28/sppcrd_write.c, 104 to 83 aligned lines): the jump table sends case 8
  to the setMode call and case 9 to the `&m->data` call (the draft had them swapped; the order of the case bodies is
  7, 8, 4, 0, 1, 5, 2, 3, 9, 6); hsp_write's free-slot search (the loop reuses `i`, `if (i == 2) { ret = -1; break;
  }`, the handle in a `pc` local before the slot stores) and its own `case 6: ret = -1; break;` before `default`.
  Retry (unpark-pss-b29, out/wip/unpark-pss-b29/sppcrd_write.c, 53): the b28 draft's free-slot loop tested an
  uninitialised `j < 2`; hsp_write's `i < 2` is 83 to 53. Left is crossjumping: the original merges the `bt end`
  of the case 7 (`tst r0,r0`) and case 8 (`cmp/eq #1,r0`) tests into case 1's disconnect tail and keeps separate
  `jsr`s for disconnect and flowOn (only linkConnect and sniff share one), where ours shares one argument/`jsr` tail
  among flowOn, linkConnect and sniff; `ret` is spilled (`@r14`) in both. The flag sweep (21 `-f` flags and path
  lengths 1-10) changes nothing.
- obsrv_event (0820f0f4, the OBEX server event handler, C in out/wip/btprof, 864 of 852 halfwords, ~270
  register-exact ops off): the outer switch on `ev->type`, its case order (2, 4, 9, 10, 11, 12, 14, 3, 5) and the
  inner switches match. `p` is a local because `obsrv_destroy(&p)` takes its address. Uses its own `struct obsrv_e`
  view (fields at 0xb0-0xe4, 0x124-0x248) rather than obsrv.h. Type 10 sub 5 needs one constant per case
  (`case 0x40: a = 0x40;`), which keeps the compare tree; type 10 sub 6 is the byte-table switch in that order.
  Left: the type 4 app-parameter loop (the original computes `i + 1` and `i + 2` up front and addresses the local
  through `&s`), the type 10 sub 1 branch order and its tails, which the original crossjumps into type 11's
  `state = 3; obsrv_close(p)`, and the scheduling in type 3. Not yet swept.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) is 191 aligned
  lines at best (`max-cse-path-length=6`), no structural change.
  Retry (unpark-pss-b28, out/wip/unpark-pss-b28/obsrv_event.c): obsrv_close is `void` in its two matched callers; the
  draft's `int` declaration made it 200 aligned lines, `void` 189. `int` callback types change nothing.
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b25): `--param min-crossjump-insns` does not exist in 3.4.
- SMS_GcfMsgMgr_Call_GetPropertiesCB (08092614, C in out/wip/pss-mid20, sSMS_ReadTEStorages inlined, 27 ops): needs
  `if (ctx->m != 0) { m = ctx->m;` (avail test and GetControlMode on `m`, the rest on `ctx->m`), the storage test as
  `!= 3` with the TE arm second, `phoneResult != 1` before the success arm and `i++, p++` in the loop. Left: `ctx`
  and the inner loop index swap r10/r11; the inner loops load `ctx->list` in the `jsr` slot and index it with
  `mov r13,r0; @(r0,r8)` where ours adds in the slot; the TE arm reloads `count` for the second store (ours
  if-converts the -1/count arms into one store pair). Swapped compare operands, `volatile`/`unsigned` count and
  declaration orders tried.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b25): `arg` cast at each use instead of the `ctx` local is 70 aligned lines against 68.
  Retry (unpark-pss-b27, out/wip/unpark-pss-b27/SMS_GcfMsgMgr_Call_GetPropertiesCB.c): the read-list loop as `for
  (...) if (match) break; if (j < numRead) p->accessType = 1;` gets 68 to 25 aligned lines (an asm use of `j` before
  its `break` gives 26); the same shape on the write loop, `j = numRead` instead of `break`, a `p->accessType == 0`
  loop condition and swapped compares are worse.
  Retry (unpark-pss-b28, out/wip/unpark-pss-b28/SMS_GcfMsgMgr_Call_GetPropertiesCB.c, 13): the read loop as `if
  (match) { p->accessType = 1; break; }` (GetSupportedStoragesCB's shape) with one of the two compares written
  `sSMS_PropertyFromPhone(...) == ctx->list[i]` (both swapped is 127). Left: the original loads `ctx->list` into r8 in
  the `jsr` slot and indexes it `mov r13,r0; @(r0,r8)` after copying the call result to r2, where ours adds in place;
  `const` parameters on sSMS_ReadTEStorages change nothing. Permuting the two storage-entry store groups: the
  failed-read entry stored as storage, totalSize, usedSize, accessType gives 13 (the other 143 orders 15 or worse).
  Retry (unpark-pss-b29, out/wip/unpark-pss-b29/SMS_GcfMsgMgr_Call_GetPropertiesCB.c, 9): sSMS_ReadTEStorages takes
  `(m, int *pUsed, int *pTotal)` (called with `&p->usedSize, &p->totalSize`, like SMS_PhoneSMSReadProperty_Call) and
  tests `GetIDs(...) != 1` first: the scalar stores may alias the address-taken `count`, so it is reloaded for the
  second store as in the original. Left: the read/write loops (the original copies the call result to r2 to index
  `ctx->list` through r0), and the failed-read entry's store order. Both compare orders in both loops, a `s` local,
  `*(list + i)`, `const` on the `list` field and int/unsigned/enum/char/short returns of sSMS_PropertyFromPhone
  stay at 9.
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
  Retry (unpark-pss-b12): the out/wip/unpark-pss-b draft is 159 halfwords now, all a 2-byte shift from that `bra`
  slot. Non-volatile `"+r" (t) : "r" (handler)`, `"+g"`, `"+r"` on both, `"m" (*handler)` inputs and split asms
  around the store are 169-758; `handler` as a BLKmode struct (`struct { PscUrcFn fn; char end[]; }`) changes the
  frame (1005).
  Retry (unpark-pss-b13): `const` parameters on the function and its inline phases change nothing.
  Retry (unpark-pss-b14): the asm before the store fills the slot but loads `psc_urcs` into r1 plus a copy (12
  aligned lines); `"r"`/`"+r"` handler-only, non-volatile, and the asm in the loop condition are 15-84.
  Retry (unpark-pss-b17): `-fno-thread-jumps` adds four `bf.s` slot fills (14 aligned lines); the rest of the sweep
  changes nothing.
  Retry (unpark-pss-b18): `t` or a `handler` copy set twice (so they lose their base value) is 7-9 without the asm
  and 3 with it.
  Retry (unpark-pss-b21): the file-flag sweep (17 flags and `--param max-cse-path-length=1..10`, each with and
  without `-fno-strict-aliasing`, `-fno-delete-null-pointer-checks` among them) changes nothing.
  Retry (unpark-pss-b25): FindUrc's `handler` as `void *` cast at each use (with and without the asm) and
  `Psc_FindUrc(&p, hp = &handler)` are 7 aligned lines without the asm, 3 with it.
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) on top of
  `max-cse-path-length=4` changes nothing.
  Retry (unpark-pss-b18): `max-cse-path-length=4` is still needed (79 aligned lines without it, 57 with).
  Retry (unpark-pss-b19): avrcp_connSendKey takes two parameters in its C unit, but the draft's
  three-argument call stays: the two-argument call is 205 aligned lines against 57.
  Retry (unpark-pss-b26): the Disconnect switch's 48 case orders (with `ev.reason = r` for case 12 or the constant):
  case 1, 14, 12, default is 54 against 57 (out/wip/unpark-pss-b26/avrcpdev_write.c); the original keeps the 12 for
  the `cmp/gt` tree in r9 and stores it for one case, case 12 from r0 and case 14's 7, three tails where ours merges
  two.
- sppch_chEvent (081e8d88, C in out/wip/r6b): about 241
  lines. Cases 7, 45 and 51/52 are close. In case 50, on the `sdpParse == 0` path, cse reuses the result as the
  zero for `evt.f14 = 0` and the f8 value for `type = 1`, which spills it and `st` (frame 8). The original uses
  fresh constants. A switch on the result, narrower return types, and each of `-fno-cse-follow-jumps`,
  `-fno-cse-skip-blocks` and `-fno-rerun-cse-after-loop` tried. The two cse-path flags together, or
  `max-cse-path-length=2`, drop the frame but break other blocks. Case 6's status switch default recomputes the base
  and uses a fresh zero.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) is 86 aligned
  lines at best (`max-cse-path-length=3`, 93 plain).
  Retry (unpark-pss-b23): 85 aligned lines with `-fno-strict-aliasing --param max-cse-path-length=3`; no new
  shapes tried.
  Retry (unpark-pss-b25): rescored at 85 aligned lines; the case 50 frame (8) is still the first difference.
  Retry (unpark-pss-b26): with plain flags the `e->local != 0` arms flipped are 91 against 93
  (out/wip/unpark-pss-b26/sppch_chEvent.c).
  Retry (unpark-pss-b27): asm-use sweep, a use of `e` after line 158 gets 91 to 78 aligned lines.
- StarRec_utf8vsnprintf (080fc834, C in out/wip/pss-r3b, 152 of 588 halfwords with `--param max-cse-path-length=3`):
  the control flow, frame (`fmt` and `size` as address-taken local copies of the parameters at @0/@4, `start` @8
  assigned after the `size == 0` test, `go` @12) and the `c`/`s` helpers match. Left: register allocation of the main
  loop's `left`/`pad` (original r6/r5, ours r5/r8) and of the inlined `%d` helper (original `val` r10, `pad` copy r8,
  width copy r6, 0x66666667 kept in r7 and the digit table in r11 across the digit loop; ours `val` r6 and both
  constants reloaded). Helper parameter orders, declaration and init orders of width/left/pad, `pad` types, a local
  for the `va_arg` value, `n++` placement and `-fno-*` flag sweeps tried.
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b18): without `max-cse-path-length=3` it is 81 aligned lines against 82 but 204 halfwords
  against 152, so the flag stays.
  Retry (unpark-pss-b26): a one-asm-use sweep of `left` and `pad` over every statement is 81 at best.
  Retry (unpark-pss-b27): asm-use sweep, a use of `p` inside the `%d` helper's digit loop (`sPutInt`, after `*p-- =
  ...`) gets 82 to 48 aligned lines; RingBuf_Write, DataBase_AddPhonebookEntries and obex_l2Event got nothing.
  Retry (unpark-pss-b28): the digit store as `*p = d; p--;`, `--p`, `p[0] = d; p -= 1;`, a block-local digit and the
  ternary flipped are 82-205; no natural form gives the `p` use (48).
- DataBase_AddPhonebookEntries (080ac2c0, C in out/wip/pss-r2b, 434 of 464 halfwords): the inserts loop of 7
  GCFStrArray_Get calls per entry and `INSERT INTO` per row. Control flow and the stack layout (address-taken
  `n`, `ncol`, `err`, `table`, `nrow`, then `s0`..`s6` as separate scalars, not an array) match; `ret` is spilled to the
  frame where the original keeps it in r13 and spills `q3` (the Unidb_Quote results `q0`..`q3` are in the frame,
  `q4`..`q6` in r11/r10/r9). `register int ret __asm__("r13")` gets the frame size but loses the original's zero
  stores from r13 and spills `&nrow` instead of `&err`. `n != n / 7 * 7` is the original's `cmp/eq` order. A use asm
  on `ret` in the loop and separate `else if` chains for the entry checks don't change the allocation.
  Retry (unpark-pss-b17): the seven GCFStrArray_Get tests as separate `else if` arms (more `ret = 1` references)
  compile the same; separate entry checks are worse (141); the flag sweep changes nothing. `ret` (22 refs over 624
  insns) still loses to the quote pointers.
  Retry (unpark-pss-b18): the quote/insert/free block as an inline with its own `ret` (`!= 0`, `== 3` and `|=` at
  the call) is 229-264 lines of a full compare against the draft's 141.
  Retry (unpark-pss-b26): a one-asm-use sweep of `ret` over every statement moves nothing (123); the `nrow == 1` arms
  flipped are 122.
  Retry (unpark-pss-b28): DataBase_AddNewPhonebookEntries (matched, call-sequence similarity 0.81) has the same loop;
  its declaration order, separate `else if` Gets and `(ret == 0) & (count <= 9999)` give 122-123.
- bt_onStackEvent (081d7044, C in out/wip/unpark-pss-b23/bt_onStackEvent.c): the stack event dispatcher that fills the step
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) is 90 aligned
  lines at best (`max-cse-path-length=4`, 94 plain).
  Retry (unpark-pss-b23, out/wip/unpark-pss-b23/bt_onStackEvent.c, 59 aligned lines with `-fno-strict-aliasing
  --param max-cse-path-length=4`): `register char *name __asm__("r12")` (67) and case 7's lookup into a block-local
  `register char *nm __asm__("r9")` copied to `name` after the `if` (59) give the original's two names. Left: the
  frame (72 against 76, the slot pointer not spilled) and the malloc address cse'd into r12.
  Retry (unpark-pss-b24): the original keeps the cse'd malloc address in r12, which the `register char *name
  __asm__("r12")` pin takes away (cse1 does share it, reload rematerializes the unallocated pseudo); without the pin
  (60) the slot pointer takes r12 instead of being spilled. `bt_getSlots()` called before `bt_setReq` or passed
  into `bt_addConn` (63-95) and block-local results for bt_findNamed, bt_releaseNamed, bt_notifyHandlers,
  bt_nameRequest and the slot malloc (32 combinations, 59-60) do not spill it.
  Retry (unpark-pss-b25): a malloc function-pointer local in the slot inline (declared before or after the slot
  pointer, with or without the `name` pin) and `s = bt_getSlots()` in the loop header stay at 59-60.
  Retry (unpark-pss-b27): asm-use sweep, a use of `pin` after line 256 gets 59 to 55 aligned lines.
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) is 181 at best
  (`max-cse-path-length=4`), no structural change.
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
  Retry (unpark-pss-b17): the file-flag sweep with `-fno-thread-jumps` (alone and with the cse flags) changes nothing.
  Retry (unpark-pss-b26): a one-asm-use sweep of the create helper's `ret`: a use at the top of the BEGIN-success
  block takes 205 to 180 aligned lines (out/wip/unpark-pss-b26/MtagPlugin_Exec_use.c), so that `ret` is a reference
  short there. `ret == 0 &&` before the InsertPhonebook or the ObjectExists test (205, 269) does not add it; the
  MtagPlugin_Start shape (`began` flag, commit/rollback after an `end:` label) is untried.
  Retry (unpark-pss-b27): `ret = 0;` at the top of the BEGIN-success block is 205, and `ret` left uninitialised with
  that assignment 218.
