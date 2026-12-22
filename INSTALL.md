# Installing a release

How to get a [release](https://github.com/rtammekivi/mmi3g-endgame/releases) onto an Audi MMI 3G. Each release has
one zip per unit:

| Unit | Variant | Firmware it needs | Zip |
| --- | --- | --- | --- |
| 3G High | 9307, 9308 | HNav_EU_K0257_6_D1 | `HNav_endgame_<version>.zip` |
| 3G Basic | 9303, 9304 | BNav_EU_K0260_1_D1 | `BNav_endgame_<version>.zip` |

The unit shows its variant in the red engineering menu (hold SETUP + RETURN): Version → VersionMU, "HW version MU",
column Variant. The update refuses a zip for the other unit. The 3G Basic zip has only run in the emulator, never in
a car.

> [!WARNING]
> The update does not check which firmware the unit runs. Install a zip only over the firmware in its table row or
> over an earlier mmi3g-endgame release on that firmware. The red engineering menu shows the installed firmware as
> its train version. On any other firmware, K0257_5 included, flash the stock update first (see "Back to stock").

## What you need

- The car, with the MMI on the firmware in the table or an earlier mmi3g-endgame release on it.
- An SD card and a way to format it FAT32.

## 1. SD card

Download the zip for your unit from the release. Format the SD card FAT32 and extract the zip to its root. The SD
card of the 3G High then holds (the 3G Basic has `MU9303` and `MU9304` instead):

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
4. Select Update → SD1 → Standard. The release shows as `HNav_endgame_<version>` (or `BNav_endgame_<version>`), with
   `ifs-root` and `efs-system` selected.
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

3G High: download "B8 firmware package to 0257_6.rar" from the
[A5OC 3G High thread](https://www.a5oc.com/threads/mmi-3g-3gp-navigation-6-36-0-and-firmware-updates-currently-2023-europe.176144/)
and extract it (7-Zip, `unar`, `bsdtar -xf`). Copy the contents of its `0257_6 - 5th` folder (`metainfo2.txt`,
`MU9307` and `MU9308`) to an empty FAT32 SD card and flash it the same way.

3G Basic: download "8R0906961DP (BNav_EU_K0260_1_D1).zip" from the
[A5OC 3G Basic thread](https://www.a5oc.com/threads/mmi-3g-basic-navigation-5-35-2-and-firmware-updates-currently-2022-2023.113473/),
extract it and the rar inside, and copy `metainfo2.txt`, `MU9303` and `MU9304` to an empty FAT32 SD card.
Flash it the same way.

The update offers a module whose version differs from the installed one, and the stock versions differ from every
release.
