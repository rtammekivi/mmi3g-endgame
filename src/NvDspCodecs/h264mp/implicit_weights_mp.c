/*
 * H.264 implicit and explicit prediction weights
 *
 * Copyright (C) 2015 The Android Open Source Project
 * Originally developed and contributed by Ittiam Systems Pvt. Ltd, Bangalore
 *
 * Follows ih264d_parse_bslice.c and ih264d_parse_slice.c of libavc (https://github.com/ittiam-systems/libavc), changed for the DM642 image.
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

#line 1
#include "count_ready_mp.c"
#include "../h264/h264_buffer.h"
#include "../h264/h264_dpb.h"

#define CLIP3(miny, maxy, y) (((y) < (miny)) ? (miny) : (((y) > (maxy)) ? (maxy) : (y)))
#define ABS(x) ((x) > 0 ? (x) : (-(x)))
#define SIGN_POW2_DIV(x, y) (((x) < 0) ? (-((-(x)) >> (y))) : ((x) >> (y)))
#define CUR_PIC(decoder) (*(PictureBuffer **)&(decoder)->frame)

void h264mp_get_implicit_weights(H264Decoder *decoder)
{
    unsigned *iwt_ofst;
    unsigned char i, j;
    PictureBuffer *pic_buff0, *pic_buff1;
    short dist_scale_factor;
    short tb, td, tx;
    unsigned poc0, poc1;
    unsigned temp0;
    unsigned char num_ref_idx_l0_active, num_ref_idx_l1_active;

    iwt_ofst = (unsigned *)decoder->unknown_364;
    num_ref_idx_l0_active = decoder->slice->num_ref_idx_active[0];
    num_ref_idx_l1_active = decoder->slice->num_ref_idx_active[1];

    for (i = 0; i < num_ref_idx_l0_active; i++) {
        pic_buff0 = decoder->ref_lists[0][i];
        poc0 = pic_buff0->avg_poc;
        for (j = 0; j < num_ref_idx_l1_active; j++) {
            pic_buff1 = decoder->ref_lists[1][j];
            poc1 = pic_buff1->avg_poc;

            if (poc1 != poc0) {
                tb = CUR_PIC(decoder)->poc - poc0;
                tb = CLIP3(-128, 127, tb);
                td = poc1 - poc0;
                td = CLIP3(-128, 127, td);
                tx = (16384 + ABS(SIGN_POW2_DIV(td, 1))) / td;
                dist_scale_factor = CLIP3(-1024, 1023, (((tb * tx) + 32) >> 6));

                if ((!(pic_buff1->is_short_term && pic_buff0->is_short_term)) || ((dist_scale_factor >> 2) < -64) ||
                    ((dist_scale_factor >> 2) > 128)) {
                    temp0 = 0x00200020;
                } else {
                    temp0 = ((dist_scale_factor >> 2) << 16) | (64 - (dist_scale_factor >> 2));
                }
            } else {
                temp0 = 0x00200020;
            }
            iwt_ofst[0] = temp0;
            iwt_ofst[1] = temp0;
            iwt_ofst[2] = temp0;
            iwt_ofst += 3;
        }
    }

    if (decoder->slice->mbaff_frame_flag) {
        unsigned char k;
        int cur_poc = CUR_PIC(decoder)->top_field_order_cnt;
        unsigned *wt_mat = (unsigned *)decoder->unknown_36c;

        for (k = 0; k < 2; k++) {
            for (i = 0; i < (num_ref_idx_l0_active << 1); i++) {
                unsigned short l0_idx;

                l0_idx = (i >= num_ref_idx_l0_active) ? (MAX_REF_BUFS + i - num_ref_idx_l0_active) : (i);
                pic_buff0 = decoder->ref_lists[0][l0_idx];
                poc0 = pic_buff0->poc;
                for (j = 0; j < (num_ref_idx_l1_active << 1); j++) {
                    unsigned short l1_idx;

                    l1_idx = (j >= num_ref_idx_l1_active) ? (MAX_REF_BUFS + j - num_ref_idx_l1_active) : (j);
                    pic_buff1 = decoder->ref_lists[1][l1_idx];
                    poc1 = pic_buff1->poc;
                    if (poc1 != poc0) {
                        tb = cur_poc - poc0;
                        tb = CLIP3(-128, 127, tb);
                        td = poc1 - poc0;
                        td = CLIP3(-128, 127, td);
                        tx = (16384 + ABS(SIGN_POW2_DIV(td, 1))) / td;
                        dist_scale_factor = CLIP3(-1024, 1023, (((tb * tx) + 32) >> 6));

                        if ((!(pic_buff1->is_short_term && pic_buff0->is_short_term)) ||
                            ((dist_scale_factor >> 2) < -64) || ((dist_scale_factor >> 2) > 128)) {
                            temp0 = 0x00200020;
                        } else {
                            temp0 = ((dist_scale_factor >> 2) << 16) | (64 - (dist_scale_factor >> 2));
                        }
                    } else {
                        temp0 = 0x00200020;
                    }
                    *wt_mat++ = temp0;
                }
            }
            cur_poc = CUR_PIC(decoder)->bottom_field_order_cnt;
        }
    }
}

void h264mp_form_pred_weight_matrix(H264Decoder *decoder)
{
    MainSliceHeader *slice;
    unsigned char num_ref_idx_l0_active, num_ref_idx_l1_active;
    unsigned char i, j;
    unsigned *mat_iwt_ofst;
    unsigned short *weight_offset_l0, *weight_offset_l1;
    unsigned temp;

    slice = decoder->slice;
    num_ref_idx_l0_active = slice->num_ref_idx_active[0];
    num_ref_idx_l1_active = slice->num_ref_idx_active[1];

    mat_iwt_ofst = (unsigned *)decoder->unknown_364;

    if (slice->slice_type == 1) {
        for (i = 0; i < num_ref_idx_l0_active; i++) {
            weight_offset_l0 = slice->weights[0][i];
            for (j = 0; j < num_ref_idx_l1_active; j++) {
                weight_offset_l1 = slice->weights[1][j];
                temp = (weight_offset_l0[0] | (weight_offset_l1[0] << 16));
                mat_iwt_ofst[0] = temp;
                temp = (weight_offset_l0[1] | (weight_offset_l1[1] << 16));
                mat_iwt_ofst[1] = temp;
                temp = (weight_offset_l0[2] | (weight_offset_l1[2] << 16));
                mat_iwt_ofst[2] = temp;
                mat_iwt_ofst += 3;
            }
        }
    } else {
        for (i = 0; i < num_ref_idx_l0_active; i++) {
            weight_offset_l0 = slice->weights[0][i];
            temp = (unsigned)weight_offset_l0[0];
            mat_iwt_ofst[0] = temp;
            temp = (unsigned)weight_offset_l0[1];
            mat_iwt_ofst[1] = temp;
            temp = (unsigned)weight_offset_l0[2];
            mat_iwt_ofst[2] = temp;
            mat_iwt_ofst += 3;
        }
    }
}
