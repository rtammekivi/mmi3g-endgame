# NvDspCodecs.elf: main program

Map of the DSP's main program (`text_80700000`, 0x80700000-0x807d9c60) and the small sections `text_00000000`,
`text_0001ec00`, `text_0001ee00`, `text_80008ec0`, `text_80016540`, `text_809d5d40` and `text_809dab20`. Function names are in
`layout/NvDspCodecs.symbols`. "Heap 6" is DSP/BIOS memory segment 6. Offsets are in bytes.

What a statement rests on: **[code]** read from the instructions, **[string]** an assertion or log text in the function,
**[table]** a function table laid out as TI publishes it (`IALG`, `IDMA2`, XDM `IVIDDEC`, `IOM_Fxns`, `DEV_Fxns`), **[run]** the
firmware's own function executed in an instruction emulator, **[calls]** which codec table reaches the function,
**(guess)** not proven.

## What a new H.264 decoder has to know

- The image already contains two H.264 cores. The shared codec front end takes a codec id in its create parameters
  (+240): 1 is Baseline, 2 is **Main Profile** (`IS_H264_MP_Dec_C64x` 1.9.4.34). The Main Profile wrapper `h264mpdec_*` is
  complete except `h264mpdec_create`, which only returns 1 (failure). [code]
- Heap 1 (internal memory) is 92416 bytes and the Main Profile core asks for 92160 of it, so it fits with 256 bytes to
  spare. AC-3 and DTS need heap 1 too and cannot run next to it (the improved image puts them in SDRAM); the other audio codecs keep everything in SDRAM. Its 12.5 MB
  of SDRAM fit heap 6 (15.7 MB). [run]
- The Main Profile core has not been run on a DSP. Its SPS parser (0x808f6c00) compares `profile_idc` with 66 and 77, but
  tests for both at once, so the comparison never rejects a stream. It holds no comparison with 100, so the extra SPS
  fields of High profile are most likely read as something else. (guess: no High profile support)
- A decoder in its place implements the `IVIDDEC` and `IDMA2` tables below. Nothing else calls into the core.

## Modules

