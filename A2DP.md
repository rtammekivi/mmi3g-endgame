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
| 1 Connect | Traced by reading: the HMI's listener and commands, MMI3GApplication's `CBluetoothPresCtrl` and its task queue (`src/MMI3GApplication/bt/`), the stack's GAP service table and MCtrl's connect and disconnect. The second connection of a boot fails on the car and reading did not find why (card 1098). |
| 2 Source appears | Traced end to end |
| 3 Select and play | Traced end to end, io-media included (`attach_input`, `nv_track_open`, `nv_track_prepare` in C) |
| 4 Audio | Traced as far as the io-media decoder and mixer route. The DSP side is asm and was not read. |
| 5 Transport control | Traced from MME down to the stack devctl switch, including the io-media status thread and command handlers. `avctp_sendKey`, `avctp_kick`, `avctp_vendorCmd`, `avctp_vendorRsp` and `avctp_chanEvent` are C. |
| 6 Track info | Traced end to end |
| 7 Interruptions | Only what falls out of 3 and 5. HFP preemption was not traced. |

## Logs without a PC

`tools/log_card.sh <card>` puts a script on the SD card that the MMI runs on every insert: `proc_scriptlauncher`
decodes `copie_scr.sh` from the card root into `/HBpersistence/copie_scr.sh` and runs `ksh` on it with the card's
mount path. The file is XORed with the keystream of `script_rand` (`src/proc_scriptlauncher/decoder.c`;
`tools/copie_scr.py`, checked against the first 64 bytes that the cards of 2026-11-13 used on the car); the libc `rand()` stream the first version assumed is wrong, which is why the
1098 and 1099 cards ran nothing. The script starts with `#!/bin/ksh` and remounts the card writable (`mount -u`).
It shows a blue "Copying" screen for 3 s while it starts (`showScreen -t 3`, in the background), and at the end, for
8 s, a green "Copied" screen when `done.txt` and `slog.txt` are on the card or a red "Failed" one when they are not.
`bin/showScreen` is the repo's build (`sdcard/showScreen`, `make showScreen`); the images are `lib/logs-*.png`. No
screen at all means the script did not run; blue and nothing after it means a command hung.

The original `showScreen` leaves the display broken until the MMI restarts: it shows the layer list `{40, 16, 19}`
(its own displayable, the HMI, the map) over whatever the HMI had, and its stop unregisters 40 and then asks for
the same list again. The layer manager has no call that reads the current list, and the HMI sends its own only on
a context switch. On `a2dp` the stop shows `{16}` (the HMI layer alone, display context 0) and unregisters 40 after it, so
`showScreen` differs from the original here (`showScreen.differs`). Car, 2026-12-10, with `{16, 19}`: on a menu
screen the map layer came up behind the HMI and stayed frozen until the reversing camera made the HMI switch
context and send its own list. `{16}` is right for every context without a second layer; on the map, camera or
video screens that layer stays away until the next context switch. `-t` works on the car.

The unit's `mkdir -p` creates one level only (`~/code/rudolf/car`, diag v1), so the script makes `logs` and
`logs/<n>` with one `mkdir` each; `mkdir -p logs/<n>` on a card without `logs` was why 1101 and 1103 wrote nothing
(blue, then red). A card is never a media source while it holds `metainfo2.txt` or `copie_scr.sh`: `etc/mme.conf`
lists both as `nosync` paths with storage type 18 (upgrade), so an MP3 on a log or update card stays greyed out.
Compare SD audio on a card without them. A card whose FAT is marked dirty still needs a check before it goes to the
car: `busctl call org.freedesktop.UDisks2 /org/freedesktop/UDisks2/block_devices/mmcblk0p1
org.freedesktop.UDisks2.Filesystem Check 'a{sv}' 0` answers `b true` on a clean volume; `Repair` with the same
arguments clears the mark.
Each insert copies `/fs/tmpfs/*.txt`,
`sloginfo`, `pidin`, the version and an `ls` of `/HBpersistence` into `logs/<n>/` on the card, `done.txt` last. For
USB it adds `usb.txt` (`usb -vvv`: every device the USB stack enumerated), `usb_mounts.txt` (the `/dev` nodes of the
stack and its block devices, `/fs`, `mount`, `df`) and `pidin_arg.txt` (the drivers running, with arguments). The
script needs the HMI up (section "If it does not boot" in `FLASHING.md`).

## Shell through the phone (adblink)

`efs-system/bin/adblink` (`src/adblink`) is an adb host on `libusbdi`. `PSSBSSProcess.sh` starts it at boot
with `devc-pty`, which the stock firmware starts only with the ASIX adapter. It takes any USB device with an
`ff/42/01` interface, the phone with USB debugging on. It signs the phone's token with the key in `etc/adbkey`
(made once in `.cache/adbkey` by `tools/adbkey.py`; a new key makes the phone ask again). If the phone doesn't
know the key yet, it sends `etc/adbkey.pub` for the "Allow USB debugging?" prompt. Then it asks adbd for
reverse forwards: the phone's `localhost:2323` is `ksh -i` on a pty, `2324` is `ksh` on pipes, `2325` is the
unit's telnetd and `2326` is the transfer service. Its log is `/tmp/adblink.log`. New efs-system files are
executable when their build output is (`tools/pack_fw.sh`). The boot hook restarts it 5 s after it exits, and it
exits when its descriptor on `/dev/io-usb/io-usb` stops answering `fstat` (io-usb restarted).

The transfer service (`-r 2326=xfer`) reads one request line and needs no shell on the MMI:

| Request | Reply |
|---|---|
| `push <size> <cksum> <octal mode> <path>`, then `<size>` bytes | `ok <cksum> <size>` or `error <cksum> <size> <reason>` |
| `pull <path>` | the file, then `\nadblink-end <errno> <cksum> <size> <message>\n` |
| `exec <command>` | output of `ksh -c` (stdin `/dev/null`, stderr merged), then `\nadblink-end <status> <cksum> <size>\n` |

`<cksum>` is POSIX `cksum`'s CRC. A push to a regular file writes `<path>.part`, fsyncs it, reads it back and
renames it over `<path>` only when length and CRC match; a push to a device (`/dev/null`) writes straight through.
The client keeps its side open until adblink closes the stream (no `nc -N`: socat turns a half-close into a full
close before the reply). `tools/mmi.sh` and `tools/termux/mmi` speak it for `run`, `log`, `pull`, `push` and `bench`.

Streams: every stream has its own thread on non-blocking descriptors, so a service that stops reading its input
stalls only its own stream. A WRTE from the phone is queued and acknowledged at once while the stream holds at most
one packet more than maxdata (at least 64 KB); beyond that the OKAY waits until the service has taken the data.
Output is read while a WRTE waits for its OKAY and goes out as one packet of up to maxdata. adblink offers
256 KB maxdata in CNXN; the phone answers with what it accepts (`online: ... maxdata` in the log). A CLSE from the
phone first writes what is queued, then ends the service's input (EOF on the `sh` pipe, `SHUT_WR` on telnet,
hangup on the pty) and waits up to 60 s for the service to exit before killing it. A service that ends its output
gets its last WRTE acknowledged before adblink sends CLSE. Each closed stream logs bytes and WRTE counts each way,
the duration and the rate; each session end logs how many USB transfers completed without the libusbdi callback.

