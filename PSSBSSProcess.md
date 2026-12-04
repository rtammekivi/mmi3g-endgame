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

## Media service calls for iofs-mediabt

The 3G+ media filesystem module `iofs-mediabt.so` (`iofs-mediabt.md`) talks to the stack's media service. On 3G+
that is `libmediaservice.so`; here it is the older service inside this binary (`MediaCtrl_*`, `MCtrl_*`,
`MediaPlayer_*`, `sMediaPlayer_*`). The instance the module uses is the first `media_name`, here `MediaPlayer`
(`Media1.Name` in `pss.cfg`). "3G+" below is the registration signature string of the call in the 3G+ library
(its read-only data, the same table layout as ours) and the module's `str2*` tables; "ours" is the C in
`src/PSSBSSProcess/`. Built with the pinned layout, not run.

How a call is registered: each component has a table of `{suffix, parameter signature, result signature, call
callback, abort callback}` rows that its `RegisterCallbacks` walks with `CDispatcher_AddCallMsgListener` and
`CDispatcher_AddAbrtMsgListener` (libscp_core; their only error messages are for malloc and for the send to the
router). The stock tables are read-only data at `0x0838dd88` (players, the call name is `<Name>` + suffix) and
`0x0838a9b8` (MediaCtrl). `MediaPlayer_QueryCalls.c` holds longer copies (`MediaPlayer_callbacksExt`,
`MCtrl_callbacksExt`: the stock rows first, unchanged), and `layout/PSSBSSProcess.pinned` points the two literals
that hold the table addresses (`0x081fd4f8` in `MediaPlayer_RegisterCallbacks`, `0x081fbba4` in the MediaCtrl one)
at them with `#: word`. Both player instances (`MediaPlayer`, `MediaHeadphone`) get the new calls.

| Call | Before | Now | Reply (ours) | 3G+ signature |
| --- | --- | --- | --- | --- |
| `MediaCtrl_GetMediaInstances` | `MediaCtrl_GetMediaPlayers` (`MCtrl_GcfMsgMgr_Call_GetMediaPlayersCB.c`) | alias row, same callbacks | `media_name` string list, `media_type` identifier list (`MEDIA_TYPE_BT_PLAYER`, `MEDIA_TYPE_BT_HEADPHONE`), `result` `MEDIA_CTRL_OK` or `MEDIA_CTRL_ERROR` | `result:[MEDIA_CTRL_TIMEOUT,MEDIA_CTRL_OK,MEDIA_CTRL_ERROR,MEDIA_CTRL_PARAMETER_ERROR,MEDIA_CTRL_ABORTED], media_name:LIST(1) OF STRING, media_type:LIST(1) OF [MEDIA_TYPE_BT_PLAYER]` |
| `<inst>_SetEventDestination destination='..'` | same name (`sMediaPlayer_SetEventDest_SysCallCB.c`) | changed, see events | `result` | `destination : STRING`; `result` |
| `<inst>_SendCommand media_command=..` | same name (`sMediaPlayer_SendCommand_SysCallCB.c`, `sMediaPlayer_SendCommand.c`) | unchanged | `result` | the same twelve `MEDIA_COMMAND_*` names as ours |
| `<inst>_GetConnectionState` | none | new | `connection_state`: `CONNECTION_STATE_DISCONNECTED`, or with an open player `CONNECTION_STATE_CONNECTED_STREAM_CTRL`, `CONNECTION_STATE_CONNECTED_STREAM` (no AVRCP handle), `CONNECTION_STATE_CONNECTED_CTRL` (no stream handle); `result` `MEDIA_RESULT_OK` | `connection_state:[CONNECTION_STATE_DISCONNECTED,CONNECTION_STATE_CONNECTED_STREAM_CTRL,CONNECTION_STATE_CONNECTED_STREAM,CONNECTION_STATE_CONNECTED_CTRL]` |
| `<inst>_GetMediaState` | none | new | `media_state` from the stock table: `MEDIA_STATE_UNKNOWN`, `PLAYING`, `PAUSED`, `STOPPED`, `SEEKING`; `result` | `media_state:[MEDIA_STATE_UNKNOWN,MEDIA_STATE_PLAYING,MEDIA_STATE_PAUSED,MEDIA_STATE_STOPPED,MEDIA_STATE_SEEKING_FORWARD]` (the library also has `MEDIA_STATE_SEEKING_BACKWARD`) |
| `<inst>_GetRole` | none | new | `role`: `MEDIA_ROLE_PLAYER` while open, else `MEDIA_ROLE_UNKNOWN`; `result` | `role:[MEDIA_ROLE_UNKNOWN,MEDIA_ROLE_PLAYER,MEDIA_ROLE_HEADPHONE]` |
| `<inst>_GetDeviceInfo` | none | new | `address` (empty string), `name` (the `device` of `_Open`, what the connection event sends as `device_name`), `version` 0x103; `result` `MEDIA_RESULT_OK`, or `MEDIA_RESULT_NOT_OPEN` when not open | `address:STRING, name:STRING, version:INT` |
| `<inst>_GetItemAttributes scope=.. uid='..' uid_counter=..` | none; MediaRm fetched `BSS_AVRCP_GetMediaInfo` for itself | new | strings `title`, `artist`, `album`, `track_number`, `total_number`, `duration` (decimal, as `BSS_AVRCP_GetMediaInfo` gives it), `genre`: always all seven, empty when the call did not succeed; `result`. The parameters are ignored: the answer is the current track | `uid:STRING,uid_counter:INT,scope:[MEDIA_SCOPE_FILESYSTEM,MEDIA_SCOPE_NOWPLAYING,MEDIA_SCOPE_PLAYERLIST,MEDIA_SCOPE_SEARCH]`; `media_name:STRING, title:STRING, artist:STRING, album:STRING, total_number:STRING, track_number:STRING, duration:STRING, genre:STRING` |
| `<inst>_GetMediaPlayerSettings attrib=<int>` | none; MediaRm used `BSS_AVRCP_GetPlayerSettingValues` | new | `value` (integer, 0 unless `MEDIA_RESULT_OK`), `result` | `attrib:INT`; `value:INT` |
| `<inst>_SetMediaPlayerSettings attrib=<int> value=<int>` | none; MediaRm used `BSS_AVRCP_SetPlayerSettingValues` | new | `result` | `attrib:INT`, `value:INT` |
| `<inst>_GetStreamInfo` | none | answers `result=MEDIA_RESULT_NOT_SUPPORTED` only | | `audio_interface:[STREAM,DIRECT], audio_codec:[MEDIA_AUDIO_CODEC_MPEG,MEDIA_AUDIO_CODEC_PCM,MEDIA_AUDIO_CODEC_SBC], sample_rate:[441,480,UNKNNOWN], num_channels:INT` |
| `<inst>_GetStreamChannelInfo` | none | answers `result=MEDIA_RESULT_NOT_SUPPORTED` only | | `uri:STRING, oflag:INT` |