| Addresses | Module | Rests on |
|---|---|---|
| 80700000-807376f4 | Windows Media Video 9 decoder | table `wmv_*`, `vopdec_Bframe.c`, `videoC6x.c` [table, string, calls] |
| 807376f4-8074f680 | DTCP core library (key exchange) | entered only from `dtcp_task` and its helpers [calls] |
| 8074f680-80761700 | WMA decoder | `wma_*`, `IS_WMA_Dec` [table, string, calls] |
| 80761700-8076cac0 | MPEG-4 decoder | `mpeg4_*`, front end ids 4 and 9 [table, calls] |
| 8076cac0-80774440 | MPEG-2 decoder | `mpeg2_*`, front end id 3 [table, calls] |
| 80774440-8077b178 | audio buffer and channel helpers | `NvMixer_AudioUtils.c` [string] |
| 8077b178-8077f940 | DTCP messages, task and stream cipher | log texts [string] |
| 8077f940-80784040 | video port driver | `NvMixer_VideoPortDriver.c` [string] |
| 80784040-80787ea0 | generic audio, encoder and video tasks | `NvModule_CodecTasks.c` [string] |
| 80787ea0-8078b9e0 | SBC decoder core | entered only through 807cc7e0 from `sbcdec_process` [calls] |
| 8078b9e0-8078f020 | transfer channels | `NvTransferSchedulerChannel.c` [string] |
| 8078f020-80791f00 | DivX decoder | `divx_*`, front end id 10 [table, calls] |
| 80791f00-80794b20 | McASP serial audio driver | `mcasp_md_*`, register base 0x01b4c000 [table, code] |
| 80794b20-807974c0 | transfer scheduler | `NvTransferScheduler.c` [string] |
| 807974c0-80799bc0 | sample rate converter | `NvUtils_SRCFunctions.c` [string, calls] |
| 80799bc0-8079c260 | audio mixer, playback and capture tasks | `NvMixer_Audio.c`, task names [string] |
| 8079c260-8079e840 | MD5 | RFC 1321 constants [code] |
| 8079e840-807a0be0 | video mixer and audio/video clock | codec type 0xb00 [code] |
| 807a0be0-807a2820 | MPEG-2 wrapper; header parsers at 807c50ac-807c57c0 | codec name, start codes 1b3, 100, 1b8 [string, code] |
| 807a2820-807a43a0, 807a9260-807aaa80, 807b6ab0-807b6ec0, 807b93c0-807ba5c0 | DTS core | entered only from `dtsadec_*` [calls] |
| 807a43a0-807a5e40 | WMA wrapper | [string] |
| 807a5e40-807a7860 | monitor task, heap helpers, codec slots | `NvModule_Monitor.c` [string] |
| 807a7860-807a9260 | AC-3 wrapper (its core is outside this range) | codec type 0x200 [code] |
| 807aaa80-807ac1e0, 807b81c0-807b93c0 | test decoder and test encoder | task names [string] |
| 807ac1e0-807ad900 | WMV wrapper | [string] |
| 807ad900-807aefc0 | McBSP serial audio driver | `mcbsp_md_*`, SPCR reset bits [table, code] |
| 807aefc0-807b0620 | audio packing for DTCP over MOST (guess) | called by the playback and capture tasks [calls] |
| 807b0620-807b1c60 | H.264 Baseline wrapper | `H264BPDEC` [string] |
| 807b1c60-807b32d0 | code shared by all codec wrappers | [code] |
| 807b32d0-807b4700 | video display | `NvMixer_Video.c`, `/VP2DISPLAY` [string] |
| 807b4700-807b81c0 | MPEG-4, DTS and DivX wrappers | [string] |
| 807ba5c0-807bd9e0 | AAC wrapper, SBC and MP3 encoder wrappers | [string] |
| 807bd9e0-807bea60 | H.264 Main Profile wrapper | `H264MPDEC` [string] |
| 807bea60-807c36a0 | MP3 and PCM wrappers, heartbeat, debug status, DTCP codec, SBC decoder wrapper | [string, code] |
| 807c36a0-807c5080 | cache helpers, host interrupt, `main`, DMA channel grants | `NvMain.c` [string] |
| 807c57c0-807c6900 | board setup, PCI transfers, McASP codec driver | registers [code] |
| 807c8700-807c8ba0 | host message queues | [code] |
| 807c8ba0-807d9c60 | small functions of all modules mixed with TI's run-time, CSL and driver libraries, sorted by size | names |
| 80008ec0-8001be00, 809dab20-809e6400 | WMA Pro decoder | `wmapro_*`, `IS_WMA_Pro_Dec_C64x` 7.1 [table, string, calls] |
| 0001ec00 | interrupt vectors; slots 4 and 5 go to 0001ee00 and 0001f080 | [code] |
| 0001ee00-0001f300 | the two serial port interrupts, in internal memory | [code] |
| 809d5d40-809d6360 | DSP/BIOS start-up; `c_int00` 809d6120 | reset vector, calls `main` [code] |

## H.264 wrapper and the video task

A wrapper is a set of functions stored in a codec object by its `*_init` function. The Baseline object is 864 bytes in heap 6.
All of this section is [code].

| Offset | Content |
|---|---|
| +4 | task handle |
| +8, +12 | host queue, command semaphore |
| +24, +28, +20 | host's reply cookie, sequence number, stream id |
| +44, +48, +52 | name, kind (0 audio, 1 encoder, 2 video), task priority (5) |
| +56, +60 | task stack heap (0) and size (10240) |
| +88 | codec type: 0x1000 Baseline, 0x1100 Main Profile |
| +92 | task state |
| +100, +96 | container format in heap 7 (width +0, height +4, frame rate code +8) and its size (20) |
| +104, +108 | sizes sent to the host for the stream ring: 0x100000, 0x20000 |
| +112, +116 | bitstream buffer (heap 8) and its size (0x100000) |
| +120, +136 | read pointer into that buffer, bytes left |
| +144, +148, +152 | low-water mark, high-water mark, current low-water mark |
| +156, +160, +164, +168 | setup, create, delete, process |
| +176 | hook asking whether data is needed; the default returns 0 |
| +220 | transfer channel of the stream |
| +352, +356 | flush requested, end of stream |
| +368 | DMA channel state for `dman_grant_channels` |
| +380 | created |
| +504 | decoder handle |
| +514, +516 | width, height |
| +520 | create parameters (248 bytes) |
| +816, +828 | input and output buffer descriptors |
| +852 | set to 1 by setup, 0 by create |
| +856 | a display frame has to be fetched before the next call |

