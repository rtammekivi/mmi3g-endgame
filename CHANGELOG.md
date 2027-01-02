# Changelog

## 2006

- CarPlay with an iPhone on the cable, unfinished; needs your own identity files (3G High)
- US 3G High firmware (HNav_US_K0133_3_D1), with everything the EU 3G High has; only run in the emulator so far
- Chinese 3G High firmware (HNav_CN_K0377), only run in the emulator so far
- Bluetooth audio connects more reliably, stutters less and pauses without lag
- No more short piece of the old track after a track change, for Bluetooth audio and Android Auto, or after a seek with Bluetooth audio (3G High)
- The track progress bar no longer shows the old track's position for a moment when the track changes
- Android Auto with a control panel that has no joystick (MMI 2G), with a switch in SETUP MMI
- The top-left soft key on the media screen goes back to Android Auto or CarPlay
- The "Navigation maps" switch is now called "Load stock navigation"
- Bluetooth audio with SBC is louder and cleaner (3G High)
- Bluetooth audio with SBC no longer goes silent after a track change, seek or pause (3G High)
- Bluetooth audio no longer drops out while the MMI is busy, as when the volume pop-up opens
- The zips and the update menu name the region, as the stock updates do: `HNav_EU_endgame_<version>`, `BNav_EU_endgame_<version>`

## 2005

- Android Auto detects left- or right-hand drive automatically
- Android Auto gets the model name of every Audi with MMI 3G (2004: only A4, A5 and Q5)
- Android Auto starts faster
- More accurate Android Auto roundabout, ferry and destination arrows in the cluster
- Android Auto track info no longer goes missing
- Track progress bar in the cluster now shows, for Bluetooth audio too (3G High)
- Russian and Greek text in Latin letters in the cluster, with a switch in SETUP MMI
- Bluetooth audio comes back after a Bluetooth restart, and two hangs fixed
- Fault code 03276 no longer left behind by an update

## 2004

- Volume pop-up from the 3G+, with a switch in SETUP MMI
- GPS time with time zone and automatic summer time
- Android Auto connects while the MMI starts
- Android Auto fades in and out
- NAV and MEDIA keys light up in Android Auto
- Android Auto's "Audi" tile returns to the MMI
- Control menu for Bluetooth audio
- Version and build on the project page (3G High)
- Android Auto video back at full brightness
- Fault code 01043 (software version) no longer set by our version numbers
- AUX text no longer `<ERROR>` after starting on AUX
- Android Auto and Bluetooth audio stability fixes

## 2003

- Android Auto gets speed, gear and parking brake
- Bluetooth stability fixes
- Can be installed over a newer release or over itself
- Stock restore zips

## 2002

- Original train name kept
- Audio dropout fixes

## 2001

- 3G Basic support (emulator only)
- Whole SD card zips
- Endgame page in SETUP MMI
- Navigation maps switch
- Wireless Android Auto adapters
- Android Auto shows car model
- Bluetooth audio fixes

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
