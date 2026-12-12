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

`A2DP.md` has the details.

## Build

Setup is in `SOURCE.md` (Nix and the stock K0257_6 update in the Nix store). Then:

```sh
nix develop
make fw                # the card in out/build/fw/card: metainfo2.txt, MU9307, MU9308
```

- `version.txt` sets the `ifs-root` and `efs-system` versions. The car only offers a module whose version differs
  from the installed one, so bump it for every card you flash.
- The first build makes the adb key in `.cache/adbkey` (`tools/adbkey.py`) and puts it into efs-system. Keep it and
  build cards where it is: a card with another key makes the phone ask "Allow USB debugging?" again.
- A changed function in a binary that is still partly in asm only takes effect when its object is listed in
  `layout/<binary>.pinned` and the stock function gets a `#: patch FUN_<addr>` line there (`WHOLE-BINARY.md`
  section 9).

## Debugging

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
  versions; `tools/mmi.sh pull <path>...` fetches the rest. See the next section.
- Log card, without a phone or PC: `make showScreen`, then `tools/log_card.sh <dir>` and copy `<dir>` to the root
  of an empty FAT32 SD card. On insert the MMI shows a blue "Copying" screen, then green "Copied" or red "Failed",
  and the card holds `logs/<n>/` with every log above and `slog.txt`. A card holding `copie_scr.sh` is never
  played as a media source.

## Shell on the car through the phone

The firmware starts `adblink` (`src/adblink`, details in `A2DP.md`), which drives an Android phone's adb over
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

On the laptop, with `mmi relay` running on the phone: `tools/mmi.sh shell|run|log|pull|push|bench` (output in
`out/mmi/`). On the same Wi-Fi it finds the phone by itself; over a VPN set `MMI_HOST=<phone's tunnel address>`. The
laptop needs no adb, only TCP to the phone. `run`, `log`, `pull`, `push` and `bench` use adblink's transfer port
(2326): a push lands in `<path>.part`, is read back and renamed only when its length and `cksum` match. A read-only
mount fails the push with the error; remount it first (`mmi run 'mount -uw /mnt/sdcard10t12'`). Without a link
`mmi run` reports a truncated reply; `/tmp/adblink.log` on the MMI says why.