Host messages arrive at `codec_message_handler` as `type | id`:

| Id | Action |
|---|---|
| 0xc000 | reply with the container format buffer |
| 0xc002 | setup (+156) |
| 0xc01d | attach the transfer channel (+220) |
| 0xc008 | create (+160) |
| 0xc004 | start the task: `video_decoder_task`, `audio_decoder_task` or `audio_encoder_task` by kind |
| 0x800b, 0x8016, 0xc007, 0xc009 | command for the task's queue |
| 0xc005 | delete the task |
| 0xc003 | delete (+164) |

### Create

`h264bpdec_create(obj)` returns 0, or 1 on failure:

1. Invalidate the container format, fill the create parameters: +4 max height 480, +8 max width 720, +24 chroma format 2, +28
   = 5, +240 codec id 1, byte +245 = 1. The size field +0 and the display delay +32 stay 0.
2. `algNumAlloc()` gives 200; allocate that many 20-byte `IALG_MemRec` in heap 6, call `algAlloc(params, 0, memTab)`.
3. `memtab_alloc(memTab, count, heap 6)`: space 17 (`IALG_EXTERNAL`) goes to heap 6, **every other space to heap 1**. A record with
   attribute 2 (write once) that already has a base is skipped.
4. The handle is `memTab[0].base`; +0 = function table, +8 = codec object. `algInit(handle, memTab, 0, params)`.
5. `control(handle, 1, {0x18, 0, 0, 720, 0, 0}, status)`; `control(1027)` with a status `{8, codec_cache_op}`; `control(1026)` with the
   60-byte DMA table.
6. `dman_grant_channels(IDMA2 table, handle, obj+368)`, then `video_display_open(obj, rate, height, width)`.
7. Scale both water marks by 0x65400 / (width x height).

`codec_cache_op(address, length, op)`: 0 invalidates L2, 1 and 2 write back and invalidate, 3 to 5 invalidate L1P or L2.
DMA table (0x8085c99c): size 60, `decoder_dma_configure`, `decoder_dma_start`, a stub, `decoder_dma_wait`, a stub, `decoder_dma_done`,
a stub, three setters (807d9a60, 807d9a20, 807d9a00) and four stubs. The channels are not real EDMA channels: a start is a CSL
`DAT_copy` or `DAT_copy2d`.

### Process

`h264bpdec_process(obj, &consumed)` returns 0, or 1 when the decoder failed:

- It takes the time stamp of the read position (`av_stream_get_pts`) and, when +856 is set, an empty display frame
  (`video_display_get_frame`, up to 120 tries per round).
- `inBufs` = one buffer (+120, +136 bytes). `outBufs` = the frame's Y, U and V planes, w x h, half, half.
- `inArgs`, 16 bytes: size, bytes, input id (the time stamp), flags (32, with bit 0 at the end of the stream).
- `outArgs`, 44 bytes: size, extended error, +8 bytes consumed, +16 output id, +20 flags (bit 8: a flushed picture was output),
  +40 number of pictures to show.
- `consumed` is the decoder's count, or the whole buffer when that is 0.
- For each picture to show: fill in the frame's order, time stamp and field order, `video_display_queue_picture`, set +856. When
  more are due, fetch another frame and call the decoder again without input.
- Flush (+352 set): `control(5)` (`XDM_FLUSH`), then process without input until bit 8 of the flags is clear.

`h264bpdec_delete` closes the display, releases the DMA channels, calls `algFree` for the memory records and frees them.

### Who owns what

- The bitstream belongs to the video task. It adds `consumed` to +120, subtracts it from +136, moves the rest to the front when
  the space behind it gets smaller than the low-water mark, and writes the cache back.
- The decoder writes into display frames directly. A queued frame belongs to the display and returns to the pool after it was
  shown; there is no call to keep one longer. A decoder therefore needs its own reference pictures, which matches the 11.4 MB
  record of the Main Profile core and the 3.6 MB record of Baseline.
