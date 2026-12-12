# Android Auto

Wired Android Auto on the MMI 3G High: the phone on the car's USB, H.264 decoded by io-media on the DM642, the MMI
knob as Android Auto rotary input. Moved here from the separate `mmi3g-aa` project on 2026-12-12. None of it has run on
the car yet.

| Path | Contents |
|---|---|
| `src/aad` | `aad` (in-car daemon) and `iomplay` (io-media test player); the protocol core `aa.c`/`pb.c` is portable C |
| `src/aa-hmi` | HMI plug-in bundle: key logger, display context switching, control socket on `127.0.0.1:37001` |
| `tools/aa-host` | The same core on the laptop: `aa-host` (libusb or TCP) and `aa_loop` (phone simulator self-test) |
| `tools/aa_deps.sh` | Fetches pinned mbedTLS 3.6.7 and aasdk (head unit certificate) into `.cache/`, patches `x509.c` |

```sh
nix develop -c make aad aa-hmi    # out/build/aad/{aad,iomplay}, out/build/aa-hmi/mmi3gaa-hmi.jar
tools/aa-host.sh all test         # out/aa-host/{aa-host,aa_loop}, then runs the self-test
```

`aad` builds like `adblink`: GCC 3.4.4 `-std=gnu99`, binutils 2.16.1, the SDK crt and libgcc pieces, stubs of the
firmware's `libusbdi`, `libsocket` and `libc`. mbedTLS compiles unchanged with it. Neither output is in the firmware
image; push them with `mmi push` and start them with `mmi run`.

`aad` options: `-t <graph type>` (default `nv_trackplayer`), `-T` (no graph), `-u <url>`, `-d <dump.264>`, `-s <seconds>`,
`-v` (switch to Android Auto as soon as the session starts). It serves the video on `http://127.0.0.1:37002/aa.264`
and starts an io-media graph on it at `video_start`. NAV toggles between Android Auto and the stock screen; knob,
press, BACK, soft keys and prev/next go to Android Auto while it is shown.

## Transport: AOA or adb

adblink proves the part of the USB path that is shared: io-usb reports the phone to a libusbdi client next to the
stock drivers, `usbd_attach` and bulk pipes on the phone work, and data moves both ways at stream rates. Two routes
build on that.

### Route 1: head unit server over adb (no new USB code)

Android Auto's developer settings have "Start head unit server": the phone listens on its `localhost:5277` and speaks
the same protocol as over AOA (version, TLS, channels). Google's DHU uses it with `adb forward tcp:5277 tcp:5277`.
adblink already has an authenticated adb session; what it lacks is a forward (host-initiated) stream:

- `adb.c` opens streams only for `reverse:forward:` commands (`open_reverses`) and for phone-initiated OPENs
  (`on_open`). A forward needs adblink to OPEN `tcp:5277` and pump the stream into a local descriptor. The stream
  thread, queueing and flow control in `adb.c` are the same as for `on_open`; only the start differs.
- Interface: `adblink -f 37005=tcp:5277`: listen on `127.0.0.1:37005`, and for each accepted connection open the adb
  stream. `aad` then needs a TCP transport instead of USB (`-c 127.0.0.1:37005`), like `aa-host -c`.
- Cost: the phone needs Android Auto's developer mode and the head unit server started by hand after every phone
  restart. Fine for development, not for daily use.
- Throughput: 800x480 video is 1-4 Mbit/s; adblink's streams go through one 256 KB maxdata adb session with a WRTE/OKAY
  round trip per packet. `mmi bench` measures what it carries.
- Laptop: phone on the laptop, `adb forward tcp:5277 tcp:5277`, then
  `out/aa-host/aa-host -c 127.0.0.1:5277 -o - | ffplay -fflags nobuffer -f h264 -`. Works (2026-12-12, Pixel 9a):
  the phone answers protocol 1.7, TLS-ECDHE-RSA-WITH-AES-128-GCM-SHA256, all channels open and the launcher streams as
  800x480 H.264 Baseline level 3.1, about 26 KB/s on a mostly static screen. A new head unit is accepted once on the
  phone ("When safe, check your phone to start Android Auto").
