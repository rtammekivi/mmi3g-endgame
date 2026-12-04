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
## Unnamed functions

Proprietary, left in asm: FUN_08082e00, FUN_08084b60 and FUN_080878c0 (the WMA file and ASF library, 08082c20-08088000),
FUN_0808dde0 (the WMA decoder), FUN_081220e0-FUN_0816b3a0 (all FUN_ in 08122000-0816c6a0: Gracenote eDB, album data,
GCSP, lists, `_dbi_*`, crypto, gnfs and gncomm neighbours) and the DVD-IFO library from `__dvdMetaDataOpen` (081182c0)
through `Get_Chapter_Duration__4CVTSii` (`dvdV*`, CAMG, CATS, CVMG, CVTS, CTableRead), which is contiguous with it.
What the build still takes from asm, by name: the WMA decoder (0808xxxx-080axxxx: `audec*`, `au*`, `drc*`,
`ibstrm*` bitstream, `ltrt*`, `huff*`, `qst*`, `msaudio*`, the WAVEFORMAT helpers and `mallocAligned`), Gracenote
eDB in 08122000-0816c6a0 (`load_record`/`load_key`, `crypt_*`, `zip_*`, `edb_*`, `toc`/`gap`/`offset` storage,
`*XMLTag*`, `generate_iv`, `gen_random`, `hash_data`), the DVD-IFO library, QNX's `_init`/`_start`/`_fini`, data
tails after libgcc/libstdc++/regex objects, and the PLT stubs of imported functions (`pthread*`, libc; four-instruction
`jmp @r1` trampolines). None of those is MME code with source. The only in-scope functions left are the ones in
"Parked functions" below.

## Parked functions

Near-miss C is in `src/mme-becker/near/` unless another path is given; those files are not in the
cobjects. "N/M off" counts differing halfwords of the function's M.

### Plugins and metadata


### mss, fs, browse, explore

- folder_trim (FUN_08171dc0, 76/3120 halfwords off, `src/mme-becker/near/folder_trim.c`, own TU with
  `.rodata=08201020` and a cobjects line before 08173620; `bfs_trim_folder` in `mss_bfsrecurse_folder_trim.c` calls
  it): everything up to the "unchanged" log matches (signed `i`/`count`, `fdone = 0;` etc. one per line,
  `nfiles != fmatched` in the file loop but `pmatched != npl` and `dmatched != ndirs`), including `size =
  namemax + strlen(path);` with a function-level `unsigned namemax = 3999;` (the variable keeps the pseudo as the
  first `plus` operand, and reload rematerialises the constant into the output register, `mov.w 0xf9f,r1; add
  r0,r1`; a block-local copy, `= 4000` with `- 1`, or the constant in an asm-hidden register do not).
  Left: from the "unchanged" log on, reload registers are one round-robin step behind (`path` in `r2` against
  `r3`, the sql_exec `3` in `r7` against `r0`, `c` reloaded instead of kept in `r6`), and the tail is 4 bytes
  shorter. The trace shows the step before that log is the `rc = 6; break;` store of the subfolder loop (r0 address,
  r1 constant), which matches. Replacing any one constant assignment of the body with a constant-initialised
  variable, or any one call with a `__typeof__` function-pointer variable, changes nothing (cse folds both back);
  `4000` as a variable in the `sync_priority_folder` calls is 142 off.
  Pinning the log's `path` argument to r3 and the flag test's `c` to r6 (statement-expression register
  variables) gives those loads the original's registers (118 off), but the reloads after them still differ.
  An empty `__asm__("");` at the top of the do-loop body after `off = 0;` (found by script) gives 76 off; the first
  difference is then at +0x1640, the reloads around the third `args[2]` call. A second search found nothing more.

### mmpl, ms, pathmonitor, sync

