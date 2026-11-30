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

## Unnamed functions

Proprietary, left in asm: FUN_08082e00, FUN_08084b60 and FUN_080878c0 (the WMA file and ASF library, 08082c20-08088000),
FUN_0808dde0 (the WMA decoder), FUN_081220e0-FUN_0816b3a0 (all FUN_ in 08122000-0816c6a0: Gracenote eDB, album data,
GCSP, lists, `_dbi_*`, crypto, gnfs and gncomm neighbours) and the DVD-IFO library from `__dvdMetaDataOpen` (081182c0)
through `Get_Chapter_Duration__4CVTSii` (`dvdV*`, CAMG, CATS, CVMG, CVTS, CTableRead), which is contiguous with it.
In scope: the media framework ones (08077fa0-0810f0c0, 08115f20, 0811e5e0 process_cdtext at the end of `mds_cdtext.c`)
and the mss/sync ones from 0816dcc0 on.

## Parked functions

Near-miss C is in `src/mme-becker/near/` unless another path is given; those files are not in the
cobjects. "N/M off" counts differing halfwords of the function's M.

### Plugins and metadata

- process_cdtext (0811e5e0, 1451/1904 off, `src/mme-becker/near/process_cdtext.c` is the whole `mds_cdtext.c` TU):
  the code shape follows the original, the slots of the address-taken locals (args, idx, str, ti, res, folderid at
  0-0x6f4) match. Left: register allocation. The original keeps the loop counters in r13, s in r12, track in r11, dbcs
  in r10, j in r9 and spills n, step, trk, curtype, offs, tstart, tend and pos (0x728-0x744); ours gives those
  registers and spills the counter, so curtype lands at +44 instead of +56 and every slot after it shifts. Separate
  counters for the pack and track loops (1614 to 1451 off) did not change which pseudos get spilled.
- gracenote_extractdata (081200c0, 24/1552 off, `src/mme-becker/near/gracenote_extractdata.c`, own TU with
  `.rodata=081fa21c`): spill slots follow declaration order (albumid, genreid, year, i, start, length, trk, stamp,
  composer, opus, soloist, ensemble); one `artistid` variable serves both `lookupField(0, ...)` calls; `else if
  (artist[0] != ';')` puts the `;`-first case out of line. Both in-loop failures are written out
  (`mmpl_audiocd_updatefilecnt(...); return -1;`): reload allocates one register for the copy that jump2 then
  crossjumps away, which fixes the round-robin step of the later reloads; the end is `if (updatefilecnt(...) < 0)
  return -1; return 1;`. `updatetrk` takes `(struct cd_metadata){ year, albumid, genreid, artistid, ... }`, and the
  classical call's soloist id is a `uint64_t none = 1` set at the top (a global pseudo without a register, so reload
  rematerialises it in r0:r1; a literal 1 is a local pseudo in r1:r2). Left: `p` (the `strpbrk` result) gets r10
  instead of r9. Global alloc's pass 0 takes the first non-conflicting register in `regs_used_so_far`; the locally
  allocated ids put r8, r10 and r12 there (local-alloc marks only the first word of a DImode pseudo) and r8 conflicts
  with `n`. The original needs r9 in that set or r10/r12 out of it, i.e. the composer/ensemble ids not local. Setting
  them to 1 at the top, before the `if` or in the else path (cse folds them, flow deletes the dead sets), splitting p
  into two or three variables, and the lookups inside the compound literal (frame changes) did not do it; the ids
  passed in the else path become global but emit their init moves. `register` on the ids and a `do { } while (0)` around a
  lookup change nothing; an `if (composer) id = lookup(...); else id = lookup(...);` pair (to make the id span two
  blocks until jump2) keeps the branch (1568 halfwords).

### mss, fs, browse, explore

