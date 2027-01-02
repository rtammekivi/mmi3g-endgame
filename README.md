# MMI 3G endgame

Android Auto, Bluetooth audio and more for the Audi MMI 3G.

> [!WARNING]
> Before you install this, the unit must already be on the latest firmware listed for it below.

| Unit | Latest firmware | A4 B8 | A5 B8 | A6 C6 | A8 D3 | Q5 8R | Q7 4L |
| --- | --- | :---: | :---: | :---: | :---: | :---: | :---: |
| **3G Basic** | BNav_EU_K0260_1_D1 | ⚠️ | ⚠️ | ⚠️ | - | ⚠️ | ⚠️ |
| **3G High EU** | HNav_EU_K0257_6_D1 | ✅ | ✅ | ✅ | ⏳ | ✅ | ⏳ |
| **3G High US** | HNav_US_K0133_3_D1 | ⚠️ | ⚠️ | ⚠️ | ⚠️ | ⚠️ | ⚠️ |
| **3G High CN** | HNav_CN_K0377 | ⚠️ | ⚠️ | ⚠️ | ⚠️ | ⚠️ | ⚠️ |

```text
✅ tested
⏳ untested in this car
⚠️ not tested on a real unit yet
-  no such unit in that car
```

### Tested head units

Not a conclusive list: not every report includes the head unit's part number, and other units may work too.

| Head unit | Tested |
| --- | :---: |
| 4E0 035 666 | ✅ |
| 8T1 035 666 | ✅ |
| 8T2 035 666 | ✅ |

## Added features

<p>
  <img src="docs/images/android-auto.jpg" width="32%" alt="Android Auto on the MMI screen: Spotify and Waze">
  <img src="docs/images/cluster-navigation.jpg" width="32%" alt="Android Auto turn arrow and street in the instrument cluster">
  <img src="docs/images/bluetooth-audio.jpg" width="32%" alt="Bluetooth audio with title, artist and progress on the MMI">
</p>