- The phone ends the session (`startRequiredServices failed`) unless service discovery offers media, speech and
  system audio and a microphone (channel 7); `aad` and `aa-host` always advertise them.
- Connecting to 5277 and closing without a version request leaves the phone's projection process in `Already
  connected`: the next session crashes it. `adb shell am force-stop com.google.android.projection.gearhead`, then
  start the head unit server again.

### Route 2: AOA (the product path, `aad` as written)

`aad` switches the phone with AOA control requests 51/52/53 and opens the `18d1:2d00`/`2d01` accessory's bulk pipes.
With USB debugging on, the phone re-enumerates as `2d01` with interface 0 the accessory and interface 1 adb, so adblink
can stay connected during an Android Auto session if io-usb lets two clients attach different interfaces of one
device (untested). What adblink taught and `aad` does not have yet:

- Insertion callbacks only record the device; adblink's main loop picks it up. `aad` does the AOA control transfers
  inside the insertion callback.
- Bulk completions sometimes arrive without the libusbdi callback; adblink polls `usbd_urb_status` with 1-32 ms
  backoff. `aad` waits 50 ms between polls, up to 50 ms extra per transfer, which shows as video stalls.
- Removal: adblink aborts the pipe on removal (`g.gone`); `aad`'s bulk-in waits forever.
- Zero-length packet after a bulk OUT that is a multiple of the max packet size; Android's accessory gadget reads
  16 KB requests and waits for a short packet. `aad` sends none.
- Control pipe: `aad` opens it with the device descriptor. `iofs-pfs` (`src/iofs-pfs/ptp.c`, `send_usb_command`)
  opens the endpoint-0 descriptor and falls back to `usbdi_sync_io` on `EBADF`; copy that if the AOA requests fail.
- Who owns the phone: `vdev-medialaunch`'s PFS rule starts `io-fs-media` (`iofs-pfs`, MTP) for any device. Whether it
  holds the phone while adblink works, and whether it grabs `18d1:2d00`/`2d01`, is not logged yet; `ignore=18d12d00
  ignore=18d12d01` on that rule keeps it off the accessory.

Plan: route 1 first, since it needs only the adblink forward and tells whether the video path (io-media from HTTP, the
DM642 at 800x480 level 3.1, latency) works at all. Then port adblink's USB handling (record-only callbacks, `bulk()`,
removal, ZLP) into `aad` for route 2. The protocol core is shared by both.

## Open, in order

1. `iomplay` on the car with test clips (800x480 Baseline level 3.0 and 3.1, `.264`/`.ts`/`.mp4`): does io-media decode
   them and does anything appear on screen (layermanager, contexts 5/6).
2. `aa-hmi`: J9 loading a jar next to `-jxe` (`-Xbootclasspath/a:` plus `-Dlsd.bundles=<file>` in `lsd.sh`). With
   `src/lsd` in this repo, the bundle can instead go into the HMI source and the jxe.
3. Route 1 on the car, then route 2.
4. Audio (media, guidance, mic), sensors beyond driving status and night, NAV ownership.

## Firmware facts

Paths are relative to the 3G High K0257 images under `firmware/3gh-k0257/`.

## USB

- `io-usb -d ehci -d ohci`, one root port, exposed on the AMI connector.
  `usbPowerMonitor` switches the port off on overcurrent.
- `lib/libusbdi.so.2` (QNX USB client API): `usbd_connect` (insertion/removal callbacks), `usbd_attach`,
  `usbd_select_config`, `usbd_open_pipe`, `usbd_setup_vendor` (AOA control requests 51/52/53),
  `usbd_setup_bulk`, `usbd_io`. `iofs-usb-ipod.so` uses the same calls for the Apple iAP switch, so it's a working reference.
- `vdev-medialaunch -f/etc/umass-enum.cfg` starts drivers by vendor/device ID. The last rules are wildcards:
  `type=PFS` → `io-fs-media` (`iofs-pfs.so` = **MTP** client; `ignore=0b951720 ignore=0b957720` in its args), then
  `type=MSD` → `devb-umass`. A phone in MTP mode will be claimed by io-fs-media; vdev-medialaunch also accepts `-I` ignore lists.
- Plan: add `ignore=18d12d00 ignore=18d12d01` (AOA accessory, accessory+ADB) to the PFS rule so our daemon owns the
  accessory device. Open: whether we can send the AOA switch to a phone that io-fs-media has already attached (MTP).
  Fallback: set the phone's USB mode to "charging only"/no MTP, or add its pre-switch ID to the ignore list.

## Video

### Decode hardware

- `etc/NvDspCodecs.elf` is TI C64x code (`videoC6x.c`, `IS_H264_BP_Dec_C64x`, `IS_H264_MP_Dec_C64x`):
  Ittiam H.264 Baseline and Main decoders, plus MPEG-2/4, DivX, WMV. It runs on the **DM642 DSP**,
  loaded by `NvElfLoader -f /etc/NvDspCodecs.elf`, with `devg-NVTS` as its resource manager.
- `etc/videoctrl-Audi3G.cfg`: DM642 output → NVIDIA VCAP input 1 → display. VCAP input 0 is the ADV7180
  (rear-seat entertainment, camera A/B composite inputs).
- GPU: NVIDIA PCI `10de:0187`, `devg-nv.so`. Display 3 is 800×480 ARGB8888 at 60 Hz (`etc/system/config/display.conf`).
- Limits seen in `io-media-nvidia`: *"Baseline profile H.264 bitstreams exceeding level 3 are not supported"*,
  plus "not supported" messages for Main/High/Extended. The DSP image has an MP decoder anyway; which path rejects what is open.
  `NvDspCodecs.elf` asserts `width < 720` in `NvMixer_Video.c`, which may or may not apply to the main video path.
  Android Auto's smallest mode is 800×480 Baseline, normally level 3.1. If needed, rewrite `level_idc` in the SPS to 30.

### io-media

- `io-media-nvidia -S -c /etc/iom.cfg` is QNX io-media (MMF). Plugin dir `/lib/dll/mmedia` (`mp4_parser.so`, `wma9_*`;
  GCC 2.95 C++ ABI). Client library `libmmedia.so.1` (`MmCreateGraph`, `MmAttachChannels`, ...).
- Graph types: `trackplayer`, `nv_trackplayer`, `nv_discplayer`, `dvdtrackplayer`, `cdtrackplayer`, `a2dp_player`, `trackcopier`.
- Input schemes: `file:`, `http://` (`http_streamer`, buffered), `tmpfile:`, `fildes_streamer`, `wms:`, `dvd:`, `cdda:`.
- Known extensions include `.264`, `.m2t`, `.trp`, `.mp4`, `.m4v`, `.3gp`, `.avi`, `.mpg`, `.vob`, `.wmv`: a raw H.264 elementary
  stream and MPEG-TS (`CNvTransportParser`) are both candidates for a live, non-seekable feed.
