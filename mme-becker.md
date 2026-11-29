# mme-becker

Working notes for the mme-becker whole link (`PLAN.md`): gotchas and the functions tried and left in asm, with what
differs and what was ruled out. The procedure and the general source shapes are in `WHOLE-BINARY.md`.

## Gotchas

- `MME_LOG` and `MME_VLOG` live in `mmeint.h`; without it the calls silently become an implicit function.
- `sync.h` collides with QNX's `<sync.h>` when a file is compiled outside `src/mme-becker`: copy it next to the file.
- A string literal that another object owns is referenced by address in the second file (`((const char *)0x...)` or an
  `extern ... __asm__("s_<address>")`), else the build reports "`.rodata` placements disagree".
- Per new object: the cobjects line needs its `.rodata=ADDR` (and `.data=`) tokens, externs that are not in the link
  description need `__asm__("d_<address>")` or `__asm__("FUN_<address>")`, then one commit with the object.
- A literal that other objects reference by `s_<address>` has to be exported once its owner is in C: append
  `__asm__(".global s_<address>\n\t.set s_<address>, .LC<n>");` to the owner (ms_cache.c, ms_ejected.c), else the
  build stops with "`s_<address>` is not in a unit".
- The mp4 parser (`mp4_*.c`, 080a-080b) is `-O0` with `-fno-delayed-branch`. `mp4_seek.c` and `mp4_probe.c` also
  need `-ftest-coverage`: the original has no `emit_nop` `nop` before its loops after `if (...) return`.
- mpeg4ip (`src/mme-becker/mp4v2`) is upstream 1.4.1 with QNX's changes. SourceForge no longer has the 1.4.1 tarball;
  github.com/synote/mpeg4ip carries the CVS history, and its commit `9452d6c1e9` ("Version 1.4.1") is the tree (1.3.14
  through 1.4.2 have the same `lib/mp4v2`; 1.4.6 adds the VOSH lookup to `MP4GetVideoProfileLevel`, which the binary
  lacks). QNX's changes are mostly the exceptions taken out: a `throw` becomes `return false` from a function that now
  returns `bool` (`MP4Atom::Generate`, `MP4Array::Insert`), or its check goes (`MP4Array::operator[]`, `SetValue`'s
  read-only test, `MP4Malloc`). The mangled names do not change, so the binary does not show which functions got
  `bool`; the callers' tests do. So far `bool`: `MP4Atom::Generate`, `Read`, `Skip`, `ReadProperties`,
  `ReadChildAtoms`, `ExpectChildAtom`, `AddProperty`, `AddReserved`, the atoms' `AddProperties`,
  `MP4Descriptor::Read`, `ReadHeader`, `ReadProperties`, `MP4Descriptor::Write`, `MP4Property::Read`, `Write` and
  `Generate`, `MP4TableProperty::ReadEntry`, `MP4File::GetBytesProperty`, `WriteMpegLength`, `WriteFixed16`,
  `WriteFixed32`, `WriteCountedString`, and `MP4File::ReadUInt16(u_int16_t*)` and its siblings, which now return the
  value through a pointer (`MP4Container::Read` stays `void`). Most calls are checked; some are not
  (`MP4DrefAtom::Read` keeps `MP4Atom::Read`'s result in a local, the counted-string `ReadProperties` in
  `MP4HdlrAtom::Read`, `ExpectChildAtom` in `MP4UdtaAtom::Read`). A trailing call becomes `return call;`. The assert
  line numbers fix the layout: `if (!call)`, `{`, `return false;`, `}` on four lines, and a blank line before a final
  `return true;` (`MP4ContentClassDescriptor::Read` and `MP4RatingDescriptor::Read` put each check on one line and
  have no blank line). `MP4RootAtom::FinishOptimalWrite` has its size check commented out in place (the assert line
  numbers after it need the lines). Not every `throw` turned into a `return`: `MP4Container`'s `Find*Property` return
  on "no such property" but leave the type-mismatch test with an empty body, and `MP4Descriptor::ReadProperties`
  carries on after "overran descriptor"; those throws stay commented out in place; every `throw` in `mp4property.cpp`
  became `return;` after the commented-out throw. The integer properties' inline `Write` returns `false` when
  implicit. `MP4StringProperty::Dump` keeps only the `%ls` branch (the plain `fprintf` is commented out in an empty
  `else`). `MP4File::SetPosition` returns `int` (`-1` on failure, which `MP4Atom::Skip` tests). QNX added external I/O to `MP4File`: `EnableExternalIO(read, setpos, getpos, getsize, handle)` sets an `int` flag and a handle after `m_useIsma` and four function pointers after the cached properties, and `GetPosition`, `SetPosition`, `GetSize` and `ReadBytes` go through them first. `ReadBytes` returns `-1` at end of file or memory; `ReadString` and `ReadCountedString` assign the result to their by-value `char*` parameter (so callers never see it); `WriteString` writes a `static u_int8_t zero` (in `.data`, as 2.95 keeps zero-initialised statics there). QNX's `mpeg4ip.h` maps `FPOS_TO_VAR` to `fpos_t._Off`. `MP4Atom::ReadChildAtoms` declares its `dummy` byte at the top and gains a check after the mandatory-child loop: an `stbl` without exactly one `stco` or `co64` child fails. `MP4Atom::ReadAtom` returns `NULL` for a zero `dataSize`. `MP4Descriptor::Write`, `MP4DescriptorProperty::Read`, `MP4Atom::ReadAtom`, `ReadChildAtoms` and `Rewrite` keep their positions in `int64_t` (the result of
  `GetPosition` is stored straight from `r0`/`r1`). Where the original has more lines than the converted upstream for
  no visible reason (`MP4Container::Write` +15, `MP4Descriptor::Write` +2, `MP4TableProperty::AddProperty` +24,
  `MP4DescriptorProperty::Write` +4, `MP4Atom::Read` +4, `MP4Atom::Write` +11 more, `mp4file_io.cpp`'s `ReadBytes` +4, `EnableMemoryBuffer` +6, `ReadUInt` +6, `ReadBits` +7, `WriteBits` +1, the `MP4BitfieldProperty` class in `mp4property.h` +65), a `#line` before it sets
  the `ASSERT`/`WARNING` lines. Flags: `-gcc=2.95 -qnx -fno-delayed-branch -fno-exceptions -fcheck-new -fhonor-std
  -fno-builtin`, `-filepath=` the original `.../filters/parsers/mp4_parser` directory, and `-linkonce=` the inline
  copies the object's `.text` keeps after its last function. Each object's `.rodata` starts with `%*c`.
- `mp4.cpp` is upstream's C API with every `try`/`catch` taken out (`strip` the blocks and keep the bodies). `new
  MP4File(v)` is always `if ((pFile = new MP4File(v)))` (the assignment is the condition: the `-fcheck-new` test is
  followed by `tst r1,r1` on the stored copy), with `return NULL`/`false` after the block; the wrappers whose member
  now returns `bool` (`GetTrackESConfiguration`, `ReadSample`) test it (`if (call) return true;` then the failure
  stores). `FindTrackIndex` and `GetTrackEsdsObjectTypeId` return `u_int32_t` in `mp4file.h` (the wrapper then
  `extu`s). `MP4GetTrackBitRate` is `if (bitRate) return bitRate; else {...}` around the rest (the `bra` of the
  `else` is the trampoline for the far `bt`) with a dead `if (0) return 0;` before `ConvertFromTrackDuration`.
  QNX's additions: `MP4ReadExternalIO`, `MP4SetExternalIO`, `MP4ParseSPS` (calls mp4av's `h264_nal_unit_type` and
  `h264_detect_boundary`), `MP4GetTrackLanguage` (`short`), `MP4GetTrackH264AVCC`/`AVC1`, the Stsc/Ctts/Stts/Stco
  table getters and `MP4GetSampleFileOffset`. The object's linkonce copies are `MP4Malloc`, `MP4Free` and
  `MP4File`'s inline `GetVerbosity`/`SetVerbosity`.
- `mp4track.cpp`: every `throw` became `return;` (`return false` in `ReadSample`, which now returns `bool`, `return 0`/`NULL`
  in `GetSampleStscIndex`/`GetSampleFile`), left as a comment line above it so the line numbers stay; the
  constructor's check is `if (!success) { } else { CalculateBytesPerSample(); }`. `ReadSample` and `ReadChunk` test
  `SetPosition`/`ReadBytes` against `-1`, and positions are `int64_t`. `GetSampleTimes` ends by storing `-1` through the
  two pointers and an explicit `return;`. The `ASSERT` lines need `#line` directives (the original has more lines
  than the converted upstream); `_FILE_OFFSET_BITS` is not set in `mpeg4ip.h`/`mpeg4ip_config.h` (QNX's `stdio.h` and `sys/stat.h` map
  `fopen`, `fstat` and `open` to the `64` names only when it is 64; the original calls the plain ones). The `Get{Stsc,Ctts,Stts}{NumEntries,TableEntry}`, `GetStcoNumChunks` and
  `GetStcoChunkOffset` getters are QNX's (`if (p) return p->GetValue(); else return 0;`).