- `result` of the player calls: `MEDIA_RESULT_OK`, `NOT_SUPPORTED`, `NOT_OPEN`, `PARAMETER_ERROR`, `SYSTEM_ERROR`,
  `TIMEOUT`, all in the module's table, and `MEDIA_RESULT_ABORTED` (stock, when the stack aborts a queued call),
  which the module does not know. The three AVRCP calls answer `NOT_OPEN` without an open player or AVRCP handle,
  `TIMEOUT` when the BSS call timed out, `NOT_SUPPORTED` when BSS answered with an error (a phone without AVRCP
  metadata or player settings), `SYSTEM_ERROR` when the call could not be sent or decoded, `PARAMETER_ERROR`
  for a missing `attrib` or `value`.
- The getters answer in the dispatcher callback from the player object (`connected` 0xf8, `playStatus` 0xf0,
  stream handle 0x104, AVRCP handle 0x108, device 0x10c). The AVRCP calls are queued with
  `GCFMsgMgr_InsertSysCall` and run in the service's message thread like `_SendCommand`, waiting there on
  `SysCallMgr_Send` with the stock timeout value 60; they reuse MediaRm's compose and decompose functions for the
  BSS calls (the get-setting one has its own decompose, which does not follow an empty value list).
- `attrib` and `value` go to BSS unchanged, so they are the AVRCP numbers the module uses (2 repeat, 3 shuffle).
- `MediaCtrl_GetMediaPlayers` lists the instances whose first field is 0 (written outside the C read so far); the
  alias inherits that.
- Not there: `_GetItemList`, `_GetListPlayerSettingAttributes`, `_GetListPlayerSettingValues`, `_PlayItem` and the
  other browsing calls. Nothing answers them, so the module would wait its 30 s; with `version` 0x103 it does not
  send the browsing ones.

Events. `MEDIAPLAYER_EV_CONNECTIONSTATE`, `MEDIAPLAYER_EV_MEDIASTATE` and `MEDIA_EV_COMMAND` go through
`EventMgr_Send`, which sends one event per destination registered with `EventMgr_RegisterEvent`; every
`_SetEventDestination` caller is added to that list. Stock sent `MEDIA_EV_TRACK_CHANGED`,
`MEDIA_EV_POSITION_CHANGED`, `BSS_AVRCP_BATT_STATUS_CHANGED`, `BSS_AVRCP_SYSTEM_STATUS_CHANGED` and whatever
the player-setting handler (`0x081fe6b4`, asm) sends to the one name kept in the player object (0x18c), which
each `_SetEventDestination` overwrote: a second caller took them away from the first. The only caller in the
firmware is MediaRm (`MediaRmPlayer1`, at its `STARTUP`); no HMI file holds these event names. Now:

- `_SetEventDestination` also registers the caller for `MEDIA_EV_TRACK_CHANGED`, `MEDIA_EV_POSITION_CHANGED` and
  `BSS_AVRCP_BATT_STATUS_CHANGED`, and those three are sent with `EventMgr_Send` to every caller. A caller named
  `IOFSMediaBT` never writes the name at 0x18c; every other caller overwrites it as on stock. So the system-status
  and player-setting events stay with MediaRm whichever of the two calls first. The module parses neither: it
  knows the system status as `MEDIA_EV_CHANGED_SYSTEM` (fields unused) and settings as
  `MEDIA_EV_PLAYER_SETTINGS_CHANGED`, which this stack does not send. With MediaRm as the only caller nothing
  differs from stock.
- `MEDIA_EV_POSITION_CHANGED` carries `position` (stock), `track_position` (the same value) and `track_length`
  (always 0: the player object has no duration; the module gets it from `_GetItemAttributes`).
- `MEDIAPLAYER_EV_CONNECTIONSTATE`: `connection_state`, `device_name`, `codecType`, `output`, `rc_handle`, all the
  module reads. The identifier is `CONNECTION_STATE_DISCONNECTED` or `CONNECTION_STATE_CONNECTED`; MediaRm parses
  those two, so they stay. The module's `str2ConnState` returns 0 (disconnected) for any name but the three
  3G+ `CONNECTED_*` ones, so the module has to take `CONNECTION_STATE_CONNECTED` as connected.
- `MEDIAPLAYER_EV_MEDIASTATE`: `media_state` with the names above. `MEDIA_EV_TRACK_CHANGED` has no `uid`.
  `BSS_AVRCP_BATT_STATUS_CHANGED`: `handle`, `batteryStatus` as BSS sent them.
- Never sent here: `MEDIA_EV_PLAYER_SETTINGS_CHANGED`, `MEDIA_EV_STREAMING_STATE_CHANGED`, `MEDIA_EV_TRACK_START`,
  `MEDIA_EV_TRACK_END`, `MEDIA_EV_UIDCOUNTER_CHANGED`, `MEDIA_EV_NOW_PLAYING_CHANGED`,
  `MEDIA_EV_ADDR_PLAYER_CHANGED`.

