# A2DP on the 3G High (K0257)

The K0257 firmware ships an unfinished A2DP sink: the stack, MME and io-media have the pieces, but the config leaves
it off and every layer has gaps. Main fixes them in the firmware's own code. The car (Pixel 9a) plays SBC and AAC,
with play, pause, next and previous, track info and absolute volume in both directions.

Addresses are load addresses in the stock binary. A changed function in a binary that is still partly in asm only
runs when its object is in `layout/<binary>.pinned` and the stock function has a `#: patch` line there
(`WHOLE-BINARY.md` section 9). To check a patch, the built binary's first 3 words at the stock address are
`0x402bd001 0x90009 <new address>`.

3G+ (K0942) ships a finished A2DP and is the reference for a missing piece. It is read only, never built.

## Config

All in `src/config/`, built into efs-system and ifs-root by `make fw`.

| File | Change |
|---|---|
| `pss.cfg` → `etc/pss.cfg` | `Bluetooth.Services` lists A2DP and AVRCP; raw SBC to io-media (`UseInternalSbcDecoder = NO`), decoded by the DSP's `SBCDEC`; MediaRm device `player10`; own device list `/HBpersistence/bss_a2dp.ddb` (phones pair again once); `MonitorService.MonitoringEnable = 1` writes the GCF trace to `/tmp/psslog*` |
| `pss_aac.cfg` | `pss.cfg` plus an AAC endpoint (`AdditionalDecoders ..., 2, 0x80018C83E800`: MPEG-2 AAC LC, 44.1/48 kHz, VBR) |
| `PSSBSSProcess.sh` | starts the stack with `pss_aac.cfg` unless `/HBpersistence/a2dp_sbc` exists; starts adblink |
| `A2DP.esd`, `a2dp_aac_on.sh`, `a2dp_aac_off.sh` | green menu screen "A2DP" that clears or sets `a2dp_sbc` (takes effect on the next restart) |
| `mme_data.sql` | slot `/dev/wms/player10`, type 9 (stock has it commented out) |
| `lsd.sh` | `-Dmedia.config.bt=installed` (without it there is no Bluetooth source and pairing offers handsfree only), media and Bluetooth log channels |

`Media1.ControllerAutoConnect` stays 0: with 1 the stack's own AVRCP connect collides with the HMI's
(`BSS_GAP_ERROR_DEFAULT`) and Java drops A2DP.

## Connect

- The HMI accepts AVRCP from the phone: `BluetoothItemManager.updateSupportedBTProfiles` adds `0x400 | 0x40000` to
  the HMI mask under AMI (stock adds them to the SDP mask only).
- `BluetoothDefaultListener` connects AVRCP itself (`ConnectAvrcpTarget2Command`) 5 s after the phone's audio source
  connects without it, up to 3 tries. `/HBpersistence/a2dp_noavrcp` turns it off. Until AVRCP is up, play, skip and
  track info answer 89 in the stack.
- The stack's SDP record says AVRCP 1.4 with the amplifier category (stock 1.0), so phones send metadata and use
  absolute volume. A phone paired before may need pairing again to see it.
- `history_event.c` keeps A2DP and AVRCP out of the connection history (the HMI looped on those entries).
- Stack: `a2dp_connEvent` case 48 and `openA2dpDevice`/`openAvrcpDevice` scanned past the end of their slot tables
  and reject now when they are full.

## Source

- MME probes `/dev/wms/player10` and makes one library row with `ftype = 5` (`mss_bluetooth_*`). The ftype stays 5:
  it keeps the stream out of every browse and track list.
- `SysConstManager` defaults `media.config.bt` to installed.
- `MediaSlot.getContentType()` maps slot type 13 (only the Bluetooth slot reports it) to content 7,
  `AudioStreamContent`: the AUX screen `mediaMvAuxMain`, no browsing, and c20 fades in without waiting for a
  playing state. Stock content 1 opened the USB/SD data screen and timed c20 out with error 6.
- The SETUP key on that screen goes to the Bluetooth settings for source 11.

## Play

- `CPMediaPlayerDefaultCtrl` (the controller slot type 9 gets): for device type 9 `setMedium` calls
  `setDeviceIsReadyForPlayback` with the device's one ftype-5 row, so a track session exists.
- `CPMMETracksessionManager::setPlaymode` gives device type 9 play mode DEVICE (like the CD changer), so skips go to
  `mme_next`/`mme_prev` instead of replaying the one-row session.
- mme-becker `cc.c`: the Bluetooth row always goes through `iom_set_device` (first play, replay and
  `graph_input_restore`); `cc_queue.c` skips device-info polling for it.
- io-media `a2dp_set_device`: sets `MM_WMS_PATH` on the `wms_control` filter (stock never did, so the open failed),
  starts the status thread only after `attach_input` succeeds, and subscribes the graph to the track event.
