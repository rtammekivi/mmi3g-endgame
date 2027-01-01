# Video files

Video files from SD card and USB on the 3G High, built the way the 3G+ (K0942) does it. Discs with such files
play the same way, tried in the emulator only. The Basic has no DSP that decodes video.

## Formats

| Picture | Files tried | |
|---|---|---|
| H.264 Baseline (profile 66, or `constraint_set0_flag`), 8-bit 4:2:0 | `.mp4`, `.m4v`, `.mov` | plays |
| MPEG-4 Simple Profile, XviD and DivX tags | `.avi`, `.mp4`, `.divx` | plays |
| MPEG-2 | `.mpg` | plays |
| DivX 3 (MP43) from Microsoft's encoder or ffmpeg | `.wmv`, `.avi` | plays |
| WMV9 (WMV3) | `.wmv` | plays; an `.avi` without the codec header is sound only |
| WMV 7 and 8, H.264 Main, Extended and High | `.wmv`, `.mp4` | sound only |

- Size: up to 720x576. Anything wider or higher plays as sound only.
- Frame rate: the DSP shows 30 pictures a second, 25 for PAL. A 60 fps file keeps its pace and loses every second picture.
- Level: io-media refuses H.264 above 3.9. Level 3 is the safe choice: 720x480 at 30 fps, 720x576 at 25 fps.
- Sound: AAC-LC and MP3, 44.1 or 48 kHz stereo tested; WMA in `.wmv` and the MPEG sound of `.mpg` play too.

`mme.conf` lists mp4, m4v, mpeg4, mpg, mpeg, avi, mov, wmv, asf, xvid and divx as the 3G+ does. The H.264 profile is refused
in `h264dec_configure.cc` (0x80000018). To make a file that plays:

    ffmpeg -i IN -vf "scale=720:480:force_original_aspect_ratio=decrease:force_divisible_by=16" \
      -c:v libx264 -profile:v baseline -level 3 -pix_fmt yuv420p -r 30 -g 30 -maxrate 3M -bufsize 3M \
      -c:a aac -ar 48000 -ac 2 -movflags +faststart OUT.mp4

Seeking and scanning go to keyframes, so keep `-g` near one second.

## How the 3G+ does it

- `etc/mme.conf` gives the video extensions `ftype="video"`. The 3G High has the same lines commented out.
- The HMI shows video files, goes full screen and hides the picture above the speed limit. The 3G High's HMI has all of
  this already.
- `io-media-nvidia`'s `trackplayer` opens a file with video through `CFileVideo` (vtable 0x828be84 in K0942): one
  demuxer, a video and an audio decoder on one AV sync clock. The 3G High's `trackplayer` has only the audio player; its
  demuxers and DSP decoders are the same.
- Track prepare takes a global `"internal_video"` lock. When it is taken the file plays as audio, and when configuring
  the video fails the file is tried again as audio.
- Seek: stop the clock and the demuxer, flush both decoders, seek the demuxer, start the clock with 31500 ticks of
  preroll, start the demuxer. A speed change does the same without preroll; the demuxer then sends keyframes only.
- The end of the file is reported once both decoders have drained.

## What this repo changes

- `src/config`: `mme.conf` with the 3G+'s video extensions.
- `nv_file_av.cc`: `CFileAv`, the counterpart of `CFileVideo`. `nvaudio_track_prepare.cc` picks it for every format with
  video; raw `.264` (Android Auto) keeps the player in `nv_file_video.cc`. Both share one lock.
- `nedl_ctor.cc`: the display worker starts with its default 720x480 mode as source and destination rectangle. Stock
  leaves both unset until the first "set video mode" command. For a file the HMI switches the capture to the DSP before
  that command: the worker drew nothing into its first three buffers, `libned` never flipped to them, and the worker
  waited for a buffer forever with the command still queued.
- `nv_es_probe.cc`, `nv_es_src.cc`: MP3 sound in MP4 (object types 0x69 and 0x6b) goes to the MP3 decoder, as on the 3G+.
  Stock hands every `mp4a` track to the AAC decoder.
- `nv_es_src_read.cc`: packets of a file with video carry their own time, as on the 3G+. Stock stamps every MP4 packet with
  the start position, 0, which the DSP reads as no time. Files without video keep the stock stamp.
- `nv_file_av.cc` works out the aspect ratio from the picture size when the demuxer reports none (MP4). Without it the
  picture is stretched to the full screen. The pixel aspect ratio of the file is not read.
- Android Auto, which the 3G+ does not have, and a film share the one video stream that fits the DSP: each takes 1 MB of
  a 2 MB heap, and a second one stops the DSP with a failed assertion. Whichever is on the screen has it.
  - While the raw `.264` player is open, `CFileAv` closes its video decoder and the sound goes on; a file without sound
    waits. The pictures queued on the host are dropped (`nv_film_leaving`), or the close would play them first.
  - When the raw player closes, the film seeks to its own position, because the reader is up to 8 s ahead of the
    sound, and opens the decoder at the first keyframe. The new decoder gets the headers of the file's first packet
    again (`head`): the MP4 reader sends them once.
  - A file opened meanwhile starts with its sound and gets its picture the same way.
  - `aad` keeps its player open for the whole session. While its screen is hidden and a film is open
    (`/fs/tmpfs/film_video`) it stops the player, and starts it again when its screen comes back or the film closes.
