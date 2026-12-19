# MMI 3G High endgame

Firmware for the Audi MMI 3G High (MU9308, QNX 6.3.2 on SH-4): the K0257_6 update (HNav_EU_K0257_6_D1) for the
B8-platform cars, Audi A4 B8, A5 and Q5 (head units 8R0 906 961), with the features below added to it. The stock
firmware is rebuilt from source first (`SOURCE.md`: setup, build and how each component is rebuilt byte for byte);
the features are changes to that source. `FLASHING.md` describes getting a card onto the car.

## Added features

- **Bluetooth audio (A2DP)**: music from the phone, with SBC and AAC, track info, play/pause/next/previous and
  volume in both directions.
- **adblink**: a shell and file transfers on the MMI through an Android phone on the car's USB.
- **Log card**: an SD card that copies the debug logs off the MMI, without a PC.
- **Display off key**: holding the top-left soft key for 0.8 s on any screen switches the display off, as SETUP's
  "Switch off display" does; holding it again, or an application key, switches it back on. The radio's band rows
  in the instrument cluster end with "Display off", which does the same.
- **Unattended update**: after Start download the update needs no more presses. The restart into the update retries
  the SD card until it is mounted, and a clean update leaves the summary by itself and restarts into the MMI
  (`FLASHING.md`).

`A2DP.md` has the A2DP details, `FLASHING.md` the update's.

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
