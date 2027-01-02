/*
 * H.264 Main inter prediction and block copy helpers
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

typedef struct {
    unsigned char *dst_cr;
    unsigned char *dst;
    unsigned char *buf;
    unsigned short dst_stride;
    unsigned char align;
    unsigned char frac;
    unsigned char width;
    unsigned char height;
    unsigned char is_bipred;
    unsigned char weight_mode;
    unsigned char ref_stride;
    signed char ref_width;
    signed char ref_height;
    signed char pad;
} PadBlock;

typedef struct {
    unsigned char unknown_0[77];
    unsigned char is_field;
} InterMbInfo;

void h264mp_copy_block(const unsigned char *src, unsigned char *dst, int width, int height, int src_stride, int dst_stride);
void h264mp_mc_average_intermediate(unsigned char *dst, const short *tmp, unsigned char *src, int width, int height, int a_stride, int b_stride);
void h264mp_mc_average(const unsigned char *src1, const unsigned char *src2, unsigned char *dst, int width, int height, int src1_stride, int src2_stride, int dst_stride);
void h264mp_mc_luma_centre_h(const unsigned char *src, short *tmp, unsigned char *dst, int width, int ref_height, int height, int ref_stride, int dst_stride);
void h264mp_mc_luma_centre_v(const unsigned char *src, short *tmp, unsigned char *dst, int ref_width, int height, int width, int ref_stride, int dst_stride);
void h264mp_mc_luma_half_h(const unsigned char *src, unsigned char *dst, int width, int height, int src_stride, int dst_stride);
void h264mp_mc_luma_half_v(const unsigned char *src, unsigned char *dst, int width, int height, int src_stride, int dst_stride);
void h264mp_mc_bi_average(unsigned char *y0, unsigned char *cr0, unsigned char *y1, unsigned char *cr1,
                          unsigned char *cb0, int y_stride, unsigned char *cb1, int tmp_y_stride,
                          int c_stride, int tmp_c_stride, signed char w, signed char h);
void h264mp_mc_chroma(const unsigned char *cr, const unsigned char *cb, unsigned char *dst_cr, unsigned char *dst_cb,
                      unsigned char dx, unsigned char dy, int width, int height, int ref_stride, int dst_stride);
void fn_808f06d0(PadBlock *pred, unsigned char *dst_y, unsigned char *dst_cb, unsigned char *dst_cr,
                 InterMbInfo *mb, int y_stride, int c_stride, int pass);
void fn_808f09a0(PadBlock *pred0, PadBlock *pred1, unsigned short dims, unsigned char *y0, unsigned char *cb0,
                 unsigned char *cr0, unsigned int y_strides, unsigned int c_strides, unsigned short log2_wd,
                 unsigned int cr_strides);
void fn_808f0d80(PadBlock *pred0, int y_stride, int width, int height, PadBlock *pred_c, unsigned short log2_wd,
                 int c_stride);

void fn_80908220(PadBlock *block, int two_planes)
{
    if (two_planes == 1) {
        signed char height = block->ref_height;
        unsigned char width = block->ref_stride >> 2;
        signed char pad = block->pad;
        unsigned short plane_words = height * width;
        int pad_words = pad * width;
        unsigned *src;
        unsigned *dst = (unsigned *)block->buf;
        unsigned *src2;
        unsigned *dst2;
        unsigned char j;

        dst2 = dst + plane_words;
        src = dst - pad_words;
        src2 = dst2 - pad_words;
        if (pad < 0) {
            pad = -pad;
        } else {
            src = dst + (height - 1) * width - pad_words;
            dst = dst + (height - pad) * width;
            src2 = dst2 + (height - 1) * width - pad_words;
            dst2 = dst2 + (height - pad) * width;
        }
        for (; pad > 0; pad--) {
            for (j = 0; j < width; j++) {
                *dst++ = src[j];
                *dst2++ = src2[j];
            }
        }
    } else {
        signed char pad = block->pad;
        unsigned char width = block->ref_stride >> 2;
        unsigned *src;
        unsigned *dst = (unsigned *)block->buf;
        int pad_words = pad * width;
        unsigned char j;

        src = dst - pad_words;
        if (pad < 0) {
            pad = -pad;
        } else {
            signed char height = block->ref_height;
            src = dst + (height - 1) * width - pad_words;
            dst = dst + (height - pad) * width;
        }
        for (; pad > 0; pad--) {
            for (j = 0; j < width; j++)
                *dst++ = src[j];
        }
    }
}

void fn_809083dc(const unsigned char *source, unsigned char *target, int source_stride, int width, int height)
{
    int i;

    for (; height; height--) {
        for (i = width; i; i--)
            *target++ = *source++;
        source += source_stride - width;
    }
}

void h264mp_average_chroma(const unsigned char *cb, unsigned char *cb_out, const unsigned char *cr,
                           unsigned char *cr_out, int dx, int dy, int width, int height, int stride, int target_stride)
{
    const unsigned char *cb_below = cb;
    int right = dx != 0;
    int i, j;
    const unsigned char *cr_below = cr;
    int target_skip;
    unsigned short skip;

    if (dy) {
        cb_below = cb + stride;
        cr_below = cr + stride;
    }
    skip = stride - width;
    target_skip = target_stride - width;
    for (j = height; j; j--) {
        for (i = width; i; i--) {
            *cb_out++ = (cb[0] + cb[right] + cb_below[0] + cb_below[right] + 2) >> 2;
            *cr_out++ = (cr[0] + cr[right] + cr_below[0] + cr_below[right] + 2) >> 2;
            cb++;
            cr++;
            cb_below++;
            cr_below++;
        }
        cb += skip;
        cb_below += skip;
        cr += skip;
        cr_below += skip;
        cb_out += target_skip;
        cr_out += target_skip;
    }
}

#pragma CODE_SECTION(h264mp_inter_predict, ".text_inter")
void h264mp_inter_predict(PadBlock *restrict pred, unsigned char *tmp, unsigned short luma_stride, unsigned short chroma_stride,
                          unsigned char *ref_buf, unsigned short log2_wd, InterMbInfo *mb)
{
    unsigned char width;
    PadBlock *pred0;
    PadBlock *pred_c;
    unsigned char *dst_cr;
    unsigned char pass;
    unsigned short pixels;
    int dest_wd_uv;
    unsigned char *tmp2;
    unsigned char ref_stride_y;
    unsigned char c_width;
    unsigned char c_height;
    PadBlock *pred1;
    unsigned char *dst_cb;
    unsigned char ref_stride_uv;
    unsigned char *dst_y;
    int dest_wd_y;
    unsigned char *src;
    unsigned dst_stride;
    unsigned char dx;
    unsigned char dy;
    unsigned char height;

    tmp2 = tmp + 256;
    for (pixels = 0; pixels < 256;) {
        const unsigned char is_bipred = pred->is_bipred;
        for (pass = 0; pass <= is_bipred; pass++) {
            src = pred->buf + pred->align;
            ref_stride_y = pred->ref_stride;
            height = pred->height;
            width = pred->width;
            dx = pred->frac;
            dy = dx >> 2;
            dx &= 3;
            if (pass == 0) {
                luma_stride = pred->dst_stride;
                dst_stride = pred->dst_stride;
                dest_wd_y = dst_stride;
                dst_y = pred->dst;
                pred0 = pred;
            } else {
                dst_y = ref_buf;
                pred1 = pred;
                dest_wd_y = 16;
                dst_stride = 16;
                pred->dst = dst_y;
            }
            if (pred->pad)
                fn_80908220(pred, 0);
            switch (pred->frac) {
            case 0:
                h264mp_copy_block(src, dst_y, width, height, ref_stride_y, dst_stride);
                break;
            case 2:
                h264mp_mc_luma_half_h(src, dst_y, width, height, ref_stride_y, dst_stride);
                break;
            case 1:
            case 3:
                h264mp_mc_luma_half_h(src, tmp, width, height, ref_stride_y, 16);
                h264mp_mc_average(src + (dx >> 1) + 2, tmp, dst_y, width, height, ref_stride_y, 16, dst_stride);
                break;
            case 8:
                h264mp_mc_luma_half_v(src, dst_y, width, height, ref_stride_y, dst_stride);
                break;
            case 4:
            case 12:
                h264mp_mc_luma_half_v(src, tmp, width, height, ref_stride_y, 16);
                src += ((dy >> 1) + 2) * ref_stride_y;
                h264mp_mc_average(src, tmp, dst_y, width, height, ref_stride_y, 16, dst_stride);
                break;
            case 10:
                h264mp_mc_luma_centre_h(src, (short *)tmp, dst_y, width, pred->ref_height, height, ref_stride_y, dst_stride);
                break;
            case 9:
            case 11:
                h264mp_mc_luma_centre_v(src, (short *)tmp, dst_y, pred->ref_width, height, width, ref_stride_y, dst_stride);
                h264mp_mc_average_intermediate(dst_y, (short *)tmp + (dx >> 1) + 2, dst_y, width, height, dst_stride, dst_stride);
                break;
            case 6:
            case 14:
                h264mp_mc_luma_centre_h(src, (short *)tmp, dst_y, width, pred->ref_height, height, ref_stride_y, dst_stride);
                h264mp_mc_average_intermediate(dst_y, (short *)tmp + ((dy >> 1) + 2) * 24, dst_y, width, height, dst_stride, dst_stride);
                break;
            case 5:
            case 7:
            case 13:
            case 15:
                h264mp_mc_luma_half_v(src + (dx >> 1) + 2, tmp, width, height, ref_stride_y, 16);
                h264mp_mc_luma_half_h(src + ((dy >> 1) + 2) * ref_stride_y, tmp2, width, height, ref_stride_y, 16);
                h264mp_mc_average(tmp, tmp2, dst_y, width, height, 16, 16, dst_stride);
                break;
            }
            pred++;
            {
                unsigned short plane_size;
                unsigned c_dx, c_dy;

                plane_size = pred->ref_stride * (unsigned)pred->ref_height;
                if (pred->pad)
                    fn_80908220(pred, 1);
                ref_stride_uv = pred->ref_stride;
                c_height = pred->height;
                c_width = pred->width;
                c_dx = pred->frac;
                c_dy = c_dx >> 3;
                c_dx &= 7;
                if (pass == 0) {
                    dst_cb = pred->dst;
                    dst_cr = pred->dst_cr;
                    chroma_stride = pred->dst_stride;
                    dst_stride = chroma_stride;
                    dest_wd_uv = chroma_stride;
                    pred_c = pred;
                } else {
                    dst_cb = tmp;
                    dst_cr = tmp2;
                    dest_wd_uv = 16;
                    dst_stride = 16;
                    pred->dst = dst_cb;
                    pred->dst_cr = dst_cr;
                }
                h264mp_mc_chroma(pred->buf + pred->align + plane_size, pred->buf + pred->align, dst_cr, dst_cb,
                                 c_dx, c_dy, c_width, c_height, ref_stride_uv, dst_stride);
                pred++;
                if (1 == mb->is_field) {
                    if (pred[1].pad)
                        fn_80908220(pred + 1, 1);
                    fn_808f06d0(pred, dst_y, dst_cb, dst_cr, mb, dest_wd_y, dest_wd_uv, pass);
                    pred += 2;
                }
            }
        }
        if (pass != 0)
            ref_stride_y = 16;
        pixels += width * height;
        if ((is_bipred != 0) || (pred0->weight_mode != 0)) {
            switch (pred0->weight_mode) {
            case 0:
                h264mp_mc_bi_average(pred0->dst, pred_c->dst_cr, dst_y, dst_cr, pred_c->dst, luma_stride, dst_cb,
                                     ref_stride_y, chroma_stride, dst_stride, c_width, c_height);
                break;
            case 1:
                fn_808f0d80(pred0, luma_stride, width, height, pred_c, log2_wd, chroma_stride);
                break;
            case 2:
                fn_808f09a0(pred0, pred1, (unsigned short)((height << 8) | width), pred0->dst, pred0[1].dst,
                            pred0[1].dst_cr, _pack2(ref_stride_y, luma_stride), _pack2(dst_stride, chroma_stride),
                            log2_wd, _pack2(chroma_stride, luma_stride));
                break;
            }
        }
    }
}
