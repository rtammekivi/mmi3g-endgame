# NvDspCodecs.elf

`src/NvDspCodecs/patches.txt` holds every change to the stock DSP image (`etc/NvDspCodecs.elf`, efs-system, 3G High
only): address, old word, new word, comment. `tools/dsp_patch.py` applies it and stops when an old word does not match.
What the DSP is and how fast it runs is under "Decode hardware" in `research/ANDROID-AUTO.md`.

| Addresses | What it does | Explained in |
|---|---|---|
| 807b0b40, 80928f60 | H.264 Baseline accepts pictures up to 800 wide | DSP width limit |
| 807b0b74 | each picture leaves the call that decodes it, instead of four pictures later | "Latency: key to screen" in `research/ANDROID-AUTO.md`, ninth pass |
| 807b1664-807b1668, code at 807b3b40-807b3b64 | a failed decode stores its error codes where dspwatch reads them | DSP width limit |
| 8078719c-807871a0, code at 807b3b80-807b3bb8 | H.264 Baseline decodes down to an empty buffer on a packet boundary | DSP width limit |
| 80786ef0 | the video task asks for data from 32 bytes on, not 65536 | DSP latency |
| 807a04f0 | a picture without a time is dropped when a newer one waits | DSP latency |
| 807b172c, 807b1bd0 | pictures are queued top field first | Field order |
| 807adb70-807adb74, 807adc5c-807adc60, 807ade64-807ade68, code at 807b3bbc-807b3c1c | the audio DMA never misses a queued buffer | Audio DMA |
| 80891db0-80891dfc, 807b37c0-807b37cc, 8085c990 | 800-wide NTSC video port, frame pool and decoder output | 800 columns |

## DSP width limit

`etc/NvDspCodecs.elf` (efs-system) is an SH ELF wrapper around `.nvidia.dspcode` (file offset 0x34): `{u32 addr, u32
size, data}` load records with no checksum, written over PCI by `NvElfLoader` at boot. The H.264 Baseline wrapper
creates the Ittiam decoder with maxHeight 480 / maxWidth 720 (`mvk` at DSP 0x807b0b2c / 0x807b0b40, file 0x22c628 /
0x22c63c; 800 is `0201902a`), its dynamic params template `{0x18, 0, 0, 720, 0, 0}` (0x8085c984, file 0x178dd5;
word 3 is most likely the output pitch) and decodes straight into the video port's display frames: pitch 720 (Y) /
360 (C), 480 lines in NTSC mode (30 or 24 fps) and 576 in PAL mode (25 fps). The port sends BT.656 with 720 active
pixels to VCAP input 1. The `width < 720` assert (`NvMixer_Video.c`, 0x807b3b54) is in a function nothing calls.
Android Auto never sends less than 800 wide.

The Ittiam Baseline core (record at 0x8091c9a0, `IS_H264_BP_Dec_C64x` 1.41.2.15) checks the SPS at 0x80928f40:
`pic_width_in_mbs` below 46 (`mvk 46` at 0x80928f60, file 0x9ec1a), height at least 3 MBs and at most 1620 MBs per
frame, else error 11 (`extendedError` 0x80B, after `process()` returns -1). Its buffers are sized from the create
params (0x80925644 uses 720x576 only without params), so maxWidth 800 plus the check at 51 decodes 800x480. It
honours SPS frame cropping on output: an 800-wide stream whose SPS crops 40 px left and right is written as 720
columns at pitch 720 into the stock frames. aad adds that crop (`-W`). The generic video task (0x80786ec4)
decodes only while the codec's bitstream buffer holds more than a low-water mark, which H264BP's create sets to 131072
bytes (0x807b0ee8), so a quiet Android Auto screen (~23 KB/s) sat ~6 s behind. `patches.txt` hooks the
data-available path (0x8078719c, cave 0x807b3b80): for codec type 0x1000 the mark is 0 whenever the buffer ends on a
packet boundary (io-media sends one access unit per packet), else the stock 131072. An earlier version waited
(0x7fff0000) mid-packet and froze the picture after a few minutes on the car with 155 KB queued.
Car test 2026-12-13: backlog 140 KB → ~5 KB. Capping the video port's display pool (VPORTDIS `numFrmBufs`, 6) at 3
made H264BP wait for free frames and the bitstream backlog grow to ~490 KB: much more delay, not less. `src/NvDspCodecs` (`patches.txt`, applied by
`tools/dsp_patch.py`, which checks every old word) ships maxWidth 800, the check at 51 and a hook that stores a failed
`process()`'s return value and `extendedError` in the H264BP entry of the debug area (dspwatch: Fatal / MD5 Error
Count). Whether an uncropped stream wider than 720 is clipped to the 720 pitch or overruns the 480-line NTSC frames
by its last row is not known, so only cropped streams may be wider than 720: io-media refuses MP4 H.264 wider than 720
(the demuxers report the coded size, crop or not), and raw `.264` wider than 720 must carry the crop (aad adds it). Car test 2026-12-13 (DSP image swapped in
`/etc`, see `DEBUGGING.md`): cropped 800x480 at 25 and 30 fps decodes and shows the middle 720 columns. Forcing the
video port to PAL for 30 fps content glitches at the top of the picture; NTSC does not.

