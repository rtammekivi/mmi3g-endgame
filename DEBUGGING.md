# Debugging

The logs live in RAM on the MMI and a restart wipes them, so fetch them before restarting the unit:

| Log | Contents |
|---|---|
| `sloginfo` | System log, including the `avrcp`, `a2dp` and adblink lines |
| `/fs/tmpfs/a2dp_dbg.txt` | PSS A2DP and AVRCP trace: connects, track changes, positions, media info fetches |
| `/fs/tmpfs/iom_dbg.txt` | io-media trace: Bluetooth reads, decoder, flushes and latency |
| `/tmp/psslog_0*.log` | The Bluetooth stack's own log (holds phonebook entries: keep it out of commits) |
| `/tmp/adblink.log` | adblink's USB and session log; copied line by line to `aalog/adblink.log` on a writable SD card (`research/ANDROID-AUTO.md`, adblink's log on the card) |

Three of them are off unless a switch file exists; each is read once when its process starts, so create the file
and restart the unit:

| Switch | Turns on |
|---|---|
| `/HBpersistence/a2dp_dbg` | `/fs/tmpfs/a2dp_dbg.txt` |
| `/HBpersistence/iom_dbg` | `/fs/tmpfs/iom_dbg.txt` |
| `/HBpersistence/pss_monitor` | `/tmp/psslog_0*.log`: the stack starts with `pss_mon.cfg` or `pss_aac_mon.cfg` (GCF monitoring costs performance) |
| `/HBpersistence/hmi_trace` | the HMI's media, Bluetooth and tone channels in `sloginfo` (`[MC audio stream]` and the like) |
| `/HBpersistence/mostlog` | `/tmp/mostlog.log`: every MOST message MMI3GApplication's devices receive, and requests from `/tmp/mostlog.req` (below) |

`touch /HBpersistence/a2dp_dbg /HBpersistence/iom_dbg /HBpersistence/pss_monitor /HBpersistence/hmi_trace` before a
test session, `rm` them after it.

Two ways to get them:

- Through the phone: `tools/mmi.sh log` (or `mmi log` in Termux) saves sloginfo, pidin, the adblink log and the
  versions; `tools/mmi.sh pull <path>...` fetches the rest. See "Shell on the car through the phone" below.
- Log card, without a phone or PC: `make showScreen`, then `tools/log_card.sh <dir>` and copy `<dir>` to the root
  of an empty FAT32 SD card. On insert the MMI shows a blue "Copying" screen, then green "Copied" or red "Failed",
  and the card holds `logs/<n>/` with every log above and `slog.txt`. A card holding `copie_scr.sh` is never
  played as a media source.

## MOST log

