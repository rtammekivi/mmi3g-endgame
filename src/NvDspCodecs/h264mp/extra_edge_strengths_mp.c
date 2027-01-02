/*
 * H.264 deblocking strengths of the extra MBAFF edges
 *
 * Copyright (C) 2015 The Android Open Source Project
 * Originally developed and contributed by Ittiam Systems Pvt. Ltd, Bangalore
 *
 * Follows ih264d_compute_bs.c of libavc (https://github.com/ittiam-systems/libavc), changed for the DM642 image.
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

enum { DEBLOCK_INTRA = 1, DEBLOCK_FIELD = 0x80 };

typedef struct {
    unsigned char mb_type;
    unsigned char qp;
    unsigned char edges;
    signed char alpha_offset;
    signed char beta_offset;
    unsigned char single_call;
    unsigned char top_qp;
    unsigned char left_qp;
    unsigned strengths[10];
} DeblockMb;

void h264mp_fill_bs_extra_top_edge(DeblockMb *mb, unsigned char type0, unsigned char type1, unsigned char *counts, unsigned char *top_counts)
{
    unsigned strength;
    unsigned char value;
    int i;
    unsigned char *count;
    unsigned char *top_count;
    unsigned char edge;
    unsigned char top_type;

    for (edge = 0; edge < 2; edge++) {
        top_type = edge ? type1 : type0;
        count = counts;
        top_count = top_counts + (edge << 2);
        if ((mb->mb_type & DEBLOCK_INTRA) + (top_type & DEBLOCK_INTRA)) {
            strength = 0x03030303;
        } else {
            strength = 0;
            for (i = 4; i > 0; i--, count += 1, top_count += 1) {
                value = (*count || *top_count) ? 2 : 1;
                strength = (strength << 8) | value;
            }
        }
        if (edge)
            mb->strengths[0] = strength;
        else
            mb->strengths[8] = strength;
    }
}

void h264mp_fill_bs_extra_left_edge(DeblockMb *mb, DeblockMb *left, unsigned char *counts, unsigned char bottom)
{
    mb->single_call = 0;
    if (mb->mb_type & DEBLOCK_INTRA) {
        mb->strengths[4] = 0x04040404;
        mb->strengths[9] = 0x04040404;
    } else if ((left->mb_type & DEBLOCK_INTRA) && ((left + 1)->mb_type & DEBLOCK_INTRA)) {
        mb->strengths[4] = 0x04040404;
        mb->strengths[9] = 0x04040404;
    } else {
        unsigned strength;
        unsigned char value;
        int i;
        unsigned field;
        unsigned char *left_counts;
        unsigned edges[2];

        field = (mb->mb_type & DEBLOCK_FIELD) >> 7;
        left_counts = counts - 29;
        if (field == 0 && bottom)
            left_counts -= 8;
        else if (field && bottom)
            left_counts -= 16;

        if (field) {
            if (left->mb_type & DEBLOCK_INTRA) {
                edges[0] = 0x04040404;
                left_counts += 16;
                counts += 8;
            } else {
                strength = 0;
                for (i = 4; i > 0; i--) {
                    value = (*counts || *left_counts) ? 2 : 1;
                    strength = (strength << 8) | value;
                    left_counts += 4;
                    if (i & 1)
                        counts += 4;
                }
                edges[0] = strength;
            }
            if ((left + 1)->mb_type & DEBLOCK_INTRA) {
                edges[1] = 0x04040404;
            } else {
                strength = 0;
                for (i = 4; i > 0; i--) {
                    value = (*counts || *left_counts) ? 2 : 1;
                    strength = (strength << 8) | value;
                    left_counts += 4;
                    if (i & 1)
                        counts += 4;
                }
                edges[1] = strength;
            }
        } else {
            unsigned char *counts_bottom, *left_bottom;

            counts_bottom = counts;
            left_bottom = left_counts + 16;
            if (left->mb_type & DEBLOCK_INTRA) {
                edges[0] = 0x04040404;
            } else {
                strength = 0;
                for (i = 4; i > 0; i--, counts += 4) {
                    value = (*counts || *left_counts) ? 2 : 1;
                    strength = (strength << 8) | value;
                    if (i & 1)
                        left_counts += 4;
                }
                edges[0] = strength;
            }
            if ((left + 1)->mb_type & DEBLOCK_INTRA) {
                edges[1] = 0x04040404;
            } else {
                strength = 0;
                for (i = 4; i > 0; i--, counts_bottom += 4) {
                    value = (*counts_bottom || *left_bottom) ? 2 : 1;
                    strength = (strength << 8) | value;
                    if (i & 1)
                        left_bottom += 4;
                }
                edges[1] = strength;
            }
        }
        mb->strengths[4] = edges[0];
        mb->strengths[9] = edges[1];
    }
}

typedef struct {
    short mv[4];
    signed char ref_frame[2];
    unsigned char col_ref_pic_idx;
    unsigned char pic_type;
} MvPred;

typedef struct {
    unsigned addr[4];
} MvPredAddr;

typedef struct {
    unsigned char unknown_0[5];
    unsigned char topmb;
    unsigned char unknown_6[10];
    unsigned short mbx;
    unsigned short mby;
} BsMbInfo;

typedef struct {
    unsigned char unknown_0[32];
    unsigned char *saved_above_luma_counts;
    unsigned char *luma_counts;
    unsigned char unknown_28[404];
    MvPred *mv_left;
    unsigned char unknown_1c0[24];
    unsigned char deblk_left_mb[2];
    unsigned char unknown_1da[2];
    unsigned char *restrict deblk_top_mb;
    MvPredAddr (*left_mvpred_addr)[2];
    MvPredAddr *top_mvpred_addr;
    unsigned char unknown_1e8[372];
    unsigned *map_ref_idx_to_poc;
    unsigned char unknown_360[120];
    MvPred *mv_cur;
    MvPred *mv_top;
    unsigned char unknown_3e0[80];
    DeblockMb *deblk_mbn;
} BsDecoder;

void h264mp_filter_run(DeblockMb *cur, DeblockMb *top, DeblockMb *left, MvPred *cur_mv, MvPred *top_mv,
                       unsigned char *cur_nnz, unsigned char *top_nnz, unsigned *ref_map, int is_mbaff,
                       unsigned *bs_table, MvPred *left_mv, unsigned *left_addr, unsigned *top_addr);
void fn_809ca740(DeblockMb *cur, DeblockMb *top, DeblockMb *left, MvPred *cur_mv, MvPred *top_mv,
                 unsigned char *cur_nnz, unsigned char *top_nnz, unsigned *ref_map, int is_mbaff,
                 unsigned *bs_table, MvPred *left_mv, unsigned *left_addr, unsigned *top_addr);

void h264mp_compute_bs_mbaff(BsDecoder *restrict decoder, BsMbInfo *cur_mb_info, const unsigned short mbxn_mb)
{
    MvPred *cur_mv_pred;
    MvPred *top_mv_pred;
    MvPred *left_mv_pred;
    DeblockMb *cur_mb_params;
    DeblockMb *top_ptr;
    DeblockMb *left_ptr;
    MvPredAddr *left_ngbr;
    MvPredAddr (*left_mvpred_addr)[2];
    unsigned char *restrict deblk_top_mb;
    MvPredAddr *top_mvpred_addr;
    unsigned *restrict map_ref_idx_to_poc;
    unsigned *top_addr_ptr;
    unsigned char *cur_nnz;
    unsigned char *top_nnz;
    DeblockMb top_mb_params;
    DeblockMb left_mb_params[2];
    MvPredAddr top_mvpred_addr_copy;
    unsigned char cur_mb_type;
    unsigned char top_mb_type;
    unsigned char cur_mb_intra;
    unsigned char cur_mb_fld;
    unsigned char top_mb_fld;
    unsigned left_mb_fld;
    unsigned *bs_table;

    const unsigned short mb_x = cur_mb_info->mbx;
    const unsigned char bot_mb = 1 - cur_mb_info->topmb;
    const unsigned char pingpong = mb_x & 1;
    const unsigned short mb_y = cur_mb_info->mby;
    deblk_top_mb = decoder->deblk_top_mb + (mb_x << 1) + bot_mb;
    top_mvpred_addr = decoder->top_mvpred_addr + ((mb_x << 1) + bot_mb);
    if (!mb_x) {
        left_mb_params[0].mb_type = 0;
        left_mb_params[1].mb_type = 0;
        left_mv_pred = decoder->mv_cur + 16;
    } else {
        left_mb_params[0].mb_type = decoder->deblk_left_mb[0];
        left_mb_params[1].mb_type = decoder->deblk_left_mb[1];
        left_mv_pred = mbxn_mb ? decoder->mv_cur + ((mbxn_mb - 1) << 5) + 3 : decoder->mv_left + 3;
        left_mv_pred += bot_mb << 4;
    }

    left_ptr = left_mb_params + bot_mb;
    left_mvpred_addr = decoder->left_mvpred_addr;
    left_ngbr = &left_mvpred_addr[pingpong][bot_mb];
    cur_mb_params = decoder->deblk_mbn + (mbxn_mb << 1) + bot_mb;
    cur_mb_type = cur_mb_params->mb_type;
    cur_mb_fld = cur_mb_type & DEBLOCK_FIELD;
    cur_mv_pred = decoder->mv_cur + (mbxn_mb << 5) + (bot_mb << 4);
    cur_mb_params->single_call = 1;
    top_mb_type = *deblk_top_mb;
    *deblk_top_mb = cur_mb_type;
    top_mv_pred = decoder->mv_top + (((mbxn_mb << 1) + bot_mb) << 2);
    left_mb_fld = left_ptr->mb_type & DEBLOCK_FIELD;
    cur_nnz = decoder->luma_counts + (((mb_x << 1) + bot_mb) << 4);
    top_nnz = decoder->saved_above_luma_counts + (((mb_x << 1) + bot_mb) << 2);
    map_ref_idx_to_poc = decoder->map_ref_idx_to_poc + 1;
    if (bot_mb & (left_mb_fld != cur_mb_fld)) {
        left_ptr--;
        left_ngbr--;
        left_mv_pred -= 16;
    }
    if (cur_mb_fld) {
        if (bot_mb)
            map_ref_idx_to_poc += 68;
        else
            map_ref_idx_to_poc += 34;
    }
    top_mvpred_addr_copy = *top_mvpred_addr;

    {
        unsigned *top_addr = top_mvpred_addr->addr;
        unsigned *left_addr = left_mvpred_addr[!pingpong][bot_mb].addr;
        signed char *ref_top0 = (cur_mv_pred + 12)->ref_frame;
        signed char *ref_top1 = (cur_mv_pred + 14)->ref_frame;
        signed char *ref_left0 = (cur_mv_pred + 3)->ref_frame;

        top_addr[0] = map_ref_idx_to_poc[ref_top0[0]];
        top_addr[1] = map_ref_idx_to_poc[17 + ref_top0[1]];
        left_addr[2] = map_ref_idx_to_poc[ref_top1[0]];
        top_addr[2] = map_ref_idx_to_poc[ref_top1[0]];
        left_addr[3] = map_ref_idx_to_poc[17 + ref_top1[1]];
        top_addr[3] = map_ref_idx_to_poc[17 + ref_top1[1]];
        left_addr[0] = map_ref_idx_to_poc[ref_left0[0]];
        left_addr[1] = map_ref_idx_to_poc[17 + ref_left0[1]];
    }
    if (bot_mb) {
        decoder->deblk_left_mb[0] = (cur_mb_params - 1)->mb_type;
        decoder->deblk_left_mb[1] = cur_mb_params->mb_type;
    }
    if (cur_mb_params->edges & 1)
        return;

    if (mb_y) {
        top_mb_fld = top_mb_type & DEBLOCK_FIELD;
        top_ptr = &top_mb_params;
        top_mb_params.mb_type = top_mb_type;
        if (!bot_mb & !(cur_mb_fld & top_mb_fld))
            top_mb_params.mb_type = deblk_top_mb[1];
    } else {
        top_mb_fld = 0;
        top_ptr = 0;
    }
    top_addr_ptr = top_mvpred_addr_copy.addr;
    if (!bot_mb) {
        if (!(cur_mb_fld & top_mb_fld)) {
            top_mv_pred += 4;
            top_nnz += 4;
            top_addr_ptr = (top_mvpred_addr + 1)->addr;
        }
    } else if (!cur_mb_fld) {
        top_mb_fld = cur_mb_fld;
        top_mb_params.mb_type = (cur_mb_params - 1)->mb_type;
        top_nnz = cur_nnz - 4;
        top_ptr = &top_mb_params;
        top_mv_pred = cur_mv_pred - 4;
        top_addr_ptr = (top_mvpred_addr - 1)->addr;
    }
    cur_mb_intra = cur_mb_type & DEBLOCK_INTRA;
    bs_table = cur_mb_params->strengths;

    if (cur_mb_intra) {
        bs_table[4] = 0x04040404;
        if (!cur_mb_fld && !top_mb_fld)
            bs_table[0] = 0x04040404;
        else
            bs_table[0] = 0x03030303;
        bs_table[1] = 0x03030303;
        bs_table[2] = 0x03030303;
        bs_table[3] = 0x03030303;
        bs_table[5] = 0x03030303;
        bs_table[6] = 0x03030303;
        bs_table[7] = 0x03030303;
    } else {
        if (cur_mb_type & 2) {
            fn_809ca740(cur_mb_params, top_ptr, left_ptr, cur_mv_pred, top_mv_pred,
                        cur_nnz, top_nnz, map_ref_idx_to_poc, 1, bs_table, left_mv_pred,
                        left_ngbr->addr, top_addr_ptr);
        } else {
            h264mp_filter_run(cur_mb_params, top_ptr, left_ptr, cur_mv_pred, top_mv_pred,
                              cur_nnz, top_nnz, map_ref_idx_to_poc, 1, bs_table, left_mv_pred,
                              left_ngbr->addr, top_addr_ptr);
        }
    }

    if (mb_x && !(cur_mb_params->edges & 4)) {
        if ((cur_mb_type ^ left_ptr->mb_type) >> 7)
            h264mp_fill_bs_extra_left_edge(cur_mb_params, left_ptr, cur_nnz, bot_mb);
    }

    if (top_ptr && !(cur_mb_params->edges & 2)) {
        if ((!bot_mb & !cur_mb_fld) & (top_mb_fld != 0))
            h264mp_fill_bs_extra_top_edge(cur_mb_params, top_mb_type, deblk_top_mb[1], cur_nnz,
                                          decoder->saved_above_luma_counts + (mb_x << 3));
    }
}