- `rtphint.cpp`: same conversion as `mp4track.cpp` (`return;` after each commented `throw`, `return 0;` in the three
  hint-track getters, `continue;` in `MP4RtpPacket::Read`'s default case; `ReadExtra` is `bool` with the `ReadUInt32`
  pointer forms and an empty `if (entryLength < 8) { }`). `GetPayload` takes `char*` locals (the `strchr` calls are
  `std::strchr(char*, int)`), and positions are `int64_t`.
- `mp4file.cpp`: the `throw`s become `return;`/`return false;` (`Read`, `ReadFromFile`, `GenerateTracks`,
  `CacheProperties`, `ProtectWriteOperation`, `FindIntegerProperty`, `FindBytesProperty`, `GetBytesProperty` and
  `GetTrackBytesProperty` are `bool`), and `ProtectWriteOperation`'s result is tested (`if (!...) return;`). Some
  callers pass `""` instead of their name (the `.rodata` diff shows which). `FindTrackIndex` and `FindTrakAtomIndex`
  return `int16_t` (`return (int16_t)i;`, `return -1;`): with the call's type equal to the variable's, 2.95 expands
  `trackIndex = FindTrackIndex(trackId)` call first, address after, as the original does; QNX's getters test
  `trackIndex >= 0` (the `TableEntry` ones test `entryIndex` instead), and `AllocTrackId` tests `!= -1` with
  `continue; } else { return trackId; }`. `Read` names an external-I/O file `"*extern-io*"`, `Open` uses a 60-byte
  `struct stat` with a 32-bit `st_size` at offset 4 (QNX 6.3.2's header is 84 bytes), `FindStringProperty` is `if
  (!Find) { } else if (...) { }`. `mp4util.h`'s `STRTOINT32` copies the four bytes into a `char buf[5]` before
  `htonl`. A `#line` inside a multi-line macro call does not take: put it before the call.
- `mp4util.cpp`'s copy of the inline `tolower` stays in its `.text` without a name (calls go to libc's weak
  import): `-linkonce=tolower=FUN_080e2be0` keeps it under the asm label.
- The function compare does not check call targets: `open` against `open64` only shows in the full build.
- `ms_inserted.c` keeps an empty `__asm__("");` before the 3575 `goto fail`: without it jump2 cross-jumps that tail
  with the identical 3566 one. The original keeps both, so one of its jumps was not on `fail`'s jump chain when jump2
  started; no source form for that found yet.
- `fd_add_node` (`fd_node.c`) has an empty `__asm__("");` before the `strdup`: `type` and `path` tie exactly in
  global-alloc priority and the pseudo number gives `path` the lower register; one more insn in both live ranges
  breaks the tie as in the original. Empty `do { } while (0)`s and block scopes there add nothing to the lengths.

