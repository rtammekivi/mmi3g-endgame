/*
 * H.264 decoded picture buffer and reference marking
 *
 * Copyright (C) 2015 The Android Open Source Project
 * Originally developed and contributed by Ittiam Systems Pvt. Ltd, Bangalore
 *
 * Follows ih264d_dpb_mgr.c of libavc (https://github.com/ittiam-systems/libavc), changed for the DM642 image.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at:
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * The license is in the file LICENSE next to this one.
 */

#include "h264_dpb.h"
#include "h264_error.h"
#ifndef H264_MAIN
#include "h264_conceal.h"
#else
#include "h264_slice.h"
#endif

#ifdef H264_MAIN
typedef struct {
    int (*table)[4];
} PocTable;

int h264mp_delete_gap_frm_sliding(DpbManager *manager, int frame_num)
{
    signed char gap, i, j, min;
    int *starts, *ends, gap_frame_num;
    int max_frame_num;
    unsigned char deleted;
    int start, end;
    H264Decoder *decoder = (H264Decoder *)(int)manager->decoder;
    int frame;
    PocTable *map;
    int frame_min;

    map = (PocTable *)&decoder->poc_buf_id_map;
    deleted = 1;
    if (0 == manager->num_gaps)
        return deleted;
    starts = manager->gaps_start;
    ends = manager->gaps_end;
    gap_frame_num = INVALID_FRAME_NUM;
    gap = -1;
    max_frame_num = manager->max_frame_num;
    if (frame_num != INVALID_FRAME_NUM) {
        int off = 0;

        gap_frame_num = frame_num;
        for (i = 0; i < MAX_GAPS; i++, off += 4) {
            start = starts[i];
            if (start != INVALID_FRAME_NUM) {
                end = *(int *)((char *)ends + off);
                if (end < max_frame_num) {
                    if (start <= gap_frame_num) {
                        gap_frame_num = start;
                        gap = i;
                    }
                } else if ((start <= gap_frame_num && gap_frame_num <= max_frame_num) ||
                           (start >= gap_frame_num && gap_frame_num + max_frame_num >= end)) {
                    gap_frame_num = start;
                    gap = i;
                }
            }
        }
    } else {
        gap_frame_num = starts[0];
        gap = 0;
        for (i = 1; i < MAX_GAPS; i++) {
            if (starts[i] != INVALID_FRAME_NUM) {
                if (starts[i] < gap_frame_num) {
                    gap_frame_num = starts[i];
                    gap = i;
                }
            }
        }
        if (gap_frame_num == INVALID_FRAME_NUM)
            h264mp_error(ERROR_DPB_MANAGER, decoder);
    }
    if (gap != -1) {
        start = starts[gap];
        if (start < 0)
            start += max_frame_num;
        end = ends[gap];
        if (end < 0)
            end += max_frame_num;
        frame_min = INVALID_FRAME_NUM;
        min = MAX_BUFFER_IDS;
        for (j = 0; j < MAX_BUFFER_IDS; j++) {
            frame = map->table[j][2];
            if (start <= frame && end >= frame) {
                if (frame < frame_min) {
                    min = j;
                    frame_min = frame;
                }
            }
        }
        if (min != MAX_BUFFER_IDS) {
            map->table[min][0] = -1;
            map->table[min][1] = 0x7fffffff;
            map->table[min][2] = GAP_FRAME_NUM;
            manager->gaps_deleted++;
            manager->gaps_per_seq[gap]--;
            manager->num_gaps--;
            deleted = 0;
            if (manager->gaps_per_seq[gap] == 0) {
                manager->gaps_start[gap] = INVALID_FRAME_NUM;
                manager->gaps_end[gap] = 0;
            }
        }
    }
    return deleted;
}
#else
int H264(delete_gap_frm_sliding)(DpbManager *manager, int frame_num)
{
    signed char gap, i, j, min;
    int *starts, *ends, gap_frame_num;
    int start, end;
    int max_frame_num;
    int frame, frame_min;
    unsigned char deleted;
    H264Decoder *decoder;

    decoder = manager->decoder;
    deleted = 1;
    if (0 == manager->num_gaps)
        return 1;
    starts = manager->gaps_start;
    ends = manager->gaps_end;
    gap_frame_num = INVALID_FRAME_NUM;
    max_frame_num = manager->max_frame_num;
    gap = -1;
    if (frame_num != INVALID_FRAME_NUM) {
        gap_frame_num = frame_num;
        for (i = 0; i < MAX_GAPS; i++) {
            start = starts[i];
            if (start != INVALID_FRAME_NUM) {
                end = ends[i];
                if (end < max_frame_num) {
                    if (start <= gap_frame_num) {
                        gap_frame_num = start;
                        gap = i;
                    }
                } else if ((start <= gap_frame_num && gap_frame_num <= max_frame_num) ||
                           (start >= gap_frame_num && gap_frame_num + max_frame_num >= end)) {
                    gap_frame_num = start;
                    gap = i;
                }
            }
        }
    } else {
        gap_frame_num = starts[0];
        gap = 0;
        for (i = 1; i < MAX_GAPS; i++) {
            if (starts[i] != INVALID_FRAME_NUM) {
                if (starts[i] < gap_frame_num) {
                    gap_frame_num = starts[i];
                    gap = i;
                }
            }
        }
        if (gap_frame_num == INVALID_FRAME_NUM)
            H264(error)(ERROR_DPB_MANAGER, decoder);
    }
    if (gap != -1) {
        start = starts[gap];
        if (start < 0)
            start += max_frame_num;
        end = ends[gap];
        if (end < 0)
            end += max_frame_num;
        frame_min = INVALID_FRAME_NUM;
        min = MAX_BUFFER_IDS;
        for (j = 0; j < MAX_BUFFER_IDS; j++) {
            frame = decoder->poc_buf_id_map[j][2];
            if (start <= frame && end >= frame) {
                if (frame < frame_min) {
                    min = j;
                    frame_min = frame;
                }
            }
        }
        if (min != MAX_BUFFER_IDS) {
            decoder->poc_buf_id_map[min][0] = -1;
            decoder->poc_buf_id_map[min][1] = 0x7fffffff;
            decoder->poc_buf_id_map[min][2] = GAP_FRAME_NUM;
            manager->gaps_deleted++;
            manager->gaps_per_seq[gap]--;
            manager->num_gaps--;
            deleted = 0;
            if (manager->gaps_per_seq[gap] == 0) {
                manager->gaps_start[gap] = INVALID_FRAME_NUM;
                manager->gaps_end[gap] = 0;
            }
        }
    }
    return deleted;
}
#endif

