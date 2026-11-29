# iofs-mediabt

Working notes for `iofs-mediabt.so` of the MMI 3G+ firmware K0942 (`MU9498` efs-system,
`pss/pssbss/usr/lib/iofs-mediabt.so`, 99608 bytes): the io-fs-media module that presents a phone's AVRCP media as a
filesystem. It is not part of the 3G High image; `make iofs-mediabt` builds it only when the original is at
`firmware/3gp-k0942/MU9498_efs-system_41/pss/pssbss/usr/lib/iofs-mediabt.so` and compares the result with it. The
`linkso.py` procedure is in `WHOLE-BINARY.md` section 6.

## Build facts

- Linker: FSF binutils 2.18 (`$BINUTILS_2_18`), `-shared -soname libiofsmediabt.so -z now -z nocombreloc -s`, no
  version script (every global is exported, 173 of them, and its own calls go through the PLT). The signs are in
  `WHOLE-BINARY.md` section 3.
- Link order: `crti crtbegin <9 GCC 3.4.4 objects> libpal_core libparsercreator libgcf_core libtools_common libsac
  libxml2 libecpp-ne libc slog crtend crtn`. The crt objects are the shared QNX ones (`SHARED=1`, `__dso_handle`, no
  `__set_fpscr` reference); slog is libc's mutex variant (`$QNX_SLOG/slog-mux.s`, `_slogfd` and `__slog_mux` in
  `.data`). No libgcc object.
- Stubs of the eight libraries come from `layout/so/3gp-k0942/` (libecpp-ne is the 3G High one, same file);
  libpal_core, libparsercreator and libsac carry a `VERSION` node. Import sizes: `layout/iofs-mediabt.imports`.
  The `mediafs`/`io-fs-media` imports (`device_alloc`, `hier_alloc`, `mcache_set`, `xmlbuf_add`, ...) stay undefined
  `NOTYPE`: the `io-fs-media` executable provides them.
- `.comment` has nine `GCC: (GNU) 3.4.4` entries and slog's `2.95.3`; `.ident` holds `$IQ$` (a plain section, not
  mergeable). Both are written into unit 0, and the C objects are compiled `-fno-ident`.
- Compiler: `$GCC_3_4_4` `-O3 -fPIC -fno-gcse -fno-regmove -fno-strict-aliasing -fno-rerun-cse-after-loop`, no
  function, label, loop or jump alignment (functions without a literal pool start 2-aligned), frame pointer kept,
  delay slots filled. `-O3`, not `-O2`: `iofsmediabt_fs_override_io`'s buffer loop is unswitched on `flags & 1`
  (an empty counting loop for the other case), and `count_reported_playback_tracks` and
  `mediafs_playback_hier_build` get their registers only with it; every object converted before compiles to the
  same code with `-O2 -frename-registers`. The scratch registers of PLT calls rotate (`-frename-registers`, part
  of `-O3`). All four `-fno-` flags are needed: `&dev->bt` is recomputed after a call (`-fno-gcse`), GOT-relative
  addresses are `mov r12,rX; add rY,rX` (`-fno-regmove`), `dev->driver->module` is loaded again after a store
  through another pointer type (`-fno-strict-aliasing`), and `sGCF_ReaderThread` keeps two hoisted copies of
  `&pRespGcfStruct` in its frame and loads a third inside the loop (`-fno-rerun-cse-after-loop`). `-Os` or
  `-fno-reorder-blocks` gives other block orders (`send_CMD`).
- Harman's units (log, driver, `gcfstub.c`) add `-fno-optimize-sibling-calls`: 42 kB of code without one tail
  call, and `send_Msg` ends in a plain call to `sss_write`. The mediafs template units have tail calls
  (`devio_info`, 5558, 114d6). `build.sh` lists the objects that take them.
- String literals are plain `.rodata` (not `.rodata.str1.4`): identical literals of different objects are not merged.
  The initializer strings of a unit's variables come before its functions' literals, and a function's own literals
  follow in function order, so variables were emitted first (`-fno-unit-at-a-time` or their position in the file).
- `iofs_module` is the only `.data.rel.ro` object; the static tables are `.data.rel.ro.local`.
- The parked near-misses below were tried with `-O2 -frename-registers`; of them only `iofsmediabt_fs_symlink_get`
  was rebuilt with `-O3` (the same registers differ).

## Converting a function

- A C object covers a run of adjacent functions: an `object` line with its `.text` span (and `.rodata` span for
  the literals it owns) in `layout/iofs-mediabt.link`, source `src/iofs-mediabt/<object>.c`.
- Globals of the library are `extern` and reached through the GOT like in the original; the definitions stay in the
  asm units until a whole original unit is in C.
- Statics and literals of the original unit that the asm part still owns: `tools/unitext.py`. A static declared
  without initializer as `d_<address>` binds to that address; a literal listed in `layout/iofs-mediabt.strings`
  (`<object> <address> "<text>"`) is taken from the asm unit instead of being emitted again.
- A static function still in asm is declared `static ... FUN_<address>(...) __asm__("FUN_<address>")`.
- An object must neither start nor end on an address that is 2 modulo 4: its own `.text` is 4-aligned, and the asm
  unit behind it holds `.long` pool words, which gas aligns to 4 from the section start
  (`iofsmediabt_completion_callback`, 14 bytes at e7d8, has to go into C together with
  `mediaBt_GetPlayerListCreateMsg` behind it).
- `gotword` lines in the link description name GOT loads linkso cannot follow; drop a line when the function that
  loads the word (not the one it names) is C.
- A literal owned by another C object is listed in the strings file like one in asm; linkso adds the `s_<address>`
  symbol to the owning object.

## Original units

Boundaries read from literals that `.rodata` holds twice, from `@GOTOFF` calls and from the nop that pads
`iofsmediabt_fs_attr_close`. The ten objects are these, the split of the last five into four is not settled. fs and
fsys are two units: `fsys`, `use` (the initializers of `iofsmediabt_fs_fsys` and the option table) lie behind
`fs_node_get`'s `audio`, and a unit's variables come before its functions' literals.

| `.text` | `.rodata` | unit | content |
| --- | --- | --- | --- |
| 53a0-588c | 12fac-13064 | mediafs template | `iofs_module`, sizes table, `iofsmediabt_playback_clean`, `control_notify`, `media_node_get`, `media_hier_build`, `media_attr_open`, `current_symlink_get` |
| 588c-5b08 | 13064-130ac | log | `wms_log` |
| 5b08-96f4 | 130ac-143dc | driver (all static) | device callbacks: GCF command sender, info XML, readdir, now-playing, item attributes, event queue update, devctl (5 kB), pulse, timer, device init, connection check, test, `iofsmediabt_mount` (driver init, options) |
| 96f4-112b8 | 143dc-1782c | `gcfstub.c` | `addDevice`, enum/string tables, `processMediaCtrl_*` response parsers, `processMsgRESP`, `send_Msg`, `sendInfoGCF`, `IOFSMedia_BT_regS`, timers, `IOFSMedia_BT_init`/`shutdown`, `create_GCFCommand_CALL`, `parseReadDNames`, `waitResponse`, `send_CMD`, `free_uid_strings`, `processMsgEVNT`, `sGCF_ReaderThread`, `mediaBt_*` |
| 112b8-11474 | 1782c-17860 | devio | `iofsmediabt_devio_mount`, `umount`, three static device callbacks, `devio_alloc`, `devio_destroy` |
| 11474-11774 | 17860-1786c | fs | `iofsmediabt_fs_cpyfname`, `fs_node_get` |
| 11774-11bcc | 1786c-1788c | fsys | the notify callback (11774), `fs_notify`, `fs_devctl`, unmount (1197c) and mount (119cc), `iofsmediabt_fs_fsys`, the option table |
| 11bcc-125e0 | 1788c-178d0 | hier | `mediafs_playback_hier_build`, `count_reported_playback_tracks`, `iofsmediabt_fs_hier_build`, `fs_mapping_mapfile`, `fs_override_io`, `fs_attr_open`, `fs_attr_close` |
| 125e0-126c0 | 178d0-178dc | playback | `iofsmediabt_playback_current`, `iofsmediabt_fs_symlink_get` |
| 126c0-12a68 | - | event queue | three statics, `media_event_init`, `media_event_add`, `media_event_readbuf`, `media_event_getnextlen` |
| 12a80-12f20 | 178dc-178e8 | slog | QNX libc |

## In C

Of the `gcfstub.c` unit only `mediaBt_BrowseFolder` (f108) is still asm (see "Not matched yet"); its variables and
tables stay in the asm units until it is in.


- `responses.c`: `processMediaCtrl_GetMediaPlayers`, `_SendCommand`, `_GetConnectionState`, `_GetMediaState`.
- `streaminfo.c`: `processMediaCtrl_ListPlayerSettingAttributes`, `processMediaCtrl_ListPlayerSettingValues`,
  `str2AInterface`, `processMediaCtrl_GetStreamInfo`. `channelinfo.c`: `processMediaCtrl_GetStreamChannelInfo`.
- `deviceinfo.c`: `processMediaCtrl_GetDeviceInfo`.
- `itemattr.c`: `processMediaCtrl_GetItemAttributesInfo`.
- `settings.c`: `processMediaCtrl_GetMediaPlayerSettings`, `processMediaCtrl_GetRole`.
- `instances.c`: `processMediaCtrl_SetMediaPlayerSettings`, `processMediaCtrl_GetMediaInstances`, `processMsgRESP`,
  `str2MediaSState`, `str2Command`, `processMsgCTRL`, `processMsgABRT`.
- `service.c`: `send_Msg`, `sendInfoGCF`, `IOFSMedia_BT_regS`, `startTimer`, `stopTimer`, `IOFSMedia_BT_init`. The
  `wms_log` calls carry the original line numbers of `gcfstub.c` through `#line`.
- `shutdown.c`: `IOFSMedia_BT_shutdown`. `readdnames.c`: `parseReadDNames`.
- `gcfstr.c`: `getMEDIASTATE_GCFSTR`, `getMEDIACOMMAND_GCFSTR`.
- `call.c`: `create_GCFCommand_CALL`. Its `char dest[50] = "\0"` shares the two-byte constant of
  `processMsgRESP`'s 150-byte array; the error arms are plain `return -1` (the result lives in the frame).
- `send_cmd.c`: `waitResponse`, `send_CMD`.
- `event.c`: `free_uid_strings`, `processMsgEVNT`.
- `reader.c`: `sGCF_ReaderThread`.
- `players.c`: `iofsmediabt_completion_callback`, `mediaBt_GetPlayerListCreateMsg`, `mediaBt_GetPlayerList` (its
  clearing loop has an index of its own), `mediaBt_BrowseFolderCreateMsg`.
- `changepath.c`, `setbrowsed.c`, `playitem.c`, `capabilities.c`, `addressed.c`: `mediaBt_ChangePath`,
  `mediaBt_SetBrowsedPlayer`, `mediaBt_PlayItem`, `mediaBt_GetCapabilities`, `mediaBt_SetAddressedPlayer` and
  `mediaBt_GetAddressedPlayer`, each behind its `CreateMsg`. The literals they share with `players.c` are listed in
  the strings file.
- `adddevice.c`: `addDevice` (`void`: an `int` function falling off its end keeps r0 alive to the end, and the
  scheduler then loads `typeRes` before `lastDevice`), the timer callback at 9758 (static in the original; here a
  global hidden with a file-scope `.hidden`, since `service.c` takes its address from another object) and
  `string2Enum`.
- `enums.c`: `enum2String`, the `str2*` and `*2GCF` tables from `str2MediaType` to `str2StreamingState`,
  `getMediaType`, `getStrDirection`, the two empty `handle_*_RESP` and `processMsgCall`.
- `devio.c`: the whole devio unit.
- `mediafs.c`: the mediafs template from `iofsmediabt_control_notify` to `iofsmediabt_current_symlink_get`
  (`iofsmediabt_playback_clean` is parked, see "Not matched yet"). `fs_dir->node` has a struct type of its own:
  with `hier_getdir`'s type the `nlink++` store and the `w4` load of the new node are taken as non-overlapping
  fields and scheduled across each other. The parent index's middle byte is `attr << 3 >> 16 & 0xff`: GCC's
  `shl_and` form; `attr >> 13 & 0xff` folds into the `<< 24`.
- `fs.c`: the fs unit (built with sibling calls: `iofsmediabt_fs_cpyfname` tail-calls `path_sum`). A name
  starting with `.` is written as `%2E` through its own pointer, the copy pointer advances separately. In
  `fs_node_get` the parent walk is `for (; d->parent != 0 && path[1] < 31; ...)` with the `> 30` test in the body
  (without the redundant `< 31` the loop is rotated the other way and the ENOENT exit shares an epilogue).
- `hier.c`: the hier unit. `mediafs_playback_hier_build` and the readdir part of `iofsmediabt_fs_hier_build` are
  one template (the `fsys_readdir` of `iofs-hbextdrive`): the device call gets the literal 16, not the variable it
  returns into, and the entry loop is `for (; n-- != 0; e++)` with `continue` after the long-name log (a `goto` to
  the increment rotates the loop the other way). `count_reported_playback_tracks` tests the entry's hash in two
  nested `if`s (with `&&` both tests are folded into flags); the walk's `idx != 0 && idx != 0xffffff` is
  branch-free in the original too. The `audio` slot is stored through a `hier_node` pointer (an indexed store
  swaps two registers). `override_io`'s count is an `int` against an `unsigned` index (`cmp/hi i,n`); the close
  callback takes only the device and the path (r6/r7 are scratch in the original).