USB: insert callbacks only record the device (per devno, with a generation count); the main loop picks a present
device that has not failed, so an insert during a session teardown, or a replug during the 2 s retry pause, is no
longer lost. An attach failure is retried 3 times per insert before the device is ignored until the next insert.
If the phone answers nothing within 5 s of CNXN, adblink sends CNXN again.

On the laptop, `tools/mmi.sh relay` prints the Termux relays, then `tools/mmi.sh shell|run|log|pull|push|bench`
finds the phone among the Wi-Fi neighbours, reconnects the shell and saves logs and files in `out/mmi/`. On the
phone, `tools/termux/mmi` does the same against its own localhost; logs land in `Download/mmi/`. It needs Termux
with `socat netcat-openbsd coreutils` and `termux-setup-storage`. Over a VPN, `mmi relay <vpn-ip>` prints and
remembers the phone's tunnel address for `MMI_HOST`.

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
   - `AudioStreamContent.enableControls()` is empty, so `AbstractMediaSource.enableContentControls()` does not
     start playback when the audio becomes audible.
   - If the native state update comes before c21, nothing calls `play()` again: Bluetooth screen, no sound.
   - Fix if seen: `enableControls()` calls `play()` for source 11.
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
   - `mme_data.sql` only seeds a new MME database. The update deletes the database backup (`FLASHING.md`), so a
     flashed card has the `player10` slot row; only files copied onto a running unit would miss it.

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
  after A2DP, but only where the HMI drives the connection: the Bluetooth menu (`ConnectAudioSourceCommand`, then
  `ConnectAvrcpTargetCommand`, which drops A2DP when AVRCP fails) and the pairing screen (`ExternalConnectCommand`,
  `ConnectAvrcpTarget2Command`). A phone that reconnects on its own gets AVRCP only when it opens it (card 1098
  adds a timer, see there). With 1, the stack's own AVRCP connection collides with the HMI's
  (`BSS_GAP_ERROR_DEFAULT`) and Java drops A2DP (car trace diag29). Keep 0.
- **HMI:** `CBluetoothPresCtrl` in MMI3GApplication has A2DP/AVRCP connect handling. It lacks the 3G+
  `MMI3GTelephone` additions: the "lonely AVRCP" rejection with a 5 s timer, the `A2DP_UserSetting` flag and the
  `A2DP_SINK` reconnect lists. Without them, reconnect after an ignition cycle depends on the phone (see 7).
- **History:** `history_event.c` (FUN_081d7484) records every 0x23 connect except SDAP. Not a gap.
- The stack's side is C now and was read for card 1098: `BssGap_CallServiceConnectCB` (the HMI's connect and its
  accept of an incoming service are this one call), `MCtrl_GcfMsgMgr_Event_ServiceConnectCB` (`sMCtrl_Connect`),
  `sMCtrl_Disconnect`, `a2dp_connEvent`, `a2dp_avdtpEvent`, `a2dp_ioCallback`, the `callA2dp*` helpers.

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
- **Loudness:** Bluetooth plays about 6 dB below the same track from SD. Plain stereo (`0xFEFF02F0` in the
  `pss.cfg` decoder features) left the gap unchanged in the car, so joint stereo stays and the DSP SBC decoder's
  channel mode is ruled out. AAC (card 1111, Pixel 9a, AAC-LC 44.1 kHz stereo, decoder type 1300) plays as loud as
  the SD MP3, so the 6 dB is lost in the DSP SBC decoder (type 1600) alone, not on the shared c20 path.
- **AAC sink** (played on the car with card 1111: LATM config in band, no drops logged over 40 s):
  - Default since card 1112: `PSSBSSProcess.sh` starts PSS with `pss_aac.cfg` (SBC and AAC endpoints) unless
    `/HBpersistence/a2dp_sbc` exists; the green menu A2DP screen sets (AAC off) or clears (AAC on) that flag.
  - The first value of each `AdditionalDecoders` pair is the A2DP media codec type, not a SEID: it becomes the SEP's
    codec type (`a2dp_connRegister` → `avdt_capsEncode`), `a2dp_cmpSeid` allows one endpoint per type, and
    `avdt_sepAdd` numbers the SEIDs itself. An AAC endpoint is one more pair, e.g.
    `BSS_A2DP.AdditionalDecoders = 0, 0xFFFF02F0, 2, 0x80018C83E800` (MPEG-2 AAC LC, 44.1 and 48 kHz, mono and
    stereo, VBR, 256 kbit/s). `a2dp_addEndpoint` copied the caps into 4 bytes; it now allocates their length.
  - Configuration: `avdt_rxConfig` only checks the codec type against the SEP and keeps up to 6 bytes; nothing
    checks the values against the caps. `a2dp_codecParams` already reads AAC rate and channels.
  - Codec to io-media: the accept response carries the configured codec type (`a2dp_ioCallback` case 7) into MCtrl's
    `codecType`, `MCtrl_MediaOpen_Call` passes it to the MediaPlayer, and its ConnectionState sets MediaRm `+0x240`.
    `0x400c0520` reports codec type + 1: SBC 1, AAC 3; rate 0 (44.1 kHz) or 1 (48 kHz) from the AAC configuration.
    The car-connect path (`sMCtrl_Connect` state 6) only computes SBC configurations, so it resets `codecType` to 0
    before `MCtrl_BssA2dpConnect_Call`; AAC needs the phone to configure the stream.
  - Media packets: SBC loses the RTP header and the one-byte SBC payload header. AAC (RFC 3016 LATM, no payload
    header) keeps the whole RTP payload behind a 2-byte big-endian word: bit 15 the RTP marker (set on a complete
    AudioMuxElement or its last fragment), bits 0-14 the payload length. A ring entry is one packet, but
    `nv_bt_src_read` reads through stdio in 64 KB blocks, so io-media sees a byte stream and needs the prefix.
  - `a2dp_evMediaData` drops a packet that would not fit a q0 buffer (`AudioSinkN` in buffsize). The AVDTP L2CAP
    MTU is 672 (`avdt_conn.c`), so an RTP payload is at most 660 bytes and 662 with the prefix; a 256 kbit/s frame
    (about 740 bytes) does not fit one packet.
  - What AACDEC gets from io-media for files: MP4/m4a is the only AAC source found in the C (`nv_es_probe` sets `mp4a`
    to audio type 4, `nv_es_src_get_ainfo` maps it to decoder format 32 = `CMediaAudioAacDsp`, create `FUN_080dadc0` in
    the factory table). Each sample goes out as it is in the file: a raw AU per buffer, with a valid PTS
    (`nv_es_read_video`, `aacdec_data`), one type-1 DSP packet per AU. No ADTS header and no AudioSpecificConfig:
    `nv_es_read_audio` would send the DSI first, but `nv_es_probe` clears `need_audio` (the asm stores 0 at +0x74). The
    decoder's start (slot 5, `media_e_configure.cc` `FUN_080dad40`) runs `fp_base_configure` and then sends a 44-byte
    codec config with only +8 = sample rate (conf +0x10) and +32 = 0 set; the rest is stack garbage. So AACDEC learns
    object type and channels from the raw stream alone and is told only the rate.
  - io-media side: `0x400c0520` mode 3 → `BT@<rate>.16.2.AAC:` (`wms_bt_rate.c`, `nvaudio_track_prepare.cc`),
    `nv_bt_src_parse` maps AAC to format 32. `nv_bt_src_read` then calls `nv_bt_src_latm.c`: it joins prefixed
    packets up to the marker, takes the StreamMuxConfig in band (audioMuxVersion 0 or 1, one subframe, program and
    layer, frameLengthType 0 or 1) or, when the first element is a bare PayloadLengthInfo that fills the packet
    exactly, out of band. It delivers one raw AU per buffer with no PTS, as for SBC. Drops and configs log to
    `/fs/tmpfs/iom_dbg.txt` (`latm ...`). Unverified on the car: whether AACDEC plays without PTS, and whether it
    copes with an ASC other than AAC-LC.