void H264(sliding_window)(DpbManager *manager, BufferPool *pool, unsigned frame_num, unsigned char num_ref_frames)
{
    DpbInfo *node;
    int i;
    BufferStatus status;
    unsigned char num_gaps = manager->num_gaps;
    int release = 1;

    if (manager->num_st_ref_bufs + manager->num_lt_ref_bufs + num_gaps == num_ref_frames) {
        unsigned char expired = 1;

        if (!manager->num_st_ref_bufs && !num_gaps)
            H264(error)(ERROR_DPB_MANAGER, manager->decoder);
        node = manager->st_head;
        if (manager->num_st_ref_bufs > 1) {
            if (node->frame_num == (int)frame_num)
                expired = 0;
            for (i = 1; i < manager->num_st_ref_bufs - 1; i++) {
                if (node == NULL)
                    H264(error)(ERROR_DPB_MANAGER, manager->decoder);
                if (node->frame_num == (int)frame_num)
                    expired = 0;
                node = node->prev_short;
            }
            if (node->prev_short->prev_short != NULL)
                H264(error)(ERROR_DPB_MANAGER, manager->decoder);
            if (expired) {
                if (num_gaps)
                    release = H264(delete_gap_frm_sliding)(manager, node->prev_short->frame_num);
                if (release) {
                    manager->num_st_ref_bufs--;
                    node->prev_short->used_as_ref = UNUSED_FOR_REF;
                    node->prev_short->top.reference_info = UNUSED_FOR_REF;
                    node->prev_short->bottom.reference_info = UNUSED_FOR_REF;
                    pool->state->params->in->buf_id = node->prev_short->buf_id;
                    pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
                    node->prev_short->picture = NULL;
                    node->prev_short = NULL;
                }
            }
        } else {
            if (manager->num_st_ref_bufs) {
                release = H264(delete_gap_frm_sliding)(manager, node->frame_num);
                if (node->frame_num != (int)frame_num && release) {
                    manager->num_st_ref_bufs--;
                    node->used_as_ref = UNUSED_FOR_REF;
                    node->top.reference_info = UNUSED_FOR_REF;
                    node->bottom.reference_info = UNUSED_FOR_REF;
                    pool->state->params->in->buf_id = node->buf_id;
                    pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
                    node->picture = NULL;
                }
            } else {
                release = H264(delete_gap_frm_sliding)(manager, INVALID_FRAME_NUM);
                if (release)
                    H264(error)(ERROR_DPB_MANAGER, manager->decoder);
            }
        }
    }
}

