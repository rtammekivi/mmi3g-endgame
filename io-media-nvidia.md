# io-media-nvidia

Working notes for the io-media-nvidia whole link (`PLAN.md`): build facts and the functions tried and left in asm.
The procedure and the general source shapes are in `WHOLE-BINARY.md`.

The drafts in `park/` hold the best variant of a greedy sweep (`*const` per pointer parameter, `__builtin_expect`
per test, `NV_FAILED` for `< 0` tests, `int` for `void` callees, `long` per `int` field, 16 `-f` flags, repeated
while the count drops), so a draft's cflags may carry a `-fno-*` that only lowered its count. An
`__asm__ ("" : "+r" (x));` line in a draft is a laundering-sweep result too; the m4 sweep left these counts, newer
than the entries below: `nv_ts_open.cc` 83, `nv_rm_mmap.cc` 95, `nv_file_stream.cc` 98/102,
`nv_h264_cabac_coef.cc` 71, `mp4_track_add_udta.cc` 76, `nvma_ring_wait.cc` 39,
`nv_h264_mb_nbr_frame.cc` 90, `nv_h264_nbr_a.cc` 120, `nv_h264_nbr_b.cc` 139, `nv_ats_error.cc` 123. A swap and
flag sweep after it moved none of the first four. h4 ran the greedy laundering sweep (to convergence) and a
`volatile`-parameter sweep over the high-range drafts, then laundering of each parameter at entry and a round
that drops one added asm line or adds/drops one `__builtin_expect` (both alternated with the greedy sweep):
`nv_ps_stream_mpeg1_header.cc` 165, `nv_h264_cabac_cbf_cac.cc` 152,
`nv_fs_file_seek.cc` 143, `nvrm_control.cc` 258/183, `nv_nav_spu.cc` 109, `nvma_subpic_upload.cc` 100,
`nv_h264_cabac_cbf_luma.cc` 187, `nv_h264_mb_motion.cc` 167, `nv_ts_packet_parse.cc` 232, `nv_h264_nbr_c.cc` 348,
`nv_netdir_enum.cc` 373, `nv_ps_src_put.cc` 385, `nv_mpa_src_probe.cc` 400, `nv_h264dec_pool_alloc.cc` 413,
`nv_dir_next_entry.cc` 422, `nv_sprm_proxy_gprm_set.cc` 518, `nv_gdc_frame_i16.cc` 572,
`nv_mpeg_ps_parser_process.cc` 1127, `nv_ts_parser_pmt.cc` 1482, `nv_mpeg_ps_parser_seek_time.cc` 1529,
`nv_h264_dblk_bs.cc` 1682, `nv_h264_dblk_filter_mbaff.cc` 2214 (a `volatile` parameter), and 1-10 fewer in
nineteen others; a swap sweep in between (no call statement moved) took `nv_mpeg_ps_parser_process.cc` from 1148 and
`nv_gdc_frame_i16.cc` from 586. A
`"+m"` laundering forces the variable into a frame slot: `nv_nav_spu.cc` 109 has an 8-byte frame where the original
has 4 (`n` spilled, `e` in a register; with only `n` laundered it is 122). The store-across-call audit flags most of these drafts, but nearly all flagged tokens are stack-slot offsets shifted by a different frame
layout, not stores on the other side of a call.
b33 ran a greedy source-mutation sweep (`out/wip/unpark-iom-b33/mut.py`: `if`/`else` and early-return arm swaps
with the expect inverted, loops tested at the bottom behind `goto`, an asm use of each local after each statement,
adjacent non-call statement swaps, declarations hoisted to the top, expects added or dropped, asm lines dropped;
three rounds) over the 19 drafts under 40. Besides matching `nv_dev_fwd13.cc` it moved `nvdec_base2_close.cc` 14
to 9, `nv_sei_mcts.cc` 32 to 30 and `nv_navctx_ifo_load.cc` 62 to 60 (asm uses, now in the drafts); the other
sixteen stay at their counts below.
m8 rescored the 41-150 slice over every `R` range (`out/wip/unpark-iom-m8/score.py`: `nv_bits_get.cc` is 96, not 44,
`nv_ats_locate.cc` 339, `nvma_tv_mode_fit.cc` 142; the others within a few) and ran the b33 sweep over it with
per-field `int`/`long`/`unsigned` swaps, `"=z"` dummies and `else v = init` arms added (three rounds). Besides
matching two, the drafts now hold: `nvma_open.cc` 18, `nv_spu_render_ent.cc` 40, `nv_ts_open.cc` 56,
`nv_rm_map_region.cc` 63, `dsp_ti_read.cc` 45, `nvma_vip_capture.cc` 74, `nv_sprm_proxy_exec.cc` 75,
`nv_h264p_luma_nbr.cc` 92, `nv_ts_restart.cc` 99, `nv_spu_pes_header.cc` 112, `nvma_dma_download.cc` 118,
`nvti_atapi_wakeup.cc` 129, `nvma_tv_mode_fit.cc` 133, and 1-9 fewer in thirty-eight others.

b34 extended that sweep (`out/wip/unpark-iom-b34/mut2.py`: `int`/`long`/`unsigned` per struct field, a `"=z"`
dummy before and after each statement, a `"=r"` dummy before each local's store, r8-r14 pins per constant
after the last call before its first use, an operand copy into a local before nested tests, two tests with one
body merged with `||`, `case N: default:`, an initialiser moved into an `else`, dropped or added `-fno-*` flags),
scored every `R` range of the `.bodies` entry (no cold block was unscored; `nv_navctx_ifo_load.cc` is 22 per
copy over its ranges, `nv_h264p_mbpart.cc` 14), and ran it greedily and
as a beam (three variants per round, deduplicated by their asm). It matched nothing; `nv_sei_mcts.cc` went 30
to 20 (an r13-pinned zero for `bits` and `i`), `nv_dvd_vinfo.cc` 23 to 19, `nv_navctx_ifo_load.cc` 44 to 42 (both copies),
`nv_vp1_dxva2_end.cc` 25 to 24 (`"=z"`/`"=r"` dummies) and `nv_dmx_idx_merge.cc` 36 to 35 (now in the drafts).
b35 worked the eight closest by hand. `nv_vp1_dxva2_open.cc` went 9 to 2 (pinned vptr calls and an r0 tie, below).
`__attribute__((nothrow))` on each callee and on all of them changes nothing in the seven drafts without a
cleanup and makes `conn_cache_get.cc` worse (139-269). b34's sweep rerun on the new vp1 draft found nothing.
b36 matched `cbuffers_heap_get.cc` and took `nv_pgci_pgc_offset.cc` to 6; vp1 open, PS stream audio, qwords, VIP next
and the base2 close stay (notes per entry).
b38 matched `nv_fifo_open.cc` (failure tests merged into one expected-false `||`, C-BYTE-MATCH.md) and took
`nvdec_base2_close.cc` to 3 the same way. Every combination of none/0/1 `__builtin_expect` per `if` (one test at
a time where a draft has more than six; `out/wip/unpark-iom-b38/expsweep.py`) moved none of `nv_asf_parser_qwords.cc`
(10), `nv_gr_init.cc` (21), `nv_vp1_dxva2_end.cc` (23), `nv_h264_reflist_reorder_list.cc` (25),
`nv_pgci_pgc_offset.cc` (6), `nv_ps_stream_audio.cc` (5), `nvma_vip_next.cc` (9), `nv_dmx_idx_merge.cc` (35),
`nv_vp1_dxva2_open.cc` (2) or `conn_cache_get.cc` (5).

h6 rescored the high-range drafts over the original's whole span (function start to the last `.bodies` range
before the next function): eleven objects are shorter than the original's code, so objmatch never scored its tail
(`nv_h264_dblk_filter_mbaff.cc` by 208 bytes, `nvma_surface_blit.cc` 76, `nv_h264_dblk_frame.cc` 60,
`nvma_dma_upload.cc` 46 and 257 to 280, `nv_spu_colcon.cc` 44, `nv_mc_chroma.cc` 30, `nv_h264p_residual_block.cc`
28, `nv_cmdq_open.cc` 16, `nv_h264_implicit_wp.cc` 12, `nv_sprm_proxy_gprm_set.cc` 10, `nv_render_mgr_output.cc`
10). It then ran b33's sweep plus struct-field and local type swaps (int/long/unsigned/`char *`, char and short
signedness), a `"=z"` dummy after each statement and before each return, `else v = K` for an initialiser, a
`__typeof__` copy of one operand in one arm, `||`/`&&` merges and splits and `case N: default:` merges
(`out/wip/unpark-iom-h6/mut2.py`), greedy and then with plateau steps (equal or up to 4 worse, a new object each
step), over the 30 closest drafts, then dropped each extra `-f` flag. New counts (whole span; the drafts carry the
results): `nv_vplay_span.cc` 44, `nv_h264_cabac_cbf_cac.cc` 116, `nv_h264p_slice_data.cc` 118,
`nvti_atapi_command.cc` 127, `nv_sei_film_grain_get.cc` 136, `nv_dir_first_entry.cc` 137, `nv_sprm_proxy_link.cc`
144, `nv_h264_dpb_store.cc` 149, `nv_spu_set_rect.cc` 151, `nv_cmdq_open.cc` 169, `nv_error_log.cc` 172,
`nv_h264_cabac_cbf_luma.cc` 177 (without `-fno-force-mem`), `nvrm_control.cc` 243/165, `nv_nav_spu.cc` 90,
`nvma_subpic_upload.cc` 97, `nvma_rgb_surf_io.cc` 64/62, `nv_dev_fwd3.cc` 131 (without `-fno-strict-aliasing`),
and 1-3 fewer in four others. `nv_mpa_src_start.cc`, `nv_ts_put_audio.cc` (2), `nv_ps_stream_parse.cc` (18),
`nv_ps_stream_mpeg1_header.cc`, `nv_h264_mb_motion.cc`, `nv_ustr_lookup_vec.cc`, `nv_src_g_seek.cc`,
`nv_mpa_hdr_parse.cc` and `nv_dmx_src_process.cc` did not move. Most gains are `"=z"` dummies, asm uses and arm
swaps; of the new shapes only `nv_cmdq_open.cc`'s took any (a `__typeof__` copy of `n` in the scope ctor's arm, 201
to 195, and `long x100`, 171 to 169), and no `else` initialiser, `||` merge or `case` merge lowered a count.

h7 matched `nv_mpa_src_start.cc` by hand (store order and per-store cast types; see its entry), then extended h6's
sweep (`out/wip/unpark-iom-h7/mut3.py`: `nothrow` per called prototype, `volatile` toggled per struct field, an
r8-r14 hard-register copy per pointer parameter, an r0-r14 pinned register per `x = K;` constant) and ran it with
plateau steps over the 30 closest drafts, then again over the 13 closest. New counts (in the drafts):
`nv_h264_dpb_store.cc` 119 (a `volatile` `count` and pinned `ref_t` constants), `nv_h264_mb_motion.cc` 157,
`nvti_atapi_command.cc` 120, `nv_sei_film_grain_get.cc` 135; `nv_ts_put_audio.cc` (2), `nv_ps_stream_parse.cc`
(18), `nv_vplay_span.cc` (44) and the rest did not move.

m9 ran m8's sweep over the 41-150 slice with plateau steps (equal or up to 4 worse, a new object each step; scripts
in `out/wip/unpark-iom-m9/`: `mut9.py`, `sw9.py`) and new mutations: `__attribute__((nothrow))`/`throw()` per
callee and function-pointer member and on all at once, a hard-register copy of a pointer before one field access,
a hard-register declaration of each asm-used local, a hard-register constant after each call or right before its
statement, a member offset as a hard-register `(int)&((T *)0)->f` before one access, and `((int *)&x)[1]` for
`x >> 32`; then it dropped each extra `-f` flag once more. Besides matching two, the drafts now hold:
`mp4_stream_info.cc` 20, `nv_udf_vds.cc` 33 (without `-fno-strict-aliasing`),
`nv_spu_render_ent.cc` 34, `nv_dev_fwd27.cc` 36, `nv_dev_fwd29.cc` 40, `dsp_ti_read.cc` 42, `nv_ipc_switch_source.cc`
57, `nv_rm_map_region.cc` 57, `nvma_vmix_hw_init.cc` 61, `nv_sprm_proxy_exec.cc` 62, `nv_mpa_src_speed.cc` 74,
`nv_path_info.cc` 79, `nv_udf_open.cc` 79, `nv_dvd_vinfo.cc` 91, `nv_ts_restart.cc` 97 (without `-fno-regmove`),
`nv_spu_pes_header.cc` 98, and 1-17 fewer in twenty others. `throw()` on every callee took `nv_dev_fwd27.cc` from
59; the other large gains are the hard-register shapes. `nvma_open.cc` 17, `nvma_ring_term.cc` 23, `nv_ps_parser.cc` 34, `nvma_rm_sync.c` 37
and `nv_ats_speed.cc` 41 did not move (twelve rounds; their entries below).

h8 replayed regrename's picks (`out/wip/unpark-iom-h8/rnpsp.py`) and matched `nv_ps_stream_parse.cc` and
`nv_ps_stream_mpeg1_header.cc` with rotated `while` loops (C-BYTE-MATCH.md). Its sweep
(`out/wip/unpark-iom-h8/sweep4.py`, mut4.py: h7's mutations plus `storety.py`, a cast type per store and swaps of
adjacent stores to one base in runs of three or more) walked the 30 closest drafts for 60 steps with plateau
moves up to 4 above the best, never revisiting an object and backing off to kept states. New counts (in the
drafts): `nv_mpa_src_process.cc` 126, `nvma_rgb_surf_io.cc` 117,
`nv_src_g_seek.cc` 182, `nv_ps_stream_parse_direct.cc` 164, `nv_cmdq_open.cc` 164, `nv_h264_implicit_wp.cc`
142, `nv_fs_file_seek.cc` 138, `nvti_atapi_command.cc` 119; the other twenty did not move.
An exhaustive store sweep after it (`stfull.py`: every order within same-base groups times every per-store cast
type, for runs of three to five stores, up to 3000 variants a run) moved seventeen drafts (plain locals took
`volatile` casts too): `nv_h264_dblk_frame.cc` 667, `nv_mc_chroma.cc` 824, `nv_ps_stream_parse_buffered.cc` 486,
`nv_h264_dblk_filter_mbaff.cc` 2283, `nv_ts_parser_input.cc` 555, `nv_ipc_layer_acquire.cc` 414,
`nv_cdda_configure.cc` 241, `nvma_surface_blit.cc` 328, and 1-9 fewer in nine others.
h9 matched `nv_ts_put_audio.cc` (an r11 pin held over the assert call, C-BYTE-MATCH.md) and built a regrename
replay over any draft (`out/wip/unpark-iom-h9/rno.py SRC FN`): it reads the `.26.flow2` RTL and the `.28.rnreg`
chains, replays the picks (it reproduces the draft's own picks exactly for single-function files), takes the
original's register per chain through the `-dp` insn uids and classifies each differing chain as busy (the
original's register is live there in ours: a pre-rename difference), tick (free but older-ticked in ours: an
order or earlier-pick difference) or not renamed. `--orders` tries every single-block move, `--skip` every
dropped chain, `--vb N,M` prints candidates and ticks per chain. On the slice nearly every first differing chain
is a pre-rename (local-alloc or reload) difference, not a block order: no single-block move takes more than 4 of
39 differing chains off `nv_mpa_src_process.cc` or 23 of 51 off `nv_h264p_slice_data.cc`.

m10 audited the slice's drafts for sweep results that change what the code does: a pin sharing a register with a
live pinned local (`mp4_stream_info.cc` returned `out` through `err`'s r7, `nv_dvd_vinfo.cc` stored through a
constant in `v`'s r5, `nvma_ring_wait.cc` clobbered `put`), an initialiser moved into an `else` after a test that
reads it (`dsp_ti_read.cc`'s `remain`), and an early statement-order sweep that moved calls
(`nv_spu_pes_header.cc` read its start code bytes out of order, `nvma_dma_download.cc` pushed three words reversed,
`nv_h264_ctx_set_pic.cc` released a cleared pointer, `nv_h264_reflist_b_field.cc`, `nv_ps_stream_flush.cc` and
`nvma_tv_mode_fit.cc` called in another order). The drafts now hold the honest code: `mp4_stream_info.cc` 39,
`nv_dvd_vinfo.cc` 28/99, `nvma_ring_wait.cc` 39, `dsp_ti_read.cc` 34/53, `nv_spu_pes_header.cc` 125,
`nvma_dma_download.cc` 151, `nv_h264_ctx_set_pic.cc` 93, `nv_h264_reflist_b_field.cc` 94 (the firmware's first
`fields` call takes the 0x308 list), `nv_ps_stream_flush.cc` 77, `nvma_tv_mode_fit.cc` 135. `nv_dev_fwd27.cc`'s
36 and `nv_dev_fwd29.cc`'s 40 had a callee made nothrow where the original stores a call-site index before the
call (honest forms 59 and 70).
m10's sweep (`out/wip/unpark-iom-m10/`: `mut10.py`, `sw10.py`) adds a packed enum per byte-field store (C;
`-fshort-enums` in C++; `bool` is 4 bytes in this compiler, so no `_Bool` casts), a pointer view per local
array or struct store and the reverse, a drop pass over every asm line, pin and `volatile` (singly and in pairs),
and an `if` arm moved behind a label after the function's `return` (`goto`); it rejects a pin to a register
another pinned local holds. Two plateau runs over the 42 closest drafts moved `nv_ps_parser.cc` 34 to 33,
`nv_seg_range.cc` 45 to 40, `mp4_stream_info.cc` 39 to 27, `nv_spu_render_ent.cc` 34 to 33 (packed enum on the
`used` store) and `dsp_ti_read.cc` to 34/44.
m11 (`out/wip/unpark-iom-m11/`: `mut11.py`, `sw11.py`) adds merged-`||` failure tests, loop rotation and
unrotation, `||` splits and `else if` swaps to m10's sweep; over the 40 closest drafts it found nothing. Hand
rewrites from the regrename dump moved `nv_seg_range.cc` 40 to 19, `nv_ats_speed.cc` 41 to 9, `nv_dev_fwd27.cc`
59 to 26, `nv_dev_fwd29.cc` 70 to 34 and `nv_spu_render_ent.cc` 33 to 32, all without nothrow or shared pins.
`nv_ps_parser.cc`'s 33 had pins computing `c + c` in r1; the honest draft is 34. `nvma_open.cc` 17 (the heads arm
after the copy keeps allocation only as `goto alloc` and reschedules the copy, 65; moved arms 118-120),
`nvma_ring_term.cc` 23 (goto, expect and next forms 99), `mp4_stream_info.cc` 27 (case orders 50-84),
`nv_gdc_mem.cc` 29 (a `size` local for the zero stores 32-38; the original keeps size 0 in r10 through cse),
`nvma_rm_sync.cc` 37 (the original holds `d` in r10 and 2 in r8 and rematerialises 1; cse follow-jumps keeps 1 in
ours) and `nv_crc_init.cc` 38 (the original copies the mask r9 to r8 and loads 0xff into r9; local mask forms
47-50) did not move.

b39 replayed regrename exactly (`out/wip/unpark-iom-b39/rnsim.py` over the `-da` `.flow2` RTL, C-BYTE-MATCH.md)
and matched `nv_asf_parser_qwords.cc` and `nvdec_base2_data.cc` (was `nvdec_base2_close.cc`): in both, a copy
that cprop later deletes took a rename tick the original never made. Of the rest, VP1 open, PS stream audio,
decode_c alloc and GR init differ in rename picks, and no single or double block move fits them;
the others differ in schedule or layout, which the replay doesn't model. A sweep toggling each callee's and virtual's return type between
`int` and `void` moved none of the eleven left (notes per entry).
m12 ran b39's `diag.sh` over the fifteen closest drafts of the 41-150 slice (scripts in
`out/wip/unpark-iom-m12/`). Only `nv_ats_speed.cc` (matched) and `nvma_ring_term.cc` (23 to 17) were pure
rename-order cases; `nv_seg_range.cc`'s and `nv_crc_init.cc`'s first differences are greg, and for
`nvma_open.cc`, `mp4_stream_info.cc`, `nv_gdc_mem.cc`, `nv_spu_render_ent.cc`, `nv_ps_parser.cc` and
`nvma_rm_sync.c` no single block move, drop, force or injected tick fits the picks; `nv_dev_fwd27.cc`,
`nv_dev_fwd29.cc`, `nv_udf_vds.cc`, `dsp_ti_read.cc` and `nv_h264_cavlc_vlc.cc` (since matched) already have every pick right, so
what is left there is allocation and schedule. The `void` audit over the slice's unused `int` results (each callee
and all at once) moved `nvma_dma_download.cc` 151 to 142 and `nv_h264_ctx_set_pic.cc` 93 to 91, both callees
`void` in their matched sources; `void` for `nvma_ring_reserve` (matched as `void`) is 64 in the ring term draft,
which keeps `int`. The one always-inline helper (`nv_ps_demux_open.cc`'s `Init`) written out in the caller is
194 against 122.
m13 counted the rounds per entry of the 41-150 slice from the sweep job lists in `out/wip/unpark-iom-m*/`: m3, m5,
m6 (a flag sweep), m8 and m9 scored every draft of the slice, m10 and m11 the 40-42 closest, m12 fifteen. Every
entry still parked had 5 or more, so all of them are now hard-parked and the slice has no regular entries left.
hp10 (`out/wip/unpark-hp10/mut10.py`) swept signedness per type (`int`/`unsigned`, `char`/`unsigned char`), an enum
per `int` field (own alias set), commutative operand swaps, swapped declarators (`a = x, b = y`), loop counters
hoisted to the function top and single `-f` flags over `nvma_open.cc` (17), `nvma_ring_term.cc` (17),
`nv_dev_fwd27.cc` (26), `mp4_stream_info.cc` (27), `nv_gdc_mem.cc` (29), `nv_spu_render_ent.cc` (32),
`nv_udf_vds.cc` (33), `nv_dev_fwd29.cc` (34) and `nvma_rm_sync.c` (37), greedy and with plateau steps: none moved.

h11 matched `nv_dir_first_entry.cc` and `nv_dir_next_entry.cc` (a loop shape, C-BYTE-MATCH.md). The scorers'
span ends at the last `.bodies` range, and `.bodies` leaves out SjLj landing pads and dispatch code placed after
a function's literal pool: `GetFirstEntry`'s "420 extra bytes" were those (0x822e8bc-0x822ea60, unlisted in the
original), not extra code of ours. Compare the whole gap to the next function before chasing a size difference.
h12 counted rounds per entry of the high-range slice from the h-round job lists in `out/wip/unpark-iom-h*/`: h2
(`targets.txt`) and h4 (the intro above) swept every draft, h6, h7, h8 and h10 the 30-41 closest, plus the rounds
named in the entries and in the h1, h3 and h5 commits; 58 entries had 3 or more and are now hard-parked. Of the
other thirteen, five more are hard-parked after h12's tries; `unc_path_resolve.cc`, `nv_ps_demux_ctor.cc`,
`nv_netdir_enum.cc`, `nv_h264dec_pool_alloc.cc`, `nv_video_ipc_thread_ctor.cc`, `nv_h264_nbr_abc.cc`,
`nv_ts_parser_eit.cc` and `nv_asf_src_read.cc` (h2, h4 and h12's asm-line drop check only) are left for a regular
round. Several drafts are shorter or longer than the original's whole span, so h12 scored with an alignment-robust
instruction diff (`out/wip/unpark-iom-h12/ld.py SRC FN [-n] [-s]`, difflib over the whole gap) next to `sc.py`.

hp6 matched `nv_seg_range.cc` and `nv_crc_init.cc` (greg order from block frequency and from hoisted invariants,
C-BYTE-MATCH.md). Its sweep (`out/wip/unpark-hp6/lev.py SRC FN OUT`: `__builtin_expect` 0/1 on each whole test and
on each operand of a top-level `||`/`&&`, and `int`/`long` per field, parameter and local, greedy) moved none of
`nvma_open.cc`, `nvma_ring_term.cc`, `mp4_stream_info.cc`, `nv_spu_render_ent.cc`, `nv_udf_vds.cc`,
`nv_dev_fwd29.cc`, `nv_ps_parser.cc`, `nvma_rm_sync.c`, `nv_dev_fwd27.cc`, `nv_vplay_find.cc` or `nv_gdc_mem.cc`.
hp33 matched `nv_bbits_get.cc` (a hand loop fix, then `"+r"` launders as greg bumps, C-BYTE-MATCH.md). hp24's
greedy launder sweep (`out/wip/unpark-hp33/lsweep.py`) and every pair of single launders (`lpair.py`) moved none of
`nvma_open.cc`, `nvma_ring_term.cc`, `nv_gdc_mem.cc`, `mp4_stream_info.cc`, `nvma_rm_sync.c`,
`nv_spu_render_ent.cc`, `nv_udf_vds.cc`, `nv_vplay_find.cc`, `nv_dev_fwd27.cc` or `nv_dev_fwd29.cc`. The masked
twin search (`MASKREG=1 TH=0.5`) ranks no matched function above 0.52 for any of them except the forwarders' own
family (`nv_dev_fwd29.cc`: `FUN_0818abc0` 0.93, asm, whose main block is the same code; `nv_dev_fwd27.cc`: the
known `nv_dev_fwd33.cc` 0.89) and `nv_gdc_mem.cc`'s known `nv_vp1_get.cc` (0.83).

## Code shared with other binaries

- `NvSpy` (efs-system `/usr/sbin`, QNX GCC 3.3.5, unstripped) has the NVIDIA common code byte for byte: about 640
  functions here (CNvSocket, CNvThreadingQnx, CNvFile*, CNvDirectory, CNvNetFile, CNvUnicode, CNvSpecialFolders,
  CNvTrace) have the same code (registers and all) as its `.symtab` functions, which gives their mangled names
  (argument types) and sizes. No source: the 52 of them still in asm here are parked.
- mme-becker: the MPEG audio parser (`mpa_*.c`, `stream_reader_next_buffer.c`) only; the ID3v1 parser is parked in
  both. No other leftover shares a body or literal-pool strings with it.
- Strings only, no rebuilt sources: `GPIOSet` and `devg-NVMiniRM` (minirm client, GPIOSet also the
  `gt_minirm`/`gt_minirm_a` constructors), `libned.so` and `devg-nv.so` (`CNvWorkerThread`), libmmedia and the
  parser DLLs (`MmSetInputPosition`).

## Link

- Old layout, ld 2.15 `-z now -z nocombreloc`, ifs-root usemsg form (`qnx_info.py --pack --usemsg`), the GOT's
  jump-slot words poked from `src/io-media-nvidia/leftovers.txt`.
- Runtime: QNX's `crt1` (old SDK, no `.note`), `crti`, `crtn` with `SHARED=1`, and GCC 3.3.5's own `crtbegin.o` and
  `crtend.o`, built by `$GCC_3_3_QNX` (`$GCC_3_3_QNX/gcc/crtbegin.o`, the same code as the 6.3.2 SDK's): `frame_dummy` and
  `__do_global_dtors_aux` in `.text`, `__dso_handle` and `p.0` at the start of `.data`, `__FRAME_END__` as the
  only `.eh_frame` word.
- Link line: `crti crt1 crtbegin A libasound B libsocket B2 libaoi libmmedia C libstdc++ libm D libc E crtend crtn`.
  D is libgcc: `__set_fpscr` (0x8294fa0, lib1funcs.asm), `__lshrdi3`, `__ashldi3`, `__floatdisf` and the SjLj unwinder from
  `$GCC_3_3_QNX_SRC` (`-libgcc` in the cobjects line, shim headers in `src/io-media-nvidia/libgcc`). E is QNX libc's
  static slog (0x8295c20, `$QNX_SLOG/slog.c`, `-nopad`: `/dev/slog` ends `.rodata` unpadded). The `.dynstr` blocks only bound the other splits; the unit boundaries
  are guesses inside them: A/B in (0x804a314, 0x804b654), now 0x804a978; B/B2 in (0x808cc78, 0x80924e0], now
  0x808cda0; B2/C in (0x80924e0, 0x80f615c], now 0x80f5d20. Move them to real object starts when the C there is
  known. All data stays in B.
- Link-time libraries: all from the firmware. Its libasound is newer than the one the binary was linked against:
  it defines libgcc helpers that libc also has and references `strcat` and `__movstr_i4_odd`, which would move
  them into the libasound block of `.dynstr`. `soshdr.py --undefine-from libc.so.2 --drop strcat,__movstr_i4_odd`
  gives its stub the old library's symbols.

## C objects

- `layout/io-media-nvidia.cobjects`, one object per source at its `.text` address; flags from the `asmtree-cflags:`
  comment on top of `-m4 -ml -O2 -fno-delayed-branch`, compiler `$GCC_3_3_5` unless `-gcc=2.95`/`-gcc=3.4`. Flags
  in the cobjects line replace the comment's (`.section=` words don't), so a lone `-linkonce=` goes in the comment. Strings
  and data still in asm are reached through `__asm__("s_<address>")`/`__asm__("d_<address>")` names or absolute
  addresses; calls into asm through `__asm__("FUN_<address>")`.
- Data at an export's address (`layout/io-media-nvidia.link`) goes by the export name, also in `asmtree-syms:`
  for `first.sh`; `linkasm.py` drops `d_<address>` names there, and the link fails with an undefined reference.
- The C++ from the NEDL unit (~0x8096720) on is QNX's shipped GCC 3.3.5 (`-gcc=q3.3 -O2 -fomit-frame-pointer
  -frename-registers`). `-gcc=q3.3` is `$GCC_3_3_QNX`, which gives the shipped `cc1`'s code for every unit (WHOLE-BINARY.md);
  `.cc` goes in as C++ (QNX's
  front end orders evaluation differently from stock 3.3.5 C++ and from C); the earlier objects are C on its `cc1`.
  The stock 3.3.5 schedules the static-guard load after `sts.l pr`. `qcc`'s 3.3.5 SH configs add only `-m4 -ml
  -fno-delayed-branch` and defines.
- SjLj C++ compiles to the right shape under `-gcc=q3.3`, and its `.gcc_except_table` LSDA is byte-identical; the
  cobjects line places it with `ADDR FILE.cc .gcc_except_table=<LSDA address>` (the literal stored next to
  `__gxx_personality_sj0`). `first.sh`/`match.py` don't link that section, so they show the LSDA literal as junk
  (the only `*` lines); check the LSDA by comparing the object's `.gcc_except_table` bytes with the firmware (data
  file offset = addr - 0x082c41e4 + 0x2831e2). asmtree-syms needs `__gxx_personality_sj0=0x08045c24` and the
  `_Unwind_SjLj_*` exports.
  LSDA order follows text order only loosely, so the `@SOCKET`/`@LIBS*` markers in `layout/io-media-nvidia.link` sit at
  the section start for `.gcc_except_table`; a marker past an object's LSDA leaves the asm data uncut and the
  image grows by the LSDA size. An object whose last LSDA ends unaligned needs `-nopad`, or gas pads
  `.gcc_except_table` over the next LSDA's first byte. `-nopad` pads kept linkonce sections to 32 bytes only in
  `-gcc=q3.3` objects; stock `-O0` linkonce functions are packed (`cplayer_list.cc`).
- SjLj at `-O0` (`FUN_08059164`, `FUN_0805d66c`, stock 3.3.5 `-O0 -fomit-frame-pointer`) matches without register
  trouble; the work is getting the call-site stores (`mov #N` to the function context) right. They come only before
  calls that may throw, so a call with no store in front is nothrow. g++ 3.3 makes libc functions nothrow by name
  (`cp/cfns.gperf`) only when declared `extern "C"` the way the SDK does (`extern "C" { namespace std { ... } }`
  plus `using std::x;`); redeclaring memset/strcpy at global scope loses it, and a hand declaration needs `throw()`. `printf` stays
  throwing even with `throw()`; only the `namespace std` form makes it nothrow (`discplayer_play_impl.cc`).
  `FUN_0804f7ec` (`nv_failed`) is nothrow, `FUN_0804f7d4` is not. `__get_errno_ptr` needs `__attribute__((__const__))`.
  Destructible locals (`nv_sync`, `nv_uni`) bind their ctor/dtor with `.set _ZN..C1E.., FUN_...`; each object's scope
  and every `return` inside it must match the original, and plain returns give the dtor/store/jump-to-Unregister
  epilogue. The landing pad disassembles as a `.long` block in the asm.
  A constructor of classes with only pure or inline virtuals emits their vtables, which clashes with the `.set`
  aliases; `#pragma interface` at the top of the file keeps them (and the inline dtors) out (`nv_i2c_ctor.cc`).
  Message structs zeroed as `long long` pairs in the original are `memset` (`__builtin_memset`), not `long long` stores.
  Alias vtables and ctors/dtors to asm names with `__asm__("_ZTV6nv_obj = d_082a5ec8")`, and declare a non-inline
  virtual first so the vtable isn't emitted. Code that only matches as real member functions exports its `FUN_` name
  with `extern "C" void f() __attribute__((alias("_ZN13nv_rect_stateC1Ev")))` (`nv_rect_state_init.cc`, where q3.3
  emits the C2 ctor copy before C1).
- Plain `-O0` functions (no SjLj, `nvaudio_track_copy.cc`): `bt near; bra far`, a conditional branch onto a nearby `bra`
  and `mov.w; braf` are far branches, not source structure. A store reloaded through the same address register is
  an assignment inside the condition (`if ((p = f()) == 0)`). Shifts of immediates left unfolded (`mov #85,r1; ...
  shld`) index a string literal, `FOURCC("UTF8")` with `s[0] << 24 | ...`: `expand_expr` folds the `ARRAY_REF`,
  `fold` does not. `mov r0,r1; mov.l @r1,rN` after `__get_errno_ptr` is its `__const__` attribute.
- `-linkonce=<a,b>` keeps only the listed `.gnu.linkonce` sections (`tools/drop_linkonce.py`, as in mme-becker);
  `-linkonce=` drops them all, for thunks and inline copies the firmware has in another place. The LSDAs of dropped
  functions stay in `.gcc_except_table`. A top-level `asm` or `alias` attribute that GCC emits after a dropped section goes with
  it, so `.set` and `.global` lines belong before the first function (`nv_dsp_thread_dtor.cc`).
- A member `std::vector<T>` whose implicit construction leaves an out-of-line `~allocator<T>` call and whose landing pads
  call `~vector<T>` where the original inlines them: name `~vector<T>` earlier in the unit with an explicit destructor
  call in an unused inline (`nv_cdda_ctor.cc`). A local, `delete`, a user destructor or a method don't do it.
- The MPEG audio parser (`mpa_*.c`, 0x808f580-0x8096000, 2.95 `-O2`) is the MME mpega parser mme-becker also
  links, already in C as `src/mme-becker/mpega_*.c`: port those (`mpa_parse_frames.c` matched as is, with an
  `int`-sized `long long len` kept on the stack and the string literals as `s_` externs).
- The mediafs code (0x8046000-0x804a840) is QNX's GCC 2.95 at `-O1` (`-gcc=2.95 -O1`), `struct mfs` in
  `src/io-media-nvidia/mediafs/mediafs.h`.

- `nv_uni` members inline as `std::basic_string<unsigned short>` (`nv_str3_item_ctor.cc`): its default constructor
  takes `_S_empty_rep_storage` at 0x83807e8, `std::string`'s is the import at 0x83805e8; the copy constructor
  `nv_uni(const nv_uni &, int = -1)` is `FUN_080b7040`.
  `NvStr3List` Add/Remove/Find (`nv_str3_list_*.cc`) compare keys with `==` on an inline
  `char_traits<unsigned short>::compare` specialization and call the item getters as members.

## Parked

Entries marked `**Hard-parked.**` were tried in 3 or more rounds without a match; regular rounds skip them, and
they wait for a separate agent with a fresh approach.

- WMS (2.95 `-O2`): a shared `goto fail` vs an inline `return <err>;` per error block changes loop-invariant and CSE
  register choices, not only block layout; error-first blocks with their own unlock let cross-jumping merge arms the
  way the original does (`wms_stop.c`, `wms_set_resource.c`, `wms_poller.c`, `wms_wait_event.c`).
- NEDL/NV q3.3 C++ that matched (`nedl_thread.cc`, `nedl_capture_*.cc`, `nv_capture_stats.cc`): the notifier test
  as a local `nedl_notifier *n = &self->ntf; if (n->obj && n->id != -1) n->obj->vt->notify(n->obj, n->id, 4);`;
  vtable calls through C function-pointer vtables, not `virtual`; callees declared `int` even when the result is
  ignored (fixes renamed registers); `self` as a real struct (unions for overlapping fields); one-expression
  statements where the original computes inline; pointer-to-member handler tables for message dispatch.
- The `int`-callee idiom isn't universal: `FUN_0809bf00` needs `void` callees and `FUN_0809c040` a mix, so try both.
  `-fno-regmove` in the cflags fixed `FUN_0809c7a0` (`nedl_surf_info.cc`); one shared loop counter for two loops
  fixed `FUN_0809d420`.
- `FUN_0809fba0` (NEDL worker capture step, `src/io-media-nvidia/park/nedl_worker_idle.cc`, SjLj, LSDA 0x837a986,
  to 0x80a01c0): full draft, same size and block layout, 176 of 784 halfwords off, 106 normalized lines (185
  before the message stores went `arg[2]`, `result`, `arg[1]`, `arg[0]`, `sync`, `arg[3]`, `cmd`, found by move
  and swap sweeps; the sweeps' other gains, 168, put a store or `sent++` after `nedl_send_wait`, which the
  original does after the call). Two-line moves, swaps and 1-40 dummy locals (pseudo-number shifts) find nothing
  else. The frame needs the second lock
  as a separate class with the same `.set` ctor/dtor, one `return r;` at the end, `int ok;` declared before `r`.
  The main path is the fall-through of `if (nv_sem_get(...)) { ... } else { trace }` (no call-site store before the
  `set(1)` mark, as in the original; the `else`-label form adds one), the `vip_lock` constructor throws, and the
  default `-fdefer-pop` (the original addresses frame slots off the unpopped `sp` after `nvma_vip_read`); that gives
  the double `self` read and the r10/r9 zeroing. The zeroing block matches with five value-initialised 8-byte
  structs holding a `nedl_clock *` (`z[k] = nv_zq()` through a cast of `self->id`): their stores keep the `clk`
  load and the `dst`/`len` stack stores behind them but not the `self` reload (`memset` and union or `may_alias`
  stores have alias set 0 and hold the reload too; structs without the `nedl_clock *` member let the `clk` load
  pass, 242; `id` declared as `nv_zq[5]` gives 449). Left: the `&a`/`&b` spill slots in the
  `nv_parse_id` failure block reloaded r0-indexed (the original off an `sp + 0xbc` base, so its pool has no
  0xd8/0xdc words), and in the `!ok` arm's trace init the `0x2000` load and `size` store scheduled first (any
  order of the four init stores, 192). The trace-block registers match with the error test as an empty
  then-arm, `if (err == 1002) ; else { print; r = ...; }` (220 to 192); after it the `a`/`b`/`c` declaration
  places, orders and separate declarations, an empty then-arm on any other test and `int`/`void`/`throw()` on
  each callee stay at 191-200. In the original the trailing `nv_sem_count` in the trace arm
  throws (a store before it); dropping `throw()` there gives that store but 267 overall.
  Tried before the zeroing fix (at 234): `memset` against `dst`/`len`/`s` orders, `&self` taken or escaped
  (507-677), the marks as inline helpers (no change), `a`/`b`/`c` declaration places and orders, `ok` at nine
  places, the 33-flag sweep, the prototypes other units use (`unsigned` ids for `nv_parse_id`, an `unsigned`
  `nv_sem_count`, an `int` `nedl_signal`), `__builtin_expect` on any one or two of the 11 conditions, and
  `int`/`void` on every callee and vtable slot (at best 233, `void nv_queue_put`).
  The spill-slot words: at greg both `&a`/`&b` reloads use an `sp + 0xbc` base (in r0 and r2), and postreload
  folds them into `mov.w 0xd8/0xdc,r0; @(r0,r15)`; the original's first base reload is in r13, which that fold
  can't use, so the difference is reload's register choice there (its extra pool words shift every later
  literal). `a = b = -1` and the other orders of the two `-1` stores change nothing; adding or dropping `throw()`
  or `int`/`void` on any one callee gives 219 at best (`void nv_sem_unget`).
  Reload picks spill registers round-robin (`allocate_reload_reg` starts after `last_spill_reg`), so the r13 base
  depends on every earlier reload in insn order; the arms flipped to `if (ok) { ... } else { ... }` give 407.
  `self` as a copy of a `self0` parameter after the locals (with `s` set after it or not) gives 542.
  Unget per arm with direct returns (608), reference locals for the three `sched` notify blocks and for `sent`
  (192-193) and the flipped `nv_sem_get` test (614) do not help. `nv_sem_unget` written into both arms of the
  `err == 1002` test (231), an empty then-arm on the `nv_parse_id` test (192) and the `nv_sem_count` test
  duplicated into the parse-failure arm (343) don't either.
  The trace init's `_Znaj` result held in r0 with an asm use (`register char *b __asm__("r0")`, the capture start fix)
  in any order of the four init stores stays at 192 (other pins r1-r7 too). The `NvTraceInit` placement-new init
  (`nv_file_dvd_auth_open.cc`'s) matches the trace block (185); left are the `&a`/`&b` spill words and, before
  `nv_parse_id`, the original's `sp + 64` base for the `-1` call-site store where ours folds it to `@(r0,r15)`.
  Both unfolded bases mean r0 was busy there: `reload_combine` folds `rX = K; rX += sp; @(d,rX)` into
  `@(r0,r15)` only while r0 is free. An r0-pinned `-1` for the failure stores (`register int m __asm__("r0") = -1;
  b = m; a = m;`) gives the original's failure block exactly (`0xbc` bases in r13 and r0, `-1` in r12) but 212
  overall: the message block still reads `a` through the spilled `&a` (0xd8) where the original loads it from its
  home at `sp + 0x9c` (and `b` through 0xdc). Orders of the `m` stores stay at 211+. Empty-asm dummies (r0-r3,
  r13, r14, spans up to 25 statements) give 183 at best with a real shape; a dummy in r14 defined at the start of
  the `nv_sem_count` then-arm and used in the else arm after `m.arg[1]` (live uninitialized over the else arm)
  gives 165 with the pool in place, so a value the original keeps in r14 there is missing.
  In that arm the original's r14 holds the `0x90` offset for `&v` and then `b`'s value for `m.arg[3]`, both
  short rename picks, so the dummy only shifts regrename ticks. The original also stores call site -1 right
  before the ok arm's `nv_sem_count` (`mov.l r9,@(r0,r15)` with r0 = 104), so that callee throws at both calls.
  GCSE does not run here (SjLj calls setjmp, `gcse_main` returns at once), so the spill slots and reloads are not
  a hash-table-size effect and the bucket-count method has nothing to steer.
  The draft without its `throw()` is 227: 225 with `-fno-rerun-cse-after-loop` (the best of 40 single flags), 222
  with the r0-pinned failure stores. On the 185 draft, an opaque offset on the message's read of `a` so that it
  doesn't go through `&a` (diagnosis only) gives 187, and a 40-flag sweep stays at 185.
  Without `throw()` on `nv_sem_count` (both calls then store their call site as the original does; 227, 104
  normalized lines against 132 for the 185 draft), the differences are the two reload folds above (the -1 store
  before `nv_parse_id` and the `&a`/`&b` reloads) and the message block. On that base: the result held in an
  `int e`, `< 0` for `NV_FAILED`, separate `a`/`b`/`c` assignments, `a = b = -1`/`b = a = -1`, `a`, `b`, `c` at
  the function top (227-242), `r` taking the `nv_parse_id` result (255), every statement moved to every slot
  (the only gains move `a`/`b = -1` into another arm, which changes the code) and 40 single flags (225 with
  `-fno-rerun-cse-after-loop`) don't get below 225.
- `FUN_08096800`/`FUN_080970a0` (`Nedl::Nedl` C2/C1, `src/io-media-nvidia/park/nedl_ctor.cc`): flow, member
  layout, profiler block, loops, handler table, landing pads and LSDA match; 1164 of 1916 lines differ, all register
  and schedule cascade. The first 144 lines match: the member stores before `m310` need `long` for `m220`, `m224`,
  `m228`, `m238`, `m244`, `m30c` and `char *` for `m21c` (alias sets set their order). Left: the `nv_rect_state`
  ctor call at +0x394 goes through r5 in the original, r0 in ours, because local-alloc put the following 0x3bc
  anchor constant in r0 (the original's ends in r0 by renaming, so it started elsewhere). Tried: the ctor as a
  void/int inline wrapper, with and without `throw()`, types of `m370`..`m380`, the 0x20c members in a sub-struct
  (wrong base register), `memset` for the 0x3b0 zeros (a library call; seven `long long` stores match), the profiler
  pair as a struct at 0x3bc or as a sub-object at 0x3ec with an inline ctor, and a 700-step type sweep over all
  scalar members.
  Greedy empty asms (one each at six of 72 body slots) reach 1042 halfwords and `int SetCount` 1156; asm uses of
  `this` stay above 1140. Adding or dropping `throw()` on any one callee (greedy) gives no same-size gain.
  The callee prototypes agree with their matched definitions (`nv_video_cfg_init` has `Init`'s ABI).
  By `-dn` the ctor call address is r1 before rename in ours (renamed to r0) and the `0x3bc` constant r0 (to r5),
  so the swap is local-alloc's, not regrename's; not retried this round beyond that.
  The pair-move sweep's best moves (`m498`/`m3e8` past the `Init` calls, 980; then `m49c` and the `m3b0` zeros,
  470 for C2 alone) give a 108-byte frame where the original has 104, so they are not kept.
  One shared `unsigned i` for any two or all three init loops gives 1164-1194.
  The first real difference is the `nv_rect_state` ctor call at +0x394: by regrename the original's call address
  sat in r0 before renaming (a `void` call, so it moved to r5) and the following 0x3bc constant renamed into r0;
  ours has the two the other way round. Ours also has one more insn (`mov #0,r2`) before the first pool, which
  shifts every pool reference after it by a halfword.
  From the ctor call on, ours keeps the call address in r0 unrenamed and the 0x3bc constant in r5, and the
  following profiler and `m3f4` block is scheduled differently (eight insns there are reordered or missing).
  The 0x3bc constant is not local-alloc's: `this + 0x3bc` (pseudo for the `m_prof`/`m_id` stores) lives across
  the throwing `nv_profiler` call, so it is a stack pseudo (slot 56) and the constant sits in a reload register
  (r0 at reload in ours, renamed to r5 because the rename pass reaches that chain before the call address's).
  `m_prof`/`m_id` assigned in the body give 1640, `m_id` alone 1174.
  A Ghidra decompile of C2 shows the draft's flow and store order throughout (the `m3f4[2]` vector-ctor
  countdown, `m4ec` stored from its final -1, the profiler calls through a spilled `this + 0x3bc`). By `-dg` the
  first block-level difference after the ctor call is reload's: ours reloads slot 56 (`this + 0x3bc`) once for the
  `m_prof` and `m_id` stores (inheritance) where the original reloads it twice (r9, r8), and ours then puts the
  `m3f4` counter's constant 1 in r0 (reload register), so `reload_combine` can't fold the counter store into
  `mov #64,r0; mov.l rX,@(r0,r15)` as the original does (its one-insn-shorter form is the pool shift).
  Reload forgets inherited registers only at labels and calls, so the original's second reload needs a label, a
  call or a clobber of the first reload register between the two stores, or two pseudos for the base. Confirmed by
  a clobber (diagnosis only): `m_id(({ int d; __asm__ ("" : "=r" (d) : "0" (-1) : "r2"); d; }))` gives the
  original's two reloads (r9, r8), the `@(r0,r15)` counter store and the original's profiler block except one
  store pair swapped, but 1244 overall: the prologue pool words are then one halfword short, and the next r0
  fold (the `m4bc` block's `sp + 68` read, `@(r0,r15)` in the original, `@(4,rX)` off `sp + 64` in ours) differs
  the same way. The original's profiler-body calls also inherit the `this + 0x3bc` reload (slot 76) where ours
  reloads it twice and the other way round, so inheritance differs throughout. `m_id`/`m_prof` as wrapper
  structs with inline ctors (108-byte frame, 1708-1716), a plain `asm volatile` there (1162, scheduling
  barrier) and branches that might leave a label (`m_id(m_prof ? -1 : -1)`, an `if`/`else` statement
  expression, a `goto`, `p ? p : 0` on the call) fold before reload (1164).
  Per-file flags: `-fno-force-mem`, `-fno-gcse`, `-fno-cse-follow-jumps`, `-fno-cse-skip-blocks`,
  `-fno-expensive-optimizations`, `-fno-caller-saves`, `-fno-rerun-loop-opt` leave it at 1164; `-fno-defer-pop` 1166,
  `-fno-strict-aliasing` 1230, `-fno-loop-optimize` 1402, `-fno-regmove` 1408, `-fno-rerun-cse-after-loop` 1687,
  `-O1`/`-Os` 1783+. The first 144 lines match, prologue included, so `-O2` stands. 1-30 dummy locals in the body
  change nothing, dead-cycle padding in the first init loop only makes it worse (1214-1394). GCSE does not run in
  this SjLj function (setjmp), so that padding only shifts pseudo numbers and later passes, not a hash table.
- `nedl_nvma_init.c` (0x809abc0, NVMA init): the trace init stores `size` before `level`, and both version
  results go through one `ok` variable (`ok = nvma_version(...); if (ok == 0) ...; ok = nvma_rm_version(&rm);`):
  its longer life makes it cse's class head, so the first trace init stores `x4` from it (r0), not the guard byte.
- `FUN_0809d4c0` (capture frame done, `src/io-media-nvidia/park/nv_frame_done.cc`): 78 of 688 halfwords, same size.
  **Semantically complete and equivalent to the firmware**, so `main` can replace the asm with the draft plus its
  change; every difference left is a register pick or an issue order inside a block. Checked block by block
  against the disassembly (offsets from `self`):
  - entry: `running` (0x528) 0 returns 0 through the shared epilogue; `s = surfs[idx]` (0x28c, `idx` 0x240);
    `v->mode` (+0x14) is 1, or 2 when `f` is 0; `mixer->dirty` (+0x51) = 1 as a byte.
  - `sub` is {0, 0, `(short)lines`, `(short)x218`} (0x214/0x218, halfword loads), built in `t` and copied as two
    words; `fill` is 0, or `fill_surf` (0x2bc) when 0x228, 0x224 and `std->x0 == 1` (std 0x494).
  - `shown` (0x370) 0: `busy = 0`, poll `(s, layer 0x29c, &busy, 0)`, then `surf_done(s, layer, 0)` when
    `busy == 1`. Otherwise, with `sink` (0x374): notify 8 when `prof` (0x3ec) is set and `prof_id` (0x3f0) is not -1,
    then `sink->vt[0](sink, idx)`. Notify 3 under the same test in both cases.
  - slot `0x2c0 + idx*8`: `FUN_080a2160(self+0x340, &slot, -1)` when both words are nonzero.
  - rect block: `FUN_080a0b40(bars 0x394)` nonzero. With `std->x0 == 0`, or `std->x8 == 0` and 0x30c set: `dst`
    (0x38c) = std words 3-6 (`a[0..3]`), `src` (0x384) = std words 8-11 (`b`), each as halfwords x0,y0,x1,y1;
    `set_a(bars, 0, 0, w, h >> 1)` and `set_b(bars, 0, h >> 1, w, h)` (w/h 0x2e0/0x2e4, unsigned shift).
    Else, with `out_aspect` (0x4a0) `< 0.1` as a double compare (NaN goes to the fit arm): `dst` = {0, 0, out_w
    0x498, out_h 0x49c}, `src` = {0, 0, w, h}, the same two `set_*` calls (the original jumps into the first
    arm's `set_b`). Else `FUN_0809e420(self, s, &src, &dst, out_aspect, aspect 0x308, rect_a 0x2e8 and rect_b
    0x2f8 by value, fit 0x4ac by value)`, with `out_aspect` in fr5 and `aspect` in fr4, as the draft's prototype
    passes them. Then `set_mode(bars, 0)` after all three arms.
  - `FUN_080a0c80(bars)` nonzero: copy `FUN_080a0c20(bars)`'s 8 bytes to `a` and `FUN_080a0c40(bars)`'s to `b`,
    then `FUN_0809e8e0(self, s, &a)` and `(self, s, &b)`.
  - slot = {v, `f ^ 1`}; `FUN_08148a40(mixer, s, &src, v, &dst, fill, &sub)`; on 0 the trace (lazy init:
    1, 0, 3, 0x2000, `new[0x2000]`, guard, `atexit`) prints level 1 with `FUN_081506a0(FUN_08150aa0())`.
  - `shown` 0: `FUN_0814d2c0(s, layer)`. `idx` + 1, minus 4 when above 3 (unsigned). `frames` (0x538) + 1; above 30
    (unsigned) with `sink` and `released` (0x534) set: `sink->vt[2](sink)`, `released = 0`. Returns 0.
  Draft: `fill = 0` after the mixer store (the original's first-block registers: mixer in r14, then the zero) and
  `nv_iqueue_put` as `void` (175 to 78; `void` gains nothing on the 99 shape). Left: sched2 issues the `p0.y` store
  before `p0.x` and `add #28` before the `lines` load, and rename picks from bb 8 on (the poll call address r9
  against r11, the notify call addresses, the slot and std test temporaries, the trace object in r14 against r9),
  the order of the black-bar `memcpy`/`nv_rect_state_b` calls and the `FUN_0809e420` argument copies.
  This round (on both the 99 and 78 shapes): every `int`/`void` combination of the 13 ignored-result callees and
  vtable slots (8192 each), an input-only `__asm__("" : : "r"(x))` pin of each local at every line, a
  hard-register declaration of each local in r0-r14, adjacent statement swaps, `const` on the parameters and
  locals (plus a plateau walk over all of these), the `nedl_notifier *n` local for both notifies, slot and
  mixer pointer locals, an `nv_sobj *sk` sink local, `lines`/`x218` loaded into locals first and the `p0`/`p1`
  store orders (81-111), `short` fields for `lines`/`x218` (563, indexed loads), `may_alias` on the rect types
  (260-299), and member-initializer constructors for `nv_point`/`nv_rect` (540+, no `t` copy). None beat 78.
  Earlier rounds (on the 99/105 shapes):
  `fill = 0` declared before `v->mode = m` (99, its zero stores the rect's `p0`), set under
  `__builtin_expect(..., 1)`, the sub rect stores `p0.x, p0.y` then `p1` through `nv_point *q1 = &t.p1`, and the
  std test is `!x0 || (!x8 && x30c)`. With `fill = 0` after the mixer store instead, `p0.x, p0.y` before the `p1`
  stores gives the original's first-block registers (`&t.p0.y` in r3 because the `0x1fc` base is no longer live
  across it, the mixer in r14); the `q1` pointer also orders the `memcpy` loads after the `p1` stores (175, first
  difference at +0x56: sched2 issues the `p0.y` store before `p0.x` and `add #28` before the `lines` load, then
  later blocks' picks). `sub = t`, `__builtin_memcpy`, a second rect type, a `short[4]` or no scope block for `t`
  and the order of `v->mode`, the mixer store, `fill` and the rect block (72 mixes) give 99 at best, which loses
  the first block again. Earlier draft (105): `p0.x, p1.x, p0.y, p1.y` with `fill` after the mixer store. Left: in the first
  block the original loads `mixer` into r14 before `fill`'s `mov #0,r14`, ours sets the zero first; the rest is
  regrename picks (call-address registers r8/r9, test temporaries) and the `nedl_aspect_fit` argument copies. Flags,
  the `fill` position, a mixer local (also as a hard-register r14) and the 24 rect store orders don't move it.
  One empty asm at the best of 49 slots gives 97; asm uses of the locals, pins in the first block and an
  `int`/`void` callee sweep don't move it. `-fno-if-conversion`/`-fno-if-conversion2` stay at 105.
  `-dn`: the mixer temp chain (r3 before rename) takes r14 in the original because an earlier-processed chain
  of the block (the `&t.p0.y` address, ours r9) was renamed into r3 first; ours leaves r3 at tick 0. An
  `int`/`long`/`unsigned` sweep over all 43 scalar declarations stays at 105. The `bool f` parameter as `int`,
  `unsigned` or a char type (158-361) and `int` returns for the rect-state setters and the black bar don't help.
  Expects on any one or two of the 18 conditions (with the trace guard) stay at 105; hard-register pins (r0-r14)
  on `fill` or on a zero for it stay at 105, a `mixer` local pinned to r3 gives 103.
  `int`/`void` on every callee and vtable slot stays at 105 or worse.
  GCSE (117 buckets, 468-471 insns) creates only two PRE pseudos here (`r14 + 8` copied in bb 4 and the trace
  object's address), so the table size can only swap those two; inline helpers for the guarded calls, `m`/`idx`/
  `frames`/`busy` spellings leave the count at 470, and the ones that move it change the code.
  A single-line move sweep (every statement to every slot of the body) stays at 99. So do two-line moves
  (scored on halfwords and normalized lines together) and pseudo-number shifts (1-30 dummy `int z = 0;`
  locals at four places before `sub`), so no GCSE or allocation order depends on regnos here.
  The remaining differences are rename picks: for example, the original has `nv_rect_state_a`'s address in r9,
  so `memcpy`'s r8 load is scheduled above that call and `&b` comes after the first copy. Ours has it in r8.
  Flipping the `shown`, std, aspect, render, slot and `running` tests (99-413), the bar rects through pointer
  locals (474) and a 40-flag sweep don't help.
  The bar rects as struct copies (`nv_rect a = *nv_rect_state_a(...)`) give the same `memcpy` code; `sub` by struct
  assignment of `t`, an initializer, `t.set(...)` or `nv_rect_make` is 431-563.
  `bool` for the mixer's `dirty` byte (its own alias set) gives 110, `short`/`int` 368+, a `long` `mode` 105,
  `t` as an anonymous struct type 440; `throw()` or `int`/`void` on any one callee stays at 105.
  Empty-asm dummy chains (r0-r3, r14, def/use pairs up to 10 statements apart over the whole body), the
  `NvTraceInit` trace init and the sink/profiler calls as real virtuals (any `int`/`void` mix) stay at 99 or worse.
  On the 99 draft `throw()` or `int`/`void` on any one callee and an empty then-arm on any one test stay at 99.
  A second local to mix the two drafts (`fill` zeroed after the mixer store and `fill2` for the conditional
  set and the render call, either zero-initialised or copied from `fill`, early or late) gives 175 or 425; a
  `zero` local for the `p0` stores 421, the conditional set as a ternary 563. On the 175 variant the 72 orders of
  the four `t` stores (plain, through `q1`, through a `q0` for `p0`) give 105 at best, and `short` for `lines`
  or `x218` 376+. In its sched2 dump the `p0.y` store goes first because the `r3` it uses is reset for the 0x1fc
  base right after (anti-dependence, higher priority); the original issues `p0.x` first.
  A reference local for the mixer, a `ret` local, an empty then-arm on `running` (99) and `else fill = 0` (565)
  do not help; nor do the two bar-rect `set_a`/`set_b` pairs as one `goto` tail (385) or empty then-arms on the
  `shown` and `sink` tests (99).
  Empty-asm dummy chains (`register int z __asm__("rN")`, r0-r7, def/use over every statement pair of the first
  block) give 107 or worse.
- "Copy q before `add #N`" (`mov r4,rX; add #N,rX`) comes from converting `this` to a base class at offset N inside a
  member function (`nv_vqueue_put.cc`: `struct NvVq : NvVqBase, NvVqHost` with member `put` labelled
  `__asm__("FUN_080e6de0")`); a free function with `static_cast` emits a null check instead. Try it on TS/PS
  functions that build a large-offset base.
- NV media C++ (`media_*.cc`): virtual thunks match as plain functions, `return f(p + *(int *)(*(char **)p - 16),
  ...)`; Release needs nested ifs (`if (r == 0) if (o) o->vt->del(o);`), `&&` goes branch-free; a union read
  through a sub-struct pointer orders a store before a load (type-correct stand-in for `-fno-strict-aliasing`). For
  real libstdc++ headers use `-nostdinc`, the QNX defines and relative `-I.cache/qnx-target/usr/include/c++/3.3.5` (plus its `sh-unknown-nto-qnx6.3.0` and `usr/include`); build.sh resolves them from the root.
- NV audio DSP C++ (`dtsdec_ops.cc`, `ac3dec_ops.cc`, `aacdec_data.cc`): an anonymous union with `int` on a field
  keeps its load after unrelated stack or zero stores; a fresh `q = &m->priv` after a loop recomputes the base like
  the original; duplicated calls on two paths (one ending in `goto done`) give the original's cross-jump;
  `!NV_SUCCEEDED(r)` gives `not`/`cmp/pz`, NV_FAILED `shld`, plain `< 0` `cmp/pz`.
- Flipping an if/else so `-frename-registers` sees the blocks in the original's order fixed `wmvdec_time_config.cc`;
  check literal-pool words in a diff for wrong struct offsets (`nv_codec_close.cc` had name/res misplaced).
- Video decoder classes (`nv_codec_ops.cc`, `mpgdec_set_time.cc`) share a priv block at 0x97c: name, codec string,
  res, sink 0x988, notify, id, and for WMV buf 0x994 and len 0x998. A mutex tcf hides 0x40 after each trace tcf.
  The this-adjust and vcall thunks after 0x80d3d60 and 0x80d4980 need the real hierarchy with virtual bases.
- MPEG configure (`mpgdec_configure.cc`): the interlace `switch` needs explicit cases 0, 1 and default, and the sink
  test `__builtin_expect(p->sink != 0, 0)`, which puts `m` in r9 ahead of `r`.
- The parked entries from here to the end of this section also went through a greedy search, up to four steps of
  one change each: `__builtin_expect(..., 0/1)` on each `if`/`while` condition and on each `&&`/`||` operand,
  `T *const` on each pointer parameter, and one of `-fno-regmove`, `-fno-gcse`, `-f[no-]strict-aliasing`,
  `-fno-cse-skip-blocks`, `-fno-cse-follow-jumps`, `-fno-rerun-cse-after-loop`, `-fno-if-conversion`,
  `-fno-crossjumping`, `-fno-reorder-blocks`, `-fno-rename-registers`, `-fno-optimize-sibling-calls`,
  `-fno-loop-optimize`, `-fno-force-mem` or `-fno-schedule-insns2`. Partial gains, in differing lines: CSS open
  `-fno-gcse` plus expect 0 on the `Open` failure (117 to 46), ASF index build expect 0 on `!entries` (82 to 56), DVD
  sector read expect 1 on the `Command` failure (90 to 53), H.264 SetParam expect 1 on `!dec` plus `-fno-regmove`
  (97 to 64), AVI index seek `-fno-loop-optimize` (120 to 72), source G seek expect 0 on `!s->x328` (296 to 206),
  avcC builder expect 1 on the last `if (err)` (37 to 25), reader read-prev expect 1 on `*flags & 1` (149 to 116),
  MPA find end expect 0 on `s->dur < s->hdr.x1c` (74 to 67), MPA start `*const s` (14 to 10), ASF ReadStream
  `*const o` (20 to 16), region check expect 1 on the final test (15 to 13).
- WMA configure (`wmadec_configure.cc`): `__restrict__` short copies as in `lpcmdec_configure.cc` (x8 plain, x14
  through a restrict destination, then x12 through restrict source and destination), with `x8` in an anonymous
  union so its store comes before the x12 load.
- NV ctors (`media_video_base.cc`, `nv_enc.cc`): write stores in natural member order (the scheduler moves the last
  one first), as direct members rather than sub-structs; type pointer fields as pointers, not `int`; put the main
  path first in if/else so regrename sees blocks in source order.
- Under q3.3 an `if (p->obj)` priv test matches either with `int r = 0;` before `NvVidPriv *p` or as the plain
  return form, depending on the function.
- Mangled names the C++ calls or emits (base ctors like `_ZN7CThreadC2EPKcii`, vtables) don't resolve through
  `asmtree-syms` in build.sh: alias them to layout names with `__asm__(".set _ZN7CThreadC2EPKcii, FUN_08166c80")`
  (`enc_audio_source_queue.cc`). Constructors that only match as real C++ are written out of class, `X::X() :
  Base(...) { ... }`, with a virtual dtor.
- Audio decoder base (`nv_adec_*.cc`): real nested sub-structs give the base-pointer choices: dsp block 0xbc (h
  0xd0, ext 0xd4, cfg 0xd8, dsp 0xdc), cfg copy 0xe0, info 0x13c, mode block 0x15c, blocks at 0x1fc, 0x23c, 0x27c,
  0x6bc, 0x6fc and 0x77c, lock 0x73c, sync 0x790, buf 0x798.
- DSP audio decoder constructors: `CMediaAudioSbcDsp : CDspMediaAudioBase : CMediaAudioBase : INvRefCountImpl
  (virtual INvRefCount), CMedia (+8: CNvThread, two ICallbacks at +72/+76), INvAudio::ICallback (+200),
  CBuffersFixed::ICallback (+204)` in `media_audio_base.h`; the SBC C2/C1 (`nv_sbc_dsp_ctor.cc`) match with
  dummy virtuals for the group sizes (22, 35, 4, 4, 5, 3). LPCM (`nv_lpcm_dsp_ctor.cc`) has the same groups plus a
  PES parser member at 0x7b4 (ctor `FUN_080dc920`), whose landing pad calls the base D2 `FUN_0818d420`: declaring
  `~CDspMediaAudioBase()` in the header gives it. The other decoders (`nv_<codec>_dsp_*.cc`) go the same way.
  Their destructors are implicit: D1, D0 and their thunks are linkonce copies at the end of each unit, built from a
  file that constructs the class through an inline constructor and keeps only those sections. A method the class
  overrides from `CMedia` (the data handler, `CMedia` slot 22) adds its `_ZThn8_` thunk after D0's; it has a primary
  slot of `CMediaAudioBase` (6, `m8` in the header), so it is declared there, not appended in the derived class.
  `CMediaAudioBase`'s own D0 and D1 (inline, D0 first) and `CEncodeAudioBase`'s are built the same way from a file
  that defines the class without `#pragma interface`, one cobjects line each.
  The base C2/C1 (`nv_dsp_audio_base_ctor.cc`, 0x818c6a0/0x818cd80) need the bases' real destructors for the
  landing pad, in `dsp_media_audio_base.h`: `CMediaAudioBase` has an inline `~CMediaAudioBase() {}` (an implicit
  one is called out of line and the call-site numbers start at 6 instead of 11) over `CBuffersFixed` at 0x73c and
  a `CNvEvent` at 0x790, the two `ICallback` destructors are inline, `~CMedia` is not (`FUN_080e0c80`), and
  `~INvRefCountImpl` carries the unit's own NV_ASSERT strings. `this + 0x77c` in the code is only the base register
  for the members from 0x7a4 on. Own vtables: `CMediaAudioBase` 0x82ad784, `CDspMediaAudioBase` 0x82b8b20 (VTT
  0x82b8c84).
- The declaration order of member-pointer locals (`nv_adec_get_info.cc`: `m`, `t`, `p`) picks which of two
  scratch registers gets each address temporary, even when the locals are used in another order.
- Vdev configure (`nv_vdev_configure.cc`): member `NvVdev::configure` with `goto fail`; the success test
  `__builtin_expect(r != 0, 1)` puts `this` in r9 and `this + 64` in r10.
- `-fno-regmove` also fixes an early `sts.l pr` (`nv_buf_queue.cc`, `nv_ctl_stop.cc`).
- NV source C++ (`nv_stream_src*.cc`, `nv_src_*.cc`): the `mov #-31; shld; tst` error test needs NV_FAILED on every
  test in the function, the first too (`__builtin_expect(NV_FAILED(r), 1)` on early returns), since combine folds
  `-31` to `cmp/pz` only within a block; NvPtr release is `T *p = m_pT; if (p) { m_pT = 0; p->vt->release(p); }`
  with an `int` release; zero-extended 64-bit maths goes through a `long long` local; `volatile` float/int fields
  keep a float reload after an int store; a `{long long; int; int}` zero gives the r0/r2 zero-store pattern.
- In the audio decoder family `NV_FAILED` without `__builtin_expect` on early returns gave the right order and
  registers; an if-assign of a time before a field test lets CSE skip the block (`-fno-cse-skip-blocks` or a
  ternary `long long tt = x ? invalid : t;` fixes it). `out/ms.sh` can't find `T::f(` definitions: write `int
  NvVsink:: push(` with a space.
- `nv_vsink_step.cc` (`FUN_080e1300`, the CMedia worker step, SjLj with a notify scope per branch): a test the
  original branches on twice (`r >= 0 || r == 0x80000013`) is `if (__builtin_expect(r < 0, 0) && r != X) {
  error(r); return 0; } return 1;`; the `||` forms go branch-free or re-store the call site. The data `int r` is
  declared at the top (its slot then sits below the exception pointer's), the command branch keeps its own.
- NV video queue (`nv_vqueue_*.cc`): the real `<string>` with `-nostdinc` turns `if (NV_FAILED(r)) return r;` into
  `cmp/pz`, so use the hand-written string struct (`nv_stream_src.cc`); write large-offset fields flat (`q->st.x`) so
  GCC splits the bases itself; a separate store per switch case keeps cross-jumped r0-indexed tails; write a struct
  out-parameter as ints through a cast to stop TBAA reordering.
- `FUN_080e70a0` (`nv_vq_probe`, `src/io-media-nvidia/park/nv_vqueue_probe.cc`, SjLj, LSDA 0x837bb9f): full draft,
  1156 of 1888 halfwords off, same size. The block layout needs `switch (__builtin_expect(type, 38))` with cases 12,
  default, 38 in that order (12 first also gives the original's frame slots: `ev`, the 0x800 header, then the
  holder at 0x818), `__builtin_expect` on the `new (nothrow)` null test, `int r;` ahead of an `NvByteArray(p)`
  constructor (the spill order of `r` and `&holder`) and an `if (!q->st.dec)` through `operator T *()` after the
  factory call (it folds the first `operator->` assert).
  The frame needs the default cse: with `-fno-cse-skip-blocks` (the older draft) it is 0x930, without it the
  original's 0x928 with every stack pseudo in place (return value 0x888, arguments 0x88c-0x894, `r` 0x8a0,
  `&holder` 0x8a4, the spilled `NV_FAILED` bit of `nv_ev_start`'s result at 0x8a8, the `SjLj` context pointer
  0x920). The flag drops the sign spill (C-BYTE-MATCH.md "`shld #-31` sign value stored as a zero") but adds three
  other stack pseudos, so a one-`got` frame only looked right. Without the flag the `new` null test's
  `return 0x80000010` had its constant load hoisted above the branch by if-conversion after reload
  (`find_if_case`, the block's only insn): the original loads it into r0, which the `tst r0,r0` uses, so it stays
  out of line and crossjumps into the factory-null tail. The null test as `goto nomem;` to a `nomem: return
  0x80000010;` at the function end keeps it out of line (1168; the factory test as a goto too, 1340); then
  `-fno-cprop-registers` and `-fno-loop-optimize` (single flags on that draft) give 1156. Left: the `&holder` spill
  is stored base+disp where the original folds it to `@(r0,r15)` (its 0x818 in r8), the `shld` works in place in
  r0 where the original copies to r7, and reload/rename register choices throughout.
  Greedy empty asms over 64 slots (1223), asm uses of `q`/`type` (1206) and an `int`/`void` callee sweep
  leave the older flag draft as is. Adding or dropping `throw()` on each callee (greedy) gains one halfword (`ev_reset`, not kept).
  `nv_ev_start` is `fr_dir_open(FrDir *, int, long long off)` (`nv_file_dir_ops.cc`); a `long long` zero for its
  two `int` zeros gives the same code.
  `int`/`void` on each callee stays at 1226 or worse (flag draft).
  `nv_sync_wait` is `bool nv_event_wait(CNvEvent *, unsigned)` in its unit, but the original tests its result with
  `cmp/eq #1`, so the draft's `int` and `!= 1` stay (`bool` with `!` gives 1161). The other callees of this draft,
  cdda open, the NEDL ctor, capture start, frame done and worker idle agree with their defining units except
  `unsigned` returns already tried above (`nv_surf_pitch` in capture start, `nv_sem_count` in worker idle).
  A shared `goto fail` tail for the three decoder failures (1443), one `||` test for them (1431), the read
  failure through an empty then-arm and a label (1156) and the started test as an `if` (1503) do not help.
  A Ghidra decompile matches the draft's flow, call-site stores (12: -1, 3, 3; 38: 2, 1, 1, ...), virtual slots
  (Init 0, Start 2, GetInfo 7, Parse 9, Flush 11, delete 15) and the `NvDecInfo` field offsets; the callee
  prototypes agree with `nv_vqueue_duration.cc` and the other users. Rewrites after it: case 12 with nested
  `got > 11` success (1171), the start-code loop as Ghidra's `while (left > 3) { found = false; ...; if (found)
  break; }` (1162), the result as `int ret = 0; if (!started) ret = ...` (1187), the decoder through an `INvH264dec
  *d` local (1158), `NvVq *const q` (1156), `const int type` (1165) and `int r` after the holder (1154 halfwords
  but 502 normalized lines against 500, not kept). The first difference (+0x62) is the `&holder` spill: the
  original stores it `@(r0,r15)`, ours through a second `sp + 0x87c` base, the same r0-busy fold as the NEDL ctor.
  By `-dg` the holder pointer (`this` of the inlined `NvByteArray` ctor, pseudo 409) is spilled and set by two
  insns (`= 0x818`, `+= sp`) whose output reloads go through the `sp + 0x87c` base; the original's base-free
  store needs r0 free for `reload_combine` there, a reload-register choice, so the NEDL ctor's clobber diagnosis
  has no source counterpart to carry over.
  1-30 dummy locals before the `switch` and dead-cycle padding in the start-code loop leave it at 1156 exactly,
  so neither pseudo numbers nor the GCSE table size steer it (GCSE does not run in a setjmp-calling SjLj function).
- NV TS/PS sources (`nv_ts_src*.cc`, `nv_ps_src*.cc`): `mov.l @(0,rN)` on a DImode field comes from direct
  `this->field` (a pointer local gives `@rN`); a base like `this + 0x1bc` is SH large-offset splitting, not a
  sub-struct; an r0-indexed field sharing one offset constant for load and store was reached through an inline taking
  `T **`; `if (t != A) { if (__builtin_expect(t != B, 0)) return err; v = ...; } else v = ...;` gives an out-of-line
  block plus shared store; merging conditions into one `||` gives a shared `mov #0,r0` exit.
- Swept over the q3.3 drafts from `FUN_0809a6a0` to `FUN_080e6740` (not the NEDL ctor or the probe): a greedy
  `may_alias` sweep (one field at a time, stacked) moved only video configure (now in C) and by one halfword the
  capture interface (`nv_mode::a`), frame done (`x218`) and port alloc (`grab`), not kept. Duplicating one store
  statement in place (count shift for cse's 1000-insn flush, which matched `CMediaAudioBase`) over the ctors, frame
  done, render frame, worker idle, the probe, cdda open and the metadata get changes nothing. `-f[no-]strict-aliasing`
  leaves the 2.95 drafts as they are.
- A pair-move sweep (every block of every draft above from `FUN_08083f20` on, window 6, the capture functions per
  function under `-ffunction-sections`) moved only video configure and capture start (both now in C) by moves that keep
  the original's order; the other gains reorder calls against the asm (render frame, worker idle 397, capture
  `cbc0`/`cc60`/`ce60`) or the frame (NEDL ctor). Cdda open, the PES parsers, port alloc (now in C), event
  routes (now in C), frame done and the probe (1221, moves across the switch) don't move. For frame done `fill`
  set by an `if`/`else` or a ternary gives 425 or more.
- **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_080e9260` (TS open/probe, `src/io-media-nvidia/park/nv_ts_open.cc`): flow decoded, ~490 lines off; the original
  puts the first `open()` success path out of line and hoists `-31` into r9. `NV_FAILED` on every test gives exactly
  that and the `shld` tests. The read is `nv_ev_read` (`FUN_0819cb20`, 64-bit size and `unsigned long long *got`),
  which gives the 0x250 frame and `&n` in r12, and `last` is `first + (size - first) / 188 * 188 - 188` (187 of
  400 halfwords without pins, all after 0x80e93d4). Left: `&pcr` built as `mov r15,r9; add r5,r9` (one insn more, which shifts
  the pool) where the original loads 0x240 into r9 and adds r15, and the backward loop starting from the `last`
  loaded for `lim` where the original reloads it after the `lim` branch. Greedy hard-register occupation pins (r0
  around the `lim` set, r3 around the `found` arm, r14 around `t.start = 0`) and a barrier after the `pcr` wrap take
  it to 100. TS seek (`nv_ts_seek.cc`) needs
  `-fno-strict-aliasing` and `__builtin_expect(pos < s->i.first, 1)`. TS process (`nv_ts_process.cc`) copies the
  `parse` arguments to locals before `i.err = 0`, and its `out:` notify tail sits inside the `if (i.eof)` arm.
- **Hard-parked.** Rounds h2, h4, h8, hp18, hp24, hp27, hp34. hp24, 442 (was 456): launder sweep, `key` x3. `FUN_080ec280` (PS put packet: SCR drift offset, PTS scaling, trick-play I-frame scan for `00 00 01 b3`/picture
  type, `src/io-media-nvidia/park/nv_ps_src_put.cc`): flow and block order match, ~410 halfwords of register choices.
  The original keeps `s` in r13 and the packet in r14 and spills `s + 0xd3c` (4-byte frame); ours has no frame. In
  the scan loop the original loads `len` and `data` before the GOP test and keeps the counter `i` next to the
  pointer; a hoisted `len` local turns the loop into a `dt` countdown, `d[i]` indexing isn't strength-reduced,
  and `long` fields, `volatile` speed and `unsigned i` don't help; `p->len > i` is 409.
  hp18 (ld.py 274/82 to 224/62): `-fno-if-conversion -fno-strict-aliasing` (the size gap from 18 lines to 2) and the
  scan test `i < p->len - 6` (the original's `add #-6; cmp/ge`; the old `p->len > i - 6` was `i < len + 6`). Left:
  the prologue's push order, `p->len` reloaded each iteration where the original keeps `len - 6` (a `len` local is
  the `dt` countdown, 71) and the reload registers.
  hp27: strict aliasing (456 to 455) and a virtual base on each struct in turn (vb.py), strict or not, stay 455-456.
  hp34, 387 (from 442, ld -n 76): the three `key` launders and the `__typeof__` store dropped together. The
  original's 4-byte frame holds `s + 0xd3c` (the base SH address legitimisation makes for the 64-bit `off` at
  0xd74, cse-shared with `tracking`/`last`), spilled where ours keeps it in r14 and `p` in r10; the entry launder of
  `p` and the `"+m"` on `r` still help.
- **Hard-parked.** Rounds m3, m5, m6, m8, m9. `FUN_080ea5e0` (TS reopen, `park/nv_ts_restart.cc`: `NvPtr` handle, `nv_fs_get()->Open(arg, 0, 0, &h, x != 0)`,
  then `FUN_0819bbe0(s + 0x94, h)`): the original frame is 80 bytes (result 48, `r` 64, `r < 0` flag 68, ? 72,
  `x != 0` 76, computed before the `nv_fs_get` call) and 416 bytes long with two release-and-return exits, the
  attach-fail one reusing the flag slot's zero for `h = 0`. Explicit returns with an inline `NV_FAILED` give 448
  bytes (three exits) or 384 (two); a `bool b` local in any position, `if (r >= 0)` forms and a `bool` parameter
  don't make the 72/76 slots. The original computes `x != 0` as `tst; movt; xor #1`; a local `int z = x == 0`
  before the `NvPtr` with `Open(..., !z)` gives 96 of 112, but it stores `z`, not the final value (m5).
- NV TS source layout: 0x1d4 PCR-valid flag, 0x1d8 PCR (`long long`), 0x1c4/0x1c8 NvPtr output buffers (data +12, len
  +16, pts +20), err at 0x1e8. `nv_ts_src_probe.cc` needs `-fno-strict-aliasing` and an `unsigned long long` size
  for FUN_0819cd00.
- **Hard-parked.** Rounds m3, m5, m6, m8, m9. `FUN_080e9d40` (TS put video, `src/io-media-nvidia/park/nv_ts_put_video.cc`): spills `&oa` into a second slot
  across the assert fprintf (12-byte frame vs 8). Its audio sibling `nv_ts_put_audio.cc` is in C: `NvTsObj *o =
  i.ob.m_pT` with an r0 dummy (a volatile asm after `i.type = id`, used after the second test) for the r0-indexed
  first `ob` test, `pcr_valid` `__attribute__((may_alias))` for the spill-store order, and the assert after
  `nv_bq_get` with r11 held by an asm-set pinned local over the `fprintf` call, so regrename finds no candidate and
  keeps the address in r0 (C-BYTE-MATCH.md).
- Base-class member form (`nv_aud_src_get_time.cc`, `nv_aud_src_seek.cc`, `nv_src_d_seek.cc`): use inherited fields
  directly; where the original adds the base offset only inside a branch, take a base pointer local there.
  `step = X; if (rate > N) { step = Y; ... }` defaults fix literal-pool order (`nv_ps_src_set_speed.cc`).
- NV constant-bitrate audio source (`nv_aud_src*.cc`): block at 0x7c (ctl 0x84, ev 0x88, ptr 0xa0, dur 0xa4, pos
  0xac), queue 0xb8, header 0x120, fmt 0x13c.
- NV CD-DA source (`nv_cdda_src*.cc`): owner 0x7c+8, device 0x88, NvPtr 0xb4, size `unsigned long long` 0xb8, flags
  0xc0, xc4-xd0, queue 0xd4.
  `nv_cdda_src_read.cc` (`FUN_080f4240`, `CDemuxCdda` slot 18, the demux-table entry for type 4): the skip, step,
  count and mult words sit in an anonymous union (alias set 0), which keeps the `skip = 0` store ahead of the
  stack loads of `pos`; the queue failure and the read failure are `__builtin_expect(..., 1)`, the clamp is
  `if (n > 0x930) n = 0x930; else if (n == 0) { ... }`, and `v = pos >> 2` is a local set before `ptr->t0`.
- NV MPEG audio source (`nv_mpa_*.cc`): ev 0xa8, dur 0xc4, start/end `unsigned long long` 0xd4/0xdc, rate 0xf0, queue
  0x10c, headers 0x174/0x198, flags 0x1e8, 0x25c. Header compare needs separate `if (...) return false;` lines (an
  `&&` chain merges masks); `if (p >= 0) seek(p) else seek(0)` (not `if (p < 0) p = 0`, which goes branch-free).
  `nv_mpa_src_time.cc` (get time, 0x80ef540): the frame-time helper is a free inline taking the header's format
  part (`hdr + 8`, the `0x17c` anchor) before the frame count, so the anchor is set up ahead of the count load in
  both arms and only the arms' loads stay out of the cross-jump.
  `nv_mpa_src_start.cc` (start, 0x80ef3e0): the speed reset stores `xf4`, `xf8` plain, then `x100` through a
  `volatile long` cast, `xfc`, the speed and `x104` through `volatile` casts (the fields themselves not
  `volatile`).
  `nv_mpa_src_speed.cc` (set speed, 0x80ef880): `cdx_demux::set_speed`'s body (`nv_cdda_demux_set_speed.cc`) with
  a virtual base, `x100 * (...)` operand order, an expected-false rounding test and a second `float` local.
  `nv_mpa_src_process.cc` (process, 0x80efa20): `nv_ac3_src_read.cc`'s shape (`NV_FAILED` on every failure test,
  plain `release()`), strict aliasing with `NvMpaSrc : virtual NvA0` and `volatile` `speed`/`x104`.
  Parked in `src/io-media-nvidia/park/`:
  **Hard-parked.** Rounds h1, h2, h4, hp12, hp27, hp32. hp32: the `"+r"` sweep over hp27's 434
  (`out/wip/unpark-hp27/mpa_probe_434.cc`) adds one `r` launder after the loop's first `nv_mpa_sync` call: 422, now
  in `park/` (was 453). `FUN_080f0460` (first-frame probe and VBRI/Xing detect, `nv_mpa_src_probe.cc`, SjLj with a `new[]` holder): the
  flow and the 160-byte frame match, 437 of 608 halfwords are stack-slot and register choices. The original keeps
  `s + 0xbc` in a slot set right after the register call and builds `end` in registers before storing it; ours
  builds `end` in its slot. `end` before `pos` fixes the frame size; a `len` local, a data local, `const`, and
  `*const` pointers don't help; one `has_xing` store is 433-438 but 16 halfwords shorter.
  hp12: `pos` read before the preceding statement and the `r` launder moved into the loop, 355 to 301 ld.py lines.
  In a `do`/`while` body, `if (NV_FAILED(r)) continue;` and `if (!NV_FAILED(r)) { ... }` swap two call-saved
  registers (get rate, `nv_mpa_src_rate.cc`).
  hp27 (453 to 434 halfwords, ld.py 301 to 296): `NvMpaSrc : virtual NvA0` (strict), no `"+r"` launder and all
  locals declared at the top with `int r` before `NvMpaIo *io` give the original's slots (`r` at sp+108, `io` at
  112); the 720 orders of `r`, `io`, `pos`, `len`, `end`, `h` all score 434-435. Left: the original loads `s` once
  after the register call and builds both `io` and `ev` from it, and hoists `nv_ev_seek`'s address into r8 ahead of
  the register call; ours reloads `s` and is 2 bytes longer there. A local `ev`, a `d = io->data` copy, `bool`
  `nv_mpa_hdr_same` and dropping the virtual base change nothing or are worse; no twin (masked twins.py under 0.45).
  **Hard-parked.** Rounds h2, h4, h6, h7, h8, h10, hp12. `FUN_080f1040` (frame header parse, `nv_mpa_hdr_parse.cc`, SjLj `nv_parse` reads into bitfields, then the table
  lookups after the `try`): same size and block layout, 413 lines of renames. The original reloads `h` with
  `mov #80,r0; mov.l @(r0,r15)` for each bitfield store and loads the next `bits` address before it; ours stores
  through the `r15+64` reload. `NvMpaHdr *const h` fixes the prologue; the bitfields in a union with `unsigned w`
  and `unsigned char *const buf` don't help.
  hp12: the generic sweep found nothing (193 ld.py lines).
- libstdc++ 3.3 templates (`nv_set_list.cc`, `nv_set_tree.cc`): iterators need a user-written copy constructor to get
  return-value elision into r2 and by-reference iterator arguments; build with `-fpcc-struct-return`.
- NV ASF source (`CDemuxAsf`, vtable 0x82b02ac, `nv_asf_*.cc`): ctl 0x8c, queue 0x2a4, NvPtr bufs 0x30c-0x318, start
  0x338, stream ids 0x340/0x344, packet size 0x350, `NvAsfIndex {ull interval; unsigned count; unsigned *entries}` at
  0x578. No `-fno-strict-aliasing`; `ctl->done` returns `void`; `.set __lshrdi3, FUN_08294fc0`. In `NvAvConf` the audio codec is an enum (its own alias set lets the wave-format loads pass its store), the stream object's stream id and encrypted flag are bitfields, and the byte-array holder reads its pointer through an inline conversion (`nv_asf_src_stream_props.cc`). `nv_asf_src_build_index.cc` picks the stream id with `if (vid) id = vid; else if
  (aid) id = aid; else return 0;`: a ternary or `if (!id) id = aid;` puts `id` in the argument register. Put
  (`nv_asf_src_put.cc`) stores its first release's zero as `m_pT = (T *)(p == 0)` (`movt`) under
  `-fno-thread-jumps`, with an r0 hard-register dummy set after that release and used after `nv_queue_get`. Parked in
  `src/io-media-nvidia/park/`:
  **Hard-parked.** Rounds h2, h4, h12, hp12. `FUN_080ffbc0` (extended stream properties, `nv_asf_src_ext_stream.cc`): 475 of 832 halfwords differ from +0xb8,
  ours 16 bytes short with frame 0xb3c (original 0xb40). The original keeps a second pseudo for `sp+0xa7c` in an extra
  spill slot (0xb30), allocates the copied item before the `memcpy` temporary and hoists more loop-invariant
  addresses into slots 0xb14-0xb2c. `memcpy` stays a call only through an `NvAvItem(const NvGuid &, ...)` constructor
  (or `-fno-builtin`). Item declared outside the loop, `int` counter and `insert(end(), it)` change nothing.
  h12: 184 instructions differ by an alignment-robust count (`out/wip/unpark-iom-h12/ld.py`); an unused
  `char[4]`/`char[8]` local (the ts parser ctor's frame-word fix) at four places is 517-557, `int[1]` no change.
  hp12 (ld.py 184/135 to 161/106): three `"+r"` launders of `size` in the `NvAvItem(const NvGuid &, unsigned short)`
  constructor and an expected-true `r < 0`. A sweep that swapped `id` and `size` in `NvAsfPayloadExt` scored 10 lines
  better and is wrong (`nv_asf_ext_stream.cc` fills `guid` first).
  **Hard-parked.** Rounds h2, h4, h13. `FUN_080fddc0` (read: deliver the held video/audio buffers, trick-play seek loops, then `Process`,
  `nv_asf_src_read.cc`): same control flow, locals (`r`, `t`, `more` declared in that order give the original's
  a94/a98/aa0 slots) and calls, 1384 of 1616 halfwords differ from the frame (0xb64 against 0xb6c). The original
  keeps two more pseudos alive in the video branch: a second copy of `&m_vb` (aa8, used only by the failure path's
  release) and a copy of the SjLj context pointer (b44) instead of the prologue's (b5c); every later region shifts,
  and the audio failure path then no longer crossjumps into the video one. A local buffer pointer, field access,
  `int` flag or return, a `q` temporary for the trick step, inline `Fail()`/`Done()` helpers, an owner struct at
  0x7c with inline calls and the flag sweep (`-fno-gcse` is a no-op here) don't produce the copies.
  h13: a static inline `asf_fail(NvPtr<NvBuf> &, NvAsfCtl *, int)` doing the release and `fail` call is 1398
  (436 by the register-normalised alignment-robust count, against 467); a `NvPtr &vb = m_vb` reference gives the same
  code, and an inline `asf_push` that delivers and releases on failure is 1499.
- CBuffers pool (`cbuffers*.cc`, RTTI at 0x82b0cb4): 56-byte element; field +40 needs its own pointer type so strict
  aliasing lets its load pass the stack store; ctor stores vtable, owner, refs, then the rest in member order; C1
  ctors via `__attribute__((alias))` to the second label.
  `cbuffers_base.cc` (`CBuffers` C2/C1/D2/D1/D0 from 0x8105d00) is the real class: `esize`, `count`, a `delete[]`
  holder (+12, inline dtor `if (p) delete[] p; p = 0`), the queue (+16, built from `&cb` and the count), the queue
  callback (+64, `throw()` dtor) and the mutex (+72); the body of the dtor is `Destroy()`. A dummy first virtual
  keeps the vtable out.
  `cbuffers_heap_get.cc` (`CBuffersHeap::get`, 0x8106f00): the inline get returns its `0x80000012` through an
  asm-laundered local, so gcse can't thread it past the caller's test, and the caller tests `r < 0` first with the
  restore tail as the then-arm. That tail block is then renamed before the allocation arms, as in the original
  (r13 free for the release address). Two empty `asm volatile` after the tail's unlock lengthen `r`'s range so
  global puts `n` in r9 and `r` in r10, and the release block needs no asm use of `n` or `out`.
  `CBuffersFixed::get` (`FUN_08106bc0`) and `CBuffersReference::get` (`cbuffers_ref_get.cc`) match as the client
  file's inline get: `pos` stored before `size`, and `ref` cleared as `*(char **)&e->ref` so the store keeps its
  place after `x36`.
- CCdda (`nv_cdda_*.cc`, `ccdda_refcount.cc`, vtable 0x82b0d80): sink 28, NvPtr device 36, audio queue 40, TOC at 80
  (`long long` total, `vector<long long>` starts at 88/92/96), conf 0x8c, open 0xec, track 0xf0, start 0xf4. The vector
  bases come from a libstdc++-style iterator `explicit It(long long *const &i)`; `-fno-strict-aliasing` in ops/track.
- `nv_cdda_set_conf.cc` and `nv_cdda_close.cc`: the scope stores `what` and `id` before the tracer pointer only when
  the pointer is stored as an `int` in the scope's constructor body (`*(int *)&n = (int)nn;`).
- Parked **Hard-parked.** Rounds h2, h4, h8, hp12. `park/nv_cdda_configure.cc` (`FUN_0810ab40`, id 3: demux configure/info, track check, audio conf, queue
  start, `PlayTrack`), 285/1024 after the head matches: the `GetConf(&conf)` call loads the vtable before the `0x8c`
  spill store in the original, and the reset tail reloads `this` twice (into r4 for `&pos`, into r0 for the float
  stores) with 0.0f first in the pool. Store-order permutations, an inline reset helper, a C-style vtable, a
  union-held demux pointer (as in `nv_cdda_ctor.cc`) and the usual cse/ifcvt flags don't get there.
  hp12: the generic sweep took it from 222 to 173 ld.py lines (an `r` launder dropped, plain `NV_FAILED(r)`); left
  are store order around the float zero stores and the `this` reload bases.
- libstdc++ template instances (`ccdda_refcount.cc`, `nv_dev_factory.cc`) match with the real 3.3 headers (`-nostdinc`
  plus relative `-I`) as labelled members of a struct derived from the std type with the library body copied in; an
  empty `__asm__ __volatile__("")` after a call blocks an unwanted tail call (also the CBuffers D1 dtors).
- CNvmRenderManager (vtable 0x82b143c, `nv_render_mgr*.cc`): IPC ctors/dtors store literal vptrs (d_082b13f8,
  d_082b1cd4). `nv_render_mgr_zoom.cc` (0x810f300, IPC custom zoom): the by-value rect is copied word by word
  through `int` pointers, so each load waits for the store before it; a struct assignment (or `memcpy`) batches the
  loads, field-wise copies through `NvRect` pointers keep the registers but still hoist two loads. **Hard-parked.** Rounds h2, h4, h8, hp27. `FUN_0810e620`
  (SetOutput: checks, trace prints of the output config, `create` with the `NvRenderCb` base and the rect size by
  value, then `set_mode` with a 56-byte mode struct; `park/nv_render_mgr_output.cc`, first draft, 1536 of 1600
  bytes): the original returns through one epilogue after the `set_mode` call (`0x8000000f` loaded before the
  `bt`), spills `&c->aspect`/`&c->refresh` (frame 104 against 100) and keeps `this`/`c` in r14/r10 (ours r10/r9);
  ours duplicates the epilogue for the first return. One combined `if` for the four checks is no closer. The
  mode struct is zeroed from +12 and then assigned (`= {1, w, h}`), the monitor maps 0-3 to 1, 2, 3, 0.
  hp27: strict aliasing is 588 (from 559); a virtual base on `NvRenderCb` under `-fno-strict-aliasing` is 556, on `CNvmRenderManagerBase` 559.
- NvHmsf time (`nv_hmsf_time.cc`, 150 frames/s): `operator+`/`-` inline the default ctor while it is also emitted out
  of line, reproduced with a tag ctor `NvHmsf(Zero) { Set(0,0,0,0); }`; `==`/`!=` share a `bool r = false; if (...)
  r = true;` helper. Files whose functions are all mangled members define the layout names with global `.set`, and are
  checked with `AH_FN=<mangled> out/ah_ms.sh` (first.sh finds no layout function).
- NV demux core (`nv_dmx_core.cc`, `nv_dmx_close.cc`): **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_08113d40` (open, `src/io-media-nvidia/park/nv_dmx_open.cc`):
  flat init of ~50 fields; the original saves r8-r12 and uses three zero registers. Source in its emitted store order is
  closest (221 normalized lines).
  AVI parse/index (`nv_dmx_parse.cc`, `nv_dmx_idx_*.cc`): ctl 0x46c, need 0x470, state 0x474, rate 0x48c, dur 0x49c,
  idx 0x93c (20-byte entries), per-stream lists 0x958-0x978; the ctl-seek helper is a `static inline` per file. The
  need inline (`nv_dmx_parse_hdr.cc`) tests `r == 1` after the `if (c)` call, outside it. Parked in
  `src/io-media-nvidia/park/`: **Hard-parked.** Rounds b28, b34, b38, b40, hp3, hp14, hp22, hp27. hp22: hp18's flag sweep (draft, asm-free and expect-free) and a virtual base on `NvDmxCtl`/`NvDemux` pads (35-75) move nothing; no twin above 0.30. hp14: the draft with `i[0] < d->cnt[0]` (cmp/hs) and the `k` asm uses is 46: the init loop then differs only in `k` (r2) and the `16 + 8k` address (r10) swapped against the original's r10/r2, plus the first store's slot in the schedule. `FUN_081144a0` (`nv_dmx_idx_merge.cc`, 36 with an asm use of `k`): the merge loop's test is `i[1] <
  d->cnt[1] && d->cnt[0] > i[0]` (59 before); left the init loop's counter (r10 against r7) and copy scheduling.
  `2 > k` init loops, `int`/`unsigned` counters, element pointer locals and init store orders don't help.
  The original's init counter is in r10 and `j` in r11 (call-saved); one `k` for both loops (57), the init loop
  counting with `j` (262-270) and `i[0] < d->cnt[0]` back (69) are worse. b28 (without the asm use, 48): a
  do-while init, `k` declared at the top, `j` before the arrays, a `while` with `j++` in the body, an `unsigned *`
  per entry don't change it; `j` set in the `for` or after the init loop 262, an entry pointer for `d->idx[j]` 271.
  b38: the original's init counter shares r10 with the delete loop's counter (both call-saved, `j * 20` in r10
  between), as if one `k` served both loops: one `unsigned k` without the asm uses gives `k` r10 and `d` r9, but
  the init loop's constants then move up one register (0/1/-1 in r5/r6/r7:r8 for r0/r4/r5:r6), 57, which a
  6-round statement hill-climb, `j`/`k` declaration places and init store orders don't move; `k` set before
  the `new` call 66, an r10 hard-register `k` loses strength reduction (295). hp3: without the asm uses the init
  loop's schedule matches and only its registers differ (`k`, the `8 * k` offset and the `i` pointer in r7/r2/r3
  against r10/r3/r7; global gives them the next free register in r1, r2, r3, r7 order, so in the original
  something else holds r2 there, and the address reload then renames into r2); `total` kept live past the loop
  takes a call-saved register instead (89). `i[0] < d->cnt[0]` gives the original's `cmp/hs` merge tests but
  moves the copy block's constant 20 out of r0 (47); `!(i[0] >= ...)`, `!(d->cnt[0] <= ...)` and
  `-fno-thread-jumps`/`-fno-cse-follow-jumps`/`-fno-if-conversion` don't change either form.
  hp27: strict aliasing alone is 35, an `NvDmxCtlVt` virtual base 35, an `NvVB` in `NvDemux`'s pad 75, the asm-free draft 48.
  `FUN_081148e0` (6848 bytes, still no draft): the AVI header parser, chunk by chunk through `RIFF`, `LIST`, `avih`,
  `strh` (`vids`/`auds`), `strf`, `dmlh`, `JUNK`, `movi`, `idx1`, `indx` and `ix00`/`ix01`, reading through
  `nv_dmx_read32` (56 calls), `read16`, `read8` and `read`, with `0x8000000a` for malformed input.
  **Hard-parked.** Rounds h2, h4, h8, hp24. hp24, 227 (was 251): the launder sweep put two `"+r"` launders on `vpos` and one on `vi`. `FUN_081168e0` (seek: per-stream target frames, keyframe search in the index, matching audio chunk, ctl seek;
  `park/nv_dmx_seek.cc`): 349 of 720 halfwords, same size and block layout. The `seekable && t > e` test must be
  nested `if`s (`&&` gives a `negc` flag). Left: the `back` flag takes r12 and `prev` (the stop flag reused for the
  old video frame) the @40 slot, the original the other way round; declaration order, `bool`, a separate stop flag
  and `__asm__ volatile ("")` positions don't swap them. The `r >= 0` after the ctl seek is `~(unsigned)r >> 31`
  (`not; cmp/pz`, 349 off); the success block still lands after the branch instead of falling through.
- NEDL IPC capture server (`NvIpcCap`, `nv_ipc_capture*.cc`): plain `if (nv_trace_guard == 0)` (no expect) on the
  trace guard; `long` fields where the original hoists their loads above `int` stores. Init and Close
  (`nv_ipc_capture_init.cc`) set the 0x1e4 handlers through an `NvIpcNtf *` local (all of them land before the
  0x1fc ones) and zero the IPC messages with `__builtin_memset` after `int h = 0`, the message's last word `long`.
  AcquireCaptureUnit (`nv_ipc_capture_acquire.cc`) writes `has_a` through `((NvIpcBlk *)((char *)this + 124))`, which
  reloads `this` from its slot as the original does, where a `blk` pointer local is spilled and reloaded.
  Parked in `src/io-media-nvidia/park/`: **Hard-parked.** Rounds h2, h4, h8, hp12. `FUN_08110fe0`
  (LayerAcquire, `park/nv_ipc_layer_acquire.cc`, 378 normalized lines of 816): `st.h1`/`h2`/`ps.id` from the
  request, a `{-1, -1, -1, 0}` surface config passed by value to display slot 2, `shm_attach`, the per-buffer
  layer queries (40-byte records at 0x13c), `shm_get` and one `shm_cmd` per buffer. Members through `this` (no
  `blk`/`st`/`ps` pointer locals) give the original's `this` r9, request r10; left: the original keeps the
  `nv_trace_print` address in r13 from the first print into both early error prints (one shared tail) and its
  frame is 28 bytes against 32. The placement-new `NvTraceInit` gives the same code.
  hp12: `ps.id = req->id` one statement later, 326 to 323 ld.py lines.
  **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_08111f20` (SwitchSource, `park/nv_ipc_switch_source.cc`): the original reloads `busy` (0xe0) after the
  `c.pal` block and keeps a dead `c.x0` store. The unit's linkonce tail (0x81126c0-0x8112d80: render manager tcf, inline dtors, `-4` thunks, the
  `CNvQueue<NvVideoIpcPacket>` ctor/dtor and `CNvWorkerThread<NvVideoIpcPacket, 32>` D1/D0) matches as plain C
  functions plus templates (`nv_render_mgr_thunks.cc`, `nv_video_ipc_queue.cc`, `nv_video_ipc_dtors.cc`). Still
  asm: `CNvVideoIpcThread` (`CNvWorkerThread` at +4, private) C2/C1 0x810f420/0x810fa40; its D2/D1/D0
  (`nv_video_ipc_thread_dtor.cc`) give the class layout.
  **Hard-parked.** Rounds h2, h4, h13, hp12. Parked draft `park/nv_video_ipc_thread_ctor.cc` (same size and call sequence; config copy at 0x78 with its
  buffer, video format at 0xbc, profiler names via `m_trace`): the original spills `this + 0x78` twice (one copy for
  the buffer swap, one for the `memcpy`), ours once, which shifts every later stack slot; it also re-reads
  `m_trace.tracer` after the 0x120-0x138 zero stores where ours keeps the call result. Inline `Alloc`/`CopyData`
  helpers and `operator=` don't give the second copy. Swap and flip sweeps: `nv_video_ipc_thread_ctor.cc` 487 to 442.
  h13: an inline `void Copy(const NvVideoIpcCfg &o) { buf.set(new char[o.size]); memcpy(buf.p, o.buf.p, size); }`
  called from the copy constructor's `if (o.size)` gives the original's four slots (60 `this+0x78`, 64 Copy's own
  `this`, 68 `&o`, 72 the `new[]` result) and the `memcpy` operand loads, but scores 470 against 442: the field copy
  above it schedules differently (the original copies `e` first) and the later slots still differ. A `volatile` read
  of `tracer` or a memory clobber before `m_trace.Init()` (to get the original's reload after the 0x120 zero stores)
  is 499-508. `self`/`NvBuf &` locals, `new char[size]`, `memcpy(..., o.size)` and the field copies as assignments
  don't help (`out/wip/unpark-iom-h13/ipc_copy.cc`).
  hp12: a `"+r"` launder of `m_if2`, 428 to 422 ld.py lines for both constructors.
- CNvAsfParser (`nv_asf_parser*.cc`, `nv_asf_type_data.cc`): stream +0, state +4, pos +8, callback +16/+20, buf/size
  +24/+28, cur +36, data start +64, packet flags/min/max 0x108-0x110. GUIDs are `d_082b1ea3 + 1 + 16 * i`; two compares
  against neighbouring GUIDs need separate `.set` symbols or GCC shares one base. Parked in
  `src/io-media-nvidia/park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_081176c0` (Seek, `nv_asf_parser_seek.cc`, 83): `max_packet != sz`
  (98 to 86) and no `if (r < 0) return r` in the end-of-data arm (the original threads that arm's test into the
  shared one). Left: registers of the hoisted 64-bit pairs and the modulo's scheduling (`sz` copied twice from
  r3 in the original); a 64-bit `off` local, `base + 50`, a `const` base, `st` before the seek and other
  `min`/`max` test spellings don't help.
  The LE field reader `Get(p, v, n)` needs `n` as a parameter (`cmp/hs`) and `__attribute__((always_inline))` on a
  separate declaration once used three or more times. libgcc helpers are called by their own names.
  Object parsers whose original copies the object pointer before the last field `add` take it as `T *const o`
  (`nv_asf_codec_name.cc`, `nv_asf_content_desc.cc`, `nv_asf_guid_name*.cc`); extended content
  (`nv_asf_ext_content.cc`) has `__builtin_expect(r == 1, 0)` on its first test. The template reader inlined by
  `Read(T &)` takes the size first, `NvRead(sizeof(T), cur, v)`: with the size last the `mov #2,r0` of a u16 read
  into a stack local comes after `&v` (`nv_asf_priorities.cc`, `nv_asf_bitrate.cc`; the matched object parsers give
  the same code either way); the object after the bitrate one also takes `*const o`. `-fno-regmove` fixes objects whose original computes a field address afresh for the last call
  (`nv_asf_obj_bytes.cc`).
  **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_0811be40` (extended stream properties, `nv_asf_ext_stream.cc`, 52): size and flow match. The flags go
  through a whole `NvAsfStreamFlags` copy (`fl = o->flags; fl.x = ...; o->flags = fl;`), which stores after the `o`
  reload like the original. One `unsigned i` for both loops gives the original's r12 counter and r11 offset givs;
  left: the `&ext_count` pointer (pseudo 662, 7 refs over 285 insns, last in global's order) takes r12 and `i` (10
  over 454) r10, the original the other way round, and the name count loads after the `names`/`exts` stores (the
  original loads it first). Runs of 1-240 empty asms in the name loop, an `ec` pointer local (plain or pinned to
  r10) and `i` pinned to r12 (breaks strength reduction) are no closer; earlier a `unsigned short &` or a
  `name_count` local, an `ext_count` size temporary, `!=` loop tests and pointers to `stream` or `flags`. The tail
  needs `rem` recomputed after the stream-properties block and the parser's position as `unsigned long` (its own
  alias set, so the `has_props` store doesn't order it). Bitfields as direct members, plain `f >> n` assignments
  and other `Alloc` size/store orders are no closer, nor are `n > i` loop tests (54-56), per-loop `unsigned i`
  (60) or element pointer locals in either loop. The swap is global-alloc priority (`.lreg`: the pointer 7 refs
  over 285 insns, `i` 10 over 454): an `__asm__ volatile ("" : : "r" (&o->ext_count))` at the top of the second
  loop raises it to 9 refs and gives it r10, but `i` then takes r11 ahead of the offset givs (55); asm uses of `i`
  at every position, alone or paired with the pointer use (1681 pairs), and `int`/`long` counters stay at 52 or worse.
  The u16 readers (`nv_asf_parser_wchars.cc`, `nv_asf_parser_wstr.cc`) take the size-first `NvRead`, a written-out
  `unsigned short` specialization of `NvPutSwapped` (`q[0] = b[1]; q[1] = b[0];`, unrolled in the original), and
  ReadWChars counts down a copy of `n` taken before `Need`. ReadQWords (`nv_asf_parser_qwords.cc`) is the
  swap loop written out in the function, not called through an inline template: the inline's parameter copy
  left an entry `r0 = n` copy chain whose rename took tick 0 (cprop then deleted it), so the loop `Need`
  address took r8 over r2.
- NV ES demux (`NvEsDmx`, `nv_es_*.cc`): `NvEsInfo` (88 bytes) at 0, name 0x58, need_hdr 0x70, mode 0x84, per-stream
  obj 0x90, rate 0xa0 (float), type 0xa8 (5 = closed), eos 0xc0, pos 0xd0. `Reset()` needs `throw()` or the ctor gets
  SjLj. Read (`nv_es_demux_read.cc`) needs `__builtin_expect(need_hdr != 0, 1)` on both flags, or `p` and
  `this + 64` swap r8/r9.
  Seek (`nv_es_seek.cc`) takes `NvEsDemux *const d`; MP4 track select (`mp4_select_tracks.cc`) has
  `__builtin_expect(mp4_track_count(f, &n) != 0, 0)`.
  **Hard-parked.** Rounds h2, h4, h8, hp12. `FUN_081212c0` (probe: open, per-track type/scale/duration/fps, `NvEsInfo` fill, SPS flags,
  `park/nv_es_probe.cc`): block layout and the case order match, 394 of 880 halfwords from register allocation (437 before
  `-fno-strict-aliasing`).
  The original keeps `&dts` in r8 across `__udivdi3_i4` and the second sample count and spills `&rate[slot]`
  (frame 124); ours leaves the `&dts` pseudo (3 refs) unallocated and gives r8 to `&rate[slot]` (4 refs), frame
  120, and every spill slot from `&rate` on is 4 lower. No `__asm__ volatile ("")` position changes the frame; a
  `u64[1]`/`u64[2]` for the timestamps, a `float *` for the rate slot and a temp for the sum don't help. Also
  open: the fail path's `bt` to the `r ? 0x8000000a : 0` test where ours has `bf` to the return (every `if`/`goto`
  form and `__builtin_expect` tried). Typed `Mp4Track *`/`Mp4Media *` locals let the `d->file` load schedule above
  the zero stores; `__builtin_expect` on both `ntracks == 0` returns shares the epilogue; `dur + dts` in both
  sums and `(p[2] & 0x80) != 0` for the first SPS flag. Swap and flip sweeps: `nv_es_probe.cc` 394 to 357.
  hp12: `"+r"` launders of `trk` and `slot`, 276 to 257 ld.py lines.
- CNvMpegPsParser (vtable 0x82b2378, `nv_mpeg_ps_parser_*.cc`, `nv_ps_parser_*.cc`): sink at 0x190, state 0x198, input
  buffer 0x1a0 (0x800), 64-bit times 0x9bc-0xa04, video streams 0xae8 (8 x 32), audio 0xbe8 (28 each). Parked:
  **Hard-parked.** Rounds h2, h4, h8. `FUN_081229c0` (Process: sink seek/size, the state switch 2-8 with inlined Restart, GetNeed/read/Feed loop,
  `park/nv_mpeg_ps_parser_process.cc`): first draft, ~80% normalized (1358 with `rate > start`); frame 52 against 60, and the first seek's
  failure test is a `shld` in the original (`NV_FAILED` as `(unsigned)r >> 31` folds to `cmp/pz` there).
  **Hard-parked.** Rounds h2, h4, h8, hp27. `FUN_081235e0` (time seek: rate estimate, coarse sink seek, then Process loops stepping back and forward until
  the time is within reach, `park/nv_mpeg_ps_parser_seek_time.cc`): ~58% normalized (1559 after `end` operand flips). The original spills `this`, `a` and `t` to
  @0/@4/@8 in a 128-byte frame and places the epilogue after the `xa18` path's `return 0`; ours keeps `this` in r14
  (144 bytes) and returns early. Expected-false entry checks move the two error returns out of line as in the
  original. Swap and flip sweeps: `nv_mpeg_ps_parser_seek_time.cc` 1558 to 1554.
  hp27: strict aliasing is 1529 (from 1524); a virtual base on `CNvMpegPsParser` or a pad of `NvPsFlags`, strict or not, stays 1524.
- NvMpegPsStreamParser (inner parser at +4 of CNvMpegPsParser, `nv_ps_stream_*.cc`): Feed (`nv_ps_stream_feed.cc`)
  is `void` and takes the caller's `(long long off, void *cur, int seq)` (the process draft's prototype) for the
  stack arguments, stored `need, seq, off, cur, buf, size`, with `if (!mode) Parse(); else ParseBuffered();`.
  Layout: start 88, end 92, cur 96, need 40, code 0x120, hdrlen 0x126, PTS 0x128/0x12c, DTS 0x134/0x138.
  ReadPts (`nv_ps_stream_pts.cc`) has `__builtin_expect(..., 0)` on the first marker-bit test.
  `nv_ps_stream_mpeg1_header.cc` (MPEG-1 header, 0x8129900): the stuffing loop is a rotated `while
  (NV_SUCCEEDED(r = Peek8(off, &b)) && b == 0xff && n <= 15)` and `hdrlen` is set in an `if`/`else` (the
  `?:` form reloads `r` and drops the `shld` test). Parked:
  **Hard-parked.** Rounds h2, h4, h8, hp12, hp18. `FUN_08129120` (PES header: MPEG-1/2 header by `x148`, the SCR trace, SCR/PTS clock bases at 0x14c-0x184 against
  the file offset at 56, `park/nv_ps_stream_pes.cc`): block layout matches, ~480 of 864 halfwords from scheduling
  and registers of the DImode maths. Found: `int k = 4; cur[k]`, `int ret = 0; if (!priv) ret = r;` for the
  failed-header return, `x15c ? x15c / 27 : 0` (its join makes the `x17c` reload), `x184 < p`. Left: the
  `0x8000000a` default return is speculated before the `x148 == 2` branch by ce2 (`find_if_case_2`; the original
  keeps it out of line), and the `t >= x174 ? t : 0` select of `x160` (a `v = 0; if (...) v = t` form gives the
  original's zero-then-copy but shortens the code elsewhere).
  hp12 (ld.py 358/130 to 234/113): the clearing stores in the order `x128, x134, x12c, x138` (the original stores
  `x138` first after scheduling; a permutation of the run found it, adjacent swaps did not) and three
  `__builtin_expect`s (`x174 == 0` true, `v` false, `Time()` true). The default-return speculation stays with a
  `switch`, `!= 2` arms, a `goto` to a label after the final return, `r = K; return r;` and `-fno-if-conversion2`;
  `-fno-if-conversion` is 290.
  hp18 (ld.py 234/113 to 267/64, raw worse only from `this` in r12 against r10): `-fno-if-conversion` gives the
  dispatch exactly (the `Mpeg2Header` address hoisted over `bt` by ce3 after crossjumping, the default out of line).
  Then: `unsigned d = x15c` read with `s` and nested `if (s == 0) if (d == 0 && ...)` (the load sits in the first
  test block, reused after the `__divdi3`), `v += q` with `long long q = d ? d / 27 : 0` separate (fold distributes
  `a + (c ? b : 0)` into the arms, and the separate join makes the `x17c` reload), `if (v >= x174 && (v = x17c + (v -
  x174)) != 0) x174 = v; else x174 = 1;` (the original jumps from the `v >= x174` test straight to `x174 = 1`; gcse
  jump bypassing does not see through the DImode zero), and the `Time()` test as a macro on a local, `long long u =
  x12c * 100 / 9; if (NV_PS_TIME(u))` (fold pushes `!= 0` into the `?:` arm and makes `x17c != x174 - u`, which
  an inline method's return variable hides; `__builtin_expect(Time(), 1)` also truncated it to 32 bits). Left:
  `this` in r12, the `x160` zero-then-copy (`mov #0,r2; mov #0,r3; bf; mov r0,r2; mov r1,r3`: a separate local, a
  store-then-overwrite and `if`/`else` are 69-85), and the first pool's entries. With if-conversion on, the same
  source is 214/107: `this` takes r10, the dispatch speculation returns.
  A `shld` test outside a loop also survives when CSE reuses the known-zero result as a later `0`
  (`id2[0] = 0`, `short w = 0`), which needs an unbroken CSE path from the test (`nv_ps_stream_video.cc`).
  **Hard-parked.** Rounds h2, h4, h8. `FUN_08127a40` (private stream 1 dispatch, `park/nv_ps_stream_private.cc`): layout and code match, 326
  halfwords apart from register choice. Every exit goes through one result variable that the original keeps in
  r2 (`mov r2,r0` before the epilogue) and ours in r0; global gives it r0 ahead of the call-result variable `r`.
  Single `skip:`/`out:` labels, `rc` for the call results, tail spellings and an expect sweep didn't change that.
  `sub != id2[1]` gives 324 (a one-at-a-time operand flip of every compare).
  `en[1]` takes its `mov.w #0x10c,r0; @(r0,r10)` form from `en[slot]` with `int slot = 1`; `x0f0[1]` gets the
  `r0` form without it.
  **Hard-parked.** Rounds b23, b24, b26, b35, b36, b38, b39, b40, hp1, hp14, hp19, hp22, hp27, hp32. hp32: the clear's
  zero spelled as an `info` word, `v - v`, `v & 0`, `l * 0`, a char/unsigned/long/pointer zero, an r1-pinned zero
  and a `short k` all stay at 5 (cse folds them to the same constant), as does a `"+r"` sweep. hp22: `NvPsOwner` as a real class (`owner->Audio(...)`, slot 3), with and without a virtual base, is the same 5; the draft without its asm lines is 11, also without the `k` offset 42 and without expects 138. hp19: `NvAudioInfo info = {0};` and `= NvAudioInfo()` clear the struct exactly as the memset does (5, with `info.bitrate = l` after the clear in the original order; 7-9 moved earlier); `{0, 0, 0, 0, l}` initialisers are 49-410, per-field zero stores 101 and a copy of a static zero struct 405. hp14: the memset's alias-set-0 stores keep every memory op of the block in RTL order, so the chains close lo, hi, clear, `l` and are renamed `l`, clear, hi, lo. With regrename's pick (lowest tick, own register excluded) the clear gets r13 only if r2 and r5 are both unavailable to it: hi pre-rename in r2 and still live, and the clear's zero in r5 pre-rename, set before the `@16` store. Split memsets and `long long` stores in every order with the clear and `l` (180 each, 5-49), asm-laundered zeros (29) and r1-r13 pinned zeros, plain or set by an asm `mov #0` (44-73, the pin moves other blocks), don't give that. hp1: the binary's per-file flag variants (`-fno-strict-aliasing`, `-fno-optimize-sibling-calls`, `-fno-regmove`, `-fno-gcse`, `-fno-cse-skip-blocks`, `-fpcc-struct-return`, no `-frename-registers`) singly and in pairs are no better (5). b40: writing out the `NV_FAILED`/`NvChk`/trace-getter inlines (all 31 subsets) stays at 5 or worse (195-272). `FUN_08126f40` (audio packet handler, `park/nv_ps_stream_audio.cc`, 5 of 528): `x0f0[1]` read and cleared as
  `*(int *)((char *)this + k)` with `int k = 0xf4` gives the original's `mov.w #0xf4,r0; @(r0,r11)` twice (43
  to 17; `int &pend` and `volatile` forms keep a base register). The
  format test needs the body inside `if (fmt == 9 || fmt == 2 || fmt == 5) { ... } return Skip();` (then `movt;
  or`), `x16` read through `int &fmt`. The `x0f0[1]` value is an r7-pinned local that the `x128 || !x0fc[1]` block
  stores as its zero (`x0fc[1] = v`, 16 to 10), the mask is `int m = 0xffe6; m &= w;` (8), and the info block is
  memset, `unsigned l = limit`, the clear, `int ff = fmt`, `info.bitrate = l` (5). Left: the memset's DImode
  zero and the clear's zero swapped (r13/r2 against r2/r13): the clear's zero has the shortest life, so
  local-alloc gives it r1 and `l` r2, and regrename then hands the clear r2; the original's pre-rename clear zero
  was r2. Every order of the five statements, aggregate or value-initialised `info`, a `z` zero (laundered or
  pinned r0-r14), pins of `l`/`ff` and clobbers before the block don't swap them.
  b23 tick replay: the block renames `l`, clear, hi, lo in that order, and the clear only reaches r13 with r2 and r5
  both unavailable (r2/r5 dummies over its range do that, 41), but then r13 is ticked before r5 and r2 and the
  Time() block further on picks r13 where the original has r5/r2. The original's order needs the clear renamed
  after both memset halves: its store before the second DI store, or in a block of its own that merges later.
  Clear-first orders give the right registers but sched2 issues the clear first (9-11); `if (v)`/`if (x128)`
  guards, `v - v` zeros and a real virtual `audio` are no closer. b24: the memset as two copies of an
  `unsigned long long` zero kept open by an asm use after the clear (93), an asm use of a `0` after `ff` (28), and
  pointer-before-value stores or an asm use of any local after any statement (5) don't swap them.
  b26: a clean rewrite in the matched Video handler's shape is 443; `x0f0`, `x0fc` and `en` as named fields
  instead of arrays stay at 5 (103 without the `k` offset). b35: `nothrow` on each callee, or on all, stays at 5.
  b36 (`-dn`): the block's initial ticks are r5 52, r2 53, r13 20 older still; the original's picks need the
  `@8/@16` zero renamed first (pre-rename r2, so r5), the `@4/@12` zero next (r2) and the clear last (r13), so the
  clear's store must close before the second DI store. The memset split 8+8 or 12+4/8 around the clear (`memset
  (&info, 0, 8); l; clear; memset(+8, 0, 8)`) gives the clear r13, but the pair then comes out r5/r2 and sched2
  issues the clear before the second pair (8-10; 12+8 gets all three registers right but keeps an `@20` zero, 26).
  b39: the replay confirms it: renaming the two memset zeros before the clear (the clear's store closing first)
  gives all three picks; no block move or dropped chain does. Return-type toggles of every callee stay at 5.
  A `"+r" (z) : "r" (l)` tie on the clear's zero, an asm-laundered `l`, and a true hard-register `"=r"`
  r13 clear zero (72) are no closer.
  hp27: strict aliasing alone is 5; virtual bases on each struct stay 5.
  The `mov #-31; shld` tests come from a bool inline (`NV_FAILED(r) { return r < 0; }`, `NV_SUCCEEDED` adds the
  `not`) inside a loop: loop.c hoists the `-31` into a register before combine, which then can't fold it to
  `cmp/pz`; the same inline outside the loop gives `cmp/pz` (`nv_ps_stream_seq_header.cc`).
  Without a loop, an `NV_FAILED` on the test before it does the same: CSE reuses that test's `-31` register across
  the block boundary (`nv_fsr_open.cc`, whose earlier test folds to `cmp/pz` while the later one keeps `shld`;
  `nv_ps_stream_mpeg2_header.cc`, `nv_ps_stream_find.cc` with `!NV_FAILED` in its loop condition); the
  `mov #-31` can still sit right before the `shld`.
  `nv_ps_stream_parse.cc` (Parse loop, 0x81263e0): a `while (NV_SUCCEEDED(r = Sync()) && (code = p->code) != 0x1ba
  && code != 0x1b9)` loop, which `expand_end_loop` rotates so the switch and its arms come ahead of the Sync block
  in regrename's walk, and an `int` Skip (its `r0` call address can't be renamed).
  **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10. `FUN_08126220` (Flush, `park/nv_ps_stream_flush.cc`): 82 of 224 halfwords. The `x148` switch
  matches with `case 0: default:` (the `x148 == 2 ? 9 : 7` inline in its own arm). The original computes `this+64`
  into r9 between the trace call's argument loads and keeps it for the `x64`/`state` stores; a reference to `x64`
  taken before the call moves the add there but into r11 with an extra r12 save. References to `remain` or
  `state` and store-order permutations of the zeroing block were no closer.
  **Hard-parked.** Rounds h2, h4, h8, hp12. `FUN_08126560` (ParseBuffered state machine, `park/nv_ps_stream_parse_buffered.cc`): 520 of 1264 halfwords, 63
  lines, same size. Case order 2 (falling into 1), 1 (local-buffer copy and the start-code loop, `0xba` first),
  3, 4, 5-7, 8-10 gives the original's block layout. Left: the DImode `Time()` product of cases 8-10 is live from
  entry and takes r12:r13, so `r` goes to r14 against r12, and the `q`/`id` spill slots land at @12/@16 against
  @4/@8. No single `-f` flag, other case orders, a `tloc` temporary for `Time()` (gives `r` r12 but shifts the
  rest) or an `unsigned long long` product help.
  hp12: `long size` (alias set), `end <= cur`, launders of `cur` and `state`, 464 to 437 ld.py lines.
  **Hard-parked.** Rounds h2, h4, h6, h7, h8, h10. `FUN_08125820` (Parse, the `mode == 0` path of Feed: TS check, Sync, pack/system/audio/video start codes,
  `park/nv_ps_stream_parse_direct.cc`): 175 of 592 halfwords (258 without pins), block layout and jump table match. Needs
  `NV_FAILED(r)` as `__builtin_expect`-free `(unsigned)(r) >> 31` (the hoisted `-31` in r8) and
  `!NV_SUCCEEDED(r)` with `__builtin_expect(~(unsigned)(r) >> 31, 1)` for Sync (`not; cmp/pz`, failure out of
  line), and the audio BE32 read as an inline `Read32(p, &x168)` with an expected-false `p + 4 > end`. Left: `r`
  takes r0 and pushes the return pseudo to r1 (`mov r1,r0` before the epilogue; the original copies the
  SystemHeader result to r2 and returns in r0); a separate variable for that result doesn't help. The `code ==
  0x1ba` load goes to r14 against r4, and the audio/video blocks' zero/one constants and `x12`/`x20` stores are
  scheduled differently. Greedy hard-register occupation pins (r0, r3, r2, r8, r11 dummies) take it to 175; a
  separate `SystemHeader` result pinned to r0 or laundered before the return costs 9.
  Swap and flip sweeps: `nv_ps_stream_pes.cc` 480 to 417.
  Swap and flip sweeps: `nv_ps_stream_parse_buffered.cc` 515 to 513.
- CNvH264dec (`nv_h264dec_*.cc`, vtable d_082b29cc; bases at 0, thread +4, interface +68): owner 72, decoder 76,
  event 80, free queue 88, message queue 92, params[11] 0x8c, flushing 184. `__builtin_memset` on params gives the
  alternating zero stores; queue instances want `q->buf[q->wr] = *v; q->wr++;`. **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_0812ad20` (SetParam,
  `src/io-media-nvidia/park/nv_h264dec_set_param.cc`, 56 of 176, the decoder a real class with `void attach`
  and `int release`/`set_param` virtuals): the shared out-of-line 0x8000000a return comes
  from `__builtin_expect(!dec, 0)`. Left: the original computes `this + 64` and `created = 0` in the head, before
  the `i == 0` branch (an edge insertion), and keeps `this` in r11; ours computes the base at its uses and swaps
  r11/r12. With gcse on it is 73; `bool created`, the expect forms and a `dec` local don't help, nor do `j < 11`/
  `11 > j`/`10 >= j` loops, `j` declared at the top, `10 < i` and `created` after the range test.
  b24: an asm use of `created` after the create arms gives 56; with `-fgcse` the same sweeps (real virtuals,
  pointer-before-value, asm uses) reach 57. Under gcse the create path recomputes `this + 64` at the join, where
  the original's PRE moved it into each predecessor (head, `params[0]` test, create path).
- DVD IFO attribute accessors (`dvd_attr.cc`): an `add #1` base before an `i*3` index needs a real array member
  (`p->e[i].b`). MP4 (libisomediafile) track helpers (`mp4_track_*.cc`): an unused stack slot is reproduced with an
  unused local and `__asm__("" : : "m"(x))` after the call.
  The library is err/goto-bail C; split parameter checks (`if (!t) return -2; if (!a) return -2;`) give the branchy
  form, `||` gives movt/or; `-fno-strict-aliasing` for load-before-store order. Parked: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_0812d2c0`
  (`park/mp4_track_add_udta.cc`): the original's `!a && !b` is `movt; movt; and; tst`, ours folds it (`(a == 0) &
  (b == 0)`, `int`/`u32` `z`, `z &= !b`, an `else` arm instead of `goto mdat` and split parameter tests don't
  keep the `and`), and it keeps `t` in r8 and `n` in r9, ours the other way round;
  `mp4_open.cc` and `mp4_open_avc.cc` take their a/b parameter registers from a volatile `__asm__ ("" : : "r" (b))`
  after `init(0)`; `mp4_track_map_time.cc` has one on `time` before `mp4_track_media`.
  The library (0x812c000-0x8130900) and the plain-C reader/file layer above it need `-fno-optimize-sibling-calls`
  (no sibcalls in the original except the 0x8130de0 wrapper) and often `-fno-strict-aliasing`. Parked: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11, m12, hp6, hp23, hp29. `FUN_08130b80` (audio info,
  `park/mp4_stream_info.cc`: fresh zero on the
  "neither" path where ours stores the known-zero `err`; a hard-register zero is CSEd back to it, and expect or
  nesting on the `err` test and the single `-f` flags don't help; a `switch` on the type takes it from 85 to 76 and
  the default arm's zeros written bitrate, channels, frame, rate (18 of the 24 orders) give the original store
  order (72); left are `err` in r6 against r7, the fresh zero and the AMR arms' renames, and the `@(4,r9)` store
  sinking into the join; `err` declaration order or type, an `if`-set -2 and `!= 0` tests don't move them; a
  second pointer `q` for the DSI bytes and `err` pinned to r7 take it to 52, greedy pin stacking on top doesn't; hp23: the draft without its pins is 65, with `mp4_video_info.cc`'s `-fno-optimize-sibling-calls` 27; hp29: the virtual-base sweep, strict (57 without) or not, stays 27), **Hard-parked.** Rounds m3, m5, m6, m8, m9. `FUN_0812ea20` (`park/mp4_rd_fill.cc`, `r->idx == r->count` 104 to 103: compare operand order and 64-bit maths
  scheduling; 91 once the reader init left the file), **Hard-parked.** Rounds m3, m5, m6, m8, m9. `FUN_0812f080` (`park/mp4_rd_read_prev.cc`: duplicated `*flags` reload).
  Audio info (`mp4_track_audio_info.cc`) needs `-fno-force-mem` (with `-fforce-mem` `err` and both stack parameters
  take other registers). Under it `x->f & m` expands with the register first (`tst r3,r0`); a block-local `u32 s =
  x->f;` inside the loop gives `tst r0,r3`. A pointer that should lose global allocation to a later byte value is
  lengthened by an `__asm__ volatile ("")` where only it is live: in an empty `default:` of the switch before it
  (right before its use, the asm also delays the post-increment copy behind a constant load).
  Hidden 0x8130de0 is a sibcall and needs its own object.
  From 0x8133700 on (lists, handles, descriptors) the library does sibcall: no `-fno-optimize-sibling-calls`; a
  tag range checked with `if` before a switch keeps a sibcall a GNU case range would merge. **Hard-parked.** Rounds m3, m5, m6, m8, m9. `FUN_08134180` (IOD
  createFromInputStream, `park/mp4_iod_read.cc`, 96): the URL path's own copy of the loop test as in
  `mp4_object_desc_read.c` (145 to 96); left are self/is in r8/r9 swapped and the profile path, where the original
  also tests the incremented `bytes_read` in place (another copy there, or a `while`, moves the prologue).
  b23: that copy (either sense, with or without a `for (;;)`/`while` loop as in the ES read) lets gcse PRE copy
  the `mp4_parse_desc` address onto both loop entry edges, where it lives across the loop in r10 (210-230;
  116-145 with `-fno-gcse`).
  Harman changed MP4GetMediaSample and
  MP4GetIndMediaSample to pass the incoming `*out_flags` to the data handler.
  Atoms (0x8137060 on): create/destroy/serialize/calcSize often need strict aliasing while createFromInputStream
  needs `-fno-strict-aliasing`, so one atom splits into two objects at the read function; sibcall use also differs per
  file. GET16/GET32 into a local go through `u8 *d_ = (u8 *)&dst`. The ES descriptor read
  (`mp4_es_desc_read.cc`) has its loop test at the bottom of a `for (;;)`, entered by `goto test` from the no-OCR
  path, with the OCR path's copy of the test falling into the body; the case arms go 4, 6, 67, 9, 12, 7/8, 10,
  default.
  Subclass fields loaded before the `bytes_written`/`size` store need strict aliasing and a type outside `u32`'s alias
  set (`long`); reads keep stream order under strict aliasing with the stream ptr as `u32`. A volatile `__asm__ ("" : : "r" (bytes_to_read))` before the loop's `goto again` orders the `bytes_read` store ahead of the `sub`
  (`mp4_ftyp_read.cc`, `mp4_j2k_bpcc_read.cc`); a volatile asm is a scheduling barrier and adds a reference with no code. bpcc create (`mp4_j2k_bpcc_create.cc`) has `count` in an anonymous union, which orders its
  `1` store behind `bits[0] = 0`.
  A flat atom struct (base fields copied in, not `: Mp4Atom`) keeps `bytes_read` apart from subclass fields even under
  `-fno-strict-aliasing`. The library is C: a `.cc` draft that schedules or picks argument registers differently
  can match as `.c` with the flat struct (`mp4_mdat_atom.c`, 27 to 0; its byte writer indexes a `char *p = (char *)&v`
  local). Harman changes: dref
  read replaces non-`url ` entries with a url atom; urn destroy frees only +108; co64 calcSize omits the +4.
  The free, elst, mp4a, samr and avcC atoms match as plain C on q3.3's cc1 (as `.cc` the create store order differs);
  co64 addOffset needs a `u64 offset` parameter. mp4a/samr use the QuickTime-extended layout (version @88, v1/v2
  fields from 112, samr `damr` @148), and their reads scan for "esds"/"damr" by sliding an 8-byte `char` buffer with
  memmove. Values packed or converted before a bounds check (avcC packed bytes, elst `media_time`/`media_rate`) are
  computed into locals first. elst calcSize (`mp4_edit_list_size.c`) takes the entry count's zero from a
  hard-register local, which leaves r1 to the `self + 64` base.
  Upstream is github.com/MPEGGroup/isobmff `IsoLib/libisomediafile/src` (history starts 2012; the firmware base is
  older, with unsigned `u64`). Starting from the upstream function verbatim (statement order, locals like
  `val`/`sval`, per-branch checks, `BAIL` placement) matched elst getTimeAndRate/read, ctts getOffsetForSampleNumber,
  MP4CreateBaseAtom (upstream assignment order) and the URN/colr/full-atom reads with flat structs. The simple
  getEntryCount functions (elst, dref) match without `-frename-registers`. Harman edits: stream reads inlined as byte
  swaps, getEntryCount returns 0 on a list error, atom class prototypes are statics, bpcc create frees on failure,
  ftyp returns early under 4 bytes, the URN bail tests `if (err && self)`.
- NV AC3 source (`nv_ac3_src*.cc`): division magic constants can hide a large divisor (0x057619f1 >> 47 is
  `/ 1536000`); set_speed takes `volatile` only on the fields stored twice (0xb0, 0xb8). In read the frame time is
  written inline (a `blk` member helper schedules the header loads early). The BSI parse
  (`nv_ac3_hdr_parse.cc`) stores its last bitfield, `lfeon`, as a mask through an `unsigned *` cast of the word.
- NV source G (vtable 0x82b02ac, `nv_src_g*.cc`, `nv_dmx_src_c.cc`): a `__attribute__((may_alias))` int field keeps a
  load outside a split 64-bit store where file-wide `-fno-strict-aliasing` breaks the NvPtr releases. **Hard-parked.** Rounds h2, h4, h6, h7, h8, h10. `FUN_080fd3e0`
  (seek to time, `src/io-media-nvidia/park/nv_src_g_seek.cc`): ~430 normalized lines; `this` in r14 with all pushes
  first, a 20-byte frame spilling `this + 0x33c` and x350, and shared `0x8000000a` returns.
  Swap and flip sweeps: `nv_src_g_seek.cc` 198 to 195.
- NV demux (ASF/AVI) source (`nv_dmx_src*.cc`): ctl 0x88, demux 0x8c, ev 0xa20, queue 0xa3c, NvPtrs 0xaa4/0xaa8, dur
  0xaac, step 0xab4, skip 0xabc, trick 0xac0, has_audio 0xac8, video info 0xacc-0xae0, blob flag 0xae4 + 1024 bytes,
  format tag 0xee8, audio 0xeec-0xef8, time 0xefc, valid 0xf04. Needs `-fno-strict-aliasing`. **Hard-parked.** Rounds h2, h4, h6, h7, h8, h10, hp30. `FUN_080f8d20` (process, `park/nv_dmx_src_process.cc`, 217 of 544 halfwords (295 without pins) under the plain
  flags with `__builtin_expect(trick, 1)`; 348 with `-fno-strict-aliasing`): a sibling of `nv_src_process.cc`;
  the flow is decoded (put the held `pa`/`pb` buffers, the trick-play `step` from `len * 90 / (rate / 8000)` and the
  speed, the `skip` countdown, the backward/forward `find` loops against `t * 9 / 100`, then the demux). The NvPtrs
  need `get()` (the original keeps `&pa`/`&pb` in r9) and the ctl calls go through host inlines. Left: the original
  spills `seek` and the host pointer to the stack (48-byte frame) and keeps `this` in r14; ours holds both in registers.
  `nv_src_stop` returns `void` as in the siblings (no change). Greedy hard-register occupation pins (r14, r8, r2
  dummies set and used around the put/seek blocks) take it to 217; the rotation is `this`/`&pa`/`r` in r10/r8/r9
  against r14/r9/r8.
  hp30: the draft without its six pins and their asm lines is 239 (normalized 82 against 83), so the pins only
  shift registers around an unchanged instruction stream.
- libstdc++ 3.3 shapes in q3.3 C++ (`vec36_erase.cc`, `nv_event_adjust_heap*.cc`, `au_event_flush.cc`): give the
  element a user-declared empty destructor to keep the `_Destroy` loop; the iterator `operator+` takes `const int &`
  (the extra `secondChild` copy); a virtual whose result is ignored returns `void`. Export through a free function
  with an `__asm__` label that calls the inline member.
- `FUN_080aa8c0` (CD CAM READ(10), `src/io-media-nvidia/park/cd_read10.c`, 191 of 448 halfwords, 122
  register-normalized lines with `be = SWAP32(lba)` after the `cdb[0]`/`cdb[1]` stores (from 285/142; 142 from 154 with `if (r == 0 || !d->retry_once) continue;`): the block layout and the twelve address spill slots now match. The sense
  switch has an explicit `case 0` (the original's 4-entry jump table), the error callback test is
  `__builtin_expect(cb != 0, 0)` (no-callback trace falls through), and that brought GCSE's hash table to 63 buckets,
  which orders the `p + 64`..`p + 105` slots like the original (C-BYTE-MATCH.md). Left: the preheader schedule (the
  original computes `p + 124` into r13 and `p + 60` into r10 last, keeps `p` in r14, and shifts `lba << 24` through r0),
  and the on_err arguments (the original builds `p + 125` and `p + 114` from `p` each; ours derives one from the
  other, also with the bytes read into locals first). Natural CDB order, `dlen` before `cdb_len`, `goto` to a shared
  `return`, the expect on `r == 0` or the trace guard and dropping `-fno-thread-jumps` don't help; nor does an
  `int` on_err slot. Copies of `d`, `lba` or both after the locals (`atapi_send_cmd.c`'s rotation) give the same
  code: the slots already match and cse folds the copies.
  The two success returns reached through labels at the loop end or after the loop (288-295) do not help, nor
  do the `break`s as `goto out;` (287), the retry exit as `if (r != 0 && d->retry_once) { ...; break; }` (285),
  an `else` arm for the no-callback trace (287) or dropping `case 0` (343, shorter).
  READ CD's error arms (`if (cb != 0) on_err; else trace`, reading `d->err_cb->cb` again for `this`), with the
  `r == 0` return jumping to a label at the trace arm's `return 0x8000000a`, give the original's tail. That
  includes the shared constant load and the `err_cb`/`cb` loads in r4/r3. They also move the spill slots
  (281 halfwords, 156 normalized instructions against 115). `be` computed before the loop (301),
  `do { } while (1)` (285), the two swaps in the other order (288) and `if (single) *count = 1;` (228 halfwords
  but 172 normalized; the original stores `*count` unconditionally) don't help.
  A single-line move sweep found the `be` move; on it `cdb[6] = c` right after `cdb_len` gives 185 halfwords
  but 142 lines (then `flags` after `cdb[1]`, 184/146), not kept. The rest of the sweep (moves of `continue`
  or `break` aside, which change the code) and a frame-done sweep moved nothing. Two-line moves and statement swaps
  scored on halfwords and normalized lines together give 189-190 only with 101-116 lines. The GCSE table size isn't
  behind the preheader schedule: dead-cycle padding (other table sizes) gets 184 at best (96 lines), and
  pseudo-number shifts change nothing.
  Its 63 buckets (248-255 insns) are the best table size: dead-cycle padding from 251 to 297 insns gives 196
  halfwords at every larger size. The single-line move sweep's halfword gains (185/127, 188/99) all keep 249
  insns, so they are not bucket shifts; 188 moves `d->single = 0` into the success arm (wrong code).
- `FUN_080aac40` (CD CAM READ CD, `src/io-media-nvidia/park/cd_readcd.c`, 58 halfwords, all in the first block;
  on_err as an `int` slot took it from 95, the error arms as `else if (cb != 0) on_err; else trace` from 88: the
  trace init then stores `x4` from the guard byte as the original does): the byte stores go in the original's order with the CDB in index order but `cdb[9]` third
  (as in READ(10)). Left: the original copies `p` to r8 early and builds every `p + N` from r8 (`p + 96` into r4 itself),
  ours from the incoming r4; and the sense key's `& 15` goes through a register (`mov #15,r6; and r6,r0`). memset
  sizes, struct-copy zeroing, casts, sense-key spellings (an `unsigned char` local, `unsigned char` callee
  parameters, `char sense[]`), a `cb` local, a `pt` or `cdb` pointer local and the memset after the swaps don't help.
  Why ours uses r4: no pseudo gets r4 in greg, so postreload deletes the call's `mov r8,r4` (r4 still holds `p`),
  insn 3 (`r8 = r4`) gets no REG_DEAD, r4 stays live over the whole block, regrename can't pick it and cprop then
  turns every `r8` use into `r4`. The original kept that `mov r8,r4`, so some block-0 pseudo had r4 in greg.
  Pinning `l`, `be` or `c` to r4 and a `d = d0` copy of the parameter make it worse. A copy with only
  `cdb[0]` stored through the parameter, and the call argument rebuilt from `&d->pt.cdb[0]`, give the same code.
  Direct returns per arm, r0 pins on `r` or the sense key, the error callback as a `goto` tail (100), a
  non-`const` `d` (121), `cdb[0]` through a pointer local (111-122), SWAP24/SWAP32 or `dlen` computed after the
  first CDB stores (114-131) and a `memset` call (88) do not give a block-0 pseudo r4; nor do a `d0` parameter
  with `d = d0` and `cdb[0]` stored through `d0` or a `d0->pt.cdb` local (121-135), `cdb[0]` through a
  `(char *)d + 96` cast (111) or stored right after the `memset` (120).
  `cdb[0]` through an r4-pinned pointer (with or without an asm launder, 111-112) or an r4-pinned copy of `d` (88)
  don't either.
  Empty-asm dummy chains in r0-r7 over every statement pair up to 8 apart give 85 at best (all inside the
  no-callback trace arm), the source as C++ stays at 88, and the sense bytes read into locals in any order
  (`int`, `unsigned`, `unsigned char`) give 88-90.
  On the 58 draft: an `asm volatile` with an input operand before the call (it clears postreload's cselib table)
  keeps `mov r8,r4` and gives the original's r8 bases (diagnosis only, 173 overall); an `ASM_INPUT` `asm volatile("")`
  doesn't. Unpinned and r0-r4-pinned dummy chains, the source as C++, `d0` copies, a `dlen` local, `lba -= 150`,
  the call inside the test and expects on either test stay at 58 or worse. So does a 40-flag sweep. The CDB
  build as an inline helper shared with READ(10) (`cd_cdb12(d, op, b1, lba - 150, n, len)`, with or without the
  send call inside) gives 97, and the same helper taking `&d->pt` gives 143.
  Call forms that hide `d` all fold back to the same code (58): `(char *)&d->pt - 60`, `&d->pt.cdb[0] - 96`,
  `&d->vt`, an `unsigned long` cast, a `void *` parameter, a one-pointer struct passed by value (set early or
  right before the call), a `const` function-pointer local, a varargs or unprototyped declaration. Every single
  statement moved to every slot of the body stays at 56 or worse (`cdb[0]`/`cdb[1]` after `cdb[5]`, 56, still
  without the `mov r8,r4`). The call written into both arms of an `if (n)`/`if (buf)` (so that a label clears
  cselib before it) is merged by crossjumping but leaves the test and gives 169. The original's postreload must
  have seen a write to r4 between insn 3 and the call; local-alloc hands r4 out only after r1, r2, r3, r7, r6 and
  r5 (`REG_ALLOC_ORDER`), so a block-0 pseudo would need six live neighbours there.
  q3.3's `reload_cse_noop_set_p` has no `cselib_reg_set_mode` check (3.4 has it, which would keep any move back
  into a never-set argument register), and the binary has ~26 other blocks where q3.3's deletion shows, so the
  compiler is right. The block's only reload is the `#24` shift count of SWAP32 (`Using reg 1`); with r1-r3 and
  r5-r7 busy there it would land in r4 and clobber it. No single or two-line move (991 variants, checked by
  `-dg -dl` for a reload or local-alloc pick of r4) puts one there in the first block, two-line moves and
  swaps scored on both measures stay at 57-58, and 1-40 dummy locals at every slot (pseudo-number shifts) and 20
  single flags change nothing. GCSE's PRE makes one pseudo here, for bb 5/6 (not block 0), so its table size has
  no say in block 0.
- `FUN_080aae40` (CNvAtapiQnx command send/retry, `src/io-media-nvidia/park/atapi_send_cmd.c`, 86 of 544 halfwords,
  17 normalized lines, with `clock_gettime(retry, &t0)` standing in for the original's knowledge that `ok == 0`
  there; `if (!ok)` gives 271): the four spill slots follow GCSE's expression-table order of `self + 60/67/80/112`
  (hash `(17619 + regno - 170 + offset - 80) % buckets` for `self + offset`; the original's order needs `self + 80`
  in bucket 0-12). The original's `mov #1,r9` before the `now` clock call, the 1 that the trace init and
  `timed_out` stores use, is `ok = 1;` after the `result != 1` return (ours otherwise reuses the loaded `result`
  for every later 1). With it the draft takes `self` as the parameter itself (regno 159, no `self0` copy), which
  needs 83 buckets (328-335 insns); the natural spellings get there: `good = self->status != 1; good &= 1; if
  (!good)`, `while (failed) { ... }` and `while (NV_FAILED(load(...))) { ... }` (325), plus a `clk(id, &t, msg)`
  inline for the first four `if (clock_gettime(...) == -1) puts(...)` (+1 insn each, code unchanged; through it the
  `t1` and `now` calls keep `&t1`/`&now` in a register over the call, so those two stay written out). Left: the
  `iov` base and the 52 constant in r12/r6 against the original's r11/r9, `cmp/pl` before `add #8,r15`, the
  guard and the first trace init's `level` store, and the second trace init's store order. Previous draft (96/25,
  79 buckets with a `self0` copy): `if (!((good = self->status != 1) & 1))`, `if ((ok = r == 0) & good)`, the
  `do`/`for (;;)` loops. Single and two-line move sweeps of that draft found nothing. Older (110 halfwords,
  from 147/40 register-normalized lines and 181/~46): the open-retry loop is `int failed = 1; while (failed) { ...; if (fd
  != -1) { t1 and timeout check; failed = 0; } else trace; }`, which gives the original's never-threaded `mov #1,r2;
  tst; bf` back edge and its exit straight to the status test (C-BYTE-MATCH.md). With it `retry` is declared in the
  outer loop body before `if (ok <= 0)` (168), `n = 3` goes before the `iov[2]` stores (159), and `-fno-force-mem`
  puts the four spill slots back in the original's order (150, `-fno-strict-aliasing` 147). Left: the status test
  after the retry block (the `negc`/`and #1` value test, below), the retry counter (the original starts it from
  ok's register, `mov r9,r4` for clock id 0; ours zeroes r11; `ok` as the counter gives 164), the final `mov
  #1,r9` for `timed_out` and the trace-init store order. `ok = 1` in the success arm with the status test as `ok &
  good`, `!((st != 1) & ok)` or `!failed & ...` (293-436) and moves of every statement don't help.
  Now 110 halfwords (50 normalized lines): the status test after the retry block as `good = self->status != 1;
  good &= 1; if (!good) return 0;` gives the original's `negc`/`and #1`/`tst` (one statement `(... != 1) & 1`
  folds the `and`, 122), and `int retry = ok;` starts the counter from ok's register and gives the final `mov
  #1,r9` (alone on the 147 draft: 140 halfwords, 38 lines). Left: the extra `good` statement swaps the four
  spill slots again (`r0` offsets 88/80/92/84 against 80/88/84/92), `result` held in r9 for `cmp/eq #1` (the
  original loads it into r0, so cse doesn't reuse it for `timed_out = 1`), the clock id `mov r9,r4`
  (`clock_gettime(retry, ...)` gives it, 109, not kept) and the trace-init store order. `!(result == 1)`,
  `result - 1`, `unsigned result`, an empty then-arm and an expect on that test stay at 110; `ok`/`good` order,
  `retry = ok` inside the `if`, `if (!ok)`/`ok == 0` (250-282) and a single-line move sweep of the 110 and 122
  drafts don't help.
  Older notes (181 draft): the hoisted `this + 60/67/80/112` spill slots now match.
  The parameter is `self0`, copied to `self` after `int n, ok, good, r;` at the top, which moves `self`'s pseudo
  from 159 to 170 and rotates the GCSE buckets (C-BYTE-MATCH.md). Also `int` for `FUN_080ab280` (`cd_sense.c`
  returns `int`), `r = devctlv(...); good = ...; ok = r == 0;`, `abort()` before `timed_out = 1` and the bail-out
  trace before its `timed_out = 1`. Left: the status test after the retry block (below), the original's
  `mov #1,r9` for the final `timed_out` (ours reuses `result`'s register) and the p+64/p+60 r11/r12 pair.
  Older notes: the original keeps `clock_gettime` in r14 throughout, spills other `this` fields (frame 96
  vs 92), builds `ok && status == 1` branch-free with movt/and, tests `load()` with `shld -31` and leaves a constant
  test on the retry back-edge. `ok = ... == 0`, `if (ok <= 0)`, a do/while retry and a `good` local got it from 374
  lines; `&` and other status tests don't help. A `_Bool NV_FAILED` inline on `load()` in the retry loop gives the
  `mov #-31,r9` / `shld` test and the 96-byte frame, and `__builtin_expect(..., 1)` on the timeout test brings it to
  217 halfwords; left: the original keeps `clock_gettime` in r14 for the whole function where ours keeps `usleep`.
  Now `if (ok & good)` (234 halfwords but 70 register-normalized instructions, from 77): the original's
  `movt`/`movt`/`and` on the first test. Read off the original since: the status test after the retry block is
  `negc; and #1; tst`, which q3.3 gives for `if (st != 1 && ok > 0) return 3;` right after an `ok <= 0` branch that
  returns (cse folds the known `ok > 0` to 1), yet here the retry block rejoins that test (`bra` back); and the retry
  counter starts from ok's register (`mov r9,r4` for clock id 0, `add #1,r9`), so the original knows `ok == 0` there.
  `status != 1 && ok > 0` (with and without `ok = 1` after the retry), `while (ok <= 0)`, `if (!ok)`, `_Bool`/`unsigned
  char` flags and `!`/`& 1`/`^ 1` spellings of the status test don't give it. On the new draft `good = ...; if
  (good)`, `(status == 1) & 1`, `!(status != 1)`, an expect on it and `&&`/`||` forms with `ok`, with and without `ok =
  1` in the retry loop, don't either.
  The `and #1` means one operand of a bitwise `&` with the `!=` value was a known constant 1 by cse: `good =
  status != 1; if (!(ok & good))` gives the `negc` but tests `ok` in r10 (265); `!(ok & (status != 1))` (367),
  the same with `ok = 1` after the retry block (324) and `((status != 1) & 1) == 0` (181, folded) don't.
  Exits reached through labels at the loop end (`continue; tmo1: ...` for the reopen timeout 180, the other
  exits 181) and shared tails after the loop (181-307) leave the register cascade from +0x3a as is. The status
  test written into both arms of `ok <= 0` (`if (status == 1) return 0;` after the retry block and `else if
  (status == 1)`/`else if (good)`, or an `ok > 0` arm first) gives 213-322.
  Empty-asm dummies pinned to r8-r14 over every statement pair up to the `devctlv` call (for the r11/r12 pair)
  stay at 181 or worse.
  Dummies pinned to r0-r7 over the whole body (pairs up to 8 statements apart) stay at 181 too.
- Format table (`nv_tab.h`, the object at 0x08380fc0: 32 28-byte slots from +8, lock at 0x39c, `T12` list at 0x388
  with its lock at 0x394).
- 0x80b63a0-0x80ba1c0 are Harman's `nv_uni` constructors (C2/C1 pairs over `basic_string<unsigned short>`, SjLj,
  `__cxa_call_unexpected`), not libstdc++: the COW refcounts are the inlined 3.3.5 header code, and the
  out-of-line `basic_string<unsigned short>` members they call are the `ustr_*.c` objects. The 4 sscanf
  units at 0x80b8a60-0x80b9600 are number parsers (`nv_uni_parse_num.cc`: the status test is
  `__builtin_expect(r >= 0, 1)` through an inline `bool`, the out parameter a reference). The `(c, n)` forms test `n != -1` first (the fall-through
  arm reuses the test loads through reload inheritance) and measure with an inline `ulen` on a local copy,
  calling `assign` through a `ustr *` local (`nv_uni_ctor_utf16.cc`).
- q3.3 C standing in for libstdc++ templates: route by-reference arguments (iterators, `std::min`, `char_traits`
  characters) through their address in an inline (`T *const *r = &p; return *r;`, `*umin(&t, &n)`) to keep
  C++'s stack temporaries, late CSE and sibcalls; wrap `size()` in an inline; give stack-argument loads room to
  hoist with `long` instead of `int` fields (type-based aliasing).
- NV C++ idioms (CNvCss, `dvd_*.cc`): `static inline bool NV_FAILED(int r) { return r < 0; }` / `NV_SUCCEEDED`
  give the hoisted `mov #-31` plus `shld`/`tst` (plain `r < 0` gives `cmp/pz`); `NvPtr::operator->` is
  `m_pT || (fprintf(stderr, "%s:%d: NV_ASSERT failed: %s\n", "common/include/NvPtr.h", 0x85, "m_pT") &&
  --*(volatile int *)0)`, and interface calls need a member wrapper so `this` is its result; `__builtin_expect(x,
  1)` fixes block order.
- CSS authentication (`dvd_auth_title.cc`) takes `DvdDrive *const d`.
- More CNvCss idioms: test errors as `(unsigned)r >> 31`; declare callees `int` when the result is ignored; put key
  pointers in a local right before the call; `NvAtapi::Command` as a real virtual (slot 6) rather than a
  function-pointer wrapper; results as `bool ok = ... >= 0`; unrolled byte copies; helpers returning `void`
  (`css_lfsr`) when their result is unused.
- SjLj CNvCss units (`dvd_css_unlock.cc`): `getenv`, `strcmp` and the level-3 trace `FUN_080acae0` are `throw()` (no
  call-site store before them); the trace init is the placement-new `NvTraceInit` ctor, whose field stores order
  the `_Znaj` load ahead of `0x2000` where the init block also stores the call site.
- FileAudio (`nv_file_audio.h`, vtable 0x82a96a4): store and load order in these units comes from alias sets. A field
  written through a union (`id`, `speed`/`saved`, `sink`, `started`, `((NvFaTime *)&f->pts)->t`) gets alias set 0
  and stays ordered against the SjLj stack slots; the plain field moves past them. In PlayStart the plain
  `running` and `pts` stores followed by an empty `__asm__ volatile("")` give the original's order: the barrier
  keeps both before the `NvFaScope` reload without making `pts` depend on `running` (the priorities tie and the
  `pts` base load goes first). Read the priorities off `-dR -fsched-verbose=6` (the `prio` column of the
  dependence table).
- The inlined NvTrace init in an SjLj block before `_Znaj` (Configure's `conf` failure) needs `size` as a `const`
  member set by a constructor (`NvTraceInit` placed with a non-`throw()` placement new): otherwise the `size` store
  has an output dependence on the call-site store and the `0x2000` load outranks the `_Znaj` address load.
- A store to a member of a member (`m_st.x = 0`) written in the outer constructor body carries the full field path, so
  sched2 tells it apart from an outer field at the same displacement off a reused base register; the same store in
  the member's inline constructor (`CNvCdDrive` C1, `cd_drive_ctor.cc`) conflicts and hoists the outer store.
- **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_081937c0` (SPU output select, `src/io-media-nvidia/park/nv_spu_set_out.cc`, LSDA 0x837d010): the size
  matches with `FpsBc *bc = &s->bc` and `FpsCur *cur = &s->cur` locals (70+ lines left). The original loads the
  `0x54c` offset before `0x4fc` and stores both raw offsets (`0x4fc`, `0xbc`) to the stack slots it later fills
  with `s + offset`; all 120 orders of the five head statements, an inline `FpsBc::set` and plain `s->` accesses
  don't give that, nor does a member function `FpsSpu::set_out` or an inline taking `cur`/`bc` as parameters (119).
  `s->out_id = id` after the `FpsScope` gives 224 bytes against 240; the original builds the first call's flag
  argument with `sett; movt` (m5, 69-70 over the head orders).
- A volatile `__asm__ ("" : : "r" (x))` adds a reference and is a scheduling barrier; swept over every statement
  boundary and the commonest locals (greedy, up to five insertions) it matched `mp4_open.cc`, `mp4_track_map_time.cc`,
  `nv_h264_mb_start.cc`, `nvma_layer_surf_poll.cc`, `nv_timer_create.cc` and the ftyp/bpcc reads, and brought
  `nvma_vip_next.cc` to 9. Compiler flags (-O1/-O3/-Os and 29 `-fno-*`) don't move it.
- Swept over the drafts from `FUN_080e9260` on: dropping each `__builtin_expect` (alone, all, all but one),
  adding one with 0 or 1 to each `if`/`while` (start, qwords, Parse, header), and runs of empty
  `asm volatile` at each statement (audio, idx seek, open title). Only
  `mp4_track_dec_config.cc`, `nv_ps_stream_seq_header.cc` and `nv_ipc_zoom.cc` moved (all matched); the others
  keep their counts.
- Swept again over every draft from `FUN_080e9260` on (all but the AVI parser): runs of 1-8 empty `asm volatile`
  at each statement and an r0-r14 hard-register dummy (volatile-asm set, asm use) over statement pairs up to 4-8
  apart, then greedily stacked. Matched `nv_asf_src_put.cc`; brought `FUN_080ea0a0` to 4
  (noted above) and the CD 0xEA command to 4. Stacked dummies halve the IOD read (145 to 92), the MPA
  header parse (395 to 199) and the AVI chunk (248 to 94); everything else moves by a few halfwords at most.
- A greedy `__attribute__((may_alias))` sweep (one struct field at a time, stacked) over the drafts from
  `FUN_080e9260` on with counts up to ~85, plus qwords, Feed and Parse: only TS put audio moved (4 to 2, kept);
  Parse went 258 to 252 with `state`, `x0e8` and `x144` (not kept), SPU output select 78 to 76. File-wide
  `-fno-strict-aliasing` helps only the ES probe (437 to 394) and the dmx process (364 to 348), now in their drafts.
- A pair-move sweep (two statements at a time, every pair of positions within 6-10 lines, `out/t2/pairsw.py` in the
  unpark-iom-b10 wip) over every draft from `FUN_080e9260` on matched Init and Seek and moved these drafts (now in
  `park/`): Flush 108 to 82, Feed 14 to 13, READ CD 126 to 92, READ(10) sector 53 to 31 and disc key 46 to 44 (both since matched), demux
  open 84 to 80, demux seek 349 to 251, MPA header parse 394 to 199, SPU output select 78 to 69 (its `out_id` store
  now follows the `Set` call; check that `Set` doesn't read it). A greedy `throw()` add/drop sweep over the SjLj drafts
  only moved the MPA probe (437 to 431). No pair move, switch-arm order, `enum` field or expect placement moved
  `nv_mpa_src_start.cc` (2), `nv_ts_put_audio.cc` (2), qwords (10), Parse (18) or GetBuffer (111); for Parse every case-group order and both `0x80000013`/success test orders were tried, and Ghidra's single
  `nv_ps_parse_pes(p, priv)` call after the switch is 24 (the original's `not` lands in r7, ours reuses r0).
- b29: swapping one struct field or parameter at a time to `int`, `unsigned`, `void *`, `char *`, `long` or
  `unsigned char *` in each park draft under 40 halfwords (about 3900 variants) moved none of them.
  Wrapping each integer literal of those drafts in turn in an r0-r7 pinned register variable (`({ register int k
  __asm__ ("rN") = 15; k; })`, about 3700 variants) moved only the gpio set (22 to 15, then 4 by hand).
- Duplicating each plain store once, twice or three times (cse's 1000-insn flush, C-BYTE-MATCH.md) leaves
  the dmx process, the MPA process, LayerAcquire and SetOutput at their counts.
- Tried and not kept: mpa start (2) loses because sched2 ranks the `speed` store (class 1, data-dependent on the
  float constant load) behind the x104 store (class 3); TS put audio (2) with a `void` release gives 53; qwords (10)
  with a counter copy 100, without its dummy 16; READ CD with raw cdb byte stores in the order 0, 1, 9, 2-8 gets the
  original store order but puts `d` in r4 instead of r8 (118-126); the member form with the `ldf` head order 95;
  add_udta `&`-of-flags forms are worse or unchanged; demux seek
  with `NV_SUCCEEDED` tests gives 250-251. Pair-move sweeps from the new bests left Flush 82, READ CD 92, MPA header
  parse 199 and demux seek 251 unchanged.
- Tried after AcquireCaptureUnit and the disc key matched (removing their dummies; stores after a call with a count
  local): mpa start with all six reset stores volatile or `may_alias` casts in the order xf4, x100, xf8, xfc, speed, x104
  gets the original tail (the store chain keeps the `fmov` load behind xfc and puts speed before x104) but lets the
  `0xbc` base and the `1` swap r2/r0 (7): the shorter base pseudo changes local-alloc, and pins, a speed pointer
  set early and all 3^6 field forms at either speed position don't restore it. Feed: `a6` gets r0 (as the original)
  when `x64 = a6` is the last arg store, and the `size` store keeps r9 when it follows `x52 = a7`; with both the
  head order is still wrong (10-11), and all 5040 orders with `need`/`size` also `long` give 10 at best. READ CD
  sequential `be >>= 8` byte stores (member or raw, either group first) are 95-129. Flush: three forms (member,
  cast, `may_alias` cast) of the four DImode stores in every order give 81 at best. Dropping the dummies takes TS
  put audio to 46 and qwords to 16.
- Tried after the header, AC3 BSI and idx seek matched: one `__builtin_expect(c, 0/1)` per `if`/`while` over
  every draft from `FUN_080e9260` on moved only the chunk parser (217 to 198). TS put audio: the assert's `fprintf`
  address chain spans a call, so regrename only offers it a free call-saved register, and r11 is the only one not
  live there (the original keeps r0, so r11 must be live in it); `throw()` or `void` on `memcpy`/`fprintf` and
  `len` spellings don't change that. qwords: `throw()` on `Need`, `int` shift or loop locals, and a laundered or
  r0/r2 zero are 10-66. mpa start: the order xf4, xf8, x100, xfc, speed, x104 with the reset mask gets the
  registers but schedules xf8 before x100 (3-4); an asm use extending the `1` chain is 12-59. mp4 stream info: a laundered zero on the "neither"
  path is 76 (CSE turns the asm's 0 input into `err`), pinned to r6 72. TS put video in the audio's member form
  is 209.
- Tried after the MPA find end, video IPC create and AVI chunk parse matched: TS put audio with an r1-r7 dummy
  around `len +=` is 5-29, with an r8-r14 dummy before or after `nv_bq_get` 18-62. qwords: `Need`'s address chain
  takes r8 (unticked) where the original has r2; r8-r13 dummy pairs across `Need` are 85 or more. set_param: the original computes
  `this + 64` in the head and again in each predecessor of the join (PRE-like); with `-fgcse` on it is 73. A single `-f`/`-fno-` flag over every draft (none reach 0):
  `-fno-gcse` PS src put 410 to 312 and render-mgr output 567 to 503, `-fno-cse-skip-blocks` ASF parser seek 98
  to 82, `-fno-crossjumping` IOD read 145 to 106, `-fno-if-conversion` PES 480 to 427, `-fno-cprop-registers` TS
  open 279 to 257, `-fforce-addr` layer acquire 469 to 428 and ASF src read 1384 to 1278, `-fno-strict-aliasing`
  video IPC thread ctor 974 to 936; not kept in the drafts. Dropping each draft's extra flags makes every one
  worse.
- Tried after Deliver and ID3 matched: a call-target check over every draft from `FUN_080e9260` on finds no wrong
  callee (the ASF src read calls `__fixsfdi` once where the original calls it twice), and adding or dropping each
  flag a draft differs in from its matched neighbours moves none. mpa start: the speed store is data-dependent on the
  pool `fmov` load at cost 0 (`sh_adjust_cost` lowers a PCFLOAD dependence), so the class test issues x104 first; a
  volatile chain xf8, xfc, speed, x104 (casts) fixes the schedule, but regrename then handles the `1` chain (closed
  at x100) after the 0xbc base chain (closed at xf8) and swaps r0/r2 (7); `1`/base pins and five shapes of the rate
  test are 7-13. TS put audio: the last assert's `fprintf` chain crosses its own call (the call writes r0), so only
  call-saved registers qualify, and r11 is free there in the original too: its chain was not r0 before regrename. A
  laundered function pointer in a per-site `operator->` keeps the `REG_EQUIV` (7-8); shapes of the `bq_get` block
  stay at 2. set_param: every combination of the two flags, both expects, `bool created` and the `i > 10` forms is
  60 or worse. MPA header parse: `goto bad`, an ok flag or `throw 0` for the returns inside the `try` are 463-566.
- Tried after TS process matched (a regrename tick table from `-dn`, C-BYTE-MATCH.md): TS put audio's last assert
  chain starts in r0 and stays there only while r0's tick is older than r11's (set by the `len +=` assert just
  before); ours ticks r0 with the `len +=` store chain in between. The pts value computed before `i.ob->`, an
  `operator->()` local for the `len` or `pts` site and an early `!has_pts` return stay at 2 (one is 69). Parse: the
  original's first `not` takes r7, so its block is renamed after the loop body; `while (NV_SUCCEEDED(r =
  sync(p)))` renames it last but moves the other picks (21), `do`/`while` 20, expects on either unchanged. mpa
  start without `*const` is 13.
- Tried with the regrename source (b17): TS put audio's tick reading above does not hold. The `fprintf` chain is in r0
  before regrename (local-alloc ties the single-use address load to the call's r0 output), so it is still open at the
  call and needs a call-saved register: r0 survives only as "no available registers" (as at the 0x80ea2e0 assert,
  where r8-r14 are all live). For the original's r0 at the `bq_get` assert, r11 must be live there too; in ours that
  block's live set is r8-r10, r12-r14. A `void` cast of `fprintf` with the result read from a hard-register r0 asm
  gives a chain that dies at the call and takes r0 by tick there, but then r0 is ticked too early for the 0x80ea320
  block (68); the `bq_get` block moved after the `memcpy` with `goto` (to the end, or into `if (0)` blocks after the
  `memcpy`, `len +=` or `pts` lines) is 24-280, `flush`/`id` asm uses after the assert 72-114, laundered per-site
  `operator->` copies 7-9. Parse: `count:` in an `if (0)` block at the loop top or before the `switch`, a `goto top`
  loop, `||` on the 0x1ba/0x1b9 exits and `if (!NV_SUCCEEDED(r)) goto count` (24 variants) are 18 or worse; the
  original's 0xbc and #67 constants both in r0 cannot come from tick order (the second would see r0 just ticked).
- Tried in b18: a greedy one-at-a-time operand flip of every comparison (`a < b` to `b > a`, `==`/`!=` operands
  swapped) over every draft from `FUN_080e9260` on and the NVRM, DVD-file and video-player drafts moved the video
  player select (since matched), ASF seek (98 to 86), the index merge, the PS private dispatch, the PS put packet, the MP4
  fill and the two big PS parser drafts by a little, nothing else. A pool check of every draft against the
  firmware words (masked where ours has a relocation) found a wrong pool constant. TS put audio, Parse and
  mpa start (2, 18, 2) were not retried.
- Tried in b22: every draft from `FUN_080e9260` on with `-fno-strict-aliasing` and `-fno-delete-null-pointer-checks`
  (alone and together). The null-check flag never helps; `-fno-strict-aliasing` moves 13 drafts by 1-12 and is kept
  there. A prototype audit against the defining units (void/int, bool, argument count) moved only the video
  player path drafts; the other mismatches change no code.
- Tried in b24 over every draft from `FUN_080e9260` on: each `struct X { XVt *vt; ...}` turned into real `virtual`
  methods (plain, and `void` where the result is unused) moved only ParseBuffered (520 to 515); a pointer local
  before the value (`T *p = &lhs; *p = rhs;`) at every member or array store, single and greedily stacked, moved 24
  drafts by 1-39 (largest: channel alloc 104 to 69, layer acquire 466 to 427, MPA process 253 to 226), none to 0.
  An `__asm__ volatile ("" : : "r" (x))` after each statement for each local and parameter (single, then the best
  twelve stacked) over every draft up to 60 halfwords moved 22: CBuffersHeap get 17 to 2, VIP next 25 to 9 (the
  `.greedy` form), spy io 37 to 19, gr init 52 to 35 and smaller steps. All kept in `park/`; no other draft moved.
- Tried in b25: the GCSE expression-table size (C-BYTE-MATCH.md, `cd_read10.c`) set to every odd size from 11 to
  2x the function's own by a diagnostic cc1, over the near-misses (CBuffersHeap get, PS stream audio, qwords, VIP
  next, both MP4 descriptor reads), channel alloc and every other draft from `FUN_080e9260` on up to 60 halfwords:
  the PRE pseudos permute but no count moves (the nine largest permuters emit identical assembly). ddsp_c ctor,
  conn_cache_get, PGC offset and spy io run no GCSE pass (SjLj, or too small).
- Tried in b27 over every draft under 40 halfwords (the near-misses included): each parameter of each function made
  `*const`/`const`, or copied into a local at the top (`int n = n0;`, which matched the reference-list adds), one at
  a time; no count moved. The C++ near-misses compiled as C (`out/toc.py`) keep their counts, and their neighbours
  are C++ too. CBuffersHeap get without its `out` asm use is 8 (with it 2).
- b28 over the same drafts: the argument registers set before each call match the original's in every draft (no
  missing callee argument), and toggling `-fno-strict-aliasing` moves no count down.

## DSP health monitor (0x81409e0 on)

- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `dsp_health_monitor_thread_proc.cc` (`FUN_08141b80`, `CNvDspHealthMonitorThread::ThreadProc`:
  queue wait with a 0x1400 timeout, member-pointer dispatch, DSP crash recovery that reruns `NvElfLoader` and
  `devg-NVTS`; 134 halfwords left with `-fno-strict-aliasing` (149 without). Blocks, frame and cold trace-init
  blocks match; left are rename-register choices for call addresses and sched order (the `strcat` literal loads
  after `s_codecs`, `fp_dsp_boot` loads before the trace call). Store orders, `done` type and loop form, the
  recovery as an inline function, QNX headers for the libc calls and a 36-flag sweep don't fix it).

## NVIDIA DSP decoder and mixer classes (0x81439c0 on)

- q3.3 C++. Members called by address from other objects keep their `FUN_` label via `__asm__` on the declaration.
  Real C++ dtors emit an extra D2 copy, so the decoder dtors are plain functions; D1 needs an empty `__asm__
  volatile("")` after its call. `bool v; if (x) v = true; else v = false;` gives movt/tst/movt where `x != 0` gives
  negc. The codec-name strcmp chain needs `__builtin_expect(!strcmp(...), 0)` on each test. The DSP usage
  acquire/release (0x080b0660/0x080b07a0) return `int`.

## NVIDIA DSP mixer, watch and TI codec API (0x81450c0 on)

- q3.3 C++. The codec struct holds a `DspStream` substruct at +124 (buf, rdp, wrp, x94, x98/x9a/x9c, xa0, state,
  remain). Callee return types matter (0x08159560 unmap returns int, 0x08159300 map is void in configure). Branch
  distance alone can turn a matching body into `bt; bra` pairs, so judge by normalized diffs.
- Codec init (`dsp_ti_codec_init.cc`): the ring's `x68` value is a variable set twice (`int mode = 0;` at the top,
  `mode = 1;` ahead of the ring stores), and the stores end `x60`, `x68`, `x64`; `x8` is `char *`, `x60`/`x64`
  `long`, and the a/b minimum is a plain `if`.
- Decoder Load (`dsp_decoder_load.cc`): the load/init/start failures are `__builtin_expect(..., 0)`, the avsync
  attach failure `__builtin_expect(r < 0, 1)`.
- Parked in `park/`:
  **Hard-parked.** Rounds b27, b31, m9, m10. `FUN_081464a0`/`FUN_08146580` (`dsp_ti_read.cc`, 107 lines: the wrap path reuses `rd` as the first length, then
  `rd = n`, a volatile `"+r"(dst)` asm and `memcpy((char *)((int)dst + (int)end - (int)src), buf, n)` give the size
  and block shape; left: the callee-saved order, rd r8, s r9, n r10, src r11, end r12, buf r13, dst r14 in the
  original; load orders, `end = size + buf` and a non-volatile asm did not change it; codec read down to 5 lines;
  b27: Ghidra's shape (wrap arm first, `rd = *rdp + n` reloaded in the other) without the asm uses is 90;
  b31: `FUN_081464a0` at 36; forms without the asm are 54-84, `-fno-function-cse` doesn't help and r0-r14 pins
  (call results included) stay at 36; m9: `FUN_08146580` 42, an asm use of `s`, `*plen = got` after the `x9c`
  store and `c->s` through a hard-register member offset; the codec loop's head still loads `@(44,r9)` into r10 a
  block late and the state-9 arm takes other registers; that 42 read `remain` before setting it, an
  initialiser moved into an `else` by the sweep: the honest draft is 53).

## NVIDIA DSP API and IPC (0x8146d40 on)

- q3.3 C++. `__builtin_memset(e, 0, sizeof(ShmEntry))` gives the 28-byte entry init in shm_attach; the NV12 size
  helper needs `-fno-strict-aliasing`. Left in asm: `FUN_08147dc0`, `FUN_08148640` (large).
- The DSP callees at 0x08159xxx return `int`; declaring them `void` swaps callee-saved registers in their callers.
- `dsp_amixer_create.cc`: `FUN_081598a0` takes the slot id pointer as a third argument (`&(*out)->id`),
  `FUN_08159600` returns `void` there, and the size is read through the message pointer (`r->size`). The rename
  choices gave all three away (`WHOLE-BINARY.md`, "GCC 3.3.5 `-frename-registers`").
- `dsp_ipc_send.cc`: `int n = len + 20;` before the memcpy and the reply size as its own local after it
  (`int rn = rlen + 20;`) give the argument setup that computes `&m` once.

## NVMA layer (0x8148e80 on)

- NVIDIA's mixer/subpicture/surface/DMA/fifo layer: ops table d_082c53f8, fifo ops d_082c5438, error global
  d_0838215c. q3.3 C++; the fifo code needs `-fno-strict-aliasing` (pushbuffer pointer reloaded after every store).
  `if (s->no_sync) sync = 0;` gives the movt/neg/and sequence. The mixer render at 0x8148a40
  (`nvma_mixer_render.cc`) needs its `ret = 0` failure as an `else` after the whole body (its rename tick comes
  last), and a flag set after the test it guards, or jump threading skips the next test of the same pointer.
- Left in asm: `FUN_081490a0`, `FUN_0814a5e0` (large). Parked in `park/`:
  **Hard-parked.** Rounds h1, h2, h3, h4, h5, h6, h7, h8, h10, hp25, hp28, hp34. `FUN_08149f40` (`nvma_subpic_upload.cc`, 129: `rect = &r` before the default rect's stores and `src += ...` in
  each arm give the original's frame and pitch/`ret` registers; left, `fourcc`/`rect`/`s` sit in r10/r8/r9 where
  the original has r8/r9/r10; earlier, direct returns 299, a `const` pitch 328; h5, 100: the entry picks now match; launders
  of `fourcc`, `rect`, `s`, `src` at entry, the `ret` declaration place and the default arm's `ret` launder or order
  don't move the arms' scheduling; hp25: the dejunk drop-all pass is ld -n 43 against 48, the arms still scheduled apart; hp28: the default arm is the first block that differs: the original builds `nvma_error` in r13/r14 (`ret`'s and `pitch`'s registers, dead there), ours in r10/r8 (regrename's least-recently-used pick). Dropping every subset of the five asm lines (97 at best, none dropped), `const` masks and a virtual base on each struct are no better); hp34, 72 (ld -n 28): the `default` arm last in the switch with the `upload32`-less case reaching it by `goto bad`, which gives the original's `nvma_error` registers (r13/r14) without the `"=z"` dummy; each `src +=` split into its `y * pitch` and `x` terms with no launders; the YUV arm's `s->mem.addr + off` offset in an `int off` before the `src` updates. Left: `r.y0`/`rect->y0` in each other's r3/r4 in the 8-bit arm, and the YUV arm's scheduling; locals for either subtrahend, `dy`, the term order, `pitch * (...)` and the 729 launder/form combinations are no better), **Hard-parked.** Rounds h1, h2, h4, h8, hp12, hp28, hp34. `FUN_0814a2e0` (`nvma_surface_blit.cc`: first
  draft, frame 68 vs 52; hp28: `const unsigned int flags` and no `*const` on `spts`, 337 to 328 over the
  whole span; the closest twin, `FUN_0814a5e0` (0.77), is still asm and too large to match jointly; hp34, 323
  (ld -n 170 to 113): the original calls `memcpy` for each 4-byte point move of the rotation loop, which ours
  inlined; `-fno-builtin` keeps the calls (a `memcpy` declared with another size type does the same), and `p[4]`
  declared before `k[4]` puts the points at sp+8 and the keys at sp+24 as in the original. Left: the prologue's
  loads and spills (`dst`/`src`/`dev` slots) and the key rotation's registers; dropping the asm lines, the
  expects or `const` on `flags` is no better),
  `nvma_dma_download.cc` **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m12. `FUN_0814aac0`/`FUN_0814ada0` (`nvma_dma_upload.cc`, `nvma_dma_download.cc`: register and stack allocation).
  Swap and flip sweeps: `nvma_surface_blit.cc` 312 to 296.
  hp12: `FUN_0814a2e0` with two expected-true tests and `k[4]` declared first, 248 to 235 ld.py lines.

## NVMA device, errors and objects (0x8150160 on)

- `nvma_hw.c` is plain C on q3.3 (C++ rejects its goto into the block holding the message initializer); the fifo wait
  needs a `volatile` get pointer. Calls kept out of tail position as `r = f(o); break;`. Left in asm: `FUN_08150b80`,
  `FUN_081514a0` (large). `nvma_recs_init.c` copies the template through an inline `unsigned char rec_load(void *dst,
  const void *src)` with `__builtin_expect(src != 0, 0)`, bounds its loop with a local `unsigned int n = 2;` and
  skips with a plain `if ((id >> 4) > 3) continue;`.
- Parked in `park/`: **Hard-parked.** Rounds m8, m9, m10, m11, hp6, hp20, hp29, hp33. `FUN_081519c0` (`nvma_open.cc`, 17 of 145: the m8 sweep's success
  path as `if (nvma_dev_init(d)) { ...; return d; }` with the close/free after it, and swapped copy stores; left,
  regrename's picks in the info copy (`x30` through r0 where ours uses r11) and the two failure calls; the best of
  all 40320 orders of the eight copy stores is 17; m9: hard-register locals for the `close`/`free` addresses in the
  failure arms 66, an r0/r11 local for `x30`/`x38` 88, `nothrow` per callee and the plateau sweep stay 17; m10,
  from the regrename dump: the heads failure arm is renamed before the copy block, its `free` chain takes r0
  (tick 0 from the first block) and `close` r3 where the original has r3/r11, which needs r0-r7 picked once before
  it, as if the arm came after the copy block in insn order; that arm behind a `goto` after the function body
  changes global allocation (117), the label-arm sweep gives 17-119; hp6: the heads failure arm after the copy block (a `goto nomem` inside the init arm, both failure arms after the success return, or the count test and the allocation in one `||`) keeps one more callee-saved register (117-119), and without `-fno-strict-aliasing` the int/long field sweep stays at 97; hp20: one- and two-statement moves of the copy block stay 17-23; hp29: `close` returning `int` as in `nvma_destroy.cc` 58, the heads allocation and copy block as a `static inline` helper (not inlined at -O2; `always_inline` 104-107), and strict aliasing with a virtual base on `nvma_dev` or `nvma_rec` 17 (strict alone 97); hp33: `rno.py` reproduces every pick; seven chains differ by tick only, starting with the heads failure arm (the original's `close` address in r11 and `free` in r3, ours r3/r0), and no block order of `rno.py --orders 2` fixes any of them), **Hard-parked.** Rounds m3, m5, m8, m9, m10, m11, m12, hp6, hp15, hp20, hp23, hp29. `FUN_081504e0` (`nvma_rm_sync.c`, 39: `send` through a local function pointer, `-fno-cprop-registers`, plain
  strict aliasing and the `n[]` stores reordered by a sweep; the 54 notes below are from before) and **Hard-parked.** Rounds m4, m7, m8. `FUN_081505c0`
  (`nvma_rm_ops.c`: constants kept in r14/r8; the sync draft's flags give it 81; m4: the original has `m` at
  the frame base and `n` above it, every declaration order is 75-83; m7: `m` then `n` declared, `f` in the
  failure block, gives the original's frame, m@0, n@32, f@68, at 76; left, the original saves r8-r14 where ours
  saves r8-r12: two more pseudos live across the first send, and regrename then uses r8/r9 for the second
  block's `client`/`handle` loads; m8: `n` or `f` as an initializer list, 108 and 91). In `FUN_081504e0`
  `m.size` stored through `p = &m` gives the `@(24,r11)` stores and `if (!(d->flags & 2)) { second send }` the
  tail; left, ours keeps the `1` of `d->flags = 1` in r13 for `n[2] = 1` where the original rematerialises it and
  holds `0x85` and the send address instead (r14, r13). `-fno-gcse`, `-fno-thread-jumps`, `-fno-cse-skip-blocks`,
  `-fno-rerun-cse-after-loop` don't help; `-fno-regmove`/`-fno-cse-follow-jumps` give 67-70 with other registers.
  m9 (the sync draft is 37 over the whole span): hard-register locals for each `1`, `2` and `0x85` and the plateau
  sweep with every m9 mutation stay 37. hp15: the `m` zeros' high half takes r0 because the `client` load's r1 sits
  inside its range before regrename (the original's is r1); every one- and two-statement move of the `m` stores stays 37. hp20: the original rematerialises the `1` for `n[2]` where ours keeps `d->flags = 1`'s register live across the first send; `p->size = m.offset`, a `long long` zero local for both, `m.handle = 0` next to the flags store, `n[2] = n[3] - 1` and a `volatile` `flags` stay 37, `n[2] = d->flags` 78, a byte `flags` 100. hp23: appended to `nvma_recs_init.c` (its neighbour) 50, 43 with `-fno-cprop-registers`. hp29: `unsigned int` flags as `nvma_mem_alloc.cc`'s `caps` 39, the draft as C++ 37-39, without `-fno-cprop-registers` 50.

## NVMA fifo, RGB surfaces and display layers (0x814b960 on)

- q3.3 C++, mostly with `-fno-strict-aliasing`. The atomic increment in `FUN_0814bb00` is SH-4A `movli.l`/`movco.l`,
  written as inline asm with `.short 0x0163`/`.short 0x0173` because build.sh assembles for plain SH-4. Ops pointers
  whose result is ignored return `void`; `b | (a << 16)` operand order matters. Left in asm: `FUN_0814cbc0` (jump
  table with case code in the .S data).
- Parked in `park/`:
  **Hard-parked.** Rounds h4, h5, h8, h10, hp14, hp19, hp22, hp27. hp22: the draft without its launders and `volatile` is 96/94 (and 92 for the download under `-fno-strict-aliasing`); `nvma_dev` in alias set 0 (an `NvVB` member in its first pad) takes the pair to 115 in sum (from 117), the flag sweep nothing. hp19: the upload's copy arm written in the original's evaluation order, `int off = r.y0 * s->pitch + r.x0 * 4; src += (r.y0 - rect->y0) * pitch + (r.x0 - rect->x0) * 4;` with `s->mem.addr + off` in the call, no launders and a plain `int pitch`, already has the original's 20-byte frame and `y0` spilled as a short at @16 (68; `short y0`/`int y0`/`dst` locals, `src +=` split or in the argument and source-first orders are 78-93); a greedy launder sweep over it gives 54 (`+r` of `s` and `rect` at the arm's top, of `src` after the clamp), but the plain `pitch` puts the download at 64, so the pair stays at 56/61. hp14: the copy arm written in matched `nvma_bsurf_upload.cc`'s shape (no launders, `p` or `y0` locals, plain or `volatile` `pitch`) is 94-99: every callee-saved pick moves one register. The original reads `s->pitch` once (r7, used for the multiply and the argument), while the draft's `volatile` reads it twice. `FUN_0814c280`/`FUN_0814c4e0` (`nvma_rgb_surf_io.cc`, 101/92: `rect = &r` before the default rect's stores (as
  in `nvma_bsurf_upload.cc`), a `short y0` local in the copy arm and `src += ...`/`dst += ...` before the call
  (the bound flag then spills as in the original); left, every value crossing the calls is one callee-saved register
  off (original fifo r9, `s` r10, `rect` r11, `dev` r12, `st` r14; ours `s` r9 .. `st` r12, fifo r14) and the upload
  frame is 4 bytes short; declaration orders, the `bound` type, `int y0` and the address operand orders don't move it;
  h4, 87/78: a `"+m"` launder of `y0` spills it as the original does, but at @8 with the bound flag at @12, the
  original's slots swapped; h5, 67/64: every callee-saved pick and the bound flag's slot match with no
  `src`/`dst` launder at entry, one just before the `src +=`/`dst +=` in the copy arm, `fifo` laundered twice and
  `ret` declared after `fifo`; left, the original's `y0` is a reload spill (stored through `@(r0,r15)` after the
  bound flag's slot), ours keeps it in a register: a `"+m"` launder or `volatile` gives the slot before the flag's,
  and `y0` types, declaration places and operand orders don't spill it; h10, 56/61 (the h8 counts): the replay,
  now per function, finds only 8/4 differing chains of the 48/39 it can map, the rest is the copy arm's address
  maths, which reload schedules around the `y0` spill; `short`/`unsigned short`/`int`/`volatile short` `y0` times
  three statement orders, with and without the launders, are 56-109), **Hard-parked.** Rounds m3, m4, m5, m6, m8, m9, m10, m11. `FUN_0814c980` (`nvma_layer_create.cc`: `fmt` vs `h` spill; m4: plain stores for the two
  `__typeof__` pointer stores 58-60), **Hard-parked.** Rounds m1, m3, m4, m5, m6, m8, m9, m10, m11. `FUN_0814cec0` (`nvma_layer_surf_stamp.cc`: `l` copy to r8; per-field
  copies 49 and a slot pointer local 59 are worse; m4: Ghidra's main-path-first order and `k = !(rec[1].queued <
  rec[0].queued)` 47-118, the draft without its `asm volatile` 47).
  hp27: strict aliasing alone is 56/61; virtual bases on `nvma_plane`/`nvma_surf` stay 117 in sum (`nvma_dev`, hp22's, 115).

## NVMA vmix, decoder RPC and RM memory (0x814db60 on)

- q3.3 C++; RM control messages go through `FUN_0815a4a0`/`FUN_0815b060`/`FUN_0815b5a0`. `d_082c5438` is
  `d_082c53f8 + 64`; declaring it so gives the original's `mov.l @(0,rN)` loads. Left in asm: `FUN_0814e040`,
  `FUN_0814e580`, `FUN_0814fde0` (large), `FUN_0814f060` (same duplicated block as `FUN_0814ef40`), `FUN_0814f680`
  (same `clrt; movt` as `FUN_0814fa60`).
- `nvma_heap_alloc.cc`: the `id == 1` arm out of line at 0x814f020 with its own caps compare is the plain test
  in `if (id == 1)`, the other arm `id = 1; unsigned int c = d->caps;` before the same test; `d->handle` is an `int`
  (as `long` its load no longer waits for the `int` store `m[0] = d->client`).
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_0814f320` (`nvma_chan_alloc.cc`: same size, 107 diff lines; the original keeps
  `h` in r14 and the constant 2 in r13, and its send-15 failure path stores a fresh `#2` instead of reusing that
  register, so it is not crossjumped into the send-13 failure; `nvma_error = 2` before `free`, a named `e`, a shared
  `fail2` label, a `const` error and `!d->hw` for the `clrt; movt` fields don't help).

## NV graphics pushbuffer emits (0x81520c0 on)

- q3.3 C++ with `-fno-strict-aliasing`. Left in asm: `FUN_081520c0`, `FUN_08153920`, `FUN_08154060` (large),
  `FUN_08152ea0` (double-precision 3x3 matrix code).
- `nvma_cct_xy` (colour temperature to CIE xy in double) needs each branch's four constants assigned in polynomial
  order; another order adds FP register copies before the multiplies.
- Parked in `park/`: **Hard-parked.** Rounds b31, b34, b37, b38, b39, b40, hp1, hp11, hp19, hp22, hp27, hp32. hp32 (21 to 11, now in `park/`): b40's `fl.cc` with the kick called through an r0-pinned, `"+r"`-laundered pointer (`register void (*k)(nv_fifo *) __asm__ ("r0") = nv_fifo_kick;`) keeps the kick chain out of regrename and gives every register of the original. Left: sched2 issues the `put` store before the kick address load (equal priority 18, the store has three dependents to the load's one) and, after the call, the `set_dst` store and the `flags` load ahead of the `bind` store and the release address load. None of the 120 orders of `set_dst`, the `fl` read, `bind`, `store` and `submit` after `load` is below 11 (bind, set_dst, fl first is 14); without the asm the pin is lost (46), an `int` kick (pinned or not), `"=r"`/`"0"` forms, a volatile asm and pinning `load` in r8 too are 14-80. hp22: strict aliasing with only `nv_fifo` in alias set 0 (a virtual base) gives b40's 21 again (plain strict 159); adding any of the `nv_gr*` structs keeps 21. The draft without its `handle` asm is 30. hp19: `register` locals in r13/r8 for the submit/load addresses, set after `NV_OUT(f, 4)` or `NV_OUT(f, 0)` and stored after the kick, are 50-77 (set before the four-word `NV_START`, 242). hp11: strict aliasing (for an early `flags` read, plain, as a local after the kick or through a volatile read) changes the NV_START fifo code from the prologue on (159-180); a volatile `flags` read under `-fno-strict-aliasing` stays at 21. hp1: the original's kick address keeps r0 although `set_dst` takes r0 after the call, which fits the kick call ending a basic block at rnreg time (its chain renamed before the post-call block's); a label after the kick kept by a dead `&&label` asm changes nothing, because flow deletes the label before rnreg; the binary's per-file flag variants (`-fno-strict-aliasing`, `-fno-optimize-sibling-calls`, `-fno-regmove`, `-fno-gcse`, `-fno-cse-skip-blocks`, `-fpcc-struct-return`, no `-frename-registers`) singly and in pairs are no better (21 and 35). b40: with `ops->load` stored first after the kick and `surf`/`sync` written in place (no locals, no handle asm), sync takes r8 like the original (21, `out/wip/unpark-iom-b40/gr/best.cc`); adding `unsigned fl = ops->flags` right after the `set_dst` store and `ops->flags = fl | 1` at the end gives every post-call register of the original (35, `fl.cc`), but the kick's address chain is then renamed to r5 (r0 ticked by `set_dst` first), so neither it nor the `load` address is hoisted over the `jsr`. The original's kick address stays in r0 because it was loaded early (live over the last NV_START stores) or not renamed; a `void *ld` or function pointer local before the kick is moved back to its use by local-alloc's `update_equiv_regs` (one set, one use). `FUN_08153560` (`nv_gr_init.cc`: submit/load addresses preloaded into r13/r8 before the `FUN_081519a0` call; b31: the order bind, set_dst, load, submit, store is 21,
  every order of the five stores stays 21, an r14 pin on the base alone 24, and pins on top of the 21 don't help;
  the original's pool loads submit first; the draft in `park/` now has that order; b34: the original reads
  `ops->flags` before the `@60` and `surf` stores, but an `int fl = ops->flags;` read at any point of the store
  block is 21-46 (154 under strict aliasing); b37: 600 random store orders on devbox bottom out at 27,
  without the handle asm 30; b38: the three failure tests merged into one or two `||` tests, with or without an
  expect, lay the `return 0` out inline, 152-154).
  b39: the original keeps the `nv_gr_load` address in r8 across the kick call (stored after it), so the kick's
  address finds no call-saved register and stays in r0 (`jsr @r0`): before renaming that address was already
  live over the call. `goto fail` to a label after `return 1` on any subset of the three tests (with or without
  expects, with or without the `handle` asm) is 21-174; an `int` kick, and an address local before the kick
  plain (30) or laundered (87-93), don't give it.
  hp27: hp22's strict `nv_fifo` virtual base without any sweep asm (dj.py) is 29; with the asm 21 as before.
- `FUN_08154e00` (nv_gr_bind) needs its floats set as v[4], v[0], v[1], v[5], v[2], v[3]. `FUN_081565e0`
  (`nvma_vip_alloc.cc`) reads `v->w`/`v->h` in the expressions, `v->pitch * v->h`, and frees and returns in the
  failed-allocation arm (no `goto`). Left in asm: `FUN_08155400`
  (copy_rect, large). Parked: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `FUN_08154c80` (`park/nv_gr_copy_field.cc`: `src`/`w`/`x` kept in stack slots, frame 12
  vs 8); VIP capture object (type 9, struct size 144): **Hard-parked.** Rounds b26, b28, b29, b31, b32, b33, b34, b35, b36, b38, b40, hp1, hp11, hp14, hp19, hp22, hp27, hp32. hp32: rno.py on the asm-free draft (5) finds one chain,
  the `x4` load, a tick difference: the zero (`or r0,r7`) and `x0` chains are renamed zero first (r0) then `x0`
  (r2), so `x4` takes r0; the original's r2 needs the `x0` chain renamed first, i.e. closing after the zero's, but
  the DImode `|=` splits low word first. Keeping `x0` live past the `|=` (an asm use of the low word) is 85-86, a
  `"+r"` `x4` local 18-20, the `=z` dummy elsewhere or non-volatile 5-49. hp22: strict aliasing with only `nvma_vip` in alias set 0 (an `NvVB` member with a virtual base in its first pad) gives the same 5 as `-fno-strict-aliasing` (plain strict 41), and 48 `*ts` forms on it (`x4` stored by `<<= 32`, `(u64) << 32`, word stores, `*ts = 0; |=`, `*= 2^32`; `x0` or-ed plain, cast, masked, `+=`, `<< 32 >> 32`) stay at 5 or worse, as on the plain draft. hp19 (9 to 4): `*ts = v->ents[i].x4; *ts <<= 32; *ts |= *(unsigned long long *)&v->ents[i] & 0xffffffffULL;` with no asm is 5: the masked 64-bit read gives the original's `add r3,r7; mov.l @r7` and its own zero for the high word (C-BYTE-MATCH.md), and `*ts = x4; *ts <<= 32` gives the copies of the forwarded `*ts`. Left: the `x4` load takes r0 where the original has r2 (so the high-word zero cannot be hoisted between the two stores): in the block's rename order the `x4` chain closes first and is renamed last, after the zero and the `x0` chains have ticked r0 and r2. A `"=z"` dummy before the `|=` makes it 4 (the draft). `(u64)x4 << 32`, an `unsigned hi` local (pinned r0-r7 or not), word stores of the first `*ts`, a masked or shifted 64-bit read for `x4`, `<< 32 >> 32`, `(unsigned)` and `+=` for the low word, two `if (ts)` blocks, expects and strict aliasing are 5-85; an r0 window held over the `x4` statements by asm is 23-63. hp14: the original's `mov r2,r5`/`mov r4,r6` are cse's copies for a `*ts` reread it forwarded (no reload of `*ts`), and its x0 address is `add r3,r7; mov.l @r7` because r0 already holds the zero-extension's high word; expand sets that word after the x0 load, so ours takes r0 for `@(r0,r7)`. 23 forms (`t` locals, `*ts = *ts | x0`, casts, `z |= x0`, union and word views of the zero, with and without strict aliasing) are 25-100. hp11: `x4` read into a local and the first `*ts` written as two word stores gives the original's `x4` copy, but the high-word zero still loads after the `x0` load (26); strict aliasing with a volatile read of `v->ents` for `x0` lets flow delete the first `*ts` store (24). hp1: the binary's per-file flag variants (`-fno-strict-aliasing`, `-fno-optimize-sibling-calls`, `-fno-regmove`, `-fno-gcse`, `-fno-cse-skip-blocks`, `-fpcc-struct-return`, no `-frename-registers`) singly and in pairs are no better (9). b40: without the asm, `lo` locals, `^=`, `(u64)0 << 32 |` and `t`-then-`t | x0` forms are 25-32. `FUN_081567c0` (`park/nvma_vip_next.cc`, 4 since hp19, above; before, 9 with an asm use of `ts` between the two `*ts` stores: the original keeps
  the stored words in registers (`mov r2,r5`, `mov r4,r6`) and loads `mov #0,r0` before `x0`, so the `x0` load is
  `add; mov.l @r7` where ours indexes `@(r0,r7)`: the zero high word of `x0` is in r0 before the `ents` reload;
  a 64-bit local, `<<=`/`|=`/`+=` and cast forms give 25-33; b26: the entry as an NV notifier
  `{ u32 ns[2]; u32 info32; u16 info16; u16 status; }` (9 with the asm use, 25 without), `*ts = x4; *ts <<= 32;`
  then `|=`/`+=` (13-25), an entry pointer (38-41); b28: a 64-bit local stored then or-ed and stored again,
  `hi << 32 | x0` twice, `*ts = *ts | x0` are 25, and `-fno-strict-aliasing` off 16; b29: `t = x4 << 32; *ts =
  t; t |= x0; *ts = t;` keeps `*ts` in registers as the original but loads `x4` straight into the pair's high
  word (the original copies it, `mov r2,r5`), 25; r0-r7 pins on the zero, `x4`, `x0` and the entry are 24-38;
  b31: an `unsigned hi` local gives the original's copy but scores 32-34, and r0-r14 pins on the draft stay 9;
  b32: the original's `*ts` value is the stored pair itself (no reload), `t = (u64)x4 << 32; *ts = t;` with an asm
  use of `x4` before `*ts = t | x0` gives its `x4` copy into the pair (32), but `x4` then takes r0 and the `ents`
  reload goes `@(r0,r7)`; volatile `*ts` stores or reads, word stores of `*ts` and an r2-pinned `x4` are 13-66;
  b38: `t |= x0`, `*ts = t | x0`, `*ts = t = ...` and a separate `lo` local are 25, `t += x0` 31;
  b33: the `t` pair with asm uses of `t`, `ts` or `x4` between its two stores is 22-51; b34: without the asm, `t`
  pairs with an `unsigned long long lo` local, `*ts = *ts | x0`, `+=`, word stores into `t` are 25-97, and 42-81
  under strict aliasing; b35: r0 held over the `x0` load by an `"=z"` def and a `"+r" (x0) : "z"` tie, or the
  zero high word as a `"+z"` asm operand or-ed in, with or without the asm use of `ts`, are 42-101; b36: the high
  word as an `"=z" : "0" (0)` output or an r0 `register` zero or-ed in is 9-66),
  hp27: virtual bases per struct (strict or not) and the draft without its asm are 4-5.
  **Hard-parked.** Rounds m3, m4, m5, m6, m8, m9, m10, m11. `FUN_08156860`
  (`park/nvma_vip_capture.cc`: registers, 0x8000 loaded twice; m4: the original stores `misses = 0` before the
  blit call, but that order is 110 and a swap sweep on it 107).

## nvDsp resource-manager client (0x8156da0 on)

- q3.3 C++. Client list `d_08382160` (id +0, sub-id +4, fd +8, next +108). Unlabeled data via `.set` off
  `d_082c53a3` (+0x18b/+0x1b5 query/program param tables, +0x1c9 lock, +0x1d9 closed flag). 64-bit zero pairs come
  from a `long long` field or union; `{0}` plus an explicit field store; struct copies to load both words before
  storing. Left in asm: `FUN_081570c0`, `FUN_08157640` (large). `FUN_081596e0`'s reply check keeps `ev | low` in a
  variable and ORs `0x80`/`0x40` at each use; `0x80 | ev | low` in a variable sets r12 before the `m->id` load. The map
  entry's start/end are `char *` (as `unsigned` the stores schedule differently); a `const` length parameter keeps regmove from adding into it.
- `nvma_bsurf_upload.cc` (`FUN_08156da0`): the empty-rect return inside the `if (r)` arm, `r = &rc` before the
  default rect's stores, the source offset into a new local with `r->y0` read into an `int` first.

## NVRM client layer (0x8159ba0 on)

- /dev/nvminirm0 control device, client list, devctl wrappers. The devctl status shape `cmp/pz; movt; tst; movt;
  movt` comes only from a `static inline nvrm_ioctl(fd, cmd, p, n, out, extra)` that returns 1 on devctl < 0 and
  memcpys `extra` bytes when non-zero, called with `out = 0, extra = 0`; the `mov #0; tst` lookup from a `static
  inline nvrm_find(id, dev)` returning the node or 0. The RM control senders `FUN_0815b5a0`/`FUN_0815b940` use the
  same shape but dispatch through `braf` tables with case code in the .S data; they and `FUN_08159c00`,
  `FUN_0815a4a0`, `FUN_0815b060` (large) stay in asm.
- Parked: **Hard-parked.** Rounds h1, h2, h4, h6, h7, h8, h10. `FUN_0815b5a0` (query, 0x815b5a0-0x815b940) and `FUN_0815b940` (program, 0x815b940-0x815bc20, before
  `nvrm_client.cc`), the RM control senders `(client, object, cmd, params)`, first draft `park/nvrm_control.cc` (both
  in one file; score each alone, query 323 of ~460, program 204 of 384). `getExtraParamSize` gives the parameter size
  (5 above 0x3b8), `nvrm_find` the client (2), a 16-byte header with the data after it is `devctl`'d
  (0xc3c80524/0xc3c80525) through an inline that copies the parameters in and out, and `switch (cmd)` covers the
  pointer fix-ups (query 3/4/6, program 8 and 1/16; GCC's decision tree, the object-type `switch` a byte `braf`
  table). The status tail is nested `if (err == 0) { err = m.status; if (err == 0) { ... } }` (`&&` gives
  `movt; and`). Left: the original keeps `a`/`b` in r13/r14 and spills `s4`/`s5` (frame 0x3d4), and computes the
  size as `extra + size + ((r15 + 16) - r15)` without folding, rematerializing the data address at each use; ours
  keeps the data pointer in r13, folds the 16 and spills `b` too (0x3d8). A data pointer local, the data as a
  separate array, a hand-written `devctl` sequence instead of the inline, other declaration orders and a `char`
  object-type count (Ghidra's type for the byte table) don't change it.
  In the query the data pointer lives in a stack slot stored in every `cmd` arm (bbro copies of one store).
  The query without the `d` local (`data` written at each use) and with cases 4 and 6 merged is 310 (323 before).
  For the program, the unfolded `(r15 + 16) - r15`: `(int)` or `unsigned` casts of the difference, `n += ...` in
  two steps, copies of `m`/`d` inside the inline, `void *&d`, `&data[0]`, the data as a member of the message
  (`char *const data = m.data`), `s4`/`s5` as an array or declared apart, `-O1`, gcc 3.4 and the single `-f`
  flags (gcse, regmove, cse-follow-jumps, if-conversion, crossjumping, reorder-blocks) don't give it (204 or
  worse).
- `nvrm_open.cc`: the version struct's `c` takes the first `devctl`'s zero argument through an r9-pinned `zero`
  (the second `devctl` gets a plain `0`), and the version test reads the high word as `((int *)&v.a)[1]`.

## minirm client, NVMA ring and overlay pushbuffer (0x815c0a0 on)

- q3.3 C++; ring and pushbuffer files add `-fno-strict-aliasing`. Callee return types change register choice
  (`FUN_0815c860`, `FUN_0815d4e0` matched only with the right `int`/`void` callees). Overlay coefficients are written
  inline as `(s->off[i] / 2) & 1` and `(short)(s->off[i] / 2) >> 1` so they reload after each store. Left in asm:
  `FUN_0815d020`, `FUN_0815db60` (large), `FUN_0815d560`, `FUN_0815d860`, `FUN_0815e100` (`braf` jump tables with case
  code in the .S data).
- Parked in `park/`: **Hard-parked.** Rounds m1, m3, m5, m6, m8, m9, m10, m11. `FUN_0815c120` (`nv_rm_map_region.cc`: offset high word in r11; the size as
  one 64-bit expression gives 76, operand orders, a split size and a 32-bit difference none), **Hard-parked.** Rounds m3, m4, m5, m6, m8, m9. `FUN_0815cac0`
  (`nv_rm_mmap.cc`: one more callee-saved register and preloaded call addresses; `nv_rm_map_add.cc` took `long`
  `start`/`end` fields for its store interleave), **Hard-parked.** Rounds m3, m4, m5, m6, m8, m9, m10. `FUN_0815cdc0`
  (`nvma_tv_mode_fit.cc`: `m` in r6; m4: the original
  calls `nv_mode_update` with `jsr` (no sibcall), stores `rate` before it and again in the slot, saves only r8/fr12
  and places the `0xc001` arm last; the test without expect 135, `-fno-optimize-sibling-calls` 145; m5:
  `m->rate = rate; nv_mode_update(m); m->rate = rate;` gives the `jsr` shape at 256 bytes against 224, with `m`
  copied to r9 where the original keeps it in r6, `t` in r5 and `n` in r8), **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `FUN_0815e600` (`nvma_vmix_hw_init.cc`: store schedule around the kick). `nvma_ring_wait_fence.cc` returns
  early under `__builtin_expect(..., 1)` and loops `while ((r->fence = r->dev->hw.fence + r->fence_base) < target)`:
  the assignment in the loop test hoists 0x33c and the ops address above the first test.

## NvThreadingQnx (0x8162ec0 on)
- 0x816a020-0x816d9e0: CNvSpy debug server (proxy, server-thread command handlers, socket I/O, message queue) and
  `std::vector<void*>` members matched by explicit instantiation from the SDK headers. `bool ok = hr >= 0; if (!ok)`
  gives `not; cmp/pz`; `this+124` bases are just displacement limits. The send (`nv_spy_send.cc`) passes `Data()`
  inline as the last argument, so `&order` and `n - 4` are computed before that call. Parked:
  `FUN_0816c220` (`park/nv_spy_run.cc`, 120 of 288: the original hoists the `recv` and trace-object addresses, so
  loop.c is on (154 to 137 with `-fno-loop-optimize` dropped), `s->msg` is loaded once for `Data()` and `SetSize`,
  and the failure test is `bool bad = (unsigned)hr >> 31; if (__builtin_expect(bad, 1))` (120). Left: ours also
  hoists the trace size `0x2000` (r14, the original's `recv` register), tests `hr` with `cmp/pz; negc` where the
  original has `not; cmp/pz`, drops the loop test on the failure path (the original keeps `tst r9,r9` after `cont
  = 0`) and loads `memcpy` per call where the original keeps it in r13 for both; `~hr >= 0` gives `not; cmp/pz`
  (137), `NvTraceInit`, `-fno-builtin-memcpy`, an asm-named `memcpy` and `cont = ok`/`hr >= 0` don't help). `CNvSpyServerThread` (`nv_spy_server_thread.cc`): the serializer member derives virtually from its
  interface, which takes the alias set from every `this->` access, and the interface's inline destructor is virtual.
  The SjLj thread and diag-info handlers (`nv_spy_thread_info.cc`, `nv_spy_diag_info.cc`) need the reply behind a
  union with a char array (a plain struct gets an extra loop giv and stores `err` after the vector loads), the trace
  object built by placement-new `NvTraceInit`, and a `*const` handler parameter: a plain one is spilled ahead of the
  SjLj context stores and the stack adjust is scheduled before the landing-pad address loads.

- platform/NvThreading/Qnx/NvThreadingQnx.cpp: CNvThreadingQnx vtable at 0x82b53d0 (mutex, event, semaphore, timer)
  and its singleton getter. Imports marked `weak` in layout/io-media-nvidia.link (`pthread_mutex_trylock`) must be
  declared `__attribute__((weak))`, or the dynsym binding changes. `FUN_081638e4` really starts at 0x81638e0. Event
  create needs its error block as `if (0) { fail: ...; }` before the success path; event wait writes each timeout exit
  inline so they cross-jump. Left in asm: `FUN_081609e0` (attribute packing, table index accumulating across loop
  passes), `FUN_08160c80` (double-precision display timing), `FUN_081600c0`, `FUN_08160e80`, `FUN_08161a20` (large).
- 0x81641c0-0x8165fe0: thread/timer members of CNvThreadingQnx (labelled member declarations), the
  `std::map<int, NvThreadInfo*>` instance built the `nv_dev_factory.cc` way, and the NvThreadingClasses.cpp wrappers
  (CNvMutex, CNvAutoLock, CNvEvent, CNvSemaphore) as plain labelled functions. `!(it == end())` instead of `!=`;
  `__builtin_expect(..., 0)` on the getschedparam/pthread_create/join error blocks.
- 0x81665a0-0x8169fc0: CNvTimer (vtable 0x82b5528), CNvThread and its autolock, CNvThreadPriorityBoost, the
  microsecond clock and CNvSpyRequestListenerThread state setters. CNvThreading vtable slots from 14: TimerCreate,
  TimerDestroy, ThreadCreate, ThreadPriorityGet, ThreadPrioritySet, ThreadDestroy, ThreadGetCurrent, GetTimeMs,
  ThreadGetId. `IsSucceeded` must be a `static inline bool` (a macro folds to cmp/pz). first.sh/ms.sh only find free
  functions defined at line start, so methods are written as labelled free functions. The thread registry's
  `Register`/`Unregister` return `int` (their call addresses sit in r0). CNvThread's `m_bSignal`/`m_bOnce` are
  `long`: as `int` their zero stores conflict with the `int` parameter loads and go first.
  `nv_timer_thread.cc` (0x8163fc0, the timer thread): loop.c hoists only the `pthread_cond_timedwait` address
  (`-fno-loop-optimize` hoists the lock's instead), and the seconds are an `unsigned long` local, `ts.tv_sec = sec;
  ts.tv_nsec = (next - sec * 1000) * 1000000;`.
- Parked: `FUN_08168ba0`/**Hard-parked.** Rounds m3, m5, m6, m8, m9. `FUN_08168de0` (`park/nv_spy_listener_ctor.cc`, CNvSpyRequestListenerThread
  constructors: the member-struct init stores are scheduled differently; plain body assignments were worse),
  **Hard-parked.** Rounds m7, m8, m9, m10, m11, m12, hp2, hp6, hp10, hp20, hp29, hp33. `FUN_081608c0` (`park/nvma_ring_term.cc`, 17 of 144: m12: the busy wait as `goto test; body: wait(); test: if
  (busy) goto body;` puts its block before the test's, which fits every regrename pick (rnsim); left only the
  reserve arm's own `put` load and the 4-byte pool shift it causes. Before m12: the first wait loop calls through `nvma_ops_obj.wait`
  (`@(0,rN)`), the second through `nvma_ring_ops_obj.wait`; left: the busy loop's registers and the reserve arm reloading `put` into r3 and jumping past the loop head's load; Ghidra's
  `if (!(put & 15)) goto load; reserve; put = r->put; while (put & 15) {...; load: put = r->put; }`, `while`,
  `for` with a `put` local, and `% 16` forms give 26-109; the goto form makes the first wait loop multiple-entry, so loop.c skips it, and Ghidra's single-entry `if (get != put) do {...} while (get != put)` hoists both 0x1fc and the ops address (32) where the original hoists only 0x1fc with its back edge on that load; busy-loop forms, a volatile pointer and a function-pointer local give 23 or worse. m7: in ours the busy loop is
  "ignored due to multiple entry points" (`-dL`), and all its registers are r1 before regrename, so its r9/r6/r0/r10
  in the original are regrename's tick order, set by the insns renamed before it: the reserve arm's extra
  `mov.l @(20,r8),r3; mov r3,r0` is the likely cause, so the busy loop should follow once that arm matches. A
  `goto test` into the loop with the arm's own `p = r->put` (local `p`, 23) crossjumps the arm's load into the
  head's, since both get r3 then r0; the original's head loads r0 then copies to r3. `goto retry` around the busy
  loop, nested `for`/`do while (0)` forms and a pointer local for `dev`, `busy`, `ops` or the handle all stay 23; m8: rotated `while` forms 88, a `p = r->put` local per iteration 23-50, and the
  reserve arm with its own copy of the test jumping into the body 82-99; the generic sweep stays at 23; m9: the busy
  and fifo addresses from a hard-register `0x1fc`/`0x200`/`0x2fc` constant 23-46, the plateau sweep with `nothrow`,
  hard-register copies and member offsets stays 23; m10: each `if` arm behind a label after the body, 23; m12, with
  the new busy loop: `while`/`for` pad loops 40-107, a `put`/`p` local loaded in the arm with `goto` into the test or
  body 83-107, and `void` reserve 64 (frame slot); hp2: the original's loop head loads `put` into r0 and copies it
  to r3, the arm loads r3 and copies to r0, so the two test copies were different RTL before crossjumping kept only
  `and`/`tst`/`bt` shared; an arm with its own test jumping to the body or to `done`, a `p` local per copy, a
  `t`/`p` pair in the head and a duplicated `while` are 53-103, `out/wip/unpark-hp2/ring_term_variants.txt`). hp10: in the head the loaded pseudo dies in the `and` and a copy carries `put` into the body (load r0, copy r3), so the original's RTL had two pseudos where cse leaves ours one; an arm with its own `p = r->put` and `goto` into the test, with `__builtin_expect(p & 15, 1)` or a `!(p & 15)` goto, keeps the layout (17) but both copies load r3 and crossjump whole; `t = r->put; p = t` and `while`/`for` forms 17-107. hp20: a `for` with a `p = r->put` test local, a body-local `p`, `if (...) do ... while`, `% 16`, the pad loop inside the reserve arm and a `put` local reloaded per iteration are 87-107. hp29: the matched `nvma_ring_reserve.cc` pad loop (`put` reloaded after the store) 44, `while ((put = r->put) & 15)`, `for (;;)` with a `t` local, `r->put % 16`, `while`/`do` inside the reserve arm 38-107; `volatile` hw fields and a `void` reserve (as the matched siblings), every single `-f` flag and virtual bases on `nvma_dev`/`nvma_hw` stay 17. No form loads the head's `put` into the `and` register first. hp33: `rno.py` reproduces all 23 regrename picks and none differs from the original, so only the pre-rename head (load into r0, copy to r3) and the arm's extra load are left; `(put = r->put) & 15` as the loop test with and without the arm's own load and `goto` into the test, and a separate test temporary `t` set in both the head and the arm are 88-107.
  `nv_spy_listener_run.cc` (CNvSpyRequestListenerThread ThreadProc
  0x8169800, LSDA 0x837c5c0) needed `erase` behind an inline helper (compiled before ThreadProc, so nothrow: no
  call-site store), the client test as `if (client) {...} else`, `void *t = new ...` before `push_back`, an enum
  `type` with an `int` thread field for the packet's zero-store order, and the trace object built by placement-new
  `NvTraceInit` like `nv_spy_thread_info.cc`: field stores order the lost-connection path's init differently.

## BT demux (0x80f5400)

- `nv_bt_src_open.cc` (`FUN_080f5a80` and the getters hidden behind it): the file at s+0x88 is a sub-object with an
  inline `open(name, mode)` (close if open, `fopen`, `return fp ? 0 : 0x8000000a`), called as
  `s->file.open(s->name.c_str(), mode)`. That gives the `this` pointer its own register and keeps the result test
  apart from the `fopen` test.
- `nv_bt_src_parse.cc` (`FUN_080f5400`): the parameter itself is the moving pointer `p`, with a saved copy `const
  char *name = p` in the frame next to `s`; `off`, `plen = 3` and `min = plen + 3` as locals feed the trace-init
  stores. `s` is `NvBtSrc *const`: without it regmove folds `s + 0x90` (the string's `this`) into `s`'s pseudo,
  which then shares `s`'s spill slot and changes the allocation of the whole function.
- The class is `CDemuxBts : CDemuxBase, CBuffersFixed::ICallback` (+0x80), size 0xfc, vtable 0x82af97c, VTT
  0x82afa30; `CDemuxBase : INvRefCountImpl, CNvThread` (+8) with `INvRefCountImpl : virtual INvRefCount`.
- `nv_bt_src_read.cc` (`FUN_080f5d20`, slot 18): the sink's `fail` (slot 6) is `void`. As `int` its address
  pseudo goes to r0 in local-alloc, the result variable can't take r0 and the whole allocation moves. The
  returns go through one `bool ret` with `goto out` (`mov r1,r0` at the end), the `len != 0` exit sets `ret` on its own
  path, the file-read failure is `__builtin_expect(NV_FAILED(r), 1)`, and the buffer test is an inline `get()`
  (`this` = `&s->ptr` in r8).
- `nv_bt_src_create.cc` (`FUN_080f62a0`): `CDemuxBase **out`. With `CDemuxBts **` the two new-expression temps swap
  stack slots.
- `nv_bt_src_ctor.cc` (`FUN_080f4d40` C2, `FUN_080f5060` C1) and `nv_demux_base.cc` (`CDemuxBase` C2, C1, D2, D1,
  D0 from 0x80f6be0) are the real out-of-line ctors and dtor over `nv_demux_base.h` (`#pragma interface`: the bases
  with inline virtuals emit nothing). `CDemuxBts` keeps `Notify` (`FUN_080f6280`) as its undefined key function, so
  its vtable and VTT stay out. `INvRefCountImpl`'s inline dtor is `NV_ASSERT(m_ulRefCount == 0)` with the
  unit's own strings, `CNvThread::Create`/`Stop` are `void` (the call address goes to r0), `NvThreadPriority`
  needs `throw()`, and the `NvPtr` release is `T *p = m_pT; if (p) { ... }` (the `if (m_pT)` form moves the call
  out of line). `nv_demux_base.cc` drops its `-8` and vcall thunks with `-linkonce=`: the firmware has them as
  linkonce copies at the end of the unit, after `nv_src_cmd.cc` (`nv_src_cmd_tcf.cc` holds them).
- `nv_bt_src_dtor.cc` (`CDemuxBts` D1/D0 from 0x80f6400 with their thunks and the `Notify` -128 thunk): implicit
  dtor, `Notify` declared `inline` and defined after a root in a dropped linkonce section that placement-news an
  inline ctor (a root calling D1 inlines it and puts D0 first), `-linkonce=` keeping only the nine sections. The
  LSDAs (0x837be18/0x837be28) sit before the C2/C1 ones (0x837be38) and `create`'s while the code sits after
  `create`: the real unit compiled D1/D0 before C2 (the CDDA, AUD and MPA demux units show the same LSDA order) and
  its linkonce text went to the end. ld cannot put a later object's table first, so the two tables stay in the asm
  and `-lsda=<function>=d_<address>,...` (`tools/bind_lsda.py`) drops the object's `.gcc_except_table` and binds
  the functions' LSDA words to them.
- The other demux classes follow the same pair of sources (`demux_<fmt>_ctor.cc`, `demux_<fmt>_dtor.cc`, done for
  SBC, WAV, MP3, DTS, CDDA, AC3): only the members after the ICallback (+0x80) differ. `CBuffersHeap::ICallback`
  (DTS, AC3, MP3) or `CBuffersFixed::ICallback`; `CNvStreamDevice(int)` at +0x88 (C1 0x81986a0, takes a mode it
  ignores: 1 in SBC/WAV, 0 in MP3), `FqEv`, `CNvSectorFile` (CDDA), `NvPtr`, plain ints set by mem-initializers.
  Read the primary vptr off D1, `_ZTT` from C1's `VTT+4` literal, `Notify` from the last D0 thunk. MP3's
  0x1dc pointer is `+28` of a member struct at 0x1c0 whose inline dtor frees it (`delete[]`, no call-site
  store). All demux classes are in C now. MPG-TS, MPG-PS, MP4, AVI and ASF have a parser `ICallback` at +0x80
  (its methods the derived class overrides, with `-128` thunks, declared `inline` with empty bodies in the dtor
  file) and the queue `ICallback`(s) after it; the overriders and a new virtual take primary-vtable slots, so the
  construction-vtable literals in C2 only match with the full count. The dtor file's `CBuffersHeap` is 4 bytes
  shorter than the ctor file's (`b` + `CNvMutex` vs two ints + `mutex[2]`): pad the next member. ASF's parser D1
  is `thunk_FUN_08117500` (0x8117460), and its `std::map` `_M_erase` (0x8103620) stays in asm.

## CNvSocket (0x816dde0 on)

- Socket API wrappers (vtable 0x82b6090), q3.3 C++. `int fd = s->fd;` copied before the other locals fixes the
  get/setsockopt schedules; `bool` parameters give `movt; xor` where int tests give `negc`; `struct in_addr` must be
  `__attribute__((__packed__))` as in the SDK. `nv_socket_recv.cc` loads `int fd = s->fd;` first for the peek
  arm and reads `s->fd` inside `while (n)`: gcse's load PRE then gives the entry copy and the back-edge reload, and
  the `recv` address lands ahead of the `n` test; the peek arm returns `0x8000004e` for `EAGAIN`, else
  `0x8000000a`. `nv_socket_send_buf.cc` (`FUN_0816e5c0`) loads `int fd = s->fd;` before the branch, calls `send`
  through a local function pointer (its address loaded ahead of the `n` test), tests `__builtin_expect(n != 0, 1)`
  and ends the `for (;;)` body with `fd = s->fd; continue;`.
  `nv_socket_select_lists.cc` (0x816efc0) passes a second copy of each fd to `std::max` (`int t = fd; maxfd =
  std::max(t, maxfd);`).

## CNvSocket wait, allocators and CNvFileHandleQnx (0x816f260 on)

- `timeval` needs an `int tv_usec` and the seconds a separate `unsigned` local; the singleton getter needs
  `*(void **)&obj = vptr` for store order; the buffered read needs `__builtin_expect` on the `count == 0` half of the EOF
  test. Parked in `park/`: **Hard-parked.** Rounds m1, m3, m5, m6, m8, m9, m10, m11. `FUN_081711a0` with hidden GetPos/GetSize
  (`nv_file_seek.cc`: branch order matches with `__builtin_expect(old > f->pos, 0)`, but the original adds into the
  incoming r5:r6 offset while ours copies it; a plain `if (f->fd == -1)` puts the error return out of line as in the
  original but scores 66, ours holding `old` in r6:r7 against the original's r7:r8; `+= off`, `off + old` and an
  if-chain for the switch don't move it).

## Marshal strings, refcounted buffers, GUID and AES (0x817e640 on)

- Most of this range is SjLj and stays in asm; non-SjLj neighbours that share their `.S` (thunks
  0x817fa40/0x817fbe0/0x817fcc0) go with them. `CNvBuffer : INvBuffer : virtual INvBaseObject` (`nv_buffer.h`, the
  vbase shares the vptr at 0) with a `CNvBaseObject` member at +44 gives its C2/C1, D2/D1/D0 and accessors as the
  real hierarchy; asm vtables reach every function through `.global FUN_<address>`. A ushort thunk needs `volatile unsigned short
  t = v;` for its spill; the GUID ctor needs `d4[8] __attribute__((aligned(4)))` cleared by `__builtin_memset`.
- In asm: the NVIDIA Rijndael (key setup `FUN_08183e60`, encrypt `FUN_08184300`, decrypt `FUN_08184f80`), a modified
  rijndael-alg-fst v3.0 with FULL_UNROLL: u32 S-box at 0x83751c4, Te at 0x83755c4, Td from 0x83769c4, decryption
  tables built lazily into bss 0x83823f8 behind the flag at 0x83779ec, rounds at this+0x204, keys at this+4/+0x104,
  byte-wise output. Neither FreeBSD's nor OpenBSD's copy matches as is.

## Bit streams over memory and files (0x8181100 on)

- `FsVal` (vtable 0x82b836c: readers, bit getters and skips in slots 2-13, `SetVal` 18) with `FsMem` (0x82b8310,
  `nv_fs_mem.cc`) and `FsFile` (0x82b82b8, `nv_fs_file*.cc`, dtors in `nv_strm_buf_dtor.cc`) on top. The `throw(int)`
  readers each have a `cmp/eq #-1` landing pad (`__cxa_call_unexpected`); their LSDAs stay in asm through `-lsda=`.
  `FsFile`'s base init only matches with `const int order` set by a mem-initializer, `FsMem`'s only with a plain
  assignment. Left in asm: the base and `FsMem` D1/D0 at 0x8183000..0x8183060, and the
  UDF catch-block users 0x81802e0, 0x8180840 and 0x8180a80 (`nv_udf_find.cc` and `nv_udf_walk.cc` match
  with `try` around the whole body, `catch (int e) { return e; }` and `__builtin_expect` on the error returns).
  catch-block user 0x8180140..0x8180a80.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11, m12, hp6, hp23, hp29. `nv_udf_vds.cc` (`FUN_0817fe60`, CNvUdf volume descriptor scan, `try`/`catch (int)`): the
  frame, jump table and blocks match with a `goto` loop (a `for` hoists `&file` and adds four fewer slots), `case
  1..4, 7` labels, return statements and `__builtin_expect` on the AVDP test. Left: the `have_pd` test reuses the
  `r15+64` base of the `have_lvd` test (`@(12,r3)`) where the original reloads it as `mov #76,r0; @(r0,r15)`, as if
  the test were a jump target, and the block before uses r3 for that base instead of r2. Unused labels, nested `if`s,
  `do`/`while`, `&&`/`||` forms and `__builtin_expect` on either test don't change it. m10: moving each `if`
  arm behind a label after the function's `return` (what gave the sibling section filter its reload) stays 33.
  hp23: without its r1 pin and `"=z"` dummies it is 81; the scan as `for (;;)` with `if (have_lvd && have_pd)
  break;`, `do`/`while` or `while` on the two flags, and a label before the `have_pd` test, are 81-117. hp29: virtual bases on `CNvParseFile`/`CNvUdf`, strict or not, stay 33.
- UDF entry open 0x8180a80 (the UDF functions in `nv_udf_find.cc` and `nv_udf_walk.cc` match with `try` around the
  whole body, `catch (int e) { return e; }` and `__builtin_expect` on the error returns).
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_udf_open.cc` (0x8180a80: a stack `FsFile` of 0x44
  bytes, `switch (__builtin_expect(at, 3))`; case 3 loads the `&n->ext` slot twice where the original loads it once
  and crossjumps the `off` store into the shared tail; store orders, `e = &n->ext`, an `off` variable and the
  field types don't fix it).
- `FsFile::Seek` (`nv_fs_file_seek.cc`) aligns the position as `r = t % size; a = t - r;`: the remainder's
  `__udivdi3` and its spilled product come before `a`'s slot, which is the copy the read, `last` and `pos` use.
- `FsFile::Advance` (`nv_fs_file_advance.cc`) needs the read count as `unsigned long`: as `unsigned` its zero store
  schedules after the `&pos` spill's offset load.

## stdio file, byte-order stream and STL helpers (0x81725e0 on)

- stdio file class (vtable 0x82b6c94: path +4, mode +24, FILE* +28) and a byte-order stream over it (swap +8, native
  order +12, order +16, file as a virtual base through vptr-148). Vbase vcalls need `off = *(int *)(vt - 148)` then
  `*(Vt **)((char *)s + off)` for `mov.l @(r0,rN)`; `for (;;) { if (--n == 0) break; ... }` keeps loops unrotated;
  byte-swap writers need two separate write calls. An inlined `__gthread_active_p` must compare `&pthread_create`
  directly: a `static void *const` copy leaves a `.rodata` section. Callers of matched C code bind mangled names with
  `.set`, not asmtree-syms.
- `nv_file_stdio_read.cc` (read, write and the hidden getter at 0x8172940) needs `long long *const got` for the
  stack-argument copy and set_mode as `if (r < 0) return r; f->mode = mode; return 0;`.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_file_stream.cc` (rd_u64 0x8173400: `long long` count stored high word first, which rd_u16
  and rd_u32 (`nv_file_stream_rd_u32.cc`, with an inline `sw32()` for the swap) get from a
  `union { long long v; int w[2]; }` set low word first under strict aliasing; rd_u24
  (`nv_file_stream_rd_u24.cc`) keeps buffer and count in one frame struct, so the stores address `r15` directly, and
  needs the high word in alias set 0 (`union { int v; char c; } hi`) so it conflicts with the vtable load), wr_u64 and rd_u64 (~100 lines: the original keeps each
  64-bit mask constant in one register for both of its uses and saves r14; the masked terms in source order
  `(x & 0xffULL) << 56 | ... | (x >> 56)` are closest). Try strict aliasing first on the rest: wr_u16 and wr_line
  only needed that, wr_u32 (`nv_file_stream_wr_u32.cc`) that and the `sw32()` inline. rd_f32
  (`nv_file_stream_rd_f32.cc`) copies the bytes through `*d++` and needs `__builtin_expect(r < 0, 1)` on the
  plain read's test for the original's branch sense. rd_line (`nv_file_stream_rd_line.cc`) is rd_str's `while`
  with the read in the condition; the `for (;;)` with the tests as `break`s renames the loop body's chains first.
- CNvFileHandleLinux, CNvFileHandleQnx and CNvFileHandleCommon ctors/dtors (`nv_file_handle_*.cc`, classes in
  `nv_file_handle.h`). The Linux Open (`nv_fs_open.cc`) needs `switch (__builtin_expect(access, 1))`, so ce3
  hoists the likely arm's `strcat` arguments into the test, and `const int &err = int(*__get_errno_ptr())` for the
  error store ahead of the guard load. The Qnx Open (`nv_fs_open_qnx.cc`) adds an `open()` path for binary
  reads: `int ro = mode == 0; int na = access != 1; if (na & ro)` gives the `negc`/`and` test, and the two arms
  share one `return 0` after the `if`/`else`.
- The listener notify (`if (listener && id != -1) listener->notify(id, ev)`) loads id into r2 and copies it to r0
  for `cmp/eq #-1` because `notify` returns `int`: its call address takes r0 (`nv_fk_player_src_*.cc`). The
  same holds for any `mov.l @(r0,rN),r2; mov r2,r0; cmp/eq #-1,r0` before a virtual call through r0, and a
  callee's address loaded into r8 before its arguments means it returns a value (`int stop()`, `nv_obj_dtor.cc`).
- The AV clock's own units (`au_clock_time.cc`, `au_clock_seek.cc`, `nv_fk_src_now.cc`) need
  `-fno-strict-aliasing` for their store order; `au_cmd_send.cc` needs it off.

## NVTI audio callbacks, CNvAtapiQnx and byte I/O (0x817b000 on)

- `CNvAtapiQnx` Open/Close only match as member functions, the ctors and dtors only as the real hierarchy
  (`INvAtapi`, `INvRefCountImpl : virtual INvRefCount`); `AddRef`
  declared before the destructor keeps the vtable, VTT and the `INvRefCountImpl` linkonce dtors (and their LSDAs)
  out. Command is in `nvti_atapi_open.cc` (its unit), with the trace getter's guard test unexpected. Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, hp23, hp27, hp32. `nvti_atapi_wakeup.cc` (`FUN_0817d260`, same shape;
  hp32, on hp27's 19 (`out/wip/unpark-hp27/wakeup_19.cc`: a virtual base on the class, `-fshort-enums` enum cdb
  bytes): `-fsched-verbose=9` gives the `0x11c` constant priority 23 through the `x11c` store, whose anti
  dependence on the iov-address `r0` (`mov r15,r0` before the call) gives it 20; every early pick the original
  differs in (the constant, `#52`, `r4` copied before `#18`, the `cdb_len` byte) fits that store at 18 or less, but
  the tail's dependence graph is the same in both. `"+r"` launders on each constant (27-145), `x11c` through a
  pointer, an `int o = 0x11c` offset or a `(short)` offset (39-166), `unsigned long`/`int`/`const void *`/`long`
  iov fields (19-31), a `this` copy, `fd`/`cmd`/`parts` locals (19-72) and an `always_inline` member helper
  taking `cdblen`/`op`/`arg`/`flags`/`len` as parameters (19-208) don't lower it; nor does a `"+r"` sweep;
  declaring `cpt = {0}, sense[18], iov[3], r` in that order gives the 100-byte frame (cpt 0, sense 52, iov 72, r 96);
  hp23: rewritten in Command's statements (`SETIOV`, `if (res != 0 || cpt.cam_status != 1) { int r; ... }`, the
  trace getter without expect, no `-fno-strict-aliasing`) it is 41, from 128, and everything after the entry block
  matches; standalone or appended to `nvti_atapi_open.cc` scores the same. Left: sched2's order of the `cpt` stores
  (the constants' registers already match). The original issues the zero words in insn order after `@20` and the
  `cdb[0]`, `cdb[4]` and `sense_len` bytes after `@48`, so those bytes have one priority less than ours: in ours they
  conflict with the `SETIOV` stores (`<variable>.base`, char alias set 0). All 40320 orders of the eight field
  stores (41), every placement of the two `SETIOV`s and `x11c = 0` among them (990, 41-46), direct `iov[n].x` or
  struct-member iov stores (they take an `sp+72` base, 152), `memset`, a `cdb` pointer, a `p->` pointer, cdb bytes
  from a local array (167-234), `x11c`/`len` types, the bytes as `-fshort-enums` enums (no conflicts: they drop
  behind the iov stores, 42; its 40320 orders 42) and single `-f` flags stay 41 or worse.) `FUN_0817d440` (sense
  analysis, 818 lines) is untried.
  Wakeup, hp27 (41 to 19, the draft): a virtual base on `NvtiAtapiQnx` (strict; `x11c` and the other fields in alias set 0)
  is 33, and with it the `cdb_len`, `cdb` and `sense_len` bytes as `-fshort-enums` enums (one `nb` enum type) 19:
  alone the enums are 42 and the virtual base 33, so the bytes must conflict with the `x11c` store but not with the
  `SETIOV` stores. All 40320 orders of the eight field stores (50 at 19), the `SETIOV`s and `x11c` at every place
  (990) and the four bytes at every place (7920) stay 19 or worse; distinct enum types per byte field, `may_alias`
  on any subset of the word fields or iov members (256, 33-41), `int`/`unsigned`/`short` field types and hp18's
  flag sweep don't help. Left: sched2 issues the `#52` and `0x11c` constants at the top of the block where the
  original loads them just before their stores, `cdb_len` after the `@44` zero (original right after `@4`) and the
  `@36`/`@40` zeros before `@8`/`@12`/`@28` (original after).
- `nvti_atapi_disable.cc`: `struct timespec ts[2]; volatile int retry = 0;` gives ts at 0/8 and retry at 16; the
  zero in r13 is `register int zero __asm__("r13") = 0;` declared after the first `clock_gettime`, and the
  decrypt-failed trace's `x4 = 0` takes it through a second inline trace getter with a zero parameter. The stop
  time goes through `struct timespec *t = ts;` at the top of the loop body (`t + 1`), which keeps gcse PRE from
  hoisting `fp + 8`.
- `nvti_put_ustr.cc` (`CNvBinarySerializer::PutNvUnicode`) indexes both buffers by the loop counter (`d[i]`, `out
  + 4 + i * 2`) and needs `-fno-force-mem`: with it loop.c reduces both to pointers set up in the preheader, which
  frees `out`'s register for the string.

## Device forwarders and DVD video info (0x8187e00 on)

- Almost every function here is SjLj with a stack trace scope `{tracer, code, ctx}` from this+0x117c that logs the
  method id on entry and exit code 39 (`nv_dev_fwd.h`). The tracer's `Log` returns `int` (the ctx r2/r0 copy and the
  context setup order follow from it), the device parameter is `fo_dev *const` and an error return the original
  keeps inline is `__builtin_expect(r < 0, 1)`. The forwarders are in `nv_dev_fwd<id>.cc`, one source per run of
  matched neighbours; the hidden `return 0` functions at 0x8188140 and 0x818b360 are in them, 0x8188960 waits for its
  SjLj neighbours.
- Parked: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11, m12, hp6, hp20, hp23. `FUN_0818a620` (`park/nv_dev_fwd27.cc`, id 27, `NvPtr` at +0x3e0, `->ctl(a, 0, 1, 0x4650, 0)`): all but
  the argument setup matches; the original loads `a` with `mov #68,r0; @(r0,r15)` and shares one `mov #1,r7` with
  the call-site store, ours goes through a `r15+64` base and loads 1 twice. Locals, `const`, `bool`/`long long`
  argument types and an explicit `operator->()` don't move it. m9's `throw()` on `ctl` (36) dropped the call-site
  store the original makes before the call; the draft is back to 59 with the difference above. The original's
  `mov #68,r0; @(r0,r15)` is the form of an input reload of a spilled pseudo (the reload move goes through the move
  expander), ours a stack-slot MEM substituted into the argument move (`LEGITIMIZE_RELOAD_ADDRESS`'s `r15+64` base). hp20: without the draft's pins and `"=z"` dummies, `return (*(NvPtr<fo_ctl> *)d->p3e0)->ctl(a, 0, 1, 0x4650, 0);` (as `nv_dev_fwd23.cc`) is 59 and matches all but that block: `a` through the `r15+64` base and the `1` loaded twice; a reference or pointer local for the `NvPtr`, an explicit `operator->()` and an `int r` result local are 59-64 (`out/wip/unpark-hp20/f27h.cc`). hp23: its twin is the matched `FUN_0818b0a0` (`nv_dev_fwd33.cc`, same one-liner); `a` as `short`, `char` or `bool` (130-140) or `long`, the last two arguments as one `long long` 18000 and an inline wrapper taking the arguments as parameters (97, it copies `a`) don't give the input reload; the call-site store's `1` is a pseudo set before the argument loads (`find_first_parameter_load`) and only shares `mov #1,r7` if it gets r7.
- Parked: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11, m12, hp6, hp20, hp29, hp33. `FUN_0818a9e0` (`park/nv_dev_fwd29.cc`, id 29, `FUN_08106c60(b)` gives a request whose `end` is
  `pos + len` or `nv_time_invalid`, `FUN_080e05a0(d->b, r)`, then `r->done()`): the frame (80) and slots
  match once `hr` is declared before `r`. The original writes `pos + len` back to `pos`'s stack slot; only a
  `volatile` `pos` does that here (a struct by value writes through a base register), and it adds a re-read of
  `pos`. The request stores and the scope dtor in the landing pad are scheduled differently.
  `FUN_0818a7c0` (id 28) and `FUN_0818abc0` (id 30, `FUN_080e1280(d->c, r)`) are the same shape and wait for it.
  m9's 40 had `FUN_08106c60` declared `nothrow`, but the original stores a call-site index before it; without it 70. hp20, 32 with no pins (`park/`): `if (len) { pos += len; e = pos; } else e = nv_time_invalid;` as a statement writes the sum back to `pos`'s incoming slot and uses it without a reload, as the original (the ternary drops the store); the tail as `if (!NV_FAILED(hr)) goto ok; return hr; ok: r->done(); return hr;` gives the call-site store before `done()` and its `mov #72,r0; @(r0,r15)` reload of `r`, and the `nv_time_invalid` arm matches. Left: the main block's schedule (the original loads `start` before the `end` high store and `d` into r2, ours r1) and one regrename tick that shifts every later pick by one register; moving `d->b` into a local before or between the stores, the `end`/`cur` order, a `start` local and twelve `e` spellings are 32-132. hp29: a virtual base or `may_alias` on `fo_req` (its fields in alias set 0) leaves the main block's schedule as it is (32); twins.py ranks `FUN_0818abc0` 0.93 (asm) and no matched function above 0.72. hp33: `FUN_0818abc0` (id 30) has the same main block, so it shares the problem. `rno.py` reproduces every pick and the first difference is the main block's `d` reload chain (the `mov.l @(60,r15)` for `d->b`): ours renames it into r1 (never ticked), the original into r2, after which `start` takes r3/r4 as the original and every later pick is one tick behind. One r1 tick before that block gives all of them, as a chain renamed into r1 whose self-copy cprop then deletes would: in the `len` arm, the sum built in a reload register other than `e`'s r1 and copied. `e = pos + len; pos = e`, a `pos + len` local, `pos = len + pos`, `e = pos += len`, the `e` store before `pos += len` and a launder on `e` are 32-85; a `d->b` local before or between the stores 32-44.
- Parked: **Hard-parked.** Rounds h2, h4, h6, h7, h8, hp30. `FUN_081878e0` (`park/nv_dev_fwd3.cc`, id 3, open: `FUN_081961c0` on the interface at +0x23c, on failure
  `FUN_08198e60` on the one at +0x218 with `trace.alt = 1` and a trace print, then the sub/a/b/c binds): 832 of 864
  bytes, the flow matches. The original tests the fallback's result with `mov #-31; shld; tst` (a computed
  `hr < 0`), the trace-object init stores `level` first, and the first block's loads schedule differently (one insn
  more). `__builtin_expect` on the fallback test doesn't give the `shld`; `NV_FAILED` on both open tests does and
  brings the size to 864 (253 of 432 halfwords, the trace print returning `int`). Left: the first block's register
  allocation (the original holds 0x20000/0x40000 in r12/r11) and the trace-init store order; `*const`/`const`
  parameters, `fo_scope_r`, `long` trace fields and an expect on the guard don't help.
  Swap and flip sweeps: `nv_dev_fwd3.cc` 252 to 133.
  hp30 (100/80): the first difference is after the trace-scope call, where the original stores `trace.alt = 0`
  before `x1c` and the two `e` words; all 24 orders of those four statements are 100-159 (the draft's order best).
- `FUN_0818b4c0` (id 37, in `nv_dev_fwd33.cc`): `get` fills an 8-byte local (`int v[2]`, `*out = v[0]`), which gives
  the 88-byte frame and the slot offsets.
- `FUN_08188ba0` (`nv_dev_fwd13.cc`, id 13): the kind test's error arm goes last, `else if
  (__builtin_expect(k == 1, 1)) { ... } else return ...;`, or the landing pad's registers differ.
- Ids 8 and 14 (`nv_dev_fwd8.cc`, `nv_dev_fwd14.cc`, 0x468-byte `NvVReq` filled by the DVD video-info parsers):
  in a frame past the displacement range the tracer comes from a `register fo_tracer *tr __asm__("r4")` local
  passed to `fo_scope_r`, whose constructor calls `Log` through the parameter (no `mov.l @r15,r4` reload); the
  request field stores follow the scheduled order (`fourcc` first).
- `FUN_08189700` (`nv_dev_fwd18.cc`, id 18): the nibble word is a union of the bitfield struct and an `unsigned`,
  filled field by field and copied through the `unsigned` member into a second union whose struct's address is
  passed; all stack parameters plain `int`.
- `nv_dvd_vattr.cc` (0x818bac0, DVD video attributes): the size-3 height else-branch is a `goto` to the second
  switch's `default`, whose `return 0` holds an asm use of `mode` (its refs keep `mode` in r11 and the `v_format`
  address in r12), and an empty volatile asm heads the `h == 1` arm so ce3 doesn't hoist its 288.
- Parked: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `FUN_0818bce0` (`park/nv_dvd_vinfo.cc`, DVD menu attributes, 95; m3: 145 to 117 calling `m_12` through a
  local function pointer; `-fno-if-conversion -fno-rename-registers` give 112). The hidden a_coding switch at
  0x818bee0 (labelled `FUN_0818bee4`) is `fo_acoding` in that file and needs a matched 0x818bce0.

## SPU, decoder base and audio format (0x818bfc0 on)

- `out/fp_lsda.py SRC.cc ADDR` compares an object's LSDA with the firmware. A SjLj lock ctor/dtor without `throw()`
  gets the call-site -1 stores; a notify-scope `Notify` must return `int`. The decoder assign
  (`nvdec_base2_assign.cc`) keeps the `shld` test of the sink's result from an `NV_FAILED` on the base call's
  result before it. The decoder Data handler (`nvdec_base2_data.cc`) merges its two error tests into one
  expected-false `||` (a comma expression for the `Write` setup) and declares the error sink's `Data` `void`:
  an `int` result tied the slot load to r0, so the `this` copy that cprop later deletes took a tick in r5 and
  the Underrun tail renamed one register up.
- `nv_spu_palette.cc` (0x8193aa0): `void` unlock, `int` render set and `Palette`, and `s0[i * 3]` indexing so the
  index is a giv set up after the hoisted `#15` bound.
- The encoder base Open (`nv_dsp_enc_audio_base_open.cc`) is the decoder one with `Load(name, mode, 0)`; the
  sink pointer needs the same `union { FpSink *sink; int sink_i; }` or its load schedules ahead of the name.
- `nv_spu_scope_open.cc` (SjLj open/close) matched with `FpsSpu *const s`: the scheduling swaps came from the
  changing parameter pseudo.
- `nv_spu_dec_dtor.cc`: the out-of-line destructor (D2, D1, D0 at 0x8192c00) of the `CMedia`-derived class with
  two interface bases at +64/+68; dummy virtuals pad its vtable group to the firmware's vptr literals, and the tracer
  `Log` returns `int`.

## Directory and sector files, seek wrapper, message commands (0x8198e80 on)

- The inlined NvTrace getter matches without `__builtin_expect` on its guard; error checks then want
  `__builtin_expect(r < 0, 1)`. `if ((unsigned)r >> 31) return r;` gives `cmp/pz` first and `shld #-31` later. A
  `std::vector` member explains a ctor's `add #-4,r15`; `FUN_0819dc00` needs its 64-bit offset as two ints.
- Large SjLj left in asm: `FUN_08199120`,
  `FUN_0819a440`, `FUN_0819b8e0`, `FUN_0819be60`, `FUN_0819cda0`, `FUN_0819de60`, `FUN_0819fc40`/`FUN_0819ffa0`.

## Transport stream parser and descriptor parser (0x81a5960 on)

- `first.sh` cannot start at a `Class::member(` definition or a `.set`-only name; `out/ft_ms.py SRC FUN_<addr>` and
  `FN=<sym> ADDR=<addr> bash out/fs_ms.sh io-media-nvidia SRC 3500` give the start explicitly. Explicit template
  instantiations land at the end of the unit in source order; a hidden function between them must be a template
  member too. The descriptor parsers bind `std::vector<unsigned char>::_M_insert_aux` to asm `FUN_081c11c0` via
  `extern template` + `.set`.
- `nv_ts_parser_set_program.cc` (`SetProgram(int)`, the matched `Start` behind a program-number search): a `throw()`
  on the program list's inline `operator[]` puts the exception pointer at the lowest slot; the body is
  `if (m_program != m_progs[i].number) { ...; return 0; } return 0;` (the early-return form keeps an extra frame
  slot), and `operator[]` reads `b` into a local first (`TsProgram *p = b; return p[i];`), which swaps the `12`
  multiplier and the list offset into the original's r13/r4.
  **Hard-parked.** Rounds h2, h4, h12, hp9, hp24, hp25, hp28, hp34. hp24, 123 (was 180, ld -n 34): two `"+r"` launders of `af_len` after its read (launder sweep). `park/nv_ts_packet_parse.cc` (`CNvTransportPacket::Parse`, `FUN_081a5a80`, 4-byte header and adaptation field
  through `CNvBitReader`, the inline `clear()` is the template one in `nv_fsr_vec_erase.cc`): same size and block
  layout (the bad paths `goto` one `return 0` after the payload `return 1`, `__builtin_expect(len != 0, 1)` puts it
  there). Left: cse follows the scrambling test's jump around the pid test (skip-block) and reuses the `afc` load in
  the `afc == 2 || afc == 3` test, where the original reloads it; the `afc == 0` test reuses it in both. Separate
  `return 0`s with `(afc != 1 && pid == 0x1fff) || afc == 0` give exactly that cse (the `&&` false label has two
  uses, so the path stops), but their return blocks then get different reload registers for the `-1` call-site and
  the `0` result and crossjumping merges only their tails, where the original has one block. A memory clobber before
  `len = 184` (diagnostic) shows the rest is register renames. Also open: a `mov #0,r8` for `pcr` hoisted into the
  prologue (rename ticks). hp9: `-fno-cse-skip-blocks` (a flag other files of this binary use) with the test nested
  as `if (afc != 1) { if (pid == 0x1fff) break; if (afc == 0) break; }` gives the original's tests without the
  clobber: `afc == 1` jumps past the `afc == 0` test, `afc` is reloaded for `afc == 2 || afc == 3` and `this` is
  reloaded r0-indexed (now the park draft, ld -n 56 against 58 for the old draft without its clobber). Left: the
  payload sum, where ours adds 188 into `buf - len` (r0) and the original adds `buf - len` into the 188 constant in r0
  (`buf + (188 - len)`, `&buf[188 - len]`, `buf - len + 188` and `(buf + 188) - len` fold to the same RTL), and
  scheduling in the PCR block. The pool words differing in `sbs.py` are relocations, not a different pool.
  h12, 97 (119 over the whole span; was 232): the `goto bad` tests as `do { ... break; ... } while (0); return 0;`,
  `__asm__ ("" ::: "memory")` before the scrambling test (cse then reloads `this` and `afc` in the `len` block
  as the original does) and the PCR block without the sweep's `"+r"` launders of `base`/`ext`, with `ext =
  (unsigned long long)br.Read(1) << 8` (each launder added a stack round trip of the SjLj-resident 64-bit local).
  Left: the prologue's parameter spill order (`buf`, `n`, `this` in the original), the payload block reloading
  `this` through an `sp + 64` base where the original keeps the test block's `r3` (so `buf` loses its r0 fold),
  and renames. A `volatile` read, `"+m"` on `afc` or the clobber at any other place add 32 bytes in the PCR
  block; payload spellings (`&buf[188 - len]`, `buf + (188 - len)`, ...) are the same RTL; `const` on `n` or none
  on `buf` 236-283. hp25: `const unsigned char *buf` (no `* const`) on the current draft gives the original's
  prologue spill order (raw 175 to 163, ld -n 56 unchanged); left, the pid and constant `-1` chains renamed one
  step off (rnreg "orig reg busy" in bb17) and the PCR block's scheduling; pid-test spellings don't help. hp28: with hp24's two `"+r"` launders of `af_len` on top of hp25's draft it is 129 over the whole span (ld -n 31; without them 192/56, one launder 146/28); the launders store `af_len` two extra times, so they are priority hacks, not the source. The return blocks differ: the original sets the final `return 1`'s value (`mov #1,r13`) before the Unregister call and stores it to the result slot in that block, ours sets it after the call and crossjumps the slot store with the `return 0` block. A local for `af_len`, an assignment in the test, `int r` return shapes and 14 single `-fno-*` flags are no better; `* const buf` is 123 raw but ld -n 34. hp34: g++ 3.3 expands a constant `return 1` under the reader's cleanup as the destructor call first and the result set after it; a non-constant return expression is computed into a pseudo before the call and copied after, which is the original's shape (`mov #1,r13` live across the call), so its value was not a constant cse could fold. Every spelling cse can fold stays 129 (`int ret` set early, at `len = 184`, in the block, `true`, a `bool` flag of the payload test and `!pl`/`pl ^ 1`/`pl | 1`/`1 - pl` of it); `ret = 0` before the loop with `ret = 1` at its end and `return ret` after it, `afc == 2`, `afc >> 1`, `afc != 3` and the like put a real pseudo there but move the blocks (154-375).
  `CNvTransportParser` section handlers (0x81a5a80..0x81af060, 300-1500 lines, SjLj) are left in asm; the
  four 52-byte-entry section handlers (0x81af9a0..0x81b0480) are `nv_ts_desc_sections.cc`. The C2/C1 constructor is
  `nv_ts_parser_ctor.cc`: its member list (NIT/SDT/PAT/PMT infos, the two `new[]` tables as a `CNvArray<T>` whose
  `operator T *()` gives the `this + 0x5c` loads) is the full parser layout; an unused `char[4]` local supplies a
  frame word below the function context that the allocator temporaries alone don't. Roles: 0x81abf80 the packet loop (`FindSync`, `Parse`, PCR
  discontinuity traces) and 0x81acd60 PMT, with
  the inline trace-logger init and a frame pointer for the stack-argument trace calls. NIT and SDT are
  `nv_ts_parser_nit.cc` and `nv_ts_parser_sdt.cc`: one `if (!current || (version == old && number == last))
  return 0`, the descriptor helper without the `Skip`, which the caller does with its own length, the entry's `-1`
  fields set before the zeroed ones in the order of the original's stores, and the helper's parameter order
  read off the frame slots of its inlined copies (NIT `(v, p, len)`, SDT `(p, len, v)`). PAT is `nv_ts_parser_pat.cc`:
  one `if (!current || version == old) return 0`, the `new` arm last in its if/else (else no frame pointer), the
  init-path trace getter with `__builtin_expect` and the loop one without, `TsProgram` set field by field.
  **Hard-parked.** Rounds h2, h4, h8. `park/nv_ts_parser_pmt.cc` (PMT, `FUN_081acd60`, fr12-fr15 spills, frame 0x254 and the block order as the
  original): the two descriptor loops are one inline helper taking the vector by reference (its `j` start shares a
  slot with `i`); `es[i].a == 1 || es[i].a == 2` written out per test (a local `t` folds into range tests); nested
  `if`s for the listener and the video-search conditions (`&&` becomes `negc`/`and`); `unsigned i; unsigned len =
  f->length; i = 0;` gives the original prologue registers. Left: register and spill-slot choices from the block
  after the `current` test on (the original stores `i` before loading `f`, here `f` loads first; `i = 0` first
  orders the `current` load before `length` instead). The `Skip` moved out of the helper (as in NIT/SDT), with either parameter order, changes nothing before that first
  difference.
  **Hard-parked.** Rounds h2, h4, h8, hp12. `park/nv_ts_parser_input.cc` (packet loop, `FUN_081abf80`, 588 of 880 halfwords differ, same size): the frame
  and block layout match. What fixed them: `pkt` declared at function scope (inside the loop its landing pad puts
  the SjLj dispatch label in the loop and loop.c skips it; the original hoists `this + 0xbc` into slot 168), a
  `while ((p = FindSync(p, &n)) != 0 && n > 187)` loop with an empty inline destructor on the packet for the
  cleanup-only LSDA, the PTS/DTS flag tests as inline functions taking the payload (`&pts` then stays an
  `ADDRESSOF` and gets the slot before `n`), `(p[7] & 0x80) != 0` for the `mov.b; shld #-31` flag,
  `__builtin_expect(c & 1, 0)` for the out-of-line timestamp blocks, signed `long long` PCR fields, `int`
  listener callbacks, and the bad-packet `continue` arm. Left: register and reload choices from the loop head on
  (`FindSync` in r13, the `r15 + 64` bases), the trace init at the `pid == 2` site keeping the guard address in a
  call-saved reload register across `_Znaj` (the original reloads it, as at the other two sites), and the DI zero
  for `pts`/`dts` that loop.c hoists here (the original shares one pair). A `for` loop with the step in the
  header, and `__builtin_expect` sweeps over the other conditions, were worse.
  hp12 (ld.py 420/169 to 228/68): the section-filter call reads `m_pids` into a pointer local, `T **pids = m_pids; if
  (pids[pkt.pid]) { T *f = pids[pkt.pid]; f->OnPacket(&pkt); }`, which gives the original's `pid * 4` in r0 and
  `mov.l @(r0,r7)`; the bad-packet arm is now `goto next;` to a label before the shared `p += 188; n -= 188;` (the
  original's `bt` goes straight to the tail; the copied arm crossjumped only partly); `nv_pes_ts` computes `b` from
  `p[1..2]` before `c` from `p[3..4]` (the `mov.b @r2+` chain); `m_x3c = 0` after `m_started = 1`, `pts`/`dts`
  declared after the flags, plain `pkt.pid == 2`. Left: the timestamp sums' registers and order (the original sets
  `mov #1` for `& 1` after the adds) and the FindSync register (r13 against r9). `(a & 8) >> 3` for the high bit,
  split `hi`/`lo` locals, `|` for the low sum and `unsigned char a` are worse.
  **Hard-parked.** Rounds h2, h4, h13, hp12, hp28. `park/nv_ts_parser_eit.cc` (`ParseEIT`, `FUN_081af060`, 815 of 1184 halfwords differ, first at +0x18; hp28: `NvTsSection *const s`, 800 to 794 over the whole span): frame,
  literal pool and float code match. Left: the original stores `f` before `s` in the prologue, and reload and
  rename registers differ throughout, the BCD time decode included. `*const` parameters, the order of the
  `len`/`br` locals, `int` vs `unsigned` for `len` and `k`, a 16-flag sweep and a shift-based BCD decode (876) don't
  help. Swap and flip sweeps: `nv_ts_parser_input.cc` 588 to 570.
  hp12: the generic move/type/expect/launder sweep found nothing (586 ld.py lines).
  h13: the original's `s` spill comes after the function-context personality store, so in its RTL the parameter copy
  sits after the SjLj setup. Moving the draft's `"+r"` launder from `f` to `s` is 801 (alignment-robust 579 against
  586) and leaves the order; dropping either launder is 804-824, and a local copy of `s` or `f` taken at the top,
  after `len` or after the bit reader still spills the parameter in the prologue (807-836).
  Swap and flip sweeps: `nv_ts_parser_pmt.cc` 1714 to 1698.

## PTS tracking, DVD file, stream device, command queue and file-source reader (0x81942c0 on)

- COM-style `AddRef`/`Release` declared returning `unsigned long` fix rename-register choices (0x81a2de0, 0x81a4680,
  0x81a0b60); a release through an inline helper taking `T *&` keeps the original `&member` register. A function
  called only by address may be a C2 constructor copy (`FUN_081810c0` is `FmNamed` C2, not C1).
- `nv_cdda_demux_read.cc` (`FUN_081a3f80`, `CCddaDemux` slot 18, the demux `CCdda` opens): plain `return`s, no
  `__builtin_expect`; `pos` and the six play words (0x138-0x150) in an anonymous union as in `nv_cdda_src_read.cc`;
  the two `end`/`total` arms each written out (`n = end >= pos ? end - pos : 0`); `lba` and `cnt` are locals set
  before the device call, `cnt` rounded up with `if (n % 0x930) cnt++` (`movt`/`xor #1`; a `!= 0` term gives `negc`);
  the device is a real class with virtuals (object checked before the buffer).
- `nv_dvd_file_*.cc` trace getters test the guard without `__builtin_expect` (with it, the guard and trace object
  addresses swap callee-saved registers). `FQ_FAILED` is a `bool` inline, so a test whose `-31` shift constant
  loop.c hoists stays `shld; tst`: the read retry's second `FQ_FAILED(r) && !CanRetry()` test sits inside the
  `while (1)` as the `else` arm before its `break` (after the loop combine folds it to `cmp/pz`). The device open's
  two failure arms each call `Release()` (a shared `goto fail` changes rename choices).
- `nv_cdda_demux_cont.cc` (0x81a3840): `upper_bound(...) - 1` passes the 1 by `const &` to the iterator's
  `operator-`, and cse reuses that pseudo for the trace-init 1s, kept in a callee-saved register; `--upper_bound(...)`
  has no such constant. It also needs `-fno-strict-aliasing`, an `if`/`else` with one `return 0`, and the guard test
  without `__builtin_expect`.
- `nv_cdda_demux_set_speed.cc` (0x81a3d20): the speed reload after `mult = 22` comes from a `cdx_play *pl = &play`
  pointer for that store and the step products (`pl->mult * ...`), with the tail through `play.` again.
  `nv_cdda_demux_set_pos.cc` (0x81a3ae0): `this` stays in r14 and `seek` is spilled once the test is
  `__builtin_expect(seek, 1) && end` (block frequencies weigh global allocation); `p = (unsigned)(s * 4)` keeps the
  64-bit copy of `s`, and `flush` returns `int`.
- `nv_cmdq_open.cc` (SjLj 0x81a1440) keeps the scope guard's start notification through a local copy of `n`
  (`fsq_notify *p = n; p->Notify(id, start);`) and a plain `const char *` name: a `*const` one moves its
  parameter spill in the function-context stores.

## DVB descriptor parser handlers (0x81b20a0 on)

- `CNvDescriptorParser` Parse virtuals (vtable 0x82b9cc0) and OnX handlers. Parses are exported with `.global`/`.set
  FUN_...` for the vtable data; OnX keep `__asm__` labels for the handler table in `nv_desc_parser_ctor.cc`. Vector
  inserts bind `_M_insert_aux` to `FUN_081a56e0` (`vector<unsigned>`) and `FUN_081c11c0` (`vector<unsigned char>`).
- Recurring SjLj blocker: struct-item `push_back` loops and OnX handlers with a vector local get the function-context
  setup scheduled differently and the call-site `#1` store one or two slots early before `_M_insert_aux`; scalar
  `push_back` parses match. `*const` on the pointer parameters fixed it; try every combination. Parked:
  **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_desc_language.cc` (0x81b20a0: frame 112 vs our 108, original slots p 84, len 88, k 92, n 96, item copy 100,
  exc 104, q 108; `*const`, loop-invariant hoisting of the bounds and item constructor variants don't add the slot).
- Parses whose descriptor has an LSDA with a type table follow an unaligned LSDA: put each in its own object starting
  at that LSDA, or the in-object alignment shifts it. Items with a string field use `NvDescLStr` (a `gx_ustr` wrapper
  whose copy constructor `(const &, int = -1)` binds to `FUN_080b7040`); the 3-byte language code is a union with
  `unsigned char[4]` so its zero store schedules first.
- Handlers whose locals hold two strings call some `gx_ustr()` pieces out of line (`~allocator` `FUN_08063a36`,
  `__gthread_mutex_lock/unlock` `FUN_081c01a0`/`FUN_081c01e0`, `_M_dispose` `FUN_08062fa0`) and inline others. That is
  the 3.3 tree inliner's budget, counted per top-level inlined call: the strings sit in an `NvDescLStr` wrapper inside
  a struct with an inline constructor, and the budget runs out in the second member. The out-of-line copies bind
  through `#define __gthread_mutex_lock gx_mutex_lock` to an extern `inline` with the same body and an
  `__asm__("FUN_081c01a0")` name (after `<bits/gthr.h>`, before `<string>`) plus `-linkonce=`
  (`nv_desc_service_on.cc`, `nv_desc_ext_event.cc`).

## Descriptor vectors, H.264 decoder create, PS demux close (0x81c6120 on)

- STL vector code (`_M_insert_aux`, element copies, `operator=`, `_M_allocate_and_copy`) from the SDK headers with
  per-file element type names, explicitly instantiated and bound to `FUN_` labels. Nothrow callees (POD element copies)
  are explicit specializations with `__attribute__((nothrow))`, or extra SjLj regions appear. With `-nopad`, build.sh
  appends `.p2align 5` to each `.gnu.linkonce.t.*` section so the gaps between template functions are nop-filled.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m12. `nv_ps_demux_open.cc` (SjLj `FUN_081ce820`: store order, a 4-byte smaller frame, reader creation).
- **Hard-parked.** Rounds h2, h4, h13, hp24. hp24, 690 (was 742): launder sweep, `b7da0` and `cur` x1. `nv_ps_demux_ctor.cc` (C2/C1 0x81cd4a0/0x81cd8c0; its D2/D1/D0 are `nv_ps_demux_dtor.cc`: the first loop stores
  `this+0x84` (state `obj`) every iteration from its own zero register; only a cast access to `bufs` keeps that store
  in the loop, and then `obj`'s address is still `this+68+64` instead of `this+0x84`).
  h13: the original's loop store is `@(r0,r7)` with `this` in r0 and 0x84 as a loop-invariant constant, and its
  zero register is not the one `bufs[i]` uses. `*(psdc_obj **)((char *)this + 0x84) = 0` with the cast `bufs` store
  keeps the store in the loop at `this+124+8` (366-369 against 371) but still shares one zero; same pointer types for
  `bufs` and `obj`, `void *` for both, swapped stores, `a = b = 0` chains, a `do`/`while` loop and a `psdc_state *`
  local don't split the zeros or give the `@(r0,r7)` form.

## H.264 bitstream parser and CABAC (0x81cecc0 on)

- The parser keeps a context at this+68: `fy_ctx *c = &p->ctx;` gives the original `add #68` anchor and `c->sub.x`
  past offset 64 the `@(0,rN)` form; direct `p->ctx.x` folds the offset. Bit readers at this+0x7e0c: u1 0x81dada0,
  u2 0x81dade0, u4 0x81dae60, u8 0x81daf60, u(n) 0x81dafa0, ue 0x81db060, se 0x81db0e0; the expect/skip reader
  0x81db000 and the event post 0x81d4ae0 must return `int`. CABAC tables without `d_` labels (0x8378304..0x8378eac,
  0x82bad2c, 0x8379450) bind as `.set name, 0x...` symbols, which allocate differently from `(T *)0x...` casts.
- `nv_h264p_nbr_nonaff.cc` (0x81d3a60, non-AFF neighbour): a large field offset loaded into r0 by a `mov.w` in
  each arm (`mov.l @(r0,rP)`) where a plain `p->ctx.mbd` splits it into `add #124`/`@(24)` is an index kept in a
  local, `int k = 37; ((fy_mbd **)p)[k]`: reload rematerialises the constant per use. The `mov #-1` reloaded in
  front of one branch is `addr` set in every `else` arm, with no initialiser.
- `nv_h264p_mb_nbrs.cc` (0x81d0e40, mbAddrA..D): `c+64` recomputed after every join while the `__sdivsi3_i4`
  address stays in one register is `#define c (&p->ctx)` with gcse on (a `c` pointer lets PRE hoist `c+64`).
  The neighbour fields are chained assignments (`b = nb = nc = nd = -2`); their order sets the store order and
  lets crossjumping merge the column-0 and other arms.
- `nv_h264_cabac_ref_ctx.cc` / `nv_h264_cabac_mvd_ctx.cc` (0x81d8b80 / 0x81d8fa0, ref_idx and mvd ctxIdxInc):
  `#define c (&p->c)` recomputes `c+64` in each condition block; the `infos[mbs[m].blk]` expression is spelled
  out at each use (an `info` local moves the `c+64` add). The predFlag tests are `if (f() == list || f() == 2)
  x = 1; else x = 0;` with the 8x8 types (35, 86) taking the sub-macroblock path; `za == 1`, not `za`. The
  mvd one needs `__builtin_abs` (branchless `shll`/`subc`), `if (base == 40) v = 0; else v = 1;` for the
  `movt`/`xor #1`, and one predFlag variable shared by A and B (separate ones swap r5/r6).
- Parked **Hard-parked.** Rounds h2, h4, h6, h7, h8, h9, h10, hp24, hp30. hp24, 111 (was 118): `void` `fs_ev_pair`/`fs_mb_nbrs` (results unused) with all `"=z"` dummies dropped; a void/int sweep over every callee and the launder sweep find nothing else. `park/nv_h264p_slice_data.cc` (`FUN_081d0980`, slice_data loop with skip runs, 173 of 608): flow, calls,
  pool and frame slots match; registers differ from the prologue on. The original keeps `p` in r4 for the
  `&p->bits` add and the CAVLC init call (cprop_hardreg after regrename) because regrename gives `pps` r6 and `sh`
  r7; ours renames `pps` to r4 and reloads `p` from r11. Without `-frename-registers` ours also keeps r4. Replaying
  the `.rnreg` dump with r4 unavailable in block 0 gives the original's `pps` r6 and `sh` r7: the incoming r4
  stays live through the prologue block in the original (ours copies it to r11 at entry and frees it).
  h9 replay: after block 0 the first differing chain is in the skip-run block (the `uses 228-1247` chain): the
  original's r7 is busy in ours from a chain allocated to r7 before regrename, so local-alloc differs there too;
  moving any single block changes at most 23 of the 51 differing chains.
  Prologue statement and `qp` operand permutations, a `pps` local, `*const p`, `#define c` and the `-f` sweep
  don't move it. What placed the rest: a `qp` local passed to the CABAC init, `for (;;) { if (aligned) break; }`
  for the alignment loop (both callee addresses hoisted), `for (int i = 0; i < run; i++)` for the skip run (`dt`
  down-counter), `(mb & 1) == 0` (not `!`), `skip = 0` before `field = 0`, `prev = 0; start = ...; pend = 0`, and
  `int` returns for `fs_mb_nbrs` and `fs_cabac_mb` (184 to 173). The `pps` chain is r7 before renaming (local-alloc,
  order r1 r2 r3 r7 r6 r5 r4); the original's r6 fits `pps` having been in r4 already, which needs three more
  values live over its range at local-alloc time. The `skip`/`field`/`qp` statement orders, `qp` operand orders
  and `*const c` don't give that.
  hp30 (ld 143/47 to 141/44: `start`, then the `sh.mb` product, then `more`/`prev`/`pend`): the prologue and the
  CABAC/CAVLC init now match up to the `fs_ev_slice` call; rno.py's first difference is the block after it, where
  the original's `c + off` base for the `mbaff` load takes r7 ("orig reg busy": ours has the product there). The
  matched callers' `void` for `fs_mb_nbrs`/`fs_cabac_mb` with every `"=z"` dummy dropped is 228/46, single dummies
  kept 185-232; all 120 orders of the five loop initialisers are 141-150.
- Parked **Hard-parked.** Rounds b24, h2, h4, hp12. `park/nv_h264p_residual_block.cc` (`FUN_081d2ee0`, CAVLC residual_block: coeff_token, levels,
  total_zeros, run_before, 382 of 496): flow and calls match, frame is 156 bytes against 164. The original keeps
  `p` in r14, spills `total`, `total - 1`, the `ctx` base, the run table offset and a level pointer to their own
  slots (@144..@160), loads the `shr2`/`and3` addresses before the token call and stores trailing-one levels
  through the @160 pointer while later levels go to `level[i]`. A function-scope `zeros` and a `last` local
  move it little; a walking level pointer and the run table as a separate local are untried.
  hp12 (ld.py 282/162 to 251/117 by three `__builtin_expect`s): a walking `int *lp = level` for the trailing ones
  (stepped in the `for` header or at the end of the body) gives the same object; loop.c folds it into the `level[i]`
  giv. `15 > prefix ?` for the clamp is the same code.
- Parked **Hard-parked.** Rounds h2, h4, h6, h7, h8, h10, hp7, hp9, hp24, hp30. hp24: the call argument accumulated in `cat` (`cat = (cat * 2 + b) * 2 + a + 85`, as the original's r11 sum) keeps `cat` in r11 but spills `flag` (234), because the `112` constant is one pseudo across the `y == 0` arm's inner test (r13 in ours; the original reloads it there and gives r13 to `B`); `-fno-cse-follow-jumps`/`-fno-cse-skip-blocks`, expects and a 106-variant flag sweep keep it. `park/nv_h264_cabac_cbf_luma.cc` (`FUN_081da200`, CABAC coded_block_flag ctxIdxInc for luma 4x4,
  241 of 448, needs `-fno-gcse -fno-force-mem`): function-scope `ia`/`ib` shared by the MBAFF and plain paths
  and the 4x4 block table as a `#define` cast of 0x082baf2c place the flow; in the A-neighbour block the `112`
  constant and the `y * 2` temporaries land in other registers, which shifts the rest.
  Swap and flip sweeps: `nv_h264_cabac_cbf_luma.cc` 213 to 208. hp9 (hp7's 146, ld -n 24): the first difference
  is the prologue, the original keeps `cat` in r11 and spills only `p`; ours spills both, because `a` takes r11:
  the call-argument sum is a local pseudo given r5 by local-alloc while `a` is live, so `a` cannot have the
  original's r5. `cat` modified in place (`cat = cat * 2 + b`, `cat *= 2` chains) gives it a register but spills
  `flag` instead (24-46), an r11 pin on `cat` likewise (37); `A` gets r4 for the same reason as in the chroma AC twin
  (`cur` of the `y == 0` arm takes r7 first).
  hp7 (177, ld.py -n 24): the original keeps `cat` in r11 for the whole function and spills only `p`; ours spills
  both, because `a` (r5 in the original) gets r11: the call-argument sum's local pseudo takes r5 in local-alloc
  while `a` is live, so `a` conflicts with r5. An r11 pin on `cat` spills `flag` instead (235); the argument sum's
  operand orders, `cat` without `const` and a flag sweep are the same or worse.
  hp30 (144, ld -n 20, the draft): the chroma AC twin's matched A-neighbour form `(ga_mb *)(A * 112 + (int)m0)`.
  The original's tail is `cat = (cat * 2 + b) * 2 + a + 85` in cat's r11 (`out/wip/unpark-hp30/cbf_luma_catacc.cc`,
  192/37), and its callee-saved set is `c` r8, `n` r9, `ia` r10, `cat` r11, `x`/`ib` r12, `B` r13, `flag` r14 with
  the `y == 0` arm's shared `112` (a REG_EQUIV pseudo) spilled and rematerialised (`mov #112,r13`, later
  `mov #112,r1`). In that draft greg ranks the `112` (~543) above `flag` (~459), so `112` takes r13, `B` r14 and
  `flag` spills; one asm use of `flag` ranks it above `B` (r13, `B` spills); r14/r13 pins on `flag`/`B` (167) and a
  greedy single-asm sweep over `flag`, `cat`, `A`, `B`, `ia`, `ib`, `x`, `y` (159) don't reach the twin's order.
- `nv_h264_cabac_cbf_cac.cc` (0x81da840, chroma AC coded_block_flag): the A neighbour is
  `(ga_mb *)(A * 112 + (int)m0)` with `m0 = c->nb.mbs` read first, the B one `&c->nb.mbs[B]`; `A` and `ia` get
  their greg priority from three `"+r" (A), "+r" (ia)` and three `"+r" (ia)` asms, few enough that the first
  constant pool still lands after the B arm's `bra` (each empty asm counts 2 bytes in `find_barrier`).
- `nv_h264p_pps.cc` (0x81cf4a0) has two function-scope counters: `i` for the slice-group-id and scaling-list loops,
  `j` for the run-length and rectangle loops; with its own counter the run-length loop swaps `i` and the hoisted
  `0x7e0c` in r9/r10.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_h264p_luma_nbr.cc` (0x81d3760, 4x4 luma
  neighbours: 640 bytes against 672; the original cross-jumps the `*blkb = blk + 10` tails of the x-only and
  corner non-AFF arms, reload gives ours different registers there so they stay apart and sched2 hoists the
  `blkb` loads; `x`/`y` locals with table rereads in the AFF call arguments and a `ctx` pointer per arm, declared
  after the first store, fixed the rest of the shape),
  **Hard-parked.** Rounds h3, h10, m3, m5, m6, m8, m9, m10, m11. `nv_h264_cabac_decision.cc` (`FUN_081d99c0`: one more
  saved register),
  **Hard-parked.** Rounds b24, h2, h4. `nv_h264p_mb_pred_cabac.cc` (`FUN_081d20a0`, CABAC mb_pred, 286 of 496: `p`/`t` swap r14 and the stack slot,
  the original sets up `c` and `i` before the first `part_pred` call; the `#define c` form of its CAVLC twin
  `nv_h264p_mb_pred.cc` is worse, 429). Large context derivations,
  the slice header `FUN_081cfbe0` are left in asm. The CAVLC macroblock_layer `nv_h264p_mb_cavlc.cc` stores
  `cbp % 16` before `cbp / 16`, its CABAC twin the other way round. **Hard-parked.** Rounds h2, h4, h12, hp12. `nv_h264p_residual.cc` (`FUN_081d2b00`,
  CAVLC residual, 348 of 480): the 4x4/8x8 arms, `cdc` ternary and OR loop are laid out like the original, but the
  outer `i8` loop hoists `c+64` and `c+0x4ebc` out of the inner loops' preheaders (the original recomputes them
  there and in the 4x4 body after each call), so the frame is 52 bytes against 44; no `-fno-*` flag is closer.
  h12: `p` laundered at the top of the `i8` loop, of the `i4` body or after the call (to stop the hoisting) is
  387-445 against 341; `c` as a `char *` cast instead of `&p->ctx` gives the same code.
  hp12: three `__builtin_expect` changes, 261/133 to 246/106 ld.py lines.
- `nv_h264_cabac_cbp_luma.cc` (0x81d9b60): the non-MBAFF neighbours are `!x ? a : top` (the original loads `a`'s
  offset first), and each neighbour test puts the current-macroblock `!bits[blk]` arm last (`if (mb != top) {
  ... } else`), so regrename reaches that block after the other arms' ticks.
- `nv_h264_cabac_init_one.cc` (0x81d98e0): the 1..126 clip compares against a local `one = 1` declared first
  while `pre = 1` is set after the sum, so the compare constant and the result are two registers; each arm takes
  its own `&p->c` and forms `ctx * 2 + c` first (`const int ctx`, `*const p`), so the sum lands in the index's copy.
- `nv_h264p_mb_pred.cc`, `nv_h264p_sub_mb_pred.cc`: a pointer `c` keeps `p+68` in a register; `#define c (&p->ctx)` gives the original's
  `p+68` spill and `c+64` recomputed per loop. `x == 0 ? (unsigned char)a : (unsigned char)(a + 4)` keeps fold from
  swapping the arms (it moves a plain variable second), so `a` is the unconditional move. A loop tested at the top
  with nothing hoisted and the `0 > 3` entry test kept (`nv_h264p_sub_mb_pred_cabac.cc`) is a hand-rotated goto
  loop, `i = 0; goto t; b: ...; i++; t: if (i < 4) goto b;`: the test block comes after the body for regrename.

## Descriptor erase and insert templates (0x81be860 on)

- `vector<...>::erase`/`_M_insert_aux`/`__uninitialized_copy_aux` instantiations for the descriptor element types, in
  original order; out-of-range targets bind with `extern template` + `.set`. The `this-4` thunks
  at 0x81c0280..0x81c03e0 can only come from the unit defining their targets.

## H.264 NAL dispatch, FMO and CAVLC (0x81d4660 on)

- `nv_h264_fmo.cc` starts at 0x81d4f80, inside the data tail of `FUN_081d4f22.S`; `nv_h264_cavlc_tables.cc` needs
  `-O3 -fno-gcse`. `FUN_081d9f60` is declared taking only `this`.
- `nv_h264_pending.cc` (0x81d4660): the sink's `notify(what, v)` takes the tested pend flag as its third
  argument, so the flag tests load straight into r6.
- `nv_h264_slice_mbinit.cc` (0x81d7780): the `mov r3,r7` before the mbaff test is a `dm = &x->dim` local
  assigned after the flag load and used only by the MBAFF loop, with `-fno-gcse` (cprop would merge the copy).
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `nv_h264_cabac_coef.cc` (`FUN_081d6fc0`:
  `lvl` kept on the stack in the original), **Hard-parked.** Rounds b8, m3, m5, m6, m8, m9. `nv_h264_mb_nbr_frame.cc` (`FUN_081d78e0`: register allocation).
  **Hard-parked.** Rounds h2, h4, h12. `nv_h264_cabac_residual.cc` (`FUN_081d6740`, CABAC residual dispatch, 275 of 480 with `-fno-gcse`: prologue
  and branches match; every loop sits one register off, the 4x4 path's `1 << b8` goes to a callee-saved register
  instead of r4, the 16x16 path forms `blk` as `b8*128` where the original multiplies `(b8*4)*32`, and hoists the
  call address; `n = b8 * 4` in that path makes the outer loop reduce `n`). 0x81d7a00 is left in asm.
  h12: `cbp & (1 << b8)` without `m`, a `k = b8 * 4 .. b8 * 4 + 4` loop, an `i = b8 * 4 + k` local and one
  16-step loop for the 16x16 path are 268-321 (the draft is 268).
- `nv_h264_cabac_resid8.cc` (0x81d6dc0, 8x8 residual): the zero-level arm first with a plain test, `lev = 0` before
  the `eq1` update, `eq1 = 0` before the `gt1` update, an asm use of `k` after the unary loop, and a plain `int s =
  -fz_sign(this); c[i] = (lev ^ s) + s + 1;` (a `"+m"`-laundered or hard-register `s` puts the sum in a new
  register instead of `lev`'s).
- `nv_h264_mb_part_nbrs.cc` (0x81d71c0) inlines `FUN_081d7140` as an early-return helper: with an `r = -1` default,
  cse skips the `if` block and shares the two store addresses. The outer loop's `x8`/`y8` come before `t >>= 2`, so
  `h2` inherits the reload of `t` and regrename gives `t` the older register.

## H.264 parser BSP and DPB (0x81daca0 on)

- `16h264decParserBSP` (vtable 0x82bafb4) derives from two bases: vtable at 0, bit reader `{data, size, pos}` at +4,
  parser base at +16 (sps[32] +0xfe4, pps[256] +0xbe0, slice header +0x1068, NAL type +0x1ca5, params +0x1da8). Its
  vtable members only match with real multiple inheritance, and `gb_sub *c = this;` gives the `this+16` anchor. Zero
  stores in register pairs are struct clears done as 64-bit pieces.
- `nv_h264_bsp_more_data.cc` (0x81dddc0): `-fno-gcse` for the loop's copied size bound, and the data pointer as
  one `unsigned long d` set in the head and in the loop (see C-BYTE-MATCH.md, REG_POINTER). Decode is left in asm.
- `nv_h264_bsp_sps.cc` (the SPS parser): the parser's constraint flags are `long`, so the copies into the new SPS
  load them ahead of the `profile` store; each copy is `bool z = !c->cs[k]; s->cs[k] = z == 0;` (the original's
  `tst; movt; tst; movt`). Both lookups allocate as `if (__builtin_expect(!s, 1)) { n = new; slot = n; if (!n)
  return; s = n; }`.
- `nv_h264_bsp_feed.cc` (the NAL feed loop): the `t.flags`/`t.e` stores land after the copied loop test only with
  those fields `long`, and the put after the emulation-prevention test stores the raw `buf[i]` byte only when written
  out through a `gb_bits *p = &bits` local; `bits.put(buf[i])` keeps the zero-extended copy.
- `nv_h264_bsp_dtor.cc`: the out-of-line destructor (D2, D1, D0 at 0x81db540) with a key-function dummy virtual
  declared first, so its vtable stays in asm; the `out = 0` store after the inline cleanup is in the destructor
  body, not the inline.

## H.264 DPB and macroblock context (0x81de120 on)

- Neighbour-available checks match only when every `return 1` path shares one exit: an early `return 1`, then
  `goto yes; ... return 0; yes: return 1;` or `if (x != 1) { yes: return 1; }`.
- `nv_h264_ctx_mb_left.cc` (0x81e1f00/0x81e1f80): the MBAFF left test matched without `-fno-gcse`, with every
  access through `c->b.` (the original recomputes `c + 0x23c` after the joins) and the final flag test inside each
  arm, the `x234 == 0` arm ending in its own `return 0` so it crossjumps into the other arm's tail. The left
  tests 0x81e14a0/0x81e1ae0 (`nv_h264_ctx_nbr_left.cc`, `nv_h264_ctx_nbr_cleft.cc`) take the same shape with the
  pair's second flag index in its own `int m = n + 1;`. The DC fallback in 0x81e1f00 is `!gc_nl(c)` and
  `gc_nt(c) == 0` over `!avail()` inlines, as in 0x81e1720.
- `nv_h264_ctx_nbr_ctl.cc` (0x81e1c40, top-left): the `c->b.mb` reloads at the fallbacks come from
  `-fno-cse-skip-blocks` with the pair's neighbour in its own `t`/`l`. The blk 2 arm's `0x100` sits in r8, loaded
  after the flag load that regrename also put in r8, so sched2 can't hoist it: `register int k asm("r8")` set after
  the flag is read into its own local. A plain `k` set there takes r4; set before the load, sched2 hoists it.
- Parked in `park/`: **Hard-parked.** Rounds h2, h3, h4, h6, h7, h8, h10, hp12. `nv_h264_dpb_store.cc` (`FUN_081de5e0`: d+0x15fc base kept in r12; the original
  computes it for the non-field `d->cur` test and reuses it (r12) after the full/bump loop for `out_idx` and `cur`,
  ours reads `d->cur` r0-indexed there; h3: without the `__builtin_expect` on the field-pair call the flow and
  size match but the r12 save is missing (223 halfwords, all shifted); `cur` locals per block and the `-f` sweep
  don't make the base),
  hp12: without the field-path `__builtin_expect`, 262 to 246 ld.py lines.
  **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m12. `nv_h264_ctx_set_pic.cc` (`FUN_081e0780`). The top-right test 0x81e1e20 (`nv_h264_ctx_nbr_cr.cc`) needed the availability test written
  out per branch with its own locals, so cross-jumping merges only the `sts macl` tail; so did its luma twin
  0x81e1620 (`nv_h264_ctx_nbr_tr.cc`, with the `blk <= 4` sibcall expected true). Seven untried functions are left in asm.
- `nv_h264_ctx_skip_mv.cc` (0x81e2880, P-skip motion): `nb_a` is `void`, an `int r = 0` is stored through `*ref`
  on all three exits and passed as `pred_mv`'s last zero, with crossjumping on (the shared `*ref` tail).
- `nv_h264_dpb_init_pic.cc` (0x81de180) and `nv_h264_dpb_fill_gap.cc` (0x81ded80, the frame_num gap fill) are SjLj
  with a `std::vector<int>` and the same free frame-store search: the frame-store fields stored after the
  slice-header loads are `long`, the ones stored before are `int`; a different alias set is what let sched2 hoist
  the `int` loads above the `long` stores. The statement orders inside the field-init blocks came from a
  permutation sweep. `gc_dpb_full`, `picnum` and `sliding` are `throw()` (no call-site store in front). Both LSDAs
  end unaligned (`-nopad`).
- Parked **Hard-parked.** Rounds h2, h4, h6, h7, h8, hp17. `park/nv_h264_mb_motion.cc` (`FUN_081e24e0`, per-partition motion: skip, direct or the two lists with
  `pred_mv` plus mvd, then the MBAFF fix-up and the store into the macroblock): block order, calls and size match
  (288 of 464 halfwords; the size came from writing the `field` arm of the fix-up first). The original keeps `c` in
  r13 and `part` in r14, loads the `part_pred` address at each call and computes `c + 0x23c` twice (r11 hoisted out
  of the list loop, r8 in the second `part_pred` call's blocks); ours hoists the function address, which leaves
  `part` spilled. `b` per iteration or outside the loop, `-fno-function-cse`, the `-fno-*` flags and
  `__builtin_expect` per condition don't change it. h4: `mv` laundered at entry (`__asm__ ("" : "+r" (mv));`)
  167; the original spills `sub` and `mv` at entry and keeps `c`, ours still spills `c` and keeps the `part_pred`
  address in r12; a `goto` list loop (no loop.c hoisting) is 210. hp17: the hoisted address is `gm_pred_mv`'s: loop.c moves it
  (life 5, `savings * lifetime * threshold` over the loop's 127 insns) and leaves both `part_pred` loads; the
  original also shares one `sub_pred` address register across its two calls, so its loop is larger or the
  `pred_mv` call's argument setup shorter than ours; without the asm lines and expects it is 267.
- Intra 4x4 and 8x8 mode loops (0x81e0a00, 0x81e1720 matched): a `b = &c->b` local stops loop strength reduction of
  the table pointers, so write `c->b.x` everywhere. The neighbour check matched only as a macro that assigns the
  caller's variable (an inline function's return value got its own register). The DC fallback's `movt; xor` and `movt;
  tst; movt` come from `!inline_bool()` and `inline_bool() == 0`. In 0x81e1720 the order of two independent
  assignments in an arm (`ba = i + 1;` before `na = ...;`) set the rename ticks for the rest of the loop.

## H.264 decode_c (0x81e2fe0 on)

- Availability callees need `__attribute__((pure))`. `FUN_081e6140`, `FUN_081e6a20` and `FUN_081e82a0` keep labels for
  `nv_ps_demux_close.cc`; `nv_h264_decode_c_pics.cc` starts with a thunk (`FN=thunk_FUN_081e6a60`).
- `nv_h264_decode_c_ctor.cc` (0x81e5de0, Ghidra's `FUN_081e5de2`) is a real constructor, so it emits both copies;
  its five 8-byte zeroes are `{int, int}` struct copies, which order the scheduler like the original.
- `nv_h264_flush_pending.cc` (0x81e5b40): the two row pointers (`s` copied twice, each `+= 8`) are
  `-freduce-all-givs`, and the sink's `post(ev, v)` takes the tested flag, so every test loads into r6.
- `nv_h264_decode_c_endpic.cc` (0x81e6800): the hot path is the `if` arm (`pic != 0 && skip == 0` expected
  true, `Output(-1)` in the `else`) and the MBAFF arm comes before the frame arm, so regrename reaches the
  cold `Output` block and the used-mask arm after the others.
- `nv_h264_decode_c_sps.cc` (0x81e6240) passes `w` and the `hc` product to the picture allocator
  (`gd_alloc_pics(d, w, hc)`, the allocator's own prototype) and multiplies `w * h`.
- **Hard-parked.** Rounds b27, b30, b34, b37, b38, b39, b40, hp1, hp5, hp14, hp19, hp22, hp27, hp32. hp32: rno.py
  lists six differing chains (the loop's `#15`, `stride >> 1` and product as hp14 found, and the tail's `Reset`
  vptr/function, one "orig reg busy"); its search over 2000 block orders keeps all six, the `"+r"` sweep
  nothing, and the masked twin search finds no matched function above 0.46. hp22: every order of the loop body's five stores (`stride`, `cstride` last included, `cb` before `cr`), with `cr` from `stride >> 1` or the stored `d->cstride` and `f` declared first or at its first use, is 15 or worse. hp19: in its original TU (appended to `nv_h264_decode_c_pics.cc`, whose span 0x81e6a00-0x81e6bc0 holds it) it is the same 15. hp14: in the loop body the `#15` chain closes at the loop test, so it is renamed first and takes the oldest free register (r6); the original's r7 needs r6 live there pre-rename or ticked in the loop head, and the head block's chains (vptr, slot, `&stride`, `-31`) already match the original's picks, so no head copy gives the tick. hp5: the size test as an early `return 1`, `goto`, nested `if`s, `!(a && b)`, `h` tested first and expects on either half (15-97), and `h << 4` written in place of `h16` at the call or everywhere (15) don't move it. hp1: the binary's per-file flag variants (`-fno-strict-aliasing`, `-fno-optimize-sibling-calls`, `-fno-regmove`, `-fno-gcse`, `-fno-cse-skip-blocks`, `-fpcc-struct-return`, no `-frename-registers`) singly and in pairs are no better (15). b40: an `alloc` local, a `gd_dec *` copy, `ww`/`hh` copies, `unsigned *sp`, an `int r` result and inline helpers (`Alloc` wrapper, `d->alloc` getter, failure test) at the loop head stay 15-64 (helpers with parameters move the `base`/`stride` slots, 21); with the `SetSize` vtable slot loaded into a function pointer before the `w`/`h` stores r10 becomes busy over its chain, but r11-r13 are still free (15). Parked in `park/`: `nv_h264_decode_c_alloc.cc` (`FUN_081e6ac0`: three-register loop permutation; the loop body's
  `#15`, `stride >> 1` and product take r6/r2/r7 for the original's r7/r6/r2, and the `Reset`/`SetSize` vtable
  chains after the loop are off too, so the original's ticks differ before the loop; local copies of `stride >>
  1`, `f->cb`, operand orders and the `f` pointer's place don't help. Replaying the `.rnreg` dump, the loop body
  matches only with r6 out of reach for the `#15`, `cr` sum and product chains (the last three) yet free for the
  `stride >> 1` chain, as if something lived in r6 from the second `mul.l` to the loop test. The `SetSize` vtable
  chain takes r11 where the original has r6, which needs the `d->h` store (r10) after the vtable load and r11-r13
  busy. Ruled out as well: all 60 orders of the five loop stores with `f` before or after them, `int`/`void`
  returns of `Reset`, `SetSize` and `gd_reset_refs`, an `ops` local, and one `__builtin_expect` per condition,
  `*const`/`const` parameters and the single `-fno-*` flags; b27: the caller passes `(d, w, hc)`, which this
  prototype already has; `d->cstride`/`d->stride` reloads, stride stores after `cb`, parameter copies and `void`
  `Reset`/`SetSize` stay at 15 or worse; b30: the loop test as `i++; register int k __asm__ ("r6") = 15; if (i > k)
  break;` gives the `#15` r7, but the `cr` sum then takes the freed r6 (17); pins on the product and sum fold
  away, and an r6 placeholder live from the second `mul.l` to the test moves global allocation, 100; b34: in
  `-dn` the `#15` chain closes last and is renamed first, taking r6 as the lowest tick-0 register; r1-r7 dummies
  set after the `cr` store and used in a statement-expression loop test, or a `cs` local used there, are 83-92; b37: the tick replay needs r6 ticked
  before tick 3, an extra early rename into r6, so that `#15` takes r7 and `stride >> 1` r6; b38: expects on the
  `Alloc` and size tests, the failure as `goto fail` to a shared `return 0` or as an `else`, and an early
  `return 1` stay 15-23),
  b39: in the replay one extra rename into r6 at the `Alloc` loop head (a chain cprop deleted, as in b37) fixes
  the loop body; the `Reset`/`SetSize` block still needs r10-r13 busy over the `SetSize` vtable chain. Body in an
  always-inline helper (whole or the realloc part), parameter copies and `w16`/`h16` order stay at 15-54.
  `nv_h264_decode_c_wait.cc` (0x81e8240)
  computes the mask inside the inline (`busy(idx)` shifting after the two loads), which gives it r1,
  hp27: strict aliasing alone is 15; a virtual base on `gd_dec` 31.
  **Hard-parked.** Rounds m1, m3, m5, m6, m8, m9, m10, m11. `nv_h264_decode_c_refcopy.cc` (`FUN_081e7ea0`, 66 of 96: an `rp = &mb->ref[list]` pointer and dropping
  `-fno-schedule-insns2` gave 74 to 66. The original copies `d` to r2 at entry, keeps `mb` in r8 and `list` in r9
  (ours swaps them) and shares one `list << 2` register between both `ref` arms and the `poc0` store base, its
  field arm reading `list` from r6; cond/store order variants, an inline `ref` helper and the flags don't help;
  per-arm `mb->ref[list]` 70, a ternary 69, `gr_ctx *const d` 77). The 21 large decode functions are left in asm.
- Parked **Hard-parked.** Rounds h2, h4, h8. `park/nv_h264_decode_c_mb.cc` (`FUN_081e6c40`, per-macroblock setup called from `nv_h264_decode_c_mbs.cc`:
  QP and chroma QP, scaling lists, plane pointers, intra modes, motion per partition into 104-byte blocks at
  +0x5c0, then the reference plane pointers per list): a structural draft, 1407 of 1744 halfwords; size, flow and
  block layout match, the rest is allocation and scheduling. What placed it: a store per class arm (the original
  crossjumps the `ecc` stores; one variable is if-converted, a `switch` is a table), and `pc->x54` loaded before
  the `ci`/`cm` stores. Left: the original computes `&d->m` at entry and spills it (sp+52); a `m` local at the top
  gets it r11 and is worse (682 vs 606 structural lines). Swap and flip sweeps: `nv_h264_decode_c_mb.cc` 1383 to 1382.
- Parked **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `park/nv_h264_decode_c_start.cc` (`FUN_081e6360`, picture start: PPS copy with the slice-group ids,
  slice header copy, field geometry, the free-picture wait, plane pointers and structure): 45 of 416 halfwords,
  size, flow and pool match. What placed it: `b0` read back from the info struct (`info.c`, the original reloads it
  from sp+8), `int` returns for `SetSlice`, `SetPic` and `Mode` (`Reset` now `void`: 48 to 45), `h << 4`/`h << 3` in their own locals,
  `int pw = d->w * h; int ws = d->w << 4; d->pwh = pw;` (the `pwh` store after the shift orders the rename chains
  so the shift constant gets r1), the wait mask computed inside the inline `busy(idx)` after the two loads (the
  shift then reads the copied index, `shld r12,r1`), the strides as `d->ls = d->sl->field ? d->lstride * 2 :
  d->lstride;`. Left: regrename gives the division's address r8 where the original has r7 (the first differing
  chain, `.rnreg` insn of the `sdivsi3_i4` load), then the wait loop's reload and the stores after the wait
  (the original keeps `d + 0x1c3c` and `d + 0x19bc` in r8, ours r9/r8). Orders of the `h`/`ph*` statements don't
  move it. The diagnostic compiler shows the address chain as the last renamed of its block with r8 the oldest
  free register (tick 15); the original's r7 (tick 26) needs r2, r3, r6, r8 and r9 all unavailable, and no
  block walk order replays that, so the original's address load overlaps more of the block (computing `h`
  before the `mbaff` store or from `slice->field` breaks the rest, 225+).
- Parked **Hard-parked.** Rounds m3, m5, m6, m8, m9. `park/nv_h264_nbr_a.cc` (`FUN_081e4540`, MBAFF left-neighbour lookup; `FUN_081e4760` is its top twin): 512
  of 544 bytes, the flow matches. Global gives `&c->s` r8 and `c` r9 where the original has `c` in r8 and `&c->s` in
  r4, and the cold `a != 0` path's sub-block load is not crossjumped into the hot one (the original ends it with
  `bra` to the shared `extu.b`). No `s` local, a `const` or pinned `s`/`c`, extra uses and `__builtin_expect` don't
  move it.
  **Hard-parked.** Rounds m3, m5, m6, m8, m9. `park/nv_h264_nbr_b.cc` has the twin (top neighbour, `a` unsigned for the `shlr2`): the flow and size match, but
  the original moves `c` to r8 and `y` to r4 at entry where ours keeps `c` in r4 and `y` in r9, so every register
  after differs. `const int x` (142 of 151 lines left), `*const` parameters and locals, index operand orders and the
  single `-fno-*` flags don't move `c`.
- **Hard-parked.** Rounds h2, h4, h13, hp24. hp24, 455 (was 522): launder sweep, `xn` x2, `mc` x1, `l` x3. Parked `park/nv_h264_nbr_abc.cc` (`FUN_081e3be0`, the A/B/C neighbours of a partition in one function, C falling
  back to D; the caller is `nv_h264_mv_nbrs.cc`): 538 of 1200 halfwords, size, flow and block layout match.
  What placed it: the partition tables as structs (`blk[4][4]` gives the `ym & 12` row first), the zero stores in
  the order `bc, bb, ba, sc, sb, sa` with slots in declaration order, the width test as `!(flags & 8) &&
  cur->type != 64` (a load on the right keeps the `&&` a branch) and the second `35 || 36` test re-read from memory
  (the first one's `exts.w` copy), `mbaff`/`field`/`idx & 1` branches with the original's fall-through arm first,
  `yn = b - 1` recomputed before D (CSE then folds `(yn + 16) >> 1` to `b + 15`), and `ma` loaded before `ym = b`.
  Left: the entry loads `s->mbs` before `s->cur` in the original, so its `c->s.cur` temporaries differ from there
  on; a separate `xm` for the masked x (the original copies `xn` to r6) moves `c` out of r8. The D lookup's
  `__builtin_expect` is a stand-in that swaps `b`/`ym` into r11/r12.
  h13, 522 (70 by the register-normalised alignment-robust count, was 538/77): no named `m`/`n` pointer for
  `&c->s.mbs[i]` (the draft spells them as macros) fixes the entry and the A neighbour: a named pointer gets `mbs`
  loaded into its own pseudo and the product added to it, the plain expression adds `mbs` into the product's register
  as the original does; and `nc_mb *q = &c->s.mbs[i]` for the B neighbour's `top`/`field`. Left: in the `b == 0` arm
  the original computes `&c->s` into the register that then takes 452 (so the 452 load waits and `c->mbaff` is loaded
  before the `mul.l`); ours keeps 452 apart. No `i` local, `ym = 12` first, a `c->mbaff` local or an `nc_slice *`
  local don't change it (m12's `diag.sh` wants other picks from block 24 on).
- Parked **Hard-parked.** Rounds h2, h4, h8, hp13. `park/nv_h264_nbr_c.cc` (`FUN_081e4900`, the C neighbour with the D fallback on its own, from `s->cur`
  instead of `mbs[idx]`): 376 of 816 halfwords, size and flow match. What placed it: the C and D code of
  `nv_h264_nbr_abc.cc` with a separate `xm` in both (the original copies `xn` to r6 per branch), the 35/36 width
  test re-read from `cur`, `c->s.cur->type != 64` in the flag test, `b` declared before `bc`/`sc` (slot order),
  the odd-field `yn > 7` arm written as `mc = l; ym = yn; mc = mc + 1; ym = ym * 2 - 15` (the original recomputes
  both there) and no `__builtin_expect` on the D lookup. Left: in the MBAFF D arms the original loads the
  neighbour index straight into `mc` (r8) and keeps `l` in r6; ours goes through r5, so the r4-r6 and r11-r13
  choices differ from there and the odd-field arm is padded differently.
  Swap and flip sweeps: `nv_h264_nbr_c.cc` 376 to 371.
  hp13: the h13 `nbr_abc` fix (`#define n (&c->s.mbs[mc])` for the named `nc_mb *n`) is 406 for both C lookups and
  346 for the first alone (348 before), so not this function's lever.
- Parked **Hard-parked.** Rounds m3, m5, m6, m8, m9. `park/nv_h264_decode_c_mbpos.cc` (`FUN_081e7bc0`) and its three-plane twin `park/nv_h264_decode_c_mbpos3.cc`
  (`FUN_081e79e0`): macroblock address to pixel position and plane pointers. The `/ 16` of the width is a
  `__sdivsi3_i4` call, so the divisor came through an inline function's parameter (`gp_div(d->width, 16)`). Left:
  the original reads `d->width`, the luma pointer and the stride with the full offset in r0 (`@(r0,rN)`) in the
  non-field paths and with `add` anchors in the field path, and keeps `mb` in r8 (ours: a scratch register, the
  division call clobbers none) without saving `field`. A plane sub-struct pointer gives `@(r0,rN)` off the wrong base.
  In mbpos3 (227) the original lays the `!mbaff` path out first with both MBAFF paths jumping into its tail; a plain
  `if` gets that order but is 16 halfwords longer (235-237). There the original keeps `mb` in r8 and `field` in r6
  across both `__sdivsi3_i4` calls (ours: `mb` in r3, `field` copied to r10); the `-f` sweep doesn't move it.
- Parked **Hard-parked.** Rounds h1, h2, h4, h6, h7, h8, h10, hp30. `park/nv_h264_implicit_wp.cc` (`FUN_081e5800`, implicit weighted-prediction weights): size and flow match;
  the two references are `gw_ref` struct copies (the four stack slots), the weights are two variables set on both
  paths before one tail, and the current POC's result reuses `cur` (`cur = FramePoc(cur)`, as in the temporal
  direct sibling; 173 to 159; `cpar` for it 174). Left: the original keeps `ref` in r12, `s + 0x23c` in r8 and the
  current POC in r10, ours `ref` in r8, which shifts the frame-path loads; a `sub` pointer local, `*const ref`/`s`,
  reusing `r0.pic`/`cpar` for the other POCs and the parity written as `if`/ternary don't move it.
  Swap and flip sweeps: `nv_h264_implicit_wp.cc` 159 to 142.
  hp30: without its five asm lines the draft is the same 132. greg ranks `ref` (r10, ~1052: 5 refs over 57 insns)
  above `cur` (r12, ~339) where the original has `cur` r10 and `ref` r12; asm uses and launders of `cur`, `ref`, `s`,
  `cpar`, `p0`, `p1` at every statement (greedy, three rounds) reach 127 without flipping them.
- Parked **Hard-parked.** Rounds m3, m5, m6, m8, m9. `park/nv_h264_direct_temporal.cc` (`FUN_081e3320`, temporal direct, the sibling of the implicit weights):
  105 of 416 halfwords, frame, flow, block layout and the global allocation match. The current POC and the parity
  sit in r10/r11 because the POC results reuse their variables (`cpar = FieldPoc(cur, cpar != 0); cur =
  FieldPoc(r1...)`), and the long path stores `mv[3] = 0` crossjumped into the scaled path's last store. `&mvc`
  only beats `r` for r13 with an `__asm__` use in the field arm; the rest is regrename: the field arm's Poc call
  takes r10 for the function address where the original takes r11, and the arm keeps `idx & 1` in r3 with a copy
  into r11. Arm order, the parity `if` forms, `*const` parameters and the single `-fno-*` flags don't move it.
- `nv_h264_pred_mv.cc` (motion-vector prediction with the 16x8/8x16 rules): separate neighbour locals (a `{n, x,
  y, mv, ref}` struct per neighbour lets cse address `C.ref` and `C.mv` from `&B.ref`), element-wise `out` copies,
  and the `w == h` call first as its own then-arm, the four rules and the shared call in the `else`.

## SPU colour conversion and fills (0x81f1040 on)

- `nv_spu_render_yuv.cc` needs `__fpscr_values=0x0837a6b4`. The 144-byte message item (type +0, name +136, val +140)
  at 0x81f1e20 is what the proxy wrappers send. 0x81f1aa0 is hidden inside `FUN_081f19a0.S`.
- `nv_spu_render_fill_pal.cc` (0x81f18a0/0x81f19a0) declares the converters `__attribute__((const))`.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11, m12, hp6, hp23, hp29. `nv_spu_render_ent.cc` (0x81f1aa0, 85 of 432 by count with the same size: the original
  sibcalls, so the draft lost `-fno-optimize-sibling-calls` (46 with it, but the tails are wrong). Left: the head
  store schedule (all 24 orders of the four stores give 85-86) and the original crossjumping its two sibcall tails
  (the second loads the target into r1 and branches into the first's `mov r9,r4 ... jmp @r1`; ours has two
  epilogues with the address in r3). `s->mode` read into a local before the `used` byte store changes the size).
  m9: 34 over the whole span with the `w`/`h` stores through a hard-register member offset (`r1`) and an `r_h` copy
  of `r` for `sub`; the asm use of `e` after `gf_render_area` keeps that call out of sibcall position and scores
  better than the sibcall (dropping it is 83: two epilogues, the address loads scheduled after `lds.l pr`, so they
  do not crossjump); `throw()` on both tail callees changes nothing. hp23: without its pins and asms 77. hp29: virtual bases on `gf_ent`/`gf_rect` 32-131.
- Parked **Hard-parked.** Rounds h2, h4, h12. `park/nv_spu_colcon.cc` (0x81f0ca0, the CHG_COLCON renderer `nv_spu_render_ent` calls through 0x344fc and
  0x34500): flow and call arguments match, 336 of 368 halfwords differ from +0x2. loop.c hoists `e + 20` out of the
  outer loop into a spilled pseudo, so the frame is 28 bytes against 24 and `e`, `r` and `y` sit one register off
  everywhere after. Ruled out: `x` per blit arm, one blit call with conditional arguments, a `p` pointer against
  `e->data[off]` indexing, declaration order, and the `-f` flag sweep (`-fno-gcse` gets closest at 312).
  Swap and flip sweeps: `nv_spu_colcon.cc` 336 to 323.
  h12: `__asm__ ("" : "+m" (off));` at the top of the outer loop keeps `off` in a frame slot as the original
  does, so `e + off + 108` is recomputed per use, frame (24) and size (800) now match the original (the old draft
  was 64 bytes short); 202 instructions differ by the alignment-robust count against 280. Left: `off` sits at
  `@r15` where the original has `@(8,r15)`, and the header bytes are read with `@r3+` post-increments in the
  original (`*p++` forms are 217-239). Laundering `e` (outer or inner loop) is 270-297, a `volatile` `off` 225.

## Marshalling proxy (0x81f1fe0 on)

- Wrappers (ids 0-66) build `{id, args, buf=0, out}` with a local whose dtor `delete[]`s the buffer, then call
  virtual slot 68; `out/gg_gen.py` with `out/gg_head.txt` generates them by shape. The dispatcher `FUN_081f75e0` is a
  66-case switch returning `0x8000000c` by default. Byte getters need `unsigned int v = w[i]; v >>= n;` before the
  cast, or the load narrows to `mov.b`.
- `nv_proxy_calls_0.cc` (`FUN_081f1fe0`, 132-byte copy plus string) needs `strlen` declared `throw()`: no call-site
  store before it. The SjLj ctor 0x81f81a0 is left in asm. In the matched wrappers, `const gg_hmsf &`/`const gg_s24 &`
  (unchanging reference parameters), `enum gg_cmd id` (distinct alias set from `u`), and `union { char *buf; int buf_i;
  };` fix the remaining `buf=0`/`id`/`out` and parameter spill orders (`nv_proxy_calls_{1,31,40,46,52,65}.cc`).

## Navigation commands (0x820e000 on)

- `-frename-registers` follows source block order, not final layout: reordering `case` labels (8, 7, 6) or putting
  the `a == 0` arm first fixed register swaps. One error local `e` reused across calls and stored back to `p+88`
  reproduces the r10/r11 allocation. The asm splits at 0x820f2e2, f902, 10142, 10222, 10262, 10f42 are 2 bytes late.
- Parked in `park/`: **Hard-parked.** Rounds h1, h4, h5, h6, h7, h8, h10. `nv_nav_spu.cc` (`FUN_0820e280`, set subpicture stream, 122 of 352: the state != 5 tail first,
  `a != cur` choosing the stream switch over the `f17` toggle and the `f17` success path inside `if (!e)` give the
  original layout; left are renames of the vtable/`this` copies at the virtual calls. `gn_f` as a macro 122 (125
  inline); swap and operand-flip sweeps find nothing that keeps the call order (102 swaps `gn_dec_reset` and
  `gn_spu_set`); the `== 5` path as the enclosing `if` 134; h5: without the `"+m"` launders `n` is a reload spill in the original's
  4-byte frame (122, the draft keeps the 109 with the 8-byte frame), and from there an r0-r7 pin of each call result,
  the `!= 5` arm as a `goto` target after the last return (133) and the `e != 0` return first (147) don't help). An early sibcall return whose address lands in r2 where ours takes r0 (regrename's first chain) is a
  `goto` to the tail call placed inside the `switch` after `default:` (`nv_nav_seek_ptt.cc`): regrename walks
  blocks in source order, and placed after the switch's renames r0 is no longer the oldest free register.
  Bookmark resume 0x820fb60, 0x8210f60 and the trace-macro functions 0x8210b60/0x8211dc0 are left in asm.

## Navigation lists, queue and control (0x820a000 on)

- Callee return types pick the call register: `FUN_082073c0` and virtual slot 17 in 0x820d1e0 must return `int` even
  when unused. A sub-object member (`go_base base;`) gets devirtualised into undefined direct calls; use
  `(gm_base *)base_` over a `char base_[4]`. `nv_navq.cc` is generated by `out/gm_gen.py`.
- `nv_gm_ctl_init.cc` stores `s64.x28` last, after the `s124` block (a hill-climb over the store order). SjLj and
  the large functions 0x820aca0, 0x820caa0, 0x820cf00 are left in asm.

## SEI, VUI, reference lists and scaling (0x8256000 on)

- The B-list compare keys are hidden inside `FUN_08258b60`; callers reach them with `.set` to
  `FUN_08258b60 + 0xe0/0x120/0x1e0/0x240/0x280`. The hidden setter at 0x8256820 is inside `FUN_08255960.S`.
- The reference-list adds (`nv_h264_reflist_add.cc`) copy the incoming `n` into a local (`int n = n0;`).
- Parked in `park/`:
  **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_h264_reflist_b_field.cc` (0x82588a0: hoisted pointer-to-member
  zeros),
  **Hard-parked.** Rounds h2, h3, h4, h6, h7, h8, h10, hp17, hp24, hp30, hp34. hp24: the original's `extu.b` with no `and #1` is a zero-extended QImode flag whose value is known to be 0/1; every C local is promoted to SImode, so ours folds the extension (an inline `bool`/`unsigned char` helper, casts, `?:`, nested `if`s: 135-138; a `"+r"` launder keeps the value but adds `and #1`, 196). `nv_sei_film_grain_get.cc` (0x8258460, film grain export into a bitfield/byte struct, 183: 0xa38 is an
  `unsigned char : 1` bitfield, read as a byte off the `t + 0x9fc` base (`add #60; mov.b`) as in the original; left,
  the original zero-extends the `a74 && bac` flag (`extu.b`) before the bit-7 insert, with an 8-byte frame; ours
  drops the `extu.b` and spills once more (12). `bool`/`int`/`char` temporaries, an `if` setting it, `? 1 : 0`, a
  direct bitfield store, `bool`/`unsigned char` bitfields and an `int` field at 0xa38 don't help). hp17: the flag set as a `QImode` local in both arms (`unsigned char p; if (a74 && bac) p = 1; else p = 0;`,
  `p = 0; if (...) p = 1;`, nested `if`s) and a `bool` still lose the `extu.b` (135-138); the loop copies in
  the original's store order (comp_present, num_intervals, num_values) are 136. hp34, 138 (ld -n 75 to 68, all
  three asm lines gone): the flag in a one-member struct local, `struct { unsigned char v; } f; f.v = a74 && bac;
  o->present = f.v;`, gives the original's `extu.b` (a struct's QImode register is not promoted like a scalar
  local), and with it the loop's stores go in the original's order. Left: the `t` reload scheduled after the
  bitfield word store where the original loads it first, and the 3x16 copy loop keeping `c` in a frame slot
  (12-byte frame) where the original keeps `c` in r13 and only `c * 16` in the slot; the flag sweep and `c`/`i`/`j`
  declaration places don't move it. That draft is `out/wip/unpark-hp34/film_grain_hp34_park.cc`; `park/` keeps hp30's (ld -n 62). pic_timing, spare_pic and the VUI
  slot-0 copy are left in asm.
  hp30 (ld 121/75 to 82/62, the draft): the flag held in a one-member struct or a one-element array (`struct {
  unsigned char b; } q; q.b = a74 && bac; o->present = q.b;`) keeps the `extu.b` (combine no longer sees its 0/1
  range); a one-bit-bitfield struct or a union does too. The prologue and the store run then match; after that,
  the comp_present/num_intervals/num_values order and dropping the `t`/`c` asm uses help. Left: the second loop keeps
  `c` in r13 and the `c * 16` giv in a stack slot, ours the other way round (one function-scope `c` for both loops
  is 134).

## DVD file names and SPU entries (0x825a000 on)

- The name builders come in pairs (hidden copy, then the called copy) and tail-call `sprintf`; the `VIDEO_TS`/
  `AUDIO_*` formats are called without the trailing number. A virtual base needs a data member, or it becomes the
  primary base and the offset changes (-16 vs -12).
- The trace-scope wrappers (`nv_vplay_scope.cc`, 0x825c020..0x825f340) need an `int` `Log` (the r2/r0 ctx copy),
  a polymorphic first base in the virtual base (the `src()` interface at +4) and `switch
  (__builtin_expect(mode, 2))`, which lays out case 2 as the fall-through. The scope stores exit code 27 and logs
  the method id on entry. The D0/D1 dtors and thunks after them (0x825f340..0x825fc80) are left in asm.
  Methods 0 and 1 (`nv_vplay_scope_play.cc`, 0x825bac0) also check the disc type and set a busy word at +16; their
  switch is plain, with each case returning on its own.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `nv_spu_blit.cc` (0x825a160: register choice; hides 0x825a2e0; m3: `dst` read first,
  `x & 3` hoisted or folded into `x`, `do`/`while (--h)` and `for (; h > 0; h--)` rows are 51-166).
- `nv_spu_ent_add.cc` (0x825a4c0) queues a decoded subpicture into the eight 0x6860-byte entries at 0x108; the
  entry's `t` is `long` (its store sinks below the lock load), and the byte stores follow the source order
  `seq, shown, id, t, used`.

## DVD SPRMs, SPRM proxy and PGC info (0x82607e0 on)

- `CSprm` keeps the SPRMs as `unsigned short sprm[]` at +12 (no union: a union member gets alias set 0 and pins the
  word copies' order). Bitfield accessors only use `mov.w` through a pointer to a 2-aligned word struct
  (`(sr_a::sr_a1 *)&sprm[1]`); as members of the 4-aligned class they become `mov.l`. Where the original stores a
  `bool` or 2-bit enum unmasked (`shll8; shlr2` for `<< 6`), it is `(w & m) | (unsigned short)(b << n)`; the mask
  spelling matters (`~15` vs `0xfff0`, `~0x40` vs `0xffbf`). `sizeof(bool)` is 4 here.
- The proxy (`nv_sprm_proxy.cc`) stores its arguments before the id: the argument words are a union.
- `nv_pgc_angle_cell.cc` returns `c` early and adds `c + n - 1` after a plain `while`: a `return` inside the loop
  lets loop.c make the sum an induction variable.
- `nv_sprm_regs.cc` is the whole `CSprm` unit from its C2/C1 (0x8260520) to the D0 thunk: the implicit D1/D0 are
  linkonce text at the end, but their LSDAs come first, so `-lsda=` binds all seven tables to the asm. The owner
  pointer at +8 is a `const` member of the second base, set by its inline constructor; slot 4 (0x82615a0) is the
  non-inline virtual, the slot 2/3 overrides live at 0x820c620. The two empty and two one-store functions at
  0x8261840..0x82618a0 (C2/C1 pairs) open the proxy unit.
- The proxy unit runs from 0x8261840 to its implicit D1/D0 at 0x8266cc0; `nv_sprm_proxy.cc` covers it up to
  0x82623e0; `nv_sprm_proxy_nop.cc` (0x8262b60) and `nv_sprm_proxy_dtor.cc` (an `INavCmd`-first D1 and its
  this-4 thunk, 0x8266d00) are small pieces inside it. `CGprm` (`nv_gprm_regs.cc`) and `CVtsi` (`nv_vtsi.cc`, from its C2 to its implicit D1/D0) derive from
  the same owner base (`CBase`, vtable 0x82bb72c).
- The proxy's command handlers are objects of their own (`nv_sprm_proxy_go.cc`, `_cmp_go`, `_cmp_jump`, `_set`,
  `_cond`, `_gprm_op`, `_cmp`, `_gprm`), each SjLj with `throw(int)`; the command bit reader is `cur` at +12
  (slot 9 reads bits, 13 skips, 15 seeks), and `compare` (0x8266100) is `throw()`. Left in asm: 0x8262540,
  0x8263a60, 0x8264460, 0x8266240 (the large executors).
- `nv_sprm_proxy_jump.cc` (0x8262ee0, the link commands calling the navigator's virtuals): each read value goes
  into a block-local before the virtual call (inline, the vtable load comes first and spills), except cases 7
  and 15, which share one function-scope `n` (global allocation keeps it out of r0, so their tails crossjump),
  and the inner switch ends in its own `default: return 0x80000044;`. Both change reload's spill-register
  rotation and the rename ticks for the rest of the function; `-fno-expensive-optimizations` got closer
  without them.
- `nv_sprm_proxy_cmd.cc` (`FUN_08262540`, the command executor: a switch on the 3-bit type calling the handlers
  above): eight function-level variables in slot order (`ci, si, op, sc, c, so, o, lj`), the type 1 link value and
  the last `read(3)` of cases 4-6 as block-locals (no slot), `op != 0` tested first, `switch (lj)` with case 0
  first (cse then reuses `lj` as the call-site value 1), `(int)0x80000044` returns, and that `read(3)` result in
  cases 4-6 as `register unsigned k __asm__ ("r1")` (three greedy pin rounds, 36 to 0). The cmp handlers take
  `op`, not the 4-bit value.
- Parked **Hard-parked.** Rounds h2, h4, h6, h7, h8, h10. `park/nv_sprm_proxy_link.cc` (`FUN_08263a60`, the second link executor: set domain, SPRM reset and the
  navigator's virtuals 13..31 with arguments): same size and frame (108, slots `a, s, y, x, p, q, n` from 56, then
  the this+4/vtable temporaries of cases 2, 3 and 5), LSDA 0x837f230, 211 of 912 halfwords off. What placed it:
  `pk_set_dom` (`FUN_082118c0`) returning `int` (its address goes to a call-saved register, 348 to 291), case 6's
  `s == 3` read into the function-scope `x` (the original's store to @68 and reload, and the `v26` call
  crossjumped into `s == 1`'s), and a `default: return 0x80000044` in case 6's inner switch as well as case 8's.
  The frame only matched with the last reads of case 6's `v27` and case 10's `v31` as block-locals.
  Left, all renaming and reload: the case 6 `v27` call reloads `this` from @48 for its argument where ours copies
  the vtable reload's register, case 6's default stores the constant to the result slot through r14 (ours loads it
  into r0 and shares the `b10` store), and the `s == 1` block's call-site `1` takes r8 and the `v26` address r0
  in the original (ours r2 and r8). Ruled out: `z` function-scope, case 5's last read and case 9's read as
  block-locals, other case orders, `int` returns for `reset`/`skip`/`seek` (worse) and the usual flag sweep.
- A stack `CSprmProxy` (`nv_sprm_proxy_run.cc`, `nv_hli_btn_cmd.cc`) is a class named `sp_proxy` with an
  out-of-line `sp_proxy(sr_title *)`, so the C1 binds to `nv_sprm_proxy.cc`'s symbol (a `FUN_082622c0` `.set`
  fails the link: it is not in a unit). Its destructor is `throw()`: out of line (`.set` to 0x8266d00) in the
  proxy unit, inline (the two base vptr stores) in `CHli`. The command line counter is declared before the proxy.
- Parked **Hard-parked.** Rounds h1, h2, h4, hp12. `park/nv_sprm_proxy_gprm_set.cc` (`FUN_08266240`, the GPRM set/arithmetic op switch): the original keeps
  `r` (the last stack argument) in its stack slot and `g` in r13; ours gives `r` r14 and spills `g` to a frame
  slot. The original branches on `c` and `imm` one at a time, where `c == 0 && imm != 0` if-converts (`movt`,
  `negc`, `and`); the draft has nested `if`s. The `c == 0` load tests `imm == 0` first with the GPRM read in the
  then-arm (549 to 540). Left: the original moves `c` to r8, `op` to r11 and `b` to r14 (ours `op` r8, `c` r10, `b`
  r13) and has no frame. Ruled out: `const` and other parameter types, `int`/`unsigned` `g` and `v`, `w` itself
  for the loaded value (no `v`), `c == 0 && imm != 0` as one condition (551).
  hp12: `c == 0` expected false and the `g` launder dropped, 385 to 338 ld.py lines.
- `nv_sprm_proxy_gprm.cc` (0x82667a0..0x8266840): the proxy's GPRM read and title register read, through the
  owner base at +4. Parked **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `park/nv_sprm_proxy_cmds_load.cc` (`FUN_08266840`, SjLj reader of `n` 8-byte commands),
  50 halfwords: `cmd = p` before `this->n = n` gives the original's register-call pool order; the original then
  stores `n` before `cmd`, reloads `n` from its slot for the test and stores `i = 0` after both, and the loop body
  swaps the registers of `s`/`this` and `i`. Ruled out: an inline setter, `int n`, `-fno-strict-aliasing`, a
  `volatile` member, a `this` copy, a `while` or unrotated loop, a local copy of `n`, `i << 3`.
- The typeinfo names give the IFO table classes: `CVtsi_Mat`, `CVts_Ptt_Srpt`, `CVts_Pgcit`, `CVtsm_Pgci_Ut` and
  `CVts_Tmapt` (the `CVtsi` members), `CVmgi` with `CVmgi_Mat`, `CTt_Srpt`, `CVmgm_Pgci_Ut`, `CPtl_Mait`, `CVts_Atrt`
  and `CTxtdt_Mg`; the two `*_Pgci_Ut` derive from `CPgci_Ut` (0x8269e80). Each is one object: C2/C1, loader,
  getters, then its implicit D1/D0 as linkonce text (only the `CBase` vptr store is left), kept with
  `-linkonce=<D1>,<D0>` while the vtable goes by `.set`. The loaders read through a stream whose slot 6 returns
  `unsigned short`: comparing the value before its truncating store needs that return type.
- The C2/C1 pairs, resets, small getters and implicit D1/D0 around the parked loaders below are their own objects
  (`nv_vts_tmapt_ctor.cc`, `nv_vts_tmapt_map.cc`, `nv_vts_ptt_srpt_ctor.cc`, `nv_vts_pgcit_ctor.cc`,
  `nv_ptl_mait_ctor.cc`, `nv_ptl_mait_level.cc`), each exporting its `FUN_` names by `.set`; the park drafts are
  only needed for the loaders now.
- `nv_vts_tmapt_load.cc` (`CVts_Tmapt::load`, 0x8268080): a plain `unsigned n` with `void seek(long long)` computes
  the seek offset in the register the compare loaded `n` into; `unit` is an `unsigned : 8` bitfield, whose store
  (unlike an `unsigned char` one, alias set 0) lets the stream's reload move above it.
- `nv_vts_pgcit_find.cc` (`CVts_Pgcit::find`, 0x8268700): the stream's slot 15 is `seek(long long)` (the 0 in r6
  is the high word, loaded ahead of `this`), and the angle-block test is `__builtin_expect(..., 0)`.
- Parked **Hard-parked.** Rounds h1, h2, h4, hp12. `park/nv_vts_ptt_srpt.cc` (`CVts_Ptt_Srpt` loader, 0x8268320, first draft): the logic is complete
  (offsets into a stack `off[100]`, per-title counts, then the PTT entries at +0x324), but the frame slots differ
  from the start (the original keeps `this` below `p` and `&n` above it, ours `this` first; frame 0x204 vs 0x200).
  The body nested in `if (n != 0)` instead of an early return is 341 of 400; the throw test without the
  `__builtin_expect(.., 1)` grows it to 416 and a `vp_ttu *` walk doesn't help. The original stores `p` at the lowest slot of the main block and `this` at +60 off the function-context
  base, ours `this` then `p` in one block. Ruled out: one `i` (or `i, j, t, total`, `end`) declared at the top
  before or after `off`, a plain `sr_stream *p`.
  hp12: a `"+r"` launder of `n`, 278 to 274 ld.py lines.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `nv_sprm_proxy_exec.cc` (`FUN_082623e0`, try/catch around `run()`): the original keeps a
  frame slot for the unused second parameter (`mov.l r5,@(84)`, frame 96); ours drops it, and `(void)&a`, `a = a`
  and a one-int struct parameter don't bring it back.
- `nv_pgc_cell_find.cc` (`FUN_0826ae20`, cell lookup by VOB/cell id with a sector fallback): the last index is
  kept as `k = i` at the end of the loop body and re-tested after it; the cell count is `counts & 0xff` of a
  plain word (a bitfield or `unsigned char` cast loads it with `mov.b`).
- `nv_pgc_cell_offset.cc` (`FUN_0826b500`) is shaped like `nv_pgc_angle_index.cc`: `k = c` before the test,
  `last = c` in the first arm of the inverted test.
- `nv_pgc_load.cc` (`FUN_0826b720`, `CPgc` load: header, then each table seeked to or zeroed): `void seek(long long)`,
  and each count argument computed into a local before the table's `load` call, so `this` is loaded for the count
  first and reused for the table address.
- `nv_pgci_ut.cc` covers `CPgci_Ut` from its C2 to `pgc_offset` and the implicit D1/D0 behind it.
  `nv_pgci_ctor.cc` is the `CPgci` C2/C1 (0x826a5e0); its D1/D0 sit at 0x826c280 behind the `nv_pgc_*`
  objects. The stream's `seek` is `void seek(long long)` throughout.
- `nv_ptl_mait.cc` (`CPtl_Mait::load`, 0x8269a20) matched once `seek` took one `long long`.
- `nv_pgc_angle_index.cc` (0x826b6a0): `j = c` set before the test, `i = c` in the first arm of an inverted
  test (`!= 1`), and `c -= i; return c + 1;` so the result is computed in `c`'s register.
- The `CHli` unit (0x826c740..0x826d500) is in C except its C2/C1. Parked `park/nv_hli_ctor.cc` (C2/C1, vtable 0x82c1000): the original stores the
  two words at 0x308/0x30c first, ahead of the vptr and the owner; ours stores them after the six 8-byte
  zeroings. Assigning them in the body, or the 8-byte words through an inline `clear()`, reorders the rest.
  b28: zeroed through `unsigned *p = &g; p[0] = 0; p[1] = 0;` in the body, 23 of 48 (they still go last); a
  struct pair, `int`/`long`/`void *` types and strict aliasing (29) don't move them up. b29: as fields (`g = 0;`
  or `g(0)`) they take the original's `this + 0x2fc` base (`@(12,r3)`) where `p[0]` gives `this + 0x308`, 25;
  the base then lands in r0 and its anti-dependence on the ranges' r0 keeps the stores last. In the body ahead
  of plain range stores (no `hl_range` ctor) they issue first but the ranges lose their `this + 8` base (37);
  `-fschedule-insns`, every body order with and without the ctor, and single/paired `-fno-*` flags don't help.
  b31: `clear()` forms, the owner set in `CHli`, and other body orders are 25-26, and r0-r14 pins stay at 23; the
  original's pool loads the vptr before `memset`.
- The ATS and DVD-Audio IFO classes (`CAtt_Srpt`, `CAott_Srpt`, `CAtsi`, `CAts_Pgcit`, `CAts_Pgci`, `CSappt`)
  follow the `CTt_Srpt` pattern. In the `CAtt_Srpt`/`CAott_Srpt` loaders the entry stores keep the loop's
  frame-slot loads behind them: the entry arrays sit in an anonymous union (alias set 0).
- The D1/D0 run at 0x82797a0..0x827f980 are implicit destructors of the `CNvNetDirectory*` packet classes (base
  `INvNetDirectoryPacket`, a `basic_string<unsigned short>` at +4, an `INvSerializer`-derived member at +8),
  emitted as linkonce by explicitly instantiating a template that constructs the class (all virtuals inline, so
  no key function). `nv_netdir_cmd_dtor.cc` is the `CNvNetDirectoryBasicCommand` pair (0x82797a0): its vptr store
  issues early only with an empty virtual base in the class (alias set 0); the LSDAs come before the other netdir
  objects' and are bound with `-lsda=`. The rest of the run, 0x8279aa0..0x8280000, is in C: the
  `nv_netdir_*_dtor.cc` objects on `nv_netdir_packets.h`. There `CNvBinarySerializer` has the empty virtual base
  instead (alias set 0 through the member), so the `CNvNetDirectoryBasicCommand`-derived destructors keep the base
  vptr store without a VTT. The vtables are referenced, not constructed (`ND_VTABLE`, WHOLE-BINARY.md). The small
  responses derived from `CNvNetDirectoryGenericResponse` call its D2 in `nv_netdir_cmd.cc`.
- The vector template code after the destructor run (0x8280000..0x8283320) is explicit instantiations over three
  element types (a string wrapper, `{name, v}` and `{v, name}`): `nv_netdir_vec_insert.cc` (`erase` and the three
  `_M_fill_insert`s, LSDAs bound with `-lsda=`) and `nv_netdir_vec_helpers.cc` (per type `__uninitialized_copy_aux`
  `<T *, T *>`, `fill`, `__uninitialized_fill_n_aux<T *>`, `__uninitialized_copy_aux<iterator, T *>`,
  `__uninitialized_fill_n_aux<iterator>`). Each type's `__uninitialized_copy_aux<iterator, iterator>` is instantiated
  and dropped with `-linkonce=` for its LSDA: another object's copy (0x8230900, 0x8273260, 0x8230b40) won the link.

## UNC paths and the share list parser (0x8270ec0 on)

- `unc_path.cc`, `path_fix_slashes.cc`, `txt_parser_*.cc` and `strw_vec_insert_aux.cc` cover 0x8271740..0x8273260.
  The share list events class (vtable 0x82c1214, base `CNvTxtParserEvents` 0x82c134c) keeps a `std::vector` of
  strings at +4; its `add_name` slot is `txt_parser_add_name.cc`, whose pushed value is the temporary
  `nv_uni().from_utf8(name)` (a named local plus a pointer gives an extra frame slot). The parser on the stack is a
  mutex (`FUN_08165320`/`FUN_08165400`) with an inline constructor zeroing the events pointer.
- **Hard-parked.** Rounds h2, h4, h13, hp12. Parked `park/unc_path_resolve.cc` (`FUN_08270ec0`, `//host/share` to `//a.b.c.d/share`): right size and shape
  with the real `substr` (see WHOLE-BINARY.md), 19 hunks of renamed registers. The original's failure path
  (`*out = *in`, `0x8000000a`) stores `&s` and then the allocator temporary's address into one frame slot in the
  inline destructor (`mov.l r15,@(60,r10)`, a dead store ours drops), and its temporaries sit above the main path's.
  Tried: the failure test first as an early return, last, as an `else`, a result variable, `(int)` on the
  constant, a struct wrapping the `std::string`.
  h13: the failure block comes right after the `/` tests in the original (call sites 1 and 2 swap against ours). The
  extra store is the `&s` source of the `get_allocator()` copy and then the temporary's own address, both in the
  `_M_destroy` argument slot (184; ours keeps only the temporary's, at 168). `out->s = in->s`, a `const nv_uni &`,
  `s` declared before `ip`, a size local, `length()`/`at()`, `c_str()` indexing, the negated test with an early
  return and a result variable with an `else` are 291-778.
  hp12: a `"+r"` launder of `ip` after the address test, 264 to 239 ld.py lines; the `&s` dead store is still
  missing.
- `txt_parser_file.cc` (`FUN_08273720`, the share list parser's file read: open, BOM check, trimmed lines to
  the events): the read loop tests an inline `bool ok(int r) { return r >= 0; }` (the `not; shld #-31` flag in
  its own slot), the trim is `for (char *e = p + n; e--, n != 0 && ws(*e); n--)`, the `NvPtr` is released by
  a `Reset()` after the loop and the `End()` test is an inline `failed()` under `__builtin_expect(..., 0)`.

## Entry lists (0x8273260 on)

- `strw_vec_ucopy.cc` and `parser_str_vec_erase.cc` are template copies between the parsers and the next unit; the
  D1/D0 pair between them (vtable 0x82c134c, `CNvTxtParserEvents`) stays in asm; its other D1 at 0x8272bc0 is
  `txt_parser_events_d1.cc`. 0x8273720..0x8275480 is a class with a lock at +16
  and a vector of 16-byte entries (an object with a virtual base, a word, a flag, a word) at +4:
  `nv_ent_list_purge.cc`, `nv_ent_list_mark.cc` and `nv_ent_list_clear.cc` are in C, `vec16_vec12_ops.cc` its
  vector code. The entry's object takes `Release` from its second virtual base (vbase offset at -24) and
  returns `int` from `Close` (slot 5) and `Release`.
- `nv_ent_list_remove.cc` (0x8274cc0) matches once `erase` is a plain `throw()` function bound to the vector
  `erase` address: the original treats that call as nothrow, so the `-1` call-site value and the `erase` and unlock
  addresses load before it in one block. `throw()` on the explicit `erase` specialization is ignored.
- The class is `INvConnectionCacheFactory::CNvConnectionCache` (vtable 0x82c13ec, `_ZTV` 44 bytes lower: the vbase
  offset is its first word), with `INvConnectionCache` as a virtual primary base (vbase offset at -44, C2 takes the
  VTT). `nv_conn_cache.cc` is its C2/C1 and out-of-line D2/D1/D0 (0x8273f20..0x8274740): the constructor assigns
  `port` and `timeout` in the body (both parameters `const`) and clears the vector through a `throw()` `erase`, which
  keeps `&v` out of the frame. Then come the three stale-flag lookups (`conn_cache_stale.cc`; the by-socket setter is `hr = 0; break;`). The unit's static init
  (0x8273d80) builds a global vector of 12-byte entries (0x8383448) and a lock (0x8383454):
  `conn_cache_static_init.cc` (with the entry's inline methods after it), `conn_cache_registry.cc` (get-or-create
  and remove by port on that vector) and `conn_cache_thunks.cc` (`_GLOBAL__I`/`_GLOBAL__D` and the class's virtual
  thunks, 0x8275320..0x8275480). The vector's `erase` calls are nothrow (no call-site store): call them through
  `throw()` functions bound to the `FUN_` names, as a `throw()` on the explicit specialization is ignored.
- Parked **Hard-parked.** Rounds h2, h4, h6, h7, h8, h10, hp12. `park/nv_error_log.cc` (`FUN_08275ce0`, appends `<time> - <msg> File: <file> Line: <line>` to
  `errors.log` in the media directory, SjLj, LSDA 0x837f948): size, layout and call sites match; needs the
  `NvPtr` declared before `c_str()` (its zero store is reloaded for the `&f` assert),
  `__builtin_expect(NV_SUCCEEDED(Open(...)), 0)` (the success arm out of line and `not; cmp/pz`), the
  destructor as `if (T *p = m_pT)`, and the two timestamp tests as separate `if (ts[0])`. Left (34 lines, then
  regrename cascades): ours takes `&f` for `Open` into a pseudo before the `nel_fs_get()` call (spilled, rematerialised
  into r5) and stores it before the 0; the original computes it after the call into r0 and stores the 0 (r1) first.
  Ruled out: the assert as its own statement with `&f.m_pT`, `pf`/`fs` locals, `Open` parameter types, pure
  virtual, `(*fs).Open`, the operator assert spellings.
  `throw()` on `Open` drops it from 206 to 145 lines with the same `&f` order; on the other calls it is worse.
  hp12: dropping the first `"=z"` dummy (before the `Open` test) gives the original's order of the `f.m_pT` assert
  load and the `c_str()` slot store, then the destructor block renames (159 to 296 ld.py lines); the volatile asm is
  a sched barrier between them. With it dropped, an `fs` local, a `pf = &f` local, an `r` local for the `Open`
  result, a `long`/`void *` parameter for the last two arguments are 295-431.

## File read cache, queues, CRC (0x824a000 on)

- The 8-byte queue element only matched as `long long`. The `hc_Queue<T>` ctor/dtor linkonce copies need a distinct
  element type per object, or the linker keeps only one.
- `nv_file_cache_thread.cc` (ThreadFunc 0x824aca0): the pointer-to-member call reads the index through a reference
  to the message (`c.cmd`, `NvNetFileCacheCmdBlock &c = m`) and passes `&m`. Plain `m.cmd` lets gcse's PRE drop the
  index reload after the virtual-call join; `&c` as the argument keeps the reference in r5 from before the join.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_h264dec_buf_release.cc` (0x824ce60: `i`/`this` in r8/r9). The file
  cache destructor (D2, D1, D0 at 0x824a520) is `nv_file_cache_dtor.cc`; its SjLj ctors (0x8249fe0, 0x824a280) are
  left in asm.
- **Hard-parked.** Rounds h2, h4, h13. Parked `park/nv_h264dec_pool_alloc.cc` (`hc_Pool` slot 2 at 0x824c7c0, 451 of 688 halfwords): one arm per pool
  (sizes 10, 0x1c4, 0xf64) that hands out the half kept in `last`, or takes an index from the queue, reallocates on
  a size change and memsets. The prologue, frame and instruction sequence match with the fresh-buffer path first
  (`if (last == -1) { ... } else { ... }`; reuse first puts the `mov #1` in r2) and the free as an inline
  `hc_Buf::release()` (the `&b[c]` pointer kept across the free call). Left: registers throughout; the reuse path's
  two `*out` stores share one register before reload in ours, so crossjumping merges them, and regrename differs from
  there on. Ruled out: `switch`, arm orders, the sum's operand order and an `unsigned` base.
  Swap and flip sweeps: `nv_h264dec_pool_alloc.cc` 451 to 445.
  h13: the merge happens in the flow2 cfg cleanup, before regrename: local-alloc gives every arm's `*out` value r1,
  so the stores are identical and crossjump; the original's arms already differ there. `-fno-crossjumping` (q3.3 has
  it) is 505 and `max-crossjump-edges=1` 500 against 413; a `base` local, an `hc_Buf *` local, an `int l = last0`
  copy, `&base[...]`, the arms negated and an early return in the `flags & 1` arm are 413-582.

## VP1 DXVA2 prediction (0x824e000 on)

- `CNvH264PredVP1DXVA2` (vtable 0x82bf908) and `CNvH264PredVP1` (0x82bf9ac) derive from `ddsp_i`. A declared but
  undefined `virtual void key()` keeps the vtables and the inline `ddsp_i` dtor from being emitted. Cross-jumping a
  shared call site needed `ref = 0;` before the call. `decode` (`nv_vp1_dxva2_decode.cc`) needs its first stack
  argument `const int x`, or the stack argument loads move ahead of the member stores. `get` (`nv_vp1_get.cc`) takes
  `nv_vp1_flush.cc`'s field types with the cmdbuf stores in its order after `b.idx`, `rc = 0` in an `else` arm and
  `r` laundered after the need/lim block.
- `nv_vp1_dxva2_end.cc`: regrename's picks fix the statement order (each chain takes the least recently used
  register, so the order is read off the original's registers) and `end()` returns `int` (the call address then
  stays in r0); the schedule comes from per-field `int`/`long`/enum types on both structs.
  **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `nv_vp1_dec_i.cc` (0x8250400, 61 with `pic` returning `int`: the header bytes through `c1`/`c2`/`c3` pointer locals, stored
  `c2, c3, c1`, put `c` in r7 like the original (local-alloc then has a fourth register live and `c` loses r3);
  left are the header's address registers and the ring updates after it; `long` ring fields, `c = p`
  placement, an `hd_hdr` overlay, the `ring[3]` order and every order of the `c1`/`c2`/`c3` declarations and
  stores don't help). Eight large spill-heavy functions are left in asm.
- `nv_vp1_dxva2_slice.cc` (0x824e820): the 0x360-byte slice record is a packed struct written through a
  `put16(unsigned char *, unsigned short)` helper, except the first `top` store, which is a plain packed field
  assignment; `o--; o->cnt++` for the repeat path and a separate `int i` per loop.
- Parked **Hard-parked.** Rounds m3, m5, m6, m8, m9. `park/nv_vp1_dxva2_mbctrl.cc` (0x824ecc0, the 32-byte macroblock control record; 133 of 816
  halfwords). Levers: the mb type tests and the switch read `pps->type` directly (a `short` local drops the
  `extu.w`/`exts.w`), and the byte-1 bitfields are `unsigned short` (an `unsigned char` `type` narrows the load to
  `mov.b`). Left: in the B_8x8 sub loop the original stores `c->p.ref` before loading `sp->shape` into r2, so
  ifcvt hoists the `mov #1,r1`. Reading the shape first gets the hoist but schedules the load above the store.
  Reading it after the store puts it in r1 and blocks the hoist. The loop constants also take other global
  registers. The switch's empty default block lands after `case 0`, not after `case 34`; source label order and
  explicit `case 1..31` don't move it. The `ri` byte copy renames differently. Ruled out: a switch for the
  sub-shapes (it gives a decision tree), `int`/`~0xffff` masks, a `sh = j * 2` local, `v` declared earlier,
  byte-pointer stores.
- Parked **Hard-parked.** Rounds m3, m5, m6, m8, m9. `park/nv_vp1_dec_p.cc` (`CNvH264PredVP1::dec_p`, 0x8250600; 94 of 704 halfwords after a statement-order sweep). Levers: the luma
  `put` is vtable slot 0 (`put4`, as in `dec_b`), both `put` offsets as their own `int o` statement, one `k`
  declared with `i` at the top and reused as the chroma block counter, `unsigned x`, the chroma `ring[3]` updates
  right after `d = p`. Left: the luma header's `c[1]`/`c[2]` and `w`/`h` store schedule, and in the chroma header
  the original writes all header bytes before the `ring[3]` loads; moving the updates after the header gets that
  order but drops two instructions and shifts everything after it (271). No `int`/`void` mix of the nine called
  virtuals moves it.
- Parked **Hard-parked.** Rounds m3, m5, m6, m8, m9. `park/nv_vp1_dec_b8.cc` (`CNvH264PredVP1::dec_b8`, 0x8250fe0, the 8x8 form of `dec_b`; 140 of 608
  halfwords). Levers from `dec_b`: `c = p` right after `get()`, `long` ring fields, the chroma header pointer taken
  before the ring updates, and the chroma `put` offset as its own `int o` statement. Here the ignored `get()` result
  needs `if (get(...) < 0) {}` to flush the argument pop, and `dequant8` runs on both paths (`memset` otherwise).
  Left: the luma header issues the `c[1]` chain before `y`; the second header's `0` is set before the second `get()`
  in r12; the chroma `i` (r11 in the original) and the `dc` giv (r12) are swapped, the giv outranking `i` (7 uses
  over 186 insns). Ruled out: a shared `k`, `"+r"` on `i`, x/y order and types, statement and ring orders, `z = 0`
  locals, `unsigned k`, `unsigned x`, an `int o` for `put8`, `b4` at the top, the chroma `i` declared at the top,
  any `int`/`void` mix of the ten called virtuals.
- Parked **Hard-parked.** Rounds h2, h4, h8. `park/nv_vp1_dec_x.cc` (`dec_x`, 0x82517a0, packs the 28/36-byte luma and chroma descriptors and the
  residual blocks; 316 of 1360 halfwords): the 216-byte frame and spill slots match. Levers: `memset` as a plain
  call (`hx_memset` bound by `__asm__`), the entry pointer in two steps (`e = slc + k * 104; e = e + 0x5c0`, so
  regmove walks it with `add #88` etc.; one set carries a REG_EQUAL and blocks it), one `int k` declared at the top
  for both descriptor loops (a `k = 0` first set doubles a per-loop counter's live length and sinks its priority),
  `d0`/`q0` kept and `d++`, `if (ac)` with `memset` in the `else`. Left: sched2 orders around the calls of the
  residual loops and the `k` compare in the first loop. Ruled out: the tail through a byte pointer, locals or
  `&slc->ent[k]`, `e` as a reference, `const`, a helper or `"+r"`, `"+r"` on `k`.
  Swap and flip sweeps: `nv_vp1_dec_x.cc` 316 to 293.
- **Hard-parked.** Rounds b30, b35, b36, b38, b39, b40, hp1, hp5, hp11, hp14, hp19, hp22, hp27, hp32. hp32: the two
  asms take cycles 4 and 5 (`=z` waits for a cycle start until then, the tie follows the `and`), so `add #28`
  goes first. Tying `zz` to the vtable pointer instead (`int idx = pp->cur.idx; void **vt = *(void ***)src;
  __asm__ ("" : "+r" (vt) : "z" (zz));`, the call through `vt[19]`) gives this block the original's order and
  registers, but the top-POC arm's and the submit's vtable chains then pick r1/r6 for the original's r6/r3 (12,
  `out/wip/unpark-hp32/vp_vt_tie2.cc`); pinning those two vptrs is 13-34. One merged asm, a `=z` alone, a volatile
  r0 use (a sched2 barrier: the vptr load stays behind it), ties through `src`, `pp` or a raw `b` byte and the
  function pointer tied are 7-49. hp22: a virtual base on `hp_src` (its vptr loads alias set 0) keeps 2 with the tie and 8 without; on `hp_dev` 22/28; no twin (best 0.24 similarity), and the flag sweep moves nothing. hp19: DXVA's `union { struct { ... }; unsigned short wBitFields; }` around the flag bit-fields changes nothing (2 with the tie, 9-10 without); the pic entries as a plain bit-field struct (no `bPicEntry` union, `0xff` as two bit-field stores) are 193. hp14: 133 asm-free and `"=z"`-tied variants of the non-field block (`idx` as int/unsigned/char/volatile bit-field/`b & 127`, plain virtual, function pointer, `int *cp`, a result temporary, `HP_VCALL` pinned r1-r9) are 8-10 without the tie and 2 with it: no asm-free form keeps the `& 127` constant out of r0. hp11: an asm insn issues only as the first insn of a sched2 cycle and takes one of the two issue slots; the non-field block fills cycles 0-4 with real insns, so any r0 tie there costs the `mov r7,r5`/`add #28` order. An enum-typed (`-fshort-enums`) read-modify-write of the `idx` byte with the long-term slot loaded first does land the store after the slot load, but sched2 then hoists the vptr load over it (87; plain enum store 8); `field_pic` read into a local and tied as the r0 operand is not allocated to r0 (101). hp5: in the asm-free draft the refs body renames the long-term vtable chain (closes at the slot load) before the `idx` byte chain (closes at its store), so r0 ticks before r5; the reverse needs the `idx` store after the slot load in the RTL, and sched2 would then have to hoist it back. The store through a comma in `long_term`'s argument (inside `hp_st`) does land after the slot load (81-105), but bitfield stores keep alias set 0 here (a plain `struct` instead of the union, `unsigned short` bit-fields), so sched2 keeps it there; `if`/`else` stores per arm fold the 127 into `or #127` (153-157). hp1: the binary's per-file flag variants (`-fno-strict-aliasing`, `-fno-optimize-sibling-calls`, `-fno-regmove`, `-fno-gcse`, `-fno-cse-skip-blocks`, `-fpcc-struct-return`, no `-frename-registers`) singly and in pairs are no better (2). b40 (replay over the tie-less draft): an r0 tick anywhere in blocks 16-19 (after the refs body, before the `field_pic` arms) fixes every pick, but no chain there can pick r0 (older registers are free), and the refs body's byte store cannot follow the vptr load (char store, alias set 0). The vptr pinned to r0-r7 and loaded before `idx`, or a function pointer local, are 8-15: the vptr chain is renamed before the `& 127` constant and frees r0. `!hp_st` as an argument comma, a `void **vt` local and the long-term slot loaded before the store are 74-152. Parked `park/nv_vp1_dxva2_open.cc` (vtable slot 0 at 0x824e180, fills a packed `DXVA_PicParams_H264`, 2 of 640
  halfwords): flow, frame and all but three blocks match. Shape levers that got it there: `r < 0 ||
  __builtin_expect(size < 0x410, 1)`, `hp_ctx *const ctx`, nested `?:` for the `cur.flag`/`mbaff` bits, the entry
  byte written whole (`refs[i].b = 0xff`), the long-term bit through an inline `bool` helper, the `CurrFieldOrderCnt`
  tail shared by a `goto`, `int idx` before the non-field `top_poc`. Left: regrename picks in the non-field,
  bottom-field and submit blocks. Replaying the diagnostic cc1plus's rename lines, every pick matches once the
  non-field block's `src` vtable chain may take r1 (ours sits in r1 before renaming, the original's did not) and,
  in the same block, either the `& 127` constant chain cannot take r0 or the refs body renamed its byte chain (r5)
  before the long-term vtable chain (r0). Without `int idx` the vtable load comes first and the chain does get
  r1, but the constant then takes r0 (10 halfwords). Ruled out: argument spellings and temporaries at each call,
  parameter and return types of the `hp_src` virtuals, C-style `const` vtables, `-fno-*` flags, other `?:`/`if`
  shapes of the refs body, `unsigned`/`char`/`b & 127` for `idx`, the `hp_desc` declared earlier, swapped
  `poc`/`refs` statement orders. b30: `idx` pinned to r0-r7 is 9 or 47.
  b35 (2): the non-field `top_poc` called through the vptr in an r2 `register` local (`HP_VCALL`, 8; r0/r3/r5/r6
  also work), and r0 kept busy over `int idx = pp->cur.idx` by an `"=z"` def and a `"+r" (idx) : "z"` tie. The
  `& 127` constant there then takes r5 instead of r0 (tick 106 against r5's 107, from the refs loop), and the
  shared `bottom_poc` tail follows (byte r0, constant r2, vtable r6) with no pin of its own. Left: in the non-field
  block sched2 puts `add #28,r8` before `mov r7,r5`, because the tie takes an issue slot between the `and` and the
  move. Ruled out: the tie on `src`, on the vptr or on the loaded function pointer (7-30); the mask as the asm
  operand (13-43); a byte local with the tie before the `and` (2, same order); `+z` forms (2-10); vptr pins on
  every other `src` call (6 before the tie); the non-field block after the tail or after `done` via `goto` (25-43);
  the `!field_pic` arm first (59); and a hard-register `r5` argument (44).
  b36 (`-fsched-verbose=4`): an asm issues only as the first insn of a cycle, and an insn it feeds ranks below an
  independent one (cost-0 dependence, class 1 against 3), so any asm between the `and` and `mov r7,r5` lets `add
  #28,r8` in. The tie must follow the `and` for r0 to cover the constant's chain, and every target after it is
  on the `mov`'s path or moves something else: the tie on `pp`, `this`, `src`, `&pp->cur` or as an input of those
  (8-46), `"=r" : "0"` and `"+z"` forms (2-8), the `"=z"` def merged with a `"+r"` on `src` or `pp` to issue it
  early (8-31), and a tie on the raw byte before the `& 127` (the constant then takes r0 again, 12-43).
  b39 (replay over the tie-less `HP_VCALL` draft, 8): forcing only the `& 127` constant to r5 fixes every pick,
  and no block order does; r0's tick 106 comes from the refs body's long-term vptr chain, renamed before the byte
  store's chain (r5, 107) because the store closes first. The vptr and slot loaded into locals ahead of the store
  (`hp_fn1 lt = vt[24]` before `refs[i].idx = u`) are 97-138; the vcall spelled as a function pointer local,
  `vt` local or r0/r2 pins without the tie are 8-11.
  hp27: strict aliasing alone is 2; an `NvVB` member in the first pad of `hp_ctx`, `hp_pps` or `hp_fmt` stays 2.

## VP1 prediction and ddsp_c decoder (0x8252000 on)

- `ddsp_c : ddsp_i` (vtable 0x82bfa0c); its D2/D1/D0 bind the vtables with `.set _ZTV6ddsp_c, d_082bfa01 + 3` and
  export `FUN_08252a00/ae0/bc0`. The asm split `FUN_08252ca2.S` is 2 bytes late. The intra copy needs the
  `stride * i + j` multiply order. The constructor's pointer-to-member table is two member arrays, `ops[16]` and
  `pred[14]` (the 4x4 intra prediction); one 30-entry array schedules `ops[15].a` too early.
- The slot flushes (`nv_gdc_mem_flush.cc`) fill the request `buf, buf2, idx, used2, handle, used, handle2,
  used2x2`: regrename's picks follow the store order. Parked in `park/`: **Hard-parked.** Rounds b26, m8, m9, m10, m11, hp6, hp20, hp23, hp29. `nv_gdc_mem.cc` (0x8255400 at 40 of 208
  with the request filled `used2x2, used2, buf2, handle, used, idx, buf, handle2`, the original's load order; b26:
  `req.used2` set in the test 53, a `used2` local or `req` outside the loop 13, an inline submit helper 13-93; m8, scored over the whole body: the draft was 36, and the request filled
  `buf2, buf, idx, handle, used2, used, handle2, used2x2` gives 34, the best of the store orders a permutation
  sweep reached; m9: `int used2x2`, a `"=z"` dummy before the stores and `used2` before `handle` give 29, and all
  40320 orders of the eight stores after that are 29 or worse, so the order is not what is left: regrename's picks
  in the head and around the `Submit`/`Free` calls are; m10: the original's `buf2` load takes r11 because `idx`
  is dead by then (its `req.idx` store is block 5's first insn, in the `bra` slot); ours stores `idx` third, so
  r11 is busy and `buf2` gets r7. `req.idx` first gives that slot but 50-54, and an empty asm before `Submit`
  keeps the `g + 124` add behind the stores but `buf2` stays r7, 40; hp20: without the `"=z"` dummy and with `nv_gdc_mem_flush.cc`'s request order and call sequence (`size = 0` after `s->size = 0`) it is 30 (`out/wip/unpark-hp20/gm1.cc`): left the `g + 124` add issued before the request loads, `@(20,r9)` in r7 against r11, the `Alloc2` vptr in r11 against r0 and the success tail's load order; hp23: `gm1.cc` appended to `nv_gdc_mem_flush.cc` (its unit, `unsigned long used2x2`) 34; hp29: twins.py ranks the matched `nv_vp1_get.cc` (`CNvH264PredVP1::get`, 0.83, the same slot, request and vtable layout) first; its body ported verbatim without the `f` parameter is 128 (152 with its `"+r" (r)` asm): the original keeps a zero in r13 from entry and loads `out2` late, which only the draft's `size` local gives). Six
  large decode functions are left in asm.
- Parked **Hard-parked.** Rounds h2, h4, h8, hp12. `park/nv_gdc_frame_i16.cc` (`hd_frame_i16`, 0x8252f20, 625 of 720 halfwords),
  `park/nv_gdc_frame_i4.cc` (`hd_frame_i4`, 0x8253500, 340 of 928) and `park/nv_gdc_frame_i8.cc` (`hd_frame_i8`,
  0x8253c40, first draft, 596 of 704). The clamp needs `int m = 255` inside the inline (the constant is loaded
  before the `>= 0` test), and the i4 add is an inline helper taking `d`, `stride`, `p`, `b` with sixteen explicit
  stores (written in the loop body, `&b[1]` is hoisted into r14). The i4 mode call is
  `(g->*g->ops[16 + mode])(...)`; `pred8` gets `(top == 0) & (y == 0)` and `(left == 0) & (x == 0)`. The
  declaration order of the counters sets the spill slots (`int i, r, c, k;` puts i4's `k` at the original's slot).
  i4's luma matches; left in its chroma: the original keeps `c * 8` (the `dc[c]` offset) and `c * 128` as
  spilled givs and `c` at the slot after `k`; ours puts `c` first. `dec_b`'s flat `dc[c * 4 + k]` and `hd_s` zeroing
  (360) and the i16 counter declaration orders (all 120) don't move it. Left in i16: the original's frame is 0x1c0 against 0x1b8, it spills `j`, `k`, `y`, three
  `g->q` copies and `i * 4`, and does not strength-reduce `k * 32`. i8 is the shape only: `k` lands one slot low.
  Swap and flip sweeps: `nv_gdc_frame_i16.cc` 625 to 613. Swap and flip sweeps: `nv_gdc_frame_i8.cc` 594 to 509.
  hp12: i16 without the `cbp4` expect and the `x` launder 424 to 374 ld.py lines, i8 without the `y` launder 367 to
  362; i4 unchanged (239): its chroma spill slots are register-pressure choices the sweep can't reach.
- Parked **Hard-parked.** Rounds h2, h4, h8. `park/nv_gdc_frame_d.cc` (`he_gdc_frame_d`, 0x82541c0, first draft): the 0x68-byte entry loop runs luma
  and chroma MC per entry type with weighted prediction when the log weight is `>= 0`, then the 4x4 or 8x8 luma
  residual (the 8x8 add is inline, eight clamped pels per row) and the chroma residual. Block layout and calls
  match the original; the frame is 0x574 against 0x570. The original's slots: `g`, the 8x8 row counter, `k`, the
  chroma block counter, one counter shared by the luma 4x4, 8x8 block and chroma sub-block loops, then the
  hoisted `g->q` and local-array addresses (`cout`, `c0`, `p1`, `c1`), so `int r, k, c, i;` at the top. Left:
  ours keeps that shared counter and the row counter in registers and spills the coefficient buffer addresses
  instead, so registers differ throughout (sd 759 lines). Swap and flip sweeps: `nv_gdc_frame_d.cc` 2008 to 1413.
- The asm at 0x8288860..0x828b320 is the `ddsp_c` decoder's own code: `ops` members the constructor stores and
  helpers called from its decode functions. The `ops[16..29]` members before it are the 4x4 intra prediction,
  `nv_pred4.cc`, `nv_pred4_vertical_left4.cc` and `nv_pred4_horizontal_up.cc` (free functions taking the context first). The top row is read
  through `int n = -stride` (`s[n + k]`), the left column through `o = -1; o += stride`, and the DC sum adds the
  left values last to first; the angular modes build `unsigned char e[]` (left reversed, corner, top) and some
  write each tap sum right to left (`e[8] + 2 * e[7] + e[6]`).
- `nv_pred16.cc` is the 16x16 intra prediction switch and its modes but the plane (0x82884c0..0x8288760); a
  `dc = 128` variable gives the `mov.w` 128. `nv_pred16_plane.cc` clamps straight into `d[y][x]` through the
  `nv_clamp` helper and uses `x` for the gradient loop too (the pixel loop's `x` and row accumulator swap r3/r6
  with a separate `i`).
- `nv_weighted_pred.cc` is the one-reference weighted prediction (0x8288f80, 8-byte rows from `y0`). Its two-reference
  form (0x8289080, and the 16-byte twin at 0x828b160 in `nv_weighted_pred16.cc`) tests `logwd < 0` with the
  average arm first.
- `nv_qpel_avg.cc`, `nv_qpel_avg_h2.cc` and `nv_qpel_avg_v2.cc` are the `ops` members that call the 6-tap
  filters at 0x828aa60/0x828ad60 (still in asm) with two `int` out-parameters and average the result with one of
  them clamped. The callee's result is kept `unsigned` (logical `shlr`); the rounded value goes in a variable
  before the inline clamp, or the popped argument block comes first (`add #20,r15` ahead of the load). The 8x8 intra prediction
  before them is `nv_pred8.cc` (free functions taking the context first, edge array `e[25]`: left reversed at 0..7,
  corner at 8, top at 9..24), the chroma one `nv_pred_chroma.cc` (a mode switch with `case 4` first, then one
  function per mode). A DC sum shifted with `shad` rather than `shlr` is a variable assigned twice (`sum = left;
  sum = sum + top...`), and `t = s - stride` declared after the left sum keeps `s - stride` out of the prologue.
- The single 6-tap samples (`nv_qpel_tap.cc`, `nv_qpel_v.cc`, `nv_qpel_avg_v3.cc`) take the edge path per tap as
  `s[clamp(x + k) + stride * r]` (vertical: `s[stride * clamp(y + k) + k0]` with `h - 1` in a variable declared
  after the column clamp) and sum `20 * (p + d) + (a - 5 * b) - 5 * e + f`; averaging puts the pel first
  (`(p + clamp(t) + 1) >> 1`); the two-filter averages (`nv_qpel_tap.cc` `qpel_avg_hv`,
  `nv_qpel_hv_right.cc`, `_down`, `_diag`) clamp each sum into its own variable and share the common pel.
- Parked **Hard-parked.** Rounds h2, h4, high20, hp12, hp28, hp34. `park/nv_qpel_hv_center.cc` (`FUN_0828aa60`, the 6x6 centre filter returning the two middle row sums;
  0x828ad60 is its twin with the taps transposed; the same draft transposed differs throughout from the same
  register symptom): the edge loop reads each pel through an inline `nv_edge(s, stride, w, h, x, y, i - 2,
  j - 2)` that clamps `x + dx` first and adds `y` to the passed `j - 2` (so `y + j - 2` is not folded or
  strength-reduced); that saves five registers like the original and gives its edge loop. Left: the original moves
  `h` to r3 at entry and keeps `y` in r6 (ours: `h` stays in r6, `y` in r8), and the tap sums are scheduled
  differently from there on. Ruled out: `const` parameters, the edge loop's index spelling and
  a column pointer, `__builtin_expect`, the row sums written out or through an `unsigned` helper, the
  fast-path test's order and spelling, `w - 1`/`h - 1` hoisted, `nv_edge` parameter orders.
  Swap and flip sweeps: `nv_qpel_hv_center.cc` 342 to 337.
  hp12: the generic sweep found nothing (308 ld.py lines).
  hp28: non-`const` `y`, `y -= 2` before the fast path's offset and dropping the `s` launder are all 366 (from 329); `const` masks and virtual bases on its structs change nothing. The twin 0x828ad60 (0.97) has no draft.
  hp34: every subset of the three asm lines is 329-338. The first difference is global allocation: the original
  copies `h` to r3 at entry so the `y` stack parameter's pseudo takes r6 (and the constant 1 r4), where ours leaves
  `h` in r6 and puts `y` in r9, so `y` outranks `h` in the original's allocation order.
- `nv_mc_luma.cc` (`FUN_08289180`, luma MC: full-pel 4/8 blocks tail-call `nv_mc_copy.cc`, the rest call the
  `ops[16]` pointer-to-member table at +0xb4 per pel) reads `iy` before `fx` and declares `int i, j;` first.
- Parked **Hard-parked.** Rounds h2, h4, h8. `park/nv_mc_chroma.cc` (`FUN_08288860`, chroma MC of both planes into 8-byte rows, the `luma` arguments
  with `su`, `sv`, `du`, `dv`): four in-bounds paths (bilinear, horizontal, vertical, copy) and two clamped ones,
  the zero-coefficient paths folded (`(s * 64 + 32) >> 6`). Shape found: `i, j, ix, iy, fx, fy` declared first
  (frame slots 4..20), `row = stride * iy` before the fx/fy tests and `row += stride` per row, `o = row + ix` per
  row with `o++` in the `j` loop's step (gives the `dt` loops). Left: 84-byte frame against 104 (the original keeps
  the four coefficients and `o` in slots, and computes `i << 3` per row where ours strength-reduces it), so
  registers and spills differ throughout. Untried: the coefficient terms' orders per path.
- `nv_pred_chroma_plane.cc` (chroma plane, 0x8286fc0) also runs its gradient loop on `x`.
- `nv_weighted_pred16.cc` (0x828b060) is `nv_weighted_pred.cc` with 16-byte rows; `nv_hmsf_bcd.cc` (0x828b260, a BCD time word to
  `NvHmsf::Set`) keeps `v` live past the frame-rate shift with an asm use, so the shift result gets its own
  register (r0) where regmove would tie it to the dying `v`.

## Connection transfer and network fetch (0x8246000 on)

- `-fno-strict-aliasing` fixes stack-store and field-load order in xfer, fetch and call. Testing the first `send()`
  result directly instead of assigning it put `r` in r8.
- The message round-trips with inline request vtable stores (0x82c202c) are left in asm.
- `nv_conn_read_data.cc` (ReadData 0x8248040): the `long long` size takes a register pair whose unused half
  regrename hands to the connect address (r10); the `bool f` failure test gives the layout and the allocation.
- `nv_conn_flush.cc` (0x82476c0): the network file's Flush round-trip with a stack `CNvNetFileFlushCommand` (inline
  ctor/dtor around the basic command's C2/D2) and `CNvNetFileResponse`; the failing `hf_conn_call` test is
  `__builtin_expect(e < 0, 1)`, which keeps the failure path inline and the success path out of line.
- `nv_conn_pos.cc` (GetPosition 0x8247bc0, GetSize 0x8247e00): one `bool f` assigned from both the connect and
  the call result, `-fno-strict-aliasing` (the `m_result` load stays behind the `*out` stores) and `*const out`.
  `nv_conn_seek.cc` (0x82478c0) moves the read cache at +32 by the distance and only sends a seek when that fails
  (`Reset()` is `throw()`: no call-site store); whence 1 is from the end, the default from the current position.
  `nv_conn_file_close.cc` (0x8249ca0) is Close the same way (early returns under `__builtin_expect`), with the
  file cache's thread-name getter 0x8249ea0 that sits behind it.
  `nv_conn_file_open.cc` (0x82495c0, `CNvNetFile::Open`): the file class and the serializer each need a virtual
  base, which gives their member accesses alias set 0 while the inline `std::string` code keeps strict aliasing
  (`-fno-strict-aliasing` fixes the former and breaks the latter); the call result test is an inline `bool`
  helper under `__builtin_expect(..., 1)` (a plain `r < 0` shifts the regrename ticks), and the cache's `Reset()`
  returns `int`.
  `nv_conn_version.cc` (0x8248a20, version handshake): the request's `m_version` sits in an anonymous union, or
  the `0x200` load is scheduled after the `Serialize` address; the trace print, `_Znaj` and `atexit` are nothrow.
  `nv_conn_validate.cc` (0x8248c60, ValidateConnectionAndFileHandle): polls and drops a dead socket, reconnects
  and reopens the file; one `bool f` for the connect and call results under `__builtin_expect(f, 1)`, the reply
  tested through an inline `ok()`, and the trace's debug print `throw()`.
- `nv_conn_write.cc` (Write 0x82484a0, reconnect and resend on a failed send): crossjumping stays on (the
  `return r` and final `return resp.m_result` share one store), the result read twice from `resp` behind the
  `*written` store (virtual-base serializer), and the last test an `int` `(unsigned)~r >> 31` behind a `"+r"` asm,
  which keeps combine from folding the `shld` into `cmp/pz`.
- `nv_file_handle_net_ctor.cc` (`CNvFileHandleNet` C2/C1 0x8246240/0x8246640) matched with the virtual-base
  serializer member; `nv_netdir_packets.h`'s flat `INvSerializer`/`CNvBinarySerializer` are renamed away by macro
  around its include. It binds its LSDAs with `-lsda=` because the destructors bind theirs to asm labels right after.

## Refcounted virtual-base class and its vectors (0x8242000 on)

- The 25 virtual-base thunks after Release come out in definition order, so they are plain functions. The
  uninitialized-copy pair only matched with a `const_iterator` input and raw pointer output.
- The large member 0x8243e40 is left in asm: its blocks branch to 0x8244020 and 0x8244600, outside its body.

## Directory objects and bit/byte streams (0x822e000 on)

- Labels bound with `.set` to a mangled member need their own `.global`, or objects linked earlier lose the
  reference (`FUN_08231880` from `c_081bd860`). The directory factory matched with a real class with five virtual
  bases; its ctor binds to `FUN_08232120`.
- `nv_netdir_ctor.cc` (`CNvNetDirectory` C2/C1): `conn(0), shared(0)` as plain members share one zero register
  (a member struct's `d()` gives two), the cache-get failure test is `__builtin_expect(..., 1)`, and C1 stores the
  virtual base `INvDirectory`'s own vptr (0x82bef78). With the destructor in the same file D2 matches too, but
  D1/D0 store the main vptr before the virtual base's (the original the other way round).
- Parked in `park/`: **Hard-parked.** Rounds m3, m4, m5, m6, m8, m9. `nv_bits_get.cc` (0x8231480, 32 of 80: `cur` vs mask load order and the `bits`/`cur` registers; the refill reads `p[0] << 24 | ... | p[3]` off a local `p`, then `ptr = p + 4`; the sibling `show`'s field types, `left` decremented before `cur` is stored, `w` reused for the result, `b = bits - n` locals, `gv_mask[n] & v` and `bits >= n` don't change it; m4: Ghidra's arm order, refill first, is 75). The pthread/mutex, catch-block,
  NvRefCountImpl and VTT ctor functions (SjLj) are left in asm.

## Connection and UTF-16 string wrappers (0x8232000 on)

- `nv_conn_*` need `-fno-strict-aliasing`. `int ok(r){return r>=0;}` gives `not; cmp/pz`, `return r<0;` gives `shld -31`.
  The `std::basic_string<unsigned short>` wrappers include the SDK C++ headers and bind `_S_empty_rep_storage` to
  `d_083807e8` and `_Rep::_M_destroy` to `FUN_08063618` through explicit specializations plus `.set`, so no
  `.gnu.linkonce.b` copy is emitted.
- `nv_conn_link_call.cc` inlines `static inline` copies of attach and send; its send tests
  `gw_failed(wait_write(...))` where the out-of-line send in `nv_conn_link.cc` needs `< 0` (each form puts the
  other's failure block on the wrong side), and the first send's result is only tested, not kept in `err`.
- Parked in `park/`: **Hard-parked.** Rounds h2, h4, h6, h7, h8, h10, hp17. `nv_ustr_lookup_vec.cc` (0x8238aa0, 167 of 752:
  all three parameters `T *const` fix the prologue store order; left, the inlined string destructor after the
  `gx_fallback` return renames one step up from its first chain on (the `__gthread_active_p` flag in r6/r7/r11
  where the original has r5/r6/r7), every earlier pick matching, and `void`/`int` callee returns don't help). hp17: the first difference is the `gx_fallback` result's frame
  store, which the original schedules after the string pointer load (`mov.l @r8+,r12`) and ours right after the
  call, so `&s` goes through r0 in ours; the header's real `__gthread_active_p` and a `void *const` local
  stand-in are the same 167, and dropping the `*const` and expects is worse.
  Virtual-base ctors/dtors and ~1100-line methods are left in asm.
- **Hard-parked.** Rounds h2, h4, h12, h13, hp12. Parked `park/nv_netdir_enum.cc` (0x8237500, the network `EnumDirectory(path, NvEnumRequest &, vector<NvEnumResult>
  &)` batch loop that recursive 0x8238200 calls; 402 of 1664 halfwords, same size). Found: `NV_SUCCEEDED` as an
  `int` inline function (`not; cmp/pz`), and the hidden-entry skip as `type == 2 && __builtin_expect(!req.hidden &&
  type == 2, 0)` (the original tests type, then hidden, then type again). Left: the first loop-body access to
  `entries[i]` puts `begin` in r0 and loads `i` through `r15+64` (original: `i` loaded and shifted in r0 as the
  index), after which the rename ticks drift through the rest. Index and iterator spellings, `int`/`unsigned i`,
  loop and `more` forms and the `-f` sweep don't help.
  h12: dropping the `__asm__` line is 402 against 373 (122 against 124 by the alignment-robust count).
  h13: the first difference is a rename before the loop (`not r1,r9` against r8), not the `entries[i]` load. A
  `CNvNetDirectoryFindEntry &` per iteration, `(&entries[0] + i)`, `(i + &entries[0])` and a byte-offset cast give the
  same RTL (373); an `attr` local is 924 and a memory clobber before the test 374.
  hp12: dropping the `r` launder, 434 to 422 ld.py lines (raw, not the -n count).
- `nv_netdir_enum_recursive.cc` (0x8238200, the recursive `EnumDirectory`): `char_traits<unsigned short>` inline
  specializations, `path != e.name`, and the first call's test as `if (__builtin_expect(r >= 0, 0)) i = 0; else
  return r;`. Regrename takes chains in reverse closing order, and `i = 0; if (r < 0) return r;` puts the reload of
  `r` for the compare after the `i` store, so its chain takes r10 ahead of the frame base and the zero.
- The net-directory requests (`nv_conn_req.h`, 0x82330c0..0x8236840) keep the command and the response as two locals
  in an inner block: one object would nest the response's destructor inside the command's cleanup and duplicate
  the landing pads. The command's vptr is a one-member union (alias set 0) except in the interface base's
  destructor.
- `nv_conn_link_version.cc` (0x8232e20, the link's version handshake): request and response locals with inline
  destructors, `lv_link *const l`, and the version test written `if (v.version != 0x200) return 0x8000000a;`.
- `nv_conn_req_size.cc` (0x823ab00, `CNvNetDirectory::GetFileSize`) follows `nv_conn_req_find_first.cc`: a member
  function with `CNvUnicode` as a one-`std::string` struct, the packet classes, and the local fallback a static
  `CNvDirectory::GetFileSize(path, size)` (0x822b460 takes no `this`). The `nv_conn_req.h` form stayed at 174.
- `nv_conn_req_info.cc` (0x8239080, the file-info request): the out-of-line `__gthread_mutex_lock`/`unlock`
  calls reach 0x8244960/0x82449a0 through non-static inline wrappers with those asm names, defined after
  `<bits/gthr.h>` and before `nv_conn_req.h` (`CR_GTHR` skips its stand-in), and dropped with `-linkonce=`. The
  header's `__gthread_active_p` is renamed away and redefined with a local instead of its static: the same 6
  statements, no `.rodata` (the asm keeps the static at 0x82beea8; `.rodata=` can't place it after `@SOCKET`). The request and response are the real
  packet classes; their serializer is `CNvBinarySerializer : virtual INvSerializer` (typeinfo 0x82b8058 names the
  virtual base) with an extern `throw()` constructor bound to its out-of-line copy 0x8245f40 and an implicit
  destructor that the throttle inlines in the request and calls (0x817e680) in the response. The copy-out reads
  the response's file info through a reference with `unsigned long` words.
- `nv_conn_req_find_first.cc`, `nv_conn_req_find_next.cc` and `nv_conn_req_file_copy.cc` (0x8240660, 0x82414e0,
  0x8241be0: `CNvNetDirectory` FindFirst, FindNext, FileCopy) use the same model as member functions. FindNext
  inlines `Send()` with `__builtin_expect(WaitWrite(3000) < 0, 1)`, and `INvSocket : virtual INvSocketBase` (empty)
  gives its vptr loads alias set 0 so the spill store stays ahead of them. FileCopy: the same-server branch comes
  first (SjLj call-site numbers give the source order), the `Call` result is a second `int` (own spill slot),
  `unsigned long long size;` sits after the response with `size = 0` inside `if (cb)`, the fallback
  `CNvDirectory::FileCopy` is static, and `CNvNetDirectory : virtual INvDirectory` (empty) keeps the size stores
  ahead of the `GetFileSize` vptr load. Diffing the r15-relative slot offsets both sides use finds a missing
  pseudo: the first offset where they part is its slot.
- `mp4_object_desc_read.c` (0x8223e80): the loop test at the bottom as in the ES read, the URL path's copy of it
  falling into the body under `__builtin_expect(urlflag, 0)`.
- `nv_conn_req_mtime.cc` (0x823b4c0) and `nv_conn_req_expand.cc` (0x823e500) follow `nv_conn_req_info.cc`. The
  file-time request copies the caller's file info in through a reference with `unsigned long` words; its response
  derives from the generic response (out-of-line C2/D2/`Deserialize`), and the out-of-line file-info destructor
  0x8245c40 leaves its LSDA behind, so the unit binds its own with `-lsda=`.

## AVSync clock and Minirm device (0x8226000 on)

- AVSync wrapper and nvTiAVSync DSP clock, then the Minirm RM/GPIO class with virtual bases. The SjLj factories use
  `new (std::nothrow)` with the ctor bound by `.set _ZN…C1Eii, FUN_…`. The wrapper's C2/C1/dtor at 0x8225fa0..0x8226000
  have the same body as 0x82260a0 and can match as their own object.
- The players' clock (`FileAudio`'s `clock`) is not this wrapper but the class created by `FUN_08179f40` (0x124
  bytes, ctor `FUN_08178cc0`, vtable 0x82b7314) that holds a wrapper at +0xf4. Its base class (0x80b24c0..0x80b4880)
  posts Start/SetRate/Stop as commands to a clock thread (`au_cmd_post.c`, `au_cmd_send.cc`); the thread loop
  `FUN_080b2d20` runs them through `FUN_080b3360`, fires the queued events and calls every listener's slot 3 with
  `Time()` every 22500 ticks. The base class is `CNvAvSyncBase` (`au_clock_class.h`, its C2/C1 in
  `au_clock_ctor.cc`, D2/D1/D0 in `au_clock_dtor.cc`); still asm: the derived ctor/dtor.
- `nv_rm_reg_read.cc` (0x8227b20): the zero for `r.value` is a hard-register local in r2, so regrename can move it
  to r1 and the value read back takes r4.
- `CNvI2C` and `CNvGPIO` (`INvX : INvRefCount` plus
  `INvRefCountImpl`) have their D2/D1/D0 in `nv_i2c_dtor.cc` and `nv_gpio_dtor.cc`, their C2/C1 in `nv_i2c_ctor.cc`
  and `nv_gpio_ctor.cc`.

## libisomediafile atoms (0x821a100 on) and file path helpers (0x822a000 on)

- The MP4 atoms are libisomediafile built as q3.3 C++. Create functions want strict aliasing; serialize, read and
  other field-reloading functions need `-fno-strict-aliasing`, so iods, mvhd, minf, mdhd and moov split into create
  and ops objects. `getTrackCount` (0x821fe40) has no `-frename-registers` and is inlined in moov through a
  statement-expression macro. Bind libc calls by import name (`__asm__("memcpy")`), not by PLT address.
- SjLj call-site numbers follow the source order of `return`s; read the `mov #n` stores and write the returns in that
  order. The path helpers have no exception spec: `throw()` adds 4 bytes of frame and an extra call site.
- `mp4_mdhd_read.cc` (0x82215a0): the atom as one flat struct like mvhd's (derived from `Mp4Atom`, the version-0
  high word is stored after `bytes_read`), and `err = 0` in `GET16` before the `bytes_read` add (the `mov #0,r0`
  return value).
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_path_info.cc` (0x822af00: argument loads vs call-site store, high words from r0).
- `CreateTree` 0x81747c0, `DeleteTree` 0x81751e0 and `CleanPath` 0x8175900 (`nv_dir_*_tree.cc`,
  `nv_dir_clean_path.cc`) and `INvNetFile::ParseRemotePath` 0x8183080 (`nv_netfile_parse_path.cc`) are NvSpy's too.
  `NvEnumRequest` has a constructor zeroing `hidden`, `r20`, `fileCount` and `cancel` (the field-store schedule shows
  which zeros share a register); the `rfind` the tree code calls is nothrow (no call-site store before it); the
  ParseRemotePath failures share one `return 0` after nested `if`s, and its literals and the inline `substr`
  message are extern `s_` strings (a literal section would add a second copy).
- The CNvDirectory members from 0x822c6c0 on match NvSpy's: `ExpandPath` 0x822c6c0, `FileCopy` 0x822d3a0,
  `GetFirstEntry` 0x822e5a0, `GetNextEntry` 0x822ea60, the static `ExtractEntry(dirent*, std::string&,
  NvDirectoryEntry&)` 0x822f220. `nv_dir_expand_path.cc` (`ExpandPath`): the `ExtractUTF8` test is an inline
  `bool` helper (`not; shld -31; tst`, an `int` one gives `cmp/pz`), the `realpath` success test
  `__builtin_expect(... != 0, 1)` with the `return` in the `else`. `nv_dir_file_copy.cc` (`FileCopy`): the
  `FILE *`s and the read count declared at the top (their frame slots come before the string temporaries), the
  counters' zero stores after the `if (!out) return` (if-conversion moves them above the branch, so the zero
  gets r0). `nv_dir_first_entry.cc` (`GetFirstEntry`) and `nv_dir_next_entry.cc` (`GetNextEntry`): the loop is
  `while (n < count && m_p->ent) { ... }` with the `closedir` reset in an `if (n < count)` after it (a `goto` loop
  with the reset inside, or `while`/`for`/`do` with a `break`, rename the blocks in another order, 119-296).
  `GetNextEntry` has `n = 0` before an unused `char pad[4]` and the `CNvUnicode` (the original's dead word at
  @0). Both declare `basic_string<unsigned short>::_Rep::_M_clone` as a specialization, so its linkonce copy and
  `_S_create`'s `.rodata.str1.4` literal aren't emitted, and bind their LSDAs with `-lsda=` (the linkonce
  `_M_insert_aux` tables stay in the object otherwise).
- `nv_dir_enum.cc` (`EnumDirectory` 0x8229360, NvSpy's): `SortDirectory` declared returning `int` (a `void` callee
  changes the regrename chains at the end) and `-nopad` for its unaligned LSDA.
- `CNvDirectoryMonitor` (vtable group 0x82bca34) D0/D1 and their thunks are linkonce copies in
  `nv_dir_monitor_dtor.cc` (vtable referenced through a template, `-linkonce=` and `-lsda=` per line); its inline
  `AddRef` (0x8230dc0) stays in asm, as an object of its own would carry the dropped destructors' LSDAs. Parked:
  **Hard-parked.** Rounds m3, m5, m6, m8, m9. `park/nv_netdir_dtor.cc` (`CNvNetDirectory : virtual INvDirectory, INvRefCountImpl` D2/D1/D0 0x82323c0..0x82329e0,
  size and flow match: the function-context literals load in another order and every rename is one register off;
  `int` callee returns, member structs, base order and an empty virtual base don't fix it; nor does a code-free
  occupy block of any of r1-r14 at the top or end of the body). `nd_conn::Close` returns `void` (the original calls
  it through r5; `int` forces a call-saved register), though the count rises to 246. The one-off shift starts at
  the `shared` test: replaying block 0 (`tools/rnreplay.py ... last:0:72`) with that load-and-test chain renamed
  after the others reproduces every other pick of the block and the next one, and the original gives the test r5,
  so its chain was renamed later or with r2-r4 busy; the dtor body spellings (expect, locals, `goto`) don't move
  it.

## ATS lookup, file stream and MP4 atoms (0x8216000 on)

- The MP4 atom code (0x8217c80 on) is C. The asm splits at 0x8218322/362/442/702/922/9c2/f84, 0x82190c2 and
  0x8219782 are 2 bytes late. An unrotated top-test loop needs a goto loop; `not; cmp/pz` comes from an inline
  `return r >= 0;`; virtual `Release()` must return `int`.
- `nv_ats_speed.cc`: the `else` arm after the shared `Look` tail, reached by a `break` out of `do { } while (0)`
  (a `goto` there carries the goto predictor and swaps `speed` and the `dvd()` base in greg). The file-stream parser
  0x8217700 is left in asm.
- `nv_ats_obj_dtor.cc`: the inline D1/D0 and their thunks (0x8216bc0..0x8216e80) of a four-base class whose last
  base has an out-of-line destructor. Its vtable group fixes the base layout: primary slots 36, the second base 33
  (pad with dummy virtuals, inline in the class so its vtable and destructors are still emitted). Its C2/C1
  (`nv_ats_obj_ctor.cc`, 0x820c660) need two more base levels whose vptr stores the destructor drops, and `-lsda=`:
  their tables follow the destructors'. The thunks behind it (0x8216e80..0x8217260) are plain C++ functions in
  `nv_nav_thunks.cc`.

## Audio title set navigation (0x8212000 on)

- `nv_ats_locate2.cc` starts at 0x8212f60 inside `FUN_08212ce0.S`. A scoped `int r` per switch case matched Open;
  sign tests as `(unsigned)s >> 31`.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_ats_locate.cc` (0x8212ce0: stack-arg registers), **Hard-parked.** Rounds m3, m5, m6, m8, m9, m10, m11. `nv_ats_save.cc` (0x8214ce0: resume
  bitfields and 24-byte copy), **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_ats_error.cc` (0x8214f20: retry loop and jump table, register allocation).

## Video player (0x8206000 on)

- Fields past offset 60 reached through a struct pointer (0x33c, +64) need a real sub-struct or pointer local to give
  the original base register. The asm splits around 0x8208f46..0x82095e0 are off; check those objects with
  `FN=`/`ADDR=`. The asm file `FUN_081e32c0.S` holds only `FUN_081e3320` (temporal direct): the file name is a
  region start, not a function.
- A sub-struct base (`this + 0x33c`) that the original recomputes after a call where ours keeps it live from the
  entry: each failure site is its own `return fail(...)` rather than a shared `goto fail` (`nv_vplay_load.cc`).
- **Hard-parked.** Rounds m3, m5, m6, m8, m9, hp6, hp10, hp23, hp33. Parked in `park/`: `nv_vplay_find.cc` (`FUN_08207440`, 92, path loop register allocation; hp10: the original calls `ctl()` before building the path and keeps its vptr from a C-style vtable local, as `nv_vplay_span.cc`, 114 to 92 with `-fno-cprop-registers` dropped; left: the `i` loop takes r8 where the original has r9 and the found arm's path temporaries; `++i`, `int i` and a `do`/`while` stay 93-94; hp23: without the r5 pin 93; hp33: `gl_path_file` `void`, as `nv_dvd_names.cc` declares it, stays 92 and is in the draft).
- **Hard-parked.** Rounds h4, h5, h6, h7, h8, h9, h10, h11, hp2, hp6, hp10, hp23, hp29. Parked in `park/`: `nv_vplay_span.cc` (`FUN_08209340`,
  2; 84 before h6): the original loads `ctl`'s vptr
  right after `ctl()`, which a C-style vtable local reproduces with the first 40 insns, but only in a single-exit form
  that is 16 halfwords short (116); with the separate `a == 5` return it is 183-188; the name
  builders are `void` and the check takes three arguments, as their definitions). h4: `e` is a `volatile`
  parameter (the original stores `e - c` back to its incoming slot and reloads it), which with the vtable local and
  the separate `a == 5` return gives the frame and the first 0x4e bytes (112); `*volatile` on `start` and `end` too
  gives 94 but loads `start` early. Left: the title and `a == 5` arms don't crossjump their `*start` and `*end`
  stores into the shared tails (the original reaches them with `start` in r2 and the sum in r1, and keeps `r15 + 64`
  in r9 across the `a == 5` calls); `*end` spellings and dropping `-fno-strict-aliasing` don't move it. h5, 84 (a
  576-variant sweep of the arm shapes): only `e` and `end` `volatile`, the `!d->title` arm first and each `*start +=`
  with the length in a local first. Left: the original crossjumps both title arms into one `*start` store through
  r2 (ours reloads `start` into r0 in the `!title` arm, so the stores already differ before regrename) and the
  `a == 5` arm into the `*end` store; `*start = len + *start`, `*start += len()` and an `e - c` local are worse.
  h6, 44: the `a != 5` path first (`if (!(a == 5)) { ... return 1; }` with the `a == 5` arm after it) makes the
  title arm crossjump into the `*start` store as the original (52), and without `-fno-strict-aliasing` the title
  arm loads the vptr before the `*start = qa + c` store as the original (44). Left: the `a == 5` arm still doesn't
  crossjump into the `*end` store (ours holds the sum in r11 and `end` in r10, the original r1/r0) and the tail
  after the join takes r9/r2/r14 where the original has r12/r8/r1. Written as one store after a join (a shared `v`
  for both title arms, or a shared `x` for both `*end` stores) it is 62-115; `*start + e` into a local before the
  `*end` store loads `e` before `*start` (93); `e` plain is 180, `end` plain 46.
  h8: the original's main tail loads the `start` and `end` pointers both into r0 in one block, which regrename
  gives only on the function's first rename (r0 keeps tick 0); the entry block already renames its call
  addresses, so those two loads were never renamed (chains open at a block edge or discarded) and the tail is not
  the block-local chain set ours has. `{ unsigned int s = *start; *end = s + e; }` in the main arm gives the
  original's r12 base and 42 in the first 0x150 bytes, but 44 in all.
  h7: in the tail block the original's `end` takes r0 over r14 (c's register, tick 0), so r0 still had tick 0 there:
  no chain before the tail was renamed into r0, where ours renames two (entry block and the `!title` arm). The
  tail inside the `!title` arm with the title arm jumping to it (`tail:` label) is 89, inside the title arm 182.
  h9: the replay reproduces all 61 of the draft's picks; its tail and `a == 5` chains differ because the original
  crossjumped the `*end` store before regrename (flow2), so `mov.l r1,@r0` at 0x8209414 is a block of its own whose
  r1/r0 are never renamed. That needs `end` in r0 and the sum in r1 before regrename in both arms; ours has `end`
  in r3 in both and the sum in r1 (tail) and r2 (`a == 5`). Nine `a == 5` tail spellings (an `e - c` local, the sum
  in a local, `e -= c`, an `end` copy, r1/r0-pinned sum or `end`) and every `volatile` combination of `e`,
  `start` and `end` (44-188) don't crossjump.
  h10, 2: both arms end in `{ register unsigned int s __asm__("r1") = ...; register unsigned int *p __asm__("r0")
  = end; ...; __asm__("" : "+r" (s)); *p = s; }`, so flow2 crossjumps the store with r1/r0 in both (without the asm
  combine replaces `s` by its pseudo, r2; 25), and the `a == 5` arm's `e - c` in an asm-held r2 local (the
  original's r2 there, which regrename then leaves alone) matches that whole arm (8). In the main tail reload
  copies the `r15 + 64` base out of r0 for the r0 `end` load and that invisible copy chain takes r14 first, so the
  `e` reload is held in an asm-held r14 local (the tail is then the original's). That leaves r2's tick old, and
  the `a == 5` head is pinned to the original's registers instead: `start` r7 and `qa + c` r3 asm-held, `get()`
  written through the vtable with its `this` in an r4 local and the vptr in an r5 local (no asm, so regrename
  moves it to r6 as the original's chain did), `media()` through an asm-held r4 vptr. Left: sched2 issues the
  `qa + c` store before `add r15,r9`, where the original has them the other way round: the `"+r" (sp), "+r" (v)`
  asm takes an issue slot in the cycle where the original issues the `add` with the `gl_media_b` literal load.
  Every placement of the two asms around `v = qa; v += c` (16) and asms after the store are 2-180.
  h11 (`-fsched-verbose=6`): the asm has no reservation but uses one of the cycle's two issue slots, so the add
  slips into the store's cycle, where the store wins on priority. Without any asm on that block and with the
  `get()` `this` (r4) and vptr (r5) locals set before `*start = qa + c` (the call after it), sched2 gives the
  original's order (4: `out/wip/unpark-iom-h11/vplay_o2.cc`), but regrename then gives `start` r5 and the sum r7
  (original r7/r3). The replay shows why: r5 was last ticked (22) in the title arm, before that arm's r7 (26) and
  r3 (27), so the original had r5 busy over the store or renamed a chain into r5 after tick 27 that the final code
  doesn't show. Hard-register `start`/sum locals without asm (4), one asm on either (3-5), output asms after the
  store (deleted, 7), input-only asms (14-180), a function-pointer local loaded before the store (36-37) and a
  `start` copy between the vptr and slot loads (36-37) don't get it.
  hp2 (`out/wip/unpark-hp2/`, `inj.py` replays with a tick injected per block and register): on the 4 draft an r2 tick
  at the start of the `a == 5` block (or of the main tail) gives every one of that block's picks (start r7, sum r3,
  the `get()` result copy r5, which cprop deletes, vptr r6), so the original renamed some chain into r2 between the
  title arm and the `start` store. The `e - c` chain (processed first in that block, `add r2,r1` is its last use)
  fits, but only if it is not r2 before regrename, and local-alloc always gives its pseudo r2 (r1 holds the sum);
  an `r3`-`r7` register local for it is folded back by cse (21-43), a dummy holding r2 also blocks the rename
  (23-74). The main tail's `e` reload as an asm-laundered plain local (`vplay_m7.cc`) makes its `e -= c` chain
  take r2 and the `a == 5` block matches, but the main tail's own picks then shift (8); 168 main-tail spellings
  (pins, orders, `ee` forms) give 4-50. Taking `start` through `&start` or a laundered copy is 100-173. hp6: h11's asm-free `a == 5` arm (`vplay_o2.cc`) with the main tail as `{ unsigned int s = *start; unsigned int ee = e; register unsigned int *p __asm__("r0") = end; register unsigned int s1 __asm__("r1") = s + ee; __asm__("" : "+r" (s1)); *p = s1; }` (the `e` reload a plain local, read before `end`) gives every `a == 5` pick and its schedule and the tail's r14 reload (8, `out/wip/unpark-hp6/vplay_hp6.cc`). Left: reload copies the `r15 + 64` base out of r0 for the r0 `end` load, and that copy chain takes r12, so the base gets r8 and `e` r2 (original r12/r8). The replay gives every pick when that copy chain takes r2 instead, which needs r8 and r12 busy over it; with the copy dropped the tail fits but the `a == 5` head loses its r2 tick. The 32 pin and order combinations of that tail are 8-41; without the r0 pin the `end` store no longer crossjumps (28).
  hp10 (`-fsched-verbose=6`): the `sp`/`v` asm issues first in cycle 4, the cycle the original fills with the
  `gl_media_b` literal and `add r15,r9`; cycles 0-4 hold the original's ten insns, so any asm before the store needs
  an eleventh slot. A `"r" (gl_media_b)` input moves the asm to cycle 5 and the add ahead of the store, but the
  store then waits for cycle 6 and the `gl_len_c` literal takes cycle 5 (5); a volatile asm after the store is a
  barrier that keeps the `get()` vtable loads behind it (11). `-fno-function-cse` changes nothing.
  hp23: twelve splits of the `sp`/`v` pins and their asms around `qa`, `+ c` and the store (one asm per pin, asm on `qa` before the add, pins without asm) are 3-15; the store always issues ahead of `add r15,r9`.
  hp29: every single `-f` flag stays 2; a `"r" (gl_media_b)`, `"r" (gl_len_c)` or both input on the `sp`/`v` asm 5-24; `const` on any of `d`, `a`, `b`, `c` stays 2 (on `start` 179), also on `vplay_o2.cc` (4) and `vplay_hp6.cc` (8); a virtual base on `gl_Rec` 2.
  SjLj ctors and seven large functions are left in asm.
- `nv_vobu_pack_read.cc` (`FUN_08209dc0`, pack reader over a `pr_bits` stream, SjLj): every arm stores `type`
  before `sub`, the 0x1c0/0x1d0 tests are two branches (`goto` into the second arm), `q` is `pr_req *const`, and
  `return 0` comes after the `try`/`catch`. Inside the `try` g++ expands the cleanup before the result move and the
  `return 0` block crossjumps into the pack-failure exit.
- Parked **Hard-parked.** Rounds h2, h4, h10. `park/nv_vobu_scan.cc` (`FUN_0820b280`, sector scan feeding the 0x1e0/0x1bd packs to the decoder, SjLj):
  229 of 784 halfwords, 32 short, with `return 0` after the `try`/`catch` (as in `nv_vobu_pack_read.cc`). Layout,
  frame and slots match up to the pack dispatch; the rest is register renames and the `0x1b9` exit, where the
  original stores the bits dtor before loading `ret` into r0 and crossjumps that tail with the `return 0` one. A real base class for the player at +4 (not a member) gives virtual calls;
  `goto` out of the bits scope, ternaries and the `-f` sweep don't move the exit. `off = i * 0x800` is 243 (16
  short); returning 0 first on `0x1b9` keeps the original's return-`ret` registers (r7/r0) but moves the catch
  block; a register-asm zero on the in-loop `return 0` is 221 at the same size.
- Parked **Hard-parked.** Rounds h2, h4, h8, hp12, hp18. `park/nv_vplay_feed.cc` (`FUN_08209760`, the video player's command loop: queue get under the 0x58
  mutex, then a five-way switch on the item type feeding the decoder slots 20 and 29-35): 454 of 816 halfwords and
  32 short. Block layout and the jump table match up to case 4; the original keeps `this+4` in one register
  across the cases into the shared error block, copies each `dev()` result (`mov r0,r7; mov r7,r4`) before the
  vtable load, and keeps a separate `f380 = 0` block (`clrt; movt`). `-fno-crossjumping` gives 364; inline
  `dev()`/`dec()` wrappers, the case 4 arm order and the `f380` forms don't move it.
  hp12 (ld.py 307/122 to 278/101): the generic sweep added `"+r"` launders after `busy = 1` (case 0) and the `seek`
  result, `prev = it` before `busy = 1` and an expected-true range test in case 4. The `clrt; movt` zero for `f380`
  is a T-bit store whose compare cse folds on the in-range path; `f380 = a || b`, `?:`, an `if`/`else` with `= pos >
  last`, `!(..&&..)`, a `bool` field and a local (`o = 0; if (..) o = 1;`) all give `mov #0`. galloc: `this + 4` is
  one gcse pseudo set in nine blocks (r10, crossing 37 calls) where the original's is r11.
  hp18: `clrt` only comes from cse folding a T-setting compare to a known constant, so the `0` arm computes a
  comparison cse can decide on that path but that is not the jump's own (an identical one reuses T: `if (..) f380 =
  1; else f380 = pos > last;` is 100 with a bare `movt`). Not it: `pos < 0` (a `shld #-31`), `last < pos`,
  `!(pos <= last)`, `!in`/`out != 0` over an `&&`/`||` value, `bool` locals, `__builtin_expect` on either half (100-164).
  The flag sweep moves nothing.

## Decoder context and video config (0x8202000 on)

- The dump filters the nop delay slot after `jsr`, so a `mov` right after a call runs after it returns. Jump-table
  switches whose cases return 0 matched only with the real cases first. A call written as one nested expression
  merges its stack push into the prologue.
- `nv_dec_ctx_alt.cc` (0x8203600) assigns `v` in every arm (`v = *a = alt1(p)`, `v = alt2(p)` without a store,
  `else v = *a;`), so the two `alt1` arms crossjump.
- `nv_dec_ctx_seek.cc` (0x82037c0) builds `&cells` per block from a hard-register constant (`register int k
  __asm__("r1") = 0x8760;`, C-BYTE-MATCH.md), so reload copies `this` instead of tying the sum to the constant; the
  head is `nv_navctx_time_seek.cc`'s inline `set_attr2`, the returns `if (cp->empty()) return a; ... return a + t;`
  through r0 set before each branch. SjLj and large functions are left in asm.
- `nv_dec_ctx_vts_load.cc` (0x8204060) loads the VTS IFO the IFO-loader way (`nv_navctx_load.cc`), with the name
  built as a temporary inside the `open` call's arguments; there the name's `str()` is not `throw()`.

## Navigation context and segments (0x81fe020 on)

- Write virtual calls inside the argument list (puts the push `add #-4,r15` first), `__builtin_expect` on error
  returns, and `if (x == 0) return false; return true;` for `movt`/`xor #1` (`!= 0` gives `negc`). `NvHmsf` members bind
  with `.set` to the `nv_hmsf_time.cc` functions.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_seg_load.cc` (`FUN_081fe3e0`, segment load: `malloc` outside the `try` by an asm name so
  it gets the `-1` call-site store, the entry getter `throw()`, the file's `void seek(long long)`; the original
  keeps a second copy of `&seg` in its own slot (B+32) for the clear and the `malloc` store, which a local, an
  inline `clear()` or `seg.` accesses don't give). 22 SjLj
  functions are left in asm.
- The IFO/BUP loaders 0x81fee40..0x81ffb20 load a file named by `FUN_0825ac00`/`FUN_0825acc0` (28-byte name object,
  `str()` is `FUN_0825ad80`) in `try`/`catch (int e) { ret = e; }`; `nv_navctx_sappt_load.cc` (0x81ff9c0) retries
  `CSappt::load(name, i)` eight times. `nv_navctx_load.cc` and `nv_navctx_vmg_load.cc` need `str()` and `retry`
  `throw()`, `const char *s = name.str();` ahead of the load and a `return ret` in each arm of the `retry` test.
  **Hard-parked.** Rounds b28, b33, b34, b38, b40, hp3, hp11, hp19, hp22, hp27. hp22: hp18's flag sweep over the draft and its asm-free form moves nothing; a virtual base on any `ns_*` struct is 74-246. hp19: rnreg runs before bbro, so the BUP arm is renamed in source order, before the `cur = n` tail; moving it after the tail (`if (retry(ret)) goto bup;`, the tail duplicated in both arms, `if (!retry(ret)) {...} else {...}`) is 71-147 per copy over the whole span (the draft 32, 21 scored to the last `.bodies` range). hp11: both functions appended to `nv_navctx_load.cc` (their neighbours `load_amgi`/`load_vmgi`, which stay matched) score the same as alone, with and without the draft's asm lines; the `load_amgi` shape with the `n` test is 169. Parked: `park/nv_navctx_ifo_load.cc` (0x81ff2c0, 0x81ff520, the name built inside the `try`): only the BUP arm's
  registers differ (frame base in r2 where the original renames it to r9 and hoists it over `__cxa_begin_catch`);
  `ret = 0` placement, temporaries, `const`/`unsigned` `n`, `__builtin_expect` and the return structure do not move
  it; b28: `n` copied to a local, `if (!retry(ret))` first, a nested `n != cur` body, `s` outside the `try`, the
  directory or `regs()` in a local, `load(name.str())` in place and a `self` pointer are 32-176. b38: the matched
  `load_amgi`/`load_vmg` bodies verbatim (name outside the `try`, `ret = 0` after `str()`) are 282, with the name
  built in the `try` 116-118. hp3: the 21 per copy are all regrename picks in the BUP arm and its landing pad
  (ours r10, r5, r9, r6, r8, r13, r11, r12, r6 against r6, r9, r6, r5, r11, r8, r12, r13, r5), not a shifted
  cycle, so a different set of chains is live there; not worked further.
  hp27: strict aliasing is the same 32/32; an `NvVB` member in a pad of `ns_ctx` 74 in sum, of the name structs 246; without its asm 32/32.

## Decoder media interface and queues (0x81f8940 on)

- The asm splits at `FUN_081fb582`..`6a4` are 2 bytes late; the functions start on 0x20 boundaries. The media
  interface needs real multiple inheritance; queue get/put need `*v = q->buf[q->rd]; q->rd++;` as two statements;
  ctors bind with `.set _ZN..C1Ev` because asm labels on ctors are ignored. Seek is `throw(int)` with
  `.set _ZTIi, d_082a9f28`; fp_lsda shows the typeinfo word as 0 since it is a relocation.
- The queue template's C1/D1 run (0x81fbaa0..0x81fc960) is in `nv_dec_queue_ctor.cc`: explicit `_dq_root`/`_dq_kill`
  instantiations in firmware order, `-linkonce=` keeping only the queue members. Other SjLj functions are left in asm.
- `nv_timer_owner_dtor.cc` has the inline virtual D0/D1 (D0 first, two cobjects lines) of a class with a timer at
  0x88 and a mutex at 0xb8 (vtable 0x82bb674): that class is `CGprm`. `nv_state_dtor.cc` is the implicit D0/D1 of
  `CState` (0x81fd360/0x81fd520), which holds a `CSprm` at 0x8c and the `CGprm` at 0x104. It matched only with the
  real `CSprm` hierarchy from `nv_sprm_regs.cc` (`sr_base` and `sr_owner` with its `const` owner, implicit
  destructors, the `sr_owner` base of `CState` too) and the vtable referenced, not constructed; hand-written
  stand-in classes with inline destructors kept the member's `this` in a register. Its C2/C1
  (`nv_timer_outer_ctor.cc`) show that the common base holds a `const int` at +4 set by a mem-initializer.
- The DVD navigator `CMain` (RTTI names: `IMain`, `CNvThread`, `CNvParseFile::ICallback` bases; members `CControl`
  0x110, `CData` 0x1f4, `CPres` 0x16140, `CState` 0x16538, `CUop` 0x167a0) has its C2/C1 at 0x81f81a0/0x81f8940
  (`nv_navmain_ctor.cc`) and D2/D1/D0 at 0x81f90e0/0x81f9a40/0x81fa3a0. `CUop`'s virtual base gives `CMain` alias
  set 0, which keeps `this->` stores ordered against spill-slot loads; the first parameter is `void *const` so its
  slot loads are unchanging and move above them. Its D2/D1/D0 (`nv_navmain_dtor.cc`) needed only
  `IFile::Close` returning `int` (the handle copied to r0 for `cmp/eq #-1` ahead of the call).

## H.264 deblocking and SPU render (0x81e8520 on)

- The loop filters share one `clip3(0, 255, x)` helper; a separate ternary does not match. Spill slots follow
  declaration order. `d_082b5314` is `extern const` in the deblock `Run` but not in the decode post (load placement).
  The asm split at 0x81e8d64 is wrong; the hidden function starts at 0x81e8d60.
- `nv_h264_dblk_filter_mb.cc` (0x81ecee0, the six edge passes of one macroblock): the flag pointer `f` declared
  first gives the slot at sp12 and the frame; the flags read as a byte `b & 1` / `b & 2`; `stride * (i * 4 - 4)`
  operand order. With `-fno-rerun-loop-opt` the loop iteration counts are not predicted and `j` outranks `d`.
- Parked in `park/`: **Hard-parked.** Rounds m3, m5, m6, m8, m9. `nv_spu_pes_header.cc` (0x81f00e0, 138 of 192 halfwords, the flag test as `switch (flags & 0xc0)` on a `char`: size, flow and the 18-entry `braf` table match with
  the switch written as `case 0, 1, 2, 3, 17` (all but 1 empty), the pos increments as `data[pos++]`, `== 0` bit
  tests and `f = flags & 0xc0` in its own local. Left: the original keeps `data` in r7 and `&pos` in r3, ANDs the
  flag byte with `0xc0` from a register (pool order `0xb2, 0xc0, 0x80`) and adds the `+= 3` to the third pos value;
  ours folds it into the first (`p + 5`) and uses `and #192,r0`; `char`/`int` flag and byte types, `+=` instead of
  `|=` and one-expression forms don't help). The large deblock functions and the RLE decoder are left in asm.
- `nv_spu_render_open.cc` (0x81ef460): parameters typed so the stack loads issue before the `b`/`a` stores, the
  free loop and `state = 5; return r;` inside the alloc loop's failure test, and the loop as `for (;;) { ...; i++;
  register int k __asm__ ("r5") = 7; if (i > k) break; }`: the `7` chain starts in r5, so regrename has to move it
  to r6 and leaves r5 for the failure block's `5`.
- `nv_spu_render_reset.cc` (0x81ef560 and 0x81ef660): `long` cur `x4`/`x8`/`pts` for the pool order, the `cur`
  stores before `x24 = 1`, and the mode setter's `if (!mode) fini(r); else { ... }` with the `fini` arm first.
- `nv_spu_render_info.cc` (0x81ef8e0): `r + 0x344dc` is a pointer whose `+0x3d8` is the hold flag (the
  `r + 0x343fc` stack slot is only the address anchor); both entry loops share one function-scope `k`, `busy` and the
  state's `on` are `long` (so the lock call and the flags load schedule ahead of the stores), `on == st->on`, and
  `-fforce-addr`.
- `nv_h264_dblk_mv_left.cc` and `nv_h264_dblk_mv_top.cc` (0x81eaae0, 0x81eae40, the motion-vector edge tests): the
  refs and mvs as scalars (the 44-byte frame), `d->sub.mbs[m]` indexed each time, the neighbour's sub-block lookup
  as its own inline helper that computes the shifted index inside the array index, `map[y][(xl = x - 1) & 3]`, and
  reuses `xl` for `xl * 4 != bx[p]` (a parameter computes it before the `mbs[b]` multiply), and the zeros as chains
  after `rb0 = rb1 = ra0 = ra1 = -1;`.
- Parked **Hard-parked.** Rounds h2, h4, h8, hp27. `park/nv_h264_dblk_frame.cc` (0x81e9140, the per-picture deblock driver called from
  `nv_h264_dblk_cmd.cc`): a first draft, 693 halfwords differ and ours ends at 0x81e9720 against 0x81e9780. With
  `sub.sw` set it filters in software (plane pointers in a stack array, each written twice: `p[1] = stride * h16`
  then `p[1] += p[0]`, chroma height `(mbh << 4) >> 1`; bottom fields start one line down; MBAFF filters pairs and
  tests the 0x20 field flag of the luma strengths); otherwise it hands the strengths to the queue at `sub.q`
  (vtable 10 begin, 11 get buffer, 13 put a 60-byte job at sp0, 14 end), 136 bytes per macroblock (72 luma + 64
  chroma) or 200 per MBAFF pair (96 + 104, the row count rounded down to even above 2). The original frame is 132
  bytes with every loop bound and pointer in a fixed slot (job sp0-56, get outputs sp60-68, `pic` sp72, row step
  sp76, bytes per row sp80/84, planes sp88-96, pair row sp100, MBAFF strength pointers sp104/108, row sp112,
  strength pointers sp116/120, row ends sp124/128); ours is 128 and keeps more in registers.
  hp27: strict aliasing is 664 (from 667); a virtual base on `df_dblk`, strict or not, changes nothing.
- Parked **Hard-parked.** Rounds h2, h4, h8. `park/nv_h264_dblk_bs.cc` (0x81e9ca0, boundary strengths and alpha/beta/tc0 of one macroblock): flow and
  constants are right, 1872 halfwords against 1824 and a 112-byte frame against 108 (1762 differ; with registers
  masked 1276 of 1838 instructions line up, against 895 before). The original keeps `d` in r13 and `d + 0xb8` (the
  left-edge flags) in r14 and spills `mb` sp32, `lh` sp36, `&d->sub` sp40, `field` sp44, `left` sp48, `top` sp52,
  `aoff` sp56, `boff` sp60, `mvlim` sp64, `slice` sp68, `slice >= 0` sp72, the `ia` clip result sp88 and the
  `d + 124` anchor for the flag word sp100. What placed it: `d` and `lv` pinned to r13/r14 with an `"+r"` asm on
  `d` (unpinned, global allocation keeps `mb` in r14 and spills `d`), all `d->sub.` accesses through `s`, assigned
  after the two memsets. Left: ours slots `mvlim`/`slice` before `aoff`/`boff` (declaration orders don't move
  it), keeps the clip results in registers where the original spills `ia`, and the memset address takes r11 (r10).
  `-fno-gcse` and `-fno-loop-optimize` lower the size but break the loop hoisting; the clip as an if-chain folds
  to the same code as the ternary. Swap and flip sweeps: `nv_h264_dblk_bs.cc` 1762 to 1744.
- Parked **Hard-parked.** Rounds h2, h4, h8, hp17. `park/nv_spu_render_rle.cc` (0x81f0260, 2-bit SPU RLE decoder into the interlaced bitmap): 298 of 432
  halfwords, flow, frame and slot order match (`pos` is `int`, the rest of the counters `unsigned short`). Left: the
  original gives the colour `c` r11 and keeps the byte index `o` in r7 with a caller-save around the `memset`; ours
  gives `o` r14 and spills `c`, which shifts every register after. Ruled out: `c` as `int`/`unsigned char`,
  declaration order and placement, statement order in the code split, `&&` operand order, a `run >> 2` local.
  Swap and flip sweeps: `nv_spu_render_rle.cc` 262 to 258. hp17: the original holds `n` in r14 and `x` in r10
  from the entry (ours r11/r14); without the `bits` launder and the expect it is 295 (253 with them). Swap and
  move sweeps from there (declarations `x`, `w`, `row` moved down) reach 239, the draft now; the launder or the
  expect on top of it are 243-282.
- Parked **Hard-parked.** Rounds h2, h4, h8. `park/nv_h264_dblk_filter_mbaff.cc` (0x81ed680, the MBAFF twin of `nv_h264_dblk_filter_mb.cc`): six
  sections like 0x81ecee0, each with a mixed-edge part first (left edge: `e[(k & mask) == 0]` per row with
  alpha/beta from two 4-entry `int` arrays at sp0/sp16, swapped for chroma; top edge: `n` over both fields with
  doubled stride). The edge structs are 48 bytes (luma, `e[5]` plus `a1`/`b1`) and 52 bytes (chroma, `f[3][4]` and
  20-byte planes); the flag word is an `unsigned short` bitfield (mask bits 2-3, top 0x10, field 0x20, on bits 6-7).
  The start edge is its own variable in r3 (`int e = 1;` at the top, `e = 2` after a mixed part, `for (i = e; ...)`).
  Flow and layout match; the allocation does not. The original keeps k, off, m, i, beta, alpha in r8-r13 and spills
  d, y, u, v, n, j, stride, half (slots sp32-sp60 in that order); stock flags keep d and j in registers and spill
  i, because GCSE merges all `ge_luma_h` address loads into one pseudo. With `-fno-gcse` d is spilled and the top
  slots match, but j still outranks i and the frame is 184 bytes, not 232 (2227 of 2464 halfwords). Ruled out:
  per-section `i`/alpha/beta, `register`, `*const` parameters, the type of alpha/beta/stride, `-fno-function-cse`,
  `-fno-rerun-loop-opt`, `-fno-loop-optimize`, `-fno-caller-saves`, the cse flags.
  Pinning k, off, m, i, beta, alpha to r8-r13 (the original's registers) grows the frame to 252 and adds
  spill slots before `stride`: the spill set then differs, not just the ranking.
- 0x81eb1a0 (7488 bytes) is the MBAFF twin of the parked 0x81e9ca0: it clears the 96-byte luma and 104-byte chroma
  edge structs at d+316 and d+412 and calls the motion-vector edge tests (0x81eae40 and others). Left in asm.

## Net file and directory packets (0x8276560 on)

- `CNvNetFile*` (magic `NVFS`) and `CNvNetDirectory*` (magic `NETD`) packets: `INvNetFilePacket`/`INvNetDirectoryPacket`
  with slots `Serialize`, `Deserialize`, `GetType`, D1, D0 and a `CNvBinarySerializer` member last, whose put/get
  calls are direct (`__asm__` names). The objects keep the vtables in asm with a dummy `key()` declared first in
  each class: a derived class's new virtuals go after the inherited slots, so the layout stays.
- `nv_netfile_cmd.cc` covers 0x8283c20..0x8284ec0, `nv_netfile_cmd_dtor.cc` its linkonce tail (Close, Flush and
  `INvNetFilePacket` D1/D0). `CNvNetFileOpenCommand`'s out-of-line D2/D1/D0 (0x82835e0..0x8283a60) are
  `nv_netfile_open_dtor.cc`; its C2/C1 (0x8283320..0x82835e0) are left in asm.
- `nv_netfile_open_ctor.cc` (`CNvNetFileOpenCommand` C2/C1, 0x8283320) matched once its serializer member is
  `CNvBinarySerializer : public virtual INvSerializer` (vptr `_ZTV19CNvBinarySerializer + 20`).
- Netdir `.text` in C: 0x8276560..0x82797a0. Packets with vectors use the real
  `std::vector`/`std::basic_string<unsigned short>` (`nv_netdir_shared_folder.cc`, `nv_netdir_find_first.cc`): the
  out-of-line `_M_fill_insert`/`erase` (and `_Rep::_M_destroy`, `throw()`) are declared explicit specializations
  bound by `.set`, so no template code or LSDA is emitted. `INvBuffer` derives from an empty virtual base, which
  gives its vptr loads alias set 0: a `b` kept in a frame slot is stored ahead of `b->Data()`'s vptr load only then.
  The deserializers declare `off` right after `p` (frame slot order) and the result word sits in an anonymous union.
  `CNvNetDirectoryFindEntry`'s temporary in `resize()` destroys its string out of line (the -O0 linkonce copy at
  0x8062e24); a declared `~basic_string()` specialization gives the call.
- `nv_netdir_enum_dir.cc` (EnumDirectory request/response, 0x8276aa0..0x8277b40): the offsets are one running
  `off += 4` per field (CSE folds them into `(n + K) + p`), with the path length read before `PutUString` and
  added after it; `INvNetDirectoryPacket` needs an empty virtual base so the field stores keep their place.
- `mp4_od_update.c` and `mp4_od_default_desc.cc` (0x8270820..0x8270ec0) are libisomediafile's `ODUpdateCommand.c`
  and a second `DefaultDescriptor.c` copy (the upstream source is MPEGGroup/isobmff).

## IFO tables, media directory and the 12-byte string-pair vector (0x82901a0 on)

- `CVts_Atrt`, `CVmgi_Mat`, `CSappti`, `CAtsi_Mat` and `CAmgi_Mat` (0x82901a0..0x8291420) are in C, one object each
  like the other IFO tables. `sr_stream` slot 9 reads bits (`read(n)`), slot 13 skips bits; a `throw` of a status
  needs `int err;` declared first for the frame slot order. `FUN_08291420` (a `switch` over string tables) is
  referenced nowhere. `nv_enum_drives.cc` is `CNvSpecialFolders::EnumDrives` (0x8292340, NvSpy has another version),
  which fills a `std::vector<NvDrive>` (`int` and two `CNvUnicode`); its `_M_insert_aux` (0x8293aa0) and
  `__uninitialized_copy_aux` (0x8294b00) are `isv_ent_*.cc`. The inliner's budget runs out inside it, so
  `__gthread_mutex_lock`/`unlock` and `~allocator` stay calls. Its `not; cmp/pz` test with the success path falling
  through is `int ok = NV_SUCCEEDED(r); if (__builtin_expect(ok, 1))`; `NV_FAILED`-style early returns grow the code.
- `nv_media_dir.cc` (`CNvSpecialFolders::GetApplicationDataFolder`, resolves `./media` symlinks and builds the
  vendor path): stock flags CSE the `lstat` result's zero into `link[n] = 0`, which takes a call-saved register;
  `-fno-cse-follow-jumps` fixes that. The `readlink`/`strcpy` addresses swap r10/r11 under every source order,
  function-pointer local and asm use (priority ties with `lstat`'s r12 follow); calling `readlink` through a
  `register ... __asm__("r10")` pointer declared in the loop gives the original's allocation.