- The media framework code (stream reader, fildes streamer, wav and mpega parsers, 08077240-080b...) is `-O2
  -fno-function-cse -fno-delayed-branch`, not `-O1`: `mpega_parser_init` (0810a1a0) is `-O1` and the rest of that unit
  is `-O2`, so they are separate objects. At `-O2` the haifa scheduler hoists constant and argument-register loads
  above the prologue's frame setup, which is why those functions look unscheduled in `-O1`. A pad or filter method on
  a pad is reached as `o->pad->ops->...` (pad at +0xc of the filter, `ops` at pad+0x480): where the original reloads
  `*(o + 0xc)` after each store, write the full chain; where it keeps one register, use a `struct sr_pad *p` local.
  The mpega objects that keep a called function's address in a register across calls (`mpega_xing_parse`,
  `mpega_create`) are `-O2 -fno-delayed-branch` without `-fno-function-cse`.
  A call result kept in r0 and tested with `tst r0,r0` is `if ((x = f()) == NULL)`, and a later store of 0 in that
  branch then reuses r0 (`stream_reader_start`). A 64-bit stack argument that is compared with -1 through two `-1`
  registers is one `int64_t` parameter, not two ints. `src[1]` and `src[0]` read with `src += 2` in a loop become
  two induction registers at `-O2` (strength reduction), not at `-O1`. `wav_ima_block` is its own object with
  `-fno-builtin` (the original calls `memset` on its buffers): one `i` serves every loop (the reversed `dt` counter of
  the first loop then shares the call-saved register of the later ones), the spilled source pointer is a local copy
  of the parameter declared before `n`, and the clamp is `if (x < 0) x = 0; else if (x > 88) x = 88;` on an
  unsigned byte (the dead `< 0` arm is folded away but still orders the pseudos). Rounding up to a multiple
  (`div`, `mul.l`, `cmp/eq` against the product, then `product + align`) is `if (n != n / a * a) n += a - n % a;`:
  the `/ a * a + a` form swaps the registers of n and a. Rounding down is `n -= n % a;`.
- At `-O1` CSE stops at every label, so a constant or callee address that the original loads afresh where ours reuses
  a register marks a label in between: `if (a) x = 1; else if (b) x = 1; else if (c) x = 1;` instead of `a || b || c`
  (jump2 merges the copies of `x = 1`), and a variable reassigned from a call (`if ((n = qdb_rows(res)) == 1)` after
  `n = 3` served as the argument count) where the constant is not reused (`_mss_bfsrecurse_sync_playlists`).
- Error blocks that the original places right after the first failure test, ahead of the main loop, are each written
  out in full at their failure site (`fclose(fp); if (device_mountpath_valid(...) == -1) return 0x82; return 2;`)
  instead of `goto fail` to a shared tail (`plss_m3u_updateDevicePlaylists`). The playlist plugins open files with
  `fopen64`, not `fopen`.

## Bluetooth as a mediafs device (3G+)

How the 3G+ `mme-becker` takes a phone that `iofs-mediabt` mounts as `/fs/avrcp0`, and what ours does with the same
mount. 3G+ addresses are its own. "Read" means read in its disassembly; the rest is marked as inferred.

### 3G+

- Slot: `('/fs/avrcp0', 1, '', 9)` in its `mme_data.sql`. It has no `mss_bluetooth`.
- `mss_mediafs2wire` (plugin table `0x081461d8`, 13 words as ours; read):
  - probe `0x080c9080`: slottype 4, 0, 7 or 9, else 0. `media/device` of the info XML: "HBExtDrive" and "SHINWA" as
    ours, "AVRCP" gives storage type 12; all with rating 79.
  - getid `0x080c9260` (`media/serial`, else "0") and getname `0x080c9320` (`media/name`) are ours, no AVRCP case.
  - getCapabilities `0x080c93e0`: three flags from `media/device` (SHINWA, HBExtDrive, AVRCP), then
    `bfs_getCapabilities`, `|= 0x40`, `|= 0x880` (SHINWA: `0x10000` instead), `|= 0x400` when HBExtDrive or AVRCP,
    `|= 0x300`. An AVRCP store so has the capabilities of an HBExtDrive: `0xfc0` on top of the bfs ones. The
    mount path comes from a cache call first and from the `mediastores` query only when that fails.
  - getgraphtype `0x080c9700` still returns "mediafs_2wire". The sync slot is `mss_fsrecurse_sync` (`0x080bd960`,
    three passes) as in ours, and mount/umount are empty.
- Renderer override (read): `conf_renderer_override` `0x080d3180` walks the children of the config node
  `RendererOverride`; each `renderer` element becomes a 24-byte list entry (next, storagetype as 64 bit at 8, `mount`
  at 16, `name` at 20; an element without `name` is skipped) on the list head `0x08171ba8`. The lookup `0x080d30e0`
  `(storagetype, mountpath)` returns the name of the first entry whose storagetype is 0 or equal and whose `mount`
  is absent or passes a three-argument compare of length 3 with the mount path (a libc call, not named).
  `_getgraphtype` `0x08112580` calls it first with the track's storage type and mount path and returns its name;
  only without a match it goes on to the plugin's getgraphtype and the cd/dvd/trackplayer switch. With
  `<renderer storagetype="12" name="a2dp_player"/>` every track of the store gets the graph `a2dp_player`.
- `_getgraph` `0x08112640` (read) no longer compares the graph name with "mediafs_2wire": after the graph
  capabilities it tests the track's store capability `0x40`. When set it asks `mediafs2wire_get_input_device`
  `0x0812bba0` for an input (`iom_set_input_device` with it when one is flagged; ours passes "Mic"), stores the
  msid as the context's device msid and calls `iom_set_device(graph, mountpath)`; failure destroys the graph.
  `_samegraph` `0x081129e0` is false for every state-5 track, so a device track always gets a new graph.
  The only "mediafs_2wire" left in its `cc.c` is the one in `play_url`.
- `_attachinput` (`0x08112e62` on) is ours without `bt_track`: `iom_set_device` only when the device msid differs
  and the track is in state 5, else `iom_attach_input(graph, play_url(), fid)`. After `_getgraph` set the msid a
  device track therefore goes on to `iom_attach_input` with its row path. What its io-media does with that on
  `a2dp_player` was not read.
- `_msgnext` (`0x08111380` on) is the generic one (next fid of the track session), with no device command.
  Inferred: next and previous on the phone go through the button command (`_msgcmd`, `iom_send_command`), which
  its io-media maps to the mediafs next/previous; the HMI side (`A2DPPlayerPresCtrl`) was not read.