- `fsys.c`: the fsys unit with `iofsmediabt_fs_fsys` and the option table (`.data`, `.data.rel.ro.local`); the
  option parser is inlined into the mount function. `iofs_module` is defined in `mediafs.c` (the mediafs object
  owns `.data.rel.ro`): its relocations come first in `.rela.data.rel.ro`, so it is the first object's, and with it
  in the asm tail unit they follow those of the tables that unit takes over once fsys owns the last
  `.data.rel.ro.local` entry.
- `playback.c`: `iofsmediabt_playback_current` (`straddstr("playback", ...)`: `/fs/avrcp0/current` is a symlink
  to `playback`, its size the length of that name).
- `test.c`: `iofsmediabt_test` (912c, the driver's test callback: logs `test function called`, returns 0).
- `nowplaying.c`: `iofsmediabt_readnowplaying` (6024) and `iofsmediabt_stat` (6194) of the driver unit.
- `getitemattr.c`: `iofsmediabt_getItemAttr` (61b0). `iofsmediabt_sendcmdGCF`, which it calls directly, is a
  hidden global `FUN_00005b08` in `driver.c`.
- `updateevents.c`: `iofsmediabt_updateEventQueue` (63dc), calling `iofsmediabt_getItemAttr` as the hidden
  `FUN_000061b0`. The failed `getItemAttr` arm comes first (line 894); the track entry's flag byte is stored
  through `*(char *)&ev.u.track.flag` behind the four word stores (a plain member store is scheduled
  differently), and the duration entry sets `attr` behind `index` and `duration`.
- `pulse.c`: `iofsmediabt_pulse` of the driver unit (one `return` behind the `if`: two give the stack adjustment
  before the test).
- `driver.c`: the start of the driver unit, `iofsmediabt_sendcmdGCF` and `iofsmediabt_info`. The unit's functions
  are static and only reached through tables that are still asm, so they carry `__attribute__((used))` until the
  unit is whole.

## Stack-facing behaviour

Verified (the functions are in C):

- A call is answered by a `RESP` whose call id equals `currentCallId`; `send_CMD` returns 0 then, and -1 when the
  message could not be built or no such `RESP` came within 30 s (`currentCallId` is then 0 and a late answer is
  logged and dropped by the reader thread). The `result` value never changes that return code.
- `processMsgRESP` picks the decoder by the reply's source address: `MediaCtrl_GetMediaInstances`, or
  `<instance>` + `_GetStreamInfo`, `_GetConnectionState`, `_GetMediaState`, `_GetStreamChannelInfo`,
  `_GetListPlayerSettingValues`, `_SendCommand`, `_GetMediaPlayers`, `_GetDeviceInfo`, `_GetItemAttributes`,
  `_SetMediaPlayerSettings`, `_GetMediaPlayerSettings`, `_GetRole`, `_SetEventDestination`. The decoders' return
  values are ignored. `processMediaCtrl_ListPlayerSettingAttributes` is tested against `_GetStreamChannelInfo`
  (the original's slip), so a `_GetListPlayerSettingAttributes` reply is never decoded. After a known reply it
  posts `gSemaResponse`; after any other (the `mediaBt_*` replies) it posts `gSemaResponse` and then blocks the
  reader thread on `gSemaParseRespReady` until the caller has read `pRespGcfStruct` itself.
- Reply fields:
  - `MediaCtrl_GetMediaInstances`: `result` (identifier, must be present, value unused), list `media_name`; the
    first element becomes the instance name. Missing fields or an empty list are logged and the name stays.
  - `_GetConnectionState`: `result` (present, unused), `connection_state` (identifier, `str2ConnState`) to
    `*devctlData`; 0 clears the connected flag and the browsed player, anything else sets the flag.
  - `_GetMediaState`: `result` (present, unused), `media_state` (identifier, `str2MediaState`) to `*devctlData`.
  - `_GetRole`: `result` (`str2mediaResult`, stored), `role` (identifier, `str2MediaRole`); role 1 sets the
    connected flag. Without a `devctlData` buffer: 6.
  - `_GetDeviceInfo`: `result` (stored), `name` (string, 0x400), `address` (string, 0x400), `version` (integer).
    Each missing field is logged and the rest is still read.
  - `_GetItemAttributes` (the metadata of command 17): `result` (identifier, `str2mediaResult`, to the buffer at
    0x7d4) and seven strings, each copied into a 249-byte field of the `devctlData` buffer: `title` (0x105),
    `artist` (0x1fe), `album` (0x2f7), `track_number` (0x3f0, and `atoi` of it to the driver state at 0x88c),
    `total_number` (0x4e9, `atoi` to 0x890), `duration` (0x6db, as the stack sends it, a string), `genre` (0x5e2).
    A missing field is logged (level 5, `result` level 2), the others are still copied, and the return value is 1;
    without a buffer 6. Nothing is cleared first: a field the reply lacks keeps what the caller put there.
  - `_GetStreamInfo` (command 18, 20-byte buffer): `result` (`str2mediaResult`, to `+12`), `audio_interface`
    (identifier, `STREAM` 0, `DIRECT` 1, to `+16`), `audio_codec` (identifier, `str2AudioCodec`, to `+0`),
    `num_channels` (integer, `+8`), `sample_rate` (integer, `+4`). Each missing field is logged and makes the
    return value 1, the others are still stored; without a buffer 6.
  - `_GetStreamChannelInfo` (command 19): `result` (to `+0x404`), `oflag` (identifier, `str2Oflag`, to `+0x400`),
    `uri` (string, `strcpy` to the buffer start). Same error handling.
  - `_GetListPlayerSettingAttributes` and `_GetListPlayerSettingValues` (commands 15, 16; the first is never
    decoded, see above): `result` (present, unused), then the list `playerAttribIdList` or `playerValueIdList`,
    whose elements' values go through a four-word local array to `devctlData[1..4]`. The copy loop runs over
    `GCFStruct_CountListElements` without a bound: a list of more than four elements writes over the function's
    other locals. No test of `devctlData`.
  - `_GetMediaPlayerSettings`: `result` (stored), `value` (integer). `_SetMediaPlayerSettings`: `result` (stored).
  - `_SendCommand`: `result` read, unused (twice: the second pass hands `str2mediaResult(result)` to
    `handle_SendCmd_RESP`). `_SetEventDestination`: `result` read, unused.
  - `_GetMediaPlayers`: lists `media_name` and `media_type`, each pair to `addDevice`; sets `timeOutFlalg`.
- `media_command` names by command number (`getMEDIACOMMAND_GCFSTR`): 1 `MEDIA_COMMAND_START`, 2 `PAUSE`, 3
  `RESUME`, 4 `NEXT`, 5 `PREVIOUS`, 6 `FASTFORWARD`, 7 `REWIND`, 8 `NEXT_GROUP`, 9 `PREVIOUS_GROUP`, 10 `STOP`, 11
  `VOLUME_DOWN`, 12 `VOLUME_UP`. `str2Command` (for `MEDIA_EV_COMMAND`) numbers them differently: `STOP` 1,
  `START` 2, `PAUSE` 3, `RESUME` 4, `NEXT` 5, `PREVIOUS` 6, `FASTFORWARD` 7, `REWIND` 8, `VOLUME_UP` 9,
  `VOLUME_DOWN` 10, `NEXT_GROUP` 11, `PREVIOUS_GROUP` 12. Media states: 0 `MEDIA_STATE_UNKNOWN`, 1 `PLAYING`, 2
  `PAUSED`, 3 `STOPPED`.

- `create_GCFCommand_CALL(dev, cmd)` builds `CALL IOFSMediaBT:<++callIDs> <dest> <params>;` and writes it with
  `send_Msg`; it returns the byte count, or -1 when a struct call fails, the text is empty or nothing was written.
  `<dest>` is the instance name plus a suffix, parameters come from `devctlData`:

  | cmd | destination | parameters |
  | --- | --- | --- |
  | 1-12 | `_SendCommand` | `media_command=<getMEDIACOMMAND_GCFSTR(cmd)>` (identifier) |
  | 13 | `_GetMediaState` | - |
  | 14 | `_GetConnectionState` | - |
  | 15 | `_GetListPlayerSettingAttributes` | `handle=<int data[0]>` |
  | 16 | `_GetListPlayerSettingValues` | `handle=<int data[1]>`, `playerAttribId=<int data[0]>` |
  | 17 | `_GetItemAttributes` | `scope=<scope2GCF(data[0])>` (identifier), `uid='<string data[1]>'`, `uid_counter=<int, device + 0x218>` |
  | 18 | `_GetStreamInfo` | - |
  | 19 | `_GetStreamChannelInfo` | - |
  | 20 | `_GetDeviceInfo` | - |
  | 21 | `_GetMediaPlayerSettings` | `attrib=<int data[0]>` |
  | 22 | `_GetRole` | - |
  | 23 | `_SetMediaPlayerSettings` | `attrib=<int data[0]>`, `value=<int data[1]>` |
  | 26 | `MediaCtrl_GetMediaInstances` (no instance prefix) | - |
  | 27 | `_SetEventDestination` | `destination='IOFSMediaBT'` (string) |

  24, 25 and anything above 27 log `Undefined Command Parameter. Can not send any Command` and still send the call
  without a destination.

- `processMsgEVNT` compares the event name (the message's call name) in this order; a missing field is logged
  (`Event: <name>, invalid parameter "<field>". `) and makes it return 1, which the reader thread ignores. "Pulse"
  means: at the end, when the device is mounted (`flags & 2`), `MsgSendPulse(driver->module->coid, -1,
  dev->pulse_code, 0)`. Device fields are offsets into the 0x1214-byte device, `bt` is the shared driver state.

  | event | fields | effect |
  | --- | --- | --- |
  | `MEDIAPLAYER_EV_CONNECTIONSTATE` | `connection_state` (identifier), `codecType` (integer), `device_name` (string), `rc_handle` (integer, value unused) | `bt+0x8f8 = 1`; `bt+0x8e0 = str2ConnState()`: 0 clears `bt->connected` and sets `bt->browsed = -1`, else `connected = 1` and `dev+0x9f4 = 1`; `bt+0x89c = codecType`; name to `bt+0x64`; pulse only when `rc_handle` is there. Each field is read even when an earlier one is missing |
  | `MEDIAPLAYER_EV_MEDIASTATE` | `media_state` (identifier) | `bt+0x8d8 = str2MediaState()`; when 1 (playing): `dev+0x9f4 = 1` and, with an empty string at `dev+0x321`, `dev+0x11fc++`; pulse |
  | `MEDIA_EV_STREAMING_STATE_CHANGED` | `streaming_state` (identifier) | logged only |
  | `MEDIA_EV_COMMAND` | - | nothing |
  | `MEDIA_EV_POSITION_CHANGED` | `track_position`, `track_length` (integers) | `bt+0x8e4`, `bt+0x8e8`; `dev+0x1200 = 1`; pulse |
  | `BSS_AVRCP_BATT_STATUS_CHANGED` | `handle` (integer, unused), `batteryStatus` (identifier) | `bt+0x8dc = str2battState()` |
  | `MEDIA_EV_CHANGED_SYSTEM` | `handle` (integer), `systemStatus` (identifier) | read, unused |
  | `MEDIA_EV_TRACK_START`, `MEDIA_EV_TRACK_END`, `MEDIA_EV_ADDR_PLAYER_CHANGED` | - | pulse |
  | `MEDIA_EV_TRACK_CHANGED` | `uid` (string) | `dev+0x9f4 = 1`, `bt+0x888++` (track count); uid (31 characters) to `dev+0x9fc`; pulse, also without `uid` |
  | `MEDIA_EV_UIDCOUNTER_CHANGED` | - | every one of the four devices that has `+0x188` set and is mounted: `device_refresh(d, 0, 0, iofsmediabt_completion_callback)`, `free_uid_strings(d)`, a pulse to it; then `bt->browsed = -1` |
  | `MEDIA_EV_NOW_PLAYING_CHANGED` | - | mounted: `iofsmediabt_playback_clean(dev+0x40)`; `dev+0x1204 = 1`; pulse |
  | `MEDIA_EV_PLAYER_SETTINGS_CHANGED` | `attrib_list`, `value_list` (integer lists of equal length) | attrib 2 (repeat): value 1, 2, 3, 4 give `dev+0x1208` = 0 off, 1 track, 2 all, 3 group, else 0; attrib 3 (shuffle): value 1, 2, 3 give `dev+0x120c` = 0 off, 1 all, 3 group, else 0, and `dev+0x9f8 = 1`, `dev+0x11fc++`; when either was there `dev+0x1210 = 1` and pulse |

  Any other event name is only logged at level 6 (`received event %s`).
- `free_uid_strings(dev)` frees the list at `dev+0x214` (`next`, `size`) and clears it.
- `IOFSMedia_BT_shutdown()`: frees `pRespGcfString`, clears `thread_shutdown`,
  `StarRec_PAL_TimerUninitializeTiming`, frees the device list back to `medialist` (through `prev`), logs
  `Deinitialization of ReaderThread`, then `StarRec_PAL_ThreadWait(thrd, &ThreadExitCode)` and
  `StarRec_PAL_ThreadDeInit(&thrd)` (each failure logged and asserted) and `sss_close(fildes)`. The two close
  messages are swapped: result 0 logs `Can not close connection `, anything else `Operation Close Connection was
  succed`. Nothing wakes the reader thread first, it blocks in `sss_read`.
- `parseReadDNames()` (no caller in the module): a parser of its own, one `sss_read` into `pRespGcfString`; a
  `RESP` to `IOFSMediaBT` from `MediaCtrl_GetMediaInstances` with the call id `callIDs` is decoded like
  `_GetMediaPlayers` (`media_name`/`media_type` lists to `addDevice`, `timeOutFlalg = 1`).
- `addDevice(name, type)` (near-miss C) appends a 16-byte `{name, type, next, prev}` node (`typeRes`) behind
  `lastDevice`; the name pointer is the reply's string, not a copy.

- The `mediaBt_*` calls (all in C but `mediaBt_BrowseFolder`) build their message themselves, write it with
  `sss_write`, wait 30 s and read `pRespGcfStruct` before posting `gSemaParseRespReady`. Each returns 5 when the
  message cannot be built, written or parsed, 6 on the timeout, else `str2mediaResult(result)` (3 is success; any
  other value is logged and returned without reading further fields):
  - `mediaBt_ChangePath(dev, up, uid)`: up (1) at depth <= 0 and down (0) at depth >= 31 log and return 0 without
    a call. `_ChangePath direction=<getStrDirection(up)> uid='<uid>' uid_counter=<dev + 0x218>`; the answer's
    `num_items` (integer) goes to `dev + 0x210`; up decrements the depth, down increments it and stores the `uid`
    pointer (not a copy) at `path[depth]`.
  - `mediaBt_SetBrowsedPlayer(dev)`: `_SetBrowsedPlayer player_id='<slot player_id>'`; needs `num_items`,
    `uid_counter` (integers) and the list `folder_list`; stores both, sets the depth to the number of
    `folder_list` elements and the state's browsed player to the slot number.
  - `mediaBt_PlayItem(dev, scope, uid)`: `_PlayItem scope=<scope2GCF(scope)> uid='<uid>' uid_counter=<dev +
    0x218>`; only `result` is read.
  - `mediaBt_GetCapabilities(dev, writer)`: `_GetCapabilities player_id='<slot player_id>'`; the list
    `capability_list` holds identifier pairs `capability`/`status`. Per element it writes
    `<name status="value"/>` with the lower-cased rest of both identifiers behind `MEDIA_CAPABILITY_` and
    `MEDIA_CAPABILITY_STATUS_` (lower-cased in place in the reply). An identifier not longer than its prefix is
    logged (`capability string too short`) and the element is written with the previous element's two pointers
    (null for the first). A pair with a missing or non-identifier field is skipped and makes the result 5.
  - `mediaBt_SetAddressedPlayer(dev, id)`: `_SetAddressedPlayer player_id='<id>'`; only `result`.
  - `mediaBt_GetAddressedPlayer(dev, buf, size)`: `_GetAddressedPlayer` without parameters; `player_id` (string)
    is copied with `strncpy(buf, id, size)`, one longer than `size` gives 5 (`string buffer too small`).
  - `mediaBt_BrowseFolderCreateMsg(dev, scope, start, num, text)`: `_GetItemList scope=<scope2GCF(scope)>
    start_item_num=<start> num_items=<num>`.
  - `mediaBt_BrowseFolder(dev, entries, scope, offset, count, &n, &more)` (from `browsefolder.c`, the original's
    instructions): that message; the answer needs `uid_counter` (integer, stored at `dev + 0x218`) and the list
    `item_list`. Per element `item_type` (identifier: `MEDIA_ITEM_TYPE_FOLDER` 0, `MEDIA` 1, `PLAYER` 2 through
    `string2Enum`), `item_name` and `uid` (strings); an element with a missing or wrong field is logged, makes the
    result 5 and still takes an entry slot. Entry `i` of the caller's array is 12 bytes: `+0` the uid, copied
    into a 5000-byte block of the device's `uid_strings` list (a new block when the newest has less room than the
    string; a failed `malloc` gives a null uid), `+4` the mode 0x416d for a folder and 0x8124 for anything else,
    `+8` the name, copied into `pTempFileNameBuffer` (0x4000 bytes shared by all devices, filled from its start on
    every call; the loop ends when a name does not fit). `*n` is the number of elements walked, `more` is never
    written, and nothing bounds `i` by `count`.

- `iofsmediabt_sendcmdGCF(dev, cmd, data, nbytes)` is `send_CMD(dev, cmd, data, nbytes, 1)`: 0, or -1 after
  logging `iofsmediabt: error, dcmd %08X returned %d` at level 5.
- The info XML (`iofsmediabt_info`, the device's info callback): `xmlbuf_del(xml, "media")`, then the element
  `media` with
  - `device` = `AVRCP` and `type` = `A2DP`, both constants;
  - `serial`: without a Bluetooth address (state + 0x464 empty, nothing connected yet) `f:<device path>-d:<state +
    0x5c>` (`f:%s-d:%d`, the `device=` option and the unit number); with an address and AVRCP version <= 0x103 the
    address as the stack gave it in `_GetDeviceInfo`; with a version above 0x103 `<address>-<player id>` (at most
    64 characters, the slot's `player_id`);
  - `name`: the device name (state + 0x64, from `_GetDeviceInfo` or the connection event), or `bluetooth` while
    that is empty.
  The function also builds `wms:` + `netmgr_ndtostr(ND2S_DIR_SHOW, 0, ...)` + the device path in a local buffer
  and does not use it.

- The name tables (`enums.c`, verified). Unknown names give the value in brackets:
  - `str2mediaResult` [0]: `MEDIA_RESULT_NOT_ALLOWED` 0, `NOT_OPEN` 1, `NOT_SUPPORTED` 2, `OK` 3, `PARAMETER_ERROR`
    4, `SYSTEM_ERROR` 5, `TIMEOUT` 6; the `mediaBt_*` calls go on only with 3.
  - `str2ConnState` [0]: `CONNECTION_STATE_DISCONNECTED` 0, `CONNECTED_STREAM_CTRL` 1, `CONNECTED_STREAM` 2,
    `CONNECTED_CTRL` 3. `str2MediaRole` [0]: `MEDIA_ROLE_PLAYER` 1, `MEDIA_ROLE_HEADPHONE` 2.
  - `str2MediaState` [0]: `MEDIA_STATE_UNKNOWN` 0, `PLAYING` 1, `PAUSED` 2, `STOPPED` 3, `SEEKING_FORWARD` 4,
    `SEEKING_BACKWARD` 5. `str2StreamingState` [0]: `MEDIA_STREAMING_STATE_INACTIVE` 0, `ACTIVE` 1.
  - `str2battState` [5]: `BSS_AVRCP_BATT_STATUS_NORMAL` 0, `WARNING` 1, `CRITICAL` 2, `EXTERNAL` 3, `FULL_CHARGE` 4.
    `str2sysState` [0]: `BSS_AVRCP_SYS_POWER_ON` 1, `OFF` 2, `UNPLUGGED` 3.
  - `str2MediaType`/`GCF2MediaType` [4]: `MEDIA_TYPE_AUDIO` 0, `VIDEO` 1, `BT_PLAYER` 2, `BT_HEADPHONE` 3
    (`getMediaType` back, `MEDIA_TYPE_UNKNOWN` otherwise). `str2AudioCodec` [5]: `MEDIA_AUDIO_CODEC_MPEG` 0, `PCM`
    1, `SBC` 2, `AAC` 3, `ATRAC` 4, `UNKNOWN` 5. `str2sampleRate` [0]: `441` 0, `480` 1, `320` 2, `160` 3.
    `str2numChannels`: `2` gives 2, anything else 1. `str2outputType` [1]: `MEDIA_OUTPUT_TYPE_DIRECT_IO` 0, `FILE`
    1. `str2OutCodec` [0]: `ID_OUTPUT_TYPE_CODED` 0, `DECODED` 1. `str2Oflag` [2]: `ID_AUDIO_READMODE_STREAM` 0,
    `WRITEMODE` 1, `READWRITEMODE` 2.
  - Outgoing: `getStrDirection` 0 `MEDIA_DIRECTION_DOWN`, 1 `MEDIA_DIRECTION_UP`; `scope2GCF` 0
    `MEDIA_SCOPE_FILESYSTEM`, 1 `NOWPLAYING`, 2 `PLAYERLIST`, 3 `SEARCH`; `attrib2GCF` 0
    `MEDIA_PLAYER_ATTTRIB_EQUILIZER`, 1 `REPEAT`, 2 `SCAN`, 3 `SHUFFLE` (unused: the settings calls send numbers);
    `value2GCF` 0 to 6 and 8 to 11 (unused).
  - `enum2String(value, &name, table)` and `string2Enum(name, &value, table)` walk a `{value, name}` table that
    ends with a null name: 3 found, 5 not found, 4 for a null argument.

- The mount (`fs.c`, `fsys.c`). The handle paths the device callbacks get are leaf first: `path[0]` the depth,
  `path[1]` the leaf's id (`fs_attr + 0x74`), up to the child of the root; deeper than 31 levels is ENOENT.
  - `iofsmediabt_fs_fsys`: mount size 0x1820, attribute size 0x100, inode size 0x448, version 1. The mount function
    knows one option, `use` (logs `options: use`, 44); anything else goes to `suboptfs`, then `suboptif`. It sets
    the device's mount pointer (`dev + 0x40`), I/O size 0x200, block shift 9, name length 0x400, fragment size
    0x200, the callbacks `node_get` (0xc8), `mapfile` (0xe4), `hier_build` (0xc4), `symlink_get` (0xf0),
    `attr_open` (0xa4), `attr_close` (0xb0), `notify` (0xbc), `devctl` (0xb4) and unmount (0x104), puts the event
    queue in the mount (`media_event_init(mnt + 0x7fc, mnt + 0x800, 0x101c)`, its error is returned), sets mount
    flag 4 and returns what the device's info callback (`iofsmediabt_info`) gives for the mount's XML (mnt + 0x80).
    Unmount: `iofsmediabt_control_notify`, the device's mount pointer cleared, the device's unmount callback
    (0x74) when there is one.
  - `fs_node_get(mnt, ent, flags, name)`: ino 2-4 go to the template (`control`, `current`, `playback`). Ino 5 is
    `audio`: mode 0x8124 (a regular file r--r--r--), nlink 1, flag 0x2000, no time or size, whatever the driver
    state. Any other ino starts as 0x8124 and becomes 0x416d when flag 0x200 is asked and io-fs-media's tree has a
    directory for it; with a name (or flag 0x2000) the device's readdir callback (0x58, `iofsmediabt_readdir`)
    is asked for one entry, id `ent->index`, under the parent's path: none gives ENOENT, else its mode and its
    name through `iofsmediabt_fs_cpyfname` (a leading `.` as `%2E`, longer than 0x400 ENOENT). A name that differs
    is ENOENT. For flag 0x800, 0x200 or 0x100: size 0, nlink 1, all three times the mount's ctime; with 0x200 or
    0x100 the device's stat callback (0x48, `iofsmediabt_stat`) gets the path with the entry itself as leaf (only
    the root gets a mode there); a directory with nlink 1 gets 2. The serial is the ino.
  - `fs_devctl(mnt, ctp, attr, msg, dcmd, data, nbytes, retlen)`, the devctl of every node of the mount: dcmd
    0x216 is answered only when the device has a file count callback (0x6c; the module sets none, so it is
    0x80000001, left to io-fs-media); every other dcmd goes unchanged to the device's devctl (`dev + 0x5c`,
    `iofsmediabt_devctl`) with the node's path as the handle path, `devctl_3gh` on 3G High. So a devctl on
    `/fs/avrcp0/control` has a one-level path (`path[0]` 1), on the mount root `path[0]` 0, on a file under
    `audio/` or `playback/` its id at `path[1]`; the `DCMD_MEDIA_PLAY` and metadata arms read that.
  - `fs_notify`: the device's notify callback (0x64) with the path and a callback that calls io-fs-media's
    `notify`; the module sets none, so it returns 0 and notifications only come from `iofsmediabt_control_notify`.
  - Directory listing (`iofsmediabt_fs_hier_build(mnt, dir, prev, last)`, `hier.c`): for the mount root the
    template's three rows (`control`, `current`, `playback`), then ino 5 is linked behind the last row with the
    hash of `audio`. `audio` gets no directory node, and `fs_node_get` reports it as a regular file in every
    state, so io-fs-media never opens it as a directory; the device's readdir callback (`iofsmediabt_readdir`, the browsing
    tree) is reached only for a directory io-fs-media has a node for, which only a folder-type entry under
    `playback/` (and what lies below it) gets. The `audio/` browsing of the driver unit is not reachable from the
    root.
  - `playback/` (ino 4): `mediafs_playback_hier_build(mnt, dir, prev, count_reported_playback_tracks(mnt, dir))`.
    The count is the number of rows already in the directory's chain whose name hash is neither 0 nor 0xff. Each
    call asks the device's now-playing callback (0x7c, `iofsmediabt_readnowplaying`) for up to 16 entries with
    entry 0 preset to `{id = prev ? prev's id : -1, mode = count}`, the 5th argument 1 when continuing and 3 on
    the first call, and a handle path that is never filled (stack contents). `iofsmediabt_readnowplaying` takes
    the count as its offset, so the tracks come 16 at a time from `mediaBt_BrowseFolder(scope 1)`, at most 256;
    with AVRCP <= 1.3 it gives 0 and `playback/` stays empty. Each entry becomes a row: name the stack's
    `item_name` (a leading `.` as `%2E`; longer than 0x400 logged as `Filename to long '%s', ignoring` and
    skipped), id the uid string pointer, mode 0x8124 for an item and 0x416d for a folder (with a directory node; the
    parent's nlink goes up); any other mode sets bit 0 of the device's status word (0x44). More than 16
    returned: `Too many files returned %d`, 302. A negative count from the callback returns `errno`; EAGAIN (11) also ends the
    chain. `hier_alloc` or `hier_getdir` failing: 23 (ENFILE). The other directories (folders below `playback/`)
    take the same steps with the device's readdir callback and the directory's path.
  - `fs_attr_open`: the template's `media_attr_open`; for what it refuses (ENOSYS: every node that is not
    `control`, `current`, `playback` or a child of `playback`) `fs_override_io` becomes the node's strategy
    (attr + 0x6c). `fs_override_io(attr, flags, bufs, unused, n)`: for a read (`flags & 1`) every buffer with flag
    0x8000 is filled by the device's read callback (0x50) with `(dev, path, data, len, off)`, `off = blkno << 9`
    (64 bits), `len = nblk << 9` clipped to the node's size; a short read is EIO, a path deeper than 31 ENOENT.
    The module sets no read callback (0x50 stays as io-fs-media left it) and `fs_node_get` sets no size for
    `audio`, so reading it calls whatever is there for every block below that size.
  - `fs_mapping_mapfile(ocb, attr, pos, out)`: `out[0] = out[2] = 0`, `out[1] = (size + 511) >> 9` blocks, 0 when
    `pos` is not below that; returns 0. `fs_attr_close`: the device's close callback (0x70, none here) with the
    path.

Read from asm or from near-miss C (the driver unit):


- The driver's timer callback is one function, 8900-912c (`iofsmediabt_timer`, with `iofsmediabt_init_dev` and
  `iofsmediabt_checkConnectedDevice` inlined: their names only survive as `__FUNCTION__` strings). The entries
  898e, 8ba6, 8e4a, 8fc0 and 9080 of `layout/iofs-mediabt.bodies` are pieces of it cut at its literal pools, so it
  has to become C in one piece. `src/iofs-mediabt/timer.c` is that C, not built yet (see "Not matched yet"): it
  compiles to the original's blocks in the original's order with the same calls, constants and stores, so what
  follows is read from a source that reproduces the control flow, not only from the asm.
