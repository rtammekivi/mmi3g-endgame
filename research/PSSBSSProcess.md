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
- `tools/fnrefs.py` lists the functions not yet converted.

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

Entries marked `**Hard-parked.**` were tried in 3 or more rounds without a match; regular rounds skip them, and
they wait for a separate agent with a fresh approach.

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
The drafts that need their own header diffs (GRemoteCtrl_Process, bt_hciEventIn) did not compile
standalone and were not swept. Round a18 gave GRemoteCtrl_Process (grc4.c, grc2.best.c) and bt_hciEventIn
copies of their headers with the diffs applied (out/wip/unpark-pss-a18/ft3, `ft.py ft3`): no aligned gain
(bt_hciEventIn raw 369 to 359 with `len` an enum, aligned 86 to 91).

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
callbacks change nothing for smltObex_Event, Psc_Process, avrcpdev_write and bt_onStackEvent.
Round b30 (scripts and drafts in out/wip/unpark-pss-b30: `asmpos.py` puts an asm use before every statement,
`minperm.py` permutes case bodies, `ops.py` aligns opcodes only) matched SMS_GcfMsgMgr_Call_DownloadCB and
SMS_GcfMsgMgr_Call_GetPropertiesCB (a `long *` storage list in both) and wrote the first
sVCardDyn_PDIParser_PropertyCallback draft. `longsw.py` (each `int`/`unsigned` declaration of a draft as `long`, one
at a time, over the drafts in `lslist.txt`) moved none of Psc_UrcPpbl, Psc_FrameReadAck, sSMS_CreateDevice,
DataAccess_GetPhonebookInfo, smltObex_Event, SermuxLink_RecvCtrl, obex_srvAddHeader, SMS_GcfMsgMgr_Call_DeleteEntryCB,
RingBuf_Write, sppcrd_write, DA_vcExport_Encode_strcat, sDA_BssOppWrite_callDataComposeFunc, SieHfp_UrcCpin and
Mds_PbDecodeUcs2 (fields in shared headers were not swept). No other entry was retried.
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
Round b31 (scripts in out/wip/unpark-pss-b31: `ins.py` inserts a line before every statement, `jtcmp.py` compares
the case-to-body order of each jump table, `jt.py` lists a firmware table's bodies with their string literals)
matched DA_vcExport_Encode_strcat, sVCardDyn_PDIParser_PropertyCallback and sSMS_CreateDevice (C-BYTE-MATCH.md).
`jtlist.sh` over the drafts from sChat_Run on finds one other table that differs: obsrv_event's cases 4 and 5 (fixed, no gain).
Round b32 (scripts in out/wip/unpark-pss-b32: `greedy.sh` runs ins.py insertion rounds on devbox, `scan.sh` lists
each draft's `jsr`/`jmp` registers against the original's with `jsrreg.py`, `rtsw.py` swaps each callee's return
type) matched sppcrd_write (C-BYTE-MATCH.md: one `ret = -1` for two tests, `case 6: default:`). The `jsr` scan
over the drafts from sChat_Run on shows `r0`/`r1` call-address swaps in obex_l2Event, sppch_chEvent,
SMS_GcfMsgMgr_Call_DeleteEntryCB, DataBase_AddPhonebookEntries and sChat_Run; `rtsw.py` on each finds no return type
that moves them (sChat_Run 222 to 221 aligned lines with a `void` StarRec_PAL_Sleep).
Round b33 (scripts in out/wip/unpark-pss-b33: `nt2.py`/`nt3.py` put `__attribute__((nothrow))` on every subset,
or every single and pair, of a draft's callee prototypes, `nt3.py` including the project headers it uses)
matched smltObex_Event, SermuxLink_RecvCtrl and obex_l2Event with `nothrow` on same-file callees (the
crossjumped sibcall tails, C-BYTE-MATCH.md; obex_l2Event then went from 25 to 0 with a greedy asm-use search,
case 7's container pointer set before its test and case 24's use moved past the first call) and
sDA_BssOppWrite_callDataComposeFunc with a hard-register base. `struct obex_link` can't grow by obex_l2Event's
`f84` (other structs embed it), so the C writes it through a local `struct obex_link_ext`.
The sweep over the other drafts from sChat_Run on (all but the io-char ones, which 2.95 builds without the
attribute) moved none of them.
Round b34 (scripts and drafts in out/wip/unpark-pss-b34) matched RingBuf_Write (`r->count += n` in both memcpy
arms) and Psc_Process (`&handler` straight into r10, C-BYTE-MATCH.md). `relchk.py` compares each draft's pool words
with the firmware's by relocation target: no draft from sChat_Run on calls a wrong same-signature callee.
Round b35 (scripts and drafts in out/wip/unpark-pss-b35) matched Psc_FrameReadAck and Psc_UrcPpbl by working out
from `-fsched-verbose=6` which memory dependences the original's schedule lacks (C-BYTE-MATCH.md: packed-enum and
`_Bool` byte stores, a decl store next to a spill). relchk.py rerun over the rest of the list: io_write's and
tti_edit's firmware pools hold more call-address words than ours (tti_edit four more of kick at 08232780 and one or
more of 0823a040/0c0/160/1c0), so the original reloads a callee's address per call in the tails that ours merges.
Round b36 (scripts and drafts in out/wip/unpark-pss-b36) matched tti_canon and tti_edit (C-BYTE-MATCH.md: forced
label, call tails kept apart). tti_edit's extra pool words were its own unmerged tails; io_write's firmware call
sites are the same as ours (two kick, four wait_add), its relchk count was a naming artifact. A pass dropping each
workaround (asm statement, register pin, volatile cast, flag) from 16 drafts (`drop/`, scores in `drop/scores.txt`)
gains only g_gpi (below) and StarRec_utf8vsnprintf 82 to 81 by dropping a flag its notes need.
Round b37 (scripts and drafts in out/wip/unpark-pss-b37) matched obsrv_event (C-BYTE-MATCH.md: compared value in a
scratch register, view pointer re-store). Its `greedy.py` (aligned score with `ADDR`, segment score for sChat_Run)
combines asm-use insertion, adjacent non-call swaps, asm-use drops and label-after-return moves; it took
StarRec_utf8vsnprintf to 19 and sppch_chEvent to 55 (entries below).

