# Emulator

`emu/` is a QEMU machine for the 3G High (`-M mmi3g`) and the 3G Basic (`-M mmi3g-basic`, below): the SH7785 with its on-chip devices, and in time the board's
chips as models of their registers and wire protocols, so the firmware runs unchanged. `emu/run.sh hnav-eu|hnav-us|hnav-cn|bnav-eu [ifs]`
boots the EU, US or Chinese High or the BNav; without a name it asks in a terminal and fails in a script. It takes the built card
(`out/build-hnav-eu/fw/card`, `FW=` another firmware directory; the stock `fw-<fw>/` when no card is built) with the
console on SCIF1 at stdio; Ctrl-A x quits. Without an `ifs` argument (or with `''`) the board boots what the flash
holds, as the IPL does: each reset loads ifs-root from 0x780000, or ifs-emg from 0x1c0000 when ifs-root has no
valid header, so an update written to the flash runs after its reboot. The Chinese ifs-root is too large for a `-kernel` boot
next to its unpacked copy, so it only boots from the flash, where the stored image stays in place. `SD=<img>` inserts an SD card. The NOR flash is `out/emu-hnav-eu/flash-card.bin` (`out/emu-hnav-eu/flash.bin` for stock),
which `emu/mkflash.py` builds from the firmware's partitions on first run and again when the card's efs-system is
newer, so `make fw hnav-eu` and the next run test the card's aad, adblink, A2DP and HMI changes. It keeps what the firmware
writes to it, so delete it for a fresh unit. With the card, PSSBSSProcess.sh starts `aad` and `adblink` from
`/mnt/efs-system/bin` as on the car.
The package is `.#qemu-mmi3g`: nixpkgs' QEMU (sh4 only) with the files under `emu/qemu/`. `emu/qemu/mmi3g.patch` holds
only the SH4 CPU fixes (QEMU fixes below; `emu/qemu/upstream/` has them as a patch series); every device, the INTC and
the flash live in our own files. `emu/qemu.nix` appends the board's `config MMI3G` to `hw/sh4/Kconfig` and a
`hw/sh4/meson.build` line listing every `emu/qemu/hw/sh4/*.c`, so a new source file needs no build edit.

The notes on aad, adblink, A2DP and Android Auto, and `A2DP.md` and `ANDROID-AUTO.md`, are about `main`.

It boots to the boot script's `fesh -i` shell, and srv-starter brings up pci-sh7785, devf-generic with the efs
partitions, io-net, devg-NVMEM and the Java HMI, which gets as far as its storage (`DSIStorageProvider` throws a
NullPointerException: no persistence yet).

A serial log from the car (`out/a2dp/serial-card1096-*.log` in the main checkout, not in git) shows the same boot on
real hardware and is the reference for what each step should print.

## Testing the card locally

