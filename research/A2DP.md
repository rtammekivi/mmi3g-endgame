# A2DP on the 3G High (K0257) and the 3G Basic (K0260)

Bluetooth audio from a phone through the firmware's own A2DP sink: SBC and AAC, play, pause, next and previous,
track info and absolute volume in both directions. Everything below is the High; "3G Basic" says what differs there.

Addresses are load addresses in the stock binary. A changed function in a binary that is still partly in asm only
runs when its object is in `layout/<binary>.pinned` and the stock function has a `#: patch` line there
(`WHOLE-BINARY.md` section 9). To check a patch, the built binary's first 3 words at the stock address are
`0x402bd001 0x90009 <new address>`.

## Config

All in `src/config/`, built into efs-system and ifs-root by `make fw hnav-eu`.

| File | Change |
|---|---|
| `pss.cfg` → `etc/pss.cfg` | `Bluetooth.Services` lists A2DP and AVRCP; raw SBC to io-media (`UseInternalSbcDecoder = NO`), decoded by the DSP's `SBCDEC`; MediaRm device `player1`; the monitor service is off as in stock |
| `pss_mon.cfg`, `pss_aac_mon.cfg` | the two above with `MonitorService.MonitoringEnable = 1` and the GCF trace in `/tmp/psslog*` |
| `pss_aac.cfg` | `pss.cfg` plus an AAC endpoint (`AdditionalDecoders ..., 2, 0x80018C83E800`: MPEG-2 AAC LC, 44.1/48 kHz, VBR) |
| `PSSBSSProcess.sh` | starts the stack with `pss.cfg` (SBC only) when `/HBpersistence/a2dp_sbc` exists, else with `pss_aac.cfg`; the `_mon` variant of either when `/HBpersistence/pss_monitor` exists; starts adblink |
| SETUP MMI > MMI 3G endgame "Bluetooth AAC audio" checkbox (model 110201, `AppSettings`) | unchecked creates `/HBpersistence/a2dp_sbc`, checked deletes it; takes effect on the next restart |
| `mme_data.sql` | slot `/dev/wms/player1`, type 9; a new database only, which every flash makes (`FLASHING.md`: What the flash resets) |
| `lsd.sh` | `-Dmedia.config.bt=installed`, media and Bluetooth log channels |

Green menu `per 4` is MMI3GApplication's DATABASE namespace (`CDatabaseAccessPresCtrl`, sqlite). Keys follow the HMI's
storage paths `{4, 0, 0, 0, 0, 0, group, n}` = `0x00GG00NN`-style; group 2 is Bluetooth (0x20000 SPD record, 0x20001
speed lock). While running, the DB lives in `/mnt/hmisql/DataPST.db`, a partition `flashctl` erases at every boot;
`/HBpersistence/DataPST.db` gets it back only on `requestStoreDB`/`requestSetMedium(FLASH)`, so a toggle is safe after
the unit shut down normally. Defaults come only from the fixed 28-entry table in `handleDefaultIntValue`
(`FUN_088ffe14`, data at 0x096ba974); any other key reads as unset, so its `choice` row starts grey and unchecked.

`Media1.ControllerAutoConnect` is 0: with 1 the stack's own AVRCP connect collides with the HMI's
(`BSS_GAP_ERROR_DEFAULT`) and Java drops A2DP.

## Connect

- The HMI accepts AVRCP from the phone: `BluetoothItemManager.updateSupportedBTProfiles` adds `0x400 | 0x40000` to the
  HMI mask under AMI.