Round hp16 (out/wip/unpark-hp16: `twins.py` compares opcode sequences, literals masked, with `MASKREG=1` registers
and immediates too) ran every hard-parked entry against every function in the binary. MD5Transform was sml_auth.c's
matched copy (now in C); the other hits are known siblings (GsmSia_InitSeqDone for Hfp15_InitSeqDone at 0.62, no
push-then-`bra` stub in it; DataBase_AddNewPhonebookEntries at 0.62) or below 0.55.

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

Round a35 (out/wip/unpark-pss-a35: map.txt names the draft scored per entry, scripts beside it) matched
bt_hciReqFind and ran three sweeps over the 33 compiling drafts from the start of this list to bt_scoConnRequest:
a hard-register local for each byte/short load (`hrsw.py`, r0-r7), each early `return K;` as a `goto` to a shared
`return K;` at the function end, singly and per constant (`gosw.py`), and each assignment to a local as a volatile
store through a cast (`volsw.py`). Aligned gains, no match: bt_scoConnRequest 50 to 34 and sdp_reqValid 51 to 27
with every `return 0` as one `goto` (raw 188 and 171, `-goto.c` drafts); the volatile stores only trade aligned
lines for raw ones, and the byte loads find nothing outside bt_hciReqFind.

Round a36 (out/wip/unpark-pss-a36: `insw.py` inserts one line before every statement and scores each variant,
`greedy.sh` repeats it on the best, `batch.sh` runs it over list.txt) matched PB_GcfMsgMgr_Call_GetStorageTypesCB and
swept three dummies (the `"=z"` r0 output, an empty volatile asm, a dead `"=r"` output) over 29 drafts of this list,
greedy up to four rounds on the closest twelve. Aligned gains, no match (`-greedy.c` drafts): bt_scoConnRequest 34 to
26, sPhone_ReadPhonebookEntryCallback 15 to 7, PB_GcfMsgMgr_Call_GetPhonebookCB 38 to 21, bt_hciInitSeq 20 to 12,
PB_GcfMsgMgr_Call_DownloadCB 71 to 61, GPhoneLoader_Poll 117 to 107; AT_strtoul raw 153 to 72 (aligned 38 to 36). No
change for sdp_deCheck, bt_chCreditSend, sml_b64Encode, DmlMgr_..._SysCallRegisterDmlServiceCB, sNetAccess_RecvSermuxPorts
and sdp_reqValid; the long drafts (DataAccess_Init, sPhonebook_BckGrndDwnldStorage, VCard_ProcessThread,
RcCtrl_..._ServiceConnectCB, sNetAccess_UpdateThread and the sPhone/NetAccess/SimService drafts) only trade raw
for aligned lines.

Round a37 (out/wip/unpark-pss-a37: `blkgreedy.py` moves lines inside a block greedily, `insf.py` is insw.py with
the inserted lines read from a file, `fl.py` a one-flag sweep, `hperm*.py`/`rpo*.py` statement permutations)
matched btlink_devctl and bt_scoConnRequest with hard-register locals (C-BYTE-MATCH.md) and took
sPhone_ReadPhonebookEntryCallback to 2 and bt_hciInitSeq to 4 raw halfwords (their entries). Hard-register locals
for `sortId`'s pointer (PB_GcfMsgMgr_Call_GetPhonebookCB), `freeSvc` (DmlMgr_..._SysCallRegisterDmlServiceCB) and
case 8's `g` (bt_hciInitSeq) are all worse.