| Feature | Basic | High EU | High US | High CN | |
| --- | :---: | :---: | :---: | :---: | --- |
| **Bluetooth audio (A2DP)** | SBC | SBC, AAC | SBC, AAC | SBC, AAC | Music from the phone with track info, play/pause/next/previous, seeking from the Control menu, and volume synced both ways. |
| **Android Auto** | ❌ | ✅ | ✅ | ✅ | Plug an Android phone into the AMI socket (with an [AMI to USB-A cable](docs/images/ami-usb-cable.jpg)) and it just starts. See [Android Auto](#android-auto). |
| **CarPlay** | ❌ | 🚧 | 🚧 | 🚧 | Plug an iPhone into the same socket. Needs [your own identity files](INSTALL.md#3-carplay-identity-optional). See [CarPlay](#carplay). |
| **Navigation maps off** | ❌ | ✅ | ✅ | ❌ | Keeps the stock navigation's map database from starting, for those who only navigate with Android Auto. Untick "Load stock navigation" in SETUP MMI and restart. The cluster arrows and the car GPS for the phone keep working. |
| **adblink** | ❌ | ✅ | ✅ | ✅ | Shell and file transfer on the MMI through the phone on the USB, even while Android Auto runs on it. See [`DEBUGGING.md`](DEBUGGING.md). |
| **Display off shortcut** | ✅ | ✅ | ✅ | ✅ | Hold the top-left soft key for 0.8 s on any screen; hold it again or press any application key to wake the display. Also a "Display off" entry in the radio's band list in the cluster. |
| **GPS time** | ✅ | ✅ | ✅ | ✅ | A third time source in SETUP > Time: the clock follows the GPS receiver, with a time zone and automatic summer time, as on the 3G+. |
| **Themes** | ❌ | ✅ | ✅ | ✅ | A theme selector on the endgame page in SETUP MMI: the original look or [Modern](docs/images/theme.png), with dark screens lit in each section's colour, key rails, new icons and font, and large readouts for tuning and playback. [`research/THEME.md`](research/THEME.md) says how to add one. Tested on a Q5 8R with the EU build. |
| **Video files** | ❌ | ✅ | ✅ | ✅ | Videos from SD card and USB, as on the 3G+: H.264 Baseline, MPEG-4, XviD, DivX, MPEG-2 and WMV9 up to 720x576 with AAC or MP3. |
| **Volume pop-up** | ✅ | ✅ | ✅ | ✅ | The 3G+'s [volume pop-up](docs/images/volume-popup.png): turning the volume knob shows what is being adjusted and its level. A checkbox in SETUP MMI turns it off. |
| **Latin letters in the cluster** | ✅ | ✅ | ✅ | ✅ | For clusters that leave out Russian or Greek letters: writes them, and typographic quotes and dashes, in plain Latin letters. Off by default, a checkbox in SETUP MMI turns it on. |
| **MMI 3G endgame page** | ✅ | ✅ | ✅ | ✅ | A settings page of its own in SETUP MMI. |
| **Unattended update** | ✅ | ✅ | ✅ | ✅ | No more waiting around to press OK; the update runs through and restarts by itself. |

```text
✅ included
🚧 unfinished
❌ not included
```

The 3G Basic, US and Chinese 3G High builds have not been tested on a real unit yet.

If the phone shows no PIN confirmation when pairing it as a media player, pair it as a hands-free telephone first.
Bluetooth audio then connects too, and the hands-free connection can be turned off again.

The deep dives live in `research/`: `ANDROID-AUTO.md` for Android Auto, `CARPLAY.md` for CarPlay,
`A2DP.md` for Bluetooth audio, `CLUSTER.md` for what the cluster can show, `VIDEO-FILES.md` for video files,
`NAV-MAPS.md` for the maps switch, `GPS-TIME.md` for the clock.

## Android Auto

3G High only. Runs on the MMI's own hardware: its screen, video DSP, speakers, microphone and controls.

| | |
| --- | --- |
| **Video** | 800x480 at 30 fps, full screen, H.264 decoded on the MMI's DSP. |
| **Music** | Uncompressed 48 kHz 16-bit stereo PCM over USB. A source next to radio, SD and Bluetooth, with title, artist and progress. |
| **Navigation prompts** | Through the MMI's dedicated navigation channel: music or radio keeps playing, just quieter. |
| **Microphone** | The car's microphone, for the Assistant. |
| **Instrument cluster** | Turn arrow, distance to the turn and street name from Google Maps or Waze. Title, artist and progress of the music. |
| **Controls** | MMI knob, joystick and keys, and the steering wheel. See [Buttons](#buttons). |
| **Car status** | GPS, speed, headlights and more go to the phone. See [Car status](#car-status). |
| **Autostart** | Starts when the phone is plugged in. A checkbox in SETUP MMI turns Android Auto off. |
| **Wireless** | Through a third-party wireless Android Auto adapter in the AMI socket, since the MMI 3G has no Wi-Fi. |

### Buttons

With a phone connected and Android Auto on the screen:

| Button | Press | Hold (0.8 s) |
| --- | --- | --- |
| **Knob** | Turn to scroll, press to select | |
| **Joystick** | Up, down, left, right | |
| **Bottom-left soft key** | Right, with "Rotary-only mode" on | |
| **BACK** | Back | |
| **Top-left soft key** | Android Auto home | Display off |
| **Top-right soft key** | Assistant | |
| **Bottom-right soft key** | MMI sound menu | |
| **NAV** | Phone's navigation | Stock navigation |
| **MEDIA** | Phone's media app, and its audio | Stock media screen |
| **Push-to-talk (wheel)** | Assistant | Stock voice control |
| **Previous / next** | Skips in the source that is playing | |
| **Volume knob** | Stock volume and mute; mute pauses Android Auto music | |
| **RADIO, NAME, TEL, INFO, CAR, SETUP** | Stock, leaves the Android Auto screen | |

On any other MMI screen NAV, MEDIA and push-to-talk work the same, and NAV and MEDIA bring Android Auto back to the
front. On the media screen of the phone's music the top-left soft key, labelled "Android Auto", brings it back too. The
other keys are stock there. Without a phone every key is stock, except for the display off shortcut.

For a control panel without a joystick, such as an MMI 2G one, tick "Rotary-only mode" in SETUP MMI > MMI 3G
endgame and plug the phone in again: the knob then reaches Android Auto's bottom bar too.

### Car status

What the phone gets from the car:

| | |
| --- | --- |
| **Location** | GPS position, altitude and heading. |
| **Speed** | Vehicle speed, from the wheels. |
| **Headlights** | On or off; on also switches Android Auto to night mode. |
| **Fuel** | The low fuel warning, not the level or range. |
| **Driving status** | Android Auto's driving restrictions, above the speed where the MMI locks TV and DVD video. |
| **Gear** | Park or drive, judged from whether the wheels turn, and reverse. |
| **Parking brake** | On when the wheels stand still. |
| **Car model** | A4, A5 and Q5 with their S and RS versions, shown as the car's name on the phone. |

## CarPlay

3G High only, wired, and unfinished. Needs [your own identity files](INSTALL.md#3-carplay-identity-optional). Like
Android Auto it runs on the MMI's own hardware.

| | | iPhone |
| --- | --- | :---: |
| **Video** | 800x480 at 30 fps, full screen, H.264 High decoded on the MMI's DSP. | ✅ |
| **Music** | Uncompressed 48 kHz 16-bit stereo PCM over USB. A source of its own, with title, artist, album and progress. | ✅ |
| **Navigation prompts** | Through the MMI's dedicated navigation channel: music or radio keeps playing, just quieter. | ⏳ |
| **Siri and calls** | The car's microphone and speakers. | ⏳ |
| **Instrument cluster** | Turn arrow, distance to the turn, street name, distance to the destination and arrival time. | ⏳ |
| **Controls** | MMI knob, joystick and keys, and the steering wheel. | ✅ |
| **Car status** | GPS position, night mode with the headlights, and the driver's side. | ⏳ |
| **Autostart** | Starts when the iPhone is plugged in. | ✅ |
| **Wireless** | Not included. | ❌ |

```text
✅ works
⏳ not tested with an iPhone yet
❌ not included
```

With an iPhone connected and CarPlay on the screen:

| Button | Press |
| --- | --- |
| **Knob** | Turn to scroll, press to select |
| **Joystick** | Up, down, left, right |
| **BACK** | Back |
| **Top-left soft key** | CarPlay home |
| **NAV** | Apple Maps |
| **MEDIA** | Now Playing |
| **Top-right soft key, push-to-talk (wheel)** | Siri |
| **Previous / next** | Skips in the music that is playing |

On the media screen of the iPhone's music the top-left soft key, labelled "CarPlay", brings CarPlay back. The stock
functions on holding a key are the same as [with Android Auto](#buttons).

## Docs

- [`INSTALL.md`](INSTALL.md): installing a release
- [`BUILD.md`](BUILD.md): building a card
- [`DEBUGGING.md`](DEBUGGING.md): logs on the MMI and a shell on the car through the phone
- [`research/RELATED-PROJECTS.md`](research/RELATED-PROJECTS.md): other projects for the MMI 3G and similar units