Registering `IOFSMediaBT`. `/dev/scp_pss` is the stack's own resource manager (`RmssService.DeviceName`,
libscp_core `sRmss_*`): every open gets a sub-channel that is added to the GCF router, and the text written to it
is routed like any service's messages, `CTRL REGS`/`REGA`/`REGF` included (`REGS` has to come first, which is the
module's order). MMI3GApplication opens the same device for its Bluetooth client, and the names registered that
way (`Bluetooth`, ...) are in `pss.cfg` only as `HostAgent.RegfSvcList_<n>` triggers: such a list makes the host
agent send its `RegfCall_<n>_*` messages once all listed services have sent `REGF`. Neither `pss.cfg` (ours or
3G+) names `IOFSMediaBT`, and the module needs no trigger, so `src/config/pss.cfg` is unchanged. This is read from
the strings and the two configs; the router code in libscp_core was not read. The module opens `dev/scp_pss`
without the leading slash, which only works with `/` as the working directory of `io-fs-media`.

## Parked functions

Functions tried and left in asm, with what differs and what was ruled out. Their near-miss C is in `out/wip/` unless
noted. Halfword and line counts are the size of the difference.

- DataAccess_Init (08061e24, C in out/wip/pss-low11, sDataAccess_CheckDefValues inlined): the field stores, the
  `cfg == 0` flag spill and the config reads match; the PropertyFilter part is a `switch (r)` with `case 9` first and
  a `filter = m->filter` pointer local (r8 with `add #1`/`add #37` stores). The loop is left: the original keeps `i`
  in r12 and reloads `str` as `@(r0,r14)`, ours cse's `&str` and `&slen` into callee-saved registers and spills `i`
  (frame 120, not 116). The bottom test `(ret ^ 1) & (count > i)` is computed bitwise in the original; ours splits
  it with `cmp/pl`, and `_Bool ret` with `!ret & ...` stops the rotation. `do`/`while`, `&&`, declaration orders and a
  cast `&str` tried. Untried: `(ret != 1) & (count > i)` with an `int ret`, which kept VCardDyn_Init's identical loop
  test bitwise.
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
- sVCard_OppObject_ClearAll (0804d084, C in out/wip/pss-low7, an older 38-halfword draft in out/wip/pss2;
  StarRec_LL_getLast/removeLast are the 080488dc/08047d98 PLT stubs): all but the loop's null test match; the
  original loads `obj` twice (`mov.l @r14,r1; tst r1,r1; bt.s` with `mov.l @r14,r4` in the slot), ours once. It
  keeps the MutexWait result (0) in r9 across the loop, stores it as the `obj = 0` of a failed getLast and reloads
  r9 with 0 at the loop end; that zero only comes from reusing the MutexWait result (`obj = (void *)r`, `r = 0` in
  the body). A volatile or `void *` obj, int-typed tests, a temp, do/while forms and a list/mutex sub-struct tried; a
  memory clobber gives the reload but moves the store. Testing `obj` through another type (`*(int *)&obj`,
  `*(char **)&obj`), the getLast call in a `while` condition (rotated, still one load) and a label before the body
  don't give the second load either. Repeated rounds of the scripted occupy/asm-use/constant-use search get 31
  halfwords (out/wip/pss-low-c).
- VCard_ProcessThread (0804d7cc, C in out/wip/pss-low9, sVCard_OppObject_ReadData and _DeleteLast inlined with
  `const` parameters): about 120 of 483 lines, all register allocation. The original holds the `0xfc` of `vc + 0xfc`
  in r11 from the loop top to ReadData's MutexWait (`add r9,r11`) and spills `del` to the frame (44 bytes, ours
  40). `msg->cmd` must live in a callee-saved register that cse substitutes for the constant 1 of
  `disconnected = 1` and `empty = 1`; only a later use of `cmd` gets that (`disconnected = cmd` in the draft;
  cse makes a register canonical for a constant when its last use lies beyond the path). Switch, `cmd` variable
  forms and `max-cse-path-length` tried.
- PB_PhoneRegisterEvents_Call (0805c124, C in out/wip/pss-low7, an older 113-halfword draft in out/wip/pss2): the
  DD_PhoneRegisterEvents_Call shape. The original gives `ret` r8, shared with the memset address of the prologue,
  so `ret` is born after the memsets and `m` lands in r9. With `ret = 2` in the `m == 0` arm if-conversion hoists it
  to the top and spills `device`; `return 2` avoids that but `ret` still loses r8 (61 of 142 halfwords). `ret`
  initialised, uninitialised or declared first, merged, split and `||` parameter tests, `if (m == 0) ret = 2; else
  if` chains, all local orders and `= {0}` tried. Repeated rounds of the scripted draft with every cse/ifcvt/crossjump
  flag and path lengths 1-11 gives 106 at best (`-fno-cse-follow-jumps`), and a greedy asm-block search on
  `o`/`kind` (two rounds) 76: the shape is still wrong, not the allocation.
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
- RcssMsgReceive_PowerState (08108710, 2 halfwords, C in out/wip/pss-rcss): the original stores `old310` (frame @12)
  and then the `old308` spill (@24) before loading the first RcssEnum_ToValue table address into r4; ours loads the
  table first and stores @24 before @12. The C reads `old308` before `old310` (the other order rotates
  r8/r9/r10 for 20 diffs), declares `ok` first (frame @16), `flag` (@20) after the pointers, and needs `goto out` for the
  early `ok == 0` exit. Permutations of the five read/assign statements, declaration orders, a memory-clobber asm
  and the diagnostic reference asm (s, msg, ok, flag, old, power, `&s->grc->data` and its fields) at every statement,
  singly and in pairs, don't change it.
- RcssMsgReceive_CallList (08108b54, 4 halfwords, C in out/wip/pss-r3c with its gremotectrl.h diff, needs
  `-fno-cse-follow-jumps` and an r2-pinned zero for `fd40 = 0`): the numberL error block. The original leaves both
  the `bt` past it and its `bra` to the shared SendError tail unfilled (`bt; mov.l @r10,r4; mov.l msg,r5; bra; nop`).
  A plain C gets `bt.s` with the target's `mov r14,r6` and `mov.l @r10,r4` in the `bra` slot (5 diffs). An
  `__asm__ volatile ("")` at the head of the numberType block fixes both slots but makes sched2 issue that block's
  r5/r6 loads before `mov.l @(24,r9),r4`. Ruled out: `goto end`, `ok = 0` first, an `s != 0` guard, an inverted test,
  `s != 0` on the type and numType Info calls, asm with inputs or a memory clobber there, and asm in the error block.
  2 halfwords (out/wip/pss-r3d): `{ struct RcssNode *root = msg->root; __asm__ volatile (""); if (GetNextFV4Name(root,
  ...) }` keeps the `@(24,r9),r4` load first; left is `add #16`'s `mov r14,r6` issued after the `r5` literal load
  instead of before. `"r"(root)`/`"+r"` inputs, a memory clobber, asm before the load and `&& s != 0` on the call
  (660 off) and the crossjump/ifcvt/thread/reorder/aliasing/sched2 flags don't fix it.