- Rows (inferred from code that is the same in ours): capability `0x400` makes `ms_create` and the
  available-to-active change call `mmpl_createdevfid`, one `library` row with `ftype` 5 titled with the store name.
  That is the device track (state 5). The fsrecurse sync then walks the mount like any filesystem; which files it
  finds under `audio/` and whether they get rows depends on the module's names and the extension table, not traced.
- Metadata and position (inferred, generic code): capability `0x100` keeps `handle_iom_ev_metadata` open for every
  metadata event, `0x80` gives play flag 2 (track change looks up `.FS_info./current`, position from
  `iom_get_device_info`), `0x800` gives play flag `0x10` (`shuffle` and `repeat` resources after the attach), `0x40`
  refuses seek-to-time and prequeueing.

### Ours

- Switch: the file `/HBpersistence/a2dp_avrcp` and the module `/mnt/efs-system/usr/sbin/iofs-mediabt.so`, both
  tested with `access()` at probe time only (`mss_avrcp_enabled`), the same test `PSSBSSProcess.sh` makes before it
  starts the module.
  - Either absent: `mss_mediafs2wire_probe` refuses slottype 9 before it opens anything and never returns storage
    type 12; `mss_bluetooth_probe` takes `/dev/wms/player10` as before.
  - Present: `mss_bluetooth_probe` returns 0; `mss_mediafs2wire_probe` takes slottype 9 and "AVRCP" (12, 79).
  - `mss_devb_probe` (rating 1 for any path) returns 0 for slottype 9 while the switch is on. It never won there
    (the Bluetooth store rates 80), and without this `/dev/wms/player10`, which `mss_bluetooth_probe` then
    declines, would become a storage type 2 filesystem store. With the switch off `/fs/avrcp0` is never mounted,
    so devb sees only `/dev/wms/player10`, as stock. With no plugin left `mmpl_ms_getident` fails with `ENOTSUP` and `ms_inserted` gives up; that
    path was not reachable before and frees nothing it allocated.
- `mss_mediafs2wire_getCapabilities`: the AVRCP flag as on 3G+ (`0x400`).
- Graph: no config reader (it needs a list head, and the pinned build takes no new data). `_getgraphtype` returns
  `a2dp_player` for storage type 12 before it asks the plugin, which is what the 3G+ `mme.conf` entry amounts to.
  `mss_bluetooth` already returned that name, so nothing changes for it.
- `cc.c` keeps `bt_track` (state 5 and graph `a2dp_player`), and the new store's device track meets it on purpose:
  - `_attachinput` sends `iom_set_device(graph, "/fs/avrcp0")` on every play and no `iom_attach_input`; our
    io-media does the whole 3G+ setup in SETDEVICE for a device under `/fs/avrcp` and has no attach for a plain
    path on this graph. 3G+ sends the same SETDEVICE from `_getgraph` and an attach after it.
  - `_msgnext`/`_msgprev` send `iom_send_command` 0/1, which io-media passes to the module on this path.
  - `_updatetrackposition` reports 0/0 instead of asking io-media for device info; `_restoreinput` does nothing.
  - `handle_iom_ev_metadata` is open for it twice over (`bt_track` and capability `0x100`).
  Nothing in MME itself names `/dev/wms`: the device string is the store's mount path, so which io-media path
  runs follows from the store.
- New for this store against the `mss_bluetooth` one (capabilities `0x4c1` there): `0x800` sets `shuffle` and
  `repeat` on the graph after SETDEVICE (a failure only logs), `0x100`/`0x200`, and no bit 0. A track of the store
  that is not the device row (state other than 5) is not a `bt_track` and would be attached as a file URL on
  `a2dp_player`; no such row is expected while the module serves no browsable files.
- Slot: `('/fs/avrcp0', 1, '', 9)` after the last stock slot, so no slot id moves; `/dev/wms/player10` stays.
- What the mount must provide for the probe: `<mount>/.FS_info./info.xml` readable by `load_xmlinfodoc` with
  `media/device` = `AVRCP`; `media/serial` becomes the store identifier ("0" when empty) and `media/name` the store
  name. `media/type` is not read for this device.

## Parked functions

Near-miss C is in `src/mme-becker/near/` unless another path is given; those files are not in the
cobjects. "N/M off" counts differing halfwords of the function's M.

### Plugins and metadata

- none_updateMediastoreMetaData (08111dc0, appended to `mds_none.c`): a switch on the uint64 storagetype. Case 1 is
  audio CD (trackinfo, lock, a per-track `mmpl_audiocd_updatetrk` loop that breaks with `rc = 6`, then updatefilecnt
  and commit), cases 3-6 create the device fid gated by the `dvd*_devicefid_create` flags, the default logs
  "Unsupported". The frame layout matches (name, arg, ti, folderid, count, flag, filecnt, msid, res), and `MME_LOG` on
  the lock and commit logs puts mountpath above `c` (r11 mountpath, r12 c, r13 db, r10 i, r8/r9 type and the DI 1).
  Left: the updatetrk stack arguments. The original hoists only the DI `1` out of the loop and rematerializes the SI
  0/1 words as `mov #imm` inside it; ours hoists the SI constants too, which spills db. A `uint64_t one` variable made
  it worse.