void H264(do_mmco_for_gaps)(DpbManager *manager, BufferPool *pool, unsigned char num_ref_frames)
{
    DpbInfo *node;
    unsigned char num_gaps;
    unsigned char st_ref_bufs, lt_ref_bufs, release;
    signed char i;
    int frame_gaps = 1;
    BufferStatus status;

    st_ref_bufs = manager->num_st_ref_bufs;
    lt_ref_bufs = manager->num_lt_ref_bufs;
    while (1) {
        num_gaps = manager->num_gaps;
        if (st_ref_bufs + lt_ref_bufs + num_gaps + frame_gaps > num_ref_frames) {
            if (0 == st_ref_bufs + num_gaps) {
                frame_gaps = 0;
                manager->num_gaps = num_ref_frames - lt_ref_bufs;
            } else {
                release = 1;
                node = manager->st_head;
                if (st_ref_bufs > 1) {
                    for (i = 1; i < st_ref_bufs - 1; i++) {
                        if (node == NULL)
                            H264(error)(ERROR_DPB_MANAGER, manager->decoder);
                        node = node->prev_short;
                    }
                    if (node->prev_short->prev_short != NULL)
                        H264(error)(ERROR_DPB_MANAGER, manager->decoder);
                    if (num_gaps)
                        release = H264(delete_gap_frm_sliding)(manager, node->prev_short->frame_num);
                    if (release) {
                        st_ref_bufs--;
                        node->prev_short->used_as_ref = UNUSED_FOR_REF;
                        node->prev_short->top.reference_info = UNUSED_FOR_REF;
                        node->prev_short->bottom.reference_info = UNUSED_FOR_REF;
                        pool->state->params->in->buf_id = node->prev_short->buf_id;
                        pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
                        node->prev_short->picture = NULL;
                        node->prev_short = NULL;
                    }
                } else {
                    if (st_ref_bufs) {
                        if (num_gaps)
                            release = H264(delete_gap_frm_sliding)(manager, node->frame_num);
                        if (release) {
                            st_ref_bufs--;
                            node->used_as_ref = UNUSED_FOR_REF;
                            node->top.reference_info = UNUSED_FOR_REF;
                            node->bottom.reference_info = UNUSED_FOR_REF;
                            pool->state->params->in->buf_id = node->buf_id;
                            pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
                            node->picture = NULL;
                            manager->st_head = NULL;
                        }
                    } else {
                        release = H264(delete_gap_frm_sliding)(manager, INVALID_FRAME_NUM);
                        if (release)
                            H264(error)(ERROR_DPB_MANAGER, manager->decoder);
                    }
                }
            }
        } else {
            manager->num_gaps += frame_gaps;
            break;
        }
    }
    manager->num_st_ref_bufs = st_ref_bufs;
}

int H264(delete_gap_frm_mmco)(DpbManager *manager, int frame_num)
{
    signed char i, j;
    int *starts, *ends;
    int start, end, max_frame_num;
    unsigned char deleted;
    H264Decoder *decoder;

    decoder = manager->decoder;
    deleted = 1;
    starts = manager->gaps_start;
    ends = manager->gaps_end;
    max_frame_num = manager->max_frame_num;
    if (0 == manager->num_gaps)
        return deleted;
    if (frame_num < 0)
        frame_num += max_frame_num;
    for (i = 0; i < MAX_GAPS; i++) {
        start = starts[i];
        if (start < 0)
            start += max_frame_num;
        if (start != INVALID_FRAME_NUM) {
            end = ends[i];
            if (end < 0)
                end += max_frame_num;
            if (frame_num >= start && frame_num <= end)
                break;
            else if (frame_num + max_frame_num >= start && frame_num + max_frame_num <= end)
                H264(error)(ERROR_DPB_MANAGER, decoder);
        }
    }
    for (j = 0; j < MAX_BUFFER_IDS; j++)
        if (frame_num == decoder->poc_buf_id_map[j][2])
            break;
    if (i == MAX_GAPS) {
        H264(error)(ERROR_DPB_MANAGER, decoder);
    } else {
        if (j == MAX_BUFFER_IDS)
            H264(error)(ERROR_DPB_MANAGER, decoder);
        decoder->poc_buf_id_map[j][0] = -1;
        decoder->poc_buf_id_map[j][1] = 0x7fffffff;
        decoder->poc_buf_id_map[j][2] = GAP_FRAME_NUM;
        manager->gaps_deleted++;
        manager->gaps_per_seq[i]--;
        manager->num_gaps--;
        deleted = 0;
        if (0 == manager->gaps_per_seq[i]) {
            manager->gaps_start[i] = INVALID_FRAME_NUM;
            manager->gaps_end[i] = 0;
        }
    }
    return deleted;
}

int H264(update_default_index_list)(DpbManager *manager)
{
    int i;
    DpbInfo *node = manager->st_head;

    for (i = 0; i < manager->num_st_ref_bufs; i++) {
        manager->def_dpb[i] = node->picture;
        node = node->prev_short;
    }
    node = manager->lt_head;
    for (; i < manager->num_st_ref_bufs + manager->num_lt_ref_bufs; i++) {
        manager->def_dpb[i] = node->picture;
        node = node->prev_long;
    }
    return 0;
}