- **Where a skip's old audio waits** (1-2 s of the old track played after a skip):
  - Stack: q0-q4 and the MediaRm ring. io-media reads as fast as packets arrive, so the ring is near empty.
  - io-media source: the buffer in flight. SBC read 64 KB per buffer (`fread(.., 0x10000)`, about 1.6 s at 330
    kbit/s) and now reads 8 KB (0.2 s); AAC delivers one AU per buffer. The pool (`CBuffersFixed`, 320 × 64 KB)
    is only free buffers, not a queue.
  - Decoder input queue: `FileAudio` deliver → `nv_enc_write` → the `CMedia` worker's queue (`+0x78`), then
    `dsp_send_data` into the DSP ring (32 KB, about 1.4 s of AAC at 180 kbit/s). In steady state the ring stays
    as full as the start-up burst left it, so that is most of the delay.
- **How a file source flushes** (`nv_file_audio_set_position.cc`, `nv_file_audio_play_stop.cc`,
  `nv_file_audio_set_speed.cc`, all C++): clock Stop (DSP avsync abort), demux stop, `enc.Flush`, seek, clock
  Start, demux start.
  - `enc.Flush` (`FUN_080e0520`) is the decoder's slot 17, which posts message 2 to the `CMedia` worker and waits.
  - The worker (`NvVsink::process`, `nv_vsink_proc.cc`) releases every queued input buffer and calls `do_flush`,
    which aborts the DSP codec (`dsp_codec_abort`: command 0x4007, then `dsp_codec_reset`). The next send is then
    "first after reset" and sends codec command 11 before its data.
  - Demux stop (`nv_src_exec` cmd 1) runs on the source thread between reads; for `CDemuxBts` it only releases the
    read but undelivered buffer (vtable slot 20, `nv_bt_src_release`). `nvaudio` holds the stop mutex (`+0x14`)
    around every call into `graph->audio`.
- **Track-change flush** (not yet on the car): `nv_file_audio_flush` (`nv_file_audio_flush.cc`) runs the same
  sequence without seek and demux: clock Stop, `enc.Flush`, clock `Start(start, 0)`, `SetRate(speed)`, the
  non-seekable branch of SetSpeed. Only for a running `FileAudio`.
  - The demux is left alone: its stop waits for the source thread, which can sit in a read parked on an empty ring
    (phone suspended after the skip) until audio comes back, with the stop mutex held. Cost: the one buffer read
    before the flush still plays (AAC one AU, SBC up to 8 KB).
  - The source thread and the LATM parser keep running: a read always ends on an AU boundary and the parser keeps
    no partial frame between reads, so its stream config stays valid and is not reset (a reset would drop in-band
    AUs until the next StreamMuxConfig). AACDEC and SBCDEC restart from the codec reset; an SBC buffer that starts
    inside a frame needs SBCDEC to resync on the next sync word.
  - `a2dp_flush.c`: `a2dp_flush_request` stores the reason and wakes `a2dp_status_thread` (its `bt_cond`);
    `a2dp_flush_run`, at the top of the thread's loop, takes the stop mutex and flushes when the graph plays
    (`c->state == 4`) and has `graph->audio`. A request with no Bluetooth graph, or from before the thread
    started, is dropped. A skip while paused does not flush.
- **Flush and latency trace** (`iom_dbg.txt`):
  - `flush req reason=<next|prev|trackchg|ff|rew|scanend|seek> graph= q=<bytes>/<buffers>` when a flush is asked
    for.
  - `flush reason= dropped=<bytes> bufs=<n> r= wait=<ms> took=<ms>`: dropped is what io-media had read but not
    yet written to the DSP ring, r=1 means `FileAudio` was not running.
  - `dspabort type= used= size= sent=`: DSP ring fill at the abort (any codec abort, also on close and file seeks).
  - `dspfill type= used= size= q= sent=` every 2 s: ring fill and io-media's queue. Latency is about
    `(used + q) / byte rate` (SBC bitpool 53: 41 KB/s, AAC at 180 kbit/s: 22 KB/s).
  - `send` and `dsp` lines now cover the first 8 KB after each codec reset (was 1 MB), then one per MB.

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
- **Skip flush** (section 4, not yet on the car):
  - Car: `nVAudio_send_command` asks for a flush (`next`, `prev`) right after `MM_WMS_NEXT`/`PREV` (devctl
    `0x50e`/`0x50f`) returns.
  - Phone: `sMediaRm_EvntMediaTrackChange` raises status bit 256 with 16 only when the old track stopped more than
    3 s before its end (`a2dp_track_flush` in `sMediaRm_EvntMediaPositionChange.c`), so a track that runs out is
    not cut and gapless albums stay gapless. The `0x400405c8` read clears 256 with 16 and 32, and `wms_poller` asks
    for a `trackchg` flush on it. `a2dp_dbg.txt` logs `trackchg <position> <duration> <flush>`.
  - What the Pixel 9a sends around a track change (`psslog` of 2026-12-12), natural end and phone skip alike:
    PLAY_STATUS PAUSED, PLAY_POS 0, TRACK_CHANGED, a second TRACK_CHANGED 0.3 s later (once a third after 0.9 s),
    PLAYING; no AVDTP suspend. Position updates come about once a second. So at the track event the position is
    already 0, and the old track's last position has to come from before that drop: `a2dp_track_flush` uses the
    position before a drop to below 1 s if that drop came within 3 s. Its duration is the old track's, as the track
    event clears `valid` before the next fetch. Track events within 1.5 s of the last one never flush.
  - No duration (YouTube videos answer duration 0) means no flush: a natural end and a skip look the same then,
    and the natural end happens every track. A skip on the car still flushes from the key.
  - Replay of the 2026-12-12 logs through these rules: the natural end at 664.5 s (position 442115 of 443000)
    does not flush (the first version flushed twice there: once for the track, once as a backward seek); the
    phone-side change 13 s into a track at 149.8 s does.
  - A car skip flushes twice: at the key, then on the phone's track event. The second drops what arrived in
    between, the end of the old track and up to that event's delay of the new one.