- A tick (`iofsmediabt_timer(dev)`, once per device slot; io-fs-media calls it again after the number of seconds it
  returns, the state's `poll` at 0x880, see the options below):
  1. log level 7 `dep %d 0x%08x isMounted = %d, canPlay= %d` (player number, device, `flags & 2`, `connected`);
  2. first tick of the slot (`dev + 0x11f4` clear): `iofsmediabt_init_dev` sets `proto = "file"`, `unit =
     module->cfg->flags & 0x3ff` and `dev + 0x20 = state + 0x5c` under the reader mutex, then the flag;
  3. when the state's `conn_changed` (0x8f8) is set: a local `changed = 1`, the address (0x464) and device name
     (0x64) are emptied, `iofsmediabt_checkConnectedDevice` runs, and only its result 0 clears `conn_changed`
     (every failed call returns 48, so the pass is repeated on the next tick of any slot);
  4. mounted and (`connected` clear or `changed`): `iofsmediabt_devio_umount`, log `UNMOUNTED`, `free_uid_strings`,
     `pulse_detach(module->dpp, dev->pulse_code, 0)`. So a mounted slot is always unmounted in the tick that ran
     the connection check, also when the device is still connected, and mounted again on its next tick;
  5. else not mounted, `connected` and the slot's `present` set: `pulse_attach(module->dpp, MSG_FLAG_ALLOC_PULSE,
     0, iofsmediabt_pulse, dev)` (code to `dev + 0x11f8`; on -1 it logs and returns `errno`),
     `iofsmediabt_devio_mount`, log `MOUNTED`.
- `iofsmediabt_checkConnectedDevice` runs from the timer while the driver state's flag at 0x8f8 is set (the
  `MEDIAPLAYER_EV_CONNECTIONSTATE` event sets it) and clears the flag only when the pass ends without a failed call,
  so a failed pass is repeated on the next tick. A pass: command 26 (instance name), 27, 14. A failed call (-1 from
  `send_CMD`: not built or no answer in 30 s) is logged (`GCF_HBWMS_GET_INSTANCIES`,
  `..._SET_EVENT_DESTINATION`, `..._GET_CONNECTIONSTATE`, `..._GET_ROLE`, `..._GET_DEVICE_INFO`), clears
  `connected` (not after command 26) and ends the pass with 48. Not connected after 14: the pass ends as done. Connected: 22 (role), 13 (media
  state to 0x8d8), 20 (`_GetDeviceInfo`: `version` to 0x864, `address` to 0x464, `name` to 0x64, logged as
  `version=%d address=%s devName=%s `). Then the four slots lose player name, player id and their `present` flag
  (device + 0x188), and:
  - version <= 0x103 (AVRCP 1.3 or older): no browsing call at all, slot 0 gets `present = 1`;
  - version > 0x103: `mediaBt_GetPlayerList`. Any return but 3 (5 for a build, write or parse error, 6 for the
    30 s timeout, or the stack's own `result`, 2 for `MEDIA_RESULT_NOT_SUPPORTED`) logs `mediaBt_GetPlayerList
    failed`, sets the stored version down to 0x103 and gives slot 0 `present = 1`: the module falls back to the
    AVRCP 1.3 behaviour for this connection. On 3 the slots named in `player_list` are present (at most four) and
    `mediaBt_GetAddressedPlayer(dev, state + 0x14, 0x40)` follows; when that fails it is logged and the pass still
    counts as done.
  - in every case the browsed player (0x54) becomes -1.
- The timer then mounts a slot that is not mounted when `connected` and its `present` flag are set:
  `pulse_attach` for the notify pulse (code to device + 0x11f8), `iofsmediabt_devio_mount`, log `MOUNTED playerNum=%d
  playerId=%s`. A mounted slot is unmounted (`iofsmediabt_devio_umount`, `free_uid_strings`, `pulse_detach`) when
  `connected` is clear. So on a stack without browsing exactly `/fs/avrcp0` appears, provided commands 26, 27, 14,
  22, 13 and 20 are answered and `_GetConnectionState`/`_GetRole` report a connected player.
- `mediaBt_GetPlayerList` itself is in C (`players.c`): `_GetItemList scope=MEDIA_SCOPE_PLAYERLIST start_item_num=0
  num_items=4`; the answer needs `result` (`MEDIA_RESULT_OK`), `uid_counter` (integer, read and dropped) and the
  list `player_list` whose elements carry the strings `player_name` and `player_id` (64 bytes each kept).
- The devctl handler (6b7c, `iofsmediabt_devctl(dev, handpath, unused, dcmd, data, nbytes, retlen)`, the last three
  on the stack) is one `switch` over the whole command word. `src/iofs-mediabt/devctl.c` is its C, not built (see
  "Not matched yet"): it compiles to the original's prologue, frame and decision tree, so the table is read from a
  source that reproduces the control flow. The result starts as -1; anything not listed returns 0x80000001 (not
  handled here). 48 is `ENOTSUP`, 22 `EINVAL`, 14 `EFAULT`. "version" is the AVRCP version of `_GetDeviceInfo`
  (state + 0x864).

  | dcmd | name in the log | in | out | result |
  | --- | --- | --- | --- | --- |
  | 0x00000e0a | `DCMD_MEDIA_PLAY` | - | - | logs every word of the handle path (`handpath[0]` is the count). Version > 0x103 with `handpath[0]` and `handpath[1]` set: `mediaBt_PlayItem(dev, handpath[handpath[0]] == 0, (char *)handpath[1])`, 0 when it gives 3, else -1. Otherwise command 1, its 0 or -1 |
  | 0x00000e0c | `DCMD_MEDIA_PAUSE` | - | - | command 2, 0 or -1 |
  | 0x00000e0d | `DCMD_MEDIA_RESUME` | - | - | command 3 |
  | 0x00000e0e | `DCMD_MEDIA_NEXT_TRACK` | - | - | command 4 |
  | 0x00000e0f | `DCMD_MEDIA_PREV_TRACK` | - | - | command 5 |
  | 0x80040e10 | `DCMD_MEDIA_FASTFWD` | `int speed` | - | speed 1: command 3 (resume), else command 6 |
  | 0x80040e11 | `DCMD_MEDIA_FASTRWD` | `int speed` | - | speed 1: command 3, else command 7 |
  | 0x40010e64 | `DCMD_MEDIA_SONG` | - | string | `iofsmediabt_getItemAttr(dev, handpath, &attr)`; 0: `*retlen = straddstr(attr->title, 0, &data, &nbytes)`; else 48 |
  | 0x40010e65 | `DCMD_MEDIA_ALBUM` | - | string | the same with `album` |
  | 0x40010e66 | `DCMD_MEDIA_ARTIST` | - | string | `artist` |
  | 0x40010e67 | `DCMD_MEDIA_GENRE` | - | string | `genre` |
  | 0x40010e6a | `DCMD_MEDIA_TRACK_NUM` | - | string | `track_number` (the string, not a number) |
  | 0x00000e6b | `DCMD_MEDIA_DURATION` | - | - | `*retlen = atoi(attr->duration)`, nothing in the buffer; 48 when the attributes fail |
  | 0x40100e72 | `DCMD_MEDIA_INFO_STREAM` | - | 20 bytes | command 18 into a local 20-byte structure, `memcpy(data, &info, nbytes)` (the caller's length, not 20); 48 on failure |
  | 0x40010e13 | `DCMD_MEDIA_GET_SHUFFLE` | - | 1 byte | version > 0x100 only, else 48 and byte 0 (`function not supported by this AVRCP version`). Command 21 with `{attrib 3, value 0, result}` (12 bytes); failed call or `result` != 3: 48, byte 0. Value 1, 2, 3 give byte 0 (off), 1 (all), 3 (group), anything else 0; the byte also goes to `dev + 0x120c`. Result 0 |
  | 0x80010e14 | `DCMD_MEDIA_SET_SHUFFLE` | 1 byte | - | version > 0x100: command 23 with `{attrib 3, value, result}`, value 1 for byte 0, 2 for 1, 3 for 2, 3 and 4, 0 for anything else (`illegal shuffle value %d`, still sent). Failed call, or version <= 0x100 (no call, the result is still -1): 48 `setting shuffle returned error`; `result` != 3: 48; else `dev + 0x9f8 = 1`, `dev + 0x11fc++`, the notify pulse, 0 |
  | 0x40010e15 | `DCMD_MEDIA_GET_REPEAT` | - | 1 byte | as `GET_SHUFFLE` with attrib 2: value 1, 2, 3, 4 give byte 0 (off), 1 (track), 2 (all), 3 (group), else 0; the byte to `dev + 0x1208` |
  | 0x80010e16 | `DCMD_MEDIA_SET_REPEAT` | 1 byte | - | as `SET_SHUFFLE` with attrib 2: value 1 for byte 0, 2 for 1, 3 for 2, 4 for 3 and 4, 0 else (`illegal repeat value %d`); no pulse and no change count on success |
  | 0x40400e19 | `DCMD_MEDIA_PLAYBACK_STATUS` | - | 0x40 bytes | `memset(data, 0, nbytes)`, the layout below, always 0 |
  | 0x80010e8a | `DCMD_MEDIA_SET_XML` | `path\0value\0` | - | 22 when `data[nbytes - 1]` is not 0 or `nbytes - 2 <= strlen(data)`; a path other than `/device/media/AVRCP/activeplayer/@id` 22 (`illegal xml path: %s`); else `mediaBt_SetAddressedPlayer(dev, data + strlen(data) + 1)`: 14 when that is not 3, and on success the result stays the initial -1 |
  | 0x40010e8b | `DCMD_MEDIA_GET_XML` | - | text | `*retlen = wms_build_xml(dev, data, nbytes)`; -1 gives `errno`, else 0 |
  | 0x40010e6e | `DCMD_MEDIA_URL` | - | string | returns 48 at once without a `device=` path; else `wms:` + `netmgr_ndtostr(ND2S_DIR_SHOW, 0, ...)` + the device path in a 0x400 buffer, `*retlen = straddstr(url, 0, &data, &nbytes)`, then `memcpy(data, url, nbytes)` of the whole caller length; 0. The audio input name the 3G+ io-media asks for after opening the mount's device |
  | 0x40010e37 | `DCMD_MEDIA_READ_EVENTS` | - | events | 48 unless the `events` option is set; else the event queue is refreshed (63dc, `dev`, `handpath`), `*retlen = media_event_getnextlen(dev->playback->events)` (playback + 0x7fc) and, when that is below `nbytes`, `*retlen = media_event_readbuf(events, data, nbytes)`; 0 |

- No arm checks `nbytes` against the size it writes: the version gates are the only guards. The gate of the four
  shuffle/repeat codes is version > 0x100 (AVRCP 1.3 and up), that of `PLAY` with a uid, of the `activeplayer` id
  and of the alternatives in the XML is version > 0x103.
- `PLAYBACK_STATUS` layout: `+0` flags, `+4` state, `+8` speed from the media state (0 unknown: 0, 1, 1000 and the
  log `state is unknown!`; 1 playing: 0, 1, 1000; 2 paused: 0, 2, 0; 3 stopped: 0, 0, 0; 4 seeking forward: 1, 1,
  2000; 5 seeking backward: 2, 1, 2000; anything else: 0, 1, 1000 and `illegal state!`). With the `events` option
  the queue is refreshed and flag 8 is set while an event waits, cleared otherwise. While `dev + 0x1210`
  (`settings_changed`) is set: byte `+48` repeat, `+49` shuffle, flag 0x100, and the device flag is cleared. `+24`
  position (state + 0x8e4), `+20` length (0x8e8), `+16` the track number minus 1 with `events`, else the count of
  `MEDIA_EV_TRACK_CHANGED` (0x888), `+28` 0, `+12` the total number of tracks (0x890), `+32` -1, `+44` the device's
  change count (`dev + 0x11fc`). The level 5 log line of the status is written when the media state differs from
  the last one logged (state + 0x8fc) or 500 ms (`StarRec_PAL_getCurrentTime`) have passed since (0x900); the calls
  skipped in between are counted at 0x904.
- `wms_build_xml(dev, data, nbytes)` (inlined into the handler, its own `__FUNCTION__`): an `xmlTextWriter` over an
  `xmlBuffer`; -1 when the buffer cannot be made, -1 and `errno = EIO` when the writer or the document start fails.
  Document `1.0`/`UTF-8`/`yes`:
  `<device api_version="1"><interface type="device" path="<device= path>"/><media><AVRCP><version><major
  value="1" valuetype="int"/><minor value="0|3|4" valuetype="int"/></version><activeplayer id=".."
  alternatives=".."/><capabilities><player name="<player_name>" id="<player_id>"/>...</capabilities></AVRCP>
  </media></device>`. Version 0x100, 0x103 and 0x104 give 1.0, 1.3 and 1.4, anything above 0x104 gives 1.4 and
  anything else 0.0. With version > 0x103 the id is `mediaBt_GetAddressedPlayer` (64 bytes, a failure is logged and
  the id stays empty) and the alternatives are the `player_id`s of the present slots joined with commas (64 bytes,
  `alternatives buffer too small` when one does not fit); otherwise both are empty. `mediaBt_GetCapabilities(dev,
  writer)` writes the capabilities (`no capablilities available` when it does not give 3). With a buffer the text
  is copied (`min(use, nbytes)` bytes) and ended at `min(use, nbytes - 1)`; the return value is the text length + 1.
- `iofsmediabt_getItemAttr(dev, handpath, &attr)` (61b0, from `getitemattr.c`, the same calls and tests as the
  original): logs the handle path; version <= 0x100 gives 48 (`no metadata for avrcp version 0x%x`). The device
  holds two attribute buffers of 0x7d8 bytes (`scope`, `uid`, the seven strings, `result`): the playing track's
  at `dev + 0x21c` and a browsed item's at `dev + 0xa1c`. A pending `MEDIA_EV_TRACK_CHANGED` (`dev + 0x9f4`)
  clears the first buffer's uid and the flag. Without a handle path (`handpath[0]` or `handpath[1]` zero) it asks
  for scope 1 (now playing) and the uid of the last track event (`dev + 0x9fc`) into the first buffer; with one for
  uid `handpath[1]`, scope 1 when `handpath[handpath[0]]` is 0, else scope 0 (file system), into the second. Scope
  and uid pointer equal to what the buffer holds: `attributes up to date`, no call. Otherwise, with version > 0x103
  and another slot browsed, `mediaBt_SetBrowsedPlayer` (a result other than 3, and other than 2 for scope 1, gives
  48), then command 17 with the buffer and 0x400 bytes; its -1 is returned after `error getting attributes`.
- `iofsmediabt_readnowplaying(dev, handpath, pos, count)` (6024, verified): 0 with version <= 0x103. When the
  state's addressed player id (0x14) is set and differs from the slot's `player_id`: log `now playing requested
  for playerId=%s but current playerId=%s`, `errno = ENOENT`, -1. When the browsed player is another slot:
  `mediaBt_SetBrowsedPlayer(dev)`, and any result but 3 or 2 gives `ENOENT`, -1. `pos->offset + count > 0x100`
  gives 0. Then `mediaBt_BrowseFolder(dev, pos, 1, pos->offset, count, &n, &more)` (scope 1, now playing): 3 gives
  `n`, anything else `no more entries in now playing` and 0.
- `iofsmediabt_stat(dev, handpath, st)` (6194, verified): for the root (`handpath[0] == 0`) the mode at `st + 20`
  becomes 0x416d (a directory, 0555); always 0.
- `iofsmediabt_readdir(dev, handpath, pos, count)` (5d90, from `readdir.c`, which has the original's instructions):
  0 with version <= 0x103; `mediaBt_SetBrowsedPlayer` when another slot is browsed (not 3: `ENOENT`). The handle
  path is leaf first (`handpath[0]` the depth, `handpath[depth]` the root; a zero there returns 0), the device keeps
  the browsed path root first (`dev + 0x18c` the depth, `dev + 0x190 + 4 * level`). It goes up
  (`mediaBt_ChangePath(dev, 1, "")`) while the depth is above 32, finds the common prefix, goes up to it and down
  (`mediaBt_ChangePath(dev, 0, uid)`) level by level; a failed step sets the browsed player to -1 and gives
  `ENOENT`. With `dev + 0x210` (the folder's item count) above `pos->offset` it clips `count` to the rest and
  returns the count of `mediaBt_BrowseFolder(dev, pos, 0, pos->offset, count, &n, &more)`, else 0.
- `iofsmediabt_pulse` (8894, verified, `pulse.c`): the notify pulse handler logs `iofsmediabt: notifying` at level
  7 and calls `iofsmediabt_control_notify(dev->playback)` when the playback node exists.
- The options (`iofsmediabt_mount`, 9170, read from asm): the state is `calloc(1, 0x908)`; four devices from
  `iofsmediabt_devio_alloc` get the callbacks readdir 5d90, 6194, devctl 6b7c, info 5b84, timer 8900, test 912c and
  6024, their slot number at 0xc4 and the mount name `/fs/avrcp<n>`; defaults `device` = `strdup("/dev/wms/player1")`,
  `poll` (0x880) = 1000, `rcount` (0x884) = -1, the unit at 0x5c = -1, `connected` = 1 and `conn_changed` = 1 (so
  the first tick runs the connection check, whose `_GetConnectionState` answer clears `connected` again). `getsubopt` tokens: `use` (prints the help, 44), `device=<path>` (`snprintf(device, 4,
  value)`: only three characters of the value arrive; without a value 22), `verbose[=n]` (`strtosize`, a short at
  0x8f0), `poll=<n>` (`strtosize(value, 0, 1, 60)` to 0x880), `mount=<path>` (`strdup` to 0x8f4, default
  `/fs/avrcp%#`), `rcount=<n>` (to 0x884), `events` (0x8a0 = 1, enables `DCMD_MEDIA_READ_EVENTS`). Then the two
  mutexes, the semaphore, `IOFSMedia_BT_init`, the reader thread and `timer_setdev(dev, 1)` for each slot. The
  timer returns `poll` unchanged, and io-fs-media's timers count milliseconds (`timer_setdev(dev, ms)` in the
  other modules), so the tick is 1 s by default although the help says `default 3 secs`.