- Control API is `iom_*` (statically linked into `sbin/mme-becker`): `iom_create_graph`, `iom_attach_input`,
  `iom_attach_output_to_graph`, `iom_play`, `iom_get_video_info`, `iom_read_events`, ... over
  `/dev/io-media/graphs/<name>` and `/dev/io-media/controls/<name>`. Outputs: `EncodedVideoOut`, `EncodedAudioOut`, `RawAudioOut`.
  QNX never documented it (header `<iomedia/api.h>`, not public). Forum usage: `iom_create_graph(type, name, 0)`,
  `iom_attach_input(graph, "<scheme>:<path>", fid)`.
- `iom_*` reversed from `sbin/mme-becker` (library at `0x81c7de0`–`0x81c9500`; `tools/shx.py`, map in `out/re/iom-map.txt`).
  Every call is a `devctl`/`devctlv` on the graph fd, class `0x0f`:

  | Call | mme-becker | DCMD | Payload |
  |---|---|---|---|
  | `iom_create_graph(type, name, flags)` | `0x81c8180` | — | `open("/dev/io-media/graphs/<type>/<name>")`, returns the graph fd |
  | `iom_attach_input(fd, url, fid64)` | `0x81c83a0` | `0x80040f01` | iov: `fid` (8 bytes), `url\0` |
  | `iom_attach_output_to_graph(fd, name)` | `0x81c82c0` | `0x80040f20` | `name\0`; returns an output id |
  | `iom_set_output_file(fd, url, …)` | `0x81c8420` | `0x80080f40` | |
  | `iom_set_metadata` | `0x81c84c0` | `0x800a0f41` | |
  | `iom_play(fd)` | `0x81c85c0` | `0x0f06` | none |
  | (stop?) | `0x81c85e0` | `0x0f07` | none |
  | `iom_set_time_notification(fd, ms)` | `0x81c8aa0` | `0x80040f0c` | int |
  | `iom_get_status` | `0x81c88c0` | `0x40180f09` | 24-byte out |
  | `iom_get_time` / `seek_time` | `0x81c8740` / `0x81c8780` | `0x40200f08` / `0x80100f0e` | |

  Example from the track copier: `iom_create_graph("trackcopier", "mme_mediacopier", 0)` → `iom_set_output_file` →
  `iom_attach_input(fd, url, 1)` → `iom_set_time_notification(fd, 1000)` → `iom_play(fd)`.
  The audio output name comes from MME's DB: `outputdevices` `defaultoutput` = `mixer:DSPOUT_TDM1_51_SAD`.
