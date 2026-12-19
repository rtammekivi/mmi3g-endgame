# MMI 3G High endgame

The Audi MMI 3G High (A4 B8, A5, Q5) was left behind while the 3G+ got the nice things. This is its comeback: the
stock K0257_6 firmware rebuilt from source byte for byte (`research/SOURCE.md`), plus the features below.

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
  - Its audio is a source next to radio, SD and Bluetooth, with title, artist and progress on the screen and in
    the cluster.
  - Turn-by-turn from Google Maps or Waze lands in the cluster: arrow, distance to the turn and the street name.
  - The phone gets the car's GPS, speed, RPM, headlights (night mode), low fuel, reverse gear and driving status.
- **adblink**: an ADB server runs on the MMI, and the phone on the USB reaches it through reverse TCP tunnels:
  shell and file transfer, even while Android Auto runs on the same phone.
- **Display off shortcut**: hold the top-left soft key for 0.8 s on any screen and the display goes dark; hold it
  again or press any application key to wake it. The radio's band list in the cluster gets a "Display off" entry
  too.
- **Unattended update**: press Start download and walk away. The restart into the update waits for the SD card,
  and a clean update closes the summary and restarts into the MMI by itself (`FLASHING.md`).

The deep dives live in `research/`: `ANDROID-AUTO.md` for Android Auto, `A2DP.md` for Bluetooth audio,
`CLUSTER.md` for what the cluster can show.

## Install

A [release](https://github.com/rtammekivi/mmi3g-endgame/releases) is a set of patches against the stock update, not
Audi's firmware itself: you bring the stock update, the patch turns it into the card. [`INSTALL.md`](INSTALL.md)
walks from the downloads to the flashed car, and back to stock if you change your mind.

## Build

All you need is Nix and the stock K0257_6 update in the Nix store (`research/SOURCE.md`). Then:

```sh
nix develop
make fw                # the card in out/build/fw/card: metainfo2.txt, MU9307, MU9308
```

- `version.txt` sets the `ifs-root` and `efs-system` versions. The car only offers a module whose version differs
  from the installed one, so bump it for every card you flash.
- adblink logs in with the unit's own key (`/HBpersistence/adbkey`, made on the unit at its first start); the
  card carries no key, and each phone asks "Allow USB debugging?" once per unit.
- `make fw ADBLINK_BIN=<file>` packs that adblink instead of the one built from `src/adblink`: a card keeps the
  adblink already proven on the car until the new one ran there from RAM (`DEBUGGING.md`, "adblink from RAM").
- A changed function in a binary that is still partly in asm only takes effect when its object is listed in
  `layout/<binary>.pinned` and the stock function gets a `#: patch FUN_<addr>` line there (`research/WHOLE-BINARY.md`
  section 9).

## Debugging

Something off? `DEBUGGING.md` has the logs on the MMI and the shell on the car through the phone.
