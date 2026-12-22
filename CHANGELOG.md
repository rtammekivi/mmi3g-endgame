# Changelog

## 2001

- The release is two zips, `HNav_endgame_2001.zip` for the 3G High and `BNav_endgame_2001.zip` for the
  3G Basic, and each is the whole SD card: extract it, no patching. The update menu shows the same name.
- First 3G Basic (BNav_EU_K0260_1_D1) build: Bluetooth audio (SBC only), the display off shortcut, the unattended
  update and the MMI 3G endgame page in Setup. It has only run in the emulator, never in a car.
- Android Auto names the car on the phone after the unit's coding: Audi A4, A4 Avant, A5 Coupé, A5 Cabriolet, their S
  and RS models, Q5 or SQ5. A phone may ask to set the car up again after the update.
- SETUP MMI > MMI 3G endgame: the Android Auto, Navigation maps and Bluetooth AAC audio switches, the version, the
  stock firmware it is built on and a QR code to the project page. Changes that need a restart say so. The AAC switch
  replaces the green menu entry; a unit set to SBC only there goes back to AAC once.
- A "Navigation maps" checkbox keeps the stock navigation's map database from starting after the next restart.
  Android Auto's navigation and its cluster arrows keep working.
- Wireless Android Auto through a third-party wireless adapter in the AMI socket.

## 2000

First release, on top of the stock HNav_EU_K0257_6_D1. It is early and has only run on one car, so expect bugs.
Going back to stock is in INSTALL.md.

- Android Auto (wired) on the car's USB, full screen, controlled with the MMI knob, joystick and keys. Its audio is a
  media source of its own, navigation goes to the cluster, and the phone gets GPS, speed and other car data. A
  checkbox in SETUP MMI turns it off.
- Bluetooth audio (A2DP) with SBC and AAC, track info, play/pause/next/previous and volume in both directions.
- adblink: a shell and file transfers on the MMI through an Android phone on the car's USB.
- Display off: hold the top-left soft key for 0.8 s, or pick "Display off" at the end of the radio's band rows in
  the cluster.
- Unattended update: after Start download the update needs no more presses.