- Video display is set up by `MMI3GApplication`'s `CPMMEPlayerPresCtrl`: `lmgrComponentConnect`, `lmgrRegisterDisplayable`,
  `lmgrUpdateVfb`, `requestSetVideoFormat` (source/dest rects). With our own graph that may not happen, so we may need to
  call the layermanager devctls ourselves, or start playback through MME so the stock path runs.
- Stock 3G High plays only DVD video: video extensions are commented out in `etc/mme.conf`; 3G+ K0942 enables mp4/avi/mpg/mov/wmv.

### Display

- Chain: `NvElfLoader` → `devg-NVTS` → `io-media-nvidia` → `io-display` → `layermanager -c /etc/layermanager_nvidia.cfg`.
- `layermanager` (`/dev/layermanager`) composites libgf layers. Its devctls: `lmgrRegisterDisplayable`, `lmgrShowDisplayables`,
  `lmgrSetChroma`, `lmgrSetOpacity`, `lmgrSetSourceViewport`, `lmgrSetDestinationViewport`, `lmgrGetVfb`, `lmgrUpdateVfb(Rect)`,
  `lmgrLockDisplay`, `lmgrScreenshot`.
- devctl codes (class `0x05`, traced from `usr/bin/layermanager` handler at `0x8042940`).
  Payloads are int arrays matching the log formats:

  | cmd | DCMD | Call | ints |
  |---|---|---|---|
  | 1 | `0x80040501` | UnregisterDisplayable | id |
  | 2 | `0x800c0502` | ResizeDisplayable | id, w, h |
  | 3 | `0xc0100503` | GetVfb | → surface data |
  | 4 | `0x80040504` | UpdateVfb | id |
  | 6 | `0xc00c0506` | probably ShowDisplayables (ctx ids) | |
  | 7/8 | `0x80040507`/`08` | Lock/UnlockDisplay | display |
  | 9 | `0x800c0509` | SetOpacity | 3 |
  | 10 | `0x8018050a` | SetDestinationViewport | 6 |
  | 11 | `0x8014050b` | SetSourceViewport | 5 |
  | 12 | `0xc00c050c` | GetDimension | |
  | 13 | `0x8008050d` | Screenshot | |
  | 14 | `0x8014050e` | UpdateVfbRect | 5 |
  | 16 | `0x80100510` | SetChroma | 4 |
  | 17 | `0xc00c0511` | SetRefreshRate | |

  RegisterDisplayable is not in the traced branch (likely cmd 0).
- Clients: `MMI3GApplication` (needs `/dev/layermanager` and `/dev/videoctrl`) and the Java HMI. `dev-videoctrl` switches VCAP
  sources (`gf_vcap_*`). `libgf.so.1` is on the unit, so our process could also attach a layer directly.

## Audio