- WBXML decoder (080da84c, the input feed after wbxml_InExt in wbxml_out.c's object, no gap: append it there; draft
  out/wip/pss-r3d/wbxml_InFeed.c, 673 of 776 halfwords, control flow first pass only): the loop over
  `wbxml_g.sub->type` (7, 8, 9 tested first, then a 1..6 `braf` table). The original's loop base is `0x83d4550 + 0x87c`
  built in registers, which `wbxml_g` declared as a member at 0x87c of an object at `d_083d4550` (smlc) reproduces;
  other paths load the 0x83d4dcc literal. The frame pointer (`mov r15,r14`) comes out of GCC unasked. Tags table rows
  are `{page, tag, pad[2], const char *name}`.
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
- RcssAddrBookSend_Details (08118194, C in out/wip): the inner flag loop; the original keeps an unfolded top test
  `k >= 13` as `cmp/ge` against a register holding 13, ours folds it or uses `cmp/gt` against 12. `len` is unsigned,
  the table `d_083a0907+0xff69`. while/for/goto, const bound, inline helper, flag after the loop don't change it.
- RcCtrl_GcfMsgMgr_Ctrl_ResetCB (0811c670, C in out/wip; sRcCtrl_CtrlResetCallback.c calls it sRcCtrl_ResetEvent):
  the original copies the parameter to r2 in the prologue for the first `rc->nRcData` test in the closing==1 loop.
- RcCtrl_GcfMsgMgr_Event_ServiceConnectCB (0811c974): not started, 0x69c bytes, a 17-state jump table after the
  closing@8 check.
- 081294f4 (~2680 bytes): not started.
- 0812b470 (4528 bytes), 0812c620 (~13 KB, sPhone_ProcessResponse): not started.
- sPhone_Callback (0812f964, 2644 bytes, C in out/wip/pss-r4d, 8 halfwords; sPhone_ProcessEvent and
  sPhone_ProcessInfoEvent inlined). Both helpers take `void *handle` and the callback passes `handle` to
  ProcessInfoEvent/ProcessResponse but its copy `p = handle` (set after `if (handle == 0) return;`, the spill at 84)
  to ProcessEvent; ProcessEvent's inits are statements `err = 0; compose = 0; name2 = 0; compose2 = 0; name = 0; p =
  handle;`; `flags` is a bitfield struct (`handsfree : 1` at bit 20, which keeps the `cmp/eq #1`); the call-list tests
  are `else if` chains repeating the condition (jump threading, not cse, drops the second test); case 0x1e sets
  `name`/`compose` after the strncpy and the `pbState` store (otherwise its store is crossjumped with case 0x20's).
  Left: (1) the call-count loop loads `n7` before `n`'s `add #1` (sched2 tie; statement forms, `+= 1`, ternaries and
  declaration orders/types of `n`/`n7` don't move it); (2) the dial command's stores: the original stores type, id,
  arg, pos, flags with 24 in r1, the 0 in r2 and 1 in r3, i.e. the 1 is live before the `pos` store. With the union
  `arg` (alias set 0) the `arg` and `pos` stores keep their source order; sched2 puts the 0 before the 24 (more
  dependents). All 120 orders with and without the union, `long pos` and chained zero assignments don't give it.
- From an interrupted wave, C drafts in out/wip with no notes yet: sPhone_GetWriteError.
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
- 0813ce14 (~5.3 KB): not started.
- sPCtrl_Connect (08141828, 3612 bytes): not started.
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
- sNetAccess_GetStatCallback (0814e734, C in out/wip/pss-r4): `if (n->powerState) str = ToString(&n->status); else
  switch (n->status)` with cases 0-7 (1 and 7 ToString, the others the `NAD_STATUS_UNDEFINED` literal) gives the
  8-entry byte table, but flow2's crossjumping merges the three ToString blocks the original keeps (and ce3 hoists the
  literal above the range check); `-fno-crossjumping` keeps them but then the error-call tails the original shares
  stay apart. `case 0: case 2: ... default:` labels drop the table.
- sNetAccess_SendVersionResponse (0814ec28, C in out/wip/pss-r4): the code matches but for a rotation of r9-r12:
  `err` gets r12 where the original has r9, and the cse'd function addresses sit one register lower. That needs
  `void *handle` with `n = handle` after the first test, hw/sw declared before the lists, and a separate Append call
  per arm of both version choices (crossjumped into one `jsr`). `register int err __asm__("r9")` gives everything
  but the shared zero (stores use r1/r0, 15 aligned ops); unsigned/long `err`, declaring it last or zeroing it late
  don't move it.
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
- AT parser (C in out/wip): AT_ArgsAppend (08158244, 11 halfwords) with `a == 0`/`a->buf == 0` as separate else-if
  arms and the `pos + 16 > size` failure first: `more` and `len` swap r11/r12; declaration orders, `more` types and a
  `len` copy don't move them. A diagnostic `asm volatile` use of `len` at the top of the loop gets `len` to r10 and 10
  halfwords left (original: ret r10, len r11, more r12; the use lifts `len` over `ret`), a second use on `ret` in 38..70
  places and `break` for `more = 0` don't fix it. AT_ParamString (08158330) copies its stack argument `outlen` into a frame slot (try an address-taken local struct, WHOLE-BINARY.md section 8). AT_Parse (08157908) has a `negc id; cmp/eq #1` loop test. AT_ParseParam (08157a40) is a
  first draft (frame 16 vs 12); 08157e34 is its near-duplicate, not started. 08156f60 (2084 bytes) not started.