- _mss_bfsrecurse_sync_dir_1 (FUN_0816dcc0, 5/1825 instructions off, `src/mme-becker/near/mss_bfsrecurse.c`, to
  append to `mss_bfs_sync_pass1.c` with `<dirent.h>`; it calls the static `how_process_file`). Everything matches
  but the zero inits at the top: the original stores `sigdone` and `count` (0x110/0x114) from `mov #0,r7` through
  base `r4` and reloads a fresh `mov #0,r3` for `rc`; ours uses `r3`/`r2` and lets `rc` inherit `r3`. A reload dump
  (diagnostic compiler) shows our res/flags inits use local-allocated temps, so the round robin before `sigdone`
  ends at `r1`; the original's ends at `r3`, as if those two stores were reloads. Init statements versus
  initializers, chained assignments, `const` parameters and the init order did not change it. What matched: the
  `case 0: case 1: break;` that makes the `how_process_file` switch a table (its `mova` keeps loop.c from hoisting
  `mme_log` and `verbose` out of the readdir loop), separate `a0`/`a1` declared in the depth-check `else` block (so
  the limit event lands at 0xb4 and the folder `stat64` reuses 0x84), a separate id variable for the priority
  checks (it lives in `r5:r6`) and `MME_VLOG` for the "too many items" log.
  Taking `&res`/`&flags` before their inits (`(void)&flags;`, all inits as statements) changes nothing: SH's
  `prepare_move_operands` puts any constant stored to memory into a pseudo, and local-alloc allocates it.
  A set-once `uint64_t none = 0` as the source of the inits (the trick of none_updateMediastoreMetaData) is
  block-local here, so local-alloc gives it r3:r4 (152 off).
- folder_trim (FUN_08171dc0, 168/3120 halfwords off, `src/mme-becker/near/folder_trim.c`, own TU with
  `.rodata=08201020` and a cobjects line before 08173620; `bfs_trim_folder` in `mss_bfsrecurse_folder_trim.c` calls
  it): everything from the `statvfs64` to the "unchanged" log matches (signed `i`/`count`, `fdone = 0;` etc. one per
  line, `nfiles != fmatched` in the file loop but `pmatched != npl` and `dmatched != ndirs`). Left: the original
  stores `size = strlen(path) + 3999` from `r1` (`mov.w 0xf9f,r1; add r0,r1`, the constant reloaded into the output
  reg), ours adds into `r0` and needs an `r14+380` base reload; a `len` temporary, `3999 + len`, a constant variable,
  casts and a `do {} while (0)` change nothing. Reload hands out spill registers round-robin over the whole function
  (`last_spill_reg`), so that one extra reload is the likely cause of the recursion tail's different registers
  (`path` in `r2` against `r3`, `c` reloaded instead of kept in `r6`).
  The original's `mov.w 0xf9f,r1; add r0,r1` is reload swapping the commutative `addsi3` operands (the constant
  reloaded into the output register); ours adds into the strlen result's dying `r0` (find_dummy_reload).
  `{ unsigned n = 4000; size = n + strlen(path) - 1; }` gets the swap, but the output reload then lands in `r2`
  with a base+disp store (`r14 + 0x17c`, 169 off) where the original stores `r1` through `@(r0,r14)`; `n = 3999`
  first is 269 off, `size = 3999; size += strlen(path)` stores early (178).
- mss_bfs_sync_pass2 (FUN_0816f400, `src/mme-becker/near/mss_bfs_sync_pass2.c`, own TU with `.rodata=082000e8`): a priority
  folder check plus `while (!done)` file loop, then a `do { } while (n == 0x400)` subfolder loop. `uint64_t limit =
  option_sync_buffer;` declared after `done` and before `rc` gives the original's init order. Left: c is in r13, the
  original r12, and the `return 0x85` layout. In the original the third check (subfolder loop) keeps its block inline
  and the first two branch to it (`bt; bra`). Ours keeps the first inline, because loop.c moves the blocks from
  checks 2 and 3 out of their loops and jump2 crossjumps them into it. A `goto` loop leaves check 3 inline but
  loses the loop-invariant hoists (`&offset` spill, `r9 = 0x90`). `goto cancelled` into check 3 makes the loop
  invalid. Wrapping checks or the second `sql_exec` in `do { } while (0)` fixes c's register (any two wrappers) but
  moves every block out of line.
