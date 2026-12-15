# Flashing a build to the car

How a card built here gets onto the 3G High (K0257).

## Card

- `make fw` packs the card into `out/build/fw/card`: `metainfo2.txt`, `MU9307`, `MU9308` (65 MB). It replaces
  `ifs-root` and `efs-system` only.
- The update only offers a module whose version differs from the installed one, so `version.txt` gets a new
  `ifs-root`/`efs-system` number for every card.
- Start from an empty FAT32 SD card. Copy the contents of the card directory to its root and compare every file
  afterwards.

## Update

1. Card into SD slot 1, MMI fully booted.
2. Red engineering menu (hold SETUP + RETURN) → Update → SD1 → Standard. The main unit's `ifs-root` and
   `efs-system` are pre-selected.
3. Start download. The unit restarts into the update.
4. "Unable to read Metainfo, Errorcode 0" (the SD card is not mounted yet) is retried every 2 s, up to 15 times,
   without a popup.
5. The unit flashes and restarts by itself.
6. Device summary: with every device updated and none failed it shows for 8 s, then Continue and Abort documentation
   run by themselves and the unit restarts into the normal MMI. A failed device keeps the summary on screen: Continue,
   then "Start Diagnosis Tester: Main Unit/ Version Update": Abort documentation.
7. Over serial: `cat /etc/version/ifs-root-version.txt` shows the card's version.

Steps 4 and 6 run in the HMI of the firmware doing them: step 4 in the installed one, step 6 in the card's. Flashing
from stock or an older build, step 4 still needs Retry once.

The customer update (without the red menu) needs an `AudiUpdate.txt` and is not used.

Back to stock: the stock K0257_6 card with a version that differs from the installed one, same menu.

## What the flash resets

| Reset | Kept |
|---|---|
| everything in ifs-root | `/HBpersistence` |
| `/mnt/efs-system`: `lsd.sh`, `mme_data.sql`, `mmelauncher.cfg`, `DefaultScope.hbtc`, `etc/` | `/mnt/efs-persist` |
| the MME database backup (`delMmeBackups = "true"`): slots come fresh from `mme_data.sql`, MME rebuilds its library | `/mnt/persistence` (HDD) |
| | ifs-emg, so the emergency update stays available |

Files left in the kept places survive the flash; a binary that reads a hook or override from there picks it up again.

## If it does not boot

- **Emergency update:** hold SETUP + control knob + top-right soft key until the emergency screen, then flash the
  stock K0257_6 root update from SD slot 1. The same three keys restart a running MMI.
- **Serial console:** ser1 gives a root shell in the normal boot, a few minutes after power-up. The default shell has
  no `;` or `$?`; start `ksh` first.
  - Pins: MMI RxD = top pin 5, TxD = bottom pin 5, GND = bottom pin 10. 3.3 V TTL, 115200 8N1.
  - If the adapter is unplugged while the MMI powers up, it stops in IPL (`=>`): `boot 780000`.
  - Interactive: `picocom -b 115200 /dev/ttyUSB0`. Scripted, without a terminal (user in `dialout`):

    ```sh
    stty -F /dev/ttyUSB0 115200 cs8 -cstopb -parenb raw -echo
    cat /dev/ttyUSB0 >> serial.log &
    printf 'ksh\r' > /dev/ttyUSB0
    printf 'cat /etc/version/ifs-root-version.txt\r' > /dev/ttyUSB0
    ```

    Output collects in `serial.log`. Only one program may read the port at a time.
  - Never send Ctrl-C: the console shares its process group with the boot services, and SIGINT stops multicored,
    dev-nvram and the HMI's IPC until the next restart.
  - A restart drops the console back to the default shell: start `ksh` again after every boot.
- SD card scripts need a running HMI (`proc_scriptlauncher` and `devb-sdc` start on its request), so they are no
  undo for a build that hangs before the HMI is up.
- `/tmp` is `/dev/shmem` and has no directories; stage files in `/fs/tmpfs`.