- Frame descriptor: +8 (0), +10 scan (3), +12 field order, +14 (0), +16 time stamp (64 bits), +32 time stamp valid, +34 width, +36
  height, +52, +56, +60 Y, U, V pointers.
- Tasks get 10 KB of stack from heap 0.

### Function tables

The front end's tables are 0x8093e6c0 (`IVIDDEC`) and 0x8093e6f4 (`IDMA2`), shared by the H.264, MPEG-2, MPEG-4 and DivX wrappers:

| | activate | alloc | control | deactivate | free | init | moved | numAlloc | process | xdm control |
|---|---|---|---|---|---|---|---|---|---|---|
| offset | +4 | +8 | +12 | +16 | +20 | +24 | +28 | +32 | +36 | +40 |
| front end | 809370a4 | 809370e0 | 8093709c | 80937490 | 80937624 | 80937f84 | 80936f7c | 80936f74 | 80938280 | 80938974 |
| Main Profile core | 808f62d0 | 808f623c | 808f5f18 | 808f5f14 | 808f56f8 | 808f56d0 | 808f56cc | 808f56c4 | 808f5c18 | 808f5d00 |

`IDMA2`: +4 change channels, +8 channel count, +12 get channels, +16 init.

The front end picks a core with two switches, 0x8093be54 (codec table) and 0x8093bdc8 (`IDMA2` table) [code]:

| Id | Codec table | IDMA2 table | Core |
|---|---|---|---|
| 1 | 8092d260 | 8092d2a0 | H.264 Baseline |
| 2 | 8081c7b8 | 8081c7f8 | H.264 Main Profile |
| 3 | 8081cea8 | 8081cee8 | MPEG-2 |
| 4, 9 | 8081cda4 | 8081cde4 | MPEG-4 |
| 5 | 809d8e34 | 809d8e38 | not in the image |
| 6 | 809d8e2c | 809d8e30 | not in the image |
| 10 | 8081c2e8 | 8081c328 | DivX |

`algAlloc` stores the id in 0x8093e6c0 and 0x8093e858, one variable for all codecs, so two different video codecs created at the same time
would share it.

## Memory

### Heaps

The segment table is initialized at 0x809d8c2c [code]:

| Heap | Start | Size | Used for |
|---|---|---|---|
| 0 | 80400000 | 0x80000 | task stacks, DSP/BIOS objects |
| 1 | 00008080 | 0x16900 (92416) | internal records of the video codecs, AC-3 and DTS (`memtab_alloc`) |
| 2 | 00000080 | 0x8000 | two blocks of 16384 bytes for the audio mixer (8079a780): full |
| 3 | 80500000 | 0x1ffc00 | transfer scheduler stream rings |
| 4 | 80a00000 | 0x4ffc00 | display frames |
| 5 | 80f00000 | 0x1ffc00 | audio codecs, mixer, sample rate converter |
| 6 | 81100000 | 0xf00000 | video codecs |
| 7 | 80020000 | 0x8000 | small blocks shared with the host, 128-byte aligned |
| 8 | 80100000 | 0x2ffc00 | bitstream buffers (1 MB per H.264 decoder), encoder output, DTCP |

`nv_mem_alloc` and `nv_mem_calloc` round size and alignment up to 128 bytes. `main` fills 1 KB guard zones with 0xdeadfade at 803ffc00,
804ffc00, 806ffc00, 809ffc00, 80effc00 and 810ffc00.

**The range 0x809eab24-0x82000000 is not free**: heaps 4, 5 and 6 cover 0x80a00000-0x82000000.

### Memory records of the decoders

Rounded to 128 bytes, write-once tables with a preset address left out [run]:

| Decoder | Heap 1 | Heap 6 (video) or 5 (audio) |
|---|---|---|
| H.264 Baseline 720x480 | 70400 (63464 of it scratch) | 6427648 |
| H.264 Baseline 720x576 | 70400 | 7134592 |
| H.264 Main Profile, every size | 92160 (62464 of it scratch) | 12482560 |
| MPEG-2 / MPEG-4 / DivX 720x576 | 45568 / 44160 / 47104 | 2931328 / 3158528 / 2471296 |
| AC-3 | 12160 | 0 |
| DTS | 42496 | 22656 |
| MP3 / AAC / WMA / WMA Pro | 0 | 19968 / 12160 / 35584 / 124416 |
| MP3 encoder / SBC encoder / SBC decoder | 0 | 35456 / 3584 / 6656 |