- plss_pls_updateDevicePlaylists (08110e20, 259/1072 off, appended to `plss_pls.c`; `src/mme-becker/near/plss_pls_updateDevicePlaylists.c`): `(struct
  sync_ctx *c, uint64_t plid)`; file/line/dir buffers, then `struct { unsigned filenumber; char file[1024], title[1024];
  int length; } e` at 0x2340 and msid. `plss_pls_find_fid` takes no `unused` int: msid goes on the stack and r7 is
  never set. A state machine per line (0 `[playlist]`, 1 `File`/`Title`/`Length` with `key = line; val = v + 1`, 2
  flush the last entry), EOF setting `state = 2` in `if (feof(fp)) state = 2; else {...}`. Each error site is written
  out in full; the header test is `if (strstr(...) != NULL) {...} else {log; fclose; return 2;}` so loop.c leaves the
  block in the loop; state 2 ends with a dead `count = 0;` before `goto done`, which keeps jump from threading the
  find_fid test to `done` so loop.c moves its `fclose; return 6`. MME_LOG for 141, plain `mme_log` for 178 and 202,
  MME_VLOG for the rest (all 512 mixes tried). Left: the original gives fp r13 and spills the hoisted 0x2340 constant;
  ours gives that constant r13 (priority 430 against fp's 417, 16 and 14 refs) and spills fp. Operand order, `int`
  types, `!fgets`, store order, a `while` loop and fopen as its own statement did not change the counts.
- gracenote_init (0811fbc0, 3/368 off, own TU with `.rodata=081fa068`): the literals shared with
  gracenote_load_classical_config's TU are cast addresses, the gn config is a struct at 0x082281d8, and `char *path =
  gracenote_dbpath;` gives the original's `path[1024] = 0` as `@(r0,r11)`. Left: `strncat(regfile, "reg.xml", 1024 -
  n)`. The original computes r6 (`mov r11,r6; sub r0,r6`) before loading "reg.xml" into r5. With `rc = strlen(...)`
  first, ours loads r5 first; with `strlen` inline in the argument "reg.xml" stays in r8 across the call (90 off); `rc
  = 1024 - strlen` is 87 off; an unsigned `len` changed nothing.
- gracenote_extractdata (081200c0, 75/1552 off, own TU with `.rodata=081fa21c`): spill slots follow declaration order
  (albumid, genreid, year, i, start, length, trk, stamp, composer, opus, soloist, ensemble); one `artistid` variable
  serves both `lookupField(0, ...)` calls; `else if (artist[0] != ';')` puts the `;`-first case out of line. Left: the
  reload registers for the `title = 0` / `artist = 0` stores through the spilled pointers are one round-robin step
  behind (spill_regs [0,1,2,3]), and `p` (the `strpbrk` result) gets r10 instead of r9 because the locally allocated
  composer/ensemble ids (r12, r10) are in `regs_used_so_far`. Setting the ids to 1 in the else path or before the
  `if`, separate p/q and moving `n`'s declaration had no effect.

### mss, fs, browse, explore

- mss_bfsrecurse_sync_folder (0816cb80, 3/144 off, appended to `mss_fsrecurse_sync_metadata.c`): both logs are
  `MME_LOG` and the free is `do { if (path) free(path); } while (0)`, which fixed every register priority. Left: the
  spilled `rc` store after the `mss_bfsrecurse` call gets reload register r1, the original r2; the spill set is
  {r1,r2} from the `rc = 6` store. Initializers in declarations, swapping rc and first, `goto` for `else` and a `(void
  *)` cast had no effect; a struct for ent/first and a volatile rc were much worse.
  Also unchanged at 3 off: the declaration orders rc/path/size, path/size/rc and rc/size/path, `unsigned` rc or size,
  `rc = 6` before `first = 1`, an extra `path = 0`, `size` as the call argument, a block-local `r` for the result,
  `&ent[0]` and `(void *)`/`(int *)` casts on the arguments. reload picks that register round-robin over
  `spill_regs` (`last_spill_reg` in `allocate_reload_reg`), so the original ran one reload more or fewer between the
  entry and this store.
- _mss_bfsrecurse_sync_dir_1 (FUN_0816dcc0, `mss_bfsrecurse` in `mmeint.h`, not started in C): it calls the static
  `how_process_file`, so it belongs at the end of `mss_bfs_sync_pass1.c` (its strings start at 081ffb20). Frame 0x130:
  stat at 0, signature at 0x48, ntfy event at 0x6c, `sql_arg args[3]` at 0x84, limit event at 0xb4, two zeroed
  uint64 at 0xcc/0xd4, res 0xdc, type 0xe0, limit 0x100 and offset at 0xe4/0xec, path/size/ent 0xf4-0xfc, dir 0x100,
  pathend 0x104, relative path 0x108, room 0x10c, rescan flag 0x110, item count 0x114, uint64 file count 0x118,
  rc 0x120, subfolder count 0x124; the uint64 item counter lives in r11/r12, the readdir entry in r10. Logs whose
  level equals a variable's known value load the level from that variable's slot (CSE), and the stack-limited
  path buffer is QNX `alloca` (`__stackavail() > 4000`). The tail is a `do { } while (n == 0x100)` subfolder loop
  recursing with `depth + 1`, then `sync_set_complete_pass1`.
- folder_trim (FUN_08171dc0, `bfs_trim_folder` in `src/mme-becker/mss_bfsrecurse_folder_trim.c`, not started in C):
  `(c, folderid, path, depth)`, strings from 08201020, frame 0x218; three pairs of 0x2000/0x200 `malloc`s, a 0x10000
  dirent block for `populate_dirent_block`, `folder_has_changed` first, and the 32-byte aligned `return 0x85`
  stubs after barriers.
- mss_bfs_sync_pass2 (FUN_0816f400, `src/mme-becker/near/mss_bfs_sync_pass2.c`, own TU with `.rodata=082000e8`): a priority
  folder check plus `while (!done)` file loop, then a `do { } while (n == 0x400)` subfolder loop. `uint64_t limit =
  option_sync_buffer;` declared after `done` and before `rc` gives the original's init order. Left: c is in r13, the
  original r12, and the `return 0x85` layout. In the original the third check (subfolder loop) keeps its block inline
  and the first two branch to it (`bt; bra`). Ours keeps the first inline, because loop.c moves the blocks from
  checks 2 and 3 out of their loops and jump2 crossjumps them into it. A `goto` loop leaves check 3 inline but
  loses the loop-invariant hoists (`&offset` spill, `r9 = 0x90`). `goto cancelled` into check 3 makes the loop
  invalid. Wrapping checks or the second `sql_exec` in `do { } while (0)` fixes c's register (any two wrappers) but
  moves every block out of line.
- id_list_build (FUN_08171280, between `mss_fsrecurse_syncplaylists.c` and `db_list_delete.c`): "%llu" comma-joined
  ids into a buffer. The original computes `p - (buf - 2) + len` (`mov buf,r1; add #-2,r1; sub`) before `cmp/hi size`;
  every C form folds to `p + 2 - buf`, including `p - &buf[-2]` and reassociated sums. The registers differ too
  (original buf r13, ids r12, n r11, p r9, len r8). `ids[i++]` with `i = 0` gives the fmt-before-`mov #1,r10` order.
- mss_syncplaylists (08170d60, 163/496 off; with FUN_08170200 playlists_check_accurate and FUN_08170800
  playlists_sync it is one TU 08170200-08171140, `.rodata=08200528`, -O1). What matched: `id = 0; ms = 1; flags = 0`
  (`char ms`), `goto cancel`/`goto fail` into the loop's `return 0x85` and the `return 6` after `set_synced`,
  `MME_VLOG` for the first log (early r5/r6), `void **pres = &res` set after the args (the spilled pointer at 0x80,
  declared after `done` so done takes 0x7c), `if (!ms && (flags1f60 & 0x4000)) { loop }`. Left, all inside the
  folder loop: the original loads r5/r6 of both `sql_exec` calls and of the "Did not mark" log late (after the stack
  args) and gives `args[1].type = 1` and the first `done = 1` their own `mov #1`; ours precomputes r5/r6 and CSEs the
  1 into r8, which pushes count from r10 to r11. `while`, `do`/`while` and a `goto` loop all keep the early loads.
- populate_dirent_block (FUN_081719a0, 54/512 off, `src/mme-becker/near/populate_dirent_block.c`, `.rodata=08200fc0`
  after `folder_has_changed.c`): the fits/realloc branches each end in `memcpy; entries[i].name = p; p += len + 1`
  (crossjumped as in the original, and it spills len), and the rename loop is `for (j = 0; j < max; j++) { if
  (entries[j].name != NULL) {...} else break; }`, whose trailing `break` makes expand_end_loop rotate test and body
  together (`bra test; inc: j++; test: ...`). Left: `_DEXTRA_NEXT` comes out as `(extra + datalen) + 15`, the
  original `extra + (datalen + 8)` then `+ 7` in place, which shifts the dirent-extra loop's registers (casts and
  `char *` forms all combine to `+ 15`); and `return done != 0` loses its test because combine knows done is 0 or 1
  (the original keeps `tst; bf; mov #0; bra; mov #1`; `char`/`short` done, `== 1`, `> 0` and `? 1 : 0` change
  nothing, `if (done) return 1; return 0;` reshuffles every register).
