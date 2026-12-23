# Flashing a build to the car

How a card built here gets onto the 3G High (K0257). Installing a release is in `INSTALL.md`.

## Card

- `make fw hnav` packs the card into `out/build-hnav/fw/card`: `metainfo2.txt`, `MU9307`, `MU9308` (65 MB). It replaces
  `ifs-root` and `efs-system` only.
- The update offers a module whose version is higher than the installed one. The card's metainfo sets
  `checkUpdate` in the `ifs-root` and `efs-system` sections, which selects those two whatever version is installed,
  the same one included. The sections of the first unit (MU9307, MU9303) are links to the second's, and the update
  follows them.
- `make restore hnav` writes `out/build-hnav/HNav_EU_K0257_6_D1_restore.zip` and `make restore bnav`
  `out/build-bnav/BNav_EU_K0260_1_D1_restore.zip`: the stock update with `checkIfNotEqual`, which
  selects every module whose version differs from the installed one, to go back to stock. They are published once, as
  the `stock` release.
- `make release hnav` writes `out/build-hnav/HNav_endgame_<version>.zip` and `make release bnav`
  `out/build-bnav/BNav_endgame_<version>.zip`: the whole card, to be extracted to the SD card's root. The same
  name is the release the update menu shows. It refuses a dirty or unknown build in `etc/endgame.txt`; a copy
  without `.git` (devbox) sets the commit with `ENDGAME_BUILD=<commit>`.
  `tools/publish.sh` tags `v<version>` on the pushed `main` and publishes them as a GitHub
  release, with the version's `CHANGELOG.md` section and the firmware warning as its description.
- Nothing on the card can refuse an installed firmware: metainfo has no version prerequisite, and the SWDL runs a
  device's `scriptPre` only until it ends or its `scriptPreMaxTime` runs out (`CASWDLScriptManager`), whatever it
  returns, then flashes. Only the variant (MU9307/MU9308, MU9303/MU9304) is checked.
- Start from an empty FAT32 SD card. Copy the contents of the card directory to its root and compare every file
  afterwards.

## Update

1. Card into SD slot 1, MMI fully booted.
2. Red engineering menu (hold SETUP + RETURN) → Update → SD1 → Standard. The main unit's `ifs-root` and
   `efs-system` are pre-selected.
3. Start download. The unit restarts into the update.
4. "Unable to read Metainfo, Errorcode 0" (the SD card is not mounted yet) is retried up to 15 times, 2 s
   apart, without a popup. With no card inserted each failed read takes about 20-25 s, so the stock popup comes
   only after several minutes.
5. The unit flashes and restarts by itself.
6. Device summary: with every device updated and none failed it shows for 8 s, then Continue and Abort documentation
   run by themselves and the unit restarts into the normal MMI. A failed device keeps the summary on screen: Continue,
   then "Start Diagnosis Tester: Main Unit/ Version Update": Abort documentation.
7. Over serial: `cat /etc/version/ifs-root-version.txt` shows the card's version.

Steps 4 and 6 run in the HMI of the firmware doing them: step 4 in the installed one, step 6 in the card's. Flashing
from stock or an older build, step 4 still needs Retry once.

The customer update (without the red menu) needs an `AudiUpdate.txt` and is not used.

## Over the phone relay

For quick iterations, `tools/mmi.sh flash [--no-reboot] [fw dir]` (default `out/build-hnav/fw`, after `make fw hnav`) updates
the running unit through the phone relay (`DEBUGGING.md`), with no card and one restart:

1. ifs-root, when its `cksum` differs from `/mnt/persistence/endgame/ifs-root.cksum`: the image goes to the HDD
   (`/mnt/persistence/endgame`), `tools/mmi_flash.ksh` runs there in the background and writes it with
   `flashit -p /dev/fs0 -a 0x780000 -d` (erase, write, verify; up to 3 tries), and writes the marker on success. The
   unit runs ifs-root from RAM, so writing it does not disturb the running system. A failed flash restarts nothing.
2. efs-system: `mount -uw`, then every file of `efs.build` whose `cksum` differs from the unit's is pushed (a
   checked push, renamed into place). A changed `mme/db/mme_data.sql` sets `/HBpersistence/rm_qdb_backup_flag`,
   as `delMmeBackups` does.
3. `shutdown` restarts the unit (the three-key restart if it hangs).

It does not erase files a build no longer has, run the pre/post scripts or record the update in the SWDL history.
Keep the ignition on while ifs-root is written. IPL, FPGA, ifs-emg and efs-persist are never written, so the
emergency update stays available.

Back to stock: the card from `make restore hnav`, same menu (2002 to 1076 and, on the 3G Basic, 2002 to 1079 tested in the emulator).

## What the flash resets

| Reset | Kept |
|---|---|
| everything in ifs-root | `/HBpersistence` |
| `/mnt/efs-system`: `lsd.sh`, `mme_data.sql`, `mmelauncher.cfg`, `DefaultScope.hbtc`, `etc/` | `/mnt/efs-persist` |
| the MME database backup (`delMmeBackups = "true"`): slots come fresh from `mme_data.sql`, MME rebuilds its library | `/mnt/persistence` (HDD) |
| | ifs-emg, so the emergency update stays available |

Files left in the kept places survive the flash; a binary that reads a hook or override from there picks it up again.

## If it does not boot

- **Broken ifs-root** (boot loop with only the disk spinning up and down; IPL `scan` prints `DATA CHECKSUM ERROR`
  under the IFS at 0x80780000). The emergency IFS does not update by itself: it checks the application FPGA, prints
  "Emergency application will do nothing!" and shuts down after about a minute. Write ifs-root from its shell
  (2026-12-19, card 3d3a after a relay flash was cut off; serial over a phone with a USB-TTL adapter and a
  serial-to-TCP bridge app works as well as a laptop):
  1. A card on SD slot 1 with the image in `MU9308/ifs-root/41/default/ifs-root.ifs` (the card from `make fw hnav`).
  2. Short MMI RxD (top pin 5) to GND and restart with SETUP + control knob + top-right soft key; IPL stops at `=>`.
     Remove the short and connect the adapter.
  3. `boot 1c0000` starts the emergency IFS; "Emergency shell started" and a `#` prompt follow. Start `ksh`, then
     `echo dummy > /HBpersistence/DeveloperMode` before the shutdown comes.
  4. `/usr/bin/flashit -p /dev/fs0 -a 0x780000 -d -f /mnt/sdcard10t12/MU9308/ifs-root/41/default/ifs-root.ifs`
     (erase, program, verify; about 10 min). The emergency IFS has no `cksum`, `head`, `shutdown` or qnx6 driver, so
     the image staged on the HDD is out of reach.
  5. `rm /HBpersistence/DeveloperMode`, then restart with the three keys and no short.
- **Emergency update:** the same three keys restart a running MMI.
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