- mediacopier_copy (FUN_081c0900, 2/1232 off, `src/mme-becker/near/mediacopier_copy.c`): the last function of the
  `mediacopier.c` unit. Left: `case 5: done = 1;` stores through reload registers `mov #1,r1; mov.w 0x1050,r0;
  mov.l r1,@(r0,r14)` in the original, ours `mov #1,r0` with `r3 = r14 + 0x103c` and `@(20,r3)`, one insn longer;
  the `done` test after the inner loop then loads into r2 against our r1. Swapping the `done`/`failed`
  declarations and a `volatile done` are much worse. `done = ev->type - 4` (a register source) gives the
  original's index-form store but moves the later test's reload register to r0; `char`/`short`/`unsigned` done,
  `done = !0` and `int done[1]` (breaks the frame) do not help, nor do `done = ev->type == 5`, `ev->type != 0`,
  an inline function returning 1, `done = 1; failed = 1;` in case 8 or case 8 falling into case 5. The
  original's `mov #1,r1` plus index form looks like a reload of a register source (a pseudo equal to 1), not of
  the constant: sh.h's `LEGITIMIZE_RELOAD_ADDRESS` splits every SImode `r14+const` address it sees.
  A reload trace confirms it: ours is `(set (reg done) (const_int 1))` with done spilled, reloaded as base
  `r14+0x103c` in r3 plus the 1 in r0. A set-once `int one = 1` for case 5 (or for every `done`/`failed` store)
  is substituted back (unchanged), or worse when it takes a register.
  Every other `done = 1` in the original is the index form too (cases 2 and 8 store failed's r11), so only
  case 5's reload choice differs.
  The reload trace: our case 5 reloads base `r14+0x103c` (RELOAD_FOR_OPERAND_ADDRESS, r3) and then the 1 (r0), so
  `last_spill_reg` ends at r0 and the `done` test gets r1; the original's r0 index and then r1 for the 1 end at r1,
  giving the test's r2. Register sources equal to 1 in case 5 (`ev->type >> 2`, `& 1`, `> 4`, `^ 4`, `len > 0`, `n
  >= 0`) give the index form but local-allocated, so the test gets r0.
  A function-level `int one` set in a `do { one = 1; } while (0)` (with or without an asm use after it) for case 5
  takes a call-saved register (207-960 off); `int one = 1` is folded back.
  `(void)&done;` after the declarations (802 off), case 5 as `do { done = 1; } while (0);` or with an empty
  `__asm__("")` after it change nothing.
  The draft now stores case 5 from `register int one __asm__("r1") = 1;` (the original's bytes) and tests `done`
  through `({ register int d __asm__("r2") = done; __asm__("" : "+r"(d)); !d; })` (without the asm, combine makes
  it `cmp/pl`), 7/1232 off: left is the reload round robin after the loop, the `dst` stack argument of
  `mediacopier_delete_incomplete` loaded into r1 against the original's r3 and the two loads after it. Pinning that
  argument to r3 (statement or statement expression in the call) moves its load ahead of the stack adjustment and
  splits the address (52 off), also with an `"+r"` asm on the pin (53 off). The three loads after the loop
  (r3, r2, r0 in the original) are two round-robin steps behind: the pins `one` and `d` replace the two reloads
  that stepped it. Occupying r1 and r2 across the call does not move reload's choice (216 off).
  Calling `pthread_mutex_unlock` (the second lock) and `iom_destroy_graph` through constant-initialised
  function-pointer locals (`__typeof__(f) *ul = f;`) makes each a reload of r1 (same bytes) that steps the round
  robin: 2/1232 off, left is the `dst` load in r2 against r3, one step. Any second step before it is visible: every
  call, string and `&verbose` there is in r1 in the original, so a reloaded one takes r2 (`ps`, `lk`, the log's
  `"Cancelled/Failed"` as a local, `&verbose` through a pointer, an `int m8 = ~7`/`s7 = 7` in the event loop, which
  take r0). A search over these and the zero arguments, swapped `failed` arms and the event-loop calls, up to three
  at a time, found nothing below 2.

### Media framework (-O2)

- wma9_meta_build (08081ee0, 34/1360 off pure C, `src/mme-becker/near/wma9_meta_build.c`, own TU with
  `.rodata=081dcd20`, -O2 `-fno-function-cse -fno-delayed-branch`; "Duration" is `s_081dc930`, the alias table
  `d_08225100`): ASF header through a `wm_cache` and `WMA_ParseAsfHeader`, the TrackCount..Channels and Protected
  tags, the content description strings through `wma9_memdup`, then the extended descriptors with the ASF type
  switch (`case 0, 2, 1, 5, 3, 4` order) and the nine-entry alias table. The `NUM\0` value spilled at 0x5b8 and
  or-ed with `'4'`/`'8'` is cse's intermediate of `FCC("NUM4")`/`FCC("NUM8")` with `#define FCC(s) ((s)[0] << 24 |
  (s)[1] << 16 | (s)[2] << 8 | (s)[3])` (also `WMAA` and `BOOL`; the plain pool constants `TXT2`, `BINA`, `NUM2..8`
  are multi-char literals). Separate `hf`/`hfree` locals (assigned `&hdr` after `hdr.get_data = wma9_file_get_data`)
  and `meta` spilled at `0x5b4` match the exact frame (`0x5c4`), callee-saved layout, and all 1,180 halfwords from
  `MediaType` through the epilogue. Left: a `reload1.c` round-robin step at `hf = &hdr; hfree = &hdr;` (+0xd6),
  where `c.src = src` reloads `r14` into `r0` (`last_spill_reg = 0`), so the `0x57c` base reload picks `r1` against
  the original's `r3` (the 34 differing halfwords all lie in `hf`/`hfree` and `TrackCount` before reload resyncs).
  Avoiding the `r0` reload on `c.src` and stepping `last_spill_reg` once via a reloaded `free` pointer drops the
  diff to 2/1360 (only `free` itself in `r2` vs `r1`), confirming every instruction from `WMA_ParseAsfHeader` to the
  end matches 100%; no reload between `meta = calloc` and `hf = &hdr` writes `r2` in the original.
- mpega_parse_id3v1 (0810cd20, 70/704 off pure C, `src/mme-becker/near/mpega_parse_id3v1.c`, `-O2 -fno-function-cse
  -fno-delayed-branch`): "TAG" at 0x081f6da8, size 0x89, Name/Artist/Album/Year/Comment, the track through itoa and
  the genre through `id3_genres` (above 147 `strdup("")` with len 1 and owned 1), fourcc `TXT0` as `FCC("TXT0")`.
  Reading `(unsigned char)p[132]` directly (no local `g`, which had `preferences: 0 4 9` and pushed Comment's
  `t+0x7bc` from `r9` to `r10`) matches Track, Comment, Genre and epilogue (lines 424-704) 100%, with exact frame
  28, `t` in `r12`, and `p` spilled at `@(8, r14)`. Left: (1) in all four trim loops `b[i]` is in `r7` and `#0` in
  `r1` vs the original's `r1` and `r7` (`unsigned char *b` moves `b[i]` to `r1` via `local-alloc` on `QImode` and
  lets `t->cur[64] = 0` stay before `b = p + 34`, but then `b` takes `r0` -> spilled to `r7` and `#0` takes `r3`);
  (2) `p` (`18 refs / 1271 insns`, pri 566) beats `t+0x4bc` (300) and `p+65` (246) unless `b = p + 65` is inside
  the Album loop (which shifts literal pool 1 by +4 and puts `p+65` in `r10` instead of `r13`).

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
