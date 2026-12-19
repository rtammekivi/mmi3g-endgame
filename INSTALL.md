# Installing a release

How to get a [release](https://github.com/rtammekivi/mmi3g-endgame/releases) onto an Audi MMI 3G High with the
HNav_EU_K0257_6_D1 update (A4 B8, A5, Q5; head units 8R0 906 961). A release holds patches against the stock update,
not the firmware: you build the card yourself from the stock update, and the patch only applies to the exact stock
files.

## What you need

- The car, with the MMI on HNav_EU_K0257_6_D1. On another version, flash the stock K0257_6 update first (step 5
  with the stock folder instead of `card`).
- An SD card and a way to format it FAT32.
- A computer with Linux, macOS or Windows with WSL, and `xdelta3`: `sudo apt install xdelta3` (Debian, Ubuntu,
  WSL), `brew install xdelta` (macOS), `nix shell nixpkgs#xdelta`.

## 1. Stock update

Download "B8 firmware package to 0257_6.rar" from the
[A5OC firmware thread](https://www.a5oc.com/threads/mmi-3g-3gp-navigation-6-36-0-and-firmware-updates-currently-2023-europe.176144/)
and extract it (7-Zip, `unar`, `bsdtar -xf`). The folder `0257_6 - 5th` in it holds `metainfo2.txt`, `MU9307` and
`MU9308`.

## 2. Release

Download `mmi3g-endgame-<version>.zip` from the release and extract it.

## 3. Build the card

```sh
bash mmi3g-endgame-<version>/apply.sh "<extracted rar>/0257_6 - 5th" card
```

It checks every stock file, patches `metainfo2.txt`, `ifs-root` and `efs-system`, and checks every file of the card
it writes. "not the stock HNav_EU_K0257_6_D1 update" means the folder is not the exact stock one: extract the rar
again and point at `0257_6 - 5th` itself.

## 4. SD card

Format the SD card FAT32 and copy the contents of `card` (`metainfo2.txt`, `MU9307`, `MU9308`) to its root, not the
`card` folder itself.

## 5. Flash

Keep the ignition on for the whole update, with a battery charger connected if you can.

1. Start the car and wait until the MMI has fully booted. Insert the SD card into slot 1.
2. Hold SETUP + RETURN to open the red engineering menu, then Update → SD1 → Standard. `ifs-root` and `efs-system`
   are selected.
3. Start download. The unit restarts into the update. If it shows "Unable to read Metainfo, Errorcode 0", press
   Retry.
4. The unit flashes and restarts by itself. Do not switch it off or remove the card meanwhile.
5. The summary shows every device updated, then the unit restarts into the MMI by itself. If a device failed, the
   summary stays: press Continue, then on "Start Diagnosis Tester: Main Unit/ Version Update" press Abort
   documentation.

Remove the SD card. The first time an Android phone is connected over USB it asks "Allow USB debugging?" once; allow
it.

## Updating to a newer release

Build the card from the new release (steps 2-4) and flash it the same way. Each release has its own version, so the
update offers it over the previous one.

## Back to stock

Copy the contents of the extracted `0257_6 - 5th` folder to an empty FAT32 SD card and flash it the same way. The
update offers a module whose version differs from the installed one, and the stock version 1076 differs from every
release.