- **Seek flush** (not yet on the car):
  - Car: the control filter's fast forward and rewind slots (`wms_cmd_510`/`wms_cmd_511` in `wms_metadata.c`,
    devctl `0x510`/`0x511`) ask for `ff`/`rew` after the devctl, and the resume slot (`wms_cmd_50d`, `0x50d`) asks
    for `scanend` when a scan came before it. Whether MME's speed change on this graph (`nv_set_speed`) reaches
    these slots was not read.
  - Phone: AVRCP has no seek event. `sMediaRm_EvntMediaPositionChange` compares each position with the last one
    and the ticks since (`StarRec_PAL_GetTickCount`, ms) and raises status bit 512 with 32 when it moved forward
    more than 2 s past the elapsed time or back more than 2 s. A pause (position standing still) is not a jump.
    A drop to below 1 s is never a seek (the Pixel sends it before every track event) and is kept for the track
    decision; the first 3 s after a track event are not compared (on 2026-12-12 the Pixel reported 0 and then
    11947 a second later). A track event restarts the comparison. The `0x400405c8` read clears 512, and
    `wms_poller` asks for a `seek` flush on it.
  - `a2dp_dbg.txt` logs every position update as `pos <position> <delta> <elapsed ms> <jump>`, jump 1 a seek and 2
    a drop to the start. A seek is only caught when the phone sends a position update for it; if its updates come
    only at the interval, the flush is up to one interval late. A jump back to the start of the same track (a
    previous that restarts the track) does not flush.

## 6. Track info

Hops: AVRCP element attributes → stack devctls `0x40010564..67`, `0x40040568/69` → `wms_metadata.c` → io-media
metadata event → MME `handle_iom_ev_metadata` → DSI → Java.

- io-media `wms_metadata.c` (`wms_meta_read`) reads all six fields. The stack switch has range cases for
  `0x40010564..` and `0x40040568..`. Consistent.
- **Nothing in io-media calls that reader (stock):**
  - `wms_meta_read` is slot 0 of the `wms_control` filter's `MediaMetadataReader` interface (`0x082c4800`). The only
    lookup of that interface is `MmFindMetadataReader` (`0x08087900`), and the binary has no call to it: no branch,
    and its address is only in the dynamic symbol table.
  - The player takes a track's tags from a file parser instead: `nv_track_open` → `nv_track_load_info` →
    `mm_file_meta` (`AoOpenFilespec`, `AoFindMetadataParser`). For the Bluetooth track it skips even that: after
    `MmStart` the track has flag `0x1000`, which is in the `0x10e4` mask that sets `0x100000` (no metadata).
  - `nv_track_next` then sends event 14 with no data, `nv_track_get_info` answers 0 for a `0x100000` track, and MME's
    `handle_iom_ev_metadata` stops at "Failed iom_get_track_info". `nowplaying` is never written.
  - The reader's keys would not have fitted either: it stores `Title`, and `mm_get_tags` asks for `Name`.
- **The track-change event has no listener (stock):** the poller turns the stack's track bit (16) into filter event
  4 (`wms_notify`, the `MediaEventProducer` interface). A producer only gets `MmEventPost` attached when the graph
  has a subscription for one of its events (`ev_routes_build`), and the only subscriptions are the graph's own for
  2 (state) and 5 (error).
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
- **Track info frozen for a minute (card 1111, 2026-12-12, Pixel 9a, AAC):** reported as "does not follow the
  track while another screen is open". The screen plays no part:
  - The HMI got a `[MS Bluetooth] received detailInfo update` within 2 s of every successful fetch, and none
    otherwise. `AudioStreamContent` keeps its source listener until the content type changes
    (`ContentManager.setActiveContent`), and `showTrack` writes the models whether or not the screen is visible.
  - Each freeze starts with a lost `GetMediaInfo` reply. psslog: `TRACK_CHANGED` at 918.113, `CALL
    BSS_AVRCP_GetMediaInfo` at 918.123, a second `TRACK_CHANGED` at 918.142, then `avrcpGcfCallback(): error when
    appending result.` and no `RESP`. The phone sends its track events in bursts of two or three, 20 ms to 1 s
    apart. A burst that lands between the call and its reply loses the reply.
  - In `a2dp_dbg.txt`, `MediaRm_FetchThread` waited out the 60 s timeout (`metafetch 1 1 0` at 977, `0 1 1` at 979).
    `fetch` stayed set the whole time, so the polls (`meta … 0` every 2 s) and the track changes at 925, 928, 934,
    959 and 961 started no call. The same happened at 806-866, 2049-2109, 2174-2233 and 2514-2574.
  - Replies otherwise take 15-104 ms (56 calls in psslog).
- **Fix:**
  - `GetMediaInfo` waits 1 instead of 5. libscp_core's `SysCallMgr_Send` counts `ceil(timeout × 1000 / 500)` ticks
    of a 500 ms checker, so the call expires after 0.5 to 1 s.
  - `MediaRm_FetchThread` repeats a failed call as well as a stale one, up to three calls (`metafetch 0 2 1` after
    a lost reply).
  - If all three fail, the next 2 s poll starts a new fetch.
- **Open:** after the skip at 2818 (`cmd=50e`), no `trackchg` came in the 73 s before the logs were pulled.
  `psslog_02.log`, which covers that time, is not in the set.
- **Logging:** `iom_dbg.txt` keeps `meta` lines up to 1.2 MB. In this run the DSP trace filled the 600 KB at t=106,
  which cut off the io-media side.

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
- Track info: the metadata devctls answer 89 until AVRCP is connected (`handle != -1`), and on 1097 AVRCP came up after the graph with no track bit after it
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
  `callA2dpAcceptCb` and `a2dp_writeAbortAddr`; `a2dp_connDiscover` is the reject (0x81).
  - `conn48 <i> 1 <count>`: no free sink slot, the first session's `active` was never cleared (`a2dp_streamClose`
    or the io-close arms of `a2dp_ioCallback`).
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

Card 1099 (2026-12-08; 1098 on the car: audio and the media keys work, no track info):
- Track info stops in io-media, see section 6: the AVRCP reader is never called and the track event is never
  subscribed. The lines above that say io-media reads the metadata devctls were wrong; no `meta` line can have come
  from it.
- `a2dp_load_metadata` (`a2dp_set_device.c`) reads the control filter's `MediaMetadataReader` and fills the track's
  tag frames (title, artist, album, genre as `UTF8`, track number), sets `0x4000` and clears `0x100000`.
  `nv_track_open` calls it for a graph with an MMF handle instead of setting `0x100000`.
- `a2dp_set_device` subscribes the graph to event 4 before `MmFinalizeGraph`. The handler (poller thread) loads the
  tags again and sends event 14 when the track is current and MME asked for metadata events. The stack raises the
  track bit on an AVRCP track change and when the AVRCP handle arrives, so both cases reach MME.
