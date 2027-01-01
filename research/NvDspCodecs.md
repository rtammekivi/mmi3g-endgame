# NvDspCodecs.elf

The media DSP's program (`etc/NvDspCodecs.elf`, efs-system, 3G High only): nVidia's mixer and video tasks, TI's DSP/BIOS
and the Ittiam and TI codecs, for the TI DM642 (C64x, little endian). `src/NvDspCodecs/build.py` rebuilds it byte for byte.

## Build facts

- The file is an SH ELF wrapper around one section, `.nvidia.dspcode`: load records `{u32 address, u32 size, bytes}`
  back to back, no checksum. Each record is one output section of TI's linker. `layout/NvDspCodecs.sections` lists them in
  file order with their kind; `tools/dspelf.py` writes the wrapper.
- `tools/dspasm.py` writes one assembly file per section from the firmware file (`out/build-hnav-eu/NvDspCodecs/asm`),
  assembled and linked with GNU binutils for `tic6x-elf` (`$BINUTILS_TIC6X`). 470801 instruction words, 121 of them left as
  `.word` because gas has no way to write them or they are data between functions.
- Branch targets, `mvk`/`mvkh` pairs up to 64 words apart and aligned data words that hold an address inside a section become
  symbols. A pair further apart, an address split over registers and every address of uninitialized memory stay plain
  numbers, and a number that happens to look like an address becomes a symbol too: the bytes are right, but moving
  code or data needs each reference checked.
- `layout/NvDspCodecs.symbols` names addresses (`address name`); the generated assembly uses the names.

## Improved image

- On `main` the component's `NvDspCodecs.elf`, the file the firmware gets, is the improved image; the stock build is
  `stock/NvDspCodecs.elf`, and `stock/identical.ok` fails when it is not the firmware's file. The improved image is the same
  sources with `-DIMPROVED` for the files in
  `layout/NvDspCodecs.improved` (`address size source section [flags]`). A line replaces that of the same source and section
  in `NvDspCodecs.functions`; a line equal to the stock one only recompiles the file, in place and with the stock labels.
- A file whose line differs is linked as a whole at its address: its functions move inside the file's range and take their
  names from the object, so every name it exports needs one spelling (`layout/NvDspCodecs.symbols` against the C). The room
  a shorter file frees is zero-filled and takes new files.
- `tools/dspasm.py` fails the build when a unit overlaps another, when a moved or new unit is outside freed room and when
  an aligned data word, an undecodable code word or an `mvk`/`mvkh` pair outside the C units holds an address inside a
  relinked range as a plain number. An address built in some other way (split over registers, computed) is not found.
- Unoptimized code is not local to a statement either: one added statement renames registers and moves `nop`s through the
  rest of the function. A changed function does not keep its size, hence the relink per file.
- 4.32 `-o2`: lines added to a file change code elsewhere in it, and `x > 50` compiles to other code than the `x > 45` it
  replaces. `x >= LIMIT` with the limit in a header gives the stock compare for 46 and the same one with 51.
- A folder `improved/units` left from a longer `NvDspCodecs.improved` shadows `units`: delete `improved/` after removing
  lines from the list.
- Without TI's compilers the improved image is made from the firmware's file and `src/NvDspCodecs/patches.txt`
  (`tools/dsp_patch.py`): the changed bytes of the firmware's load records, the added records (`+address`) and the hash of the
  image they apply to. `build.py` takes that way when an installer listed in `nix/toolchains.nix` is not in the nix store.
  With the compilers the image is built from the sources and `improved/patches.ok` fails when the patch file gives another
  image: make it again with `tools/dsp_patch.py --make <firmware's elf> <built improved elf> src/NvDspCodecs/patches.txt`
  and commit it with the change. The file holds compiled code only, c64avc's (GPL-3.0) with the helpers TI's linker took
  from `rts6400.lib` included.
- The compilers, to build it from the sources (TI login and export form, then `nix store add` as `nix/toolchains.nix` says):
  5.1.0 at https://software-dl.ti.com/dsps/forms/self_cert_export.html?prod_no=ti_cgt_c6000_5.1.0_setup_linux_x86.bin&ref_url=https://software-dl.ti.com/dsps/dsps_registered_sw/sdo_ccstudio/codegen/C6000/5.1.0
  and 4.32 at https://software-dl.ti.com/dsps/forms/self_cert_export.html?prod_no=ti_cgt_c6000_4.32_setup_win32.exe&ref_url=https://software-dl.ti.com/dsps/dsps_registered_sw/sdo_ccstudio/codegen/C6000/4.32
  (TI's list of all versions: https://software-dl.ti.com/codegen/non-esd/downloads/download_archive.htm). The stock image
  needs both; no version TI gives out without a login makes code for the C64x (8.x is for the C64x+ and later, ELF only).

## SBC decoder in the improved image

Found by comparing with the 3G+ image (K0942), whose SBC decoder is a newer one, and fixed in `sbc/sbc.c`:

- A subband without bits is 0. The stock decoder looks up `sbc_level_recip[-1]` for it and gives a constant, heard as faint tones at
  the subbands' edges: 16 to 25 dB from ffmpeg's decoder on the emulator, 70 dB and more with the fix (`emu/c64x/tests/test_sbc.py`).
- 8 subbands are as loud as 4. Stock divides the samples by the number of subbands, so 8 (what phones use) came out 6 dB
  lower. Both are now a quarter of full level (-12 dB), which leaves the headroom, so there is no clipping as in the 3G+.
  The 3G+ decoder scales both to full level. Why AAC is only 6 dB louder than stock SBC in the car, not 18, is not known.
- The window has 10 rows, not 11, and the file is built with `-o2`: 47 MHz instead of 134 in the same test.

Fixed in `wrappers/sbcdec_wrapper.c`:

- The decoder goes on at the next frame (a syncword followed by another frame). Stock drops all it holds when the data does not
  start with a frame. io-media passes SBC on in blocks of 8192 bytes, so after any flush (skip, seek, pause, change of
  source) the data started inside a frame, and it stayed silent until a block happened to start with one: up to 24 s with 119-byte frames.
- 48 kHz is converted to the mixer's 44.1 kHz. Stock never sets `first` for SBC and plays it 8 % too slowly.
- `run.py BUILD sbc_sync` (not in the list of all tests, stock fails it) tests both.

The other 3G+ changes are not taken: its audio DMA link has the stock race, and its H.264 Baseline decoder (1.41.2.19) adds a
mode for IDR pictures only, a check that a complete picture starts a new one, and a limit of the output delay to the
number of buffers; no fault here needs them. Its image cannot replace ours as a file: API revision 3022 against 1005.

## Pictures without a time in the improved image

A phone's pictures carry no time, and the improved image shows each at the next field 1 instead of holding it back
(`av_video_get_action`). Measured on the emulator (`emu/c64x/tests/test_paced.py`, one access unit every 30th of a
second):

- The stream arrives on an 8 ms grid, so a picture is queued up to 8 ms later than the one before it. The port picks
  the picture of a frame one frame ahead. When the queueing times lie around that moment, one picture misses it and is
  shown twice, and at the next pick two pictures wait.
- Dropping the older of two waiting pictures, as the first version did (and the word patches of `main`), then lost a
  picture every time: 9 of 45 at Baseline 720x480, 3 to 7 of 60 at High 800x480, in a repeat and a jump each.
- Now one waiting picture is kept. The older is dropped when two more wait behind it, or when two have waited at 30
  picks in a row (`STEADY_PICTURES`). No picture is lost while the times lie around the pick; the price is one frame
  (33 ms) more on the way for as long as they do. `video_display_waiting` counts the pictures in the port's queue.
- From its send to the port: High 51 ms, or 85 ms with a picture waiting; Baseline 85 or 118 ms, because the
  Baseline decoder gives a picture out when the next one's data arrives (`displayDelay` 1).

## Films in the improved image

What `-DIMPROVED` changes for video files (`VIDEO-FILES.md`) beside the stock path:

- Picture times: the stock H264BP wrapper reads a picture's time from `outputID`, which its decoder leaves 0, so a film ran
  at the decoder's pace. The improved wrapper asks for the time record of the picture that starts 4 bytes on
  (`NEXT_PICTURE`), because io-media writes the position after the access unit's last byte, and keeps the last time
  found. io-media sends Android Auto's pictures with time 0, which the DSP treats as no time.
- After a flush the first MPEG-4 picture and H264BP's kept time still belonged to the place before it, and the first
  timed picture sets the clock. Both are cleared.
- After a flush the stock MPEG-4 decoder skips the visual object headers (`00 00 01 b0`/`b5`) in front of the picture
  without counting them as consumed. Every later picture was then handed over 11 bytes short with the files tried, and
  its bottom rows kept old content. The stock image does the same. `visual_object_header` steps over them first.
- 800 columns: the frame pool is shared, so the PAL port and the MPEG-2, MPEG-4, DivX 3 and WMV wrappers use the 800
  pitch too. Six 800x576 buffers do not fit the video heap (0x4ffc00 bytes at 0x80a00000) and the DSP hung on 25 fps
  files; PAL has five.
- Field order: MPEG-4, DivX 3 and WMV pictures are queued top field first like H.264. MPEG-2 keeps the stream's order.
- H264BP's memory fits 576 lines when the picture has more than 480.
- DivX 3, second escape in intra luma blocks: the decoder adds the run limit plus 1, and the stock tables
  (`divx3_rmax_intra_*`) allow for that in their first rows only. A coefficient then lands past the block's end, the
  wrapper drops the whole buffer, and without start codes the decoder never finds its place again. ffmpeg's encoder uses
  this escape; the Microsoft files tried play on both images. All rows are one less now. The 3G+ has the stock tables.
- A flush calls the decoder with `in_args` unset, and `cal_process` reads through its `flags` pointer: a seek followed
  whatever was on the stack. The emulator stopped there (pc 0x80938378) in two of two runs of scans in DivX 3; with a bad
  address planted on the stack the stock image does the same in DivX 3, MPEG-4, MPEG-2 and H264BP. What the chip does on
  such a read is not known. The four wrappers set `flags` first.
- A damaged file can make a decoder report more bytes consumed than there were. `bytes_left` went below zero and the next
  call cleared memory out of bounds. `video_decoder_task` limits it.
- Detaching the video from a mixer stopped its clock and set its rate to 0, so the sound of a film stopped with it. With a
  sound stream attached both are kept: a film hands its video stream to Android Auto and plays on.
- A mixer with no stream attached never answered a flush, and io-media waited for good: a film without sound whose
  video is with Android Auto. It answers at once now.
- Not changed: from quantizer 25 up the DSP scales DivX 3's luma DC as MPEG-4 does (34 at 25), ffmpeg by an older table
  (33), so such a file from ffmpeg may come out slightly off in brightness. Which one is right is open.

## Picture over PCI instead of the video port

The host side is not on this branch: io-media's display of these pictures (`aa_pci.c`, switch `/fs/tmpfs/aa_vpci`) and the
test tool `pciprobe` are in the closed pull request 17 (`git fetch origin pull/17/head`), with their notes.

Desk study of 2026-12-25, measured on the car with `pciprobe` on 2026-12-26. The way from a decoded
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

`src/NvDspCodecs/pcipic` is C code added to the improved DSP image (built with GCC for the C64x) that sends each finished
H264BP picture over PCI. It does nothing until a program on the host asks for pictures, and
every picture still goes to the video port, so the display path is as before.

- It is one more load record of the improved image, at 0x8001be00: `build.py` compiles `pcipic.c` with GCC, links it
  against the names of the improved image (`ld -R`) and `tools/dspelf.py` appends it. Its two entries sit at fixed
  addresses (0x8001bf00, 0x8001bf20, `pcipic.h`); `pcipic_hook.c` calls them from the main code, where the four calls
  of the transfer scheduler (`NvTransferScheduler.c`) and the two calls that queue a finished H264BP picture
  (`h264bpdec.c`) go with `IMPROVED`.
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
The improved image built from C (other code for the same source: the stock functions are called by name) passed
16 of 16 seeds on 2026-12-31, longest picture 12 ms.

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

## H.264 High in the improved image

The stock decoders stop at Baseline (H264BP) and Main; CarPlay sends High. The improved image carries c64avc
(github.com/wdijahah/bmw-cic-mmi, `com/c64avc`, GPL-3.0: the improved image with it is under that licence), a High
decoder for the DM642 with hand-written C64x kernels. It decodes CABAC streams with I and P pictures, progressive, 4:2:0,
8 bit; CAVLC, Baseline, B pictures and interlace are rejected.

- The source is not in the repo: `nix/toolchains.nix` fetches it at a fixed commit (`c64avc-src`) and `build.py` compiles it
  unchanged with TI 5.1.0 `-o3`, far data. Upstream builds with 7.4.24; 5.1.0 has no `__attribute__` (defined away on the
  command line) and lacks `_mpy2ll`, `_hill` and `_loll`, which `src/NvDspCodecs/c64avc/intrinsics.c` supplies as functions
  and `c6x.h` there declares (undeclared they return `int` and the 4x4 DC transform is wrong).
- It is one more load record, 118 KB at 0x80028000, linked by TI's linker with its own run-time helpers. Uninitialised data
  is in the record as zeros, because nothing runs `.cinit` for it. `avchigh.c` is the glue; it reaches the image through
  the names in `C64AVC_USES` (`build.py`), and the image reaches it through the two pointers at 0x80028000 (`avchigh.h`).
- 0x80028000-0x80100000 has no load record, heap or symbol in the image. Whether it is unused on the car is not checked.
- `h264bpdec_process` asks the glue first. Until an SPS is seen the stock decoder runs. A Baseline SPS (profile 66) keeps
  it for the session. Any other profile frees the stock algorithm and creates c64avc: 78 KB from `heap_internal` (92 KB
  in all, shared with audio) and 6 MB from `heap_video`. When that fails, every `process` call fails.
- A NAL is decoded when the next start code is in the buffer, or when the host packet is complete (`packet_left` 0): the
  host has to send an access unit as one packet, as Android Auto does. Otherwise the call consumes nothing and sets the
  low-water mark to what is there, so the task waits for more data. A picture cut into several packets is decoded half
  when the task's read ends at a cut, and the picture stays wrong until the next key frame.
- The task drains the decoder whenever no data has come for 100 ms: it runs it with `flush` set. A CarPlay phone sends
  pictures only when its screen changes, so this happens in the middle of a stream. The glue keeps the reference
  pictures then; resetting c64avc there left the picture standing until the next key frame, which such a phone hardly
  sends.
- The bit buffer is 1 MB and its rest was moved to the front only when the read pointer was within the low-water mark
  (128 KB) of the end. A larger picture that began just before that never fitted, and the stream stood still. The
  improved image also moves it when the buffer is full to its end and the decoder took nothing.
- Pictures go out through c64avc's row callback, from internal memory by QDMA into the display frame (planar 4:2:2,
  800 wide, chroma lines doubled), and are queued like H264BP's, so the video port and pcipic see no difference.
  Pictures wider than 800 or higher than 480 are decoded but not shown.