`MMI3GApplication` on `main` logs every MOST message that reaches one of its devices (`CHBLogDevBase`, 33 classes:
the car's CDEF FBlocks, cluster, amplifier, tuners, phone...) before the stock code handles it, including function
IDs it has no object for and would drop (`src/MMI3GApplication/car/mostLog.cc`). It is in the flashed binary.

- Switch: `/HBpersistence/mostlog`, read once at the first message after a restart. Empty logs every FBlock; hex
  FBlock IDs in it (`echo 'f0 a1' > /HBpersistence/mostlog`) log only those. The log starts empty at each restart and
  stops at 4 MB or when deleted.
- `<sec.ms> dev <ptr> vt=<vtable> fblock=.. inst=.. funcs=N: <IDs>` once per device at its first message: the
  function IDs the MMI knows on that FBlock. `<sec.ms> rx fblock=.. inst=.. fid=... op=. kind=a/b hdr=<12 header
  bytes> len=N data=<up to 256 bytes>`: op `c` status, `f` error, `9` result.
- Requests: lines `<fblock> <function ID> <op type> [payload]`, all hex, in `/tmp/mostlog.req`. Within a second of
  the next received message the file is read, deleted and each line sent through a device seen on that FBlock (its
  first function object, ID swapped for the call). `echo 'f0 000 1' > /tmp/mostlog.req` asks for the FBlock's
  function list (FktIDs, Get); `echo 'f0 0a3 1' > /tmp/mostlog.req` reads one property. The `tx` line logs the result.
- Fetch with `tools/mmi.sh pull /tmp/mostlog.log` (the log card copies it too) and read it with
  `tools/mostlog.py <log> [-f <fblock>]...`: each status whose payload changed, with the changed byte positions,
  and a count per function; `!` marks IDs the MMI has no object for.
- Marks: `tools/mmi.sh mark driver door open` appends `mark <text>` to the log at that moment; the analyser prints
  it as `==== <text>` between the messages before and after it.
- Probing: `tools/mostlog.py -p <log>` prints the next requests, a function list Get for each FBlock without one
  in the log, then a Get for every listed function ID that never arrived. Push them as `/tmp/mostlog.req`, pull the
  log again and repeat until it prints nothing. All requests are Gets, so nothing in the car changes.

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
   The prompt shows the unit's own key (`/HBpersistence/adbkey`); see "The key adblink logs in with".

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

A whole IFS boots on the laptop in `emu/run.sh`, a QEMU machine for the unit, to the boot script's shell on the
console. What it models and what is still missing is in `research/EMULATOR.md`.

### adblink from RAM

adblink is the way in, so a new one is tried from RAM before a card carries it. `tools/adblink-ram.sh` runs on the
unit: it reads adblink's process id and its parent from `pidin -p adblink -F "%a %e"` (the parent is the `ksh` of the
start loop in `PSSBSSProcess.sh`; `pidin family` shows the same tree), checks that the parent is a shell, kills the
loop's shell and then adblink, and starts the copy with the loop's arguments, environment and log. When the copy
exits for any reason the script runs the flashed adblink in the same loop as the start script, so only a copy that
hangs costs the link, and a restart of the unit brings back the flashed one in every case.

```sh
tools/mmi.sh push out/build/fw/adblink-ram /fs/tmpfs/adblink
tools/mmi.sh push tools/adblink-ram.sh /tmp/adblink-ram.sh
tools/mmi.sh run 'sh /tmp/adblink-ram.sh /fs/tmpfs/adblink > /dev/null 2>&1 < /dev/null &'
```

Arguments after the path are added to the copy's (`sh /tmp/adblink-ram.sh /fs/tmpfs/adblink -a`); the flashed
adblink the script falls back to runs without them. The link drops for a few seconds and comes back on the copy. Check with `tools/mmi.sh run 'pidin -p adblink arg;
cat /tmp/adblink-ram.log; tail -20 /tmp/adblink.log'`: the running adblink is `/fs/tmpfs/adblink`,
`adblink-ram.log` has `adblink is process <pid>, started by <loop pid>`, and `adblink.log` has `adblink-ram: start
loop <pid> and adblink <pid> stopped, starting /fs/tmpfs/adblink <arguments>` followed by the copy's own start lines. The script
changes nothing when it finds no adblink or the parent is not a shell (`adblink-ram.log` says which).

What to look for in `/tmp/adblink.log` with the adblink after card 08045d807a:

- Unplug the phone: `usb remove`, `session ended`, `idle: waiting for a USB device` once and nothing after it (the
  loop sleeps until io-usb reports a device). Plug it in: `usb insert ...`, `woken for devno <n> gen <n>`, `session
  start`, and the link is back within the time it took before.
- `pidin -p adblink` while idle: the main thread is in `CONDVAR`, with no thread waking five times a second
  (`pidin -p adblink -F "%a %b %J %B"` twice a few seconds apart shows the same state).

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
restarted). Its main thread sleeps until io-usb reports a device or the key process ends; every 5 s without a
session it checks that io-usb still answers (`libusbdi` owns the process's server-death pulse, so there is no event
for that). It takes any USB device with an `ff/42/01` interface (a phone with USB debugging on) and signs the
phone's token with its keys; a phone that knows neither gets a public key for the "Allow USB debugging?" prompt
("The key adblink logs in with" below). Then it asks adbd for reverse forwards: the phone's `localhost:2323` is
`ksh -i` on a pty, `2324` `ksh` on pipes, `2325` the unit's telnetd and `2326` the transfer service. Its log is
`/tmp/adblink.log`.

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
- Interface: adblink holds the adb interface only. When io-usb reported the device as another interface (`devno <n>
  was reported as interface <n> class ..., attaching its adb interface <n> instead`), it detaches and attaches again
  as the adb interface, so another driver can attach the rest of the phone (`research/ANDROID-AUTO.md`, route 2).