## Audio DMA: a buffer the channel never reaches

The mixer (`NvMixer`, task 0x8079b920 captures and runs the queued commands, 0x8079b1e4 plays) streams over McBSP1:
capture on EDMA channel 15 (PaRAM 0x168), playback on channel 14 (0x150). Each has two buffer parameter sets and an
idle set that links to itself and moves 8 words at a time (about 80 us at 48 kHz stereo). Submit (0x807adca8) links the active channel to
the new buffer; when both buffers finished before the interrupt ran, the interrupt handlers (0x807adad0, 0x807adbbc)
link the idle channel back to the oldest one. `EDMA_link` (0x807d9900) writes the link word of the active set, which
the EDMA rewrites at every reload, so a write that meets the idle set's reload is lost and the channel idles for good.

Car, card 2002, 2026-12-22 (Android Auto's H.264 decoder started while Bluetooth AAC played): channel 15 looped on the
idle set 0x678 with two buffers outstanding (driver count 0x8081c47c = 2) and no interrupt left to come. The capture
task slept, its 10-slot command queue filled, the DSP's dispatcher blocked on it, and io-media waited in
`nvdsp_block` holding `stop_mutex`: no Bluetooth or Android Auto audio until a reboot, while the radio, which does not
pass the DSP, played. That state was read from the DSP; the lost write itself is inferred from it, not observed.

`patches.txt` sends the three writes to the active channel through 0x807b3bbc (interrupts) and 0x807b3bc8 (submit):
while the channel idles they wait for a count of 2 to 7, when no reload is under way or due (at most about 30 us,
bounded at 2000 polls), then call `EDMA_link`. An interrupt that finds the channel already in a buffer links nothing.

## 800 columns

Every stage after the decoder is 720 wide for NTSC: the H264BP output pitch (dynamic params displayWidth), the
video port's frame pool and BT.656 active line (`NvMixer_VideoPortDriver.c`, TI VPORTDIS: halfword params at
0x8081b708, cinit 0x80891d80: frame 858x525 at +40, field image size at +48/+56, horizontal blanking 720..856 at
+60, vertical blanking and field x at +64..+84, FIFO threshold in doublewords at +124, `numFrmBufs` at +128;
`yPitch = (imgHSize + 7) & ~7`, `cPitch` half, a frame is `(yPitch + 2 cPitch) * lines`) and io-media's VIP, which
`nvma_vip_create` sets to 720x488 (NTSC) or 720x576 whatever the source.

io-media sizes the rest from the decoder's video mode (`nedl_cmd_set_video_mode` 0x809c0e0, nedl cmd 12): for
source 1 it copies the mode's width and height into `cfgs[1]` (native size: mixer, the 5 NV12 surfaces, the rect
read from them at 0x498) and reconfigures the capture when they change. The camera's config stays 720x480, and a
source switch always reconfigures (`force`), so the camera gets its own VIP back.

What an 800-wide picture needs (the default since card 1124):

- The 800-column words of `patches.txt` (a separate `NvDspCodecs800.elf` on card 1123, always in since 1124): NTSC video port
  with 800 active samples of the 858 (blanking 800..856), frame pool pitch 800/400 and H264BP output pitch 800.
  It applies to every NTSC picture the DSP shows, so 720-wide NTSC video (DVD) is wrong with it. Takes effect at
  the next boot.