- mss_syncplaylists (08170d60, 6/496 off, `src/mme-becker/near/mss_syncplaylists.c`; with FUN_08170200
  playlists_check_accurate and FUN_08170800 playlists_sync it is one TU 08170200-08171140, `.rodata=08200528`, -O1;
  playlists_sync is not written yet). What matched: `id = 0; ms = 1; flags = 0` (`char ms`, 64-bit `flags` from
  the mss plugin's +0x20 method), the `return 6` block after `set_synced` that the SELECT's `goto fail` reaches, an
  `if (0) { out: qdb_freeresult(res); return rc; }` block after it (the original places it before the loop), the
  `return 0x85` inside the loop that the entry check reaches by `goto cancel`, `MME_VLOG` for the first log,
  `void **pres = &res` set after the args, an unsigned `count` (zero-extended into `args[1].value`) and `n` reused for
  `qdb_rowchanges`, so `offset += n` adds the row changes. The SELECT/UPDATE flags and SQL and the "Did not mark" log's
  function name and line are loaded into r5/r6 after the stack arguments: written as variables initialised at the top
  (`int fsel = 0x125; const char *sel = "SELECT ...";`, `fn`, `line = 640`), which reload rematerialises; this also
  frees r10 for count. The first `done = 1` (no rows) is `done = one` with `int one = 1` at the top (a literal is
  CSEd with `args[1].type = 1` into r8). Left: the `done = 1` after the "Did not mark" log takes reload register r1
  where the original takes r2 (and the next two reloads swap with it); `one` there, `rc = err`, and swapping `rc` and
  `done` change nothing. The top-level initialisers emit "mss_syncplaylists", SELECT and UPDATE before "Attemping
  ..." in `.rodata`, which the original has in use order (08200af4 name, 08200b08 the log, then SELECT, UPDATE and
  "Did not mark"), so the form is not final; assigning them just before the loop gives 62/496, and an inline
  `sql_exec` wrapper 157/496.
- playlists_check_accurate (FUN_08170200, about 50/656 instructions off after alignment,
  `src/mme-becker/near/playlists_check_accurate.c`, the first function of the mss_syncplaylists unit with
  `.rodata=08200528`): what matched is the frame (res 108, id 112 and res2 120 get their slots as `&res`, `&id`, `&res2`
  first appear; then the spills in declaration order and the loop-hoisted `&args[1]`, `&res2`, `&res2`), `hdl =
  db->hdl` read at entry, `a = &args[1]` set before the loop with `args[1].idx` stored directly, `b = &args[2]` in the
  loop, `a->value = limit` from an `int limit = 100` (its sign extension leaves the high-word 0 in r2 for
  `b->value = offset`; a constant 100 or a zero-extended value emits a second `mov #0,r2`), `n < limit`, and the
  UPDATE binding `&id`, not `&plid`, as the original does. Left: from the `sync_get_dir_signature` stack arguments on,
  every reload register is one round-robin step ahead. loop.c hoists the inner loop's constant 1 (the stack argument,
  matched with the UPDATE's `idx`/`type` 1, life 12, savings 2) and reload rematerializes it in r2; the original loads
  it into r1 like a local pseudo. Its inner-loop `&res2` (life 23, savings 1) is hoisted, so the threshold alone cannot
  keep the 1 in place. `int`/`char` flags, `do { } while (0)` around the UPDATE args or the call, while/do/goto inner
  loops and single `-f` flags did not change it; explicit `void **` pointers for `&res2` move res2's slot before id.