- c64avc writes the QDMA registers itself, with interrupts off for the five writes, and waits by polling a marker copy.
- Its code runs from SDRAM through the cache; upstream keeps 59 KB of it in internal memory, which is not free here.

Tested in a C64x interpreter outside the repo, from the built image with the framework calls replaced: probe, switch,
whole and split packets, delete; 800x480 High streams come out bit for bit as ffmpeg decodes them. A picture took 6.4 to
6.8 million cycles for a quiet stream and 13 to 15 million at 4 Mbit/s, without cache misses and with QDMA at no cost, so
the car will be slower. Not run on the car.

io-media refused High before the DSP saw it (`iom play: -1 Input/output error`); `h264dec_configure.cc` on `main` lets
profile 100 through to the same codec. In the emulator with `real=on` (2027-01-01, HNav EU) an 800x480 High clip at 30
pictures a second went from `aad`'s feed through io-media to the video port: 34 pictures taken there, one every 60
frames, equal ffmpeg's in rows 8-471, colour included. The guest's screen kept the "Connecting to phone..."
placeholder, with Baseline as well: io-media's capture gets no fields from the real DSP's port in the machine.

## C units

- `layout/NvDspCodecs.units`: `address size source [flags]`, one object per file, sorted by address. The object must be
  global and named like the file. `tools/dspunit.py` strips the directives from GCC's assembly and the section's assembly file
  includes it in place of the original bytes. Alignment is dropped too: the size in the list has to be the exact size.
- GCC is for data only. GCC 16.2 (`$GCC_TIC6X`) does not make TI's code at any option tried: `return 0;` is `bnop .S2 b3,4; mvk .L1 0,a4` in
  the firmware and `b .S2 b3 || mvk .D1 0,a4; nop 5` from GCC, and TI's packets padded with `|| nop 1` have no counterpart.

## C functions