- `BluetoothDefaultListener` connects AVRCP when the phone's audio source becomes active without it, through the
  stock `checkAudioProfile` (the one the profile commands' own updates leave out), so a link the phone opened is
  followed up too; no timer. The address leaves `audioProfileDevices` when the audio source goes inactive, so a
  later A2DP connection in the same boot gets AVRCP again. `ConnectAvrcpTarget2Command` repeats its request up to
  3 times when the stack answers with a failure and the audio source is still there without AVRCP. Until AVRCP is
  up, play, skip and track info answer 89 in the stack.
- The stack's SDP record says AVRCP 1.4 with the amplifier category, so phones send metadata and use absolute volume.
- `history_event.c` puts the phone's audio source (`A2DP_SOURCE`, the name the stack's connected notification
  carries for a link to the car's sink endpoints) into the connection history, which lives in the device list
  file, and keeps `A2DP_SINK` and AVRCP out. MMI3GApplication fills its reconnect lists from the history at start
  (`responseGetConnectionHistory`; list 1 is the audio source) and adds a lost service to them
  (`handleBtConnectionLost`), so the car reconnects A2DP itself; AVRCP follows from the HMI as above. A phone
  paired before gets its entry with its next A2DP connection. After a pairing the HMI connects the phone's
  profiles, A2DP included. The stock connect only offers SBC (`sMCtrl_Connect` state 6, codec type 0): card
  `09e7ec3f07`, paired in that boot, `gapconn 0 1 A2DP_SOURCE` with no `conn48` before it, SBC. Every earlier
  log has the phone opening A2DP, and AAC.
- `CReconnectListHandler::fetchReconnectingServices` counts list 1 too (`reconnecting_services.cc`). Stock left
  it out, and `startReconnectTimer` stops reconnecting and empties every list when that mask is empty: the audio
  source was only tried while a phone service was still waiting, not once HFP was up and not after a loss of
  A2DP alone. The reconnect indicator now also stays on while only the audio source is waiting.
- `CBTReconnect::updateReconnectLists` (`reconnect_update.cc`) takes the audio source off the reconnect lists
  after its reconnect failed 3 times while another service of that phone was connected: a phone with media audio
  switched off is there and says no, and stock only drops a task on an RFCOMM error. The count starts again with
  another connected phone's refusal, a connected audio source or the drop; a failure with nothing of the phone
  connected does not count and leaves the count as it is. A lost link or the next start puts the task back. Each failed audio source reconnect is in the slog:
  `bt reconnect a2dp <address> error <result> present <0|1> refused <count>`.
- The car's own connect asks for AAC first when the AAC endpoint is there (`pss_aac.cfg`, seid 2; `a2dp_aacSink`,
  set by `a2dp_addEndpoint` at start, since the endpoint lists belong to the stack's thread) and the service is
  the phone's audio source: connect with codec type 2 (the stack then looks for an AAC endpoint on the phone),
  the configuration from `sMctrl_CalculateBestFeatureMatch` (MPEG-2 AAC LC, 44.1 before 48 kHz, stereo before
  mono, VBR if the phone has it, the phone's bit rate up to 256000; six bytes, the phone's capabilities against
  the endpoint's `80 01 8C 83 E8 00`), start. When a step fails it first asks the stack again for a connection
  the phone opened meanwhile (`MCtrl_BssA2dpAccept_Call`, as state 5 does; trace `a2dpaccept <accepted> <reason>`)
  and takes that one with the phone's codec; otherwise it connects again with SBC as before; a
  connection that got past its connect is disconnected first (the one stream slot), also when SBC is the one that
  fails. No SBC try when the link to the phone did not open for the AAC connect (`btp_linkEvent` with an error,
  kept in `a2dp_linkError`): the phone is not there and a second connect would page it again. The stack's own
  reason for a failed connect says nothing, `a2dp_evReleased` always gives 254. A
  failed connect does not count the device's connections down: `a2dp_connEvent` sends the stack's disconnected
  notification for a connect that never sent connected, and stock counted it. The AAC one is not sent at all,
  the SBC one is forwarded and `history_event` leaves the count alone for it.
  Media open then carries codec type 2 and MediaRm reports AAC as it does for a link the phone opened. Trace:
  `a2dpcodec <codec> <step that failed, 0 none> <link error>`, `btplink <error> <status>`,
  `connfail <seid> <reason> <type>`.
- A phone without AAC: the AAC connect sends DISCOVER and GET_CAPABILITIES, finds no AAC endpoint and fails, and
  the SBC connect follows on the same AVDTP signalling channel in the same second (DISCOVER, GET_CAPABILITIES,
  SET_CONFIGURATION, OPEN, START). `btp_notify` (`#: patch FUN_08214b3c`) keeps the signalling channel open when
  a connect for an endpoint other than SBC (the local endpoint's codec byte, `sub.f1c`) fails before its codec
  matched (`flags` 2, set by the connect and cleared on the match); a stream the car closes later (AVDTP CLOSE)
  still closes the channel and, with HFP gone too, the ACL. The SBC connect then finds the phone's pool device still up and asks it for DISCOVER again (`btp_open`). Stock
  closed the channel after every failed connect and the ACL with it (reason 0x16, HFP on the same link went
  too), and the SBC connect a millisecond later met the link going down: `bt_lnkConnect` refuses a link in
  teardown (`used` 4) with 19, which reaches MediaCtrl as `BSS_A2DP_REASON_UNKNOWN`. Every reconnect of the HMI
  then repeated AAC, link drop, SBC refused.
- A phone that opens A2DP itself is accepted by address (`a2dp_findByAddr`, the `BSS_A2DP_Accept` of state 5).
  Its loop stepped once more after the match (`(getNext() == 0) & !found` evaluates `getNext` first), so the
  record after the matching one came back: harmless while that one was the last (stock, one endpoint, or an AAC
  phone on the AAC endpoint), but an SBC phone with `pss_aac.cfg` got the AAC record, whose endpoint was not
  configured (`avdt_setConfigRsp` 17), `BSS_A2DP_REASON_NO_INCOMING_CONNECTION`. The phone's
  SET_CONFIGURATION stayed unanswered and MediaCtrl went on to its own AAC connect on the same stream slot; the
  phone's configuration released after that (its ABORT, or the stack's release) was delivered to that slot, so
  `a2dp_ioCallback` closed the connect's stream and dropped its answer: `BSS_A2DP_Connect` got no RESP (none in
  the 46 s watched) and the car sent nothing after GET_CAPABILITIES. The loop now stops at the match. In the
  emulator an SBC-only btphone now streams SBC with `pss_aac.cfg` whether it or the car opens A2DP, and an AAC
  btphone still gets AAC from the car's connect.
- The car and an SBC phone connecting at the same moment, tried three times in the emulator by starting the
  phone 1 to 4 s before the car's reconnect at start: twice the car's connect came first; once the phone opened the
  link and its AVDTP signalling channel 2 s before the car's AAC connect, the car opened its own channel, AAC
  failed, SBC followed on it and streamed, and the phone sent no DISCOVER (btphone leaves the stream to a car that
  has started). Both sides' SET_CONFIGURATION crossing was not hit and is untested.
- Stack: `a2dp_connEvent` case 48 and `openA2dpDevice`/`openAvrcpDevice` reject when their slot table is full.

## Source

- MME probes `/dev/wms/player1` and makes one library row with `ftype = 5` (`mss_bluetooth_*`). The ftype stays 5: it
  keeps the stream out of every browse and track list.
- Nothing names the path: `mss_bluetooth_probe` claims any path containing `wms/player`, MME hands the slot path to
  io-media (`iom_set_device`), and MMI3GApplication makes one device per `slots` row with device ID = slot ID
  (`FUN_08771638`: slot type 9 → DSI Bluetooth device, an unknown type → AUX). Only the mediastore ID
  (`mss_bluetooth_getid`, constant `01234 bluetooth`) is the same for every such path.
- `SysConstManager` defaults `media.config.bt` to installed.
- `MediaSlot.getContentType()` maps slot type 13 (DSI RCP) to content 7 only for the Bluetooth and Android Auto slots
  (`setStream`); an iPod reports RCP too and stays on content 1 with browsing and next/previous. Content 7 is
  `AudioStreamContent`: the AUX screen `mediaMvAuxMain`, no browsing, and c20 fades in without waiting for a playing
  state.
- The SETUP key on that screen goes to the Bluetooth settings for source 11.
- The `/dev/wms/player1` slot follows the phone's media audio link, the way `/dev/aad/player` follows the Android
  Auto session: MediaRm's resource manager answers MME's `pathmonitor` (one try every 2 s) by the stack's link
  state, the one its transport devctls already check (`MediaRm` state 1, trace `connstate`). `open` fails with
  `ENOENT` while no phone has A2DP up, so the slot is empty; `fstat` on a handle fails with `EBADF` once the link is
  gone, so MME ejects the mediastore (`MediaRm_io_open`, `MediaRm_io_stat` in front of the `iofunc` defaults, set by
  `MediaRm_ResMgr_Init` for the player device only; trace `slot <0|1>` when the answer changes). Handles io-media
  holds keep working for devctls until MME closes them.
- The stream ends with the link: when the connection state leaves 1, MediaRm answers the parked read with 0 bytes
  (`MediaRm_EndParked`), and a read on an empty ring without the link returns 0 at once (trace `eof`). io-media's
  reader takes 0 bytes as the end of the stream (`bt src end of stream`, stock "Bluetooth device has stopped
  streaming") and is free for the stop command that MME's eject sends 2-4 s later. The 0-byte answer is the stock
  stack's own: its `MediaRm_ReplyPending` answers the parked read on every ring notify, also the one
  `MediaRm_RingFlush` sends when `a2dp_audioClose` runs (released, aborted, closed and suspended). Main keeps the
  read parked while the ring is empty so that a pause on the phone (suspend) does not end the track, which had
  taken the answer away for a lost link too. Stock io-media has no read timeout and no end-of-stream call at stop
  (3G+ has both). The stop (`nv_file_audio_play_stop` → `nv_src_send`) waits for the reader thread without
  a timeout; on card `09e7ec3f07` the reader stayed in the parked read after the phone closed A2DP during play,
  io-media never answered again and Android Auto had neither picture nor sound until the restart.
- The stream also ends on stop (`0x514`) and on reader stop (`0x5fc`): when MediaRm handles `0x514`,
  `MediaRm_SetEnded(dev, 1)` sets `ended` under `dev->mutex` and answers any parked read with 0 bytes until the next
  play (`0x50a`/`0x50d`), connection start, or reader start (`0x5fd`); unrelated `open()` calls do not clear `ended`.
  Before `nv_dev_slot` stops or closes a `BT@` demuxer (`type == 40`), `nv_bt_src_stop_begin` marks the reader
  stopping and sends devctl `0x5fc` directly on the reader's own fd (`0x5fd` on start), which marks only that reader
  OCB stopped and replies 0 bytes to its parked read without sending AVRCP/AA commands (`iom_dbg.txt` `bt src stop
  read`). `wms_bt_rate` returns -2 when the device node is gone (`open` fails with `ENOENT`: MediaRm without the
  A2DP link, `/dev/aad/player` without a session), and `nv_track_prepare` returns at once without waiting on -2.
  While the device is there but not ready (-1 not connected, 0 no format yet), `nv_track_prepare` waits on a monotonic
  condvar (`wms_rate_wait`, 15 s safety limit; `iom_dbg.txt` `prepare rate=<r> after <ms>ms (<w> wakes)`) instead of
  polling with `sleep(1)`: `PSSBSSProcess` emits a MediaRm stream status change (event 4) when
  `a2dp_ringOutOpen`/`a2dp_streamOutOpen` open the ring, and `wms_poller` wakes the condvar on connection, media and
  stream events (bits 1, 2, 4) and on exit. The stack answers the format as soon as the link is up, from the
  codec configuration agreed over AVDTP (`a2dp_streamRate`; the Basic's internal decoder always answers 44100),
  so a phone that is connected but not streaming does not hold up MME: the reader's read just waits for data. Until
  then the format came with the first audio, and on the car (card 2002, DSP image 128940110) MME, restoring
  Bluetooth at the start while the phone already played over Android Auto, sat 15.3 s in `iom_play` (`prepare
  rate=0 after 15259ms`) and the switch to Android Auto waited behind it. `aad`'s `/dev/aad/player` (`src/aad/player.c`) implements the same `0x5fc`/`0x5fd`
  per-OCB stop/start and keeps `d.ended` across unrelated `open()` calls.
- The HMI gets the stock media list updates for it and has no link state of its own. Without the mediastore
  `ExternalSource` keeps one empty slot: the Bluetooth row in Media > Source is the grey no-device row and cannot be
  chosen (`isSourceSelectable` is `isLoaded`), source toggling skips it. When the mediastore goes while Bluetooth is
  the active source the stock empty-device path runs (`updateMediaList`: content 1, audio released, controls off),
  the same state the source has after a start without the phone; it stays the active source, silent, and
  `updateMediaList` sets its medium active when the mediastore is back (`change to device (d0)`), which plays.
  Until card `f96b69d19a` the slot was always loaded and the HMI followed `DSIBluetooth` translate itself
  (`A2dpConnectionListener`, a flag in `ExternalSource`, text 27193 in `AudioStreamContent`); card 1124 had run the
  empty-device path from that flag with the mediastore still loaded in MME, which left MME without a transport
  command after the reconnect.

## Play

- `CPMediaPlayerDefaultCtrl` (the controller slot type 9 gets): for device type 9 `setMedium` calls
  `setDeviceIsReadyForPlayback` with the device's one ftype-5 row, so a track session exists.
- `CPMMETracksessionManager::setPlaymode` gives device type 9 play mode DEVICE (like the CD changer), so skips go to
  `mme_next`/`mme_prev` instead of replaying the one-row session.
- mme-becker `cc.c`: the Bluetooth row always goes through `iom_set_device` (first play, replay and
  `graph_input_restore`); `cc_queue.c` skips device-info polling for it.
- io-media `a2dp_set_device`: sets `MM_WMS_PATH` on the `wms_control` filter, starts the status thread only after
  `attach_input` succeeds, and subscribes the graph to the track event.
- `nv_track_prepare`: the `BT@<rate>.16.2.<SBC|AAC>:<path>` buffer is `strlen + 20`.
- `nvaudio_on_ptm`: no end-of-track checks on a graph with a `wms_control` filter (duration 0 ended it after 1 s).
- `FileAudio` Configure keeps the clock at rate 1 for a `BT@` URL, so the DSP avsync runs.
- `wms_open` sends no STOP; the start (`0x50a`) resumes a paused phone.

## Audio

Phone → stack (AVDTP, `a2dp_evMediaData`) → MediaRm ring `/dev/wms/player1` → io-media `nv_bt_src_read` → DSP
decoder (`SBCDEC` or `AACDEC`) → c20, the same mixer path as SD and USB.

- `nv_bt_src_read` and `nv_bt_src_latm.c` read directly from `fp->_Handle` with `read()`, bypassing QNX stdio's
  1024-byte `BUFSIZ` buffer and sticky EOF flag in `fread`.
- Live audio thread priorities in io-media: `CMediaAudioBase` (the audio decoder thread that writes directly to the
  DM642 DSP ring buffer in `dsp_ring_write`) is raised to 17 in `nv_file_audio_configure.cc` (for all `CFileAudio`
  audio sources; video `CMediaVideoBase` is untouched); `CDemuxBts` (`BT@` live source reader for A2DP and Android
  Auto) is set to 16 in `nv_bt_src_parse.cc`, and `PSSBSSProcess`'s and `aad`'s read-serving threads inherit 16
  through QNX message passing. The producers run at 16 too: libpal_core's `StarRec_PAL_ThreadCreate` gives
  `eventThreadExecute` (libpal_bt's UART reader; devc-ser8250hb works at its priority) and `BSS_GAP_WorkerThread`
  (the stack) base + 5, so a busy thread at 12 to 15 no longer drains the ring; with either one left at 11 a loop at
  13 silenced the stream in the emulator. Every audio stage is above all video, including the stock 15 display/VIP/IPC threads
  (`NEDLDisplayThread`, `NvVideoIpcThread`, `VipCaptureThread`), and above the HMI's working threads, with downstream
  DSP feeding (17) above upstream reading (16).
- Stack: the play and passthrough threads put back a buffer they hold when the other get fails, `a2dp_audioClose` keeps
  the connection name, `a2dp_reserve` stops at the table count, `MediaRm_ReplyPending`/`MediaRm_io_read` take
  `dev->mutex` around the parked read, `MediaRm_io_notify` (`#: patch FUN_081ff7f4`) holds `dev->mutex` across
  `iofunc_notify` (stock unlocked before registering, racing with `MediaRm_ResMgr_StatusChange` and losing OBAND
  wakeups), and `MediaRm_io_close_ocb` serializes `iofunc_notify_remove` under `dev->mutex`.
- AAC: the accepted configuration carries the codec type to MediaRm, and `0x400c0520` reports it (SBC 1, AAC 3). AAC
  media packets keep the RTP payload behind a 2-byte prefix (bit 15 the RTP marker, bits 0-14 the length);
  `nv_bt_src_latm.c` joins them into AudioMuxElements, reads the StreamMuxConfig and delivers one raw AU per buffer to
  `AACDEC`. `a2dp_addEndpoint` allocates the full caps length. The car's own connect only offers SBC, so AAC needs the
  phone to configure the stream.
- Loudness: AAC plays at the SD level. SBC is about 6 dB quieter, lost in the DSP `SBCDEC` (plain stereo instead of
  joint stereo made no difference).

## Transport and flush

- Next/previous: DSI `skip` → `skipOnPlay` (play mode DEVICE) → `_msgnext`/`_msgprev` → `iom_send_command` →
  `MM_WMS_NEXT`/`PREV` → devctl `0x50e`/`0x50f` → AVRCP forward/backward. Pause is `0x50c` from MME's speed 0.
- Control menu: Media > Bluetooth has the "Control" softkey (`ChoiceEnablerWidget`: only while model 20167 is 11, the
  screen is shared with AUX) and a function wheel (MediaSMM state 20243, screen 20003) with play/pause, next, previous,
  forward and rewind; RPT, MIX and INFO are disabled, the stack sends the phone no player settings. The buttons use the
  iPod models 20119-20125, handled by `AudioStreamContent.ControlKeys`.
- Forward and rewind seek inside the track while the knob is held: DSI `seek` → MME speed → io-media → `0x510`/`0x511` →
  AVRCP FAST_FORWARD/REWIND held, repeated every second; the release is DSI `resume` → speed 1000 → `0x50d` → key release.
  The stock Bluetooth filter's trick play capability (`wms_one`) is 1, none, so `MmScanForward`/`MmScanBackward` refuse
  with 0xfb8; the players send the devctls themselves (`nvaudio_track_speed.cc`, `a2dp_player.c`). `lastKey` in
  `sMediaPlayer_SendCommand` releases the held key also when the phone went on reporting "playing" during the
  seek. A seek from pause ends playing (the release is followed by PLAY). Leaving the screen with the knob held
  releases the key (`AbstractFunctionWheelWidget.disconnecting`).
- Play status in a register reply: a phone that changes state twice before the car has registered event 1 again
  (paused, then playing, after a seek from pause) sends the second state only in the INTERIM reply, which the stack
  dropped, so the HMI stayed on paused. `avrcp_connAvctpEvent` passes it on when it differs from the last one.
- Play state: the phone's AVRCP play status (stack `MediaPlayer` → MediaRm `MEDIA_STATE` 1 playing, 2 paused, 3
  stopped, 4 seeking → `0x4004051f`) reaches io-media's `wms_poller`, which sets the `wms_control` status like the
  car's own pause and start do (playing `0x100`, paused or stopped `0x40` once it has lasted 1.5 s; stock only kept
  it in `mode`). Phones report a pause for ~150 ms during a skip; the 1.5 s keep that from the HMI, whose auto-play would
  answer it with a PLAY in the middle of the phone's track change. The status
  thread then sets speed and graph state (2 or 4, as 3G+ does) and emits the status event, so MME's `defspeed` and
  the HMI follow a phone that plays or pauses on its own. MME's `_msgsetspeed` drops a speed equal to `defspeed`, so
  before this the source change's pause (`audioReleased` → `pause()` → speed 0 → `0x50c`) was lost whenever MME
  thought the phone was paused, and the resume on return whenever it thought it played.
- A pause on the phone stays: the stock auto-play (playback state 4-7, up to 5 times) skips a paused Bluetooth source
  (`isAutoPlay` in `AudioStreamContent`) and still restarts a stopped one. Play on the phone resumes, and so does anything
  that makes the car play by itself: selecting Bluetooth again, coming back from the radio, unmuting.
- `AudioStreamContent` holds the volume lock (connection 5) while Bluetooth is suspended, so a mute and the volume knob
  release the mute without resetting the level.
- The live reader (`nv_bt_src_read`, `a2dp_flush.c`) is the same for Bluetooth and Android Auto. Its state belongs
  to the one graph MME plays (`a2dp_flush_run` binds it, `a2dp_flush_end` clears it); the reader itself has no link
  to its graph in the stock classes, so the state is one record, not a member.
  - Cushion: the reader passes a block on 250 ms late when the source ran dry (the read itself took longer than
    twice the average read plus 150 ms) and after a flush, so the DSP holds 250 ms again; played as they arrive,
    the phone's jitter underran it. Only the time inside the read counts: the time the reader stands behind a full
    decoder is not the source's (`reader held <ms>ms by the decoder`, logged over 200 ms). The DSP takes about
    0.8 s to start playing after its first data and its ring holds a third of a second, so at every start and
    after every flush the reader is held for about half a second and the source keeps that much ahead from then
    on (`aad`'s `waiting`, the stack's ring for Bluetooth). Counting that as dry added 250 ms waits on top and
    `aad`'s 1 s ring ran over twice at each start (card `f96b69d19a`). The wait uses a monotonic condvar woken immediately
    by reader stop (`nv_bt_src_stop_begin`), a new flush request or graph teardown (`a2dp_flush_end`), dropping the block
    instead of holding stop/unplug (`cushion aborted, <n> bytes dropped`). Trace: `cushion 250ms before <n> bytes,
    the source was dry|after a flush`.
  - Flush (`nv_file_audio_flush.cc`): clock stop, decoder flush (DSP codec abort and reset), clock start, asked by a
    command and done by the status thread, which the request wakes. The improved DSP image also drops the decoded rest, the
    resampler's history and the AAC decoder's overlap; the stock flush keeps them and plays 10-40 ms of the old track
    just before the new one (`emu/c64x/tests/test_skip.py`). Trace: `flush req reason=...`, `flush
    reason=... dropped=<bytes>`.
  - Car NEXT/PREV (`nVAudio_send_command` after `0x50e`/`0x50f`) or the device's own skip (event 256): flush, and
    the reader discards what it reads until the device reports the new track (event 16, which the stack raises for
    the AVRCP track change and again when the track's info is fetched), reports playing again (event 2), or reports
    a backward position jump (`wms_poller` position read, e.g. PREV restarting the same track), at most
    600 ms (`discard end skip: the device reports the new track|the device jumped back|backstop, the device reported no new track`). The
    phone keeps sending the old track until it has acted on the key: card 1126 saw 12-13 AAC frames (260-300 ms)
    after NEXT.
  - With AAC the device's signal is not the audio boundary. The phone raises the AVRCP position or track event when
    its player starts the new track, but the old track it already mixed is still in its audio and Bluetooth queues
    and arrives after it: card 1040 (Pixel 9a) passed 6-10 old AAC frames (140-230 ms, ~450 bytes each) after the
    signal, a short audible piece of the old track, then 4-12 frames of digital silence (32-byte access units, the
    phone's mixer between the tracks), then the new track. The stream has no other boundary: no AVDTP suspend, no
    RTP sequence gap (`gaps=0`), packets at the steady 44/s throughout (`stack pkts`), and the stack hands the
    reader the RTP payload only. So for AAC (`codec` 32) the signal only logs (`skip signal: <why> after <ms>ms,
    <bytes> bytes; discarding to the silence`) and the skip discard ends at the first silent access unit, which is
    passed on (before the signal only once a non-silent AU came after the key, so the rest of a silence queued
    before the key, as after a quick second skip or a resume, does not end it): `nv_bt_aac_silent` (`nv_bt_src_latm.c`) parses the raw AU's elements and calls it silent when every
    channel's sections use the zero codebook (no spectral data; fill and data elements skipped), as encoders code
    digital silence whatever the bitrate mode; checked against fdk-aac CBR and VBR, mono and stereo (a -60 dB tone is
    not silent). Trace: `discard end skip: silence between the tracks|silence before the device's signal`. Without
    a silent AU within 600 ms of the first block after the key the backstop ends it (counted from the key, a phone that
    sends nothing for a while at the change used it up, and its old audio then played whole) (`backstop, no silence after the device's signal|no
    silence and no signal`) and logs the smallest block it dropped (`smallest block <len>:<first 24 bytes hex>`) to
    check the parser against that phone's encoder. SBC still ends at the device's signal.
  - Android Auto's PCM (`codec` 31) ends at the silence too: 10 ms of zero samples in a block, whose part before them is
    blanked. The phone reports the pause of the old track at position 0 about 80 ms after the key (`AAM STATE 3 0`) and the new
    track 200-500 ms after that; the discard used to end at the first, and the rest of the old track played (card `ff17724`).
  - Car pause (`wms_pause` after `0x50c`, also at a source change): flush, and the reader discards until MME's
    play (`0x50a`/`0x50d`) or the device reports playing (`discard end pause: play|the device plays`). 1126 saw the
    last 230 ms arrive in one burst 0.28 s after the key.
  - Car FF/REW (`0x510`/`0x511`) and the resume after a scan flush once.
  - Pause or stop on the phone (media state 2 or 3, AAC): the phone's status only arms the reader
    (`a2dp_phone_pauses`), and three silent access units in a row after it ask for one flush (`reason=phone`), so what
    the DSP still holds is dropped and the silence plays from there. The report alone proves nothing (a skip reports a
    pause for ~150 ms, a live stream may report one while its audio goes on), and neither does silence alone (a
    quiet passage, the gap between two tracks); both together are a player that stopped. Playing again (state 1),
    the car's play, and any car key that starts a discard disarm it, so a skip made on the phone, whose pause ends
    before its silence comes, flushes nothing. Nothing is discarded and no time limit is involved: the silence is
    passed on, and the resume plays behind it like after a skip. Card 3d3a (YouTube live stream stopped on
    the phone): the stop came at 514.308, full-size frames went on to about 514.43 and 32-byte silent AUs
    followed at the steady 43/s (`stack pkts` 44/s with 11.5 KB in that second, then 2.3 KB/s; `dspfill` `sent`
    23.4 KB/s, then 1.4 KB/s), no read ran dry (`cushion` none) and the status reached the HMI only at 515.809:
    the car played what it had buffered, heard as a tail of about a second. Trace: `phone quiet: silence <ms>ms
    after the phone's pause, <bytes> bytes passed`, then `flush req reason=phone` and `flush reason=phone`. With
    SBC there is no silence check and the buffer plays out as before. A player that reports stopped after its last
    track loses the buffered end of that track the same way.
  - A skip or seek made on the phone (Bluetooth only; `aad` reports its own flushes): every position the phone reports
    is compared with where the clock put it (`a2dp_phone_moved`, rule in `src/io-media-generic/phone_move.h`, which the 3G Basic's player uses too). Back to the start with more than 3 s of the track
    left is a skip or a restart and is handled like the device's own skip (event 256: flush, discard to the
    silence). A move of more than 2 s either way is a seek: flush, and with AAC
    discard to the silence, at most 250 ms (also for the car's FF, REW and the resume after them). A jump in the last 3 s is the natural
    end and stays gapless. A track event at the start of a track (the phone reports each new track two or three
    times) flushes nothing, nor does anything within 2 s of a car key or during a car scan, which flush
    themselves. Trace: `phone skip|seek: <from> -> <to> of <duration>`, then `flush req reason=device|seek`. Card
    2002 without it: seeks at 180.8, 183.3 and 185.4 and skips at 187.8 and 194.5 had no flush, and the old audio
    played out. The stack itself stays stock here (`sMediaRm_EvntMediaPositionChange` raises no 512).
- A parked read is answered without the device's attribute lock (`MediaRm_ReplyPending` writes the data with
  `resmgr_msgwrite` itself). Stock `MediaRm_ReplyData` took the lock there only to mark the access time, on the
  thread that put data into the ring: the media-out thread (`a2dp_encThread`). The transport devctls run with the
  attribute lock held and wait up to 60 s for the stack to send their AVRCP key, so a suspend from the phone during
  a play devctl stopped the whole stack: the media-out thread waited for the attribute lock, the stack's worker in
  `a2dp_audioClose` (stack lock held) for the media-out thread, and the devctl for the worker. Card `3d3a`
  (`out/mmi/car-3d3a-2`): a source change to the radio at 368.6 (`0x50c`, the reader discarding, so a read stayed
  parked), back at 371.9 (`0x50a`, `CALL MediaPlayer:4 BSS_AVRCP_SendKeyCmd` with no `RESP`), and the Pixel's AVDTP
  suspend, which it sends about 3 s after a pause, in the same moment (`avdtp ev=11` with no `connev 52` after
  it). Until the key call's limit ran out at 424.2 no Bluetooth call was answered (`BSS_HFP_Write` timeouts every
  3 s, the volume calls), the suspend got no reply, and the phone closed A2DP, AVRCP and HFP and played on its
  own speaker. Only then came `cmd=50a end ... status=14`, `Media stream output device closed`,
  `BSS_A2DP_SUSPENDED` and the late `RESP`. It needs the return to Bluetooth to fall on the phone's suspend, so a
  source change of about 3 s; a reconnect later in that boot played.
- `a2dp_status_thread` waits on its condition variable without a 500 ms poll: `a2dp_status_wake()` wakes it whenever
  `h->priv->flags` changes (`wms_play`, `wms_stop`, `wms_cmd_50d`, `wms_poller` play/pause updates) or a
  flush request arrives. `wms_poller` is event-driven via `ionotify` (`_NOTIFY_ACTION_POLLARM`, `_NOTIFY_COND_OBAND`)
  delivering QNX pulses to a private `ChannelCreate(0)` channel (`MsgReceivePulse`, `iom_dbg.txt` `player poller: event-driven on <path>`),
  replacing stock's 200 us `select` loop (`io-media`'s dispatch channel already owns the process's sole `_NTO_CHF_COID_DISCONNECT` flag); a monotonic `TimerTimeout` is armed only while the 1.5 s phone-pause delay is
  pending, `wms_destroy` (`#: patch FUN_08089040`) sends a quit pulse and destroys the channel after `pthread_join`,
  and `EBADF` or a failed devctl ends the thread cleanly when the device disappears.
  Position and duration come with the device's events: `wms_poller` reads `0x4008056e` on event 16 or 32 into the device record
  (trace `pos event <ms> <length>`); the track info comes with the track event (`a2dp_track_event`).
- The device record (`struct wms_priv`) is 24 bytes longer than the firmware's: position, length, the time a
  phone's pause is due, the clock offset of the position, and the poller's pulse channel (`chid` at `0x880`, `coid` at
  `0x884`) follow the stock 0x870 bytes (`0x888` total). `wms_create` (`#: patch FUN_08088ee0`) allocates it and
  `wms_open` (`#: patch FUN_080890e0`) creates the pulse channel. Until card `f96b69d19a` the firmware's `wms_create` ran and the three fields lay behind
  the block: the length landed on the size word of the next heap block, and io-media died in `free` when that
  block was released (`run fault ... ip` in libc's `__flist_dequeue_bin`, Android Auto's video reader at an unplug
  with music playing, `out/mmi/car-native12`). A field added to a record needs its allocation checked: `calloc`
  size in the card's binary against `sizeof` in the source.
- Only the event mask read (`0x400405c8`) clears events 4, 8, 16, 32, 256 and 512, so a second reader (MME) takes none;
  stock left 4, 8 and 32 set, which would send `wms_poller` round without a wait.

## Track info

- Stack: the metadata devctls never block. With no valid data they answer empty and `MediaRm_FetchThread` calls
  `BSS_AVRCP_GetMediaInfo` (stock 60 s limit); success raises the track bit. A call that fails (AVCTP carries one
  command at a time and rejects a second one) is repeated when the next AVCTP event has come or after 2 s
  without one (`avctp_idle.c`, blocking on a self-pipe `select` with a 2 s timeout and signalled at the end of `avrcp_connAvctpEvent`, which lets the waiting fetch go
  before its own pending registrations), a stale one (the artist was asked again meanwhile) at once, three calls at most. The fetch flag
  is tested and set under the device mutex. A new AVRCP connection also raises the track bit.
- Stack: a GCF call's reply finds its call by a key the AVRCP device layer keeps. Stock kept one key per
  connection (`avrcpdev_write` stored it, `avrcp_connNotify` cleared it after every event it passed up), so an
  AVRCP notification between a call and its reply, or a second call, left the reply without its call
  (`avrcpGcfCallback(): error when appending result`) and the caller waiting for its limit: io-media's devctl
  for a key 60 s without audio, the track info for good. `avrcp_keys.c` keeps a key per command and connection:
  `avrcpdev_write` stores it when the command went out, `avrcp_connEvent` puts it back for the reply of that
  command, a disconnect drops them. Trace: `avrcpkey overlap <command>` when a command went out while its kind
  still waited for a reply. The 3 s and 1 s limits that worked around the lost replies are the stock 60 s again.
- Stack: every AVRCP notification is registered again after it fires. AVCTP carries one command at a time, so that
  register can meet the GetMediaInfo the track change starts and fail busy (11); stock then dropped the event for the
  rest of the connection. `avrcp_connAvctpEvent` keeps it pending and retries after each AVCTP event (trace
  `avrcpreg <event> <result> <pending mask>`).
- Stack: a key call counts once but gets two replies, for the press and for the release. Stock `avrcp_onKey` took
  the release's reply off the count of whatever call still waited, so a GetMediaInfo sent between a key and its
  release reply found the count at 0 when its own reply came and dropped it: the caller waited its 60 s (card
  `abff`: play, the fetch 18 ms later, no `BSS_AVRCP_APP_EVENT_KEY_INDICATION` for the release, track info after a
  minute). A reply with no key call waiting is the key indication, whatever else waits.
- Stack: the key a reply is matched by also went up with the key indication. `avrcpdev_write` puts each call's
  key into the connection (`id`), and `avrcp_connEvent` (0x081dc940) passed that `id` on with the indication for a
  key reply that no key call waits for (event 51) and for a key from the phone (52). `avrcpGcfCallback`
  (0x081cfb24) takes any event's key out of the pending list before it looks at the type, so the release
  indication of a play removed the response of the GetMediaInfo sent between the play's reply and its release,
  and the phone's answer 50 ms later had nothing to fill: `avrcpGcfCallback(): error when appending result` and
  `reason`, no RESP, MediaRm's serialised calls held for the 60 s limit (card `1040`, 342.290 to 402.437). It
  only worked when another notification came in between, since `avrcp_connNotify` clears `id` after every event
  (254.867 on the same card, a position change). Key indications carry no key now.
- Stack: a disconnect fails every waiting call, but stock answered the Disconnect and ChanClose calls first; that
  reply drops all keys and closes the GCF stream, so a call waiting beside them got no answer. `avrcp_onDisconnect`
  answers those two last.
- Car test: a play, pause or skip followed at once by `CALL ... BSS_AVRCP_GetMediaInfo` shows
  `BSS_AVRCP_APP_EVENT_KEY_INDICATION ... RELEASE` and then the call's `RESP` in `psslog`, with no
  `error when appending` and no `SysCallMgr_Send(), timeout` line; `a2dp_dbg` has no `avrcpkey none` (a reply
  that found no key, with its event number) and `metafetch 0 ...` after each key.
- Stack: AVCTP queues a packet by pointer and the link reads the payload when it has room to send. Stock built
  every command in the connection's one request buffer before the busy check, and the phone's commands to the car
  (absolute volume) are copied into the same buffer, so a register that failed busy rewrote the register still
  queued: on card `abff` each `avrcpreg 5 11` followed another event's register, which went out as a second
  event 5 and never fired again (play status at 91 s, so absolute volume stayed off; track change at 93 s, so a
  skip kept the old length). Replies to the phone shared the response buffer with the phone's replies the same
  way. `avctp_cmd` and `avctp_vendor` copy the payload into a buffer the connection keeps for that packet
  (`avctp_txbuf.c`).
- io-media, both firmwares: the stack's track event becomes event 14 (`MmEventSubscribe` on the `wms_control` filter's
  event 4; `a2dp_set_device.c` on the High, `src/io-media-generic/a2dp_player.c` on the Basic). The stack raises it for the
  AVRCP track change and again when its fetch of the new track's info is done. The player reads no tags itself.
- MME: `bt_player_metadata` (`bt_player.c`) reads title, artist, album, genre and track number from the player device on
  event 14 and when the Bluetooth track starts playing (`bt_state` in `cc.c`). A change rewrites `nowplaying` and sends
  0x29. The title devctl's return value is 0 while the stack still fetches, so a song without a title clears the old one.
- Stack: a failed fetch is not repeated before the next track change or connection; a track change during a fetch
  fetches again.
- MMI3GApplication: `CPMediaPlayerDefaultCtrl::requestTrackInfo`, for device type 9, runs the `nowplaying` detail query
  (`CPMMEDirectedSyncDetailTr`) on the `mme` DMS facade and answers `responseTrackInfo`. The query is not live, so each
  request restarts it.
- Java: `AudioStreamContent` asks on activation, on play state changes and when audio becomes audible, and shows title,
  artist and album on `ipodTitleLabel` (20126) and `trackNameLabel` (instrument cluster); text 27193 until a title
  arrives. `AbstractLabelWidget.setWordWrap` wraps each line by pixel width into the 5 rows: spare rows go to the title,
  then artist, then album, and "…" only ends a line that still does not fit.

## Track progress

- io-media `nvaudio_on_ptm`: on a graph with a `wms_control` filter, the time event (every MME interval) carries the
  phone's position and length instead of the DSP clock. With no length from the phone it keeps the clock and length 0.
  `wms_poller` reads them with devctl `0x4008056e` (the stack's AVRCP position, registered at 1 s, and GetMediaInfo
  length) when the device raises its position or track event, into the device record the time event reads.
  Between two positions from the phone the position runs with the monotonic clock while the device reports playing
  (`a2dp_phone_time`: the offset to the clock is taken at each position read and when the play state turns to
  playing, the position is frozen when it leaves playing) and stops at the length. Car, `out/mmi/car-native13`
  (`iom5.txt`): the phone over Bluetooth sent no position notification at all, the only positions were the play
  status ones at a track start (`pos event 0 0`, then `pos event 53 <length>`) and at play and pause, so the bar
  stood still. Why the notification does not come is open: the stack registers the eight AVRCP events as a chain,
  each from the reply to the one before (`avrcp_onResponse` case 0x31 while `active` is 1), so a reply that does
  not come that way stops it before event 5; traces `avrcprsp` and `avrcpnot` show it. A seek on the phone is
  only seen with the next position the phone sends. Never use the filter's `Position`/`Duration` resources:
  `MmGetResourceValue` on `wms_control` also asks for the phone's four player settings (`0xc0080579`), in stock a
  synchronous AVRCP call with a 60 s timeout that blocked the DSP time callback and the stack's read path, card 1122.
  The stack now answers 89 at once: nothing uses the settings.
- The stock stack sent such a request with the C/R bit of a response when it was queued behind one (here the volume's
  CHANGED), so the phone never answered: commands (`avct_send`) and responses (`avct_send2`) share `txq`, and
  `avct_chEvent` sent the next packet with the frame of the one just finished. The packet now carries its direction
  (`avct_pkt.rsp`).
- When the devctl fails (stream closed, status 89) the length is 0 and the time event keeps the clock.
- io-media-generic (Basic): the stock `a2dp_player` ignores the notification interval. Its status thread now reads position,
  length, number of position reports and whether the phone plays with devctl `0x4010057c` (ours, in PSSBSSProcess) every
  100 ms and sends a time event every interval and at each new report. The position runs on the monotonic clock while
  the phone plays. A track change starts it at 0 and counts as a report.
- The same thread follows the phone's pause like the High's `wms_poller`: once it has lasted 1.5 s the player reports
  paused, speed 0, and playing again when the phone plays or the car starts it.
- The same thread flushes the audio driver's buffer when a position report is a skip or a seek (`phone_move.h`, the High's
  rule), whether the phone or the car's key made it: the writer filter alone is stopped (its task ramps down, calls
  `snd_pcm_plugin_flush` and reports 0x10), started and resumed, so the phone gets no command. What the stack's ring and
  the two queue blocks hold still plays. Read from `damping_audio_writer.so`, not run on a car.