- A metadata devctl with `valid == 0` makes the stack ask the phone (`MediaRm_BssAvrcpGetMediaInfo_Call`, up to 60 s)
  from the resource manager's thread. Not known whether that holds up the audio reads.
- Trace, all in the files `tools/a2dp_logs.sh` copies:
  - `iom_dbg.txt`: `meta subscribe r=` (0 expected), `meta load next= n= track= title= artist=` (n is the number
    of text fields), `meta trackev r= emit= evflags=`, `meta noreader`, `meta readfail`.
  - `a2dp_dbg.txt`: `meta <devctl> <handle> <valid>` for each string devctl, `trackchg` for the phone's track event.
  - `slog.txt`: MME's "Failed iom_get_track_info" or "Got track info for track_id ...; expected ..." when it drops
    the event; nothing when it writes `nowplaying`.
- Reading a run:
  - no `meta load`: the graph did not start, or `noreader`/`readfail` says why.
  - `meta load ... n=0` and `meta 564 -1 ...`: AVRCP was not connected yet; a `meta trackev` should follow the
    `connstate` line with a handle.
  - `n=0` with a handle: the phone gave no attributes (`valid` stays 0 when the call fails).
  - no `trackchg` after a skip: the phone's track notification does not reach MediaRm, so only the first track shows.
  - titles in `meta load`, `emit=1`, no MME error, and still only the placeholder on the screen: the HMI side (the `nowplaying` detail query of
    `CPMediaPlayerDefaultCtrl::requestTrackInfo`, or `AudioStreamContent`), which has no trace of its own.

- The AUX screen was empty on 1098, without the placeholder text: `mediaMvAuxMain` bound the label to model 20126
  but left it out of `setViews`, and a screen only passes model updates to the widgets in that list (`ScreenWidget`
  matches `getModelID` over `views`). The label is in the list now. The 1097 list widget had the same gap.

Card 1100 (2026-12-09; 1099 on the car: still no track info, next/previous sometimes hang, once 30 s until audio
started while the phone played; no logs, `copie_scr.sh` did not run):
- The hang and the late start fit 1099's own change, not seen in a log: MediaRm's resource manager is one thread
  (`MediaRm_ResMgrThread`), and a metadata devctl with `valid == 0` ran `MediaRm_BssAvrcpGetMediaInfo_Call` on it,
  which waits for the phone (limit 60). Until it returned, no read and no transport devctl was served; a failed call
  left `valid` at 0, so each of the six devctls of one read waited again. 1099 was the first card whose io-media
  sent these devctls, in `nv_track_open` before the audio starts and on every track event.
- 1100: the metadata and time devctls never wait. With `valid == 0` they answer empty and start one detached thread
  (`MediaRm_FetchThread`) that makes the call; when it succeeds it raises the track bit, so io-media reads again and
  gets the fields. A read that begins while the call runs (devctl `0x565`, the first of a read) repeats the call
  once it is done. State is two words behind the debug block at `dev + 0x21c` (the patch pages are read-only).