- `nv_dvd_video.cc`: the DVD player gives the video stream to Android Auto too. It closes every DVD decoder, drops what the
  disc sends meanwhile, and opens the decoder again at the next sequence header. A still menu sends nothing more, so the
  data since its last sequence header is kept and played again.
- `dsp_ti_ring_write.cc`: a decoder that gives way stops waiting for room in the DSP's ring. A paused DVD never makes room,
  and the wait held up Android Auto and the DVD for good.
- `nv_file_av.cc` gives a picture at time 0 the time 1: the DSP reads 0 as no time. Every picture of an AVI's first second
  was untimed and the start rushed.
- `nv_file_av.cc` reports the end once both decoders have drained, and with it that the reader is done. When the reader's
  notice went out first, mme prepared the next file seconds early and took a rewind there for a change of file. An end
  answer that belongs to the playback before a flush is not counted.
- `nv_file_av.cc`: back at normal speed the film goes on from the picture on screen. mme follows the speed change with a
  seek to its last reported position, up to 7 s old; that one seek is skipped.
- `mp4_reader.cc`: a stock reader that has reached the end of an MP4 with an edit list reports the end again after every
  seek, because its index stays one past the last sample.
- `nv_dmx_src_set_speed.cc`: the AVI scan advances by the speed in 30ths of a second. The stock step is 30
  times that, so an AVI jumped 16 s a picture until its first sound packet.
- `NvDspCodecs.elf`: picture times, 800-wide PAL, field order, a clean restart after a flush, DivX 3 from ffmpeg and two
  crashes, "Films in the improved image" in `NvDspCodecs.md`. AC-3 and DTS keep their memory in SDRAM: in internal memory
  they split the free block that H.264 needs, and Android Auto over a DVD with AC-3 sound stopped the DSP.

Not taken over from the 3G+: the zoom modes, the queued next file, the MPEG-2 reconfigure on a speed change, the AVI
branches of `CFileVideo`'s configure and the `format{}` section of `iom.cfg`.

## Tests

Emulator with the real DSP image (`mmi3g-dm642.real=on`, 2027-01-01), hnav-eu, clips with a counter in the picture and a
tone: H.264 at 23.976, 29.97, 30 and 60 fps, PAL at 25 fps, MPEG-4, XviD, DivX, MPEG-2 and the samples in the table.

- Pace: 98.9 to 100.5 % of normal on every clip with a picture, picture within 0.1 s of the sound.
- Fast-forward and rewind run at about 16x, and normal speed goes on in step within 0.15 s. MPEG-2 shows a picture about
  every 0.4 s while scanning. WMV9 scans and goes on at normal pace; its step with the sound was not measured.
- Pause holds the picture and goes on in step. Next, previous and the end of a file start the next one in about 1.5 s.
- A rewind in the last 3 s of a file opens the file again first, because mme has prepared the next one: stock behaviour.

- USB: the same files list, play and scan as from the SD card.
- Disc with the files of the table (ISO 9660 with Joliet, in the drive at boot): the same result as from the SD card,
  scanning and next included.
- DivX 3 at 640x480 and 30 fps is in step at 600 kbit/s. At 2 Mbit/s its picture falls up to 0.35 s behind and catches up
  again, several times in ten seconds: the stock decoder runs out of DSP time. MPEG-4 at 2.5 Mbit/s stays in step.
- DVD-Video, PAL (stock `dvdnavigator`, our DSP image): disc menu, both titles, 4:3 and 16:9, chapters and scanning work,
  picture within 0.05 s of the sound, and a change to a film on the SD card and back.
- Android Auto over a DVD-Video, title with MP2 or AC-3 sound, menu and paused: its picture alone, the sound of the DVD
  goes on, and the DVD is back 3-5 s after it closes, within 0.1 s of its sound. The menu's buttons work after it. Behind a
  paused DVD the picture is black until it plays on.
- Open: the button marker of the test disc's menu is not drawn, with the stock firmware too. The firmware decodes the
  subpicture and uploads one overlay picture per menu; the overlay surface is empty after it.
- Not tested: DTS. The unit's firmware, stock too, calls our DTS test discs unreadable.
- A disc inserted in the running emulator is inserted again about every second; boot with it in the drive.
- Above the speed limit (30 km/h tried) the picture gives way to the stock notice and the sound goes on; at 0 km/h it
  returns.
- On another screen (navigation tried) the film plays on. Behind the media menus it shows dimmed: stock HMI, and the 3G+'s
  HMI has the same two display contexts for file video, with and without the menu over it.
- Android Auto over a film, H.264, MPEG-4 and one without sound: its picture alone, and the film is back in step within about a second. With
  a phone connected and Android Auto hidden, a film opened from the list plays with its picture, and each change
  between the two screens hands the decoder over. A film that ends meanwhile
  is followed by the next one, whose picture comes when Android Auto closes.
- When the phone plays music, the Android Auto source takes the sound and the film stops, as with any change of source.

Bench 3G High (mitchamador, PR #34, 2026-12-28):

- First build: H.264 ran ahead of its sound, MPEG-4 was striped, and its MP4 had no sound and was stretched.
- Second build: picture and sound in step, MP4 sound plays, the same files play from USB. MPEG-4 still looked interlaced;
  its field order was changed after that and not retried there. A 3G+ grays out a 60 fps file in the list.

This version was not tried on a unit or in a car.