- MME `handle_iom_ev_time`: for the Bluetooth track the duration follows io-media on every event (stock kept the
  first one).
- MMI3GApplication `onPositionUpdate`: for the Bluetooth controller the position goes straight to the model
  (`setPlayPosition`). Stock only passes it on when the model's folder path is valid (`m_20c == 2`), else asks the
  controller to `restartAt` the track; the Bluetooth controller has no folder path, so on card 1124 the bar showed the
  length and stayed at 0:00.
- MMI3GApplication: the Bluetooth track info's playtime (`CPMediaTrackInfo::m_64`, the query's literal-0 column)
  is the player's `CPlayerTrackPosition::m_12`, taken to be the MME time event's duration.
- Java: `AudioStreamContent` puts position and length in seconds into range model 20361
  (`btTrackProgressRange`); `TrackProgressWidget` on `mediaMvAuxMain` draws elapsed time, a red bar with
  a knob and the remaining time in the sixth row, so the track info word-wraps into five. It hides with no length.
  The track info is asked again 2 s after a new title and while the position runs past the length or none is known
  (3 times per title).

## Absolute volume

- Stack (`avctp_vendorCmd`, `a2dp_absvol.c`): GetCapabilities lists event `0x0d`; RegisterNotification `0x0d` answers
  INTERIM with the car's volume, SetAbsoluteVolume answers ACCEPTED. Three GCF calls added to the AVRCP table:
  `BSS_AVRCP_RegisterAbsoluteVolume` (where events go), `BSS_AVRCP_SetAbsoluteVolume` (the car's volume, sent to the
  phone as CHANGED while Bluetooth is the car's active source), and `BSS_AVRCP_StopAbsoluteVolume` (the HMI telling the stack that media
  connection 20 is no longer the active entertainment source); the phone's volume comes back as
  `BSS_AVRCP_ABSOLUTE_VOLUME`. Both directions only depend on Bluetooth being the car's active source (`a->car`), not
  on the phone's play status, as AVRCP 1.4 has the sink own the volume at any time. `a->car` is set by `0x50a`/`0x50d` and cleared by `0x514` (even if
  AVRCP fails), by the audio reader's close (`MediaRm_io_read` records the reader OCB; `MediaRm_io_close_ocb` clears
  it so long-lived control fds on `/dev/wms/player1` do not hide the close), by A2DP link loss
  (`MediaRm_GcfMsgMgr_Event_ConnectionStateCB` → `a2dp_absvol_stop`), and by `BSS_AVRCP_StopAbsoluteVolume` on a
  BT → tuner switch (which only reaches MediaRm as `0x50c` pause); `0x50c` itself leaves it set. Becoming active
  sends the car's volume to the phone. A SetAbsoluteVolume while not active leaves the car's volume and answers
  with it. All of it changes under the stack lock; the car's play, pause and stop and the reader's close are passed from
  the device's handlers to the GCF message thread first (`a2dp_absvol_car` → `GCFMsgMgr_InsertEvent`, the close as
  a stop, so they take effect in the order they came), because the handlers run with the device's
  attribute lock held and must not wait for the stack lock, which the stack's worker holds while it waits for the
  media-out thread (`a2dp_encThread`). The state hangs off
  the MediaRm device's extension record (`mediarm_ext.h`: one struct for the trace counters, the fetch flags, the
  reader/ended state and the volume state, reached through `MediaRm_Ext`).