#line 1000
void H264(reset_ref_bufs)(DpbManager *manager, BufferPool *pool)
{
    int i;
    BufferStatus status;
    DpbInfo *info = manager->dpb_info;

    for (i = 0; i < MAX_REF_BUFS; i++) {
        if (info[i].used_as_ref) {
            info[i].used_as_ref = UNUSED_FOR_REF;
            info[i].lt_idx = NO_LONG_TERM_INDEX;
            info[i].prev_short = NULL;
            info[i].prev_long = NULL;
            info[i].picture = NULL;
            info[i].top.reference_info = UNUSED_FOR_REF;
            info[i].bottom.reference_info = UNUSED_FOR_REF;
            info[i].top.long_term_frame_idx = NO_LONG_TERM_INDEX;
            info[i].bottom.long_term_frame_idx = NO_LONG_TERM_INDEX;
            pool->state->params->in->buf_id = info[i].buf_id;
            pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
        }
    }
    manager->num_st_ref_bufs = 0;
    manager->num_lt_ref_bufs = 0;
    manager->st_head = NULL;
    manager->lt_head = NULL;
    manager->max_long_term_idx_plus1 = 0;
    manager->num_gaps = 0;
    for (i = 0; i < MAX_GAPS; i++) {
        manager->gaps_start[i] = INVALID_FRAME_NUM;
        manager->gaps_end[i] = 0;
        manager->gaps_per_seq[i] = 0;
    }
}

void H264(release_pics_in_dpb)(BufferPool *pool, unsigned char count)
{
    signed char i;
    BufferStatus status;

    for (i = 0; i < count; i++) {
        pool->state->params->in->buf_id = i;
        pool->fxns->control(pool, BUFFER_GET_STATUS, &status);
        if (pool->state->params->out->state != 2)
            pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
    }
}

int H264(insert_st_node)(DpbManager *manager, PictureBuffer *picture, unsigned char buf_id, unsigned frame_num)
{
    int i;
    DpbInfo *info = manager->dpb_info;
    unsigned char picture_type = picture->picture_type;

    for (i = 0; i < MAX_REF_BUFS; i++) {
        if (info[i].picture == picture && info[i].used_as_ref) {
            info[i].bottom.reference_info = IS_SHORT_TERM;
            return 0;
        }
        if (info[i].used_as_ref == UNUSED_FOR_REF && info[i].top.reference_info == UNUSED_FOR_REF &&
            info[i].bottom.reference_info == UNUSED_FOR_REF)
            break;
    }
    if (i == MAX_REF_BUFS)
        H264(error)(ERROR_DPB_MANAGER, manager->decoder);
    info[i].picture = picture;
    info[i].prev_short = manager->st_head;
    info[i].buf_id = buf_id;
    info[i].used_as_ref = 1;
    info[i].lt_idx = NO_LONG_TERM_INDEX;
    info[i].frame_num = frame_num;
    info[i].picture->frame_num = frame_num;
    manager->st_head = info + i;
    manager->num_st_ref_bufs++;
    picture->is_short_term = IS_SHORT_TERM;
    if ((picture_type & 3) == FRAME_PICTURE) {
        info[i].used_as_ref = IS_SHORT_TERM;
        info[i].top.reference_info = IS_SHORT_TERM;
        info[i].bottom.reference_info = IS_SHORT_TERM;
    }
    if ((picture_type & 3) == TOP_FIELD)
        info[i].top.reference_info = IS_SHORT_TERM;
    if ((picture_type & 3) == BOTTOM_FIELD)
        info[i].bottom.reference_info = IS_SHORT_TERM;
    return 0;
}

void H264(insert_lt_node)(DpbManager *manager, DpbInfo *node, unsigned lt_idx, unsigned char field)
{
    unsigned char mark_top = 0;
    unsigned char mark_bottom = 0;

    if (field) {
        if (node->top.reference_info == IS_LONG_TERM && node->bottom.reference_info == IS_LONG_TERM) {
            if (node->lt_idx == lt_idx)
                mark_bottom = 1;
            else
                H264(error)(ERROR_DPB_MANAGER, manager->decoder);
        } else if (node->top.reference_info == IS_LONG_TERM)
            mark_top = 1;
        if (!(mark_top || mark_bottom))
            H264(error)(ERROR_DPB_MANAGER, manager->decoder);
    } else {
        node->top.reference_info = IS_LONG_TERM;
        node->bottom.reference_info = IS_LONG_TERM;
        node->top.long_term_frame_idx = lt_idx;
        node->bottom.long_term_frame_idx = lt_idx;
    }
    node->lt_idx = lt_idx;
    node->picture->long_term_frame_idx = lt_idx;
    node->used_as_ref = IS_LONG_TERM;
    if (manager->num_lt_ref_bufs > 0) {
        DpbInfo *next = manager->lt_head;

        if (lt_idx < next->lt_idx) {
            node->prev_long = next;
            manager->lt_head = node;
        } else {
            int i;
            DpbInfo *previous = next;

            next = next->prev_long;
            for (i = 1; i < manager->num_lt_ref_bufs; i++) {
                if (next->lt_idx > lt_idx)
                    break;
                previous = next;
                next = next->prev_long;
            }
            previous->prev_long = node;
            node->prev_long = next;
        }
    } else {
        manager->lt_head = node;
        node->prev_long = NULL;
    }
    node->picture->is_short_term = 0;
    if (!mark_bottom)
        manager->num_lt_ref_bufs++;
}