- mss_audiocd_init (08173800, 14/240 off; `mss_audiocd.c` starts at 081739e0): matched so far are the `while (node)`
  loop with `if (s == NULL) return 1;` (a `break` lets expand_end_loop rotate memset/malloc into the exit test),
  `strlen(p) >= strlen("Slot-")` then `p += strlen("Slot-")`, `audiocd_slots = last = s;` and `name = s->graph =
  strdup(value)` passed to the log. Left: the original passes graph as `mov r0,r1; mov.l r1,@(8,r15)` with the strdup
  result kept in r0; ours stores r0 directly (43 off) or keeps it in r8 (14 off). `*&s->graph`, `((char **)s)[2]`, a
  block-local `g` and `name = strdup; s->graph = name` did not reproduce it.
- browse_path (08180340, between `browse.c` and `browse_getbid.c`; `src/mme-becker/near/browse_path.c` is the whole TU 0817f820-08181020,
  466/560 off when compiled there): the original keeps the stack parameter `parent` in memory with rc r9 and path
  r10, ours puts parent in r8/r9; `volatile parent` gets to 175 off.
- conf_metadata_string_maximums (081828e0; `src/mme-becker/near/conf_metadata_string_maximums.c` is the whole TU, the rest is committed as `conf.c` and
  `conf_get.c`): a `for (node = xml_get_child(node); node; node = next)` loop leaves only the register permutation.
  The original has node r9, mme_log r10, verbose r11, &max r12, const 1 r13; with `MME_VLOG` ours puts node in r13,
  with plain `if (verbose > N) mme_log` (44 off) &max outranks it. No reference count fits all five. A separate `el`
  variable, while/continue shapes, `register` and unsigned max/int len did not help.
- msx_find (FUN_08184960, 12 off), explore_session_add (FUN_08184aa0, 168 off), explore_get (181 off);
  `src/mme-becker/near/explore_get.c` is the whole TU. msx_find: path/i swap registers, and the original copies bestrate from best
  (`mov r12,r13`). explore_session_add: the original keeps i in r8, moves the realloc-fail block before the loop and
  does not hoist `(len+255)&~255` or mme_log. explore_get: register permutation only (db r12, replysize/len r9, s r10,
  size r13); it needs a separate `np` for realloc and `len = strlen(s->path)` before need.

### mmpl, ms, pathmonitor, sync

- getMdsPlugin (0818f700, about 77/96 off): the original keeps i r8, metadata r9, msid r10/r11, ext r12, type r13,
  spills db, mss, best and plugin (16-byte frame) and does not hoist the `mdstable` address or `i*4`; ours gives best
  and plugin registers and hoists both. Loop shapes, a pointer walk, a block-scoped `r` and a struct for best/plugin
  did not help.
- mmpl_mk_folder (08192360, 2/336 off, `rc = -1` form): the original keeps two separate `errno = EINVAL; bra ret0`
  blocks (null check and empty-name log, the latter `MME_LOG`). `return 0` in both gets cross-jumped through the label
  before the final `return 0`; `rc = -1` in the log branch leaves a `mov #-1,r0`; `goto out` and an early `if (rc ==
  -1) return 0;` reshuffle the layout.
- pathmonitor_check_change (FUN_0819c240, 313/1248 off, `src/mme-becker/near/pathmonitor_check_change.c`, the whole TU
  from 0819c240; the three functions after it are the committed `pathmonitor.c`): `err = errno; if (errno == EIO &&
  ...)` and the nested fstat-error path fixed the layout. Left: loop.c hoists the constant 4 of `verbose > 4` out
  of the main loop and reload rematerializes it at each site, which shifts the reload registers after it. The
  loop has 645 insns and the constant's six sites give 18 * 6 * 6 = 648, so it is hoisted by a margin of 3; the
  constants 0 and 1 are hoisted in the original too, so a longer loop is not the answer (four more insns drop the
  0 instead). The original's 520 site loads both `verbose`'s address and the 4 locally, so that site is not one of
  the matched movables there: five sites give 450 and stay. No source form found that takes the 520 test out:
  `MME_VLOG` at any subset of sites, the 520 test nested, in `while (...) { ...; break; }` or in its own
  `do { } while (0)`, `rc = f()` on the calls (the copies are gone before loop.c runs), an inner `for (;;)` that
  breaks on the fstat failure, `>= 5`, `4 < verbose`, a cast and an `int lvl` local all leave it hoisted.