- MMI3GApplication: `CSGAvrcpVolumeApi` (`bt/CSGAvrcpVolumeApi.cc`) on the Bluetooth SCP link (`BluetoothMOCCADevice`),
  created and registered at link-up. Car → phone: hooks in `CPSoundSettingsHandler::responseVolumeInfo` (`FUN_087ef91c`)
  and `statusResponseVolumeLevel` (only for an external amplifier sink) map the entertainment volume to 0-127;
  `volumeRange` gives the range. Phone → car: the event goes to the `SPHSound` proxy's `setVolume`, the request the
  HMI's volume makes. `CAudioManagementPresCtrl::requestRequestConnection` (`FUN_087e5538`),
  `CAMPresCtrlResp::responseCurrentEntAudioSource` (`FUN_087ea0e0`) and `responseStopAudioSource` (`FUN_087e8e04`)
  call `avrcpVolumeStop` (`BSS_AVRCP_StopAbsoluteVolume`) whenever entertainment connection 20 stops or switches away.

## Open

- Confirmed on card 1113: absolute volume both ways (knob → phone through `responseVolumeInfo`) and the flush on a
  seek. Not yet confirmed: the flush on a skip.
- Not yet on the car: the event-driven reader (cushion, flush, discard until the device's event), for Bluetooth
  and Android Auto alike. Bluetooth playing, NEXT and PREV on the car: the new track starts without a piece of the
  old one and its start is not cut. Pause on the car: silent at once, no blip of music after it; play resumes. Skip
  on the phone: the old track plays out for about a quarter second, then the new one. `iom_dbg.txt`: `cushion 250ms`
  at the start, `flush req reason=next|prev|pause ...`, `flush reason=...`, `discard end skip: the device reports the new
  track` (`backstop` means the phone sent no track event within 600 ms), `discard end pause: play`.
- Not yet on the car: the AAC skip ending at the silence between the tracks. NEXT and PREV on the car twenty times
  with AAC: no piece of the old track after the change, the new track's start not cut. `iom_dbg.txt` per skip:
  `flush req reason=next ... discard=1`, `skip signal: the device jumped back|the device reports the new track after
  ~150ms`, `discard end skip: silence between the tracks, <bytes> bytes in ~350ms`, `cushion 250ms ... after a
  flush`, then the first `send` lines show `len=32` blocks before the new track's ~400-byte ones (no ~450-byte run
  before them as in car-1040-1). A `backstop, no silence ...` line with its `smallest block` dump means that phone's
  silence is not recognised: keep the dump.
