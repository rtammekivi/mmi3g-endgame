#include "h264_conceal.h"
#include "h264_slice.h"

#define NOT_DECODED 0xffff
#define FRACTION_BITS 2
#define MAP_STRIDE(width) ((unsigned short)(((width) >> 4) + 2))

void *memcpy(void *target, const void *source, unsigned size);

void fn_809227c0(int index, unsigned short column, unsigned short row, int columns, unsigned short rows, MbCounts *counts, FrameState *frame, int width, ConcealBuffers *area, void *dma)
{
    unsigned short y;
    unsigned short x;
    unsigned stride;
    unsigned char *source;
    unsigned char *target;
    unsigned short skip;

    y = row * 4;
    x = column * 2;
    stride = width + 2;
    skip = width + 2 - columns;
    source = area->work.unknown_38[index];
    fn_807d9a00(dma, rows);
    fn_807d9a20(dma, skip * sizeof(MbCounts));
    decoder_dma_start(dma, source, counts + (y * stride + x), (unsigned short)columns * sizeof(MbCounts) >> 2);
    target = frame->luma;
    source = area->luma[index];
    stride = frame->luma_stride;
    target += y * 16 * stride;
    target += x * 16;
    fn_807d9a00(dma, rows * 16);
    fn_807d9a20(dma, stride - columns * 16);
    decoder_dma_start(dma, source, target, (unsigned)(columns * 16) >> 2);
    stride = frame->chroma_stride;
    target = frame->cb;
    target += x * 8;
    target += y * 8 * stride;
    source = area->work.cb[index];
    fn_807d9a00(dma, rows * 8);
    fn_807d9a20(dma, stride - columns * 8);
    decoder_dma_start(dma, source, target, columns * 8u >> 2);
    target = frame->cr;
    decoder_dma_start(dma, area->work.cr[index], target + (x * 8 + y * 8 * stride), columns * 8u >> 2);
}

void fn_80922a20(int index, unsigned short column, unsigned short row, int columns, unsigned short rows, const MbCounts *counts, int *frame_luma_counts, const FrameState *frame, int width, ConcealBuffers *area, void *dma)
{
    const unsigned char *source;
    unsigned short skip;
    unsigned short y;
    unsigned words;
    unsigned offset;
    unsigned short x;
    unsigned stride;

    y = row * 4;
    x = column * 2;
    stride = width + 2;
    skip = stride - columns;
    fn_807d9a00(dma, rows);
    fn_807d9a60(dma, skip * sizeof(MbCounts));
    decoder_dma_start(dma, &counts[x + y * stride], area->work.unknown_38[index], (unsigned short)columns * sizeof(MbCounts) >> 2);
    source = frame->luma;
    words = columns * 16;
    stride = frame->luma_stride;
    offset = y * 16 * stride + x * 16;
    fn_807d9a00(dma, rows * 16);
    fn_807d9a60(dma, stride - words);
    source += offset;
    decoder_dma_start(dma, source, area->luma[index], words >> 2);
    source = frame->cb;
    words = columns * 8;
    stride = frame->chroma_stride;
    offset = y * 8 * stride + x * 8;
    fn_807d9a00(dma, rows * 8);
    fn_807d9a60(dma, stride - words);
    decoder_dma_start(dma, source + offset, area->work.cb[index], words >> 2);
    source = frame->cr;
    decoder_dma_start(dma, source + (x * 8 + y * 8 * stride), area->work.cr[index], words >> 2);
    area->work.start_dma(dma);
}