`make fw hnav-eu` builds the card into `out/build-hnav-eu/fw/card`; `emu/run.sh` builds `out/emu-hnav-eu/flash-card.bin` (and on the first
run `out/emu-hnav-eu/hdd.img`, a few minutes) and boots it. Arguments after the first (the IFS, `''` for the card's) go to
QEMU. A run with the Bluetooth phone, call audio, keys and a phone on USB:

    mkdir -p out/emu-hnav-eu/wav
    PHONE=18d1:4ee7 emu/run.sh hnav-eu '' -monitor unix:/tmp/mon.sock,server,nowait \
      -chardev socket,id=serfpga1,path=/tmp/bt.sock,server=on,wait=off \
      -chardev socket,id=btpcm,path=/tmp/btpcm.sock,server=on,wait=off \
      -chardev socket,id=ioc,path=/tmp/ioc.sock,server=on,wait=off \
      -global mmi3g-fpga.audio-dir=$PWD/out/emu-hnav-eu/wav [-global mmi3g-fpga.audio-in=MIC.raw]
    python3 emu/btphone.py -s /tmp/bt.sock -c /tmp/btctl.sock --keys out/emu-hnav-eu/btkeys.txt \
      --pcm /tmp/btpcm.sock --wav-dir out/emu-hnav-eu/wav [--voice downlink.wav]

- The console is the shell (`cat /tmp/aad.log`, `cat /tmp/adblink.log`, `sloginfo`; no pipes). The HMI is up
  about 2 minutes into a boot; the Telephone screen shows the Bluetooth state some 45 s later.
- Keys and screendumps: `emu/ioc-key.py -s /tmp/ioc.sock -m /tmp/mon.sock tel wait:3 shot:/tmp/tel.png`
  (`keys` lists the names; `sk-se` and `sk-sw` are the lower soft keys, Answer and End call in a call). Waits
  are guest seconds; a key pressed while a popup still fades in is lost.
- `PANEL=1 emu/run.sh hnav-eu` opens the screen in a window and the control panel (`emu/panel.py`) in another, with
  the key lights the HMI sets. It replaces `-chardev ...,id=ioc`: the panel is QEMU's client and listens on
  `/tmp/ioc.sock` itself, so `ioc-key.py`, `ioc-vehicle.py` and `dtc.py` work next to it. Click or hold a key; scroll over a
  knob or drag the control knob's ring to turn it; click its cap to push it and drag the cap for the joystick;
  `emu-panel --help` lists the keyboard. The layout follows `mmi3g-fpga.car`, `PANEL=b8|c6|b8-facelift` forces one,
  and a right click changes it. Only `c6` has the DISPLAY key: a B8 switches its screen off in Setup > Display.
  - `b8` (A4/A5 B8, Q5; 8T0919609) and `c6` (A6 C6 4F1919611, Q7 4L0919611, A8 D3; also the other cars), 3G High and
    Basic: NAV, INFO, CAR, SETUP left and RADIO, MEDIA, NAME, TEL right, swapped on right-hand drive. Only the
    3G High knob has a joystick.
  - `b8-facelift` (8T0919611), 3G+: NAV, TEL, RADIO, MEDIA, MENU, BACK, CAR. MENU sends SETUP's bit here, a guess: this
    firmware has no other key for it. The A8 D4's 3G+ touch panel is left out, its TONE and touchpad have none.
- Pairing: `btphone.py -c /tmp/btctl.sock visible on`, `pin 0000`, `pair`; on "PIN entry required. Connect?"
  push Yes, type 0000 (`push` four times), `turn:-1` to OK, `push`. The flash keeps the pairing (run.sh does not
  snapshot it) and `--keys` the phone's side, so later boots need only `connect`.
- Calls: `ring NUMBER`, then `sk-se` answers; `dial NUMBER` and `answer` for an outgoing one; `sk-sw` or
  `hangup` ends it.
- A2DP: `btphone.py -c CTL a2dp` and `play`. With `ffmpeg` on its PATH btphone also has an AAC endpoint, which
  the card's default `pss_aac.cfg` picks; without it btphone is an SBC-only phone, which `pss_aac.cfg` serves
  with SBC in both directions (the car's connect tries AAC first); `touch /HBpersistence/a2dp_sbc` on the console
  before pairing makes PSS load `pss.cfg` (SBC only).
  Media > Source > Bluetooth device plays it: title, artist and album on the screen, the track's tone (440, 660,
  880, 1320 Hz, `--music WAV` instead) in `amp-sink6-NNN.wav`, the same with SBC and AAC. Next and previous, the volume knob's push (mute)
  and a source change reach btphone as AVRCP FORWARD, BACKWARD, PAUSE and PLAY; a held FAST_FORWARD or REWIND moves the
  position 10 s per second until its release (`scan playing`: the phone keeps reporting "playing" meanwhile, as some do); `next`, `prev`, `pause` and
  `stop` on btphone are the phone's own keys; `seek S` moves inside the track (the tone goes up or back down by 110 Hz); `--skip-gap OLD:SILENT[:NONE]` (`gap` while it runs) sends that many ms of the old sound, then of silence, then nothing at all
  after a track change or seek, as phones do (`aa-phone -g`, the same three values, for Android Auto); `--track-ms N` shortens the tracks (180 s), the phone goes on to
  the next at the end of each (AVRCP track reached end and track changed, the stream continues) and stops after
  the fourth (status stopped). After a pause or stop the phone streams silence until its SUSPEND 3 s later.
  btphone paces the stream by the guest clock from `--pcm`.
- Audio lands in `out/emu-hnav-eu/wav`: `amp-out-NNN.wav` is the mixed speaker output, `amp-sinkN-NNN.wav` what
  amplifier sink N adds to it (1 radio, 2 phone, ringtone and other announcements, 4 SDS), `<port>-NNN.wav` each FPGA port (`BT-Tr` channel 1 to the phone, 2 to the speakers;
  `MicINRefBTNad` the 8-voice capture), and btphone writes `phone-uplink-NNN.wav`, what the far end hears.
  `audio-in` is raw 16-bit 8-voice 11025 Hz (microphones on voices 5 and 6, 1-based); `--voice` an 8 kHz mono
  WAV, otherwise the phone sends a 1 kHz sine.
- CPU load: `nice -n -3 ksh -c 'while [ $SECONDS -lt 20 ]; do :; done' &` on the console spins at priority 13 for 20
  guest seconds (`on` is not on the unit; `slay -P <prio> -T <tid> <name>` changes one thread). A2DP and Android Auto
  media keep playing through it (2026-12-22; before, 19 s of silence in `amp-sink6`), Bluetooth also with
  `-n -5` (15, the HMI's level); with `-n -6` only AAC on the High does; `aad`'s stall recorder, which
  fires after 4 s, costs gaps of 30 to 230 ms with it.
- QEMU's device log (`most:` and `audio:` lines) needs `-d unimp,guest_errors -D unimp.log`.
- The guest runs with `-icount shift=2,sleep=on` and halts while procnto is idle (Timing); `-machine fast=off` turns
  that off and gives the same guest timeline in every boot. `ICOUNT=0` runs it
  in real time, which boots on devbox but not on a slower host (the HMI's 5 s DSIStartup wait fails on a laptop
  core with the host otherwise idle); any other value is passed to `-icount`.

A phone on USB (Android Auto, adblink): `PHONE=vid:pid` (from `lsusb`) or `PHONE=<bus>-<port>` attaches the host
device by its port, so it stays attached when it comes back in accessory mode (18d1:2d0x). With `vid:pid` the phone must be
plugged in before `run.sh` starts; with `<bus>-<port>` it can come later. In both cases QEMU needs write access to its `/dev/bus/usb` node. On NixOS, in the host
configuration (04e8 stands for the phone's own vendor ID; 18d1 covers Google phones and every phone in accessory
mode):

    services.udev.extraRules = ''
      SUBSYSTEM=="usb", ATTR{idVendor}=="18d1", MODE="0660", GROUP="users"
      SUBSYSTEM=="usb", ATTR{idVendor}=="04e8", MODE="0660", GROUP="users"
    '';

Then: unlock the phone, USB debugging on (adblink's route), `adb kill-server` on the host (an adb server or
gvfs-mtp holding the phone blocks QEMU's claim), boot with `PHONE=`, and on the console `cat /tmp/adblink.log`
and `cat /tmp/aad.log`. Expected, as in ANDROID-AUTO.md "RAM test over the relay" with the flashed daemons:
adblink `usb insert devno 1 ... class ff/42/1`, the AOA switch, `usb remove`, then the accessory `18d1:2d01` in
`aad.log`, the session and the projection on the screen.
A simulated iPhone for CarPlay (`emu/iphone/`): boot with `IPHONE=1`, install an identity from the SD card (CARPLAY.md;
a throwaway one will do, the phone takes any whose key fits), then

    IPHONE=1 emu/run.sh hnav-eu '' -global mmi3g-dm642.real=on
    nix run .#emu-iphone -- out/emu-hnav-eu/iphone.sock

plugs it in and Ctrl-C pulls it out. It goes through the mode switch, "Trust This Computer?", iAP2 and AirPlay as the
phone, sends test pictures and a tone, and prints what the car does, each key included. `--scenes` sets the pictures:
`moving@30x10 moving@0x5 large@6x6` is 10 s at 30 a second, 5 s without any, 6 s of large ones at 6 a second. Key frames
come only at a clip's start and when the car asks. `--steps` is what the phone does once the session runs, `--under-way`
what it did before: `--steps "wait:10 next seek:100 turn:1:350:Main_street siri:4"`; `--help` lists them. What the car's
microphone sends in Siri and calls is in `out/emu-iphone/microphone.wav`. Not in it: Apple's check of the identity,
CarPlay's own screens. It talks to QEMU's `usb-redir` and needs unprivileged user namespaces for its network. It
was written from `cpl`'s side of the protocol and is under the GPL-3.0 like it, so it stays off `source`.

With a wireless adapter (2026-12-21, `PHONE=1-1`, plugged in after `hold: the unit has started`): `aad`
switched it (`aoa: devno 1 is held by adblink, asking it to switch` while adblink looked for an adb interface, then
its own attach), `18d1:2d00` came back 0.6 guest seconds later and the session ran: version 1.7, TLS, service
discovery, video start and focus, `display android auto`. The adapter leaves accessory mode about 3 s after the switch when
nothing talks to it, so usb-host scans the port every 250 ms instead of 2 s.
A Pixel 9a on `PHONE=1-1` (2026-12-22): the projection replaced the placeholder within a second of `display android
auto` once the capture model wrote the DSP's picture id (NV18 video capture below). A flash with an `aad` from before
its in-place AOA request (121153387e) leaves the phone with adblink (`attach failed: 16 Resource busy`);
`echo 1 1 > /tmp/aad.aoa` on the console makes adblink switch it.

Android Auto audio without a phone. `aad` talks to the phone over TCP when started with `-c host:port`, and IP
over MOST bridged to slirp reaches the host at 10.0.0.20; `aa-phone` (`tools/aa-host.sh`, then
`out/aa-host/aa-phone`) plays the phone there: TLS server with the head unit's certificate, service discovery,
the media (4), guidance (5), system (6) and mic (7) channels, tones paced by `aad`'s 1 s pings (the guest's
clock, so `-icount` needs no care), and the mic it receives saved as a 16 kHz WAV:

    emu/run.sh hnav-eu '' -chardev socket,id=ioc,path=/tmp/ioc.sock,server=on,wait=off \
      -netdev user,id=most,net=10.0.0.0/24,host=10.0.0.20 -global mmi3g-fpga.most-netdev=most \
      -global mmi3g-fpga.audio-dir=$PWD/out/emu-hnav-eu/wav -global mmi3g-fpga.audio-in=MIC.raw
    out/aa-host/aa-phone -o out/emu-hnav-eu/wav/aa-mic.wav wait:4 guide:3 wait:8 media:0 wait:30 guide:3 wait:8 \
      voice:1 mic:4 guide:3:700 wait:8 voice:0 stop:media focus:4 wait:4 quit

- With the radio playing, on the console: `touch /tmp/aad.hold`, `slay aad`, then
  `sh -c "/mnt/efs-system/bin/aad -v -C 2 -W 0 -n 6 -c 10.0.0.20:5277 > /tmp/aad.log 2>&1" &` (fesh takes no
  `2>&1`). The session is up about 10 guest seconds later; `cat /tmp/aad.log` and `cat /tmp/aa-hmi.log`.
- Steps run in guest seconds: `guide:S[:HZ]` and `system:S[:HZ]` stream S seconds (default 880 Hz),
  `media:S[:HZ]` asks for audio focus and streams (0: until `stop:media`), `voice:1|0` the voice session,
  `mic:S` opens the mic, `focus:N` an audio focus request, `-v` logs the frames.
- `nav:EVENT:METRES` sends a turn to the right for the cluster (event 4 is a normal turn), `nav:0` ends guidance; the `cluster:`
  lines of `-d unimp` show the result.
- `-V CLIP.264` adds the picture: the clip (Annex B, 800x480 Baseline level 3.1, starting with SPS, PPS and an IDR)
  loops at 30 fps of the guest's clock on the video channel and starts over at each video focus. Without it the video
  channel stays closed and the MMI never shows an Android Auto picture. `play`, `pause`, `next` and `prev` are the
  phone's own keys. The session starts once the unit has (`hold: the unit has started`, 60 to 90 guest seconds into
  a boot). A clip: `ffmpeg -f lavfi -i testsrc=size=800x480:rate=30:duration=20 -pix_fmt yuv420p -c:v libx264
  -profile:v baseline -level 3.1 -b:v 600k -maxrate 800k -bufsize 400k -x264-params slices=1:keyint=600:ref=1
  -bsf:v filter_units=remove_types=6 -f h264 CLIP.264`. The pictures have to follow the first one at once: a gap of
  4 s there starves io-media's probe and `iom play` never comes (placeholder stays, 2026-12-22).
- The probes of ANDROID-AUTO.md ("Probe tool") run the same way after `slay aad`, without aa-phone; `MIC.raw`
  with tones on voices 5 and 6 (1-based) is what `aaudio rec` and `aad`'s mic (channel index 5) hear.

Results (card of 2026-12-19, radio playing, `amp-out` at 47, a -17.8 dBFS tone):

| Case | HMI / AudioManager | `amp-out` | Car |
|---|---|---|---|
| `aaudio -c 117 play 0,1 ...`, and an `aad` guidance prompt (`AM NAV 116`, so 116) | `START`, `F`, `ACTIVE 1xx 1`, `FADED`; on release `ACTIVE 12 1`, `STOP` | the running source's sink (1 radio, 6 Android Auto) to 30 in 130 ms (-17 dB), NAV1 on sink 3 at 59, the prompt at -19 dBFS; back to 47 over 200 ms when `aad` releases, 1 s after the prompt (`speech.idle`) | the same AM lines (`car-native3`); the depth was not measured |
| `aaudio -c 113 -c 112 play 0,5 ...` | 112 `START` then `STOP` and `ERROR 112 2` at once; 113 granted, the mic capture and the amplifier's source 1 start | silent, the radio unchanged | 112 stopped 0.3 s after its start |
| `aaudio -c 21` / `-c 20 play 0,0 ...` | the radio `STOP 12`, M51D on sink 6 | silent | silent |
| `aaudio -c 20 -m 2 play 0,0 ...` | as above, `dm642: routes 1:1:2` | the tone on sink 6 | not run yet |
| `aaudio -c 113 rec 1,0 11025 8 5 ...` | 113 granted; the input's peaks (5999) on channels 5 and 6, 0 elsewhere | | not recorded |
| `aad` voice session (`voice:1`, `mic:4`) | `R 113`, `R 117`, speech on 117 | the source lowered as for guidance, the reply at -19 dBFS | `R 113`, `R 117`, the music paused (`player: pause`), the Assistant hears |
| `aad` mic | 113 | | `aa-phone` gets 16 kHz with the input's peak (about 5950) |

Android Auto media plays: the phone's media start makes `aad` ask for the source, the HMI selects it, MME inserts
`/dev/aad/player` (`androidauto`, storage type 30) and io-media plays it through the PCM codec (0x100, config
+8 48000) into `amp-sink6-NNN.wav` (`aa-phone media:0`: 600 Hz, 0 dropped, 0 underruns). Before the codec
config size and context fixes above, the graph failed with `MME:_play: Could not iom_play`.

## Installing the card through the SD update

The card goes onto a stock unit the way FLASHING.md does it on the car:

    rm -f out/emu-hnav-eu/flash.bin out/emu-hnav-eu/flash.secsi
    emu/mksd.sh
    FW=fw-hnav-eu SD=out/emu-hnav-eu/sd-card.img emu/run.sh hnav-eu '' -chardev socket,id=ioc,path=/tmp/ioc.sock,server=on,wait=off \
      -monitor unix:/tmp/mon.sock,server,nowait

With `emu/ioc-key.py`: `setup+back:6` opens the red engineering menu (Train Version empty, MU Software 0187;
on the first boot of a new flash it shows "Not yet initialised" for several minutes), `sk-se` Update,
`turn:-2` and `push` SD 1 ("mmi3g-endgame"), `push` Standard, `push` the device selection (MU9307 "S"; DVD,
MuINIC, MuIOC and MuGPS N/A), `turn:-12` and `push` Start download, `turn:1` and `push` Start. "Please stand
by... Process will continue after Reboot": the SH4 sends OnOff byte 7 = 7 and reset reason 3, the IOC resets the
MU and reports the SWDL request in the boots that follow, so each starts in system state 45 with IOCBoloMode 0,
as on the car. The stock firmware then shows "Unable to read Metainfo, Errorcode 0" and needs Retry once, as on
the car. ifs-root (37 MB) and efs-system (21 MB) flash in about 16 guest minutes; the MU then restarts, the card
shows the device summary (MU9307 OK, the others "-") about 45 s after state 13, and after its 8 s runs Continue
and Abort documentation by itself: state 9, reset reason 0x11, which ends the IOC's SWDL request, and the next
boot is a normal one (state 14) into Radio FM. `cat /etc/version/*` gives ifs-root and efs-system 2001, `pidin -p
aad` and `pidin -p adblink` show both running from `/mnt/efs-system/bin`, and the flash image holds the card's
ifs-root byte for byte.

From the card to a newer card the whole update runs without a key after Start: the card's update boot reads the
metainfo without the Retry popup (at the point where stock shows it), flashes, and finishes as above
(2001 to 2002 tested).

The BNav takes its card the same way (stock K0260 to 2001 tested, SD image from `emu/mksd.sh out/build-bnav-eu/fw/card`):
the device selection lists MU9304 "S" with only ifs-root and efs-system "Y", stock needs the one Retry, both flash in
about 7 minutes of wall time, and the unit comes back into Radio FM by itself. The flash then holds both images of the card
byte for byte, with IPL, FPGA, ifs-emg and efs-extended unchanged, and Bluetooth audio works on it.

The card's own update boot with no SD card in either slot runs its 15 automatic retries and then shows the stock
"Unable to read Metainfo, Errorcode 0" popup, 10 to 13 minutes of wall time (about 5 to 7 guest minutes) after its
startup: each failed read takes some 20 to 25 guest seconds before the error, not the 2 s between retries. Stock
under the same conditions shows the popup at once, and after Retry "Reading Metainfo..." takes as long before the
popup comes back.

The IOC path, with disc 1 of the K0257_6 update (`B8 firmware package to 0257_6.rar`, `0257_6 - 5th/1`, MuIOC
application 1546, bootloader 789; the car's copies of the discs lack `MuIOC`) on an SD image and `app=1290` on the
`ioc` chardev so Standard selects MuIOC: the first update boot reads the metainfo without the Retry popup and, as
MuIOC has `NeedMuIocBoloMode`, sends reset reason 4; the model starts its bootloader and the next boot logs
IOCBoloMode 1 in state 45. That boot never opens ch 7 (the SH4's ch 0 frames keep `07 00`), stages nothing in
`/HBpersistence/SWDL/IOC`, and after about 4 minutes shows "Device not reconnected: MuIOC" (Retry, Continue
download, Interrupt complete download). Continue download reboots into the same popup; Interrupt complete download
gives a summary with MuIOC and MuINIC NOK, and Continue and Abort documentation lead to a normal boot that still
reports IOCBoloMode 1, as the model leaves its bootloader only on a KWP ECUReset. What the IOC client
(`CSWDLIocClient`, the jobs `CHBJobIOCErase`/`Program`/`Verify` on `/dev/ipc/ch7`) waits for in the bootloader boot
is open. The SWDL reads a module's installed version
from the version file in the flashed image (`etc/version/*-version.txt`, which `make fw hnav-eu` writes from
`version-hnav-eu.txt`), not from metainfo: a card whose metainfo alone is bumped flashes and then shows NOK
("2001 -> 2001"), and the card keeps that summary on screen.

## The board

- RAM: 512 MB of DDR at 0x40000000; 0x48000000-0x4fffffff also shows at 0x08000000, where the IFS loads. The IPL
  hands startup 128 MB @0x08000000, 128 MB @0x40000000 and 256 MB @0x50000000, the last 31 MB of which `-n31M`
  keeps as NVRAM (0x5e100000), the same lines and total (504365056) as the car.
- Startup sets PASCR.SE, 32-bit physical addressing: TLB entries keep all 32 bits of the PPN. P1/P2 still drop the
  top 3 bits instead of going through the PMB the IPL set up.
- Flash: 128 MB at 0, a CFI AMD-command-set part with 256 KB sectors and a 16-bit command interface, which is how
  devf-generic ends up driving it (16-bit program cycles at 0xaaa/0x554; the car has two interleaved x16
  chips). The part's Secured Silicon sector (AA/55/88 enters, AA/55/90/00 leaves) holds a 128-byte key
  MMI3GApplication's SWDL compares with its own copy (`CASWDLAccessSecSi`, "OTP content failed the sanity check",
  error 148 after the update's reboot); `emu/mkflash.py` writes it beside the flash as `<flash>.secsi`, taken from
  the IFS after the "SecSi: overpoll error locking secsi" string, and run.sh passes it as
  `-global mmi3g-pflash.secsi=` (`mmi3g_pflash.c`, a copy of QEMU's `cfi.pflash02` with the SecSi sector, the PPB
  read and the deferred write-back). Before each sector erase devf-generic enters the PPB command set (AA/55/C0), reads
  the sector's protection bit (DQ0, 1 = unprotected) and leaves with 90/00; the model answers 1. Without it the
  read returned flash data, and a sector whose first byte was even failed with `DCMD_F3S_ERASE failed`. The model
  writes changed 512-byte blocks back to the image 10 ms after a write (and on reset and when QEMU stops), not
  per programmed word: per-word writes left the update programming at about 8 KB/s. As on the car, devf-generic mounts the efs partitions read-only (`-R`) and MMI3GApplication runs
  `mount_efs_rw.sh` (`mount -u`) only on its production path (`/HBpersistence/SWDL/checkFfsWriteableAlways.txt`
  present and `checkEfs.txt` not writable). In normal operation the flash stays read-only, and production has
  already left `EarlyPersistencyFiles` and `NormalPersistencyFiles` there, which MMI3GApplication's
  `readOnlyReady()` waits for. The factory image predates that, so `emu/mkhdd.py`'s first boot (it also formats the
  HDD) writes the flash: `mount -u` before the format, the stock `/usr/bin/adb_prep.sh`, and `mount -ur` once
  PSSBSSProcess has created `/addr_ul/oadb_simuCS.dbf` and been stopped. `/addr_ul` is lnAll's link to
  `/HBpersistence`; the car has that database from production, and without it DataService fails, `SAM_Run` with
  it (`--> ERROR running SAM.` on the console) and PSSBSSProcess exits. The same boot writes
  `/HBpersistence/bdaddr.txt` from the adjust data (below), as production does. `emu/run.sh` reruns it whenever
  it rebuilds the flash. The efs partitions use 256 KB units. efs-persist is the factory image the
  update package carries outside metainfo (`3/MU9308/efs-persist`, `fw-hnav-eu/efs-persist.efs`):
  `/HBpersistence` with the `Splashscreen.png` link layermanager draws. Erased efs-extended gets an empty filesystem
  from mkefs, as `checkPersistence` would otherwise format it with a `flashctl` the IFS lacks, plus the update's
  `sss/general` (metainfo `[sss\general\0\default\Dir]`, installed to `/HBpersistence/sss/general`, which
  `/mnt/sss/general` links to): `pss.cfg`, SSSProcess's `default.cfg` and the speech data. mkflash takes such trees
  as `<partition>/<path>=<dir>`; `fw-<fw>/sss/general` comes from `tools/stock_fw.sh`.
- Adjust data: production writes a `BIOSCTRL` block with the unit's adjust data (BT and WLAN addresses, gracenote
  key) that the update package lacks. dev-adjmanager looks for it from the last 256 KB sector down (sector 0 never),
  at sector +0 or +0x10. Header, big-endian: block size at +8, adjust area offset at +0x14 and end at +0x28, a CRC
  over [0, 0x18) and [0x28, size - 4) in the last word. The area chains 12-byte headers {flags (bit 0 valid, bit 1
  clear, bit 24 unread), length, next (0xffffffff ends)}, each followed by a payload whose first word is the CRC of
  the rest. The CRC is MSB-first with polynomial 0x04c11db7, seeded with the inverted first word and inverted at
  the end. `GetFile` (devctl 0xc08c0501) writes the payload to `/tmp/adjustData` for COnOffPresCtrl: version at
  +8, BT address at +12, WLAN address at +18. `emu/mkflash.py` puts the block at 0x7f00000, above efs-persist,
  with `bdaddr=` (00:1C:D7:3A:00:01 by default); without it dev-adjmanager logs `DevAdj_GetFile: no valid adj data
  found`, which the car's slog never shows.
- PCI: the SH7785 PCIC with config access through PAR/PDR (master abort in the status register) and the local
  windows 0xfd000000 (PCIMBR0), 0xc0000000 (PCIMBR2, 512 MB) and I/O at 0xfe200000. pci-sh7785 uses the 32-bit map,
  so devices sit at PCI 0xc0000000.
- PCI devices as on the car: FPGA in slot 0, the NV18 graphics chip (10DE:0187: 16 MB registers, 128 MB VRAM
  prefetchable) in 1, the Philips ISP1561 USB host (two OHCI 1131:1561, one EHCI 1131:1562) in 2, the
  TI DM642 DSP (104C:9065) in 4.
- ISP1561 (`mmi3g_usb.c`): QEMU's OHCI and EHCI with the car's IDs, BAR sizes (OHCI 4 KB, EHCI 256 bytes, so
  pci-sh7785 puts them at 0xd63ff000, 0xd63fe000 and 0xd63fd000 as on the car) and Min_Gnt/Max_Lat. The EHCI has
  2 ports, each OHCI one as its companion (port 0 function 0, port 1 function 1); a full- or low-speed device goes
  to the OHCI through PORT_OWNER. `usb` lists USB 0 (EHCI), 1 and 2 (OHCI). usbPowerMonitor
  (`num_rootports=1`) polls once a second OHCI function 0 HcRhPortStatus[0] (BAR +0x54) bit 19 and EHCI PORTSC0
  (BAR +0x64) bit 5, the overcurrent change bits; `num_rootports=2` adds OHCI function 1. On a set bit it logs
  `Overcurrent`, writes the ports back and after 10 retries switches them off for `switch_off_interval`. No
  sysregs or FPGA line is involved and QEMU never sets the bits. Its `OVERCURRENT_DETECT` devctl comes from a
  client waiting for that event, as on the car.
- USB stick: `-drive if=none,id=stick,format=raw,file=stick.img -device usb-storage,drive=stick,id=st` (FAT32 in
  an MBR partition). io-usb reports it to vdev-medialaunch, which starts devb-umass from `umass-enum.cfg`'s
  catch-all MSD line (`/dev/umass/usb100`, `usb100t12`), mounts it at `/mnt/umass100t12` and prints
  `ADD_USB_MSD_/mnt/umass100t12`; mme-update runs its rules (USB_STICK, NOT_SW_UPDATE, NOT_NAVI_UPDATE) and links
  `/fs/usb0`, and the MME inserts the media store `/fs/usb0` (MSS devb, storage type 2, named after the volume
  label). Hot-plug with `device_add usb-storage,drive=stick2,id=st2,port=1`: without `port` QEMU puts a usb-hub
  on the last free port first. `device_del st` gives `REM_USB_MSD_`, devb-umass exits and `/fs/usb0` and the
  media store go. The MME does not scan the store by itself (`last_sync` 0, no `library` rows); the HMI asks for
  that. From the shell, `/mnt/efs-system/bin/mmecli` and `resync_mediastore <msid> 7` fill `library` with the
  files and their ID3 titles (`qdbc -d mme "select fid,msid,title,filename from library"`).
- Host USB devices: `.#qemu-mmi3g` is built with libusb (`usb-host`). `PHONE=vid:pid` or `PHONE=<bus>-<port>` (the
  sysfs name, `1-11`) makes `emu/run.sh` attach `-device usb-host,id=phone,bus=usb-bus.0,hostbus=B,hostport=P`:
  by host port, so the device stays attached when it re-enumerates with other IDs (a phone switched to AOA comes
  back as `18d1:2d0x`). `PHONE=<bus>-<port>` needs no device on the port at start. `guest-reset=false`: the
  guest's port reset is not passed on, since the host kernel already reset the device when it enumerated it, and
  a wireless adapter answers a second reset by leaving accessory mode. The patch's `host-libusb.c` hunk
  scans every 250 ms and closes the open device when the port shows another bus address, so a switch faster than the 2 s scan still
  reaches the guest as a removal and an insertion. A host smartcard reader (058f:9540, full speed, so on the OHCI companion) reached io-usb
  and adblink logged `usb insert devno 1 gen 0 058f:9540 class b/0/0 if 0`; `info usb` on the monitor lists it
  as `ID: phone`. The user running QEMU needs write access to `/dev/bus/usb/B/D` (udev rule in "Testing the card
  locally"), and nothing on the host may hold the device (an adb server, gvfs-mtp).
- The AMI (Audi music interface, the glovebox socket) is not USB for an iPod: `io-fs-media -d
  ipod,transport=ser:dev=serfpga3:noreadloop,playback` speaks Apple iAP over FPGA UART 3 (57600 baud). The firmware
  has no authentication coprocessor module, so the driver never authenticates and uses no digital audio (lingo
  10 needs one): the iPod plays to its analog line-out, which the AMI cable takes to the MU's audio ADC and from
  there over TDM to the INIC and MOST (`RUAuxIn`, `eSRC_AUXIN`). The SH4 does not see that audio. No detection
  pin exists (the 09324A FPGA configuration has no iPodDetect/iPodCharge sysregs): the driver finds the iPod by
  polling iAP, `/fs/ipod0` is always mounted, and the MME's pathmonitor checks the slot (slottype 4) every 2 s.
- `mmi3g_ipod.c` is a virtual iPod on UART 3 (when no `serfpga3` chardev is given and `ami` is `ipod`). The
  driver's session: IdentifyDeviceLingoes (0/0x13, lingoes 0x19), RequestLingoProtocolVersion (0/0x0f) for lingoes
  0, 4, 3 and 10, GetiPodOptions (0/0x24), lingo 3 0x03 and 0x1e, EnterRemoteUIMode (0/0x05),
  SetPlayStatusChangeNotification (4/0x26), name, serial, software version and model (0/0x07, 0x0b, 0x09, 0x0d),
  colour and mono display limits (4/0x39, 4/0x33), the 166x76 RGB565 Audi splash through SetDisplayImage (4/0x32,
  500-byte chunks), GetPlayStatus (4/0x1c) and the current track (4/0x1e); then it polls RequestRemoteUIMode
  (0/0x03) every 2 s. The MME then inserts the store (`MSS "ipod"`, storage type 8, the iPod's name and serial
  as identifier). Framing: `0x55 len lingo cmd data checksum` (len 0 and a 16-bit length for long packets; lingo
  4 commands are 16-bit), the checksum the negated sum after 0x55; ACKs are 0/0x02 `[status][cmd]` and 4/0x01
  `[status][cmd16]`. The model answers the general lingo, every lingo 3 command with an ACK, and the extended
  interface: database categories (playlist, artist, album, genre, track, composer) with select, count and records,
  play status, track strings, PlayCurrentSelection, PlayControl, shuffle, repeat, the playing list and position
  notifications every 500 ms while playing. Its library is 6 tracks in 3 albums and playlists "Emu iPod" (all),
  "Road Trip" and "Chill". While playing, it writes its line-out to `<audio-dir>/ipod-NNN.wav` (44.1 kHz 16-bit
  stereo): `-global mmi3g-fpga.ipod-audio=FILE` (a WAV or raw 16-bit stereo file, looped) or a sine per track.
  `-d unimp` logs each packet (`ipod: <- lingo/cmd`, `ipod: -> lingo/cmd`). From the shell, mmecli's
  `resync_mediastore <msid> 7` walks the iPod by category counts and selections only (ResetDBSelection,
  GetNumberCategorizedDBRecords, SelectDBRecord, SelectSortDBRecord): `library` gets a row per track under
  `/Music/Genres/item~N/item~N/item~N/` (genre, artist, album) and `/Music/Songs/item~N`, without names or
  titles. `newtrksession l "select fid from library where folderid=<Songs>"`, `settrksession <id>` and `play`
  then send PlayCurrentSelection and read title, artist, album, genre, composer and date of the playing track;
  mmecli's time follows the iPod's notifications. `next` sends PlayControl 1 (play/pause), selects the
  playlist again and plays the next index with PlayCurrentSelection.
- The AMI reports its cable through the IOC: FBlock 0xFB 0xD11, a u16 code (MMI3GApplication's
  `CIOCPresCtrlAmiCable`) published as persistence key 0x24 in namespace 3, which `CPMedialist` reads ("Got new
  cable code information"). Codes: 0 no AMI, 1 iPod with USB, 2 AUX 3.5 mm, 3 old iPod, 4 USB, 6 MTP with USB, 7
  Zune, 8 CEA-2017, 9 Bluetooth, 10 AUX AV, 11 iPod VW, 12 iPod, 0xfe unknown, 0xff no Mitsumi. For an iPod the
  media list adds no device of its own (the iPod comes as an MME store); AUX cables add a virtual device of type
  RAW; the others are unsupported. `-global mmi3g-fpga.ami=none|ipod-usb|aux|usb|av|ipod` (default `ipod`) sets
  the code, `ioc-vehicle.py ami=N` changes it at run time (a Status telegram if the SH4 registered for it).
- AUX (cable 2 or 10): Source lists "External audio input"; selecting it makes MMI3GApplication sync-init the
  MME FBlock (0xC9, label c901), connect amplifier sink 6, set InputGainOffset (0x450 `06 00 fe`, -2 dB) and
  io-media send the DM642 mixer route command 0x0814: five `{output, on, input}` u32 triples at mixer block +0,
  then command 20. AUX routes output 1 from input 3 (`1:1:3`), the ADC's TDM slot. `mmi3g_aux.c` feeds the ADC
  while that route is on, the cable is AUX and FPGA top +0x08 has InicTdmEn (bit 8) and Dsp0TdmEn (bit 9): 44.1
  kHz stereo through the MME source, from `-global mmi3g-fpga.aux-in=FILE` (WAV or raw 16-bit stereo, looped) or
  a 440 Hz tone at -12 dBFS. `-d unimp` logs `dm642: <ms> routes ...`, `aux: <ms> DSP route from input 3 on/off`
  and `aux: <ms> ADC to DSP input 3`. Sink 6 then records the tone at the HMI volume (step 47 and the -2 dB gain:
  peak 1031 of 8192).
- DM642, the media DSP behind io-media-nvidia (`/dev/nvdsprm0` is devg-NVTS, its driver; the NV18's own media
  engine at BAR0 +0x200000 is only initialised by NVRM). The PCI interface as in TI's C6000 PCI guide: BAR0 a 4 MB
  window into DSP memory paged by DSPP (bits 31-22 of the DSP address), BAR1 the DSP's 8 MB register space at
  0x01800000 with the host registers HSR (+0x41fff0: bit 0 interrupt pending, write 1 to clear; bit 2 masks),
  HDCR (+0x41fff4: bit 0 warm reset, bit 1 DSPINT) and DSPP (+0x41fff8); BAR2 the same three in I/O space. Memory
  is 256 KB L2 at 0 and 32 MB SDRAM at 0x80000000 (EMIF CE0). NvElfLoader runs once and exits, as on the car: warm
  reset, EMIF setup, then the `{addr, size, data}` records of `NvDspCodecs.elf`'s `.nvidia.dspcode` (C64x code)
  into L2 and SDRAM with the CPU held in reset; devg-NVTS memtests 0x80001000. No DSP code runs; the model answers
  as the firmware would:
  - Boot: devg-NVTS writes 0xc0c0 to 0x80000000 and sets DSPINT, then polls +4 for `0xbabX` and reads the
    0x80-byte boot block: +0x0c the queue count, from +0x10 16-byte entries `{u8 dir, u8 prio, u16 len, msgs,
    write index, read index}` (DSP addresses in the first 4 MB page), dir 0 host to DSP, 1 DSP to host. +0x78
    points at a 0x48c-byte status block that io-media maps: +0x464 a counter the DSP keeps moving, +0x468 set
    while io-media's watchdog is on (with it set and the counter still for 2 s, io-media restarts the DSP).
  - Messages are 48 bytes: u16 id, u16 sequence, then data; devg-NVTS puts the client's OCB at +0x10 and every
    message on the dir 0 prio 0 ring, then DSPINT. Ids with 0x4000 want a reply, `(id & 0x3fff) | 0x80` (`| 0x40`
    is a failure), on the dir 1 prio 0 ring with +0x10 echoed and the PCI interrupt raised; the 0x3000 group
    (devg-NVTS's own) answers on prio 1 instead. io-media's init: 0x1700 start watchdog (+8 period in ms), 0x26
    API version (reply +8 = 1005), 0x800 open mixer (reply +4 handle), 0x802 mixer info (reply +8 its DSP
    address, +0xc u16 size), 0xfd stop watchdog. Other ids are answered with their data unchanged.
  - Codecs and clocks (`mmi3g_dm642_media.c`): the group (id & 0x3f00) is the codec type (0x100 PCM, 0x200 AC3,
    0x400 MP3, 0x500 MPEG-4, 0x600 MPEG-2, 0x900 WMA, 0xa00 MP3 encoder, 0x1000/0x1100 H.264, 0x1200 DTS, 0x1300
    AAC, 0x1500/0x1600 SBC) or 0xb00 for an AV sync clock; the low byte is the command. 0 load answers +4 the
    context (2-17) and +8/+0xc a block in DSP memory and its size (codec config, or the clock's 64-bit 90 kHz time
    at +0). io-media's configure compares that size with its own config struct (0x2c for PCM: +8 the rate, +0xc
    bits and channels, which the model plays at; 0x2c for AAC, +8 the rate; 0x2c for WMA, below) and fails on a mismatch (`Struct size mismatch in configure
    call, DSP side = 0x100, Host side = 0x2c`, then "Unspecified error."). devg-NVTS maps a handle's DSP memory under the key 0x40 + handle,
    so a codec context of 1 collides with the mixer's handle 1 and its map fails (0x203, then io-media writes
    through NULL); contexts start at 2.
    1 unload, 2 init answers the ring size in +8/+0xc (the smaller is used), 4 start, 7 abort, 8 configure (the
    host wrote the block), 9 end of stream (+8 the data bytes the host wrote since the codec start or the last abort, i.e. the
    track's audio size after a plain play; answered with +8 = 0 once those bytes are decoded and played; the end
    record (tag 9) usually follows in the ring, the model takes either as the end), 29 attach ring (+8 the
    context). Clocks: 4 start, 7 stop, 24 attach codec (+8), 25 speed (+8 = speed * 4), 26 detach.
    A clock stop aborts the codecs attached to it: an end of stream still pending is answered with +8 = 1 before the
    stop is answered, and one that comes after the stop, until the codec's abort or start, gets 1 at once. That is the
    DSP's video task (0x80786ec4: 36 is the clock's stop, 0x807873f4; 9 the end of stream, 0x80787248; its state at
    +92: 2-4 ending, 5 stopped) and audio task (0x80784040, same states), and the clock task answers its stop only when
    both have (0x8079f338). Car logs have both orders on H.264 (`ccmd type=1000 cmd=4009 ... ra=1` before and after
    `acmd cmd=4007`), with the graph closed 0.1 s later. Until 2026-12-28 the model left such an end of stream
    unanswered: io-media waited for it holding its lock, so after Android Auto closed (the feed's end of file races
    `aad`'s stop) or another file was chosen in the last seconds of a track, the song time stood still, `aad` never
    logged `iom stopped` and no later graph started.
  - io-media starts a track with codec start, clock attach, speed 4, clock start, speed 0, then about 0.5 s later
    clock stop (0xb07), 0x840b, codec abort (0x407) and speed 4 again, and never starts the clock or the codec a
    second time; next, previous and a seek send the same stop, abort and 0x840b, pause sets speed 0 and resume
    speed 4. So a codec plays at its clock's speed whether the clock is started or not, and abort only flushes.
    The HMI's Control wheel (Control soft key) has rewind, pause, forward, previous, next, MIX, INFO and RPT; the
    hard `next` and `prev` keys only change tracks, held or not. Holding Forward sends clock stop, codec abort,
    speed 0x40 (16x) and 0x840b and streams the file from the current position at that speed (the model plays it
    as fast; the sink keeps up only with part of it, so a 40 s scan is about 3 s of audio); past the end it sends
    end of stream (+8 the bytes since the abort) and goes on with the next track. Rewind sends speed -0x40
    (0xffffffc0, signed) and then unloads and reloads the codec and plays on from the earlier position (in a
    60 s test track 10 s in, 5 s of Rewind went back to the start, the tone stepping back from 1100 to 1000 Hz).
    Once, rewinding from 10 s into a track, io-media sent end of stream (+8 0x1d64) instead and the HMI stayed at
    0:00 "Rewind" because the model then waited for an end record that never came; four later rewinds took the
    reload path, so it is not reproduced with the byte count rule (the unanswered end of stream after a clock stop,
    above, may have been the cause). Repeat (Off, Folder, Track) and MIX (shuffle)
    are host-side: with Track the same file is loaded again after its end of stream, with MIX `next` played a
    four-track folder as 1, 3, 2, 4, 1, 3, and the DSP sees nothing but the usual unload, load and start.
    0x840b (codec) and 0x8817 (mixer, +4 1, +8 1) carry 0x8000 and no reply flag, on their own client handles;
    the model ignores them and io-media does not wait for them.
  - A codec's data ring is host memory: io-media opens a devg-NVTS channel with the codec's context, and devg-NVTS
    sends 0xf01c (0xf01b for encoders, context | 0x80000000) on prio 0 with +2 and +0x18 its channel index and
    +0xc the ring's physical address, and waits for 0x309c on prio 1: +4 the channel index, +8 and +0xc where
    the write and read byte offsets live, as DSP addresses in SDRAM (the model uses the codec's block): devg-NVTS
    passes `value - 0x80000000` to io-media, which maps that offset in its SDRAM window and fails the open (status
    1, then a NULL write at 0x814601e and SIGSEGV) when it lies outside. 0xf01e closes it (0x309e). The host writes records
    `{u32 tag, u32 length, data}`: 1 data, 2 timestamp (90 kHz pts, byte count), 6 MD5, 9 end, and polls the read
    offset for room. The host leaves one word free: read == write is empty, write == read - 4 is full, which is
    the usual state while playing, as the model decodes only 300 ms ahead.
  - H.264 (0x1000, `mmi3g_h264.c`, FFmpeg's libavcodec from `emu/qemu.nix`): load, init, ring (0xf01c), attach
    ring (0x1d), start, then a clock (0xb00) attached to it, then configure. The configure block is 0x14 bytes
    (DSP side 0x100 fails as "Struct size mismatch ... Host side = 20" and the play with EIO): +0 width, +4 height
    (0x2d0/0x1e0 for a 720x480 MP4, 0x320/0x1e0 for 800x480 Annex B), +8 7 from MP4, 0 from a raw `.264`. MP4
    (`CDemuxMp4`) and raw `.264` both arrive as Annex B in data records; libavcodec's parser splits the access
    units. Each picture counts one frame period (the SPS timing if 10-60 fps, else 1/30 s) of decoded time, so
    the 300 ms decode-ahead paces the ring and the clock runs from the played pictures, raw `.264` included. The
    newest picture whose time has been played is the DSP's output: `mmi3g_nv18_video.c` writes it, scaled to
    the field's line length (720, or 800 with `aa_vcap800`) and height, into every captured field while
    dev-videoctrl selects VCAP input 1 (the DSP's video port) with bit 16 of PCRTC_GPIO_EXT 0x60081c; input 0 is
    the camera (`NEDL: Switching source to`), also while a codec is loaded. Like the
    DSP's display driver, it writes the picture's id into the first 20 luma bytes of the frame's top line, as
    ASCII hex (`0-9A-F`): the pts (0, as the car's H264BP pictures), then the serial number, each eight digits
    lowest first, then a four-digit tag (0), highest first. io-media's capture worker parses it
    (`nv_parse_id`, 0x80a0400) into the frame's pts and serial; the card's io-media creates
    `/fs/tmpfs/aa_picture` at the first new serial of a graph, and without it `aad` never sends `VIDEO 1` and the
    HMI keeps "Connecting to phone..." over the projection for the whole session. The
    port carries fields only while an H.264 codec is configured (configure to unload), black before its first
    picture; without one the capture worker gets none. In the car logs `cap ... renders` in `iom_dbg.txt` counts
    from about 0.15 s after `vid H264`, not from the HMI's `SHOW` 0.5-1.7 s before it. Fields before the first
    video graph since boot deadlock io-media: `rect_a`/`rect_b` are still empty (`nedl_cmd_set_video_mode` sets
    them), so `nedl_aspect_fit` gives an empty source, `nvma_mixer_render` returns without a draw, and the fourth
    frame waits for ever on a layer buffer the compositor never got (`iom play` hangs with it). Capture
    runs only while a capture layer is shown: with no Android Auto session `/mnt/efs-system/tools/
    ShowDisplayables 0 25` during the play shows displayable 25 (`NEDL: Switching source to 0`, `Enabling
    Capture`), which is the camera; the decoded picture needs input 1. The three celsius passes per field (`draw_tri`) then
    slow the guest to about a tenth of real time. A video graph stopped before its stream ends (`iomplay -s`
    shorter than the clip; stop sequence clock stop 0xb07, codec 5, clock detach 0xb1a, codec 3, unload, ring
    close 0xf01e after the unload) kills io-media-nvidia in its own teardown, at that stop or at the next
    graph's start ("pure virtual method called", `NvThreadingClasses.cpp:78` mutex or `Buffers.cpp:139`
    reference count asserts, SIGSEGV in the lock constructor 0x8165640); a clip played to its end stops
    cleanly and the next graph plays. Emptying the ring on codec 5, 3 and unload did not change it; open.
  - SBC (0x1500/0x1600, A2DP) is decoded in the model by `mmi3g_sbc.c` (the A2DP spec's decoder; the prototype
    filter tables from NetBSD's bta2dpd, BSD) the same way and goes to the same sink. io-media writes SBC in data
    records of 8192 bytes, each followed by a 16-byte tag 6 record, so frames straddle records and a frame's 4-byte
    header can end a chunk: the model waits for the rest. A frame counts only when its CRC is right and its second
    byte (rate, blocks, mode, subbands) matches the stream's; io-media's skip drops read buffers whole, so after a
    skip the data can start inside a frame. `-d unimp` logs `sbc out of sync` and `sbc in sync, N bytes skipped`.
  - AAC (0x1300, A2DP) gets one raw AAC-LC access unit per data record (io-media's `nv_bt_src_latm.c` strips the
    LATM framing) and is decoded per record by `mmi3g_aac.c` (long and short windows, M/S, intensity, PNS, TNS,
    pulse; Huffman and scalefactor-band tables from FFmpeg's `aactab.c`, LGPL-2.1+), within 1 LSB of FFmpeg.
  - `.m4a` files take the same path: io-media's own MP4 demuxer (`CDemuxMp4`) sends one raw AU per data record,
    each after a timestamp record whose pts is always 0 (the byte count still grows), and configures the AAC codec
    with the rate at +8. `.aac` (ADTS) files are listed by the HMI but never reach the DSP: io-media logs
    "FileAudio: Failed to configure demux!" and the player skips to the next track (it has demuxers for `.mp3`,
    `.m4a`/`.mp4` and `.wma`/`.asf` only).
  - WMA (0x900): io-media's ASF demuxer (`CDemuxAsf`) sends one ASF payload per data record (one or more
    superframes of the stream's block_align bytes) after a 90 kHz timestamp record. The configure block (0x2c, as
    for AAC; the 0x100 default fails the size check) holds +4 the bit rate, +8 the sample rate, +0xc channels (low
    16 bits) and bits per sample (high 16), +0x18 block_align, +0x1c the encoder flags from the ASF extradata
    (exp VLC, bit reservoir, variable block length) and +0x24 the format tag (0x160 WMA1, 0x161 WMA2).
    `mmi3g_wma.c` decodes WMA1 and WMA2 (FFmpeg's `wmadec.c`/`wma.c` ported, tables from `wmadata.h`, LGPL-2.1+),
    drops the first two frames as FFmpeg does and flushes the last one on the end record: within 1 LSB of FFmpeg for
    WMA2 (FFmpeg-encoded 128 kbit/s, and Windows Media files at 64 kbit/s stereo and 32 kbit/s mono with bit
    reservoir, variable blocks and noise coding), within 2 LSB for WMA1 (16 kHz mono, LSP exponents). WMA Pro,
    Lossless and Voice are not handled.
  - io-media's trace (`%.8s (( %d ))` lines: play steps, speed changes, `OnPtm` positions) is on when the
    `graph-options` `verbose` in its config is above 0 (`/etc/iom.cfg` has 0); it sets the int at
    `*(u32 *)0x8380734 + 0x38`. A copy with `verbose = 5` on the CD and io-media restarted from the shell before
    the MME starts (`slay io-media-nvidia`, `io-media-nvidia -S -c /fs/cd0/iomv.cfg &`, at about 25 s) prints it
    on the console. Echoed from the console into `/dev/shmem` (`/fs/tmpfs` does not exist yet) the copy needs one
    key or brace per line; several on one line fail with "Bad line 2 in cfg file" and an io-media that plays
    nothing.
  - MP3 data is decoded in the model with minimp3 (`minimp3.h`, CC0, `mmi3g_mp3.c`) up to 300 ms ahead of the
    clock; the PCM goes through `mmi3g_dm642_set_pcm_sink` into the MOST sync model as the MME FBlock's source,
    so it lands in the amplifier sink's WAV that the AudioManager connected (`amp-sink6-NNN.wav` for Media).
  - Audio CDs (an image with a `.cue` beside it): io-media opens `cdda:/fs/cd0/N`, reads the TOC and READ
    CAPACITY, loads the PCM codec and configures it (44100 Hz, 16 bits, 2 channels), then reads 64 raw sectors
    per READ CD (`be 04`, 150528 bytes, in chained 64 KB DMA runs) and writes them to the ring as data records,
    which the model plays as 44.1 kHz stereo. Tracks, time, next and previous work as on an MP3 CD.
- NV18: PMC_BOOT_0 0x018000a2 (NVRM wants architecture + implementation, bits 24-28 and 20-23, to make 0x18),
  PTIMER counting virtual nanoseconds, PFB 0x10020c the VRAM size (128 MB: the car's `/dev/shmem/aperture-10de,0187,0:0`, io-display's map of it for its clients, is 134021120 bytes, the same as ours; with 32 MB the HMI's GL texture heap ran out and screen 203 failed with "Drawbackend error"), the VGA sequencer, graphics
  and both CRTC index/data pairs as indexed registers. NVRM runs its own POST (memory training) with no VBIOS.
  Everything else keeps what is written and logs under `-d unimp`. That is enough for devg-NVMiniRM, GPIOSet and
  devg-NVTS.
- NV18 PFIFO CACHE1 reads as an idle pusher, since the model runs pushbuffers at the PUT write: STATUS (0x3214)
  EMPTY, DMA_PUSH (0x3220) EMPTY and not BUSY, DMA_CTL (0x3230) VALID (bit 31). NVRM's channel switch clears
  VALID and waits up to 4 s for the chip to set it, polling PTIMER every 20 µs.
- NV18 FIFO: a PUT write to a channel's USER block (0x800000 + chid * 0x10000) walks its pushbuffer (the ctxdma
  in CACHE1 for the active channel, else RAMFC) up to PUT, with jump (old `0x20000000 | addr` and new
  `addr | 1`), call and return. The RM's RAMFC writes of DMA_PUT/DMA_GET (+0/+4) reset the channel's pusher when
  it hands a channel to a new client. Methods are logged; PFIFO
  handles OBJECT (RAMHT lookup), SET_REF, SET_DMA_NOTIFY (into the object's word 1, bits 16-31, as the
  chip does) and NOTIFY. A pending NOTIFY writes the notifier at the next method; with awaken (1) it also traps that
  next method for the RM: NSOURCE 1, PGRAPH_NOTIFY (0x400718) 0x110000, TRAPPED_ADDR/DATA the next method (the RM
  drops traps on 0x104 and 0x180), CTX_SWITCH1-4 and CTX_USER from the object, and PGRAPH FIFO access (0x400720)
  off until the RM sets it again, which stalls every channel. The RM then signals the client's event.
- NV18 PGRAPH runs the methods per channel (context state per channel and class, as the chip keeps it in PGRAPH):
  `mmi3g_nv18_gr.c` dispatch, surfaces and pixel formats, PFIFO semaphores (0x60-0x6c); `mmi3g_nv18_2d.c` the
  2D classes; `mmi3g_nv18_celsius.c` the 3D class. Unknown methods of a class log `method ... not implemented`,
  unmodelled features of a draw log once per channel (`celsius depth test not drawn`, `... face culling ignored`,
  `sifm bilinear filter drawn as point sampling` and the like), surfaces outside VRAM `gr surface in system memory`.
- NV18 2D: surf2d (0x042, 0x062), swizzled surface (0x052: format bits 0-7, log2 width 16-23, log2 height 24-31;
  texel (x, y) at the Morton index with x in the low bit), beta (0x012) and beta4 (0x072) values, pattern (0x044,
  stored only), GDI (0x04a: unclipped rectangles 0x400-0x4fc and clipped ones 0x600-0x6fc inside CLIP_B
  0x5f4/0x5f8 with COLOR1_B), image blit (0x05f, 0x09f), texture upload (0x07b), IFC (0x061, 0x065, 0x08a),
  SIFM (0x077, 0x089: scaled, from a ctxdma in either memory, nearest) and M2MF (0x039: lines from DMA_BUFFER_IN to
  DMA_BUFFER_OUT at BUF_NOTIFY 0x328). Operations: SRCCOPY copies raw when the formats match, SRCCOPY_PREMULT
  scales by beta4, BLEND_PREMULT is premultiplied over, BLEND_AND blends by beta1 times source alpha. io-display
  clears its back buffer with GDI colour 0xffffffff, operation SRCCOPY_PREMULT and beta4 0, i.e. to transparent
  black. A GDI rectangle whose operation ignores the destination (all but BLEND_PREMULT and BLEND_AND) computes
  its pixel once and fills rows (450 M pixels by the camera picture of a boot).
- Texture upload (0x07b, the HMI's 212k methods per boot): SURFACE 0x184 binds a surf2d or swizzled surface,
  POINT 0x304, SIZE 0x308 (w | h << 16), CLIP_HORIZONTAL 0x30c and CLIP_VERTICAL 0x310 (start | size << 16,
  inclusive: the HMI clips a 158-pixel row with size 157), then pixels at 0x400+ in the surface's own format, rows
  padded to 32 bits, addressed linearly as offset + y * pitch + x * bpp without wrapping x at the pitch. The HMI
  points surf2d at a 64-byte aligned offset with pitch 64 and streams images as 256-pixel 1-row pieces or one row
  at a time with POINT/CLIP shifting the start; glyphs go into Y8 atlases (pitch 512) the same way.
- NV18 celsius (0x056/0x096/0x099) as the HMI drives it: vertices inline at VTXBUF_DATA (0x1800+) laid out by
  VTXBUF_FMT (0xd04 + attr * 8: type bits 0-3, fields 4-7, stride 8-15) in the order colour, secondary colour,
  tex0, tex1, normal, weight, fog and position last (the HMI sends tex0 s,t then x,y); immediate vertices
  (0xc00-0xcec, POS_3F/4F/3I emit) and vertex buffers (DMA_VTXBUF 0x18c, VTXBUF_OFFSET, ELEMENT_U16/U32, BATCH)
  too. With VIEW_MATRIX_ENABLE (0x3e8) bit 2 the position goes through PROJECTION_MATRIX (0x500, row-major: the
  HMI puts its translation in elements 3 and 7), divided by w, plus VIEWPORT_TRANSLATE (0x6e8) + 2048 per axis;
  without it (io-display, layermanager: value 1) positions are window pixels. RT_HORIZ/RT_VERT (0x200/0x204,
  x | w << 16) are the scissor: the HMI sets them to each element's rectangle. Triangles, strips, fans, quads,
  quad strips and polygons rasterise at pixel centres with top-left fill and perspective-correct attributes; flat
  shading (0x37c 0x1d00) takes the last vertex's colours. Textures: format bits 7-11 (0x00 Y8, 0x01 AY8, 0x02
  A1R5G5B5, 0x04 A4R4G4B4, 0x05 R5G6B5, 0x06 A8R8G8B8, 0x07 X8R8G8B8 swizzled with BASE_SIZE log2 sizes and
  normalised coordinates; 0x10/0x11/0x12/0x13 linear `_RECT` with NPOT_PITCH/NPOT_SIZE (w << 16 | h) and texel
  coordinates; 0x03 is the HMI's 8-bit glyph atlas, linear with NPOT size, sampled as intensity), wrap
  repeat/mirror/clamp, nearest or bilinear. Register combiners (two general stages, the second enabled by
  RC_OUT_RGB(1) bit 29, then the final combiner) compute the colour; alpha test, blending (factors, equations,
  blend colour) and the colour mask follow, into an R5G6B5/X8R8G8B8/A8R8G8B8 linear target. Depth, stencil,
  culling, logic op, lighting, fog and texgen are not modelled; the HMI's 2D screens and the video path use none
  of them except one culling enable. Video adds texture format 0x1a (720x240 4:2:2 rect, `Cb Y0 Cr Y1`, sampled
  as RGB through BT.601 limited range), 0x1b (16-bit rect, green from the low byte, blue from the high one),
  0x17 (the same with green high and blue low; the passes that lay a DVD's subpicture over its picture read the
  green/blue plane with it) and render targets 0x9 (8-bit) and 0xa (16-bit, blue low, green high).
  PFIFO and PGRAPH run on a thread of their own, as the chip does beside the CPU (`mmi3g-nv18.async`; off with
  `-machine fast=off`): it takes the DMA_PUT writes of all channels in order, and the guest sees DMA_GET, REF, notifiers
  and the notify interrupt as the work gets done. An access to PFIFO, PGRAPH or PRAMIN waits for it to go idle.
  Before, rasterising ran in the vCPU thread under the BQL, and the video path alone shades about 8 M pixels per guest
  second at boot (five draws per frame: the two field planes, the 800x480 layer and two 800x480 copies), which
  took 90% of host time. A draw with blending off whose state, vertices and texture bytes equal one of the last
  32 draws and that writes all channels is replayed from that draw's result (the pixels it wrote, recorded as
  it ran): its output depends on nothing else, also with alpha test. io-media rotates five capture buffers, so the video path
  needs 17 entries; with an unchanged picture every draw after the first round is a copy.
  Draws with w 1 and texture q 1 at all vertices (every draw of a boot with the camera picture) take an affine path:
  per row each edge test is a monotonic function of x, so a binary search finds the covered span, and the attributes
  skip the perspective divides. Five combiner settings run as straight-line code: the tex0 copy (ch1's layer copies,
  with or without a constant-alpha fade), io-display's tex0 + tex1 * (1 - tex0.a * const0.a), ch1's YUV combine
  (const0 * Y + const1 * CbCr), and ch2's luma and chroma dot products; others go through the generic combiners.
  Each path does the same float operations in the same order as the generic one (only the sign of a zero can
  differ), so the output is byte for byte the same: a build that drew every affine draw both ways matched on all
  8000 draws (1.1 G pixels) of a boot through Radio, Media and its list, CAR, Setup, Tel, Nav and the reverse camera
  with the OPS overlay.
  Android Auto (and the reverse camera) take only these paths: ch2's luma (720x240 UYVY nearest into Y8) and chroma
  passes, ch1's YUV combine into the 800x480 layer (bilinear I8 and B8G8 rect textures) and on ch0 the tex0 copy
  (context 6) or io-display's composite (context 5: the HMI layer, here "Connecting to phone...", over the video).
  The phone's picture changes with every frame it sends, so the replay rarely applies; per 800x480 frame the YUV
  combine was the largest cost (41 ns per pixel on devbox), then the composite (30), luma (25) and chroma (49 per
  pixel of the quarter-size plane). What makes them cheaper, each exact: a texel inside a linear texture that fits
  its surface is read straight from the row (no wrap, bounds or format dispatch per sample); a bilinear I8 sample
  mixes one channel and copies it (the four are equal); the luma pass caches its result per UYVY texel (it depends
  only on the texel and const0); the composite with nearest textures and const0 alpha 1 stores an opaque tex0 texel
  as it is and takes tex1's texel where tex0 is 0 (exact when unorm8 round-trips); kernels without alpha test,
  blending or a colour mask store the packed colour directly. Measured on devbox with `adv7180.camera=bars` and
  the reverse camera on (`shift=2,sleep=on`, steady state): 0.318 guest seconds per wall second before, 0.422
  after; the composite went from 11.5 to 4.8 ms per frame. A Pixel 9a's Waze map on the laptop: 0.271 before,
  0.341 after. Compare builds drew every draw both ways and matched on 26000 draws (24 G bytes) of the camera
  run and 8000 draws (5.4 G bytes) of an Android Auto session with the phone. The placeholder's arc turns every 80 ms, and each turn redraws
  the HMI's composite on ch7 (generic combiners, blended, about 5% of host time) and io-display's composite over
  the video; the capture passes behind it cost ten times more.
- NV18 scanout (`mmi3g_nv18_disp.c`): a graphic console showing head 0 from VRAM at PCRTC_START (0x600800), width
  CR01 (+CR2D bit 1), height CR12 (+CR07 bits 1/6, CR25 bit 1), pitch CR13 (+CR19 bits 5-7, CR42 bit 6) * 8, depth
  CR28 bits 0-1 (2 R5G6B5, 3 X8R8G8B8), as a surface on the VRAM itself with dirty tracking. io-display programs
  800x480 32 bpp, pitch 3200, and flips between 0x1e59000 and 0x1ce2000. PVIDEO and head 1 are not used.
- How the splash gets on screen (io-display, then `layermanager -c /etc/layermanager_nvidia.cfg`): io-display (ch0
  and ch3 handles 0xded15000+, VRAM ctxdma 0xded02000) clears its back buffer with GDI, layermanager
  writes the decoded `/HBpersistence/Splashscreen.png` into a layer at VRAM 0xa20000 (pitch 3584) with the CPU,
  copies it on ch3 with a celsius textured quad into its composition buffer 0xd68000 and notifies; io-display on
  ch0 draws 0xd68000 as a textured quad over the back buffer 0x1ce2000 (blending off) and flips PCRTC_START to it.
  ch1 (handles 0x10b...) clears 720x480 Y8 + 360x240 Y16 (0x10/0x8080, black NV12-style video buffers) with GDI
  and 800x480 layers to 0 with celsius quads. The screendump matches `startup_generic.png` pixel for pixel.
  `-display none -monitor unix:/tmp/x.sock,server,nowait` and `screendump f.png -f png` on the monitor capture it.
- How the HMI gets on screen: MMI3GApplication (ch7, handles 0xbeef....) clears one of two 800x480 A8R8G8B8
  buffers (0x6574000, 0x6718000, pitch 3584) with a clipped GDI rectangle, uploads images and glyphs with 0x07b
  and draws each element as celsius triangles (premultiplied: blend ONE, ONE_MINUS_SRC_ALPHA; glyphs as atlas
  alpha times the vertex colour through the combiners). io-display on ch0 then composites that buffer over its
  cleared back buffer with a two-stage combiner (tex0 + tex1 * (1 - tex0.a), blending off) and flips. An
  unattended boot without icount shows the radio screen with "Please wait..." at 90 s and Radio FM (Memory,
  Waveband, Tuning, Sound, 88.3 MHz) by 120 s.
- NV18 interrupts: PGRAPH and both PCRTC heads through PMC_INTR_0, a 60 Hz vblank, the raster position and VGA
  status. The vblank bit is set at every multiple of 1/60 s of the virtual clock; its timer runs only while a
  PCRTC_INTR_EN has bit 0 (from 9.3 s of guest time on), and reads of PCRTC_INTR and PMC_INTR_0 or writes to
  them and the enables catch the bit up from the clock first. QEMU's SH4A `fldi0`/`fldi1` no longer fault with
  FPSCR.PR set (devg-nv.so runs `fldi1` in double mode).
- NV18 I2C: NVRM bit-bangs its three DDC ports through VGA CRTC registers (either head), sense/drive pairs
  0x36/0x37 (port 0), 0x3e/0x3f (port 1) and 0x50/0x51 (port 2), as nouveau's nv04 i2c: drive bit 5 SCL, bit 4
  SDA, bit 0 enable; sense bit 2 SCL, bit 3 SDA. They run QEMU's bitbang_i2c. Port 2 carries the ADV7180 video
  decoder at 0x20 (0x40/0x41 on the wire; dev-videoctrl's `addrI2C=0x40`): the user map with the Rev. B
  datasheet's reset values and the interrupt/VDP sub map behind 0x0e bit 5. dev-videoctrl accepts only IDENT
  (0x11) 0x1b, the value in Rev. B's register table (its text says 0x18; later silicon reads 0x1c/0x1e), then
  writes `VPInit` from `videoctrl-Audi3G.cfg`. Status 1-3 read 0 (no video) unless `-global
  adv7180.camera=bars` (colour bars with a moving white band) or `=FILE` (a binary PPM, scaled to 720 wide) gives
  a camera: then status 1 is 0x05 and status 3 0x41 (locked, NTSC), and `videotest -x` lists VP0 sources
  `SYNC_LOCKED COLOR_DETECTED 60Hz NTSC_M`. dev-videoctrl then serves `/dev/videoctrl` and logs what the car does.
- Video capture is the NV18 media engine at BAR0 0x200000 (`mmi3g_nv18_video.c`), not PVIDEO (0x8000 is never
  written). io-media's capture worker sets 0x200140 = 1, line bytes 0x2004f0 = 0x5a0, two field buffers at
  0x200440/0x200444 (field 1 at +0x600 of field 0), pitch 0x200448/0x20044c = 0xc00, size 0x200450/0x200454
  (0xca800 = 1440 x 576 at first, then 0xab900 = 1440 x 488), and starts with 0x200400 = 1, 0x41 (stop: 0x40, 0).
  Ownership is in three words: SU_STATE 0x20045c (software: bits 16 and 20 hand buffer 0 or 1 to the engine),
  ME_STATE 0x200458 (engine: copies the SU bit when the field is written and toggles bit 0 or 4; status in bits
  5-11 and 12-14/25-28, 0 is good) and RM_STATE 0x200460 (the RM toggles bit 0 or 4 to acknowledge). A buffer
  is done when its SU and ME bits match and its RM and ME bits differ. INTR 0x200100 bit 0 (write 1 to clear)
  raises PMC_INTR_0 bit 4. Without fields the client restarts capture with new buffers again and again; with them
  it rotates five frame buffers (0xb7000 each, 1536 x 488). Fields come every 16.68 ms (20 ms above 263 lines a
  field) from the first start on, also while capture is off; then the timer stops and the next write to 0x200400
  or the size registers advances the field parity and count to where they would be, so a restart keeps the
  phase (at boot capture stops at 19 s and the reverse camera restarts it).
- The captured fields reach the screen in three celsius passes: ch2 renders each 720x240 field (format 0x1a) into
  an 8-bit plane (red, RT 0x109, nearest) and a 360x120 16-bit plane at +0x300 (green and blue, RT 0x10a,
  bilinear; the combiner crosses them: output green = texture blue); ch1 samples both (formats 0x13 and 0x1b)
  into an 800x480 A8R8G8B8 layer (0x77f4000 or 0x7650000, pitch 0xe00); io-display on ch0 copies that layer into
  its composition. At boot io-media captures for about 36 rounds of its buffers with the layer hidden behind the
  splash; a `pmemsave` of the layer then shows the camera picture. `videotest -p 0 -s 1 -g 1 -l 1` only switches
  dev-videoctrl (no capture start) and `-i` fails in `gf_layer_attach(#7)` (the layer is taken).
- FPGA (Xilinx 10EE:9308, class 0x0780) in slot 0, BAR0 128 MB at 0xc0000000 as the IPL leaves it, which PCIMBR0 also shows at
  0xfd000000 for startup and the kernel. It gathers interrupts 0-14 (its blocks, and the PCI slots per
  `pci-3g_9308.cfg`) and drives the CPU's IRL lines with the lowest unmasked one; +0x18 masks them. QNX's
  interrupt group 1 is these IRL levels: id reads INTEVT (0x200 + 0x20 * n), masks via INTMSK2 and FPGA +0x18.
  +0x24 is the version dev-sysregs matches (0x000400xx, the 09324A configuration the car runs). Blocks not
  modelled keep what is written and log every access under `-d unimp`.
- FPGA IPC core (+0xb0000, interrupt 10), the link to the IOC: +0x40 data (32-bit FIFO, bytes little-endian),
  +0x44 commands (0x01 rewind RX, 0x02 clear TX, 0x10 send, 0x40 RX done, 0x20/0x80 acknowledge), +0x48 status
  (0x20 frame received, 0x80 sent; the send-done interrupt is also the ACK of a data frame), +0x4c enables, +0x50
  index/ID ('V' 0x02: the newer core, picked because +0x34 reads 0). Frames are `[len][ch | seq][len bytes]`;
  dev-ipc runs protocol 1.0 (0x10). Channel 0 is flow control, sent by both sides whenever their client counts
  change: `[0x10][n]` and n entries `{ch, clients, state, 0}`. The entry for ch 0 with state 1 switches
  communication on (0 resets the link); for the others state is XON (1) / XOFF (0), and dev-ipc sends nothing on a
  channel before XON. `clients` is the sender's open count; dev-ipc's `-c8` gives 10 entries, and its readers can
  wait for the remote count (the MOST layer does, 5 s). Channel 1 is the alive message, which restarts the
  peer's 1 s RX watchdog; dev-ipc sends its own after 500 ms without transmitting. IOC data frames toggle bit 7 of
  the channel byte (one sequence bit for all channels, not checked on ch 0/1). The model answers each channel 0
  frame with all channels on, one client each, sends an alive every 200 ms and passes channels 2+ to
  `-chardev ...,id=ioc` as `[ch][len][data]`, both ways.
- IOC channels (`/dev/ipc/chN`, users in MMI3GApplication unless noted):
  - 2: OnOff (`COnOffDevCtrl`). The SH4 sends 10 bytes every 500 ms (0x22, MMI state, display, shutdown request,
    -, BIOS result, MOST restart, SWDL/Q mode, echo of the IOC's byte 0x11); the IOC answers 20 bytes that
    `processEvent` diffs against the last frame: 0 interface version 0x22, 1 key (1 on/off, 2/3/7 on request,
    6 diag, 8 SWDL request, 9 display key), 2 terminal (1 S off, 2 S on, 3 15 off, 4 15 on), 3 MOST light (0 off,
    1 on, 2 critical unlock), 4 shutdown request, 5 MOST shutdown state, 0xc special mode (0 normal), 0xd/0xe
    hardware sample/variant, 0xf voltage (0 normal), 0x11 IOC index, 0x12 final shutdown, 0x13 log event. The model
    answers every SH4 frame with terminal 15 on, the car's hardware sample 0xd1 and variant 7 (`hwSample = 0xd1`,
    `hwVariant = 0x7` in its log) and everything else 0 (0x11 = 0x10). SH4 byte 3 is a reset request
    (COnOffDevCtrl's reasons: 3 REQ_UPDATE_FROM_SH4, 4 REQ_BOLO_FROM_SH4, 0x11 REQ_FROM_SH4); the IOC resets
    the MU 500 ms later, into its own bootloader for 4. Byte 7 is `requestSetSWDLMode`: 7 on, 8 off. After 7 and
    the MU reset the IOC reports key byte 1 = 8 (SWDL request, system state 45) in every boot until byte 7 = 8 or
    a reset 0x11, as the car's update boots show (45 first, IOCBoloMode 0; none before the reset).
  - 3 and 4: the MOST network layer (NAL); the IOC hosts the INIC. Ch 3 carries events, ch 4 messages as
    `[cnt][n | 0x80 more][len][len bytes][0xfa 0xde]...`; the receiver wants cnt to step by 1. IOC frames on ch 3
    start with a type: 0 an FBlock list (`[0][0][fblock][inst]...` pairs; the SH4 sends the same to register its
    own FBlocks), 1 an event `[1][id hi][id lo][data]`, 2 a fragment. Events: 0x18 NetReady, 0x19 NetNotReady,
    2 with sub 0 NetOn (`[0][MPR][-][SBC]`), 1 NetOff, 3 Start; 8 node address; 0x20 MPR changed (`[MPR][x]`).
    Network init (`COnOffPresCtrl::responseInitNetwork`, which subscribes to OnOff and starts DSI) needs NetReady:
    without any event it fails after the 5 s client wait. MMI3GApplication is the network master (node 0x0100):
    its device scanner starts on NetOn, scans on MPR changed, then broadcasts NetworkMaster.Configuration OK and
    connects its LogDevs; without the MPR event nothing connects and DSI waits until the 60 s timeouts. Node
    address is `[addr hi][addr lo][pos]`. The model sends NetReady, NetOn (SBC 0x0f), node address 0x0100 pos 0,
    MPR changed and the FBlock list `FB 01` when the SH4 opens ch 3, in the same instant.
    Sync channels (`mmi3g_most_sync.c`): MMI3GApplication counts `(SBC & 0x3f) * 4` bytes (60 for SBC 0x0f) and
    has no Allocate command in the NAL. Its own sources go through the INIC: `[1][0x0b][handle\0][n1][n1 bytes]
    [n2][n2 bytes]` SyncInitResource, `[1][0x0c][handle\0]` SyncDeinitResource, `[1][0x0f][start][len]` the
    allocation table. Events back: 0x11 SyncInitResourceCompleted `[handle\0][handle\0][status][channel bytes]`
    (status 0, or nonzero and one error byte), 0x12 SyncDeinitResourceCompleted `[handle\0][status]`, 0x15 the
    table `[start][n][n bytes]`. The MME device (FBlock 0xC9) asks for `M51D` with n1 0 and n2 2 (`c9 01`, its
    FBlock) about 10 s after the Media key; once it has channels it sends the amplifier Connect (0x111 StartResult
    `[sink 6][delay 0][the 4 channel bytes]`), Bass 0x202 and Treble 0x203 `00`, 0x467 `06 00 80 00 00` four times,
    0x450 `06 00 fc`, 0x46b Set `01`, 0x402 `00`, and with Media at "Loading..." (no disc) DisConnect 0x112 `06`
    and the deinit 60-80 ms later. Without the completion event the MMI sends neither.
    External sources allocate their own channels: for Radio the MMI sends the tuner (0x40) Allocate 0x101 SetGet
    `[srcnr 1]` at about 17 s and waits for the Result `[srcnr][0][channel bytes]`; it then sends the amplifier
    Connect `[sink 1][0][those channels]`, the sound settings, Mute `01 00` and the fade-in (0xD1D
    `01 2f 02 03 e8`, 47 over 1000 ms). Changing station does not reallocate. DeAllocate 0x102 `[srcnr]` frees the
    channels and SourceActivity 0x103 `[srcnr][activity]` is echoed. The AudioManager starts no source at all
    (no Allocate, no MME init, no volume Set from the knob) while IOC persistence id 0x2f, FLAG_LAST_ON, reads 0
    (see FBlock 0xFB). The tuner model (`mmi3g_tuner.c`) allocates through `mmi3g_most_sync_ext_alloc` and delivers 20 ms of
    PCM per tick: `<audio-dir>/tuner-<kHz>.wav` (16-bit PCM, looped) when present, otherwise a sine of
    200 + 10 * (kHz / step % 200) Hz (88.3 MHz: 1030 Hz, 89.3 MHz: 1130 Hz), silent while a seek runs.
    A phone call allocates the amplifier's own source 1 the same way (Allocate 0x101 `[1]` to FBlock 0x22, the
    echo reference that SSSProcess reads as capture voice 1) right after the ringtone's sink 2 disconnect; the
    MMI then inits the sync connections BTDL (label 5002, to sink 2) and BTUL, and SSSProcess starts the
    handsfree capture. At the call's end it disconnects sink 2, deinits both and DeAllocates `[1]`. Without a
    Result `[1][0][channel bytes]` neither BTUL nor the handsfree capture start and the AudioManager leaves sink 2
    connected after the call (`mmi3g_most_sync.c` answers Allocate, DeAllocate and SourceActivity for it).
    The model hands out 4 bytes per resource from channel 0, logs `most: sync init/deinit`, `most: ext alloc/free`
    and `most: amp sink N connect/disconnect`, and fills a resource labelled 0xC9 with the DM642's PCM
    (`mmi3g_dm642_set_pcm_sink`) and with the FPGA's ent3 port while the DSP routes its input 2 (below). The
    FPGA's mono ports feed
    the resource of their handle, after WavePlayer's config (`/dev/snd/SDS` OUT1, `/dev/snd/tones1` SYS1) and
    the navigation's NAV1: tones1 carries the SDS prompts and beeps (SSSProcess prompter 1, 22050 Hz), SDS the
    ringtones and system tones, navi the navigation prompts (prompter 2). The amplifier's audio side
    is `mmi3g_amp.c`: each sink buffers what its channels carry (up to 4 s, 50 ms prebuffer) and a 10 ms
    virtual-clock tick takes 441 frames from every connected sink, applies its volume, fade, balance, fader and the
    tone filters, and sums them; a sink with no data whose filters hold only zeros adds silence without running
    them. Each Connect opens `<audio-dir>/amp-sinkN-NNN.wav` (that sink's share, until
    its DisConnect), and the first one `amp-out-NNN.wav`, the mixed speaker output, written without gaps (silence
    while nothing plays) until the next reset; all are 44.1 kHz stereo 16-bit and time-aligned, as the tick pads
    an empty sink with silence. `-audiodev <driver>,id=amp` (any QEMU audio backend, e.g. `pa`, `pipewire`, `wav`)
    also plays the mixed output live; under `-icount` the guest falls behind real time whenever QEMU runs fewer
    than 250 M instructions per second, so it underruns.
    Ch 4 telegrams are a 9-byte header `{target/source 2, fblock, inst, fkt 2, op, len 2}` and data; a target equal
    to the own node address reads as 0. One with fkt 0xffff is a transmit status (data `{status, fkt 2, op}`,
    0x10 OK); the model acks every SH4 telegram to a ring node with one. Telegrams to the IOC's own FBlock 0xFB
    get none: there a transmit status reaches `CIOCPresCtrlPersistence` as an error event ("Persistency ERROR!",
    r6 = 5 in 0x89157b4), which ends the pending RpC request as failed before its Status arrives, so every
    persistence read fell back to its default and the late Status was dropped as an id mismatch.
  - The rest of the ring is `mmi3g_most_ring.c`: MPR 3, the amplifier at 0x0101 (FBlock 0x22) and the gateway at
    0x0102 (0xD8, Kombi 0xD9, 0xDA); at startup MMI3GApplication talks to no other FBlock. The master scans with
    NetBlock (0x01) FBlockIDs Get to position address 0x0400 + pos, inst = pos; nodes answer from their logical
    address with `(fblock, inst)` pairs. It then broadcasts (0x03c8) NetBlock GroupAddress Set `03ff` and
    NetworkMaster (0x02) 0xA00 Configuration OK, 0xD1E, 0xD20, 0xD23. Notification (0x001) Set is
    `[ctrl][device 0x0100][fkt]...` (1 SetAll, 2 SetFkt, 3 ClearAll, 4 ClearFkt) and gets a Status of each
    function; a Status the SH4 rejects (wrong length or out of range) makes it re-subscribe every 2 s for ~11 s.
    Errors: 01 FBlock, 03 FktID, 04 OpType.
  - Receive path: the NAL hands each telegram to its LogDev's `processMOSTMessage` (0x8c6f7a4), which finds the
    function object by FktID and calls its slot 4 (0x8c5d284); that always returns 1 and passes a Status (op 0xC)
    to the object's vtable slot 25 (vt+100), the decoder of its class. The decoder validates every field of the
    object's parameter list (+0x150: count at +0x154, data at +0x15c, 0x18-byte field objects), then rewinds the
    stream (+20 position, +16 length) and reads them; a failure drops the Status silently, and the SH4 keeps
    re-subscribing. Field objects: numeric class 0x93d87c8 with a type at +12 (u8 0x9a6ba18, s8 0x9a6ba08, u16
    0x9a6b9f8, s16 0x9a6b9e8, u32 0x9a6b9d8, enums 1 byte with their own descriptors), strings 0x98015c4
    (`[charset][chars][00]`), bit fields 0x98017f8 (ceil(n/8) bytes), byte streams 0x93d8564 (fixed length or
    the rest). Big-endian throughout. The decoder classes:
    - 0x8c5b1b0 plain: the fields from byte 0; trailing bytes are ignored. 0x8c5ba30: one value.
    - 0x8c5c238 record: `[pos][x]` and then the fields. pos 0 is the whole record; pos n reads field n-1 only, so
      a record sent without the prefix is read as a one-field update (a string's charset 01 is pos 1). The SH4's
      Get of a record carries `00 00`.
    - 0x8c61264 array: `[posX][posY]`, `00 00` the complete array of rows x cols fields (dims at +0x1a8/+0x1a9);
      data may end at a row boundary.
    - 0x8c5e6d8 keyed array (0xF1D): `[posX u16][posY]`, then `[key u16][record]` entries; `00 00 00` is empty.
    - A gdb breakpoint on the decoder's per-field loop (record 0x8c5c2d2, plain 0x8c5b1ec, array 0x8c61346) that
      logs the stream position gives a function's exact layout; the field objects themselves are mostly outside
      the UTLB and unreadable from gdb.
  - Amplifier 0x22: 0xCFD FBlockType selects the amp type (0x22 1, 0x23 2, 0x30 3, 0x31 4, 0x32 0, 0x33 6,
    0x34 5; SinkName order DSP_High, RU_BASIC, RU_STD, BO_D3, B8_LEAR, BO_Q7, BO_Q5) and the model reports 0x23 for
    the car's variant 2; 0xD19 SoundRangeSetup Get `[0000]` is `[pos u16][volume def/min/max
    s16][def/min/max s8 for balance, bass, treble, fader, subwoofer, surround, input gain, level compensation]`;
    0xD1A SoundListSetup `[pos u16][type 1][n][modes]`; 0xCED ReferenceChannel, 0xD16. The volume and sound
    functions are Set or StartResultAck and echoed as Status, which is all the Sound menu needs (the tone app
    shows nothing on screen for the volume knob; its sliders are the Setup volumes for TA, SDS, navigation and
    phone); `mmi3g_most_sync.c` parses them and `mmi3g_amp.c` applies them:
    - 0xD10 Volume `[sink][volume 0-63]`, sent by the volume knob a few guest seconds after the turn (several
      steps per detent); 0xD1D MixerStart (CAmpLCMixerStart, trace `Sink %d: Vol=%d, Shape=%d, Time=%dms`)
      `[sink][volume][shape][ms u16]` per entry, a fade, run on the virtual clock. The model maps volume v to
      (v - 63) dB, 0 silent, 16 (the 0xD19 default) before the first Set. MMI3GApplication has no volume curve:
      it sends steps and the amplifier converts them. For RU_BASIC/RU_STD the amplifier is the radio unit, whose
      firmware is in the update (`3/ARU93xx/MAINAPP/41/default/93xx_41_upd.bin`, LZ-compressed, CPU unknown);
      its only volume-like data is a Q15 gain table falling by a factor 1.1 per entry (0.83 dB: 32767, 29794,
      27086 ... 73, 66 = -53.9 dB, and lower values in the compressed stretch before it), whose use is not
      confirmed, so the model keeps 1 dB per step.
    - 0x467 MixerLevel `[sink][?][level s8, 0x80 unchanged][balance s8][fader s8]`; Sound > Balance turned right
      sends balance -7, so negative is right. The model attenuates the other channel by |balance| / 7. The
      captures are the front pair: Sound > Fader turned right to the rear sends +7, so a positive fader attenuates
      both channels by fader / 7 (+7 silences them) and a negative one leaves them as they are. The MMI sends
      fader -7 (front only) for the SDS, ringtone and TA preview sinks. Level is stored only.
    - 0x450 InputGainOffset `[sink][?][dB s8]` (Media `06 00 fc`, Radio `01 00 01`), added to the volume.
    - 0x113 Mute `[sink][1/0]`; 0x202 Bass and 0x203 Treble `[s8]` (Sound > Treble sends `fc`; range -12..12 in
      the model's 0xD19), one for all sinks: the model takes them as dB for a low shelf at 100 Hz and a high
      shelf at 10 kHz (RBJ biquads, slope 1); 0x402, 0x46B, 0xD12, 0xD13, 0xD15 are only echoed.
  - Gateway: Kombi 0xD9 0x520 Datum `[yy][mm][dd]` and 0x521 Zeit `[h][m][s][fmt][src]` (the model sends the
    host's UTC time each minute; COnOffPresCtrl logs "received valid ClockDate/ClockTime"; a Set of 0x520 or 0x521 moves the cluster's clock until QEMU exits), 0x510 board computer
    (12), 0x512 (3), 0x513 units (7), 0x522 clock config (7, byte 0 the source: 1 quartz), 0x530 SIA (7), 0x540 infotainment state, 0x480-0x484;
    0xDA 0xC0A ClampEnergy `[S][15][-][75][charge][-][switch-off][-][flags]` (1 off, 2 on), 0xC0C-0xC1D lights,
    driving and VIN, 0xC12 (15 fields), 0xC37 a periodic Start (~2/s, no answer); 0xD8 0x41B-0x443. 0xD8's functions
    are records whose first field is a 5-byte stream (4 for 0x425 and 0x42C), then u8, u16 and enum fields: 0x41B
    27 bytes, 0x41D 15, 0x425 13, 0x42A 38, 0x42C 20, 0x42F 17, 0x443 15 after the prefix; 0x43B is plain,
    `[stream][Setup u8]`. The model sends them as zeros; the other values are neutral guesses (no car MOST log
    yet). Kombi 0x480-0x484 feed
    `CCarParkingSystemCDEFHandler` (0x886ddc0): 0x480 EinParkHilfe `[rear][front][volume rear][volume front]
    [default mode][trailer]` (0x886d478; the last field is the DSI TrailerHitched, which the handler's debug trace
    prints as a bool), 0x481 EinParkHilfeConfig `[front][rear][mute][OptischeAnzeige][rear view]` (0x886d7b8, 5
    bools; nonzero gives capability 2, the rear view also 2 while a view is pending), 0x482 and 0x483 the front
    and rear distances `[left][middle left][middle right][right]` (0x886d708 and 0x886d658, DSI notify
    0xc0000007 and 0xc0000008), 0x484 EinParkHilfeDarstellung `[mode][x][y]` (0x886db40: 1 shows the parking
    (OPS) popup, 2 the rear view camera, 0 shows the OPS popup only when `haveCdefOpsOnlyApsFunct` 0x886ccb8
    finds OptischeAnzeige and 0x43B Setup both 0). The model sends 0x480 `1 1 1 1 1 0` (no trailer) and 0x481
    all 1, so mode 0 shows nothing.
  - Rear view camera: the camera is a BAP device on 0xD8, the Rearview record 0x41D (`CCarParkingSystemBAPHandler::
    processStatusRearview` 0x8870fa4): `[00 00]`, a 5-byte stream, then ten u8 fields: 1 operation state (0
    normal, else "operation state is not normal" and the view is dropped), 9 ASG response, 10 FSG request (1
    visualisation on, 0 off). Kombi 0x484 mode 2 alone waits ("wait reason rvc request is not received") until
    the FSG request sets rvcFlags bit 0 (0x9a3bb5c); with OPS on CDEF, `handleRvcRequestForCdefOps` (0x8870cf0)
    then sends setActiveOpsRvcMode and the SH4 sends Set 0xD8 0x41E `08 00 01`, Set 0xD9 0x484 `02 00` and Set
    0xD8 0x43B `00 01`. Java (`ParkingProcessor.updateActiveOpsRvcMode`) asks for the popup, and it shows only
    after `acknowledgePopup`, which MMI3GApplication sends when 0x41D carries ASG response 1 and FSG request 1. On
    reverse the model sends 0x41D with FSG request 1 before 0x484 mode 2, answers the 0x41E Set with its value as
    Status and copies its last byte into the ASG response of 0x41D (which field `08` addresses is a guess), and
    clears both when reverse ends; 0x482 and 0x483 carry the distances while reversing (rear `3 7 9 2`
    and front zeros until `ioc-vehicle.py opsrear=L,ML,MR,R opsfront=L,ML,MR,R` sets them; zeros when not
    reversing). Reverse then shows the camera full screen ("Look! Safe to move?", the OPS/RVC softkey top
    right) and leaving it returns to the previous screen. No car log has the rear camera's or OPS's coding or
    traces; the values are guesses.
  - OPS overlay on the camera: Java's `ParkingProcessor` sets the parking type from ParkingSystemCapabilities
    (front or rear and optical and rear view: APS_OPS_RVC; rear view alone: RVC) and on reverse (popup 2)
    shows popup 60014/60016 (camera only) for RVC and 60013 (camera with the OPS car, `TmpOpsRvcLayerScreen`)
    for the OPS types. On 60013 the car outline and the sector widgets show when `carOPSTempShowOPSChoice`
    (60385) is 1, which any valid DistanceValuesFront/Rear update sets. A sector draws the choice value: rear
    outer 1-4 and inner 1-11, front outer 1-6 and inner 1-8 (1 nearest, the red bar moving out with higher
    values), anything outside 0 (no bar). TrailerHitched true zeroes the rear sectors and shows the trailer
    picture instead. With 0x480's trailer field 1 and 0x481 OptischeAnzeige alone the HMI took RVC and blanked
    the rear: camera picture with no overlay. The slog lines come from `lsd.sh` with
    `-DSLOG=...,App.CarMenus.DSI.Parking=6,App.CarMenus.DSI.ParkingValues=6,App.CarMenus.Main=6` (copied
    from the SD card over `/mnt/efs-system/lsd/lsd.sh` in a `snapshot=on` boot, then `system_reset`).
  - Car coding and the CAR menu: `CarMenus.readCarViewOptions` reads persistence key 0x110012
    CAR_MENU_OPERATION_ALL, which `CIOCPresCtrlPersistence` maps to 0xFB 0xD08 RpC id 0x40: 27 entries, each a
    bit set (1 shown, 2 usable without terminal 15, 4 usable while driving, 8 locked while the engine runs) in the
    order ACC, interior light, parking, AWV, lane departure, lane change, exterior light, battery, windows, air
    conditioning, instrument cluster, RDK, wipers, SIA, seats, central locking, compass, charisma, oil level, VIN,
    clock, air suspension, HUD, central unit master, hybrid, board book, MKE. All zero (a fresh unit) is an empty
    menu. The model shows (7) interior light, parking, exterior light, windows, air conditioning, instrument
    cluster, RDK, wipers, SIA, central locking and the clock; the menu lists the ones whose gateway functions answer.
  - Vehicle coding: RpC ids 0x15-0x18 are persistence keys 0x100002 steering wheel, 0x100008 body (vehicle
    derivat), 0x100004 configuration line and 0x100006 vehicle model line (the write switch at 0x8910d9c sends
    them as 0x115-0x118; strings `*_SLIDER, value %d`). `CarCodingEEPROM.getEOLFlagVehicleType` turns the model
    line into SysConst 30: 0 D3, 1 D4, 2 C6, 3 C7, 4 Q7, 5 Q5, 6 B8, 7 AB2, 8 AU250, 9 TT. SysConst 30 = 3 or 4
    (B8, Q5) makes `LayoutEvolution.computeVehicleDependentParameters` light the soft key lamps in the screen
    corners (corner keys, `bitmapOffsetSoftkey` 5); every other value lights the curved segments on the left and
    right edges (keys around the knob). It also switches `HMITerminalImplEvolution.getBinSizes`, the TA icon,
    `PowerManagerImpl`/`KbdHandlerDSI`/`FrameworkActionProxyImpl` display-button handling (`isB8orQ5`),
    `ToneTools.isVehicleQ5orB8`, the CAR screens' Q7 entries and SysConst 61 (display button). Unanswered, the
    value reads 0 (D3). The model answers 0x18 with 6 (B8, a corner-key car; its cluster answers `B8H`);
    `-global mmi3g-fpga.car=b8|q5|d3|d4|c6|c7|q7|ab2|au250|tt` picks another, and
    `-global mmi3g-fpga.rhd=on` answers 0x15 with 1 (right-hand drive, SysConst 54). Nothing is persisted on the SH4
    side to set: SysConstManager reads the coding from the IOC at every start.
  - Region: RpC id 0x39 is persistence key 0x11000f HB_REGIONCODE, 0 Europe, 2 North America, 3 and 5 Asia, 4 Japan.
    `-global mmi3g-fpga.region=N` sets it, and `FW_REGION` in `layout/<fw>.fw` sets it for `emu/run.sh` (`hnav-us` 2, `hnav-cn` 3).
    `CPersistencePresCtrl` picks the visible languages by it when persistence has none yet: 2 gives en_US, fr_CA and
    es_US, anything unknown the eight European ones. The US firmware has texts for the first three only, so with another
    region its menus are empty. The list and the language are then stored on the disk: after a change of region
    delete `flash.bin` in `out/emu-<fw>/`, which also makes a new `hdd.img`.
  - Gateway car functions (`mmi3g_car.c`, nodes 0xD8, 0xD9, 0xDA on `gateway`): the SPHCar* DSI services start at
    about 46 s (the car: 18 s) and then Get and subscribe the functions their CDEF handlers parse. Kombi 0xD9:
    0x450-0x454 RDK (0x452/0x453 pressures, 0x454 temperatures per wheel), 0x491 wipers, 0x500-0x502 central
    locking (0x500 `[4 doors][auto lock][x]`), 0x510-0x531 instrument cluster and SIA, 0x550-0x554 seats,
    0x460-0x471 lights, 0x440-0x442 suspension, 0x405-0x431 climate; 0xD8 0x405-0x445 the BAP functions. Lengths
    measured on the decoders (plain unless noted): 0xD9 0x405 9, 0x406 4, 0x407 13, 0x408 7, 0x409 8, 0x410 4,
    0x412 6, 0x414-0x416 8, 0x420-0x422 4, 0x430 2, 0x431 11, 0x441 14, 0x442 7, 0x451 17, 0x452-0x454 5, 0x462 6,
    0x470 4, 0x471 8, 0x491 3, 0x500 6, 0x501 11, 0x502 2, 0x550 6, 0x551 2, 0x552 5, 0x553 5, 0x554 7; 0xD8 0x409
    35, 0x40D 17, 0x411 43, 0x417 22, 0x419 15, 0x41F 16, 0x421 25, 0x428 31, 0x435 22, 0x437 15, 0x439 13, 0x440
    26, 0x445 14, 0x405 78 and 0x433 56 (records). 0xD9 0x411, 0x440, 0x450, 0x460 and 0x461 are single values
    (decoder 0x8c5ba30): 0x440 VierCLProfil (air suspension profile), 0x450 IstZuSollReifenDruck (1 educate, 0 and
    2 acknowledge a pressure save; the model sends 3, no action), 0x460 InnenLichtConfig (number of interior light
    profiles, <= 6; 1 brightness only, more adds highway, city, cockpit... and the Ambience lighting entry), 0x461
    InnenLichtProfil (active profile). 0xD8 0x433 is Charisma (drive select: OP state, drive concept, steering,
    suspension, quattro sport settings, profiles, ambience light, seat and sound states). The HMI sets a plain function with its leading fields only (0x500 Set 4 bytes, 0x501 5):
    the ring merges a Set shorter than the value into its prefix and answers the whole value.
  - BAP next to CDEF: for climate and parking MMI3GApplication runs a BAP handler on 0xD8 beside the CDEF one on
    0xD9, and whichever gets its status drives the DSI. 0xD8 0x405 is the BAP ACMaster record
    (`CCarClimateBAPHandler::processStatusACMaster` 0x884cd2c, `[00 00]` and 68 one-byte positions: air circulation
    10 (0 off, 2 on), econ 11, solar 12, middle exhaustion 13 (+6), indirect ventilation 25, temperature left 27 and
    right 37 ((byte - 55) / 5), state 50); with it answered the AC screen sets through it, Set 0xD8 0x406
    `[04 00 value]`, and the CDEF KlimaSetup is not used. 0xD8 0x41B is the BAP parking capability record
    (`handleBapParkingSystemCapabilities` 0x886fdfc); it writes the same capability block of the parking SPH
    (sink + 108) as the CDEF `processStatusEinParkHilfeConfig` (0x886d7b8), but sends its DSI notification only when
    its own static copy changes, so a zero 0x41B can leave zeros in the block after the CDEF handler filled in
    OptischeAnzeige. Whether "Parking system" then shows depends on timing: it was there in boots with gdb attached
    or with 0xD8 0x405/0x433 answered with a wrong length (re-subscribed every 2 s), and missing in the plain ones,
    because Java's `ParkingProcessor` hides the entry when all five capabilities are 0. A car with CDEF climate and
    parking has no BAP ACMaster, parking or drive select, so the model answers none of 0xD8 0x405, 0x41B and 0x433
    (their Notification gets no Status): the menu lists Parking system in every boot and the AC Set goes to Kombi
    0x408. 0xD8 0x417 is the BAP interior light record (`[00 00]`, stream, positions 1-14) and 0x419 the exterior
    light record (`processStatusExteriorLight` 0x8869ad4: `[00 00]`, stream, positions 1-8, 15 bytes; with 13 the
    decoder failed on field 7 and the SH4 re-subscribed every 2 s). Its availabilities come from stream bits
    24-28 (`dispatchBit` 0x8869a60: bit n is byte n / 8, LSB first): 0 when clear, else 2 when byte 7 (the
    state, looked up in the table `00 01 02 03 04 0d 0e 0f` at 0x96775ec by 0x8869880) is 0 and 1 when it is
    another listed state. The exterior light also has a CDEF side (below), and both write the same capability
    block, so a zero 0x419 hid the entry; the model answers 0x419 no more, as a car with CDEF lights.
  - Exterior light, CDEF (`CCarLightCDEFHandler`, Kombi 0x470/0x471): 0x470 ComingLeavingTime `[coming home s]
    [leaving home on][leaving home available][coming home available]`; 0x471 Fahrlicht `[main beam on][main beam
    available][daytime lights on][daytime lights available][x][x][switch-on sensitivity 0 early, 1 med., 2
    late][sensitivity available]`. After 0x471 (with 0x470 seen) the handler sends the DSI ExtLightCapabilities
    (2 per available bit, tourist light 0), and Java's `setMenuAvailableStateExtended` lists the CAR menu entry
    when any is nonzero. The model sends 30 s, leaving home on, main beam on, daytime lights off, sensitivity
    med., all available: "Exterior lighting" is listed and its screen shows the five settings. Set 0x470 is the
    leading `[s][leaving]` (20 s sends `14 01`); Set 0x471 is 4 bytes `[main beam][daytime lights][x][sensitivity]`,
    status fields 0, 2, 4 and 6 (the setters at 0x8867358, 0x8867414, 0x8867290 write elements +0x1a8, +0x1d0,
    +0x1f8, +0x220 of the status record), which `mmi3g_car.c`'s Kombi hook maps back into the 8-byte status.
    The main beam and daytime light setters put 0 (early) in the sensitivity byte, so on the model such a Set
    also turns the sensitivity to early; what a real Kombi does with it is unknown.
  - Driving data on 0xDA, set at run time by `ioc-vehicle.py` (`mmi3g_car_drive`): 0xC0D ExteriorLight `[on][x]`
    (byte 0 nonzero is `updateExternLightActive`, the HMI's `LIGHT`), 0xC0E SoundInfo_1 `[u8][revolution u16][u8][u8]`
    (MMI3GApplication forwards only revolution > 0, so the HMI's `RPM` is 0 or 1, as on the car), 0xC10 DrivingState
    `[velocity u16][direction 1 fwd 2 back][stop flag 1 moving 2 stopped][car threshold][TV threshold]` (thresholds
    set above 5 km/h; the TV one is the HMI's `DRIVE`), 0xC11 DrivingInfo `[fuel warning 1 ok 2 low]` (`FUEL`).
    Velocity is not passed on to `updateVelocity`, so the HMI sends no `SPEED`: the car's `aad` logs `car -1 mm/s`
    and its sensor mask 0x20152 has no speed either.
  - Cluster DataDisplay 0xDD on the gateway (`mmi3g_cluster.c`), the Kombi's FIS display. `CDataDisplayPresCtrl`
    subscribes 0x300 power, 0x302 version, 0x330 frame request and 0x332 frame status and starts its init only when
    all four notifications are "empty": power `[0][0]`, frames 0, and the version's first byte 0xFF (the real
    version, `43 08 16 01 "B8H" ...` as the car's cluster answers, comes only to the explicit Get in init state 7;
    with the real record in the notification the init never started). It then needs clamp 15 on (0xC0A) and power
    management on. Init: 0x405 Get free elements (16), power Set `[3f][2]` then `[3f][1]` (Status `[p][p]`), 0x302
    Get, 0x330 Get `[frame]` for 1, 2, 3 (Status `[frame][0][0]`), show frame 1. Each request gets one Status
    (`mmi3g_most_ring_status`; a second one, from the notification, makes it repeat the power request). Element
    writes are logged as `cluster:` lines in the `-d unimp` log: 0x336 active frame, 0x3E0 text `[len][cell][hl]
    [charset 1 or 2 (UTF-8)][text]`, 0x3DC maneuver `[len][dc][n][symbol][direction][arms]`, 0x3DE distance bar,
    0x332 show/hide. Android Auto's guidance (`aaudio hmi ... "NAVSTATUS 1" "NAVTURN 21,192,128,0,64,160
    Ringstrasse" "NAVROAD Hauptstrasse" "NAVDEST 4200 600" "NAVDIST 800"`) gives active frame 3, maneuver symbol
    21 direction 0xc0 arms 80 00 40 a0, street "Hauptstrasse", "4,2 km", the ETA, "800 m" and show frame 3;
    `NAVDIST 250` gives the distance bar and the turn-to street (`\xee\x80\x9c` + street, UTF-8); the frame is
    hidden when the line source disconnects.
  - SIA: the Kombi CDEF handler takes 0x530 SIADaten `[status distance][unit][distance/100 u16][status time][days
    u16]` (status 1 no data, 2 due in, 3 overdue; both 1 is "no information available") and reports non-extended SIA
    capabilities (oil distance and time available). 0xD8 0x42C is the extended SIA record (`processStatusSIA`
    0x886396c, routed with 0x425-0x42F by 0x8864698): after `[00 00]` a 4-byte capability stream, then bytes 6-21
    `[x][x][oil status][oil flag][oil distance/100 u16][oil status][oil days u16][service status][unit][service
    distance/100 u16][inspection status][days u16]`. Its oil entry reaches the HMI's oil-change line even with
    non-extended capabilities, and statuses other than 1/2/3 print "-- / --" over the 0x530 distance, so the model
    marks the oil entry 1 (no data). The SIA screen shows "Next service in: 15100 km / 287 days".
  - Climate is CDEF (`CCarClimateCDEFHandler`, "CDEF get's used for CarClimate!"), on Kombi 0xD9 (dispatch 0x8846de8,
    only once the handler is ready): 0x405 seat heating levels (front left/right, rear left/right) with their
    popups (`[FL][FR][RL][RR][zones 3][x][popup mode]`; mode 3 opens both popups, so the model sends 0),
    0x406 KlimaTemperatur (4 bytes, front left/right, rear
    left/right; the DSI step is (byte - 55) / 5, 0.5 C from the ACTempMetric minimum, so 115 is 22 C), 0x407
    LuftVerteilung (handler 0x8846134: `[distribution FL][FR][RL][RR][4 flags][air volume][volume regulated]
    [stratification s8][auto][x]`, distribution 0 automatic), 0x408 KlimaSetup, 0x409 KlimaConfig, 0x410 KlimaStand
    (`[aux heating on][aux ventilation on][x][x]`), 0x411 ignored, 0x412 KlimaStandConfig (aux heater capabilities
    `[aux heater][ventilation][running time][timer][supplementary heater][quick heater]`), 0x414-0x416 aux heater
    timers 1-3, 0x420 SitzHeizung levels `[FL][FR][RL][RR]`, 0x421 seat ventilation, 0x422 seat capabilities
    (heater front/rear, ventilation front/rear). KlimaConfig and KlimaTemperatur are only
    used once persistence keys 0x100002 and 0x100006 (car model, 0 standard) have been read (flag 0x9a3bae0 == 3).
    0x409 is `[air circulation][rear][solar][econ][sync u8][middle exhaustion][setup button][indirect
    ventilation]`, each nonzero = available (2 to DSI `ACCapabilities`); one available entry gives the CAR menu its
    AC soft key (`airconditionSoftkeyAvailableChoice`, with the coding's air conditioning bit). The timer record's
    fields are read as BD +0x1a8, hours, minutes, day +0x208, month +0x220, year (+ a base byte) +0x238 and status
    +0x250, 8 bytes; byte 5 (month) rejects 0 and byte 6 (year offset) accepts 0 and 1 but not 9 or 10. The model
    sends 07:30 on 1 January, timer off. Set on the same function writes `[timer active][h][m][x][day][month]
    [year offset][running time min]`: Timer 1 set to 06:28 on 31.12.2026 sends `00 06 1c 00 1f 0c 00 00`,
    Running time 30 min `... 1e` and Timer status "T1 on" `01 ...`. The AC screen lists Auto recirculation,
    Synchronisation, Aux. heating, Aux. Ventilation, Running time, Timer status, Timers 1-3 and Solar operation
    from these capabilities; Aux. heating "on" sends Set 0x410 `01 00 00 00`, and each Set's Status keeps the
    screen on the new value. Seat heating and air distribution have no entry on this car's AC screen (Java shows
    them for the B8 Q5 combined climate and as popups), so the model's values (driver seat level 2, automatic
    distribution, air volume 5) only reach DSI. 0x408 KlimaSetup is 7 one-byte fields (record 3 of the CDEF climate model,
    elements +0x1a8 to +0x22c); field 1 is auto recirculation (0 off, 2 on). The CDEF setters (`CCarClimateCDEFHandler`
    vtable 0x96676bc slots 17-22) write one field and send the whole function: choosing "on" in the Auto
    recirculation dropdown sends Set 0xD9 0x408 `00 02 00 00 00 00 00`, the ring answers the Status and the screen
    shows "on". With 5 bytes the decoder failed on field 5 and the SH4 re-subscribed 0x408 every 2 s.
  - AM/FM tuner (`mmi3g_tuner.c`): FBlock 0x40 inst 1 on node `tuner` (0x0103), hooked into the ring through
    `mmi3g_most_ring_attach`. The car's slog shows "AMFMTuner (1) connected" and "ready" at 12 s and nothing for
    DAB, SDARS or TIM, so the car has no DAB tuner. TMC comes over the same FBlock (TMCStatus 0xC16). The FBlock
    holds 8 FM stations with PS, PI, PTY, TP and radiotext. ATSeek runs for 1.5 s and moves to the next station
    up (odd mode) or down; ATPI, ATFrequency, 0xC01 StationSelect and 0xCA2 (the HD-mode select `[kHz u32]
    [program]`, which the list uses once the HMI has set HD mode 0xCA1) tune. Requests are answered before the
    new StationInfo: the HMI ignores station updates while its select is pending (`AMFMTuner.selectStatus` 1,
    cleared by the request's answer). Waveband, StationInfo, Radiotext, TPStatus and ATLastSituation follow each
    tune. Records carry the `00 00` prefix (0x200, 0x201, 0xC06, 0xC31, 0xF0C); 0xF1D is an empty keyed array.
    - ATWaveband 0x200 `[waveband 1 FM, 2 AM, 4][sub FM][sub AM 1 LW, 3 SW, 5 MW]`.
    - ATStationInfo 0x201 `[ps][waveband][kHz u32][pty][pi u16][flags][quality]`.
    - ATStations 0xC10 (63 rows x 5) `[byte 01][ps][waveband][kHz][pi]` per row; DTStations_Freq 0xC17 (63 x 8)
      adds pty, flags and a byte.
    - ATLastSituation 0xC50 has 4 u32. The HD Radio functions 0xF0C-0xF22 and 0xC31 are zero records of the
      sizes the classes parse.
    - ATRegionCodeInfo 0xC06 is `[region]` and 12 u32 kHz (the devctrl divides by devctrl+0x110, 1): max, min,
      step for MW, LW, SW and FM, stored as the devctrl's band table indexed by DSI waveband - 1 (FM, SW, MW,
      LW); region 1 gets special MW handling. The model sends Europe (region 0, MW 531-1602/9, LW 153-279/3, SW
      5900-6200/5, FM 87500-108000/100). The tuner numbers its regions 0 undefined, 1 Europe, 2 North America, 3 Japan
      and so on to 11 (names at 0x9073fdc). With car region 2 the model sends 2 and the US bands (MW 530-1710/10, FM
      87700-107900/200) and moves its FM stations onto that raster; LW and SW keep the European values.
    - CGAMFMTunerDevCtrl (0x8349e64 dispatches statuses by FktID) reports ready when 25 flags at devctrl+0x988
      are set (0x83472c8; config presets them in 0x83456fc); 8 is ATStationInfo, 0xc ATWaveband. It also needs
      six init steps at +0xa14 (0x8347910).
    - Station list: the devctrl ignores ATStations/DTStations statuses while it starts up (devctrl+0x70 = 3, in
      0x8347378) and forwards the list to DSI (`deviceStationListFM` 0x835793c, `updateStationListFM` 0x8360c2c,
      which takes ATStations unless +0x14c) when DTStationsTrigger 0xCCC goes from running (1) to stopped (0)
      (0x8347454). The model runs such a background scan 5 s after the first Notification Set, and again when
      the SH4 sets a trigger. An empty list makes the HMI show only the active station.
  - dev-mlb/devn-mlb (`en1`, IP over MOST at 10.0.0.100) is a separate path through the MLB core (see the INIC
    entry); the NAL's control traffic is all on ch 3/4.
  - FBlock 0xFB inst 1 is the IOC's (`CIOCPresCtrl*`: Persistence, OnOff, versions, AmiCable, Lin...), functions
    0xD00-0xD11. 0xD08 is an RpC by id: Get `[00 id]` is answered by Status `[00 id][value]`, Set `[01 id][data]`
    by Status echoing it. Id 0x31 is a dataset: Get `[00 31][ds 0 0 0 len]` returns those 5 bytes, len-2 data
    bytes and their CRC-16/CCITT-FALSE (big endian; a bad CRC makes the SH4 use its defaults), and a dataset Set
    is echoed. Other values are 1 byte except 0x21 and 0x3b (2) and 0x30 (4); 0x3b needs byte 0 = 0 and byte 1
    <= 3, 0x39 <= 5, 0x40 is a list of `[val][crc16]` (len % 3 == 0, the CRC over the one byte; a bad entry takes its
    default). The model keeps written values in RAM and answers unwritten ones with zeros, as a fresh unit,
    except 0x2f, which is 1, 0x18 (vehicle model line) and 0x40, which
    come from `mmi3g_car_coding` (`mmi3g_car.c`), and dataset 3, persistence key 0x140023
    (TEL settings; dataset n is key 0x140020 + n), whose byte 2 holds the phone coding (bit 0 HFP, 1 Bluetooth,
    2 NAD; SysConst 55, 43, 56): zero there is "Telephone is not installed.", and `mmi3g_car_dataset` codes HFP
    and Bluetooth; persistence then connects ("Upgrading to 1") and SPHPowerManagement starts
    2-3 s after SPHPersistence (the car: 1 s). Datasets 7 to 32 code the same CAR menu entries one by one, in the order of RpC id 0x40; 27, the
    clock, at 0 hides SETUP > Time.
  - `CIOCPresCtrlPersistence` maps each persistence key to an RpC id in one switch (0x8911f80, the id in r0,
    the key from the literal pool): 0x1d 0x100060, 0x1e 0x100062, 0x1f 0x110001, 0x21 0x120000, 0x22 0x120001,
    0x23 0x120002, 0x25 0x120004, 0x2e 0x130000, 0x2f 0x130001. 0x130001 is FLAG_LAST_ON (namespace 3):
    `COnOffFSMHandler::start` reads it, `processPersistenceEventData` sets the FSM's last-on flag from it (a read
    error counts as 1), and with the flag 0 terminal 15 on takes the FSM to state 32 (MMI off, standby with MOST)
    instead of 1 (on), so no audio source starts. It is written when the unit goes down; a car parked with the
    MMI on, the usual case, reads 1, which the model answers. 0x130000 is the system-reset flag that
    COnOffPresCtrl writes with the network mode.
  - FBlock 0xFB status layouts (MMI3GApplication's catalogue; the engineering menu's "per 3" keys name them):
    0xD01 IOC software name (10-byte string) and day, month, year; 0xD02 application version major, minor, day,
    month, year; 0xD03 bootloader (u8, u16); 0xD05 the main unit's hardware index (u8) and variant (u16), the car's
    0xd1 and 9307 (`+++ HW index: d1 variant: 9307`; the update's device list takes MU9307 from it, and an
    unanswered or other variant shows "variant conflict" with an empty MainUnit variant); 0xD09 MOST/INIC
    version (20-byte stream); 0xD04 and 0xD0E are reads by a u16 key (`04 00`, `03 2d`...) answered as `[key][string
    <= 13]` (the model sends the key alone, and the firmware then takes the value from an uninitialised buffer; only
    0xD0E `03 2d` gets a value, 0: persistence key 0x300007, handset cradles in the high nibble and the Bluetooth
    handsets in them in the low one. Unanswered, it read 0xff (none) on stock and 0x20 on a card, and the two cradles
    put "Device not yet ready: BTHS0(0)" in front of the Update menu); 0xD0A one byte, taken as battery voltage in
    0.1 V (key 0x23 "x100mV"); 0xD11 the AMI cable code
    (u16: a 1-byte status is ignored and the registration repeated 6 times). The SH4 registers for 0xD0A-0xD0C
    and, about 86 s into a boot, 0xD11 with Notification Set `[01][00 00][fkt]` and polls 0xD02-0xD05 and 0xD09 every second until they
    are answered. `mmi3g_ioc_vehicle.c` answers these Gets (INIC 1.10.07 / 2.01.11), the 0xD0A and 0xD11
    notifications with their status and echoes Sets; `mmi3g_ioc_swdl.c` answers 0xD02 and 0xD03 from its
    versions. The SWDL's installed IOC version is `major << 8 | minor` of these (0x862847e for the application,
    the minor byte sign-extended, so a minor of 0x80 or more reads as 0xffffffxx), compared with metainfo's decimal
    `Version`: K0257_6's application 1590 and bootloader 789 are `06 36` and `03 00 15` on the bus. With the
    earlier 15.90 and 7.89 the update menu showed MuIOC as 3930 and 1881.
  - 5: vehicle sensors, read by ndr (`CProcessCh5_hfs`), one record per read: `[tag][sub][len16 LE][data][ms16
    LE]`. Tag 0 is a list: sub is the item count, len the bytes of all items, each framed the same way. Tags: 1
    gyro (u32 sum of 10-bit samples, u16 count, zero 512), 2 wheel ticks (sub = wheel bits, u16 per wheel), 3
    wheel direction (a byte per wheel, 2 backwards sets reverse), 12 reverse gear, 14 gear position, 15 gyro
    temperature (sub bit 1 valid, s16 at +2 in 0.1 C), 16 accelerometer (x/y/z u32 sums, u16 count; ndr's ADC is
    10 bits, 3300 mV, 500 mV/g). The car's IOC sends 1, 2, 3, 15 and 16 every 160 ms. The model sends a tag 0
    list of 1, 2, 3, 16 (and 15 every sixth) while ch 5 is open: a parked car, ignition on, the direction in tag 3's
    first byte only and the gyro at 50 C as on the car (`01 00 00 00`, 45-54 C), which
    `emu/ioc-vehicle.py` changes through chardev channel 0xF5 (`speed=30 reverse=1 yaw=5 temp=30 voltage=12.4
    ignition=0`; ignition sets OnOff byte 2; `opsrear=` and `opsfront=` set the parking distances). ndr shows them in `/dev/ndr/debug/name/sensor/...`
    (`WheelCounter/AllWheels`, `ReverseGear`). `rpm=`, `light=` and `fuel=` (and `speed=`, `reverse=`) also set
    the gateway's 0xDA driving data.
  - Fault memory (`mmi3g_ioc_dtc.c`, after V850app 1590). The IOC keeps the DTCs; the SH4 only reports test results. 279
    tests: 0-80 are the codes a tester sees, 81-278 belong to one of them (170-246 to 01043). MMI3GApplication
    subscribes to 0xD0B and 0xD0C and sends 0xD0C Set `[test u16][passed][n][n bytes]`, answered with Status `[2][the
    first 4 bytes]`. `ff ff 02 00` clears everything. After a clear the IOC sends 0xD0C Status `01 ff ff 00 00`, on
    which the application tests again. 0xD0B Status is `[event][test u16][code u16][symptom][status][freeze frame]`,
    event 2 on a change, 1 the answer to a Get `[code u16][symptom]`; status 0x40 failing, 0x20 stored, 0x10 not
    tested since the clear. A failed test is stored after the code's delay (0 for both below). Passing again, a code
    of kind 0x80 is erased, the others stay as sporadic.
    - 03276 (software version management): test 4, `CASWDLSvmManager`, about 85 s into a boot; erased when it passes.
    - 01043 (incorrect software version): `updateConsistencyErrors`, about 2 minutes into a boot, bit n of its errors
      is test 234 + n: 235 an image version, 242 the checksum of `/HBpersistence/SWDL/MainUnit-version2.txt`. Stays
      sporadic. The freeze frame's five bit words are tests 170-246; a car's VCDS log with bit 65 matches test 235.
      To set it, give the file CRLF-less lines `[expected_images_versions]`, `41 ifs-root-version = 1076`, `[CRC]` and
      the CRC-32 (`%x`) of these lines, each with CRLF.
    - `emu/dtc.py -s /tmp/ioc.sock read` is the tester (`clear`, `clear:3276`, `frame:1043`; `fail:4` and `pass:4`
      report a test in the application's place). It sends KWP2000 requests on chardev channel 0xF7: 18 02 FF 00,
      14 FF 00 and 12 00 04 with the code; the gateway and CAN in between are not modelled. The memory outlives a guest reset but not
      QEMU. Not modelled: the ignition and undervoltage conditions, the aging counter, date and mileage.
  - Android Auto's car inputs with the card (`aad` from `/mnt/efs-system/bin`): `aad` gets `EAGAIN` on
    `/dev/flexgps` (ndr holds it), reads ch 5 and gets tags 1, 2, 3, 15 and 16 as on the car (`ch5: tag 3 02 02 02
    02` while `reverse=1`; no tag 12, as on the car), and the HMI's car lines `LIGHT`, `FUEL`, `DRIVE`, `RPM` follow
    `ioc-vehicle.py` (`aaudio hmi <s>` in place of `aad` prints what the HMI sends). No `POS`: the HMI's position
    comes from `DSINavigation`'s SoPos, and with no map data the navigation never initialises ("Navigation not
    initialized 80000ms after bundle AppNavi start", NaviInitialized false). With ndr slain, `aad` reads the
    receiver (`gps: reading /dev/flexgps`, `gps: fix ...`) and follows the model: after `gps 52.5200 13.4050 34 50
    90` on the chardev, `aad`'s next start logs `gps: fix 525200000 134050000`. It logs only the first fix and every
    600th, without speed or heading. vdev-flexgps keeps queueing while nobody reads, so a
    new reader first gets the oldest queued telegrams: a position moved while the device was unread shows only
    after that backlog.
  - 8: front panel keys (`CKeyPanelDevCtrl`, also ejecthandler). 9: IOC
    presentation-control requests (`CIOControllerPresCtrl`, 22 bytes `{domain, 0, op, id, data[18]}`, 8-byte
    answers). 6, 7: SWDL. `mmi3g_ioc_swdl.c` models the IOC's side: SH4 OnOff reset reason 4 restarts the IOC
    in its bootloader (OnOff byte 0xc = 6), which speaks KWP2000 on ch 7 (session, read id, download, transfer,
    exit, CRC routine, reset); presctrl domain 3 answers ids 0x10 and 0x11 (application and bootloader version)
    and 0x12 (hardware index, MU variant), though no boot or update so far sent them on ch 9. Frames
    `[0xf6][len][text]` on the `ioc` chardev set the model's state: `app=N` and `bolo=N` (versions, K0257_6's
    1590 and 789 by default) and `swdl` (an SWDL request already pending, to boot a flash saved in the middle of
    an update). The SH7785 watchdog (`sh7785_wdt.c`) resets the board.
  - Ch 8 key frames (IOC to SH4, 26 bytes). MMI3GApplication's `CBitInterpreter` maps bits to DSIKeyPanel keys,
    which the HMI's `KbdHandlerDSI` turns into its own key codes. Byte 0 bits 0-7: radio (KEY_TUN), media, name
    (KEY_MAIL), tel, nav, info (KEY_TRAFFIC), car, setup; byte 1: next, soft key NW, SW, prev, NE, SE, back, knob
    push (KEY_MENU, the HMI's INC_MENU_ENTER: the panel has no separate MENU key); byte 2: volume push (KEY_VOL,
    the on/off key: short or long press is timed in MMI3GApplication), eject, display (display off/on). Keys fire
    on edges against the previous frame. Bytes 4/5 count volume knob steps and 6/7 the control knob's (encoders
    17 and 16); the even byte is a positive count, the HMI's RIGHTTURN, which moves a list cursor up, the odd one
    negative (LEFTTURN, cursor down); every frame with a count fires. Byte 8 is the joystick (per nibble 0 centre,
    1-8 clockwise from north), bytes 0x14-0x17 the steering wheel (nibbles: 1 pressed, 3 double, 4 long; 0x14 roller left,
    mode, 0x15 roller right, PTT, 0x16 two signed roller counts, 0x17 info). Byte 9 is the key source: 0 the front
    panel (keyboard 1, FCC), anything else keyboard 2 (the rear console table).
  - The SH4 sends ch 8 frames `22 <on> <byte 0 mask> <byte 1 mask> 00 00 01 02` to switch a key's light on or off
    (`CKeyPanelDevCtrl::sendDataToIPC`, the key in the receive layout's bits); the HMI sends them around each key
    press. The IOC does not answer them.
  - Ch 9 requests come from telephony (domain 2, the cradle "mobile interface": op 1 id 3 at startup asks its
    state) and Bluetooth (domain 3 id 7, a cradle measurement during autopairing). The SH4 reads 8-byte answers
    `{domain, -, op, id, data[4]}` and always reports them as RESULT_OK; telephony takes each data byte as an MI
    message (1/2 alive without/with phone, 3/4 keys, 5 PTT, 6/7/0x10/0x11 antenna, 0x14 no cradle). The model
    answers domain 2 with 0x14, as a car without a cradle, and echoes the first 4 data bytes otherwise.
  - `emu/ioc-key.py` drives the panel through `-chardev socket,id=ioc,path=...,server=on,wait=off` (one client
    at a time): `ioc-key.py -s SOCK [-m MONITOR] [-v] setup turn:-1 push back`, or without actions a REPL
    (`ioc>`, or a script on stdin). `KEY+KEY` presses keys together, `KEY:S` holds S seconds, `turn:N`,
    `volume:N`, `joy:DIR`, `wait:S`, `shot:FILE.png` screendumps through `-m` (`-monitor unix:...,server,nowait`), `keys`
    lists names and aliases; `-v` prints what the SH4 sends on channels 2+ and decodes the key lights. From the
    Radio FM screen the HMI follows the keys as on the car: SETUP opens Setup Radio FM, the knob moves the cursor,
    push opens a value popup and selects (Traffic prog. on shows TP), back closes it and returns to Radio, the
    soft keys open Memory, Waveband, Tuning and Sound (and its Volume settings submenu), CAR, NAV, TEL, MEDIA,
    INFO and NAME switch modes and light their key.
- FPGA eide channels (+0x60000 CD-ROM master, +0x800000 HDD slave, interrupt 12), the XSYS ATAPI core around a QEMU
  IDE bus: taskfile at +0x40 (16-bit registers 4 bytes apart), device control at +0x78, core version at +0x14
  (0x08072501 as on the car) and from 0x2000 the table of decrypt modules (CPPM at 0x4000 and CSS at 0x8000 on the
  CD channel, ended by 0xffffffff). +0x0c bit 0 latches INTRQ's rising edge and is write-1-to-clear: the driver
  checks it before it reads status, so a level would storm. INTRQ falling (a status read) clears it too, as it
  must for EXECUTE DEVICE DIAGNOSTIC (below, Timing). +0x10 bit 0 gates the interrupt. With the FPGA DMA
  engine present devb-eide runs MDMA2 through a FIFO 64 KB above each core (+0x70000, +0x810000), which a DMA
  channel moves to or from RAM: +0x00 bit 4 sets the write direction, bit 5 resets the FIFO, bit 9 reads as the DMA
  request (read: FIFO holds data; write: the drive wants it). The model reads a whole ATA DMA command into the FIFO
  and holds INTRQ until the FIFO is drained, so the end interrupt follows the last word; a write starts once the
  FIFO holds all its sectors. The FIFO reports not-ready to the DMA engine while empty, which stalls the channel.
  ATAPI DMA goes through the same FIFO. devb-eide moves at most 64 KB per DMA start (`hbfpga_setup_dma`): a
  longer transfer (io-media's READ CD of 64 audio sectors, 150528 bytes) is chained, each start but the last with a
  completion pulse whose handler checks the channel and resets it with an error unless it is done. The DV-04
  model enlarges QEMU's IDE buffer to 256 raw sectors for such reads.
  A CD drive identifies as the car's (IDENTIFY `FUJITSU TEN DVD-ROM DV-04 FEAT1` 1423, INQUIRY `FJ-TEN`
  `DVD-ROM DV-04FT1`): libmldr loads a drive driver only for vendors in its table, and without one
  srv_drivehandler answers dev-irc's DCMD_HBDRV_GETLOADERINFO_QUEUED with EIO (`dev-irc: error in devctl errno=2
  errCode=5` on the console every second). `mmi3g_dv04.c` takes the drive's ATAPI commands before QEMU does: the eide
  core's taskfile window catches the packet's last data word and the command register, the model answers its own
  commands (INQUIRY too) and hands the rest to `ide_atapi_cmd`, and it replaces the drive's media-change callbacks: REQUEST SENSE returns 20 bytes with the drive temperature in bytes 18 and 19 (raw 140, state 1
  normal), which libmldr reads; with the tray open and the medium still in (a guest eject), TEST UNIT READY and
  REQUEST SENSE report 2/3E/00, the disc in the slot. The drive pulls a disc left in the slot back in by itself,
  10 s after the eject (a guess): libmldr's Fujitsu status counts 2/3E/00 that lasts over 15 s as loaded, and
  ejecthandler's own retract (`no autoinsert drive detected. Start timer 15s`, then `retract timer expired`,
  `insert???: %s, Check: %d`) only loads when the loader status is DISC_EJECTED (3) or LOAD_EJECT_FAILURE (6).
  libmldr's disc status (`+0xf0` of its drive data, ejecthandler's names: 2 NO_DISC, 3 DISC_EJECTED, 4
  DISC_LOADED, 5 DISC_IN_A_SLOT) comes from the sense code: 0 loaded, 2/3A/00 no disc, 2/04/00 and 6/53/80 in a
  slot, 4/53/00 failure; nothing in the Fujitsu path sets 3, so for a DV-04 the timer only logs. Its mechanism
  status (`+0xf8`, passed unchanged through srv_drivehandler: 1 initialising, 2 ejecting, 3 loading, 6 after
  any other sense) comes from 2/04/01 (ejecting), 2/04/02 (loading) and 6/29 (initialising). The MME follows the
  CD through `/srv/hbdrv0`, not mcd (mcd's only client is the SWDL): its path monitor drops the `/fs/cd0` media
  store only on a notification with mechanism status 2 or a periodic check that finds NO_DISC, and inserts it
  again once `/fs/cd0` opens. So the model answers 2/04/01 for 2 s after the eject, then 2/3E/00, and 2/04/02 for
  3 s while the disc goes back in (both durations guesses), then 6/28/00; media commands in those windows get
  the same 2/04 sense. A host load (START UNIT with LoEj) of a disc in the slot takes the same path.
  mme.conf prunes a store of storage type 2 when it becomes unavailable (`<WhenUnavailable OnEject="true">`), and
  the CD's `devb` store is type 2: the eject deletes its rows, and the reload inserts it as a new store
  (`state_change_nonexistent_active`, same identifier, 3 s after the retract) and rescans it. The HMI shows "No
  playable medium inserted" in between, then plays the disc's first track from 0:00, not the ejected track; with
  the firmware's prune setting the car should do the same. Checked on an MP3 CD (flat, and nested folders with
  two eject cycles, with and without an SD card): the track plays again about 1 s after the store comes back.
  `-drive if=ide,bus=0,unit=0,media=cdrom` and `-drive
  if=ide,bus=1,unit=1,file=...` give `/dev/cd0` and `/dev/hd0`; `emu/run.sh` adds both. `emu/mkhdd.py` builds the
  sparse 40 GB `out/emu-hnav-eu/hdd.img` as the car's disk: primaries of type 79 (`/mnt/sss`), 77 (`/mnt/nav`) and 187
  (`/mnt/gracenode`), logicals 78 (`/mnt/mediadisk`), 187 (`/mnt/mmebackup1`) and 187 (`/mnt/persistence`), in
  srv-hddmgr's order. The sizes are guesses. It boots the emulator once and formats them with the firmware's
  `mkqnx6fs`, as `format-hdd` does, under `-icount shift=2,sleep=on` (about 4 minutes on devbox). Without
  icount devb-eide sent `mkqnx6fs`'s WRITE DMAs about 30 s apart, each done within a millisecond with no DMA,
  INTRQ or interrupt-rate anomaly, and the first partition did not finish within the 1200 s timeout. Given a fifth argument, an ISO image, a second boot copies its `tts` and
  `recog` trees to `/mnt/sss` (remounted read-write once hddmgr has mounted it, `/mnt/sss/.boot`); `emu/run.sh`
  passes `speech.iso` from `tools/stock_fw.sh <fw> speech`, which takes the update's own `sss/tts <lang>/0/default` and
  `recog <lang>/0/default` (metainfo destinations `/mnt/sss/tts/<lang>`, `/mnt/sss/recog/<lang>`): EU has TTS for de_DE,
  en_GB, en_SA, es_ES, fr_FR, it_IT, nl_NL, pt_PT and ru_RU, recognition for all but ru_RU, no en_US.
  SSSProcess (`default.cfg`) reads them from there; the car's slog shows `/mnt/sss/tts available` right after
  the mount. Without them SSSProcess reports no language and the HMI's SDSManager stays in state 0, which the
  MFL voice key shows as "Speech dialogue system not available"; the coding side (SysConst 33, EOL flag SDS:
  APP_DEACTIVATION bit 0 clear) already enables it. With the data the voice key starts a dialogue: ext alloc of
  the amplifier's source 1 (microphone reference), sync init BTUL and SYS1 (label f811) to sink 4 with fader -7,
  0xD1D sink 1 to 0 and sink 4 to 59 in 20 ms, the beep and prompt on tones1, and at the end sink 1 back to 47
  in 200 ms, sink 4 to 0, its disconnect and the deinits.
- FPGA MLB core (+0x80000, interrupt 8), dev-mlb's link to the MOST INIC. +0x00 control (bit 0 holds the INIC in
  reset, bit 1 the core), +0x1c an index register whose bytes 0-3 are the core version (0x5701xxxx: dev-mlb accepts
  0x5501, 0x5502 and 0x5701; the last two swap the FIFO words, so data is big-endian on the bus). Modules follow
  every 0x20 bytes from +0x20 until one whose +0x0c top byte is 0: +0x00 data FIFO, +0x04 tag, +0x08 MLB channel,
  +0x0c type << 24 | buffers << 16 | size in words, +0x18 interrupt source (bit 0, write 1 to clear) and +0x1c
  enable. The type is a bit mask: 0x01 control, 0x02 async, 0x04 sync receiver, 0x10, 0x20, 0x40 the
  transmitters; dev-mlb gives a module a write handler only when a bit of 0xf0 is set (otherwise `writev` fails
  with ENOSYS and devn-mlb shuts itself down at the first packet). A tag is bit 18 start, bit 17 data, bit 16
  end, bit 19 error and the word count; the driver writes the words, then the tag, and waits for the interrupt.
  Its ISR walks the modules in order and takes the first whose +0x18 bit 0 is set, clearing that module's
  enable; +0x18 therefore reads source AND enable, or a serviced receiver hides a later transmitter and the
  level interrupt storms ("Out of interrupt events!"). Interrupt enable is "write 1 to +0x18, set +0x1c bit 0".
  The model has four modules as dev-mlb's clients expect: control rx/tx (mod0/1), async rx/tx (mod2/3, devn-mlb's
  MOST packet channel). `-chardev ...,id=mlb` gets a copy of `[mod][len16 LE][bytes]` both ways, and
  `[0xff][0][0]` when the INIC leaves reset.
- INIC behind the MLB (`mmi3g_inic.c`). The async channel carries INIC port messages with a 16-byte header:
  `[PML 2][PMHL 5][FPH 0x0c][b4][node 2][0][len+6 2][ethertype 2][0][0][type | len >> 8][len]` and len bytes
  (at most 1008). Towards the INIC b4 is 1 and node the target (0xffff broadcast, devn-mlb's `Broadcast addr`);
  from it node is the source and b4 the receive type (2 or 4 broadcast). Type 0xa0 is data (0xb0 when the
  Ethernet destination's byte 3 is 1); type 0 is a control frame `[node 2][link]` that changes devn-mlb's MAC to
  `00:00:00:00:<node>` and sets the link (1 up), the car sends none. devn-mlb builds Ethernet frames with
  destination ff.. (broadcast) or its own MAC and source `00:00:00:00:<node>`, so nodes are addressed by the last
  two MAC bytes. The car's slog shows "Broadcast rcvd (type: 0x04, addr: 0x0100)" from its own node when en1 gets
  its address: the INIC hands the MMI's own broadcasts back, and the model does the same. IP over MOST
  (`start_network.sh`, `/scripts/setipovermost.cfg`): io-net `en1`, `mac=000000000100` (node 0x0100), 10.0.0.100/24.
  MMI3GApplication's peer is 10.0.0.20 (`http://10.0.0.20/D4/Actslide.htm`, IPCheck: the radio unit's DAB
  slideshow/journaline server); the model answers ARP and ICMP echo for it as node 0x0103 (the tuner node).
  `-netdev user,id=most,net=10.0.0.0/24,host=10.0.0.20 -global mmi3g-fpga.most-netdev=most` bridges en1 to a
  QEMU netdev instead (the built-in peer is then off; slirp answers 10.0.0.20 itself, MACs the guest learns are
  mapped back from their last two bytes). A MOST packet carries at most 1008 bytes; slirp ignores the MSS the
  guest offers (968) on connections the guest opens and sends 1285-byte segments, so the bridge splits larger
  IPv4 packets into fragments, as a router onto the MOST link would (`inic: <n>-byte IP packet in <k> fragments`).
  The guest reaches the host's own ports at 10.0.0.20.
- FPGA DMA engine (+0x1800, 0x800 bytes; libpcidma, linked into devb-eide, devb-sdc, dev-sysregs, NVMiniRM and
  deva-ctrl, source in `src/deva-ctrl-hbfab/pcidma_fpga.c`): +0x00 bit 0 reset, +0x08 channel count (4), +0x0c a
  version index register (bytes 40 01 01 00 08 36 5a: `08365A [mod.40 rev. 1.1.0]`, the car's). Channel n at 0x40 *
  n + 0x400: CCR (31 FPGA to PCI, 30 enable, 29 increment the FPGA address, 28 increment the PCI address, 27 last,
  26 owned by the engine, 24 error, 0-23 length), FPGA address (a BAR offset), PCI address, next/current descriptor,
  interrupt enable, status (write 1 to clear), mask and the interrupt number the library attaches to (3 in the
  model, a guess). Done is CCR with bit 26 and the length clear. The model latches status only with the
  interrupt enabled, as the real engine must: `start` enables the interrupt before it writes CCR, so a status
  left from an earlier transfer without interrupt would fire at once and the ISR would take the not yet started
  channel as failed. Drivers name
  channels 0x100 + n: devb-eide
  `dmachannel` 0/1, devb-sdc `-C0x102`/`-C0x103`.
- FPGA SD hosts (+0x440000 `sdcard1`, +0x420000 `sdcard2`, interrupt 13; devb-sdc-hbfpga, `Mod:53 Date:08445A
  Ver:2.1.6`): +0x04 command FIFO (first word `[0x40 | cmd, arg 31-8]` byte-wise, second arg 7-0), +0x08 response
  FIFO in wire order (`[cmd][status BE][crc]`, R2 `[0x3f][16 bytes]`), +0x0c type (bit 1 response, 0 136-bit, 3
  busy, 5 data, 4 write, 7 multi-block), +0x10 control (8 starts the command, 2 read direction, 1 4-bit bus, 3/6/7
  resets, 13 clock), +0x14 status (0x514 idle, 5 FIFO above its high mark), +0x18 interrupt enable, +0x1c flags (0
  done, write 1 to clear, 0x7e7a errors, 0x140000 idle), +0x20 clock divider, +0x28 interface (0 power, 5 card
  detect enable, 7 card change, write 1 to clear, 12 write protect, 13 no card; the car reads 0x3000 empty, 0 with a
  card), +0x2c block count, +0x30 block size, +0x3c version index, +0x58 log2 of the data window (15: the window at
  +0x8000, 32 KB), which the driver moves by PIO (single-block reads) or DMA channel 2/3. QEMU's SD card answers the
  commands: `-drive if=sd,index=0,format=raw,file=...` is `sdcard1`, `index=1` `sdcard2`, an image of a power-of-two
  size up to 2 GB (SDSC) or a multiple of 512 KB above (SDHC). A slot without a drive reads like the car's empty one
  (`ifcs:3000`). devb-sdc runs `auto=none` and leaves mounting to `/dev/medialauncher`; by hand, `mount -e
  /dev/sdcard10` makes `/dev/sdcard10t12` and `mount -t dos` mounts it. Cards swap on the monitor (`eject -f
  sd0`, `change sd0 <img>`): three swaps in a boot gave REM_SDC/ADD_SDC each time, and the shell, `ls /fs/sd0` and
  devb-sdc-hbfpga still answered minutes later. `emu/mksd.sh [card dir] [img]` packs a directory (default the
  built card) into a FAT32 image labelled UPDATE (`SD_MB`, default 256) for `SD=`.
- GPS receiver on SCIF0 (`/dev/ser2`, 57600 baud): a u-blox ANTARIS4 (ATR062x, firmware 5.00) as vdev-flexgps
  expects. dev-sysregs maps GpsReset to FPGA +0x0 bit 3 (1 holds it in reset) and GpsRom to +0x8 bit 3 (1 boots the
  ROM core, 0 the flash core); leaving reset, the model prints the u-blox `$GPTXT` banner (`HW ANTARIS ATR062x`,
  `ROM CORE 5.00` or `EXT CORE 5.00`, `ANTSTATUS=OK`), from which the driver takes UBX support, the model and
  firmware 500. The driver then sends its static `GPS-ATMEL-CONFIG 2.1.0`: CFG-PRT, -ANT, -DAT, -FXN, -NAV2, -NMEA,
  -RATE, -RXM, -SBAS, 6-byte CFG-MSG (rate per target, index 1 the SH4 port) and CFG-RST with reset mode 2 (GPS
  only, no reboot). The model acks each CFG, answers MON-VER and MON-HW (72 bytes for FW5) polls and sends every
  second the NAV (POSLLH, STATUS, DOP, SOL, VELNED, TIMEGPS, TIMEUTC, CLOCK, SVINFO with 8 satellites), MON and NMEA
  messages the configuration asks for. vdev-flexgps counts the 12 cyclic UBX telegrams per second against its 10 ms
  clock and resets the receiver once more than 60 are missing ("Diskrepanz Ubx Telegramm Anzahl"). Time is the
  host's (GPS week and leap seconds), the position `-M 'mmi3g,gps=48.7787 11.4245 374'` (lat lon [altitude m [km/h
  [heading]]], the default), and a `-chardev ...,id=gps` takes the same lines to move it.
- FPGA audio (`mmi3g_audio.c`), deva-ctrl-hbfab (playback, interrupt 7) and deva-ctrl-hbfacb (capture, interrupt
  6). Both feed their FIFOs with the SH7785 DMAC (all six playback ports share channel 0, capture uses 5), from
  io-audio's fragments in 1024-byte FPGA pages.
  - Playback ports, a 0x10000 window each: data FIFO at +0, byte registers at +0x8000: +0x00 control (bits 0-1 rate
    divider: 0 /1, 1 /2, 3 /4; written 4 then the value to reset), +0x08 config (bits 7-6 voices, 0x80 stereo;
    bits 2-1 native rate 0 44100, 1 22050, 2 11025; bit 3 resize), +0x0c page size / 64, +0x18 status
    (write-1-to-clear: bit 0 data request, bit 5 underrun), +0x1c interrupt enable (0x21), +0x20 index register
    (0 revision, 2 month, 4 year, 5 week), +0x24 page words. The car's ports: ent3 +0x240000 stereo 44100, navi
    +0x180000, SDS +0x160000 and tones1 +0x2a0000 mono 44100, BT-Tr +0x140000 and NAD +0x300000 stereo 11025,
    `FPGA revision 3/2007 KW33 rev 42`. TxEnable prefills two pages and enables 0x21; each played page raises a
    data request and the driver DMAs the next one. The driver tells io-audio a fragment is done when its last
    page's DMA starts, and STOP resets the port without its flush mode, so a stream's last fragment or two do not
    reach the FIFO. With config bit 3 set the driver takes fragments smaller than the 1024-byte FPGA page and
    writes their size in words to +0x24; without it, a smaller fragment fails with `HBFAB: no buffer resize suport
    in FPGA (got 256, need 1024)`, which is how SSSProcess's handsfree output (64 stereo frames on BT-Tr) failed.
    The model sets bit 3 on every port and makes a written +0x24 the page size.
  - Capture (MicINRefBTNad, +0xe0000): 16-bit registers at +0, data FIFO at +0x8000 (the `mapped at 0xc00e8000`
    in the log). +0x00 bit 1 run, +0x08 config (bits 0-3 page size 1 << (n + 1), bits 8-10 voices - 1, bits 7-6
    rate as above), +0x10 interrupt enable, +0x14 status (write-1-to-clear: bit 1 data, bit 2 overrun), +0x20
    index register. The car: 8 voices at 11025, `FPGA revision 1/2007 KW07 rev a`.
  - The capture port raises its data request again after each page the DMA drains while another page waits, so
    a late interrupt does not leave a backlog.
  - The model plays each page at the port's rate / divider and writes it to `<audio-dir>/<port>-NNN.wav`, one
    file per start (`-global mmi3g-fpga.audio-dir=DIR`); capture reads `-global mmi3g-fpga.audio-in=FILE`
    (raw or a WAV's data, looped) or silence, and writes what it delivered the same way. A playback port whose
    FIFO runs empty raises underrun and stops, which the driver answers with a port reset.
  - The BT module's PCM port: with `-chardev socket,id=btpcm,...` the capture port's clock also runs the module's
    PCM, 8 kHz 16-bit mono each way (the FPGA's ASRC is a nearest-sample resampler). Each capture page sends the
    module the matching span of BT-Tr channel 1 (what SSSProcess sends the phone) and puts what the module sent
    into capture voice 2 (1-based, SSS's `Rec_1`, the phone's downlink). `btphone.py --pcm` is the other end.
    BT-Tr channel 2 (SSSProcess's far-end output for the speakers) goes to the MOST connection labelled 0x50
    (BTDL, label 5002), which the call connects to amplifier sink 2.
  - Where the FPGA sends the ports is set by dev-sysregs' FPGA top registers: +0x08 InicTdmEn (bit 8) and
    Dsp0TdmEn (bit 9) switch the TDM links to the INIC (MOST) and the DM642, +0x40 SdsToAsrc, BtAsrcSel,
    NadAsrcSel pick what goes through the sample-rate converter, +0x00 MicAdcRst / AudioAdcRst. With InicTdmEn
    set the model hands tones1, SDS, navi and BT-Tr's channel 2 to their MOST resources (above). On the 3G Basic
    (9304) ent3 goes straight to the MME resource (M51D). On the High ent3 goes over the TDM link to the DM642 as its mixer input 2 (`DSPIN_TDM2_20`) and needs Dsp0TdmEn as well: it reaches the
    MME resource (M51D) only while the DSP's mixer routes input 2 to an output (`dm642: routes 1:1:2`, the
    route `aaudio -m 2` sets through the HMI's graph), the way AUX's ADC is input 3. That is the car's result:
    `ent3` written under 21 or 20 is silent (ANDROID-AUTO.md, cards 1120-1123); that the route makes it audible
    is the emulator's assumption until the car runs `aaudio -c 20 -m 2`. NAD has no model. io-media-nvidia's
    2wire mediafs
    opens io-audio's preferred PCM device; media playback otherwise reaches the DSP through io-media's mixer
    graphs, not the FPGA ports.
  - Nothing in the firmware plays a file from the shell, and its tone sources need a phone, SDS or an amplifier
    grant. A test client goes on a CD image: `-drive if=ide,bus=0,unit=0,media=cdrom,file=x.iso` mounts at
    `/fs/cd0`.
- FPGA UARTs (+0x10000, +0x500000, +0x520000, interrupt 11; `mmi3g_fpga_uart.c`): QEMU 16550s with registers 4
  bytes apart and a 66 MHz clock; with LCR.DLAB set the scratch register is an indexed ID (Mod 0E, 08511A, 2.2.1
  as on the car). `-chardev ...,id=serfpga1` (to 3) connects them. +0x08 is not the 16550 IIR for
  devc-ser8250hb: its ISR reads it 16-bit as an interrupt status, bits 0x11 receive (it then reads RBR while
  LSR.DR) and 0x28 transmit (it refills the FIFO), and writes it back to acknowledge (write 1 to clear); byte
  accesses stay IIR/FCR. The driver enables IER 0x19 and never IER.THRI: transmit-done is status bit 3, latched
  when the transmitter empties after a THR write and gated by IER bit 3. A 16550 IIR of 0x04 there makes the
  driver acknowledge without reading RBR, and the level interrupt storms. The 16-bit LSR's upper byte holds
  capabilities (bits 14-15 set: FIFO counter, bit 12: 32-bit access), the 16-bit MSR with DLAB the FIFO sizes
  (RX `1 << bits 8-11`, TX `1 << bits 12-15`), and in counter mode the 16-bit LSR and MCR with DLAB the RX count
  and the TX fill (free = TX size - fill); a 16-bit FCR write with DLAB sets the trigger levels. 32-bit access:
  the driver writes a word count (RX count / 4) to 16-bit +0x60 and reads that many 32-bit words from +0x40
  (bytes LSB first), the rest from RBR; it transmits packed words to +0x40 too. The model reports what the car
  does (serfpga1 counter and 32-bit, 512/512, "set IBUF size to 4096"; serfpga2/3 counter, 32/32) and the
  driver's sloginfo lines match the car's; `-d unimp` logs `fpga-uartN: FIFO counter in use` and `32-bit access
  in use` the first time. The driver never sets FCR.FE with a byte write (its 16-bit FCR writes are 0xf404 and
  0x0004 with DLAB, 0x00c0 without), so the receive FIFO is the model's own and always on, at the size it
  reports: the chardev fills it, and RBR, the +0x40 words, the RX count, LSR.DR, status bit 0 and the receive
  interrupt (IER.RDI) read it. Through the 16550 without its FIFO the driver got one byte per interrupt and QEMU
  one byte per main-loop round: an A2DP stream took 3200 interrupts and chardev reads per second and held the
  guest at 0.1 of real time under `shift=2,sleep=on`. serfpga1 runs with hardware flow control (`+ihflow +ohflow`): the driver drops MCR.RTS
  when its input buffer fills, and the model's BlueCore port then takes nothing from the chardev until RTS is
  set again (`mmi3g_fpga_uart.c` takes the 16550's chardev handlers and gates receive on MCR.RTS). Without it an A2DP burst overran the buffer, H4 lost its framing and
  PSS closed every service on the phone without an HCI command.
- Bluetooth: serfpga1 is the CSR BlueCore (BC4, HCI over H4) that PSSBSSProcess drives through libpal_bt
  (`src/libpal_bt`): HCI_Reset, BCCMD over vendor command 0xfc00 (build id, PS key writes, the BD address from PS
  key 0x0001 or `/HBpersistence/bdaddr.txt`), a warm reset answered only by a Command Status with opcode 0, then
  1843200 baud. The NAD (Siemens AC75 on `/dev/sysregs/NadEnable`) is absent on the car as well: NetAccessService
  logs `NAD Status still ON after 2 resets ... NOT AVAILABLE` on both. `emu/btphone.py` plays the module and one
  phone: `-s SOCK` connects to `-chardev socket,id=serfpga1,path=SOCK,server=on,wait=off`, `-c CTL` takes
  commands (`btphone.py -c CTL state|visible on|pair|connect|disconnect|ring NUMBER [NAME]|dial NUMBER|answer|
  hangup|signal N|battery N|operator NAME|roam on`), `-v` logs every packet. The phone has SDP (HFP AG 1.5,
  PBAP PSE), RFCOMM, the HFP AT set PSS uses (BRSF, CIND, CMER, CLCC, CPBS/CPBR, COPS, CSQ, CBC, ...), and
  PBAP over OBEX for the phonebook and call lists. PSSBSSProcess opens the module only when MMI3GApplication
  calls `BSS_GAP_Open`. It accepts a phone's connection with a role switch to master and disconnects (reason
  0x13) when Role Discovery then reports it slave. `--keys FILE` keeps the phone's link key, so a phone paired
  on a flash written back (`snapshot=off`) reconnects with `connect` in later boots. btphone's timers (RING every
  3 s, delays, A2DP pacing) run on the guest clock: btpcm samples at 8 kHz, which the capture port's clock
  sends while the port runs and the audio model's 20 ms idle tick otherwise; without `--pcm`, host time times
  `--speed`. On host time, with the guest at 0.1-0.5 of real time, the car got RING and +CLIP several times per
  guest second and lost the Answer push. On the guest clock three calls in a row answer; ended from the car
  ("Disconnecting...") or the phone, each is back at the speller within 5 guest seconds.
- A2DP and AVRCP in btphone: SDP records for an A2DP source (1.3), AVRCP target (1.4) and controller; AVDTP on
  PSM 25 with an SBC endpoint and a Python SBC encoder, and with ffmpeg an AAC endpoint (MPEG-2/4 AAC-LC, 44.1
  and 48 kHz, VBR) whose stream is ffmpeg's LATM, one AudioMuxElement per RTP packet, split at the MTU with the
  marker on the last part; the phone prefers AAC when the car offers both; AVRCP on PSM 23 with pass-through keys, metadata
  (title, artist, album, track number, count, length, genre), play status and notifications (status, track,
  position; track changed carries identifier 0, a selected track without browsing, as phones send it; the stack
  passes `identifier + 1` up as the track number), and absolute volume as controller. The phone opens A2DP itself 4 s after `a2dp` unless the car
  does, and aborts its own configuration when the car's DISCOVER crosses it. PSS sets up the stream (Accept,
  MediaPlayer_Open, StartAccept), then AVRCP (Connect as controller, MediaPlayer_Update with the rc handle).
- Phone flow: with the coding above the Telephone screen shows "Please connect mobile phone." and the Bluetooth
  icon about 45 s into a boot. `visible on` and `pair` bring "PIN entry required. Connect?"; Yes, a PIN typed in
  the speller (`turn:-1` reaches OK) and the phone's PIN 0000 pair it, and the SLC's AT exchange takes about 30 s
  of host time. The screen then shows the operator, signal and battery; Memory lists the PBAP phonebook (phone and SIM)
  and the call lists. `ring` shows the incoming call, Answer connects it, End call ends it; a number typed in the
  speller and Dial calls out (`answer` connects it). The phone opens the SCO link when the call is answered and
  PSS accepts it (link type SCO); the module carries SCO on its PCM port, not over HCI. A call then runs
  SSSProcess's handsfree mode: capture voices 6 and 5 (microphones), 2 (phone) and 1 (echo reference) in,
  BT-Tr out. Card firmware, `--voice` 1 kHz bursts from the phone and 440 Hz bursts on voices 5 and 6 through
  `audio-in`: `phone-uplink-000.wav` carries 440 Hz (SSSProcess's gain takes it to full scale), BT-Tr channel 2 and
  `amp-sink2-NNN.wav` 1 kHz. Pairing from the car: Telephone > "Search for new mobile phone" (the phone
  `visible on`) lists "Virtual Phone" from inquiry and Remote Name Request; selecting it pages the phone for SDP
  (the link closes with reason 0x16) and lists Handsfree; selecting that connects with authentication enabled
  and shows "Accept PIN? 1959", a PIN the car makes up; with `pin 1959` on the phone, Yes pairs it (PIN Code
  Request Reply, Link Key Notification) and the SLC and PBAP downloads follow as above. The echo reference stays silent: nothing models the amplifier's output on its
  source.
- Bluetooth status: MMI3GApplication hosts the MOST Bluetooth FBlock 0x54 itself (CtemicbluetoothmostdeviceCtrl)
  next to its client BTLogDev, so none of it reaches the IOC. The FBlock publishes BluetoothStatus (0x200) once
  PSS reports the subsystem ready and OnOff has passed it the BT address from the adjust data. Without the
  address the client times out (reason 9), CGBluetoothDevCtrl reports no status and CBluetoothPresCtrl stays at
  BT_NOT_FUNCTIONAL ("Please wait..." on the Telephone screen). `setBluetoothAddress` compares the address with
  `/HBpersistence/bdaddr.txt` (12 lowercase hex digits and a newline) and rewrites the file when they differ;
  on the read-only flash that write fails, the FBlock clears its address and answers the client's
  BluetoothEnable (0xc01) with error 0x20, so `BSS_GAP_Open` never follows.
- SH7785: PRR 0x240 (5th cut) and CPG FRQMR1 0x133735fa (clk_mode 20), which dev-nvram checks; CCN and MMU registers, the cache and TLB arrays (PMB entries are stored, not used), INTC, TMU0-5 at a
  44 MHz Pck, SCIF0-5 (SCIF2-5 on one vector each). FRQMR1 with Linux's SH7785 divider table and the car's
  792 MHz gives PLL 1584 MHz, Ick /2, Bck /18 (88 MHz), Pck /36 (44 MHz).
  The CCN page (0xff000000, PTEH, PTEL, TTB, TEA, MMUCR, TRA, EXPEVT, INTEVT, CCR, PVR...) is a ROM device:
  reads come from its RAM, which every write and every exception or interrupt entry (the wrapped `do_interrupt`
  and `cpu_exec_interrupt`) bring up to date, so the TLB-miss handler's reads don't end the TB (Timing). MMUCR's
  URC there is the value at the last exception.
- INTC: INT2PRI fields are 5 bits and give level `field >> 1`; INT2MSKR/INT2MSKCR mask per module; IRQ0-7 are level
  inputs with INTPRI and INTMSK0; IRL3-0 is a 4-bit input at level 15 - n, masked by INTMSK1 bit 31 and INTMSK2.
  QEMU's SH4 asks `sh_intc_get_pending_vector` for the vector, which knows no priorities: `sh7785.c` wraps the
  CPU class's `cpu_exec_interrupt`, picks the highest unmasked level above SR.IMASK itself and hands the vector over
  as the only source of its `intc_desc`.
- SH7785 DMAC (`sh7785_dmac.c`): DMAC0 at 0xfc808000 (ch 0-5, INTEVT 0x620-0x6c0), DMAC1 at 0xfcc08000 (ch 6-11,
  0x880-0x920), channel n's SAR/DAR/TCR/CHCR at 0x20 + 0x10 * n (+0x10 for n >= 4), DMAOR at +0x60, DMARS at
  +0x1000. Auto-request (CHCR RS 4) transfers run inside the CHCR write: deva-ctrl-hbfab waits about 2 ms for one, and
  a late one leaves the port enabled but never started, with io-audio's writer blocked. TCR counts units of the TS2:TS
  size (byte, word, long, 16, 32 bytes), SM/DM step the addresses, the end sets TE and raises the channel's interrupt
  when IE is set. Other request sources log under `-d unimp`. libpcidma's `pciDma_init` (the audio drivers' DMA)
  picks this DMAC by PVR/PRR and writes CHCR 0x40000400 | size | SM/DM | IE.
- Everything else reads 0 and shows under `-d unimp`: area 4-7 and the rest of P4 (CPG, WDT, DBSC).
  Startup's first accesses, before the kernel, are such: a read and a 0 write to 0xfcc0002c-0xfcc0008c, from
  the DMAC channel-stop table in the image header (ifs offset 0x560: base 0xfc808000, CHCR offsets 0x2c-0x8c
  and 0x40002c-0x40008c). Then PCIECR 0xfe000008 = 1 (the PCIC enable) and the debug SCIF's 0x80, 0x0e and 0x12.
- FPGA top registers (dev-sysregs, `/etc/sysregs-mmi3g-9308.cfg` for FPGA version 0x0004xxxx) keep what is
  written:
  - +0x00 resets (MicAdcRst 0, BtReset 2, GpsReset 3, NadReset 4, DriveReset 5, HddDrvRst 6, AudioAdcRst 8,
    InicRst 9);
  - +0x04 inputs (NadStatus 0, AudioMute 4; 0, as a unit without a NAD, unmuted);
  - +0x08 enables (NadEnable 0, NadOe 1, GpsRom 3, InicBootMode 6, InicStartI2C 7, InicTdmEn 8, Dsp0TdmEn 9);
  - +0x18 IntLvlMask, +0x24 version, +0x40 the ASRC selects;
  - +0x800-0x80c the BCMU (bus error unit, interrupt 0x0E), which dev-sysregs writes once (1, 3, ~0, ~3).

## The 3G Basic

`-M mmi3g-basic` boots the BNav (`BNav_EU_K0260_1_D1`, MU9304) to the Java HMI on its 400x240 screen with
MMI3GApplication, PSSBSSProcess and mme-becker running. It is the same board with FPGA 10EE:9304 and no NV18, DM642
or HDD; ifs-root sits at 0x580000. `emu/run.sh bnav-eu` boots it, with its flash in `out/emu-bnav-eu`. On first run it builds
the flash with `sss/general` from the update's second disc (`2/sssGen`; efs-persist stays empty: the High's factory
image is larger than the BNav's partition), then runs `emu/mkhdd.py --basic <qemu> <flash>`, the efs-persist first
boot without a disk.

- FPGA: a 256 MB BAR; top register 0x24 reads 0x00030001 (`sysregs-mmi3g-9304.cfg`).
- Graphics core (devg-fpga.so, regmap type 0): registers at BAR+0x8000000, 8 MB video RAM at BAR+0xc000000. PnP
  index/data at +0xe00000: 0 reads 0x6c, 1 and 2 the version (1.2), 8 the features (bit 5 blitter, 4 2D engine, 0 video
  capture; the model has the blitter only), 9 the memory size (1 MB << 3), 0xe the interrupt (9). Interrupts at
  +0x800000: +0 mask (1 = masked), +4 enable, +8 status (write 1 to clear); bit 0 vsync (60 Hz while enabled), bit 3
  the engine. Without the blitter, devg-fpga still queues a blend factor from `fpga_update_alpha` but unmasks the
  engine interrupt only with a blitter or 2D engine, so its idle wait ("Waiting for blitter") never ends and the HMI
  resets ("event dispatch thread hanging").
- Command queue: +0x200000 status (+0xc free words), FIFO at +0x300000. 0x80NN00RR writes NN-1 words to
  registers RR on; 0x81xxxxxx executes; 0x40000000 raises the engine interrupt. Blitter registers: 0x10 source,
  0x11 source alpha plane, 0x12 destination, 0x13 destination alpha plane (video RAM offsets), 0x14/0x15 source and
  destination stride in pixels, 0x16 source and 0x17 destination position, 0x18 size (y/h in the high half),
  0x19 colour, 0x1b blend factor. Executes: low byte 0xef fill, 0xec copy, else blend (bit 0 the colour as
  source, bit 1 the colour's alpha, 0x208 the source alpha plane, 0x10 times the factor). In fills and copies
  0x200 writes RGB and keeps alpha (how glyphs are coloured in the font cache) and 0x400 works on the alpha planes.
  All surfaces the HMI uses are A8R8G8B8; RGB565 is not modelled.
- Display controller at +0: +4 dctrl (0x4e), +8 layers (bit 1 layer 0, bit 3 layer 1 = video, bit 0 layer 2,
  bit 2 layer 2 per-pixel alpha), +0xc layer 2 alpha, +0x18 layer 2 and +0x20 layer 0 surface (video RAM offset,
  stride 1600). The HMI shows on layer 2 at 0x7a23e0. The model's console composites layers 0 and 2.
- FPGA I2C (dev-i2c-hbfpga): controllers at +0x400000 (`/dev/i2c0`) and +0x490000 (`/dev/i2c2`), line 5. 0x00
  interrupt enable, 0x04 status (nonzero done), 0x08 command (reads 0x04|0x10 buffers ready; 0x20 starts, 0x40
  NACK), 0x10/0x14 TX/RX length, 0x18 TX FIFO (address byte first), 0x1c RX FIFO, 0x2c/0x30 FIFO sizes (64: with 0
  the driver overruns its buffers and dies), 0x34 version. The ADV7180 sits at 0x20 on bus 0 for dev-videoctrl.
- IOC: the hardware variant follows the machine (9304, hwVariant 4; the High keeps the car's 9307).

## What the IPL hands startup

Harman's startup (`startup-sh7785`, built-in args `-n31M -v -C910,0`) reads records from startup header + 0x40, each
`{u16 type, u16 size}` followed by its data, until a size of 0. The loader writes them as the IPL would:

- 0x8004, memory: 8-byte entries `{addr | tag, size}`, tag 0 RAM, tag 1 NVRAM. Without it startup stops at
  `No memory configured!`.
- 0x8001, environment: a pointer to NUL-separated `KEY=value` strings that end with an empty one.
  `DBG_IF=scif.0xffeb0000.115200.1843200.16` gives startup and the kernel their debug output on SCIF1. The built-in
  default device, `0xFFE00000.115200.1843200.16`, is no SH7785 SCIF. `PLABEL`, `DATE`, `USER` and `HOST` are printed
  after `Startup:`.
- 0x8002, clocks: +4 Pck, +8 CPU clock in Hz, passed as 44 MHz and 792 MHz. Without it startup takes 594 MHz,
  prints `calculate peripheral clock` and makes Pck CPU / 12 (FRQCR0 & 15 = 0), so QNX's clock ran 1% off the TMU
  and the syspage said 594 MHz.
- 3, time: not passed yet.

The header's `imagefs_paddr` (+0x28) has to point at the compressed imagefs. With 0, startup copies the compressed
imagefs into a new allocation, which does not fit next to the 82 MB unpacked image in 97 MB, and unpacks to
0x1fffffff. The loader keeps a second copy of the IFS at the top of RAM, over the NVRAM area, which a cold boot does
not read.

Startup checks PVR/PRR against a table at 0x8801a9f0 and spins for revisions with limitation #48 unless the IPL set
up the watchdog workaround. QEMU's 0x10300700/0x200 is not one of them.

## QEMU fixes

In `emu/qemu/mmi3g.patch`, and as one upstream-style patch each in `emu/qemu/upstream/`:

- `increment_urc` let URC reach URB, so `ldtlb` overwrote the first wired UTLB entry. QNX wires the cpupage there
  (user 0x7bff0000), and every process died with SIGSEGV in libc.
- The UTLB/ITLB PPN is 32 bits on SH4A (PTEL and the mapped arrays), for 32-bit physical mode.
- The MMU checks privilege by the access's mmu_idx, not SR.MD. The instruction in an RTE delay slot is fetched
  privileged after SR=SSR; with SR.MD the fetch of procnto's `rte; nop` (0x8804de9a) raised an address error
  whenever QEMU's TLB had dropped the page, killing the process with SIGSEGV fltno=6 ref=8804de9c.
- ocbp/ocbwb (read) and ocbi (write) translate their address and raise TLB miss/protection/address errors.
  procnto emulates user `stc sr,r0; and; ldc r0,sr` (devf-generic's interrupt lock) in its illegal-instruction
  handler: it runs `ocbp @spc` and `@spc+4` to load the TLB, sets SR.RB and then reads the instructions, where a
  TLB miss would clobber the bank. With ocbp a no-op the read missed and devf-generic died at ip=88009162
  (SIGSEGV fltno=11) on its first efs write.
- SH4A `fldi0`/`fldi1` run with FPSCR.PR set, as on the chip (devg-nv.so runs `fldi1` in double mode).
- Page-crossing loads (SH4A `movua.l`) wrap at 32 bits. sh4 declared `cpu_pointer_wrap_notreached`, so a
  `movua.l` across a page boundary aborted QEMU (`cpu_pointer_wrap_notreached: code should not be reached`) about
  60 s into a boot when a CD image held a larger binary.
- An ITLB refill from the UTLB no longer flushes QEMU's TLB page of the evicted ITLB entry. With 4 ITLB entries,
  code spread over more than 4 pages refilled and flushed on every jump; the UTLB still holds the translation, and
  replacing a UTLB entry flushes its page. get_mmu_address and page flushes went from 22% to 11% of host time.
- A store to a RAM page that holds translated code skips QEMU's SMC invalidation when it lies outside the
  bytes the page's TBs cover (accel/tcg/tb-maint.c: each PageDesc keeps the lowest and highest address of its
  TBs). Before, every such store built a page_collection and walked the page's TBs, and the notdirty TLB entry
  stays while the page holds code. procnto keeps the idle thread's stack and register save area in the page of
  its exception and interrupt code (Timing): 36% of host time in an idle boot, 73% with an A2DP stream under
  icount, under 1% after.
- A MemoryRegion with `io_any_insn` set takes I/O from any instruction of a TB: `io_prepare` skips
  `cpu_io_recompile` for it. The SH7785 CCN page sets it, so the TLB-miss handler's PTEL and PTEH stores no longer
  rewind and retranslate (Timing).
- Under icount, an expired virtual timer wakes the other AioContexts only when one of their timer lists is still
  expired after the vCPU thread ran the main loop's (`icount_notify_aio_contexts`). Before, every TMU tick and
  OHCI frame wrote the main loop's eventfd, and the main loop took the BQL for nothing.
- sh4 flushes only its MMU indexes 0 and 1 (`SH4_MMU_IDX_BITS`), not all 16. An ASID change (PTEH write,
  `cpu_sh4_write_pteh`) flushes only the pages `superh_cpu_tlb_fill` installed through the UTLB/ITLB since the
  last change (up to 256, then the whole TLB), so the kernel's P1 mappings and their jump-cache entries stay.
  `ldtlb` skips the flush of a replaced non-shared entry of another ASID (with MMUCR.SV clear), whose pages that
  ASID change removed.

`fast.patch` is what the machine's `fast` property (default on, `-machine fast=off`) switches: the vCPU halts in
procnto's idle loop, and a clock that is behind the host skips idle time (at most 100 ms at once); QEMU's TLB keeps
pages the UTLB replaced until the guest reads or writes the TLB arrays (procnto's flush scans them, and would miss
such a page); the jump cache is tagged with the ASID; a timer deadline waits for the end of its TB (about 2 µs).

The DV-04 model (`mmi3g_dv04.c`) differs from QEMU's ATAPI drive in two more ways:

- ATAPI sense data clears when a command completes without error (a pending UNIT ATTENTION stays): when the next
  command is written, a PACKET command that ended in `ide_atapi_cmd_ok` (no ERR, `ide_transfer_stop`) clears it.
  QEMU keeps the last error's sense until the next error. libmldr's DV-04 poll (each second: TEST UNIT READY, REQUEST SENSE,
  GET EVENT STATUS NOTIFICATION media class) runs its disc type detection (READ DVD STRUCTURE: an error means CD)
  only when the medium appears with sense 0, so the REPORT KEY error cam-cdrom left at boot kept the loader without
  a disc (ejecthandler: `insert???: UNKNOWN`).
- A CD drive's medium change (monitor `eject`/`change`) raises no INTRQ: a real ATAPI drive interrupts only
  for a command, and the guest learns of the change from GET EVENT STATUS NOTIFICATION and UNIT ATTENTION. The
  eide core latches INTRQ's rising edge; an unsolicited one left the line high with no command to clear it, so
  the next command's completion made no edge and devb-eide stalled (the drive poll and every process reading
  `/dev/cd0` with it).

## Timing

`emu/run.sh` runs the guest with `-icount shift=2,sleep=on`, or on host time with `ICOUNT=0`. Boots on devbox (12 threads, the
other agents at load 3-4), First Screen in wall and guest seconds:

| QEMU, clock, host | boots | JDSI | First Screen | guest |
|---|---|---|---|---|
| host time, one free core (`taskset -c 4,5`) | 10 of 10 | 21-23 s | 32-35 s | 21-22 s |
| host time, unpinned, `stress-ng --cpu 2` | 10 of 10 | | 38-54 s | 25-30 s |
| host time, a busy thread on the same core | 10 of 10 | | 45-58 s | 25-28 s |
| host time, both threads of the core busy | 5 of 5 | | 146-198 s | 46-59 s |
| host time, unpinned, `stress-ng --cpu 10` | 0 of 5 | | | |
| `shift=2,sleep=on`, free core | 5 of 5 | | 27-45 s | 16 s |
| `shift=2,sleep=off`, free core | 5 of 5 | | 26-29 s | 16 s |
| `shift=auto,sleep=on`, free core | 3 of 5 | | 58-119 s | |
| before the celsius replay, host time, free core | 0 of 7 | 86-131 s | | |
| before the celsius replay, `shift=2,sleep=off` | all | | 86-131 s | 16 s |

The boots in this table and the rates below are from before `fast` (QEMU fixes), as `-machine fast=off` still runs.
With `fast` the guest clock follows the host's while procnto is idle, so boots differ slightly; JDSIBundle
still takes 4.6-4.7 s.

With icount guest time is 4 ns per executed instruction (`shift=2`; with `fast=off` the CPU never sleeps, below): JDSI at
10 s (car 9.4 s), SPHStartup 0.1 s later and First Screen at 16 s (car 17 s), the same in every boot and under any host
load. `shift=1` halves the timeline (JDSI at 5 s), `shift=0` gives 2.5 s. `align=on` only
prints "The guest is now late"; `shift=auto` follows host time, and two of its five boots lost the DSIStartup wait
below. `sleep=off` skips idle time, so the guest clock then races, also against anything timed on the host.
`emu/ioc-key.py` times holds and waits in guest time: a `[0xf0][0]` frame on the IOC chardev is answered with
`[0xf0][8][virtual ms, u64 LE]`, and the script sleeps until enough guest time has passed. Without an answer it
falls back to host seconds. `emu/mkhdd.py` keeps `shift=2,sleep=on`: without it `mkqnx6fs` did not finish.

procnto never executes SLEEP, so with `fast=off` `sleep=on` adds nothing and guest time under icount is the instruction
count alone (hence the same 16 s with `sleep=off`). The idle hook at cpupage - 48 (`*0x880858ac - 48`, 0x8ffe7000) stays 0
in every boot, and the idle thread's loop at 0x88073436 calls kernel call 2 (`trapa #2` at 0x88079228, which runs
0x88073640 in the kernel: next timer expiry, no hook, return) back to back, about 90000 times per second. The car
spins the same way: without an idle hook kerext_idle (0x88073640) calls halt() (0x8805f780), which is an empty
function, as in openQNX's SH kernel (`halt()`: "NIY: add power management"). The hook comes only from a process
calling InterruptHookIdle, and no firmware binary but libc names it; the one SLEEP opcode in procnto-instr is
literal-pool data (0x88082308). No boot path or device model can change that. The car pays nothing for the
spinning; in QEMU with `fast=off` the vCPU thread never idles, without icount as well, so its CPU share says little about
guest load. Each kernel entry saves the idle thread's registers (0x8ffeff60-0x8ffeffe0) and pushes its stack
(0x8ffefac4) in physical page 0x0ffef000, which also holds the kernel's exception and interrupt code
(0x8ffef0d0-0x8ffef81a); every one of those stores went through QEMU's SMC invalidation until the fast path (QEMU
fixes): 36% of host time in an idle boot on host time, 73% with an AAC stream under icount, under 1% after.
An A2DP stream also took the FPGA UART one byte per interrupt (FPGA UARTs above). Paired flashes on devbox
(`flash-pair.bin` AAC, `flash-pair-sbc.bin` SBC), btphone streaming to Media > Bluetooth, 3 x 60 s each, guest
time per wall second (QEMU's virtual clock under icount, QNX's own clock from `date` on host time), vCPU thread and
main thread CPU, gaps in `amp-sink6` after the first sound (`clk.py` of the A2DP tests; tone level 1250-1259):

| stream, clock | before | SMC fast path | + UART FIFO |
|---|---|---|---|
| AAC, `shift=2,sleep=on` | 0.20, 97% / 3% | 0.43, 70% / 36%, clean | 0.85, 91% / 9%, clean apart from the track change |
| SBC, `shift=2,sleep=on` | 0.095, 69% / 38%, clean | 0.13, 59% / 50%, clean | 0.67, 84% / 19%, clean (157 s) |
| AAC, host time | 61% / 50%, 42% silent (242 gaps) | | 0.61-0.82, 89% / 10%, 8-53% silent (4 runs) |
| SBC, host time | 60% / 51%, 86% silent (gaps of 1.0-1.7 s) | | 0.76, 82% / 20%, 5% silent (155 gaps of 4-160 ms) |
| no stream, host time | 89% / 11%, SMC 36% | | 88% / 12%, SMC under 1% |

On host time the baseline guest reported 100% CPU load (`checkFreeMem ... starting hbhogs`) and answered the
console's `date` late or not at all. On host time A2DP is still not clean (Open work); audio tests run with
`ICOUNT=shift=2,sleep=on`.

Under icount the wall time a guest second costs is host time per guest instruction, idle or not. The vCPU's host
time went to the guest's own TLB traffic and to the BQL. QNX takes about 390000 UTLB misses and 3300 ASID
changes per guest second on Radio FM (the HMI's ASID has half the misses), and QEMU ran each miss handler's
PTEL/PTEH stores through `cpu_io_recompile` (280000 per guest second), flushed all 16 MMU indexes on every
`ldtlb`, and flushed the whole TLB and jump cache on every ASID change. Each expired virtual timer (TMU tick,
the OHCI frame timers) wrote the main loop's eventfd, and SCIF1 called `qemu_chr_fe_accept_input` on every
received byte, so the main loop woke thousands of times per second and took the BQL; the vCPU thread, which
takes the BQL for every exception and MMIO access, then slept on it (67000 futex waits in 25 s of an A2DP
stream). Changed (QEMU fixes; the SCIF calls `accept_input` only when its full FIFO gets room, and
`sh7785_exec_interrupt` reports a pending interrupt masked by SR.IMASK as not taken, so the loop keeps chaining):

| devbox, `shift=2,sleep=on`, 5 boots each | before | after |
|---|---|---|
| First Screen, wall | 25.1-26.1 s | 20.4-21.6 s; 20.6-22.1 s in 10 of 10 more boots, guest 16 s in all |
| Radio FM, 5-65 s after First Screen, guest s per wall s | 0.79-0.83 | 1.12-1.16 |
| the same, guest s per vCPU-thread CPU s | 0.85-0.90 | 1.14-1.18 |
| AAC stream (`flash-pair.bin`), 2 x 30 s | 0.87-0.88, vCPU 90% | 1.16-1.21, vCPU 98%; 1.19 and clean (88 s) in a 60 s run |
| SBC stream (`flash-pair-sbc.bin`), 2 x 30 s | 0.73, vCPU 84% | 0.95, vCPU 88%, clean (72 s) |

Guest time on Radio FM climbs from about 1.0 to 1.4 of real time over the first minute as the HMI settles.
`cpu_io_recompile` went from about 10% of the vCPU's host time to 0.5%, the TLB page flushes from 5.6% to 0.9%,
the ASID changes to 0.4%. What remains: jump-cache misses (15%: every `ldtlb` page flush also clears two 64-entry
regions of the 4096-entry jump cache), soft-TLB fills with the 64-entry UTLB scan (16%), and the TB lookup of
every TLB-miss unwind (`tcg_tb_lookup`, 3.5%). Not flushing on UTLB replacement (`fast`) makes the
guest's miss count depend on QEMU's TLB size, which resizes on host time.
Measuring guest time through the IOC chardev needs a client that keeps reading it: the IOC model writes the
SH4's frames with `qemu_chr_fe_write_all`, which sleeps in the vCPU thread while the socket is full.

`shift=3,sleep=on` (8 ns per instruction) fails in 3 of 3 boots: JDSIBundle takes 7.1-7.2 s of guest time
and the HMI exits after `waitForDSIStartup() failed`. Under `shift=2` it takes 4.72-4.83 s of guest time (25
boots, before and after the changes above), 170-280 ms inside the 5 s wait.

On host time the guest gets as many instructions per guest second as QEMU manages. The TMU is a ptimer on
QEMU_CLOCK_VIRTUAL, and when the vCPU comes back late its catch-up merges the missed underflows into one, so QNX
loses ticks and its clock falls behind the host: about 0.7-0.85 of real time while the boot keeps the CPU busy
(guest 14 s at 30 s of wall time, 108 s at 150 s), then 1.0. The HMI's `StartupUtils.initDomainHandler` asks
MMI3GApplication for the DSIStartup service over DSI and waits 5 s for it (`DomainActivator.waitForDSIStartup`,
`Object.wait(5000)`), then the same for DSIPersistence, and exits if that one is missing; a boot whose
MMI3GApplication is starved past those 5 s never reaches SPHStartup. That starvation was the celsius rasteriser:
about 90% of host time in the first minute went to the five draws per captured video frame (NV18 above), and the
replay of repeated draws took the free-core boot from 0 of 7 to 10 of 10. Of what remains in an early boot,
draw_tri takes 20%, the combiners 9% and the SH4 MMU lookup 5%. With more busy host threads than cores the
5 s wait is still lost, and so is it on a laptop core with the host idle; hence the icount default.

QEMU 11 enforces `can_do_io` with or without icount (`cputlb.c` io_prepare), so every MMIO access that is not
the last instruction of a TB rewinds and re-executes it as a one-instruction TB (`cpu_io_recompile`), in both
modes. The guest makes many of them: QNX's TLB-miss handler reads PTEH, TTB and TEA and writes PTEL (13000
misses per second), the syscall and exception entry reads EXPEVT and TRA, and devb-eide-hbfpga reads the ATA
data register per 16-bit word in PIO before the FPGA DMA engine was modelled (30-60% of the guest CPU in the
first 40 s of a boot); it now uses DMA as on the car. The CCN page is a ROM device (SH7785 above), so its reads
are plain loads: First Screen under `shift=2,sleep=off` at 25.8-26.4 s of wall time instead of 30.2-30.4 s. Its
writes run from any instruction (`io_any_insn`, QEMU fixes): they only set CPU state and never read the clock.
Building QEMU without Nix's hardening flags gains only 3% more (25.2-25.4 s).

SH4A `movua.l` loads unaligned words, so an access can span two pages; QEMU's SH4 declared that unreachable
(`cpu_pointer_wrap_notreached`) and aborted in one of 32 icount boots. The patch wraps such accesses at 32 bits.

A boot stopped answering at guest 117 s in both icount modes (390-420 s of wall time at the host's load), the
CPU busy in devb-eide-hbfpga: MsgReceivePulse and InterruptUnmask in a loop, one IRL 12 (FPGA interrupt 12, the
eide cores) interrupt per round, which starves every thread below the driver's priority. Then srv-hddmgr runs its
drive check and sends EXECUTE DEVICE DIAGNOSTIC (0x90) to the HDD. devb-eide issues it with the interrupt
enabled (unlike its polled commands, which set nIEN), sleeps `delay(500)` in its single event-loop thread and then
polls each device's status. QEMU's drive asserts INTRQ at once, the kernel masks IRQ 12 and queues the pulse (the
CD's interrupts on the same line wait those 500 ms too), and the status poll deasserts INTRQ. Back in the event
loop the pulse finds no command expecting an interrupt, so the driver just unmasks; with the +0x0c latch still
set the interrupt fired again forever. The driver relies on the status read withdrawing the interrupt (as with
the stock level-triggered eide chipsets), so the latch now clears when INTRQ falls. With that, a boot in each of
`sleep=on` and `sleep=off` answered all 81 console pings over 29 guest minutes (2.7 h of wall time on a loaded host). The TMU and every model timer compute deadlines in
64-bit ns on QEMU_CLOCK_VIRTUAL; TMU1 runs free from 0xffffffff at PCK/4 (11 MHz) as QNX's ClockCycles source
and wraps every 390 guest seconds, as on the car.

The guest instruction count of a run: `-plugin <build>/tests/tcg/plugins/libbb.so,inline=on -d plugin` prints it
when QEMU exits (`ninja tests/tcg/plugins/libbb.so`). A boot to First Screen is about 5.0 G instructions; on a free
core QEMU ran 56 M per second of them before the celsius replay and 179 M after under `shift=2,sleep=off`, and
35 M and 152 M on host time (the plugin itself adds about 5%).

The media packages wait for the HMI: srv-starter starts MEDIA (usbPowerMonitor, io-usb) when the HMI requests
its media domain, MEDIA_DETECTION (vdev-medialaunch, `/dev/medialauncher`, mme-update) after ROOT and MEDIA,
DEV_SDC (devb-sdc-hbfpga) after MEDIA_DETECTION, then MME. A boot whose HMI exits after `waitForDSIStartup()
failed` never starts them. With `-icount shift=1` MEDIA_DETECTION comes at 23 s (car 24 s), MME and DEV_SDC at
64 s (car 40-41 s).

The device models under `shift=2,sleep=on` on devbox (shared with other agents, so single boots vary): the NV18
functions took 15.5% of QEMU's host time in a boot to First Screen and 84% while the reverse camera showed (`-global
adv7180.camera=bars`, `ioc-vehicle.py reverse=1`, 30 s), where the guest ran 0.07-0.10 guest seconds per wall
second. With the celsius affine path, the GDI row fill and the parked timers it is 5.5% and 51% at 0.26-0.29 guest
seconds per wall second, about a fifth of the NV18 time per guest second. First Screen came at 24.4-42.0 s of wall
time (median 27.0, 5 boots) before and 21.2-34.3 s (median 21.9, 10 boots, all reaching the HMI) after; the
JDSIBundle line at 13.7-23.5 s and 12.6-20.4 s (its 4.8 s duration is guest time and does not change). With the
camera picture from the start of the boot First Screen came at 57-60 s and at 30 s. The FPGA PCI DMA retries a read
of an empty eide FIFO every 10 µs, but that is no steady load: a boot with the camera stalled 13000 times and needed
13181 retries, nearly all clearing at the first.

Where host time goes: `perf` as root on devbox (`sudo perf record -g -p <qemu pid>`). The monitor's `info
registers` pc is only as current as the last exception or helper, so PC sampling through it is misleading;
`log exec,nochain` on the monitor for a fraction of a second lists the TBs actually run.

## The DSP's processor

`-global mmi3g-dm642.real=on` runs `NvDspCodecs.elf` itself: `emu/qemu/hw/sh4/c64x/` is a C64x interpreter
(`c64x.c`, `c64x_decode.c`), a translator to x86-64 (`c64x_x86.c`) and the DM642 around it (`dm642.c`), in plain C without QEMU headers, on a host thread
of its own beside the SH4. Without the switch the DSP model (`mmi3g_dm642.c`, `mmi3g_dm642_media.c`) answers as
before. `emu/c64x/` runs the same code alone: `c64x-run` calls a function of the image by name or address, and
`make -C emu/c64x test` runs the tests (`. ~/.local/share/mmi3g-dsp/env.sh` for `$ELF`, python3 and the tic6x
binutils; gcc, gnumake and ffmpeg from nixpkgs; SPRU732J as text in `$C64X_MANUAL`, default
`~/.cache/c64x-manuals/spru732j.txt`).

- With `real=on` the host loads the image through the PCI window as on the unit, the DSP boots to its ready answer
  0xbab0 and io-media talks to the image's own monitor, codecs and mixer. DSP time follows the guest's clock at
  500 MHz; the thread sleeps in the BIOS idle loop. With `-icount` (the default of `emu/run.sh`) a guest that is
  more than a millisecond ahead of the DSP stops until the DSP is there, so a slow host slows the whole machine
  and the image loses no time: this is the mode for testing a changed image. `-global mmi3g-dm642.wait=off`, or
  no `-icount`, lets the guest run on instead: beyond 250 ms the DSP's lag is dropped and logged (`-d unimp`).
- The DM642 has what the image uses: interrupt selector, timers, EDMA with QDMA, links and chaining, the PCI
  master (ring data comes from the host's memory through `pci_dma_rw`, DSPINT and the host interrupt both ways),
  McBSP 1 as the audio link and video port 2 as a display. The rest of the register space only holds what was
  written. EDMA and peripheral transfers take no DSP time.
- Sound: the image's mixer sends and takes 44.1 kHz frames on McBSP 1. The machine puts the external input and
  the MOST channel on their input slots and takes the mixer's outputs to the amplifier, so routes, levels and the
  codecs' sound are the firmware's. MP3 and AAC from a disc and the external input play without gaps.
- Picture: the image's display driver runs video port 2 in BT.656 mode (858x525 or 864x625, two fields of 720x240
  or 720x288) and feeds the Y, Cb and Cr FIFOs a line per event through EDMA channels 59-61. The port hands each
  field to the machine, which weaves the frame the video capture reads at VCAP input 1; the id in the top line is
  the driver's own.
- EDMA as the image needs it: a QDMA request moves its whole frame or block whatever FS says (`DAT_copy` leaves
  it 0); a 2D side adds its index to the line's start when array-synchronized and after the line's last element
  when block-synchronized.
- An interrupt is not taken in the delay slots of a branch, taken or not (SPRU732J): the runtime's `memcpy` tail
  relies on it, and without it one interrupted copy in some thousand records stored its last 8 bytes three
  times, which the ring's MD5 records reported as debug event 0x20010007.
- The host side as io-media does it, which `emu/c64x/tests/test_play.py` mirrors: the codec's init answer gives
  the ring size and span (audio 0x8000/0x10000, H.264 0x20000/0x100000); offsets are in bytes and the DSP reads
  from the address rounded down; it frees ring space when its PCI read is done; the host rings DSPINT after each
  write. The clock (0xb00) is the AV mixer: attach 0xcb18 takes the codec's stream and 0 for audio or 1 for
  video. Debug events (0x17fe) leave through the heartbeat's channel, so a host that never starts the heartbeat
  (0xd700) faults the image at the first event.
- Tests on the whole DM642 (`test_boot`, `test_audio`, `test_play`, `test_skip`, `test_video`): boot to the ready answer, the
  peripherals one by one, routes and levels through the mixer, an MP3 track with ring, digests and end of stream
  compared with ffmpeg's decoding, and H.264 at 352x288 and 720x480 where every field leaving the port must hold
  the rows of ffmpeg's picture bit for bit.
- `run.py BUILD paced` (`test_paced`) is for the improved image and not in the list of all tests: H.264 Baseline
  and High up to 800x480, one access unit every 30th of a second without times, fields compared at the width the
  port is set to, at most one picture left out and each on the port within 130 ms of its send.
- A changed image needs nothing else: the machine loads whatever `etc/NvDspCodecs.elf` the firmware has, and the
  tests take it as `$ELF` with its symbols as `$DSP_SYMBOLS` (the format of `layout/NvDspCodecs.symbols`). The
  core runs any C64x code the same way and nothing is tied to the stock image's addresses: the BIOS idle loop is
  found by its code, the queues and the mixer's route block by the messages that name them.
- Stock io-media opens no video graph for a file, so in the machine H.264 on the real DSP needs changed firmware
  (the card's `iomplay`, or an Android Auto session). With the card of `main` (`FW=<its out/build-hnav/fw/card>`)
  `iomplay -o mixer:DSPOUT_PCI1_RIPPER file:/fs/cd0/small.mp4` plays a 352x288 clip to its end and the port sends
  its pictures, 800 wide as that card's display driver sets the port up.
- The port's fields drive the video capture on VCAP input 1: each field the DSP sends is captured once, 1:1 from the
  top left, and the capture's own timer rests while the DSP sends pictures. The guest's screen then shows the crop,
  field order and pace the image and io-media give.
- Video runs in real time on an x86-64 host: 720x480 at 30 pictures a second needs 140 million cycles a second and
  translated code gives 450-640 million on a core of devbox beside other work (the interpreter 85-105). In the
  machine a 10 s 720x480 clip plays 9.5 s of its time in 9.7 s; with the interpreter alone it took 25 s, a fifth of
  real time while the DSP decoded. The other codecs have 37 times the speed they need or more.
- To play a clip on a card without `iomplay`: put the player and a video-only MP4 on the CD image, wake the console
  with a return, copy the player to `/tmp` (the CD does not run programs) and `chmod 755` it.

The interpreter:

- One loop turn runs one execute packet, decoded once and kept per code word; a store into a 64-byte block that
  holds decoded code drops it. Results with delay slots and taken branches wait in rings of eight cycles, so
  several branches in flight and a multicycle NOP cut short by a branch need no special cases. A register that a
  later instruction of the packet still reads is written to a shadow first.
- The interface is `c64x.h`: RAM regions with a direct path, bus callbacks for the rest, `c64x_run(cycles)`,
  `c64x_raise_irq()` from any thread, hooks on addresses, control registers in `cr[]`.
- Implemented: every instruction the image has, 141 mnemonics in 307 forms, GMPY4 and IDLE included. The rest
  stops with a message (C64x+ and C67x forms too: the 12 the image seems to have are data inside code sections).
  The checking mode (`--check`) also stops on a unit or register used twice in a packet, two loads or stores on
  one register file, two branches landing in one cycle and unaligned accesses.
- Not modelled: cache and memory stalls (a cycle is a pipeline cycle), the cross path stall, the exact interrupt
  latency beyond the documented 7 cycles after acceptance, EDMA and peripheral time.
- Firmware facts the tests met: `_mpyf` rounds before it normalises and `_divf` multiplies by a reciprocal, so
  both are up to one unit in the last place off IEEE 754; `strcmp` compares signed chars. The SBC decoder runs
  its window 11 rows over tables of 10 (the last row multiplies the subband samples by the first words of
  `sbc_level_recip`), reads `sbc_level_recip[-1]` for a subband without bits and gives samples at 1/subbands of
  other decoders' level. The SBC encoder's joint stereo measures the joint scale factors on the wrong samples and
  encodes near silence. The AAC decoder gives a mono stream on both channels. The H.264 decoders give 4:2:2
  planes (every chroma row twice) at a stride of 720 and hold a picture back for 16 pictures.
- H.264 moves pictures through `decoder_dma_start`, which calls CSL's `DAT_copy` and `DAT_copy2d` (QDMA); the
  codec tests on the bare core (`test_h264`) stub those two as copies done at once.
- `emu/c64x/tests/boot_survey.py` runs the image from `c_int00` with registers that only hold what was written:
  it gets through BIOS and CSL start (cache control, EDMA PaRAM, interrupt selector, PERCFG, McASP, McBSP 1, PCI
  interrupt registers, QDMA) to `main`'s poll of the ready word at 0x80000000 after 0.11 million cycles, and
  with 0xc0c0 there on into the BIOS idle loop with timer 0 at a period of 62500 and IER 0x5133.
- Speed on devbox beside other work: 85-105 million cycles a second on codec code (2-3 instructions a cycle), up to 280
  million on unoptimised code that is mostly NOPs. `run.py BUILD speed` compares it with the translator.

The translator (`c64x_x86.c`), on x86-64 Linux hosts with SSE4.1; elsewhere the interpreter runs everything:

- Code entered 16 times is translated a block at a time. A block is known by its address and the state of the
  pipeline there: which registers wait for a value and for how long, and which branches are in flight. Delay
  slots are thus settled while translating. A conditional branch forks the translation; both sides go on until a
  branch lands, so a loop's body with its delay slots is one block that jumps to itself.
- A late result is written at once if no packet in its delay slots, on the path that is known by then, reads or
  writes the register; otherwise it waits in a place behind the registers in `C64xCpu.r`. An interrupt lets
  results land first, so its handler sees no difference.
- Registers are written to `C64xCpu` every time and host registers only cache them, so every exit leaves a
  complete state. A block starts only if it ends before the cycle limit; the interpreter runs the rest one
  packet at a time, so time stops at the same cycle as without the translator.
- Left to the interpreter: hooks, IDLE, returns from interrupts, writes to AMR and everything while AMR is not 0,
  code outside RAM. Rare operations call the interpreter's function (`call_op`). The checking mode and tracing
  interpret everything, so a test that should run translated code needs `check=False`.
- An access outside RAM leaves translated code after its packet if it raised an interrupt or stopped the core. A
  write to decoded code drops all translations; the image does that only while it loads.
- It gives the interpreter's results to the bit, cycle and instruction counts included. The one known exception is
  code that changes itself within the delay slots of a load already issued. `test_translate` compares the two on
  windows of the image's code with random registers, memory, interrupts and accesses outside memory, and on the
  codecs; `SEED=n` picks other states, `build/translate_check $ELF SEED SHARE SHARES` runs one share alone.
- `c64x_translate(cpu, false, 0)` turns it off, `dsp.Dsp(..., heat=-1)` in the tests.

## Debugging

`-s -S` and gdb with `set architecture sh4`. A breakpoint on startup's kprintf (0x88015740) shows its messages
before any debug device exists. `-d unimp,guest_errors,int` lists the hardware a step touches.
A breakpoint on a process's virtual address also works in a running boot (`-gdb tcp::PORT`, then gdb `-batch`
with `target remote`). Every process loads at 0x08040000, but only MMI3GApplication's text reaches past
0x08400000. A gdb Python `Breakpoint` whose `stop()` logs registers and returns False traces without
stopping and survives reads that fault in other address spaces.

The system log of a run: printing `sloginfo` on the console takes minutes, and the console is gone when the run
ends. Instead, start `sloginfo -w > /tmp/s.txt &` early in the run, and at the end `mount -uw /fs/sd0` (the SD
card is mounted read-only) and `cp /tmp/s.txt /fs/sd0/`, with the SD image's `snapshot=off`, then copy it out with
`mcopy -i sd.img@@1048576 ::s.txt .` (the FAT partition starts at sector 2048).

The flash is `snapshot=on` in a test run and the overlay survives the monitor's `system_reset`, so a guest-side
change for diagnosis (`mount -u`, `cp`, `mount -ur`) applies to the next boot without touching `flash.bin`.
PSSBSSProcess traces its GCF traffic with `pss_mon.cfg` (MonitoringEnable 1, `/tmp/psslog_NN.log`) copied over
`/mnt/efs-extended/sss/general/pss.cfg`; the IFS unlinks the binary once it has started, so it cannot be rerun
by hand, and the console's `grep` reads the log faster than `cat`. The Java HMI logs a category to slog when
`lsd.sh`'s `-DSLOG` lists it (`App.Phone.Main=6`, `App.Bluetooth.Main=6`, `App.Bluetooth.DSI=6`).

## Open work

- Of the 55 processes the car's slog starts, all but 8 start in a 60 s boot, at the car's times. GPIOSet,
  checkPersistence, ipc-test, NvElfLoader and flashctl start and run as on the car; the one-shots (`start_*.sh`,
  `lnAll`) exit. Missing are io-fs-media, devb-sdc-hbfpga, mmelauncher and df (they come with MME and DEV_SDC
  at about 64-73 s, see Timing). The late ones start in a longer boot (a console `pidin` loop, guest clock):
  start_network.sh and proc_scriptlauncher at about 66 s (the car 1:01), mmi3g-flashctl at about 88 s (1:04) and
  vdev-logvolmgr at about 114 s (1:58).
- The console and the HMI used to stop at about 95-117 s of guest time: that was the eide interrupt storm after
  srv-hddmgr's EXECUTE DEVICE DIAGNOSTIC (Timing). With the latch fix the console `pidin` loop ran past 123 s and
  the HMI switched between CAR and Radio at 60, 108, 156, 234 and 312 s of guest time; the same boot with the fix
  taken out froze on CAR from 66 s, the clock included.
- vdev-flexgps resets the receiver for missing telegrams ("Diskrepanz Ubx Telegramm Anzahl", more than 60 of
  the 12 per second behind its 10 ms clock) only in boots without icount: at 32 s and 37 s with a second QEMU
  on devbox, earlier at 23 s and 83 s with the eide PIO load. Boots with `-icount shift=2,sleep=on` (110, 130
  and 200 s, one with the CAR and AC screens driven) have none. A log of the model's unsent bytes at each 1 s
  fix read 0 from the third second on in both modes (283 and 719 bytes in the first two, the boot banner and
  config acks), so the model never builds a backlog: the telegrams are lost in the guest, whose RxTask (priority
  10, `tcischars` then a 16 ms sleep, 55 bytes per read) falls behind when the guest gets fewer instructions
  per second than its clock advances, which only happens without icount. The car's slog has the same
  slow drift ("Deintegrator ... 1 times - 5 telegramm" at 2:18, a reset at 5:01) that the boots without icount show at
  1:51-2:21.
- FBlock 0xFB 0xD04/0xD0E key reads (but `03 2d`) are answered empty. The ring's values (amp
  settings, car data) are guesses until a car MOST log exists.
- CD changer: the user's car has none. MMI3GApplication runs an external AudioDiskPlayer client
  (`CPExtAudioDiskPlayerDevCtrl`, `/dev/hbextmediaplayer/player`) and mme.conf enables `ExternalChanger`, but no
  car log (all of `car/out/carlogs`) has a trace of that client, MME's `hb-srvr-changer` probes only
  `/mediadatabase`, `/fs/sd0` and `/dev/wms/player1`, and the HMI logs "[MS CD Changer] device not identified
  yet" in every boot. The ring has no node for it, as on the car.
- The navigation and Gracenote data on the HDD. FPGA blocks: the audio TDM link to the DM642, NAD's INIC link.
- Rear view camera: the camera's 0x41D fields 2-8 and stream are zeros. The guidelines are expected in the
  camera's own video. Android Auto and DVD
  video need the DM642 to decode into VCAP input 1; the model decodes H.264 only (MPEG-2 and MPEG-4 data is
  consumed at a fixed byte rate and shows nothing). Celsius depth, stencil, lighting, fog and texgen have no user yet.
- MOST audio: the radio, the SDS dialogue (beep and prompt on tones1, sink 4) and the Setup volume previews
  (ringtone on SDS, sink 2; SDS sample, sink 4; TA raises the radio's sink) play into `amp-out`, and so do Media's
  MP3 tracks (sink 6, below). For SDS and the ringtone the MMI fades the radio's sink to 0 (130 ms for the
  ringtone, 20 ms for SDS) rather than ducking it, so the prompt plays alone and the radio returns at 47 over
  200 ms. Navigation prompts (NAV1) come only from Android Auto here (no map data), which lowers the running
  source to 30 in 130 ms instead (Testing the card locally); phone audio needs a call (BTDL); a system announcement
  (eSRC_SYSANN_*) has no trigger found yet. The volume curve (1 dB per step) is a guess, and MixerLevel's level
  byte is not applied.
- Media: MP3, M4A (AAC-LC) and WMA tracks from the CD, the SD card and the USB stick play to the end into
  `amp-sink6-NNN.wav`, the HMI time runs, next and previous, pause and resume (the volume knob's push), fast
  forward and rewind, repeat and shuffle, and source changes work. `.aac` (ADTS) files are not playable in the
  firmware itself (no demuxer in io-media). Open: whether the real DSP answers 0x840b or 0x8817 (io-media sends
  both without the reply flag and never waits, so a reply would go unread; nothing on the host side tells), the
  one end of stream during a rewind above, and what the real DSP plays during a 16x scan.
- DV-04 eject: how long the real drive takes to eject, retract and load is open (the model's 2 s, 10 s and 3 s
  are guesses).
- Then the NV18 3D paths other screens may need (depth/stencil for the map, culling,
  lighting, fog, texgen, PVIDEO for video).
- A2DP, SBC and AAC: next, previous, the volume knob's push (pause, SUSPEND, resume) and the phone's own pause,
  play and stop play clean in `amp-sink6-NNN.wav` (no sample above the tone; io-media's skip discard leaves a
  0.1-0.6 s gap, cut hard at its start), and title, artist and album show from the first load on (the missing
  artist an earlier run saw did not come back in four runs). Left: about 0.4 s into each AAC stream two access
  units never reach the DSP ring (a 157 degree jump of the 440 Hz tone, peak 1.3 times the tone; the model
  decodes every AU it gets without error), so the loss is in the stack or io-media. btphone encodes each track
  on its own, so a track's natural end splices two AAC streams (peak 1.2 times the tone); a phone encodes
  across it. About 1 guest second after the phone pauses or stops (also with the silence btphone sends until
  its SUSPEND, as phones do) the car sends PLAY; not traced further. A phone without AAC on `pss_aac.cfg` stalls
  the setup: the phone's SET_CONFIGURATION gets no answer, the car's own connect sends DISCOVER and
  GET_CAPABILITIES and then nothing (with or without btphone's ABORT; the collision case A2DP.md lists as open on
  the car), so SBC tests use a flash with `/HBpersistence/a2dp_sbc` and btphone with ffmpeg.
- A2DP on host time: QNX's clock runs at 0.61-0.82 of real time during a stream (Timing) and the guest is near
  full load (`hbhogs`: devb-eide-hbfpga during the disk check, devc-ser8250hb, PSSBSSProcess, srv-starter).
  SBC has gaps of 4-160 ms about every 1.1 s (5% of the time silent); AAC has the same in three of four runs
  plus silences of 17-86 s in two (8-53% silent, one run clean). Under `shift=2,sleep=on` both are clean. The
  TMU drops underflows that QEMU's main loop delivers late (`sh_timer_tick` only sets UNF, so a ptimer
  catch-up merges them): a build that counted them and raised UNF again after each clear brought QNX's clock
  from 0.76 to 0.91 in an SBC stream but its gaps only from 155 to 130. Not traced further.