- `layout/NvDspCodecs.functions`: `address size source section [flags]`, sorted by address, compiled by TI's CGT 5.1.0 with
  `-mv6400 -g --mem_model:data=far` (no `-o`: nVidia's code is not optimized, every variable lives on the stack). The two McASP
  drivers need `--mem_model:code=far` as well.
- A file whose functions all match is listed once, as `.text`. Until then its functions are listed one by one as `.text:_name`, which
  adds `-mo` (a section per function). Some functions match only in the whole file: the assembler pads a packet with `|| nop 1` depending on
  its position. The names of the functions inside a `.text` come from `layout/NvDspCodecs.symbols`. `.const` and `.switch` sections are listed the same way, and a `.far` one whose
  address is uninitialized memory only defines its symbol.
- `.text=_name` lists one function cut out of the whole-file compile, for a file with functions that do not match yet: its `|| nop 1`
  pads are those of the whole file, as long as everything before it has the right length. `dspmatch.py --whole` prints these lines.
- `.gap=_name` gives the original size of a function that does not match yet: `tools/ticompile.py` replaces its body in the compiler's assembly by
  a gap of that size, so everything after it keeps its place and pads and can be listed as `.text=`. The image takes the function itself
  from the firmware file. Its draft stays in the source, because the compiler uses what it knows of a callee's registers in the callers; without a
  draft an empty function will do. `dspmatch.py --whole` reads these lines, `--gap name=size` tries one.
- A gap keeps the first packet of its draft, because the pads of the function before it depend on it. That packet needs the original's length.
- A gap has the alignment of its draft: if the original starts on a 32-byte boundary after a padded function, the draft needs an
  aligned loop too, or everything behind it moves. Until it has one, list the padded function before it as a gap as well.
- `dspmatch.py` masks call targets and addresses: a wrong callee or variable shows only in the image build. A `.switch` table
  refers to offsets in its function, so it can be listed only with that function.
- `tools/dspcoff.py` turns the listed sections of the object into `.word` lines and relocations against the names in
  `layout/NvDspCodecs.symbols` or of other units. nVidia's functions are only 4-byte aligned, and a branch offset counts from its 32-byte
  fetch packet, so it moves the offsets to the function's real address, as a linker does.
- `python3 tools/dspmatch.py <source.c>` compiles a file, finds each function in the image, prints its layout line and the address of
  everything it uses, or the differences (`--at name=address` for a function that does not match yet or is there twice). It needs
  one build first, for the compiler and the firmware. `--whole` compares the file's `.text` as one section
  (`--at <file>_text=address` to see where it differs).
- A `near` variable is addressed from `b14`, which is 0x809d8a60 (`STATIC_BASE` in `tools/ticoff.py`).
- A file's initialized variables make its `.cinit` section, which can be listed as well and replaces the `cinit_*.c` tables.
- `assert` is the one of TI's `assert.h`. Its texts hold the original file name and line, so name the source like the original,
  begin it with `#line 1 "<name>"` and put the asserts on their lines. The strings of a file are one `.const` section in source order: with every
  assert of the file in place it can be listed and replaces the `*_strings.c` file, also while some functions do not match yet.
- The linker sorted the files by size, and a file's functions are together in source order.
- Source shapes: `if (c < n) n = c;` matches where `if (n > c) n = c;` and `?:` do not, the operand order of a comparison shows. A
  parameter reloaded from the stack right before a call is converted there, `unsigned` to `int` for example.
- A braced `if`/`else` body ends with a debug boundary (`nop 2` before the branch); an unbraced one has the branch in the delay slots.
  Statements from one macro have no boundary between them. `x = x ^ 1` matches where `x ^= 1` does not. Register fields are written
  `(x & ~mask) | ((value << shift) & mask)`.
- Signedness steers registers through the whole function, its callers included: when only a few registers are swapped, try `int` against
  `unsigned` on locals and parameters first.
  A conversion elsewhere in the function does it too: an address passed as a pointer where the called function takes `unsigned`.
- Nested `if` differs from `a && b`. `a = b = x` loads the value once, two statements load it twice. A stray `nop 1` after a store at the end of a
  block marks a loop boundary, for example `do { ... } while (0)` over several lines.
- These pairs differ too, try both: `0 == f()` and `f() == 0`; `x ? 1 : 0`, `x == 0 ? 0 : 1` and an `if`; `i++, n++` and `n++, i++`;
  a call with and without a prototype. A `const void *` parameter copied to a local pointer differs from a typed parameter.
- A loop test that is duplicated in our code and not in the image goes away when the counter or limit is a struct member.
- `x == 0 ? a : b` and `x ? b : a` branch differently, `offset + i * 16` and `i * 16 + offset` give different registers further down.
- `register` locals stay in registers even without `-o`. `memcpy` of 16 or 32 constant bytes becomes `ldndw`/`stndw` pairs. `_extu(x, a, b)`
  with variable counts packs them itself, a hand-written `_extur` does not match.
- `mvk .S`/`mvkh` loads a symbol's address, `mvk .L 0`/`mvkh` a plain constant.
- Consecutive `.cinit` records in address order show which functions share a file.
- `if (0)` and an empty extra `case` leave code. A `switch` of 5 or more cases is a binary search.
- An `if` with an empty body emits nothing but changes registers, also far away; in the original these were probably debug checks compiled out.
  When a few registers are left, search sets of them. The conditions in our sources are guesses.
- A statement without effect after another one (`continue;`, `(void)0;`) gives a real `nop 1`.
- One variable used for two values keeps the compiler from moving an expression into later branches.
- `{0}` on a local array leaves its data in `.const`; plain assignments or a `memcpy` from an extern table do not.
- Two small tables next to each other without 8-byte alignment were one struct.

### Optimized files

- Not all code is unoptimized. The sample rate converter is `-o2` without `-g` (`-o2 --symdebug:none` in the list: it cancels the build's
  `-g`), as are the SBC encoder (0x809a2c80), DTS (0x807a2820-0x807a43a0, 0x807a9260-0x807aaa80), the outer layer of WMV9 (0x807354c8-0x807376f4,
  with data=far) and the DTCP library (0x80737708-0x8074f680, one
  file with its functions in source order): functions tried in each match. `ac3dec_wrapper.c` and `NvMixer_AudioUtils.c` are `-o3`, which emits
  functions in descending name order with callees pulled in front, so the names have to sort that way; `most_frames.c` is `-o2`.
- `#pragma UNROLL(n)` and `MUST_ITERATE` steer loops, intrinsics stay visible. A size put in a local before an unrelated store, or a value
  loaded early and used late, shows in the registers.
- Fields of different types get separate zero constants. Levels copied into locals before a loop avoid extra loop versions.
- A local pointer to a nested struct (`WmvCoreIn *in = &wmv->in;`) changes base registers: fields addressed from one base are usually a
  nested struct or an array. A pointer declared inside the outer loop fixes nested copy loops.
- Use the types of TI's headers: a size as `unsigned` keeps the mask -8 in a register, with `int` it is folded. DMA channel handles are integers.
- In runs of `p += a * b` the order of the statements and of the factors changes the schedule; a short search over both finds it.
- `==` on `unsigned long` (40 bits) is `xor` and `cmpeq 0`, on `long` a plain `cmpeq`.
- The compiler knows which registers a callee in the same file uses: compile a caller with its real callees above it.
- `(int)p + 80` is `mvk`/`add`, `(char *)p + 80` is `addk`. The operand order of a product decides `mpylh` or `mpyhl`.
- DTS needs `-mt -mh` as well: without them even functions of plain assignments differ. It uses one variable per bitstream word, `_extu(word, l, r)`
  for fixed fields and `_extur` with a stepped shift for variable ones, and multiplies as
  `_sadd(_sadd(_mpyhslu(a, b), _mpyhslu(b, a)) >> 16, _mpyh(a, b)) << 1`. `restrict` helps its filter and output loops only.
- An `unsigned` count in the struct turns `cmpgtu limit, i` into `cmpltu i, limit`. A local `end` read before the loop makes it count down. The same
  function can compile differently behind other functions: compare it in its real file.
- WMA Pro (4.32) needs `-o2 -ml3 -mt`; `-o3` makes the same code but reorders the functions of a file. Unused parameters still reserve registers.
  Minimum is `a < b ? a : b`, not an `if`; `acc = acc << 8; acc |= *p++;` is two statements; sizes are `sizeof(type)`, not a literal.
- MPEG-4 needs `4.32 -o2 -ml3 -mi10` and its files compiled whole. It uses `static inline` helpers that take a struct pointer. A callee defined
  further down in the file counts too: `mpeg4_restore_vector_row` matches only with `mpeg4_copy_rows` after it.
- Software-pipelined loops that save `csr`, clear its lowest bit and restore it are what 4.32 makes without `-mi`; with any `-mi` it does not. So `csr` alone
  does not prove hand-written assembly: try the function without `-mi` first. A conditional restore inside the loop is a better sign.
- CAL and DivX need `4.32 -o2 -ml3`, `frame_pool.c` and `buf_alg.c` also `-mt`, two DivX DMA functions `-o1`. Pointers are read after the `if`/`else`
  that picks a channel, not in the declarations. The blocks of a `switch` come out in reverse source order. A `void *` local stops repeated loads.
- Registers follow the declaration order of the locals: with 4.32 try reordering them first when only registers differ.
- `unsigned magnitude = _abs(x)`, tested against zero, gives the extra copy into a predicate register. `next = a; next -= b; next += c;` keeps the order of a sum.
- Casting a handle to another struct type loses what `-mt` knows about aliases and causes reloads. Kernels need `_nassert`, `MUST_ITERATE` and `UNROLL(4)`.
- The compiler pads so that function entries and return points do not cross 32 bytes: the place in the file and the image's offset mod 32 matter. WMA: `4.32 -o2 -ml3 -mt`.
- Loops that load ahead need `-mh<n>` with a number (MP3 encoder: `4.32 -o2 -ml3 -mh64`, from `-mh24` on); plain `-mh` is far off. Its interface file needs `-ms2`.
- `#pragma UNROLL(2)` for a loop the image unrolled twice. The order in which sums are set to zero decides their registers. An `unsigned` table index stays a value
  of its own, an `int` one is folded into the address.
- Pipelined copy loops: `restrict` on parameters and locals, pointers set just before each loop, stepped with `*out = *in++; out += 2`. Index forms gave serial loops.
- Two loads of one field: read one through another pointer type, e.g. a `void *` local cast where it is used. `lddw` on an `int` array needs
  `_nassert(((int)p & 7) == 0)`; `_memd8` gives `ldndw`. `int *p = a[i]; p[0] = 0` gives one `stndw`, `a[i][0] = 0` two `stw`. A `double` member aligns the whole struct.
- With many constant offsets the index registers `a16`-`a31`, then `a0`-`a2`, are handed out in source order, and stores of one value come out in reverse
  source order: read the order off the image. Swapping two neighbouring stores can fix an `a10`/`a11` swap in the whole function.
- MPEG-2 needs `4.32 -o3 -ml3`: callees come first, then the other functions in reverse alphabetical order, so the names must fit the image. AC-3 needs
  `4.32 -o2 -ml3`, some files `-ms2`. A run of `nop 1` up to 32 bytes marks a new source file.
- An inlined add function schedules differently from `_sadd` written directly. The base address is the array element the source mentions first. A value
  cached in a local before a `while` keeps its counters in registers. Recheck a caller once its callee matches.
- H.264: Baseline `4.32 -o2 -ml3 -mt -mi10`, Main `4.32 -o2 -ml3 -mt`. Exp-Golomb reads use a local `position` and `data`, `position` read after the marking `if`.
  Fields reached by `mvk offset; add base` are two-element arrays accessed as `[0]`. Stores in a call's delay slots stand before the call. Conditions joined
  with `&` and `|` avoid conditional loads. An empty gap function is inlined into its callers: give it a body.
- AAC: 0x8093ee00 `4.32 -o2 -ml3 -mt`, 0x80984e00, 0x809b9d00 and the interface also `-ms2`. Unlike AC-3 its loops want indexes, `out[i * stride]` and
  `window[63 - i]`, and one result computed and stored before the next. The order of `_smpy`'s operands shows. A `short` stride gives shifts and 16-bit
  multiplies, an `int` one `mpyli`; an `ext` before a call means a wrong parameter type. `error = f(); return error;` differs from `return f();`.
- `aac_interface.c` needs `-ms3 -mo`: `-ms3` makes its `switch` linear. Repeating `config->field[i]` instead of a local pointer closed `aac_channel_mask`.
  `*p++ = count++` in a nested `if` gives reloads that a separate `count++` does not. Padding can also depend on the next function in the file.
- H.264's Baseline and Main decoders share source: score a draft against both images. A field that the image reads twice for one step is `+=` on the struct
  field, not a local. `dspmatch.py` checks only the first packet of a `.gap` function: its MATCH there means nothing.
- A function next to one with a 32-byte aligned loop gets `|| nop 1` pads: it matches only with that neighbour in the file.
- `z = _mpyli(..); sum = _lo(z); *y++ = _ext(_lo(z), 0, 16)` keeps a store that `sum >> 16` drops.
- `NULL == p` gives `cmpeq 0,p` and a branch, `p == NULL` a test of `p` itself. A named local for a call's result, and the block it is declared in,
  changes registers far from the statement. A store that runs on both paths stands before the `if`.
- The element type of a pointer picks its zero register: `int` shares the loop counter's, `unsigned` gets its own, `void *` makes the loop reload the list.
- An argument register loaded from memory and untouched at a call is one more argument. `a = load; b = a` loads into a scratch register and copies.
  `x = expr; flag = 1; return x;` keeps the last store from being copied into each predecessor.
- `x = -x; x = x < 31 ? x : 31;` as two statements makes a stack temporary, as one it compares with -31. `(short)_norm(x)` keeps the `ext`. A struct with one
  member puts a `short` in an 8-byte stack slot. An inline function passed to a macro that uses its argument twice is expanded twice.
- `*out++ = *node->picture` copies a struct differently from `memcpy`. Loop pads depend on the function's offset mod 32 in its file, so a file has to start
  where the image's file does.
- Exp-Golomb reads: the reader takes the `Bitstream *`, not the address of its position. Read into an `unsigned char` local, store `value + 4` in the field and
  check the field. Each count has its own local, declared in the order that gives the registers. `!(a == 66 || b == 1)` and `a != 66 && b != 1` differ in registers.
- `restrict` on the decoder parameter and reading `chroma_qp[qp]` twice instead of through a local closed `qp.c`.
- `max = 32; if (!flag) max = 16;` gives `mvk 32; [!b0] mvk 16`, `?:` other registers. A loop bound read through a struct field with a `signed char` counter is
  read again every time, one in a local gives a counted loop. Two bytes of one struct read into locals before both are stored share the load of its pointer.
- Loads through other pointers are scheduled before the stores to a struct that is passed by value, not before those to one passed as `&copy`.
- The pending map typed `int (*)[3]` (Main `int (*)[4]`) in the struct, not only in the function, closed `h264bp_delete_gap_frm_mmco`. Main's `PictureBuffer` has 84 bytes.
- The image is older than libavc 2015: where a libavc comment describes another form (packed weights in `form_pred_weight_matrix`, the index formula of the implicit weights),
  the image has that one. Motion vector indexes are 16-bit in the image, 32-bit in libavc.
- Take libavc's exact signedness first: an `unsigned` parameter with `(int)` casts and an `int` for a value read from an `int` field took `do_mmco_buffer` from 8 to 470
  exact words without another change. `if (i == n && gaps) .. else if (i == n)` branches differently from the nested form.
- A `void *` local cast at every use stops the compiler from building one shared base for two fields far from the pointer. A callee's `short` parameter gives an `int`
  counter one sign-extended copy that is reused; the callee's own code stays the same.
- A struct of two `short` gives `*+p(2)`, `array[1]` an `add 2,p` first. `x += y` loads `y` first, `x = y + x` loads `x`. A `const` array with an initializer inside a
  function is copied from `.const` with two `lddw`/`stdw` pairs.
- An `unsigned` field read into an `unsigned short` local gives `ldhu` with an address add for offsets above 62, an `unsigned short` field a hoisted index constant.
  Locals set after an early `return` choose the load registers by their order. `(mb_y != 0) * margin` gives `mpysu`.
- A compare with an unsigned constant, `x == 5u`, is not shared with a later `x == 5`. An `unsigned short` stride assigned to an `unsigned` variable gives `mpyhlu` and `mpyu`.
  A draft that is much too short lacks logic: read the image's branches before trying forms.
- `_nassert` on the pointers' alignment and `#pragma MUST_ITERATE(64,,64)` with a `short` counter make 4.32 unroll by 4 and use `lddw`, without an `UNROLL` pragma.
  A result set at the end of a long `else`, not before its branches, saves a register and merges the return paths. `old = n; n++; if (c) n = old + 2;` keeps the add of 2.
- `int n = pad * width;` in a local before the `if` keeps `(height - 1) * width - n` from being folded into `(height - 1 - pad) * width`.
  `(unsigned char)(x >> 4)` gives one `extu`, `unsigned char b = 1 - flag; if (b)` a `sub`, `extu` and branch.
- One file, several sections: a function can sit in another section than its file mates by `#pragma CODE_SECTION`. The caller then keeps values in `a16`-`a31` across calls to
  functions defined above it, which a separate file never does. High registers live across a call name the file the function belongs to. Confirmed on 0x809326c4 and 0x80935820.
- A function that does not start on a 32-byte boundary shares file and section with the one before it: the linker aligns every file's section. `drafts/dsp-neon-layout/files.md` (outside the tree)
  lists the probable original file of all 520 H.264 functions. One file each in both decoders: concealment (`conceal_frame.c`); output window with the deblocking reference;
  output rows with the picture deblocking. In Main also the direct prediction with 0x809cad00 and 0x809cde60-0x809ce35f, and `h264mp_inter_predict` with `copy_block_rows_mp.c`.
- Testing a function behind a `.gap` one whose draft has the wrong length: pass `--gap <function>=<real size>`, else it sits at a wrong position.
- Resetting a motion entry in the order `mv[0]`, `mv[1]`, `unknown_6`, `unknown_5`, `unknown_7`, `ref_idx` gives the image's stores. A second `if` for a choice that depends
  on both indexes of a block loop, not an `else` of the first, closed `h264bp_process_intra_mb`; so did `unsigned char`, not `unsigned short`, for its flags.
- `(&slice->default_list_size)[1]` differs from a second scalar field. libavc's picture copy `ih264d_insert_pic_in_ref_pic_listx` is a function of its own in the image,
  but the list functions assign the struct directly.
- `cmpltu` with a negated conditional move is `a < b ? a : b`, `if (a > b) a = b` gives `cmpgtu`. An unsigned zero-trip test on `unsigned short` bounds means an
  `unsigned` loop counter. A statement on both paths of the loop's last `if` stands before it: the image has a copy in the delay slots.
- `-o2` normalises operand order of `+` and `*`, index against pointer, named subexpressions and `>` against `>=`: vary statement order, types and `?:` instead.
- Positional scores mean nothing while the lengths differ: align the instructions with registers masked instead.
- An aggregate initializer without its last member loads that byte from `.const`. A conditional load written before an unconditional one keeps the compiler
  from merging the two.
- Tables of pointers: a plain `t[n] = X;` list in ascending order. Each `case` has its own locals, also its own loop counter. Stack objects are declared in
  address order. A caller-saved register that stays live across a call means that the callee is in the same file. An `int` flag can become 0 and -1, an
  `unsigned char` stays 0 and 1.
- Line numbers can change 4.32's code at `-o2`: a function that matches alone but not in its file may need `#line N` before it (`dpb.c`, where Baseline and Main
  need different ones) or fewer lines above it. Why is not known.
- The operand order of a comparison is kept. Stores in the delay slots of a zero-trip branch are unconditional in the source.
- `int` or `short` for a callee's parameter decides the caller's spills and stack size. Storing to a parameter instead of a new local can fix a register swap.
- `*out++ = a; *out++ = b;` with the inputs stepped per pair gives `stndw` and a shorter prolog. A negated step in a local, `p[neg_step * k]`, keeps the multiply in
  the loop. `_abs(x)` and `x < 0 ? -x : x` keep two `abs`. `status = 1; goto done;` gives the image's merged return blocks.
- A function that does not start on a 32-byte boundary needs its real position while searching: `-mo` alone puts it at 0 mod 32 and changes the `|| nop 1` pads. Append it to the
  file before it. Locals of a repeated decode sequence in a block inside the loop, as a macro would have them, restore the image's stack size and most of the order.
- `_norm()` returns `unsigned`: keeping its result in an `unsigned int` moves the pointer arithmetic after it to the other side. A pointer to a struct of two small fields gives cleaner
  addressing than a two-dimensional array.
- A `short` local passed as `(unsigned)x` to an `int` parameter closed `aac_state_move`. An inline helper that writes through a pointer to a field keeps the store and the reload that
  the compiler otherwise merges. Loading the source fields into locals before storing them keeps the return address load out of a `case`. Zeros for pointers and for integers get separate registers.
- `(Type *)(handle + 1)` keeps the origin of a pointer for `-mt`, `(Type *)((int)handle + 4)` loses it.
- AAC's original files: 0x8093f740-0x8094109f is one (`aac_window.c`, the Huffman decoder, `aac_read_scale_factor`); `aac_interface.c` spans 0x80987b80-0x809884bf and the `aac_alg_*` functions
  of `.text`; `aac_core_attach.c` and `aac_bit_buffer.c` are one; `aac_state_size` is the end of `aac_state.c`.