- Not yet on the car: no old audio after a seek with AAC. The phone sends 6-7 more frames (about 150 ms) from before a seek,
  then 1-4 silent ones (106 and 165 ms after its report) or, on other seeks, none at all (card `ff17724`, four seeks). Seek the phone
  five times: each has `flush req reason=seek ... discard=1` and a `discard end skip` within about 250 ms.
- Not yet on the car: the parked read without the attribute lock (Transport and flush). Bluetooth playing, change
  to the radio and back after 2, 3 and 4 s, ten times each: the music resumes every time. `a2dp_dbg.txt`: every
  `cmd=50a start` has its `end ... status=0` in the same second, and an `avdtp ev=11` is followed by `connev 52`
  at once; `psslog`: no `timeout (60000 ms)` and no `BSS_HFP_Write` timeouts.
- First boot right after a flash: no reconnect and next/pause dead until a manual restart. Card `ff17724` had it with a
  log: PSSBSSProcess died 3 s after the phone connected (`run fault ... signal 11 code 1 ip 0x8224e42`) and nothing
  starts it again. The address is `avctp_svcEvent`, the answer to the AVRCP connect's service search, a stock bug: a
  phone that opens AVCTP itself while the car still searches is refused, the refused channel's close
  (`avctp_chanEvent` type 3) clears `link.acl`, and the answer then read `acl->dev`. btphone doing that gives the same
  fault at the same address. The answer is now ignored once the connect is closed, and the HMI's repeat connects
  AVRCP. Not yet on the car.
