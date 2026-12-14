# Navigation maps off

A switch that keeps the stock navigation's map database from starting. The navigation application, `ndr` and
`vdev-flexgps` keep running.

## Switch

| File | Change |
|---|---|
| `NavMaps.esd` → `engdefs/NavMaps.esd` | green menu screen "NavMaps" under Nav: "Maps on" / "Maps off" |
| `navmaps_on.sh`, `navmaps_off.sh` → `scripts/` | clear or set `/HBpersistence/navmaps_off`; takes effect on the next restart |
| `vdev-logvolmgr.sh` → ifs-root `/usr/bin/vdev-logvolmgr` | with the flag set: appends `skipped: <args>` to `/tmp/navmaps.log` and exits; otherwise execs the stock binary |
| stock `vdev-logvolmgr` → efs-system `bin/vdev-logvolmgr` | the real map database manager |

The ifs-root image can only replace files, so the wrapper takes the binary's path and the binary moves to
efs-system. Replacing an executable with a script makes mkifs lay out the in-place executables differently: about 50
other ifs-root executables then differ from stock, in their physical load address only.

## What it skips

`vdev-logvolmgr` mounts the map database from the HDD (`/mnt/nav/db`) as `/mnt/lvm` and serves `/dev/lvm`
(`acios_db.ini`, the descrambled packages, the SDS and MAPSTYLES packages). Two paths start it:

- the starter (process 91 in `mmi3g-srv-starter.cfg`, package MV2_APP), once MMI3GApplication creates
  `/tmp/startLVM` (`CPNavDBChecker::initLVM`);
- MMI3GApplication itself: when `/mnt/lvm` is still missing after its init timer, `CPNavDBChecker::initLvm`
  spawns `/usr/bin/vdev-logvolmgr` directly.

The wrapper sits at that path, so it covers both paths.

Nothing else of the navigation can be skipped from outside:

- The engine (SPHNavigation, SPHMapViewer) runs inside MMI3GApplication and is started by the Java navigation app
  over DSI. The starter's NAVI package is empty.
- Android Auto needs the Java navigation app. NAV switches to it before `AndroidAutoLink` shows Android Auto over it,
  and the cluster turn arrows go through its `ClusterService` external guidance (`DSIResponseContainer.isRgActive`).
- `ndr` and `vdev-flexgps` stay: `aad` takes the car GPS from `/dev/flexgps`. `ndr` runs with `-e=lvm` and finds
  no `/dev/lvm` with the maps off.

Lost with the maps off: map, route guidance and destination entry of the stock navigation, and the SDS packages
the LVM serves (spoken addresses).

## Expected savings

From the 2026-12-12 logs (`checkFreeMem` writes `MEM: <free> KB, CPU: <load> %` to the slog every 5 s):

- Boot is not affected. The starter starts `vdev-logvolmgr` 2:09-2:12 after power-on in every log, while the first
  screen comes at 20 s and the startup load ends at about 1:30 (100 % CPU from 0:35, back to 20 % at 1:31).
- From 2:09 the CPU load goes from about 20 % to 30-39 % (55 % at 2:56, where the log ends) and free RAM drops from
  45.1 to 42.2 MB. The HDD reads for the map packages stop as well. How much of that is the LVM and how much is the
  navigation loading maps through it is not separated yet.

## Measuring in the car

With the maps on, then off, from the same start (door open, no key, logs fetched after 4 minutes):

- slog: `Child process '/usr/bin/vdev-logvolmgr' started` (the wrapper; it shows with the maps off too) and the
  `MEM:`/`CPU:` lines from 2:00 to 4:00; the `BENCHMARK: ... [Startup]` lines for the HMI's own timings.
- `/tmp/navmaps.log`: one line per skipped start. More than two means MMI3GApplication keeps retrying.
- `pidin -p vdev-logvolmgr mem` and `hogs -i 10` with the maps on, for the process's own memory and CPU.

## To check in the car

- NAV with the maps off: the stock navigation's screen with no database, and Android Auto over it.
- Android Auto's turn arrows in the cluster while the stock navigation has no database.
- `ndr` keeps serving a position without `/dev/lvm` (slog `ndr: new GPS fix`).
- No error popups at boot and no `vdev-logvolmgr` respawn loop (`/tmp/navmaps.log`).