- More from `mount.c` (the same blocks and calls as the original, see "Not matched yet"): the option parser is an
  inlined `iofsmediabt_options(slot 0, options)` that works on the copy of the option string the last
  `iofsmediabt_devio_alloc` got. `verbose` without a value is `strtosize("1", 0, 0, 0x40000000)`; `device` without a
  value logs `Invalid device` only when `verbose` is already set; an unknown token goes to `suboptif`, whose error
  ends the parse. A failed `calloc` or `iofsmediabt_devio_alloc` returns 11 (the slots allocated before stay);
  `IOFSMedia_BT_init` is called with the state pointer and a result <= 0 gives 11; a failed `pthread_create`
  returns its error. A failed `pthread_mutex_init` or `sem_init` only logs and returns 0: io-fs-media then has a
  driver without reader thread and without timers. Mount names and `timer_setdev` come last, so a slot only ticks
  when everything before succeeded.
- The event queue (`READ_EVENTS`, `PLAYBACK_STATUS` with the `events` option) is filled by
  `iofsmediabt_updateEventQueue(dev, handpath)` (63dc, `updateevents.c`), always returning 0 or the
  `iofsmediabt_getItemAttr` error. Entries are a 200-byte structure `{type, size, ...}` handed to `media_event_add`
  with `size` bytes:
  - `dev + 0x9f4` (track changed) set: `getItemAttr` with the caller's handle path; on success type 2 (21 bytes:
    `+8` track number - 1, `+12` `atoi(duration)`, byte `+16` 0), then six type 4 entries (`+8` attribute: 1 title,
    3 artist, 2 album, 4 genre, 7 track number, 9 duration; `+12` the index, `+16` the duration, `+0x44` the text,
    at most 127 characters; `strlen + 0x49` bytes). The flag is cleared also when the attributes fail.
  - `dev + 0x1200` (position) set: type 3 (20 bytes: track number - 1, `bt + 0x8e4` position, `bt + 0x8e8` length).
  - `dev + 0x1204` (now playing) set: type 5 with the text `MEDIABT_EVENT_NOW_PLAYING_CHANGED` at `+8`
    (`strlen + 13` bytes).
  A full queue is only logged; each flag is cleared either way.

