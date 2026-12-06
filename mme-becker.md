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


### mmpl, ms, pathmonitor, sync


### Media framework (-O2)

- mpega_parse_id3v1 (0810cd20, 44/704 off pure C, `src/mme-becker/near/mpega_parse_id3v1.c`, `-O2 -fno-function-cse
  -fno-delayed-branch`): "TAG" at 0x081f6da8, size 0x89, Name/Artist/Album/Year/Comment, the track through itoa and
  the genre through `id3_genres` (above 147 `strdup("")` with len 1 and owned 1), fourcc `TXT0` as `FCC("TXT0")`.
  Reading `(unsigned char)p[132]` directly (no local `g`, which had `preferences: 0 4 9` and pushed Comment's
  `t+0x7bc` from `r9` to `r10`) matches Track, Comment, Genre and epilogue (lines 424-704) 100%, with exact frame
  28, `t` in `r12`, and `p` spilled at `@(8, r14)`. Comparing `(unsigned char)b[i] == ' '` in the Name, Artist and
  Comment trim loops puts `b[i]` in `r1` (local) and the hoisted `#0` in `r7` as in the original; the same cast in
  the Album loop is worse. Left: (1) Artist schedules `b = p + 34` before `t->cur[64] = 0`; swapping the statements
  (also with `i = 29` or `b` moved into the `for` init) swaps `i` and `b` between `r2` and `r3` everywhere;
  (2) `p` (`18 refs / 1271 insns`, pri 566) beats `t+0x4bc` (300) and `p+65` (246) unless `b = p + 65` is inside
  the Album loop (which shifts literal pool 1 by +4 and puts `p+65` in `r10` instead of `r13`). A separate `v` for
  `p + 65`, `b = v` copies, block-local trim pointers and `strlen(t->value[t->count])` were all worse. The
  io-media-nvidia copy (`FUN_080920a0`) is the same source and the same state.
  A sweep of 22 flags and of Album/Artist loop shapes (`b = p + 65` before the loop, `while`, value and `strlen`
  through `b`, `t->cur[64] = 0` first) found nothing below 58. The original's Album loop is the Name/Artist shape
  (hoisted `#0` in `r7`, `p + 65` copied to `r13`); our in-loop `b = p + 65` costs two insns, which is what shifts
  literal pool 1 by 4 bytes. The plain shape gives `p` a register (624 off, frame 32). With the Artist statements
  swapped (98 off), a `do { } while (0);` inserted at any line found nothing below 96.
  The store-first order (`t->cur[64] = 0; b = p + 34;`, as in the other blocks) is the original's: the char store
  has alias set 0, so sched2 cannot lift the spilled `p`'s reload above it, and ours only gets the load first from
  the source order. With it `b` (37 refs over 198 insns, allocated before `i` with 50 over 476) no longer overlaps
  the Artist zero in `r2` and takes `r2` itself; without the trim casts `i` gets `r2` but `b` lands in `r1`
  (`unsigned char *b`: `r7`, 76 off). In `.lreg`/`.greg`, the Album copy of `p + 65` (gcse's copy of `b`, 3 refs
  over 122 insns in the plain shape) loses to `p`; it needs 4 weighted refs, which the in-loop `b = p + 65` gives
  through a depth-2 use. Also ruled out: an inline trim helper (`p` gets a register), `p[K + i]` and `(p + K)[i]`
  loops, `unsigned char *` for `p` and/or `b`, `void` prototypes for `memcpy`/`itoa` (58, 60), separate `i`/`b`
  per loop in every 2- and 4-way split, `do { } while (0)` around one to three statements of the plain-Album
  draft (108 best), the Album loop shapes (`(p + 65)[i]`, `p[65 + i]`, `b` in the test or the `for` init) with
  and without the Artist swap, and `b` pinned to `r3` with `register ... __asm__` (557).
  The Album order the original needs is `t+0x19c` (r10, 5 refs/144, pri 694), `t+0x32c` (r11, 5/156, 641), the
  `p + 65` copy (r13), then `p` (566): the copy needs 4 refs over 125-141 insns or 5 over 156-177, where the plain
  copy has 3/122 and the in-loop one 5/125 (the loop `b = copy` counts 2). Refs are weighted by the loop notes
  around each insn after sched1, so code inside `do { } while (0)` counts double: in the plain-Album draft, wrapping
  its `for` gives the
  copy 4/122 (655) but changes the loop (the `s_album` load moves into the pre-check, the `#0` lands in r1), and
  wrapping the Year fourcc/value too (`t+0x19c` 833, `t+0x32c` 769) gets the Album registers right at 298. Best:
  44, the near draft with `do { } while (0)` around Artist's `b = p + 34; t->cur[64] = 0;` (the Artist block then
  matches) and around everything from the Album fourcc store to `return 1`; only the in-loop `b` reload and the
  pool shift are left. In that wrapping the plain Album copy (5/122, 819; 983 with the wrap from `b = p + 65`) loses
  r13 to the Album/Year `t+0x4bc` (10/292, 1027). Also worse: block-local `_b`/`_i` trim macros (166 at best, 580 for
  all three), an inline add-tag helper for the strdup..count++ tail (425 for Year only, 673 for all), `&p[65]`
  (same RTL), and Album trims as `do`/`while` with an explicit first test, `goto` loops, `b = p + 65` in the
  condition, increment or after the store (58-82).
  The two leftovers trace to one thing: the original holds the Album `p + 65` copy in `r13` (the `mov r3,r13` at
  0x0810cf0a) and reads `t->value[count]` through that same register, so the copy is live from the trim loop to
  the Album fourcc store. In the `.mach` the fourcc store reads `(reg/v:SI 13 r13)`; giving the copy its own
  pseudo instead makes that store read the in-loop `b`'s register, which global alloc puts in `r8`, and the
  `t+0x4bc` pseudo then also lands in `r8` (conflict), shifting the whole Album block (`t->value[count] = b;` /
  `strlen(b)` with `b = p + 65` in the loop: 279; `b = v;` with `v = p + 65` hoisted: 300; a separate `v` for the
  copy with the in-loop `b`: 57, `v` in `r13` but the fourcc store through `b` in `r9`). `strlen(t->value[count])`
  and block-local trim pointers were worse. The `#0` of the Album trim wanting `r7` and the Artist scheduling the
  same way are the same register-pressure story: the original's `r13` copy frees the registers the trim's `#0` and
  the Artist's reload need.
  Further sweeps (hoisted `b = p + 65` before the loop, `b = p + 65` both before and in the loop, separate `c`/`bb`
  variables, `goto`-based loops, `do`/`while` with the decrement in the condition, `for`-init assignments, direct
  `(p + 65)[i]` access, `register char *rb asm ("r13")`, empty `__asm__` with `"r"(p)`/`"r"(s)` constraints, dummy
  `i = i`/`b = b`/`p = p`/`tag[0] = tag[0]`/`if (0) return 0`/`goto`/labels/empty statements/typedefs/enums/structs/
  unions/arrays/pointers/function-pointers before and after the loop) all landed at 44 or worse. The 44/704 state
  with the two `do { } while (0)` wraps is the best found.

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