Round a38 (out/wip/unpark-pss-a38: `nt.py` puts `nothrow` on every subset of up to 9 callee prototypes, otherwise
singles, pairs and a greedy run, project headers included; `ptsw.py` changes each pointer declaration's pointee,
`void` to a fresh struct, `char` to `unsigned`/`signed char`, `int` to `long`; `hr.py` sweeps hard-register locals)
matched sPhone_ReadPhonebookEntryCallback (a separate pointer type for `resp`) and sdp_reqValid (hard-register `r5`
arguments and `r4` bases, `__builtin_expect` on three tests; C-BYTE-MATCH.md). The `nothrow` sweep over the 31
3.4 drafts of this list changes no draft's code: none has the sibcall tails it acts on. Hard-register locals in
place of the remaining asm uses (`pm`, `pj` and `ret` in bt_chCreditSend, `in` in sml_b64Encode) are 47-160
aligned lines worse in every register: those values live across calls. ptsw gains, none close: bt_hciEventIn raw
369 to 282 (`unsigned char *d` as `char *`, aligned 86 to 89), sppch_sdpParse 405/110 to 384/109 (`data` as
`char *`), sPhone_GcfMsgMgr_Call_DiagExecuteCB 276/173 to 274/171 (`names`/`values` as struct pointers).

Round a39 (out/wip/unpark-pss-a39: `bothsw.py` writes the statement after each `if` join at the end of both arms,
plain statements and whole `if` statements; `asmdrop.py` drops each asm statement of a draft, a tied launder
becoming a plain assignment; `greedy.py` combines both for up to four rounds; `relchk.py` from b34) matched
bt_hciInitSeq (h6.c without its laundering asm) and bt_chCreditSend (`flags |= 0x40` in both arms, its `pm` asm use
dropped). relchk over every draft of this list finds no wrong same-signature callee: the differing words are
pool shifts, the known `__udivsi3_i4` import, bt_hciEventIn's second le16_get load and bodies ranges that end
before a function's last pool word. Greedy gains (aligned lines, drafts in greedy/ and g1/):
PB_GcfMsgMgr_Call_GetPhonebookCB 21 to 14, DmlMgr_..._SysCallRegisterDmlServiceCB 45 to 41, VCard_ProcessThread 97
to 77 (its asm uses dropped), sPCtrl_GetInstanceNames 157 to 126, RcCtrl_..._ServiceConnectCB 182 to 110,
sNetAccess_ProcessThread 172 to 101, sDataAccess_Common_RespCB 759 to 421; none for sNetAccess_UpdateThread (the
7-halfword r4b draft), AT_Process, sdp_deCheck, sml_b64Encode, AT_strtoul, sNetAccess_RecvSermuxPorts,
bt_lnkReqDrop, bt_hciEventIn, PB_GcfMsgMgr_Call_DownloadCB, SimService_Init, GPhoneLoader_Poll and DataAccess_Init.

Round a40 (out/wip/unpark-pss-a40: `wdrop.py` drops each workaround of a draft, singly and in pairs: asm
statements, an asm's `volatile`, hard-register pins, volatile casts and qualifiers, `__builtin_expect`, `*&`,
`nothrow`, `*const` with `CONST=1`, and each file flag beyond `-Os -fno-gcse`; `g2.py` is a39's greedy with these
drops, `RAW=1` ranking by raw halfwords; `border.py` lists the order of pool-loaded string and callback addresses
in the firmware against ours with the size drift; `secdiff.py` diffs one address range) ran the drops over the a39
greedy drafts and the drafts before them (map.txt), 30 functions of this list. No match and no real gain: AT_Process
and GPhoneLoader_Poll only trade aligned for raw lines, AT_strtoul's `*&` drop is 36 to 34 aligned at 132 raw, and
sPhonebook_BckGrndDwnldStorage's two `*const` drops cut raw lines (1761 to 615) at far more aligned ones (1707).
sDataAccess_Common_RespCB went from 1548 to 1022 raw halfwords (its entry).