## Not matched yet

- `iofsmediabt_playback_clean` (53a0, 360 bytes; `playback_clean.c`, not built, gives 360 with 22 halfwords
  different): every instruction is the original's, only renamed registers differ, from the `mcache_set` call on
  (the original puts the PLT offset in r8 and the stacked zero in r0, ours r0 and r4) and in the loop test and the
  final store. The `if (e) do { } while (e)` form brought it from 44 to 22. Ruled out: `for` and `while` loops,
  `continue`, a `break` test, the operand order of the `|=` and of the table store, a temporary for `*p`, `p = 0`
  before the `hier_getdir` call or behind the first link read, the final `if`/`else` swapped (29), `int`
  link and table types, `hier_getdir`'s result as `fs_dir`'s node type, an unprototyped `mcache_set`,
  `-fno-optimize-sibling-calls`.
- `iofsmediabt_fs_symlink_get` (12620, 160 bytes; `symlink_get.c`, not built, gives 160 with 15 halfwords
  differing, registers only): ino 3 goes to `iofsmediabt_current_symlink_get`; otherwise ENOSYS without the media
  callback at 0x4c, else the attribute chain up to the root goes into `path[1..]` (ids at 0x74, `path[0]` the
  count, ENOENT past 31) and the callback gets `(media, path)`. The original takes r0 as the callback's base and r4
  for `path[0] = 0`, ours r6 and r0. Ruled out: `while`, the reset in the `for`, a second pointer, the
  `path[0] < 32 &&` loop test of `iofs-hbextdrive`, the callback test as the enclosing `if`, an inline path
  helper (worse).
- The event queue unit (126c0-12a68; `evqueue.c`, not built, same 936 bytes with 19 halfwords differing,
  registers and one store order). The queue is a 32-byte header `{size, free, start, wpos, rpos, head, tail}`
  in front of a ring; an event is an 8-byte `{alen, total, next}` header (ring offsets, `total` = 8-aligned
  length + 8) then `{type, alen}` and the payload past the caller's first 8 bytes; `add` drops the oldest events
  until the new one fits (ENOMEM when it never can), `readbuf` copies whole events while they fit. The ring
  routines take the ring as a pointer of its own (`&q->ring`): with `q` alone the duplicate register and the
  spilled `total` of `readbuf` and `add` do not appear. Left: `init` uses r2-r4 where ours takes r3-r5, `add`
  swaps r8 (ring) and r9 (queue), `readbuf` stores `total` after the head load. Ruled out: chained
  assignments, `sizeof`-based offsets, `len -= 32`, a nested malloc test, `(struct ring *)q`, the declaration
  order of `add`, the order of the three updates in `readbuf`, inline helpers for dropping and reading an
  event.