void fn_80922c88(int index, const BlockMotion *motion, unsigned char block_width, unsigned char block_height, unsigned short x, unsigned short y, int width, int height, const FrameState *references, ConcealBuffers *area, unsigned char unused, void *dma)
{
    unsigned short left;
    unsigned short right;
    unsigned rest;
    unsigned offset;
    int stride;
    short column;
    short line;
    short mv_y;
    short mv_x;
    const unsigned char *luma;
    unsigned char *target;
    ConcealBlock *block;
    unsigned short luma_stride;
    int count;
    unsigned short chroma_stride;
    int position;
    unsigned char i;

    luma_stride = references[motion->ref_idx].luma_stride;
    count = area->fetched_count;
    chroma_stride = references[motion->ref_idx].chroma_stride;
    position = area->fetched_bytes;
    for (i = 0; i < 4; i++, motion++) {
        target = area->work.unknown_20[index];
        block = (ConcealBlock *)area->work.unknown_28[index];
        luma = references[motion->ref_idx].luma;
        mv_y = motion->mv[1];
        mv_x = motion->mv[0];
        fn_807d9a00(dma, block_height + 2);
        column = x + (mv_x >> FRACTION_BITS) + (i & 1) * 8;
        line = y + (i >> 1) * 8 + (mv_y >> FRACTION_BITS);
        column = column < -20 ? -20 : (column >= width ? width - 1 : column);
        line = line < -20 ? -20 : (line < height ? line : height - 1);
        offset = luma_stride * line + column;
        rest = offset & 3;
        if (rest) {
            left = rest;
            right = 4 - rest;
        } else {
            left = 4;
            right = 4;
        }
        fn_807d9a60(dma, luma_stride - block_width - left - right);
        stride = block_width + left + right;
        target += position;
        luma += offset;
        luma -= left;
        luma -= luma_stride;
        decoder_dma_start(dma, luma, target, stride >> 2);
        block += (unsigned short)count;
        block->width = block_width;
        block->height = block_height;
        block->luma = target + stride + left;
        block->luma_stride = stride;
        target = area->work.unknown_20[index];
        luma = references[motion->ref_idx].cb;
        fn_807d9a00(dma, block_height >> 1);
        offset = chroma_stride * (line >> 1) + (column >> 1);
        rest = offset & 3;
        left = rest;
        right = 4 - rest;
        fn_807d9a60(dma, chroma_stride - (block_width >> 1) - left - right);
        position = position + (short)(block_height + 2) * (short)stride;
        stride = (block_width >> 1) + left + right;
        target += position;
        decoder_dma_start(dma, (void *)((offset - left) + (unsigned)luma), target, stride >> 2);
        block->chroma = target + left;
        target += (block_height >> 1) * stride;
        decoder_dma_start(dma, (void *)((offset - left) + (unsigned)references[motion->ref_idx].cr), target, stride >> 2);
        block->chroma_width = block_width >> 1;
        block->chroma_rows = block_height >> 1;
        position = position + (unsigned short)block_height * (short)stride;
        count = (unsigned short)(count + 1);
        block->chroma_stride = stride;
        area->fetched_bytes = position;
        area->fetched_count = count;
    }
    area->work.start_dma(dma);
}

void fn_809231ac(int index, unsigned short column, unsigned short row, int columns, int rows, const BlockMotion *source, int width, BlockMotion *target, ConcealBuffers *area, void *dma)
{
    unsigned short x = column * 2;
    unsigned short y = row * 4;
    unsigned stride;
    int blocks;

    fn_807d9a00(dma, rows + 2);
    stride = width * 16;
    fn_807d9a60(dma, (stride - 16 * columns) * 8);
    blocks = columns * 16 + 32;
    decoder_dma_start(dma, &source[(y - 1) * (width * 16 + 32) + x * 16 - 16], target, blocks * 8u >> 2);
    area->work.start_dma(dma);
}

void fn_809232b8(int index, unsigned short column, unsigned short row, unsigned short columns, unsigned short rows, unsigned width, int height, const unsigned short *slice_map, PictureBuffer *reference, unsigned char num_references, ConcealBuffers *area, void **dma)
{
    BlockMotion motion[4];
    const unsigned short *map;
    unsigned short map_stride;
    unsigned short mb_x;
    unsigned short mb_y;
    int skip;
    unsigned char mb;
    unsigned char i;
    unsigned char j;

    mb_x = column * 2;
    mb_y = row * 4;
    map_stride = MAP_STRIDE(width);
    map = &slice_map[mb_y * MAP_STRIDE(width) + mb_x];
    skip = map_stride - columns;
    area->fetched_count = 0;
    area->fetched_bytes = 0;
    mb = 0;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < columns; j++) {
            if (*map++ == NOT_DECODED) {
                h264bp_conceal_motion(j, i, mb_x, mb_y, slice_map, map_stride, motion, (BlockMotion *)area->work.unknown_40[index], columns);
                fn_80922c88(index, motion, 8, 8, (mb_x + j) * 16, (mb_y + i) * 16, width, height, (const FrameState *)reference, area, mb, dma[columns * i + j]);
                mb++;
            }
        }
        map += skip;
    }
}