- The wrappers of MP3, AAC, WMA, WMA Pro and the MP3 encoder set every record to space 17 before they allocate; the SBC codecs ask for 17
  themselves. [code]
- Each number is what the codec's own `algAlloc` returned. The video codecs got the wrapper's parameters (id, size, chroma format 2, +28
  = 5), the audio codecs mostly empty ones, so an audio size that depends on a parameter could differ. WMV returned nothing without
  real parameters and is not measured.
- Large records: Main Profile 11390976 and 1048576, Baseline 3551232 (720x480), 1048576 twice, 428032 and 192512.

### Internal memory 0x00000000-0x0001ffff

| Addresses | Use |
|---|---|
| 00000000-0000001f | reset stub, jumps to `c_int00` |
| 00000080-0000807f | heap 2, full |
| 00008080-0001e97f | heap 1 |
| 0001e980-0001eb7f | initialized data |
| 0001ec00-0001edff | interrupt vectors |
| 0001ee00-0001f2ff | serial port interrupts |
| 0001f484-0001f68b | DSP/BIOS and driver objects |
| 0001f68c-0001ffff | no section and no reference found |

0x20000-0x3ffff is L2 cache: the start-up code sets L2 mode 3 (128 KB) in CCFG.

### SDRAM no code refers to

| Addresses | Size | |
|---|---|---|
| 80028000-800fffff | 864 KB | between heaps 7 and 8 |
| 804815d4-804ffbff | 505 KB | above the system stack, up to the guard zone |
| 809eab24-809ffbff | 85 KB | above the last uninitialized data |
| 8001be00-8001ffff | 16 KB | below heap 7 |

The host can write DSP memory over PCI. Whether it uses any of these cannot be seen from the DSP side.

80000000-80008ebf is the host interface: queues at 80002000, 80003900, 80005200 and 80006b00, scheduler status at 80008400, codec status at
80008a28.

### Room for a High profile decoder

- With the Baseline decoder gone, heap 6 is free apart from a few KB for the codec object: 15.7 MB.
- Heap 4 holds 6 frames, 3.1 MB at 720x480 and 3.7 MB at 720x576, which leaves 2.1 or 1.5 MB.
- Internal memory: all 92416 bytes of heap 1, less 12160 with AC-3 or 42496 with DTS playing in the stock image. Nothing is free in
  heap 2.

## Tasks

| Task | Entry | Created by |
|---|---|---|
| `MONITOR_TSK` | `monitor_task` | `main` |
| `AMIXERPLAYBACK_TSK` | `audio_playback_task` | `main` |
| `AMIXERCAPTURE_TASK` | `audio_capture_task` | playback task |
| video mixer | `av_mixer_task` | `av_mixer_init` |
| codec | `video_decoder_task` and others | message 0xc004 |

`monitor_task` reads the host queue and hands each message to a codec object. `codec_init_by_type` picks the wrapper:
0x100 PCM, 0x200 AC-3, 0x400 MP3, 0x500 MPEG-4, 0x600 MPEG-2, 0x800 audio mixer, 0x900 WMA, 0xa00 MP3 encoder, 0xb00 video mixer,
0xc00 test decoder, 0xd00 test encoder, 0xe00 DivX, 0xf00 WMV, 0x1000 H.264 Baseline, 0x1100 H.264 Main Profile, 0x1200 DTS, 0x1300 AAC,
0x1400 DTCP, 0x1500 SBC encoder, 0x1600 SBC decoder, 0x1700 heartbeat.

## Guesses left out of the symbols

- 809d5d40 is probably `BIOS_init` and 809d5f48 `BIOS_start`: position in the start-up order only.
- 807d55e0 copies a structure word by word, probably TI's structure assignment helper.
- 807c15c0 and 807c1b4c are the two directions of the DTCP stream cipher (M6); which one encrypts was not settled.
- 807cfd40 and 807d00c0 are double precision helpers, probably multiply and divide; 807d5180 splits a double like `modf`.
- 8079b044 fills in an 8-byte header (60, 178, ...) whose format was not identified.
- The functions inside the codec cores are assigned to a core only, not named.