- `wms_log` (588c, the whole log unit, 636 bytes; `log.c`, not built, gives 620): the varargs prologue differs and
  nothing else. Our GCC turns the `add #-8` and DF store of each of `fr4`-`fr11` in `__builtin_saveregs`'s save
  area into a pre-decrement (flow's `try_pre_increment`), the original keeps every add and gets the split's `add
  #4; fmov fr10,@r8; fmov fr11,@-r8` per pair. With the original's 25 save instructions pasted into our `.s`
  the function is identical, pool included. The same pre-decrement comes with `-O1`, `-Os`, the SJLJ 3.4.4 and
  QNX's 3.3.6, and no 3.4.4 option keeps flow from it, so this is a difference of QNX's compiler. Read from it:
  `level` against the state's `verbose` (an `unsigned short` at 0x8f0); without a device the text goes only to
  `slogf(0x32000003, level, "AVRCP:%s(%d): %s", func, line, text)`; with one it goes there while `verbose >=
  level`, and `CTRL INFO|ERRO IOFSMediaBT MSG='<func>(<line>) <text>';` goes to the stack through `send_Msg`
  with `ERRO` for level <= 2, `INFO` for 3-5 and for higher levels while `verbose >= level`, when it fits 0x1000
  bytes; `errno` is restored.

- `iofsmediabt_timer` (8900, 2092 bytes; `timer.c` gives 2096 with every block in place). With the object line
  `object timer .text 00008900 0000912c .rodata 00013db8 00014124` and the strings line `timer 13b38
  "mediaBt_GetAddressedPlayer failed"` it builds. What the shapes in the file settled: `changed` is a plain local
  set in the timer (not through a pointer: the test `mounted && changed` is the branch-free `negc` pair, which
  needs a non-addressable variable); `initialized = init_dev() == 0` gives the `sett`/`movt`; the frame slots
  0x410-0x41c give the declaration order `state`, `conn`, `role`, `info`; `ret` is a variable that stays 0 (a
  literal 0 in the logs is further off). What differs:
  - at 8976, behind the `init_dev` block, the original computes `dev + 0x7c` again. CSE skipped the block in ours
    and not in the original, so the original's block held a label when CSE ran (a second `return`, or a branch
    CSE folds). `if (ret != 0) return ret;` or `if (dev->initialized) return 0;` in `init_dev` bring the
    recomputation (2100 bytes then) but `dev` moves from r9 to r10 and the first block is scheduled differently.
    The `if (init_dev(dev) == 0) initialized = 1; else initialized = 0;` now in `timer.c` gives the label (if-conversion
    makes the `movt` after CSE) and the original's first 81 instructions, at 2100 bytes; `!init_dev(dev)` and `?:`
    do not;
  - in the `GCF_HBWMS_GET_DEVICE_INFO` failure arm the original stores `ret` (r11) to `connected`; ours spills
    the result of the `_GetMediaState` call and uses that as the zero, so the CSE path from `ret = 0` is cut
    before that arm. Writing the disconnected arm as an early `if (!connected) { ...; return 0; }` is worse
    (2180). `dev->bt->connected = ret` there changes nothing; `ret = sendcmdGCF(dev, 13, ...)` in the test (the
    same behaviour, `ret` is 0 on that path) removes this spill (276 lines of difference instead of 351) but then
    the `_GetRole` result is spilled and used as the zero in the `_GetMediaState` arm; assigning the role call to
    `ret` too is worse (2116). So the original's CSE knew none of the call results as zero on the success paths.
  - the timer's own blocks differ in renamed registers too (from the unmount test on: the original's
    `dev->bt` copies go through r3/r4, ours r1/r3, so delay slots steal other instructions). Worse: `return ret`
    for the final or the disconnected `return 0` of the check (2080 bytes), the unmount test as `mounted &&
    (!connected || changed)` or with its two halves swapped.