void h264bp_advance_mb(unsigned short *mb_x, unsigned short *mb_y, int width, int count)
{
    int sum = *mb_x + count;
    unsigned short x = sum;
    unsigned short wrapped = sum - width;
    int next_row = x >= width;

    *mb_y += next_row;
    if (!next_row)
        wrapped = x;
    *mb_x = wrapped;
}

void h264bp_copy_rows(const unsigned char *source, unsigned char *target, int rows, unsigned columns, int source_stride, int target_stride)
{
    unsigned short target_skip = target_stride - columns;
    unsigned short source_skip = source_stride - columns;
    unsigned i;

    for (; rows; rows--) {
        for (i = columns; i; i--)
            *target++ = *source++;
        target += target_skip;
        source += source_skip;
    }
}

void fn_80923568(int index, unsigned short column, unsigned short row, unsigned short columns, unsigned short rows,
                 unsigned width, unsigned height, const unsigned short *slice_map, ConcealBuffers *area, void **dma)
{
    unsigned short mb_x = column * 2;
    unsigned short mb_y = row * 4;
    unsigned short map_stride = (width >> 4) + 2;
    unsigned char *cr = area->work.cr[index];
    unsigned char *cb = area->work.cb[index];
    const unsigned short *map = &slice_map[map_stride * mb_y + mb_x];
    unsigned char *luma = area->luma[index];
    unsigned short block = 0;
    unsigned short luma_stride = columns * 16;
    unsigned short chroma_stride = columns * 8;
    unsigned char i;
    unsigned char j;
    unsigned char k;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < columns; j++) {
            if (*map == NOT_DECODED) {
                ConcealBlock *source = &((ConcealBlock *)area->work.unknown_28[index])[block];

                decoder_dma_wait(dma[columns * i + j]);
                for (k = 0; k < 4; k++) {
                    h264bp_copy_rows(source->luma, luma + luma_stride * (k >> 1) * 8 + (k & 1) * 8, 8, 8, source->luma_stride, luma_stride);
                    h264bp_copy_rows(source->chroma, cb + chroma_stride * (k >> 1) * 4 + ((k & 1) ? 4 : 0), 4, 4, source->chroma_stride, chroma_stride);
                    h264bp_copy_rows(&source->chroma[source->chroma_rows * source->chroma_stride], cr + chroma_stride * (k >> 1) * 4 + ((k & 1) ? 4 : 0), 4, 4, source->chroma_stride, chroma_stride);
                    block++;
                    source = &((ConcealBlock *)area->work.unknown_28[index])[block];
                }
            }
            luma += 16;
            cb += 8;
            cr += 8;
            map++;
        }
        luma += 15 * luma_stride;
        cb += 7 * chroma_stride;
        cr += 7 * chroma_stride;
        map += map_stride - columns;
    }
}