- `nv_track_prepare`: the `BT@<rate>.16.2.<SBC|AAC>:<path>` buffer is `strlen + 20` (stock was 1-3 bytes short and
  corrupted `t`).
- `nvaudio_on_ptm`: no end-of-track checks on a graph with a `wms_control` filter (duration 0 ended it after 1 s).
- `FileAudio` Configure keeps the clock at rate 1 for a `BT@` URL, as 3G+ does. Stock sets rate 0.0, and nothing
  later sets it for a non-seekable source, so the DSP avsync never ran.
- `wms_open` no longer sends STOP; the start (`0x50a`) resumes a paused phone.

## Audio

Phone → stack (AVDTP, `a2dp_evMediaData`) → MediaRm ring `/dev/wms/player10` → io-media `nv_bt_src_read` → DSP
decoder (`SBCDEC` or `AACDEC`) → c20, the same mixer path as SD and USB.

- `nv_bt_src_read` reads 8 KB at a time (stock 64 KB, about 1.6 s of SBC).
- Stack: the play and passthrough threads put back a buffer they hold when the other get fails (stock lost one out
  buffer per suspend until audio stopped for good), `a2dp_audioClose` keeps the connection name, `a2dp_reserve`
  stops at the table count, and `MediaRm_ReplyPending`/`MediaRm_io_read` take `dev->mutex` around the parked read.
- AAC: the accepted configuration carries the codec type to MediaRm, and `0x400c0520` reports it (SBC 1, AAC 3).
  AAC media packets keep the RTP payload behind a 2-byte prefix (bit 15 the RTP marker, bits 0-14 the length);
  `nv_bt_src_latm.c` joins them into AudioMuxElements, reads the StreamMuxConfig and delivers one raw AU per buffer
  to `AACDEC`. `a2dp_addEndpoint` allocates the full caps length (stock copied 4 bytes). The car's own connect
  only offers SBC, so AAC needs the phone to configure the stream.
- Loudness: AAC plays at the SD level. SBC is about 6 dB quieter, lost in the DSP `SBCDEC` (plain stereo instead of
  joint stereo made no difference).

## Transport and flush

- Next/previous: DSI `skip` → `skipOnPlay` (play mode DEVICE) → `_msgnext`/`_msgprev` → `iom_send_command` →
  `MM_WMS_NEXT`/`PREV` → devctl `0x50e`/`0x50f` → AVRCP forward/backward. Pause is `0x50c` from MME's speed 0.
- `AudioStreamContent` holds the volume lock (connection 5) while Bluetooth is suspended, so a mute and the volume
  knob release the mute without resetting the level.
- A skip or seek drops the audio io-media and the DSP already buffered (`a2dp_flush.c`, `nv_file_audio_flush.cc`):
  clock Stop, decoder flush (DSP codec abort and reset), clock restart. The source thread keeps running, so one read
  buffer of the old track still plays.
  - Car key: `nVAudio_send_command` asks for a flush after `0x50e`/`0x50f`.
  - Phone track change: `sMediaRm_EvntMediaTrackChange` flushes only when the old track stopped more than 3 s before
    its end (`a2dp_track_flush`). The Pixel drops the position to 0 before its track event, so the last position
    before a drop within 3 s counts. Track events within 1.5 s of the last never flush; no duration (YouTube) never
    flushes, so a natural end never cuts and gapless albums stay gapless.
  - Seek: `sMediaRm_EvntMediaPositionChange` flags a jump of more than 2 s against the elapsed time, except a drop
    below 1 s and the first 3 s after a track event. Car FF/REW (`0x510`/`0x511`) and the resume after a scan
    (`0x50d`) ask for one too.

## Track info

- Stack: the metadata devctls never block. With no valid data they answer empty and `MediaRm_FetchThread` calls
  `BSS_AVRCP_GetMediaInfo` with a 1 s timeout (stock 60 s, on the resource manager thread), repeating a failed or
  stale call up to 3 times; success raises the track bit. A new AVRCP connection also raises it.
- io-media: `a2dp_load_metadata` reads the control filter's `MediaMetadataReader` into the track's tags (stock never
  called it and marked the track "no metadata"). The track event and a 2 s poll while playing reload it and send
  event 14 when title or artist changed.
- MME: `handle_iom_ev_metadata` also runs for the Bluetooth track (`bt_track`), so every change rewrites `nowplaying`
  and sends 0x29.
- MMI3GApplication: `CPMediaPlayerDefaultCtrl::requestTrackInfo`, for device type 9, runs the `nowplaying` detail
  query (`CPMMEDirectedSyncDetailTr`) on the `mme` DMS facade and answers `responseTrackInfo` (stock answered
  empty). The query is not live, so each request restarts it.
