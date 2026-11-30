# A2DP on the 3G High (K0257): gap list

The 3G High firmware ships a dormant, unfinished A2DP sink path. The goal is to make it work by fixing the firmware's
own code in source, without bringing back the old patches.

This file lists every place where that code is missing, stubbed or inconsistent. Fixes are written against the list.

Each user action is followed top down. At each hop the entry and the return value are recorded, with the gaps
found there and their evidence.

- A gap is any of these:
  - a handler missing from a table, or a stub
  - a state that is never reached
  - a message that one side never sends or never handles
  - a value one side writes and the other rejects
- Evidence is a source file and line, or a binary address. Tables and switches are checked against the binary
  (`tools/disasm.py`, `tools/pool.py`), not trusted from the decompile.
- Asm-only hops are read in the Ghidra export (`out/ghidra`, `tools/ghidra.sh export`). A function goes on the "Needs C" list when a
  fix has to change it.
- Addresses are load addresses in the stock binary.
- A gap tagged **(stock)** is in the firmware's own code and config, not in our rebuild.
- 3G+ (K0942, not part of the build: its binaries through `tools/ghidra.sh export`, its `lsd.jxe` through jxe2jar) is
  the reference for a finished hop.

How much each action was traced:

| Action | State |
|---|---|
| 1 Connect | Partly traced. The HMI side was read in the earlier research. The stack's GCF A2DP/AVRCP handlers are asm and were not read in this pass. |
| 2 Source appears | Traced end to end |
| 3 Select and play | Traced end to end, io-media included (`attach_input`, `nv_track_open`, `nv_track_prepare` in C) |
| 4 Audio | Traced as far as the io-media decoder and mixer route. The DSP side is asm and was not read. |
| 5 Transport control | Traced from MME down to the stack devctl switch, including the io-media status thread and command handlers. `avctp_sendKey`, `avctp_kick`, `avctp_vendorCmd`, `avctp_vendorRsp` and `avctp_chanEvent` are C. |
| 6 Track info | Traced end to end |
| 7 Interruptions | Only what falls out of 3 and 5. HFP preemption was not traced. |

## Build a2dp_1 (2026-11-26, not yet run on the car)

`HNav_EU_K0257_6_D1_a2dp_1`, ifs-root and efs-system 1090, on branch `a2dp`. It holds only the fixes the car logs
or the code show to be required:

| Where | Fix | Evidence |
|---|---|---|
| `src/config/pss.cfg` → efs-system `etc/pss.cfg`, started by `PSSBSSProcess.sh` | A2DP/AVRCP in `Bluetooth.Services`, external SBC decoder, device list `/HBpersistence/bss_a2dp.ddb`, device name `player10` | the config of the 2026-11-13 runs, unchanged |
| `mme_data.sql` | slot `/dev/wms/player10`, type 9 | section 2; `player10` is the name the car runs used |
| `lsd.sh` | `-Dmedia.config.bt=installed` | no Bluetooth source and handsfree-only pairing on the car without it (2026-11-28) |
| PSSBSSProcess `history_event.c` | no connection history for A2DP/AVRCP services | HMI looped on those entries (car, 2026-11-13) |
| io-media `a2dp_set_device.c` | `MM_WMS_PATH` set on the filter | "could not open , error=2" |
| io-media `nvaudio_track_prepare.cc` | URL buffer `strlen + 20` | SIGBUS with `player1` |
| io-media `nvaudio_on_ptm.c` | no end-of-track checks on a graph with a `wms_control` filter | EOF after 1 s |
| mme-becker `cc.c` | Bluetooth row always through `iom_set_device`; next/prev to `iom_send_command` | section 3, 5 |
| mme-becker `cc_queue.c` | no device-info polling for the Bluetooth row | "Could not request device info from io-media. 5" |
| MMI3GApplication `CPMediaPlayerDefaultCtrl.cc` | device type 9: `setDeviceIsReadyForPlayback` with `select fid from library where msid=%lld and ftype=5` | section 3 |
| Java `MediaSlot`, `AudioStreamContent`, `SysConstManager` | slot type 13 → content 7, scan finished for type 13, controls, hard keys and auto-play for source 11, `media.config.bt` defaults to installed | sections 2, 3 |

Left out until the car shows they are needed: track info (section 6), the mixer route rule and the dead restart
branch (sections 4, 5), `graph_input_restore`, the HFP and reconnect items of section 7.

`PSSBSSProcess.sh` no longer runs `/HBpersistence/startUsrPssBss.sh`, so a hook left by the earlier cards cannot
start the stack with their config.

### Car run (2026-11-28)

Card a2dp_1 flashed, `lsd.sh` edited live over serial. Serial log only (no verbose io-media, no native trace).

- Without `-Dmedia.config.bt=installed` there is no Bluetooth source and pairing offers handsfree only. With it the
  source appears and the phone shows media audio connected.
- Boot auto-play of the Bluetooth source before the phone streams: `attach_input` fails (`No bluetooth device
  available`, `nvaudio_attach_input.cc:178`), `a2dp_set_device` destroys the graph with `a2dp_status_thread` still
  running. Every later Bluetooth graph that boot fails in `MmFindFilter(..., "wms_control")` with errno 30, source
  switches included. Restart is the only recovery.
- With the phone already streaming the graph comes up on every source switch: `wms_control: opened
  /dev/wms/player10`, `Opening file /dev/wms/player10, sampling rate = 44100, ... 2`, no error after. No audio.
- `wms_control` devctls `0x514` and `0x50D` return 25 on every open and play, while `0x4004051e`, `0x400c0520` and
  `0x4004051f` succeed (see card 1091 below for the cause).
- Verbose io-media (`verbose = 4` in `iom.cfg`): the Bluetooth graph reaches PLAYING with `ROUTE 0 ADDED ::: 7 ->
  Enabled -> 1` on `DSPOUT_TDM1_51_SAD` and no other graph on that output. Not the mixer route.
- Java media logs (`-DSLOG=...,App.Media.Audio=5,...` in `lsd.sh`): c21 is requested, started and faded in (`audio
  for MS-11 audible`) while io-media plays on the MME output, which jukebox, SD and USB reach through c20.

Card 1091 (Bluetooth source on c20, `ExternalSource.java` case 11):

- c20 is established and audible for MS-11, io-media still PLAYING on the same route. No audio.
- The phone's AVRCP connect (service `0x40000`) is refused (`Incoming request accepted: false`): the HMI's allowed
  mask is `0x1FFFFF & <stack's supported profiles>`, and `updateSupportedBTProfiles` adds `0x400 | 0x40000` for AMI
  only to the SDP mask.
- After the phone connects, A2DP and HFP reach state 2 (`Connected mask: 5`); only AVRCP stays at 1.
- The HMI never connects AVRCP itself: `updateTranslate(..., int)` always passes `false`, so `checkAudioProfile`
  (and its `ConnectAvrcpTarget2Command`) never runs. The phone's request is the only AVRCP path.
- The 25 on `0x514`/`0x50D` is the stack's 89: libc `devctl` turns `ENOSYS` into `ENOTTY`. `MediaRm_io_devctl`
  answers 89 while `handle == -1`. That handle is MCtrl's `avrcpHandle` (`0x13c + 0x34` in `MCtrl_MediaOpen_Call`),
  sent as `rc_handle` by `sMediaPlayer_SendConnectionState`; it stays -1 until an AVRCP service connects
  (`sMCtrl_Connect` states 8-10 reopen the player with `_Update`).
- So play never reaches the phone, the phone never streams, and `nv_track_prepare` gives `Error 40001` after 5 s.
- With AVRCP: the HMI maps 262144 to UUID `0x110C`, profile and service class 44 (`0x2C`), instance 1, the profile
  `pss.cfg` registers to `MediaPlayer` next to A2DP's 47 (`0x2F`). `MCtrl` gets it as `AVRCP_TARGET` (type 4),
  `MCtrl_BssAvrcpAccept_Call` stores the handle and `_Update` hands it to MediaRm.
- Commands: `0x514` is `MEDIA_COMMAND_STOP` (AVRCP STOP, status STOPPED), sent on open (`wms_device.c`).
  `FUN_08089480` (`wms_stop.c`, really the start) reads the media state through `0x4004051f`: STOPPED sends `0x50a`
  (START → AVRCP PLAY), otherwise `0x50d` (RESUME → PLAY only from PAUSED or seeking). A start that reads the state
  before the STOPPED event lands sends no key; io-media retries the open on its own after `Play failed`.
- The io-media route is right: `nv_io_enable` opens the DSP gate and output 0 (`DSPOUT_TDM1_51_SAD`) goes to input
  7, the decoder, which is what jukebox gets through `nv_route_alloc` too.
- Card 1092: `BluetoothItemManager.updateSupportedBTProfiles` adds `0x400 | 0x40000` to the HMI mask under AMI, and
  `a2dp_set_device` starts the status thread only after `attach_input` succeeds.

### Potential bugs (static review, 2026-11-26)

Found by reading the code paths of a2dp_1; none has been seen on the car. Drop an entry when the car run settles it.

1. **Java auto-play can stall.** `AudioStreamContent.activate()` calls `play()` before c21 is established, and
   `AbstractMultiMediaContent.play()` returns when the audio isn't established.
   - The only retry is `SourceListener.updatePlaybackState`: state 1 calls `play()` once, states 4-7 only while the
     audio is audible (up to 5 tries).
   - `audioEstablished`/`audioAudible` call `play()` too, so this should no longer stall. `enableControls()` does
     not: it runs after every activation and every media-list update, and a play there would undo a pause.
2. **Play needs AVRCP (stock).** `wms_open` sends `0x514`; `MediaRm_io_devctl` answers 89 unless `state == 1` and
   the `rcHandle` from the connection-state event is set. `MmStart` then fails and `nv_track_open` returns -1. A
   phone without AVRCP, or a play before the HMI's AVRCP connect is done, gives no audio.
3. **Stream must start within 5 s (stock).** `nv_track_prepare` polls `wms_bt_rate` 5 times, 1 s apart, and
   `0x400c0520` reports valid only while the ring is playing. Otherwise it returns `0x40001`.
4. **HMI to MME transport not traced.** Where DSI `resume()` and `skip(0/1)` reach `mme_play`/`mme_next` for the
   default controller is unread. `CPMediaPlayerDefaultCtrl`'s other virtuals (slots 3-7, 11, 12, 14) are empty
   stubs. If transport goes through them, play and the `_msgnext`/`_msgprev` fix never fire.
5. **Vtable guard fails silently.** `setMedium` calls `streamMediumReady` only if `this - 0x948` holds vtable
   `0x095fb50c`. Only the constructor `FUN_087974c0` and the two destructors install it; a derived class would make
   the fix a no-op with no trace.
6. **Config side effects (certain).**
   - `BSSService.DeviceListFilename = /HBpersistence/bss_a2dp.ddb`: the stack starts with no paired devices, so
     phones are paired again.
   - `mme_data.sql` only seeds a new MME database. If the car's database persists, the `player10` slot row is
     missing until the database is rebuilt.

What to look for in the car logs, in order (io-media and MME verbose):

1. The Bluetooth source is in the media list (slot row, MME probe of `/dev/wms/player10`).
2. HMI trace: `setDeviceIsReadyForPlayback` and a track session. Missing: 5.
3. MME: `_attachinput` calls `iom_set_device`. Session but no attach: 1 or 4.
4. io-media: "wmspath set to /dev/wms/player10", then `MmStart`. `MmStart` fails: 2. Rate query fails: 3.
5. io-media: `nVAudio_send_command` on next/prev. Missing: 4.

### Pinned layout

A function that grows cannot go through the whole link: ld moves everything behind it, and the asm that is left
holds `bsr` displacements and address-like words (`tools/linkasm.py` makes every aligned word that falls into the
image symbolic) that are only right at the stock addresses. So a binary with `layout/<name>.pinned` is built by
`tools/pinned.py` instead: the stock file keeps every byte, the listed objects are linked into pages added below
`0x08040000` (the text segment starts lower, the file grows at the front), and `#: patch <function>` writes a
12-byte jump at the stock entry. `#: inplace <address>` links an object whose size did not change at its stock
address. Data sections with an address on the object line stay where they are and must match the stock bytes.
`make <name>-verify` reports these binaries as differing.

The card was packed with `tools/pack_fw.sh` and only the changed files, not `make fw`: 7 files in ifs-root, 4 in
efs-system. Unpacked again, every other file equals stock (ELF load addresses aside).

## 1. Phone connects

Hops: Java `BluetoothDefaultListener.checkAudioProfile` → GCF → stack `MCtrl_BssA2dp*`/`BssAvrcp*` → `a2dp_conn*`,
`avrcp_conn*`; history `src/PSSBSSProcess/history_event.c`.

- **Config (stock):** the active `pss.cfg:322` `Bluetooth.Services` does not list A2DP or AVRCP.
  - The commented-out line above it (`:320`) is the full list with
    `A2DP_SINK,A2DP_SOURCE,AVRCP_TARGET,AVRCP_CONTROLLER,A2DP,AVRCP`.
  - `BSS_A2DP.AudioSink1` (`pss.cfg:397`), `Media1.Type = MEDIA_TYPE_BT_PLAYER` (`:424`) and `MediaRm*`
    (`:439-447`) are configured.
  - So the service is set up but not enabled.
- **AVRCP (stock):** `Media1.ControllerAutoConnect = 0` (`pss.cfg:426`). Java connects the AVRCP target itself
  after A2DP. With 1, the stack's own AVRCP connection collides with the HMI's (`BSS_GAP_ERROR_DEFAULT`) and Java
  drops A2DP (car trace diag29). Keep 0.
- **HMI:** `CBluetoothPresCtrl` in MMI3GApplication has A2DP/AVRCP connect handling. It lacks the 3G+
  `MMI3GTelephone` additions: the "lonely AVRCP" rejection with a 5 s timer, the `A2DP_UserSetting` flag and the
  `A2DP_SINK` reconnect lists. Without them, reconnect after an ignition cycle depends on the phone (see 7).
- **History:** `history_event.c` (FUN_081d7484) records every 0x23 connect except SDAP. Not a gap.
- Not read: the stack's GCF A2DP/AVRCP connect handlers (`FUN_081da514` a2dp_addEndpoint, `FUN_0820a3f4`, the
  `callAvrcp*` helpers, MCtrl `FUN_0822a14c..FUN_0822e36c`). They are on the needs-C list only if the car trace
  shows a connect failure.

## 2. Source appears

Hops: stack MediaRm resmgr `/dev/wms/player1` (`MediaRm1.DeviceName = player1`) → MME slot →
`mss_bluetooth_probe` → `_sync` → library row → MMI3GApplication media list → Java `MediaSlot`, source 11.

- **No slot (stock):** `mme_data.sql:61` has the Bluetooth slot commented out:
  `--INSERT INTO slots(path,...) VALUES('/dev/wms/player1', 1, '', 9 );`. With no slot row, MME never probes the
  device.
- **MME probe and sync:**
  - `mss_bluetooth_probe.c` accepts `strstr(path, "wms/player")` as storage type 12, confidence 80.
  - `mss_bluetooth_getcapabilities.c` returns `0x441|0x80`.
  - `mss_bluetooth_getgraphtype.c` returns `a2dp_player` (s_08202924).
  - `mss_bluetooth_sync.c` inserts one library row with `ftype = 5`.
  - These are consistent among themselves.
- **ftype 5 never makes a session (stock):** every native track-session query in the HMI filters it out:
  - `ftype != 5 and library_extra.playable = 1` (7 times)
  - `ftype!= 5 and l.msid=? ...`
  - `ftype!=5 and msid=%lld`

  These are in the generated `asm/seg0/data_09613b08.S`, `data_0962704c.S` and `data_09602c44.S`. The only
  row MME creates for Bluetooth is invisible to the session builder. 3G+ uses ftype 1 rows from `iofs-mediabt`.
  - Keep ftype 5. The filter also keeps the stream out of every browse and track list, which is wanted for a
    streaming source.
  - The fix belongs in the slot-type-9 session, which should start from the device's single row without the
    filtered query, not in the row's ftype.
- **Media list (stock):** the native builder `0x876dd64` maps slot type 9 to `+0x2c/+0x30` = 9/1. The `+0x30`
  value 1 sends the source to the DEFAULT controller (see 3).
- **Java gate (stock):**
  - `SysConstManager.java:127` reads `media.config.bt` with default `"notinstalled"`. That default forces the BT
    source off whatever the coding bit says.
  - Stock `lsd/lsd.sh` sets no `media.*` property.
  - When enabled, `SourceController.java:1017` creates `ExternalSource(..., "Bluetooth", 8)` for source 11. Not a
    gap.
- **Data screen instead of the AUX screen (stock):**
  - `MediaSlot.getContentType()` (`MediaSlot.java:106`) puts slot type 13 in the content-1 group (`case 13` at
    `:126`). Slot type 13 comes from DSI `MEDIATYPE_RCP`, which only the Bluetooth slot reports.
  - Content 1 is `DataContent`: track list, folder browser and file-info tooltip, the same screens as USB/HDD/SD.
  - The screen is chosen from the content type (`contentTypeChoice` 20030), so the number has to change.
  - Fix: move `case 13` to the content-7 group alongside 14/15. That's `AudioStreamContent`, AUX screen
    `mediaMvAuxMain` 20031: no browsing, next/previous as DSI `skip(0/1)`.
  - Everything else keyed on slot type 13 stays as it is, so Java still knows the source is Bluetooth, not AUX:
    - name text 7010 (`MediaSlot.java:235`)
    - entry types 34/15/48 (`AbstractMediaSource.java:510`, `:588`, `:618`)
    - `DataContent`/`MainDataListRow`/`I18NEntryTypeMap` row handling
  - The native alternative (report Bluetooth as `MEDIATYPE_RAW`) would make Java treat it exactly as AUX, name
    and icon included.

## 3. Source selected and play