- SBC plays about 6 dB quieter than AAC and SD. Candidate: +6 dB input gain on c20 only while the stream is SBC
  (`CPAudioManagementDevCtrl::setAttributeInputGain`, InputGainOffset -13..13).
- Not yet on the car: the slot following the A2DP link (Source) and the position clock (Track progress); the
  tests are in `ANDROID-AUTO.md`: step 4 of "session end, mute, source list rows" and step 7 of "native rework".
- Not yet on the car: the reply keys (`avrcp_keys.c`). `a2dp_dbg.txt`: `metafetch 0 1 1` after each track change
  (result, calls, valid), and `sloginfo` has no `error when appending result`. Skip twenty times with music
  playing: no silence of a minute. If one comes back: `pidin` of io-media and PSSBSSProcess, `a2dp_dbg.txt`.
- Not yet on the car: the key reply count and the packet buffers (Track info). `a2dp_dbg.txt`: `metafetch 0 1 1`
  within a second of the first play and no `avrcpkey overlap`; after an `avrcpreg 5 11` the event registered just
  before it still fires (`avrcpnot 1 1` when the phone plays; `absvolst 10 1 <vol>` at the car's play and `absvolset <v> <v> 1`
  for the phone's volume keys, also while paused; `avrcpnot 2` and a `metafetch` after every skip). `psslog`: a
  `KEY_INDICATION ... RELEASE` after every `BSS_AVRCP_SendKeyCmd`, no `timeout (60000 ms)`.
- A second A2DP connection in one boot can fail (configured, then released with no open). The
  `gapconn`/`gaprej`/`conn48`/`a2dpopen` trace lines show where.
- Card `09e7ec3f07`, the first on the stock `/addr_ul/bss.ddb` again, list empty, phone paired in that boot (car
  opened A2DP at t=104, SBC): the HMI's `BluetoothDefaultListener#updateTrustedDevices` ran 25-40 times a second
  with one device, PSSBSSProcess took about 20 % and MMI3GApplication about 40 % of the CPU. When it began is not
  known: the slog ring was full of it and starts at t=340; the device list file was last written at t=240-299, so
  what repeats does not save the list. The phone closed A2DP at t=187 (io-media hang under Source); its HFP connect
  at t=200 was rejected (`gaprej 0 6 HFPGW`, HFP had been up since t=117) and nothing reconnected. Each update is
  one `setTrustedDevices` in `CBluetoothPresCtrl` (a device update from the stack, or an answer to
  `requestGetConnectionHistory`, which repeats itself while a history entry of an unpaired device is not removed).
  Read from the code, not yet seen in a trace: a stock loop. `responseGetConnectionHistory` asks the stack to remove
  every history entry of an address that is not paired and asks for the history again. The entry's service went
  through `CBTIdTable` as a UUID and comes back as the first name with that UUID (`SPPDUN` and `DUN` as `DUNGW`,
  `SPP` as `SPPCRD`, `IrMC_SERVER` as `IrMC`, `SAP` as `SIMAP`, an unknown name as the empty string), the stack's
  `history_remove_entry` wanted address and name exact, so such an entry stayed and the two went round for good.
  Entries without a device were left by `bt_devRemove`, which removed the device and kept its history, so the
  stock list file can hold them with an empty pairing list. Now `bt_devRemove` removes the address's history
  too, and `CSGBluetoothDevice` (`connection_history_names.cc`) keeps the exact service names from
  `Resp_BSS_GAP_ConnectionHistoryGet` (`0x08480c50`) and sends them back in `requestRemoveConnectionHistoryEntry`
  (`0x0847ff28`), while `history_remove_entry` stays exact-match (with trace `histrm`). Outgoing A2DP/AVRCP connects
  (`a2dp_streamWrite`, `avrcpdev_write`, `a2dp_connConnect`, `avrcp_connConnect`) also copied the address with
  `memcpy(..., strlen(...))` without the NUL byte into uninitialized `malloc` memory, so `history_add_entry` persisted
  unterminated `addr[18]` records into `bss.ddb` (`FC:41:...:DFtA2DP_SOURCE`) that `CBTDevice::setAddress` rejected as
  `""` and looped `histrm  "A2DP_SOURCE" 0 0` at 100% CPU; all four now NUL-terminate, `history_add_entry` rejects
  oversized fields, and `db_load` drops malformed history entries and resaves. On the car: no run of
  `updateTrustedDevices` lines in the slog, and `histrm` lines only at the start, if the list file holds such entries.
- The HFP connect rejected at t=200 on that card: the HMI still had HFP as connected. `AM STOP 106..103`, which
  follows an HFP disconnect within half a second on other cards, never came after the drop at t=187;
  `isConnectionAllowed` rejects a request of the same priority as the connected service and `CBTTaskAcceptService`
  one for a service that is connected. Which step lost the disconnect is not traced. One stock path is fixed:
  `BssHfp_Callback` named a local disconnect (reason 22) `BSS_DISCONNECT_REASON_LOCAL_TERMINATED`, the enum that
  `sPCtrl_EvntHfpDisconnected` parses it with has `..._TERMINATION`, so `BSS_HFP_DISCONNECTED` was dropped there
  and the HMI never heard of it; it sends the enum's name now. The handset (BTHS) and SPPCRD callbacks lost a local
  disconnect the same way (`sRcCtrl_EvntDisconnected`, `sPCtrl_EvntSppDisconnected`); their string, and the IrMC,
  PBAP and PBFTP ones, whose handlers ignore the reason, are changed too. The drop at t=187 was most likely the
  phone's (reason 19), which that does not cover. Two more places can lose it, read from the code and left as they
  are until a trace shows one: `sppch_rfEvent` type 4 in state 11 goes to state 2 without a disconnect or an event,
  and `sppch_chEvent` type 6 (the ACL is gone) frees the channel and calls the event handler with the type of the
  event before. The trace lines `spprf`, `sppev`, `hfpclose` and `hfpdisc` follow a disconnect through these: one
  the HMI hears of ends in `sppev 2`, `hfpclose` and `hfpdisc 0` (`spprf` before them when RFCOMM closed first).
- Not run on the car: the car's own A2DP reconnect (history entry, reconnect list 1, AAC first). To watch for:
  the car's connect and the phone's meeting at start, an SBC phone's SBC connect on the channel the failed AAC
  one left open (in the emulator it follows in the same second, `a2dpcodec 2 1 0` then `a2dpcodec 0 0 0`), and a
  trusted phone with media audio switched off (three `bt reconnect a2dp` lines with `present 1`, then no more
  and the reconnect indicator off; their `error` is the result a refusal gives, not known yet).
- Read from the code, not seen since the accept was fixed: a phone's configuration that is released before it
  was accepted still holds the stream slot `a2dp_connEvent` case 48 gave it (`ctx->slot`, never cleared), and
  case 54 (or 10) notifies that slot even when another stream has it now.
- Not traced: HFP interruption and resume, phone-side stop (the restart in `a2dp_status_thread` is a dead branch),
  disconnect while playing.
- The Control menu and FF/REW ran only in the emulator, not on a car. How far a phone seeks per second is its own choice.
- Group skip (`0x517`/`0x518`) has no stack case.
- Track progress not yet confirmed on the car, including that `CPlayerTrackPosition::m_12` is the duration.

## 3G Basic

No DM642, so PSSBSSProcess decodes: its own SBC decoder, the resampler to 44100 (the only rate of the FPGA's ent3
port), PCM in the `player1` ring, io-media-generic's `a2dp_player` graph (`wms_streamer`, `queue_filter`,
`damping_audio_writer`), `/dev/snd/pcmC0D0p`, INIC, amplifier. All of it is in the stock firmware, switched off in
`pss.cfg` and `mme_data.sql`. SBC only: there is no AAC decoder.

