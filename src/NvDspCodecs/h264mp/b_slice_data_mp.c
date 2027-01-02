/*
 * H.264 B slice header
 *
 * Copyright (C) 2015 The Android Open Source Project
 * Originally developed and contributed by Ittiam Systems Pvt. Ltd, Bangalore
 *
 * Follows ih264d_parse_bslice.c of libavc (https://github.com/ittiam-systems/libavc), changed for the DM642 image.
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

#define H264_MAIN
#include "../h264/h264_dpb.h"
#include "../h264/h264_error.h"
#include "../h264/h264_mb.h"
#include "h264mp_types.h"

#define READ_LOCAL_UE() h264mp_read_exp_golomb(bits, 0, &position, EXP_GOLOMB_UE, position, data)
#define READ_LOCAL_SE() h264mp_read_exp_golomb(bits, 0, &position, EXP_GOLOMB_SE, position, data)

enum { FRM_LIST_L1 = 17, TOP_LIST_FLD_L0 = 34, TOP_LIST_FLD_L1 = 51, BOT_LIST_FLD_L0 = 68, BOT_LIST_FLD_L1 = 85 };

int h264mp_ref_list_reordering(H264Decoder * restrict decoder, int list);
int h264mp_dec_ref_pic_marking(H264Decoder *decoder);
void h264mp_pred_weight_table(MainSliceHeader *slice, Bitstream *bits);
void h264mp_cabac_init_contexts(int slice_type, H264Decoder *decoder);
void h264mp_fill_default_list_b(H264Decoder *decoder);
void h264mp_convert_frm_mbaff_list(H264Decoder *decoder);
void h264mp_cal_col_pic(H264Decoder *decoder);
void h264mp_get_implicit_weights(H264Decoder *decoder);
void h264mp_form_pred_weight_matrix(H264Decoder *decoder);
void h264mp_chroma_run();
int h264mp_cabac_run();
void h264mp_parse_bmb_cabac();
int h264mp_cavlc_run();
void h264mp_parse_bmb_cavlc();
void h264mp_get_mb_info_cavlc_nonmbaff();
void fn_8099b368();
void fn_8097e640();
void fn_8097f278();

int h264mp_slice_b(H264Decoder * restrict decoder, int first_mb)
{
    unsigned char pd, sts;
    MainPictureParameterSet *pps = decoder->pps;
    MainSliceHeader * restrict slice = decoder->slice;
    Bitstream * restrict bits = decoder->bits;
    unsigned char reordering;
    unsigned *data = bits->data;
    unsigned position = bits->position;
    unsigned char idc;
    unsigned char max_refs;
    unsigned char count0, count1;
    unsigned char mbaff;

    {
        int *mv = (int *)decoder->default_mv_pred.mv;
        short *ref_frame = (short *)decoder->default_mv_pred.ref_frame;

        *mv = 0;
        *(mv + 1) = 0;
        *ref_frame = -1;
        decoder->default_mv_pred.col_ref_pic_idx = (unsigned char)-1;
        decoder->default_mv_pred.pic_type = (unsigned char)-1;
    }
    slice->num_ref_idx_override_flag = h264mp_read_bit(bits);
    count0 = decoder->pps->num_ref_idx_active[0];
    count1 = decoder->pps->num_ref_idx_active[1];
    slice->num_ref_idx_active[0] = count0;
    slice->num_ref_idx_active[1] = count1;
    if (slice->num_ref_idx_override_flag) {
        position = bits->position;
        slice->num_ref_idx_active[0] = READ_LOCAL_UE() + 1;
        slice->num_ref_idx_active[1] = READ_LOCAL_UE() + 1;
    }
    max_refs = 32;
    if (!slice->field_pic_flag)
        max_refs = 16;
    if (slice->num_ref_idx_active[0] > max_refs || slice->num_ref_idx_active[1] > max_refs)
        h264mp_error(24, decoder);
    pd = decoder->picture_done;
    if (pd || (!(sts = decoder->slice_type_seen) & (decoder->slice_type != decoder->slice->slice_type)) ||
        decoder->num_ref_idx_active != decoder->slice->num_ref_idx_active[0]) {
        h264mp_fill_default_list_b(decoder);
        pd = decoder->picture_done;
        sts = decoder->slice_type_seen;
    }
    if (pd & sts)
        decoder->picture_done = 0;
    decoder->num_ref_idx_active = decoder->slice->num_ref_idx_active[0];
    reordering = h264mp_read_bit(bits);
    if (reordering) {
        signed char ret;

        decoder->ref_lists[0] = decoder->dpb->ref_list[0];
        ret = h264mp_ref_list_reordering(decoder, 0);
        if (ret == -1)
            h264mp_error(25, decoder);
    } else {
        decoder->ref_lists[0] = decoder->dpb->default_list[0];
    }
    reordering = h264mp_read_bit(bits);
    if (reordering) {
        signed char ret;

        decoder->ref_lists[1] = decoder->dpb->ref_list[1];
        ret = h264mp_ref_list_reordering(decoder, 1);
        if (ret == -1)
            h264mp_error(25, decoder);
    } else {
        decoder->ref_lists[1] = decoder->dpb->default_list[1];
    }
    {
        unsigned *map;
        signed char i;
        PictureBuffer *picture;

        map = (unsigned *)decoder->unknown_35c;
        map[0] = 0;
        map++;
        for (i = 0; i < decoder->slice->num_ref_idx_active[0]; i++) {
            picture = decoder->ref_lists[0][i];
            map[i] = *(unsigned *)picture;
        }
        map = (unsigned *)decoder->unknown_35c + FRM_LIST_L1;
        map[0] = 0;
        map++;
        for (i = 0; i < decoder->slice->num_ref_idx_active[1]; i++) {
            picture = decoder->ref_lists[1][i];
            map[i] = *(unsigned *)picture;
        }
        mbaff = decoder->slice->mbaff_frame_flag;
        if (mbaff) {
            unsigned *top, *bottom;

            top = (unsigned *)decoder->unknown_35c + TOP_LIST_FLD_L0;
            bottom = (unsigned *)decoder->unknown_35c + BOT_LIST_FLD_L0;
            top[0] = 0;
            top++;
            bottom[0] = 0;
            bottom++;
            for (i = 0; i < decoder->slice->num_ref_idx_active[0]; i++) {
                picture = decoder->ref_lists[0][i];

                top[0] = *(unsigned *)picture;
                bottom[1] = *(unsigned *)picture;
                bottom[0] = *(unsigned *)picture + 1;
                top[1] = *(unsigned *)picture + 1;
                top += 2;
                bottom += 2;
            }
            top = (unsigned *)decoder->unknown_35c + TOP_LIST_FLD_L1;
            bottom = (unsigned *)decoder->unknown_35c + BOT_LIST_FLD_L1;
            top[0] = 0;
            top++;
            bottom[0] = 0;
            bottom++;
            for (i = 0; i < decoder->slice->num_ref_idx_active[1]; i++) {
                unsigned char tmp_idx = i << 1;

                picture = decoder->ref_lists[1][i];
                top[tmp_idx] = *(unsigned *)picture;
                bottom[tmp_idx + 1] = *(unsigned *)picture;
                bottom[tmp_idx] = *(unsigned *)picture + 1;
                top[tmp_idx + 1] = *(unsigned *)picture + 1;
            }
        }
    }
    if (mbaff && decoder->slice->field_pic_flag == 0)
        h264mp_convert_frm_mbaff_list(decoder);
    if (pps->weighted_bipred_idc == 1) {
        h264mp_pred_weight_table(slice, bits);
        h264mp_form_pred_weight_matrix(decoder);
        decoder->unknown_368 = decoder->unknown_364;
    } else if (pps->weighted_bipred_idc == 2) {
        slice->log2_weight_denom = 0x505;
        decoder->unknown_368 = decoder->unknown_364;
        h264mp_get_implicit_weights(decoder);
    } else {
        decoder->slice->log2_weight_denom = 0;
    }
    if (slice->nal_ref_idc) {
        if (decoder->marking->valid == 0)
            decoder->marking_bits = h264mp_dec_ref_pic_marking(decoder);
        else
            bits->position += decoder->marking_bits;
    }
    position = bits->position;
    if (pps->entropy_coding_mode_flag == 1) {
        slice->unknown_29 = READ_LOCAL_UE();
        if (slice->unknown_29 > 2)
            h264mp_error(52, decoder);
    }
    slice->qp = READ_LOCAL_SE() + pps->pic_init_qp;
    if (slice->qp >= 52)
        h264mp_error(33, decoder);
    if (pps->deblocking_filter_control_present_flag == 1) {
        idc = READ_LOCAL_UE();
        if (idc > 2)
            h264mp_error(52, decoder);
        slice->disable_deblocking_filter_idc = idc;
        if (idc != 1) {
            slice->alpha_offset = READ_LOCAL_SE() * 2;
            if (slice->alpha_offset > 12)
                h264mp_error(52, decoder);
            slice->beta_offset = READ_LOCAL_SE() * 2;
            if (slice->beta_offset > 12)
                h264mp_error(52, decoder);
        } else {
            slice->alpha_offset = 0;
            slice->beta_offset = 0;
        }
    } else {
        slice->disable_deblocking_filter_idc = 0;
        slice->alpha_offset = 0;
        slice->beta_offset = 0;
    }
    if (pps->entropy_coding_mode_flag) {
        decoder->parse_inter_slice = h264mp_cabac_run;
        decoder->parse_inter_mb = h264mp_parse_bmb_cabac;
        h264mp_cabac_init_contexts(1, decoder);
        if (decoder->slice->mbaff_frame_flag)
            decoder->get_mb_info = fn_8097f278;
        else
            decoder->get_mb_info = fn_8097e640;
    } else {
        decoder->parse_inter_slice = h264mp_cavlc_run;
        decoder->parse_inter_mb = h264mp_parse_bmb_cavlc;
        if (decoder->slice->mbaff_frame_flag)
            decoder->get_mb_info = fn_8099b368;
        else
            decoder->get_mb_info = h264mp_get_mb_info_cavlc_nonmbaff;
    }
    h264mp_cal_col_pic(decoder);
    decoder->is_b_slice = 1;
    decoder->mv_pred_ref_tfr = h264mp_chroma_run;
    decoder->parse_inter_slice(decoder, slice, first_mb);
    return 0;
}