#ifndef H264_MAIN
#line 9990
#endif
void H264(init_ref_bufs)(DpbManager *manager)
{
    int i;
    DpbInfo *info = manager->dpb_info;

    for (i = 0; i < MAX_REF_BUFS; i++) {
        info[i].used_as_ref = UNUSED_FOR_REF;
        info[i].lt_idx = NO_LONG_TERM_INDEX;
        info[i].prev_short = NULL;
        info[i].prev_long = NULL;
        info[i].picture = NULL;
        info[i].top.reference_info = UNUSED_FOR_REF;
        info[i].bottom.reference_info = UNUSED_FOR_REF;
        info[i].top.long_term_frame_idx = NO_LONG_TERM_INDEX;
        info[i].bottom.long_term_frame_idx = NO_LONG_TERM_INDEX;
    }
    manager->num_st_ref_bufs = 0;
    manager->num_lt_ref_bufs = 0;
    manager->st_head = NULL;
    manager->lt_head = NULL;
    manager->max_long_term_idx_plus1 = 0;
    manager->num_gaps = 0;
    manager->gaps_deleted = 0;
    for (i = 0; i < MAX_GAPS; i++) {
        manager->gaps_start[i] = INVALID_FRAME_NUM;
        manager->gaps_end[i] = 0;
        manager->gaps_per_seq[i] = 0;
    }
}

int H264(delete_lt_node)(DpbManager *manager, BufferPool *pool, unsigned lt_idx, unsigned char field, DpbInfo *insert)
{
    int status = 0;

    if (manager->num_lt_ref_bufs > 0) {
        int i;
        BufferStatus result;
        DpbInfo *next, *node = NULL;

        next = manager->lt_head;
        if (next->lt_idx == lt_idx) {
            node = next;
        } else {
            for (i = 1; i < manager->num_lt_ref_bufs; i++) {
                if (next->prev_long->lt_idx == lt_idx)
                    break;
                next = next->prev_long;
            }
            if (i == manager->num_lt_ref_bufs)
                status = 1;
            else
                node = next->prev_long;
        }
        if (status == 0) {
            if (field) {
                if (insert != node) {
                    unsigned char deleted = 0;

                    if (node->top.long_term_frame_idx == lt_idx) {
                        node->top.reference_info = UNUSED_FOR_REF;
                        node->top.long_term_frame_idx = NO_LONG_TERM_INDEX;
                        deleted = 1;
                    }
                    if (node->bottom.long_term_frame_idx == lt_idx) {
                        node->bottom.reference_info = UNUSED_FOR_REF;
                        node->bottom.long_term_frame_idx = NO_LONG_TERM_INDEX;
                        deleted = 1;
                    }
                    if (!deleted)
                        H264(error)(ERROR_DPB_MANAGER, manager->decoder);
                }
                node->used_as_ref = node->top.reference_info | node->bottom.reference_info;
            } else
                node->used_as_ref = UNUSED_FOR_REF;
            if (node->used_as_ref == UNUSED_FOR_REF) {
                if (node == manager->lt_head)
                    manager->lt_head = next->prev_long;
                node->lt_idx = NO_LONG_TERM_INDEX;
                node->top.reference_info = UNUSED_FOR_REF;
                node->bottom.reference_info = UNUSED_FOR_REF;
                pool->state->params->in->buf_id = node->buf_id;
                pool->fxns->control(pool, BUFFER_RELEASE_REF, &result);
                next->prev_long = node->prev_long;
                node->prev_long = NULL;
                manager->num_lt_ref_bufs--;
            }
        }
    }
    return status;
}