- PSSBSSProcess, mme-becker, MMI3GApplication and the Java outside the screen packages are the High's sources.
  `src/config/build.py` derives the BNav's `pss.cfg` (internal decoder, `SRC_Config1` at 44100, no
  `AdditionalDecoders`), `mme_data.sql` (its own, with the slot row) and `lsd.sh` (8 MB heap).
- `tools/lsd.py` leaves the other display's screen packages out (`basic`, `evolution`) and keeps a class without a
  source from the firmware's own `lsd.jxe`; of the basic screens `MediaScreenBag1`,
  `SettingsScreenBag1` and `SettingsScreenFactory` have a source.
- `wms_streamer` asks for the format once, when the source is selected (`0x400c0520`), and gives up when nothing
  plays yet. With the internal decoder (`f23c == 1`) and the link up the stack answers PCM at 44100 before the phone
  streams.
- `wms_control` asks for the phone's player settings (`0xc0080579`) at every open and metadata read, on the thread
  that also serves the audio reads. The stack answers 89 without asking the phone: nothing uses them, the call can
  wait 60 s, and a phone that has none gave a NULL read in `sMediaRm_BssAvrcpGetPlayerSetting_respDataDecompFunc`.
- The text for a source without a title is 27199 (27193 on the High).
- The car offers the phone every SBC rate and picks 44.1 kHz when it connects itself; the resampler takes the others.
- Run in the emulator only, never in a car.