- sNetAccess_RecvSermuxPorts (08151234, C in out/wip): 3 instructions of scheduling in the descriptor fill (`q`
  reload early and `x->link.prev` before `x->port`; one or the other, not both). The draft behind that count is lost;
  the rebuild in out/wip/smsat/rs8.c (107 halfwords) has the frame right (24 bytes, `i`, `port`, `&queue` in slots 12/16/20
  from one local struct with the `MsgQueueStatus`; in the original those three are probably spill slots, see
  C-BYTE-MATCH.md) but allocates the port pointer and `rxq` pointer (r12/r13 in the
  original, swapped here) and the `rb` pointer (r10) differently; declaration orders of the pointers don't change it.
- sNetAccess_WriteCallback (08150bb0, 1248 bytes, C in out/wip): partial; frame-init zeros and `ret = 1` tails split
  between r0 and r1 where the original uses r0 throughout, which also stops its crossjumping.
- Not started: 0814f688 (4956 bytes), sNetAccess_ProcessThread (08151344, 1768 bytes), 08151cb4 (~10 KB).
- SimService_Init (08154834, 1KB): decoded, no C yet. MediaRm_Init's shape (`ret` r11, `calloc(1, 0x704)`, field
  inits, `SimService_DeInit(&s)` on a local `s` at frame+12, `*pp = s` at the end) with sSimService_CheckDefValues
  (fail r10; `cfg == 0` kept as a spilled `movt` flag reused by the helper, else-if chain StringListSize/Name/calloc
  `buf88`/strcpy) and sSimService_RegCallbacks (fail at frame+32, Phonebook_RegisterCallbacks' loop over the
  16-byte table at 083b1934 with `name + "_" + msg` built by calloc/strcpy/strcat, then RespMsgListenerSrc
  08156f60 and EvntMsgListener 08156d80) inlined; then ThreadCreate of the timer and process threads.
- GPhoneSrv_SyncLines (0815bbd8, ~1512 bytes): not started.
- SmsPdu_EncodeDeliver (08159848) and SmsPdu_InitString (08159bcc, first draft), C in out/wip: the original keeps
  copies of the PDU index (`mov r3,r2`) before storing `idx[4]`/`addrIdx` and adds `(len + 1) >> 1` to the saved
  index; GCC folds ours into constant offsets on one pseudo.
- SmsPdu_DecodeAddress (0815a568, C in out/wip/smsat/SmsPdu_DecodeAddress.c, ~115 halfwords): the BCD digit loop; the
  original keeps the nibbles in frame slots (16-byte frame: pointer 4, loop counter 8, low nibble 12, high nibble 1),
  stores the low one into slot 0 only after the loop, reloads the converter address each iteration and indexes `out`
  with the separate `idx` (`out[idx]`, `out[idx + 1]`, `idx += 2`). The `toa` switch needs `int t` (signed `cmp/gt`).
  volatile `lo`/`hi` and a `nib[2]` array tried.