- `/fs/tmpfs/aa_vcrop` 0: aad does not crop and asks for no margin, so the phone sends its 800x480 UI.
- `/fs/tmpfs/aa_vcap800` 1: the VIP takes the native width when it is 721-800 (otherwise 720); 2 also raises a
  720-799 mode width to 800. `iom_dbg.txt` logs each mode (`vmode WxH -> W`) and capture setup (`vcap WxH vip W`).

Car, card 1123 (`NvDspCodecs800.elf` loaded, `aa_vcrop` 0, `aa_vcap800` 1, aad restarted): aad logged `video crop 0
wide`, `iom_dbg.txt` `vid H264 800x480` and `vmode 800x480 -> 800` but no `vcap` line, and the right side of the
picture was cut off or black. The demuxer reports the coded size, so the cropped stream of the session before was
800x480 too: the mode did not change, nothing reconfigured the capture, and the VIP kept the 720 chosen when source 1
was first set up (at boot, before `/fs/tmpfs` exists). Hiding and showing Android Auto does not set it up again. Each
video mode now also reconfigures the capture when source 1 is shown in NTSC and the VIP width differs from what
`aa_vcap800` asks for, so writing the switch and restarting aad takes effect (`vcap 800x480 vip 800`). With weave and
800 the capture once showed `minfree 1`: an 800-wide VIP buffer is 11% larger, watch for drops.

## Field order

Stock queues H264BP pictures bottom field first, so every capture paired the end of one picture with the start of the
next, and weave (`aa_vweave`) combed on motion. Both descriptor paths of the wrapper now set top field first. Car
2026-12-15: sharp, no combing.

## DSP latency

Where the delay between a picture reaching io-media and the screen comes from (`NvDspCodecs.elf`, addresses in main
`.text`; car logs of 2026-12-13 on card 1121 with the low-water hook):

- Input. The video task (0x80786ec4) asks for bitstream only while its buffer is at or below the low-water mark (0
  with the hook), through `request(stream, min 65536, timeout 100)` (0x8078e860): DATA_AVAILABLE at once when the
  DSP cache ring already holds 64 KB, else when it does or after 100 ms with data in it. A lone picture waits up to
  100 ms. At 30 fps every batch is followed by a 100 ms wait and settles at `100 / (33.4 - decode ms)` pictures;
  once the display paces the decoder the batch grows to 64 KB (0.7 s of video at 90 KB/s, 1.8 s at 36 KB/s). The
  backlog sits in the cache ring, which `inBufRemaining` (and so `aa_vbuf`) does not see: dspwatch `ds` showed
  `dataAvailableCache` 102 KB next to `inBufRemaining` 3.5 KB, and `vid stat ... inbuf` saw-toothed 0-30 KB about
  once a second at 36 KB/s. The PCI transfer in front of it is gated at 8 ms at most (0x8078ce34).
- Output. A frame's pts is the Ittiam decoder's `outputID` (0x807b16b4), and on the car it is always 0: dspwatch's
  `last video PTS` stays 0 and `frames dropped` 0 during a session (the first timed frame would set both the clock
  and that field, 0x807a0230). Frames without a time are shown in order, one per 33.37 ms, and never dropped
  (0x807a042c), from a pool of 6 buffers of which four can wait. The stamps io-media sends, and with them `aa_vlat`,
  `aa_vpull`, `aa_vleadmax`, `aa_vlatemax` and `aa_vnots`, do not reach the screen. The AVSync clock starts at 0 when
  the first frame of a graph is queued (it is evaluated lazily, 0x8079f758) and free-runs, hence its constant offset
  to io-media's `Time()`.
- Both ends run at 29.97 fps and nothing is dropped, so every transport stall, large picture and 100 ms wait adds
  delay that stays until the phone sends fewer than 30 pictures a second (a static screen). That is why the delay
  differed between screens and sessions while `vid stat` looked the same, why a pause in the feed helped for a
  while, and why a 3-frame pool made it worse.
- After the decision the video port needs 17 ms to the first line and 50 ms to the last (the frame taken at the end
  of field 1 is linked in when field 2 ends: EDMA ring set up at 0x80781468, written at 0x807834f8), after 0-33 ms
  until the next field-1 interrupt.