- `x * 16 + y * 16 * stride` with `unsigned stride`, `x` first, keeps the 32-bit multiply; `int stride` or `y` first is factored. One local per stride, not one reused.
- The sign of a struct field's type decides over an `extu`, and with it how many registers a callee uses and whether its caller in the same file matches: `short mv_indices` closed
  both `.text_mbaff` functions. A parameter as `unsigned short` keeps the compiler from sharing its register with an `int` argument.
- `== 5u` in the outer test and `== 5` in the inner one are not merged. Neighbouring array elements are stored with `stndw`, separate fields one by one.
- Spill slots are numbered in the order of their first store. Calls with seven or more arguments use `a10`, `b10`, `a12` and `b12`, so nothing that lives across them
  is there. A `void *` parameter read into typed locals keeps the pointer in two registers. A nested member, `mb->position.x`, is not hoisted over an `if` with a
  store in it, a direct one is.
- Score a `.gap` function with a pipelined loop in its file, its `.gap=` line taken out for the run: alignment pads hide the real score. `while (count-- > 0)` on
  the parameter with `*out++` differs from an indexed `for`. Locals of an inner block get other registers than those of the function.
- Flags behind a pointer to their own struct are loaded twice before the first store. One counter shared by an inner and a later loop, `int i, ch;`, fixes the
  order of saved registers. An expression written in both arms is computed twice, a local set before the `if` once. `(table - 11)[i]` folds the constant.
- A `short` local instead of an `int` cast at each use can turn a register tie. A scalar shared by two loops and an accumulator declared inside the second change the
  registers of both. `int step = windows << 7;` before the loop keeps the shift where the compiler would reuse another 256 for a multiply. `_extu(word, l, r)` with
  variable counts packs its field like the image, a hand-written `_extur` does not.
- A loop whose pointer and counter registers are swapped wants its own counter, declared first. Interface functions use one local cast to the extended type, not a
  cast at each use. A field read through a second form of the expression is loaded again. `x * 512 + x * 256U` keeps two shifts, all signed becomes one multiply.
  `if (x == 1) a = 1; else a = 0;` gives two conditional stores, `?:` a compare.
- One address may have several names in `layout/NvDspCodecs.symbols` (`address name alias...`): the linker's section start symbols share the address of a function.
- Three pointer fields and an array of three pointers give other base-pointer code: the array's address is kept in a saved
  register, single fields are addressed from the struct. It also changes the frame size (`h264mp_get_frame`).
- `x = a >= 5; if (b) x = -1;` compiles without a branch, a nested `?:` with one.
- A pointer declared in the block around a loop instead of inside it matched `h264mp_slice_p` and most of `h264mp_slice_b`.
- With `-mt` a store through a cast into an `unknown` byte array stops loads from moving above it; a typed field does not. Type
  the fields before judging the schedule.
- Neighbouring array elements are stored in pairs (`stndw`) from a shared base, separate fields one by one. `arr[i][k]` gives
  `*++p`, `p++` gives `*p++`.
- `restrict` on the decoder parameter changes spill slots and registers even in functions without pipelined loops (`h264mp_decode_recon_tfr_nmb`).
- An `unsigned` passed to an `int` parameter inside a loop is converted before the loop and kept in a stack slot of its own: a slot
  too many points to a prototype with the wrong sign.
- Declare every parameter the caller passes, also unused ones: a missing one frees its register at entry and changes the whole
  function. Check the number of arguments of callees at their call sites too.
- `*p = a; p += 4; *p = b;` through a `restrict` pointer gives `stw *++reg(4)`; two indexed stores do not (the MBAFF chroma counts).
- Declaration order and assignment order act separately: declare first, assign in statements, and search both. That took both edge row
  functions from 39 words to 0; with initialisers in the declarations nothing moved.
- The multiplies show what the compiler knows of a variable: `mpylhu` and `mpyu` for a stride known to be 16 bits, `mpylh` twice and `mpyu`
  for one that is not. One `unsigned stride` that holds `width + 2`, then the luma and then the chroma stride gives the image's mix in the
  concealment functions, and the second computation of the Cr offset.
- An expression the image computes twice may be a macro with a cast (`(width >> 4) + 2` in 0x809232b8).
- For a near miss, a search over generated sources that differ in structure (where an address is computed, which values are shared) found
  in seconds what thousands of order changes had not (0x808fe900). Compile it at its real position, with the next function behind it.
- A function without any loop keeps `p++` as separate adds; one loop anywhere in it folds them into offsets from the base.
- Copying a struct of 4-byte alignment calls `__strasg`, one of bytes only `_memcpy`.
- With `-mt` a store to an `unsigned char` array element makes the compiler load other fields again, a store to a single `unsigned char`
  field does not (`mb_dim[2]` in `h264mp_init_output_window`).
- `[!b0]` before `[b0]` in the overlay functions is a question of aliasing: a pointer parameter called with `&copy` and
  `OverlayRecord * restrict records` give the image's order. A struct passed by value is copied in the callee, which the image does not do.
- A register swap can mean that the original used an existing local again: in `h264mp_control` the variable of `mid_frame` later holds the
  NAL type, a new variable did not match.
- Compare up to the last instruction of a function: a final `mvk 0,a4` means `return 0`. `h264mp_process_intra_mb` as `void` had a register swap
  far away from it. After such a correction try again what was ruled out before it.
- Pass an expression (`chroma_blocks >> 4`) instead of updating the variable first; see how matched functions call the same helper.
- To find the cause of a swap, score only the bad region and try every single edit, also ones that change the meaning.
- The order of `case` blocks has no effect; `||` and `|` give different operand order; clamps are nested `?:`.
- `restrict` on `col_info` (and on `parse_mb_data`, `cur_mb_info` where they are written through) decided all four P and B macroblock parsers of Main.
- A callee in the same C file, also in another section, tells the compiler which registers survive: 0x8097f278 leaves out the copy of `decoder` to `a4`
  only with 0x809d2860 in its file, and too large to be inlined.
- `const int` for `unsigned` as an index swaps base and index in byte table loads (`*+base[idx]` for `*+idx[base]`).
- In the CAVLC parsers `position = bits->position` is loaded again only before the first `READ_LOCAL_SE()` of a block.
- Main's `h264mp_*_run` names are the run addresses of the overlay sections (`overlay_sections_mp.c`), not what the first function in them does:
  `intra` is `ih264d_decode_spatial_direct`, `inter` `ih264d_decode_temporal_direct`, `chroma` and `luma` `ih264d_mv_pred_ref_tfr_nby2_bmb` and `_pmb`.
- The functions that loop over a batch of macroblocks need `restrict` on all pointers stepped in the loop (`dec`, `mb_part_info`, `part`, `cur_mb_info`, `cur_deblk_mb`).
- DM642 forms that libavc-2015 does not have: `mc_wd = (part_wd << 2) + 5`, `(part_wd << 1) + 1` for chroma, `tmp_mv_x -= (mv_x < 0)`.
- An array element and a named field are not the same to the compiler: 0x808ec9a0 needed `state` as a struct with fields, `h264mp_alg_control` an array.
  Take the types from matched neighbours first.
- Loads grouped before the stores mean `restrict` on the source pointer; locals for the loads give the length but not the code.
- To use a random search, list which choices produce one wanted instruction and fix those: 0x808ec9a0 went from 39 words to 0 that way.
- The place of a declaration (function, block or `case`) decides registers as its order does. A narrow callee prototype changes the caller.
- A value computed before a call and used after it takes a saved register and can spill another variable: `group = groups - 2` before the `memset`
  gave `h264bp_parse_slice_groups` its length. An address kept through a function is a local pointer to the field, and its type picks the side.
- Neighbouring halfword stores merge into `pack2` unless the value goes through a temporary.
- Typed searches also find code with a wrong meaning: read the winner before building on it.
- A missing parameter in a callee's prototype changes the frame of the caller: `h264mp_deblock_edge_v` has a ninth one in `a12`. Compare which
  argument registers a callee reads at its entry, not only the call targets.
- A missing statement can look like a register swap: `next_display_order++` in the buffer manager's control function.
- `ptr - (stride << 2)` folds into `subaw`; a local `stride4 = stride << 2` used in both arms gives `shl` and `sub`.
- Constants moved out of a loop are kept apart by type: `0u`, `0`, `NULL` and `0.0F` each take a register, as do `0xffffffffu` and `-1`. That closed 0x8091d1d8.
- Independent stores in a row usually come out in reverse source order. Accesses share a base register only inside one basic block of the source.
- Hand-written, not to be drafted: `h264mp_filter_run` (`ih264d_fill_bs1_16x16mb_pslice`), 0x809ca740 (`_bslice`), `h264mp_direct_run` (`ih264d_mvpred_mbaff`),
  `h264mp_iq_run` (`ih264d_mvpred_nonmbaff`), `h264mp_cabac_residual` and `h264mp_cabac_luma_dc` with the loop at 0x8097d16c. The signs: `mvc csr` at entry and
  exit, `b14` used as a plain register, `mpy 0,r,r` for zero, no compiler stack frame.
- With only register ties left, permute independent early statements and declarations together: that closed `h264mp_cabac_run` and `h264mp_luma_run`,
  where declaration orders alone had failed. While the length differs, count the instructions that differ without registers and order, not the positions.
- Take `restrict` from the prototype a matched caller uses: on `dec` it took 0x809caf80 from 70 other instructions to 11. A local `restrict` copy of a plain parameter did nothing there, but took `sbcenc_analyze_4_subbands` from 16 words to 9.
- libavc's `i1_` fields are signed, its `const` declarations with initialisers belong at the head of the function: they place the spill slots.
- The strongest search so far: a template written by hand with alternatives for each phrase, combined by crossover (`dsp-opus-aac-sbc`). It closed
  `sbcenc_matrix_8_subbands` after 6,700 forms without gain. Assign every local in it, or winners read uninitialised values.
- A field the image loads twice with no store between is a `volatile` read: the state read through `(volatile AacObject *)object` into a local right before the call closed
  `aac_control`, a `volatile` instance pointer `aac_alg_free`. A store placed before a load through another pointer means that pointer has no `restrict`.
- Rank drafts by the instructions that differ without registers first; when few are left, permute the statement order. Retry ruled-out spellings when the base has improved:
  in `sbcenc_pack_frame` a mask's operand order in one loop changes registers in another.
- `if ((x = y) == 0) x = z` differs from two statements, and `return CONST` from a result variable. The order of field initialisation decides the store groups.
- Search several structural choices together: 0x808fa258 went from 109 differing words to 0 that way, where single changes had failed.
  Continue from the best source, not from random ones, and score a long function one window at a time.
- Compare the call targets with the image before a search: the masked score hides a wrong callee.
- An `int` field compared through an `unsigned` cast keeps the stored value apart from the local (`[b1] cmpltu` for a plain `and`).
- `half * 8 + half * 16` gives `extu` and `addah`, `half * 3 << 3` does not; `((w + 4) & 0x1ff) / 4` gives `extu 23,25`.
- Reading `*p++` into a local `unsigned char` first avoids reloads in filter loops with several taps.
- Identical code at the end of two branches is merged: write it in both. The picture field block in each branch took `h264mp_get_frame` from 220 to 61 words.
- A conversion in its own statement (`x = READ; x = (signed char)x;`) settled two distant register regions in 0x8098f5c0. So can a field read through another
  pointer type (`pool = *(void **)&decoder->buffers`); search statement and declaration orders again after such a find.
- `!(x < 5)` gives `cmpgt 5,x` and `xor`, `x >= 5` gives `cmplt 4,x`. A function pointer loaded into a local before a store keeps that load first.
- Move independent statements at random across the whole function, score only the bad region, then repair the rest: it closed `h264mp_decode_slice`, where a store order far away
  decided the registers. When one of a Main and Baseline pair matches, try the other at once.
- A swap of two callee-saved registers can come from a redundant copy: read the field once after the `if`, not in both arms (`h264mp_end_of_picture`).
- `int x[2]` and two `int` fields give other registers in the whole function. Compare the set of instructions with their stack slots: the right length can hide the wrong structure.
- Registers that one arm of a branch leaves unused show a wrong argument list: `aac_state_decode` has four parameters, not five (`aac_process`).
- Try the natural field order first, the same in both branches, before a search over orders: it closed `aac_alg_init`. `x != 1 && x != 0` and the reverse give other compare registers.
- A search over statement orders has to check that a variable is set before its use.
- Fix wrong or missing instructions first, then order, then registers: 0x80902de8 stayed near 200 differing words while its wrong instructions went from 243 to 0.
  Make each source decision a switch, search the combinations and look which switch brings an instruction of the image (`tokscan.py` in `dsp-opus-deblock`).