void H264(delete_st_node_or_make_lt)(DpbManager *manager, BufferPool *pool, int pic_num, unsigned lt_idx,
                                     unsigned char field)
{
    int i;
    BufferStatus status;
    DpbInfo *next;
    int frame_num = pic_num;
    DpbInfo *node;
    int min_frame_num = 0x7fffffff;
    unsigned char deleted = 0;
    unsigned char reference_type = 0xff;

    if (field) {
        frame_num = frame_num >> 1;
        if (lt_idx == NO_LONG_TERM_INDEX)
            reference_type = UNUSED_FOR_REF;
        else
            reference_type = IS_LONG_TERM;
    }
    next = manager->st_head;
    node = next;
    if (next->frame_num == frame_num) {
        node = next;
    } else {
        for (i = 1; i < manager->num_st_ref_bufs; i++) {
            if (next->prev_short->frame_num < min_frame_num) {
                min_frame_num = next->prev_short->frame_num;
                node = next->prev_short;
            }
            if (next->prev_short->frame_num == frame_num)
                break;
            next = next->prev_short;
        }
        if (i == manager->num_st_ref_bufs && manager->num_gaps) {
            unsigned char result = H264(delete_gap_frm_mmco)(manager, frame_num);

            if (!result)
                return;
            H264(error)(ERROR_DPB_MANAGER, manager->decoder);
        } else if (i == manager->num_st_ref_bufs)
            H264(error)(ERROR_DPB_MANAGER, manager->decoder);
        else
            node = next->prev_short;
    }
    if (field) {
        if (node->top.pic_num == pic_num) {
            node->top.reference_info = reference_type;
            node->top.long_term_frame_idx = lt_idx;
        } else if (node->bottom.pic_num == pic_num) {
            node->bottom.reference_info = reference_type;
            node->bottom.long_term_frame_idx = lt_idx;
        }
        node->used_as_ref = node->top.reference_info | node->bottom.reference_info;
    } else {
        node->used_as_ref = UNUSED_FOR_REF;
        node->top.reference_info = UNUSED_FOR_REF;
        node->bottom.reference_info = UNUSED_FOR_REF;
    }
    if (!(node->used_as_ref & IS_SHORT_TERM)) {
        if (node == manager->st_head)
            manager->st_head = next->prev_short;
        else
            next->prev_short = node->prev_short;
        manager->num_st_ref_bufs--;
        deleted = 1;
    }
    if (lt_idx == NO_LONG_TERM_INDEX) {
        if (deleted) {
            pool->state->params->in->buf_id = node->buf_id;
            pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
            node->prev_short = NULL;
        }
    } else {
        H264(delete_lt_node)(manager, pool, lt_idx, field, node);
        H264(insert_lt_node)(manager, node, lt_idx, field);
    }
}