- Capture and compositing in io-media, devg-nv and libned take 52-97 ms (typically 72) from the first line of the
  top field to the start of scanout: both fields go into one of 5 VIP frame buffers (33 ms), the capture thread
  waits 22 ms for a command and then up to 10 ms in the VIP read per loop (`nedl_worker_loop`, 0x809f660, `nedl_worker_idle`; for source 1 it now re-enters the read after 1 ms, see "Latency: key to screen" in `research/ANDROID-AUTO.md`), a GPU blit copies the frame to one of 5 NV12
  surfaces, the mixer renders it into one of 4 RGB layer buffers, and libned's compositor in io-display blits the
  layers once per refresh and flips at vblank. It is not an overlay. The reverse camera takes the same path and
  shows no visible lag. Deinterlacing is fixed bob: each captured frame is rendered twice, top field then bottom
  field, 240 lines scaled to 480 (`nv_capture_frame` 0x809d0a0, `nv_frame_done` 0x809d4c0); the dev-videoctrl
  deinterlace mode is dropped in devg-nv. Both fields of an Android Auto frame come from one progressive picture, so
  `aa_vweave` 1 weaves source 1: both renders of a frame read it as a whole frame (surface type 0), all 480 lines.
  The camera (source 0) keeps bob. The VIP captures into 5 buffers and hands a frame on only if another buffer is
  still free (`nedl_worker_idle`, else it drops the frame); a captured frame stays pinned until its render slot
  comes round again (4 layer buffers, `nv_frame_done`). Bob renders each frame twice and pins 2 of them; one render
  per frame (card 1122) pinned 4, so after four frames every capture was dropped and the screen stayed black, and
  `aa_weave` re-reads its file only per rendered frame, so weave then stayed latched until enough restarts.
  The VIP writes field F0 into even rows and F1 into odd rows (RM control 13, subcommand 5).
  Every ~5 s while source 1 renders, `iom_dbg.txt` logs `cap <s>s sent <n> drop <n> renders <n> minfree <n>
  maxpend <n> late <n> poll <0|1>`: frames the worker handed on and dropped for want of a second free buffer (worker +0x124, +0xf0),
  renders (two per frame), the fewest free capture buffers seen at a render (cap +0x360) and the most captured
  frames waiting to render (cap +0x330), `late` the frames that were already complete when the worker came to read them, `poll` 1 for the quick re-read loop. The first line counts from the start of the capture.
- The PAL that dev-videoctrl logs for VP1 does not matter: for source 1 io-media ignores the standard, rectangle
  and size of the `nMSDKIPC` VideoSelect message (`NvIpcCap::SwitchSource` 0x8111f20) and takes the capture standard
  from the decoder's own video mode, PAL for 25 fps or more than 480 lines, else NTSC. The PAL value is
  MMI3GApplication's video-management persistency for the DVD connection, re-sent on every switch to context 6.
- `aa_vbuf` 40000 turns a burst into a freeze when a backlog is there: a knob click is one 8-20 KB picture and a
  screen change 85-135 KB within 300 ms; behind a backlog they keep `inBufRemaining` above 40 KB until the backlog
  has played out, io-media stops pushing for up to 2 s and `aad` cycles video focus (car: four clicks at 738.9 s, no
  picture pushed until 741.6 s).
- The display driver writes the pts, the frame's serial number and a tag as ASCII hex into the first 20 luma bytes
  of every frame it shows (0x80783244).
- Car, card 1123: after hiding and showing Android Auto, aad's `dsp: ... oldest N ms` went from 0.3-0.5 s to
  0.8-0.9 s and stayed there. That is the same mechanism: pictures without a time are shown one per frame period and
  never dropped, so the backlog the phone's resume burst leaves in the DSP stays until the screen goes quiet. The
  "newest frame" word below is the fix to try.

In `patches.txt` since card 1124: car 2026-12-14 (`pfND`) took `oldest` from ~1.7 s to ~65 ms, at ~6 of 30 fps skipped. Built as DSP images and modelled on an arrival trace from the car. The model's
decoder buffer has the distribution of the car's `inbuf` samples for a decode time of about 10 ms + 3 ms per KB of
picture (12 ms for the typical 670 B picture, 67 ms for a 19 KB knob-click picture); with that the delay from aad
to the display decision is about 1.2 s now on the traced 30 fps screen, 75 ms with both words, 50 ms with
`aad -P 1` as well:

```
807b3bb4 00000000 323ca2f4 H264BP hook, spare slot: [!b0] stw .D2T1 a4,*+b15(20): request threshold 36 bytes for H264BP
807a04f0 006b8120 00508120 presentation decision, no time: bnop 0x807a068c (show) -> bnop 0x807a0620 (late: shown if alone, dropped if a newer frame is queued)
```