- `p += n` as a statement gives other registers and spill slots than the sum inside an argument. A value shifted back into its own register is one reused variable.
- Functions that follow each other with an open end pad belong in one file: `edge_v`, `edge_h` and `deblock_mb` in both decoders.
- A `void *` parameter cast into a typed local, as libavc does, stays in its own register for the first load, a typed parameter does not (`h264mp_init_decoder`).
- An `int` function that returns its last call's result restores its registers in another order than a `void` one (`h264mp_alloc_static_buffers`).
- `slot = 1 - slot` on a byte folds the cast into later shifts, a second variable keeps it. Two adjacent bytes read through a pointer to a small struct share one base.
- A search over types and orders helps after a structural fix, hardly before one. Cut statements out to see what triggers an instruction.
- A loop that runs once is removed but still changes stack slots, registers and whether two byte stores merge (`aac_state_decode`).
- `short` or `int` parameters of a callee change the caller's schedule; the callee's stack loads (`ldh` or `ldw`) show which is right.
- A register kept live across a call means the callee is defined earlier in the same file: `aac_work_buffers` belongs in `aac_state.c` ahead of `aac_state_start`.
- Check a better score against the image's loads before building on it: a volatile read or another expression can score better and be wrong.
- Try every merge of two local variables by script (`menum.py` in the drafts of `dsp-opus-levers`), under a minute per function: one byte for the SPS id and the bipred mode closed `h264mp_parse_pps`.
  A merge of two variables that live at the same time can score better and be wrong: `h264mp_copy_rows_strides` at 7 words, `h264mp_extend_side` at 179.
- An array member keeps a load inside a loop where a plain field is moved out.
- All variable merges were compiled for the H.264 near misses (parse_sps, do_mmco_buffer, 0x8097f278, 0x8097bee0, `h264bp_init`, get_implicit_weights, `h264mp_create_buffer_pool`, both extend_side,
  0x8099b368, 0x809068e0, both read_bits, alg_control, control, 0x8098d8a0, cabac_init_contexts, copy_rows_strides, deblock_fetch_row, slice_b), and `restrict` on all but `h264bp_read_bits`; neither closes them. slice_b and `h264mp_extend_side` had little other work.
- Count wrong instructions without registers and sides first: `h264mp_init_output_window` had 21, not 87.
- A field loaded before a call and used after it is a local in the source. Loads from a struct into locals come out in reverse source order, and the spill slots follow, so the order can be read off the image.
- Where a byte is read among the other struct fields decides whether its load is repeated in every branch before the join.
- Two drafts that differ only in order: cross them segment by segment, about a minute shows whether they combine. The order of prototypes had no effect in 0x808f87d0.
- `T *p = (T *)(int)argument;` stays a real copy, where a plain copy or a `void *` parameter often changes nothing, and decides which variable keeps a register: three of them took `aac_decode_block` from 12 words to 0
  (`sub.py` in the drafts of `dsp-opus-aac-6` tries every subset). `aac_noise_read` needed a `const void *` parameter, a typed local and a declaration in the inner block together, none helped alone.
- Reading a field again for one call argument instead of its local can swap two long-lived registers. A second load right after a store through another pointer means the source reads the field again.
- Check callee prototypes against the matched definitions: `h264bp_mb_run` has four parameters. A local whose address is passed needs exactly the parameter's type, a wrong one changes registers far away.
- One zero register stored to fields of different sizes, last field first, is `a = b = c = 0`: it gave 0x808ebf00 its exact length.
- Conditions joined with `|` are separate flag statements and their order counts, as does the order of `&&` terms evaluated without branches.
- Try the setup block and the loop tail together: in `h264bp_decode_p_mbs` single changes were worse, the right pair went from 18 words to 1.
- A copy through `(int)` of a `restrict` parameter behaves partly as `restrict`, partly as a plain pointer: it closed `h264mp_parse_pmb_cabac`. Run the copy subsets on older drafts too, not only the best one.
- With a wrong length or structure, rank drafts by wrong instructions, not by words. Scores hide relocations: compare call targets and constants with the image by hand, and check better forms for compiler warnings (unset variables).
- A register swap across a whole function can depend on how often one pointer is used. A field's address kept in a struct pointer set at the start gives two loads of the table.
- A search over statement orders needs a dependency check, or it moves a store past the struct copy that reads it (`mv.py` in the drafts of `dsp-opus-copies`).
- Score whole functions only: leaving out branches changes the registers. One wrong instruction in a branch disturbs the registers of all others, so finish the instructions region by region first.
- With several register ties wrong, keep the best form for each combination of correct regions and breed from all of them (`elite.py` in the drafts of `dsp-opus-aac-7`); climbing on the word count gets stuck.
- The same calculation twice in the image can be both arms of an `if`/`else`. `add old,2` after an increment means the source kept the earlier value in a variable of its own.
- Declaration order counts in functions with many locals: in `h264mp_form_mb_part_info` 150 random orders gave 149 codes. Start from libavc's own source with its declaration order and climb on that order alone
  (`dc.py` in the drafts of `dsp-opus-merge-2`): 538 wrong words went to a match in two short runs, from a draft that scored worse than the best one. Small functions give only 2-9 codes.
- Try `restrict` on local pointers: `PredictionInfo *restrict pred` cut the wrong values there from 324 to 43. So does the place where a local is assigned: `cur_slice` after `pred`, not in its declaration.
- Fix the start of a function first, one register there changes all that follows. Spelling rarely matters: 1,024 forms of expressions gave 4 codes.
- An address computed with `mvk offset; add base` can be a field that is an array read as `[0]`: `buffers[1]`, `row_deblock_infos[2]`, `last_above_motion`. A sweep over the shapes of all used fields takes 2-20 seconds.
- `right = rest ? 4 - rest : 4; left = rest ? rest : 4;` gives a spilled `rest` and predicated copies, an `if`/`else` does not. Trust such an exact pattern over the score, which first got worse.
- `unsigned char` block sizes show as hoisted conversions and set the frame size. A counter loaded without conversion and cut to 16 bits at its use is an `int` with casts. A base pointer loaded again was changed by the source (`target += position`).
- Try 100 random declaration orders first: if all give the same code it does nothing there (parse_sps, do_mmco_buffer, 0x8097e9e0; cabac_init_contexts gives 6 codes).
- A value kept on the stack is loaded again at every use: repeated loads from the stack are the register allocation, not a source form.
- A field read or stored through an integer address, `*(signed char *)((int)p + 201)`, changes which constants stay in registers over a call: most of the gain in both `get_frame`. Constants are numbered over the whole
  function, so a store order in one branch changes registers in another. Reading through a local pointer with one spelling folds the offset into the base, mixed spellings keep the pointer.
- A byte stored once and read back from the stack: store it through a `volatile` access and read it plainly. It brought 400 words of 0x80935820 into line.
- Small levers: a `const` local pointer to a member, the place of an initialisation, `a - b - 1` against `a - (1 + b)`, parameter types of callees.
- An unexpected base element (the samples addressed from element 2) can mean that a stepped index had a second use, such as a store that a later one makes dead. Look for that before trying read orders.
- Indent drafts: `body()` in the search tools ends a function at the first `}` in column 0.
- Take the statement order from the reads and stores in the image, one statement per line: it closed `h264bp_read_pcm_mb` in 15 forms after 10,000 others. Line-based climbs cannot reorder statements that share a line.
- `addaw` and then a store at offset 0, next to indexed accesses, is a pointer variable that is stepped or reused. `(unsigned)x` in one use of an `unsigned short` index and `int` in another keeps the address from being shared.
- Before noting that a header change has no effect, check that the changed header is the one compiled.
- Read the interlisted assembly (`-n -os -on2`) before varying spellings: forms the optimizer folds into one tree give the same code. Cut a large function down while the tie still shows, it compiles five times faster.
- When a base address points into the middle of an array, try mentioning that element first. An `unsigned` inline helper can regroup a sum, so compare the instructions too.
- A byte kept on the stack is stored and read with different types. If a slot and its index share a register, the source overwrites the variable: both were the slot block of 0x80935820.
- A callee in the same file affects its caller only through the registers it overwrites: any draft with that exact set will do while searching the caller.
- An array or separate fields in a struct on the stack decides where stores land, 100 instructions in 0x808f1a00. Spill slots are permuted within a block, compare what writes each (`slot2.py` in the drafts of `dsp-opus-deblock-3`).
- Search callee parameter types together with the types of the locals; apart they showed almost nothing in `h264mp_inter_predict`. Repeat searches ruled out before a structural fix.
- One inline helper per branch of a large decoder: flattened into one function `aac_huffman_decode` went from 148 wrong words to 863. Give the result of `_norm` its own variable.
- The scope of a value variable (function, loop, inner block) can fix other branches. If registers of a later part are allocated too early, write it inside the loop and reuse the variables there (the escape code, 300 to 181).
- An inline bit reader that takes the buffer gives other registers than one that takes pointer and position.
- Halfwords at offsets divisible by 4 beyond the short range get a separate add even as scalars, so that alone does not mean an array. Neighbouring arrays share a base, scalars do not.
- An extra stack slot in a loop can be a callee parameter of the wrong sign or one variable for two values. A slot shifted by 4 inflates the count of wrong instructions.
- Stores of equal constants come out in reverse order. The register side of a group of loads shows the source order better than the order of the loads. An `int` in `(short)x * (short)y` keeps the raw value, a `short` adds an `ext`.
- Where a flag is stored decides the shape of a function's end: try its place before the order around it.
- `aac_huffman_decode` matched with one quad and one pair helper that take a sign flag, as in libxaac, and `entry` declared after the variables of the lookup: prefer libxaac's split into helpers to one per branch.
- The same index computed twice: copy the table entry into an `int` and an `unsigned` variable and compute it from each (`aac_read_scale_factor`).
- A false parameter type that fixes registers can stand in for a missing parameter (`h264mp_inter_predict`).

### Parked

- `monitor_task` (0x807a5f30, `monitor/NvModule_Monitor.c`): 27 of 618 words, load order and registers in its two
  `transfer_scheduler_channel_create` calls (cases 27 and 28). The scheduler's real prototypes, other types of the request, the locals and
  `host_queue_write`, and casts did not help. With `host_queue_read` taking an `unsigned` address case 27 gets the order case 28 has, so a
  conversion before case 27 is probably missing. Not tried: the queue argument, `SEM_pend`, `codec_slot_*`.

Words that differ of the function's length, best draft:

| Functions | Differs |
|---|---|
| `dtcp_task`, `monitor_task`, `wmaprodec_process` | 2 of 1491 (`b4` for `b5` in case 4004), about 9 (registers in case 27 and in the second `transfer_scheduler_channel_create` call), about 6 (first product of `output_bytes`). 400, 4000 and 5000 sets of empty `if`s tried |
| `most_unpack_frames` | compare with `-o3 --symdebug:none`: only that inlines `most_stereo_byte` and `most_surround_byte`; `a4` and `a5` swapped in the two 512-sample loops. The file stays `-o2`, which its other functions need: `-o3` orders and pads them differently |
| `ac3dec_setup`, `ac3dec_process` | not close: the stack layout of `ac3dec_setup` agrees, 6000 statement orders tried; `ac3dec_process` is a first draft of 830 instructions for 818 |
| `src_polyphase_open` | 3 of 194: the constants 39 and 1 load in swapped order. 690 statement orders tried |
| `src_filter_3ch`, `src_filter_5ch`, `src_filter_6ch` | 7 of 260 (an extra copy of `sum[1]`), 14 of 274 (setup before the loop), 6 of 313 (two register pairs swapped) |
| `src_linear_process`, `src_process` | not close; the image loads `taps` in `src_process` only after the test for the linear path. 75 and 45 more forms tried |
| `mixer_mix_to_stereo` | registers and order of the level loads and alias checks |
| `wmv_dma_init`, `wmv_dma_start_2d`, `wmv_copy_frame` | 10 of 207 (`a6` and `a7` swapped in the copy loop), 18 of 144 (`b7` and `b9`), 19 of 321 (pointer updates at the end of a row) |
| `wmv_control`, `wmv_process` | 109 of 177, 126 of 171: the image tests pointers with `cmpeq 0,ptr`, our code moves them to a predicate register. 410 forms and 75 option sets tried; `BN_uadd` in the DTCP library has the instruction and matches |
| `wmv_alg_alloc`, `fn_80736e60` | 30 of 232 (`a10` and `a11` swapped); 198 of 293: the image keeps the handle in two registers, a second pointer of another type does not give it |
| `dts_read_header`, `dts_output` | 70 of 658 (`mpysu` where the image has `mpyu`; `_mpyu(x & 31, 32)` gives it but moves the constant), 107 of 535 (`out` moves from `b4` to `a9`) |
| `dts_dequantize`, `dts_read_samples`, `dts_read_subframe` | 265 of 585, 142 of 352, 202 of 959: spills and registers. `-o3` scores the same |
| `dts_synthesis`, `dts_synthesis_init` | structure close, channel bases and spills not |
| `sbcenc_pack_frame` | draft in `dsp-opus-aac-2`: 8 of 848, registers only, all in the last loop: `a4` and `a5` swapped for the two terms of the sample sum, `a7`, `a31` and `a6` in the first byte's mask; 2,500 forms. `unsigned n` pulls the `else` that stores 0 into the delay slots (casts on a signed one do not); the compare and the last shift count stay signed; 4,000 forms more in `dsp-opus-aac-3`: reusing the sum's variables gives its registers and swaps `frame->subbands` and the mask; `dsp-opus-sbc`: all 198 merges, 540 combined forms, every single pointer copy and `restrict`; 150 declaration orders give 83 codes. The draft in `dsp-opus-aac-2` is not indented and the tools cut it short, use the copy there; `dsp-opus-sbc-2`: no gain. `_extu(au, 32 - n, 32 - n)` as the first mask fixes `a7` and `a31` there, two reused variables fix the sum; in both `frame->subbands` then lands in `a6`, not `a5`, one tie that nothing turns alone. 1,000 declaration orders, all 125 spellings of the masks, all pointer copy pairs, 161 splits, 1,570 forms of the last loop cut out |
| `sbcenc_analyze_4_subbands`, `sbcenc_analyze_8_subbands` | `dsp-opus-sbc`: 9 of 104, three swaps of registers or slots; 21 of 125, the sample pointer in `b17` for `b8` and sample 4 loaded before 3 at 0x34-0xa0. Each sample is `state->position[ch] = --position; state->X[ch][position] = pcm[n];`, written out, with a last store of `position`; 9,000 forms of loops, temporaries, helpers, parameters; `dsp-opus-sbc-2`: no gain in 3,200 forms. The base is simply the sample the source mentions first, sample 2, but forms built that way are worse (22 and 58). Neither BlueZ's `sbc.c` nor Android's encoder is the source |
| M6 cipher (0x807c15c0, 0x807c1b4c) | about 98 instructions, mostly scheduling, with `-o1 --symdebug:none`, inlined helpers and ten written-out rounds. `-o2`, `-o3`, unroll pragmas and 35 option sets do not fit; decrypt barely tried |
| `check_revocation_list`, `check_revoked_ids`, `check_revoked_ranges` | 79 of 97, 25 of 89, 16 of 145 the same. They share a byte reader: the image loads `*left` before it stores `*shift` and does not reload the shift. Inline helpers, `restrict` on each pointer, cached counters, signedness and update orders tried |
| `m6_round`, `ecdsa_sign_with_nonce`, `ecdsa_sign_with_key` | 22 of 23 (operand order of one add), 130 of 134 and 162 of 166 the same (two registers swapped) |
| `ec_key_from_words`, `fn_8074bb88`, `fn_8074cc4c` | 128 of 160, 69 of 77, 43 of 49 the same: registers |
| `fn_8074c080`, `fn_8074d000` | saved registers: retry once `fn_8074758c`, `fn_80745aa0` and `fn_8074cd10` match |
| `next_content_block`, `init_slots`, `init_ctx_pool`, `fn_8074c9ac`, `fn_8074e8c0`, `fn_8074cd10`, `fn_8074ea68`, `BN_div_word` | not close |
| `fn_8074b4ac`, `fn_8074c940`, `fn_8074d2e0`, `fn_8074ddec` | empty; the last two not started |
| `mpeg4_parse_visual_object`, `mpeg4_parse_visual_sequence` | 15 and 2 words, two saved registers swapped; declaration order, control flow, `restrict` and options tried |
| MPEG-4 0x80767044, 0x8076433c | only padding: need 0x807667a0, 0x80766c98 and 0x80766ed8 in the file |
| MPEG-4 0x807692b4, 0x809bcfe0, 0x809bc2dc, 0x80980ea0, 0x80984800, 0x80766c98, 0x807699e0, 0x8076c4e0, 0x8096a300, 0x8096de60, 0x8076c0a0, 0x8076c6c0, 0x8076c8e0 | registers, load order or unrolling; 10 of 79 words at best |
| `cal_queue_set_buffers`, `cal_process_input`, `cal_idma2_init` | 1 of 22 (operand order of an add), 3 of 25 (one compare), 7 of 36 |
| `cal_extended_error`, `cal_free`, `cal_alloc`, `cal_set_ports`, `frame_pool_find_free` | 24 of 34, 69 of 144 (alignment loop and a register swap, `cal_alloc` the same), about 65, 16 of 43 |
| `cal_find_scratch`, `cal_next_command`, `cal_run_commands`, `cal_dequeue_buffers`, `cal_init` | not close; 50 and 60 forms tried for the first two. `cal_process` and `cal_control` are empty |
| DivX 0x8078f020, 0x809a7ef4, 0x809a8080, 0x809a8174, 0x8078f46c, 0x809c7868, 0x809c8260, 0x807911e0 | table base registers in the VLC loops, schedule, store order; the loop of the last one is not pipelined in the image |
| `wma_next_offset`, `wma_read_frame_size`, `wma_alg_init`, WMA 0x80752220 | `a10` and `a11` swapped; 5 words of load order; 23 of 176 at the end; 6 words in a struct copy |
| `wma_set_window_step`, `wma_place_samples`, `wma_control`, `wma_process`, `wma_decoder_reset`, `wma_get_samples`, `wma_decoder_add_packet`, `wma_add_subframe`, `wma_bits_start_packet`, `wma_bits_add_packet` | load order, registers, reloads after stores |
| WMA 0x8075fb80, 0x8075c660, 0x8075ffc0, 0x80752280, 0x80752de8, 0x80758920, 0x8075f6c0, 0x80752cd4, 0x80754c84, 0x807538a4, 0x8076163c, 0x80760f60, 0x80760dc0, 0x807567f4 | register numbers, block order, loop depth or unrolling |
| MP3 decoder 0x809c18fc, 0x809c1958, 0x80975220, 0x8097301c | one draft each. The image stores a field and loads it straight back (also 0x80971020, 0x809717e8): `volatile` or `-o1` not tried out. `-mt` breaks `mp3dec_copy_header` |
| `mp3enc_count_bits_2`, `mp3enc_count_bits_escape`, `mp3enc_choose_table` | `a16` and `a17` swapped (550 forms), 106 of 108 without registers (2,600 forms), 139 of 145: retry after the other two |
| `mp3enc_request_work_memory`, `mp3enc_request_table_memory` | store order, 22 of 38 and 6 of 26 the same; no orders tried |
| `ac3_parse_bsi`, `ac3_interleave`, `ac3_align_channels`, `ac3_rematrix` | one spilled temporary in `a5` for `a3` (300 forms); registers only; the first loop is unrolled by 4 in the image; table base. The last three are worth a retry with stepped pointers |
| `ac3_tables_get`, `ac3dec_codec_control`, `ac3_parse_header`, `ac3dec_decode_frame`, `ac3_start_block`, `ac3_read_bsi`, `ac3_delta_bit_alloc`, `ac3_find_sync` | schedule and registers, 20 to 900 forms each |
| `mpeg2_alg_alloc`, `mpeg2_start_picture`, `mpeg2_decode_frame`, `mpeg2_init_buffers` | 59 of 66 (16 bytes less stack), 283 of 322, 135 of 151, 142 of 170 the same |
| `mpeg2_video_picture_end`, `mpeg2_init_state`, `mpeg2_start_sequence`, `mpeg2_sequence_extension`, `mpeg2_picture_header`, `mpeg2_get_frame`, `mpeg2_start_input`, `mpeg2_picture_coding_extension`, `mpeg2_set_dual_prime_vectors`, `mpeg2_init_tables`, `mpeg2_buffer_records`, `mpeg2_update_quantiser_matrices` | store order, `a10`/`a11` swaps, reloads; the loop of the last one is unrolled four times in the image |
| MPEG-2 0x80774060, 0x80774160, 0x80774320 | not in the tree; the second came closest with `-o0 -ml3` |
| `h264bp_decode_intra_mb` | draft in `dsp-opus-base-mb`: 32 of 311, mirrored registers in the skip arm and the head; 38 callee types, 720 declaration orders, 342 declaration places, forms of head and arm; `dsp-opus-picture-2`: 532 forms of the zero count branch, the context block and the last stores, 307 types |
| `h264bp_decode_i_mbs` | `dsp-opus-base-mb-2`: 17 of 276: three registers in the luma count block, two for `last` and `width - mb_x`; 10,000 forms of tail order, conditions and flags; `dsp-opus-picture-2`: 600 declaration orders (they matter here), 580 types |
| `h264bp_start_of_picture` | `dsp-opus-picture`: 44 wrong instructions, 269 of 460 words at the exact length: the loads at the top, frame stores, the batch block at 0x43c-0x608, the transfer block and the epilogue; `dsp-opus-conceal`: `pic_width` and `coefficient_count` are scalars, `deblock_infos` is set before `mb_motion`, a better base by blocks (291 words); the memset arithmetic belongs before the two `next_mb` stores, the zeros after them; 5,000 forms |
| 0x8098ef40 (`inter_pred.c`) | `dsp-opus-base-mb-2`: 356 of 360; our frame is 120 bytes, the image's 136 |
| `h264bp_update_slice_group_map` | `dsp-opus-base-mb-2`: 135 of 224; the map load comes first in the image, cases 4 and 5 open; `dsp-opus-copies`: 650 forms of the start and of a load per case never move that load; `dsp-opus-picture`: no pointer type, cast or array field either |
| `h264mp_do_mmco_buffer` | 3 of 512 words: 34 and the loaded `lt_idx` in swapped registers (`b6`, `b7`) in the long-term loop; Baseline's copy matches with the same source; 25 forms tried; 1,300 more around case 4; `dsp-opus-main-mb-2`: moving one assignment in cases 1 and 3 fixes the loop but breaks 12 words of case 1, 1,300 forms more |
| `h264mp_delete_gap_frm_sliding` | `dsp-opus-copies`: 5 of 269, no wrong instruction, the offset of `ends` and `gap_frame_num + max_frame_num` in swapped registers; constant-first tests, libavc's order, `#line`, 1,500 climbs, 1,460 loop forms, 1,700 start orders, 1,920 copy subsets for both twins; `dsp-opus-picture`: field shapes, 546 forms of the sum test, pointer setups, counter types |
| `h264bp_delete_gap_frm_sliding` | `dsp-opus-copies`: 84 of 241, same cause as Main's; a draft with one instruction missing has the head right |
| 0x80927014 (`start_code.c`, access unit loop) | draft in `dsp-opus-setup`: 127 of 282 at the exact length, decoder and input in `b11`/`b12` and two locals in `a14`/`a11` swapped, the partial word block; 21,000 forms. It needs `int length` and `int zeros` in `PartialNal` (the image stays identical with them) and `(unsigned)partial->zeros > 1`; `dsp-opus-base-mb-2`: 133 words but 8 wrong instructions for 12, `a11`/`a14` swapped; a 122-word draft reads a word as `short`, wrong; `dsp-opus-picture`: 30 field shapes |
| 0x80928594 (batch window) | `dsp-opus-deblock-3`: 207 words for 204, 98 instructions off, 8,000 forms; facts from the image in its README |
| `h264bp_conceal_frame` | `dsp-opus-conceal`: 19 wrong instructions, 276 of 534 words at the exact length, with `unsigned height` for 0x809232b8 (still identical there). The image computes `width_in_mbs + 1` three times and loads `blocks_x` and `blocks_y` from the stack in the first `if`, ours rewrites `blocks_x`; types, 544 forms of that part, 204 splits at the first call |
| 0x80922c88, 0x808fec90 (concealment, Baseline and Main) | `dsp-opus-conceal`: 28 wrong instructions, 331 words for 329, no `restrict`; 50 wrong, 308 for 302. Both totals are stored inside the loop, the position after the luma rows is its own variable. Open: the entry, the image stores `block_height`, area, `block_width`; all entry orders give four codes, 4,000 forms; declaration order has no effect |
| `h264mp_copy_rows_strides` | 17 of 63 (`a3`/`a7` swapped, 3,800 forms) |
| `h264bp_init_state` | `dsp-opus-init`: 230 of 778 (needs `row_deblock_infos[2]` in the header), padding, macro spelling and 160 declaration orders ruled out |
| `h264mp_create_buffer_pool` | `dsp-opus-near`: 2 of 260, the image loads `printf` before its string; prototypes, line numbers, string forms, no-return ruled out. Another draft has that order right and 6 other words |
| `h264bp_alloc`, `h264mp_init_state` | `dsp-opus-init`: 181 of 401, record order, macro forms, 13,000 forms; a frame of 408 bytes for 376: the image keeps the addresses of `request.buffers[1..6]` across requests, 62 forms; `dsp-opus-setup-3` on the second: 601 of 775 at the exact length, 39 wrong values; the three allocations use arena 0, 2 and 1; open: the request macro of the first two batches, which decides the kept addresses, and the order of 13 statements before `mvd_x` |
| `h264bp_init` (0x8091d980, 1,392 bytes) | `dsp-opus-near`: 25 of 348, registers right, only the schedule after the call of 0x8091d040; statement orders, constant and store types, condition forms, empty blocks, one file with the functions above it ruled out |
| `h264bp_alg_control`, `h264bp_control` | `dsp-opus-copies`: 3 of 173, `a4`/`a5` swapped at 0x238-0x240, 650 forms of case 2, 2,500 declaration orders, 2,900 types; 30 of 112, registers of `nal_unit_type` and the slice pointer: the 22- and 32-word drafts read `nut` before it is set |
| `h264bp_get_frame` | `dsp-opus-init`: 4 of 286: the image keeps the constant 284 over the queue call, ours 201; all 120 statement orders with the access spellings, entry conditions, pointer locals, swapped branches |
| 0x80935820 (picture deblocking) | `dsp-opus-deblock-3`: 27 of 994 at the exact length, another draft 29 with every instruction right: registers and order at 0x1b4-0x234. The source overwrites `slot` itself, `slot = 0` follows the copy pointers, which are three fields. It needs 0x80928594 in the same file with the registers the image overwrites; 6,600 forms of the slot block; `dsp-opus-deblock-4`: 27 with every instruction right; the image loads the spilled width twice in a row at 0x1b0, no order of the block gives that |
| 0x808f1a00 (Main's picture deblocking) | `dsp-opus-deblock-3`: 723 of 988 instructions right, 980 long, with Baseline's slot block and 0x80902de8 in the same file: `bottom_mb` and `mb_x` on the other register side, which swaps two pairs of spill slots, and the top neighbour condition at 0x594 (21 spellings, 15 control flow forms) |
| `h264mp_ipcm_mb`, 0x808f2980 (`h264mp_extend_side`) | `dsp-opus-deblock`: 33 of 342 words, all right from 0x1d0 on, load order at 0x38-0xd0 open and 0x138-0x188 follows from it; 31 instructions wrong of 272 words, which side the strides are kept on; `dsp-opus-merge-2`: the first loads cb, y, cr in the image, 2,000 joint orders; in the second `chroma_edge_stride` is kept on the B side; `dsp-opus-picture-2`: a 44-word draft of the first has all values right, `luma_width` wants `b7` and `num_mb_pair` `b8` |
| `h264bp_extend_side` | 2 of 208 words, entry copies of the chroma loop swapped; 960 statement orders, 1,536 declaration orders, pragmas, indexed loops and other stride types tried, also eight more places of the output copies; 1,800 more forms; 1,560 more in `dsp-opus-deblock` |
| `h264bp_store_mbs` (0x8092fac0), `h264bp_init_output_window` | `dsp-opus-window`: 182 of 349, 10 wrong instructions: the image reads two corner pixels with `sub 1` and `ldbu *(0)`, 110 forms; `dsp-opus-window-2`: 199 of 253 with every instruction right (an initialised pointer to a two-byte struct for `counts`), order and registers open, 112 forms of Main's tail; `dsp-opus-merge-2`: 162 with 12 wrong values, and 179 with 8; `dsp-opus-conceal` on the second: `copy[0..2]` and the output lines in natural order, `whole` between `dma[]` and `lines[]`, but then a second base, 788; 25,000 forms, no gain |
| `h264mp_deblock_fetch_row` | `dsp-opus-deblock`: 69 of 179 (67 in a variant), `a14` and `a15` swapped; 684 single edits, 1,008 combinations, 26,000 evolved versions |
| `h264mp_get_implicit_weights` | 2 of 266 words: the image loads `(0)` of `&top_field_order_cnt` before the loop and `(4)` at its end, ours post-increments; 60 forms tried, those without the increment hoist the bottom count; 2,500 more forms |
| 0x8099b368 (`ih264d_get_mb_info_cavlc_mbaff`) | draft in `dsp-opus-stuck-2`: 4 of 199, the order of four `lddw` in the epilogue (8 with the right epilogue); 8,700 more forms of split declarations and restore orders; `dsp-opus-decl`: 1,900 store orders match either the stores or the restores |
| 0x8097f278 (`ih264d_get_mb_info_cabac_mbaff`) | `dsp-opus-main-mb-2`: 28 of 417; libavc's form of `top_mb` is the better base (48 words); `dsp-opus-decl`: 47 on that base, entry (32 words), middle (12) and last stores (3) apart, 2,000 forms |
| 0x8097e9e0 (`ih264d_get_cabac_context_mbaff`) | `dsp-opus-main-mb-2`: 65 of 550, registers and one block at 0x248-0x2b8; operand orders, 4,000 statement orders, 617 signatures and qualifiers, local types ruled out; `dsp-opus-merge-2`: 85 with 6 wrong values, `b7`/`b8` at 0x70 decided by later code, 456 forms of the head; `dsp-opus-decl`: one copy of `decoder` too many, declaration order has no effect, 360 store orders, 196 of the head |
| 0x809d59e0 (`ih264d_compute_bs_non_mbaff`) | draft in `dsp-opus-main-mb`: exact length, 24 other instructions, the form of the reference pointers; 700 forms of them, 15,000 of the rest; `dsp-opus-main-mb-2`: 187 of 215, 1,900 block moves without gain |
| 0x809cd870 (`ih264d_compute_bs_mbaff`) | `dsp-opus-main-mb-2`: 380 words for 379, about 308 differ; `dsp-opus-decl`: new port from libavc at the exact length, about 360 differ, the entry block first; stack layout in its README; 1,200 forms |
| 0x8097e640 (`ih264d_get_mb_info_cabac_nonmbaff`) | draft in `dsp-neon-main-rest`: 110 of 231; ours loads `cur_mb_params` two cycles earlier, at 0x48; 336 orders of the pointers, types of `u4_mbskip`; `dsp-opus-merge-2`: 106, one `mvk 0` too many; `dsp-opus-decl`: 1,660 orders, 12 structure forms |
| 0x80902de8, 0x808fffe0 | `dsp-opus-deblock`: 136 of 206, all instructions and the length right, order and registers open (declaration order, order in the `if` bodies, types of the key variables ruled out); the second 74 of 124 in `dsp-opus-window`, no wrong instructions: `cur_mb` is stored last but its base loaded before the buffers, 14,000 orders; `dsp-opus-merge-2`: 131, all values right, and no gain |
| `h264mp_cabac_init_contexts` | draft in `dsp-opus-setup`: 27 of 135, registers and one epilogue pair; 7,800 forms, prototypes, `restrict`, names, line numbers; `dsp-opus-main-mb-2`: 3,700 forms more |
| `h264mp_slice_b` | draft in `dsp-neon-main-3`, 83 of 703 at the right length, all in 0x98-0x230; `restrict` on the decoder and the picture pointer in the enclosing block matched the rest; `restrict` on one or two pointers, without `-mt` and 800 more forms no better; `dsp-opus-main-mb-2`: 900 forms more; `dsp-opus-merge-2`: with `restrict` on the slice pointer exact up to 0x1ec, then `picture_done` and the type-changed value swap `b0`/`b1` and cost one `mvkh` at 0x200, 52 forms of the condition; `dsp-opus-decl`: with `restrict` on decoder and slice only 0x15c-0x240 is wrong, 32 words, two too long; 79 forms of flags and control flow |
| `h264mp_overlay_finish_slice`, `h264mp_overlay_start_slice` | drafts in `dsp-opus-slice`: 33 of 146, 46 of 144 (36 without `-mt`), order of the loads and stores at the start; 25,000 forms. An older draft of the first with 13 words passes the copy struct by value, which the image does not do; `dsp-opus-merge-2`: the first 30 with all values right, one pointer for state and dma, 400 forms of the head |
| Main output window, 0x809062a0-0x80906d90 | top part 10 of 81 words (`margin_y` and `top` in `b8` and `b9` swapped; 840 forms, 68 `#line` values), draft outside the tree; the bottom part is 0x80906c68 (296 bytes, 59 of 75 aligned), so the gap at 0x809068e0 covers two functions; the middle part 25 of 89, registers of the B side only (32 store orders) |
| `h264mp_read_bits`, `h264bp_read_bits` | 4 of 66 each (`a3` and `a5` swapped in the last expression); 8,000 forms and 250 option sets; `dsp-opus-levers`: 5,700 more, among them all declaration orders |
| `h264mp_parse_sps` | draft in `dsp-opus-buffers`: 8 of 632, `a5` and `a7` swapped for `luma_stride = pic_width + 48`, order at 0x760-0x788; 50,000 forms; `dsp-opus-main-mb-2`: Baseline's statement order and forms of the cropping block did not help |
| 0x808ebf00 (`ih264d_start_of_pic`) | `dsp-opus-picture`: 4 wrong instructions, 366 of 674 words at the exact length, `buffers[1]` as an array: statement order in six blocks and the epilogue; all orders of the field block and the frame stores, 120 of the transfer block, 140 of the zero block, 153 field shapes; `dsp-opus-picture-2`: declaration order has no effect (nor in `h264bp_start_of_picture`), types and `restrict` of every local, 880 joint orders; `dsp-opus-conceal`: 321 words with 7 wrong, the field block runs luma, cb, cr, motion, `ref_idx`; 4,500 forms |
| 0x809068e0 (DMA setup of the output window, 904 bytes), 0x80906c68 (`set_bottom_part`) | drafts in `dsp-opus-setup`: 6 of 226 (`b10`/`b11` swapped for two call targets, 10,000 forms), 4 of 74 (`a18`/`a19`, 5,000 forms, 208 type combinations); both in one file tried; `dsp-opus-main-mb-2`: 5,600 forms more |
| `h264mp_init_output_window` | `dsp-opus-window-2`: 382 of 426 at the exact length, 8 wrong instructions: the zero of `unknown_71` in its own register, one `extu`, tail order; `mb_height` is a local read before the batch tests; 5,000 forms; `dsp-opus-merge-2`: 345; `dsp-opus-conceal`: 13,800 forms, no gain |
| 0x808f6620, 0x808f87d0 | `dsp-opus-window-2`: 91 of 333: the image stores `data + aligned` to `target` always and overwrites it in the else case, 117 forms of the block, 2,900 orders; 200 of 324, one `mvk 4` missing: which of eight call addresses are spilled and which constant sits in `a13`, each request is `size, target, count++, p++`, all 720 orders of the arena fields; `dsp-opus-merge-2`: 89 for the first, no gain on the second |
| `h264mp_get_frame` | `dsp-opus-init`: 5 of 300: one parallel `or`/`mvk -1` at 0x20c and the order of `external` and `unknown_14`, each right in some draft; constant types, 11 forms of the field block, inline helper, swapped branches |
| `h264mp_inter_predict` | `dsp-opus-deblock-4`: 22 of 533, every instruction right, true types: `h264mp_mc_average_intermediate` has an eighth parameter, `dst_stride` again. Left: registers at the loop head (`luma_stride` in `b4`, ours `a4`) and `b4`/`b5` at 0x5e0-0x600; 120 load orders, 216 types, 1,300 orders |
| `h264mp_store_mbs` (0x80961540, `ih264d_transfer_mb_group_data` with DMA) | `dsp-opus-decl`: 430 of 645 at the exact length since `mv_words` is an `int` cut to 16 bits only for `count`; a second draft has the image's values on the stack but more wrong ones; 16 heads, 3,200 forms |
| `h264bp_inter_predict` | `dsp-opus-deblock-4`: 380 words for 371, types settled: the image keeps `frac_y` in `a15` and spills `dst_cr`, ours the reverse, all else follows; 1,250 mixes of types and orders |
| 0x8098d8a0, 0x8098fda0 | drafts in `dsp-opus-base-mb`: 6 of 136 (stores of `position.y` and `position.x` and `a7`/`a8` swapped; 17,000 orders, places and types), 85 of 147 (copy of `mb_addr` in `a8`, order of the last stores; 34,000 forms); `dsp-opus-main-mb-2`: the first is at 2 of 136, only the stores of `position.x` and `position.y` swapped, 13,000 forms |
| `aac_alg_moved` | `dsp-opus-aac-3`: 13 of 139: the zero for `used` in `b5`, not `a5`, the first state store, one order; 30,000 forms give only some 150 different codes |
| `aac_skip_bits` | `dsp-opus-aac-6`: 27 of 39 in the natural form, one word too long: the image stores `read_position` before the call; 43,000 forms. The 14-word draft of `dsp-opus-aac-2` is wrong in structure |
| `aac_find_header` (0x809bad58) | `dsp-opus-aac-5`: 5 of 522, the loop test at 0x4c8-0x4d8; an `int` prototype fixes it but breaks the entry; 1,500 declaration orders, 900 local forms, casts, libxaac's loop shapes; `dsp-opus-aac-6`: 616 wordings of the test, 732 combinations with the store order, all 256 parameter forms; `dsp-opus-aac-7`: two causes, a register tie (can be fixed) and the operand order of the `and`, which 9,000 forms never changed |
| `aac_state_decode` (0x80985d40) | `dsp-opus-huffman-2`: 79 of 480 at the exact length: all four updates of `bytes_consumed` in one form, mono-to-stereo and both downmix loops as helpers; needs `unknown_28` and `input_bytes` unsigned, not tried on the image. Left: the shared zero at 0x1c-0x2c and register ties from 0x204; 6,400 forms |
| `aac_state_start`, `aac_state_open` | `dsp-opus-aac-3`: 725 words differ, and 74 of 105. In both the image moves no work ahead of the first branch. `asm(" ");` at the start of the `if` block and a second copy of `config` give `aac_state_open` that entry (diagnosis only, not tried on `aac_state_start`); then the zero registers and the store order are left. Flags, `_nassert` and `volatile` do not have the effect. `dsp-opus-aac-5`: 276 forms of one-pass loops, control flow and `void *` parameters on `aac_state_open`; a real `while (!config->initialized)` gives its first block but leaves a loop; `dsp-opus-aac-7`: 2,500 pointer copies and `void *` parameters and 30 statements without code do not fix that entry |
| `aac_read_short_spectrum` | 31 of 230 differ, only callee-saved registers; scopes, libxaac's index form, counter types, `#line` and 1,500 combinations of `void *` tried; `dsp-opus-aac-7`: copies of all three parameters fix most of the body but break the entry |
| `aac_apply_intensity`, `aac_read_stereo_mask` | `dsp-opus-aac-2`: 32 of 118, registers of the long-lived values, 8,000 forms; `dsp-opus-aac-6`: the second 86 of 114, register sides only, 15,000 forms; the older 15-word draft is wrong in structure |
| AAC 0x80945c80 | looks like a hand-written FFT |
| WMV9 0x807133c0, 0x8070c5c8, 0x8070c644, 0x80735328 | the constants and the tail call of the missing compiler |
| WMV9 0x80721220, 0x80721638 | only `\|\| nop 1` pads: need 0x80721300 and 0x807217c4 in the file |
| WMV9 0x80708e44, 0x80724e80, 0x80725744, 0x8070d194, 0x8070d434, 0x809132a0, 0x809147e0, 0x80701c0c, 0x80719c70, 0x807197d8, 0x8072db68, 0x80719e08, 0x8072f4cc, 0x8072dd68, 0x8071a050, 0x8070b708, 0x8070c18c, 0x8070c384, 0x8070c3f0, 0x80719af4 | registers, order or size; retry with the right compiler |
| WMA Pro 0x809e38a4, 0x800168f0 | only a `\|\| nop 1` pad, which depends on the neighbours in the file |
| WMA Pro 0x80018568, 0x80015600, 0x8001a76c, 0x800189c0, 0x800165b4, 0x8001bda0 | 4 to 9 words: registers, operand order, in the last one store order |
| WMA Pro 0x809e3c48, 0x8001b584, 0x800182a0, 0x8001834c, 0x80012c20, 0x800184c0, 0x809e37a0 | 15 to 25 words: registers |
| WMA Pro 0x80015bb4, 0x809e1a60 | the compiler regroups the 32x32 multiply |
| WMA Pro 0x800107ec, 0x80015184, 0x80018bdc | need `fn_807d5be0`, `wmapro_control` (0x80014fa0, 169 words off) and 0x80018400 (55) in the same file first |

0x808f0998-0x808f1100 in Main is hand-written: it sets the control register, pads packets and has no frame.
H.264 Baseline's kernels at 0x8092e5e0-0x8092fac0, 0x80930ae0-0x80931e20 and 0x80932f80-0x80934e00 (about 18,000 bytes) stay assembly: they put the loop branch and
the return branch in one packet, make constants in multiplier slots and store below the stack pointer without a frame, which the compiler never did. Not tried: `.sa`.

The CAVLC table readers at 0x8098dac0-0x8098ec60, the motion vector prediction at 0x8098ec60-0x8098ef40 (Baseline) and 0x8099a000-0x8099b1a0 (Main) are hand-written too.

The stock firmware's slice groups of type 5 (0x8092a520) take the direction flag the other way round than the H.264 standard.

`h264bp_process` passes `decoder->slice` to 0x80927014, which uses it as a decoder: the image does so too, the reason is not known.

Compile libavc's first version (`8d3d303`) unmodified with Main's options before drafting a function: `ih264d_fill_bs_for_extra_top_edge` and `_left_edge` (0x809cd400) and
`ih264d_assign_pic_num` (0x808fa590) match as they are, given the image's struct offsets. The image differs from libavc's structs: `pic_buffer_t` has 84 bytes, not 88; in
`dec_struct_t` the SPS is at 8, the slice at 16, the current picture at 752, the DPB manager at 896. Share of the instruction sequence that agrees for the others:

| Address | libavc function | Agrees |
|---|---|---|
| 0x808ff470 | `ih264_inter_pred_luma_copy` | 89% |
| 0x8097e9e0 | `get_cabac_context_mbaff` | 74% |
| 0x808f98b0 | `get_implicit_weights` | 65% |
| 0x809d2e00 | `decode_temporal_direct` | 64% (frame layout, motion record offsets and the colocated lookup differ) |
| 0x8097bc04 | `parse_bmb_cabac` | 34% |
| 0x8099bc90 | `parse_islice_data_cavlc` | 34% |

Interpolation, transform, intra prediction, the edge filters, the CAVLC reader and the CABAC residual loop agree 40% or less. libxaac's first version stays below 44% for what is
left of AAC. `aac_fft` (0x80945c80) is a relative of TI's
`DSP_fft16x32`: the second loop agrees in 42 of 43 instructions with DSPLIB 3.4 (`DSP_fft16x32_sa.sa`, BSD-3-Clause), but the image's first loop does one butterfly per pass
with `pack2` and `packh2`, TI's two. DSPLIB 1.04b of 2003 is no closer: its assembly has 1,088 bytes for 896, its linear assembly and C match with none of 385 and 72 option sets. The compiler scheduled the image's (`rotl x,0` and `mvd` as moves, collapsed prologs): the source is linear assembly or C with intrinsics.

The AAC-LC decoder descends from 3GPP TS 26.411 (fixed-point aacPlus, Coding Technologies, v6.0.0 of 2005): 20 of its 127 tables are in the image, the bit buffer has the same
fields, `IcsReset` compiles to `aac_ics_init` byte for byte. It may be read, not republished: nothing of its text goes into the repo. Share of the instruction sequence that
agrees for open functions: `aac_read_stereo_mask` 93% (`CJointStereo_Read`), `aac_skip_bits` 77% (`WindBitBufferBidirectional`), `aac_noise_read` 74% (`CPns_Read`),
`aac_apply_intensity` 36%. The Huffman decoder, `aac_fft`, the state and interface functions have no counterpart there. None of its SBR
and PS tables is in the image, which has AAC-LC only.

Nothing useful for open functions: Helix, FAAD2 2.0, PacketVideo, x264-dsp, JM 7.3 to 10.2 (but the slice group map's inverted type 5 direction is JM's bug up to 9.2),
BlueZ's 2009 SBC filters. Google's libsbc is unrelated: circular buffers of 5 taps, 16-bit windows. Not compared: libhevc, TI's SPRA654 and SPRA884A.

The 3G High firmware K0133 (US) and K0377 (China) has the same DSP image as K0257. The 3G+ one (K0942) is another build
(2,845,012 bytes, 1 July 2013 against 9 December 2008, loader string 6.0182 against 6.0097.0033) without the H.264 Main decoder: no CABAC tables, none of Main's macroblock code,
and its `io-media-nvidia` has no `H264MPDEC` either. Its Baseline decoder is revision 1.41.2.19 against 1.41.2.15: 116 of 134 functions in `h264/` are the same, among them
most open ones, so it says nothing new about those. MPEG-4, AC-3, WMV9 and WMA Pro are the same; the mixer, the wrappers, SBC, DTS and the host interface are not.

`src/NvDspCodecs/h264/` and `h264mp/` files that follow Ittiam's libavc closely carry its Apache-2.0 notice, those in `aac/` that follow libxaac that one's: the AAC decoder has
its square root (with the same constants), noise generator and division, so libxaac is the first place to look for an AAC function.

`fn_8077c3e8`, 0x8077c9d8 and 0x80747680 stay assembly from the firmware file for good: they hold DTCP keys or copy them from tables.

## Which TI compiler

**nVidia's code: CGT 5.1.0.** TI gives it out after a login and an export form; `nix/toolchains.nix` (`ti-cgt-c6000`) has the address and
the hash, and the setup is in `SOURCE.md`. 5.1.11 makes the same code for the functions tried, but 118 of the 349 functions
of 5.1.0's `rts6400.lib` are in the image byte for byte, against 39 of 348 for 5.1.11 and 10 for 6.0.x.

- 6.0.7, 6.0.16, 6.0.31, 6.1.10, 6.1.23 and 7.4.24 do not match, in 78 C forms and with every option tried.
- 5.3.0 fits worse: 29 of the 352 functions of its `rts6400.lib` are in the image, and `heartbeat.c`, `codec.c` and
  `mp3dec_wrapper.c` match in 5, 12 and 1 functions against 17, 16 and 4 with 5.1.0.
- DSP/BIOS is 5.20: 43 of 136 functions of 5.20.05.34 are in the image, 14 of 5.31.09 and 12 of 5.33.05. Its stamp says CGT 5.3.0.

**The other codecs: CGT 4.32**, about 1.28 MB: the WMV9 core, WMA, WMA Pro, H.264, CAL, MPEG-4, MPEG-2, DivX, AC-3, MP3 and AAC. 23 of 33 functions
tried match, among them functions of WMA, WMA Pro, WMV9, MPEG-4, MPEG-2, H.264, CAL and AC-3, and later DivX; in the MP3 decoder only four small ones. Callers need `-ml3` (far calls);
`-o2` and `-o3` give the same code for these, and `split` in WMA needs `-mt`. Parts of the codecs are hand-written assembly. Test for a compiler:
`int f(void) { return 3; }` loads the constant in the `.D` unit (`mvk .D1 3,a4`), which 5.1.0 to 7.4.24 do not do.

- `4.32` among the flags in `layout/NvDspCodecs.functions` or `dspmatch.py --flags` selects it, e.g. `4.32 -o3 -ml3`. nVidia's files get worse with it.
- It is a Windows program and runs under `wibo`, which gives the same objects as Wine. It does not take a temporary folder with a hyphen in its path.
- Without `-ml3` a `switch` with a table gives relocation types from 0x4000 on, which `tools/ticoff.py` does not read. With it they are the usual ones.

**The WMV9 core: a 4.x version near 4.32 that we do not have.** 30 of its functions match with 4.32 and 2 of those with 5.1.0, 5.1.11 and 5.3.0. But a constant
that is one run of bits, such as `0x1fffe`, is `mvk`/`mvkh` in WMV9 (22 of 22 times) and `zero`/`set` in the other codecs (73 of 74). 4.32 makes
`set` with all 18 option sets tried, 5.1.0 to 5.3.0 make `mvk`/`mvkh`, 6.0.7 and 6.0.16 `set` again. The core also has no tail call at 0x80735328
where 4.32 makes one. Test for the right version: `void f(int *p) { p[1] = 0x1fffe; }` gives `mvk`/`mvkh` and `int f(void) { return 3; }` gives `mvk .D1`.

**The MP3 encoder comes from LAME** (LGPL): its helper tables are byte for byte in the image, and 0x809a9000-0x809a9818 is `takehiro.c` with 16-bit lines and the
tables as arguments (largest value 8191 instead of 8206). Files that follow it
carry LAME's notice, with the LGPL text in `src/NvDspCodecs/mp3enc/LICENSE`; add the notice to every new one.

**CSL** should be 4.32 too: 74 functions of `csldm642.lib` (CSL 2.31.00.16, on the CCS 3.3.83.20 disc) are in the image, its release note gives CGT 4.32 or
5.1.0 with `-mo -al -k -qq -o3 -ml3`, and 5.1.0 does not make them. Not tried with 4.32 yet.

TI's compiler, sources and libraries are under TI's licence and stay out of the repo; `src/NvDspCodecs/patches.txt` has the few
run-time helpers linked into c64avc as compiled code.