- `iofsmediabt_readdir` (5d90, 660 bytes; `readdir.c` gives 660 with 53 words different): every instruction is the
  original's, but `dev` and the level counter `i` have each other's register (r9/r10 against r10/r9), and the
  scratch registers of the three error exits follow from that. Global allocation ranks `dev` (20 references, live
  over 158 instructions) just ahead of `i` (20 references, 242 instructions, set at the top because the `depth >
  32` loop lies between it and its loop); the original ranks `i` first. Ruled out: `while`/`for` forms of the three
  loops (same code or other code), the version test as an enclosing `if`, a local copy of the device pointer
  declared behind `i`, a `do { } while (0)` around the log, a second variable copied into `i` (CSE folds the
  constant and the loop's entry tests go). The priorities are not close: from the `-dl` dump's block
  frequencies, `dev` has 20 references with frequency 6450 over 158 insns (priority 1633) and `i` 20 references
  with frequency 7538 over 242 insns (1246), so `i` needs a live range of about 185 insns or a third more
  frequency. `i = 0` set later shortens it but loses the original's zero at the top (`for (i = 0; ...)` folds the
  first loop's `i ?` tests, 634 bytes). Also no change: `int i`, `int depth`, `i` declared first.
- `iofsmediabt_devctl` (6b7c, 7448 bytes with `wms_build_xml` inlined; `devctl.c` gives 7488). With the object
  line `object devctl .text 00006b7c 00008894 .rodata 00013600 00013d8c` and the strings lines `devctl 1320c
  "handpath[%d]: 0x%x"`, `13100 "device"`, `13108 "type"`, `130f0 "media"`, `130f8 "AVRCP"`, `13120 "name"`, `13158
  ""` it compiles. What the file settled, each from the entry block (6b7c-6bce), which now differs in one
  instruction:
  - `dev`, a copy of `data`, the result and the log flag live in the frame (0x8c0-0x8cc) as plain spills: each case
    has a low frequency, so their priority is below that of the short pseudos in the arms;
  - the data pointer exists twice: the parameter (r11) and a local copy (frame). CSE replaces the copy by the
    parameter wherever its path from the entry reaches, so the copy shows only behind jump tables and joins (the
    `get.value` arms, `dev->shuffle = *out`, the status block), and the parameter is the canonical one because its
    last use (`READ_EVENTS`) lies behind the copy's;
  - r9 holds a zero all three initial stores use (`quiet`, `buf[0]`, `buf[0x3ff]`) and the arms reuse for byte
    stores: an `int` variable of its own assigned to all three, with `quiet` marked addressable (`(void)&quiet`
    here; the original must take its address in something that leaves no code) so that the zero and not `quiet`
    is CSE's canonical register. Literal zeros give two zero registers in every order tried, and the data
    parameter then loses r11;
  - `ret = -1` is declared with its initializer between the copy pointer and `p`/`n`, which are assigned as
    statements (the store order dev, ret, copy, p, n, quiet against the slot order dev, copy, ret, quiet).
  What differs: `mov r5,r13` (the handle path) is the first instruction of ours and the last of the original's
  entry block, so the original copies the parameter behind the initial stores; a local `path = handpath` there
  leaves both registers alive (the parameter stays CSE's canonical one inside the first path). Behind that the
  arms have the original's instructions with other scratch registers and some stores on the other side of a call
  (`ret = 0` in `READ_EVENTS`).

- `mediaBt_BrowseFolder` (f108, 1388 bytes; `browsefolder.c` gives 1380). With the object line `object browsefolder
  .text 0000f108 0000f674 .rodata 000172d8 00017370` and the strings lines `browsefolder 14d8c "result"`, `171d0
  "sss_write failed"`, `171e4 "timeout waiting for response"`, `17224 "GCFStruct_GetIdentifier %s failed"`, `17254
  "GCFStruct_GetNextFV4Name %s failed"`, `164b0 "uid"`, `164b4 "uid_counter"` it compiles to the original's
  instructions with one frame slot elsewhere: the list cursor `item` has the first of the thirteen spill slots
  (32) in ours and the last (80) in the original, which costs the original four `mov #80,r0` and shifts the other
  twelve slots by 4. Reload hands out the slots in pseudo order (`tmp`, the `pRespGcfStruct` address, the hoisted
  `item_type` and format literals, the inlined allocator's four values, the hoisted `item_name` and `uid`, the two
  entry pointers of strength reduction), so in the original `item` either was numbered behind the loop pass's
  pseudos or held a hard register after global allocation and lost it in reload. Ruled out: the cursor set in the
  `for` head or in a `while`, `i++` before `item = item->next`, `item->value` kept in a local, `tmp` set before
  `item`, the entry array without a local pointer, an `end = tmp + len` local, the mode as `?:`. Global
  allocation is not close to giving `item` a register: the loop lies behind eight unlikely branches, so every
  reference there weighs 1 and `item` (8 references over 229 instructions) ranks far below the literal copies that
  take r8 inside the loop (4 references over 20); r13 holds the entry array until the loop's preheader, behind the
  cursor's first assignment. The declaration's place does move the slot: `item` declared in the final `else` block
  is numbered behind the `pRespGcfStruct` address and takes the third slot (40), so the slots follow the pseudo
  numbers. But the two strength-reduction pointers that come before `item` in the original are created by the loop
  pass, so no declaration place reaches slot 80; the late ways to a slot in reload are a `REG_EQUIV` memory that
  proves invalid (needs a pseudo set once) and a pseudo spilled from a hard register (reload uses only r0-r2 here).
  Also ruled out: `if (item) do { } while ((item = item->next) != 0)`, `item` declared last.
- `iofsmediabt_mount` (9170, 1412 bytes; `mount.c` gives 1412 with 23 words different, all register choices in two
  blocks). Its object would be `object mount .text 00009170 000096f4 .rodata 00014150 000143dc .data.rel.ro.local
  00018960 000189a8` with the strings line `mount 13100 "device"` (the help table's first entry is the literal
  `iofsmediabt_info` owns); the `.rodata` comes out in the original's order (both `__FUNCTION__`s, the option
  strings, the help strings, the literals). Settled: the option parser is a static function inlined into the mount
  function with its tables as `static char *const` locals; `ctx = { { name } }` (the temporary and its copy);
  `_alloca`, not `alloca` (QNX's `alloca` adds a stack check); `ret = 11` set only in a `bt == NULL` arm of an
  `if`/`else` (an initialized `ret` returned early is folded to `mov #11,r0`, and the label of the `else` keeps
  reload from reusing r0 for `bt + 4`); one variable each for the device of the allocation loop, slot 0 and the
  device of the mount name loop (a shared one lives across calls and takes `options` out of r13). What differs:
  `-frename-registers` gives a short chain r0 where the original has r2, once for the constant of `bt->connected
  = 1` (so the copy for `dev + 64` reads r3; without renaming it reads r0 as in the original) and once for the copy
  of `ctx`'s temporary at the start of the inlined parser, with the following chains one register lower. Ruled
  out: the `dev != NULL` arm first, `(dev = ...) == NULL`, a `do`/`while` loop, the `connected` store elsewhere in
  the loop, a second pointer for the callback stores, `ctx` with `, 0` or an `arg` parameter (57 words) or member
  assignments (1396 bytes), the declaration order. The `-dn` dump shows the mechanism in the loop body block:
  the three short chains of the `connected` constant, the `readdir` store and the `stat` store end in r0, r2, r1
  in ours and r2, r1, r0 in the original, a rotation by one in the least-recently-stamped choice, so a block
  numbered earlier stamps the registers in another order there. With r0 taken by the constant, the hard-register
  copy propagation can no longer read the call result in r0 for the `dev + 64` copy. Worse: the `bt != NULL` arm
  first, the `opts` test inverted (`opts = ""` first) or `opts = ""` set before the test, `unsigned i`,
  `dev->bt` and `bt->devs[i]` stored in the other order; `dev` declared inside the loop changes nothing.

## Source shapes

- An assignment whose right side is a call of another type than the left side (`err_result = sss_write(...)`,
  `size_t` to `int`; a `pal_result` into `int`) loads the left side's GOT address before the call and keeps it in a
  callee-saved register; with equal types the address is loaded after the call.
- A result variable returned on one path only as its initial constant stays a register (`mov #-1,r10` at the
  top of `IOFSMedia_BT_init`) when that path and the assigning path join in one `return`; the block order follows
  the source order of the `if`/`else` arms and decides the renamed registers.
- `return err_result;` right after a log call reads the global through the address register of the assignment
  before it; one shared `return` at the end loads the GOT address again.
- Arms of an `if`/`else` whose blocks both hold calls are laid out in source order, and so are their pseudos: the
  renamed registers of the arm that comes second depend on it (`sGCF_ReaderThread`: the call id mismatch log is the
  `if` arm, `processMsgRESP` the `else`). A `return` inside an arm marks it unlikely and moves it out of line; the
  reader thread's error arms have none and share the final `return 0`.
- A register that seems to hold a compared value across a call is an argument: `GCFParse_FreeGCFStruct(parser,
  pRespGcfStruct)` takes the pointer it just tested in r5.
- The `mediaBt_*CreateMsg` functions are one template (`players.c`): locals in the order `msg`, `dest[50]`, `ret`
  (`msg = 0` is stored before the array is cleared, with a zero of its own), an `else if` chain of the
  `GCFStruct_Add*`/`Append*` calls that each log and set `ret = -1`, and the `GCFStruct_FreeGCFStruct` after the
  outer `if`. `GCFCreator_Create` is the last link of that chain (skipped after a failed step) in all but two:
  `mediaBt_GetPlayerListCreateMsg` and `mediaBt_GetCapabilitiesCreateMsg` call it in any case, in an `if` of its
  own behind the chain. `mediaBt_GetCapabilitiesCreateMsg` declares `ret` before `dest`: `dev` and `ret` have
  nearly the same allocation priority there (7 references each, 377 against 378), and the few instructions `ret`
  lives longer hand r8 to `dev`.
- `mediaBt_GetCapabilitiesCreateMsg` has the four parameters of `mediaBt_GetPlayerListCreateMsg` (`dev`, two unused
  integers, `text`) and is called with `0, 4` like it.
- A `while` or `for` whose test has no call gets its entry test from `duplicate_loop_exit_test`, a copy of the bottom
  test. An entry test that shares a constant register with the bottom test, or computes its value straight into
  r0, was written out: `if (cond) do { } while (cond);` (`enum2String`). A plain `bt` there where ours gets
  `bt.s` with the target's first instruction is a branch predicted not taken: `__builtin_expect(cond, 1)` on the
  entry test (`string2Enum`; without it the branch has no prediction and reorg fills it from the target).
- A function that only maps a number to a literal: `const char *s = "<default>"; switch (n) { case 0: s = "..";
  break; .. } return s;` loads the default before the range check; the literals lie in `.rodata` in source order
  of the cases (`scope2GCF`: 0, 3, 1, 2; `value2GCF`: 0, 11, 10, 9, 8, 6, 5, 4, 3, 2, 1). `return` in every case
  gives other code (`getMEDIACOMMAND_GCFSTR` is written that way).
- The `str2*` functions that test every name (`if` after `if`, no `else`) and those that stop at the first
  (`else if`) differ in the calls made, so the form is read off the asm: `str2MediaType`, `str2ConnState`,
  `str2MediaState` and `str2StreamingState` are chains, the others test all.
- A static function of the original that one C object defines and another C object references by its
  `FUN_<address>` name: define it global and add `__asm__("\t.hidden\tFUN_<address>");`, else linkso's added symbol
  is exported.
- The first zero store through a register of its own and every later one through the result variable's register:
  the result variable is declared (with `= 0`) behind the first pointer (`char *result = 0; int ret = 0; ...`), or
  first of all when every store uses its register (`processMediaCtrl_GetStreamInfo`). CSE takes `ret` as the
  canonical zero from its assignment on because it lives to the end of the function.
- An array cleared by `int values[4] = { 0, 0, 0, 0 }` (also `memset`) gets zero registers of its own; the
  original's four stores through the `ret` register are four assignments `values[0] = 0; ...`, and a pointer
  loaded behind them in the call's delay slot is assigned there, not in its declaration
  (`processMediaCtrl_ListPlayerSettingAttributes`).
- A list loop that passes the value its test loaded to a call and reads the global again for the next step:
  `while ((device = lastDevice) != &medialist) { lastDevice = lastDevice->prev; free(device); }`
  (`IOFSMedia_BT_shutdown`). With `device = lastDevice;` as the body's first statement the body reuses its own
  load and the test loads into another register.
- `cmp/hs len,size` with `bt` to the good arm: `size < (unsigned)StarRec_PAL_strlen(value)` with an `int size`
  (`mediaBt_GetAddressedPlayer`); two unsigned operands give `cmp/hi` and `bf`.
- A byte load from the `short` table of `tolower`: `*p = tolower(*p) & 0xff` (`mediaBt_GetCapabilities`); without
  the mask the word is loaded. `char dest[50] = ""` uses the 256-byte `""` constant that
  `sendInfoGCF` emitted first: constants are shared by string length and bytes, not by array size.
- `if (info == 0) { ret = 6; } else { ... }` and its mirror `if (info != 0) { ... } else { ret = 6; }` give the
  same blocks but other registers (`processMediaCtrl_GetItemAttributesInfo` has the first, with `ret` declared
  before the output pointers; `dev` then gets no register and lives in the frame).
- `add #12,r15` after a log call and before `mov #-1,r0` of the return: the `return -1` is not in the arm with the
  call but behind the `if`/`else` (`if (ret != 0) { log } else { return 0; } return -1;`, `iofsmediabt_sendcmdGCF`).
- A pointer in a data table that is still asm to a literal a C object owns (the option name `device` is also
  `iofsmediabt_info`'s tag): linkso adds an `A_<address>` symbol to the object and hides it.
- `waitResponse`: the result is a second variable set in both arms of the final `if`/`else`.
- A local gets its frame slot where its address is first taken, in source order (arrays where they are declared),
  so the slot offsets give the order of the `&var` uses and the zeroing stores at the top give the declaration
  order (`processMsgEVNT`: 14 output pointers at 0x100-0x134 behind `char buf[256]`). Slots above them hold
  pseudos that got no register (the `dev` parameter, `__FUNCTION__`, a hoisted literal): nothing in the source.
- `cmp/hs count,j` with the branch reversed is `j < count` with `int j` and an `unsigned count`; an `unsigned j`
  against an `int` count gives `cmp/hi j,count`.

- Block order follows the return predictions: `return -1;` (a negative constant) marks its arm unlikely and moves
  it out of line, a `return` of a variable does not, and any other return that is not the function's last block is
  an early return and predicted taken. An error arm that sits in line and still loads -1 straight into r0 is
  `return ret;` with `int ret = -1` set once at the top (`iofsmediabt_readnowplaying`, `iofsmediabt_readdir`).
- `add #4,r15` kept between a log call and the `mov #0,r0` of a `return 0;` in the same arm: the log stands in a
  `do { } while (0)` (`iofsmediabt_readnowplaying`).
- `mov #0,r0` ahead of the test in a leaf function: two `return 0;`, the first in the `if` (`iofsmediabt_stat`);
  one `return 0` behind the `if` loads r0 last.
- An addressable scalar is a pseudo wrapped in `ADDRESSOF` until after the first CSE pass: a constant assigned to it
  goes through a register of its own (`mov #0,r9` kept for later zero stores), and it gets its frame slot behind
  every array, also those of inlined functions, in the order the address uses appear.
- The `#line` numbers give the original's source order of the arms: an arm whose log line is lower comes first,
  even when it sits out of line. `iofsmediabt_getItemAttr` has the version failure (line 790) before the body
  (833, 865): `if (version <= 0x100) { log; ret = ENOTSUP; } else { ... }`. The arm order changes the basic block
  numbering, and `-frename-registers` walks the blocks in that order: each chain it handles stamps its register
  as recently used, and a later chain takes the least recently stamped free register. A rename difference that
  starts in a block with no source difference comes from a block that is numbered before it.
- A zero copied into a counter from a register that was just stored to the frame (`mov #0,r0; mov.l
  r0,@(4,r14); mov r0,r8`) with no entry test of the loop: `(void)&ret; i = ret; do { ... i++; } while (i <= n);`
  (`iofsmediabt_getItemAttr`); postreload turns the load of the addressable `ret` into the register copy.
- When a variable is copied (`out = data`), CSE's canonical register is the one whose last use comes later in the
  source; the other one only survives where CSE's path from the copy does not reach (behind a jump table or a
  join).

## What the module does

Read from the asm and Ghidra's output unless a function is listed under "In C".

- Loaded by `io-fs-media -d mediabt,verbose=5` (process 88 of `mmi3g-srv-starter.cfg`); `/usr/lib/iofs-mediabt.so` is
  an efs-system symlink. Module name `iofsmediabt`, version 0x100, driver `drvr` (device size 0x1214), fsys `fsys`.
- Driver options (`getsubopt`): `use`, `device=<devpath>` (default `/dev/wms/player1`), `verbose=<n>`,
  `poll=<sec>`, `mount=<path>` (default `/fs/avrcp%#`), `rcount=<n>`, `events`.
- The driver init allocates four devices (player slots 0-3, mount names `/fs/avrcp0` to `/fs/avrcp3`), opens the SCP
  channel `dev/scp_pss` with `sss_open`, registers on the GCF bus and starts the reader thread
  (`sGCF_ReaderThread`, thread name `A2DPReaderThrd`).
- GCF registration strings, written with `sss_write`:
  - `CTRL REGS IOFSMediaBT GCF_Version='1.0' INFO='IOFSMediaBT:Service ULM' VERSION='1.0' CONFIG={ };`
  - `CTRL REGA IOFSMediaBT ADDR=IOFSMediaBT ;`
  - `CTRL REGF IOFSMediaBT ;`
  - `CTRL REGC IOFSMediaBT CALL=IOFSA2DP_GetStreamChannelName ;` (defined, `regCMsg`)
  - `CALL IOFSMediaBT:5 MediaPlayer_SetEventDestination destination='IOFSMediaBT';` (`regEMsg`)
  - `CTRL INFO IOFSMediaBT MSG='<text>' ;` (`sendInfoGCF`)
- Calls go out as GCF `CALL` messages with source `IOFSMediaBT`, a call id from `callIDs` (kept in
  `currentCallId`) and the destination `<instance><suffix>`, where the instance name (driver state + 0x8a4) comes
  from the `media_name` list of the one fixed call `MediaCtrl_GetMediaInstances`; `libmediaservice.so` of the
  3G+ stack implements `MediaCtrl` and the players. `send_CMD` serialises the calls under the driver mutex and waits
  up to 30 s on `gSemaResponse`. The reader thread parses every message addressed to `IOFSMediaBT`: type 2 (`RESP`)
  with the current call id goes to `processMsgRESP`, type 4 (`EVNT`) to `processMsgEVNT`.
- `create_GCFCommand_CALL` suffixes: `_SetEventDestination` (`destination`), `_GetStreamChannelInfo`,
  `_GetStreamInfo`, `_GetItemAttributes` (`scope`, `uid`, `uid_counter`), `_GetListPlayerSettingValues`
  (`handle`, `playerAttribId`), `_GetRole`, `_GetListPlayerSettingAttributes` (`handle`),
  `_GetConnectionState`, `_GetMediaState`, `_SendCommand` (`media_command` = `MEDIA_COMMAND_STOP`, `PREVIOUS`,
  `FASTFORWARD`, `START`, `PAUSE`, `RESUME`, `REWIND`, `VOLUME_UP`, `VOLUME_DOWN`, `NEXT_GROUP`, `NEXT`,
  `PREVIOUS_GROUP`), `_GetMediaPlayerSettings` (`attrib`), `_GetDeviceInfo`. One more call sets a player
  setting (`attrib`, `value`); `processMsgRESP` also knows the answers `_SetMediaPlayerSettings` and
  `_GetMediaPlayers`, whose senders were not traced.
- `mediaBt_*` suffixes: `_GetItemList` (`scope` = `MEDIA_SCOPE_FILESYSTEM`, `SEARCH`, `NOWPLAYING` or
  `PLAYERLIST` through `scope2GCF`, `start_item_num`, `num_items`; used for the player list and for folders; answers `uid_counter`, `player_list` of
  `player_name`/`player_id`, or `item_list` of `item_type`/`item_name`/`uid`), `_ChangePath` (`direction` =
  `MEDIA_DIRECTION_UP`/`DOWN`, `uid`, `uid_counter`), `_SetBrowsedPlayer` (`player_id`; answers `num_items`,
  `uid_counter`, `folder_list`), `_PlayItem` (`scope`, `uid`, `uid_counter`), `_GetCapabilities` (`player_id`;
  answers `capability_list` of `capability`/`status`, written as XML), `_SetAddressedPlayer` (`player_id`),
  `_GetAddressedPlayer` (answers `player_id`). Every answer carries `result` (`MEDIA_RESULT_OK` ...).
- Tree of a mount: `control` (devctl node), `current` (symlink), `playback/` (the
  reported now-playing tracks) and `audio`, which the fs unit reports as a regular file (see "The mount"), so the
  device `readdir` callback at 5d90 (`mediaBt_SetBrowsedPlayer`, `mediaBt_ChangePath` up and down to the wanted
  directory and `mediaBt_BrowseFolder`, at most 32 levels deep) only serves folders found under `playback/`. The info XML says `media`: `device=AVRCP`, `type=A2DP`,
  `serial`, `name` (`bluetooth` without a device name).
- Root rows from the template (`media_node_get`, verified in C): ino 2 `control`, mode 0x51b6 (`S_IFNAM`,
  rw-rw-rw-), blksize 0x4000; ino 3 `current`, mode 0xa1ff (symlink), its target the constant `playback`, so
  size 8, whatever plays; ino 4 `playback`, mode 0x416d (directory r-xr-xr-x), nlink 2. All carry the mount's
  ctime and nlink 1 otherwise; any other root ino is ENOENT. `media_attr_open` opens ino 2-4 and the children of
  `playback` (flags 0x200000 on `control`, 0x100000 on the others); anything else (`audio/`) is ENOSYS here
  and left to the driver. A symlink below `current` goes to the media's callback at 0x4c with the ino path. MME
  following `current` lands on `playback/`, whose entries are the now-playing tracks.
- MME side: `mme_data.sql` has the slot `/fs/avrcp0` (slottype 9), `mcd.cfg` a `[/fs/avrcp0]` rule that calls
  `PATH_MEDIA_PROCMGR` on `MediumInserted`/`MediumEjected`, `mme.conf` the renderer override `storagetype="12"`
  to `a2dp_player`, and `iom.cfg` the io-media module `a2dp_player` (`metadata-timeout = 2000`).

## Running on 3G High

`make iofs-mediabt-3gh` (`src/iofs-mediabt-3gh/`) links the same objects and asm units as the byte-exact build
(which it runs first, in `out/build/iofs-mediabt-3gh/base`, compare included) into a module for the 3G High
`io-fs-media`. Nothing of it has run on hardware.

### Host interface, 3G High against 3G+

Both `io-fs-media` binaries were disassembled and compared function by function (117 exported functions, 16 differ).

- Loading: `-d <name>` becomes `dlopen("iofs-<name>.so", RTLD_GLOBAL)` with `_` turned into `-`, so the file is found
  through the library search path only; no full path can be given. `iofs_module` is looked up by name; the version
  word's high byte must be 1 (`0x100` passes); then every `=S<name>` entry of the module's sizes table must equal the
  host's entry, else `Size mismatch` and the module is refused.
- The sizes that differ: `=Sglobals` 0x584 (3G+ 0x590), `=Sfsmount` 0x7f0 (0x7f8), `=Sdevice` 0x3c (0x40). The other
  nine (`hier_dir`, `pathnode`, `cachenode`, `fsys`, `fsocb`, `fsinode`, `fsattr`, `blkfsattr`, `driver`) are equal.
  So the original module is refused by the 3G High host as it is.
  - `globals`: 3G+ inserted three words at 0x4c0 (every offset from 0x4c0 up moved by 12, nothing below). The
    module reads only `coid` at 0x3bc (`MsgSendPulse`), `dpp` and `cfg` below it; no load of an offset in
    0x4c0-0x590 exists in the module (the 16-bit constants in that range are `wms_log` line numbers).
  - `fsmount`: 3G+ appended two words at 0x7f0 (a flag a sixth `suboptfs` option sets, tested in `mount_create`).
    The module never touches 0x7f0/0x7f4; its own mount data starts at 0x7f8 and the host allocates the
    `mntsize` the module's fsys gives (0x1820), so on 3G High the words at 0x7f0 are simply unused.
  - `device`: 3G+ added one word at 0x3c, the completion callback `device_refresh` stores. The host never reads a
    device above its header (the callbacks behind it are called by the module's own mediafs template, as in
    `iofs-hbextdrive`), and it allocates the driver's `devsize` (0x1214). The module's private part starts at 0x40
    on both; the word at 0x3c is unused on 3G High.
- `iofs_module`, `iofs_driver` and `iofs_fsys` are laid out alike (the loader, `device_alloc`, `mount_device`,
  `umount_device`, `timer_setdev`, `device_init`, `device_nomedia`, `device_destroy` are instruction for instruction
  the same; `device_alloc` takes the driver only on both, the module's second argument is ignored). The mount
  callbacks the module's fsys mount function installs sit at the offsets `iofs-hbextdrive` uses on 3G High (0xa4,
  0xb0, 0xb4 devctl, 0xbc, 0xc8 node_get, 0xe4).
- Host functions the module imports that differ: `attr_close` (3G+ clears one more attr word), `suboptfs` (one more
  option), `xmlbuf_add` (3G+ creates the `info` root itself, 3G High's `mount_create` does), `mcache_fsinode_set`
  (a null check). Same arguments in all four. `node_get` lost a fifth argument in 3G+ that 3G High passes and never
  uses; the module does not call it.
- Only the 3G+ host has `device_refresh` and the upcall pulse 5 behind it (3G High logs `Unknown cmd`): it finds
  the device's mount, drops the cached directory tree, calls the completion callback and rebuilds the root.
- Not compared: the inner layouts of `fsattr`, `fsinode`, `hier_dir` and `cachenode` (equal sizes, and the host
  functions that fill them are the same code apart from the lines above).

### What the variant changes

- `port.py` rewrites the linked file: the three sizes to the 3G High values, and the default stream device
  `/dev/wms/player1` to `/dev/wms/player10` (the string has three padding bytes; the `device=` option cannot carry
  it, it keeps three characters).
- `NEEDED` is `libpal_core.so libparsercreator.so libsac.so libecpp-ne.so.4 libc.so.2` (stubs from `layout/so/`,
  the 3G High files); `port3gh.c` holds what 3G High lacks:
  - `device_refresh`: returns 0 and does nothing. It is only called for `MEDIA_EV_UIDCOUNTER_CHANGED`, to drop the
    browsed `audio/` tree; the module still frees its uid strings and sends its pulse.
  - `GCFStruct_GetIntList(msg, name, &count, &list)`: the 3G+ function rewritten on `GCFStruct_GetNextFV4Name`
    and `GCFStruct_CountListElements` (both byte for byte the same in the two libraries): the field must be a list
    (type 5) of integers (type 3), the array comes from `internStarRec_PAL_calloc`, results 1 (missing, empty,
    wrong type) and 5 (no memory) as in the original.
  - the ten libxml2 writer functions: stubs that fail (null, -1). Their only caller is the `DCMD_MEDIA_GET_XML`
    arm (0x40010e8b, player capabilities), which the wrapper below answers with 48 before the module sees it;
    nothing in our io-media or mme-becker issues it or `SET_XML`.
  - `str2ConnState`: `CONNECTION_STATE_CONNECTED` (the only connected name our stack's event carries) gives 1,
    the value of `CONNECTION_STATE_CONNECTED_STREAM_CTRL`; every other name goes to the original (renamed
    `str2ConnState_3gp` in a copy of its unit: `DISCONNECTED` 0, `CONNECTED_STREAM_CTRL` 1, `CONNECTED_STREAM` 2,
    `CONNECTED_CTRL` 3, anything else 0). The module only tests the value for zero (event, `_GetConnectionState`
    answer) and stores it at state + 0x8e0.
  - `iofsmediabt_devio_mount`: the original (renamed `iofsmediabt_devio_mount_3gp` in a copy of `devio.o`) behind
    a wrapper that first puts `devctl_3gh` in front of the device's devctl callback (device + 0x5c).
- `devctl_3gh` translates the device-control revision the 3G High mediafs layer of io-media speaks (the one
  `iofs-ipod` serves):

  | code from io-media | answer |
  | --- | --- |
  | 0x40180e12 status, 24 bytes | the module's `PLAYBACK_STATUS` (0x40400e19) repacked: `+0` total tracks, `+4` track index, `+8` state byte (0 stopped, 1 playing, 2 paused: the module's values), `+9` flags (1 forward, 2 backward seek), `+10` change count (16 bits), `+12` length (when the module has 0 and is not stopped: `DCMD_MEDIA_DURATION`, 0xe6b, whose value comes back in the reply-length word; the module keeps the item attributes until a track or state event marks them stale), `+16` position, `+20` 2 while seeking, else 1 (`iofs-ipod`'s `mode`). The module's error is passed on |
  | 0x40010e13 shuffle, 0x40010e15 repeat | the module's answer; when it fails (AVRCP <= 1.3, no answer, phone error) one byte 0 and result 0 |
  | 0x40010e64-67, 0x40010e6a metadata | the module's answer; when it fails an empty string and result 0 |
  | 0x40010e68, 0x40010e6d | empty string, result 0 (the module has no such code) |
  | 0x40300e69 | zeroed buffer, result 0 |
  | 0x40010e6e stream device | the module's `wms:<node directory><device>` with everything between `wms:` and `/dev/` removed; `wms:/dev/wms/player10` when the module fails |
  | 0x40010e8b `GET_XML`, 0x80010e8a `SET_XML` | 48: `SET_XML` sends `_GetAddressedPlayer`/`_SetAddressedPlayer` (8208, 8310) without a version check, `GET_XML` needs the writer |
  | anything else (0xe0a, 0xe0c-0xe0f, 0x80010e14/16, ...) | the module's handler unchanged |

  Length and position are passed as the stack reports them in `MEDIA_EV_POSITION_CHANGED`; the track index only
  moves with the `events` option, the change count moves on track and state events.

### Link check

`tools/socheck.sh <object> <firmware files>` (run by the build): the 105 undefined symbols all resolve against the
3G High `io-fs-media`, `libpal_core.so`, `libparsercreator.so`, `libsac.so`, `libecpp-ne.so.4` and `libc.so.2`;
every `NEEDED` is among them; no `TEXTREL`. Relocation types are `R_SH_RELATIVE`, `R_SH_GLOB_DAT`, `R_SH_JMP_SLOT`
and one `R_SH_DIR32`, the four the firmware's `iofs-ipod.so` has; `RELA`, `BIND_NOW` and `VERNEED` (`VERSION` of
the three Harman libraries) are what `PSSBSSProcess` of the image carries too.

### On the card

- `make fw` adds the module as efs-system `usr/sbin/iofs-mediabt.so` when the 3G+ original was there at build time;
  without it the card has no module and the start below does nothing. efs-system has no library directory, and
  new files can only go into existing directories.
- `PSSBSSProcess.sh` starts it only while `/HBpersistence/a2dp_avrcp` exists and the module file is there: after
  starting the stack, in a background subshell, `cd /` (the module opens `dev/scp_pss` relative to the working
  directory), `waitfor /dev/scp_pss 60`, then `LD_LIBRARY_PATH=/mnt/efs-system/usr/sbin:...
  /sbin/io-fs-media -d mediabt,verbose=5`. No `device=` (see above), no `mount=` (the default `/fs/avrcp%#` gives
  `/fs/avrcp0`), no `events` (3G+ starts it without; it would enable `READ_EVENTS` and the track index).
- Switch on: `touch /HBpersistence/a2dp_avrcp`, reboot. Off: `rm /HBpersistence/a2dp_avrcp`, reboot.
- On the serial console:
  - `pidin ar | grep mediabt` shows the process; `Size mismatch`, `Invalid iofs DLL` or `Version mismatch` from
    `io-fs-media` mean the module was refused, a dlopen error names a missing library or symbol.
  - `sloginfo` has the module's lines: `Cannot open a connection to 'dev/scp_pss' retrying...to connect` until the
    stack is up, per tick at verbose 7 `dep %d 0x%08x isMounted = %d, canPlay= %d`, failed stack calls as
    `GCF_HBWMS_GET_INSTANCIES`, `..._SET_EVENT_DESTINATION`, `..._GET_CONNECTIONSTATE`, `..._GET_ROLE`,
    `..._GET_DEVICE_INFO`, then `version=%d address=%s devName=%s` and `MOUNTED playerNum=0 playerId=`.
  - with a phone connected: `ls /fs/avrcp0` (`control`, `current`, `playback`, `audio`) and
    `cat /fs/avrcp0/.FS_info./info.xml` (`media`: `device` `AVRCP`, `type` `A2DP`, `name`, `serial`).
- For `/fs/avrcp0` to appear the stack must answer, each within 30 s, `MediaCtrl_GetMediaInstances` (a
  `media_name` list), then `<instance>_SetEventDestination`, `_GetConnectionState` (a connected state),
  `_GetRole` (`MEDIA_ROLE_PLAYER`), `_GetMediaState` and `_GetDeviceInfo` (`version` <= 0x103 keeps it off the
  browsing calls), and send `MEDIAPLAYER_EV_CONNECTIONSTATE` when a phone connects later.

### Against the 3G High stack

The stack side is `PSSBSSProcess.md`, "Media service calls for iofs-mediabt" (instance `MediaPlayer`).

- Calls nobody answers there (`_GetItemList`, `_GetListPlayerSettingAttributes`, `_GetListPlayerSettingValues`,
  `_PlayItem`, `_ChangePath`, `_SetBrowsedPlayer`, `_GetAddressedPlayer`, `_SetAddressedPlayer`,
  `_GetCapabilities`) would each hold the driver mutex for 30 s. With `version` 0x103 from `_GetDeviceInfo`:
  - the timer's `mediaBt_GetPlayerList` and `mediaBt_GetAddressedPlayer` (9040, 9080) are behind `version >
    0x103` (`timer.c`);
  - the readdir callback (5d90: `SetBrowsedPlayer` 5ddc, `ChangePath`, `BrowseFolder`), the second directory
    callback (6024: 607c, 6104), `iofsmediabt_getItemAttr` (61b0: 6270) and `PLAY` with a uid (`PlayItem` 6fa2)
    each test `version > 0x103` first (5dc0, 6052, 6254, 6f54) and skip the call;
  - `GET_XML` (`GetCapabilities` 7aa6) and `SET_XML` (8208, 8310) are answered by the wrapper and never reach
    the module;
  - commands 15, 16 and 19 are not loaded as a command number anywhere in the driver unit; 18 (`_GetStreamInfo`)
    only in `INFO_STREAM` (0x40100e72), which io-media does not issue and the stack answers anyway.
  So no unanswered call is left on a path the mount, the events or io-media's device controls take.
- `MEDIA_EV_POSITION_CHANGED` with `track_length` 0 stores 0 at state + 0x8e8 on every event, and nothing else
  writes that field (the `duration` of `_GetItemAttributes` stays a string in the attribute buffer): the status
  length would always be 0, hence the `DCMD_MEDIA_DURATION` fill above.
- `MEDIA_EV_TRACK_CHANGED` without `uid` is logged as an invalid parameter and still marks the attributes stale
  and sends the pulse. The events the stack never sends only mean shuffle/repeat are read by devctl, not pushed.
- Names the module does not know: `MEDIA_RESULT_ABORTED` reads as 0 (`NOT_ALLOWED`, a failed call for the
  settings and metadata arms, which the wrapper turns into off/empty); `MEDIA_STATE_SEEKING` reads as 0
  (unknown), which the status reports as playing at speed 1000; `MEDIA_RESULT_NOT_SUPPORTED` for the two stream
  calls only makes `INFO_STREAM` return 48. None of them is looked at by the connection check: the mount depends
  on the six calls being answered at all, on a non-zero connection state and on `MEDIA_ROLE_PLAYER`.
- `_GetDeviceInfo` gives an empty `address`: the info XML's `serial` is then `f:/dev/wms/player10-d:<unit>` (the
  module's form without an address), not the phone's address.