Hops: Java `ExternalSource` → DSI → native `PlayerPresCtrlDefImpl` (`0x8798df8`) → MME `cc.c` play →
`_attachinput` → io-media `a2dp_player` → `wms_control` → `/dev/wms` devctls → stack. In parallel: audio connection
c21.

- **No native controller (stock):**
  - `PlayerPresCtrlDefImpl` picks the sub-controller from the media list entry's `+0x30`: 0/2 → DBL or Folder,
    3 → iPod, anything else → "DEFAULT controller".
  - The DEFAULT controller never calls `setDeviceIsReadyForPlayback` (`0x87afe6c`), so no track session is created
    and the playback state stays s2.
  - 3G+ has a dedicated `A2DPPlayerPresCtrl` (MMI3GMedia), which falls back to AVRCP 1.0 with a dummy folder and
    no folder skip.
  - Don't switch to the Folder/DBL controller (9/1 → 9/0 in `0x876dd64`); that brings a folder browser back in
    natively.
  - The fix is a minimal streaming controller for `+0x30` 1:
    - build the session from the slot's single ftype-5 row
    - call `setDeviceIsReadyForPlayback`
    - send play
    - no folder or track-list logic; next/previous go to the device (see 5)
- **MME graph:** `mss_bluetooth_getgraphtype` → `a2dp_player`. In io-media, the `a2dp_player` descriptor at
  `0x829bb6c` (`data_0829a8f0.S`) reuses the trackplayer graph method tables (`0x829ba68`, `d_0829ba58`). Its
  device interface `0x829bb48` has only SETDEVICE (`FUN_08051294`); all other slots are 0.
- **MME first play vs replay** (`cc.c` ~2240, `_attachinput`):
  - The first play of a device in state 5 goes to `iom_set_device(graph, t->mountpath)`.
  - A replay of the same msid (`cc->x25d8 == t->msid`) goes to `iom_attach_input(graph, play_url(...), fid)`.
    - `play_url` (`cc.c:3214`) returns the plain row path for the Bluetooth row, with no `wms:` prefix.
    - `attach_input` (`nvaudio_attach_input.cc`) only treats `wms:` URLs as Bluetooth (format 40). Any other URL
      goes to the file branch, `access()` + `nv_uni` media type, which fails with "does not exist" or "unknown
      media".
  - `graph_input_restore` (`cc.c:3242`) always uses `iom_attach_input`, so a restore after an interruption takes
    the same wrong path.
- **`a2dp_set_device`** (`src/io-media-nvidia/a2dp_set_device.c`, FUN_08051294, stock bytes):
  - It builds `url` and `name`, creates the graph, finds `wms_control` and finalizes the graph.
  - Then it runs `free(url); TRACE("wmspath set to %s", url)`. Nothing hands the path to the filter, and the trace
    prints freed memory.
  - **`MM_WMS_PATH` is never set (stock):**
    - The filter's resource-set handler `FUN_08089d40` takes `MM_WMS_PATH` (s_082a295c, the only copy of the
      string in the binary).
    - Nothing sets it: not `a2dp_set_device`, not `attach_input` (`nvaudio_attach_input.cc` strips `wms:`, runs
      `wms_bt_rate` on the path and stores it as the decoder's `next_path`), not `nVAudio_send_command`, which
      only sets `MM_WMS_NEXT`/`PREV`. Neither MME nor the HMI has the string.
    - So `wms_open` (`wms_device.c:137`) opens the empty path, fails and returns 2. The `MmStart` in
      `nv_track_open` (`nvaudio_track_open.cc:297`) then fails, and the control half of the graph never runs.
    - The "wmspath set to %s" trace right after `free(url)` shows where a `MmSetResourceValue(c->filter,
      "MM_WMS_PATH", url)` belonged.
  - The "already running" check returns 0 only when `name` equals `run.a`/`run.b`. Any other second SETDEVICE
    fails with 0x10.
- **URL buffer overflow (stock):**
  - `nv_track_prepare` (`nvaudio_track_prepare.cc`, FUN_0805eaf8) allocas `(strlen(path)+16+3)&~3`.
  - It formats `"BT@%d.16.2.%s:%s"` (s_0829abc0) into that buffer, which needs `strlen(path)+19`:
    `BT@` 3, rate 5, `.16.2.` 6, codec 3 (`PCM`/`SBC`, table `d_082c4378`), `:` 1, NUL 1.
  - It is 1-3 bytes short unless `strlen(path) % 4 == 1`.
  - The alloca block sits right under the frame pointer slot holding `t`. The overrun overwrites the low bytes of
    `t` with the path tail or the NUL, and every later `t->` access goes through a corrupted pointer, starting
    with `free(t->a.bt_path)`.
  - For `/dev/wms/player1` (16 chars) it is 3 bytes short.
  - Fix: `alloca(strlen(path) + 20)`.
- **Rate query:** `wms_bt_rate.c` (FUN_0805e828) needs devctl `0x4004051e` to report connected, then reads
  `0x400c0520` (`{valid, codec, rate}`). It makes up to 5 tries 1 s apart. The stack handles both (switch below).
  Not a gap.
- **`wms_open` check (stock):**
  - `wms_device.c:155` reads `err = wms_dcmd(..., 0x4004051f, &mode, 4) == 0;`.
  - If the devctl succeeds, it goes on to `0x514`.
  - If the devctl fails, `err` is 0 and `wms_open` returns success with `state` still unset (not 3).
  - The stack does handle `0x4004051f` (switch below), so this only bites on a stack error.
- **Stack devctl switch** `FUN_081ff080` (`MediaRm_io_devctl`, now C), decoded from the compare chain at `0x81ff0f4..0x81ff1b0`:

  | Handled | Not handled (ENOTTY via `0x81ff7b4`) |
  |---|---|
  | `0x4004051e`, `0x4004051f`, `0x40040528`, `0x4004057a`, `0x4004057b`, `0x400405c8`, `0x4008056e`, `0x400c0520`, `0x80080578`, `0xc0080579`, `0x40010564..`, `0x40040568..` | `0x50b`, `0x512`, `0x513`, `0x515..0x518` |
  | commands `0x50a`, `0x50c..0x511`, `0x514` | |

  Every devctl io-media sends during play has a case.
- **Audio connection c21 (stock):**
  - Java `ExternalSource.updateActiveMedia` → `AudioManager.establishAudio(11, 21)` → `requestConnection(21)`.
  - Content 1 (`DataContent`, what the Bluetooth slot maps to) waits for a playing state before it fades in.
  - With the DEFAULT controller no playing state ever comes, so the fade-in watchdog (`FUN_083796dc`) fails c21
    with error 6. This was seen on `endgame_0`.
  - c21 itself is fully defined for variant 2 (`eSRC_MUOUT51_BT` → `eSNK_DTCP51`, registration key 118).
  - Content 7 establishes c21 and fades it in on `updateActiveMedia`, without waiting for a playing state. So the
    Java content change alone removes the error-6 timeout. Audio still needs the native controller to start MME
    playback.

## 4. Audio

Hops: stack `a2dp_connData` → `MediaRm_WriterThread` → `/dev/wms` read → io-media BT source (`nv_bt_src_*.cc`) →
SBC decode → mixer route (`dsp_mixer_route.cc`, `nv_set_routes`) → DSP output.

- **Stack:** `BSS_A2DP.UseInternalSbcDecoder = YES` (`pss.cfg:393`) with `AudioSink1 ... STREAM, SRC_Config1`.
  The stack decodes SBC and resamples, and passes PCM unless the device reports codec 1. That matches the
  `0x400c0520` codec field.
- **AudioSinkN parse** (`FUN_081d9c6c`, the init beside `a2dp_srcDeinit`; near-miss C in `out/wip`): one 0x234-byte
  `a2dp_audioCfg` per `MaxSinkConnections`, copied 1:1 into the encoder by `FUN_082047a8`. The fields of
  `AudioSink1 = 0, 0, Sample, 3, 672, 20, 8192, 20, STREAM, SRC_Config1`:
  - `0` → f04 (device identifier, 0..15), `0` → f08 (api type, 0..1).
  - `Sample` → f0c (mux type string, must start with `Sample` or `Frame`).
  - `3` → f10 (thread prio, -3..3).
  - `672` → f14 (in buffsize), `20` → f18 (in buffers), `8192` → f1c (out buffsize), `20` → f20 (out buffers).
  - `STREAM` → outMode 1, `DIRECT` → 0 (7 bytes compared).
  - `SRC_Config1` → rates[]: up to 10 values of `BSS_A2DP.SRC_Config1_frequencies`. With no 10th field, rates[0] =
    0; a named list that is missing fails the init.
  - resample is not in the config: the encoder init zeroes it, `a2dp_audioClose` and friends set it at run time.
  - Any bad or missing field fails the whole init (5), and the profile stays down.
  - The same entry also needs a codec endpoint: `UseInternalSbcDecoder = YES` with `InternalSbcDecoderFeatures`
    (default `0xFFFF0260`), or `AdditionalDecoders` pairs (SEID, hex caps). With neither the init fails. The
    AudioSourceN twin (`FUN_081d95a4`) reads the `Encoder` keys and `MaxSourceConnections`.
- **MediaRm device** (`MediaRm_Init`, C): `DevicePath` (default `/dev/wms`) + `/` + `DeviceName`, ring index
  `StreamingDevice` (0..15, default 0). `Type` other than `MEDIA_TYPE_BT_PLAYER` makes it a writer ring. For
  `/dev/wms/player10`, `src/config/pss.cfg` sets only `MediaRm1.DeviceName = player10`; its `Type` and
  `StreamingDevice` lines say `MediaRm2`, so MediaRm1 runs on the defaults: reader ring 0. AudioSink1's device 0
  (f04) is the device nibble (bits 4-7) of the option word `MediaRm_RingEncodeFormat` builds for
  `MediaRm_RingOpen`; that it selects ring 0 is not checked.
- **Stack pipeline, run natively** (the stack's C decode and play threads, queues, ring and read path against
  mocks, branch `a2dp-test`; the resampler in `libtools.so` is a linear stand-in):
  - Pools from the sink init (`FUN_082047a8`): q0 20 × f14 (672 B, SBC in), q2 20 × f1c (8192 B, decoded),
    q4 20 × 2·f1c (16384 B, out), split/join buffers f1c. `a2dp_evMediaData` copies the payload without a length
    check, so a media MTU above 672 overruns q0. Q0 holds about 290 ms of audio at bitpool 53, and longer bursts drop
    packets.
  - SBC passthrough: the reader gets the input stream byte for byte (120 s, steady and 100-200 ms bursts).
  - PCM: decode is clean (no gaps or glitches), but playback runs up to 1% off speed. `a2dp_playThread` calls
    `a2dp_adaptBitrate` once at start with q3 empty, so even a 44.1 kHz stream is resampled. The rate then steps
    ±2 Hz per buffer while q3 is below 25% or above 74% and holds in between, clamped to ±1% of the base. Over
    600 s: 44541 Hz (-1.0%) for 140 s, 43849 Hz (+0.6%) for 100 s, then 44147 Hz with q3 creeping up again. DAC
    skew of ±300 ppm barely changes it. Upsampling makes 8196 B per 8192 B buffer, which fits the 16384 B q4.
  - Start and suspend: AVDTP START (signal 7, either side) reaches `a2dp_avdtpEvent` as 10 (`a2dp_audioOpen`),
    SUSPEND (9) as 11 (`a2dp_audioClose`), via `avdt_rxEvent`/`avdt_rej` events 15/16 and `btp_devEvent`. Run
    through the real `a2dp_avdtpEvent` with RTP packets, 25 cycles each:
    - Every suspend can lose a q4 out buffer for good. At stop `a2dp_playThread` gets 0 from `a2dp_q3Get` (`running`
      is 0) but a buffer from `a2dp_q4Get`, skips the `out && in` block and exits holding it; `a2dp_encThread` does
      the same with its separate `in`/`out`. PCM: q4 went 20 → 4 in 25 cycles (one per suspend while q3 was
      empty); SBC: 20 → 14. At 0 the play thread blocks for good and audio stays silent until PSSBSSProcess
      restarts.
    - `a2dp_audioClose` clears `c->name` (`memset 0x100`); only `a2dp_connConnect` and `a2dp_connStartAccept` set it.
      A START after a pause that did not go through StartAccept (below) calls `a2dp_audioOpen` with an empty name. `a2dp_reserve` then never matches: its loop (`e != 0; e++`) has no bound, and the table
      (`FUN_082047a8`, `calloc(count, 0xd64)` at `d_083b7084`, count at `d_083b7080`) has no terminator, so it walks
      the heap until a stray match or a fault. That fits "a later resume does not reopen it" (cards 1093-1095).
    - Who sets the name again: `a2dp_streamWrite` (FUN_081d87b4, C) runs the MMI's commands and reacts to no stack
      event, so neither the suspend (52, `BSS_A2DP_SUSPENDED`) nor the start indication (50,
      `BSS_A2DP_START_REQUEST`) reopens anything by itself. Only command 7 (`callA2dpStartAcceptCb`) reaches
      `a2dp_connStartAccept`, which copies its `audioConf` into `c->name` and then sends the START accept
      (`avdt_startRsp`); command 4 (connect) sets it through `a2dp_connConnect`. `avdt_rxStart` holds the phone's
      START until that accept, and `a2dp_audioOpen` runs on its tx confirmation, so a phone resume gets the name back
      whenever the HMI answers the request with StartAccept. A car resume does not: command 6 (`callA2dpStartCb`)
      goes to `a2dp_connStart`, which sends AVDTP START (`avdt_start`) and sets no name.
    - The semB of q0, q5 and q1 counts up (their gets run with `wait` 0); nothing waits on them, so harmless.
    - From card 1097: the play and passthrough threads put back a buffer they hold when the other get fails (and
      both when `a2dp_resample` or `a2dp_bufCopy` fails), `a2dp_audioClose` keeps `c->name`, and `a2dp_reserve`
      stops at the table count. The same 25 cycles keep all pools at 20 in both modes with the name set only
      once, and an open with an empty name fails with 15.
- **End of stream (stock):** `nvaudio_on_ptm.c` (FUN_080549a0, C) has two near-end checks:
  - `remain <= 2999` sends EOF.
  - `remain <= 249` calls `on_end`.

  Both also run for the BT graph, whose duration is 0, so `remain` is ≤ 0 from the start. A stream with no
  duration therefore ends right away unless the BT graph never reaches this path. **Check on the car (io-media
  verbose); if it fires, the duration-0 case needs a guard here.**
- **Position:** `_updatetrackposition` (`cc_queue.c:489`, FUN_081bb800) calls `iom_get_device_info` and
  `iom_get_chapter_time`. Both fail with EIO on `a2dp_player`, because its device interface has no slots after
  SETDEVICE. This is log noise every tick, and it would stop playback if MME treats the error as fatal.
- **Mixer route (stock):**
  - The HMI's own mixer graph for an entertainment connection (`updateMixerControl` `FUN_087e86c4` in
    `src/MMI3GApplication/mme/CAudioManagementPresCtrl.cc`, variant ≠ 3) holds input 3 on `DSPOUT_TDM1_51_SAD`.
  - It calls `CMixerControl::connect` (stop: `disconnect`, in C) and `CPAMEngineering`'s connection
    started/stopped (in C). `connect` returns 0 untouched for inputs above 4; otherwise it detaches the output's old
    graph, attaches and starts the new one, and returns 1 on any failure.
  - The stock route rule gives the decoder (input 7) the output only while that graph is stopped.
  - `nv_set_routes`, `dsp_mixer_route.cc` and `dsp_amixer_route.cc` (`FUN_08146f60`) are in C/C++.
- **BT demux** `FUN_080f5400`: in C++ (`src/io-media-nvidia/nv_bt_src_parse.cc`).
  - It parses `BT@<rate>.<bits>.<channels>.<PCM|SBC>:<file>`. That's the shape `nv_track_prepare` builds with
    `"BT@%d.16.2.%s:%s"`, so the two sides agree.
  - PCM gives format 31 and SBC 36. Anything else returns `0x8000000a`. Not a gap.