- `-a`: before the adb session adblink switches a phone to accessory mode (AOA requests 51, 52, 53 with the strings
  in `src/adblink/aoa.h`, which `aad` shares). The phone leaves and comes back as `18d1:2d01`; adblink then logs in
  on its adb interface. A phone that does not answer request 51, or is still there 5 s after request 53, gets the
  adb session as it is (`aoa: ... adb only`). Within a minute of a switch whose accessory session did not last 30 s
  the phone is not switched again, and none while `/tmp/adblink.noaoa` exists, so a phone that keeps coming back as
  a non-accessory keeps its adb session while a replug after a normal session switches at once. `PSSBSSProcess.sh`
  starts adblink with `-a`.
- Session end: every stream, also one still `opening` (OPEN sent, no OKAY yet), is marked dead and woken; its
  thread shuts the service's socket down (the forward's client, `aad`, reads EOF), logs `stream <n> (<dest>)
  closed` and is waited for; then `usb: <n> transfers`, `session ended`. The session's mutexes and condition
  variable are destroyed with it. On QNX the kernel keeps a sync object per address until
  `pthread_*_destroy`; an init on such an address returns `EBUSY` and leaves a zeroed object whose
  `pthread_cond_wait` returns at once without releasing the lock. `adb_new` fails when an init fails and keeps
  that memory, and `adb_free` keeps the state when a destroy fails, so `calloc` never hands such an address to
  the next session. Symptom and evidence: `research/ANDROID-AUTO.md`, the card 1040 unplug freeze.

### The key adblink logs in with

adblink logs in with one RSA-2048 key, the unit's own `/HBpersistence/adbkey` (`-d`), made on the unit once by
`adblink -g`: a 768-byte file of n, d and R^2 mod n (little-endian); the public key adbd wants is derived from it.
The card carries no key.

- Login: adbd sends a token; adblink signs it with the key. adbd answers a signature it does not know with a new
  token, and the phone gets the public key and shows the "Allow USB debugging?" prompt for `mmi3g@adblink`; tap
  Always allow once per phone. Until the key exists adblink leaves phones alone and looks for it every 5 s.
- Making the device key: when adblink starts and `/HBpersistence/adbkey` is missing or not a key, it starts itself
  as `adblink -g /HBpersistence/adbkey`, a separate process at priority 5, so the search uses idle time only and a
  fault in it cannot take adblink down. It draws 1024-bit primes (top two bits set, not 1 mod 65537; trial division
  by the primes below 2000, then 8 Miller-Rabin rounds with random bases), takes d = 65537^-1 mod (p-1)(q-1), signs
  and verifies a random token with the result, and writes `adbkey.pub` and then `adbkey`, each as `.tmp`, fsync and
  rename. A key that appeared in the meantime is kept. The running adblink picks the key up at its next session.
- Random numbers: the unit runs no `random` server (none in the car's process list), so `/dev/random` and
  `/dev/urandom` are read when they exist but not counted on. The pool is SHA-256 over the `DCMD_PROC_TIDSTATUS`
  record of every thread in the system (run times in nanoseconds, start times, stack and program counters), the
  clock and `ClockCycles()` at 512 timer wake-ups 1 ms apart, the pids, and again clock and cycle counter at every
  draw; drawing is hash of pool and counter, after which the pool is hashed on. The log line `keygen: random numbers
  from ...` says how much each source gave.
- `tools/aa-host.sh test` runs `key_test`: it makes a key, checks signature and public key, and plays a phone
  against the login code (no key, key known, unknown, unknown and allowed).

On the unit (`/tmp/adblink.log`): `key /HBpersistence/adbkey loaded`, `auth: signing with /HBpersistence/adbkey`,
`auth: the phone knows the device key /HBpersistence/adbkey`. A unit without the key first logs `keygen: no key in
/HBpersistence/adbkey, process <pid> makes one`, then `keygen: key made in <s> s, <ms> ms of CPU: ...` (about 10 s of
CPU, longer on the clock right after power on) and `keygen: /HBpersistence/adbkey and /HBpersistence/adbkey.pub
written`; the phone then asks once.
