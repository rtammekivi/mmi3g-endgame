# MMI 3G High endgame

Firmware for the Audi MMI 3G High (MU9308, QNX 6.3.2 on SH-4): the K0257_6 update (HNav_EU_K0257_6_D1) for the
B8-platform cars, Audi A4 B8, A5 and Q5 (head units 8R0 906 961), with the features below added to it. The stock
firmware is rebuilt from source first (`SOURCE.md`: setup, build and how each component is rebuilt byte for byte);
the features are changes to that source. `FLASHING.md` describes getting a card onto the car.

## Added features

<p>
  <img src="docs/images/android-auto.jpg" width="32%" alt="Android Auto on the MMI screen: Spotify and Waze">
  <img src="docs/images/cluster-navigation.jpg" width="32%" alt="Android Auto turn arrow and street in the instrument cluster">
  <img src="docs/images/bluetooth-audio.jpg" width="32%" alt="Bluetooth audio with title, artist and progress on the MMI">
</p>

- **Android Auto (wired)**: an Android phone on the car's USB starts Android Auto by itself. The picture fills the
  800x480 screen, and the MMI knob, joystick and keys work as Android Auto input.
  - Its audio is a media source of its own, next to radio, SD and Bluetooth, with title, artist and progress on the
    screen and in the cluster.
  - Navigation from the phone goes to the cluster's navigation page: turn arrow, distance to the turn and the
    street.
  - The phone gets car data: GPS position, speed, RPM, headlights for night mode, low fuel, reverse gear and the
    driving status.
  - A checkbox in SETUP MMI turns it off.
- **Bluetooth audio (A2DP)**: music from the phone, with SBC and AAC, track info, play/pause/next/previous and
  volume in both directions. The paired phone list is the stock one.
- **adblink**: a shell and file transfers on the MMI through an Android phone on the car's USB, also while Android
  Auto runs on the same phone.
- **Log card**: an SD card that copies the debug logs off the MMI, without a PC.
- **Display off key**: holding the top-left soft key for 0.8 s on any screen switches the display off, as SETUP's
  "Switch off display" does; holding it again, or an application key, switches it back on. The radio's band rows
  in the instrument cluster end with "Display off", which does the same.
- **Unattended update**: after Start download the update needs no more presses. The restart into the update retries
  the SD card until it is mounted, and a clean update leaves the summary by itself and restarts into the MMI
  (`FLASHING.md`).

Stock features stay as they were, iPods and USB storage included. `ANDROID-AUTO.md` has the Android Auto details,
`A2DP.md` the A2DP ones, `CLUSTER.md` what the cluster can show, `FLASHING.md` the update's.

## Install

A [release](https://github.com/rtammekivi/mmi3g-endgame/releases) holds patches against the stock update, not the
firmware itself:

1. Download "B8 firmware package to 0257_6.rar" from the
   [A5OC firmware thread](https://www.a5oc.com/threads/mmi-3g-3gp-navigation-6-36-0-and-firmware-updates-currently-2023-europe.176144/)
   and extract it.
2. Extract the release zip and run `bash apply.sh "<extracted>/0257_6 - 5th" card` (Linux, macOS or WSL, with
   `xdelta3` installed). It checks the stock files, patches them and checks the card it writes.
3. Copy the contents of `card` to the root of an empty FAT32 SD card and flash it as in `FLASHING.md`.

Back to stock: flash the extracted `0257_6 - 5th` folder the same way. The update offers a module whose version
differs from the installed one, so the stock version 1076 replaces any release.

## Build

Setup is in `SOURCE.md` (Nix and the stock K0257_6 update in the Nix store). Then:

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
  `layout/<binary>.pinned` and the stock function gets a `#: patch FUN_<addr>` line there (`WHOLE-BINARY.md`
  section 9).

## Debugging

`DEBUGGING.md`: the logs on the MMI, the log card and the shell on the car through the phone.
