# Instrument cluster display

What the MMI can put on the cluster's centre display (K0257, B8), and how. "Firmware" marks what the K0257 files
show, "external" what comes from other people's work, "guess" the rest. Nothing here has been tried on the car
except where a car log is named.

## Answer

No pixels. The MMI sends text into fixed cells and a maneuver descriptor (symbol code, direction, junction arms);
the cluster draws both from its own font and its own arrow set. No function of the interface carries a bitmap, and
the cluster has no video input from the MMI. Closest to an image: any text in the cells (with the font's
private-use symbols), and a junction pictogram made of arms in 16 directions.

## Path

| Step | What | Evidence |
|---|---|---|
| HMI widgets | combi screens (`CombiScreenFactory`, 1900xx) write `CombiElementBank` elements; `CombiSMM` picks the screen | `src/lsd/de/audi/tghu/combi`, `hmi/view/combi`; `ANDROID-AUTO.md` |
| `CombiDriver` | every 50 ms sends dirty elements of the status, list or navi frame, then `showFrame` | `combi/app/CombiDriver.java` |
| `DSIDataDisplay` | 14 requests, all text, numbers or the maneuver `short[]` | `src/lsd-harman/org/dsi/ifc/datadisplay/DSIDataDisplay.java` |
| `CDataDisplayPresCtrl` | native, "MMI3G-1.18"; queues orders, flow control, init | `src/MMI3GApplication/datadisplay`, `MMI3GApplication.md` "Cluster display" |
| MOST FBlock DataDisplay | HB FBlock key 0x00dd (`FUN_09203f86`); function IDs 0x300 + DDP opcode | firmware; external: FBlock 0x90 instance 1 |
| DDP 1.0 on TP2.0 | CAN 0x490 to the cluster, 0x491 back, 500 kbit/s | external only; firmware has the error text "no TP2.0" |