int H264(do_mmco_buffer)(struct RefPicMarking *marking, DpbManager *manager, BufferPool *pool, unsigned char num_ref_frames,
                         unsigned frame_num, unsigned short max_frame_num_mask, unsigned char nal_unit_type, PictureBuffer *picture,
                         unsigned char buf_id, unsigned char field)
{
    DpbInfo *node;
    int i;
    BufferStatus status;
    unsigned char num_gaps = manager->num_gaps;
    unsigned char inserted = 0;
    int release = 1;

    if (!marking->adaptive) {
        if (manager->num_st_ref_bufs + manager->num_lt_ref_bufs + num_gaps == num_ref_frames) {
            unsigned char expired = 1;

            if (!manager->num_st_ref_bufs && !num_gaps)
                H264(error)(ERROR_DPB_MANAGER, manager->decoder);
            node = manager->st_head;
            if (manager->num_st_ref_bufs > 1) {
                if (node->frame_num == (int)frame_num)
                    expired = 0;
                for (i = 1; i < manager->num_st_ref_bufs - 1; i++) {
                    if (node == NULL)
                        H264(error)(ERROR_DPB_MANAGER, manager->decoder);
                    if (node->frame_num == (int)frame_num)
                        expired = 0;
                    node = node->prev_short;
                }
                if (node->prev_short->prev_short != NULL)
                    H264(error)(ERROR_DPB_MANAGER, manager->decoder);
                if (expired) {
                    if (num_gaps)
                        release = H264(delete_gap_frm_sliding)(manager, node->prev_short->frame_num);
                    if (release) {
                        manager->num_st_ref_bufs--;
                        node->prev_short->used_as_ref = UNUSED_FOR_REF;
                        node->prev_short->top.reference_info = UNUSED_FOR_REF;
                        node->prev_short->bottom.reference_info = UNUSED_FOR_REF;
                        pool->state->params->in->buf_id = node->prev_short->buf_id;
                        pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
                        node->prev_short->picture = NULL;
                        node->prev_short = NULL;
                    }
                }
            } else if (manager->num_st_ref_bufs) {
                release = H264(delete_gap_frm_sliding)(manager, node->frame_num);
                if (node->frame_num != (int)frame_num && release) {
                    manager->num_st_ref_bufs--;
                    node->used_as_ref = UNUSED_FOR_REF;
                    node->top.reference_info = UNUSED_FOR_REF;
                    node->bottom.reference_info = UNUSED_FOR_REF;
                    pool->state->params->in->buf_id = node->buf_id;
                    pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
                    node->picture = NULL;
                }
            } else {
                release = H264(delete_gap_frm_sliding)(manager, INVALID_FRAME_NUM);
                if (release)
                    H264(error)(ERROR_DPB_MANAGER, manager->decoder);
            }
        }
    } else {
        int mmco;
        unsigned diff_pic_num;
        int pic_num;
        unsigned lt_idx;
        int j;
        MmcoCommand *command;

        for (j = 0; j < marking->count; j++) {
            command = &marking->commands[j];
            mmco = command->operation;
            switch (mmco) {
            case 1: {
                {
                    unsigned cur_pic_num = frame_num;

                    diff_pic_num = command->difference_of_pic_nums;
                    if (field)
                        cur_pic_num = cur_pic_num * 2 + 1;
                    pic_num = cur_pic_num - (diff_pic_num + 1);
                }
                if (manager->num_st_ref_bufs > 0) {
                    H264(delete_st_node_or_make_lt)(manager, pool, pic_num, NO_LONG_TERM_INDEX, field);
                } else {
                    H264(delete_gap_frm_mmco)(manager, pic_num);
                }
                break;
            }
            case 2: {
                lt_idx = command->long_term_idx;
                if (H264(delete_lt_node)(manager, pool, lt_idx, field, 0))
                    H264(error)(ERROR_DPB_MANAGER, manager->decoder);
                break;
            }
            case 3: {
                {
                    unsigned cur_pic_num = frame_num;

                    diff_pic_num = command->difference_of_pic_nums;
                    if (field)
                        cur_pic_num = cur_pic_num * 2 + 1;
                    pic_num = cur_pic_num - (diff_pic_num + 1);
                }
                lt_idx = command->long_term_idx;
                if (manager->num_st_ref_bufs > 0) {
                    H264(delete_st_node_or_make_lt)(manager, pool, pic_num, lt_idx, field);
                }
                break;
            }
            case 4: {
                unsigned char num_lt = manager->num_lt_ref_bufs;

                lt_idx = command->max_long_term_idx;
                if (lt_idx < manager->max_long_term_idx_plus1 && num_lt > 0) {
                    DpbInfo *next;

                    next = manager->lt_head;
                    node = next->prev_long;
                    if (next->lt_idx >= lt_idx) {
                        i = 0;
                        manager->lt_head = NULL;
                    } else {
                        for (i = 1; i < num_lt; i++) {
                            if (node->lt_idx >= lt_idx)
                                break;
                            next = node;
                            node = node->prev_long;
                        }
                        next->prev_long = NULL;
                    }
                    manager->num_lt_ref_bufs = i;
                    if (i == 0)
                        node = next;
                    for (; i < num_lt; i++) {
                        next = node;
                        next->lt_idx = NO_LONG_TERM_INDEX;
                        next->used_as_ref = UNUSED_FOR_REF;
                        next->top.reference_info = UNUSED_FOR_REF;
                        next->bottom.reference_info = UNUSED_FOR_REF;
                        next->picture = NULL;
                        pool->state->params->in->buf_id = next->buf_id;
                        pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
                        node = next->prev_long;
                        next->prev_long = NULL;
                    }
                }
                manager->max_long_term_idx_plus1 = lt_idx;
                break;
            }
            case 6: {
                lt_idx = command->long_term_idx;
#ifndef H264_MAIN
                H264(sliding_window)(manager, pool, frame_num, num_ref_frames);
#endif
                H264(insert_st_node)(manager, picture, buf_id, frame_num);
                H264(delete_st_node_or_make_lt)(manager, pool, frame_num, lt_idx, field);
                inserted = 1;
                break;
            }
            default:
                break;
            }
            if (mmco == 5 || mmco == 8) {
                H264(reset_ref_bufs)(manager, pool);
                frame_num = 0;
            }
        }
    }
    if (!inserted) {
#ifndef H264_MAIN
        H264(sliding_window)(manager, pool, frame_num, num_ref_frames);
#endif
        H264(insert_st_node)(manager, picture, buf_id, frame_num);
    }
    return 0;
}

#ifndef H264_MAIN
void fn_809220c0(int first, unsigned value, int second, int third, int *out)
{
    out[0] = first;
    out[1] = (unsigned short)value;
    out[2] = second;
    out[3] = third;
}

#define SET_RECORD(n, bytes) (records[n].size = (bytes), records[n].alignment = 4, records[n].space = 2, records[n].attributes = 0)
#define ALIGN(p) ((p) += ((int)(p) & 3) ? 4 - ((int)(p) & 3) : 0)
#define PLACE(field, bytes) (field = ALIGN(base), base += (bytes))