- `a2dp_dbg.txt`: `metafetch <result> <calls> <valid>` when the thread ends; result 1 is a failed call.
- Removed on 1100, since SBC through the DSP's decoder is what plays: `pss_pcm.cfg` and the `/HBpersistence/a2dp_pcm`
  switch (the stack's own decoder never gave audio), the timestamp `dsp_send_data` made up for PCM blocks without
  one and the mark `lpcmdec_data` set for it (WAV and other LPCM sources are stock again), and the switches
  `a2dp_rate0`, `a2dp_norestart`, `a2dp_nopts`, `a2dp_pts0`. Their default branches stay: Configure sets rate 1 for a
  `BT@` URL, and a set-speed of 1.0 on a non-seekable source restarts the clock. The notes above that name these
  files describe the earlier cards.
- Why the phone's attributes did not arrive on 1099 is not known. `metafetch 1` says the call fails; `metafetch 0`
  followed by `meta load ... n=0` in `iom_dbg.txt` says the phone answered with nothing.

Card 1101 (2026-12-10; 1100 on the car: audio, pause through mute and next work, the AUX placeholder shows; no
title, next pauses the phone before it changes track, Bluetooth about half as loud as the radio; no logs, the card
had the FAT dirty mark):
- Next, read down from the key: `BtKeys.keyReleased` → `nextTrack()` → DSI `skip(0)` → `requestSkip` →
  `m_player->skip` → `skipOnPlay` → `mmeNext` → `_msgnext` → `iom_send_command(0)` → `MM_WMS_NEXT` → devctl
  `0x50e` → `MEDIA_COMMAND_NEXT` → `sMediaPlayer_SendCommand` → one `BSS_AVRCP_KEY_FORWARD` `PRESS_RELEASE`. No
  pause in that chain. The stack sends no key of its own (play status and track events only update `playStatus`
  and raise status bits), and the control filter's status is local (`flags`, set by its own start/pause/stop), so
  `a2dp_status_thread` does not react to the phone.
- A pause key needs devctl `0x50c`, which io-media sends only for speed 0 from MME (`nv_set_speed` → `MmPause`).
  Not read: the main FSM's skip trigger in MMI3GApplication (asm). Candidate in the HMI: the audio management
  suspends c20 around the skip, `ConnectionState.pause()` → `audioSuspended` → `pause()`, then `audioResumed` →
  `play()`.
- Mute is stock: the mute connection (8) suspends the source's connection, `audioSuspended` pauses, `audioResumed`
  plays.
- The main FSM's skip trigger (`FUN_08404140`) calls `skipOnPlay` in PlayRequested, PlayConfirmed and PlayOnHold and
  the paused variant in PauseRequested and PauseConfirmed; nothing pauses first. On `MME_EVENT_NOWPLAYING_METADATA`
  (41, now sent on every AVRCP track change) `processMetadataAvailable` calls `doSetAutoPause(autoPlay ^ 1)`, a
  no-op while auto play is on.
- 1101 adds trace (and the volume lock and title poll below). The transport devctls were already logged in `a2dp_dbg.txt`
  (`50c` pause, `514` stop, `50e` next, with pid, tid and time). `lsd.sh` logs `App.Media.Main=6`, `App.Media.DSI=6`, `App.Media.HMI=5`, `App.Media.Audio=5` and
  `App.Bluetooth.Main=4` to slog (DSI `skip`, `pause`/`resume`, `[MS-11 ConnState]`, `requestDetailInfo` and
  `responseDetailInfo`). `pss.cfg` writes the stack's GCF messages to `/tmp/psslog*` (5 files of 600 KB), which
  the log script copies: every `BSS_AVRCP_SendKeyCmd`, `BSS_AVRCP_GetMediaInfo` with the phone's answer, and the
  phone's `BSS_AVRCP_TRACK_CHANGED` and `BSS_AVRCP_PLAY_STATUS_CHANGED`. The stock comment warns that GCF tracing
  costs performance; turn it off again (`MonitoringEnable = 0`) once the title works.
- Mute then unmute on 1100 paused the phone, and after the second press the sound stayed away until the volume was
  turned up. In the HMI mute is connection 8 only (`ToneAppBase.toggleOnOffButton`), nothing sets a volume; c20 is
  paused (`audioSuspended` → `pause()`) and on its restart `AudioManager.startConnection` asks for the fade-in at
  once (`isReadyToFadeIn`) and `audioResumed` plays. Why the level stays down is in the native audio management,
  not read. 1101 also logs the four `App.Tone.*` channels (connection 8, `updateVolume`).
- The phone used on 2026-11-13/14 sent track, play status, position and player setting notifications (old
  `psslog` files), so it speaks AVRCP 1.3; `BSS_AVRCP_GetMediaInfo` was never called in those runs.
- Level: phones below AVRCP 1.4 scale the samples by their own media volume before SBC, and nothing between the
  DSP's SBC decoder and c20 differs from an SD file. Compare an MP3 from SD (a card without `metainfo2.txt` and `copie_scr.sh`) against
  Bluetooth at the same MMI volume before changing anything. A gain without decoding is possible: +1 on every SBC scale
  factor is +6 dB (the frame CRC covers them), and it clips a stream that is already at full scale.
- Unmute at 0: the native mixer's `CAudioMixer::incVolume` (`FUN_0837b230`) has an implicit demute. With the
  entertainment mute active and the knob turned up it takes the old volume as 0, stores 0 plus the steps and
  releases the mute. The HMI's own path (`MenuVolumeHandler.changeAudibleVolume`) releases connection 8 and keeps
  the level, but only if `hasFocus(8) && isStarted(5)`: the volume lock (connection 5), which file sources hold
  while paused and content type 7 never did. `AudioStreamContent` now requests the lock in `audioSuspended` and
  releases it in `audioResumed`, `audioAudible` and `deactivate`, for Bluetooth only. Not explained: why the second
  mute press did not release connection 8 (tone ids 655600 release, 655601 request in slog).
- Level, the place to turn it up: the per-connection InputGainOffset (-13..13, engineering menu Audiomanagement →
  InputGainOffset, `CPAudioManagementDevCtrl::setAttributeInputGain`). Bluetooth plays on c20, the "MU MFP" row
  ("MU BT Device" is c21, unused). The HMI's input level slider (`InputGainOffsetHandler`) is enabled for
  connections 16 and 17 only (`DSIAudioListenerFull.startConnection`).
- Skip pause, ruled out: a gap in the stream (a parked read never returns empty or an error to the decoder).
- Title, by reading: pinned lists, struct offsets, reader keys, frame order, the fid gate (`attach_input` sets input
  and `pos.start` to 1), the hand-built transaction's vtable and the Java forwarding all agree. Weak points: a
  failed `BSS_AVRCP_GetMediaInfo` was final until the next track event (bit 16 only on success; the stack's AVRCP
  client has one request buffer and answers busy while it talks to the phone, which is exactly at connect and
  track change), and the graph's event 4 was the only way a fetched title reached io-media
  (`MmFinalizeGraph`'s result is ignored, a null `dev->notify` drops the bit). `a2dp_status_thread` now calls
  `a2dp_poll_metadata` every 2 s while playing: the read restarts a failed fetch in the stack (`MediaRm_InfoReady`),
  and a changed title or artist emits event 14 (`meta poll` in `iom_dbg.txt`). Unread: whether
  `m_folderCtrl + 0x408` is set when the folder controller was never active, and the DSI adapter's field mapping.
- Reading the 1101 logs: `metafetch 1` is the phone or the busy client; `metafetch 0` with `meta poll` but no `meta
  trackev` is event 4; a `meta poll` with a title and still the placeholder is MMI3GApplication or Java.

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
whatever the entry id, while Bluetooth is the active medium. `AudioStreamContent` requests it on activation and on
`responseDetailInfo` sets `trackNameLabel` (cluster) and `ipodTitleLabel` (20126): title, artist and album on three
lines ("-" when empty). Without a title, and for other AUX sources, it holds text 27193. Unconfirmed: that the
DMS re-runs the live query when `mmetemp.nowplaying` changes, and that the phone sends AVRCP 1.3 metadata.

The stack's SDP records (`avrc_sdpAdd`) said AVRCP 1.0 although it implements the 1.3 PDUs on both sides
(`avctp_vendorCmd`, `avrcp_conn*`); they now say 1.4 (`0x0104`) with category 2 (amplifier) in the features
(`0x0003`), so phones that gate metadata on the version send it and phones use absolute volume. No browsing. A phone
paired before may need re-pairing to see it.

Card 1103 (2026-12-11, not yet run on the car; 1102 had the same stack side behind a device node the HMI polled),
absolute volume (AVRCP 1.4): the phone stops scaling its samples and sends its volume to the car.
- Stack (`avctp_vendorCmd`, the phone's commands arrive on the controller's own AVCTP instance): GetCapabilities
  lists event `0x0d`; RegisterNotification `0x0d` answers INTERIM with the car volume and the label goes to the
  absolute-volume state, not to `used[]`: that table also holds the labels of the car's own outstanding commands
  and notifications, and a phone label that collides with one would be rejected. SetAbsoluteVolume (`0x50`)
  answers ACCEPTED and stores the value.
- `a2dp_absvol.c` holds the state (volume 0-127, the registered connection and label, the GCF destination, whether
  io-media is streaming). The pinned build has no writable sections of its own, so the state hangs off the player's
  MediaRm device (`dev + 0x21c`, the struct `a2dp_dbg` uses), found from the stack through `MediaRm_rings[]` (the
  ring whose notify is `MediaRm_ReplyPending`). The phone's connection counts as live while its channel is in
  `avct.chans` and its state is 5 (connected).
- GCF: `AVRCP_GcfInit` registers two calls after the stock table. `BSS_AVRCP_RegisterAbsoluteVolume`
  (`destination:STRING`) stores where events go; `BSS_AVRCP_SetAbsoluteVolume` (`volume:INT`) is the car's
  volume, and when it differs while streaming the stack sends CHANGED on the registered label (the phone registers
  again; a CHANGED the busy vendor packet refuses goes out with the next call). A SetAbsoluteVolume from the phone
  while streaming becomes the event `BSS_AVRCP_ABSOLUTE_VOLUME` (`volume:INT`) to that destination. Streaming
  starts with the first data `MediaRm_io_read` hands out (the car's volume goes to the phone then) and ends when
  the player device has no reader left (`MediaRm_io_close_ocb`). Calls and the stack take `BSS_Lock`.
- MMI3GApplication: `CSGAvrcpVolumeApi` (`bt/CSGAvrcpVolumeApi.cc`) is a `CGcfApiBase` client on its own SCP link
  (`AvrcpMOCCADevice`, `pss.cfg` HostAgent entry 31, like `BluetoothMOCCADevice`), created by the first volume
  report of the active entertainment connection (`CAudioManagementPresCtrl::m_entConnection`, +0x3b8). The
  hook is in `CPSoundSettingsHandler::statusResponseVolumeLevel`, which publishes every entertainment volume to
  `SPHSound` (the HMI's `updateVolume`); it passes the level and the amplifier's range (`volumeMin`/`volumeMax` of
  the devctrl proxy, the HMI's `updateVolumeRange`). The client maps the level to 0-127 and sends
  `SetAbsoluteVolume`; the phone's event is mapped back and posted with the `SPHSound` proxy's `setVolume`
  (`FUN_091acf54`, message kind 15), the request the HMI's `DSISound.setVolume` makes. The level the phone asked
  for is reported back as the phone's own value, so no CHANGED echoes. Calls go straight to the link
  (`Ctemicscpapi::send`), not through `executeCall`, since the hook runs on the audio management thread.
- `tools/pinned.py` places new `.bss` (the client pointer) after the data segment and grows its `p_memsz`.
- Not seen on the car yet: that `AvrcpMOCCADevice` registers with HostAgent entry 31, the amplifier's range, and
  whether a `setVolume` from inside MMI3GApplication shows the volume bar.

Card 1104 (2026-12-11, not yet run on the car; 1103 on the car: the phone's slider no longer changed the level, so
the phone had registered for absolute volume and stopped scaling, and nothing reached the car; still no title):
- 1103's client could never run: `new CGScpApi("ReaderThreadAvrcpVolume", ...)` goes through `Ctemicscpapi::init`
  (`0x089ead44`), which asks `hbGetProxy` for the role `<thread>_rule.temicscpSAC`. Reader threads have fixed roles in
  the built-in HB config (`ReaderThreadBluetoothDevice_rule.temicscpSAC` at `0x093d138c`); a missing role is
  `hbFatalError` and `abort()`. HostAgent itself reads `RegfSvcList_N` up to the first gap (`HostAgent_Init`), so
  entry 31 was not the problem; it is gone again.
- 1104 puts `CSGAvrcpVolumeApi` on the stock Bluetooth link (`BluetoothMOCCADevice`, made by `FUN_0847f884`):
  `CGScpApi::connected` (`gcf/CGScpApiDispatch.cc`) creates it, not owning the link, before it runs the apis'
  `onConnected`, so it registers (`BSS_AVRCP_RegisterAbsoluteVolume` with that destination) at link-up instead of on
  the first volume report. It adds its event handler only once connected, so the base class's 60 s registration
  timer never starts. The stack's `BSS_AVRCP_ABSOLUTE_VOLUME` comes back on that link; `mapGCFMessageToApi` hands
  events to every api, and the stock Bluetooth api ignores the unknown name.
- Both `CPSoundSettingsHandler` hooks (`statusResponseVolumeLevel` and `volumeRange`) record the owner and the
  range, and the phone's volume reads the entertainment connection from `+0x3b8` when it arrives, so it no longer
  waits for a knob turn.
- Track info: `requestTrackInfo` took the DMS facade from the folder controller (`m_folderCtrl + 0x408`), which its
  `setActive(0)` (`FUN_087c0a64`) clears when the default controller takes over, so every Bluetooth request got the
  empty answer. It now gets the `mme` facade itself (`FUN_08f5b488`, as the folder controller does) and restarts the
  detail query on every request. The query is not live: the row handler (`FUN_087cd438`) only marks it finished,
  the cookie stays set and `start` refuses while it is (`isBusy` is `cookie != 0`), so the request stops it first
  (`FUN_087cce88`). `AudioStreamContent` asks again on every play
  state change and when the audio becomes audible.
- The log card makes `logs` and `logs/<n>` with one `mkdir` each (section "Logs without a PC").

Settings: on the AUX screen the SE soft key (event 134) goes to `AmplifierTLS` (AUX input level) and the SETUP key
(111, proxy 20138) to "Setup AUX". With `sourceChoice` (20167) 11, transition 20233 (SETUP) now goes to the
Bluetooth settings proxy 20139 (`SETTINGS_BLUETOOTH`), and its return (20241) to 20059 instead of the media setup.
The SE soft key ("Sound", `SK_SE` 134) keeps its stock transition 20102 for Bluetooth too: state 20059 is the main
state of every media source, and 20102 includes the tone app's `AmplifierTLS` (slot 20154). On stock AUX that menu
held only the input level slider; the tone app's Java has no AUX case, so the entries follow the active audio
connection. Not seen on the car yet what Bluetooth on c20 gets.

Card 1098, added on 2026-12-06 before it ran on the car (the session above is the one to run):
- Reconnect, taken from the 3G+ branch: when the Bluetooth slot comes back while source 11 is active and the
  content type stays 7, `ExternalSource` activates the content again (`contentTypeChanged`), so
  `AudioStreamContent.activate()` plays and asks for the track without a source change; the active-media update
  demutes a Bluetooth source that is still muted. `AudioStreamContent.updatePlayPosition` stores a new entry id and
  asks for the track's detail again (`requestTrackInfo` answers a repeat from the running `nowplaying` query).
- AVRCP from the HMI. The phone's own AVRCP connect is accepted since 1092 and worked on 1093 to 1097; on 1097 it
  came 16 s after the stream, and until then play, skip and the metadata devctls answer 89. `BluetoothDefaultListener`
  now starts a 5 s timer when a device's audio source (1024) becomes connected. When it fires and 1024 is still
  connected, 262144 is known for the device and not connected, and no Bluetooth command list is active, it issues
  `ConnectAvrcpTarget2Command` (the pairing screen's silent connect: a failure is only logged). Up to three tries,
  5 s apart. `/HBpersistence/a2dp_noavrcp` turns it off (read at every timer, no restart needed).
  - In MMI3GApplication it is an ordinary `requestConnectService`: answered OK at once when the service is already
    connected, else one `CBTTaskConnectService` in the task queue. Like every connect from the HMI it postpones the
    car's own reconnect. A failed one is not retried (only HFP and SAP are), touches the reconnect lists only for
    the reconnect task, and cannot reach the branch that removes a pairing (weak link key, SAP only).
  - Cost: the queue runs one task at a time, so the accept of another incoming service waits while this connect
    runs (the task's limit is 95 s).
- The path of a connect, as read (HMI, MMI3GApplication in `src/MMI3GApplication/bt/`, stack):
  - `CBluetoothPresCtrl::handleServiceRequest` gets the stack's incoming request and passes it to the HMI
    (`updateIncomingServiceRequest`) unless it rejects it itself: UUID unknown, device search running, S-contact
    off, service not in the SDP record, or `isConnectionAllowed` (priority and collision groups) says no. The HMI
    accepts every service in `getAllowedProfilesInHmi()`.
  - The accept becomes a `CBTTaskAcceptService` in `CBTTasksManager`: one task at a time, the next one 100 ms
    after the last ended. A task ends with the stack's answer or its timeout (accept 95 s; connect 95 s, HFP and
    SAP 190 s). An incoming request only aborts a reconnect task that has not started.
  - `CBTTaskAcceptService::taskStart` turns the accept into a reject when `getInstId` gives no instance or when
    the service table (`m_services`) has the service connected on any device. An entry there is set by the
    accept's answer and after that only changed by a device update from the stack that still lists the UUID
    (`updateTranslateElements`) or by deleting the device, so it stays connected if no such update follows the
    disconnect.
  - The HMI's connect and its accept are one GAP call, `BssGap_CallServiceConnectCB`, the only sender of the
    ServiceConnect event the controllers (MCtrl, PCtrl, DCtrl, RcCtrl) act on. A reject is
    `BssGap_CallServiceRejectCB`, which calls `BSS_A2DP_Reject` itself.
  - A (device, instance, address, service) that is already in GAP's table is answered `GAP_ERROR_DEFAULT` there
    and MCtrl never sees it.
  - diag29's `BSS_GAP_ERROR_DEFAULT` had another source: with `ControllerAutoConnect = 1` MCtrl's own AVRCP has no
    GAP record, so the HMI's connect reached `sMCtrl_Connect`, failed in state 4 (`avrcpHandle != -1`), and state
    11 then cleared `avrcpSvcHandle` and `btAddr` of the live session. Another reason to keep 0.
  - GAP holds one connect at a time (`connReq`). It is answered when the controller reports ServiceConnected and
    the SDP service discovery that follows is done, or by the 120 s timeout, which also removes the table entry.
    A connect or accept arriving in between gets "busy": `ERROR_GENERAL` in the HMI, which only logs it. The
    queue keeps MMI3GApplication's own requests apart, so busy needs a task that timed out (95 s) while the stack
    was still working.
  - `sMCtrl_Connect` state 5 tries the accept (`MCtrl_BssA2dpAccept_Call`) and, when that fails, goes on to an
    outgoing connect, configure and start (state 6).
- Second connection of a boot (1097: configured, 16 s of nothing, released, no open). A reject that reaches the
  phone would end it at once, so the accept came late, was lost, or went to the wrong stream. Candidates left
  after reading, none confirmed:
  - the sink slot was still active and the scan took the memory behind the array (below; it rejects now);
  - the accept waited in MMI3GApplication's queue behind another task (the car's HFP reconnect, or an HFP accept
    still waiting for the stack) for longer than the phone waits;
  - MCtrl got it and refused in state 4 (`a2dpHandle != -1`: the first session never ended for MCtrl), or its
    accept call failed;
  - GAP answered busy, or `GAP_ERROR_DEFAULT` for a record the first session left;
  - a reject from above the stack that did not reach the phone (`handleServiceRequest`'s, or the accept task's on
    a stale service entry).
- Tried and dropped: a retry of the accept in the HMI after `ERROR_GENERAL`. It only helps for busy, which the
  queue makes unlikely, and an accept that reaches MCtrl with no connection waiting becomes an outgoing connect.
- `a2dp_connEvent` case 48 scanned the stream slots with `arr[i].active != 0 && i < count`: with the one sink
  stream still open it read the word behind the array and, if that was 0, used the memory there as the new
  connection's slot. The scan stops at `count` now and a full table rejects (`a2dp_connDiscover`).
- `openA2dpDevice` and `openAvrcpDevice` (the instance each accept, connect and reject call of the A2DP and AVRCP
  components opens; two per component: sink plus source, controller plus target) had the same scan and tested
  `streams[count].active` with both instances active. They answer "no free instance" now.
- `a2dp_dbg.txt` stops growing at 1 MB (`rm` starts it again; `iom_dbg.txt` has 600 KB).
- New lines in `a2dp_dbg.txt`, written for every service (HFP and the others too), so their order and the seconds
  between them show what the queue and GAP were busy with:
  - `gapconn <code> <handle> <service>`, every GAP service connect: 0 passed to the controller, 1 busy with
    another connect, 2 busy with a device search, 3 HCI down, 4 record already there (handle is the old one), 5
    table full, 6 event not sent, 9 bad call. The service is empty for 1 to 3 and 9 (not parsed yet).
  - `gaprej <code> <index> <service>`, every GAP service reject: 0 passed on (index 0 `A2DP_SOURCE`, 1 `A2DP_SINK`,
    2 `AVRCP_CONTROLLER`, 3 `AVRCP_TARGET`, 4 `HSP`, 5 `OPP`, 6 `HFPGW`, 7 `SPPCRD`), 1 service unknown, 2 busy
    with another reject (no service).
  - `a2dpopen <index> <busy> <count>` and `avrcpopen` with the same fields, every instance open: the index it
    gets, busy 1 when none is free. An accept that reaches the A2DP component is `a2dpopen`, then `swrite 0`.
- Second connection with these lines, after `connev 48`:
  - `conn48 1 1 1`: no free sink slot, the phone is rejected at once. The first session's `active` was never
    cleared (see the list above).
  - `conn48 0 0 1`, then `gaprej 0 0 A2DP_SOURCE`: rejected above the stack. The router trace has the reason
    (`handleServiceRequest` or `CBTTaskAcceptService`).
  - `conn48 0 0 1` and neither line until the phone releases: not answered in time. A `gapconn` of another
    service shortly before, with the A2DP one late or missing, is the queue; nothing at all is the HMI or
    MMI3GApplication not answering.
  - `gapconn 1`: busy, see above.
  - `gapconn 4`: the first session's record is still there, so MCtrl never reported the disconnect
    (`sMCtrl_Disconnect` state 7; it waits in state 1 while the instance is busy). Check for `iocb 53 0 1` at the
    end of the first session.
  - `gapconn 0 <h>` and no `a2dpopen`: `sMCtrl_Connect` refused in state 4 (`a2dpHandle != -1`) and never called
    the accept.
  - `a2dpopen 1 0 2`: the first session's instance is still open. `a2dpopen 2 1 2`: both are, no accept.
  - `a2dpopen` and `swrite 0 <slot> 0`: no connection of that address was waiting for the accept
    (`a2dp_findByAddr`); MCtrl then tries the outgoing connect.
- Car session additions: with the phone connected and nothing started on it, `connstate` with a handle should
  follow the A2DP connect within about 10 s (`gapconn 0` for the AVRCP service 5 s after the A2DP one); selecting
  Bluetooth then starts the phone. After phone Bluetooth off and on with Bluetooth as the active source, audio
  should come back without a source change.

### Deferred / incomplete feature paths

- **Phone-side stop/restart and disconnect:** `a2dp_status_thread.c:116-125` still has the dead `c->state == 1`
  branch inside `state != c->state` / `state == 1`, and does not tear down on BT disconnect.
- **Java HMI edge cases:** `AudioStreamContent.java` leaves `enableControls()` empty, skips `super.deactivate()`
  in `deactivate()`, and `BtKeys.keyReleased` does not check `audioMgr.isStandbyMuted()`; FF/REW is unwired
  (`nVAudio_send_command` only accepts cmd `0`/`1`); `ExternalSource.java:59` still sets `DEFAULT_CONTENT = 1`
  for source 11 until slot type 13 loads.
- **Reconnect & HFP preemption:** `CBluetoothPresCtrl.cc` has no `A2DP_SINK` reconnect list (ignition-cycle
  reconnect depends on the phone); HFP interruption/resume is untraced and hits `_restoreinput`/`nv_track_free`.
- **Persistent state caveats:** `BSSService.DeviceListFilename = /HBpersistence/bss_a2dp.ddb` starts with no
  existing paired devices. (`mme_data.sql` is not one: the update deletes the MME database backup.)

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
