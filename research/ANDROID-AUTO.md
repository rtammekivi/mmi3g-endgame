# Android Auto

Wired Android Auto on the MMI 3G High: the phone on the car's USB, H.264 decoded by io-media on the DM642, the MMI
knob as Android Auto rotary input. Moved here from the separate `mmi3g-aa` project on 2026-12-12. First car test on
2026-12-13: see "Car test 2026-12-13".

| Path | Contents |
|---|---|
| `src/aad` | `aad` (in-car daemon) and `iomplay` (io-media test player); the protocol core `aa.c`/`pb.c` is portable C |
| `src/lsd/de/audi/tghu/fwhmi/AndroidAutoLink.java` | In the HMI: control socket on `127.0.0.1:37001`, display context switching, which keys Android Auto takes |
| `tools/aa-host` | The same core on the laptop: `aa-host` (libusb or TCP), `aa_loop` (phone simulator self-test), `adbfwd` (adblink's adb core and `-f` on libusb) |
| `tools/aa_deps.sh` | Fetches pinned mbedTLS 3.6.7 and aasdk (head unit certificate) into `.cache/`, patches `x509.c` |

```sh
nix develop -c make aad lsd       # out/build/aad/{aad,iomplay}, out/build/lsd/lsd.jxe
tools/aa-host.sh all test         # out/aa-host/{aa-host,aa_loop,adbfwd}, then runs the self-test
```

`aad` builds like `adblink`: GCC 3.4.4 `-std=gnu99`, binutils 2.16.1, the SDK crt and libgcc pieces, stubs of the
firmware's `libusbdi`, `libsocket` and `libc`. mbedTLS compiles unchanged with it. `aad` is in efs-system (`/mnt/efs-system/bin/aad`) and `PSSBSSProcess.sh` keeps it running as
`aad -v -C 2 -W 0 -n 6` (USB accessory mode, switched by `aad` once its startup hold is over; protocol 1.6 for the destination distance and ETA; auto-show, ChaCha20 only, uncropped 800x480 with the 800-wide DSP image that card 1124 ships as `/etc/NvDspCodecs.elf`, stock-width image as `/etc/NvDspCodecs720.elf`; the feed padding is 1 ms by default now, see "Latency: key to screen" for what to retest), log `/tmp/aad.log` (last run only). To run a test build instead, push it to `/fs/tmpfs`,
`touch /tmp/aad.hold; slay aad` (the loop pauses while the file exists) and start the copy by hand; `rm /tmp/aad.hold`
and `slay aad` go back to the flashed one. The other tools are pushed with `mmi push` as needed. `aad` blocks SIGTERM,
SIGINT and SIGHUP and takes them in one thread: it answers every pending and new read on both feeds with EOF, stops sends
`SESSION 0`, stops the video graph, detaches the paths and exits. Killed outright (`slay -9`, or
before this), a dying `aad` blocked in io-media while io-media's reader waited on `aad`'s dead resource manager, and the
whole media side hung until reboot (car 2026-12-14/15).

On/off: SETUP MMI > MMI 3G endgame has an "Android Auto" checkbox (model 110199, on by default). Unchecked, the HMI
creates `/HBpersistence/aa_off` and sends `QUIT` on the control socket, which `aad` takes as SIGTERM (the shutdown
above); the `PSSBSSProcess.sh` loop does not start `aad` while the file exists, and the HMI answers any `aad` that
connects anyway with `QUIT` and ignores its `SESSION 1`, `SHOW` and `SRC 1`. adblink runs either way. Checked, the
file is removed and the loop starts `aad` within 5 s.

`aad` options: `-c <host:port>` (TCP to a head unit server instead of USB accessory mode; reconnects every 5 s),
`-t <graph type>` (default `trackplayer`), `-T` (no graph), `-o <output>` (default `mixer:DSPOUT_PCI1_RIPPER`),
`-O` (no output), `-u <url>`, `-d <dump.264>`, `-s <seconds>`, `-a '<key> <value>'` (audio setting, see "Audio"),
`-A` (no audio),
`-l <level>` (lower the SPS `level_idc`, e.g. `30`, if the decoder refuses 3.1), `-v` (switch to Android Auto as soon
as the session starts), `-g <device>` (GPS records, default `/dev/flexgps`), `-G` (no GPS device), `-i <device>` (IOC channel 5, default
`/dev/ipc/ioc/ch5`), `-N` (no channel 5), `-n <minor>` (protocol version 1.minor in the version request, default 1),
`-p <path>` (feed path,
default `/dev/aad/video.264`), `-z <size>` (reported feed size, default 2000000000: io-media opens without
`O_LARGEFILE`, so `iofunc_open_default` refuses sizes above 2^31 - 1 with `EOVERFLOW`), `-P <ms>` (filler padding,
default 1, 0 off; `/fs/tmpfs/aa_vpad` read at start overrides it), `-W <width>` (crop the phone's SPS to this width, default 720, 0 off; the phone gets the
difference as `margin_width`, so it draws its UI in the middle columns; `/fs/tmpfs/aa_vcrop` read at start overrides it). It serves the video as a resource manager on the feed path and attaches `file:<path>` to the graph once SPS, PPS
and an IDR have arrived.

Feed (`feed.c` portable, `feedrm.c` the resource manager, `tools/aa-host/feed_test.c` the host test): every open gets
its own stream that starts with the retained SPS, PPS and newest IDR, then the live data; a reader more than 1 s behind
jumps to a new IDR (aad asks the phone for one by re-sending video focus); seeking to 0 restarts at SPS/PPS/IDR. Reads
at the live edge are answered later (`_RESMGR_NOREPLY`), so the dispatch thread never blocks. io-media's
`nv_file_read_buf` (`0x8171340`) reads 64 KB at a time and sets EOF for good on any short read, so a read is held until
64 KB are there or the `-P` time passed with data (1 ms: answered as soon as data is there), and the rest is filled with one H.264 filler NAL (type 12). `feedrm.c`'s deadline thread waits on a monotonic condition variable for the earliest pending hold/pad deadline and stays asleep with no periodic tick in the default `-P 1` mode. At session end
pending reads get EOF before the graph is stopped, and the video graph's stop first ends the pending reads of
the file the graph has open and answers later reads on them with EOF, so `iom_stop` never waits on a read that only
new phone data would answer. Reads past 2^31 are served (aad keeps its own 64-bit position
instead of `iofunc_read_verify`'s 32-bit check); if io-media's reader still closes mid-session (after 64 reads, while
the session runs), aad restarts the graph, at most every 10 s.

Timestamps: every phone video message that holds a picture goes into the feed behind a 32-byte user-data SEI
(payload type 5, UUID `AADtsMMI3Gh264!!`, then the phone's microsecond timestamp as eight 7-bit groups with the top bit
set, so no start code emulation). The `-d` dump holds the phone's bytes without it.

Screen: Android Auto is an HMI screen, `AndroidAutoScreen` (system module, screen ID 37, built by
`SystemScreenFactory`). Its `DisplayControllerWidget` returns display context 6 (`CONTEXT_DVD_VIDEO`, displayable 25
only). On every repaint `HWGManager.handleContextSwitch` switches the display to the current screen's context, so the
video shows exactly while this screen is current: popups (rear camera context 11, parking sensors, calls) cover it and
the HMI returns to it when they close. Popins (the climate panel's temperature, fan and air distribution overlays,
`ScreenWidgetPopin`) are not screens: they add a composite to the HMI graphics (displayable 16) and leave the current
screen as it is, so in context 6 they were not visible. While a popin is shown, screen 37 uses context 5
(`CONTEXT_HMI_DVD_VIDEO`, 16 over 25, as the stock video settings screen), where the HMI layer is transparent except
for the popin; `FwHMI` switches when a popin is shown and when its hide animation ends. Until the session's first
picture is on the screen, screen 37 also uses context 5 and `AndroidAutoWait` covers the HMI layer: black, a dim ring
with a red arc turning every 80 ms around a phone outline, "Connecting to phone..." in red and "Unlock the phone if
it asks" in grey, in the HMI's own font. io-media creates `/fs/tmpfs/aa_picture` when it hands the first stamped
picture of a graph to the capture layer (`aa_lat_cap`), `aad` turns that into `VIDEO 1` (sent again when the HMI
reconnects) and the HMI drops the placeholder and switches to context 6; `SESSION 0` brings it back. The screen belongs to a state of the HMI state machine ("In the HMI state machine" below): nothing shows or hides
it except the state machine. Screen 37 connecting without a session makes the HMI leave the state at once (`Android
Auto's screen without a session, leaving it (SM event 1082)`).

Control socket: `aad` connects to `127.0.0.1:37001` and sends `SESSION 1`/`SESSION 0` around a phone session,
`VIDEO 1` once the first picture is on the screen, `WAIT 1`/`WAIT 0` around the wait for a phone at startup (the Media screen shows stock's "Loading..." for Android Auto meanwhile), and `SHOW`/`HIDE`; the HMI sends `SHOWN 1|0` when the screen connects or disconnects (`aad` sets the video focus from it),
key lines `K P|R <code>`, `K T <code> <direction> <clicks>`, `K M <code> <direction>` (`aad` sends the phone key down and up together on `K P` and ignores `K R`; `aad -r` forwards both as they come; the screen's own keys carry one more number, `K P <code> 0 0 <stamp>`, `K T <code> <direction> <clicks> <stamp>`, `K M <code> <direction> 0 <stamp>`: the time the HMI queued the event, `System.currentTimeMillis()` modulo 10^8, which `aad` compares with its own clock for the `ms in the HMI` figure of its key log line), the car data lines in
"Car data", the audio management lines in "Audio", and `SRC 1|0` when the phone starts or gives up its media playback, which the HMI answers each time: `SRC OK` (it selects the source, MME's play follows), `SRC SELECTED` (it is the source already), `SRC LOADING` (wish kept, source not there yet, `SRC OK` follows when it is) or `SRC FAIL` (Android Auto switched off or the source not activated: the phone loses the media focus at once) ("Native source"). `PLAYS` and its answer `SRC AUDIO` belong to the handover from the radio. During a
session the HMI logs every key code it sees (`key <code> P|R [shown]`) to `/tmp/aa-hmi.log`. The HMI's socket has `TCP_NODELAY`, and `aad` answers every
key line with a space (the HMI trims it): on card 1121 neither was there and a key line written while the previous
one was still unacknowledged waited for `aad`'s delayed ACK, about 200 ms (car log 2026-12-13: of 38 gaps between
key lines under 400 ms, 25 were 172-212 ms and 9 under 10 ms), so every knob click after the first of a turn and
every key release came late and in pairs.

| Key | During a session, Android Auto shown | During a session, stock shown | No session |
|---|---|---|---|
| NAV (5) | held back by the HMI until release or 0.8 s. Released before 0.8 s: Android Auto's key, NAVIGATION (65538), the phone's navigation; Android Auto stays in front. Still held at 0.8 s: the original key event goes to the stock dispatcher, which opens the stock navigation as on any screen | the same: a short press brings Android Auto to the front with NAVIGATION, a press of 0.8 s is the stock key | stock |
| MED (2) | held back the same way. Released before 0.8 s: MEDIA (65537), the phone's media app, Android Auto stays in front, the Android Auto source gets the entertainment audio (below) and MED is lit once it has it; with the mediastore not loaded only the phone's media app opens. Still held at 0.8 s: the stock key, the stock media screen (to pick the Jukebox or another source) | the same: a short press brings Android Auto to the front with MEDIA and gives its source the audio, 0.8 s is the stock key | stock |
| Knob turn and press (17), BACK (15), joystick (22) | the screen's own key handlers: rotary, ENTER, BACK, D-pad | stock | stock |
| Soft keys (9 top-left, 11 top-right, 10 bottom-left, 12 bottom-right; the Android Auto view shows no corner labels) | 9 HOME (sent on release; held for 0.8 s it switches the display off on every screen, as SETUP's "Switch off display"), 11 the voice key (Assistant), 12 the sound menu (below) on a short press as on the stock screens; 10 is not taken, `aad` has no mapping for it and the Android Auto state has no transition for it: it does nothing (the phone is on the stock TEL key) | stock (9 held: display off) | stock (9 held: display off) |
| Prev/next (13/14; the steering wheel's next/prev most likely arrive as these too) | stock: the active source skips; with Android Auto as the source that is MME's next/previous on `/dev/aad/player` (`player: next` in `aad.log`) | same | stock |
| Push-to-talk on the wheel (18), SDS key (21) | taken: a short press of 18 is sent on release as Android Auto's voice key (Assistant); a long press (23) is left to the stock voice control | same | stock |
| Wheel: left roller (20 turn, press probably 19) | stock cluster menu; with Android Auto or Bluetooth as the source its media list pages are Android Auto's list (below) | same | cluster menu |
| TUN (1) | stock: SM event 101 is not one of the Android Auto state's, so the state above it changes to the radio as from any application, and the radio's entry takes the entertainment audio as stock | stock | stock |
| NAME, TEL, INFO, CAR (3, 4, 6, 7) | stock, the same way as TUN: the application replaces Android Auto, opened the way its key opens it from any other application | stock | stock |
| SET (8) | Android Auto is left for the application under it and SETUP (SM event 111) is passed on to that application, which opens its setup | stock | stock |
| Volume knob turn | stock | stock | stock |
| Volume knob press (16) | stock mute: audio management pauses connection 20, the media player pauses MME and `aad` gets `player: pause`, which is a transient focus loss for the phone; the unmute (press or volume up) plays again, as Bluetooth audio does | same | stock |

Sound menu: in the stock radio and media screens the bottom-right soft key (12, `SK_SE`) opens the sound menu
(bass, treble, balance and the rest; the tone module's `AmplifierTLS`, included into the radio's or media's local setup
slot) and BACK, or the key again, returns. On the Android Auto screen pressing 12 fires SM event 1083 (`sound:
opening the sound menu (SM event 1083)` in `/tmp/aa-hmi.log`), which the Android Auto state takes into an
`AmplifierTLS` include slot of its own; BACK, or the key again, returns to the Android Auto screen. It works over
every application, the slots the radio, the media player and the navigation had for it up to card `6f70b45d11` are
gone.

Top-left key (9): HOME, which opens the launcher. Android Auto has no key for the split-screen dashboard: HOME twice,
HOME then BACK, a long-press HOME and MENU (2) were tried on the car (2026-12-15); the HOME variants all open the
launcher and the phone ignores MENU.

If `aad` disconnects or the session ends, the HMI leaves the Android Auto state (SM event 1082). `KeyEventDistributor` hands BACK (15) to the current screen twice when the screen consumes it; the
screen only forwards keys that are not consumed yet.

## In the HMI state machine

Stock shows a screen only as the screen of a state (`smi/AbstractStateMachine.activateScreen`), changes states only
by SM events on the HMI's event queue, and gives the entertainment audio to the radio or to media in the entry
action of that application's top-level state. Android Auto uses the same three things since the card after
`6f70b45d11`; before, the HMI showed screen 37 itself from the socket thread and moved the audio by calling into
the tuner and the media player.

States (`SystemSMM.initAndroidAuto`, appended to the stock tables with `AbstractSMM.addState`,
`addIncludeSlot`, `addTransition` and `addTrigger`, so no stock index moves):

| State | Kind | Parent | What |
|---|---|---|---|
| 137 Android Auto | composite, entry and exit action | 91 (the state above all applications, where stock keeps its Bluetooth settings state 15) | entry: key light (below), `state machine: Android Auto entered` in `/tmp/aa-hmi.log`; exit: `... left` |
| 138 | simple, screen 37 | 137 | the Android Auto picture |
| 139 | include slot for `AmplifierTLS` | 137 | the sound menu |

SM events (`SMEvent`): 1080 `ANDROID_AUTO_SHOW`, 1081 `ANDROID_AUTO_HIDE`, 1082 `ANDROID_AUTO_END`, 1083
`ANDROID_AUTO_SOUND`, 1084 `AUDIO_TO_MEDIA`, 1085 `AUDIO_TO_TUNER`.

| From | Event | To | Guard and action |
|---|---|---|---|
| 91 | 1080 | 137, then its default 138 | from any application, the phone screen, the Bluetooth settings or the sound menu |
| 137 | 1081 | media (45) / radio (56) / history of 92 | media, when media has the audio and the radio is the application under Android Auto; the radio in the mirrored case; else the application and screen that were under it (deep history, as stock leaves state 15) |
| 137 | 1082 | history of 92 | session end: always the application under it; a radio there takes the audio in its entry action |
| 137 | 111 (SETUP) | history of 92 | action: fires 111 again for the application underneath |
| 138 | 1083 | 139 | 139 enters `AmplifierTLS`; its end, BACK or 134 return to 137 |
| 91 | 1084 | 137 / no change | Android Auto, when a session runs and the radio is in front; action: the tuner's `audioFocusLost` and `releaseAudio`, media's `takeAudio`, last mode (below), key light |
| 91 | 1085 | radio (56) / no change | the radio, when media is in front (its entry action does the rest); else action: media's `audioFocusLost` and `releaseAudio`, the tuner's `takeAudio`, last mode, key light |

"No change" is a transition to the history of 91, which is the current state: the action runs and nothing is
left or entered. The application keys (SM events 101 to 107) are not the Android Auto state's, so state 91 takes
them as from any application.

Audio. Stock couples the radio's screen to the radio's audio (`TunerSMM` entry: `hmiActivated`, which requests the
tuner's connection) and the media screen to media's (`MediaSMM` entry), and it knows an application that is in
front without owning the audio (navigation, car, phone) with the radio or media playing behind it. Android Auto
is such an application. What stock cannot show is the radio's screen while media plays, so the screen follows the
audio: media taking the audio with the radio in front brings Android Auto to the front, leaving Android Auto while
its source plays over the radio ends on the stock media screen of the Android Auto source, and the tuner taking
the audio back with the media screen in front ends on the radio. `SystemSMM` already did this kind of thing in
stock: its wait states 19 and 58 call `audioFocusLost` and `releaseAudio` on the other application. New action
proxy methods, one per application: `MediaActionProxy.takeAudio` (`MediaPlayer`: focus, demute, cluster audio
source 1, shared with `hmiActivated`, then the active source's `establishAudio`), `TunerActionProxy.takeAudio`
(`TunerActionProxyImpl`: cluster audio source 0 and the request of the active tuner's connection, the tail of
`hmiActivated` with its `TunerAudioMgmt.initialized` check) and `FrameworkActionProxy.activeAudio` (the audio last
mode, `StartupManager.setLastmodeAudio`). Last mode: with the radio under Android Auto the application that takes
the audio becomes the active application (`activeApplication`, which stores application and audio last mode, so a
restart comes up in media with source 12, silent until the phone is there); with another application under it or
in front only the audio last mode changes, as stock stores it for the navigation in front of a playing source.
`SourceController` fires 1084 and 1085 (`source: media takes the audio (SM event 1084)`, `source: the tuner takes
the audio (SM event 1085)`) and goes on in `audioTaken` when media has the focus (`source: media has the audio
focus, source 12 gets its connection`).

Key light: on entry of 137 and after each of the two audio actions while it is active, MED when media has the
audio, else the key of the active application (`activeApplicationChoice`), so MED is lit over Android Auto exactly
while media has the audio.

Keys. `KeyEventDistributor.keyPressed` runs on the event thread. During a session `AndroidAutoLink.pressed` keeps
the `KeyEvent` of MED or NAV and starts a stock `Timer` (0.8 s, through `TimerSyncer`, so it fires on the event
thread too). The release before that is Android Auto's key (`key <n>: Android Auto's key[, Android Auto comes to the
front]`: SM event 1080, `K P`/`K R` to the phone, and for MED `SourceController.mediaKey`). The timer hands the kept
event to the stock dispatcher unchanged (`key <n> held for 800 ms: the stock key`), which fires the application's
SM event; the release that follows is stock's. No key event is made up and nothing counts events. Push-to-talk:
the press is kept, the release sends the voice key unless the stock long code 23 came in between.

Threads. Every line from `aad` except the audio management ones is handled on the event thread
(`EventQueue.invokeLater`), in the order it arrived; so are the media application's notices to the Android Auto
logic that come from DSI threads (`sourceFilled`, `sourceEmptied`, `audioUp`) and the 15 s limit of the audio wait
(`TimerSyncer`). `sourceReady` is the exception: it moves the handover on the DSI thread itself, because the
content's `play()` right after it asks whether the source may start ahead of the audio.

Host test: `tools/sm-host.sh` (after `make lsd hnav`; `SM_CLASSES=<dir>:out/lsd/classes` puts newer classes in front)
runs the firmware's own state machine interpreter (`de.audi.tghu.smi`) with the system, tuner, media, navigation,
tone, phone, car, info, settings and address book modules on the laptop, with recording stand-ins for the action
proxies, models, keyboard and screens, and drives the cases above (`tools/sm-host/.../AndroidAutoScenario.java`):
state, screen and proxy calls after each event, and 300 mixed rounds. A table mistake is a `FatalSystemError`
there as on the unit.

## Transport: AOA or adb

adblink proves the part of the USB path that is shared: io-usb reports the phone to a libusbdi client next to the
stock drivers, `usbd_attach` and bulk pipes on the phone work, and data moves both ways at stream rates. Two routes
build on that.

### Route 1: head unit server over adb (no new USB code)

Android Auto's developer settings have "Start head unit server": the phone listens on its `localhost:5277` and speaks
the same protocol as over AOA (version, TLS, channels). Google's DHU uses it with `adb forward tcp:5277 tcp:5277`.
`adblink -f 37005=tcp:5277` (in the boot hook) listens on the MMI's `127.0.0.1:37005` and opens an adb stream to the
phone's `tcp:5277` for each connection (`adb_connect`: OPEN, then the same pump thread as phone-opened streams).
With no phone session it closes the connection. `aad -c 127.0.0.1:37005` uses it:

```sh
mmi push out/build/aad/aad /tmp/
mmi run '/tmp/aad -c 127.0.0.1:37005 -v > /tmp/aad.log 2>&1 &'
mmi pull /tmp/aad.log
```

- Cost: the phone needs Android Auto's developer mode and the head unit server started by hand after every phone
  restart. Fine for development, not for daily use.
- Throughput: 800x480 video is 1-4 Mbit/s on a busy screen; adblink's streams go through one 256 KB maxdata adb
  session with a WRTE/OKAY round trip per packet. `mmi bench` measures what it carries.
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
- The head unit server stops by itself a few minutes after a session (`GH.DHUService: Shutting down service`).

### Route 2: AOA (the product path, `aad` as written)

`aad` without `-c` switches the phone with AOA control requests 51/52/53 and opens the `18d1:2d00`/`2d01`
accessory's bulk pipes (`src/aad/usb.c`). With USB debugging on, the phone re-enumerates as `2d01` with interface 0
the accessory and interface 1 adb, and adblink keeps its adb session next to the Android Auto session ("Two drivers
on one phone" below; not yet tried on the car). It follows adblink's USB handling:

- Insertion callbacks record the device per devno and generation and broadcast a monotonic condition variable;
  the main loop waits in `usb_wait()` instead of polling every 200 ms, and tries each insert once: an
  accessory is opened, anything else that is not a hub, Apple (`05ac`) or ASIX (`0b95`) gets the AOA probe.
- Bulk transfers wait on `usbd_io` completion callbacks and a monotonic condition variable (no
  `usbd_urb_status` polling): a transfer claims its pipe under the lock before touching its buffer, and a timeout,
  removal of the active device or close wakes the wait, aborts the pipe and waits for the callback before freeing. Closing refuses new transfers and waits until no thread is inside a transfer. libusbdi
  releases a pipe only after the callback returns (QNX's `iofs-usb-ipod.so` retries the same way), so
  `usbd_close_pipe` and `usbd_detach` answer `EBUSY` for that moment and are tried for up to 100 ms; after that
  the memory or the attachment is kept (`usb: a pipe stays busy`, `usb: the device stays busy`).
- Control transfers are synchronous and get no callback. `usbd_io` in `lib/libusbdi.so.2` (`0x92a0`) tests the
  pipe's endpoint address at `0x9392`: for endpoint 0 it sets `0xc0000` in the request's flags, sends it with a
  reply buffer (`usbdi_sendcmd`, `0x93ba`), copies the status and the length from the reply into the urb and
  returns; the callback and handle it was given are stored in the urb and never used. Other endpoints are sent
  without a reply buffer (`0x9400`) and complete through the callback. `iofs-usb-ipod.so` does its vendor request
  that way (`0x136e`-`0x13b0`): `usbd_setup_vendor(urb, URB_DIR_OUT, 9, 0x21, ...)`, `usbd_io(urb, pipe, NULL,
  handle, USBD_TIME_DEFAULT)`, then `usbd_urb_status`, tried again after `delay(100)` while it answers `EBUSY`.
  `control()` in adblink and `aad` does the same and logs `usb: control request <n> index <i>: io <rc>, status
  <errno> <urb status>, <got> of <len> bytes` (a good one: `io 0, status 0 0x1000000`). Until 2026-12-19 both waited
  for a callback: the car logged `usb: an aborted control transfer did not end in 1000 ms` and `does not speak AOA
  (260)` 2 s after the insertion for a request the phone had answered within milliseconds.
- The direction of a control request comes from the `URB_DIR_*` flag: libusbdi's own `usbd_descriptor` passes
  request type 0 with `URB_DIR_IN` (`0x9748`). `0xc0` with `URB_DIR_IN` for AOA request 51 says the same twice.
- A zero-length packet follows a bulk OUT that is a multiple of the max packet size.
- The control pipe is opened from the device descriptor: `usbd_open_pipe` (`0x58c0`) takes a device descriptor
  (endpoint 0, control, `bMaxPacketSize0`) or an endpoint descriptor and answers `EINVAL` for anything else. An
  interface's control endpoint descriptor is preferred when there is one; a phone's adb interface has none.
- Who owns the phone: `vdev-medialaunch`'s PFS rule starts `io-fs-media` (`iofs-pfs`, MTP) for any device. Whether
  it attaches `18d1:2d00`/`2d01` is not logged yet; if it does, `aad` logs `accessory devno <n> interface 0 attach
  failed: 16 Resource busy` and `ignore=18d12d00 ignore=18d12d01` on that rule keeps it off the accessory.

#### Two drivers on one phone

Car, card 3d3a: `aad -v -C 2 -W 0` (no `-c`) next to the running adblink logged `usb insert devno 1 18d1:4ee7 class
ff/42/1 if 0`, then `devno 1: attach for AOA failed: 16 Resource busy`. What io-usb does, read from the firmware's
`sbin/io-usb` and `lib/libusbdi.so.2`:

- `usbd_attach` sends the 36-byte `usbd_device_instance_t` (path, devno, generation, vendor, device, class,
  subclass, protocol, config, iface, alternate) to io-usb. For a client that connected with callbacks (`funcs`
  set: connect flags 7) io-usb checks the generation and vendor/device against the device and changes nothing else
  in it; config, iface and alternate are not checked. It then walks the attachments of every callback client, the
  attaching one included, and answers `EBUSY` when one holds a byte-identical instance (`memcmp` over the 36 bytes, at `0x804fb34`).
  Nothing else refuses an attach; the device itself only counts them.
- So the lock is per interface as reported, not per device: adblink and `aad` both attached the instance of the
  insertion `class ff/42/1 if 0` and the second one got `EBUSY`. Two clients that attach different interfaces of one
  device both succeed. Pipes are opened per endpoint afterwards.
- An insertion carries one interface (its number and, for a device of class 0, its class). That a device with two
  interfaces is reported once per interface is QNX's documented behaviour and what both daemons are written for,
  but the car has only shown one-interface phones so far (`4ee7`). If the accessory is reported only as interface 0
  and `aad` attaches it first, adblink's attach of that instance gets `EBUSY` and it attaches interface 1 instead.

The design that follows from it:

- `aad` decides and sends the AOA switch (2026-12-21; before, `adblink -a` did, and switched a wireless adapter while
  `aad` was still in its startup hold, so nothing opened the accessory, the adapter fell back after 4 s and the 60 s
  hold-off below delayed the next try). Nothing is switched before `hold: the unit has started`. adblink connects
  adb to whatever it finds, with or without `aad`, and never switches by itself.
- A device `aad` can attach (a wireless adapter, which poses as a phone,
  answers AOA and never offers adb; a phone with USB debugging off; a phone whose adb interface is a separate one)
  gets the switch from `aad` (`aoa: devno <n> ... speaks AOA 2, switching it to accessory mode`).
- A device adblink holds (a one-interface adb phone, `4ee7`): `aad`'s attach gets `EBUSY`, so it writes
  `/tmp/aad.aoa` (`<devno> <pid>`, `aoa: devno <n> is held by adblink, asking it to switch`). adblink checks the
  file every 200 ms; when it names the device of its session and the pid is alive, it ends the session (`aoa: aad
  asks to switch devno <n>, ending its adb session`), sends the switch itself and waits up to 5 s for the phone to
  leave. `aad` removes the request when the device leaves or after 5 s, and at its start.
- The phone comes back as `18d1:2d01`. adblink attaches interface 1 (adb) and logs in again; the relay's reverse
  forwards are set up by every session. `aad` attaches interface 0 of the accessory; an `EBUSY` there is tried
  again for 2 s (adblink holds a device it was told about as interface 0 for a moment before it moves to the adb
  interface).
- Replug: the device returns in its normal mode and `aad` switches it again. A restart of `aad` alone leaves the
  phone in accessory mode with a closed Android Auto connection; replug after restarting `aad`.
- Not asked: Apple (`05ac`, iofs-usb-ipod's), ASIX (`0b95`), mass storage (device or any interface of class 8,
  devb-umass's), and anything while `/HBpersistence/aa_off` exists (`PSSBSSProcess.sh` does not start `aad` then).
  One that does not speak AOA, or is skipped, is not asked again until it is replugged.
- Loop protection: after a switch, no other device is switched for 60 s unless the accessory asked for service
  discovery (`aoa: the accessory runs Android Auto, no hold-off`) or stayed 30 s (`aoa: accessory devno <n> stayed
  <ms> ms` on removal). A device met in that time is asked when the 60 s are over
  (`aoa: hold-off over, asking devno <n> again`); a phone with adb keeps its adb session meanwhile.
- A wireless adapter on the laptop (2026-12-21): `05ac:12a8` "iPhone" for about 70 s, then `18d1:4ee1`
  with one interface `ff/ff/0`, dropping and coming back every 11 s while nothing switches it. `aa-host` (libusb)
  got AOA 2, the adapter came back as `18d1:2d00` (one interface `ff/ff/0`, endpoints `81`/`01`) and answered
  version 1.6, TLS, all channels and video (its own pairing screen). On the car (2026-12-21, paired before) it came
  straight up as `18d1:4ee1`: `aad` switched it 10 ms after the insert, `18d1:2d00` was back 0.6 s later and the
  first picture 3 s after the insert, on every plug-in.
- Not used: `aad` could also attach the phone for the switch next to adblink by sending an instance that differs
  in a field io-usb does not check. It works by the reading above, but it leans on a gap instead of on separate
  interfaces.

Car, 2026-12-19 (`out/mmi/aoa-3`, Pixel 9a, RAM `adblink -a` and `aad -w -n 6` of d90ee055da): request 51 answered
AOA 2 in 5 ms, the six strings and 53 went through, the phone left 100 ms later and came back after 1.1 s as
`18d1:2d01`, reported once per interface (`ff/ff/0 if 0`, `ff/42/1 if 1`). adblink attached interface 0 first
(`devno 1 was reported as interface 0 ...`) and moved to interface 1; `aad` waited 0.7 s on `attached by another
driver`, opened both accessory endpoints and got version 1.7, TLS and all channels. The relay and Android Auto ran
together, without the head unit server.

#### RAM test over the relay

Both daemons from RAM, nothing flashed; a restart of the unit brings back the flashed adblink (no `-a`) and `aad -c`
(route 1) and wipes `/fs/tmpfs` and `/tmp/aad.hold`. The phone is plugged in with USB debugging on and unlocked,
`mmi relay` runs. The head unit server is not needed.

1. Build: `src/aad/build.sh <dir>` (devbox) and `src/adblink/build.sh <dir>` (the binary alone, no
   key). Push and note the state before:

   ```sh
   tools/mmi.sh push <dir>/aad /fs/tmpfs/aad
   tools/mmi.sh push <dir>/adblink /fs/tmpfs/adblink
   tools/mmi.sh push tools/adblink-ram.sh /tmp/adblink-ram.sh
   tools/mmi.sh run 'pidin -p adblink arg; pidin -p aad arg; pidin -p io-fs-media arg'
   ```

2. `aad` first, so that it is waiting when the phone switches:

   ```sh
   tools/mmi.sh run 'touch /tmp/aad.hold; slay aad; sleep 1; /fs/tmpfs/aad -v -C 2 -W 0 > /tmp/aad.log 2>&1 < /dev/null &'
   tools/mmi.sh run 'pidin -p aad arg; grep -e starting -e usb /tmp/aad.log'
   ```

   Expected in `/tmp/aad.log`: `aad starting: transport=usb accessory`, `usbd_connect: 0 No error`, `usb insert devno
   1 18d1:4ee7 class ff/42/1 if 0`, and no `attach for AOA` line. Nothing changes for adblink.

3. adblink with the switch. The link drops here and must come back by itself within about 20 s:

   ```sh
   tools/mmi.sh run 'sh /tmp/adblink-ram.sh /fs/tmpfs/adblink > /dev/null 2>&1 < /dev/null &'
   tools/mmi.sh run 'pidin -p adblink arg; cat /tmp/adblink-ram.log; tail -40 /tmp/adblink.log; tail -30 /tmp/aad.log; pidin -p io-fs-media arg'
   ```

   Expected in `/tmp/adblink.log`, in this order: `adblink-ram: ... starting /fs/tmpfs/adblink`, `adblink:
   connected to io-usb, 4 services`, `usb insert devno 1 gen <n> 18d1:4ee7 class ff/42/1 if 0`,
   `interface 0 class ff/42/1`, two `endpoint ... open: 0`, `usb: control request 51 index 0: io 0, status 0 0x1000000, 2 of 2 bytes`, `aoa: devno 1
   18d1:4ee7 speaks AOA 2, switching it to accessory mode`, six `usb: control request 52 index <0-5>: io 0, status 0
   0x1000000, <n> of <n> bytes`, `usb: control request 53 index 0: ...`, `aoa: devno 1: start: 0` (another value is fine when the next two lines follow), `usb remove
   devno 1 ... 18d1:4ee7`, `aoa: devno 1 left, waiting for it as an accessory`, then `usb insert ... 18d1:2d01 class
   ff/ff/0 if 0` and `usb insert ... 18d1:2d01 class ff/42/1 if 1`, `interface 0 class ff/ff/0`, `interface 1 class
   ff/42/1`, two `endpoint ... open: 0`, `session start, mps 512`, `adb: online: ...` and the four `reverse:forward`
   lines. `devno 1 was reported as interface 0 class ff/ff/0, attaching its adb interface 1 instead` may come
   after the interface lines, or `devno 1 interface 0 is held, attaching the accessory's adb interface 1` before
   them. The phone opens Android Auto.

   Expected in `/tmp/aad.log`: `usb remove devno 1 18d1:4ee7`, `usb insert devno 1 18d1:2d01 class ff/ff/0 if 0`
   (and `... class ff/42/1 if 1`), two `accessory endpoint ... open: 0`, `aa: sending version request 1.1`, `aa:
   version response 1.7 status 0`, `aa: tls established: ...`, `aa: service discovery request`, and the session
   on the screen as over route 1. `devno 1 interface 0 is attached by another driver, trying for 2000 ms` once
   before the endpoint lines is fine.

4. What the other outcomes mean:

   | Log | Meaning | Relay |
   |---|---|---|
   | adblink: `aoa: ... does not speak AOA (<n>), adb only` or `string <n> failed` | the phone refused the requests: the `usb: control request` line before it has io-usb's answer; adb session on `4ee7` as before | stays |
   | adblink: no `aoa:` and no `usb: control request` line, session on `4ee7` | `aad` did not ask: see its `aoa:` lines (hold, hold-off, `aa_off`) | stays |
   | adblink: `aoa: devno 1 is still there after 5000 ms, adb only` | the phone took request 53 and did not switch | stays |
   | adblink: only one `usb insert ... 18d1:2d01` line | io-usb reports a device once, not per interface; adblink still finds interface 1 | stays |
   | adblink: `attach devno 1 ... if 1 failed: 16 Resource busy` three times, `ignoring devno 1 until it is replugged` | another driver holds the adb interface | lost: replug, then restart the unit |
   | aad: `accessory devno 1 interface 0 attach failed: 16 Resource busy` | another driver holds the accessory: compare `pidin -p io-fs-media arg` with step 1, and look for adblink's `the device stays busy` | stays |
   | aad: `accessory: no bulk pipes` or `accessory endpoint ... open: <not 0>` | io-usb refuses the pipes next to adblink's | stays |
   | no link 30 s after step 3 | adblink did not get its session back | restart the unit |

5. Replug with both running: `usb remove` in both logs, adblink `session ended`, `aad` `session ended, video
   bytes <n>`; plug in: step 3's lines from `usb insert ... 18d1:4ee7` on, in both logs, and the link and Android
   Auto come back without a command.

6. Back to the flashed pair without a restart: `tools/mmi.sh run 'rm /tmp/aad.hold; slay aad'` first, so the
   accessory's interface 0 is free, then `tools/mmi.sh run 'slay adblink'` (the script starts the flashed adblink),
   then replug the phone so that it leaves accessory mode (the start loop has run `aad -c` again by then).

Plan: route 1 first, since it tells whether the video path (io-media from HTTP, the DM642 at 800x480 level 3.1,
latency) works at all; then route 2. The protocol core is shared by both.

## Car test 2026-12-13

Card 1113, phone (Pixel 9a) on the car's USB, commands from the laptop through the Termux relay.

- Route 1 works up to the video: `aad -c 127.0.0.1:37005` gets protocol 1.7, TLS, all channels and the video session
  over adblink's forward; no approval prompt (the head unit was accepted on the laptop). Restarting `aad` reconnects
  cleanly. The captured stream (`aad -T -d`) is valid 800x480 Baseline level 3.1 but showed only the Android Auto splash.
- HMI: `SESSION 1` arrives, NAV opens the Android Auto screen (black), and the screen closes when `aad` disconnects.
- `/dev/flexgps` is held by `ndr` (`EAGAIN`), as expected on a stock unit.
- `iomplay`: `create_graph` on `nv_trackplayer` fails (`ENOENT`). `trackplayer` without an output fails `play` with
  `EIO`; with `mixer:DSPOUT_TDM1_51_SAD` it plays but takes the speakers from A2DP (music muted);
  `mixer:DSPOUT_PCI1_RIPPER` plays without touching them; `nv_video_out` is refused. `dvdtrackplayer` refuses `.ts`.
- A `.ts` clip plays at real time with the right duration, a raw `.264` file stops after about 0.4 s, and a FIFO fails:
  io-media opens the input several times (a probe, then play), and an open with no writer blocks io-media itself
  until one appears.
- Nothing appears on screen, even with the Android Auto screen (context 6) showing during a `.ts` clip: `trackplayer`
  with a mixer output does not reach the video path.
- Second round: layermanager 1.1.1 has displayable 25 at 800x480; videoctrl VP0 status `0x08000200`, VP1 `0x0f0003f0`
  (with the Android Auto screen up). The MPEG-2 720x480 control clip (`m2v480.mpg`, within the size limit) plays at real
  time with normal events but shows nothing either, so the routing to the screen is missing, not only the H.264 size:
  `GETVIDEOSTATUS` returned `0x90029002` for width, height and aspect, and `GETVIDEOINFO` `02900290`×3, 2, 800, 480, 0,
  0, 7.
- Third round, parked: still black, so not the speed lock. `vidctl vc source 1 1`/`enable`/`update` and
  `lm show 0 25` change nothing; `h720.mp4` plays like the others. `videotest -p 1 -t` (brightness and saturation
  ramps on VCAP 1) visibly changes the screen, so the capture layer is shown; the DSP just sends no frames.
  `videotest -x` finds no signal on any input. Cause, from the code: in K0257 `trackplayer` is audio only (below).
  The DVD graphs with a `VIDEO_TS` folder in tmpfs: `dvdtrackplayer` `DVD:/fs/tmpfs/1/1` attaches and stops with error
  event `0x00040002` ("invalid argument"), `dvdnavigator` refuses the input.
- Firmware test tools: `/usr/bin/videotest` (Harman, drives `dev-videoctrl` and a GF layer: `-p` VP, `-s` source, `-i`,
  `-l`, `-g`, `-S`, `-x`, `-t`, `-T`), `/usr/sbin/dspwatch` (interactive, `da`/`ds`/`dc`; blocks the exec service),
  `/usr/sbin/NvSpy`, `/usr/sbin/testapp-file` (io-media test player).
- `mmi push` to `/tmp` fails: `/tmp` is a link to `/dev/shmem`, which has no rename. `/fs/tmpfs` works (23 MB, shared
  with MME's databases).
- adblink: one `bulk in failed: 19` mid-session, after which the new session stalled at CNXN until the phone was replugged.

## Car test: live H.264 (card 1115)

Results 2026-12-13 with card 1115 flashed:

- First picture: `iomplay -o mixer:DSPOUT_PCI1_RIPPER file:/fs/tmpfs/h720.mp4` (720x480 Baseline 3.0, video only) with
  the Android Auto screen open plays at real time and shows on the screen. The video player, the DSP decoder, the DM642
  output and the context-6 routing work.
- Audio: `h720a.mp4` (video + AAC) goes to the audio player and plays on `mixer:DSPOUT_TDM1_51_SAD` (speakers).
- 800x480 (`bl30.mp4`, MP4 with timestamps): io-media passes it (`vid H264 800x480`), but the DSP decoder takes all
  600 frames, reports `vid decoder end` 30 ms after end of input and shows nothing. The 720 limit is in the DSP
  firmware (`NvDspCodecs.elf`), not only in `nv_codec_open`; 800x480 is Android Auto's smallest mode.
- Raw `.264` (file or the live feed) has no timestamps (`send ... valid=0 ts=0`): the DSP takes it all at once, reports
  the end and the track stops after about 0.4 s. MP4 sends timestamps (`valid=1`) and plays at real time.
- A2DP is not involved in the 0.4 s stop (same result with Bluetooth off).
- Video can't be tested on an io-media swapped in from RAM (`DEBUGGING.md`): the swap loses the startup video setup,
  the reverse camera goes black too, and a reboot restores it.

## Latency: key to screen

Desk work of 2026-12-15, built but not yet on the car. Three changes, each with a switch back (knob turns: see
"Knob turns" below):

| Change | Was | Now | Back to the old behaviour |
|---|---|---|---|
| Key presses (knob press, BACK, corner keys, NAV, MEDIA, prev/next, voice) | Android acts on the key release, the stock screens on the press: the phone got the down at `K P` and the up at `K R`, 100-250 ms later (the panel's 100 ms grid at least) | `aad` sends down and up together on `K P`. Knob turns and the joystick had no release to wait for. A long press no longer reaches the phone | `aad -r` |
| Feed padding | a read was answered 40 ms after it started waiting (10 ms tick): 22 ms on average, up to 50 | answered as soon as a picture is there (`-P 1`), each picture padded to 64 KB | `echo 40 > /fs/tmpfs/aa_vpad; slay aad` |
| Capture hand-off (io-media, needs a card) | the worker slept 22 ms between VIP reads: a finished frame waited 0-22 ms unless the loop happened to lock to the frames | after a frame it is back in the blocking read 1 ms later | `echo 0 > /fs/tmpfs/aa_vpoll` |

Left alone, with the reason: the 100 ms key grid (IOC, the stock screens have it too), `max_unacked` 1 (acks take
1-5 ms and it keeps a burst out of the decoder), the phone's video configuration (no field for latency, 60 fps is
not decodable), the DSP's decode time and its 0-33 + 17 + 33 ms to the last line of the video port.

Knob turns (second desk pass, 2026-12-15): nothing on the head unit holds a turn back. Where its time goes:

| Stage | ms | Basis |
|---|---|---|
| Panel and IOC to the HMI event | 0-100, 50 on average | turns sit on the same 100 ms grid as presses (65 `key T` lines of car-1214/1215: one phase per run, 40-79 ms modulo 100 for 62 of them, and gaps of 100 or 200 ms within a turn), a faster turn arrives as one event with a click count (8 of the 65); the stock screens get the same events |
| HMI: event queue, `KeyEventDistributor`, `AndroidAutoScreen.keyTurned`, socket write | 1-3 expected | the thread and call path of the stock rotary widgets; no timer, no acceleration, no merging, and the write does not wait for `aad`'s reply byte. Logged now: `ms in the HMI` |
| `aad`: line, session lock, one TLS record, one `send` | under 1, a few behind a video chunk | `TCP_NODELAY`; the lock is shared with the receive loop for one 16 KB chunk at most. Logged now: `sent in` |
| adblink and USB | 1-5 | forwards on receipt, no flush timer; a write waits for the phone's OKAY of the one before (a video ack, 30 a second) |
| Phone: rotary event to the first changed picture | not known, 60 assumed | the phone sends a picture every 33 ms also when nothing changes (10-11 bytes). Logged now: `key: changed picture after` |
| `aad` to the LCD | about 150 | feed, io-media, DSP decode, video port, capture, compositor: see above |

So a turn shows after about 270-290 ms where a stock list should answer in about 100 ms (grid plus one HMI repaint,
estimated, not measured), and the difference is the phone and the video path, not the turn. What is turn-specific is on the phone, which the head unit can only probe: `aad` re-reads
`/fs/tmpfs/aa_turn` (at start, then after a turn, at most once a second) and sends a turn as

| `aa_turn` | A turn of n clicks goes to the phone as |
|---|---|
| absent or 0 | one rotary event with delta ±n (as before) |
| 1 | n rotary events with delta ±1, in case the phone moves one step per event whatever the delta |
| 2 | n taps of D-pad down (right turn) or up (left turn): the focus path of the joystick instead of the scroll path. Wrong in horizontal rows; a probe, not a default |

The log line `turns: mode <n> (...)` marks every change. The HMI writes no `turn` line to `/tmp/aa-hmi.log` for the
main knob while Android Auto plays music; the cluster roller logs.

Car test:

1. `/tmp/aad.log` at start: `video crop 0 wide, keys tapped on the press` and `feed: ... pad 1 ms`.
2. Press the knob, BACK and a corner key: the phone reacts at the press, not at the release. Every key logs
   `key P <code> 0 0: <ms> ms in the HMI, sent in <ms> ms`: from the HMI queuing the event to `aad` reading its
   line (with the new `lsd.jxe` only), and from there to the end of the write towards the phone. A key that
   comes while the picture has been still for 0.3 s is measured: 0.5 s later (or at the next key after that)
   `key: changed picture after <ms> ms (<bytes> B), largest <bytes> B after <ms> ms, <n> keys` gives the time
   from the write to the first picture over 64 bytes and to the largest one (phone and USB only; `<n>` keys came
   within the 0.5 s), or `key: no changed picture within <ms> ms`. Compare with `aad -r`.
3. Knob turns, on a screen that stands still (a list or the launcher, not a moving map): turn one click, wait a
   second, repeat ten times each way. `key T 17 <direction> 1: <a> ms in the HMI, sent in <b> ms` and `key:
   changed picture after <c> ms`: a + b is the head unit's share (expected under 10 ms), c the phone's (plus USB). Then
   `echo 1 > /fs/tmpfs/aa_turn` and `echo 2 > /fs/tmpfs/aa_turn` (effective from the second turn after it, `turns: mode`
   in the log): compare c and the feel; with 1, also whether a fast turn (`key T 17 <direction> 2`) now moves two
   steps where it moved one. `rm /fs/tmpfs/aa_turn` goes back.
4. `dsp:` lines every 5 s: `oldest` (40 ms padding: 45-85 ms) and `dropped` (24-33 per 5 s) should both fall.
   Watch the CPU load of io-media and aad: the padding is now 30 x 64 KB a second.
5. Stop the head unit server on the phone and unplug during a session: the MMI froze once with `-P 1`
   (2026-12-14, before the dying-`aad` deadlock was fixed). If it does again, `aa_vpad` 40.
6. With the new card, `iom_dbg.txt`: `cap ... late <n> poll 1`, with `sent` ~150, `drop` 0 and `minfree` as
   before. Then `echo 0 > /fs/tmpfs/aa_vpoll`: `poll 0`, and `late` tells what the change was worth: near 150 means
   the stock loop found most frames already waiting (up to 22 ms each), near 0 that it was locked to them anyway.
   Check the reverse camera once (source 0 keeps the stock loop).
7. A 240 fps phone video of knob and screen gives the total; before these changes about 320 ms for a knob press.
   Film a turn on a stock list the same way: the difference is what the Android Auto path costs.

Video path (fourth desk pass, 2026-12-15, built, not on the car). Car logs of card 1126 put the head unit's key
path at 1-6 ms and the phone plus USB at 45-156 ms, so the rest is the path from `aad` to the LCD. What it holds:

| Stage | ms | Finding |
|---|---|---|
| Stamps and AV sync | 0 | no jitter buffer: `latein` in `vid stat` counts pictures stamped behind the clock, it is not a delay, and the DSP shows H264BP pictures as decoded (pts 0, newest-frame word) |
| `aad` feed, io-media split and push | 1-7 | one picture per read, no batching. `vid stat` now ends in `put <ms> ms full <n>` (longest time inside the demux callback, pushes refused) |
| DSP decode | 21-23 per picture, whatever its size | a DM642 at 500 MHz (BIOS clock 500000 kHz, timer period 62500) near its limit for 800x480: see "Decode hardware". `dsp:` now ends in `core <n>% longest <ms> ms` |
| Field interrupt, EDMA lead, both fields on the video port | 0-33, 17, 33 | DSP display driver, not changed |
| Capture hand-off | 0-2 | `aa_vpoll` |
| Layer ring to the compositor | 0-17, plus 17 per waiting buffer (up to 3) | every captured frame is rendered into two layer buffers with the same picture (weave): 59.94 buffers a second into a compositor that takes one per 60 Hz refresh, so a buffer that waits once keeps every later one waiting until the phone sends fewer pictures. `aa_vone` renders once per capture |
| First field | 17 | a picture is handed on when both fields are captured. `aa_vfield` hands it on after the first: even rows new, odd rows of the picture before, for one refresh |

Switches (io-media, read every 64 captured pictures, about two seconds; with no file `aa_vone` is 1 and `aa_vfield` 0):

| File | 1 |
|---|---|
| `aa_vone` | one render per captured frame; its capture surface is released two renders later (as with two renders), not when the slot comes round, which is what emptied the pool on card 1122 |
| `aa_vfield` | as `aa_vone`, and each picture is also handed on when its first field is in the VIP buffer (even slot done, odd slot in progress), 2 ms polls between. The early copy is dropped when a layer buffer is still waiting. Only with weave and `aa_vfshift` 0 |

Log lines every ~5 s in `iom_dbg.txt`: `cap ... one <0|1> field <0|1> early <n> skip <n>` (first-field hand-offs,
early copies dropped) and `lat <s>s new <n> same <n> push-cap <min>/<avg>/<max> ms of <n> (off <d>, moved <n>) ring
<avg> max <n> wait <avg>/<max> ms of <n>`: time from the push into the decoder to the capture hand-off per picture,
matched by the serial the DSP writes into each frame (`off` is serial minus push index, set when a picture is pushed
after a 0.5 s gap from the serial still on screen, which belongs to the picture pushed before the gap; until the
first such gap it comes from the first new serial after the session's first push, which is one too high when the
DSP dropped that picture; `moved` counts its changes, a wrong `off` shifts the times by 33 ms), `ring` the layer buffers still
waiting for the compositor when a picture is rendered (-1: sink not recognised), `wait` the time blocked on a layer
buffer.

Car test (new card for io-media, new `aad`):

1. Both off for the reference: `echo 0 > /fs/tmpfs/aa_vone`: `cap ... one 0 field 0`,
   and `lat` lines. Note `push-cap` (expected 90-140 ms: decode 21, interrupt 0-33, lead 17, two fields 33) and
   `ring`: 0.0 means the ring never backs up and `aa_vone` gains nothing, 1.0 is 17 ms it gains, 2.0 is 33 ms.
2. `echo 1 > /fs/tmpfs/aa_vone`: `one 1`, `renders` halves to ~150, `ring` 0.0, `minfree` 1 or 2, `drop` 0. Scroll
   a list and a map: same picture as before, no black screen. Leave it on for a drive, hide and show Android Auto,
   check the reverse camera (source 0 is not touched).
3. `echo 1 > /fs/tmpfs/aa_vfield`: `field 1`, `sent` ~300, `early` ~150, `skip` small, `push-cap` about 17 ms lower.
   Look for combing on a scrolling list or map (one refresh of mixed rows), flicker in the lower rows (then the
   even-slot notifier fires before the field is complete: switch off), and CPU load of io-media. `early` 0 means
   the VIP reports no field on its own and the switch equals `aa_vone`.
4. `rm /fs/tmpfs/aa_vfield /fs/tmpfs/aa_vone` goes to the defaults (`one 1 field 0`) within two seconds, also when nothing
   is rendered.
5. `echo 1 > /fs/tmpfs/aa_dspregs`: `aad.log` gets `dspregs:` lines once (CCFG, MAR, EMIF, timer and device status
   registers of the DM642, and its CPU clock measured from timer 0 against a 200 us spin). Send them back: CCFG
   bits 2-0 are the L2 cache mode (7 = all 256 KB cache, 3 = 128 KB), the one setting that could still cost decode
   time. A second `echo` a minute later adds the DSP's heart beat rate against the SH4's clock (1000 per mille when
   the DSP runs at the 500 MHz its timer is set up for). If the line says the window is not mapped, nothing was
   read. `dsp:` lines: `core` is the share of time inside the decoder library, `decoding` minus `core` the task's
   own work around it, `longest` the longest unbroken decoding run (one large picture, or several back to back),
   `<n> polls <ms> ms apart at most` how often `aad` looked in the window and its longest pause between two looks:
   the task state is sampled every 5 ms by a thread at priority 11, so with a pause of the size of `longest` the
   run is the SH4 not letting `aad` look, not the DSP decoding. In `out/mmi/car-native11/aad-later.log` (no poll
   count yet) the 30 windows of 238 with `longest` of 300 ms and more had the same 150 pictures in 5 s and the
   same drop count as the others (median 17 against 19) but twice the largest queue (median 72 KB against 37 KB;
   115 KB for the 718 ms at 998.8 s, just after the guidance ended and the map was drawn anew).

Car, 2026-12-18 (`out/mmi/car-abff-6..8`, `car-d676-1..3`, `car-boot2`, `car-4c3c-1`): `push-cap` is 205-225 / 255-270
/ 300-330 ms with `off 1` and 170-190 / 224-234 / 260-300 ms with `off 0`, on every active screen, with `ring 0.0`,
`late` 4-25 of 150 and `drop` 0. The plan said 90-140. Fifth desk pass, what the code and the logs give:

- The serial is sound. It is one counter (0x8080b88c), zeroed when the frame pool is set up (0x807b374c) and
  incremented once per picture the decoder puts out, when the picture's first field descriptor is queued (0x807b3f34).
  The display driver writes it into the frame at the field-1 interrupt that selects the frame (0x807836a0 calls
  0x80783244 on the next-frame slot), 17 ms before the frame's first line. A picture the newest-frame word drops has
  used its serial and never reaches the port, so drops do not shift the match, and a frame shown twice counts as
  `same`. io-media copies the 20 bytes out of the VIP buffer it has just found complete (`nvma_vip_blit`), and `late`
  says it reads nearly every frame as it completes. The match cannot be 3-5 frames out.
- `off` was one out for part of every session, and what that says is open. A session started with `off 1` (the
  first serial is 1, the first push index 0) and every match after a quiet gap gave `off 0` (three sessions): the
  first new frame captured after the lone picture k has serial k. Windows with `off 1` read 33 ms more than windows
  with `off 0` at 30 pictures a second, and at 12 a second (`car-d676-3`, 290-325 s) `off 1` reads 212-240 /
  330-390 / 570-625 ms where `off 0` reads the same 213-228 ms average as at 30 a second (`car-boot2`). Two readings
  fit all of it and the logs cannot tell them apart, since they carry serials, not picture content:
  the decoder puts out nothing for the first push, so serial equals push index, `off 0` is right and a picture takes
  225 ms (what the match on `main` assumes since: after a gap the serial on screen is the last picture pushed); or
  every push puts out the picture before it, `off 1` is right and a picture takes 225 ms from the push of its
  successor, 258 ms at 30 a second and the whole gap longer when the phone pauses.
- Either way a frame is captured about 225 ms (170-300) after a push, at any picture rate.

| Stage | ms | Basis |
|---|---|---|
| Push to the decoder's buffer | 0-50 | aad's `dsp:` lines: nothing queued in 116 of 192 samples, `oldest` under 50 ms in 178 |
| Decode | 22 | `decoding` 67-78 % at 30 pictures a second, 24-29 % at 12 |
| Held until the next picture is pushed (second reading only) | 33 at 30 a second, the gap otherwise | not found in the code, not excluded: the H264BP wrapper queues a frame only when `process()` reports one (count at outArgs +40, 0x807b166c) and has a loop that fetches held frames at end of stream (0x807b193c), so the core can hold pictures back |
| Display queue to the field-1 interrupt | 0-33 | 0x80782d40: the head descriptor is taken at the interrupt of its field; with the newest-frame word a picture is shown when no newer one is queued behind its own second field |
| Field 1 one field later, field 2 after it | 50 | the EDMA ring is two entries, R0 (field 1, tcc 0) and R2 (field 2, tcc 1), each linked to the other (0x80781468); the interrupt of one rewrites the entry that runs after the current one |
| VIP frame complete to the hand-off | 0-2 | `late` |
| Sum from the push that brings the frame out | 80-160 | |
| Not located | about 100 | 225 measured. Seventh pass below: the core holds four or five pictures; display delay 0 does not release them |

Ruled out for the missing 100 ms: the bitstream queues (aad's meter), the frame pool (`waiting for a frame` 0 %),
the display queue and the EDMA ring (code above), a stamp or AV sync wait (pts 0, the decision at 0x807a04e4 goes
straight to the patched branch), the capture read (the buffer just completed) and the compositor (after the
measuring point). Left: the decoder core putting a picture out later than the call after its own, or the VIP
reporting a frame complete late. One more sign of pictures arriving at the display queue in clumps: at 12 pictures
a second, pushed at least 33 ms apart, the newest-frame word still drops half (27 of 57 per 5 s).

No DSP word changes yet: the logs give 5 s sums only and cannot tell these apart. Two switches to find out, both off
by default:

| File | Effect |
|---|---|
| `aa_vtrace` | a number n: io-media logs the next n events, `tp <ms> k <index> len <bytes>` for a push and `tc <ms> id <serial> new\|same` for a capture hand-off (at most 4000), and aad logs every change of the H264BP task's state or drop count, and `cache` or `push` becoming zero or non-zero while it waits for data, `dspt <ms> state <n> in <bytes> cache <bytes> push <bytes> dropped <n> ch <channel>` (2, 3 waiting for data, 6, 7 for a frame, 12-15 decoding; 5 ms steps, at most 3000 lines). All three in `CLOCK_MONOTONIC` ms. Both start within 2 s; remove the file and write it again for another run |
| `aa_vaud` | 1: io-media ends every picture it pushes with an access unit delimiter. If the core finishes a picture only when the next NAL arrives, the hold goes. Read when the graph starts (`slay aad`); `vid vclock ... vaud 1` in `iom_dbg.txt` |

Car test:

1. On a moving map: `echo 600 > /fs/tmpfs/aa_vtrace`, wait 20 s. Then on a screen that stands still: remove the file,
   write it again, press one key, wait 5 s, press it again. Pull `iom_dbg.txt` and `aad.log`.
   Reading it: the time from a `tp` to the `dspt` line that returns to state 2 is transfer plus decode (30-50 ms
   expected); from there to the next `tc ... new` is display plus capture (50-85 ms expected). Whichever is 100 ms
   over is where the pictures wait. On the still screen, watch the key press itself: a change that shows only with
   the second press is a picture held for its successor. `dropped` rising in steps of two or more within one frame period means pictures leave the decoder
   in clumps.
2. `echo 1 > /fs/tmpfs/aa_vaud; slay aad`: the picture must look the same and aad's `dsp:` lines must keep their
   picture count. If the core held each picture for the next NAL, `off` is now 1 after a pause and stays 1, and
   `push-cap` with it is what `off 0` gave before; `off 0` as before means no hold, or one an AUD does not end. Broken or frozen picture: `rm /fs/tmpfs/aa_vaud; slay aad`.
3. `push-cap` to expect: 170-190 / 224-234 / 260-300 now with `off 0`; the same with `aa_vaud` and `off 1` if a
   hold was there; 90-140 once the 100 ms are found and gone. `dsp:` lines stay as they are (70-78 % decoding, 20-30 dropped per 5 s at 30
   pictures a second) until the decoder itself is changed.
4. `aa_vfield` (first-field hand-off, 17 ms) has never been tried on the car: step 3 of the test above still stands.

Sixth desk pass, 2026-12-19: is the 100 ms a reorder buffer in the decoder core (pictures held until a DPB of the
level's size is full, because the SPS does not say how small it may be)? No. Nothing in the DSP image or in the
stream was changed.

- The phone's SPS already says it. `67 42 00 1f da 03 20 f6 9a 80 80 80 83 c5 0a a8`, PPS `68 ce 0d 88` (the car
  dump `out/mmi/live.264` of 2026-12-13 and two host captures; all 171 codec configs in the car logs of 2026-12-18
  are 28 bytes long, as this one is): Baseline, no constraint flags, level 3.1, POC type 2, `num_ref_frames` 1, 50 x 30 macroblocks,
  frames only, no cropping, CAVLC, and a VUI with colour description and `bitstream_restriction`:
  `num_reorder_frames` 0, `max_dec_frame_buffering` 1. There is nothing a rewrite could lower.
- The core would not read it anyway. Its SPS parser calls a VUI parser (0x8092bf28, called at 0x809292c0 with
  SPS + 1084) that stores `num_reorder_frames` and `max_dec_frame_buffering` in VUI words 163 and 164 (0x8092c46c,
  0x8092c480). No other code in the decoder's records (0x8091c9a0-0x8093ede0) addresses the VUI block or uses those
  indexes. The wrapper's create call passes no delay or output-order field that was recognised: maximum height and
  width, a 2 at +24, a 5 at +28 (kept at state word 93; eighth pass below: picture stores less one) and two flag bytes at +244 and +245.
- `process()` (0x80938280) calls the core's decode (0x8093b60c) and, in the same call, its display fetch
  (0x8093b82c), which takes one entry from the core's display queue (state + 1556) or reports none; the picture
  count the wrapper tests (outArgs + 40) is state word 461. The core is built as commands and replies between two
  halves (commands at state + 1444, decode replies + 1640, display replies + 1556), and the rule by which its
  decoding half puts a picture on the display queue was not traced.
- The car logs bound what it can be. The serial is incremented before it is stored (0x807b3f44), so the first
  picture out is 1 and `off 1` means every push has put a picture out. After every quiet gap the logs read `off 0`:
  the pictures put out trail the pushes by one, never by more. A buffer of N pictures would read `off` 1 - N.
- The time is not a count of pictures either. `push-cap` with `off 0`, by pictures per second in the 5 s window
  (`car-abff-6..8`, `car-d676-1..3`, `car-boot2`, `car-4c3c-1`):

  | Pictures a second | Windows | Shortest (median) | Average (median) | Longest (median) |
  |---|---|---|---|---|
  | under 8 | 17 | 104 ms, under 130 in 13 windows | 222 | 283 |
  | 8 to 20 | 4 | 190 | 222 | 329 |
  | 20 and more | 29 | 186 | 232 | 283 |

  A hold of N pictures would grow with the gap between them; the average is the same at 5 and at 30 a second. And on
  a quiet screen single pictures come through in 77-110 ms, which is the located sum at its lower end (decode 22, port 50 and
  up), while the average stays at 222. So the missing 100 ms is not a fixed hold: some pictures do not pay it.
  It is a wait that most pictures meet and a few miss, between the push and the display queue or between the video
  port and the VIP's frame-complete report.

What stays open is the one picture: the last picture before a pause either waits for the next push or one push of
every session puts out nothing. `aa_vaud` and the still-screen key press of the test above tell which. Next
candidates for the 100 ms, in the order the trace separates them: the way from the push to the decoder task's wake
(host ring, PCI transfer, the 100 ms data request) on `tp` to `dspt`, then the VIP reporting a frame complete late
on `dspt` to `tc`. `push-cap` to expect is unchanged, 170-190 / 224-234 / 260-300 ms with `off 0`.

Seventh pass, 2026-12-19, with the `aa_vtrace` run of card 1040 (`out/mmi/car-1040-2`, moving map, 617.99-643.07 s):
the 100 ms are found. The Ittiam core holds decoded pictures back, four or five of them, because the H264BP
wrapper creates it with a display delay of 5. Creating it with 0 broke the picture on the car and made it later
(car result below); the word is back to 5.

What the trace gives:

- 749 pushes (k 366-1114) and 751 captures, 630 `new` and 121 `same`, serials 359-1106. `dropped` went 57 to 175 in
  118 steps of one, each at a serial the captures skip.
- The input side is prompt. A decode starts 10-20 ms after a push with that picture alone in `in` (k 432, 212
  bytes, pushed at 620199: `state 12 in 212` at 620218), state 12 covers 16.9 of the 25.1 s (22.6 ms a picture) and
  the task waits for data between pictures. `cache` is of no use here: with music playing aad's meter took the
  audio channel for most of the window (steps of 8240 bytes).
- The display side is prompt. The serial after a dropped one is captured 39-48 ms (median 44) after `dropped` counts,
  which is the port's 17 + 33 ms less the 5 ms poll. Every drop is a single one: at no field-1 interrupt were more
  than two pictures queued.
- In between, pictures wait by count. At every drop the newest serial in the display queue is 5 behind the newest
  push (97 of 118; 4 in 15, 6 or 7 in 6) and 4 behind the last push decoded when the task is idle. At a capture the
  newest push is 6 (400), 7 (198) or 5 (27) ahead of the serial shown.
- One pause shows it directly. At 622916 the task waits for data with picture 512 still in the host's push ring
  (`push 1058`), and decodes again at 623023 (`state 3` at 623016, then `in 3084`, three pictures). Pushes up to 511
  were decoded before the pause. The captures show serial 505, 506, 507 and then 507 three more times; 508 is
  dropped at 623075 and 509 captured at 623119, when two pictures have been decoded after the pause. The pictures
  decoded before the pause did not come out during it: each decode puts out the picture four or five decodes back.
- `push-cap` of the window is 176 / 224 / 304 ms with `off 0` and 209 / 258 / 337 with `off 1` (what the `lat`
  lines print: this session never paused, so `off` is still its first guess).

What the code gives:

- The display queue cannot hold them. The field interrupt's selection (0x80782d40) runs the decision on the head
  picture, and with the newest-frame word a late picture is put aside (0x80783114) and the loop runs again
  (0x80782d7c) until the picture left is alone: one interrupt empties the queue down to the newest. A picture that
  was shown goes back to the pool at the next interrupt (0x80783b64, 0x80783c68).
- Nothing sits between the wrapper and that queue: `process()` returns a picture count (outArgs + 40, 0x807b166c),
  the wrapper stamps the frame it passed in and submits it (0x807b46c0, 0x807b3dec, driver command 129 at
  0x80780570 puts it on the queue at once).
- The frame the wrapper queues is the one it passed in with that call, so the core writes a picture into it when
  it puts it out, and what it holds is in its own store, not in the pool of 6: `waiting for a frame` stays 0 %.
- Create parameters (wrapper + 520): height 480 at +4, width at +8, 2 at +24, and 5 at +28 (0x807b0b54). The core
  keeps +28 at state word 93 and hands it to its decoding half with the height and width (read at 0x809371a4, stored at
  0x8093d878); the reader was not traced. The same function table (0x8093e6c0) is used at two more
  places, for other codecs (the codec number is create word 60: 1 here, 3 at 0x807a1144 with 5 and 576 x 720, 10 at
  0x807b73e4 with 0), so no other user shows what 0 does to H.264. 5 is what the trace counts.
- Why a pause looked like `off 0` before: the wrapper has a flush (control command 5, then `process()` without
  input until no picture comes, 0x807b193c). When it runs was not traced; the logs say the held pictures are out
  0.5 s after the last push.

```
807b0b54 0214a358 0200a358 H.264 BP create params display delay (+28): mvk .L1 5,a4 -> 0,a4
```

Expected: a picture comes out of the `process()` call that decodes it. Push to capture is then the wait for the
task (10-20 ms), decode (22), the field-1 interrupt (0-33), the port (17 + 33) and the hand-off (0-2): 85-125 ms,
about 105 on average, longer behind a large picture. Against today that is four or five frame periods less:

| | Card 1040 | Expected |
|---|---|---|
| Newest push minus serial at a capture | 6-7 | 2-3 (1-2 if five were held) |
| `push-cap`, `off 0` | 176 / 224 / 304 ms | about 80 / 95 / 170 |
| `dropped` | 118 in 25 s | the same: a drop is two decodes ending in one frame period, the hold did not change when they end |
| `same` | 121 of 751 | the same |

Baseline streams have no B pictures, so decode order is display order for every file this decoder plays.

No switch on the unit: the value is an immediate the DSP reads once when a decoder is created. Going back is the
image without the word (the `/etc/NvDspCodecs.elf` of the card before, copied back, reboot).

Car result, 2026-12-19 (`out/mmi/car-dspfix-1`, card 1040 with only this word changed in `/etc/NvDspCodecs.elf`):

- The picture breaks up: blocks of the map are smeared and stay wrong until the next large picture. The core puts a
  picture out while it still predicts from it, so +28 sets how long it keeps its reference pictures, not only when it
  shows them.
- Later, not earlier: `push-cap` 325 / 400 / 512 ms (`off 1`) against 209 / 258 / 337 before. `dsp:` lines: 148-149
  pictures in 5 s, `dropped` 152-173 per 5 s, decoding 71-75 %.

So 0 is wrong for this stream, and the 4-5 pictures are not removed by this word. Values between 0 and 5 were not
tried.

Eighth pass, 2026-12-19, desk: what +28 is, why 0 broke, and where the delay is set. Nothing on `main` changes;
the candidates below are images in `out/dsp-cand`, not lines of `patches.txt`.

- +28 is the number of picture stores less one, not a delay. `process()` and create belong to a generic Ittiam
  shell (0x80936e60-0x8093ede0) that picks the codec by create word 60 (0x8093bdc8: 1 gives the H.264 tables
  0x8092d260 and 0x8092d2a0) and hands it the create block from +20 on as its own parameters (0x8093d874-0x8093d884,
  0x8093da44): height, width, then the +28 word at the core's +12. The core's allocation (0x80925644) has the
  defaults 576, 720 and 15 for these three, takes the third plus one (0x809257d4) and asks for that many padded
  frames in one block (0x80925b8c-0x80925bd8). 5 is six stores, 0 is one.
- Why 0 broke the picture: with one store the picture being decoded is written over its own reference, so every
  block with a motion vector predicts from what was just written, until an intra picture. Why it read as later is
  not proven: `dropped` was 152-173 for 148 pictures, so the core put out more pictures than it decoded, and a
  serial that runs ahead of the push index makes `push-cap` wrong. That figure is not a latency.
- The delay is computed from the stream, by the level table only. At the first picture of a stream (0x8091efc4 on)
  the core calls 0x8091e50c: for levels 3 to 3.2 it is 3110400 (the level 3 DPB in bytes) / (width in MBs x height
  in MBs) / 384, at most 16 (0x8091e624-0x8091e66c), which is 5 for 50 x 30 and for 45 x 36. It goes
  to state byte 1012 (0x8091f0fc). The stores in use are the smaller of what fits the block and that delay plus 3
  (0x8091f114-0x8091f150, byte 634): 6 of 8 here. `num_ref_frames`, the VUI and the create word do not enter.
- The picture that comes out: 0x8091e788 does nothing while the display list (state word 254, 16 entries of buffer,
  order count and frame number, count in byte 1020) holds fewer than byte 1012 pictures, else it takes the entry
  with the smallest order count and gives its buffer the next display number (pool command 12, 0x8091e9f4). 5 is
  the count of the trace. 0x8091ea68 puts all of them out: the core's control commands 2 and 3 (0x809255c8,
  0x809253e4) and the first picture after a new SPS call it. The wrapper's flush (0x807b193c) most likely ends
  there; that path was not followed. Command 13 (0x8092553c) reports how many pictures wait.
- Not traced: the call that runs 0x8091e788 for an ordinary picture. Its one direct caller is the frame number gap
  filler (0x80924700, at 0x809249d8), and no table holds its address. So byte 1012 is the only delay found, but
  whether the hold follows it or the number of stores (a picture leaves when a store is needed) is open, and the
  first image below tells.
- The buffer pool (control 0x80927664, commands 2 to 16): a store is free when it has no user (0x809280c0 takes
  the free one with the lowest display number), and users are counted per store in two kinds (0x80927c88,
  0x80927dc8), read here as reference and waiting for display. If that reading holds, a picture put out early
  keeps its store while it is a reference.

Candidates, most useful first. All are the current image (`patches.txt` and `patches-800.txt`, cksum 2884282415,
`NvDspCodecs-base.elf`) plus the words shown:

| Image in `out/dsp-cand` | cksum | Words | Delay, stores | Expected | Risk |
|---|---|---|---|---|---|
| `NvDspCodecs-delay1s4.elf` | 1835695886 | `delay1s4.txt` | 1, 4 | hold 5 to 1 if the delay byte rules (133 ms at 30 a second), to 2-3 if the stores do (67-100 ms) | low for this stream (one reference, one in work, two spare). A Baseline file with three or more reference frames would break |
| `NvDspCodecs-delay1.elf` | 250775514 | `delay1.txt` | 1, 6 | the same if the delay byte rules, nothing if the stores do | lowest: the stores stay as they are. This is the one to keep if the first works by the delay |
| `NvDspCodecs-ref2.elf` | 2535753098 | `ref2.txt` | 5, 3 | hold to 1-2 if the stores rule | if the delay byte rules the core wants 5 pictures waiting in 3 stores: broken picture or a stall, as with 0 |
| `NvDspCodecs-ref1.elf` | 3785555234 | `ref1.txt` | 5, 2 | hold to 0-1 if the stores rule | the same, and no spare store at all. Only after `ref2` looked right |

```
8091e664 0200082a 020000aa Ittiam H.264 BP display delay from the level: mvk .S2 16,b4 -> 1,b4
8091e66c 32000828 320000a8 [!b0] mvk .S1 16,a4 -> 1,a4: delay min(1, level 3 DPB frames), was min(16, ...)
8091f114 028c6940 028ce940 picture stores in use: add .D1 a3,3,a5 -> 7: min(allocated, delay + 7), was delay + 3
8091f11c 018c6940 018ce940 add .D1 a3,3,a3 -> 7
807b0b54 0214a358 0208a358 H.264 BP create params +28, frame stores less one: mvk .L1 5,a4 -> 2,a4
```

`delay1s4` is the first two lines, `delay1` the first four, `ref2` the last (`ref1`: `0204a358`). Not prepared: a
flush after every picture (new code in the wrapper for what the delay byte does from inside) and a smaller wrapper
frame pool (the six display frames are not where the pictures wait). To rebuild: `out/dsp-cand/build.sh <stock NvDspCodecs.elf>`
(`tools/dsp_patch.py` over `patches.txt`, `patches-800.txt` and one candidate file).

Car test, one image per boot:

1. Before the first: `mmi run 'cksum /etc/NvDspCodecs.elf /mnt/sdcard10t12/aalog/NvDspCodecs.elf.1040'`. Both
   2884282415 2795545, else stop: the unit does not run the image the candidates were built on.
2. `mmi push out/dsp-cand/NvDspCodecs-delay1s4.elf /fs/tmpfs/`, `mmi run 'cksum /fs/tmpfs/NvDspCodecs-delay1s4.elf'`
   (1835695886), `mmi run 'cp /fs/tmpfs/NvDspCodecs-delay1s4.elf /etc/NvDspCodecs.elf; cksum /etc/NvDspCodecs.elf'`,
   reboot.
3. Look first: map and a list scrolled for a minute. Smeared blocks, a frozen picture or no picture: go back (5).
   Then an H.264 video file if one is at hand (the same core decodes it; DVD and the camera do not use it).
4. Measure as in the seventh pass: on a moving map `echo 600 > /fs/tmpfs/aa_vtrace`, 20 s, pull `iom_dbg.txt` and
   `aad.log`. Newest `tp` index minus the serial of a `tc ... new`: 6-7 today, 2-3 if the hold is one picture, 3-5
   if the stores rule. `lat` lines: `push-cap` 176 / 224 / 304 ms today (`off 0`), about 45 / 90 / 170 with the
   hold at one. `dsp:` lines: pictures 148-150 in 5 s and `dropped` 20-30 as today; `dropped` near or above the
   picture count is the sign of the broken run of 0.
5. Back: `mmi run 'cp /mnt/sdcard10t12/aalog/NvDspCodecs.elf.1040 /etc/NvDspCodecs.elf; cksum /etc/NvDspCodecs.elf'`
   (2884282415), reboot.
6. Next image by the result: the hold went to one with `delay1s4`: run `delay1`, and if it holds the same that is
   the line for `patches.txt`. The hold went to 2-3: the stores rule, run `ref2`, then `ref1`. Nothing changed:
   neither is the hold, send the trace.

`aad.log` now carries the codec config itself, start codes included:
`video codec config, 28 bytes: 000000016742001fda0320f69a80808083c50aa80000000168ce0d88`. Any other bytes mean
another phone or Android Auto version sends another SPS, and the fields above have to be read again from it.

Ninth pass, 2026-12-21, desk: the output rule is found, and the hold is the core's own display delay.

- The ordinary caller of 0x8091e788 is `end_of_picture` (0x8099f234, at 0x8099f440), in load record 0x8099c120-0x8099f7a0,
  which the eighth pass did not scan; calls across records go through `mvk`/`mvkh` and a register. It commits the store
  (pool command 10), adds the picture to the display list and counts it in byte 1020 (0x8091f880), then calls
  0x8091e788 before the deblocker (0x80935820). The display fetch in the same `process()` copies a picture out.
- 0x8091e788 puts a picture out when the count, already including the new one, is at least the threshold
  (0x8091e7c4): word 301 when it is not 0 (0x8091e7c0), else byte 1012 (5 from the level). The hold is threshold
  less one: 4 pictures at 5, which is what the car traces count (a picture's capture follows the push four later by
  92-105 ms median, whatever the spacing), and none at 1. Byte 634 (stores in use) sets the pool size only.
- Word 301 is Ittiam's `display_delay` create parameter: wrapper create + 32 goes through the shell's create
  (0x809371b0, 0x8093d868) into the core's create block, which `algInit` copies to state + 1188 (0x8091dcc8), so
  + 32 lands at state + 1204. Nothing else writes it. The wrapper leaves + 32 at 0 (its block is zeroed).
- A store that is put out early stays reserved while it is a reference: the pool takes a store only with no user
  and not committed (0x809280c0), a displayed reference keeps one user until the sliding window drops it
  (0x8092038c, 0x809204fc). A non-reference picture is copied out in the `process()` that decodes it.
- Why 0 at + 28 broke the picture, and why `ref2`/`ref1` would: + 28 is stores less one, and with fewer stores than
  the hold needs the store request fails, the core wipes the DPB and the pool (0x80921020, pool command 16 at
  0x8099ece8) and decodes P pictures against nothing. Neither changes the hold. `delay1` and `delay1s4` reach the
  same hold of 0 through byte 1012, which the frame number gap filler and the POC wrap also read.

`patches.txt` now sets + 32 to 1 in the `nop 2` after the + 245 store (straight-line code, a3 is the create block
and a4 is 1 from 0x807b0b68):

```
807b0b74 00002000 020d0274 H.264 BP create params display delay (+32): nop 2 -> stw .D1T1 a4,*+a3(32)
```

`NvDspCodecs.elf` 2993387037 2795545, `NvDspCodecs720.elf` 4201882022 2795545. Expected: push to capture 80 / 95-105 /
170 ms against 176 / 224 / 304, newest push minus the serial at a capture 2-3 against 6-7, `dropped` as before, and the
last pictures of a burst on screen with the burst instead of with the next one or the flush.

The wrapper serves every H.264 Baseline session, files as well: pictures now leave in decode order, so a Baseline
file whose order counts differ from its decode order (allowed without B pictures, rare) would play out of order,
where stock reordered over four pictures. Second desk review of the same day, from the disassembly: the store at
0x807b0b74 needs nothing in flight (the next instruction is a stack load), codec + 552 has no other user in the
wrapper, and pool command 3 clears the number it pops, so a reference put out early is not fetched twice. Open: a
reader of state + 1204 through a computed address, and the ends of the deblocker (0x80935820) and the copy
(0x8093bfc0), assumed to finish before they return as stock decoding already needs.

The rest of the path, same day:

| Stage | ms | Basis |
|---|---|---|
| adblink, phone, TLS, to `video_cb` | 101 (p25 88, p75 109) | measured, 19 turns (`key: changed picture after`), all over adblink, none over AOA; line 488's 60 was assumed. Its spread is the phone's 33 ms picture grid |
| Push to the task decoding, decoder idle | 11 (4-24) | measured, 164 and 85 lone idle pushes in `car-1040-2` and `-5`: 14 median less half the poll period, which is 7-8 ms (`dsp:` polls per 5 s), not 5. One gate is 0x8078ce34, another was not found |
| Decode | 21-25 under 300 bytes, 23-33 (26 median) at 8-20 KB | measured on single-picture runs; a `state 12` run often holds two or more pictures. A floor of whole-frame memory work, not bitstream work |
| Capture to the LCD | 20-45 + 0-17 | assumed: nothing after the render was ever measured |
| A press that changes the screen | 343 to the largest picture | measured, 66 presses: 200-250 ms of animation on the phone after the first changed picture |

The sum for a turn is about 420 ms on average, which the 320 ms film of card 1126 does not fit: one of the two is
wrong. Ruled out: the L2 mode (the BIOS start at 0x809d5df0 sets mode 3, 128 KB cache; mode 7 would turn the vectors
at 0x0001ec00 into cache), MAR (128 and 129 on, all 32 MB cacheable), field order by phase or taking the frame a
field later (8 and 17 ms for new interrupt code and combing or torn lines), the phone's video configuration (field 6
absent is the minimum, `max_unacked` 1 as openauto). `aa_vtrace` now also logs a `dspt` line when `cache` or `push`
becomes zero or non-zero while the task waits for data, so the host's share of the 11 ms (time in `push`) splits from
the DSP's request (in `cache` with state 2), and every `dspt` line ends in `ch <n>`, the scheduler channel read: with
music playing the channel finder can take the audio channel (`cache` in steps of 8240 bytes), and those lines say
nothing about video.

`-B` held the phone's ack over USB too, where the receive blocks with no timeout and nothing released the ack after
150 ms: the phone stops sending pictures until some other packet arrives. It is TCP only now, as `-Y` is.

Car test, in this order, one change at a time:

1. The card with this `NvDspCodecs.elf` (`cksum /etc/NvDspCodecs.elf`: 2993387037 2795545). Look first: a map and a
   list scrolled for a minute, then an H.264 file if one is at hand. Smeared blocks or a frozen picture: back to
   card 1040's image (`/mnt/sdcard10t12/aalog/NvDspCodecs.elf.1040`, 2884282415) and reboot.
2. Music paused, so that `dspt` lines read `ch 0`. On a moving map `echo 1200 > /fs/tmpfs/aa_vtrace`, 20 s; then on
   a still screen remove it, write it again and press a key twice, 5 s apart. `lat` lines and newest `tp` minus
   `tc ... new` as expected above; on the still screen the changed picture shows with the first press. `dsp:` lines:
   about 150 pictures and 20-30 `dropped` per 5 s.
3. A 240 fps film of knob and screen, ten single turns on a still Android Auto list and ten on a stock list, with
   `aa_vtrace` written again (`echo 4000`): film minus `key` line minus `tp` to `tc` is the path after the capture,
   and the total settles 320 against 420.
4. Animator and transition scale 0.5x in the phone's developer options: ten presses of BACK and of a list entry,
   `key: ... largest ... after` against 343 ms. Only if the projected screens honour the system scale. Back to 1x.
5. `echo 1 > /fs/tmpfs/aa_vfield` (step 3 of the video path test above): 17 ms for the even rows; watch `minfree`,
   which was 1 in all 25 windows at 800 wide, and `drop`. Then `rm /fs/tmpfs/aa_vfield`.
6. 60 pictures a second, without `-B`: `aad -v -C 2 -W 0 -n 6 -f 1` started by hand as at the top of this file, on
   a still screen (the phone sends 30 a second when idle). Ten single turns: `key: changed picture after` against
   step 2, `video: phone N frames` (more than 150 per 5 s while turning), `dsp:` `oldest` and `dropped`; the DSP
   decodes about 40 a second at most.

If the image does not cut the hold: `out/dsp-cand` `delay1` (250775514) reaches the same threshold through byte
1012. `ref2` and `ref1` are not to be flashed.

Car, 2026-12-22, card of `e5ed72b53b` (both images as above), steps 1 and 2 on a screen in use: the picture is
clean, and push to capture is 103-113 / 122-129 / 154-225 ms (one window 357) in eight 5 s windows against
176 / 224 / 304, 25 ms over the expected. `dropped` (a running count) grows by 0-23 per 5 s. The difference is not noticeable by
eye. The press test and steps 3-6 are open.

## Car test: native rework (card of 2026-12-16)

One card with everything since `08045d807a`: Android Auto as a state of the HMI state machine, the media audio
through io-media's live PCM input, the reader that Bluetooth audio shares with it, event-driven position and track
info, the cluster pages from the cluster state machine, traces behind switch files. Nothing of it has been on the
car. Riskiest first; stop at the first step that fails and pull the logs. The older "Car test: native source"
sections below hold the detail of behaviour that is meant to be unchanged.

Before: `touch /HBpersistence/iom_dbg /HBpersistence/a2dp_dbg /HBpersistence/hmi_trace` and restart the unit, or
`/fs/tmpfs/iom_dbg.txt`, `/fs/tmpfs/a2dp_dbg.txt` and the HMI's media lines in `sloginfo` stay empty
(`/HBpersistence/pss_monitor` only for a stack problem: it slows the stack and logs the phonebook). Pull
`/tmp/aad.log`, `/tmp/aa-hmi.log`, `/fs/tmpfs/iom_dbg.txt`, `/fs/tmpfs/a2dp_dbg.txt`, `/tmp/adblink.log` and
`sloginfo` after each block. The flashed `adblink` is the one of `08045d807a`; the new one is tried from RAM in
block 9.

1. Start without the phone. The unit comes up on the last source, the relay answers, `/tmp/aa-hmi.log` exists.
   A mistake in the added state machine tables or the system constant would show here as an HMI that restarts
   (`FatalSystemError` in `sloginfo`). RADIO, MEDIA, NAV, CAR, SETUP, the source list and the cluster's audio
   and list pages work as stock; the Android Auto row is in the source list, grey; the Bluetooth row is grey
   without a phone. `aad.log`: `player: serving /dev/aad/player, read for 48000 Hz 2 ch PCM as the phone sends
   it`.
2. Android Auto music through the live input. Radio playing, connect the phone, start music on it: `aad.log`
   `source: the phone plays, asking the MMI for the Android Auto source`, `player: play`, `pcm: pid <io-media>
   reads the phone's media audio, <ms> ms from before dropped`; `iom_dbg.txt` one `reader held <ms>ms by the
   decoder` line within the first second (the DSP starting) and no `cushion` line; HMI `source: media takes the
   audio (SM event 1084)`, `source: media has the audio focus, source 12 gets its connection`. The radio plays
   until the music does, and the first seconds are whole: no gap, no repeat. Listen for five minutes: same pitch
   and quality as before, no dropouts, no crackle. Every 5 s `pcm: <n> reads, ... <ms> ms waiting, 0 ms lost in 0
   overruns, longest wait <ms> ms`: `waiting` settles at what the DSP's start cost (400 to 800 ms) and stays
   there, `longest wait` near the phone's packet time. A `pcm: nobody read for 3000 ms, dropped` line means
   io-media stopped reading: pull `iom_dbg.txt` and `pidin`. A `cushion ... the source was dry` line while music
   plays means the phone sent nothing for a quarter second: note how often. The same after a pause from the
   volume knob and its resume: one `cushion ... after a flush`, one `reader held`, no `nobody read`.
3. Pause and play on the phone: silence at once, HMI and cluster show the pause after about 1.5 s (`iom_dbg.txt`
   `phone state=2`, then `phone pause applied`), play continues with one `cushion` line. Pause with the volume
   knob: `player: pause`, `flush req reason=pause ... discard=2`, `pcm: <ms> ms not read dropped, the player
   stops`; press again: `player: play`, `discard end pause: play` (or `the device plays`), music within half a
   second. Ten times in a row: it always comes back.
4. Skip. NEXT and PREV on the MMI or wheel with the stock media screen in front: `player: next`, `flush req
   reason=next ... discard=1`, `flush reason=next dropped=<n> ...`, `discard end skip: the device reports the new
   track` and a `cushion ... after a flush` line; the old track stops at once and the new one starts from its
   first note. `discard end skip: backstop, the device reported no new track` means the phone sent no track
   info within 600 ms; note whether the start was cut or old audio came through. Skip from the Android Auto
   picture and on the phone: `flush req reason=device`. Skip five times quickly, skip while paused: no stuck
   silence.
5. State machine. From the radio a short MED: Android Auto comes to the front (`key 2: Android Auto's key,
   Android Auto comes to the front`, `state machine: Android Auto entered`), its music gets the audio, MED lit.
   MED again in front: stays, Android Auto's media view. MED held 0.8 s: `key 2 held for 800 ms: the stock key`,
   the stock media screen. Short NAV: Android Auto's map; NAV held: the stock navigation. TUN: the radio screen
   and the radio's audio, `player: pause` or `stop`. BACK or the hide key from Android Auto: the application
   that was under it, or the stock media screen of the Android Auto source when its music plays over the radio.
   SETUP in front of Android Auto: the setup of the application under it. Bottom-right key: the sound menu
   (`sound: opening the sound menu (SM event 1083)`), BACK returns to Android Auto. No screen flashes in
   between and no key acts twice.
6. Session end and start. Unplug while Android Auto music plays over the radio: `state machine: Android Auto
   left`, `pcm: reader closed after <n> reads`, the radio plays within a second or two, the row goes grey. Plug
   in again: the session, and music selects the source again. Restart the unit with the phone connected and
   playing (step 9 of "selected by the phone"): the radio until the phone's music plays. `slay aad` during music
   (it starts again): no hang, the source comes back.
7. Bluetooth audio on the same reader (no Android Auto session). Play from a phone: `reader held <ms>ms by the
   decoder`, clean start. Car NEXT/PREV: `flush req reason=next|prev ... discard=1`, `discard
   end skip: the device reports the new track`; the new track starts without a piece of the old one and is not
   cut. Car pause and play: `discard=2`, `discard end pause: play`. Skip and seek on the phone: about a quarter
   second of the old audio plays out, nothing is flushed. Title, artist and album follow each track (`meta
   trackev`), the progress bar moves: with a phone that reports its position `pos event <ms> <length>` about once
   a second, with one that does not the bar runs on the unit's clock from the position at the track start, stops
   at a pause and goes on at play (`a2dp_dbg.txt` then has `avrcprsp` and `avrcpnot` lines to send in: the last
   `avrcprsp` shows where the register chain ended). Pause on the phone: the MMI shows it
   after 1.5 s. A click at a Bluetooth start with SBC at 48 kHz points at the stack's 20-packet ring ("Transport
   and flush" in `A2DP.md`).
8. Cluster. Audio page with Android Auto music: title, progress bar and artist; with Bluetooth: title only; with
   SD: the stock lines. Wheel on the audio page: the list page with the track title on top (`cluster media list
   shown`), the phone's browser or previous/next; change the source with the list up: the stock list for SD,
   no empty page. Navigation page: the stock page with the media header.
9. Traces off. `rm /HBpersistence/iom_dbg /HBpersistence/a2dp_dbg /HBpersistence/hmi_trace`, restart: the two
   trace files are not written, Android Auto and Bluetooth play as in 2 and 7.
10. The new `adblink` from RAM ("adblink from RAM" in `DEBUGGING.md`): push `out/build/fw/adblink-ram` and
   `tools/adblink-ram.sh`, start it, check that the relay answers again and `/tmp/adblink.log` has `idle:
   waiting for a USB device` only when the state changes, not every 200 ms. Unplug and plug the phone: `woken for
   devno <n> gen <n>`. A restart of the unit returns to the flashed one.

## Car test: pause, sound menu, top-left key (after card 1126)

Pull `/tmp/aad.log`, `/tmp/aa-hmi.log` and `iom_dbg.txt` afterwards.

1. Pause and resume: step 5 of "native source, milestone 1".
2. Music playing, top-right key (Assistant), speak, let it answer: music stops at once and stays silent, the
   Assistant is heard, music resumes. `AM R 113` / `AM R 117` in `aad.log` should be followed by `AM START` within
   about 0.5 s (card 1126: seconds).
3. Assistant press and cancel at once (BACK): no stale 113/117 (`AM X` then no later `AM START` for it), music back.
4. Radio as the source, Android Auto shown: bottom-right key opens the sound menu, BACK returns to Android Auto
   (`sound: opening the sound menu (SM event 1083)`). Repeat with the stock navigation, a stock media source and
   the phone application underneath. Check the stock radio and media screens:
   their own bottom-right key and setup menus as before.
5. Top-left key: the launcher. Hold the key 0.8 s: display off, as before.

## Car test: native source, milestone 1

The MME database must be the one the flash creates (the new slot row). Pull `/tmp/aad.log`, `/tmp/aa-hmi.log` and
`/fs/tmpfs/iom_dbg.txt` afterwards.

1. Boot without the phone: the source list (MEDIA, source softkey) is as before, with a grey Android Auto row.
   `aad.log` has `player: serving /dev/aad/player, read for 48000 Hz 2 ch PCM as the phone sends it`. Radio, SD,
   Jukebox and Bluetooth audio play and switch as before.
2. Connect the phone with the radio playing: `player: available`; within a few seconds the "Android Auto" row
   with its own icon can be chosen. The radio keeps playing as long as the phone plays nothing.
3. Select the row: the radio stops, `player: play`, the phone starts its music (`player: phone plays`), heard on the
   speakers. `aad.log`: `pcm: pid <io-media> reads the phone's media audio`. The media screen shows title, artist,
   album and the progress bar; the status line shows the Android Auto icon.
4. Skip keys on the stock media screen (Android Auto not shown): `player: next` / `player: previous`, the phone
   changes track, the title follows; the old track stops at once (step 4 of "native rework").
5. Pause on the phone screen: silence, `player: phone paused`, then `phone state=2` and `phone pause applied` in
   `iom_dbg.txt`. It stays paused (no auto-play). Play on the phone: `player: phone plays`, `phone state=1`, the
   music continues where it stopped.
6. TUN: the radio plays and the phone pauses (`player: pause` or `player: stop`). MED back: Android Auto resumes
   (`player: play`).
7. Volume knob press (mute) and release; a phone call or the SDS key while Android Auto plays: paused and resumed
   like a stock source.
8. Unplug the phone while it plays: `player: gone`, the row goes grey and the audio goes back as in steps 1 and 2
   of "session end, mute, source list rows", without hanging. Plug in again: the row can be chosen again.
9. Bluetooth A2DP with another phone, before and after an Android Auto session: plays, skips and shows its title
   as before.
10. If the phone does not start on step 3: `echo 'media.playkey 85' > /fs/tmpfs/aa_audio`, `slay aad`, repeat. If
   the row stays grey: check that `aad.log` has `player: available` and note whether the MME log names the slot
   `/dev/aad/player` and the plugin `androidauto`.
11. Android Auto playing as the source, `slay aad` (it is started again): `iom_dbg.txt` has `player poller: device
   gone, thread ends`, `player stop: device does not answer, stopped anyway` and after it the stop's `acmd
   cmd=4007` and `dspabort`; the row goes grey, the new `aad.log` has `iom create trackplayer` and the Android
   Auto screen comes back, the row can be chosen again and music from the phone selects the source again. If not:
   `pidin`, `iom_dbg.txt`, `sloginfo`.

## Car test: native source, selected by the phone

Same logs. The HMI lines are in `/tmp/aa-hmi.log`, prefixed `source:`.

1. Radio playing, any screen but the radio's own, phone connected and silent. Start music on the phone (or in the
   Android Auto screen): `aad.log` `source: the phone plays, asking the MMI for the Android Auto source`, HMI `SRC 1`
   and `source: the phone plays: source <n> -> 12, audio focus media false tuner true`, `aad.log` `source: the MMI selects Android Auto`, then `player: play` and
   `source: Android Auto plays <ms> ms after the MMI's answer`. The radio stops, the music plays, the screen stays.
2. Pause on the phone: after about 1.5 s `source: the phone released the media focus, the MMI may go back to the
   source before`, HMI `SRC 0` and `source: source 12 ends, the tuner gets the audio back`; the radio plays again.
   If the phone's player keeps the focus while paused there is no release and the source stays, paused.
3. The same from SD or Jukebox instead of the radio: `audio focus media true tuner false`, and on the release
   `source: source 12 ends, back to source <n>`, the SD track continues.
4. Phone music playing by the phone's choice, unplug: `player: gone`, HMI `source: source 12 lost its media` and the
   line of step 2 or 3; the source before plays.
5. Select Android Auto in the source list by hand, pause on the phone: `source: the phone released the media focus,
   source 12 stays`.
6. Phone music playing by the phone's choice, press RADIO: radio, the phone pauses, HMI `source: media lost the
   audio focus, source 12 is no longer the phone's choice`. Start music on the phone again: step 1 again.
7. Connect a phone that is already playing: the source is selected as in step 1 once the row exists (`source: the
   phone plays, Android Auto source not loaded yet` may come first).
8. Android Auto switched off in the MMI (`aa_off`): HMI `Android Auto is switched off, SRC 1 ignored`, `aad.log`
   at once `source: the MMI does not select Android Auto, the phone loses the media focus`, the phone stops. Only
   an HMI that does not answer or an MME that does not play gets the limit: 30 s after the request `source:
   backstop, the MMI did not answer in 30000 ms, the phone loses the media focus` (or `did not make the player
   play`).
9. Start the car with the phone connected and music playing on it, so the request comes while the unit still starts
   (`slog` `CPU: 100 %`): HMI `source: the phone plays: source <n> -> 12`, `source: the tuner keeps the audio until
   source 12 is ready to play`; the radio goes on for up to 12 s; then `source: source 12 is ready to play, media
   takes the audio` (or `is not ready after 15 s`), `source: media takes the audio (SM event 1084)`, `source: media
   has the audio focus, source 12 gets its connection`, a short gap for the audio connection
   (`AM STOP <tuner>`, `AM START 20`) and `aad.log`
   `player: opened by pid <io-media>`, `pcm: pid <n> reads the phone's media audio`, `player: play` and `source:
   Android Auto plays <ms> ms after the MMI's answer` with up to 15000 ms or so; the music plays. Card
   `0c62558b9c` gave up after 8 s here and the radio came back.
10. The same after a restart of the unit (`slog` `mmelauncher starting` near 54 s, `MME started successfully` near
   92 s). `aad.log` `hold: Android Auto held back until MME asks for the player (media system not up)` and no `connected to 127.0.0.1:37005`: the phone does not show Android Auto, the MMI has no Android
   Auto screen and the radio plays. Near 103 to 143 s `player: pid <mme-becker> asks for the player for the first
   time, session 0`, `hold: MME asks for the player after <ms> ms, Android Auto starts`, then the session as on a
   running unit: `player: available`, `player: opened by pid <mme-becker>` within 2 s or so, and music started on
   the phone selects the source within seconds (step 1; `source: the phone plays, Android Auto source not loaded
   yet` may come first). Without MME: `hold: backstop, MME did not ask for the player in 180000 ms, Android Auto
   starts without it`. Ignition off and on again shortly after, and unplugging and plugging the phone on a running unit:
   no `hold:` line, Android Auto at once. `slay aad` on a running unit: the hold ends within 2 s. After a few hours
   parked: note the `hold:` lines and the `sloginfo` clock (see Power stages). Cards before this one started the
   session near 30 s and the phone played unheard until the source came (`0c62558b9c`: 103 to 146 s).
   Card `fd8d5020a8` after the flash, the unit left in media with Bluetooth as the media source: `hold:` at 23 s,
   MME asks after 33858 ms (57.5 s), `SRC 1` at 65.0 s, `player: play` at 76.6 s. The media application restored
   the Bluetooth source at 50.5 s (the tuner connection stopped at 41.2 s), so nothing was heard until 76.6 s; that
   is the stock media last mode, not the hold. Of the 11.6 s from `SRC 1` to play, 6.3 s is the HMI and
   MMI3GApplication activating source 12 and 5.3 s MME and io-media starting the track, at 83-98 % CPU. Short MED,
   TUN and MED held 0.8 s worked as in step 9 and "Keys" (`out/mmi/car-native9`).
11. Android Auto shown over a stock media screen (Bluetooth or another media source active, MED LED on), music
   started on the phone: HMI `source: the phone plays: source <n> -> 12`; the Android Auto picture stays (`aad.log`
   has no `display stock` and the HMI no `state machine: Android Auto left`). BACK then shows the Android Auto
   media screen of the stock application. The same when the phone gives the source back (`source 12 ends, back to
   source <n>`). Card `7ed209376d` jumped to the stock media view.

## Car test: native source, cluster and status line

1. Android Auto music playing, cluster on the audio page: first line the track title with the progress bar beside
   it, moving, second line the artist with the stock category symbol (nothing in `/tmp/aa-hmi.log`; the HMI trace has `CombiProgressBar#updateValue() - bar shown: true`). The same with the Android Auto screen and with a stock screen on the MMI. Note what the symbol
   looks like and whether a long title is cut short beside the bar.
2. Skip on the steering wheel: title, artist and bar follow within a second or two.
3. Before the first title arrives, or with a player that sends none: first line "Android Auto", no second line.
4. Cluster on the navigation page with Android Auto music: the stock page with the media header (190020), title in
   the header; with the radio as the source the stock radio header.
5. Roll the cluster wheel on the audio page: HMI `cluster media list shown`, `cluster list: media browser`, the
   phone's browse tree; choosing an entry plays it. With a phone without browser: `cluster list: skip list`,
   previous/next.
   Top line of the page: the track title (HMI `cluster list header '<title>' (Android Auto)`), empty before the
   first title; line under it "Android Auto" or the browser folder. With Bluetooth as the source: the Bluetooth
   track title on top (`... (Bluetooth)`, never a left-over "Telephone") and "Bluetooth" under it. Card
   `fd8d5020a8`: the track title on top as described.
6. Switch to SD or Jukebox with the audio page open: the bar goes, title and folder line are the stock ones (the
   folder line shows the folder again after the next track change at the latest). Bluetooth: title only, no bar.
7. MMI status line (top of any screen): the Android Auto icon and the track title.

## Car test: native source, last mode

Logs: `/tmp/aa-hmi.log`, `/tmp/aad.log`, `sloginfo`.

1. Restart with the phone. Android Auto music playing with media as the application (MED lit), then restart the
   unit (relay or flash) with the phone connected. `sloginfo`: `[SourceController.getLastModeSource]
   Lastmode-Source = 12`. HMI at the start of the media application: `source: Android Auto is the last source, the
   media application waits for its media`; no other source is restored (no `source 11 -> 12` later). After aad's
   `hold: MME asks for the player ...`: `sloginfo` `[MS Android Auto] startup loading wait-time canceled`, HMI
   `source: Android Auto is the last source, its startup wait is over with media loaded`, then `player: play` in
   `aad.log` without waiting for the phone; a later `SRC 1` is answered `source: the phone plays, Android Auto is
   the source already`. The Android Auto picture stays in front. Note the seconds from `hold: MME asks` to `player:
   play` (card `fd8d5020a8`, Bluetooth restored first: 19.3 s, of which 5.4 s waiting for the phone's `SRC 1`).
2. Restart without the phone, same state before. HMI `... waits for its media`; 8 s after MME's first media lists
   `sloginfo` `[MS Android Auto] startup loading wait-time exceeded`, HMI `... its startup wait is over with media
   not loaded, it stays the source`. Nothing plays and no other source is activated (no `source 12 ends` line), as
   with AMI as the last source and no device; note what the media screen and the source list show. Picking
   another source by hand works and stores it. Without picking one, plug the phone in, any time later: `sloginfo`
   `[MS Android Auto] change to device (d0)`, HMI `source: Android Auto is the last source and has its media now`,
   `player: play`, the music starts by itself with the Android Auto picture in front; no `source <n> -> 12` line.
3. Android Auto playing, press TUN (radio), restart with the phone: the radio plays, `Lastmode-Source = 12`, no
   takeover when the mediastore comes; the phone starting to play takes the audio (`source: the phone plays: source
   12 -> 12, audio focus media false tuner true`). The same without the phone, then MED: the media screen with the
   Android Auto source and no media, silent, as in step 2.
4. Android Auto playing, pick SD in the source list, restart with the phone: `Lastmode-Source = 5`, SD after the
   restart, Android Auto only when the phone plays.
5. Android Auto playing, unplug: `source: source 12 lost its media`, `... back to source <n>, Android Auto stays the
   last source`, that source plays (if the phone had taken the audio from the radio: `... the tuner gets the audio
   back`). Plug in again after more than 3 minutes without touching the MMI: `... has its media again, selecting
   it`, back on Android Auto (after the radio: when the phone plays). Unplug, pick another source by hand, plug in:
   no switch.
6. Ignition off and on with the phone left connected, and the same after a few hours parked: Android Auto plays
   again without another source in between; note which of the lines above appear (a running HMI covers and
   selects, a restarted one restores and waits).

## Car test: start with the phone, hold until the unit has started

Logs: `/tmp/aad.log`, `/tmp/aa-hmi.log`, `sloginfo`. Compare with `out/mmi/car-boot2` (session from 38 s, source
ready at 108 s).

1. Android Auto music playing, media the application, phone left connected; ignition off, lock the car, wait
   until the unit is off, start again. Do not press anything. `aad.log`: `hold: Android Auto held back until the
   unit has started (package START_RECLAIM runs)` near 38 s, no `connected to 127.0.0.1:37005` until `hold: the
   unit has started after <ms> ms`, which comes with `sloginfo` `controlPackages: Package START_RECLAIM running`
   (59 s without a session). Then `hold: MME asks ...` or no MME line, the session, `player: play` and the music
   within about 10 s of the session's start. Note the times of `START_RECLAIM running`, `AM START 20`, `SESSION
   1`, `[MC audio stream] playback state is s1` and `player: play`.
2. The same with the radio as the last application: the radio plays from its usual time, Android Auto comes after
   `the unit has started`, and the phone starting to play takes the audio.
3. Running unit: unplug and plug the phone, and `slay aad`: no `hold: ... the unit has started` lines, Android
   Auto at once.

## Car test: native source, keys, mute and prompts

1. Android Auto shown, its music playing, next and previous on the MMI and on the wheel: `aa-hmi.log` `key 14 P
   shown`, `aad.log` `player: next` (not `key P 14`), the track changes with the flush of step 4 of "native rework".
2. Android Auto shown with the radio as the source (phone silent): next and previous change the station; the phone
   is not touched.
3. Keys: "NAV, MED and TUN during a session" below.
4. Volume knob press with Android Auto music: `player: pause`, silence; press again: `player: play`, music.
5. Assistant (top-right key or push-to-talk) with Android Auto music: `AM R 113`, `player: pause`, the Assistant is
   heard and hears; afterwards `player: play` and the music continues. A navigation prompt lowers the music and
   does not pause it.
6. Left roller on the cluster's audio page: the stock menu steps; on a media list page `cluster media list shown`
   and `cluster list: ...`.
7. Radio playing, session without phone music, Maps guiding: prompts over the radio as before (`focus speech conn
   117`), nothing selects Android Auto.

## Car test: native source and Bluetooth audio

Phone A on USB with Android Auto and paired for Bluetooth audio; phone B, if there is one, paired for Bluetooth
audio only. `aad.log`'s `pcm:` lines tell when io-media reads Android Auto's audio.

1. No session, Bluetooth audio from A: plays, skips and shows its title as on the stock firmware; `iom_dbg.txt` has
   `flush req reason=next` on a skip.
2. Start the session with A while its Bluetooth audio plays: the music moves to Android Auto: `aad.log` `source:
   the phone plays, asking the MMI for the Android Auto source`, HMI `source: the phone plays: source 11 -> 12`,
   `aad.log` `pcm: pid <io-media> reads the phone's media audio`. No gap longer than the source change, no doubled
   audio.
3. Pause on the phone: HMI `source: the phone released the media focus, the source before is Bluetooth audio,
   source 12 stays`; it stays paused. Play: it continues.
4. In the source list pick Bluetooth during the session: within a few seconds the source is Android Auto again
   (`source 11 -> 12`) and the music plays; no loop of source changes in `aa-hmi.log`.
5. Unplug A while Android Auto plays and the source before was Bluetooth: `source: source 12 ends, back to source
   11, Android Auto stays the last source`, the music continues over Bluetooth (`aad.log` `pcm: reader closed after <n> reads`).
6. Phone B playing over Bluetooth as the source, A connected with Android Auto and silent: B keeps playing. Start
   music on A: source 12, B's player is paused by the stock source change. Pick Bluetooth again: B plays, A
   pauses (`player: stop`).
7. Change between Bluetooth and Android Auto with the cluster on the audio page: the progress bar and the artist
   line are there only for Android Auto, the title is the active source's.
8. Cluster on the media list with Bluetooth as the source (previous/next list), then start Android Auto music:
   the list becomes the phone's browser, or stays previous/next without one. Change to SD: `cluster list: the
   source has its own, screen <id>` and the stock track list. End the session with the list up: no empty page
   stays.
9. A call on A over Bluetooth hands-free while Android Auto music plays: `player: pause`, the call, then
   `player: play`.

## Car test: NAV, MED and TUN during a session

`/tmp/aa-hmi.log` has every key as `key <code> P|R [shown]`; `aad.log` has `key P <code> ...` for the ones sent to
the phone.

1. Session running, radio screen up, radio playing. NAV, short: on release HMI `key 5: Android Auto's key, Android
   Auto comes to the front`, `state machine: Android Auto entered`; Android Auto appears with the phone's navigation, the stock map is not shown, TUN stays lit and
   the radio plays. NAV again: `key 5: Android Auto's key`, the phone gets NAVIGATION again.
2. MED from the radio screen and from Android Auto's map, with the radio as the playing source: Android Auto with
   the phone's media app; the stock media screen does not appear. HMI `key 2: the Android Auto source gets the
   audio`, `source: MED pressed: source <n> -> 12, audio focus media false tuner true`, `source: the tuner keeps
   the audio until source 12 is ready to play`, a few seconds later `source: source 12 plays, media takes the
   audio`, `source: media takes the audio (SM event 1084)` and `source: media has the audio focus, source 12 gets
   its connection`; `aad.log` `player: play`; the radio stops, the phone's music plays and MED is lit instead of
   TUN. Pause on the phone: `source: the phone released the media focus, source 12 stays`.
3. MED with Android Auto music as the source: the phone's media app, `source: MED pressed, Android Auto is the
   source already`, nothing else changes (paused stays paused). With SD as the source: `source: MED pressed: source
   <n> -> 12, audio focus media true tuner false`, Android Auto plays instead of SD. NAV never changes the source.
4. TUN with Android Auto shown over the radio and the radio playing (step 1): `state machine: Android Auto left`,
   the radio screen as TUN opens it from any application. TUN again: the radio's own TUN action, as stock.
5. TEL with Android Auto shown: the phone application's screen. NAV: Android Auto over it. TEL again: the phone
   screen. TUN from there: the radio. The same for NAME, INFO and CAR once each. SET: the setup of the application
   under Android Auto.
6. Android Auto music playing by MED or by the phone's choice, Android Auto shown over the radio (MED lit), TUN:
   `state machine: Android Auto left`, the radio screen and the radio's audio, TUN lit (the radio's stock entry:
   `AM STOP 20`, `AM START <n>`), HMI `source: media lost the audio focus, ...` when the phone had chosen;
   `aad.log` `player: pause`. MED: Android Auto's media app, and the music comes back only when the phone plays
   again: press play there, `aad.log` `source: the phone plays, asking the MMI for the Android Auto source`, HMI
   `source: the phone plays: source 12 -> 12, audio focus media false tuner true`, `aad.log` `player: play`, the
   music plays and the radio is silent. Card `7ed209376d` did not ask (no `source:` line, `player: clock running`
   and `clock stopped` in turns, radio audible), and `slog` had `[MS Android Auto] device playback state is s3`,
   `pause playing as no audio is available`, `s5` in turns up to 25 times a second; after two minutes of that
   io-media hung. Neither may appear now; if the phone plays while MME holds a pause, `aad.log` has `player: phone
   plays while MME holds the pause, state kept` once.
7. The radio screen in front, radio playing, session running. Start music on the phone: when the audio moves
   (`source: media takes the audio (SM event 1084)`) Android Auto comes to the front (`state machine: Android Auto
   entered`), MED lit. BACK or the phone's exit while it plays (`leaving Android Auto (SM event 1081)`): the stock
   media screen of the Android Auto source, never the radio screen under foreign audio. Unplug there: the radio
   screen and the radio's audio (`source: the tuner takes the audio (SM event 1085)`).
8. Bottom-left soft key (10) with Android Auto shown: nothing (no `K P 10` in `aad.log`, no screen change).
9. MED held during a session, Android Auto shown over the radio: after 0.8 s, still holding, HMI `key 2 held for
   800 ms: the stock key`, `state machine: Android Auto left` and the stock media view, where the Jukebox or
   another source can be picked; no `K P 2` in `aad.log`. A short MED still opens Android Auto's media app (on
   release) from there. Card `1763361414` closed Android Auto at 0.8 s and waited for the release, which the screen
   change swallowed, so the radio stayed in front.
10. NAV held during a session, Android Auto shown: after 0.8 s, still holding, HMI `key 5 held for 800 ms: the
   stock key` and the stock navigation; no `K P 5` in `aad.log`. A short NAV from the stock navigation shows
   Android Auto's again.
11. No session (unplugged, or Android Auto off in SETUP): NAV, MED and TUN are the stock keys, at once (nothing is
   held back).
12. Stock navigation in front, radio playing, music started on the phone: the map stays, the phone's music replaces
   the radio, NAV stays lit (`FrameworkActionProxy.activeAudio(2)` in the HMI trace). The phone gives the source
   back: the radio again, the map stays.

MED and NAV held for 0.8 s are the way to the stock media screen and the stock navigation during a session. In the
other "native source" tests, where a step says to select the Android Auto row, to open the media screen or to pick
SD or Jukebox during a session, hold MED for it.

## Car test: native source, session end, mute, source list rows

Logs: `/tmp/aa-hmi.log`, `/tmp/aad.log`, `sloginfo`. For a start that takes long, pull `sloginfo` twice, near 150 s
and near 300 s after the start: the buffer holds about 200 s and `out/mmi/car-native10` lost 0 to 158 s.

1. Radio playing, session running, short MED (Android Auto gets the audio, MED lit), then unplug: HMI `source:
   source 12 lost its media`, `source: source 12 ends, the tuner gets the audio back`, `source: the tuner
   takes the audio (SM event 1085)`, `session over, leaving Android Auto (SM event 1082)`, `state machine: Android
   Auto left`; the radio screen, the radio's audio, TUN lit, the cluster on the radio. Card `08045d807a` went to the media source before instead (`back to source 11`): radio screen, Bluetooth
   in the cluster, silence. The same with the stock navigation under Android Auto: the radio plays, the map is in
   front and NAV is lit.
2. A media source playing (MED lit, stock media screen under Android Auto), the phone starts to play, unplug: `...
   back to source <n>, Android Auto stays the last source`, that source plays. With Bluetooth as the source before
   and no phone connected over Bluetooth: the next source with media, never the Bluetooth row.
3. Android Auto music playing, press the volume knob (mute), wait 20 s, press again: `aad.log` has one `player:
   pause` and, after the second press, one `player: play`; no `player: stop` and no second `player: play` in
   between. `sloginfo`: `[MC audio stream] audio suspended again, Android Auto is paused already` for each
   `pauseConnection( 20 )` after the first. Card `08045d807a`: three plays, two stops and four pauses in 10 s.
4. Media > Source list with no phone over Bluetooth: the Bluetooth row is grey with the text the AMI row has
   without a device and cannot be chosen. Connect a phone with media audio: within about 2 s `a2dp_dbg.txt`
   `slot 1`, `sloginfo` `[MS Bluetooth] received media list update`, the row is the phone's and plays when chosen.
   With Bluetooth playing as the active source turn Bluetooth off on the phone: `connstate 0 -1 0`, within 2 s
   `slot 0`, MME ejects the mediastore, the music stops, the screen is the one Bluetooth has as the last source
   after a start without the phone (note what it shows), the row is grey, Bluetooth stays the source. Turn
   Bluetooth on again without touching the unit: `slot 1`, `[MS Bluetooth] change to device (d0)`, it plays again
   with title and progress. Start the unit with Bluetooth as the last source and the phone's Bluetooth off, then
   turn it on: the same.
5. The same list without an Android Auto session: an Android Auto row, grey, with the no-device text, not
   selectable. Start a session: the row is the phone's and can be chosen. End it: grey again. With Android Auto as
   the silent last source after a start without the phone (last mode step 2) its grey row is the marked one.
6. Trail for a hang: `touch /HBpersistence/aa_trail`, restart the unit, drive the case. After a hang and the reset
   `/HBpersistence/aad_trail.log` and `/HBpersistence/aa-hmi_trail.log` (and `.old` of each) hold the lines up to
   the hang. `rm /HBpersistence/aa_trail /HBpersistence/aad_trail.* /HBpersistence/aa-hmi_trail.*` afterwards.
   Card `08045d807a` hung the whole unit at the second unplug of a run (navigation active on the phone, the audio
   taken from the radio by the phone) and left nothing behind.
7. The hang itself, with the trail on (step 6) and the SD card writable (`mount -uw /mnt/sdcard10t12` after every
   start; the stall recorder always runs, `aad.log` `stall: watching at priority 40 ...`): radio playing, session
   running, music and a route guidance on the phone (turn arrow in the cluster), unplug; plug in again after 30 s,
   a few rounds; also a next-track key about half a second before the unplug. If the unit hangs, leave it for a
   minute before the reset, then read `aalog/stall.log` and `aalog/adblink.log` on the card (stall recorder below),
   the two trails and `ls -la /HBpersistence/core` (the firmware's `dumper` writes there: a core of the time of the
   hang names a process that died).
8. The same end of a session without touching the cable: `(sleep 2; slay adblink) &` from the relay shell. `aad`
   loses its connection as on an unplug (`connection closed`, `player: gone`, HMI `SESSION 0`), `PSSBSSProcess.sh`
   starts adblink again after 5 s and the session comes back. With guidance running on the phone this is the case
   of step 7 at the desk, as often as needed.
9. What a busy thread just above adblink looks like, and a check of the recorder: a loop that ends by itself at
   priority 13 for 20 s (`on -p 13 ksh -c 'while [ $SECONDS -lt 20 ]; do :; done'`; `on` and its `-p` on the unit
   are not checked). Expected: the HMI stands, the relay does not answer, USB is slow, all back after 20 s;
   `aalog/stall.log` on the card has `stall record 1 at <s> s: threads at priority 11 got no CPU for 4<nnn> ms`
   with the `ksh` at priority 13 first under `most of it`, and `aad.log` the same head and `stall over after <ms>
   ms`.
10. Handover from the radio: radio playing, session running, music started on the phone (or short MED). HMI `source:
   the tuner keeps the audio until source 12 is ready to play`, `source 12 is ready to play, it starts while the
   tuner keeps the audio`; `aad.log` `player: play`, `player: play before the media connection, the phone's audio
   focus waits for it`, `player: io-media reads, asking the MMI for the media connection`; HMI `source 12 plays,
   media takes the audio`, then `AM STOP <tuner>`, `AM START 20` and `aad.log` `source: the media connection is up
   (AM START 20)`, `player: the media connection is up, the phone gets the audio focus`, HMI `source: source 12 has
   its audio connection, the handover is over`. The radio plays
   until the switch; the silence is the switch of the two connections only (about 1 s; card `08045d807a`: 2.8 s
   from `AM STOP 12` to the first read in `out/mmi/car-native11`). The same with the phone paused and MED: the
   track starts from where it was paused, nothing of it lost.
11. Unplug while the Android Auto stream is still opening: session running, unplug, plug in again, and as soon as
   `/tmp/adblink.log` has `adb: stream <n> (tcp:5277) opening` with no Android Auto on the phone's screen yet
   (within 20 s), unplug again. Expected right after `bulk in failed: 19`: `adb: stream <n> (tcp:5277) closed`,
   `usb: <n> transfers`, `session ended`, `usb remove`; `aad.log` `connection closed` and `session ended, video
   bytes <n>`; the HMI keeps answering. Repeat it a few times without restarting the unit: the hang came on a
   later session than the first.

## Open

1. Route 2 (AOA).
2. Car data on the car: the checks listed under "Car data".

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
- io-usb locks an attach per reported interface between callback clients, not per device ("Two drivers on one
  phone"): a driver that holds the phone's MTP interface does not keep another from the control pipe or from another
  interface.
- Plan, if io-fs-media turns out to attach the accessory interface: add `ignore=18d12d00 ignore=18d12d01` (AOA
  accessory, accessory+ADB) to the PFS rule.

## Video

### Decode hardware

- `etc/NvDspCodecs.elf` is TI C64x code (`videoC6x.c`, `IS_H264_BP_Dec_C64x`, `IS_H264_MP_Dec_C64x`):
  Ittiam H.264 Baseline and Main decoders, plus MPEG-2/4, DivX, WMV. It runs on the **DM642 DSP**,
  loaded by `NvElfLoader -f /etc/NvDspCodecs.elf`, with `devg-NVTS` as its resource manager.
- `etc/videoctrl-Audi3G.cfg`: DM642 output → NVIDIA VCAP input 1 → display. VCAP input 0 is the ADV7180
  (rear-seat entertainment, camera A/B composite inputs).
- GPU: NVIDIA PCI `10de:0187`, `devg-nv.so`. Display 3 is 800×480 ARGB8888 at 60 Hz (`etc/system/config/display.conf`).
  It does not decode video: H.264 is software on the DSP.
- The DSP is a C64x, not a C64x+ (the image's BIOS configuration: CPU clock 500000 kHz, 1 ms timer period 62500 =
  500 MHz / 8 / 1000; 500 MHz is the slowest DM642 grade, 600 and 720 exist). Car, card 1126: about 22 ms per
  800x480 picture whatever its size (`dsp:` decoding 67 % at 30 pictures a second, 28 % at 12), so about 45 pictures
  a second at most: 11 million cycles per picture, 7400 per macroblock. Published figures: TI's table for the 600 MHz
  DM642 has Baseline decode of VGA at 30 fps at 30 % (5000 cycles per macroblock, videophone streams) and Main at D1
  up to 4 Mbit/s at 83 % (12300); TI's Baseline decoder for the C64x+ takes 336 MHz for D1 at 30 fps (8300); a
  decoder ported from the reference code reaches 25 fps at D1. Scaled to 800x480 on 500 MHz that is 15-37 ms per
  picture. The measured time is what the chip offers, not a slow mode. Not readable from the image: the L2 cache mode
  (CCFG) and the SDRAM timing, hence `aa_dspregs`.
- Limits seen in `io-media-nvidia`: *"Baseline profile H.264 bitstreams exceeding level 3 are not supported"*,
  plus "not supported" messages for Main/High/Extended. The DSP image has an MP decoder anyway; which path rejects what is open.
  `NvDspCodecs.elf` asserts `width < 720` in `NvMixer_Video.c`, which may or may not apply to the main video path.
  Android Auto's smallest mode is 800×480 Baseline, normally level 3.1. If needed, rewrite `level_idc` in the SPS to 30.

### io-media

- `io-media-nvidia -S -c /etc/iom.cfg` is QNX io-media (MMF). Plugin dir `/lib/dll/mmedia` (`mp4_parser.so`, `wma9_*`;
  GCC 2.95 C++ ABI). Client library `libmmedia.so.1` (`MmCreateGraph`, `MmAttachChannels`, ...).
- Graph types on the car (`/dev/io-media/graphs`): `trackplayer`, `dvdtrackplayer`, `dvdnavigator`, `cdtrackplayer`,
  `a2dp_player`, `mixer`, `mediafs_2wire`, `trackcopier`. `nv_trackplayer`, `nv_discplayer` and `nv_mixer` are modules
  (`/dev/io-media/modules`), not graph types.
- Input schemes in `io-media-nvidia`: `file:`, `cdda:`, `dxt:`, `mixer:`, `wms:`. No HTTP client.
- The `trackplayer` graph (module `nv_trackplayer`, funcs at `0x829bae4`) picks the demuxer by extension (table at
  `0x82c5000`): `.264` type 38 → `demux_raw` → `nv_vqueue` with fourcc `H264`; `.mp4`/`.m4v` type 27 and `.3gp`, `.mov` →
  `demux_mp4` (avcC); `.ts`/`.trp`/`.m2t` type 15 → `CNvTransportParser`, whose video is hard-wired to `MPEG`
  (`nv_ts_set_fourcc` `0x80e9760`) and audio to `0xbd`/`0xc0`: H.264 in MPEG-TS goes to the MPEG-2 decoder. `.mpg`/`.vob`
  → `demux_mpgps`; `.m2v`/`.mpv` type 12 → raw MPEG-2.
- Every DSP video decoder opens through `nv_codec_open` (`0x80d3ba0`), which refuses width > 720 or height > 576
  (`*** Unsupported video resolution`, `0x8000000a`); the width/height literals are at `0x80d3c4a`/`0x80d3c4c`
  (file offsets `0x93c4a`/`0x93c4c`). 800×480 never reaches the DSP. `h264dec_configure` (`0x80d55a0`) accepts
  Baseline (`profile_idc` 66 or `constraint_set0`) up to `level_idc` 39 (level 1b only with `constraint_set3`),
  rejects Main and up.
- Timing: the H.264 decoder (`h264dec_set_time` `0x80d5500`) sends a sample with `valid=1` and its 90 kHz time
  when the sample's 64-bit time at `+0x14` is not `0x8000000000000000`. Samples are `CBuffer`s
  (`cbuffers.cc`: vtable AddRef/Release, data `+4`, `pos` `+0xc`, `len` `+0x10`, time `+0x14`); the decoder's push
  (`0x80e1280`) AddRefs and queues the pointer, or returns `0x80000012` when its queue is full. `demux_raw` hands
  over 2 KB file blocks (`CDisc`) with no time, so the DSP took a raw `.264` with no pacing; `demux_mp4` hands over one
  access unit per sample with its time and plays in real time.
- `nvaudio_on_ptm` (`0x80549a0`) ends a track when `duration - position` drops below 250 ms; with duration 0 the
  difference goes negative at the first clock notification (about 0.4 s) and the track stops (input EOF event).
- Video in `trackplayer` (on `main`, card 1115): `nv_track_prepare` calls `nv_video_prepare`
  (`src/io-media-nvidia/nv_file_video.cc`) for `.264` (type 38) and `.mp4` (type 27; an `.mp4` with audio or without
  video falls back to the audio player). `CFileVideo` is the missing `INvmFileVideo`, set as `graph->video`: the stock
  demux slot (`0x8105880`…, callback slots put video 2, audio 3, started 4, closed 5, error 6), an `NvAvSync` clock
  (`0x8179f40`) and the video decoder holder (`0x80de7a0`…; `configure` `0x80dea00` creates the decoder by fourcc,
  `CMedia::push` through `0x80de980`, end of stream `0x80de940`). The decoder's callback is need-data 2 (kicks the
  demux and broadcasts the EOF drain condition variable so `VidDemuxCb::Closed()` waits on decoder completions rather
  than polling with `delay(10)`), error 3, end 4. Late-frame errors (`0x8000001f`) are only counted. `nv_codec_open` now allows 800×576.
  Log lines `vid ...` go to `/fs/tmpfs/iom_dbg.txt`. `/fs/tmpfs/aa_vrate` (500-4000, per mille) scales the clock rate
  at the next configure, for live latency tuning. For `.264` the player splits the 2 KB blocks into access units
  (a new one at AUD/SEI/SPS/PPS or a slice with `first_mb_in_slice` 0 after a picture, or at a filler NAL, which is
  dropped) and pushes each as its own sample with a time: from aad's timestamp SEI (phone time, anchored to the play
  clock plus `/fs/tmpfs/aa_vlat` ms, default 100), else frame count / SPS frame rate (30 if absent). The play clock
is the AVSync object's media time (`clock->Time()`, vtable slot 6), not the SH4's time since play: on card 1118 the
DSP clock (video-mastered, pausing while no frame is decoded) ran 40 s behind the SH4 after a few minutes and the
delay grew without bound. Switches in `/fs/tmpfs`, read when the graph starts:

| File | Default | Meaning |
|---|---|---|
| `aa_vclock` | 3 | 0 SH4 time since play (card 1118), 1 the AVSync object's `Time()` (1.4 s ahead of the DSP on card 1120), 2 last PTM callback + up to 200 ms, 3 the DSP's AVSync Current Time from aad |
| `aa_vdrop` | 0 | when a picture is more than `aa_vskip` ms ahead of the clock plus latency (decoder backlog), drop pictures up to the next IDR and ask aad for one (`/fs/tmpfs/aa_want_idr`) |
| `aa_vskip` | 300 | backlog in ms that starts a skip |
| `aa_vskipmax` | 2000 | ms to wait for an IDR before carrying on with the next picture |
| `aa_vgap` | 200 | a gap in the phone's timestamps longer than this (static screen) re-anchors instead of adding delay |
| `aa_vpull` | 1 | pull a lead above the target back by half per picture; with the low-water fix and the feed's fresh first IDR this removed the session-start variation (car, card 1121: "latency quite good") |
| `aa_vlat` | 50 | target lead in ms (−5000…2000); a negative lead presents pictures as decoded |
| `aa_vclock` 3 | | AVSync Current Time as dspwatch shows it, published by aad in `/dev/shmem/aa_avclock` |
| `aa_vweave` | 1 | `1` or no file: source 1 (Android Auto) captures render as whole frames (weave, all 480 lines) instead of bob fields; `0` bob. Read about once a second. Car, card 1123: weave looks better than bob, capture healthy (sent ~150 per 5 s, drop 0, minfree 2). The DSP queued H264BP pictures bottom field first, so every capture paired the end of one picture with the start of the next and weave combed on motion; `patches.txt` sets top field first (`807b172c`, `807b1bd0`). Car 2026-12-15: sharp, no combing |
| `aa_vpoll` | 1 | `1` or no file: after a source 1 frame the capture worker goes back into the VIP read after 1 ms instead of 22 ms, for at most four empty 10 ms reads; `0` the stock loop. Read about once a second |
| `aa_vone` | 1 | `1` or no file: with weave, one render per captured frame instead of two with the same picture; `0` two renders (unless `aa_vfield` is 1). See "Latency: key to screen" |
| `aa_vfield` | 0 | `1`: `aa_vone`, and a picture is also handed on after its first field; `0` or no file: whole frames only. See "Latency: key to screen" |
| `aa_vtrace` | absent | a number: per-picture push and capture lines for that many events, with aad's decoder state lines. See "Latency: key to screen" |
| `aa_vaud` | 0 | `1`: every pushed picture ends with an access unit delimiter (probe for the decoder holding the last picture). Read when the graph starts |
| `aa_vfshift` | 0 | with weave, the VIP-to-NV12 copy takes the bottom field this many field lines later (negative: the top field), −3…3, for a field order or offset that combs. Car, card 1123: 0 is best, ±1 and 3 worse |
| `aa_vcap800` | 1 (since card 1124) | `0` (or an empty file): 720 as stock; `1`: the VIP captures source 1 at the decoder's width up to 800 instead of 720; `2` also takes a reported 720-799 as 800. Read at each video mode (each aad start) and capture setup (see 800 columns) |
| `aa_vbuf` | 0 | if set, stop pushing while the H264BP task's bitstream backlog (`inBufRemaining`, published by aad) is above this many bytes; io-media then stops reading the feed, and aad with `-J 150 -F` holds its reader and cycles video focus for a fresh IDR. On busy screens H264BP decodes a little below 30 fps; with 40000 the backlog stayed under ~25 KB on the car instead of growing past 120 KB, but screen changes froze the picture for seconds while the reader waited for an IDR, so it is off by default |
| `aa_vleadmax` | 60 | re-anchor when five pictures in a row lead their target by more than this many ms (an anchor taken on a late picture otherwise keeps the excess for the whole session; 0 off) |
| `aa_vlatemax` | 1000 | re-anchor when a picture falls more than this many ms behind its target lead (the video-mastered AVSync clock stands still while no picture is shown and can jump afterwards; 0 off) |
| `aa_vnots` | 0 | 1: send live pictures without a time (`valid=0`), so the DSP presents them as decoded |
| `aa_vqueue` | 0 | if set, keep at most this many ms of pictures queued in the DSP beyond the last shown one (aad's `last video PTS`); the demux waits, which backs up into aad's feed |

aad: `-Y <ms>` (default 0, off; two car runs with 150 lost the phone's USB link a few minutes in, cause unclear) holds the phone's video acks while io-media's reader is that far behind the live edge
(TCP sessions; at most 1 s), so the phone throttles and skips frames itself instead of a backlog building up;
`-Q <ms>` (default 0, off) stops forwarding video for that long once, `-q` s (default 10) after the session starts, and on every
`touch /fs/tmpfs/aa_pause`, then asks for an IDR and drops pictures until it arrives (a drain test for the DSP's
queues), `-K <s>` restarts the graph once that many seconds after it first starts, and `touch /fs/tmpfs/aa_restart` does it
any time; the DSP keeps whatever delay the pictures of a graph pick up (see "DSP latency"), and a new reader that
would start behind the live edge gets SPS/PPS only and waits for a fresh IDR (`-J`, focus cycle), so the first
picture io-media sends is current. `-U` appends an access unit delimiter to every picture, so io-media's splitter closes the access unit at once
instead of waiting for the next start code or the `-P` filler, `-V` logs every video message (`vau <size> B ts <phone ms> delay <ms over the session minimum>`; key and knob events
are logged as `key ...`), `-k <hmi>=<aa>,...` maps HMI key codes (below 32) to Android Auto key codes, 0 for none (defaults: 17 ENTER, 15 BACK, 9 HOME, 11 play/pause, 10 left, 12 right, 16 play/pause, 5 NAVIGATION, 2 MEDIA, 18 and 21 voice, 13/14 prev/next), `-H <code>` is `-k 9=<code>` (3 HOME opens the launcher and toggles back; 2 MENU, or the car keys 65537 MEDIA, 65538 NAVIGATION, 65539 RADIO, 65540 TEL, which the head unit now advertises), `-N <code>` is `-k 5=<code>` (default 65538, NAVIGATION, 0 off), sent for the NAV hard key while Android Auto is shown, `-j <map>` (default `UURRDDDL`, `-j -` off) sends the knob joystick as D-pad keys: during a push it adds up how long each direction code 1-8 was held and on release sends one press for the longest, mapped by the n-th letter of `<map>` (`U`/`D`/`L`/`R`, `-` none), e.g. `-j UURRDDDL`; each push logs `joy: held ... -> code key`, `-X <bytes>` (default 0, off; not needed with the DSP image's low-water patch) pads every picture to this size with a user-data SEI of 0xff bytes (UUID `AADpadMMI3Gh264!`;
the DSP's H264BP task keeps about 140 KB queued whatever the bitrate, so at the phone's ~23 KB/s on a quiet screen
that was ~6 s of delay); `-F` (default; `-R` resends focus instead, which the phone ignores) asks for an IDR by cycling video focus (unfocus,
focus); `-f <code>` sends this
`video_fps` code in service discovery (default 2: the phone sends 30 fps for 2 and 60 for 1, the reverse of aasdk's
proto; checked on the car with a Pixel 9a), and aad logs every 5 s how many frames the phone sent per 5 s of its own timestamps and how far arrival lags
the phone's clock (`video: phone N frames in ...; delay N ms over the session minimum`); `-J <ms>` (default 150) is the
feed's jump-to-IDR threshold. Car test 2026-12-13 with these defaults: about 1 s from the phone to the screen (6 s
without padding). aad maps the DSP debug area like dspwatch (`src/dspwatch/tsapi.c`) and publishes the
AVSync Current Time, last video PTS and dropped frames every 5 ms while an Android Auto session is active (the sampler
sleeps on a monotonic condition variable when idle, as the DM642 debug area has no interrupt or driver notification; `avclock: DSP debug area at ...` in its log).
It also reads the DSP's transfer scheduler area and logs every `-m` ms (default 5000, 1000 with `-V`, 0 off)
`dsp: N B queued (in A cache B push C, max M avg K KB), D+U pictures, oldest T ms; decoding P% waiting for a frame Q%
idle R%; ...`: the bitstream the H264BP task has not decoded yet (its own buffer, the DSP cache ring, the host ring),
how many pictures that is plus those io-media has not read from the feed, how long the oldest has waited since aad
received it, and where the task spent the interval (its state sampled every 5 ms: decoding, blocked on the display
pool, waiting for data). `-B <n>` (default 0, off; over TCP only) holds the phone's video acks, for at most 150 ms, while more than
`n` pictures are undecoded in the DSP, so the phone skips frames at its encoder when the decoder is slower than 30
fps; `-E` publishes the whole DSP backlog as `in_buf`, so `aa_vbuf` bounds all of it instead of the task's buffer alone.
`-C <n>` (default 0) offers ChaCha20-Poly1305 for TLS, with 1 ahead of the AES suites and with 2 instead of them
(the phone chose AES-128-GCM out of a list that put AES-256-GCM first, so it goes by its own order and 2 may be
needed). Every picture is decrypted on the SH4, and in portable 32-bit C AES-128-GCM is slow: on the laptop with
`-m32` 33 MB/s against 238 MB/s for ChaCha20-Poly1305, 52 MB/s with mbedTLS's large GCM tables, which `aad` is
built with since. `tlsbench` (built next to `aad`, not flashed) checks both ciphers against known sums on the unit
and prints their speed there: `mmi push out/build/aad/tlsbench /fs/tmpfs/`, `mmi run /fs/tmpfs/tlsbench`.

The first picture after play re-anchors, which drops the time between the first picture and play. Every second
io-media logs `vid stat now N host N dsp N ptm N pts N in N/s out N skip N drop N anchor N pull N latein N late N`
(90 kHz values; `in`/`out` access units per second received/pushed; `latein` counts pictures whose stamp was already
behind the clock, it is not a delay). aad asks for an IDR at most every `-I` ms
(default 500) when io-media wants one (`io-media is behind, asking for an IDR`).
  else frame count / SPS frame rate (30 if absent). Without a known duration (`.264`, live) the track length is
  2^31 - 1 ms so it never ends by position; it ends at end of input via the decoder. Untested in the car: whether the Ittiam decoder and the DSP's mixer
  (`width < 720` assert in `NvMixer_Video.c`) take 800 wide, and how raw H.264 without timestamps is paced.
- Before that, in K0257 `trackplayer` played audio only: `nv_track_prepare` (`nvaudio_track_prepare.cc`) always builds a
  `CNvmFileAudio` (`nv_file_create` `0x80ced40`) and nothing sets `graph->video`, so the video branch of
  `nv_track_open` never runs and the demuxed video is dropped. `GETVIDEOINFO`'s width and height are then uninitialised
  (`0x90029002`); event 12 (video status) never comes. The DVD graphs are the only video path (MPEG-2, URL
  `DVD:<device>/<title>/<chapter>`). H.264 needs an io-media change: a video file player (`demux_raw`/`demux_mp4`,
  `nv_vqueue`, `CMediaVideoH264Dsp`) set as `graph->video`, plus the 720×576 limit.
- Video has no output name: the DSP decodes and its render manager
  (`nv_global_init` `0x8057bc4`: 800×480, 16:9, 60 Hz) drives the DM642 video port, which is VCAP input 1. Audio needs
  an output (`mixer:DSPOUT_PCI1_RIPPER` is silent); `nv_video_in`/`nv_video_out` are named graph devctls
  (`SETRESOURCE`), not outputs.
- `trackplayer` video devctls (ops at `0x829bac8`): `GETVIDEOSTATUS` `0x400c0fa1` (w, h, aspect; posts an error event
  when no video track runs), `SETVIDEOPROPERTIES` `0x80340fa2` (flags bit 0 auto, src x/y/w/h, dst x/y/w/h:
  the render manager zoom rect), `GETVIDEOINFO` `0x40440fa3`. Graph devctl table with names at `0x82a06ac`.
- Input file: `CNvFileHandleQnx` takes the size from `stat()` once at open, so a growing file ends at its size at open.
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
- Stock DVD video: MME plays `dvdtrackplayer`/`dvdnavigator` with only the zone's audio outputs attached.
  `MMI3GApplication` `CPMMEPlayerPresCtrl` start (`0x8781b78`) registers displayable 25 once: `lmgrComponentConnect`,
  `lmgrRegisterDisplayable(25, 800, 480, LMGR_FLAG_VIDEO)`, `lmgrUpdateVfb(25)`. The HMI's context switch (context 6
  shows displayable 25) runs `CDisplayManagementDevCtrl::internalSwitchContext` (`0x85ea7d8`): part 2 "VideoRoutingSync"
  maps displayable 25 to video source DVD (4) → sink display (1) and drives `/dev/videoctrl`, part 3 calls
  `lmgrShowDisplayables`; layermanager binds the VCAP to a layer (`gf_vcap_attach`/`bind_to_layer`/`enable`) for video
  displayables. There is no `requestSetVideoFormat`; `CVideoManager` has `requestSetVideoViewport`/`Standard`.
- Stock 3G High plays only DVD video: video extensions are commented out in `etc/mme.conf`; 3G+ K0942 enables mp4/avi/mpg/mov/wmv.

### DSP width limit

`etc/NvDspCodecs.elf` (efs-system) is an SH ELF wrapper around `.nvidia.dspcode` (file offset 0x34): `{u32 addr, u32
size, data}` load records with no checksum, written over PCI by `NvElfLoader` at boot. The H.264 Baseline wrapper
creates the Ittiam decoder with maxHeight 480 / maxWidth 720 (`mvk` at DSP 0x807b0b2c / 0x807b0b40, file 0x22c628 /
0x22c63c; 800 is `0201902a`), its dynamic params template `{0x18, 0, 0, 720, 0, 0}` (0x8085c984, file 0x178dd5;
word 3 is most likely the output pitch) and decodes straight into the video port's display frames: pitch 720 (Y) /
360 (C), 480 lines in NTSC mode (30 or 24 fps) and 576 in PAL mode (25 fps). The port sends BT.656 with 720 active
pixels to VCAP input 1. The `width < 720` assert (`NvMixer_Video.c`, 0x807b3b54) is in a function nothing calls.
Android Auto never sends less than 800 wide.

The Ittiam Baseline core (record at 0x8091c9a0, `IS_H264_BP_Dec_C64x` 1.41.2.15) checks the SPS at 0x80928f40:
`pic_width_in_mbs` below 46 (`mvk 46` at 0x80928f60, file 0x9ec1a), height at least 3 MBs and at most 1620 MBs per
frame, else error 11 (`extendedError` 0x80B, after `process()` returns -1). Its buffers are sized from the create
params (0x80925644 uses 720x576 only without params), so maxWidth 800 plus the check at 51 decodes 800x480. It
honours SPS frame cropping on output: an 800-wide stream whose SPS crops 40 px left and right is written as 720
columns at pitch 720 into the stock frames. aad adds that crop (`-W`). The generic video task (0x80786ec4)
decodes only while the codec's bitstream buffer holds more than a low-water mark, which H264BP's create sets to 131072
bytes (0x807b0ee8), so a quiet Android Auto screen (~23 KB/s) sat ~6 s behind. `patches.txt` hooks the
data-available path (0x8078719c, cave 0x807b3b80): for codec type 0x1000 the mark is 0 whenever the buffer ends on a
packet boundary (io-media sends one access unit per packet), else the stock 131072. An earlier version waited
(0x7fff0000) mid-packet and froze the picture after a few minutes on the car with 155 KB queued.
Car test 2026-12-13: backlog 140 KB → ~5 KB. Capping the video port's display pool (VPORTDIS `numFrmBufs`, 6) at 3
made H264BP wait for free frames and the bitstream backlog grow to ~490 KB: much more delay, not less. `src/NvDspCodecs` (`patches.txt`, applied by
`tools/dsp_patch.py`, which checks every old word) ships maxWidth 800, the check at 51 and a hook that stores a failed
`process()`'s return value and `extendedError` in the H264BP entry of the debug area (dspwatch: Fatal / MD5 Error
Count). Whether an uncropped stream wider than 720 is clipped to the 720 pitch or overruns the 480-line NTSC frames
by its last row is not known, so only cropped streams may be wider than 720: io-media refuses MP4 H.264 wider than 720
(the demuxers report the coded size, crop or not), and raw `.264` wider than 720 must carry the crop (aad adds it). Car test 2026-12-13 (DSP image swapped in
`/etc`, see `DEBUGGING.md`): cropped 800x480 at 25 and 30 fps decodes and shows the middle 720 columns. Forcing the
video port to PAL for 30 fps content glitches at the top of the picture; NTSC does not.

### Audio DMA: a buffer the channel never reaches

The mixer (`NvMixer`, task 0x8079b920 captures and runs the queued commands, 0x8079b1e4 plays) streams over McBSP1:
capture on EDMA channel 15 (PaRAM 0x168), playback on channel 14 (0x150). Each has two buffer parameter sets and an
idle set that links to itself and moves 8 words at a time (about 80 us at 48 kHz stereo). Submit (0x807adca8) links the active channel to
the new buffer; when both buffers finished before the interrupt ran, the interrupt handlers (0x807adad0, 0x807adbbc)
link the idle channel back to the oldest one. `EDMA_link` (0x807d9900) writes the link word of the active set, which
the EDMA rewrites at every reload, so a write that meets the idle set's reload is lost and the channel idles for good.

Car, card 2002, 2026-12-22 (Android Auto's H.264 decoder started while Bluetooth AAC played): channel 15 looped on the
idle set 0x678 with two buffers outstanding (driver count 0x8081c47c = 2) and no interrupt left to come. The capture
task slept, its 10-slot command queue filled, the DSP's dispatcher blocked on it, and io-media waited in
`nvdsp_block` holding `stop_mutex`: no Bluetooth or Android Auto audio until a reboot, while the radio, which does not
pass the DSP, played. That state was read from the DSP; the lost write itself is inferred from it, not observed.

`patches.txt` sends the three writes to the active channel through 0x807b3bbc (interrupts) and 0x807b3bc8 (submit):
while the channel idles they wait for a count of 2 to 7, when no reload is under way or due (at most about 30 us,
bounded at 2000 polls), then call `EDMA_link`. An interrupt that finds the channel already in a buffer links nothing.

### 800 columns

Every stage after the decoder is 720 wide for NTSC: the H264BP output pitch (dynamic params displayWidth), the
video port's frame pool and BT.656 active line (`NvMixer_VideoPortDriver.c`, TI VPORTDIS: halfword params at
0x8081b708, cinit 0x80891d80: frame 858x525 at +40, field image size at +48/+56, horizontal blanking 720..856 at
+60, vertical blanking and field x at +64..+84, FIFO threshold in doublewords at +124, `numFrmBufs` at +128;
`yPitch = (imgHSize + 7) & ~7`, `cPitch` half, a frame is `(yPitch + 2 cPitch) * lines`) and io-media's VIP, which
`nvma_vip_create` sets to 720x488 (NTSC) or 720x576 whatever the source.

io-media sizes the rest from the decoder's video mode (`nedl_cmd_set_video_mode` 0x809c0e0, nedl cmd 12): for
source 1 it copies the mode's width and height into `cfgs[1]` (native size: mixer, the 5 NV12 surfaces, the rect
read from them at 0x498) and reconfigures the capture when they change. The camera's config stays 720x480, and a
source switch always reconfigures (`force`), so the camera gets its own VIP back.

Switches for an 800-wide picture (car test pending):

- `NvDspCodecs800.elf` in `/etc` (`src/NvDspCodecs/patches-800.txt` on top of `patches.txt`): NTSC video port
  with 800 active samples of the 858 (blanking 800..856), frame pool pitch 800/400 and H264BP output pitch 800.
  It applies to every NTSC picture the DSP shows, so 720-wide NTSC video (DVD) is wrong with it. Takes effect at
  the next boot.
- `/fs/tmpfs/aa_vcrop` 0: aad does not crop and asks for no margin, so the phone sends its 800x480 UI.
- `/fs/tmpfs/aa_vcap800` 1: the VIP takes the native width when it is 721-800 (otherwise 720); 2 also raises a
  720-799 mode width to 800. `iom_dbg.txt` logs each mode (`vmode WxH -> W`) and capture setup (`vcap WxH vip W`).

Car, card 1123 (`NvDspCodecs800.elf` loaded, `aa_vcrop` 0, `aa_vcap800` 1, aad restarted): aad logged `video crop 0
wide`, `iom_dbg.txt` `vid H264 800x480` and `vmode 800x480 -> 800` but no `vcap` line, and the right side of the
picture was cut off or black. The demuxer reports the coded size, so the cropped stream of the session before was
800x480 too: the mode did not change, nothing reconfigured the capture, and the VIP kept the 720 chosen when source 1
was first set up (at boot, before `/fs/tmpfs` exists). Hiding and showing Android Auto does not set it up again. Each
video mode now also reconfigures the capture when source 1 is shown in NTSC and the VIP width differs from what
`aa_vcap800` asks for, so writing the switch and restarting aad takes effect (`vcap 800x480 vip 800`). With weave and
800 the capture once showed `minfree 1`: an 800-wide VIP buffer is 11% larger, watch for drops.

### DSP latency

Where the delay between a picture reaching io-media and the screen comes from (`NvDspCodecs.elf`, addresses in main
`.text`; car logs of 2026-12-13 on card 1121 with the low-water hook):

- Input. The video task (0x80786ec4) asks for bitstream only while its buffer is at or below the low-water mark (0
  with the hook), through `request(stream, min 65536, timeout 100)` (0x8078e860): DATA_AVAILABLE at once when the
  DSP cache ring already holds 64 KB, else when it does or after 100 ms with data in it. A lone picture waits up to
  100 ms. At 30 fps every batch is followed by a 100 ms wait and settles at `100 / (33.4 - decode ms)` pictures;
  once the display paces the decoder the batch grows to 64 KB (0.7 s of video at 90 KB/s, 1.8 s at 36 KB/s). The
  backlog sits in the cache ring, which `inBufRemaining` (and so `aa_vbuf`) does not see: dspwatch `ds` showed
  `dataAvailableCache` 102 KB next to `inBufRemaining` 3.5 KB, and `vid stat ... inbuf` saw-toothed 0-30 KB about
  once a second at 36 KB/s. The PCI transfer in front of it is gated at 8 ms at most (0x8078ce34).
- Output. A frame's pts is the Ittiam decoder's `outputID` (0x807b16b4), and on the car it is always 0: dspwatch's
  `last video PTS` stays 0 and `frames dropped` 0 during a session (the first timed frame would set both the clock
  and that field, 0x807a0230). Frames without a time are shown in order, one per 33.37 ms, and never dropped
  (0x807a042c), from a pool of 6 buffers of which four can wait. The stamps io-media sends, and with them `aa_vlat`,
  `aa_vpull`, `aa_vleadmax`, `aa_vlatemax` and `aa_vnots`, do not reach the screen. The AVSync clock starts at 0 when
  the first frame of a graph is queued (it is evaluated lazily, 0x8079f758) and free-runs, hence its constant offset
  to io-media's `Time()`.
- Both ends run at 29.97 fps and nothing is dropped, so every transport stall, large picture and 100 ms wait adds
  delay that stays until the phone sends fewer than 30 pictures a second (a static screen). That is why the delay
  differed between screens and sessions while `vid stat` looked the same, why a pause in the feed helped for a
  while, and why a 3-frame pool made it worse.
- After the decision the video port needs 17 ms to the first line and 50 ms to the last (the frame taken at the end
  of field 1 is linked in when field 2 ends: EDMA ring set up at 0x80781468, written at 0x807834f8), after 0-33 ms
  until the next field-1 interrupt.
- Capture and compositing in io-media, devg-nv and libned take 52-97 ms (typically 72) from the first line of the
  top field to the start of scanout: both fields go into one of 5 VIP frame buffers (33 ms), the capture thread
  waits 22 ms for a command and then up to 10 ms in the VIP read per loop (`nedl_worker_loop`, 0x809f660, `nedl_worker_idle`; for source 1 it now re-enters the read after 1 ms, see "Latency: key to screen"), a GPU blit copies the frame to one of 5 NV12
  surfaces, the mixer renders it into one of 4 RGB layer buffers, and libned's compositor in io-display blits the
  layers once per refresh and flips at vblank. It is not an overlay. The reverse camera takes the same path and
  shows no visible lag. Deinterlacing is fixed bob: each captured frame is rendered twice, top field then bottom
  field, 240 lines scaled to 480 (`nv_capture_frame` 0x809d0a0, `nv_frame_done` 0x809d4c0); the dev-videoctrl
  deinterlace mode is dropped in devg-nv. Both fields of an Android Auto frame come from one progressive picture, so
  `aa_vweave` 1 weaves source 1: both renders of a frame read it as a whole frame (surface type 0), all 480 lines.
  The camera (source 0) keeps bob. The VIP captures into 5 buffers and hands a frame on only if another buffer is
  still free (`nedl_worker_idle`, else it drops the frame); a captured frame stays pinned until its render slot
  comes round again (4 layer buffers, `nv_frame_done`). Bob renders each frame twice and pins 2 of them; one render
  per frame (card 1122) pinned 4, so after four frames every capture was dropped and the screen stayed black, and
  `aa_weave` re-reads its file only per rendered frame, so weave then stayed latched until enough restarts.
  The VIP writes field F0 into even rows and F1 into odd rows (RM control 13, subcommand 5).
  Every ~5 s while source 1 renders, `iom_dbg.txt` logs `cap <s>s sent <n> drop <n> renders <n> minfree <n>
  maxpend <n> late <n> poll <0|1>`: frames the worker handed on and dropped for want of a second free buffer (worker +0x124, +0xf0),
  renders (two per frame), the fewest free capture buffers seen at a render (cap +0x360) and the most captured
  frames waiting to render (cap +0x330), `late` the frames that were already complete when the worker came to read them, `poll` 1 for the quick re-read loop. The first line counts from the start of the capture.
- The PAL that dev-videoctrl logs for VP1 does not matter: for source 1 io-media ignores the standard, rectangle
  and size of the `nMSDKIPC` VideoSelect message (`NvIpcCap::SwitchSource` 0x8111f20) and takes the capture standard
  from the decoder's own video mode, PAL for 25 fps or more than 480 lines, else NTSC. The PAL value is
  MMI3GApplication's video-management persistency for the DVD connection, re-sent on every switch to context 6.
- `aa_vbuf` 40000 turns a burst into a freeze when a backlog is there: a knob click is one 8-20 KB picture and a
  screen change 85-135 KB within 300 ms; behind a backlog they keep `inBufRemaining` above 40 KB until the backlog
  has played out, io-media stops pushing for up to 2 s and `aad` cycles video focus (car: four clicks at 738.9 s, no
  picture pushed until 741.6 s).
- The display driver writes the pts, the frame's serial number and a tag as ASCII hex into the first 20 luma bytes
  of every frame it shows (0x80783244).
- Car, card 1123: after hiding and showing Android Auto, aad's `dsp: ... oldest N ms` went from 0.3-0.5 s to
  0.8-0.9 s and stayed there. That is the same mechanism: pictures without a time are shown one per frame period and
  never dropped, so the backlog the phone's resume burst leaves in the DSP stays until the screen goes quiet. The
  "newest frame" word below is the fix to try.

In `patches.txt` since card 1124: car 2026-12-14 (`pfND`) took `oldest` from ~1.7 s to ~65 ms, at ~6 of 30 fps skipped. Built as DSP images and modelled on an arrival trace from the car. The model's
decoder buffer has the distribution of the car's `inbuf` samples for a decode time of about 10 ms + 3 ms per KB of
picture (12 ms for the typical 670 B picture, 67 ms for a 19 KB knob-click picture); with that the delay from aad
to the display decision is about 1.2 s now on the traced 30 fps screen, 75 ms with both words, 50 ms with
`aad -P 1` as well:

```
807b3bb4 00000000 323ca2f4 H264BP hook, spare slot: [!b0] stw .D2T1 a4,*+b15(20): request threshold 36 bytes for H264BP
807a04f0 006b8120 00508120 presentation decision, no time: bnop 0x807a068c (show) -> bnop 0x807a0620 (late: shown if alone, dropped if a newer frame is queued)
```

The first wakes the task for any data (H264BP only; `80786ef0 018000e8 01801028` does it for every codec of that
task, MPEG-2 included). The second makes the display take the newest decoded frame; it skips a frame whenever two
arrive within one frame period.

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
  | 5 | `0x800c0505` | ShowDisplayables | display, count, cids |
  | 6 | `0xc00c0506` | GetVersion | 3 |
  | 7/8 | `0x80040507`/`08` | Lock/UnlockDisplay | display |
  | 9 | `0x800c0509` | SetOpacity | 3 |
  | 10 | `0x8018050a` | SetDestinationViewport | 6 |
  | 11 | `0x8014050b` | SetSourceViewport | 5 |
  | 12 | `0xc00c050c` | GetDimension | |
  | 13 | `0x8008050d` | Screenshot | |
  | 14 | `0x8014050e` | UpdateVfbRect | 5 |
  | 16 | `0x80100510` | SetChroma | 4 |
  | 17 | `0xc00c0511` | SetRefreshRate | |

  RegisterDisplayable is cmd 0, `0xc0140500` (cid, w, h, flags, success); flag 1 makes a video displayable.
- Clients: `MMI3GApplication` (needs `/dev/layermanager` and `/dev/videoctrl`) and the Java HMI.
- `dev-videoctrl` (`/dev/videoctrl`, class `0x05`, handler `0x8042420`; `CVideoControlInterface` in `MMI3GApplication`):
  `0x80080500` set standard, `0x80080501` VP_SET_SOURCE (vp, input), `0x80080502`–`05` brightness/contrast/
  saturation/tint, `0xc0080506` VP_GET_STATUS (vp, status), `0x80040507` UPDATE (0) applies queued changes,
  `0x80140509` input viewport, `0x800c050a` input dimension (720×576/480), `0x8008050b` VP_ENABLE (vp, on),
  `0x8008050c` deinterlace mode. VCAP is VP 1; its input 1 is the DM642, input 0 the ADV7180.

## Audio

### Firmware facts

Audio management (`DSIAudioManagement`, served by `MMI3GApplication`) is a MOST resource manager: a connection is a
logical source routed to an amplifier sink, and the amplifier mixes. io-audio has no routing of its own; PCM written
to a device is only heard while a connection with that device as its source is active. Decoded from the
`MMI3GApplication` tables (connection `0x09a3aa30`, source/sink `0x09a39e9c`, cross actions `0x094a71ec`):

| Device | io-audio | Format | Stock writer | Connection |
|---|---|---|---|---|
| `ent3` | `pcmC0D0p` | stereo 44100 | none (designed for the PAL A2DP sink; A2DP here plays through io-media on 20) | 21 `MUBTDEVICE_AMP` (eSRC_BTDEV) |
| `navi` | `pcmC0D1p` | mono 44100 | SSSProcess prompter 2 (nav, TMC TTS at 22050) | 116 / 117 (eSRC_NAVTTS) |
| `SDS` | `pcmC0D2p` | mono 44100 | none found (WavePlayer?) | |
| `BT-Tr` | `pcmC0D3p` | stereo 11025 | SSSProcess handsfree (ch 2 far end) | 104 |
| `NAD` | `pcmC0D4p` | stereo 11025 | SSSProcess handsfree, built-in phone | 99 |
| `tones1` | `pcmC0D5p` | mono 44100 | SSSProcess prompter 1 (SDS, SMS TTS at 22050) | 112 (eSRC_SDSTTS) |
| `MicINRefBTNad` | `pcmC1D0c` | 8 ch 11025 | SSSProcess recognition and handsfree | (113 / 105 route the echo reference) |

- `snd_pcm_plugin_params` needs `format.special = 0x201` and `frags_max` > 0, as `libpal_audio` sets them (card 1120:
  `frags_max -1` failed with `why 1`, bad mode). hbfab takes S16_LE interleaved with exactly the device's channel count, at the native rate, /2 or /4 (44100, 22050,
  11025): not 48000 or 16000, so `aad` resamples. Fragments must divide the 8 KB host page. One opener per device: a
  second `params` fails until the first closes, so `aad` and SSSProcess can collide on `navi`, `tones1` and the mic.
- Mic channels (1-based, SSS config): 6 microphone 1, 5 microphone 2, 1 echo reference (needs 113/105/100), 2
  Bluetooth receive, 4 NAD receive.
- Cross actions on a running entertainment connection: another entertainment connection STOPs it (the old client
  gets `stopConnection` and stays off until it requests again); nav TTS 116/117 and system announcements leave it
  ACTIVE and the amplifier lowers it; 112 SDS TTS, 113 SDS mic session, phone 98-105 and TIM pause it (DELAY) and it
  comes back with `startConnection`.
- Client protocol (media, tuner, navi, SDS all do this): `requestConnection(X)`; on `startConnection(X)`
  `fadeToConnection(X)`; `fadedIn(X)` when audible; answer every `stopConnection`, `pauseConnection` and
  `errorConnection` with `stopAudioDone(X)`; `releaseConnection(X)` to leave. SDS requests 113 before 112 and
  releases 112 first. Every listener sees every connection's callbacks.
- Sources that enter the DSP over TDM are routed by io-media `mixer` graphs (`CAudioManagementPresCtrl::
  updateMixerControl`, `CMixerControl` in `src/MMI3GApplication/mme/CAudioManagementPresCtrl.cc`). At boot the HMI
  creates one graph per input, `/dev/io-media/graphs/mixer/<pid>_<n>` with input `mixer:DSPIN_<name>` (devctl
  `0x80040fc0`), n 0-4: `TDM1_20`, `TDM1_20_SAD`, `TDM2_20`, `TDM2_20_SAD`, `TDM3_20` (io-media has no `_SAD` inputs,
  so those two fail). Starting a connection attaches `mixer:DSPOUT_TDM1_51_SAD` to its input's graph and plays it;
  stopping it stops and detaches. Map (`0x09a3b8a4`, mode 1, the one used): tuner 12-15, 22 and 25-34 input 0, 23
  input 1, AUX 16/17 input 4. `TDM2_20` is used by no connection. 20 and 21 are not in the map: the media player's
  `trackplayer` graphs play to `DSPOUT_TDM1_51_SAD` themselves, and nothing routes 21, which fits `ent3` being silent
  under 21 (card 1123). Where the FPGA sends `ent3` (hbfab base `0x240000`), a DSP TDM input or MOST, is not known.
- 27-30 (DVB-T, SDARS, TV, TIM) cannot be borrowed: their sources belong to MOST devices this car does not have.
- During an Android Auto session the phone sends its media audio over Android Auto's media channel (4) instead of
  Bluetooth A2DP (`audio focus request 1`, `audio_start 4` in `aad.log`; seen on card 1119, where `aad` dropped it):
  a running session takes the phone's music off A2DP, and it plays as the Android Auto source (`media.offer 0`
  leaves the channel out).

### Design

| Android Auto | Device | Connection | Effect on the stock source |
|---|---|---|---|
| Media (channel 4, 48 kHz stereo) | `/dev/aad/player`, read by io-media for MME | 20, the media application's | a media source of its own ("Native source") |
| Guidance (channel 5) | `navi` 22050 mono | 116 or 117, as the stock navigation | the current source keeps playing, lowered by the amplifier |
| Assistant speech (channel 5 during a voice session or while the mic is open) | `tones1` 22050 mono | 112 | music paused |
| System sounds (channel 6) | appended to the speech stream | | |
| Mic (channel 7, 16 kHz) | `MicINRefBTNad` 8 ch 11025, channel index 5 | 113 | music paused |

`aad` (`audio.c`) runs one thread per output with a ring buffer (`resample.c`: linear, 48000→44100 and
16000→22050), opens the device when data arrives (after `prebuf` ms) and closes it after `idle` ms without data, so
SSSProcess gets `navi` and `tones1` back between prompts; output and mic threads wait on `CLOCK_MONOTONIC` condition
variables for data and exact idle/retry deadlines without 10 ms polling loops, and open-failure backoff waits out its
2 s deadline (or flush) without waking on incoming packets. The mic thread opens the capture device while the phone
has the mic open (`AV_INPUT_OPEN_REQUEST`), takes one channel, resamples 11025→16000 and sends it on channel 7.

`focus.c` (portable, tested by `aa_loop`) drives the connections of speech, voice and the mic through the HMI: each
is requested while its device is open and released when it closes. Media has no connection of `aad`'s: it plays as the
MMI's Android Auto source under the media application's connection 20, and the phone's audio focus follows what MME
does with that source ("Native source"). A pause of the music by `aad`'s own 113/112 reaches the phone the same way,
as `player: pause`.

Guidance shares 116/117 with the stock navigation (`navi/app/audio/AudioState`): its state machine ignores a start
it did not request, acknowledges a stop as well, and releases the connection on a pause. A stock prompt while an
Android Auto prompt holds `navi` cannot open the device (SSSProcess logs it); prompts are short, so this is left as is.

HMI (`AndroidAutoLink`): proxies audio management for `aad` (lines below) and releases whatever `aad` requested when
it disconnects. Audio management itself answers within 0.2-0.5 s.

| `aad` → HMI | DSI call | HMI → `aad` | DSI callback |
|---|---|---|---|
| `AM R <c>` | `requestConnection` | `AM START <c>` | `startConnection` |
| `AM F <c>` | `fadeToConnection` | `AM FADED <c>` | `fadedIn` |
| `AM X <c>` | `releaseConnection` | `AM STOP <c>`, `AM PAUSE <c>` | `stopConnection`, `pauseConnection` |
| `AM D <c>` | `stopAudioDone` | `AM ERROR <c> <e>` | `errorConnection` |
| `AM N 0` | | `AM NAV <c>` | the stock navigation's choice: 116 with "announcements during calls" on, else 117 |
| | | `AM AVAIL <0\|1> <n>` | `updateAMAvailable` |

The HMI logs every line and callback to `/tmp/aa-hmi.log`, including other clients' connections (what the radio and
media player get when Android Auto takes over).

`media.dev iom` (default): io-media reads the phone's media PCM from `/dev/aad/player`, the device MME plays for
the Android Auto source ("Native source"). `aad` runs no graph and requests no connection for media.

- `player.c` answers a read with what the phone has sent since the last one, at most the size asked for, and holds
  the read while there is nothing (`pcm:` lines in `aad.log`). The ring holds 3 s (what io-media's decoder start
  leaves unread stays in it, see the cushion in `A2DP.md`); audio nobody reads for that long is dropped (`pcm: nobody read for <ms> ms, dropped`), as is what arrived before a reader's first read and what is
  left at a pause or stop. Outside MME's play nothing is kept. Every 5 s of reading logs the counts and the longest
  wait.
- A read answered later from another thread used `SETIOV(&iov[k++], ...)`; the macro evaluates its first argument
  twice, so every deferred reply carried garbage parts and the client got `ESRVRFAULT` ("Server fault on msg pass").
- Any other `media.dev` (a `card,device`) writes the PCM to that io-audio device under `media.conn`: a probe only,
  `ent3` under 21 is silent on this car and has no source in the MMI.
- A connection 20 requested by `aad` was refused by the HMI (`AM START 20`, then `AM STOP 20` and `AM ERROR 20 2`);
  the source uses 20 as the media application's own.

### Settings

Read at `aad` start from `/HBpersistence/aa_audio`, then `/fs/tmpfs/aa_audio`, then `-a '<key> <value>'` options;
`-A` turns audio off. One `key value` per line, `#` comments. Restart `aad` (`slay aad`) to apply.

| Key | Default | Meaning |
|---|---|---|
| `media.dev`, `speech.dev`, `system.dev` | `iom`, `0,1`, `=speech` | `card,device`, a device name, `none` (also requests no connection), `=<stream>` to append to another stream, or `iom` (media only: the feed of the Android Auto source) |
| `speech.vdev`, `speech.vconn` | `0,1`, 117 | device and connection for speech during a voice session (on `0,5` under 112 the HMI stops 112 0.3 s after starting it, car 2026-12-14) |
| `<stream>.conn` | 21, -1, 0 | connection requested while the stream plays (0: none, -1: the stock navigation's 116/117); media with `media.dev iom` requests none |
| `<stream>.rate`, `.voices` | 44100/2, 22050/1 | device format (the phone's is fixed: 48000/2, 16000/1) |
| `<stream>.prebuf`, `.buf`, `.idle` | 200/2000/3000 media, 400/1000/1000 speech | ms before starting, ring size, ms idle before closing |
| `<stream>.frag`, `.frags`, `.gain` | 4096/2 media, 2048/2 speech; 100 | `frag_size` and `frags_max` (hbfab makes one page of `frag × frags` bytes and keeps two, so speech buffers 4 KB = 93 ms, media 16 KB = 93 ms); software gain in % |
| `mic.dev`, `mic.rate`, `mic.voices`, `mic.chan`, `mic.frag`, `mic.frags`, `mic.conn` | `1,0`, 11025, 8, 5, 128, 1, 113 | capture device, format, 0-based channel, frames per read (stock SSS: 128), `frags_max`, connection |
| `media.offer` | 1 | 0: leave the media channel out of service discovery (the phone may keep its music on Bluetooth A2DP, or refuse the session) |
| `iom.rate` | 0 | `media.dev iom`: rate of the PCM io-media reads (0: the phone's 48000, unconverted; 44100 resamples) |
| `media.playkey` | 126 | key tapped when the MMI starts playback and the phone sends no media (126 KEYCODE_MEDIA_PLAY, 85 play/pause toggle, 0 none) |

### Native source

With `media.dev iom` (default) Android Auto is a media source of its own in the MMI. The audio path is the one
above: io-media reads the phone's PCM from the player device through its live input, the one Bluetooth audio
uses, unconverted. MME owns the graph and the controls.

| Layer | Android Auto | Bluetooth, for comparison |
|---|---|---|
| Device | `/dev/aad/player`, served by `aad` (`player.c`) | `/dev/wms/player10`, MediaRm |
| MME slot (`mme_data.sql`) | slot type 10 | 9 |
| MME plugin (`mss_androidauto.c`) | `androidauto`, storage type 30, ID `01234 androidauto`, name `Android Auto` | `bluetooth`, 12 |
| MME library, graph | one device track (`ftype` 5), `a2dp_player` | the same |
| io-media input | `BT@48000.16.2.PCM:/dev/aad/player` (live reader, LPCM) | `BT@<rate>.16.2.<SBC\|AAC>:/dev/wms/player10`, SBC or AAC decoder |
| MMI3GApplication device type (DSI) | 12 (`media_list_devices.cc`) | 10 |
| MMI3GApplication media type, controller | 9, 1: stream session, skip through the player | the same |
| HMI source, changer, list model | 12, 9, 20362 | 11, 8, 20014 |
| HMI installed flag (`MediaConfiguration`) | `SysConst` 63, default 1, no coding behind it | `SysConst` 59 |
| HMI audio connection | 20 | 20 |
| Source list icons | 28209-28211 (`src/aad/icons.py`) | 8235, 8433, 8434 |

The pieces:

- `player.c` is a resource manager with MediaRm's player interface, as far as io-media's `wms_control` filter and
  MME's `pathmonitor` use it: `open` fails with `ENOENT` outside a session (the slot stays empty), `fstat` fails on a
  handle from an ended session (MME ejects the mediastore), `select` on the exception set reports events, and the
  devctls are play `0x50a`/`0x50d`, pause `0x50c`, stop `0x514`, next `0x50e`, previous `0x50f`, connected
  `0x4004051e`, media state `0x4004051f` (1 playing, 2 paused), stream format `0x400c0520` (48000), event mask
  `0x400405c8`, title, artist, album `0x40010564`-`66`, position and duration `0x4008056e`. A read returns the
  phone's PCM. The stream format names PCM (mode 0), which MediaRm reports when the stack decodes SBC itself.
- MME: `msstable` has no room for a twelfth plugin, so `mss_androidauto.c` carries a copy of the table with
  `androidauto` appended and the three literal pools that hold the table's address point at the copy
  (`layout/mme-becker.pinned`). The plugin rates only slot type 10 and borrows the Bluetooth plugin's sync (one
  library row for the device) and graph type. The slot comes with the MME database a flash creates.
- io-media: nothing of its own for Android Auto. Stock `nv_track_prepare` asks a `wms:` device for its stream
  format (`0x400c0520`) and builds the live input's name from it, `BT@<rate>.16.2.<PCM|SBC>:<device>`
  (`bt_codecs`); `PCM` is type 31, the LPCM type CD audio and WAV files use, and the reader passes 48000 Hz, 16 bit
  and 2 channels on as the WAV demux did (the same record but for the bit rate, which the live reader leaves 0 for
  every codec). Flush, cushion, pause and position are the live reader's, shared with Bluetooth (`A2DP.md`,
  "Transport and flush").
- `aad`: the media state follows the PCM: the first media packet is playing, the phone's stream end is paused. The
  phone's playback status lines stay in `aad`: `AAM STATE` supplies the position, `AAM META` title, artist, album
  and duration for the player's devctls.
- Focus and transport: play from MME gives the phone focus (`GAIN`) and, when no PCM is flowing, taps
  `media.playkey` (KEYCODE_MEDIA_PLAY 126); pause is `LOSS_TRANSIENT`, stop or a closed handle `LOSS`, next and
  previous are key taps.
- Source selection by the phone: a media focus request (or media PCM) while MME does not play the Android Auto
  track is answered with `GAIN` and `aad` sends the HMI `SRC 1`. `SourceController.phoneMedia` activates source 12
  on the HMI's event thread; when the tuner has the audio, the state machine moves it (SM event 1084, "In the HMI
  state machine"). When the mediastore is not there yet the wish waits for it
  (`SourceController.sourceFilled`), and a wish that comes before the media application exists (it starts near 58 s
  after a cold start, the phone can ask at 43 s) is kept in a static and handled from `init`; the HMI answers both
  with `SRC LOADING`. `aad` asks whenever MME does not have the player in play, so also after a pause MME sent
  because the tuner took the audio (the HMI answers `SRC SELECTED` when source 12 still has the media audio focus,
  calls the content's `play`, and `aad` stops waiting). While MME holds a pause, `player.c` does not report the
  phone's playing state: MME followed it, the HMI paused again for want of audio (`pause playing as no audio is
  available`) and the two went round up to 25 times a second until io-media hung (a thread blocked writing to the
  console with a mutex held, MME and `aad` blocked on io-media behind it). The HMI answers every `SRC 1`
  (`OK`, `SELECTED`, `LOADING`, `FAIL`, see "Control socket"), and `aad` asks again when the HMI connects after
  the phone asked. `FAIL` takes the phone's focus at once and MME's `play` ends the request (`source: Android Auto
  plays <ms> ms after the MMI's answer`). The times are backstops for an HMI or MME that does nothing: 30 s
  (`SRC_WAIT_MS`) after the request or `SRC OK`, 180 s (`SRC_LOAD_MS`) after `SRC LOADING` (on a cold start
  mmelauncher starts near 54 s, MME is up near 92 s and inserts the mediastore near 103 s, as late as every other
  media source); then the phone gets `LOSS` and the HMI `SRC 0`, logged as `source: backstop, ...`. The 1.5 s
  between the phone's focus release and `SRC 0` stay: the phone releases and asks again when it changes track or
  app and has no message that tells the two apart. The HMI sends
  `resume` only when MMI3GApplication reports the source ready (playback state 1; until then `[MC audio stream] not
  ready to play`): 2.4 s after `setActiveMedia` on an idle unit, 11.7 s during the start (`CPU: 100 %`), which the
  first limit of 8 s cut off (`source 12 ends, the tuner gets the audio back`, then state 1 and `not audible`).
  `player.c` logs who opens, reads and closes `/dev/aad/player` (`player: opened by pid <n>`, `pcm: pid <n> reads the phone's
  media audio`, `pcm: reader closed after <n> reads`, `player: closed by pid <n>`). On `PLAYER_STOP` (`0x514`),
  `player.c` marks the stream ended and replies 0 bytes to any parked read (kept across unrelated `open()` calls until
  `PLAYER_PLAY`, reader start `0x5fd`, or a new session), and devctl `0x5fc` ends reads on the caller's own OCB so
  io-media's `nv_demux_stop`/close always unblocks a parked reader immediately.
- MED selects the source: a short MED during a session (`AndroidAutoLink.media`) also asks the media application
  for source 12 (`SourceController.mediaKey`): `source: MED pressed:
  source <n> -> 12`, the tuner keeps the audio until the source is ready to play as above, then media takes it,
  MED is lit while Android Auto is in front, and MME's play makes `aad` give the phone the focus and
  tap play. It counts as the user's choice: the source stays when the phone pauses (`the phone released the media
  focus, source 12 stays`). When the mediastore goes, the tuner gets the audio back if it had it when source 12
  took it, by MED or by the phone (`tunerBefore`; opening the stock media screen clears it), and the key of the
  active application is lit again. Android Auto already the source: nothing (`MED pressed, Android Auto is the source
  already`; a pause stays a pause). Mediastore not loaded: `key 2: Android Auto source not loaded, the audio
  stays`. While Android Auto is held back there is no session and MED is the stock key.
- Handover order: the stock media application switches the audio connection first and resumes the source only when
  the connection is established (`AbstractMultiMediaContent.play` and the playing-state check in
  `AbstractMultiMediaSource` pause a source without an established connection), so the radio stopped about 3 s
  before Android Auto was heard. Stock has a switch for a source that plays without the connection
  (`media.workaround.audioindependent`); both checks now ask an overridable `audioIndependent()`, which
  `AudioStreamContent` and `ExternalSource` answer for source 12 from the handover state of `SourceController`
  (one field, changed on the event thread only: `WAITS` the tuner keeps the audio and the source loads, `AHEAD`
  playback state 1 came and the source runs without the connection, `TAKES` media asked for the connection, 0
  otherwise). The content's `sourceReady()` hook reports state 1 and its `audioEstablished` ends `TAKES`; the
  generic classes name no source. `aad` keeps one fact of its own, whether the media connection 20 is up, from the
  audio management events the HMI passes on anyway (`AM START 20`, `AM STOP|PAUSE|ERROR 20`; the tone module
  keeps its connection store the same way). MME's `play` without the connection is held (`play_held`): the
  phone's audio focus and play tap wait, io-media's first read of the player goes to the HMI as `PLAYS`, the HMI
  gives media the audio and `AM START 20` releases focus and tap. If the HMI is not handing over and source 12
  has its connection (`aad` connected after the event), it answers `SRC AUDIO`. A handover that ends without the
  audio (the tuner entered, the phone giving the source back) pauses the source (`source 12 started ahead of the
  audio and does not get it, pausing it`), which reaches `aad` as MME's pause and drops the hold. Without `PLAYS`
  the 15 s limit of the wait still ends it.
- Media system not up: after a restart of the unit `aad` starts near 23 s and had its session near 30 s, but MME
  comes late: MMI3GApplication asks the service starter for package MME only when its own services are up (44 to
  64 s), then `io-fs-media`, mmelauncher, QDB (restore into tmpfs and ICU, 21 to 39 s) and MME (7 to 13 s) run with
  the CPU at 100 % (the HMI starts until about 155 s), and the Android Auto mediastore came at 103 to 146 s. Until
  then the phone played and the radio was what the car played. Disk dirty bits are not the cause (one `chkfsys`,
  2 s). `aad` now holds Android Auto back before every session (`media_hold`): it does not connect to the phone
  unless something asked for `/dev/aad/player` in the last 6 s (`HOLD_FRESH_MS`). MME's pathmonitor has a thread
  per slot that tries the slot's path every 2 s while the slot is empty and `fstat`s its handle every 2 s while the
  mediastore is in (`pathmonitor.c`), so a recent request is MME being up and at the slot, whatever made it start.
  `aad` sleeps on the request itself (`player_await`: a condition the player's open and stat handlers signal, on
  the monotonic clock), nothing polls. 180 s (`HOLD_MS`) are the backstop for a unit without MME; with MME running
  there is no wait (`aad` started on a running unit: 2 s at most).
- Unit not started: MME asking is not the end of the start. On a start where MME is up early (asks at 38 s) the
  session ran from 38 s with the video decoding, and the unit's own start, which is over at 59 s without a phone
  (`out/mmi/car-native11`: last DSI service `SPHDiagHMIAttribs` 59.3 s, `CPU:` below 50 % from 71 s, `AM START
  20` at 48.3 s), took until 118 s at `CPU: 100 %` (`out/mmi/car-boot2`): MMI3GApplication started no DSI service
  from 54 to 79 s, passed MME's mediastore (inserted at 43 s) on to the HMI at 79.9 s, the audio management's
  start-up rounds ended at 104.6 s (`AM START 20` 105.5 s) and playback state 1 came 27.6 s after
  `setActiveMedia` (108 s; 1.7 s on the start of `out/mmi/car-d676-2`, where the session began at 70.9 s). The
  car was silent with source 12 active for that long, and the radio and MED presses made in that time (97 to
  124 s) each met a source that was not ready or just starting. The unit marks the end of its start itself:
  MMI3GApplication asks the service starter for package `START_RECLAIM` (22, `mmi3g-flashctl`, the flash
  reclaim it keeps out of the start) right after its last DSI service: 59 s without a phone, 74 s on
  `car-d676-2`, 119 s on `car-boot2`. `media_hold` waits for that package first (`unit_hold`, `starter.c`): it
  finds the package by name on `/dev/starter/start`, and while its state is not `RUN` (2) it sleeps in the service
  starter's own wait for a package change (`DCMD_HBSRVSTR_WAIT_ALL_PACKAGES`, what `srv-starter-ClientQNX -P`
  uses; the starter answers at once when a package entered or left `RUN` since this handle last looked, so a
  start between the look and the wait is not missed, except on the handle's first wait: the starter's own
  per-handle flags are only partly initialised) and looks again. Once per run of `aad`; the same 180 s limit as a kernel
  timeout on the wait. `aad.log`: `hold: Android Auto held back until the unit has started (package START_RECLAIM
  runs)`, `hold: the unit has started after <ms> ms`, then the MME lines above. On a running unit no line and no
  wait.
- Power stages: MMI3GApplication's on/off state machine (`COnOffFSMHandler`) has timers `StandByTimer`, `Off1Timer`,
  `Off2Timer`, `Off2PowerDownDelayTimer` and `PowerDownDelayTimer` (values from the general system settings
  dataset) before the final shutdown. The engineering screen `engdefs/OnOffTimer.esd` (efs) shows and sets them:
  OFF 1 delay (s) per 3 `0x00140035`, OFF 2 delay (s) per 3 `0x00140036`, Standby delay (min) per 3 `0x00140037`,
  Power down delay (min) per 3 `0x00140038`, Off2 power down delay (s) per 4 `0x00002001`, BEM shutdown delay (min)
  per 3 `0x00130002`, Transport delay (s) per 0 `0x0002059d`; MMI3GApplication logs them as `+++ Off1Value = <n>`
  and so on when a timer starts at ignition off. The HMI logs `OnOff new system state is <n>` (1 is on; 20, 35, 4, 14, 6
  pass during a start). Seen in the car: shortly after ignition off playback is back at once; after a few hours
  parked the start takes a while; the 100 to 150 s above are from restarts by relay or flash. Every `slog` captured
  so far begins at 0 s, so which stage stops or restarts MME is not known. To find out, after a few hours parked:
  `sloginfo` (a clock near 0 s is a full start; `mmelauncher starting` and `MME started successfully` give MME's
  times) and `aad.log` (`aad starting` again or not, the `hold:` lines).
- Mute: with connection 8 active the audio management answers every `fadeToConnection(20)` with
  `pauseConnection(20)`, and the stock `ExternalSource` asks for the fade at every playback state other than
  stopped, so each state update while muted paused the content again. For Bluetooth a second pause is nothing; for
  the Android Auto track MMI3GApplication and MME answered a pause of a paused track with a stop and a new play or
  with a resume (`aad.log` `player: stop`, `player: play` with no `call resume` in `sloginfo`), which changed the
  state and went round again (`out/mmi/car-native10`, 158 to 168 s). `AudioStreamContent.audioSuspended` now pauses
  the Android Auto track once per suspension (`audioPaused`, cleared when the audio is resumed or audible). Where
  MMI3GApplication or MME turns the second pause into a play is not found yet.
- Trail, a switch for hangs only (and a suspect for them: its writes wait for the flash, see the stall recorder
  below): with `/HBpersistence/aa_trail` present at its start `aad` also appends every log
  line to `/HBpersistence/aad_trail.log`, and the HMI every `aa-hmi.log` line to `/HBpersistence/aa-hmi_trail.log`,
  each written through to the flash at once (`fsync`), 128 KB per file with one `.old` before it. Off without the
  file: it writes to the persistence flash about 300 KB an hour and a log call waits for the flash.
- io-media dies at an unplug with music playing (`out/mmi/car-native12`: `run fault pid <io-media> tid 1 signal 11
  code 2 ip 0x7032502a`, core in `/HBpersistence/core`): the player device record was 12 bytes short of its fields
  and the track length overwrote the next heap block's size (`A2DP.md`, device record), since `dd48eed3e8` (2026-12-14); the
  block behind it was the video reader's, freed at session end. Nothing starts io-media again: until a reboot
  `/dev/io-media/graphs` is gone, `aad` logs `iom create trackplayer: -1 No such file or directory` and MME
  `_getgraph: Could not create graph`, so no video and no audio. Reading a core: `ip` minus 0x70300000 is the
  offset in `proc/boot/libc.so.2` (the first shared object), its dynamic symbol table names the function; the
  thread's stack is in the core, return addresses 0x0804xxxx to 0x0828xxxx are io-media's.
- Hang of the whole unit at an unplug (`out/mmi/car-native10`, no logs of it): most likely the same overrun (the
  card had it, the audio came from the phone), not proven: no core of that time is left. The user saw the
  unit standing, USB enumerating slowly and adblink not answering for 150 s. In a process list of this unit
  (`out/mmi/car-1215/pidin-deadlock.txt`) adblink, `aad`, the shells, 38 threads of MMI3GApplication, 53 of
  PSSBSSProcess and three of io-usb run at priority 11; above them are io-media's player threads (12 and 15), the
  HMI's j9 threads at 14 to 16, MMI3GApplication at 12 to 18, io-usb's other four at 21 and MME's dispatcher at 30.
  One thread that does not block at 12 to 20 gives exactly that picture (io-usb still enumerates with its
  priority 21 threads, its priority 11 ones and adblink never run); so does a flash write that takes long, since
  `devf-generic` works at its client's priority and `dumper -d /HBpersistence/core` writes a dead process's
  memory there. Read for a loop without a wait at session end, store eject and USB loss, and found none: adblink
  (`bulk`, `run_session`, the pumps, the forward thread, kill and reap of its shells), `aad` (session loop and
  end, `recv_cb`, the player and video feed resource managers, command thread, audio output
  and microphone threads, DSP meter, ch5, HMI link, focus, mixer route), io-media (player poller, status
  thread, flush, player filter), the HMI (`AndroidAutoLink` threads, `SESSION 0`, cluster lines and screens,
  `navEnd`, `ClusterService.setExternalGuidance`, `showScreen` hook, `leaveSource`, the audio handover). `aad` sets
  no priorities; its resource manager threads work at their client's (16 when serving io-media's `CDemuxBts` live
  audio reader, while io-media's `CMediaAudioBase` DSP audio feeder runs at 17, above all video including stock 15
  display/VIP/IPC and the HMI; logged in `iom_dbg.txt` as `audio dec tid <n> prio <old>->17` and `bt src tid <n>
  prio <old>->16`).
- Guards and event-driven waits. io-media's player poller (`wms_poller.c`, priority 12) now arms `ionotify`
  (`_NOTIFY_ACTION_POLLARM`, `_NOTIFY_COND_OBAND`) into a private `ChannelCreate(0)` QNX pulse channel (`MsgReceivePulse`) instead of
  stock's 200 us `select` loop (`iom_dbg.txt` `player poller: event-driven on <path>`), only arming a monotonic
  `TimerTimeout` while the 1.5 s phone-pause delay is pending, waking on `wms_destroy`'s quit pulse, and exiting on
  `EBADF` or a failed devctl. A
  device that signals with no event bit set would send it round as well; that cannot last, since the player's
  event mask read (`0x400405c8`) clears every bit that has no devctl of its own (4, 8, 16, 32, 256, 512; stock
  MediaRm left 4, 8 and 32 set for good). `aad`'s TCP receive loop (`recv_cb`) selects on the socket and a non-blocking
  wake pipe (`session_wake`, also rung by `feedrm` on IDR/loss events) with the exact earliest active deadline
  (`aa_next_tick_us`, meter, key window, source/warm timers) instead of polling every 20 ms.
  `aad`'s GPS thread
  read on without a wait when the device returned 0 bytes; it now closes and opens again after the retry time.
  `adblink` (`src/adblink/main.c`) tracks per-pipe transfer ownership and `io_pending`, waits on a monotonic condition
  variable instead of polling `usbd_urb_status`, wakes waiters on USB removal and session end, aborts in-flight URBs
  and waits for their callbacks before freeing or closing pipes (with a short `EBUSY` retry on close/detach), matching
  `src/aad/usb.c`.
- HMI frozen, radio playing, after an unplug while `aad`'s `tcp:5277` stream was still `opening` (card 1040,
  `out/mmi/car-1040-3` and `-4`: replug, the phone left the OPEN unanswered for 20-26 s, unplug): adblink's
  session end spun at priority 11 on a condition variable that a later session had at the address of an earlier
  one and that `pthread_cond_init` refused with `EBUSY` (never destroyed); details under "How adblink works" in
  `DEBUGGING.md`. adblink tid 1 READY at 949 ms CPU per second on the `SyncCondvarWait` trap, tid 6 in MUTEX
  on it. Fixed: adblink destroys them at session end, so `aad` reads EOF and its session ends.
- Stall recorder, always on: `aad` (`stall.c`) runs a thread at its own priority that counts every 500 ms and
  one at priority 40 that wakes every second and reads marks the working threads leave as they pass (a pointer
  and a counter each, no call): the step of the main thread (`session: receive` while it waits in `select`,
  `session: work`, then one per call of the session end: `end: aa_free`, `play_take`, `player_session`,
  `feedrm_stop`, `avclock_active`, `focus_session`, `voice_route`, `audio_flush_all`, `audio_stats`,
  `transport_close`, `SESSION 0`, `nav_line`, `stop_graph`, `shown`), of the HMI link thread (`line` while one HMI
  line is handled) and of the signal thread's exit, and whether a trail write with its `fsync` is under way and in
  which thread. It records when the count stands for 4 s (`threads at priority 11 got no CPU for <ms> ms`), when a
  trail write has not ended after 3 s (`a trail write in tid <t> has not ended after <ms> ms`) or when a thread
  stands in one working step for 5 s (`main thread stands in "end: feedrm_stop" for <ms> ms`; a step that waits
  for the phone or the HMI does not count), and once 3 s after the end of every session that was announced to the HMI (`3 s after a session end`), for
  a hang outside the marked threads. A record reads every thread of every process from `/proc/<pid>/as`
  (`DCMD_PROC_TIDSTATUS`), again 1 s later, and goes to `aalog/stall.log` on the SD card (`/mnt/sdcard10t12`, then
  the second slot and the other partition types; `aalog` is made if missing; 2 MB, then one `stall.old`): opened,
  written, `fsync`ed and closed per record by a second priority 40 thread, so a write that hangs costs the later
  records' thread lists (`aad.log` `no thread list, the SD write of the record before has not ended`) and not the
  watcher. The cause and the marks go to `aad.log` before the threads are read.
  Nothing of it touches `/HBpersistence`, and a card that is missing or read-only is passed over silently; the
  card is mounted read-only at every start, so `mount -uw /mnt/sdcard10t12` before a drive. A record:
  `stall record <n> at <s> s: <cause>`, then the marks (`cpu: ... last ran <ms> ms ago`, `main: <step>,
  working|waiting for <ms> ms`, `hmi:`, `exit:`, `trail: write <n> in flight in tid <t> for <ms> ms` or `no write
  in flight, <n> done`; the times are since the watcher first saw that state, so up to 1 s short), `aad`'s own
  threads, the ten threads that ran most in that second, and under `all threads:` one line per thread as `pidin -F
  "%a %b %N %p %J %B"` gives it: pid, tid, priority with `r`, `f` or `o`, state, what it is blocked on, ms of CPU
  in that second, program counter, process name. Blocked on: `pid <p> chid <c> coid <n>` for SEND and REPLY (the
  server that has not answered: look up that pid's RECEIVE and REPLY threads in turn), `chid <c>` for RECEIVE,
  `mutex 0x<address> of tid <t>` (the owner, in the same process unless `pid index <n>`, the low 12 bits of a
  pid, follows), `mutex ... with no owner`, `condvar 0x<address> of mutex 0x<address>`, `sem`, `tid <t>` for JOIN and
  WAITTHREAD. A unit hung by a flash write would show the trail
  mark in flight, that thread in REPLY on `devf-generic`'s pid and the others of `aad` in MUTEX behind it; the
  same chain is read for the HMI's j9 threads. The head of each record, up to the ten threads, is in `aad.log`
  too. Again every 15 s while it lasts, four records per stall and 16 per run of `aad`, then `aad.log` `stall over
  after <ms> ms`. A thread at 40 or above that never blocks is not seen by it, and with the kernel or the card
  driver standing nothing is written.
- adblink's log on the card: every line of `/tmp/adblink.log` is also appended to `aalog/adblink.log` on the SD
  card (same places and rules as `stall.log`; 1 MB, then one `adblink.old`), by a thread of its own within a
  second (`<n> lines not copied to the SD card` when more than 16 KB waited for a card that did not answer), so
  the log of the minutes before a reset is kept. Another thread looks at the bulk transfers once a second (each
  pipe has one URB, so outstanding is 0 or 1) and logs when the phone has sent nothing for 8 s of an open session,
  then every 60 s: `usb in: nothing from the phone for <ms> ms: in outstanding (<n> submitted, <n> completed, <n>
  bytes), out idle (<n> submitted, <n> completed, <n> bytes, the last <ms> ms ago)`, and `usb in: data again
  after <ms> ms`. `in outstanding` with `out` completing means io-usb took our sends and the phone answers
  nothing; `out outstanding` means the phone does not take data either; `, no transfer waiting for it` means
  adblink itself is not reading (`in claimed` or `idle`). The counts run from adblink's start. A phone with no
  stream open is silent too, so the line alone is no fault: it is one when a session was running (`aad.log`).
- Start without the phone (`out/mmi/car-native11`, card `08045d807a`): source 12 stayed the silent last source at
  30.5 s as meant, then went to the Jukebox at 45.6 s with no session ever there (`source 12 lost its media`,
  `back to source 6`): on that card every list update of changer 9 with no medium was taken for the medium
  going. `sourceEmptied` is an edge since `9d795d7909` (`filled`), so the source stays. The audio rounds at 61.8
  to 73.6 s followed from the Jukebox: its disk was still being scanned (`[MS Jukebox] set error 5`, `no playable
  files`), each time the media screen came to the front it asked for connection 20, found `[MC data] not ready to
  play`, released it and the tuner took the audio back.
- Start with the radio as the last application (`out/mmi/car-native10`): MME asked for the player at 39.2 s, so
  the hold ended after 0.4 s and the session ran from 39.4 s; the HMI had source 12 at 58.3 s but single HMI calls
  took 3 to 7 s, the audio management's start-up rounds (`AM STOP 104`, `105`, `99` ... three times) came at 88
  to 124 s instead of the 32 to 53 s of the other starts, connection 20 started at 117 s and io-media opened the
  player at 134.8 s (`player: play` 139.6 s, 85 s after the phone asked). `sloginfo` of that time was lost. In the
  six starts logged so far the source played within 12 s only when the session began after those rounds
  (`car-native9`), and at 95 to 147 s when it began before or during them: the session during the unit's start
  doubles the start ("Unit not started" above), so the hold waits for the end of the start.
- Early MME, a switch for measuring only: with `/HBpersistence/mme_early` present, `PSSBSSProcess.sh` (package
  PHONE, near 24 s) asks the service starter for package 7, MME (`srv-starter-ClientQNX -p 7 -e`, output in
  `/tmp/mme_early.log`), instead of leaving it to MMI3GApplication at 44 to 64 s. Off without the file. To measure:
  `touch /HBpersistence/mme_early`, restart the unit, and compare in `sloginfo` `controlPackages: Package MME
  started`, `QDB started successfully`, `MME started successfully`, `Inserted as active media store ...
  androidauto`, and when the HMI and the radio came (`[SourceController.init]`, the first `AM START` in
  `/tmp/aa-hmi.log`) with a start without the file; `aad.log` `hold: MME asks for the player after <ms> ms`. The
  same CPU work moves earlier, so the HMI may come later. `rm /HBpersistence/mme_early` afterwards.
- `aad` gone while MME plays its track (killed or crashed): io-media's player poller (`wms_poller.c`) got `EBADF`
  from `select` on the dead device, logged it and went round without a pause; the console output held the log
  lock, the status thread waited for it with the player mutex, and the main thread and MME behind that, so the
  unit had no media until a restart (`pidin`: io-media threads 14 and 15 `READY`, 13 `MUTEX` on 14, 1 and 19 on
  13). The poller now ends on `EBADF` or a failed devctl (`iom_dbg.txt` `player poller: device
  gone, thread ends`). The stop MME sends next hung as well: the player filter's stop (`wms_device.c`) returned
  when its stop devctl (`0x514`) failed and left the filter playing, and the graph's stop (`graph_stop`) waits
  with the track's stop lock until every filter reports stopped (`pidin`: thread 1 `CONDVAR` on the graph, 13, 17
  and 19 `MUTEX` on 1, MME `REPLY` on io-media; the last `iom_dbg.txt` line is the LPCM decoder's `ccmd type=100
  cmd=4009`). So MME never got to eject the mediastore and the new `aad` blocked opening its video graph. Stop
  and pause now end the filter's state when the device does not answer (`player stop: device does not answer,
  stopped anyway`).
- Source list: stock `unmarkActiveSource` had no case for Bluetooth, so its row stayed marked after Android Auto
  was picked in the list; source 11 now clears `btDevicesList`.
- Screen: activating a source makes the media state machine change its own screen. With Android Auto in front
  that happens inside the media application's history under the Android Auto state and is not shown; it is the
  screen a later BACK or long MED finds.
- Silence at the switch: MMI3GApplication reports a newly activated source ready (playback state 1) 2.4 s after
  `setActiveMedia` on an idle unit and 12 s while the unit starts, and the HMI resumes only then. Taking the audio
  at the select left the car silent for that long. With the tuner as the audio source `select` now activates
  source 12 without the audio focus (handover `WAITS`); the content's `sourceReady` hook tells `SourceController`
  on state 1, which takes the focus from the tuner and establishes connection 20 (SM event 1084,
  `MediaPlayer.takeAudio`, `establishAudio`), and the content's `audioEstablished` resumes. A timer does the same after 15 s without state
  1. A source 12 that is already active and ready (the radio taken in between) gets the audio at once. The wait
  ends without the audio when the tuner or the media screen is entered or the phone gives the source back.
- Key lights and the radio under Android Auto: see "In the HMI state machine". The radio's screen is never in
  front without the radio's audio, so TUN and a station select need no special handling.
- Back to the source before: the phone's focus release (request 4) is passed on as `SRC 0` after 1.5 s without a new
  request and without PCM. If the phone chose the source, the HMI leaves it: the tuner gets the audio back (SM event 1085), or the media
  source that was active before is activated. The same happens when the mediastore goes at the end of a session.
  A source the user picked in the MMI stays on a release (with MED taken during a session, see "NAV, MED and TUN
  during a session", the user cannot pick one then). The phone's choice ends when the user picks another
  source, opens the media screen (then the way back is a media source) or switches to the radio.
- MMI3GApplication: the device list handler (`FUN_08771638`, firmware asm) is replaced by `media_list_devices.cc`,
  the same code with slot type 10 → device type 12. `media_list.cc` maps storage type 30 like Bluetooth's and slot
  type 10 to media type 9, controller 1. Both are in `layout/MMI3GApplication.hnav.pinned`.
- HMI (`de/audi/tghu/media/app`): source 12 (`MS_AA`) is an `ExternalSource` on changer 9 with multi-media source
  10, fed by device type 12. Its row in the source list (`aaDevicesList`, a `ListWidget` of its own in
  `mediaSourcesMain`) is always there: without the mediastore `ExternalSource` keeps one empty slot for it, as stock
  does for Bluetooth, and `MediaController.updateSlotInfo` turns a list of empty slots into the row with state 0,
  which the list widget draws grey with its no-device text and which cannot be chosen (the AMI row without a device
  is the same row, added by `updateSlotInfo` itself). The Bluetooth row is that row too while no phone has media
  audio connected: its slot follows the A2DP link (`A2DP.md`, Source). The mediastore going is an edge
  (`SourceController.filled`), so list updates while source 12 waits without media do nothing. `AudioStreamContent`
  treats it as
  a player like Bluetooth (title, artist, album, progress, skip keys, volume lock) without the A2DP link state, and
  without the stock auto-play on a paused playback state (`isAutoPlay`), so a pause on the phone stays one. Source
  toggling skips Android Auto while it has no media, and when the mediastore goes while it is the active source,
  `SourceController.sourceEmptied` activates the media source that was active before it. The source icon choice
  (model 271) has entry 52.

- Last mode: source 12 is a stock last-mode media source. `activateSource` stores it in media setting 0 like any
  other source and `init` restores it (`getLastModeSource`). What stock does with a last-mode source whose medium
  is not there at the start: `reactivateSourceAudio` and `reactivateSource` (`Activator.startAudio`,
  `startLastmode`) cannot activate a source whose DSI is not up, so they set `startUpUnfinished` and only ask for
  its audio connection. Each multi-media source starts its 8 s `startupLoadingTimer` at MME's first media list for
  it and ends its startup when its medium is loaded (`startup loading wait-time canceled`) or the 8 s are over
  (`exceeded`); `sourceStartUpFinished` then activates the last-mode source. Stock does not fall back from it: an
  `ExternalSource` (AMI, USB, Bluetooth) without a medium stays the active source, silent, and `updateMediaList`
  sets its medium active whenever it comes (`activeExtDevice == -1 && active`); `activateNextSource` is only for a
  source that cannot be activated at all. Android Auto takes that path, so after a start no other source is
  restored first and the track is asked for when the mediastore is there, not when the phone asks; the mediastore
  came 4.1 and 6.2 s after the first media list (`out/mmi/car-native9`, `car-native8`), inside the stock wait.
  A start without the phone is the stock case too: when the 8 s are over source 12 stays the active source without
  media and nothing plays, and when the mediastore comes `updateMediaList` sets it active and the track starts
  (`sourceFilled` only logs it and keeps the Android Auto picture in front). The one difference from stock is a
  running unit losing the mediastore while source 12 is active (`sourceEmptied`, the phone unplugged): the source
  before it is activated without being stored, so setting 0 still says 12 (`covered`), or the tuner gets the audio
  back if the phone had taken it from the radio. When the mediastore is back and media has the audio, or media
  gets the audio and the mediastore is there, `lastSource` selects source 12 again the way the
  phone's request does; MME's play gives the phone the focus and the play key. There is no time limit: picking a
  source by hand, or the phone releasing a source it chose, stores that source. The radio taking the audio leaves
  the media source alone, as in stock: after a restart the radio plays and Android Auto gets the audio when the
  phone plays or MED is pressed.

- Cluster and status line come from the stock pages, fed by the media application's models. With source 12
  active the media application has the audio focus and the cluster's audio source choice is 1, so the cluster
  state machine shows its media pages and the navigation page with the media header by itself. Title line: the
  track name label, "Android Auto" while there is no title. Subtitle line: the artist, shown through the stock
  folder line (subtitle choice 13, `folderNameLabel`, folder symbol 32, the one the stock uses for an artist
  category). Progress: the stock audio status pages (190010, 190014-190016, 190075, 190085, 190086) carry one
  more widget, `CombiProgressBar` (`hmi/view/combi`, the shape of the stock `CombiReceptionStrength`), bound to the
  media model `combiProgressChoice` (20363: 0 no bar, 1 to 11 for 0 to 10 segments), which `AudioStreamContent`
  sets while it has a duration for source 12. The widget writes a ten-segment bar into text element 12 and switches
  the reception bar flag with it. Element 12 is the reception bar: while it is available
  `CombiDriver.updateStatusFrame` sends the top line from the centre title (element 11, `setStateLine(text, 1)`)
  and the bar, not from the complete title (element 9) that the stock title labels write, so the widget, added
  after them, copies element 9 into element 11 (`addDirtyCombiElements`) and marks the one in use dirty when the bar
  comes or goes. Without that the page had  the bar and no title. The list pages (190006, 190007, 190017, 190096, 190098) cannot come from MME, which has one device track
  and no list; for both stream sources the cluster state machine goes to a state of its own with `AndroidAutoClusterScreen`
  (below): the phone's media browser for Android Auto when the phone offers one, the previous/next list otherwise
  and for Bluetooth. Skip from that list is the content's hard key listener (`SourceController.skip`: button 20107
  or 20108, what the stock next and previous buttons send it).

- Start, skip and pause of the audio are io-media's live reader's (`a2dp_flush.c`), the same for Bluetooth; `aad`
  adds nothing. The reader waits 250 ms before it passes on the first block after a flush or after the phone sent
  nothing for a quarter second, so the DSP has a cushion; a skip from the car (`0x50e`, `0x50f`) or a screen key mapped to
  next or previous with `-k` (the player's event 256) flushes what is buffered and discards the phone's audio
  until the player reports the new track (event 16 from `AAM META`), at most 600 ms; MME's pause discards until
  its play. `iom_dbg.txt`: `cushion ...`, `flush req reason=...`, `flush reason=...`, `discard end ...`. A skip
  made on the phone's own screen is not known to anyone: the old track plays out of the cushion.

- Bluetooth audio beside it: both sources are MME device tracks played by an `a2dp_player` graph under the media
  application's connection 20, and MME plays one track at a time, so there is one such graph. io-media decides per
  track which it is: `nv_track_prepare` builds the input's name from the device's stream format every time a `wms:`
  track is prepared (`PCM` for `/dev/aad/player`, `SBC` or `AAC` for `/dev/wms/player10`); the status thread's end
  clears the flush state (`a2dp_flush_end`). In the HMI
  both are `AudioStreamContent`: a change between them deactivates the content first, which takes the progress bar
  and the artist line off the cluster and resets title and position. A phone that is connected both ways sends its
  music over Android Auto while the session runs, so Bluetooth audio from it is silent then: selecting the
  Bluetooth source makes the stock content send play, the phone plays over Android Auto, asks for the focus, and
  the source becomes Android Auto (`source: the phone plays: source 11 -> 12`). For the same reason a source the
  phone took over from Bluetooth is not given back when the phone releases the focus (`source: ... the source
  before is Bluetooth audio, source 12 stays`): going back would send play again and undo the pause. At the end of
  the session the Bluetooth source comes back like any source before. The cluster list follows the source through the
  cluster state machine (below); the end of a session and a phone without browser refill the page that is up
  (`AndroidAutoClusterScreen.refresh`).

Not yet: with the radio screen itself showing while the phone has taken the source, the steering wheel's station
keys do not take the audio back (the tuner ignores them without the focus); TUN and a station select do.

### Now playing and the media browser

`aad` offers the phone's media playback status service (channel 10, service field 9) and media browser service
(channel 11, field 11); the message IDs and fields come from the open-source aasdk fork's `aap_protobuf`
(`service/mediaplayback`, `service/mediabrowser`), not the pinned aasdk. `media.c` (portable, tested in `aa_loop`)
turns them into lines, tab-separated, UTF-8. The `AAM` lines stay in `aad` and fill the player's title, artist,
album, duration and position; the `AAB` lines go to the HMI on the control socket:

| Line | From |
|---|---|
| `AAM STATE <state> <seconds> <shuffle> <repeat> <repeat_one>\t<source>` | status `0x8001`: state 1 stopped, 2 playing, 3 paused |
| `AAM META <duration>\t<song>\t<artist>\t<album>\t<playlist>` | metadata `0x8003` |
| `AAB ROOT 0 -1\t<path>\t`, then `AAB I S\t<path>\t<name>` per source, `AAB END` | root node `0x8001` |
| `AAB SOURCE <start> <total>\t<path>\t<name>`, `AAB I L\t<path>\t<name>\t<type>` per list, `AAB END` | source node `0x8002` |
| `AAB LIST <start> <total>\t<path>\t<name>`, `AAB I M\t<path>\t<song>\t<artist>\t<album>` per song, `AAB END` | list node `0x8003` |
| `AAB SONG <duration>\t<path>\t<song>\t<artist>\t<album>` | song node `0x8004` |
| `AAB NONE` | reply to `B G`/`B I` while the phone has not opened channel 11 |

The HMI asks with `B G <start> <path>` (get node `0x8005`, no album art) and `B I <action> <path>` (browse input
`0x8006`: 1 up, 2 down, 3 left, 4 right, 5 enter, 6 back). Whether and how the phone fills the tree (which root
path, unsolicited nodes) is checked with `aa-host -B` on the laptop: `g`/`G` ask for `""`/`"/"`, `-B` walks the
tree from every node received, all as `[media]` lines.

Cluster: `AndroidAutoClusterScreen` (combi screen 190097, a free ID in `CombiScreenFactory`; list frame, logical
widget 2, style 2) writes its four lines (text elements 1-4), the line under the top line (13: the browser folder,
else "Android Auto" or "Bluetooth" by the source model 20167) and the cursor bar into `CombiElementBank` itself;
the top line (9) is a `CombiLabel` bound to the media application's track name label (20172). The rows are not a
`CombiList` on a list model: the phone's browser is a tree fetched piece by piece on request, and a list model for
it (window requests, list handles) is not written. It stands in for the stock media list pages (190006, 190007,
190017, 190096, 190098), which MME cannot fill for a source with one device track. The cluster state machine picks
it the way it picks those: `CombiSMM` state 9 (the media list) chooses its child by guards on the content type
(model 20030); a new first choice with the guard "media source (model 20167) is 11 or 12" leads to a new state with
screen 190097 (`CombiSMM.initStreamList`), and the stock mediator that re-enters state 9 when the content type
changes (`ChangeMediator`, event 20043) also watches the source model, so a source change while the list is up
picks again. `FwHMI.showScreen` is the stock code again. The page decides what it lists when it connects
(`AndroidAutoLink.clusterList`: `cluster list: media browser` or `cluster list: skip list` in `/tmp/aa-hmi.log`).
The `AAB` and `NAV` lines from `aad`, the page's keys and its painting all run on the HMI's event thread.
`tools/sm-host.sh` also runs the cluster state machine on the laptop
(`CombiTest`: 200000 random events and source changes; the page is 190097 exactly while the source is 11 or 12).
For Android
Auto in a session the list is the phone's media browser: the HMI asks `aad` for the root (`B G 0 ` with an empty
path) and the page fills when the phone's answer has ended (`AAB END`); `AAB NONE` turns the browser off for the
session. Without a browser, and for Bluetooth, it is `Next track` and `Previous track`, which go to the active content's
hard key listener (`SourceController.skip`), so the active source skips. Both lists end with `Display off` (the phone's
root once it is complete), which calls `displayButtonTyped()` like the display-off key.
In every car log so far the phone (Spotify) opens channel 10 but never channel 11, so the browser stays off. Turning
moves the cursor (direction 1 down, 0 up; more items are fetched near the end of a partial list), pressing (any key
the cluster screen gets, 19 for the roller) opens a source or list (`B G 0 <path>`) or plays a song (`B I 5 <path>`),
and `..` goes back up. When the source changes while the list is up, the state machine picks the page again (above).
Untested on the car: the roller's press code, the root path the phone expects, and whether
enter on a song plays it. `/tmp/aa-hmi.log` logs `cluster turn|press ...` and every AAB line.

Stock audio cluster pages (texts from `resources/combi/strings_en_GB.data`): radio 190075 status; 190078 FM, 190082
MW, 190083 LW, 190080 DAB, 190079 Sirius are one menu each: the band rows (`TunerModelBank.combiBandList`, ending
with "Display off"), "Memory" and that band's station list; 190077 the same with the memory list, 190076 "Updating
station list... / Cancel". Media has no options page: 190010 status, 190006 track list (data content, also
Bluetooth), 190007 CD tracks, 190017 "No playable data found / Go up", 190098 fast scroll, 190096 "No selection
available." (Aux and other content), 190005 "Media screens in preparation. / OK" (only from a phone state).

The combi state machine (`CombiSMM`): `MFL_MODE` (150, the wheel's MODE key) moves from the status context (state
117: audio status 102 or navigation 114) into the audio lists (125/75) and back, and state 102 re-enters itself
whenever the TP memo status (`KOMBI_TPMEMO_STATUS_CHANGED`, model 23) or the main audio source
(`KOMBI_BC_MAIN_AUDIO_CHANGED`, model 12) changes, which re-showed 190075 every 40-70 s on car 1125. The status
frame (logical widget 3, style 0) sends its top line either as the full-width title (element 9) or, while
`CombiElementBank.isReceptionBarElementAvailable()` (set by the phone page's `CombiReceptionStrength`), as the centre
title (11) with the signal bars (12); `CombiProgressBar` sets that flag while it shows the progress bar in 12.

The navigation page with audio (`kombiNavMedia` 190020) and the stock audio pages take their top line from
`SystemModelBank.combiMediaTitleChoice` (model 15); choice 13 (track name) pulls in the media app's
`TRACK_NAME_LABEL` (20172), which A2DP fills from AVRCP and the Android Auto source from the player's title. The
navigation status context (`CombiSMM` state 114) picks its page by the main audio source (model 12): 190020 for
media, 190019 (`kombiNav`) for the radio, whose top line is the station name (text 197077 with the tuner's
`combiStationNameLabel` 10018), as on the radio status page 190075. With Android Auto as the media source the state
machine shows 190020 with the song by itself; the pages for a phone call (190022) and a traffic announcement
(190021) are the stock ones.

The cluster's symbols are private-use characters in its font. `CombiSign` names 38 of them (signal bars 1-6,
fishbone 7/8, handset 9, mute 12, demute 16, submenu 17, TP 18, TMC 19, phone categories 20-28, folders 31-38) and
`CombiSignConverter` maps them to U+E000... per sign-set version (version 1 clusters lack several).

### Probe tool

`/mnt/efs-system/bin/aaudio` plays a tone or a raw file on a device, or records one, while holding connections
through the HMI socket (so `aad` must be held). It prints the device's capabilities, the setup and the `AM` lines:

```sh
aaudio -c 21 play 0,0 44100 2 5            # tone on ent3 under 21: is media audible, does the radio stop?
aaudio -c 117 play 0,1 22050 1 3           # tone on navi under 117 (116 with announcements during calls), over the radio: lowered, not stopped?
aaudio -c 113 -c 112 play 0,5 22050 1 3    # tone on tones1 under 112 with 113: radio paused?
aaudio play 0,0 44100 2 3                  # without a connection: silent? does the write block?
aaudio -c 113 rec 1,0 11025 8 5 /fs/tmpfs/mic.raw   # talk; prints each channel's peak
aaudio -c 20 -m 2 play 0,0 44100 2 8       # tone on ent3 under 20, DSP input TDM2_20 routed to TDM1_51_SAD
aaudio -c 20 -m 2 play none 0 0 30         # hold 20 and the route for 30 s, play nothing
```

`-m <in>` routes a DSP mixer input to `-M <out>` (default `TDM1_51_SAD`) while playing, through the HMI's graph for
that input (`-O`: a new graph); it prints `mix:` lines (`mixer/<pid>_<n> (DSPIN_...) -> mixer:DSPOUT_... (handle h),
play: ok`, `detach ...: ok`).

### Probe results (cards 1120 to 1123)

- `aaudio -c 117 play 0,1 22050 1 3` over the radio: `START`, `FADED 117`, the tone is heard, the radio's 12 is never
  stopped (ACTIVE, as the table says). Whether the radio was lowered was not clear; the depth is the user setting
  "Lowered Entertainment Volume (Navi)" (`DSISound.setLoweringEntertainment`, type 0 nav, 1 parking aid), so compare
  with a stock prompt.
- Media in a session on `ent3` under 21: 21 is granted (`START`, `FADED 21`), the radio stops, `ent3` opens at 44100
  stereo, but nothing is heard. Either 21's source (eSRC_BTDEV) is not fed from `ent3` on this car, or `ent3` needs a
  route that stock never sets up.
- Radio playing, `aad` held: `aaudio -c 21 play 0,0 44100 2 5` and `aaudio -c 20 play 0,0 44100 2 8` get
  `START`/`FADED` and write fine, nothing is heard (under 20 the radio keeps playing). A session with 21 (granted,
  12 MB written to `ent3` in 70 s) is silent. `media.offer 0`: the phone plays on its own speaker (Bluetooth off).

Adjusting without a flash: write settings to `/fs/tmpfs/aa_audio` (lost at reboot) or `/HBpersistence/aa_audio`, then
`slay aad`. Examples: prompts only, no Android Auto music on the speakers: `media.dev none`; a fixed prompt
connection: `speech.conn 116`; wrong mic channel: `mic.chan 4`; quiet media: `media.gain 150`. Recovery: `rm /HBpersistence/aa_audio` and
`slay aad`; with audio misbehaving, `-a 'media.dev none'` or `aad -A`; if a connection stays held, `slay aad` makes the
HMI release everything `aad` requested.

## Car data

None of this has run on the car. `aa_loop` checks the sensor encoding and the `/dev/flexgps` record parser;
`aa-host -g <lat>,<lon>` sends a fake car (location driving north, speed, RPM, headlights, low fuel, gear; keys `d` driving status,
`l` headlights, `f` low fuel, `r` reverse, `+`/`-` speed) to a phone.

### GPS: `vdev-flexgps`

- `/usr/bin/vdev-flexgps -vv -c/dev/ser2 -d/hbsystem/multicore/navi/g`: `-c` is the receiver's serial port, `-d` the
  debug output. The receiver is an Atmel ANTARIS 4 (ATR0621, u-blox protocol) on `/dev/ser2`; the driver detects it,
  sends it a configuration from its built-in NavLibs (or a config file) and resets it when cyclic telegrams stop.
- It registers `/dev/flexgps` (and `/dev/flexgps_update` for receiver firmware updates) and allows **one** open at a
  time: a second `open` fails with `EAGAIN`. Its only client in the firmware is `ndr` (dead reckoning, started as
  `/usr/bin/ndr -hfs=/etc/hfs.cfg -rev=wheel ...`, which also reads wheel data from `/dev/ipc/ioc/ch5` and serves the
  navigation on `/dev/ndr`). While `ndr` runs, `aad` cannot read the GPS.
- Each blocking `read` returns one telegram from the driver's receive queue (at most 4096 bytes):

  | Offset | Size | Contents |
  |---|---|---|
  | 0 | 4 | payload length `n` (little endian) |
  | 4 | 2 | type: 0 normalised (unused), 1 NMEA sentence, 2 UBX |
  | 6 | 2 | 0 |
  | 8 | 4 | 0 |
  | 12 | 4 | receive timestamp |
  | 16 | `n` | payload |

  A UBX payload is the NavLibs telegram: 2 bytes, class, id, 16-bit length, 2 bytes, then the UBX message body.
  NMEA records carry the sentence text and only occur while the driver detects the receiver (or with `-n`).
- `ndr`'s NavLibs decode NAV-POSLLH, NAV-SOL, NAV-VELNED, NAV-TIMEUTC, NAV-SVINFO and NAV-DOP (and GPRMC/GPGGA).
  `aad` (`src/aad/gps.c`) uses NAV-SOL (fix valid: 2D/3D/GPS+DR with `gpsFixOK`), NAV-VELNED (ground speed, heading),
  NAV-TIMEUTC (time) and sends a location on each NAV-POSLLH (latitude, longitude, `hMSL`, `hAcc`).
- `aad` opens the device at start and every 10 s after a failure, and stops trying on `EAGAIN` (each try logs an error
  in `vdev-flexgps`). On a stock unit `ndr` holds it, so the location
  comes from the HMI instead (below). Once the navigation is removed, `ndr` can go too and `aad` reads the receiver
  directly. If `aad` gets the device first, `ndr` (and with it the stock navigation's position) gets `EAGAIN`.

### IOC channel 5

`ndr` reads the vehicle sensors from the IOC (`CInCh5::threadRun` and `CProcessCh5_hfs`, in `src/ndr`; facts in
`ndr.md`): `open("/dev/ipc/ioc/ch5", O_RDONLY)`, no devctl, one blocking `read` of up to 0x120 bytes per record; a
read of 6 bytes or fewer means reopen. A record is tag u8, subtag u8, length u16 LE, data, then a u16 LE millisecond
timestamp; tag 0 is a list whose subtag is the item count, each item framed the same way (stride length + 6).
Tags: 1 gyro, 2 wheel ticks (RIZ), 3 wheel direction, 4 steering angle, 5 external gyro, 6 brake light/ESP,
7 traction/brake, 8 outside temperature, 9 rain sensor, 10 wiper, 11 Curvetronic, 12 reverse gear, 13 speedo pulses,
14 gear position, 15 gyro temperature, 16 3D acceleration, 0xf0 time/date, 0xff protocol.

`aad` (`src/aad/ch5.c`) takes tag 12 (reverse gear, byte 0 nonzero) for the gear sensor and logs tag 8's raw byte
(`ch5: outside temperature raw 0x..`), whose scale is unknown: `ndr` itself ignores it and stores -80.

Unlike `/dev/flexgps`, the channel takes several readers. `dev-ipc` (asm, K0257) gives each read open its own
cursor into the channel's receive ring: its OCB allocator (0x8049f00) calls 0x8047f60, which takes a free 12-byte
reader slot and starts it at the ring's write position; `io_read` (0x8049c60) returns the message at that cursor
(0x8048160) and advances only that cursor (0x80481e0). No open is refused for a second client ("Client count
changed (ch:%u, old:%u, new:%u)" is its trace). On the car `aad` logs `ch5: reading /dev/ipc/ioc/ch5` at every
start with `ndr` running (all logs of 2026-12-16) and never an open or read error. It has not logged `ch5: reverse`
or the temperature yet, so either this car's IOC does not send tags 8 and 12 (`ndr` runs with `-rev=wheel`, the
direction from tag 3) or the second reader gets no data: not told apart yet.

What `ndr` does with the gear and brake tags (data offsets after the 4-byte header):

| Tag | Length | Layout | `ndr` |
|---|---|---|---|
| 3 wheel direction | 1-4 | one byte per wheel the subtag's bits 0-3 name; 2 = backwards | any wheel 2: reverse 1 to 0x200da; the bytes to 0x200e3-0x200e6 (`processRev`, 0x805d7e0) |
| 6 brake light/ESP | 2 | byte 0, byte 1 (trace `BrESP <ts> <b0> <b1>`) | values 0x20395, 0x20396 (0x805d6a8) |
| 7 traction/brake | 1 | four 2-bit fields: bits 0-1, 2-3, 4-5, 6-7 (trace `TrBrk`) | values 0x20398-0x2039b (`processTractionBrake`) |
| 12 reverse gear | 1 | byte 0: reverse | 0x200da |
| 14 gear position | 10 | byte 9: reverse; bytes 0-8 never read | 0x200da, the same value as tags 3 and 12 (`processGearPosition`; `CProcessCh5_hfs::processId14`) |

`ndr` only wants the driving direction: tag 14 is one more source of the reverse flag, and nothing in it says which
of bytes 0-8 holds P/R/N/D or what a manual gearbox sends. Tags 6 and 7 are decoded into values no code reads: the
startup creates 0x20395-0x2039b on the root but does not add them to the Ch5 processor, whose `member(id)` then
returns the error object, so only the trace line is left. Their field meanings (which bit is the brake light, whether
any is a handbrake) are not in `ndr`, and the IOC firmware is not in the update package.

`ndr` already exports values as files: `/etc/hfs.cfg` (`<id> <path> [type] [+][W]`) names root values, served under
`/dev/ndr/name/<path>` and `/dev/ndr/id/<hex id>` (raw) and `/dev/ndr/debug/...` (hex text). A read blocks until the
value changes (`hfsReadFile`, `CIDNode::notifyRead`) and `select` works (`hfsNotify`), with any number of opens. The
stock file has `0x00021006 sensor/ReverseGear` (8 bytes: time ms, 0, 0, reverse, pad; fed by tags 3, 12 and 14) and
the GPS values (`sensor/GPS/Latitude` ... `AllGps`), which `aad` could read with `ndr` holding `/dev/flexgps`. A
line added to `hfs.cfg` exports any other root id (`CIDNode::openAttr` looks it up with `root->member(id)`), the
dead-reckoning outputs included, with no change to `ndr`.

Not used: the gyro is a raw ADC value whose bias `ndr` estimates with a Kalman filter; the accelerometer needs an ADC
configuration (reference voltage, bits, sensitivity; `ndr` value 0x2064a) whose source is not found yet; wheel ticks
and speedo pulses need the wheel circumference, and CarService already gives the speed; steering angle and the
others have no Android Auto sensor in aasdk.

### Car name

Service discovery names the car `Audi` with the model from the unit's coding. `AndroidAutoLink` decodes `SysConst`
30 (platform: 3 B8, 4 Q5), 27 (body: 0 sedan, 1 Avant, 2 Cabriolet, 3 Coupé) and 49 (line: 1 S, 2 RS) into `A4`,
`A4 Avant`, `A5 Cabriolet`, `A5 Coupé`, their S and RS models, `Q5` or `SQ5`, and writes it to `/HBpersistence/aa_car`
when `aad` connects, only when it changed. `aad` reads the file at each session start, so the name the phone keeps
stays the same; without the file (first start, body codes 4-6, other platforms) the model is `MMI 3G`. The head unit
model is `MMI 3G High`.

### Sensors

`AndroidAutoLink` forwards car data to `aad` on the control socket; `aad` keeps the last values and hands them to each
new session. Service discovery advertises driving status and night always, and location, speed, RPM, lights, low fuel and gear once
`aad` has a source for them (the GPS device or channel 5 opened, or a line received).

| Android Auto sensor | Source | Line |
|---|---|---|
| 1 location | `/dev/flexgps` (above, altitude from `hMSL`); else `DSINavigationListener.updateSoPosPosition` (needs the navigation running), altitude from `updateSoHeight` | `POS <lat> <lon>`, `ALT <m>` |
| 3 speed | `DSICarServiceListener.updateVelocity` in `SysApp` | `SPEED <n>` |
| 4 RPM | `DSICarServiceListener.updateRevolution` in `SysApp` | `RPM <n>` |
| 6 fuel | `DSICarServiceListener.updateFuelWarning` in `SysApp`: only `low_fuel` (field 3); level and range are not on the HMI side | `FUEL 0\|1` |
| 10 night | headlights on, the same rule as the stock map's automatic day/night (`switchMapAccordingToExternLight`) | `LIGHT 0\|1` |
| 13 driving status | `SysApp.updateTVVelocityThreshold`: the speed threshold of the stock TV/DVD lock; above it, all restrictions (31) | `DRIVE 0\|1` |
| 8 gear | IOC channel 5 tag 12: reverse (102) while engaged, else drive (100); park not found (below) | (`aad`) |
| 17 light | `DSICarServiceListener.updateExternLightActive` (`SysAppActivator` now subscribes CarService attribute 18): headlight 2 on, 1 off | `LIGHT 0\|1` |

- `PosPosition` coordinates are in 2^32 units per 360° (`Util.wgs84ToDegree`); `aad` converts them to degrees × 10^7.
  `POS <lat> <lon> <heading> <speed> <reliability>`: the location's bearing is `heading` (256 steps, taken as
  counter-clockwise from north as in `Util.computeAbsoluteDirection`), its speed the car's `SPEED`. `PosPosition.speed`
  (unit unknown) is only logged: `aad` logs `pos: <lat> <lon> heading <h> speed <s> rel <r> car <mm/s>` on the first
  position and every 60th, to check the heading's direction and the speed's unit against the speedometer.
- `updateSoHeight` is taken as metres: the navigation's info list and map sidebar show it as a `Distance` of n / 1000
  km (`Util.formatHeight`, `GUIInterface.setHeight`); not confirmed on the car.
- Velocity is taken as km/h (`aad` sends `n` × 1000 / 3.6 mm/s); `MMI3GApplication`'s CarService logs it as a plain
  `velocity = %d`, the unit is not confirmed.

Park and parking brake (for Android Auto's parked apps: driving status 0, gear PARK 101 and, on some phone
versions, parking brake sensor 7 true) have no known source:

- HMI: no DSI interface carries a gear, selector lever or parking brake. `DSICarService` has attributes 1-25 (clamp
  S/15/X/50, velocity, revolution, `MovingIsActive` 20, the velocity thresholds 16, 17, 21-25); `DSICarParkingSystem`
  has the parking aid and rear camera state (`RVCInfo`: trailer, trunk, speed too high), `DSICarKombi` only the
  shift-up indication setting, `CharismaCapabilities.automaticGear` only whether drive select can set the gearbox.
  The stock TV/DVD lock is the speed threshold alone (`updateTVVelocityThreshold`), no handbrake.
- `MMI3GApplication`: its only gear strings are the navigation's reverse flag (`CCISSotGpsMost::SLOT_ChangeRearGear:
  gear = %d, movement = %d`) and `SPHCarService::ATST_movingIsActive`; nothing for park or a handbrake.
- IOC channel 5: not on this car. `aad` logs each new tag and every change of tags 3, 6, 7 and 14 (`ch5: tag <n>
  [first] <bytes>`). Car 2026-12-19 (card 1040, stationary, engine on): `aad`'s reader got tags 1, 2, 3, 15 and 16,
  and nothing else while the selector went P/R/N/D and back and the parking brake was pulled and released: no tag 6,
  7, 12 or 14 at all, matching `ndr -rev=wheel`.
- MOST (2026-12-21, `tools/mmi.sh mark` per step and a Get of the 263 functions the MMI knows on FBlocks 22, 26,
  54, c2, c4, d8, d9, da, dd, f7 and fb; 17-29 answered each time): P, N and D look the same, and so do parking
  brake on and off. R only shows as the parking aid: `da.01 c0e` byte 3 goes from 01 to 02 and `d8.01 41b` streams
  29-byte sensor distances until the selector leaves R.
- Left for later: a derived park (speed 0 for a few seconds) is a policy choice, since it also unlocks parked apps at
  a red light.

Delivery, once a signal is known: `aad`'s own channel 5 reader if it gets data (no other process involved); else an
`hfs.cfg` line and a blocking read of `/dev/ndr/name/...`. The HMI control socket has nothing to forward here.
Protocol side: advertise sensor types 7 and 8 in the sensor service, answer their start requests, then send
`SensorEventIndication` field 7 `ParkingBrake { bool parking_brake = 1 }` and field 8 `Gear { gear = 1 }`
(0 neutral, 1-10, 100 drive, 101 park, 102 reverse).

Not available, so not sent: fuel level and range, outside temperature (channel 5 has it, scale
unknown), odometer, doors (CarComfort has only door-locking settings; on MOST, 2026-12-21 with the driver's door
opened and closed: nothing arrives unasked, and a Get of all 139 functions the MMI knows on FBlocks d8, d9, da and
fb returns the same values with the door open and closed), indicators and hazard lights, HVAC.
`DSICarComfort` has tyre pressures and temperatures (RDK), but aasdk has no proto for sensor 18 (tyre). GPS
satellites (sensor 21) and compass (2) are left out: aasdk has no event field for 21, and the location carries the
bearing.

On the car, check: `/tmp/aad.log` shows `sensors 0x...` per session and, with `ndr` stopped, `gps: fix ...` lines;
Android Auto's Maps follows the car position (stand still with the phone's own GPS off); whether `SPEED` matches the
GPS speed (unit); `DRIVE` toggles at the video lock speed; night follows the headlights; with `ndr` stopped,
`ch5: reverse 1` when reverse is engaged, and the `ch5: outside temperature raw` values against the cluster's
reading to find the scale.

- `MMI3GApplication` "video watchdog" (`CVideoWatchdogWorker`, `DEVCTL_VWD_*`) monitors that video frames keep updating, per source/sink
  (rear-camera safety). It is not a speed lock.

### Turn-by-turn in the cluster

`aad` advertises the navigation status service (channel 9: `minimum_interval_ms` 500, type IMAGE, 100×100×16, the
values of Google's DHU) and the media playback status service (channel 10). Message IDs and fields are Google's "gal"
protos (aa-proxy-rs `src/protos/protos.proto`); aasdk has only the descriptor.

| ID | Message | `aad` |
|---|---|---|
| 0x8003 | `NavigationStatus`: 0 unavailable, 1 active, 2 inactive, 3 rerouting | `NAVSTATUS <n>` |
| 0x8004 | `NavigationNextTurnEvent` (older phones/head units): road, side, event, turn number, angle | maps event + side to the `NavigationManeuver` type; `NAVTURN <rgi bytes, comma-separated> <road>` |
| 0x8005 | `NavigationNextTurnDistanceEvent`: metres, seconds | `NAVDIST <m>` |
| 0x8006 | `NavigationState`: first step's maneuver (type 0-42, roundabout exit and angle) and road | `NAVTURN <rgi> <road>` |
| 0x8007 | `NavigationCurrentPosition`: step distance, first destination's distance and time, current road | `NAVDIST`, `NAVDEST <m> <s>`, `NAVROAD <road>` |

The newer pair (0x8006/0x8007) is reported to need protocol 1.6 or later (`-n 6`); with 1.1 expect 0x8004/0x8005
(no destination distance, ETA or current road). Lines go to the HMI only when they change; road names are UTF-8.
A changed `NAVSTATUS` forgets the other lines, so guidance that starts again sends its turn even when it is the same
one: `ClusterService` drops the arrow when guidance ends and switches the cluster to navigation only once it has
one again. Car 1126, standing still: `NAVSTATUS 2`, `NAVSTATUS 1` and no `NAVTURN` (the first turn was still
`13,192 Linnu tee`), so the cluster stayed on the audio page and MODE cycled past navigation.
Media status (0x8001 state, 0x8003 song, artist, album, duration) is only logged.

`AndroidAutoLink` feeds `navi/app/guidance/ClusterService`, the class the stock navigation fills the cluster through
(`DSIDataDisplay` frame 3 via `CombiDriver`): `updateTurnToStreet`, `updateCurrentStreet`, `updateRGIString`,
`updateTravelParameters` (ETA = `SysApp.getCurrentTime()` + seconds, as `NavInfoListener.refreshETA`) and
`updateDistanceToNextManeuver` (split out of `refreshDistanceToNextManeuver`). `setExternalGuidance` lets status 1 or 3
switch the cluster to its navigation screen (`CombiAppConnector.updateRgActive`) without the stock route guidance;
session end, status 0/2 or stock route guidance switch it back. While the stock navigation guides, the lines are
ignored. Under 300 m the distance becomes the bar graph, which also makes the cluster show the turn-to street (street
mode 1), as the stock frame does near a maneuver; the stock threshold is not known.

The arrow is the RGI stream (`combiNavRGIData`, header `{220, len}` added by `ClusterService`): one byte per
short, `[symbol, direction, arms...]`, decoded from the native navigation's `CRGWgtAudiManeuverDescriptor`
(`MMI3GApplication.md`, "RGI arrow"). `src/aad/rgi.c` builds it from the Android Auto maneuver the way `buildElement`
does for the matching stock element type:

| Android Auto maneuver | stock element | string |
|---|---|---|
| turn slight / normal / sharp left, on-ramp the same | HALBLINKS / LINKS / SCHARFLINKS | `[13, 20/40/60]` |
| turn slight / normal / sharp right, on-ramp the same | HALBRECHTS / RECHTS / SCHARFRECHTS | `[13, e0/c0/a0]` |
| straight | GERADEAUS | `[13, 00]` |
| U-turn left / right | WENDEN | `[25, 40/c0]` |
| keep or fork left / right | Y_LINKS / Y_RECHTS | `[19, 40/c0, ff]` |
| off-ramp left / right | BABLINKSAUSFAHRT / BABRECHTSAUSFAHRT | `[16, 40, 40]` / `[15, c0, c0]` |
| merge left / right | CHANGE_LANE_LEFT / _RIGHT | `[12, 40/c0]` |
| roundabout enter (no exit yet) | DEMNAECHSTKREISV | `[29, 00]` |
| roundabout enter and exit, CCW / CW | KREISVERKEHR | `[21/22, exit, 80, arms...]` |
| roundabout exit (already inside) | IMKREISVERKEHR | `[21/22, exit, arms...]` |
| destination (any side) | type 31/32 | `[3]` |
| depart, name change, merge, ferry, unknown | NORMAL | `[11, ff]` |
| status rerouting | NORMAL while recalculating | `[10, 00]` |

Roundabouts: the exit direction comes from `roundabout_exit_angle` (degrees in driving direction) as a percentage of
the circle through `positionSector`/`sectorDirection` (25% `c0`, 50% `00`, 75% `40`; `100 - p` for clockwise, i.e.
left-hand traffic, symbol 22). Without an angle the exit number gives 90° per exit (4 and above: 300°). Android
Auto does not send the junction's other roads, so the arms are the exits before the taken one, spread evenly over
the angle, which keeps the cluster's exit count right. Turns carry no arms. The legacy 0x8004 roundabout event has no
traffic side, so it is drawn counterclockwise (right-hand traffic); 0x8006's CW/CCW types set it, and "exit"
maneuvers inside the roundabout use the last one seen.

On the car, check: `/tmp/aad.log` shows `nav status`, `nav turn 0x8004`/`0x8006` lines while Maps guides (with
`-n 1` and `-n 6`); the cluster switches to its navigation screen with the street, distance, ETA and destination
distance; the arrows against the maneuvers Maps shows (roundabout exit direction and count, ramps, forks); that the
cluster returns to normal when guidance or the session ends; that stopping and starting guidance without moving
brings the navigation page back (`/tmp/aa-hmi.log`: `NAVSTATUS 1`, a `NAVTURN` line, then `cluster screen 190019`,
with music `190019 -> 190020`; if `/tmp/aad.log` has no `nav turn` after the second `nav status 1`, the phone does
not repeat it and `aad` has to).

## Java runtime

- IBM J9 2.3 (`j9/bin/*23.so`), CDC Foundation 1.0 class library (`libjclfoun10_23.so`), about the Java 1.3 API, no NIO.
- Options: `-cp`, `-Xbootclasspath/a:`, `-Xbootclasspath/p:`, `-jxe:<file>`.

## Android Auto protocol

Field numbers and message IDs come from aasdk's `aasdk_proto/*.proto` (pinned in `tools/aa_deps.sh`).

- Frame: `[channel][flags][size16 BE]`, plus a 32-bit total plaintext size on FIRST fragments (flags FIRST=1 without LAST=2).
  Flags: CONTROL=4 (only `ChannelOpenResponse` on service channels), ENCRYPTED=8. At most 16 KiB of plaintext per frame;
  each frame is encrypted on its own (one TLS record).
- Message: 16-bit BE ID, then protobuf. Version request/response, `SSL_HANDSHAKE` and `AUTH_COMPLETE` are plaintext.
- The head unit is the TLS client (TLS 1.2, verify none) and presents aasdk's JVC Kenwood certificate signed by
  "Google Automotive Link". That certificate's validity uses UTCTime with a `-0700` offset, which strict DER parsers
  reject; `tools/aa_deps.sh` patches mbedTLS `x509.c` to accept it.
- Channels: 0 control, 1 input, 2 sensor, 3 video, 4 media audio, 5 speech, 6 system audio, 7 mic, 8 bluetooth
  (not advertised), 9 navigation status, 10 media playback status.
- Video: 480p = 800×480 H.264 Baseline, Annex B. The first media message is SPS/PPS without timestamp; later ones carry
  an 8-byte BE timestamp. Every media message is acked (`max_unacked` = 1).
- Input: rotary = scan code 65536 with a relative delta; buttons are Android key codes (ENTER 0x17, BACK 4, HOME 3, ...).