- `io-audio -dhbfab` (FPGA `10ee:9308`) PCM devices, from `sss/general/default.cfg`:
  `pcmC0D0p` ent3, `pcmC0D1p` **navi** (nav prompts, played by SSSProcess), `pcmC0D2p` SDS, `pcmC0D3p` BT-Tr (phone),
  `pcmC0D4p` NAD, `pcmC0D5p` tones; capture `pcmC1D0c` **MicINRefBTNad** (mic + echo reference).
- io-media mixer endpoints: `DSPOUT_TDM1_51(_SAD)`, `DSPOUT_TDM1/2/3_20(_SAD)`, `DSPOUT_PCI1/2`, `DSPIN_TDM1/2/3_20`.
  Media audio goes `mixer:DSPOUT_TDM1_51_SAD`.
- `libasound.so.2` is on the unit (QNX `snd_pcm_*`).
- Android Auto mapping: media → io-media graph or `pcmC0D0p`; guidance → `pcmC0D1p` with the HMI announcing a nav
  prompt (audiomanagement DSI) so the amplifier ducks music; voice input → `pcmC1D0c`. Open: concurrent opens next to
  SSSProcess, and which audio source must be active for `ent3` to reach the speakers.

## Car data (Java side)

- Driving state: `de.audi.atip.sysapp.SpeedThresholdListener` (`exceedsUpperThreshold`/`belowLowerThreshold`), registered via
  `systemApp.registerCallback(listener, 0)`; `media/app/MediaSpeedListener` uses it for the TV/DVD speed lock. That lock is
  Java-only, so our screen isn't affected, and we can forward the same state to Android Auto as driving status.
- Position: `DSINavigationListener.updateSoPosPosition(PosPosition{longitude, latitude, heading, speed, reliability})`.
- Day/night: `DSIMapViewerListener.updateDayNightView(boolean)` (used by `navi/app/map`).
- `MMI3GApplication` "video watchdog" (`CVideoWatchdogWorker`, `DEVCTL_VWD_*`) monitors that video frames keep updating, per source/sink
  (rear-camera safety). It is not a speed lock.

## Java runtime

- IBM J9 2.3 (`j9/bin/*23.so`), CDC Foundation 1.0 class library (`libjclfoun10_23.so`), about the Java 1.3 API, no NIO.
- Options: `-cp`, `-Xbootclasspath/a:`, `-Xbootclasspath/p:`, `-jxe:<file>`. So extra classes next to the JXE should load.
  `src/aa-hmi` compiles with javac 1.4.2 `-source 1.3 -target 1.3` against `out/build/lsd/lsd.jar`.

## Android Auto protocol

Field numbers and message IDs come from aasdk's `aasdk_proto/*.proto` (pinned in `tools/aa_deps.sh`).

- Frame: `[channel][flags][size16 BE]`, plus a 32-bit total plaintext size on FIRST fragments (flags FIRST=1 without LAST=2).
  Flags: CONTROL=4 (only `ChannelOpenResponse` on service channels), ENCRYPTED=8. At most 16 KiB of plaintext per frame;
  each frame is encrypted on its own (one TLS record).
- Message: 16-bit BE ID, then protobuf. Version request/response, `SSL_HANDSHAKE` and `AUTH_COMPLETE` are plaintext.
- The head unit is the TLS client (TLS 1.2, verify none) and presents aasdk's JVC Kenwood certificate signed by
  "Google Automotive Link". That certificate's validity uses UTCTime with a `-0700` offset, which strict DER parsers
  reject; `tools/aa_deps.sh` patches mbedTLS `x509.c` to accept it.
- Channels: 0 control, 1 input, 2 sensor, 3 video, 4 media audio, 5 speech, 6 system audio, 7 mic, 8 bluetooth.
- Video: 480p = 800×480 H.264 Baseline, Annex B. The first media message is SPS/PPS without timestamp; later ones carry
  an 8-byte BE timestamp. Every media message is acked (`max_unacked` = 1).
- Input: rotary = scan code 65536 with a relative delta; buttons are Android key codes (ENTER 0x17, BACK 4, HOME 3, ...).
