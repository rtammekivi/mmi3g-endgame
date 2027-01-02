/*
 * H.264 Baseline inter prediction
 *
 * Copyright (C) 2015 The Android Open Source Project
 * Originally developed and contributed by Ittiam Systems Pvt. Ltd, Bangalore
 *
 * Follows ih264d_inter_pred.c of libavc (https://github.com/ittiam-systems/libavc), changed for the DM642 image.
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

#include "h264_decoder.h"

typedef struct {
    unsigned char *luma_ref;
    unsigned char luma_x;
    unsigned char luma_frac;
    signed char width;
    signed char height;
    unsigned char luma_stride;
    signed char width_5;
    signed char height_5;
    unsigned char dst_x;
    unsigned char *chroma_ref;
    unsigned char chroma_x;
    unsigned char chroma_frac_x;
    unsigned char chroma_width;
    unsigned char chroma_height;
    unsigned char chroma_stride;
    unsigned char unknown_15;
    signed char chroma_y;
    unsigned char dst_y;
} InterPart;

typedef void (*CopyBlock)(unsigned char *src, unsigned char *dst, int width, int height, int src_stride, int dst_stride);

void h264bp_mc_luma_half_v(unsigned char *src, unsigned char *dst, int width, int height, int src_stride, int dst_stride);
void h264bp_mc_luma_half_h(unsigned char *src, unsigned char *dst, int width, int height, int src_stride, int dst_stride);
void h264bp_mc_luma_centre_v(unsigned char *src, short *temp, unsigned char *dst, int width_5, int height, int width, int src_stride, int dst_stride);
void h264bp_mc_luma_centre_h(unsigned char *src, short *temp, unsigned char *dst, int width, int height_5, int height, int src_stride, int dst_stride);
void h264bp_mc_average(unsigned char *a, unsigned char *b, unsigned char *dst, int width, int height, int a_stride, int b_stride, int dst_stride);
void h264bp_mc_average_intermediate(unsigned char *a, short *temp, unsigned char *dst, int width, int height, int a_stride, int b_stride);
void h264bp_mc_chroma(unsigned char *cr, unsigned char *cb, unsigned char *dst_cr, unsigned char *dst_cb, unsigned char frac_x, unsigned char frac_y, int width, int height, int src_stride, int dst_stride);

void h264bp_inter_predict(H264Decoder *decoder, InterPart *restrict part)
{
    unsigned char *temp = (unsigned char *)decoder->unknown_27c;
    unsigned char *temp2 = temp + 256;
    short *temp16 = (short *)decoder->unknown_27c;
    unsigned char *luma = decoder->dst_y;
    unsigned char *cb = decoder->dst_cb;
    unsigned char *cr = decoder->dst_cr;
    unsigned short luma_stride = decoder->batch_luma_stride;
    unsigned short chroma_stride = decoder->batch_chroma_stride;
    unsigned short done;

    for (done = 0; done < 256;) {
        unsigned char *dst_cb;
        unsigned char *src;
        unsigned char *dst_cr;
        unsigned char height;
        unsigned char frac_y;
        int offset;
        unsigned short stride;
        unsigned char frac_x;
        unsigned char *dst;
        int frac;
        unsigned char width;
        short y = part->dst_y;

        offset = (chroma_stride * y + part->dst_x) * 2;
        src = part->luma_ref + part->luma_x;
        stride = part->luma_stride;
        dst = luma + 4 * (part->dst_x + luma_stride * y);
        dst_cb = cb + offset;
        width = part->width;
        dst_cr = cr + offset;
        height = part->height;
        frac = part->luma_frac;
        frac_x = frac & 3;
        frac_y = frac >> 2;
        switch (frac) {
        case 0:
            ((CopyBlock *)decoder)[289 + (width > 4)](src, dst, width, height, stride, luma_stride);
            break;
        case 2:
            h264bp_mc_luma_half_h(src, dst, width, height, stride, luma_stride);
            break;
        case 1:
        case 3:
            h264bp_mc_luma_half_h(src, temp, width, height, stride, 16);
            h264bp_mc_average(src + (frac_x >> 1) + 2, temp, dst, width, height, stride, 16, luma_stride);
            break;
        case 8:
            h264bp_mc_luma_half_v(src, dst, width, height, stride, luma_stride);
            break;
        case 10:
            h264bp_mc_luma_centre_h(src, temp16, dst, width, part->height_5, height, stride, luma_stride);
            break;
        case 9:
        case 11:
            h264bp_mc_luma_centre_v(src, temp16, dst, part->width_5, height, width, stride, luma_stride);
            h264bp_mc_average_intermediate(dst, temp16 + (frac_x >> 1) + 2, dst, width, height, luma_stride, luma_stride);
            break;
        case 4:
        case 12:
            h264bp_mc_luma_half_v(src, temp, width, height, stride, 16);
            src += ((frac_y >> 1) + 2) * stride;
            h264bp_mc_average(src, temp, dst, width, height, stride, 16, luma_stride);
            break;
        case 6:
        case 14:
            h264bp_mc_luma_centre_h(src, temp16, dst, width, part->height_5, height, stride, luma_stride);
            h264bp_mc_average_intermediate(dst, temp16 + ((frac_y >> 1) + 2) * 24, dst, width, height, luma_stride, luma_stride);
            break;
        case 5:
        case 7:
        case 13:
        case 15:
            h264bp_mc_luma_half_v(part->luma_ref + (part->luma_x + (frac_x >> 1)) + 2, temp, width, height, stride, 16);
            h264bp_mc_luma_half_h(src + ((frac_y >> 1) + 2) * stride, temp2, width, height, stride, 16);
            h264bp_mc_average(temp, temp2, dst, width, height, 16, 16, luma_stride);
            break;
        }
        {
            unsigned short plane;
            int c_frac = part->chroma_frac_x;
            unsigned char c_dx, c_dy;

            plane = part->chroma_stride * (unsigned)part->chroma_y;
            c_dx = c_frac & 7;
            c_dy = c_frac >> 3;
            h264bp_mc_chroma(part->chroma_ref + (part->chroma_x + plane), part->chroma_ref + part->chroma_x, dst_cr, dst_cb, c_dx, c_dy,
                             part->chroma_width, part->chroma_height, part->chroma_stride, chroma_stride);
        }
        done += width * height;
        part++;
    }
}