Who turns the MOST FBlock into TP2.0 (the unit's own IOC or the gateway) is not known. The external header names
the gateway without evidence.

## What the interface carries (firmware)

- Frames: 1 status line, 2 list, 3 route guidance. One is active; show and hide are answered by the cluster.
- Text cells: 1 status line complete, 3 status line centre, 4 phone bars, 5 or 14 title, 6-9 list lines 1-4 (each
  with a highlight flag), 10 street, 11 distance to maneuver, 12 distance to destination, 13 ETA. Every request is
  trimmed to 45 characters (`ddTrimString`); code points 0..0x233 go through a table, anything above ends the text.
- Symbols: private-use characters of the cluster font (U+E000...; `CombiSign` names 38, `CombiSignConverter` maps
  them per sign-set version).
- Cursor: list line 1-4, up and down arrows. Style 1-6 (telephone, radio, address book, car, navi, media) on the
  list frame; the navi style is never sent. Distance bar: one byte.
- Maneuver: `dc <len> <symbol> [direction] [arms...]`, at most 32 bytes after the header (`MMI3GApplication.md`,
  "RGI arrow": symbols 0-35, direction and arms in 22.5° steps). The cluster draws the arrow.
- Function IDs in the model: 0x300 power, 0x302 version, 0x330 frame request, 0x332 frame status, 0x336 active
  frame, 0x390, 0x394, 0x3da, 0x3dc, 0x3de, 0x3e0, 0x3e2, 0x3e4, 0x405 free elements. None takes pixel data.
- Version reply: manufacturer, software week and year, project, country, variant, language, interface version,
  frame version, bitmap version, colour depth (`CVersion`). Nothing in the HMI or the native code acts on bitmap
  version or colour depth. Guess: they number the cluster's built-in frame layouts and arrow set.
- The green engineering menu shows the reply: Version, InstrumentCluster (`engdefs/AAA8VersionInstrumentCluster.esd`).

## DDP on the wire (external)

`github.com/korni92/FIS-Writer-A6-A8-Q7` (README, `mmi3g_cluster_ddp1.hpp`: an A8 4E CAN trace and MMI 3G P1001's
`MMI3GApplication`). Its opcode table is the firmware's function list minus 0x300:

| Opcode | Meaning |
|---|---|
| `00`/`01` | power, power status |
| `02`/`03` | version request, reply |
| `09` | fatal error |
| `30`/`31` | frame request, reply |
| `36`, `32`, `34`, `3B` | claim frame, show, hide, frame status |
| `E0 <len+2> <cell> <invert> <text>` | text, at most 94 bytes; symbols as UTF-8 `EE 80 xx` |
| `E2`, `E4` | style, cursor |
| `DC`, `DE` | maneuver, distance bar |

It documents no bitmap opcode for DDP 1.0, and none for DDP 2.0 (newer clusters: compass, lane guidance, traffic
sign, text colour and font, still predefined elements). 0x390 and 0x394 are registered and unused there too.

## Open questions

- The car's version reply (frame version, bitmap version, colour depth, interface version): read it in the green
  menu.
- Whether the cluster accepts opcodes the MMI never sends (`38`, `3E`, `90`, `94` appear in the reject mapper as
  not handled): see "Raw DataDisplay requests".
- Which node owns the TP2.0 channel.
- Character set of the cluster font beyond the table at `d_096989c8`.

## Test on the car: own text and arrow

RAM only; a restart of the unit undoes all of it. It uses the route Android Auto's turn-by-turn takes: the HMI's
socket on 127.0.0.1:37001 (`AndroidAutoLink`), `ClusterService`, the stock navigation page. `aaudio hmi` plays
`aad`'s part, so `aad` is held meanwhile (no Android Auto during the test). The stock route guidance must be off:
while it runs, the lines are ignored.

```sh
tools/mmi.sh run 'touch /tmp/aad.hold; slay aad; sleep 2; /mnt/efs-system/bin/aaudio hmi 60 "NAVSTATUS 1" "NAVTURN 21,192,128,0,64,160 HELLO CLUSTER" "NAVROAD OWN TEXT 1234" "NAVDEST 4200 600" "NAVDIST 800" > /tmp/cluster-test.log 2>&1 < /dev/null; rm /tmp/aad.hold'
tools/mmi.sh pull /tmp/cluster-test.log /tmp/aa-hmi.log
tools/mmi.sh log
```

- Expected for 60 s: the cluster on its navigation page with a roundabout whose exit points right (`192` = 0xc0)
  and stubs ahead, left and back right; "OWN TEXT 1234" as the street, 800 m, 4.2 km and an arrival time 10 minutes
  ahead. `NAVDIST 150` instead of 800 shows the distance bar and "HELLO CLUSTER" as the street. Then the page
  goes back to what it was, and `aad` starts again within 5 s.
- Other pictures: `NAVTURN 13,64 TEXT` (left turn), `13,224` (slight right), `25,64` (U-turn), `19,64,255` (fork),
  `3` (destination flag). First number the symbol, second the direction (degrees
  counterclockwise × 256 / 360, steps of 16), the rest arms.
- `/tmp/aa-hmi.log`: `aad connected`, the `NAV...` lines, `cluster screen 190019` (190020 with media as the audio
  source), `aad disconnected`. `nav failed: ...` means a line was rejected by the HMI.
- If the unit's `aaudio` has no `hmi` mode (it prints its usage): `tools/mmi.sh push out/build/aad/aaudio
  /fs/tmpfs/aaudio` and use that path.
- Nothing shown: MODE on the wheel to the navigation page; check `pidin -p aad` is empty during the test and that no
  stock route is active.

Risk: the HMI sends what it sends for a stock maneuver, through the stock queue and flow control, so the cluster
and the bus see ordinary traffic. A symbol or arm list the cluster does not know is answered with a reject, which
the MMI logs and survives (worst case it re-initialises the cluster display: frames blank for a few seconds). If
the page stays, `slay aaudio` ends it; a restart of the unit clears everything. Do it parked.

Car result, 2026-12-19 (colour cluster, parked): the test above works. The navigation frame showed a roundabout
with its exit right and the side roads drawn by the cluster, `800m`, `4,2km`, arrival `14:11` and `OWN TEXT 1234`
as the street, under the audio source's status line (`Jukebox`). The same cluster shows the gear (`P`) from its
own bus data.

## Raw DataDisplay requests (`/tmp/ddraw.req`)

`MMI3GApplication` on `main` sends any DataDisplay function with any payload on request from the shell and logs
what comes back (`src/MMI3GApplication/datadisplay/rawRequest.cc`). It is part of the flashed binary: it goes on
the next card. It was not tried from RAM: the binary is 30 MB, `/fs/tmpfs` 23 MB, and restarting it under the
running HMI is not a safe test. Built, not yet on the car.

- Request: one line `<function ID> <op type> [payload]`, all hex, written to `/tmp/ddraw.req`. Function ID is
  0x300 + DDP opcode, at most `fff`; op type is MOST's (0 Set, 1 Get, 2 SetGet; the MMI writes elements with Set
  and asks with Get); payload at most 128 bytes, spaces allowed between bytes.
- Switch: `touch /HBpersistence/ddraw` and restart the unit; without the file nothing polls and nothing is logged.
- The cluster controller looks for the file every 500 ms on its own thread (a fifth timer started when the
  DataDisplay device connects), deletes it once it has read a line and sends the request through the function object of 0x394 (which the
  stock code never sends), with its function ID swapped for the call. Same device, same address, same queue to the
  MOST stack as the MMI's own requests; no second channel.
- It sends only when the stock code could: display initialised (`main` 4), cluster power on (2) and
  `canSendToFBlock` true (free elements above 1, nothing queued). A sent request takes one element of the cluster's
  transmit buffer in the MMI's count, like a stock one. Otherwise the log line says why it was not sent and the
  request is dropped; write it again.
- Log, `/tmp/ddraw.log`: `<time> tx fid=338 op=0 len=2 data=0102 sent=1 free=17 pending=0`, and from the first
  request until `MMI3GApplication` restarts every message the DataDisplay device receives, before the stock code handles it: `<time> rx fid=302
  op=c kind=<a>/<b> hdr=<address, FBlock, instance, function, op type, length> len=12 data=...`. Op type `c` is a
  status (the answer), `f` an error: `data` is then the error code and its info (`20 c0 <reason> <opcode>` is the
  cluster's reject, `20 01` message too large, `20 02` queue full, `20 03` no TP2.0, `06` parameter wrong).
  The `rx` lines stop when the log is deleted or reaches 1 MB.
- The stock code drops an answer to a function it has no object for (`CHBLogDevBase::processMOSTMessage` finds
  none), so `338` and `33e` are only logged. An answer on a stock function (`302`, `390`, `394`, `3dc`...) also
  reaches the stock handler: an error there can make the MMI send its frames again or initialise the cluster
  display again (frames blank for a few seconds).
- What the firmware's own model says about the two it knows: 0x394 takes three one-byte parameters, 0x390 four
  parameters (sizes not read out). Not sent by any stock code.

```sh
tools/mmi.sh run 'echo "302 1" > /tmp/ddraw.req; sleep 2; cat /tmp/ddraw.log'
tools/mmi.sh run 'echo "338 0" > /tmp/ddraw.req; sleep 2; cat /tmp/ddraw.log'
tools/mmi.sh run 'echo "394 0 00 00 00" > /tmp/ddraw.req; sleep 2; cat /tmp/ddraw.log'
tools/mmi.sh pull /tmp/ddraw.log
tools/mmi.sh log
```

- First `302 1`: the version reply, proof that the path works and the car's frame version, bitmap version and
  colour depth (the last three payload bytes, if the reply follows the field order in "What the interface
  carries").
- Then one opcode at a time, empty payload first, parked, with the cluster on a page the MMI fills (audio or
  navigation), watching the cluster's centre display and the next `rx` lines. No `tx` line at all: no switch file at
  boot, a `MMI3GApplication` without the hook, or a DataDisplay device that never connected. `not sent: main=`:
  the display is not initialised or the cluster is off. `sent=0`: `sendMessage` refused it (FBlock address
  unknown, or a long message the function does not allow).
- `sloginfo` (`tools/mmi.sh log`) has the MMI's own `[DD]` lines with `/HBpersistence/hmi_trace` set.
- Recovery: the MMI re-initialises the cluster display by itself after 20 missed frame answers or an error it
  handles that way. If the cluster's display stays wrong, restart the unit, then switch the ignition off and on.

### Results

Car, card 4c782, 2026-12-19, parked, cluster on the audio and navigation pages while the requests went out:

| Request | Answer | Cluster |
|---|---|---|
| `302 1` | `43 08 16 01 42 38 48 00 00 01 02 00 00 00 10` | nothing seen |
| `338 1` | error `03` (function ID not available) | nothing seen |
| `33e 1` | error `03` | nothing seen |
| `390 1`, `394 1` | error `04 01` (op type Get not available) | nothing seen |
| `394 0 xx yy zz` | accepted, no answer, for `xx` 00-02 (`yy`, `zz` 00 or 01); reject `20 c0 1a 94` for `xx` 03-06 and ff | nothing seen |
| `390 0` with 1-6 or 8 zero bytes | reject `20 c0 19 90` for every length | nothing seen |

- 0x38 and 0x3E do not exist in this cluster. 0x90 and 0x94 do and take Set only.
- 0x94: the first byte is a value 0-2 (reason 0x1a for the rest, likely out of range); no visible effect.
- 0x90: reason 0x19 whatever the length, so not the length; perhaps not allowed in the current state.
