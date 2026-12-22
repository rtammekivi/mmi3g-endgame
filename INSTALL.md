# Installing a release

How to get a [release](https://github.com/rtammekivi/mmi3g-endgame/releases) onto an Audi MMI 3G High with the
HNav_EU_K0257_6_D1 update (A4 B8, A5, Q5; head units 8R0 906 961).

## What you need

- The car, with the MMI on exactly HNav_EU_K0257_6_D1. On any other version, K0257_5 included, flash the stock
  K0257_6 update first (see "Back to stock").
- An SD card and a way to format it FAT32.

## 1. SD card

Download `mmi3g-endgame-<version>.zip` from the release. Format the SD card FAT32 and extract the zip to its root.
The SD card then holds:

```
metainfo2.txt
MU9307/
    postUpdateScript
    preUpdateScript
MU9308/
    efs-system/41/default/efs-system.efs
    fpga/41/default/SystemFPGA.hbbin
    fpga-emg/41/default/SystemFPGA.hbbin
    ifs-emg/41/default/ifs-emg.ifs
    ifs-root/41/default/ifs-root.ifs
    postUpdateScript
    preUpdateScript
    tools/
        EIH
        run_EIH_always
        sqlite.xml
```

## 2. Flash

Keep the ignition on for the whole update, with a battery charger connected if you can.

1. Start the car and wait until the MMI has fully booted.
2. Insert the SD card into slot 1.
3. Hold SETUP + RETURN to open the red engineering menu.
4. Select Update → SD1 → Standard. `ifs-root` and `efs-system` are selected.
5. Select Start download. The unit restarts into the update.
6. If it shows "Unable to read Metainfo, Errorcode 0", press Retry.
7. Wait while the unit flashes and restarts by itself. Do not switch it off or remove the card.
8. The summary shows every device updated. If it stays on screen, press Continue.
9. On "Start Diagnosis Tester: Main Unit/ Version Update", press Abort documentation. The unit restarts into the MMI.
10. Remove the SD card.

## Updating to a newer release

Extract the new release to an empty FAT32 SD card and flash it the same way. Each release has its own version, so the
update offers it over the previous one.

## Back to stock

Download "B8 firmware package to 0257_6.rar" from the
[A5OC firmware thread](https://www.a5oc.com/threads/mmi-3g-3gp-navigation-6-36-0-and-firmware-updates-currently-2023-europe.176144/)
and extract it (7-Zip, `unar`, `bsdtar -xf`). Copy the contents of its `0257_6 - 5th` folder (`metainfo2.txt`,
`MU9307` and `MU9308`) to an empty FAT32 SD card and flash it the same way. The update offers a module whose
version differs from the installed one, and the stock version 1076 differs from every release.