- populate_dirent_block (FUN_081719a0, 54/512 off, `src/mme-becker/near/populate_dirent_block.c`, `.rodata=08200fc0`
  after `folder_has_changed.c`): the fits/realloc branches each end in `memcpy; entries[i].name = p; p += len + 1`
  (crossjumped as in the original, and it spills len), and the rename loop is `for (j = 0; j < max; j++) { if
  (entries[j].name != NULL) {...} else break; }`, whose trailing `break` makes expand_end_loop rotate test and body
  together (`bra test; inc: j++; test: ...`). Left: `_DEXTRA_NEXT` comes out as `(extra + datalen) + 15`, the
  original `extra + (datalen + 8)` then `+ 7` in place, which shifts the dirent-extra loop's registers (casts and
  `char *` forms all combine to `+ 15`); and `return done != 0` loses its test because combine knows done is 0 or 1
  (the original keeps `tst; bf; mov #0; bra; mov #1`; `char`/`short` done, `== 1`, `> 0` and `? 1 : 0` change
  nothing, `if (done) return 1; return 0;` reshuffles every register). `if (done != 0) return 1; else return 0;`
  gives the original's `tst; bf; mov #0; bra; mov #1` tail, but jump moves the two `return -1` blocks behind its
  `bra` (338 off). `volatile done` gives `negc`; if/else into an `rc`, `?:` with typed constants, `!!`, `&& 1`
  and `d == NULL && done` fold or change the frame. A separate `size_t sz`/`_Uintptrt` statement for the
  `_DEXTRA_NEXT` sum breaks the loop's registers much more.
  An own `_DEXTRA_NEXT` with `(d_datalen + sizeof(struct dirent_extra))` grouped, cast to `int` or `unsigned`, or
  added to a `char *`, still combines to `+ 15` (54 off each).