- **io-media path for a BT track** (survey 2026-11-28, from the code; C = in C/C++, asm = still asm):
  - Prepare: `nv_track_prepare` (C) builds the URL and calls the audio player `FileAudio` (vtable 0x82a96a4):
    create `FUN_080ced40`, ctor `FUN_080cb400`, Open `FUN_080cc7c0`, SetConf `FUN_080ccda0`, Configure
    `FUN_080ccee0`, GetInfo `FUN_080cd400`, PlayStart `FUN_080cd5e0`, PlayStop `FUN_080cd840`, SetSpeed
    `FUN_080cda00` (MME's play is `set_speed(1.0)`), SetPosition `FUN_080ce340`. All but Configure and PlayStart
    are C++ (`nv_file_audio_*.cc`); Configure and PlayStart are parked
    (`src/io-media-nvidia/park/file_audio_*.cc`, the logic is complete). Its sink side (`nv_enc_sink*.cc`) and the
    slot forwarders (`nv_dev_slot.cc`, `nv_enc.cc`) are C.
  - Source: Configure → `nv_sdev_create(40)` → `CDemuxBts` create/ctor/open/parse (C). The pool is 320 buffers of
    64 KB (21 MB). PlayStart sends the demux a start command; `nv_src_process` (C) runs it through
    `FUN_080f79a0` (asm, parked) and reads only while `state == 1`.
  - Read loop: `nv_bt_src_read` (C) takes a buffer with `CBuffersFixed::get` (`FUN_08106bc0`, C) and blocks in
    `fread(buf, 1, 0x10000)` until 64 KB arrive (0.37 s of PCM, about 1.6 s of SBC at bitpool 53). Then it calls
    `FileAudio`'s deliver (`FUN_080ceb00`, C). The first buffer creates the decoder by format: LPCM create
    `FUN_080d85c0` and C1 `FUN_080d81a0` (C++), LPCM start `FUN_080d82e0` (asm, parked); SBC create `FUN_080dc420`
    (C++), SBC C1 and start `FUN_0818f520` (C); both go through `fp_base_configure` `FUN_080df700` (asm, parked).
  - How a decoder gets its sink (`p->sink`, the `CNvDspDecoderInstance` at `+0x7a8`), from the code:
    - Deliver runs, while `started == 0`, `nv_dev_open` then `nv_enc_start`. That creates the decoder for the
      format (31 LPCM, 36 SBC) and calls its Open (vtable slot 9, `FUN_0818ee00`, shared, asm), then its start
      (slot 5). `started = 1` only when both succeed; a failure logs "*** FileAudio: Failed to get audio conf!" or
      "... Failed to configure audio!", releases a decoder whose Open failed, and the next buffer tries again.
    - Open: `nv_adec_open` opens the DSP decoder handle. An empty codec tag (`+0x7a0`) returns 0 with no sink (not
      the case here: the tags are "PCM" and "SBCDEC"). Then it boots the DSP ("*** Unable to boot DSP"), makes
      the instance with `new (nothrow)` (fails with "*** Unable to instantiate decoder instance", 0x80000010),
      stores it as the sink, copies the mode block to it, and loads the codec by tag ("*** Unable to load codec").
      Loading fails when the DSP can't load a codec of that name, and also when it can't attach the codec to
      the DSP avsync ("Failed to attach dsp codec to dsp avsync"). After a load failure the sink is already set,
      but Open returns the error and the decoder is released.
    - Open in C++ (`park/nvdec_base_open.cc`, parked on scheduling): the codec load is the instance's vtable slot 2
      with (tag, mode block word 3 at `+0x168`, Open's cfg). Open sets no ring size and passes SBC no rate, channels
      or bitpool. The mode-block copy (SetInfo) always returns 0, so "Unable to set audio conf" cannot fire. An Open
      with a sink still attached logs "*** Trying to open codec without closing!", then stops, closes and deletes
      the old instance and goes on; it does not fail.
    - So data only reaches `lpcmdec_data` / `media_e_data` after Open and start succeeded, and then the sink is
      set. A null sink there means the decoder was closed (Close clears it) with blocks still queued. Every Open
      or start failure prints a level-1 line first, so a car log without those lines rules them out.
    - `dsp_codec_id` knows "PCM" (12) but not "SBCDEC" (24, the unknown id). That id only goes to the DSP usage
      accounting; the DSP loads the codec by its name.
  - What the start sends (slot 5):
    - Conf path for `BT@44100.16.2.<PCM|SBC>`, all C, same for PCM and SBC but the codec word:
      - CDemuxBts (`nv_bt_src_parse`): +0x98 codec (31 PCM, 36 SBC), +0x9c channels 2, +0xa0 bits 16, +0xa4
        rate 44100.
      - FileAudio Configure fills its 94-byte conf with the default (`FUN_080e0280`): all 0 but +0x0c channels 2,
        +0x10 rate 48000, +0x14 bits 16. `nv_demux_conf` (`FUN_08105c20`) calls the source's slot 16, CDemuxBts
        get_info `FUN_080f5ce0`: +0x00 = codec, +0x08 = 0, +0x0c = channels, +0x10 = rate, +0x14 = bits, +0x38 = 1.
        +0x04 (dual) and +0x48 (sample format) stay 0, +0x44 stays 0.
      - `nv_enc_start` (`FUN_080e0620`) picks the decoder by +0x00 and passes the same pointer to its start
        (slot 5); LPCM's `FUN_080d82e0` and `FUN_0818f520` pass it on unchanged. No copy before
        `fp_base_configure`, which copies all 94 bytes to the decoder (+0xe0) at its end.
    - Both run `fp_base_configure` (`FUN_080df700`) on that conf. It fails with 0x8000000a when the assigned mode
      (`+0x15c`) is above 3 or mode2 (`+0x160`) above 2, and with 0x80000024 when the sample format is above 2.
      It returns the error of the DSP decoder handle's query (vtable slot 2) on {sync, ok, format, dual, bits,
      channels, rate} (decoder +0x140): bits from conf +0x14, channels from +0x0c, rate from +0x10. The order is
      io-media's own: its PCM blocks take bytes per sample as that first field >> 3. For BT that is
      {0, ?, 0, 0, 16, 2, 44100}; `ok` is only set in mode 3.
    - The clamp to 2 (modes 0 and 1) is on the channels word (conf +0x0c), never the rate. After the query, more
      than two channels takes the multichannel branch of the output, mixer and clock blocks; BT takes stereo.
    - LPCM then sends the codec a 44-byte config through the sink (`dsp_codec_configure`, slot 4): +0 = conf
      +0x38, +8 = rate, +12 = channels (short), +14 = bits (short), +16 = conf +0x44 (short). For BT that is
      +0 = 1, +8 = 44100, +12 = 2, +14 = 16, +16 = 0. CD-DA, the working PCM path, differs only in +0 and +16:
      its get_ainfo (`FUN_080f3fe0`) writes conf +0x38 = 0 and +0x44 = flags & 1 (plus +0x08 = 1411200).
      The other bytes are stack garbage. It fails with
      0x8000000a, and the decoder never starts, when the codec isn't loaded, when its config size isn't 44 (traced
      as a size mismatch) or when the DSP write fails.
    - SBC's start is the plain `fp_base_configure`: no codec config goes to the DSP, so the SBC codec gets no rate,
      channel or bitpool from io-media.
  - Decoder: `nv_enc_write` → CMedia push (C) → worker step `FUN_080e1300` (C) → `lpcmdec_data` /
    `media_e_data` (C) → `CNvDspDecoderInstance::Send` (C) → `dsp_send_data` `FUN_08146320` and ring write
    `FUN_081461e0` (C, `dsp_ti_send.cc`, `dsp_ti_ring_write.cc`) into the DSP's input ring.
  - PTM: the avsync clock's IEventPtm (C) → `FileAudio` thunk → graph `nv_dev_on_ptm` → `nvaudio_on_ptm` (all C).
    The first call only sets PTM_SEEN; only later calls store `pos.ptm`, the value "Playspeed set to %d at PTM
    %lld" prints. So "PTM 0" means at most one PTM event, or only events with PTS 0.
  - What the code shows:
    - `nv_bt_src_read` sets every buffer's time (`+0x14`) to 0, overwriting the invalid time
      (`0x8000000000000000`) the pool's get puts there. For PCM, `lpcmdec_data` turns that into a valid PTS 0 on
      every block it sends to the DSP. The clock can then only report PTM 0, and all blocks after the first look
      late. CDDA computes a 90 kHz PTS from the byte position instead. SBC (`media_e_data`) always sends "no PTS",
      so this explains the PCM case only.
    - Both decoders return 0 and drop the data without a log when no DSP decoder instance is attached
      (`if (!p->sink) return 0;`).
    - The 21 MB pool lets the demux run about 2 minutes of PCM ahead of a stalled decoder. A reader REPLY-blocked on
      PSSBSSProcess therefore does not show that the decoder is consuming.
    - `a2dp_dbg bt read` (main's `nv_bt_src_read`) shows whether 64 KB reads complete on the car.
  - DSP send (`dsp_send_data`, ring write, from the C++):
    - One call writes the whole block as packets: with `valid`, a type-2 packet {PTS low 32 bits, bytes sent so
      far including this block}; then type 1 {len, data}; then type 6 {MD5 of the data}. Without `valid` no
      timestamp packet goes to the DSP at all (SBC, and PCM on main since `8ee1e1bfa`).
    - The first send after the codec reset (`x98` flag) first sends codec command `0x800b | type` (a = b = 0),
      result ignored, no reply waited for.
    - The DSP only sees the data when the write pointer is published: at the end of the send, or when the ring is
      full. A full ring (`size - used - 4 == 0`) blocks: publish, `poll` the codec fd for `ci->x24` µs (7 ms
      for `pcm`, 156 ms for `sbcdec`), recheck, forever. Nothing is dropped and nothing times out: a DSP that
      never reads (decoder not started or not configured) parks the media worker thread in the ring write.
    - It never checks the codec state or whether it was configured. The only failure is the watch closing
      during a wait: the ring write then returns without advancing the position, the send writes the rest over
      it and still returns 0. `dsp_send_data` always returns 0, so "send failed" never logs;
      `CNvDspDecoderInstance::Send` fails (`0x8000000a`) only with no codec instance (`x4 == 0`).
    - A 64 KB block is larger than the ring if the DSP's init reply gave a smaller size (`min(a, b)`, not
      known statically). The ring write then publishes a partial type-1 packet and waits. A DSP that waits for
      whole packets would deadlock with it: the DSP waits for the rest, the writer for space.
    - That size is set by the codec init (`FUN_08145f40`, parked C in `dsp_ti_codec_init.cc`): command 0x4000/2
      with the caller's config word, then ring size = `min(a, b)` of the two reply words. The ring masks
      (`size / 4 - 1`, `size - 1`) only work for a power of two. The ring sits at DSP address `ch + 32`, and
      command 0x4000/29 with the channel follows the attach.
  - Starting a BT track (`FileAudio`, from the C++):
    - Ctor (`nv_file_audio_ctor.cc`): `running = 0`, `pts = MAX`, `speed = 1.0`; `start`, `saved`, `sink`,
      `started` and `next_arg` are left uninitialized. It registers "FileAudio#%p" with the profiler and creates
      the avsync clock (`FUN_08179f40`) without setting a rate; Configure later sets `speed = saved = 0` and rate 0.0.
    - Configure (not running): opens the demux, resets the audio conf and asks the demux for it (0x80000018 if
      channels or rate is 0). If that returns 0 it starts the decoder (`enc.Start(conf)`, `started = 1`); a positive
      result leaves the decoder to the first delivered buffer. Then `start = 0`, `pts = MAX`, `speed = saved = 0`,
      demux speed 1.0 and **clock rate 0.0**.
    - PlayStart: PlayStop, then clock `Start(start, 9000)` (preroll, 0.1 s if 90 kHz), then the demux start command.
      It waits for neither: no rate change, no wait for data, the decoder or a PTM. On a demux failure it logs
      "Failed to start demux" and returns the error with the clock already started; else `running = 1`.
    - SetSpeed(s): equal speed → 0; `speed == 0 && s == saved` → resume (`SetRate(s)`); `s == 0` → pause
      (`saved = speed`, `SetRate(0)`); not running → 1; |s| < 1 → 1. Anything else is a trick-play restart that
      needs the demux info to say seekable: stop clock, demux and decoder, seek, `Start(start, 0)`, `SetRate(s)`,
      demux speed and start. Nothing here waits either.
    - **PLAYING with PTM 0**: after Configure, `speed = saved = 0`, so MME's `set_speed(1.0)` takes none of the
      quick paths. It gets to the info check, and `CDemuxBts`'s info (`FUN_080f5ca0`) returns duration 0, not
      seekable, so SetSpeed returns 1 without touching the clock. The clock keeps rate 0.0 from Configure: it never
      advances, and PTM stays 0 whatever the demux and DSP do. The 1 is not an error (`NV_FAILED` is `< 0`). A fix
      on `main` would be a `SetRate(s)` on that path when not seekable, or Configure leaving the rate at 1.0 for BT.
    - SetPosition needs seekable and `0 <= pos < duration`, else returns 1; `CDemuxBts` seek (slot 13) returns
      `0x8000000a`, so seeking a BT track is a no-op.
  - The avsync clock (`FUN_08179f40`'s class, from the C++ of 0x80b2xxx and 0x8179xxx; units are 90 kHz ticks):
    - `Time() = base + (now - t0) * rate`, `now` the system clock. `Start(t, preroll)` sets `base = t - preroll`
      and `t0 = now`; `SetRate` first folds the elapsed time into `base` at the old rate, then sets the new one.
    - The 9000 is a preroll of 0.1 s: after `Start(0, 9000)` Time is -9000. At rate 0.0 it stays there; once
      `SetRate(1.0)` runs it rises in real time and passes 0 after 0.1 s.
    - PTM events come from the clock thread, not from the DSP or the data: every 22500 ticks (0.25 s) while
      started (the ctor and Stop set a flag, Start clears it) it sends `Time()` to every attached listener, at
      any rate. The first comes right after Start and only sets PTM_SEEN; `nvaudio_on_ptm` turns negative values
      into 0, so at rate 0.0 every event reads 0.
    - The `SetRate(speed)` fix on main is enough for the clock: SetRate sets the rate before it calls the DSP
      avsync (`0x8000000a` without one, ignored). PTM then advances even with no audio. If it still reads 0, SetSpeed
      never got that far: `running` is 0 (PlayStart failed), or the graph drops the events (`a.flags & 0x60` in
      `nv_dev_on_ptm`).

## 5. Transport control

Hops: MMI / steering wheel → DSI → native controller → MME `_msgcmd` / `_msgnext` / `_msgprev` → io-media
`FUN_08089d40` → `wms_dcmd` → stack switch → AVRCP passthrough.

- **Next/previous (stock):**
  - `_msgnext` (`cc.c:1773`) and `_msgprev` (`cc.c:1822`) walk the MME track session (`trk_fid_next`).
  - The BT session holds one row (once 2 is fixed), so both end in "No more files to play", send event 5 and call
    `play_stop`.
  - Only `_msgcmd` (`cc.c:1329`, the button path) reaches `iom_send_command`.
  - 3G+ handles this in `A2DPPlayerPresCtrl` by sending AVRCP next/prev instead of moving through the session.
- **io-media command map:** `FUN_08089d40` maps:
  - `MM_WMS_NEXT` → `0x50e` (FUN_08088de0)
  - `PREV` → `0x50f`
  - `SCAN_FWD` → `0x510`
  - `SCAN_RWD` → `0x511`
  - `NEXT_GROUP` → `0x517` (FUN_08088e60)
  - `PREV_GROUP` → `0x518` (FUN_08088ea0)
  - Equalizer/Repeat/Shuffle/Scan → `FUN_08088d20`

  The stack has no case for `0x517`/`0x518`, so group skip fails with ENOTTY. That's harmless for AVRCP 1.0 phones.
- **Pause/resume:** `wms_pause` (`wms_device.c`) sends `0x50c` only if `connected == 1`. Play and resume use
  `0x514`. Both have stack cases. Not a gap.
- **MME button commands:** `nVAudio_send_command` (`nvaudio_send_command.c`) accepts only cmd 0 (`MM_WMS_NEXT`) and
  1 (`MM_WMS_PREV`). Anything else returns 0x30, so pause, FF and REW can't go through `iom_send_command` on this
  graph.
- **Phone-side changes:**
  - The `wms_poller` thread (`wms_poller.c`, FUN_0808a020) dispatches the `HBWMS_STATE_CHANGE_*` bits.
  - `a2dp_status_thread.c` maps the filter status to graph state.
  - When that state becomes playing, it calls `FUN_08059164`. That function is `nv_track_open`
    (`nvaudio_track_open.cc`), not a graph stop: `a2dp_status_thread.c:65` still declares it as `graph_stop`.
    So a play pressed on the phone starts the decoder.
  - **Dead branch (stock):** the restart on "stopped" (`a2dp_status_thread.c:116-125`) sits inside
    `state != c->state` with `state == 1` and tests `c->state == 1`, which can never be true there. A track that
    ends on the phone side is never reopened from `run.next`.

## 6. Track info

Hops: AVRCP element attributes → stack devctls `0x40010564..67`, `0x40040568/69` → `wms_metadata.c` → io-media
metadata event → MME `handle_iom_ev_metadata` → DSI → Java.

- io-media `wms_metadata.c:118-128` reads all six fields. The stack switch has range cases for `0x40010564..` and
  `0x40040568..`. Consistent.
- **Only the first track's metadata gets through (stock):**
  - `handle_iom_ev_metadata` (`cc.c:171`) runs only if `(cc->trk.flags & 0x100) || cc->trk.md_synced != 1`.
  - It also needs `ti->fid == cc->curfid`.
  - After the first update `md_synced` is 1, and the BT fid never changes, so later track changes are dropped.
  - 3G+ pushes track changes through `iofs-mediabt` as new rows.
- **MME to HMI:**
  - `updatenowplaying_metadata` (`updatenowplaying.c:251`) writes title, artist, album, genre and track number
    into MME's `nowplaying` table.
  - It then sends notification 0x29.
  - The native HMI reads `nowplaying` in several queries, none of them filtered by ftype. Examples: `select fid,
    filename, title, tracknum, album, artist, ... from nowplaying limit 1`, and the join with `library` on fid.
  - So the data reaches the HMI's database layer.
  - 0x29 is `EVENT_METADATA_AVAILABLE`: the event-name switch `FUN_08f9c55c` maps case 41 to it.
  - The zone event worker `CGMmeZoneEventWorker::processMsg` (`FUN_08400c8c`, `mme/CGMmeZoneEventWorker.cc`)
    forwards 41 (with 5, 12, 16, 21, 45) and 42-44 through identical generic bodies: `FUN_083ffba0` builds a
    `CGMmeZoneNotifyEvent`, `FUN_083fffd8` posts it to the zone DevCtrl, `FUN_083ffdf0` frees it.
  - Receiver (static trace, not run on the car): 0x29 never goes to Java directly. It marks the table
    `mmetemp.nowplaying` changed.
    1. `FUN_083fffd8` posts a `CGMmeZoneNotifyEvent` (vtable `0x9503150`) to the worker's owner, MmeDevCtrl
       (vtable `0x9501d38`; worker thread started in `0x83f0284`).
    2. Its `+20` interface, slot 2, thunks to `FUN_083efb7c` ("Zone[%s]: NotifyEvent type=%s"):
       - Types 1000 and 1001 have their own arms.
       - Every other type is forwarded to the sub-objects `+0xb0` (`0x83fa7c8`), `+0x504` (`0x83f56a8`), `+0x5ac`
         (`0x83f41d8`) and `+0x718` (`0x83f0664`).
       - It also goes to `+0x9c` (`FUN_083ffa74`), but only while the DevCtrl state at `+0x818` is 2 or 3.
    3. `FUN_083ffa74`, case 41, appends `mmetemp.nowplaying` (`0x9d76a5c`, set by `0x8f74e84` from
       `s_09933918`) to a changed-tables list. `FUN_08f95828(this+12, list)` then broadcasts the change.
       `0x83fa7c8` is `CGMmePlaybackImpl::notifyEvent` (`mme/CGMmePlaybackImpl.cc`). Its case 41,
       `processMetadataAvailable`, only calls `doSetAutoPause(!autoPause)` and sends PlayEvent 5 with the FSM's
       device and played file ids to the zone's playback interface; it touches no metadata.
    4. The readers aren't listeners. They register `mmetemp.nowplaying` as a dependency of their `nowplaying`
       query, so the change re-runs the live queries through the DMS layer:
       - `CPMMEPlayerFolderCtrl::selectDetailInfo` `0x87bcb04`
       - `CPMMEDirectedSyncCtrl` detail-info transaction `0x87ce488` ("$DSSelectTrackDetailsFromNowplaying")
       - `0x87c4e2c` doesn't use the name.
  - **No live query during Bluetooth playback (stock):**
    - `requestSetActiveMedia` sends slot type 9 to `CPMediaPlayerDefaultCtrl` (`mme/CPMediaPlayerDefaultCtrl.cc`,
      C++).
    - Its `requestTrackInfo` answers at once with an empty `CPMediaTrackInfo(id)`, and `requestPlaylist` with an
      empty `CPlaylist`. `setMedium` sends only the slot type, browse state and source key.
    - It never queries the DMS.
    - Only two methods open a dependent query on `mmetemp.nowplaying`, and neither runs for slot type 9:
      - `CPMMEPlayerFolderCtrl::requestDetailInfo` `0x87bcbf8` → `selectDetailInfo` `0x87bcb04`, reached only
        through the folder controller's vtables
      - `CPMMEDirectedSyncCtrl::requestDetailInfo` `0x8793fa4` → `0x87ce488`, reached only from
        `CPCDCPlayerPresCtrl::requestDetailInfo` `0x879b078` (CDC)
  - **Fix:** the streaming controller's `requestTrackInfo` does what `selectDetailInfo` does:
    1. Call `mDMSFacade` vtable slot 2 (`CHBDmsSqlClientFacade::selectQuery` `0x8f5c440`,
       `hb/CHBDmsSqlClientFacade.cc`; it returns the new view's interface) with:
       - listener `this+4`
       - the `select fid, filename, title, tracknum, album, artist, genre, composer, ... from nowplaying` query
       - a deps list holding `mmetemp.nowplaying` (`0x9d76a5c`)
    2. Keep the returned cookie.
    3. Answer `responseTrackInfo` from the result callback.

    Unconfirmed: whether the facade re-runs a query when a table in its deps list changes. If it doesn't,
    re-issue the query on 0x29.
  - **State gate:** `+0x818` is the zone readyState, set by `FUN_083f0380` on notification `0xc0000001` with the
    names from `FUN_08f75968`. The `+0x9c` path needs state 2 or 3 (OPERATIONAL or LIMITED), so it's open whenever
    MME runs normally. Not a gap.
- **No track fields on the AUX screen (stock):**
  - `mediaMvAuxMain` is a 6-row `MultilineLabelWidget` with the fixed text 27193 ("External audio source is
    selected.").
  - Content 7 needs a Java change that binds a label to the current track's title and artist, for source 11 only.
  - `ipodTitleLabel` (20126) is registered and unused, and can carry it.
  - The data should come from what the HMI serves for the active entry (`nowplaying`). The earlier `BtAux` read a
    side file instead (`/tmp/btmeta`, filled by polling the devctls).
- **Instrument cluster:** `CombiHandler.updateTitleLines` (`CombiHandler.java:122`) uses `trackNameLabel` for
  every content type except 1 and 4, so also for 7. Filling `trackNameLabel` for source 11 shows the track there
  with no further change.

## 7. Interruptions

- **Replay/restore:** after a call, a source switch or a pause long enough to stop the graph, MME takes the
  `iom_attach_input` path (`_attachinput` replay, `graph_input_restore`); see 3. Bluetooth playback comes back
  only if the graph is destroyed and SETDEVICE runs again.
- **Disconnect:** the status thread never stops the graph; its only graph call is `nv_track_open`. Whether MME gets
  a device-removed event to clear `cc->x25d8` is open: it depends on the stack removing the `/dev/wms/player1`
  node and MME's mediastore removal, not on io-media.
- **Ignition cycle:** with no `A2DP_SINK` reconnect list in `CBluetoothPresCtrl`, A2DP comes back only if the phone
  reconnects it.
- HFP preemption was not traced.

## Fix order the gaps imply

1. Config: enable A2DP/AVRCP in `Bluetooth.Services`, add the `/dev/wms/player1` slot to `mme_data.sql`, and set
   `-Dmedia.config.bt=installed` in `lsd.sh`.
2. Java: slot type 13 → content 7 in `MediaSlot.getContentType()` (AUX screen, immediate c21 fade-in); a track
   label on that screen for source 11, plus `trackNameLabel` for the instrument cluster.
3. Native streaming controller for slot type 9: builds the session from the single ftype-5 row (ftype stays 5),
   marks the device ready and plays, with no folder logic; pushes `nowplaying` changes to Java.
4. MME: route replay/restore of storage type 12 through `iom_set_device`; send next/prev on storage type 12 to
   `iom_send_command`; let metadata through for a fid that doesn't change; skip position polling for
   `a2dp_player`.
5. io-media: set `MM_WMS_PATH` in `a2dp_set_device`; fix the URL alloca; fix the dead restart branch in
   `a2dp_status_thread`; guard `nvaudio_on_ptm` for duration 0; change the route rule.

## Binaries and libraries on the path

Checked 2026-11-26 against `layout/*.cobjects` and `src/*/asm`. Imports were resolved from each binary's dynamic
symbols.

| Piece | Role here | Source state |
|---|---|---|
| `PSSBSSProcess` | stack: A2DP, AVDTP, AVRCP, AVCTP, MediaRm `/dev/wms`, MCtrl | part asm, see below |
| `libscp_core.so` | `ConfigMgr_*` (reads `pss.cfg`), `GCFMsgMgr`, `CDispatcher`, `SysCallMgr`, `MsgQueue`, `IPC_Com_*` (GCF to the HMI) | **no source**: no `src/` directory, not in `PLAN.md`; Ghidra export only (`out/ghidra/libscp_core.so.c`) |
| `libtools.so` | `StarRec_SRC_Write_*` (the sink's sample rate converter, `SRC_Config1`), `StarRec_LL_*`, `StarRec_DynArray_*`, charset codecs | **no source**, same as above (`libtools.so.c`) |
| `libpal_core.so`, `libpal_bt.so`, `libpal_audio.so`, `libpal_nad_ctrl.so`, `libparsercreator.so` | platform layer, HCI transport, GCF structs | C, finished |
| `mme-becker` | slot, mediastore, track session, play | MME code C; statically linked, no Harman library |
| `io-media-nvidia` | `a2dp_player` graph, `wms_control`, BT source, decoder, routes | part asm, see below |
| `libaoi.so.1` | io-media addon lookup | C, finished |
| `libmmedia.so.1` | io-media filter API | QNX's own (`HOST=ccbuild`), out of scope |
| `MMI3GApplication` | media list, controllers, DMS, audio management, `CBluetoothPresCtrl` | part asm, see below |
| `lsd.jxe` | Java HMI | source (`src/lsd`, `src/lsd-harman`) |
| `pss.cfg`, `mme_data.sql`, `lsd.sh` | fix 1 | **not in the repo**, see below |

- **Config files:** `pss.cfg` is in the `sss/general` package, `mme_data.sql` and `lsd.sh` in efs-system. None is
  checked in, and no component produces them.
- **`make fw`:** `tools/pack_fw.sh` stages only component outputs into ifs-root and efs-system, and copies
  `metainfo2.txt`, `MU9307` and `MU9308`. So fix 1 and fix 2 have no route into the card yet:
  - `lsd.jxe` is built by `tools/lsd.py`, not by a component with a `.fw` target.
  - The `sss` package isn't copied at all.
- **`libscp_core.so` and `libtools.so`:** no fix in the list changes them. They matter only if a fix has to change
  config parsing, the GCF transport or the sample rate converter.

## Needs C

Every function named in sections 1-7 is C/C++, except the ones in the tables below. The lists come from a
call-graph walk (pool words, `bsr`, `bsrf`) from the path's C functions into `src/<binary>/asm`. Virtual calls and
tables in data aren't followed, so C++ code can hide more.

**PSSBSSProcess:** no asm function is reachable from the A2DP, AVDTP, AVRCP, AVCTP, MediaRm, MCtrl and SBC C
objects any more. `btport_*`/`btpc_*` are
the RFCOMM serial port used by `btser`/`crdser`, not by A2DP, so the RFCOMM link, DLC and channel code under them is
left out. Names are from the strings each one uses.

| Address | What | Matters for |
|---|---|---|
| `0820a3f4` | `avrcp_connAvctpEvent`: C now | 5, 6: AVRCP responses and notifications |
| `081ccab0` | A2DP GCF callback (`BSS_A2DP_OK`/`ERROR`): C now (`a2dp_ioCallback.c`) | 1 |
| `081f7f48` | `sdp_parse` under `btp_svcFound` and `avctp_sdpResult`: C now | 1 |
| `0821b9a8` | `avct_chEvent` under `avct_smEvent`: C now | 5 |
| `08222d38`, `0821c150`, `0821e1a8`, `0821daf8` | `avdt_chSendFrag` under `avdt_chSend` (C now), `avdt_sepAdd` (C now), `avdt_rxEvent`, the signalling receive switch under `avdt_connEvent` (C now, like `avdt_rxParse`), and `avdt_rxConfig`, its SET_CONFIGURATION/RECONFIGURE parser (C now) | 1, 4 |
| `08208ce0` | `a2dp_avdtpEvent`, the AVDTP event switch with the sink media-data case ("%d packets dropped"): C now | 4 |
| `08205b5c`, `082075b8`, `082055b8` | `a2dp_audioOpen` and `a2dp_audioClose`, audio/media stream device open and close, and `a2dp_adaptBitrate`: C now | 4 |
| `08215c2c`, `0821893c` | `sbc_decode` and `sbc_encode`, the two 10 KB SBC kernels (both C; the bit allocation `sbc_bitAlloc`, `sbc_bitAllocStereo` they share, the header packer `sbc_packHeader` and the quantize/packer `sbc_packSamples` are C); the sink and source SBC threads `08208330`, `082084f8` are C (`a2dp_sbcDecThread`, `a2dp_sbcEncThread`) | 4 |
| `08220100` | `avctp_vendorCmd`: C now, like `avctp_kick`, `avctp_vendorRsp`, `avctp_chanEvent`, `avrc_sdpAdd` | 5 |
| `081cd324` | `AVRCP_GcfInit`: C now | 1 |
| `0822f5a8` | `MediaRm_RingEncodeFormat`, called from `a2dp_audioOpen`: C now | 4 |
| `08213c64`, `08214490`, `08214850`, `08214dec`, `0821c4c0` | AVDTP/btp below `btp_open` and `a2dp_connRegister`: C now (`avdtp_register`, `btp_txStart`, `btp_svcFound`, `btp_devEvent`, `avdt_setConfigRsp` in `avdt_sep.c`) | 1 |

The stack core these C functions call into (`bt_l2*`, `bt_hci*`, `bt_lnk*`, `sdp*`) still has asm below it; its
parked functions are in `PSSBSSProcess.md`.

**io-media-nvidia**

| Address | What | Matters for |
|---|---|---|
| `080f5d20` | BT source read ("Bluetooth device has stopped streaming"): C++ now (`nv_bt_src_read.cc`) | 4 |
| `080f4d40`, `080f5060`, `080f6be0`-`080f73a0` | `CDemuxBts` C2/C1 ctors and the `CDemuxBase` ctors and dtors: C++ now (`nv_bt_src_ctor.cc`, `nv_demux_base.cc`); the factory `080f62a0`, the sink setter and the thunks are C++ | 4 |
| `080f6400`, `080f67e0` | `CDemuxBts` D1/D0: C++ now (`nv_bt_src_dtor.cc`) | 4 |
| `080dc1a0`, `080dc2a0` | `SbcDecoder` (`CMediaAudioSbcDsp`) C2 and C1 constructors: C++ now (`nv_sbc_dsp_ctor.cc`) | 4, only for codec 1 |
| `0805b6d0`, `08058e10` | `nvAudio_stop` and the ripper start that disables the routes, called from `nv_track_open`: C++ now (`nvaudio_stop.cc`, `nvaudio_track_rip.cc`) | 3, 7 |
| `0807b580` | io-media event queue ("Too many held events"): C now (`event_post` in `read_ocb.c`) | 5, 6 |
| `081596e0` | `nvDspSendMessage` under `dsp_amixer_route`: C++ now | 4 |

The DSP and mixer classes under the path's C++ are asm.

**mme-becker**

| Address | What | Matters for |
|---|---|---|
| `081a9200` | `trk_getfid`: C now (`trk_info.c`) | 3, 5: reads the track session |
| `081c5ae0` | `updatenowplaying_find_current_fid`: C now (`mediacopier_metadata.c`) | 6 |

Everything else reachable from `cc*.c`, `trk*.c`, `mss_bluetooth_*.c` and `updatenowplaying.c` is a vendor library
that stays asm (qdb printf, regex, slog, libgcc).

**MMI3GApplication**

| Address | What | Matters for |
|---|---|---|
| `087aef38`, `087afb1c`, `087aea38`, `087b0a34`, `087b0bb4` | `CPMMETracksessionManager`: create session, medium established, playback state, change active medium: C++ now (`mme/CPMMETracksessionManager.cc`) | 3: fix 3 needs C here if the ftype filter can't be bypassed from the controller |
| `083f7194` | `CGMmePlaybackImpl::processErrorEvent`: C++ now (`mme/CGMmePlaybackImpl.cc`) | 6 |
| `0840380c`, `08403a10`, `084055dc` | `CGMmePlaybackMainFSM::devFileEnd`, `devTimePos`, `devListEnd`: C++ now (`mme/CGMmePlaybackImpl.cc`) | 3, 4 |
| `083796dc`, `0836f564`, `0837627c` | `CAudioMixer::missingFadeInDetectionStart`, `CAmpLC::startMissingFadeInTimer` and the connection name table: C++ now (`audio/CAudioMixer.cc`) | 3: read only |
| `087ed8c4` | `CMixerControl::connect`, the graph attach under `updateMixerControl`: C++ now (`mme/CAudioManagementPresCtrl.cc`) | 4 |
| `08f74e84` | DMS table name setup (`mmetemp.nowplaying`): C++ now (`mme/CGMmeTableNames.cc`) | 6: read only |
| `083f56a8`, `083f41d8` | `CGMmeExploreImpl::notifyEvent` (`+0x504`: browse events) and `CGMmeDvdImpl::notifyEvent` (`+0x5ac`: DVD events), the `CGMmeDevCtrl` notify handlers: C++ now (`mme/CGMmeExploreImpl.cc`, `mme/CGMmeDvdImpl.cc`) | 6: read only |
| `087c4e2c`, `087c4da4` | `CPAudiMMEQueryCatalog`, the media player's DMS statement set: the constructor registers the SQL text of 240 named statements (`$getNowPlaying` reads only the msid mounted at `/fs/cd0`) and runs no query, `getQuery` copies a statement's parts out by name: C++ now (`mme/CPAudiMMEQueryCatalog.cc`) | 6: read only |
| `CBluetoothPresCtrl` helpers | reconnect list / A2DP user setting: `CBTReconnect`, `CReconnectListHandler`, `CBTPersistenceData`, `CBTCarInfoNotificationHandler`, `CBluetoothPrioManagementImpl`, `CBluetoothPrioListHandler`, `CBthsCradle`, the service class names (`bt/CBTDeviceList.cc`) and the IRC Bluetooth notifiers (`irc/IIrcNewLogEntry.cc`) are C++ now (`bt/`), parked functions in `MMI3GApplication.md` | 7, only if needed |

The direct callees of `CGMmePlaybackImpl`, `CGMmeZoneEventWorker`, `CGMmeDevCtrl` and `CPMMETracksessionManager` are
C++ too, and so are the `CGMmePlaybackIf` setters, the FSM state helpers and triggers, the Dms helpers and the
`CMmeApi` internals under them. Asm starts one call further down: none under `CGMmePlaybackImpl` and
`CMmeApi` (the static QNX `mme_*` client is all C in `libmme/`; the `CHBWorkerThread` constructor under `CMmeWorker`,
the stub message sender, the stub client lookup and the thread manager
helpers under them (`hb/CHBWorkerThread.cc`, `hb/CHBStubBase.cc`, `hb/CHBThread.cc`), the play mode setters, the interface's update sender, `CMmeApiEvents::open` and `hbLog` are
C++), only `hb` framework helpers under the zone worker and the `CGMmeDevCtrl` sub-objects (the thread helpers, the
worker thread constructor, the `+0xb0` sub-object's start, the message queue lookup, the DVD attribute invalidation
and the play error event constructor are C++: `hb/CHBThread.cc`, `mme/CGMmeZoneEventWorker.cc`,
`mme/CGMmePlaybackImpl.cc`, `mme/CSGMmeInternalProxy.cc`, `mme/CGMmeDvdStub.cc`; so are the `CGMmeDvdImpl`
handlers, the DVD and explore stub notifiers and the `CMmeApi` wrappers they call: `mme/CGMmeExploreStub.cc`,
`mme/CMmeApi.cc`), none under `media_list.cc` (its helpers are C++: `mme/CPMediaList.cc`,
`mme/CPMMESyncMachine.cc`, `hb/CHBVariant.cc`, `hb/CHBDmsRow.cc`). The helpers that `CAudioManagementPresCtrl`, the DMS
facade and `CAudioMixer` call directly are C++ as well, with the framework under them (`CHBTrace`, `CHBString`,
`CHBTimer`, the io-media graph client in `iom/` and `qdb/` but for `iom_graph_query` and the qdb flag
setter, the DMS statement infos and statement lists); asm is left one call
below those: `CAudioManagementPresCtrl`, the sync machine, `CAudioMixer` and the DMS facade have no asm callee (the
SQL view queue and proxy, the client registry and constructor, the `CDmsStringList` destructor, the `CDmsSelect` and
`CDmsUpdate` copies, `CHBAddress`'s constructor and the variant list getter are C++: `hb/CHBDmsSqlViewQueue.cc`,
`hb/CHBDmsSqlViewProxy.cc`, `hb/CHBDmsClientRegistry.cc`, `hb/CHBDmsClient.cc`, `hb/CDmsSelect.cc`,
`hb/CDmsUpdate.cc`, `hb/CHBComponentAddress.cc`, `hb/CHBVariant.cc`). The `hb` framework under the path (`CHBTrace`,
`CHBTracer`, `CHBTraceCommand`, `CHBString`, `CHBFormatString`, `CHBList`, `CHBTimer`, `CHBThread`, the event handler
list, the byte attributes, `CHBVariant`, `hbFatal` and its log writer `hbLogV`) is C++. The media player
controllers (`CPMediaPlayerPresCtrlDefaultImpl` with its base and the update handlers, `mme/CPMediaPlayerPresCtrl*.cc`)
are C++, and so are the `CPMMEPlayer` and DVD request senders, the tracksession manager's play controls, the folder
path index, the play position, medium and video info assignments, the model's `setInvalid`, the name tables and the
file name setter (`mme/CPMMEPlayer.cc`, `mme/CPDvdPlayer.cc`, `mme/CPMediaPlayerModel.cc`, `mme/CPFolderPath.cc`
and the like), and `CLastMode::makeEmpty` (`mme/CLastMode.cc`). Its playlist `clear` and `append` are
C++ too (`mme/CPlaylist.cc`), and so is the `hb` client lookup and send under them (`hb/CHBStubBase.cc`).

## Antigravity findings (main `a6525be13`, 2026-11-28)

Static audit of `main` (version 1092) against `source` across config, `PSSBSSProcess`, `io-media-nvidia`,
`mme-becker`, `MMI3GApplication` and `lsd.jxe`.

### Broken / missing critical paths

1. **Graph teardown UAF and leak on every source switch or replay (`io-media-nvidia`):**
   - `a2dp_player`'s graph method table (`0x0829ba68` slot 1) uses `nv_track_free` (`0x080585cc`,
     `src/io-media-nvidia/nvaudio_track_free.cc:187-222`).
   - Commit `a6525be13` fixed only the failed-attach cleanup in `a2dp_set_device.c`. On normal graph teardown
     (`_destroygraph` → `nv_track_free`, triggered on every source switch and every BT replay because
     `mme-becker/cc.c:2162` `_samegraph` returns `0` when `state == 5`):
     - `MmDestroyGraph` is never called on `t->mm` (`+0x0c`), leaking the MMF graph, `wms_control` filter,
       `/dev/wms/player10` fd and `wms_poller` thread.
     - `a2dp_status_thread` (`+0x44`) is never stopped or joined (`nv_track_free` skips `+0x44` via `pad2` and
       only joins `thread_a`/`thread_b` at `+0x48`/`+0x4c`).
     - `nv_track_free` destroys `ev_mutex`/`ev_cond` (`+0x2c`/`+0x34`, the `bt_mutex`/`cond` `a2dp_status_thread`
       waits on) and calls `free(t)` while `a2dp_status_thread` is still running and waking every 500 ms.
2. **Next/Previous track never reaches MME (`MMI3GApplication`):**
   - `AudioStreamContent.java` (`BtKeys`) sends DSI `skip(0/1)` and `mme-becker/cc.c` patches `_msgnext`/`_msgprev`,
     but `CPMediaPlayerPresCtrlDefaultImpl::requestSkip` (`src/MMI3GApplication/mme/CPMediaPlayerPresCtrlDefaultImpl.cc:192-245`)
     takes the `!buttons` path for `m_deviceType == 9`.
   - With Bluetooth's 1-row tracksession (`m_count == 1`, `m_index == 1`), once `m_player->m_118 == 2 && m_player->m_120 == 2`
     and `random == 0`, both `mode == 0` (`m_count != m_index` false) and `mode == 1` (`m_index != 1` false) fall
     through to `m_activeCtrl->skipFolder` (`CPMediaPlayerDefaultCtrl::skipFolder`, `FUN_0879cb58` in
     `src/MMI3GApplication/leaf/fields.cc:3208`), which is an empty stub `{ }`. `m_player->skip(0/1, 0)` is never
     called.
3. **Same-graph `a2dp_set_device` mismatch and unpatched `_restoreinput` (`io-media-nvidia`, `mme-becker`):**
   - `a2dp_set_device.c:86-100` compares `c->run.a`/`c->run.b` against `name` (`"wms:/dev/wms/player10"`), but
     `attach_input` (`nvaudio_attach_input.cc:151-154`) strips `"wms:"` before storing `next_path`/`current`. Any
     second `iom_set_device` on a live graph therefore fails with `0x10` ("a2dp graph already running") and leaks
     `url`.
   - `_restoreinput` (`graph_input_restore`, `mme-becker/cc.c:3249-3309`) still uses `play_url` (no `wms:` prefix)
     with `iom_attach_input`.
4. **AVRCP connect dependency and `MmStart`→`MmResume` race (`lsd`, `io-media-nvidia`, `PSSBSSProcess`):**
   - `BluetoothDefaultListener.updateTranslate(..., int)` (`:159-166`) still passes `false` so `checkAudioProfile`
     (`ConnectAvrcpTarget2Command`) never runs, and `pss.cfg` keeps `Media1.ControllerAutoConnect = 0`. Accepting
     incoming `0x40000` in `BluetoothItemManager.java:132` only works if the phone initiates AVRCP itself;
     otherwise `m->handle == -1` and `MediaRm_io_devctl` returns `89` (`ENOTTY` = 25).
   - In `nvaudio_track_open.cc:295-310`, `MmStart` (`wms_open`, `wms_device.c:158`) sends `0x514`
     (`MEDIA_COMMAND_STOP`) and then immediately calls `nv_set_speed(t->mm, 1000)` → `MmResume` (`0x08089480`,
     `wms_stop.c:51-65`). If `0x4004051f` runs before `MediaRm` receives the async GCF `MediaState` (`3` =
     `STOPPED`), it sends `0x50d` (`MEDIA_COMMAND_RESUME`) instead of `0x50a` (`MEDIA_COMMAND_START`), which
     `sMediaPlayer_SendCommand.c:161-185` `case 5` rejects with `ret = 3` (`MEDIA_CTRL_PARAMETER_ERROR`) while
     `playStatus` is `0` or `3`.
5. **External SBC decoder unverified on hardware (`pss.cfg`, `io-media-nvidia`):**
   - `src/config/pss.cfg:393-398` uses `UseInternalSbcDecoder = NO` (raw SBC, format `36`, to `CMediaAudioSbcDsp`)
     rather than stock `YES` (PCM). Card 1091 still had no audio with `c20` audible and the graph `PLAYING`; card
     1092 has not yet confirmed audio output with AVRCP connected.

Status on card 1092 (all checked against the code first):

- 1: `nv_track_free` stops the status thread (`filter` cleared under `ev_mutex`, cond signalled, thread joined) and
  destroys the MMF graph before anything else; the status thread no longer detaches itself.
- 2: `requestSkip` calls `m_player->skip` directly for device type 9.
- 3: `a2dp_set_device` compares the stored path with the stripped URL; `_restoreinput` only clears `x25d0` for
  the Bluetooth track.
- 4: the start (`FUN_08089480`, `wms_stop.c`) sends `0x50a` unless the state is seeking, so a stale state no longer
  ends in a RESUME the player rejects. `nv_track_prepare` waits 15 s for the stream.
- 5: `etc/pss_pcm.cfg` is `pss.cfg` with the stock decoder lines (internal SBC decoder, `SRC_Config1`).
  io-media then gets `BT@44100.16.2.PCM` (format 31, `PCMDEC`) instead of SBC. From card 1093
  `PSSBSSProcess.sh` used it by default and `pss.cfg` (SBC) while `/HBpersistence/a2dp_sbc` existed (reversed from
  1098: SBC by default, PCM while `/HBpersistence/a2dp_pcm` exists).

Card 1092 on the car: no audio. The console floods with `wms_control: HBWMS_STATE_CHANGE_TRACK/POSITION` at line
rate and the shell stops answering:
- The stack sets `avail` bits 16 (track) and 32 (position) on AVRCP events and clears them only in the metadata
  (`0x4001056x`, `0x4004056x`) and time (`0x4008056e`) devctls. io-media's `wms_poller` reads the bits
  (`0x400405c8`) and nothing reads the time, so `MediaRm_io_notify` arms on every select and the poller logs each
  wake through `AoLog`. From card 1093 `0x400405c8` clears bits 16 and 32 once it has reported them.
- At boot MME's `_attachinput` on `/dev/wms/player10` failed with EIO (no phone yet). After the reconnect
  io-media logged "Bluetooth device has stopped streaming" (`nv_bt_src_read`: the first `fread` of the stream
  returned 0 bytes).

Card 1093 on the car (PCM): no flood, AVRCP works (MMI next/previous and source changes pause and resume the
phone), still no audio. io-media again logs "Bluetooth device has stopped streaming" right after opening the
stream:
- `wms_open` (`wms_device.c`, FUN_080890e0) sends `0x514` (STOP). With AVRCP up the phone pauses and suspends
  the stream; the stack's suspend (`a2dp_avdtpEvent` case 11) calls `a2dp_audioClose`, which flushes the ring, and
  the flush's `notify` (`MediaRm_ReplyPending`) answers io-media's parked first read with 0 bytes.
- Card 1094 drops that STOP; `wms_open` still sets state 3, and the start (`0x50a`) resumes a paused phone.

Card 1094 on the car (PCM, `verbose = 4` in `/mnt/efs-system/etc/iom.cfg`, stock copy in `iom.cfg.stock`): no
"stopped streaming", the graph is built with `ROUTE 0 ADDED ::: 7 -> Enabled -> 1`, but stays at `playstate =
PAUSED, speed = 0`; no io-media thread reads from the stack.
- `a2dp_status_thread` takes the graph state from the `wms_control` status: `wms_open` leaves flags `0x40`
  (paused), only the start (`FUN_08089480`) sets `0x100` (playing), and it returned -1 without setting it when
  `0x50a` failed with 25 (AVRCP not up yet at that boot). The poller's media-state change only stores
  `priv->media`, so a play pressed on the phone never moves the graph.
- Card 1095: the start sets state 1 and flags `0x100` whether or not the AVRCP command goes through.
- Still open: a pause that makes the phone suspend flushes the ring and ends the BT source with EOF (as on 1093);
  a later resume does not reopen it.

Card 1095 on the car (io-media verbose, then Java media logs in `lsd.sh`, stock copies `iom.cfg.stock` and
`lsd.sh.stock` in efs-system):
- AVRCP works: source changes pause and resume the phone. MMI next pauses and resumes it and previous pauses it:
  both reach io-media as MME stop + new play (`Destroying nVAudio graph`), not as `0x50e`/`0x50f`.
- PCM (`pss_pcm.cfg`): one graph stayed PLAYING for 80 s with `ROUTE 0 ADDED ::: 7 -> Enabled -> 1`, and the pause
  after it logged `Playspeed set to 0 at PTM 0`: the decoder never presented a sample. A `cat /dev/wms/player10`
  with the graph closed gave 44.1 kHz 16-bit stereo PCM (music, lowpass at ~0.36 fs), so the stack's PCM format is
  right and real PCM reaches a reader. The `cat` ran 8 s (radio on, phone playing) and got 335868 bytes, 1.9 s at
  176400 B/s, and the size didn't change in the last second. io-media had one REPLY thread just before; which
  server it waited on wasn't recorded (on card 1094 it was io-net, pid 36878).
- SBC (`/HBpersistence/a2dp_sbc`): graphs #1-#4 were rebuilt within 15 s, each by an MME `_play` (`play_stop`, then
  `_getgraph`). `HBWMS_STATE_CHANGE_MEDIA` follows the `DCMD STOP`, so it is a result, not the trigger. The rebuilds
  line up with Java calls: `call resume` at 20.6 s and 25.1 s (after device state s1 and s4) and the user's two
  `skip(fwd)`. Java calls `set active media` once, so `setMedium` / `streamMediumReady` runs once and is not a loop.
- Graph #5 then stayed PLAYING for 35 s (01:09 to 01:44) with no rebuild, and a `HBWMS_STATE_CHANGE_POSITION`
  about once a second, so the phone was playing. The pause at 01:44 logged `Playspeed set to 0 at PTM 0`, then
  `OnDemuxEnd` / `SUPRESSED INPUT_EOF`. Not one sample reached the renderer. PCM showed the same over 80 s. Ending
  the rebuilds therefore does not bring audio back.
- In the SBC run with the graph PLAYING (from 01:52), io-media thread 11 (prio 10) was REPLY-blocked on
  PSSBSSProcess in six `pidin` samples 1 s apart; no thread was SEND-blocked. Only two MediaRm handlers keep a
  client in REPLY: a read parked on an empty ring, or an AVRCP devctl (`0x50a`-`0x514`) waiting in
  `SysCallMgr_Send(..., 60)` for the stack's answer. Which one thread 11 was is not known.
- Read path (stock code, `MediaRm_io_read.c`, `MediaRm_ReplyPending.c`, ring created in `FUN_081ffa94` with
  `ReplyPending` as notify and the device record as its argument):
  - All opens of a device share one record and one parked-read slot (`pending`, `ctp`). A second reader
    overwrites the first's rcvid, so the first never gets a reply. A `cat` next to a playing graph does this.
  - `ReplyPending` runs on the pushing thread (`a2dp_playThread`, out mode 1). It does `MsgReply` and only then
    `pending = 0`, without a lock against `io_read`. If the reader preempts it and its next read parks first, that
    `pending = 0` drops the new read, and every later push sees `pending == 0`: the reader blocks forever. It fires
    only when the reader runs above the pusher (reader 10; most PSSBSSProcess threads are 11, PAL level 6 for
    the play thread, mapping to a QNX priority not worked out).
  - `close_ocb` does not clear `pending`; a reader that goes away leaves a stale rcvid, and the next push writes to
    it and consumes the ring entry.
  - A flush with an empty ring replies 0 bytes. io-media reads with `fread(buf, 1, 0x10000)`, so that is EOF on the
    FILE (`bt stopped`, `OnDemuxEnd`), and nothing reaches the renderer until 64 KB have arrived.
- Java: c20 for MS-11 is requested, paused by the audio management and released during startup, then established
  and faded in (`audio for MS-11 audible`) from the first device-list update on. MME logs nothing to slog at this
  level.
- Next: name io-media thread 11 (`pidin -p io-media-nvidia -F "%I %h %N %J %B"` or its stack) and count sink
  ring pushes and `a2dp_avdtpEvent` start/suspend events while a graph is PLAYING. Pushes with a parked read never
  answered mean a lost wakeup; no pushes mean AVDTP isn't streaming. Only once data flows does the SBC/PCMDEC path
  in io-media matter.

Card 1096: `MediaRm_ReplyPending` and `MediaRm_io_read` take `dev->mutex` around the parked-read slot.
`io_read` checks the ring and parks under it; `ReplyPending` claims the read (copies `ctp`, `pending = 0`) under
it and replies after unlocking, so a reader that preempts the pusher parks again cleanly. Lock order is dev, then
ring everywhere; `ReplyData` takes the attr lock with `dev->mutex` released. The single slot (a second reader
overwrites the first) and `close_ocb` leaving a parked read are unchanged: waking a reader of a destroyed graph
could crash io-media.

Also on card 1096, a spurious EOF: `MediaRm_RingPush` calls the notify after releasing the ring mutex. If io-media's
read takes that entry directly in between and its next read parks on the empty ring, the late notify's
`ReplyPending` finds nothing and replies 0 bytes, which io-media reads as EOF ("Bluetooth device has stopped
streaming"). A native run of the read path with forced preemption (branch `a2dp-test`) gave it on about 5% of reads;
on QNX 6.3 (VM, real resmgr) only with the window widened, with the reader above the pusher and draining the ring.

Card 1096 also changes the parked read's lifetime (QNX VM scenarios on branch `a2dp-test`: all pass, stock fails all):
- `ReplyPending` never replies 0 bytes. A flush (stream suspend) leaves the read parked, and the first push after
  the resume answers it, so a phone pause no longer ends the BT source.
- `MediaRm_ResMgr_Init` sets an unblock handler (`MediaRm_io_unblock`): a signal, timeout or cancel on the parked
  reader gets EINTR and frees the slot. Before, the client stayed blocked until the next push.
- `close_ocb` drops a read parked on the closing connection (matched on `scoid`/`coid`) with EBADF, so no push
  replies to a stale rcvid. Closing another fd of the same process leaves the read parked.
- A reader process that dies (SIGKILL in the VM) stays REPLY-blocked until the server answers the kernel's unblock
  pulse; stock never did, so the process lingered until the next push. Now the unblock handler frees the slot first,
  then the disconnect's `close_ocb` follows with `scoid` and `coid` filled in.
- A read that parks while another is parked fails the older one with EBUSY: the newest reader (a rebuilt graph)
  wins.

Cards 1096 and 1097 on the car (2026-11-29, SBC: `/HBpersistence/a2dp_sbc` exists; `a2dp_dbg.txt` and `iom_dbg.txt`
in `/fs/tmpfs`). 1096 carried only the MediaRm half of the logging: the io-media files and `a2dp_avdtpEvent.c` were
missing from `layout/*.pinned`. No audio on either; PSSBSSProcess and io-media never crashed.
- Stack: events 1, 2, 9, 10 within 2 s of the phone connecting, then 74 packets/s of 608 bytes with no sequence
  gaps. `a2dp_playThread` never pushes or idles (SBC goes to the ring from `a2dp_encThread`). With no reader the
  first 41 packets are kept and every later one is dropped in `a2dp_q0Get`.
- Bluetooth as the active source at boot: MME's `iom_set_device` fails with EIO before the phone is there (0:57),
  and then on every later try that boot (21 times, plus 8 and 9 more after source switches at 8:04 and 13:21) with
  the phone streaming. io-media keeps 7 threads and never opens the device. Booting on another source and selecting
  Bluetooth after the phone streams opens it first time.
- With the device open (1097, boot on radio): io-media thread 11 reads 74 times/s, `nv_bt_src_read` completes a
  64 KB read about every 1.5 s (63 in 100 s), no `nosink`. The DSP ring is 32768 bytes. The first block goes in
  whole at t=74 (`len=8`, `len=65536 waits=2`, `len=8`, `len=16`, used 40 at the end), the second block's type-1
  header at t=76 (`used=8`), and its data write never returns: the DSP took about 64 KB to 96 KB of SBC in 2 s and
  then stopped reading. The media worker is parked in `dsp_ring_write` while the demux reads ahead into the pool.
- PCM on 1097 (`a2dp_sbc` removed), Bluetooth as boot source with the phone connecting before MME's first try:
  the device opens (no `_attachinput` error). `a2dp_playThread` pushes 23 blocks/s of about 8.2 KB (190 KB/s),
  io-media reads them 1024 bytes at a time. The DSP ring is 65536 bytes. Five 64 KB blocks go in at t=60, each
  with `waits=1`, then the sixth block's header (`used=176`) and nothing after: the DSP took 320 KB (1.9 s of PCM)
  inside one second and stopped reading. The reader stops 23 s later with 4.7 MB (72 buffers) read, and the stack
  drops from then on (`nobuf`). Same stall as SBC, so it is not the SBC codec's missing configuration.
- AVRCP on that boot: `0x50a` at t=57 (before the stream started) answered 89, `0x50e`/`0x50f` from the MMI's
  next/previous at t=141-154 answered 0 and the phone skipped. `nowplaying` keeps empty artist, title and album, and
  the AUX screen's track list is blank (no "-").
- `0x50a` from io-media answered 89 at t=73 on 1097 (stream already started by the phone) and 0 on 1096.
- 1096, first stream: CPU 95-100 % for the 80 s io-media read the stream (`checkFreeMem` started `hbhogs`), 20 %
  the second it stopped; the phone link dropped and re-registered then. 1097 stayed at 20-30 % with the same reads.
- A second A2DP connection in the same boot does not come up: after suspend and release (events 11, 7) the phone's
  reconnect reaches configured (1) and is released (7) 16 s later with no open (2). HFP reconnects.

Card 1098:
- `nv_file_audio_set_speed.cc` was changed on main (`8ee1e1bfa`) but not listed in `layout/io-media-nvidia.pinned`,
  so 1096 and 1097 ran with the clock at rate 0.0 and only the "no timestamp" half of that commit. 1098 has it. A
  DSP avsync that never gets a rate fits the stall: the decoder fills its buffer and stops reading.
- Pinning it was not enough: nothing calls FileAudio's SetSpeed for a graph with an MMF handle (`t->mm != 0`, only
  the Bluetooth graph). `nv_track_open` runs its two `set_speed` calls under `t->mm == 0`, and `nv_track_speed`
  sends `nv_set_speed(t->mm)` instead. So Configure's `SetRate(0.0f)` (which reaches `nvTiAVSyncSetSpeed(0)`) is
  the last word. `nv_track_open` now calls `set_speed(1.0f)` after a successful `play_start` when `t->mm != 0`;
  the non-seekable branch logs `setrate live` to `iom_dbg.txt`.
- A file's first SetSpeed also stops the clock, flushes the decoder and restarts both; Bluetooth only gets the rate
  change on an avsync that sat at 0 since Configure. Whether the DSP resumes from that is not known.
- What a working PCM source does, from the functions moved to C on `source` for this (`nv_fk_src_attach.cc`,
  `au_clock_ctor.cc`, `dsp_decoder_load.cc`, `dsp_ti_codec_init.cc`, `nv_cdda_demux_read.cc`,
  `nv_cdda_src_read.cc`; byte-identical build):
  - Decoder Open loads the codec in this order: codec command 0 (load), 2 (init, a = the mode's id; the reply
    gives the ring size), 29 (a = channel), reset (`x98 = 1`), 4 (start), then the clock's attach: DSP boot,
    `gt_avsync` created, Attach (avsync command 24), Start (25 with a = 4, then 4). No sync or use-PTS flag goes to
    the DSP, and nothing depends on the tag but the codec type and the poll time (8000 for PCM, 156250 for SBCDEC).
  - CD and the generic file demux return 0 from their format call like Bluetooth, so they too start the decoder in
    Configure and get `SetRate(0.0f)` (avsync 25, a = 0) right after. The speed 0 after start is not Bluetooth's alone.
  - Their first SetSpeed then does clock Stop (avsync 7, abort), demux stop, decoder Flush (codec abort and reset,
    so the next block is "first after reset" and sends codec command 11), seek, clock Start, `SetRate` (25, a = 4),
    demux start.
  - CD (`CCddaDemux`, the class `cdda:` URLs use) reads one sector (2352 bytes) per buffer and stamps every one:
    `t0 = (pos >> 2) * 90000 / 44100` from the byte position, no clock and no start offset; `t1 = pos`. Stock
    Bluetooth sets `t0 = 0` and `t1 = 0` on every 64 KB buffer.
  - The host cannot set the DSP's clock (`nvTiAVSyncSetClock` is an empty stub) and reads it only for a drift probe
    once a minute (`fk_rate_probe`), so the timestamps in the data are all the DSP has.
- How 3G+ (K0942) plays A2DP, from its files and its io-media (Ghidra export and objdump, not rebuilt):
  - `pss.cfg`: `Bluetooth.Services` has `A2DP_SOURCE,A2DP,AVRCP`, `BSS_A2DP.UseInternalSbcDecoder = NO` (the stack
    hands raw SBC to `/dev/wms/player1`), `Media1.ControllerAutoConnect = 1`; `iom.cfg` has the `a2dp_player`
    module. Same chain as here: stack, MediaRm device, io-media, DSP `SBCDEC`. There is no PCM variant.
  - Its io-media is a later revision: no `wms_control` filter and none of the `MM_WMS_*` resources. The URL is
    `BT@44100.16.2.SBC:%s`, the read has a timeout (`NV_BT_READ_TIMEOUT`, "TIMOUT during read data from bluetooth
    device"), an "AVRCP status thread" inside io-media does track and time ("Bluetooth graph -- avrcp thread will
    do time": PTM is ignored for this graph), and a stream that stops is handled as a pause ("we auto-stopped on
    bluetooth (no audio stream) ... so we act like a pause"). Its read still sets the buffer time to 0.
  - `FileAudio::SetSpeed` (`0x080ca1a0`) returns 1 for a non-seekable source exactly as here. What differs is
    Configure (`0x080c94c0`): it stores `saved = 0.0`, `speed = 1.0` (literals at `0x080c9a50`/`54`) and calls the
    clock's SetRate with that speed, where 3G High stores 0.0 twice and calls `SetRate(0.0f)`. So on 3G+ the clock
    and the DSP avsync never leave rate 1 after the attach, for every source, and no abort or flush is needed.
- 3G+ `mme-becker` against ours (strings, config and objdump of the 3G+ file; ours is the C in `src/mme-becker`):
  - 3G+ has no `mss_bluetooth` at all. Its Bluetooth device is the media filesystem `/fs/avrcp0` that
    `iofs-mediabt.so` mounts (`iofs-mediabt.md`), slot `('/fs/avrcp0', 1, '', 9)` in `mme_data.sql`, taken by
    `mss_mediafs2wire`. Ours has the slot commented out as `/dev/wms/player1` with slottype 9, and `mss_bluetooth`
    for the `wms` device.
  - `mss_mediafs2wire_probe` (3G+ `0x080c9060`) is ours plus two things: slottype 9 is accepted next to 4, 7 and 0,
    and `media/device` "AVRCP" in the device's XML info gives storage type 12 with rating 79 (ours knows
    "HBExtDrive" and "SHINWA" only). Its getCapabilities has a third device flag for "AVRCP" next to the two ours has.
  - The graph: 3G+ `mme.conf` has `<RendererOverride><renderer storagetype="12" name="a2dp_player"/>`, read by
    a generic `conf_renderer_override` ("RendererOverride, storage %llu, mount %s, %s"). Ours only looks up
    `RendererOverride/Storage-%d` for storage type 1 in `mss_audiocd_init`; a `mediafs2wire` store always gets
    the graph `mediafs_2wire`.
  - So on 3G+ MME syncs and browses the phone like an iPod-class device (track rows, metadata and events come from
    the filesystem), while the audio graph is `a2dp_player`. io-media's "AVRCP status thread" opens a control
    device for it (devctl `0x40010e6e`), which fits `/fs/avrcp0/control`; not traced.
  - Other `mme.conf` differences are unrelated to Bluetooth (video extensions, Gracenote as `MDP`, cleanup, artwork).
- How 3G+ io-media sets up `a2dp_player` (Ghidra export of its `io-media-nvidia`, addresses are its own; read,
  not rebuilt):
  - SETDEVICE is `FUN_08054d28(graph, device)`, with the device MME passes for the store (the `/fs/avrcp0`
    mount). It closes a control fd left from before, then:
    1. `FUN_0808c540(graph->mediafs, device, ...)`, the mediafs device layer the iPod graph uses: it opens
       `<device>/.FS_info./control` (falling back to `.FS_info./info.xml`), starts its IO notify thread and reads
       the device type from the XML. Failure ends in "Couldn't access provide control device for AVRCP protocol: %s".
    2. `open64(device, 0)` and `devctl(fd, 0x40010e6e, buf, 1024)` on the mount itself. The string it returns is
       the audio input name; from what the device check does with it, it is the stack's stream device.
    3. `pthread_create` of the "AVRCP status thread" (`FUN_08054368`), then "Attaching input" with that string
       (`FUN_08063a74(graph, buf, 1, 0)`), then the mediafs info is copied into the graph and status is emitted.
  - Attach input: for SBC it makes the URL `BT@44100.16.2.SBC:<name>` (`eFileFormat = NV_FILE_FORMAT_SBC`). The
    device check (`FUN_08065908`, "BT_DEVCHECK open of %s") opens the name with trailing slashes stripped and asks
    `0x4004051e` (connected, same code as ours) and `0x40100520` (stream info, 16 bytes; ours is `0x400c0520`
    with 12).
  - The status thread sleeps on the graph's Bluetooth condvar and, when woken, asks the mediafs layer for play
    state, time and track and emits the usual events from them (time, state, "NEW INPUT" with a generated track
    id, `EV_TRACK`, a metadata event). It issues no devctl of its own: everything comes through the mediafs layer,
    as for the iPod graph. PTM is ignored for this graph ("avrcp thread will do time").
  - End of stream: `devctl(streamfd, 0x532)` ("BT_EOF devctl to BT stack failed" when it fails), which our
    stack does not have.
  - So the 3G+ `a2dp_player` is the iPod-style mediafs control path plus a Bluetooth audio input, and
    `iofs-mediabt` must answer `0x40010e6e` with the stream device and provide `.FS_info./control`.
- Review of the `/fs/avrcp` path in our io-media (2026-11-29, read against the stock binary; never run):
  - The graph allocation: the word at `0x08057778` is the `mov.w` literal `0x0ef8` that `nVAudio_create` passes to a
    one-element `calloc` (`0x080576b4`); no other allocation uses that size. `0x1998` there is sound.
  - Fixed: a second SETDEVICE, or one whose attach failed (no phone yet), left the first status thread running
    with its device open and started another on the same state. `avrcp_set_device` now closes what is open first
    (thread, open flag or a device object left from a failed open) and closes again on every failure after the
    device object is created: open, stream name, thread or attach.
  - Fixed: the thread slept up to 1 s for the metadata event with `bt_mutex` held, which stalls the mediafs notify
    thread and the teardown; the mutex is released around the delay and the event.
  - Locking as read: the mediafs device functions take no lock themselves except `mdev_open` (takes the mutex and
    waits on the condvar) and `mdev_stop` (expects it held: unlock, join, lock). `attach_input` and the new
    command path lock `stop_mutex` themselves, so the dispatcher does not hold it at SETDEVICE or a command; that
    it does not hold it at the graph free either (the thread is joined there, and waits on `stop_mutex`) is assumed,
    as it is for the stock thread.
  - SETDEVICE calls `mdev_open` without `bt_mutex`, as 3G+ does (`FUN_08054d28` calls its `mdev_open`,
    `FUN_0808c540`, with no lock; that one locks and waits itself). It must not hold it: `mdev_open` (`0x0807de00`)
    locks the mutex given to `mdev_create`, starts the notify thread (`0x0807e2c0`, which locks it, broadcasts once
    it has its channel, and after that only signals the condvar per pulse), waits on the condvar and unlocks. The
    graph's `bt_mutex` (`+0x2c`) is a plain mutex (attr 0 in `nVAudio_create`), so a caller holding it would have
    it released under it. `mdev_get_info` (`0x0807d800`, a copy of the status at `+0x18` and a clear of the change
    flags) also runs unlocked, as on 3G+: the status thread is not on the device then (state is 1, and it skips
    the device while `state <= 1`; `attach_input` does not raise it), and the notify thread does not write the
    status. No lock-order deadlock: SETDEVICE only takes `bt_mutex` alone (in `mdev_open` and `a2dp_avrcp_close`),
    which under a held `stop_mutex` would still be the thread's order. What does need `stop_mutex` free is the
    join in `a2dp_avrcp_close`, since the thread takes `stop_mutex` before it looks at `open` again.
  - Open: the thread holds `stop_mutex` and `bt_mutex` across the device calls, as on 3G+; a module call that waits
    for the stack (up to 30 s in `send_CMD`) blocks play, attach and commands for that long. A thread that ends
    because the device is gone leaves the path marked open until the graph is freed.
  - Kept on purpose: set speed (`mdev_set_speed`) and the command path (`mdev_command`) also call the layer with
    `stop_mutex` held. The layer has no lock of its own: its fds, the 24-byte status reply at `+0x68` and the
    change flags are shared with the status thread, and `stop_mutex` is what keeps the thread's calls and these
    apart. Set speed also has to change the graph state in one piece against a stop. Releasing it around the call
    would let the thread run the layer on the same device at the same time, so the up to 30 s stall stays.
  - Stop: every caller of `nvAudio_stop` (`nv_track_reset_speed`, `nv_track_thread`, `nv_track_free`,
    `nv_track_rip`, the failure path of `nv_track_open`, which itself runs under it) already holds `stop_mutex`,
    so `mdev_stop_play` and `a2dp_avrcp_eof` there run under it like the thread's calls; taking it again inside
    would lock the caller against itself.
- The 3G+ path on 3G High, as built on this branch (2026-11-29; one card, builds clean, nothing run on the car):
  - Switch: everything below is inert until `/HBpersistence/a2dp_avrcp` and
    `/mnt/efs-system/usr/sbin/iofs-mediabt.so` both exist; `PSSBSSProcess.sh` and MME's probes test the same two
    files. Without them the card is the 1098 card: `mss_bluetooth` on `/dev/wms/player10`, `wms_control`,
    `a2dp_set_device`. The slot `/fs/avrcp0` is in the database either way: `mme_data.sql` is read fresh on every
    flash (`FLASHING.md`), so no slot ids from an older database carry over.
  - With it: `PSSBSSProcess.sh` starts `io-fs-media -d mediabt,verbose=5` from `/` once `/dev/scp_pss` is there
    (`iofs-mediabt.so` in efs-system `usr/sbin`, the 3G High variant: `iofs-mediabt.md`). The module registers as
    `IOFSMediaBT`, asks the stack's media service (`PSSBSSProcess.md`, "Media service calls for iofs-mediabt") and
    mounts `/fs/avrcp0` when the phone is connected. `mcd.cfg` has the 3G+ rule for the mount. `mss_bluetooth`
    declines, `mss_mediafs2wire` takes the mount as storage type 12 and MME uses the graph `a2dp_player`
    (`mme-becker.md`, "Bluetooth as a mediafs device (3G+)"). io-media's SETDEVICE takes the `/fs/avrcp` path:
    mediafs control, stream name from the mount, status thread, audio input from `/dev/wms/player10` as before.
  - Cross-checks done on paper: the module's six startup calls against the stack's answers; the device-control
    codes our mediafs layer issues against the variant's wrapper; the info XML against MME's probe; the HMI names
    neither the device path nor the store name nor a storage type, only slot type 9, which the new slot keeps.
  - Car session for this path, after the 1098 checks (audio must work on the default path first):
    1. `touch /HBpersistence/a2dp_avrcp`, restart. `pidin | grep io-fs-media` shows a fourth instance; its log
       lines (verbose 5) show the three `CTRL REG` messages and the startup calls. A call that waits 30 s names the
       stack call that was not answered.
    2. Phone connected: `ls /fs/avrcp0`, `cat /fs/avrcp0/.FS_info./info.xml` (`media/device` AVRCP). No mount:
       the module's log says which of connection state, role, media state, device info ended the pass.
    3. `sloginfo | grep MME`: the store on `/fs/avrcp0` is inserted (the `mcd` rule), no store on
       `/dev/wms/player10`. One Bluetooth entry in the MMI source list, not two (two slots of type 9 now).
    4. Select it and play: `iom_dbg.txt` as on the default path (`configure live rate 1`, `send`, `dsp`), no
       `wms_control` lines on the console. Title, artist and album on the screen; if artist and album are swapped,
       the metadata codes `0x40010e65`/`66` mean the opposite in the two protocol revisions.
    5. Pause and resume from the MMI (the phone must follow), next/previous, phone-side pause for more than a second
       (the graph should go to paused, not end), phone Bluetooth off and on (the module unmounts and remounts; the
       next play must come up).
    6. `rm /HBpersistence/a2dp_avrcp`, restart: back on the default path.
  - Known limits of this path: no browsing (`audio/` stays empty on an AVRCP 1.3 stack); shuffle and repeat are
    not forwarded (the graph answers 22); every play from stopped is a SETDEVICE, which reopens the device and restarts
    the thread; a module call that waits on the stack holds `stop_mutex` and `bt_mutex` for up to 30 s (kept, see
    the locking notes above).
  - Switch off against main: `mss_devb_probe`, `mss_mediafs2wire_probe` and `mss_bluetooth_probe` test the switch
    before they differ; io-media's new branches test `/fs/avrcp` or the open flag, which only an `/fs/avrcp`
    SETDEVICE sets. Not gated, and why that is harmless:
    - `MEDIA_EV_TRACK_CHANGED`, `MEDIA_EV_POSITION_CHANGED` and `BSS_AVRCP_BATT_STATUS_CHANGED` go through
      `EventMgr_Send` to the `_SetEventDestination` callers, which is MediaRm alone; MediaRm's handlers read their
      fields by name (`GCFStruct_GetInteger(ev, "position")`, `batteryStatus`), so the two extra position fields
      are skipped.
    - The slot `/fs/avrcp0`: MMI3GApplication's media list reads every slot (`$GetAllSlots`, "[Medialist] Select
      device list") and fills each from the available mediastores (`FUN_0876dd54`); a slot without one gets type
      10, as the empty changer, SD and `/fs/upnp0` slots and `/dev/wms/player10` without a phone already do. The
      slot is never mounted while the module does not run.
    - The `mcd.cfg` rule `[/fs/avrcp0]` waits for a path that does not appear. Its keys are understood by the
      3G High `mcd`: it has the same parser strings as the 3G+ one (`Callout`, `Argument`, `Priority` with
      `%d,%d`, `Start Rule`, `Stop Rule`) and a `PATH_MEDIA_PROCMGR` of the same size and code (624 bytes; the
      only other difference is a `strcspn` call for glob characters), so `Argument = /proc/mount` and
      `Priority = 11,10` mean there what they mean on 3G+.
    - Car check with the switch off: one Bluetooth entry, playing as on the 1098 card.
- What wiring the 3G+ setup into 3G High needs, by component:
  - `iofs-mediabt.so`: built for 3G High's libraries (`libgcf_core`, `libtools_common`, `libxml2` are not in the
    3G High image) and talking to our stack's media service, whose calls are one generation older
    (`MediaCtrl_GetMediaPlayers`, `MediaPlayer_SetEventDest`, `MediaPlayer_SendCommand`, the events
    `MEDIAPLAYER_EV_CONNECTIONSTATE`, `MEDIAPLAYER_EV_MEDIASTATE`, `MEDIA_EV_COMMAND`, `MEDIA_EV_POSITION_CHANGED`,
    `MEDIA_EV_TRACK_CHANGED`, metadata through `BSS_AVRCP_GetMediaInfo`; no `_GetConnectionState`-style getters,
    no browsing). Loaded by `io-fs-media`, which 3G High already runs for the iPod module.
  - `mme-becker`: slot `/fs/avrcp0` type 9, the "AVRCP" branch in `mss_mediafs2wire` (probe and capabilities),
    `a2dp_player` as the graph for storage type 12, and `mss_bluetooth` out of the way.
  - `io-media-nvidia`: the `a2dp_player` graph set up from a `/fs/avrcp0` device instead of `/dev/wms/player10`,
    status and track events from the module's control file instead of `wms_control`, audio still read from the
    stack's stream device.
  - `PSSBSSProcess`: the stream half of `MediaRm` stays (the audio device); its control devctls are no longer used.
  - HMI: the phone becomes a mediafs device with track rows, so the data-content screens could serve it; 3G+'s
    own `A2DPPlayerPresCtrl` was not read.
- The 3G+ `a2dp_player` path in our io-media (branch `a2dp-3gp`, built, not run). SETDEVICE with a device under
  `/fs/avrcp` takes it; every other device runs the `/dev/wms` code as before. All new branches test the device
  prefix or `AVRCP(c)->open`, which only that SETDEVICE sets. 3G+ addresses are its own, read from objdump.
  - Struct. The 3G+ graph has no MMF graph or filter and keeps the mediafs state inside itself: control fd `0x15c`,
    mediafs device `0x160`, its info copy `0x168` (0x40 bytes), stream fd `0x158`, flags `0x154` (`0x1000`
    BT_STARTED), state `0x64`, status thread `0x58`, autoplay thread `0x60`, interval `0x98`, speed `0xb0`,
    position block `0xb8` (track, time, duration), last time event `0xf8`. Ours: state `0x50`, thread `0x44`,
    interval `0x7c`, speed `0x90`, position `0x98`, last `0xc8`, started flag `0x1000` in the two track flag words
    (`0xe8`, `0x128`), `stop_mutex` `0x14`, `bt_mutex` `0x2c`, its condvar `0x34`. The 3G High graph has no room
    for the rest, so `nVAudio_create` (`FUN_080575f0`) allocates `0x1998` bytes instead of `0xef8` (the `word`
    line in the pinned layout; the literal is used once) and `struct avrcp` (`a2dp_avrcp.h`) sits behind the stock
    graph: device, open flag, control fd, thread flag, limit, info copy, metadata buffers, device path, stream name.
  - Mediafs device layer: 3G High has every call, same code one revision older. `FUN_0808c080` create is
    `FUN_0807dbe0` (mutex, condvar, pointer to a 64-bit end limit; 3G+ passes `bt_mutex`, its condvar, graph
    `+0xa8`), `FUN_0808c540` open is `FUN_0807de00` (`/.FS_info./control` with an ionotify thread that signals the
    condvar, else `/.FS_info./info.xml`; then shuffle/repeat and status), `FUN_0808b6c0` info copy is
    `FUN_0807d800`, `FUN_0808cf80` play state from the status is `FUN_0807e480`, `FUN_0808d0e0` end by limit is
    `FUN_0807e620`, `FUN_0808d200` track change is `FUN_0807e720`, `FUN_0808d1a0` metadata change is
    `FUN_0807e6e0`, `FUN_0808d300` status is `FUN_0807e760`, `FUN_0808b700` next/previous is `FUN_0807d840`.
    The 3G+ status thread is the `mediafs_2wire` one (`FUN_08046920` here) with nvaudio events.
  - SETDEVICE `FUN_08054d28`: close the control fd; open the mediafs device (speed as third argument); `open64`
    of the mount and `devctl 0x40010e6e` (1024 bytes, no info pointer) for the stream name; state 1; clear `0x4000`
    in `0x154`; status thread; attach input with the name, 1, 0; info copy with clear; status. Errors: `0x40001`
    "Couldn't access provide control device for AVRCP protocol: %s", `0x80002` for the thread. Ours:
    `avrcp_set_device` in `a2dp_set_device.c`, the same order. Differences: the device object is created here
    (3G+ does it in create), the name gets the `wms:` prefix our attach input wants and a trailing slash (the
    reader's mark, below). No MMF graph: `graph` and `filter` stay 0.
  - Attach input `FUN_08063a74` and device check `FUN_08065908` (`0x4004051e`, `0x40100520` 16 bytes, URL
    `BT@44100.16.2.SBC:<name>`): not ported. Ours keeps `attach_input` and `wms_bt_rate` (`0x4004051e`,
    `0x400c0520` 12 bytes), which our stack answers, so the name the mount returns must be the stack's stream device.
  - Status thread `FUN_08054368` with its wait `FUN_0805417c`, device check `FUN_08053fb0` and sync
    `FUN_08053948`: holds `bt_mutex`, waits on the condvar (100 ms steps when the device has no control file,
    info attribute bit 0; else for a notification, then until the time at `0x1318`), and while BT_STARTED and no
    autoplay thread: hold the owner, status (9 or 48: error event `0x40001`), `stop_mutex`, play state, end by
    limit, track change (optional new track id and `NEW_INPUT`, event 3, last = interval, time 0), time event 2
    when the time moved by the interval, metadata read, status event when the state changed, then event 14 after
    100 ms (1000 after a start) when metadata is wanted. Sync copies time and duration from the info, and on a
    state change with the graph above stopped sets paused (state 2, speed 0) or playing (state 4) and starts an
    autoplay thread when no player exists. Ours: `a2dp_avrcp_thread` and `avrcp_sync` in `a2dp_status_thread.c`.
    Kept: the order of the calls, events 2, 3, 8 and 14, the interval rule, the metadata counter and delays.
    Changed: `stop_mutex` is taken before `bt_mutex` (our `nv_track_open` takes them in that order), so a
    notification can be missed and the wait is always timed (500 ms with a control file); the thread ends when the
    device is gone; it watches only while the graph is above stopped (`MmStop` is what clears the started flag
    here); speed is written and state is left to the player, as the stock thread does; a device that reports
    playing while the graph is not opens the track from the thread (`nv_track_open(c, 0)`, `bt_mutex` released)
    in place of the autoplay thread. Not ported: end by limit (the limit stays 0), new track id and `NEW_INPUT`,
    the three duration copies and shuffle/repeat bytes in sync, the metadata timeout (`FUN_080537f0`, flag
    `0x200000`), the reconnect check at the end of the loop (`FUN_08065908` against `0x4c`, `FUN_08062f44`).
  - PTM `FUN_0805c10c`: for graph kind 2 it only traces ("Bluetooth graph -- avrcp thread will do time") and does
    not call the handler. Ours: `nvaudio_on_ptm` returns at once on this path.
  - Next/previous `FUN_080686dc`: `stop_mutex`, `FUN_0808b700` (`0xe0e`, `0xe0f`), error `0x20001` "Unsupported
    command". Ours: the same in `nVAudio_send_command`.
  - Start: 3G+ has no `MmStart`. Ours: `nv_track_open` skips `MmStart` and the MMF speed call, sets the started
    flag and signals the condvar.
  - End of stream: `FUN_08058c50` (player release, graph kind 2) calls `devctl(fd at 0x158, 0x532, 0, 0, 0)` and
    traces "BT_EOF devctl to BT stack failed!". Ours: `a2dp_avrcp_eof`, called by `nvAudio_stop` before the
    player closes (second pass below); `a2dp_avrcp_close` (from `nv_track_free`) only stops the thread and closes
    the device.
  - Read `FUN_080f8480`: the reader's read takes a timeout (`NV_BT_READ_TIMEOUT`); on timeout it traces "TIMOUT
    during read data from bluetooth device" and tells the sink the stream is done, and the stop that follows
    is kept as a pause ("we auto-stopped on bluetooth (no audio stream) ... so we act like a pause"). Ported in
    the second pass below.
  - Set speed: 3G+ sends it to the device ("BT setspeed", `iomm_mediafs_applyspeed`). Ported in the second
    pass below.
  - What the mount must answer: `<mount>/.FS_info./control` as a character device with `ionotify`;
    `0x40010e6e` on the mount (stream device name, up to 1024 bytes); on the control file `0x40180e12` (24 bytes:
    int, track index, state byte 0 stopped 1 playing 2 paused, flag byte, 16-bit metadata counter, length,
    position, speed), `0x40010e13`/`15` shuffle and repeat, `0xe0e`/`0xe0f` next and previous, and for metadata
    `0x40010e64`-`68`, `6d` (256 bytes each), `0x40010e6a` (25), `0x40300e69` (48). The open fails, and
    SETDEVICE with it, unless `<mount>/.FS_info./info.xml` loads and `0x40010e13`, `0x40010e15` and `0x40180e12`
    all return 0.
- Second pass on the `/fs/avrcp` path (2026-11-29, built, never run; 3G+ read from objdump, addresses its own).
  Every new branch tests `AVRCP(c)->open` or the reader's mark; the `/dev/wms` path runs the stock code.
  - Set speed, 3G+ `FUN_08067d08(graph, speed, report)`: under `stop_mutex`, with the state at 2 or more and a new
    speed. With a mediafs device (`0x160`) and a player: `FUN_0808d400(device, speed)`, on failure result
    `0x8000000d`; for a speed other than 0 the player's set speed with 1.0 (its result replaces the first one);
    after a start from speed 0, last time event `+=` interval. Speed 0 never reaches the local player. With no
    player ("BT connection issues ... we re-instantiate"): the autoplay thread reopens the track. A failed result
    is an error event and -1 with the state unchanged; else state 2 with speed 0, or state 4, and a status event.
    Ours: the same in `nv_track_set_speed` (`FUN_0805fc80`), with `mdev_set_speed` (`FUN_0807e840`) and
    `nv_track_open(t, 0)` in place of the autoplay thread, only for a speed other than 0. Differences: a failed
    device call skips the player's set speed and stays the result, and a failed `nv_track_open` returns -1 with
    the state unchanged (the open sends its own error event where it has one).
  - The device layer's set speed (`FUN_0808d400`, ours `FUN_0807e840`): speed 0 sends `0xe0c`; 1 to 1000 sends
    `0x80040e10` with 1 when a fast mode is on (layer flag 8), then `0xe0d`, or `0xe0a` on the second fd while
    layer flag `0x10` is set (nothing on this path sets it); above 1000 `0x80040e10` and below 0 `0x80040e11`
    with the factor; then the status call. 3G+ skips `0xe0d` when the device already plays; ours sends it.
  - Track open, 3G+ prepare `FUN_08065c1c`: for the Bluetooth graph `FUN_0808d400(device, graph + 0xb4)` (the
    speed for the next start, 1000 after every stop) unless flag `0x40` (reconfigure) is set, then five device
    checks 250 ms apart. Ours: `nv_track_open` calls `mdev_set_speed(device, next_speed)` (`0x94`) before
    `nv_track_prepare`, which keeps its 15 checks one second apart.
  - Stop, 3G+ `FUN_08062f44(graph, reason)` (0 auto, 1 client, 2 reconfigure) calls `FUN_080626bc` for the
    Bluetooth graph before the player closes. Client: `FUN_0808d7e0(device)` (`0xe0c` when the layer says
    playing) and, when that returns 0, BT_STARTED (`0x1000`) cleared in both flag words. Auto: speed 0, the same
    pause and clear, state 2 with a status event, and no track-end handling unless bit `0x10000000` of the first
    flag word is set. All reasons: next speed 1000. Ours in `nvAudio_stop` (`FUN_0805b6d0`): the same with
    `mdev_stop_play` (`FUN_0807eca0`). Differences: an auto stop keeps `0x1000`, so the status thread goes on
    watching and reopens the track when the phone reports playing (on 3G+ only a set speed from MME restarts
    it); the `0x10000000` case is left out (the bit was not traced); the time event the stock auto stop sends
    (time = duration) is skipped; an auto stop with the error flag `0x2000` or while the graph is being destroyed
    takes the stock path.
  - End of stream: 3G+ sends `devctl(stream fd, 0x532)` in the player close `FUN_08058c50`, before
    `m_spNvmFileAudio->Close()`, for every close of the Bluetooth graph. Ours: `a2dp_avrcp_eof` at the same
    place in `nvAudio_stop`; it opens the stream device for the call. On 3G+ the call is what releases a reader
    blocked in `read`. Our stack answers it with an error, so after any non-zero result the function reads one
    byte from its own fd with a 20 ms timeout: `MediaRm_io_read` answers a parked reader with 16 when another
    read arrives, and the source takes 16 as a stopped stream.
  - Read, 3G+ `FUN_080f8480`: one read of `0x200` bytes through the file object (`FUN_08196280`, raw read
    `FUN_08195c80`). The open (`FUN_080f9540`) sets the timeout from `NV_BT_READ_TIMEOUT` in ms, default 200
    (`0xc8`). The timeout (`timer_timeout`, send and reply states, unblock event) is armed only after a read has
    returned data and disarmed by a timeout; errno 4 or 260 while armed gives `0x80000014`. On that the source
    traces "TIMOUT during read data from bluetooth device", tells the sink the stream is done and keeps reading
    (now without a timeout); 0 bytes is "has stopped streaming" (done, idle); other errors fail the sink.
    Ours: `nv_bt_read_timed` in `nv_bt_src_read.cc`, the same on the stream's fd (`_Handle` of the `FILE`), with
    one difference: after a timeout the source also goes idle, because nothing here can release a read that
    blocks without a timeout when the player closes. The done call ends in `nvAudio_stop(graph, 0)`, the pause
    above; the next track open makes a new source.
  - How the source knows the path: `avrcp_set_device` ends the stream name in a slash. `wms_bt_rate` strips
    trailing slashes, the name reaches the source through the `BT@...:` URL, and `nv_bt_src_open`
    (`FUN_080f5a80`) opens it without the slash and keeps the mark in the source's format word (`0x94`, written
    there and read nowhere else): `0x100` timed read, `0x200` armed, the timeout in ms from bit 16.
  - Status thread `FUN_08054368`, the rest. End by limit (`FUN_0808d0e0`, then time, events 1 and 5): needs the
    64-bit limit at graph `+0xa8`; what writes it was not found, and the limit ours hands to the layer (in
    `struct avrcp`) stays 0, so the call could never fire. New track id and "NEW INPUT" (event 15): only when bit `0x400000` of the
    second flag word is set, which no code in the nVAudio part sets with that constant, and 3G High has no
    event 15. Metadata timeout: `FUN_080537f0` (deadline now + `metadata-timeout`, 2000 ms in `iom.cfg`, flag
    `0x200000`, then a second event 14 when the wait expires) is called from one place only, under a local the
    thread sets to 0 and never changes, so it is dead on 3G+ too. Reconnect check: each loop with the state
    above 2 runs the device check on the next path, and a result other than the rate stored at prepare
    (`+0x4c`) stops the graph with reason 2, which reopens it in the autoplay thread; ours stores no rate and
    has no reconfigure stop, and a stream that changes stops first, which is the pause above. The `0x4000`
    clear at SETDEVICE: the bit is "metadata provided" (set by the set-metadata call in both flag words, as in
    our `nvaudio_id3.cc`); `avrcp_set_device` now clears it in `0x128`.
  - Checked from the earlier port: the status reply is 24 bytes at layer `+0x68` (`+4` track index, `+8` state
    byte 1 playing 2 paused, `+9` flags bit 0 forward bit 1 back bit 2 speed given, `+0xa` metadata counter,
    `+0xc` length, `+0x10` position, `+0x14` speed), read by `FUN_0807e480`, `mdev_check_track`,
    `mdev_check_info` and `mdev_get_status`. Graph `0xd0` is the attached path (`next_path`, freed when an open
    fails) and `0xd4` the copy `nv_track_prepare` saves, so the thread's restore is right. `nv_track_open(c, 0)`
    wants `stop_mutex` held and takes `bt_mutex` itself, as the stock thread calls it. Lock order is
    `stop_mutex` then `bt_mutex` everywhere; set speed and stop call the layer under `stop_mutex` alone.
  - Device-control calls this path issues. On the mount: `0x40010e6e`, 1024 bytes, the stream name
    (`a2dp_set_device.c:112`). On `<mount>/.FS_info./control`: `0x40010e13` and `0x40010e15`, 1 byte each
    (`mediafs_dev.c:40`, `48`, at open); `0x40180e12`, 24 bytes as above (`mediafs_dev_status.c:38`, `42`, and
    at stock `0x0807ea48` after a speed change); `0xe0c` (`mediafs_dev_stop.c:23`, stock `0x0807e8a0`); `0xe0d`,
    `0xe0a`, `0x80040e10` and `0x80040e11` with a 4-byte int (stock `FUN_0807e840`); `0xe0e`, `0xe0f`
    (`mediafs_dev_cmd.c:18`, `21`); metadata in stock `FUN_0807d8e0`: `0x40010e64`, `66`, `67`, `68`, `65`, `6d`
    with 256 bytes, `0x40010e6a`, `0x40300e69`. `ionotify` on the control fd. On the stream device: `0x4004051e`
    and `0x400c0520` (`wms_bt_rate.c`), `0x532` (`a2dp_status_thread.c`), `read`. The layer also holds
    `0x80010e14`, `0x80010e16`, `0x40010e17`, `0x80010e18` and `0x80040e0b`, in calls this path does not make.
  - Track info, 3G+ `FUN_0806a9b4` (graph method 22): for the Bluetooth graph, under `gr_mutex`, it clears the
    reply, reads the metadata from the device itself (`FUN_0808bf80(device, graph + 0x60c, 0, 0)`, the plain
    read, not the change check) and, when that returns non-zero, zeroes the word at `+0x64c` and the bytes at
    `+0x64e`, `+0x64f` and returns the graph's own block: tags at `+0x60c`, codec at `+0x12a8`. 0 is "No
    metadata available" (`0x80002`), no device "No bluetooth connection". The block is the one `<Set Metadata>`
    fills: six pointers to six 256-byte strings from `+0x664`, with no frame ids in this revision, and the
    status thread's change check reads into the same block. The `0x4000` flag plays no part for this graph.
    Ours: `nv_track_get_info` (`FUN_080620b4`) does the same for the current track of an `/fs/avrcp` graph with
    `mdev_info` (`FUN_0807db00`) into the graph's frames (`0x184`, tags `0x12c`), marks them `UTF8` and returns
    with `gr_mutex` held like every successful call, so the strings stand until the release call. The thread
    keeps its own buffers for the change check. Which string is which tag is the layer's order, as for the
    iPod graph; not traced.
  - From the media engine: SETDEVICE on every play closes and reopens the session, as 3G+ `FUN_08054d28` reopens
    without comparing the device (it does not even stop its thread). Unlike 3G+, a SETDEVICE while the graph is
    above stopped (state 2 or 4) keeps the stock "graph already running" rule: the same device returns 0 and
    touches nothing, another one is error `0x10`; so `attach_input` never runs on a playing player. The device
    of the open session is kept in `struct avrcp` (64 bytes, taken from the stream name buffer, now 960). Next and previous are `mdev_command`.
    A `shuffle` or `repeat` resource goes to graph method 6 (`FUN_08050038`), which knows two names and answers
    22 to the rest; only the `mediafs_2wire` graph hands them to the layer (`0x0804a13e`).
  - A remount of the slot: the status call returns 9, the layer reopens the control file once, and when that
    fails too the thread sends error `0x40001` and ends. The next SETDEVICE joins it, frees the layer and opens
    the new mount. Each successful reopen leaves the old fd open (stock layer code).
- 1098 start for Bluetooth: Configure does what 3G+ does for a `BT@` URL (`speed = 1.0f`, `SetRate(1.0f)`, logs
  `configure live rate 1`), so the DSP avsync keeps the speed 4 from the attach and `nv_track_open`'s
  `set_speed(1.0f)` returns at once. `lpcmdec_data` marks a buffer with no time and `dsp_send_data` gives it the CD
  formula from the bytes sent (176400 B/s); SBC blocks go without a timestamp as on 3G+. Switches in
  `/HBpersistence`, read when a track is configured or a block is sent, no reflash: `a2dp_rate0` (stock Configure,
  then the file sequence in SetSpeed: clock Stop, decoder Flush, clock Start, `SetRate(1.0f)`), with it
  `a2dp_norestart` (rate change only), `a2dp_nopts` (no timestamp), `a2dp_pts0` (time 0 on every PCM block).
- `iom_dbg.txt` on 1098 (each line prefixed `sec.ms`, capped at 600 KB): `acmd` and `ccmd` for every avsync and
  codec command with its reply words, `send` and `dsp` for the first MB of each codec and then one line per MB,
  `dspstall` when a ring write has waited about 3 s (300 polls, 20 for SBC), `aclk` (the DSP clock, at the drift probe), `setrate live`
  with `restart` when the default sequence ran. It records every source, so a jukebox track gives the reference.
- From 1098 the default is the 3G+ configuration: `PSSBSSProcess.sh` starts the stack with `pss.cfg` (raw SBC to
  io-media, decoded by the DSP's `SBCDEC`) and uses `pss_pcm.cfg` (the stack's own decoder, PCM to the DSP) only
  while `/HBpersistence/a2dp_pcm` exists. `a2dp_sbc` no longer means anything.
- Car session for 1098, serial attached (`ksh` first after every boot):
  1. Jukebox or SD track for 15 s, then `cp /fs/tmpfs/iom_dbg.txt /fs/tmpfs/iom_ref.txt; rm /fs/tmpfs/iom_dbg.txt`.
  2. Phone connected and playing, Bluetooth source for 30 s (SBC, the 3G+ configuration). Audio or not, save
     `iom_dbg.txt` and `a2dp_dbg.txt` (`cat` over serial). Expect `configure live rate 1`, no `acmd cmd=19 a=0`
     (25 is 0x19) after the attach, `send type=1600` lines with `valid=0`, `dsp` lines that keep coming.
  3. No audio: `touch /HBpersistence/a2dp_rate0`, radio and back to Bluetooth (a new track), fresh `iom_dbg.txt`;
     then the same with `a2dp_norestart` added. Remove both.
  4. PCM: `touch /HBpersistence/a2dp_pcm`, restart the MMI, Bluetooth for 30 s (`send type=100`, `valid=1`, rising
     `ts`). No audio: `a2dp_nopts`, then `a2dp_pts0`, then the two of step 3, one at a time. `rm` them all after.
  5. Skip a track from the MMI and from the phone (`trackchg`, `meta` lines, the screen text), the Sound key, then
     phone Bluetooth off and on once (`connev`, `conn48`, `swrite`, `iocb` lines).
  6. HMI: after the phone's Bluetooth comes back on the Bluetooth screen, audio returns without touching the MMI and
     the screen is not left muted; a track skipped on the phone changes title, artist and album on the screen.
- Second audit (2026-11-29) agrees that `set_speed(1.0f)` now reaches `nvTiAVSyncSetSpeed` (command 25, a = 4),
  that nothing sets it back, and that every changed function has its patch line. It also notes `nv_track_speed`
  never reaches FileAudio for this graph, so an MME pause leaves the DSP running until the phone stops sending.
- `handle_iom_ev_metadata` (`FUN_081b0100`) had main's `bt_track` change but no patch line in
  `layout/mme-becker.pinned`, so only the first metadata update could reach `nowplaying`. Patched in.
- `tools/pinned.py` moves a changed function's `.gcc_except_table` into the patch pages with it (the set-speed
  function is the first pinned one with a table).
- `a2dp_set_device` asks `wms_bt_rate` before it creates the graph and fails without one when no phone is connected.
  Unverified guess at the boot-source failure: the graph created and destroyed by the failed first attempt is what
  blocks the later ones.
- Track info: the metadata devctls answer 89 until AVRCP is connected (`handle != -1`), io-media reads them when
  the graph starts and after a track bit (16), and on 1097 AVRCP came up after the graph with no track bit after it
  (302 `HBWMS_STATE_CHANGE_POSITION`, no `..._TRACK`, also not on the MMI's next/previous). 1098:
  `MediaRm_GcfMsgMgr_Event_ConnectionStateCB` clears `valid` and raises bit 16 with bit 1 when the handle goes from
  -1 to a value. Whether the phone's AVRCP track-changed event reaches `sMediaRm_EvntMediaTrackChange` is not known.
- The second A2DP connection is not the DSP stall (it failed with io-media never attached) and reading did not find
  it: `a2dp_evReleased` frees `cfg`, so the next SetConfiguration is event 48 again, and `a2dp_connEvent` case 48
  then needs a sink slot with `active == 0` before it notifies the HMI (else `a2dp_connDiscover` and no accept).
- New `a2dp_dbg.txt` lines (`t= tag a b c`): `connev` type status state and `conn48` index busy count
  (`a2dp_connEvent`), `swrite` command slot result (`a2dp_streamWrite`), `iocb` type status active
  (`a2dp_ioCallback`), `connstate` state handle up, `trackchg`, `meta` devctl handle valid.
- Reading the second connection: the SetConfiguration accept is `a2dp_connAbort` (`avdtp_signal(c, 0, 7)`,
  `avdt_setConfigRsp` err 0), reached through `sMCtrl_Connect` state 5, `MCtrl_BssA2dpAccept_Call`,
  `callA2dpAcceptCb` (asm) and `a2dp_writeAbortAddr`; `a2dp_connDiscover` is the reject (0x81).
  - `conn48 <i> 1 <count>`: no free sink slot, the first session's `active` was never cleared (`a2dp_streamClose`
    or the io-close arms of `a2dp_ioCallback`). The slot loop also tests `arr[i].active` before `i < count`.
  - `conn48 <i> 0 ...` and no `swrite 0 ... 1`: MCtrl sent no accept. `sMCtrl_Connect` state 4 refuses while
    `a2dpHandle != -1`, which only `MCtrl_GcfMsgMgr_Event_A2dpDisconnectedCB`, `sMCtrl_Disconnect` and the reset
    clear; the first session should end with `connev 54` and `iocb 53 0 1` (an `iocb 15` ends it as the answer to
    MCtrl's own disconnect call).
  - `connev 49`: the phone configured the old stream again (`cfg` kept after an event 16 or 8 end).
  - Accepted (`swrite 0 ... 1`, `avdtp ev 2`, `connev 4 0 1`, `iocb 7 0 1`) and still no audio: `a2dp_audioClose`
    returns early while `btp_status == 3` and can leave the encoder reserved for the next START.
- AUX screen: the `ListWidget` on a new list model (20012) showed nothing on 1097, neither the track rows nor the
  lines of text 27193; why was not found. 1098 goes back to the stock `MultilineLabelWidget`, bound to
  `ipodTitleLabel` (20126): text 27193 until a title arrives, then title, artist and album on three lines.

Next/previous: the HMI's skip goes to the zone's `CGMmePlaybackImpl::skipOnPlay` (`FUN_083f793c`). With enhanced
skip enabled (zone config) and play mode LIBRARY it runs `CGMmePlaybackSkipFSM`, which replays the one-row
Bluetooth session (stop and a new graph: the phone pauses and resumes). Only modes DEVICE/IPOD call
`mme_next`/`mme_prev`. `CPMMETracksessionManager::setPlaymode` now gives Bluetooth (device type 9) DEVICE, like the
CD changer, so the skip reaches `_msgnext`/`_msgprev` and AVRCP. Mode 0 only adds library features (track-session
views, auto-skip of unplayable files, the empty-playlist error, random/repeat above 99).

Track info: MME's `handle_iom_ev_metadata` also runs for the Bluetooth track (`bt_track`), so every AVRCP track
change rewrites `nowplaying` and sends 0x29. `CPMediaPlayerDefaultCtrl::requestTrackInfo` builds, for device type 9
only, one `CPMMEDirectedSyncDetailTr` (the CDC's `nowplaying` detail query, ctor `FUN_087939a8`, vtable
`0x096257ec`) on the folder controller's DMS facade (`m_folderCtrl + 0x408`) and keeps it in the default
controller's `m_8`, which only `setActive` wrote and nothing read (`setActive` is now empty). Its vtable copy wraps
the result handler (`FUN_087cd438`, slot 5) and answers `responseTrackInfo` from the parsed row on every delivery,
whatever the entry id, while Bluetooth is the active medium. `AudioStreamContent` requests it on activation and
whenever the play position reports a new entry id, and on `responseDetailInfo` sets `trackNameLabel` (cluster) and `ipodTitleLabel` (20126): title, artist and album on three
lines ("-" when empty). Without a title, and for other AUX sources, it holds text 27193. Unconfirmed: that the
DMS re-runs the live query when `mmetemp.nowplaying` changes, and that the phone sends AVRCP 1.3 metadata.

Reconnect and track change in the HMI, as 3G+ `BluetoothSource` does it (3G High has no native A2DP resume, so
play comes from Java): when the Bluetooth slot comes back while source 11 is active and the content type stays 7,
`ExternalSource.updateMediaList` re-activates the content (`contentTypeChanged`), so `AudioStreamContent.activate`
plays and requests the track again. `ExternalSource.updateActiveMedia` demutes source 11 when it has no error and
the audio is muted. `AudioStreamContent.updatePlayPosition` keeps
`currentTrackID` and requests the detail info when it changes. As on 3G+, nothing plays after a skip. Not done: the
3G+ `updateCapabilities` handling (no detail info: fixed text, no requests), since what our DSI reports as
`isDetailInfos` for the streaming controller is unread and a false would hide the metadata.

The stack's SDP records (`avrc_sdpAdd`) said AVRCP 1.0 although it implements the 1.3 PDUs on both sides
(`avctp_vendorCmd`, `avrcp_conn*`); they now say 1.3 (`0x0103`), so phones that gate metadata on the version send
it. Stay below 1.4: no browsing or absolute volume. A phone paired before may need re-pairing to see it.

Settings: on the AUX screen the SE soft key (event 134) goes to `AmplifierTLS` (AUX input level) and the SETUP key
(111, proxy 20138) to "Setup AUX". With `sourceChoice` (20167) 11, transition 20233 (SETUP) now goes to the
Bluetooth settings proxy 20139 (`SETTINGS_BLUETOOTH`), and its return (20241) to 20059 instead of the media setup.
The SE soft key ("Sound", `SK_SE` 134) keeps its stock transition 20102 for Bluetooth too: state 20059 is the main
state of every media source, and 20102 includes the tone app's `AmplifierTLS` (slot 20154). On stock AUX that menu
held only the input level slider; the tone app's Java has no AUX case, so the entries follow the active audio
connection. Not seen on the car yet what Bluetooth on c20 gets.

### Deferred / incomplete feature paths

- **Phone-side stop/restart and disconnect:** `a2dp_status_thread.c:116-125` still has the dead `c->state == 1`
  branch inside `state != c->state` / `state == 1`, and does not tear down on BT disconnect.
- **Java HMI edge cases:** `AudioStreamContent.java` skips `super.deactivate()`
  in `deactivate()`, and `BtKeys.keyReleased` does not check `audioMgr.isStandbyMuted()`; FF/REW is unwired
  (`nVAudio_send_command` only accepts cmd `0`/`1`); `ExternalSource.java:59` still sets `DEFAULT_CONTENT = 1`
  for source 11 until slot type 13 loads.
- **Reconnect & HFP preemption:** `CBluetoothPresCtrl.cc` has no `A2DP_SINK` reconnect list (ignition-cycle
  reconnect depends on the phone); HFP interruption/resume is untraced and hits `_restoreinput`/`nv_track_free`.
- **Persistent state caveats:** `mme_data.sql` only seeds `/dev/wms/player10` on a fresh MME DB;
  `BSSService.DeviceListFilename = /HBpersistence/bss_a2dp.ddb` starts with no existing paired devices.

### Verified complete / consistent in `main`

- **Build & packaging:** `Makefile`, `tools/pack_fw.sh`, `src/config/build.mk`, `src/lsd/build.mk` and all four
  `layout/*.pinned` files properly build and pack every changed binary, `lsd.jxe` and config file (`etc/pss.cfg`,
  `PSSBSSProcess.sh`, `lsd.sh`, `mme_data.sql`).
- **Native patch assumptions:** Every modified function is listed in its `.pinned` file; `s_095f44e0` is
  `"select fid from library where msid=%lld and ftype=5"`, `d_095fb50c` is `vtable + 8` (`0x879760c`, matching
  vptr), and `FUN_0879d0f0` dispatches to `setMedium`.
- **Auto-play audio-order safety:** `AudioStreamContent` inherits `AbstractMultiMediaContent.audioEstablished`
  (`:963-967`) and `audioAudible` (`:993-1003`), which call `play()` when `c20` comes up even if
  `updatePlaybackState(1)` arrived earlier.