int h264bp_layout_conceal_buffers(MemoryRecord *records, unsigned char *base, ConcealBuffers *buffers, int mode)
{
    ConcealWork *work = &buffers->work;
    int total = 0;

    if (mode == CONCEAL_GET_SIZES) {
        SET_RECORD(37, 2048);
        SET_RECORD(40, 2048);
    } else if (mode == CONCEAL_ASSIGN) {
        PLACE(buffers->luma[0], 2048);
        PLACE(buffers->luma[1], 2048);
    }
    total += 4096;
    if (mode == CONCEAL_GET_SIZES) {
        SET_RECORD(38, 512);
        SET_RECORD(41, 512);
        SET_RECORD(39, 512);
        SET_RECORD(42, 512);
    } else if (mode == CONCEAL_ASSIGN) {
        PLACE(work->cb[0], 512);
        PLACE(work->cb[1], 512);
        PLACE(work->cr[0], 512);
        PLACE(work->cr[1], 512);
    }
    total += 2048;
    if (mode == CONCEAL_GET_SIZES) {
        SET_RECORD(47, 3072);
        SET_RECORD(48, 3072);
    } else if (mode == CONCEAL_ASSIGN) {
        PLACE(work->unknown_40[0], 3072);
        PLACE(work->unknown_40[1], 3072);
    }
    total += 6144;
    if (mode == CONCEAL_GET_SIZES) {
        SET_RECORD(49, 576);
        SET_RECORD(50, 576);
    } else if (mode == CONCEAL_ASSIGN) {
        PLACE(work->unknown_38[0], 576);
        PLACE(work->unknown_38[1], 576);
    }
    total += 1152;
    if (mode == CONCEAL_GET_SIZES) {
        SET_RECORD(51, 384);
        SET_RECORD(52, 384);
    } else if (mode == CONCEAL_ASSIGN) {
        PLACE(work->unknown_30[0], 384);
        PLACE(work->unknown_30[1], 384);
    }
    total += 768;
    if (mode == CONCEAL_GET_SIZES) {
        SET_RECORD(43, 8192);
        SET_RECORD(44, 8192);
    } else if (mode == CONCEAL_ASSIGN) {
        PLACE(work->unknown_20[0], 8192);
        PLACE(work->unknown_20[1], 8192);
    }
    total += 16384;
    if (mode == CONCEAL_GET_SIZES) {
        SET_RECORD(45, 512);
        SET_RECORD(46, 512);
    } else if (mode == CONCEAL_ASSIGN) {
        PLACE(work->unknown_28[0], 512);
        ALIGN(base);
        work->unknown_28[1] = base;
    }
    total += 1024;
    return total;
}

int h264bp_conceal_records(MemoryRecord *records, unsigned used)
{
    unsigned total;

    records[CONCEAL_RECORD].size = 76;
    records[CONCEAL_RECORD].alignment = 128;
    records[CONCEAL_RECORD].space = 17;
    records[CONCEAL_RECORD].attributes = 1;
    total = h264bp_layout_conceal_buffers(NULL, NULL, NULL, 0);
    return used < total ? total - used : 0;
}

void h264bp_conceal_picture(H264Decoder *decoder)
{
    IDMA2_Params params;

    if (NULL != decoder->ref_lists[0]) {
        PictureBuffer *reference = decoder->ref_lists[0][0];
        BlockMotion *motion = decoder->current.motion;
        void *unknown_218 = decoder->unknown_218;
        int *frame_luma_counts = decoder->frame_luma_counts;
        const unsigned short *slice_map = decoder->slice_map;
        unsigned char num_references = decoder->slice->num_ref_idx_active[0];

        decoder->conceal->work.start_dma = decoder->start_dma;
        params.elemType = 2;
        params.xType = 2;
        params.dstFrameIndex = 0;
        params.dstElementIndex = 0;
        params.srcElementIndex = 0;
        params.srcFrameIndex = 0;
        decoder_dma_configure(decoder->dma[5], &params);
        decoder_dma_configure(decoder->dma[6], &params);
        h264bp_conceal_frame(decoder->pic_width, decoder->pic_height, slice_map, &decoder->current, motion, unknown_218,
                             frame_luma_counts, reference, num_references, decoder);
        params.xType = 0;
        decoder_dma_configure(decoder->dma[5], &params);
        decoder_dma_configure(decoder->dma[6], &params);
        fn_807d9a00(decoder->dma[5], 1);
        fn_807d9a20(decoder->dma[5], 0);
        fn_807d9a00(decoder->dma[6], 1);
        fn_807d9a20(decoder->dma[6], 0);
    }
}

int h264bp_init_conceal_buffers(MemoryRecord *records, H264Decoder *decoder)
{
    decoder->conceal = records[CONCEAL_RECORD].base;
    return h264bp_layout_conceal_buffers(NULL, records[23].base, decoder->conceal, CONCEAL_ASSIGN);
}
#endif