Round a41 (out/wip/unpark-pss-a41: `perm.py` permutes given lines, `flagv.py` writes one copy per flag set,
`repfn.py` swaps one function's definition, `ss.sh` scores a directory on devbox through `dv.sh`) read the `-da`
dumps of the close drafts to find the pass that makes each wrong choice. No match; the findings are in the entries
of sNetAccess_UpdateThread (a sched2 luid tie), PB_GcfMsgMgr_Call_GetPhonebookCB (cse's path decides which
`*sortId` stores keep the pointer register; 247 to 195 raw, 14 to 10 aligned), sDataAccess_Common_RespCB (cse2
swaps the IrMC abort's zero), AT_Process and sdp_deCheck (dbr). DmlMgr_..._SysCallRegisterDmlServiceCB's a39 draft
differs from its first loop on: the original keeps `freeSvc` (8) in r12 and spills `k`, ours the reverse.

Round a42 (out/wip/unpark-pss-a42) followed a41's leads: sNetAccess_UpdateThread matched (zero inits as statements
and a dead cycle that makes the spilled `count` cse's class head for 0) and AT_Process matched (`ret = 0` before the
short path's test, `out:` between the ok block's `ret = 0` and the return, AT_Ok entering at `ok:`); both in
C-BYTE-MATCH.md. sdp_deCheck, PB_GcfMsgMgr_Call_GetPhonebookCB and sDataAccess_Common_RespCB were retried (their
entries); the other entries of this slice were not retried.

Round a43 (out/wip/unpark-pss-a43) matched sDmlMgr_IdentifyDevice (the returned `ret` laundered through a tied asm
with a dead cycle on `i` after it; C-BYTE-MATCH.md) and swept that dead cycle (`ds.py`: one variable of any
function in the file per variant, before the last `return`, plain and behind the laundered return) over 24 drafts
of this slice (`list.txt`, `dsout/res.txt`). No match; raw gains at worse aligned scores only: DataAccess_Init 603
to 390 (cycle on CheckDefValues' `r`, aligned 105 to 103), PhoneCtrl_Init 1216 to 967 (`cfg`),
sPhonebook_BckGrndDwnldStorage 1761 to 1552 (ProcessDownload's `timeout`), SimService_Init 428 to 362.
PB_GcfMsgMgr_Call_DownloadCB and DmlMgr_..._SysCallRegisterDmlServiceCB were retried (their entries).

Round a44 (out/wip/unpark-pss-a44) matched PB_GcfMsgMgr_Call_DownloadCB (C-BYTE-MATCH.md: a one-block temporary
in a callee-saved register) and tagged every entry of the DataAccess_Init..bt_lnkReqDrop slice hard-parked whose
rounds, counted from the entries and from the job lists, score files and drafts in out/wip/unpark-pss-a*/
(`rcount.py`, `tag.py`), reach 3. DeviceData_Init stays untagged: its draft never compiled, so the sweeps that list
it scored nothing; it was not started this round.

- **Hard-parked.** Rounds b20, b23, b24, hp4. SieHfp_UrcCpin (08189f54, C in out/wip/unpark-pss-b20/SieHfp_UrcCpin.c): the `add #-8,r15` of the SMS-type-1 call sits at the branch site in the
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
  Round hp4: before dbr the stub is `add #-8,r15; bra X` with X starting at `mov r9,r4` (dbr filled the `bra` from
  its target), so the kept copy of the sms1 call is the one at X and the branch site lost everything after its
  push. flow2 crossjumps, then combine_stack_adjustments, then ce3 crossjumps again (toplev.c), so a partner whose
  push was cancelled against a preceding pop between the two would be merged in ce3 with the push left at the
  branch site; the partner's own entry must then disappear, and no source shape found does that.
  Ruled out since (all three): the push as `register ... __asm__ ("r15")` with `goto` or `&&label` forms folds back into one block (19 to 29 lines).
- **Hard-parked.** Rounds b3, b4, b5, b7, b17, b19, b21, b23, b24, hp4. SieHfp_InitSeqDone (081883c8, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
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
  Round hp4: see SieHfp_UrcCpin's.
- **Hard-parked.** Rounds b8, b20, b23, b24, hp4. Hfp15_InitSeqDone (0818b5c4, C in out/wip/unpark-pss-b20/Hfp15_InitSeqDone.c): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_InitSeqDone and SieHfp_UrcCpin.
  Retry (unpark-pss-b8): the matched SieHfp_/Hfp15_ neighbours all build with plain `-Os -fno-gcse`, and ours
  never splits the sms1 block, so there is no `bra` target for an empty asm to act on.
  Rebuilt (unpark-pss-b20): the SieHfp_InitSeqDone draft with Hfp15 offsets is 3 aligned lines (the sms1 stub
  only); the `sms == 1` call first is 15.
  Retry (unpark-pss-b23, b24): see SieHfp_UrcCpin's notes (a crossjump stub like BssGap_CallServiceListGetCB's).
  Round hp4: see SieHfp_UrcCpin's.

- 08048b0c is a PLT-style jump stub, not C.