- plss_inaccuratize_playlists (0819dda0, 7/176 off): db and rows swap r11/r12 (db 7 refs over 361 insns, rows 4 over
  189). Declaration orders, loop forms, `rows = 0` and `return -1` changed nothing; moving `rows = qdb_rows()` above
  the args setup fixes the registers but not the code order.
- db_cleanup_start (081bbec0, 1/536 off, `src/mme-becker/near/db_cleanup_start.c`, appended to `db_cleanup.c` to try):
  the 397 path ends in its own `mmpl_disconnect; return -1`, the 405 path calls `ChannelDestroy` and jumps there,
  the timer and thread failures fall into a full `ConnectDetach; ChannelDestroy; mmpl_disconnect` tail, and
  cross-jumping merges them as in the original. Left: the original's 405 path loads `&cleanup` into r8 (dead) before
  `&cleanup.thread`, like the tail's dead r9 load. Shared `goto` labels, a full copy of the cleanup in the 405 path
  (it then passes r8 to `mmpl_disconnect`), an inline close helper and a `c = &cleanup` local did not give it.
  In ours jump2 merges the 397 block into the tail first and `do_cross_jump` drops the tail's REG_EQUAL note, so a 405
  copy ending in its own `r4 = r8` no longer matches at r4; the original merged 405 first. A label inside the 405
  block, `goto nocoid` into the tail, do-while wrappers around its call or jump and `if (&cleanup) goto` keep the order.
- mediacopier_copy (FUN_081c0900, 2/853 off, `src/mme-becker/near/mediacopier_copy.c`): the last function of the
  `mediacopier.c` unit. Left: `case 5: done = 1;` stores through reload registers `mov #1,r1; mov.w 0x1050,r0;
  mov.l r1,@(r0,r14)` in the original, ours `mov #1,r0` with `r3 = r14 + 0x103c` and `@(20,r3)`, one insn longer;
  the `done` test after the inner loop then loads into r2 against our r1. Swapping the `done`/`failed`
  declarations and a `volatile done` are much worse.
- mediacopier (081c26c0, 1943/3056 off, `src/mme-becker/near/mediacopier_loop.c`): the copy-queue thread, to be appended
  to `mediacopier_thread.c` after `_get_dest_fid`. A first full draft from the decompile; the control flow and
  calls are in place but not yet ordered like the original. Known: the frame is 0x53e4 (ours 4 bytes more), the
  original keeps the first `sql_exec` result in r8 before the `-1` test, tests `PriorityFid == 0` first when setting
  `row_last`, and the inner-loop `enc = { mime, 255, ext, 255, 0 }` is built in a temp at 0x5320.

### Media framework (-O2)

- mpega_utf16_to_utf8 (0810a240, between `mpega_be32` and the frame-size helper): `short c` in memory (read back with
  `mov.w @r14` after each store; the low byte through `*(unsigned char *)&c`), `src[1] << 8 | src[0]` with `src += 2`
  (two induction registers), the three-byte case inline first and `if (c & 0xf800)` testing the sign-extended value.
  Left: ours swaps with `swap.b` (`c << 8 | c >> 8`) where the original does `shlr8`/`shll8`/`or` on the `extu.w`
  value kept in a register while the stored copy is volatile-like, and it puts `be` in r8 where the original keeps it
  in r9 and the masks as `mov.l` constants. `volatile short c` with an `unsigned short t` register copy gets closer.
- mpega header bitrate (0810a320, `int f(unsigned char *h, int *rate)`): tables `d_081f6a0c` (`[16][5]` bitrates)
  and `d_081f6b4c` (sample rates); `col = 3 - ((h[1] & 6) >> 1)`, `lsf = (((signed char)h[1] >> 3) ^ 1) & 1`,
  `mpeg25 = h[0] == 0xff && (h[1] & 0xf0) == 0xe0`, the bitrate load written in both arms of `if (lsf)`, then
  `si = (h[2] & 0xc) >> 2` and `if (lsf) { if (mpeg25) tab[si] >> 2 else >> 1 } else tab[si]`. Left: our `si` gets
  r0 (`and #12,r0`, index in r0), the original keeps it in r3 (`mov #12,r3; and r0,r3`) and moves the table address
  into r0; `si[tab]`, unsigned `si`, a signed read and a table pointer local do not change it. 0810a400 (frame size)
  has the same header decode.
- wav_parser_probe (08079440, 1/144 off, to append to `wav_parser.c` with `.rodata=081dc45c`,
  `src/mme-becker/near/wav_parser_probe.c`): the four checks are one `||` condition with `return 0` (the block stays
  inline), `fmt = &s.fmt` before the memcpy keeps the pointer in r8, and the switch sets a `score` with
  `default: score = 0` (direct returns let jump2 merge the failure return into the default). Left: the original
  reads the format with `mov.w @r8,r1; exts.w r1,r2`; an `unsigned short` field gives `extu.w` there, a `short` one
  folds the extension into the load (and shifts the rest by a halfword). Casts through `unsigned`/`int`/`& 0xffff`,
  a short local or statement expression, `volatile` reads, 16-bit bitfields and a `static inline` helper taking a
  `short` or `int` all fold it.
- wav_alaw_to_linear (08079da0, 12/48 off, between `wav_pad.c` and `wav_codec.c`, `src/mme-becker/near/wav_alaw.c`):
  `t = m` before `if (m > 15) { t >>= 4; t = base[t] + ((m & 15) << (t + 3)); } else t = t * 16 + 8;`. Left: the
  original computes m in r2 (`mov #127,r2; and r0,r2; mov r2,r0`, compares r2); ours `and #127,r0; mov r0,r2`.
  `t > 15`, no `t` copy, statement order, a `seg` local, an `int` parameter or local copy, the sign test last and
  `-fno-regmove` did not move it; nor did every mix of `unsigned char`/`unsigned`/`int` for a, sign, m and t, the three statement orders, `t = m >> 4` and `t = m * 16 + 8`. Ours also reloads the 15 for `m & 15` into r7 where the original reuses the compare's r1.
