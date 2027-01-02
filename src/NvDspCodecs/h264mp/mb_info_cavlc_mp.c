/*
 * H.264 Main macroblock position and neighbours, CAVLC
 *
 * Copyright (C) 2015 The Android Open Source Project
 * Originally developed and contributed by Ittiam Systems Pvt. Ltd, Bangalore
 *
 * Follows ih264d_mb_utils.c of libavc (https://github.com/ittiam-systems/libavc), changed for the DM642 image.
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
#include "../h264/h264_mb.h"
#include "h264mp_types.h"

typedef struct MbNeighbour {
    unsigned char mb_type;
    unsigned char unknown_1;
    unsigned char mb_fld;
} MbNeighbour;

typedef struct {
    unsigned char unknown_0[5];
    unsigned char topmb;
    unsigned char mb_ngbr_availability;
    unsigned char unknown_7;
    unsigned short top_right_avail_mask;
    unsigned short top_left_avail_mask;
    unsigned char unknown_c[4];
    unsigned short mbx;
    unsigned short mby;
    unsigned char mb_field_decoding_flag;
    unsigned char topleft_mb_fld;
    unsigned char topleft_mbtype;
    unsigned char unknown_17[37];
    MbNeighbour *left_mb;
    MbNeighbour *top_mb;
    MbNeighbour *top_right_mb;
    MbNeighbour *unknown_48;
    signed char offset;
} MbPosition;

typedef struct {
    unsigned char unknown_0[164];
    void *scans[4];
} MainScanTables;

typedef struct {
    unsigned char unknown_0[28];
    MbNeighbour *cur_mb;
    unsigned char unknown_20[16];
    union {
        void *table;
        const short (*by_qp)[8];
    } level_scale;
    const short *luma_scale;
    const short *chroma_scale;
    unsigned char unknown_3c[42];
    unsigned char qp_mod_6;
    unsigned char chroma_qp_mod_6;
    unsigned char unknown_68[144];
    void *inv_scan;
    void *dequant_scan;
    unsigned char unknown_100[24];
    const MainScanTables *tables;
    unsigned char unknown_11c[1084];
    MbNeighbour *top_mb_row;
    unsigned char unknown_55c[8];
    unsigned char topleft_mb_fld;
    unsigned char topleft_mbtype;
    unsigned char topleft_mb_fld_bot;
    unsigned char topleft_mbtype_bot;
} MpDecLocal;

unsigned char h264mp_read_bit(Bitstream *bits);

#pragma CODE_SECTION(h264mp_get_mbaff_neighbours, ".text_mbaff")
void h264mp_get_mbaff_neighbours(MpDecLocal *decoder, MbPosition *restrict cur_mb_info, unsigned char cur_mb_fld_dec_flag)
{
    MbNeighbour *left_mb;
    MbNeighbour *top_mb_row;
    MbNeighbour *top_right_mb;
    MbNeighbour *curmb;
    MbNeighbour *top_mb;
    const unsigned char topmb = cur_mb_info->topmb;
    const unsigned char bot_mb = 1 - topmb;
    int mb_x = cur_mb_info->mbx;

    top_mb_row = decoder->top_mb_row + mb_x * 2;
    curmb = decoder->cur_mb;
    left_mb = curmb - 2;
    if (bot_mb && (left_mb->mb_fld != cur_mb_info->mb_field_decoding_flag))
        left_mb--;
    cur_mb_info->offset = 0;

    if ((cur_mb_fld_dec_flag == 0) && bot_mb) {
        MbNeighbour *topleft_mb;
        top_mb = curmb - 1;
        topleft_mb = curmb - 3;
        if (topleft_mb->mb_fld)
            topleft_mb++;
        cur_mb_info->topleft_mb_fld = topleft_mb->mb_fld;
        cur_mb_info->topleft_mbtype = topleft_mb->mb_type;
    } else {
        cur_mb_info->offset = 4;
        top_mb = top_mb_row + 1;
        top_right_mb = top_mb + 2;
        cur_mb_info->topleft_mb_fld = decoder->topleft_mb_fld_bot;
        cur_mb_info->topleft_mbtype = decoder->topleft_mbtype_bot;
        if (topmb && cur_mb_fld_dec_flag) {
            if (top_mb_row[1].mb_fld) {
                top_mb = top_mb_row;
                cur_mb_info->offset = 0;
            }
            top_right_mb -= top_right_mb->mb_fld ? 1 : 0;
            if (cur_mb_info->topleft_mb_fld) {
                cur_mb_info->topleft_mb_fld = decoder->topleft_mb_fld;
                cur_mb_info->topleft_mbtype = decoder->topleft_mbtype;
            }
        }
    }

    if (topmb) {
        decoder->topleft_mb_fld = top_mb_row->mb_fld;
        decoder->topleft_mbtype = top_mb_row->mb_type;
        if (cur_mb_fld_dec_flag) {
            decoder->level_scale.table = decoder->tables->scans[3];
            decoder->inv_scan = decoder->tables->scans[1];
            decoder->dequant_scan = decoder->tables->scans[1];
        } else {
            decoder->level_scale.table = decoder->tables->scans[2];
            decoder->inv_scan = decoder->tables->scans[0];
            decoder->dequant_scan = decoder->tables->scans[0];
        }
        decoder->luma_scale = decoder->level_scale.by_qp[decoder->qp_mod_6];
        decoder->chroma_scale = decoder->level_scale.by_qp[decoder->chroma_qp_mod_6];
    } else {
        top_mb_row++;
        decoder->topleft_mb_fld_bot = top_mb_row->mb_fld;
        decoder->topleft_mbtype_bot = top_mb_row->mb_type;
    }

    cur_mb_info->left_mb = left_mb;
    cur_mb_info->top_mb = top_mb;
    cur_mb_info->top_right_mb = top_right_mb;
    cur_mb_info->unknown_48 = top_mb_row;
}

int h264mp_get_mb_info_cavlc_nonmbaff(H264Decoder *decoder, const unsigned short cur_mb_address, MbPosition *restrict cur_mb_info,
                                      unsigned mbskip_run)
{
    unsigned short top_right_mask;
    unsigned char topleft_mbtype;
    MbNeighbour *top_mb_row;
    MbNeighbour *cur_mb;
    MbNeighbour *top_mb;
    short prev_slice_mbx;
    unsigned short top_left_mask;
    unsigned short mb_y;
    unsigned short mb_x;
    unsigned short frm_width_in_mb;
    unsigned char mb_ngbr_avail;

    frm_width_in_mb = decoder->width_in_mbs;
    mb_y = decoder->mb_y;
    prev_slice_mbx = decoder->prev_slice_mbx;
    cur_mb = decoder->cur_mb + 1;
    decoder->cur_mb = cur_mb;
    mb_ngbr_avail = 0;
    top_right_mask = 0x5750;
    top_left_mask = 0xEEE0;
    mb_x = decoder->mb_x;

    mb_x++;
    if (mb_x == frm_width_in_mb) {
        mb_x = 0;
        mb_y++;
    }
    if (mb_y > decoder->prev_slice_mby) {
        if (mb_y > (decoder->prev_slice_mby + 1))
            prev_slice_mbx = -1;
        if (mb_x > prev_slice_mbx) {
            mb_ngbr_avail |= 4;
            top_right_mask |= 7;
            top_left_mask |= 14;
        }
        if ((mb_x > (prev_slice_mbx - 1)) && (mb_x != (frm_width_in_mb - 1))) {
            mb_ngbr_avail |= 8;
            top_right_mask |= 8;
        }
        if (mb_x > (prev_slice_mbx + 1)) {
            mb_ngbr_avail |= 2;
            top_left_mask |= 1;
        }
        prev_slice_mbx = -1;
    }
    cur_mb_info->topmb = 1;
    if (mb_x > (prev_slice_mbx + 1)) {
        mb_ngbr_avail |= 1;
        top_left_mask |= 0x1110;
    }
    top_mb_row = (MbNeighbour *)decoder->unknown_558;
    cur_mb_info->mbx = mb_x;
    top_mb = top_mb_row + mb_x;
    cur_mb_info->mby = mb_y;
    cur_mb_info->top_right_avail_mask = top_right_mask;
    topleft_mbtype = decoder->topleft_mbtype;
    decoder->topleft_mbtype = top_mb->mb_type;
    cur_mb_info->unknown_48 = top_mb;
    ((unsigned char *)decoder->slice_map)[(int)((mb_y + 1) * (frm_width_in_mb + 2)) + (mb_x + 1)] = 1;
    decoder->sub_mb_offset += 16;
    cur_mb_info->top_mb = top_mb;
    cur_mb_info->top_right_mb = top_mb + 1;
    decoder->mb_y = mb_y;
    decoder->mb_x = mb_x;
    cur_mb_info->left_mb = cur_mb - 1;
    decoder->mb_ngbr_availability = mb_ngbr_avail;
    cur_mb->mb_fld = decoder->cur_mb_fld_dec_flag;
    cur_mb_info->topleft_mbtype = topleft_mbtype;
    cur_mb_info->mb_ngbr_availability = mb_ngbr_avail;
    cur_mb_info->mb_field_decoding_flag = decoder->cur_mb_fld_dec_flag;
    cur_mb_info->top_left_avail_mask = top_left_mask;
    return 0;
}

int h264mp_get_mb_info_cavlc_mbaff(H264Decoder *decoder, const unsigned short cur_mb_address, MbPosition *restrict cur_mb_info,
                                   int mbskip_run)
{
    unsigned short mb_x;
    unsigned short mb_y;
    unsigned char mb_ngbr_avail = 0;
    unsigned short frm_width_in_mb = decoder->width_in_mbs;
    unsigned char top_mb = 1 - (cur_mb_address & 1);
    short prev_slice_mbx = decoder->prev_slice_mbx;
    unsigned char cur_mb_field = 0;
    unsigned short top_right_mask = 0x5750;
    unsigned short top_left_mask = 0xEEE0;
    MbNeighbour *cur_mb;
    mb_x = decoder->mb_x;
    mb_y = decoder->mb_y;
    decoder->cur_mb++;
    cur_mb = decoder->cur_mb;

    if (top_mb) {
        mb_x++;
        if (mb_x == frm_width_in_mb) {
            mb_x = 0;
            mb_y += 2;
        }
        if (mb_y > decoder->prev_slice_mby) {
            if (mb_y > (decoder->prev_slice_mby + 2))
                prev_slice_mbx = -1;

            if (mb_x > prev_slice_mbx) {
                mb_ngbr_avail |= 4;
                cur_mb_field = ((MbNeighbour *)decoder->unknown_558)[mb_x << 1].mb_fld;
                top_right_mask |= 7;
                top_left_mask |= 14;
            }

            if ((mb_x > (prev_slice_mbx - 1)) && (mb_x != (frm_width_in_mb - 1))) {
                mb_ngbr_avail |= 8;
                top_right_mask |= 8;
            }

            if (mb_x > (prev_slice_mbx + 1)) {
                mb_ngbr_avail |= 2;
                top_left_mask |= 1;
            }
            prev_slice_mbx = -1;
        }
        if (mb_x > (prev_slice_mbx + 1)) {
            mb_ngbr_avail |= 1;
            cur_mb_field = cur_mb[-2].mb_fld;
            top_left_mask |= 0x1110;
        }
        if (mbskip_run <= 1)
            cur_mb_field = h264mp_read_bit(decoder->bits);

        decoder->cur_mb_fld_dec_flag = cur_mb_field;
        decoder->top_left_mask = top_left_mask;
        decoder->top_right_mask = top_right_mask;
    } else {
        mb_ngbr_avail = decoder->mb_ngbr_availability;
        cur_mb_field = decoder->cur_mb_fld_dec_flag;
        top_left_mask = decoder->top_left_mask;
        top_right_mask = decoder->top_right_mask;

        if (!cur_mb_field) {
            mb_ngbr_avail |= 4;
            top_right_mask |= 7;
            top_left_mask |= 14;
            mb_ngbr_avail &= 0xF7;
            top_right_mask &= (unsigned short)(~8);

            if (mb_ngbr_avail & 1) {
                mb_ngbr_avail |= 2;
                top_left_mask |= 0x1110;
                top_left_mask |= 1;
            }
        }
    }

    ((unsigned char *)decoder->slice_map)[(unsigned)((mb_y + !top_mb + 1) * (frm_width_in_mb + 2)) + mb_x + 1] = 1;
    decoder->mb_y = mb_y;
    decoder->mb_x = mb_x;
    cur_mb_info->mbx = mb_x;
    cur_mb_info->mby = mb_y;
    cur_mb_info->topmb = top_mb;
    decoder->sub_mb_offset += 16;
    decoder->mb_ngbr_availability = mb_ngbr_avail;
    cur_mb_info->mb_ngbr_availability = mb_ngbr_avail;
    cur_mb_info->mb_field_decoding_flag = cur_mb_field;
    cur_mb_info->top_left_avail_mask = top_left_mask;
    cur_mb_info->top_right_avail_mask = top_right_mask;
    decoder->cur_mb->mb_fld = cur_mb_field;
    h264mp_get_mbaff_neighbours((MpDecLocal *)decoder, cur_mb_info, cur_mb_field);
    return 0;
}
