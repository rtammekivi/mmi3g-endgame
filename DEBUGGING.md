# Debugging

The logs live in RAM on the MMI and a restart wipes them, so fetch them before restarting the unit:

| Log | Contents |
|---|---|
| `sloginfo` | System log, including the `avrcp`, `a2dp` and adblink lines |
| `/fs/tmpfs/a2dp_dbg.txt` | PSS A2DP and AVRCP trace: connects, track changes, positions, media info fetches |
| `/fs/tmpfs/iom_dbg.txt` | io-media trace: Bluetooth reads, decoder, flushes and latency |
| `/tmp/psslog_0*.log` | The Bluetooth stack's own log (holds phonebook entries: keep it out of commits) |
| `/tmp/adblink.log` | adblink's USB and session log |

Two ways to get them:

- Through the phone: `tools/mmi.sh log` (or `mmi log` in Termux) saves sloginfo, pidin, the adblink log and the
  versions; `tools/mmi.sh pull <path>...` fetches the rest. See "Shell on the car through the phone" below.
- Log card, without a phone or PC: `make showScreen`, then `tools/log_card.sh <dir>` and copy `<dir>` to the root
  of an empty FAT32 SD card. On insert the MMI shows a blue "Copying" screen, then green "Copied" or red "Failed",
  and the card holds `logs/<n>/` with every log above and `slog.txt`. A card holding `copie_scr.sh` is never
  played as a media source.

## Shell on the car through the phone

The firmware starts `adblink` (`src/adblink`, details below), which drives an Android phone's adb over
the car's USB cable and gives the phone a shell on the MMI. The laptop reaches it through the phone.

Once per phone:

1. Turn on Developer options and USB debugging.
2. Install Termux (F-Droid) and run `termux-setup-storage` in it.
3. With the phone on the laptop's USB, `tools/mmi.sh adb` copies `tools/termux/mmi` and `tools/termux/install.sh` to
   the phone's `Download/mmi/`.
4. In Termux: `sh /sdcard/Download/mmi/install.sh` (installs `socat`, `netcat-openbsd`, `net-tools`, `curl` and `mmi`).
5. Plug the phone into the car's USB and tap Always allow on the "Allow USB debugging?" prompt for `mmi3g@adblink`.
   The key is `.cache/adbkey`; keep it, a new one asks again.

On the phone (Termux):

| Command | Does |
|---|---|
| `mmi shell` | Interactive `ksh` on the MMI, reconnects after drops |
| `mmi run '<cmd>'` | One command, output on the phone, exits with the command's status |
| `mmi log` | sloginfo, pidin, adblink log and versions into `Download/mmi/<time>/` |
| `mmi pull <path>...` | Files from the MMI into `Download/mmi/`, checksum verified |
| `mmi push <file>... <path>` | Files to the MMI (`<path>` ending in `/` for a directory), checksum verified |
| `mmi bench [MB] [dir]` | Transfer speed to `/dev/null`, to `<dir>` (default `/tmp`) and back |
| `mmi relay [<vpn-ip>]` | Shares the shell (2333), `sh` (2334) and transfers (2336) with the laptop; `mmi relay stop` ends it |
| `mmi update [<ip>[:port]]` | Installs the latest `mmi` from the laptop's `tools/mmi.sh serve` (port 8337); remembers the address |

To update `mmi` later, run `tools/mmi.sh serve` on the laptop and `mmi update` in Termux. If the phone can't reach
the laptop, plug it into the laptop's USB instead and repeat steps 3 and 4.

On the laptop, with `mmi relay` running on the phone: `tools/mmi.sh shell|run|log|pull|push|bench|flash` (output in
`out/mmi/`). On the same Wi-Fi it finds the phone by itself; over a VPN set `MMI_HOST=<phone's tunnel address>`. The
laptop needs no adb, only TCP to the phone. `run`, `log`, `pull`, `push` and `bench` use adblink's transfer port
(2326): a push lands in `<path>.part`, is read back and renamed only when its length and `cksum` match. A read-only
mount fails the push with the error; remount it first (`mmi run 'mount -uw /mnt/sdcard10t12'`). Without a link
`mmi run` reports a truncated reply; `/tmp/adblink.log` on the MMI says why.

## Testing a binary without flashing

