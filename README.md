# MMI 3G High endgame

The Audi MMI 3G High (A4 B8, A5 B8, Q5 8R) was left behind while the 3G+ got the nice things. This is its comeback.

> [!WARNING]
> Tested on one car so far: an Audi A5 B8 Coupé with the MMI 3G High (head unit 8R0 906 961) on
> HNav_EU_K0257_6_D1. Don't install it on anything else for now.

| Car | 3G Basic | 3G High | 3G+ (HN+) | 3G+ (HN+R) |
| --- | :---: | :---: | :---: | :---: |
| **Latest firmware** | BNav_EU_K0260_1_D1 | HNav_EU_K0257_6_D1 | HN+_EU_AU3G_K0942_3 | HN+R_EU_AU_K0942_4 |
| A1 8X | — | — | — | ❌ |
| A4 B8 | ❌ | ⏳ | ❌ | — |
| A5 B8 | ❌ | ✅ | ❌ | — |
| A6 C6 | — | ⏳ | — | — |
| A6 C7 | — | — | — | ❌ |
| A7 C7 | — | — | — | ❌ |
| A8 D3 | — | ⏳ | — | — |
| A8 D4 | — | — | — | ❌ |
| Q3 8U | — | — | — | ❌ |
| Q5 8R | ❌ | ⏳ | ❌ | — |
| Q7 4L | — | ⏳ | ❌ | — |

✅ tested, ⏳ untested, ❌ not supported, — no such firmware for that car.

## Added features

<p>
  <img src="docs/images/android-auto.jpg" width="32%" alt="Android Auto on the MMI screen: Spotify and Waze">
  <img src="docs/images/cluster-navigation.jpg" width="32%" alt="Android Auto turn arrow and street in the instrument cluster">
  <img src="docs/images/bluetooth-audio.jpg" width="32%" alt="Bluetooth audio with title, artist and progress on the MMI">
</p>

- **Bluetooth audio (A2DP)**: finally the MMI 3G is not getting mogged by the 3G+. Music from the phone in SBC or
  AAC, track info on the screen, play/pause/next/previous, and volume synced both ways.
- **Android Auto (wired)**: now the MMI 3G mogs the 3G+. Plug an Android phone into the AMI socket (with an
  [AMI to USB-A cable](docs/images/ami-usb-cable.jpg)) and Android Auto just starts. Full 800x480 screen, driven
  with the MMI knob, joystick and keys.
  - Wireless works through a third-party wireless Android Auto adapter in the AMI socket, since the MMI 3G has no
    Wi-Fi.
  - Its audio is a source next to radio, SD and Bluetooth, with title, artist and progress on the screen and in
    the cluster. Uncompressed 48 kHz 16-bit stereo PCM.
  - Turn-by-turn from Google Maps or Waze lands in the cluster: arrow, distance to the turn and the street name.
  - The phone gets the car's GPS, speed, RPM, headlights (night mode), low fuel, reverse gear and driving status.
- **adblink**: an ADB server runs on the MMI, and the phone on the USB reaches it through reverse TCP tunnels:
  shell and file transfer, even while Android Auto runs on the same phone.
- **Display off shortcut**: hold the top-left soft key for 0.8 s on any screen and the display goes dark; hold it
  again or press any application key to wake it. The radio's band list in the cluster gets a "Display off" entry
  too.
- **Navigation maps off**: a "Navigation maps" checkbox in SETUP MMI keeps the stock navigation's map database
  from starting after the next restart, for those who only navigate with Android Auto. The cluster arrows and the
  car GPS for the phone keep working.
- **Unattended update**: no more waiting around to press OK; the update runs through and restarts by itself.

The deep dives live in `research/`: `ANDROID-AUTO.md` for Android Auto, `A2DP.md` for Bluetooth audio,
`CLUSTER.md` for what the cluster can show, `NAV-MAPS.md` for the maps switch.

## Docs

- [`INSTALL.md`](INSTALL.md): installing a release
- [`BUILD.md`](BUILD.md): building a card
- [`DEBUGGING.md`](DEBUGGING.md): logs on the MMI and a shell on the car through the phone