The first wakes the task for any data (H264BP only; `80786ef0 018000e8 01801028` does it for every codec of that
task, MPEG-2 included). The second makes the display take the newest decoded frame; it skips a frame whenever two
arrive within one frame period.

## Picture over PCI instead of the video port

Desk study of 2026-12-25, measured on the car with `src/pciprobe` on 2026-12-26 (below). The way from a decoded
picture to the last captured line takes about 67 ms through the video port (0-33 ms to the next field 1, 17 ms lead, 33 ms for two fields). The
DSP could write the picture into graphics memory instead.

What is there already:

- A PCI write routine. 0x807c6068 `(dsp address, PCI address, length, direction)` fills DSPMA, PCIMA and PCIMC
  (0x01c00010-18, written by 0x807d8200): direction 0 starts a read (start code 2), anything else writes the cache
  back (0x807c38c8) and starts a write (start code 1). Addresses are cut to 4 bytes, one transfer is at most 65532
  bytes (0x8078c14c), so a picture takes ten.
- One master engine, owned by the scheduler (0x8079694c), one transfer at a time. Channels have a direction (+84: 0
  host to DSP, 1 DSP to host, dspwatch's "DSP Push") and a priority (+156, 1 first, up to 5). Audio shares it, so
  pictures belong on a lower priority. Writing the registers past the scheduler would break its transfers.
- Transfers that follow each other without a timer: the MASTEROK interrupt handler (0x807967b4, registered in
  0x807c6348) calls the scheduler itself. The submit routine writes the registers, enables events 6 and 2 (0x807c3e24)
  and only then starts (0x807d8ea0), but does not clear PCIIS first, so whoever else uses the engine must clear bits 6, 2 and 1, or the next transfer looks finished at once.
- The graphics chip, the DSP, the USB host and the FPGA are devices on one PCI bus. io-media has the whole graphics
  memory mapped linearly (`nvma_mem_alloc.cc`: address = `d->base` + offset), so a surface's PCI address is the
  chip's memory BAR plus that offset.
- A place to hand the picture over: `nvma_vip_blit` takes a buffer offset and a pitch, and `nvma_vip_read` already
  branches to our own `aa_vip_read`. NV12 surfaces (`nvma_yuv_surf_create`) have a pitch rounded up to 128 (896 for
  800 columns) and interleaved chroma. The decoder's planes are 800 and 400 wide and separate. The DSP need
  not repack them: io-media has a memory copy object of the graphics chip (0x39, `nvma_dev_init.cc`) that copies with
  a line pitch and could interleave the chroma with an output step of 2. Not tried.
- The hook in the DSP: 0x807b1758, the H264BP wrapper's call that queues a finished picture (0x807b46c0).

Speed, on the car with Android Auto stopped: 500 pictures of 576000 bytes to graphics memory took 6.18 ms on average,
5.87 at best and 9.50 at worst (93 MB/s), no wrong words in the last one; to main memory 6.14, 5.88 and 11.96 ms.
Nine transfers per picture, gaps between them not counted. Only the graphics chip reports itself 66 MHz capable, so
the bus runs at 33 MHz. 30 pictures a second are 17 MB/s, about a fifth of what the bus gave.

Not settled:

- 0x8001be00-0x80020000, where the added code sits, is unused as far as tested. In the image it lies between the last
  load record there and a heap of 0x8000 bytes at 0x80020000 (0x808903a0), and nothing points into it. On the car
  (2026-12-27, `pciprobe -o`) it holds what the memory had at power-on: it repeats every 8 KB with 1.5% of the bits
  flipped, in every 64-byte block. The sum stayed 5676374f within one power cycle through Android Auto and Bluetooth
  audio; it differs between power cycles (061a3668 before). Disk, card and DVD playback are not tested.
- 0x809eac00-0x80f00000 has no load record and no constant address, but it is not blank on the car after an Android
  Auto session: long runs of values that look like picture samples. Who writes there, and whether still, is open.
- Audio while pictures are being sent.
- Telling io-media. A sequence word written after the picture, to the same memory, cannot arrive before it; io-media
  would poll it once a millisecond as it polls the VIP now. `pciprobe -r` does it this way.

A BMW CIC project (github.com/wdijahah/bmw-cic-mmi, `com/c64avc/shim`, GPL-3.0) sends decoded pictures this way from
a DM642 to a Fujitsu graphics chip. It starts each piece from the MASTEROK interrupt, gives the engine to a waiting
transfer between pieces, and writes a sequence number after the picture to a page in host memory. A comment there
expects 40 MB/s, which would be 14 ms for our picture.

### pcipic

`src/NvDspCodecs/pcipic` is C code added to the DSP image (built with GCC for the C64x) that sends each finished
H264BP picture over PCI. It does nothing until a program on the host asks for pictures, and
every picture still goes to the video port, so the display path is as before.

- `build.sh` appends it as one more load record at 0x8001be00. `patches.txt` sends the four calls of the transfer
  scheduler and the two calls that queue a finished picture through it.
- The host writes `struct pcipic_ctl` (`pcipic.h`) at 0x8001be00 through the DSP's first BAR: PCI addresses of three
  buffers and a status block, a beat, and the magic last. The beat has to change at least every 200 ms, or the DSP
  stops sending. The buffers may be freed 200 ms after the magic is cleared, or 300 ms after the last beat.
- Pictures are 800x480 planar 4:2:2, 768000 bytes, in pieces of 57600: luma, then two chroma planes of 400x480 whose
  lines come in equal pairs (the decoder's output for the video port). The status block follows with the picture's number,
  buffer and times. Counters are in `struct pcipic_state` at 0x8001be80.
- A piece starts only when the stock scheduler has nothing to send, so audio and the H.264 input go first and wait for
  one piece (0.6 ms) at most. A newer picture replaces one that waits; one older than 40 ms is dropped, because the
  decoder may reuse its memory. A piece that takes 20 ms is flushed and its picture given up.
- The kick (0x807968a4) looks at the scheduler's active word and then calls the scheduler with interrupts on. A piece
  that ends in between lets a stock transfer start there, and a second one would start on top. pcipic looks again with
  interrupts off.
- It takes any H264BP picture for 800x480. Do not ask for pictures while something else than Android Auto plays H.264.

`tools/dspsim/pcipic_test.py <image> <tic6x-elf-objdump> [seed]` runs the built image's scheduler, interrupt handlers
and pcipic in a C64x interpreter with a cache, a PCI engine, stock transfers between the pieces, lost interrupts,
stuck and aborted transfers, and a host that dies. It compares every picture that arrives and stops when the engine's
registers are written during a transfer. 64 seeds passed with 576000 bytes a picture, 24 with 768000, 16 with the
picture serial added; the longest picture took 13 ms, 9 without other transfers. The timing is a model and says
nothing about audio.

Car, 2026-12-27, first image (it took the chroma for 240 lines and sent 576000 bytes; brightness and the half of the
colour it sent were right): Android Auto on screen, 300 pictures at 29.8 a second, none skipped, dropped or failed,
longest 7 ms from start to end, no transfer errors on the stock channels. The DSP was busy decoding about 70% of the
time at 30 pictures a second, so 60 are out of reach.

Car, 2026-12-27, image with 4:2:2 and the serial: Android Auto ran about 20 s without transfer errors, then the whole
unit froze about 4 s into `pciprobe -r` and needed a reboot. 4:2:2 pictures over PCI are therefore not tested on the
car. The cause is not proven; what is known:

- The last log line (each one is synced) is at 90.653 s after boot, and aad's 5 s report due at about 90.65 is missing.
- The tool then read back every pixel of its test surface twice through uncached PCI reads, about 4.1 us each. In the
  good run (1024x424) keys were slow for the 3.6 s this took. In the bad run (1024x564, 4.7 s) keys were normal until
  86.65 and slow from 87.28 on, so the reading should have ended at 91.4-92.4, after the freeze. Most likely the DSP
  had not been asked for a picture yet.
- The tool now checks about 140 pixels per colour, reads the last picture in 4 KB blocks with pauses, touches DSP memory every
  20 ms instead of every 1 ms, and syncs a line at each phase. Redirect its output to `/mnt/efs-persist` so that a
  freeze shows its phase. The new version is built, not run.
- Another candidate: a DM642 user reported 4-byte host reads of SDRAM that the DSP retried for ever until it was reset
  (TI E2E thread 28594, no answer). The errata (SPRZ196K) lists no such case, and the stock host code reads and
  writes DSP memory all the time.

### pciprobe

The host can write DSPMA, PCIMA and PCIMC through the DSP's second BAR (SPRU581), so the test needs no DSP image and
nothing is flashed. `make out/build-hnav/pciprobe/pciprobe hnav` builds it; it is not on the card.

    tools/mmi.sh push out/build-hnav/pciprobe/pciprobe /fs/tmpfs/pciprobe
    tools/mmi.sh run '/fs/tmpfs/pciprobe'
    tools/mmi.sh run '/fs/tmpfs/pciprobe -m'
    tools/mmi.sh run '/fs/tmpfs/pciprobe -s'
    tools/mmi.sh run '/fs/tmpfs/pciprobe -r -n 300 -o /fs/tmpfs/p.yuv'

- No option: PCI devices, status bits and latency timers, the DSP's PCI registers, the scheduler's counters and open
  channels. It starts no transfer. Then pcipic's counters. With an image without it, whether
  the memory it would use is blank; `-o` saves that memory.
- `-m`: the DSP copies its own memory into a buffer of the tool. Shows the scheduler's longest transfer in ms and
  which parts of 0x809eac00-0x80f00000 hold one value (`-o` saves them). Data still in the DSP's cache is not seen.
- `-s`: the DSP sends 50 (`-n`) pictures of 576000 bytes from its code at 0x80008f00, first to main memory, then to an
  invisible graphics surface, and the tool compares the last one. Times cover the transfers only, not the checks between.
- `-r`: with Android Auto on screen and an image with pcipic, receives `-n` pictures in an invisible graphics surface
  and shows rate, gaps, waiting time and losses; `-o` saves the last one
  (`ffplay -f rawvideo -pixel_format yuv422p -video_size 800x480 p.yuv`). The display does not change. It gives up after
  30 s without a picture; Android Auto only sends pictures when something moves.
- `-s` and `-m` refuse while a DSP channel is open, so stop media and Android Auto first and play the radio. `-f` accepts open
  channels whose counters stand still. The check and the start are not atomic: a channel that opens in between can
  collide with the test.
- It writes to graphics memory only after samples of two colours drawn into the surface showed up at that address. A transfer that
  takes 50 ms is flushed and ends the run.

Tested in the emulator (`-r` too) with a stand-in for the DSP (its DM642 runs no code), so its speeds mean nothing. Audio from the DSP
during a transfer cannot be tested with it.

Run it in the background with the output on flash:
`/fs/tmpfs/pciprobe -r -n 30 > /mnt/efs-persist/pciprobe.log 2>&1 &`.

Android Auto: `touch /tmp/aad.hold; slay aad` closes its two channels (both unit to DSP); `rm /tmp/aad.hold` starts it
again, and the phone then has to be replugged.

Order of work: no option on the present DSP image; then the image with pcipic, first without `-r`, then `-r` with a
moving map and music; the display path only if that is good, behind a switch with the video port as the way back.

### Display path (`src/io-media-nvidia/aa_pci.c`)

`echo 1 > /fs/tmpfs/aa_vpci` shows the PCI pictures, `echo 0` goes back to the video port; io-media reads the file about
every two seconds, 2 swaps U and V, and without a file it is off. With an image without pcipic, 1 changes nothing.

- The capture's surfaces are not NV12 in content: the chip reads the captured UYVY as RGB, and `nv_gr_copy_field` draws R
  into the luma plane and G/B into the chroma plane (constants 0xff0000, 0x00ff00, 0x0000ff). Copying Y, U and V into
  them gives false colours. So the copy object packs each picture as UYVY (output steps 2 and 4) and the stock
  non-interlaced blit draws it. The pack buffer has the capture's own pitch.
- Video port frames are thrown away for 150 ms after a PCI picture; when none comes, they are shown again.
- Destroying the capture clears the magic and waits 40 ms (a piece is flushed after 20) before the graphics memory is
  freed. Sessions keep the capture, so this has not run yet, not even in the emulator.
- Each 5 s a `vpci` line goes to `/fs/tmpfs/iom_dbg.txt` (with `/HBpersistence/iom_dbg`).

Emulator, 2026-12-27, with a stand-in for the DSP (it sends the decoder's picture every frame and pauses for about 4 s now and
then): right colours, 150 of 150 pictures per 5 s, the video port during the pauses, off again within
two seconds. Android Auto restarts: 1 of 13 with the display on and 1 of 17 with it off hung in devg-NVTS
(EMULATOR.md), the others worked. The times mean nothing there. Not run on the car.