- browse_path (08180340, between `browse.c` and `browse_getbid.c`; `src/mme-becker/near/browse_path.c` is the whole TU 0817f820-08181020):
  the token loop is `if (rc == 1) bid = newbid; else if (rc == 0) { insert } else { log 538; goto out; }`, which
  puts the insert before the 538 log. With `volatile parent` it is 40 off: path and rc swap registers (original rc
  r9, path r10) and the volatile loads use r1/r2 where the original reloads the spilled parent into r2/r3. Without
  volatile, parent (4 refs over 144 insns, priority above path's 5 over 315) takes r8/r9; the original allocates
  rc, path and msid first, which leaves no register pair for parent. Log forms do not change it.
- conf_metadata_string_maximums (081828e0; `src/mme-becker/near/conf_metadata_string_maximums.c` is the whole TU, the rest is committed as `conf.c` and
  `conf_get.c`): a `for (node = xml_get_child(node); node; node = next)` loop leaves only the register permutation.
  The original has node r9, mme_log r10, verbose r11, &max r12, const 1 r13; with `MME_VLOG` ours puts node in r13,
  with plain `if (verbose > N) mme_log` (44 off) &max outranks it. No reference count fits all five. A separate `el`
  variable, while/continue shapes, `register` and unsigned max/int len did not help. Mixing the forms helps: `MME_VLOG`
  for the 799/809/816/827/879 logs and plain `if (verbose > 1) mme_log` for the eleven field logs leaves only node
  and `&max` swapped (r12/r9, 14 off). The hoisted `r14 + 40` pseudo then has 23 refs over 1170 insns against
  node's 17 over 1197; no single or paired flip of a log site, while/do loops, `unsigned max` or `int len` changes
  that. Global's priorities there (`floor_log2(refs) * refs / length`): `&max` .0786, mme_log .0743, verbose .0740,
  node .0568, so the original's order (node, mme_log, verbose, `&max`, const 1) needs node at 23 weighted refs or more
  and `&max` at 21 or fewer at once; nested `do { } while (0)` around node-only statements would have to be six deep.
- dvdifo_update_dvdv_title (08115f20, 935 halfwords off, ours 1232 against 1168,
  `src/mme-becker/near/dvdifo_update_dvdv_title.c`, to append to `dvdifo_parental_level.c`, whose `.rodata` its
  strings follow, -O1): folder lookup, per-stream language lookups, `sql_lock`, then per title and stream the
  SELECT, UPDATE or INSERT (default title from `unknown_title`/`unknown_chapter`) and the first-file notify.
  The `sql_arg` stores give one `r14 + offset` base per element (`mov.w off,r0; mov r14,rN; add r0,rN`, the `idx`
  through `@(r0,r14)`) only through `static __inline__` setters taking `&args[k]`; plain `args[k].f =` lets reload
  share one base per 64 bytes, and a pointer variable or a `do {} while (0)` macro relates the bases to the array
  address. Left: the original reads `info->ts.dir` twice for the string setter, which an inline parameter cannot
  do; `info` is spilled in the original and in r13 in ours; both lock-error logs share their tail from the format
  push (ours only from the register loads); and `&args[k].value` comes from the hoisted array address plus an
  offset in the original.
- msx_find (FUN_08184960, 1 off) and explore_get (181 off); `src/mme-becker/near/explore_get.c` is the whole
  TU (its explore_session_add is the committed `explore_session_add.c`). msx_find: two `do { } while (0)` around
  the final `MME_VLOG` give `path` the priority over `i` (r9/r10). Left: the original copies bestrate from best
  (`mov r12,r13`), ours loads `#0`. Every init that cse can see as 0 gives `#0`: statement forms, `(unsigned)best`,
  `(unsigned)(best = NULL)`, `best != NULL`, `best * 4` and other expressions of `best`, declaration orders, `int
  i`, and `bestrate = 0; best = (struct msx *)bestrate`. `do { best = NULL; } while (0); bestrate = (unsigned)best;`
  (the loop end hides best's 0) gives the copy but the first `msx_table[i]` test then indexes with `i`'s r10, where
  the original uses best's r12. `MME_LOG`/`MME_VLOG` on both loop logs fixes the path/i swap too, but loop.c then
  hoists the mme_log address into r13 and bestrate is spilled (46 off).
  `bestrate = i = 0`, `i = bestrate = 0` and `i = 0; bestrate = i;` give `#0` too: cse prefers the folded
  constant over a register of the same value class at equal cost, so the copy needs a source cse cannot fold.
  explore_get (appends to `explore_session.c`, 188 off): register permutation only (db r12, replysize/len r9, s r10,
  size r13; ours s r9, len r10, size r12, db r13); it needs a separate `np` for realloc, `len = strlen(s->path)`
  before need, and `open64`. The log forms, the min-of-sizes forms, `int` sizes, declaration orders and an
  `if ((s = ...) == NULL)` do not move it; global allocates s (30 refs) before len, the original the other way.

### mmpl, ms, pathmonitor, sync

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
- mediacopier_copy (FUN_081c0900, 2/853 off, `src/mme-becker/near/mediacopier_copy.c`): the last function of the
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
- stream_reader_next_buffer (08077fa0, NextBuffer, 190/1312 off, `src/mme-becker/near/stream_reader_next_buffer.c`,
  own TU with `.rodata=081dc0d0`, -O2 `-fno-function-cse`): the MM_DEFAULT_READ and MM_READ_LIST paths with the
  `MmfSetMra*Element` calls; with registers masked it is 0.981 of the original. The `got == 0` exits of both reads
  share one `eof:` block placed after the first read-list loop's error path (a `goto eof` from the default read),
  `get(fc, &buf, 0)` takes a third argument, and `got = 0; idx = 0; ops = p->ops;` come before the interface,
  source, mode and pool loads (`ops` initialized at its declaration is 146 halfwords worse). The default read
  keeps only a 32-bit result (frame 112): the draft calls it through an `int`-returning member of a union with the
  64-bit `read`, a guess at how the source typed it; the two read-list reads keep the 64-bit result spilled. The
  mode-0 seek and `MmfGetNextReadList` share `rc`, the read-list seek has its own `rc2` (12 better; three
  variables or a split mode-0 one are worse). Left: register permutations (`&ops->f40` r11 against ours r12, the
  default read's copy in r12 that ours spills, `&ops->m18` r13 against ours r9) and three `return 100` that the
  original loads with `mov.w` from the pool. sh_reorg's `broken_move` only pools a `const_int` outside -128..127,
  so that 100 is not a plain literal at RTL level; `short`/`unsigned short` return types, `short`, `static short`,
  `static const short` and `int` status variables all give `mov #100`. In the original the first seek's `rc`
  shares r9 with the dead `p + 0x47c`, which needs `p + 0x47c` allocated before `&ops->m18`. Declaration order changes nothing (300 random orders), nor do
  a block-local `n` copy of the default read, an inline read wrapper, a `short`/`int` status variable for 100,
  separate `e`/`pos`/`len`/`f` per block, `remain`/`cur`/`len` locals, the `f48` load after the `f3c` store and
  a non-incremented last `idx`.
- wav_parser_probe (08079440, 1/144 off, to append to `wav_parser.c` with `.rodata=081dc45c`,
  `src/mme-becker/near/wav_parser_probe.c`): the four checks are one `||` condition with `return 0` (the block stays
  inline), `fmt = &s.fmt` before the memcpy keeps the pointer in r8, and the switch sets a `score` with
  `default: score = 0` (direct returns let jump2 merge the failure return into the default). Left: the original
  reads the format with `mov.w @r8,r1; exts.w r1,r2`; an `unsigned short` field gives `extu.w` there, a `short` one
  folds the extension into the load (and shifts the rest by a halfword). Casts through `unsigned`/`int`/`& 0xffff`,
  a short local or statement expression, `volatile` reads, 16-bit bitfields and a `static inline` helper taking a
  `short` or `int` all fold it, as do a union, a 2-byte struct field and a `score = 0` statement between the read
  and the switch: combine knows a `mov.w` result is sign-extended, so the `exts.w` needs a source that is not a
  load in the same block. An inline helper returning `short`, `({ short f = ...; f; })` and `?:` forms with
  short arms (`p != NULL ? (short)fmt->format : (short)0`; the test folds or stays) fold too.
  Why: combine records the sign-bit copies of every pseudo that is not live at entry and whose sets are all
  sign-extended (`set_nonzero_bits_and_sign_copies`), and then turns `exts.w` of it into a subreg; a volatile
  read into a `short` local (combine cannot merge the load, but still drops the extension), `(short)` of an
  `int`/`unsigned`/`unsigned short` local holding the field and `register short f __asm__("r1")` all fold.
- wma9_meta_build (08081ee0, 1131/1264 off, `src/mme-becker/near/wma9_meta_build.c`, own TU with
  `.rodata=081dcd20`, -O2 `-fno-function-cse`; "Duration" is `s_081dc930`, the alias table the unlabelled
  `d_082250fc+4`): ASF header through a `wm_cache` and `WMA_ParseAsfHeader`, the TrackCount..Channels and Protected
  tags, the content description strings through `wma9_memdup`, then the extended descriptors with the ASF type
  switch and the nine-entry alias table. The `NUM\0` value spilled at 0x5b8 and or-ed with `'4'`/`'8'` is cse's
  intermediate of `FCC("NUM4")`/`FCC("NUM8")` with `#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 |
  (s)[3])` (also `WMAA` and `BOOL`; the plain pool constants `TXT2`, `BINA`, `NUM2..8` are literals). Left: the
  original keeps `meta` spilled at 0x5b4, the literal 4 in r8 and `NUM4` in r13; ours keeps `meta` in r13. A
  `volatile` meta and declaration orders were worse.
- wma9_file_get_data (0807fde0, myWMAFileCBGetData, 4/304 off, after `wma9_parser.c`, whose `.rodata` its strings
  follow; `src/mme-becker/near/wma9_file_get_data.c`): only the "couldn't read" AoLog loads `mov r0,r7` (the read
  result) first, ours last. A local for the result (`unsigned`, `int64_t`), `int`/`unsigned` read2 return types,
  casts, `len > c->nread`, the assignment inside the test and an unprototyped AoLog did not move it, nor did an `(int)` cast on the read, a `volatile` read of nread in the test or the argument, `nread + 0` and `*&c->nread`. The arguments are in source order before sched2 (no sched1), so the original must have emitted the r7 copy first. In the RTL the precomputed value (`c->nread`, CSE'd to
  the read result) is set before the r4-r7 moves and combine folds that copy into the r7 move at the end; the
  original keeps it at the precompute spot, as if that pseudo had been tied to r7 instead.
- wav_parser_start (08079580, `src/mme-becker/near/wav_parser_start.c`, own TU with `.rodata=081dc474`): stream peek
  (+8), read (+0xc) and size (+0x1c) take and return `int64_t`; the cases go 1, 6/7, 2/0x11, 0x31 with the `%`
  rounding; `len = hdr.size; o->priv->rate = len;`. Left: before the switch the original keeps priv in r3 and copies
  it to r7 for `&fmt.format` (`mov r3,r7; add #24,r7`); regmove ties ours (`add #24,r3`). Switching on the field
  directly, a priv or format local, `register`, casts, store orders and `-fno-regmove` did not move it, nor do
  `*const` parameters, `f = &o->priv->fmt` placed later, or any single `-fno-*` flag (sched1 is not involved).
  combine folds the switch's `f + 8` into `priv + 24` at the switch, where priv dies, so regmove ties it.
- mpega_probe (0810aa00, with the `mpega_probe(s, 0)` wrapper 0810aca4; 66/352 off with `-O2 -fno-delayed-branch`):
  read returns `long long`, `n = size + 0xb44` is reused for the read result, a `fail:` label inside the
  `buf == NULL` block takes the later failures as `goto fail`, `if (tag <= 0x8000)` comes before the extension test
  and `tag = synchsafe; tag += 10;`. Left: the original has tag in r8, len in r10 and `free` in r13; ours swaps tag
  and len and loads `free` into r8, then copies it to r13 (a gcse copy; `-fno-gcse` breaks the rest). The first read
  call moves r5 (buf) last, ours r7. Reusing n for len, `off = strncmp(...)` and declaration order did not help.
- mpega_parse_id3v2 (0810b9e0, the ID3v2.3/2.4 reader called as `(t, 0)`/`(t, 1)` from `mpega_scan.c`, 54 differing
  blocks, `src/mme-becker/near/mpega_parse_id3v2.c`, own TU 0810b9e0-0810c4e0, `-O2 -fno-function-cse
  -fno-delayed-branch -fno-builtin`): `mpega_parse_id3v22.c`'s shape with 10-byte headers, encodings 2 (`2TXT`) and 3
  (`UTF8`, BOM `ef bb bf` skipped) only when `v4`, an APIC description skip (UTF-16 pairs for `2TXT`/`TXT2`),
  TCON/TRCK/TPOS, and an alias loop over `d_08227e38` whose `TXT1` values are trimmed and copied with
  `mpega_memdup` (aliases 10-12 skip a 3-byte language and the description first). v2.2's forms (block-local
  variables, `if (...) do { } while (...)`, `be`/`!be`, `k = t->count` before `strlen`) apply and fix everything
  before the alias loop. Left: the frame (68 against 72), all in the alias loop. Every `t->value[...]` is expanded as
  `(t + 0x17c) + 32`; loop.c hoists both adds and matches the memdup store's copies to them, so ours has one value
  base (slot 48). The original keeps `t + 0x17c` in slot 48 for the store after `mpega_memdup` (`add #32` in place)
  and `&t->value[0]` in r10 for the reads: its store's `+ 32` was not matched (`combine_movables` skips a register
  used outside the loop or set twice). Its k-loops also read the count base from a spilled copy (slot 52) where
  ours uses the outer loop's r10, and k and j share r8. The original has two full copies of the trim and
  `mpega_memdup` (10-12 and the rest) that crossjumping did not merge: the first copy's failure jumps to the
  second copy's inline error block (`bt fail; bra ok`, the second `bf ok` falling into it), the shape of `if (...
  == NULL) goto fail;` in the first copy and `{ fail: free(...); ...; return 0; }` in the second. Written that way
  the block structure matches but the allocation shifts (frame 60, 163 blocks, also with one `k` for counting and
  trimming); with two inline error blocks the copies merge from the trim on (one `k`: 130 blocks). A separate
  `v = mpega_memdup(...)` local and an `unsigned char *` return type change nothing.
- mpega_parse_id3v1 (0810cd20, 453/704 off, `src/mme-becker/near/mpega_parse_id3v1.c`, `-O2 -fno-function-cse -fno-delayed-branch`):
  "TAG" at 0x081f6da8, size 0x89, Name/Artist/Album/Year/Comment, the track through itoa and the genre through
  `id3_genres` (above 147 `strdup("")` with len 1 and owned 1), fourcc `TXT0`, the `mpega_tags.h` layout. Left: the
  original gives each field block its own registers and copies the base r3 to q (r9) before each trim loop. An
  inline trim function, block-local variables, a `while` loop and declaration orders did not reproduce it. The
  original's frame is 28: besides `s` (4), `p` (8) and the name base (24) it spills the len base across each
  `strlen` (16) and keeps `TXT0` in two pseudos spilled at 12 and 20 (set in the Year block, stored again in the
  Comment and Genre blocks); `k = t->count; t->len[k] = strlen(q);` (the original loads the count before the call)
  takes 612 to 575 halfwords off but gives frame 16, and t moves from r12 to r11.
- mpega_parse_frames (0810d2a0, 621/880 off, `src/mme-becker/near/mpega_parse_frames.c`, own TU with
  `.rodata=081f6dac` after mpega_parse_id3v1's "TAG", `-O2 -fno-function-cse -fno-delayed-branch`; "Duration" is
  the shared `s_081f695c`): first frame header, Xing/Info override, then TrackCount/MediaType/Fourcc/Duration/
  Bitrate/Samplerate/Channels tags (`NUM4`/`NUM8`). The slots (sr 0x90, fourcc 0x94, br 0x98, channels 0x9c, dur
  0xa0, type 0xa8) match. Left: jump.c turns ours `else if (...) 'M2AP'; else 'M2A3'` into `x = 'M2A3'; if (...)
  x += 29`, the original keeps the branches and crossjumps the stores, as if fourcc were not a register at the
  first jump pass (`*(int *)&fourcc` in the copy does that, 435/880, but moves its slot last); the original
  computes lsf with `shad` on the sign-extended byte, keeps sr and its sign in r13/r10 across both Xing divisions
  and computes `type | '4'` once from the stored `NUM\0` in r12. Ternary, switch, negated and reordered
  conditions, a struct of the locals, memcpy copies, a signed `h`, a separate rate local and other -O2 flags were
  worse.
- mpega_parser_process (0810f0c0, 715/816 off, `src/mme-becker/near/mpega_parser_process.c`, own TU, -O2; the
  find_header calls go through one register, so no `-fno-function-cse`): the reset under `m18`, the one-time
  `mpega_close_cb(o, 4, &tags->size, 8)`, property pass-through with the type 9 time minus `offset`, then per
  buffer the ID3 skip window (`cut`, `sz = data[cut] << 4` copied to `skip_buf`), the pending (`need`) and held
  header bytes (`held`, `hdr`), and the frame loop with `MmfSetMra*` type 7/8 markers. Control flow and calls
  follow the original; the registers do not. The original keeps k, i and cut in r11/r12/r13 (i spills to 0x34
  around the frame loop, where r12 holds `mpega_find_header`), CSEs the zero of i into the initial stores, and
  has a 56-byte frame; ours spills k and cut into a 60-byte frame. The signedness (`len` int, `framelen`
  unsigned) is taken from the compares. Not tried further.
- wav_parser_process (0807a3e0, `src/mme-becker/near/wav_parser_process.c`, own TU, -O2): the control flow and calls
  match (rotated element loop, held MRA resume, the per-format decode loops); about 100 instructions differ in
  registers and slots. The type 9 time is 64-bit, `t = (int64_t)(unsigned short)extra << 32 | value` as in
  wma9_parser_process (the `mov #0; or` pair), and the `int64_t t` local declared before i also gives the
  original's slot order (`&type` 0x40, i 0x44). Left: the original keeps i in r8 (CSEd with the zero inits of k
  and len), ours r9, and the literal pools land elsewhere. A `pt = &type` local, `while` with `i++` in the calls
  and moving the zero-initialized declarations were worse.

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
