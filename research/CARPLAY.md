# CarPlay

Wired CarPlay on the MMI 3G High: the iPhone on the car's USB, its picture through the same video path as Android Auto.
Written on 2026-12-31, first run with a real iPhone on 2027-01-01. What was checked is under "State".

| Path | Contents |
|---|---|
| `src/cpd` | `cpd`, the in-car daemon: the MMI's side (picture, sound, keys, source, position) around `cpl`'s protocol code |
| `src/aad` | Shared with Android Auto: video feed, io-media control, player, audio, audio focus, GPS records |
| `tools/cp_deps.sh` | Fetches pinned [bmw-cic-mmi](https://github.com/wdijahah/bmw-cic-mmi) (`cpl`), lwIP and Monocypher into `.cache/` |
| `tools/cp-host.sh` | Host tests of `avcc.c`, `nmea.c`, `voice.c` and `route.c` |

```sh
nix develop -c make hnav-eu cpd   # out/build-hnav-eu/cpd/cpd
tools/cp-host.sh
```

## What is needed

- An identity. The iPhone starts CarPlay only with an accessory that signs a challenge with a key Apple certified:
  `/HBpersistence/carplay/certificate.p7b` and `/HBpersistence/carplay/identity.pk8` (PKCS#8 DER, unencrypted, P-256).
  None is included, in the repository, a release or a log, and none can be made: a self-signed one passes `cpd`'s own
  check and the phone refuses it. The firmware has no use for its iPod authentication here: `iofs-ipod.so` has the
  code, but the start command has no `acp` option and nothing of it can sign for CarPlay.
- An H.264 High decoder: iPhones send High profile, which the improved DSP image decodes ([NvDspCodecs.md](NvDspCodecs.md#h264-high-in-the-improved-image)).
  It takes CABAC, I and P pictures, progressive, up to 800x480. `cpd` passes the stream on unchanged and logs its profile
  and level.

## Installing the identity

The steps for a unit are in [`INSTALL.md`](../INSTALL.md#3-carplay-identity-optional). For a card from source:

```sh
nix develop -c make hnav-eu showScreen
nix develop -c tools/identity_card.sh <card directory>
```

builds an SD card without any identity in it; CI does the same and releases it as `CarPlay_identity_card.zip`, with
`tools/carplay_identity.txt` as its README.txt. Put `certificate.p7b` and `identity.pk8` next to its `copie_scr.sh` and
insert it while the MMI runs: the unit's script launcher starts about a minute after power-on and only sees cards that
come later. `tools/carplay_identity.sh` lets `cpd -t` check the files first (a P-256 key that fits the certificate; only
the phone can tell whether Apple certified it), copies them to `/HBpersistence/carplay`, compares checksums and shows
"Installed", "Files missing", "Files not valid" or "Not installed" (log `/tmp/carplay_identity.log`). Files already on
the unit stay when it fails. `cpd` reads the identity when an iPhone is plugged in, so no restart is needed; an iPhone
that was already there has to be replugged. Delete the two files from the card afterwards. In the emulator: `emu/mksd.sh <card
directory> <img>`, then `change sd0 <img> raw` on the monitor; the image and the flash under `out/` contain the key.

## How it starts

`PSSBSSProcess.sh` keeps `cpd` running next to `aad` and `adblink`. It watches the USB port, which takes nothing, and
does nothing else until an iPhone (05ac:12a8 or 05ac:12ac) is there and the unit has started. Then it serves
`/dev/aad/video.264` and `/dev/aad/player` in front of `aad`'s and connects to the HMI, which parks the idle `aad`
(ANDROID-AUTO.md, "Two drivers on one phone"). When the iPhone is gone for 5 s it exits, which gives all of it back, and
is started again. `aad` has no part in this. `/tmp/cpd.hold` keeps `cpd` from starting. Logs: `/tmp/cpd.log`, the run
before it `/tmp/cpd.last.log`.

`cpd` sends `PHONE CarPlay` when it connects, and the source is called that until it leaves; without it
the name is "Android Auto". With no phone the row in the source list is a grey "Android Auto / CarPlay". The checkbox of
that name turns both off. The row's icon is Android Auto's, and the MME and io-media still say Android Auto.

Without a usable identity `cpd` sends `FAULT <text>|<hint>` and the HMI shows it on the placeholder screen, without the
spinner, until the iPhone is unplugged. It is not a session: the MMI's keys keep their own functions, and Back or a push
of the knob leaves the screen until the next plug-in.

On the phone's home screen `cpd` has an icon that leads back to the MMI: the four rings, named "Audi" as Android
Auto's tile is (`src/cpd/icon120.png`, `icon180.png`). Opaque PNGs fill the tile; without any the phone shows a blank one.

A wireless Android Auto adapter that poses as 05ac:12a8 at first is taken for an iPhone until it changes its ID.

Per session (`session()` in `main.c`):

1. AirPlay receiver on lwIP (`airplay_start`), then USB (`usb_iphone_open`): the vendor request for CarPlay mode, the
   configuration with usbmux and NCM, pairing (the phone asks to trust the unit once; records in
   `/HBpersistence/carplay`), the `carkit` service, IPv6 over NCM.
2. iAP2 on `carkit`: identification, authentication with the identity, start of CarPlay, now playing, position.
3. The phone connects to AirPlay. At `active`: `SESSION 1`, `SHOW`, the player and the audio focus.

A failed start is tried again after 30 s, after "Don't Trust" only when the phone was unplugged.

## Mapping

| CarPlay | MMI |
|---|---|
| Screen 110, H.264 | avcC to SPS/PPS, each picture behind aad's timestamp SEI, into the feed; 800x480, 30 fps offered |
| Stream 102, stream 100 `media` | 48 kHz stereo into the player, as Android Auto's media |
| Stream 100 (other), 101 | 16 kHz mono into the speech output; a prompt during a call or Siri is mixed into it |
| Microphone | The car's, resampled to the phone's rate, 20 ms packets (1416 bytes at most) |
| Knob, push, joystick | Knob device: wheel, select, tilt |
| BACK, top-left soft key, top-right soft key or push-to-talk | Back, home, Siri |
| NAV, MEDIA | `requestUI` `maps:`, `nowplaying:` |
| MME play, pause, next, previous | Media keys. Leaving the source pauses the phone |
| iAP2 now playing (5001) | Title, artist, album and length of the source. The phone sends the position on a change, `cpd` counts on from there |
| iAP2 route guidance (5201, 5202) | The cluster's turn arrow, distance, street, destination and arrival time, through `aad`'s `nav.c` |
| `SHOWN 0` | After 1 s the unit takes the main screen, so the phone stops the picture; `SHOWN 1` gives it back |
| `LIGHT`, `CAR` | Night mode, driver's side |
| flexgps | GPGGA and GPRMC once a second while the phone asks; nothing until the receiver has the time |

Silence does not count as sound: a stream of zeros neither selects the source nor holds the audio focus, except in a
call or Siri.

## What is left out of cpl

- Its USB recovery (`usb_recover_qnx.c`) resets the BMW's EHCI controller through its registers and restarts `io-usb`.
  `src/cpd/usb_recover.c` answers "not known" instead, so a hung link needs the phone replugged.
- Its DSP, display and audio code, which are for the BMW's hardware.
- CarPlay over Wi-Fi, screen mirroring's decoder, Opus and AAC: not offered to the phone.

## Licences

`cpl` is GPL-3.0 except `cpl/src/dsp` (PolyForm Noncommercial), which is not used. lwIP is BSD, Monocypher BSD or CC0,
Mbed TLS Apache-2.0 or GPL-2.0-or-later. `cpd` as a program is therefore under the GPL-3.0 (`src/cpd/LICENSE`); `aad`
contains none of it.

## State

Checked on 2026-12-31 in the emulator (HNav EU), with emulated devices:

- `aad`, `adblink` and `cpd` idle together. A USB stick mounts and all three leave it alone. An MTP phone is asked for
  AOA by `aad` only.
- The identity card: missing, invalid and valid files, each with its screen.
- A device with an iPhone's ID and no identity on the unit: the HMI parks `aad` and shows the error until it is
  unplugged; `aad` then connects again. Card installed, device replugged, no restart: `cpd` loads the identity, serves
  the feed and the player, sends the CarPlay mode request and gives up after 30 s, as that device does not answer it.
- Android Auto with picture before and after that.
- The source list: grey "Android Auto / CarPlay" without a phone, "Android Auto" with one, "CarPlay" when an `aad` changed
  for the test sends `PHONE CarPlay`.

On 2027-01-01, with the DSP image running in the emulator: a High clip, 800x480 at 30 pictures a second, through the
feed that `cpd` shares with `aad` and through io-media. The pictures at the DSP's video port are right
([NvDspCodecs.md](NvDspCodecs.md#h264-high-in-the-improved-image)); the screen behind it was not seen.

On the host: `tools/cp-host.sh`, `tools/aa-host.sh all test`, `tools/sm-host.sh`.

With an iPhone 14, iOS 26.7.2, on 2027-01-01, by a user who had merged this into another branch: the home screen and Now
Playing appear, the MMI's controls work, and the next-track key changes the track. Two faults:

- The picture froze after a while, with the session going on. The improved DSP image stopped decoding High after a pause
  of over 100 ms or with pictures over 128 KB. Fixed, and confirmed with the same iPhone.
- The sound clicked about once a second. `source_tick` compared a time taken before the newest sound packet's with it,
  unsigned, so a packet in between looked like an endless silence: `cpd` ended the music, dropped what was buffered and
  started again (`player: phone paused` and `phone plays` within a few ms in `/tmp/cpd.log`). Fixed: in the emulator a
  1 kHz tone had 30 to 41 clicks in 26 to 48 s without the fix, and up to 4 short silences in 35 s with it, which
  come with late packets from the simulated iPhone. With the fix the clicks are
  gone on the same unit with the iPhone.

The same user saw the MMI icon work and the layout follow the left- or right-hand drive setting.

With a simulated iPhone in the emulator, on 2027-01-01: pairing and its refusal, both signatures (throwaway identity),
picture on the DSP's own code, music, the icon's data, every mapped key, leaving to the radio and back, unplugging.
Next, previous, pause and seeking, with the title and position on the MMI's media screen, also for music that played before
the phone was plugged in. A spoken prompt, Siri and a call lower the music and give it back; the car's microphone
reaches the phone in the last two. Turn arrows, a roundabout's exit, rerouting and arrival in the cluster.

With an Android phone running OkCarLink, which poses as an iPhone, in the emulator on the same day: H.264 High, level 3.1,
about 34 pictures a second, and 48 kHz stereo PCM as music (22 s without a break) and as a prompt. OkCarLink offers Opus
only; it was changed to send PCM for this.

Known, left as it is: once, when OkCarLink was restarted, `cpd` could not release the phone (`usbd_detach ... Resource
busy: left attached`), which then blocked its own next attach (`another driver held the iPhone for 10 s`) until the phone
was replugged. The cause is not known. The simulated iPhone dropped every connection without unplugging 7 times
(`--steps drop`, `--under-way drop`), before and during the session: `cpd` released it every time and took it again the 6
times the test went on long enough.

At a session end `cpd` keeps the video graph running until the HMI has left the CarPlay screen (`SHOWN 0`, at most 2 s) and for
500 ms more; before, it stopped the graph 0.3 to 1 s before the layer went. On 2027-01-02 a user reported the screen black and the
control panel dead after an unplug on the bench and after a call in the car. The emulator never showed that, so neither the cause
nor the fix is confirmed. `cpd`'s exit on a signal still stops the graph at once, as does `aad`.

Not checked with an iPhone: prompts, Siri, calls, the microphone, the car's position, turn arrows. Not checked at all: keys on
the error screen, and the CI job for the identity card.