- Java: `AudioStreamContent` asks on activation, on play state changes and when audio becomes audible, and shows
  title, artist and album on `ipodTitleLabel` (20126) and `trackNameLabel` (instrument cluster); text 27193 until
  a title arrives. `AbstractLabelWidget.setWordWrap` wraps each line by pixel width into the 6 rows: spare rows go
  to the title, then artist, then album, and "…" only ends a line that still does not fit.

## Absolute volume

- Stack (`avctp_vendorCmd`, `a2dp_absvol.c`): GetCapabilities lists event `0x0d`; RegisterNotification `0x0d`
  answers INTERIM with the car's volume, SetAbsoluteVolume answers ACCEPTED. Two GCF calls after the stock AVRCP
  table: `BSS_AVRCP_RegisterAbsoluteVolume` (where events go) and `BSS_AVRCP_SetAbsoluteVolume` (the car's volume,
  sent to the phone as CHANGED while streaming); the phone's volume comes back as `BSS_AVRCP_ABSOLUTE_VOLUME`. The
  state hangs off the MediaRm device at `dev + 0x21c`.
- MMI3GApplication: `CSGAvrcpVolumeApi` (`bt/CSGAvrcpVolumeApi.cc`) on the stock Bluetooth SCP link
  (`BluetoothMOCCADevice`), created and registered at link-up. Car → phone: hooks in
  `CPSoundSettingsHandler::responseVolumeInfo` (`FUN_087ef91c`) and `statusResponseVolumeLevel` (only for an
  external amplifier sink) map the entertainment volume to 0-127; `volumeRange` gives the range. Phone → car: the
  event goes to the `SPHSound` proxy's `setVolume`, the request the HMI's volume makes.

## Open

- Card 1113 (knob → phone through `responseVolumeInfo`, the 1 s GetMediaInfo timeout, flush on skip and seek) is
  built and not yet run on the car.
- First boot right after a flash: no reconnect and next/pause dead; a manual restart fixed it. No logs yet.
- SBC plays about 6 dB quieter than AAC and SD. Candidate: +6 dB input gain on c20 only while the stream is SBC
  (`CPAudioManagementDevCtrl::setAttributeInputGain`, InputGainOffset -13..13).
- The stack's `avrcpGcfCallback` drops a GetMediaInfo reply when an AVRCP event arrives between the call and its
  reply ("error when appending result"). The timeout and retries work around it; the fix needs the callback in C.
- A second A2DP connection in one boot failed once (card 1098: configured, then released with no open). The
  `gapconn`/`gaprej`/`conn48`/`a2dpopen` trace lines are there for the next time.
- No `A2DP_SINK` reconnect list in `CBluetoothPresCtrl` (3G+ has one): after an ignition cycle A2DP comes back only
  if the phone reconnects it.
- Not traced: HFP interruption and resume, phone-side stop (the restart in `a2dp_status_thread` is a dead branch),
  disconnect while playing.
- FF/REW: `nVAudio_send_command` accepts only next and previous; whether MME's speed change reaches `0x510`/`0x511`
  was not read. Group skip (`0x517`/`0x518`) has no stack case.
- GCF monitoring (`psslog`) costs performance; set `MonitoringEnable = 0` once it is no longer needed.

## Trace

`/fs/tmpfs/a2dp_dbg.txt` (stack, capped at 1 MB; `rm` restarts it), lines `t= <tag> <a> <b> <c>`:

| Tag | Fields |
|---|---|
| `connev`, `conn48` | `a2dp_connEvent`: type status state; index busy count |
| `swrite`, `iocb` | `a2dp_streamWrite` command slot result; `a2dp_ioCallback` type status active |
| `gapconn`, `gaprej` | every GAP service connect (0 passed on, 1 busy, 4 record already there) and reject |
| `a2dpopen`, `avrcpopen` | instance index busy count |
| `connstate` | AVRCP state, handle, up |
| `meta`, `metafetch` | metadata devctl handle valid; fetch result calls valid (result 1 is a failed call) |
| `trackchg`, `pos` | track event: position duration flush; position: position delta elapsed jump |
| `50c`, `50e`, `514` ... | transport devctls with pid, tid and time |

`/fs/tmpfs/iom_dbg.txt` (io-media, capped at 600 KB): `meta load`/`meta trackev`/`meta poll` (track info), `flush
req` and `flush` (reason, bytes dropped, time taken), `dspfill` every 2 s (DSP ring and queue fill: latency is
`(used + q) / byte rate`), `dspabort`, `latm` (AAC parser), `acmd`/`ccmd` (DSP avsync and codec commands), `send`
and `dsp` for the first 8 KB after each codec reset.

`slog` has `avrcp car` and `avrcp send` on every knob step and the HMI's media channels from `lsd.sh`.
`/tmp/psslog_0*.log` has every GCF call and AVRCP event with the phone's answers (and phonebook entries: keep it
out of commits).