- wma9_file_get_data (0807fde0, myWMAFileCBGetData, 4/304 off, after `wma9_parser.c`, whose `.rodata` its strings
  follow; `src/mme-becker/near/wma9_file_get_data.c`): only the "couldn't read" AoLog loads `mov r0,r7` (the read
  result) first, ours last. A local for the result (`unsigned`, `int64_t`), `int`/`unsigned` read2 return types,
  casts, `len > c->nread`, the assignment inside the test and an unprototyped AoLog did not move it, nor did an `(int)` cast on the read, a `volatile` read of nread in the test or the argument, `nread + 0` and `*&c->nread`. The arguments are in source order before sched2 (no sched1), so the original must have emitted the r7 copy first.
- wav_parser_start (08079580, `src/mme-becker/near/wav_parser_start.c`, own TU with `.rodata=081dc474`): stream peek
  (+8), read (+0xc) and size (+0x1c) take and return `int64_t`; the cases go 1, 6/7, 2/0x11, 0x31 with the `%`
  rounding; `len = hdr.size; o->priv->rate = len;`. Left: before the switch the original keeps priv in r3 and copies
  it to r7 for `&fmt.format` (`mov r3,r7; add #24,r7`); regmove ties ours (`add #24,r3`). Switching on the field
  directly, a priv or format local, `register`, casts, store orders and `-fno-regmove` did not move it.
- mpega_probe (0810aa00, with the `mpega_probe(s, 0)` wrapper 0810aca4; 66/352 off with `-O2 -fno-delayed-branch`):
  read returns `long long`, `n = size + 0xb44` is reused for the read result, a `fail:` label inside the
  `buf == NULL` block takes the later failures as `goto fail`, `if (tag <= 0x8000)` comes before the extension test
  and `tag = synchsafe; tag += 10;`. Left: the original has tag in r8, len in r10 and `free` in r13; ours swaps tag
  and len and loads `free` into r8, then copies it to r13 (a gcse copy; `-fno-gcse` breaks the rest). The first read
  call moves r5 (buf) last, ours r7. Reusing n for len, `off = strncmp(...)` and declaration order did not help.
- mpega_parse_id3v1 (0810cd20, 453/704 off, `src/mme-becker/near/mpega_parse_id3v1.c`, `-O2 -fno-function-cse -fno-delayed-branch`):
  "TAG" at 0x081f6da8, size 0x89, Name/Artist/Album/Year/Comment, the track through itoa and the genre through
  `id3_genres` (above 147 `strdup("")` with len 1 and owned 1), fourcc `TXT0`, the `mpega_tags.h` layout. Left: the
  original gives each field block its own registers and copies the base r3 to q (r9) before each trim loop. An
  inline trim function, block-local variables, a `while` loop and declaration orders did not reproduce it.
- wav_parser_process (0807a3e0, `src/mme-becker/near/wav_parser_process.c`, own TU, -O2): the control flow and calls
  match (rotated element loop, held MRA resume, the per-format decode loops); about 100 instructions differ in
  registers and slots. The type 9 time is 64-bit, `t = (int64_t)(unsigned short)extra << 32 | value` as in
  wma9_parser_process (the `mov #0; or` pair), and the `int64_t t` local declared before i also gives the
  original's slot order (`&type` 0x40, i 0x44). Left: the original keeps i in r8 (CSEd with the zero inits of k
  and len), ours r9, and the literal pools land elsewhere. A `pt = &type` local, `while` with `i++` in the calls
  and moving the zero-initialized declarations were worse.
- Not tried: `stream_reader` NextBuffer (08077fa0), 08081ee0 and
  the mp3 parser; mpega 0810acc0, 0810b9e0, 0810c520, 0810d2a0 and 0810e2e0-0810f0c0; plss_mediafsdir
  (081115a0), FUN_08115f20 and FUN_0811e5e0.

### Libraries

- The QNX libc objects and Gracenote's libraries come from a 2.95 that neither `$GCC_2_95_3` nor
  `$GCC_2_95_3_QNX_NTO` is: it generates the branch's code (`-gcc=2.95`) but, like the nto compiler, saves no `pr`
  in a leaf with a frame pointer. The branch sets `regs_ever_live[PR_REG]` in `initial_elimination_offset` for the
  return-address pointer, which reload calls for every function; FSF 2.95.3 lacks that kludge, so the original is
  a branch revision before it. An object of only non-leaf functions takes `-gcc=2.95`; one of only leaves takes
  `-gcc=nto2.95` when its code agrees with the branch (most LibTomMath leaves do). No flag or source form keeps the
  branch from saving `pr` except `-fcall-used-pr`, which a unit mixing both applies to its leaves (`-leaf=`).
- Gracenote LibTomMath (`src/gnltc`, LibTomMath 0.30 with Gracenote's changes, one object per `bn_*.c`, `-O
  -fno-delayed-branch -fno-function-cse`): `tommath.h` sets 15-bit digits in 32-bit words (`mp_word` is `unsigned
  long`), `MP_PREC` 64, `_gnmem_*` heap calls and `gnmem_memset`/`gnmem_memcpy`, and fixed eight-argument
  `mp_init_multi`/`mp_clear_multi` (the callers pass `NULL`s). Gracenote dropped the fast/Karatsuba/Toom paths, made
  `mp_mul_d`/`mp_sub_d` wrappers through a temporary, took the digit loops in `mp_copy` out for memcpy/memset and the
  zeroing out of `mp_clear`; `mp_div` is 0.32's `BN_MP_DIV_SMALL` one; `mp_exptmod` is Gracenote's own
  left-to-right binary Montgomery ladder.
- `tea128.c` (081537c0-08153fdf, not tried): Gracenote's own TEA code, no public source. `tea128_encrypted_size` and
  `tea128_unencrypted_size` are leaves next to non-leaf statics (`-leaf=`).