## Trace

All of it is off unless its switch file exists when the process starts (`DEBUGGING.md`): `/HBpersistence/a2dp_dbg`,
`/HBpersistence/iom_dbg`, `/HBpersistence/pss_monitor`, `/HBpersistence/hmi_trace`.

`/fs/tmpfs/a2dp_dbg.txt` (stack, capped at 1 MB; `rm` restarts it), lines `t= <tag> <a> <b> <c>`:

| Tag | Fields |
|---|---|
| `connev`, `conn48` | `a2dp_connEvent`: type status state; index busy count |
| `a2dpcodec` | the car's own A2DP connect: codec type (2 AAC, 0 SBC), the step that failed (0 none, 1 connect, 2 no common configuration, 3 configure, 4 start), the error of the link open when the phone was not reached |
| `btplink` | the result of opening the link to the phone for an A2DP connect: 0 when it opened, else 1; the link's status byte |
| `a2dpaccept` | after a failed AAC connect: 1 when the phone had opened a connection itself and it was accepted, the stack's reason |
| `connfail` | a connect the stack could not complete: endpoint seid, reason, type |
| `swrite`, `iocb` | `a2dp_streamWrite` command slot result; `a2dp_ioCallback` type status active |
| `gapconn`, `gaprej` | every GAP service connect (0 passed on, 1 busy, 4 record already there) and reject |
| `a2dpopen`, `avrcpopen` | instance index busy count |
| `connstate` | AVRCP state, handle, up |
| `slot` | what MediaRm answers MME's slot check now: 1 the phone's media audio is up, 0 no device |
| `eof` | a read ended with 0 bytes because the link is gone: 1 it was parked, pid, tid of the reader |
| `avrcpkey` | `overlap` command: a command went out while its kind still waited for a reply; `none` event: a reply came with no key stored for it; `full` command: no free connection row |
| `avrcpreg` | event, result, pending mask: a notification register that failed busy and its retries |
| `avrcprsp` | a register-notification reply: the event registered last, error, chain active |
| `avrcpnot` | a notification that fired: event, value, the event registered last |
| `absvolreg` | phone registered event `0x0d`: label, car volume returned in INTERIM, `car` |
| `absvolset` | phone sent SetAbsoluteVolume: requested volume, replied volume, `car` |
| `absvolchg` | car tried to send `0x0d` CHANGED: volume, result (1 sent, 0 busy/pending, -1 not registered), `car` |
| `absvolst` | absolute volume state transition: source (`10`/`12`/`13`/`20` = devctl `0x50a`/`0x50c`/`0x50d`/`0x514`, `0` link loss, `1` HMI stop), `car`, car volume (`0` on link loss and HMI stop) |
| `histrm` | a history entry removal asked by the HMI: address, service name, 1 the exact entry was there, entries removed |
| `spprf` | an RFCOMM event of the HFP channel: type (3 disconnect asked, 4 disconnected), channel (255 none), its state |
| `sppev` | a channel event to the HFP link handler: type (1 up, 2 down), channel, reason; also a data event (27, 28) for a channel that is not in use |
| `hfpclose` | the HFP profile's disconnect: reason (19 remote, 8 link loss, 22 local), handle, 1 a disconnect call was open, 2 a close call |
| `hfpdisc` | `BSS_HFP_DISCONNECTED` at the phone control: 0 queued, 1 dropped; handle; reason name |
| `meta`, `metafetch` | metadata devctl handle valid; fetch result calls valid (result 1 is a failed call) |
| `50c`, `50e`, `514` ... | transport devctls with pid, tid and time |

`/fs/tmpfs/iom_dbg.txt` (io-media, capped at 600 KB): `player poller: event-driven on <path>`, `stream event`,
`prepare rate=<r> after <ms>ms (<w> wakes)`, `meta trackev` (track change),
`pos event <ms> <length>` (position and duration read on the device's event) and `pos event r=<error>`,
`phone state=<media state> flags=<old>-><new>` (the phone's play status) and `phone pause applied`, `bt status=<filter status> speed <old>-><new>
state=<graph state>` (what io-media tells MME), `audio dec tid <n> prio <old>->17` and `bt src tid <n> prio <old>->16` (audio decoder and live reader priority changes), `bt src end of stream` and `bt src read failed` (the reader got 0 bytes or an error), `flush req` (reason, discard state) and `flush` (reason, bytes dropped, time taken), `cushion` / `cushion aborted`, `discard end` (including `the device jumped back` and `silence between the tracks`), `skip signal` and `smallest block` (AAC skip), `phone quiet` (silence after the phone's pause or stop, before its flush), `dspfill` every 2 s (DSP ring and queue fill: latency is
`(used + q) / byte rate`), `dspabort`, `latm` (AAC parser), `acmd`/`ccmd` (DSP avsync and codec commands), `send`
and `dsp` for the first 8 KB after each codec reset.

`slog` has the HMI's media channels from `lsd.sh` (`hmi_trace`).
`/tmp/psslog_0*.log` has every GCF call and AVRCP event with the phone's answers (and phonebook entries: keep it
out of commits).