void h264bp_conceal_frame(unsigned width, unsigned height, const unsigned short *slice_map, FrameState *frame, BlockMotion *motion, void *unknown_218, int *frame_luma_counts, PictureBuffer *reference, unsigned char num_references, H264Decoder *decoder)
{
    ConcealBuffers *area = decoder->conceal;
    unsigned short sizes_x[2];
    unsigned short sizes_y[2];
    unsigned short column[2];
    unsigned short row[2];
    unsigned short columns[2];
    unsigned short rows[2];
    unsigned short done_column[2];
    unsigned short done_row[2];
    unsigned short done_columns[2];
    unsigned short done_rows[2];
    unsigned short width_in_mbs = width >> 4;
    unsigned short height_in_mbs = height >> 4;
    unsigned short blocks_x;
    unsigned short blocks_y;
    short total;
    short i;
    unsigned char current = 0;

    area->work.start_dma = decoder->start_dma;
    column[0] = 0;
    row[0] = 0;
    columns[0] = 2;
    rows[0] = 4;
    sizes_x[0] = 2;
    sizes_y[0] = 4;
    sizes_x[1] = width_in_mbs - ((width_in_mbs + 1) & ~1) + 2;
    sizes_y[1] = height_in_mbs - ((height_in_mbs + 3) & ~3) + 4;
    fn_809231ac(0, 0, 0, 2, 4, motion, width_in_mbs, (BlockMotion *)area->work.unknown_40[0], area, decoder->dma[27]);
    blocks_x = (width_in_mbs + 1) >> 1;
    blocks_y = (height_in_mbs + 3) >> 2;
    total = blocks_x * blocks_y;
    if (total >= 2) {
        column[1] = 0;
        row[1] = 0;
        h264bp_advance_mb(&column[1], &row[1], blocks_x, 1);
        columns[1] = sizes_x[column[1] == blocks_x - 1];
        rows[1] = sizes_y[row[1] == blocks_y - 1];
        fn_809231ac(1, column[1], row[1], columns[1], rows[1], motion, width_in_mbs, (BlockMotion *)area->work.unknown_40[1], area, decoder->dma[28]);
    }
    fn_80922a20(0, column[0], row[0], columns[0], rows[0], unknown_218, frame_luma_counts, frame, width_in_mbs, area, decoder->dma[5]);
    decoder_dma_wait(decoder->dma[27]);
    fn_809232b8(0, column[0], row[0], columns[0], rows[0], width, height, slice_map + width_in_mbs + 3, reference, num_references, area, &decoder->dma[7]);
    if (total > 2) {
        h264bp_advance_mb(&column[0], &row[0], blocks_x, 2);
        columns[0] = sizes_x[column[0] == blocks_x - 1];
        rows[0] = sizes_y[row[0] == blocks_y - 1];
        fn_809231ac(0, column[0], row[0], columns[0], rows[0], motion, width_in_mbs, (BlockMotion *)area->work.unknown_40[0], area, decoder->dma[27]);
    }
    if (total >= 2)
        fn_80922a20(1, column[1], row[1], columns[1], rows[1], unknown_218, frame_luma_counts, frame, width_in_mbs, area, decoder->dma[6]);
    done_column[0] = 0;
    done_row[0] = 0;
    done_columns[0] = sizes_x[0];
    done_rows[0] = sizes_y[0];
    done_column[1] = column[1];
    done_row[1] = row[1];
    done_columns[1] = columns[1];
    done_rows[1] = rows[1];
    for (i = 0; i < total; i++) {
        unsigned char next = 1 - current;

        if (i < total - 1) {
            decoder_dma_wait(decoder->dma[27 + next]);
            fn_809232b8(next, column[next], row[next], columns[next], rows[next], width, height, slice_map + width_in_mbs + 3, reference, num_references, area, &decoder->dma[7 + next * 8]);
        }
        if (i < total - 3) {
            h264bp_advance_mb(&column[next], &row[next], blocks_x, 2);
            columns[next] = sizes_x[column[next] == blocks_x - 1];
            rows[next] = sizes_y[row[next] == blocks_y - 1];
            fn_809231ac(next, column[next], row[next], columns[next], rows[next], motion, width_in_mbs, (BlockMotion *)area->work.unknown_40[next], area, decoder->dma[27 + next]);
        }
        decoder_dma_wait(decoder->dma[5 + current]);
        fn_80923568(current, done_column[current], done_row[current], done_columns[current], done_rows[current], width, height, slice_map + width_in_mbs + 3, area, &decoder->dma[7 + current * 8]);
        fn_809227c0(current, done_column[current], done_row[current], done_columns[current], done_rows[current], unknown_218, frame, width_in_mbs, area, decoder->dma[4]);
        if (i < total - 2) {
            h264bp_advance_mb(&done_column[current], &done_row[current], blocks_x, 2);
            done_columns[current] = sizes_x[done_column[current] == blocks_x - 1];
            done_rows[current] = sizes_y[done_row[current] == blocks_y - 1];
            fn_80922a20(current, done_column[current], done_row[current], done_columns[current], done_rows[current], unknown_218, frame_luma_counts, frame, width_in_mbs, area, decoder->dma[5 + current]);
        } else {
            decoder->start_dma(decoder->dma[4]);
            decoder_dma_wait(decoder->dma[4]);
        }
        current = next;
    }
    decoder_dma_wait(decoder->dma[4]);
}

void h264bp_copy_plane(const unsigned char *source, unsigned char *target, unsigned width, unsigned rows, int source_stride, int target_stride)
{
    unsigned i;

    for (i = 0; i < rows; i++) {
        memcpy(target, source, width);
        target += target_stride;
        source += source_stride;
    }
}