A rebuilt binary runs from RAM until the next reboot, which brings back the flashed one. Push it to `/fs/tmpfs`
(23 MB, shared with MME's databases; `/tmp` is `/dev/shmem`), stop the running copy and start the new one with the
arguments from `pidin -p <name> arg` or `etc/mmi3g-srv-starter.cfg`. Services marked `OnTerminate IGNORE_ALL` there
are not respawned. A background process started with `mmi run` needs its output and input redirected, or the call
waits for it. For aad: `touch /tmp/aad.hold; slay aad`, start the copy by hand; `rm /tmp/aad.hold; slay aad` returns to
the flashed one.

io-media-nvidia cannot be swapped this way: io-display connects to it once at boot, so after a restart video and the
reverse camera stay black and A2DP stays silent until a reboot. Test io-media changes on a card.

Files in `/etc` (`/mnt/efs-system/etc`, writable flash) can be replaced in place and take effect at the next reboot,
e.g. `/etc/NvDspCodecs.elf`; keep the original in `/mnt/efs-persist`.

Code that makes no OS calls can be checked on the laptop as the SH4 code the unit will run: compile it with the
component's own flags, link the objects with `ld-new -EL -m shlelf_nto -static -e _start`, a start stub that calls
the test and leaves through Linux's exit (`mov #1,r3; trapa #0x10`, result in `r4`) and stubs for the few libc
functions it uses, then run it with `nix shell nixpkgs#qemu-user -c qemu-sh4 <file>`; the exit status is the test's
result. `aad`'s mbedTLS objects were checked this way (AES-128-GCM and ChaCha20-Poly1305 against known sums).

## How the log card works

`proc_scriptlauncher` decodes `copie_scr.sh` from the root of an inserted card into `/HBpersistence/copie_scr.sh`
and runs `ksh` on it with the card's mount path. The file is XORed with the keystream of `script_rand`
(`src/proc_scriptlauncher/decoder.c`); `tools/copie_scr.py` encodes `tools/a2dp_logs.sh` that way. The script
remounts the card writable, shows the blue screen for 3 s (`showScreen -t 3`, in the background), copies the logs
into `logs/<n>/` (`done.txt` last) and shows green when `done.txt` and `slog.txt` are on the card, red when not. No
screen at all means the script did not run; blue and nothing after it means a command hung. It needs the HMI up.

- The unit's `mkdir -p` creates one level only, so the script makes `logs` and `logs/<n>` with one `mkdir` each.
- `etc/mme.conf` lists `metainfo2.txt` and `copie_scr.sh` as `nosync` (upgrade storage), so music on a log or
  update card stays greyed out.
- A card whose FAT is marked dirty needs a check first: `busctl call org.freedesktop.UDisks2
  /org/freedesktop/UDisks2/block_devices/mmcblk0p1 org.freedesktop.UDisks2.Filesystem Check 'a{sv}' 0` answers
  `b true` when clean; `Repair` with the same arguments clears the mark.
- `bin/showScreen` is the repo's build (`sdcard/showScreen`). On stop it shows the layer list `{16}` (the HMI layer
  alone) and then unregisters its own layer; on the map, camera or video screens their layer stays away until the
  next context switch.

## How adblink works

`efs-system/bin/adblink` (`src/adblink`) is an adb host on `libusbdi`. `PSSBSSProcess.sh` starts it at boot with
`devc-pty` and restarts it 5 s after it exits; it exits when `/dev/io-usb/io-usb` stops answering (io-usb
restarted). It takes any USB device with an `ff/42/01` interface (a phone with USB debugging on) and signs the
phone's token with `etc/adbkey`; a phone that doesn't know the key gets `etc/adbkey.pub` for the "Allow USB
debugging?" prompt. Then it asks adbd for reverse forwards: the phone's `localhost:2323` is `ksh -i` on a pty, `2324`
`ksh` on pipes, `2325` the unit's telnetd and `2326` the transfer service. Its log is `/tmp/adblink.log`.

The transfer service reads one request line and needs no shell on the MMI:

| Request | Reply |
|---|---|
| `push <size> <cksum> <octal mode> <path>`, then `<size>` bytes | `ok <cksum> <size>` or `error <cksum> <size> <reason>` |
| `pull <path>` | the file, then `\nadblink-end <errno> <cksum> <size> <message>\n` |
| `exec <command>` | output of `ksh -c` (stdin `/dev/null`, stderr merged), then `\nadblink-end <status> <cksum> <size>\n` |

`<cksum>` is POSIX `cksum`'s CRC. A push to a regular file writes `<path>.part` in 1 MB writes, fsyncs it, reads it
back and renames it only when length and CRC match; where rename fails (`/tmp` is `/dev/shmem`) it copies the file
over instead. A push to a device (`/dev/null`) writes straight through. The SD card driver runs with `delwri=0`, so
every `write()` reaches the card with its FAT and directory updates: pushes in 5 KB writes ran at 75-90 KB/s, in 1 MB
writes at 880 KB/s. The client keeps
its side open until adblink closes the stream (no `nc -N`: socat turns a half-close into a full close).

- Streams: each has its own thread on non-blocking descriptors, so a service that stops reading stalls only its
  own stream. A phone WRTE is acknowledged at once while the stream holds at most one packet more than maxdata;
  adblink offers 256 KB maxdata. A phone CLSE first writes what is queued, then ends the service's input and waits
  up to 60 s before killing it. Each closed stream logs bytes, WRTEs and the rate.
- USB: inserts are recorded per device with a generation count, so an insert during teardown or the 2 s retry pause
  is not lost. An attach is tried 3 times per insert, and CNXN is resent when the phone is silent for 5 s.