- SIMClient_callback (0815ebe8, C in out/wip/pss-r5b/SIMClient_callback.c, 13 halfwords): two
  `__asm__ volatile ("" : : "r" (c));` (before `if (ev == 0)` and before the `switch`) give the original's ev r9 /
  c r8 (c needs 8 refs to outrank ev's 7 over a shorter range). Left: copyprop (`-fcprop-registers`) rewrites the ev
  reads before the first call to r4 (`tst r4,r4`, `@(8,r4)`), the original reads r9 throughout while its c arguments
  are still `mov r5,r4`; `-fno-cprop-registers` fixes ev but turns those into `mov r8,r4`. The asm before the test also
  hoists `mov r5,r8` into the prologue (the original copies c in the range test's delay slot). A `self = c` copy for
  the callback, pins, `void *` parameters, local copies, `default` first, an unsigned switch and wrapper shapes tried.
- Sermux_Receive (0815cf18, 612 bytes, C in out/wip): the GSM 07.10 frame state machine; the original spills both
  `len` and `step` to frame slots (frame 200), ours keeps `step` in r13 (frame 196). Buffer sizes, volatile and
  address-taken `step` don't reproduce it.
- MuxChan_BuildUIHFrame (0815d3cc, C in out/wip, ring names swapped vs muxchan.h): frame length in r6 instead of r3,
  which moves the `extu.b` delay-slot fill and drops the original's `mov r3,r6` before MuxRing_Read.
- Sermux_HandleCtrl, Sermux_HandleResponse,
  Sermux_SetLinkState: drafts in out/wip from an interrupted agent, no notes.
- DialUp_GetGPRSContext (08161f20, C in out/wip/pss-r5c, 323 of 440 halfwords, 12 bytes short): `AT+CGDCONT?`
  over `/dev/<device>`, then two passes per `+CGDCONT: ` line (pass 1 sizes and reallocs the 24-byte entry array
  with its strings behind it, pass 2 fills it). Control flow and the two `switch (field)` (jump table for the field
  pointer, then the 3.4 case bit test `0x31`/`0x0e`) are right; register allocation is not: the original keeps `p`
  in r9 with `device`/`fd`, `sp` r10, the bit-test value r11 (also its known zero for `strs[n] = 0`), `strs` r12,
  `ip` r13, and `field` in r3 through caller-saves (`@(36)` around the calls), with `total`, `pass`, `start`,
  `strl`, `stop` on the stack. Ours gives `field` and `p` callee-saved registers and spills `strs`. Flag sweep moved
  nothing.
- GPhoneLoader_Poll (08162d2c, 1148 bytes, C in out/wip): first drafts; the original frame (0x128) holds two
  128-byte trace buffers and address-taken `line`/`code` from an inlined ReadLine. Flat C gives 0x118, static inline
  helpers 0x144 with extra spills.
- GPhoneSrv_LookupOperName (0816233c, C in out/wip): one delay slot; ours fills the `bf.s` after the fread test with
  `mov r14,r1`, the original uses plain `bf`.
- GPhoneLoader_Start (0816265c, C in out/wip): partial; the `started` bitfield test (`and #1; tst` vs `cmp/eq #1`)
  and a `clrt; movt` zero.
- 08161f20 (AT+CGDCONT? parser, ~890 bytes): not started.
- GPhoneTask_Process (0816364c, C in out/wip/pss-r5, 3 halfwords; the 2-halfword draft is lost): `state3 = 0` before
  the third loop is stored from i's fresh zero register (r10) in the original, from ret's (r11) in ours; and the second
  loop's counter (its own variable `j`, which gets the original's r8/r10 split) starts as `mov r11,r8`, a copy of the
  zero `ret`, where ours loads `mov #0`. `j = ret` and `j = state2 = 0` fold to the constant (cse knows ret is 0 from
  the `ret == 0` test), a hard-register `ret` wrecks the allocation; `i = 0` before `state3 = 0` and
  `--param max-cse-path-length` 1-30 don't help. `j = best`, `j = state2`, `j = idx + 1` keep 3; `state3 = i = 0` or
  `i = 0; state3 = i;` before the loop give 23.
- GPhoneParse_QuotedText (08163c4c, C in out/wip): n/sep swapped and `quoted`/`ret` not spilled; backtrack loop test
  order and the `**p != '"'` fail path still open.
- ATResp_CPBRSet (08119b28, C in out/wip): 8 halfwords in the loop tail: the original stores the spilled `i` to its
  slot before reloading the limit (`e+40`), leaves the `bt` slot empty and zeroes `buf[0]` through r0; ours loads the
  limit first and puts the store in a `bt.s` slot. Declaration orders, loop forms, volatile and type variants don't
  change it.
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
- sppch_open (081e9144): code and stack frame match; only the callee-saved registers are permuted (original r9
  `&ch[0].f1a8`, r10 `sppch`, r11 ret, r12 the 0x288 stride; ours r11, r9, r12, r10). Empty asm uses of `ret`, `idx`,
  `dev` or `param` at any statement don't fix the permutation. `ret` pinned to r11 (86 off, 2 bytes shorter) and a
  plain or r10-pinned `&sppch` base pointer (74-112) are worse.
  Retry: `--param max-cse-path-length=2` puts `ret` in r11 and the stride in r12 as in the original (60 of 142,
  first diff at the f1a8 base); left are `&sppch`/the `f1a8` base in r9/r10 (original r10/r9) and `&f1a4`, which the
  original derives as `f1a8` base - 4 where ours loads a literal. `(char *)&f1a4 + 4`, `f1a8 - 4` and store orders
  don't change it.
  Asm-block search (greedy, r0-r13 pins): one r10 occupy block cuts the diff from 39 to 17 lines, no match.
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
  Asm-block search: bare uses of `b` and `r` take 22 to 14, 4 rounds to 11 lines, no match: the shape is off.
- bt_hciInitSeq (081ed110): the original zeroes two frame words at entry from two separate `mov #0` registers and
  saves r10 for case 8; ours shares one zero and reuses it for later byte stores. Cases 2-4 share one `mov #0,r5`
  tail, and case 8's `cur` base differs. A separate initialised local and `a = b = 0` did not help.
  Asm-block search: a `step` use and a bare `0` use take 41 to 28, 4 rounds to 27 lines, no match: the shape is off.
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
  Retry 3: a hard-register loop pointer (`register struct bt_sco *t __asm__("r1"/"r2"/"r3") = *ps;`) is 84-89.
  Retry 4: `struct bt_sco *t = &bt_scos[i]; s = *ps; if (s == t)` inside the loop gives the `@r10` load (loop
  hoists the 68 ahead of the load, which ends r4's copy of `ps`; still 9, only the s/&s->st r3/r2 swap left).
  A separate loop pointer `u` (bt_scoConnect-u.c) puts `u`/`&u->st` in r2/r3 like the original, but the later `s`
  takes the call's r0 and moves the return value to r1; `__asm__ volatile ("" : : : "r0");` after the null test
  fixes that (23). Left there: `i`/the bt_scos base in r6/r5 (original r5/r6) and same/other in r3/r7 (r7/r6).
  Padding asms, asm uses on `u`/`s` and clobbers of r0-r3 elsewhere don't flip them.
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
- Ecall_Dial (0819fabc, C in out/wip/pss-r5b/Ecall_Dial.c): AppleIphone_Dial's shape without the param send, with
  `d->dialing = st` before GPhoneSs_IsCode, `level > 1` for every debug code after the first and no `st = 1` when the
  prefix does not match. Same size and control flow as the original; left is `st`: the original keeps it in a spill
  slot (stores `0` before the memset and reloads it for `dialing` through `mov.w #0x2e8,r0; @(r0,r14)`, while the
  `dialing` store goes through `d + 0x67c` + 8). `__asm__ ("" : "=r" (st) : "0" (0))` plus one asm use of `req` (st
  then ranks below req) gives the spill, but an extra slot store and the reload through a split base
  (`r14 + 0x2bc`, @(44)); `"+r"`, volatile, a struct with `p` and an address-taken `st` don't.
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
- Psc frame dispatcher 08185ec8 (2.2 KB): not attempted.
- Psc_FrameReadAck (08186d7c, C in out/wip/pss-r5, 11 halfwords): the ack-frame arms after the checksum compare
  only. The original issues `mov #4,r1` before the `r14+6` address of `ack[2] = 4` (so dbr takes it from both arms
  into the `bf.s` slot) and `r14+7` for `ack[3]` before the `f[0x209]` store; ours computes each address first.
  Statement orders of the three stores (36 tried, best 8), a value local, a hard-register value and the
  cse/crossjump/sched flag sweep don't give it.
- SieHfp_InitSeqDone (081883c8, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_UrcCpin. Needed so far: `while (cmds[i] && strncmp(cmds[i], s_cnmi, 7) != 0) i++;`, an int-declared
  GPhoneInd_QueryCIND and an unsigned `type`.
- SieHfp_AbortReq (08188bac, C in out/wip/pss-fam1): 75/134 off. A `static __inline__` helper taken twice (job
  0x2d0 and 0x354) gets the prologue and registers; the hidden zero (r10) feeds only the first copy's
  GPhoneJob_Start, the second's zeros come from r0. The original shares that GPhoneJob_Start call between
  the copies (the first branches into the second after its stack stores), ours keeps two.
- Hfp15_InitSeqDone (0818b5c4, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_InitSeqDone and SieHfp_UrcCpin.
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
  Retry: the F and G rounds are Plumb's xor forms (`((c ^ d) & b) ^ d`, `c ^ (d & (b ^ c))`), not RFC 1321's
  `(x & y) | (~x & z)`, so the RSA md5c.c is not the source. `unsigned long` types, a non-const `in`, `a`-`d`
  declaration orders and the MD5STEP spacing stay at 950.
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
- pstore_save_state (08239a80, io-char, C in out/wip/h3c): 24 of 160 halfwords, a register permutation only (the
  original has dev r10, the `dev + 0x1fc` base r9, n r8; ours dev r9, base r8, n r10). Getting there took nested
  `if ((ps = ...) != NULL && ...) { ... }` tests (an `||` early return puts a label in the way, so CSE cannot share
  the base and the first load goes through `@(r0,rN)`), a block-local `pd` for psdev, `goto out` with `return 0`
  last, and the incoming r4 passed to pstore_get as `dev`. Declaration order, `register`, unsigned/size_t n and an
  extra dev copy do not change the permutation.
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
- smlp_Init (080b1c30, C in out/wip/pss-mid; smlp_Open and smltObex_Send are in C with a late block-local copy):
  the same late copy as smlp_Deinit; the original copies `h` to r8 (r10) in the first call's delay slot or after
  the first field test, ours at entry. It also shares one zero register for all its clears. `void *` parameters with
  typed locals, initialised locals, chained clears, nested and single-exit shapes and operand swaps tried.
- BssGap_CallSendHCICommandCB (081b1760, C in out/wip/bss-src): structure right. The original keeps the cse bases
  `g + 0x5bc` and `g + 64` across blocks; cse path 10 drops them (384/540 halfwords differ), 14 and up keeps them
  but also merges `&len` (frame 0x118, not 0x114), 13 and below give frame 0x110. All 48 orders of the buffer
  init statements and the cse follow/skip and rerun flags tried. Retry 3: path lengths 1-20 combined with
  `-fno-rerun-cse-after-loop`, `-fno-crossjumping` and `-fno-strength-reduce`: best 368 (path 13 alone).
  Retry 4: the final block through `bssgap.` (not `g->`) gets frame 0x114 and the r11+64 bases at path 13: 171/524
  (draft). Left: the Close arm's `&hciReq`/`&hciTimer` come from r11 where the original loads `bssgap+0x5f4`, and the
  `valueLen` tests read through the spilled `&valueLen` (cse2's init path reaches them). Passing them through a
  `d_083b8548` array alias fixes the Close arm (113, `-alias.c`), but not the valueLen reads. All 256 g/bssgap mixes on
  the hci accesses, 192 final-block forms, a valid-flag helper, redundant `g` tests and volatile/copied valueLen don't.
  Retry 5 (`-r5.c`): `hci` as a `{call; timer}` pair, the Close CreateResp on `&bssgap` and the final block through an
  inline helper taking `&bssgap.hciOpcode`/`hciLen`/`hciData`/`hciMsg` as `T *const` params gives the right literal set
  and Close arm at path 11 (112/522, 21 lines), 18 lines at path 13. Left: `@(0,r8)` for the opcode, `hciMsg.arg` via
  r4 not r11, and frame size. A Close-arm helper with `&bssgap` as a const param (416 mixes), a `self = &bssgap` local
  (188 mixes) and 324 param/bssgap/g mixes of the final-block helper don't beat it.
  Retry 6: the frame is right (0x114) in `-r5.c`. `-r6.c` (path 16, `-fno-rerun-cse-after-loop`) matches the Close arm
  and final block exactly: Close through an inline `hciClose(self = g, req)` (the copy's REG_EQUAL note keeps the
  literals) and the final block as direct `g->` stores, `@(0,r8)` coming from root-2 paths of length 14 and up. Its
  prologue and middle are off (380/518): the init clears go `@(r0,r14)` with no spilled `&valueLen`/`&value`
  pseudos, and r12/r13 swap for the reset base. Pointer locals for `&name`/`&value`/`&valueLen` and grafting either
  r6 half onto r5 don't help. Greedy asm-block search (4 forms, r0-r7 pins, constant use, every statement): no
  block moves r5; one `\"+r\" (len)` block takes r6 to 329.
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
  C in out/wip/pss-r1/ObjectAccessCore_Open.c (by-value `struct OAVersion` parameter, case order 1, 2, 3, 4, 6, 7,
  10, 8, 9, 5): 7 of 314 halfwords. In the InsertVersion call the original loads `ver` from the incoming stack
  slots through r0 (`r14 + 0x2fc`), then the callee address into r0, then `mov r9,r4`; ours uses r3 as the base and
  loads the address and r4 first. An int-args callee, a 7-int signature, a const struct parameter, a K&R prototype
  and `-fno-function-cse`, `-fno-regmove`, `-fno-force-mem`, `-fno-cse-*`, `-fno-crossjumping`,
  `-fno-strict-aliasing`, `-fno-if-conversion*` don't change it. The base is reload's register: allocate_reload_reg
  picks round-robin after the last spill register used (r1, busyOpt's reload in case 6), so ours takes r3 where
  the original wraps to r0. A scripted occupy (r0-r7)/constant-use search over the whole body moves nothing.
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
  A ternary, an inner-scope or earlier-declared `ev` and a `void *` parameter alias tried.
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
- bt_coreRxTask (081eb12c, C in out/wip/a2s/bt_coreRxTask.c, 8 of 208 halfwords): the stack's rx loop (pops
  `d_083d8eac`, offers it to `bt_coreRegs`, then credits the ACL queue or reports the command list `d_083d8ec4`).
  The rx-list address loaded twice comes from `stopHw(); while (!empty) { ...; next: stopHw(); }` (the removeHead
  block then has two predecessors), and one `p` for both the queue head and the `dl_removeHead` result gives the
  original's `r0` load and copy. Left: `p` takes r3 where the original has r7, so the `h` copy and the `macl`
  offset swap with it. `h` types and compare orders, `p`/`h` declaration positions, an asm use of `p`/`h`/`l` at
  every statement, the cse flags and `p` pinned to r7 (worse) don't fix it.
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
- btraw_event (08210620, C in out/wip/pss-high8 with its btraw.h diff naming the frame's `cur`/`cnt`/`resp`): the
  structure matches (separate cases 51/52, a switch on the reason byte, `(unsigned)c->f24`, the SDP tail written in
  both arms of `*f->cur != 0`); left are the registers of the big-endian length reads (`(p[2] << 8 | p[3]) << 2` and
  `p[0] << 8 | p[1]`): the original loads the second byte straight into n's callee-saved register and adds 4 in
  place, ours puts the shifted first byte there and adds through r1. A separate `t`, int/unsigned n, `n += 4`, an
  inline be16 helper, swapped `|` operands and `*p++` reads tried.
  Retry: `t = p[2] << 8; n = p[3]; n = (t | n) << 2;`, then `uev.b = n; n += 4;` before btraw_notify and
  `n = (unsigned short)n; f->cur = f->resp + n;` after it give the in-place add and `extu.w` (13 of 218 halfwords,
  draft refreshed). Left: the low byte loads into a scratch register and `extu.b` moves it into n's r8 (the original
  loads straight into r8), and in case 2 the p+2 cursor is r3 where the original uses r1. A scripted asm-block search
  on n/p/f/c/t, `register` n in r8 (117), a second variable for `n + 4`, and nine `|`/`+`/`*` forms of the two reads
  in both cases tried.
- sDD_AnalyzeKeyPhoto (0808ee20, C in out/wip/pss-mid10, 4 halfwords): only sched2 placing the
  ObjectAccessCore_Blob_Add (080c0ddc) address load after the stack-argument stores instead of before `add #16`.
  Ternary vs if/else arguments, a local copy of `m->photo` or `*pObjectID`, `itemId` scope and parameter types tried.
- MergePlugin_SplitWords (080a8b48, C in out/wip/pss-mid10, 78 halfwords): register allocation only. The original
  spills `list`, keeps the word end as an `int` offset (`mov r14,r10; add r12,r10` per reset) and gives `p` r10,
  `q` r11. An `int` end spills the offset instead of `list`; a `char *` end spills `list` but swaps `p`/`q`. `||` vs
  separate null checks, declaration orders and `ret &=` tried.
- sdap_write (081dedc0, C and sdap.h diff in out/wip/pss-high12): 33 of 262; only ret (r12) and the
  `&conns[slot].f98` pointer (r11) are swapped. Needed: `m = arg` after `slot`, `m` only in the poll calls (a second
  pseudo that gets spilled), `struct sdap_msg`'s `list` as `unsigned int` so the `idx = 0` store makes case 2 reload it.
  Ruled out: declaration orders, `ret = 0` placements, a block-local ret in the `f98 != 0` arm, asm-block search.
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
  Retry (269 of 292): cse folds the inline's parameter copies back into the outer `p`/`ev` (make_regs_eqv keeps the
  older pseudo canonical unless the copy outlives it), so ev crosses case 7's calls. A dead `ev = 0`/`p = 0` at the
  end of the put helper, `p0`/`ev0` parameters copied into locals, a separate `p` copy in the connect helper and
  `*const p` all compile identically; case 7 moved last in the switch is 266, and with `-fno-cse-follow-jumps` 244.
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
  output (deleted by cse1) and `handler != 0` loop tests are worse. Also no better: `"+r"`/`"=r"` non-volatile asms on
  `handler` (163), `return`/`goto found`/flag/label/`for` forms of the search loop without the asm, asm uses of `t`
  with or beside `handler`, and asms on `&handler` in HandleLine.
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
  SetValues and SendKey switch body order. Retry 3: `--param max-cse-path-length=4` takes the draft from 1296 to 288
  of 2148 (the size matches; 1-3 and 5+ are worse), and Connect's locals ordered items, streams, found, typeOk, dev to
  284. Left first: Connect's zero stores (the original stores `dev` from r0 and its slots are swapped).
- bt_chConnect (081f3950, RFCOMM DLC connect: `bt_muxFind`, else `bt_l2Connect` on `chPsm` and `bt_muxAlloc`; then
  `bt_dlcAlloc`, the `ch->mtu` clamp against `bt_linkMtu(cid) - 5` written as a double-evaluating MIN, `bt_chSendPn`;
  C in out/wip/pss-r6/bt_chConnect.c, 101 of 336 halfwords). The direction bit needs an `int d` set in an if/else and
  `dlci = d` (one `extu.b` after the join); `?:` forms convert in each arm. Left: `a`/`dlci` swap r8/r9, `d` is built
  in r0 (`or #1,r0`) where the original shifts in place in r8 with `mov #1,r0; or r0,r8`, and every exit of the
  original goes through `ret` in r10 to one `mov r10,r0`. Nesting the returns under one `return ret`
  (bt_chConnect_nested.c) gets the exits but loses the frame-pointer copies (`&m` in r13, `&j` in r12) and is at 277.
- obex_chInput (081e4298, C in out/wip/r6b with its obex.h diff `pad10[4]` -> `f10`, `f12`): 482 vs 484
  halfwords, 15 lines differ, all in case 1's `switch (f22 & 0x7f)` (case 0, case 5 with `flags & 2`, default
  `f12 = 3; goto hdr`). The original fills the `op == 0` branch's delay slot from the target (`mov r9,r2`) and the
  case 5 branch's from its target (`mov r9,r1`); ours fills both from the fall-through, so the branch is predicted
  the other way. `-fno-guess-branch-probability` fixes that spot but moves four others. If chains, nested ifs,
  case orders, `break` with a test after the switch, `goto dflt`, inlined hdr/next tails and other `op` types tried.
  Swapping case 5's `f12 = op` before `f25 = 2` gives the right size (24 lines).
  Every `goto` puts a PRED_GOTO NOT_TAKEN note on the edge from its block's nearest non-post-dominated dominator,
  so `goto next` in case 0 makes the `op == 0` jump not taken; only `continue` (PRED_CONTINUE) predicts taken.
  `__builtin_expect(op == 0, 1)` in an if chain inverts the test instead (`bf.s`, case 0 as the fall-through).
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
