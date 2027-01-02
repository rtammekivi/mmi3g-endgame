#define H264_MAIN
#include "../h264/h264_conceal.h"
#include "../h264/h264_slice.h"
#include "h264mp_types.h"

#define NOT_DECODED 255

void *memcpy(void *target, const void *source, unsigned size);
void fn_807d9a00(void *channel, unsigned short lines);
void fn_807d9a20(void *channel, short index);
void fn_807d9a60(void *channel, short index);

typedef struct {
    unsigned char raw[12];
} MainBlockMotion;

typedef struct {
    int fetched_bytes;
    int fetched_count;
    unsigned char *luma[2];
    ConcealWork work;
} MainConcealBuffers;

void fn_808fe900(int index, unsigned short column, unsigned short row, unsigned columns, unsigned short rows,
                 void *unused1, FrameState *frame, int unused2, ConcealBuffers *area, unsigned char field_pic_flag,
                 void *dma)
{
    unsigned short x;
    unsigned short y;
    unsigned char *target;
    unsigned char *source;
    unsigned stride;

    x = column * 2;
    y = row * 4;
    target = frame->luma;
    source = area->luma[index];
    stride = frame->luma_stride << field_pic_flag;
    target += x * 16 + y * 16 * stride;
    fn_807d9a00(dma, rows * 16);
    fn_807d9a20(dma, stride - columns * 16);
    decoder_dma_start(dma, source, target, columns * 16u >> 2);
    stride = frame->chroma_stride << field_pic_flag;
    source = area->work.cb[index];
    target = frame->cb;
    fn_807d9a00(dma, rows * 8);
    target += x * 8 + y * 8 * stride;
    fn_807d9a20(dma, stride - columns * 8);
    decoder_dma_start(dma, source, target, columns * 8u >> 2);
    decoder_dma_start(dma, area->work.cr[index], frame->cr + (x * 8 + y * 8 * stride), columns * 8u >> 2);
}

void fn_808feacc(int index, unsigned column, unsigned row, unsigned columns, unsigned short rows,
                 const FrameState *frame, unsigned short unused, ConcealBuffers *area, unsigned char field_pic_flag, void *dma)
{
    unsigned short x = column * 2;
    unsigned short y = row * 4;
    const unsigned char *source;
    unsigned luma_stride;
    unsigned chroma_stride;
    int offset;

    luma_stride = frame->luma_stride << field_pic_flag;
    source = frame->luma;
    fn_807d9a00(dma, rows * 16);
    fn_807d9a60(dma, luma_stride - columns * 16);
    decoder_dma_start(dma, source + (x * 16 + y * 16 * luma_stride), area->luma[index], columns * 16u >> 2);
    chroma_stride = frame->chroma_stride << field_pic_flag;
    source = frame->cb;
    offset = x * 8 + y * 8 * chroma_stride;
    fn_807d9a00(dma, rows * 8);
    fn_807d9a60(dma, chroma_stride - columns * 8);
    decoder_dma_start(dma, source + offset, area->work.cb[index], columns * 8u >> 2);
    decoder_dma_start(dma, frame->cr + offset, area->work.cr[index], columns * 8u >> 2);
    area->work.start_dma(dma);
}

void fn_808fec90(int index, const MainBlockMotion *motion, unsigned char block_width, unsigned char block_height,
                 unsigned short x, unsigned short y, int width, int height, const FrameState *references,
                 MainConcealBuffers *area, unsigned char mb, unsigned char is_field, void *dma)
{
    short column;
    const unsigned char *luma;
    const unsigned char *cb;
    unsigned char *target;
    unsigned char *chroma_target;
    ConcealBlock *block;
    unsigned char **targets;
    unsigned short luma_stride;
    unsigned short chroma_stride;
    int count;
    int position;
    unsigned char i;

    luma_stride = references->luma_stride << is_field;
    chroma_stride = references->chroma_stride << is_field;
    targets = &area->work.unknown_20[index];
    count = area->fetched_count;
    position = area->fetched_bytes;
    for (i = 0; i < 4; i++) {
        short line;
        unsigned short left;
        unsigned short right;
        unsigned rest;
        int offset;
        int stride;

        target = targets[0];
        luma = references->luma;
        block = (ConcealBlock *)targets[2];
        fn_807d9a00(dma, block_height + 2);
        column = x + (i & 1) * 8;
        line = y + (i >> 1) * 8;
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
        chroma_target = targets[0];
        cb = references->cb;
        fn_807d9a00(dma, block_height >> 1);
        offset = chroma_stride * (line >> 1) + (column >> 1);
        rest = offset & 3;
        right = 4 - rest;
        left = rest;
        fn_807d9a60(dma, chroma_stride - (block_width >> 1) - left - right);
        position = position + (short)(block_height + 2) * (short)stride;
        stride = (block_width >> 1) + left + right;
        chroma_target += position;
        decoder_dma_start(dma, cb + offset - left, chroma_target, stride >> 2);
        block->chroma = chroma_target + left;
        chroma_target += (block_height >> 1) * stride;
        decoder_dma_start(dma, references->cr + offset - left, chroma_target, stride >> 2);
        block->chroma_width = block_width >> 1;
        block->chroma_rows = block_height >> 1;
        position = position + (unsigned short)block_height * (short)stride;
        count = (unsigned short)(count + 1);
        block->chroma_stride = stride;
        area->fetched_count = count;
        area->fetched_bytes = position;
    }
    area->work.start_dma(dma);
}

void fn_808ff148(int index, unsigned short column, unsigned short row, int columns, int rows,
                 const MainBlockMotion *source, int width, MainBlockMotion *target, ConcealBuffers *area, void *dma)
{
    unsigned short x = column * 2;
    unsigned short y = row * 4;
    unsigned stride;
    int blocks;

    fn_807d9a00(dma, rows + 2);
    stride = width * 16;
    fn_807d9a60(dma, (stride - 16 * columns) * 12);
    blocks = columns * 16 + 32;
    decoder_dma_start(dma, &source[x * 16 + (y - 1) * (width * 16 + 32) - 16], target, blocks * 12u >> 2);
    area->work.start_dma(dma);
}

void fn_808ff260(int index, unsigned short column, unsigned short row, unsigned short columns, unsigned short rows,
                 unsigned width, unsigned height, const unsigned char *slice_map, PictureBuffer *reference,
                 unsigned char num_references, MainConcealBuffers *area, unsigned char is_field, void **dma)
{
    MainBlockMotion motion[4];
    unsigned char i, j;
    unsigned char mb = 0;
    unsigned short map_stride = (width >> 4) + 2;
    unsigned short mb_x = column * 2;
    unsigned short mb_y = row * 4;
    int skip = map_stride - columns;

    area->fetched_count = 0;
    area->fetched_bytes = 0;
    slice_map = &slice_map[mb_y * map_stride + mb_x];
    for (i = 0; i < rows; i++) {
        for (j = 0; j < columns; j++) {
            if (*slice_map++ == NOT_DECODED) {
                fn_808fec90(index, motion, 8, 8, (mb_x + j) * 16, (mb_y + i) * 16, width, height,
                            (const FrameState *)reference, area, mb, is_field, dma[columns * i + j]);
                mb++;
            }
        }
        slice_map += skip;
    }
}

void H264(advance_mb)(unsigned short *mb_x, unsigned short *mb_y, int width, int count)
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

void h264mp_copy_rows_strides(const unsigned char *source, unsigned char *target, int rows, unsigned columns, int source_stride, int target_stride)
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

void fn_808ff56c(int index, unsigned short column, unsigned short row, unsigned short columns, unsigned short rows,
                 unsigned width, unsigned height, const unsigned char *slice_map, ConcealBuffers *area, void **dma)
{
    unsigned char i;
    unsigned char j;
    unsigned char k;
    unsigned short block = 0;
    unsigned short map_stride = (width >> 4) + 2;
    unsigned short mb_x = column * 2;
    unsigned short mb_y = row * 4;
    const unsigned char *map = &slice_map[map_stride * mb_y + mb_x];
    unsigned short chroma_stride = columns * 8;
    unsigned short luma_stride = columns * 16;
    unsigned char *luma = area->luma[index];
    unsigned char *cb = area->work.cb[index];
    unsigned char *cr = area->work.cr[index];

    for (i = 0; i < rows; i++) {
        for (j = 0; j < columns; j++) {
            if (*map == NOT_DECODED) {
                ConcealBlock *source = &((ConcealBlock *)area->work.unknown_28[index])[block];

                decoder_dma_wait(dma[columns * i + j]);
                for (k = 0; k < 4; k++) {
                    h264mp_copy_rows_strides(source->luma, luma + luma_stride * (k >> 1) * 8 + (k & 1) * 8, 8, 8, source->luma_stride, luma_stride);
                    h264mp_copy_rows_strides(source->chroma, cb + chroma_stride * (k >> 1) * 4 + ((k & 1) ? 4 : 0), 4, 4, source->chroma_stride, chroma_stride);
                    h264mp_copy_rows_strides(source->chroma + source->chroma_stride * source->chroma_rows, cr + chroma_stride * (k >> 1) * 4 + ((k & 1) ? 4 : 0), 4, 4, source->chroma_stride, chroma_stride);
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

void fn_808ff820(unsigned width, unsigned height, const unsigned char *slice_map, FrameState *frame,
                 void *unknown_a8, void *unknown_b8, PictureBuffer *reference, unsigned char num_references,
                 unsigned char field_pic_flag, H264Decoder *decoder)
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
    unsigned short height_in_mbs = height >> (4 + field_pic_flag);
    unsigned short blocks_x;
    unsigned short blocks_y;
    short total;
    short i;
    short last;
    short last_pair;
    short last_advance;
    int width_remainder;
    const unsigned char *map;
    unsigned char current = 0;

    area->work.start_dma = decoder->start_dma;
    map = slice_map + width_in_mbs + 3;
    blocks_x = (width_in_mbs + 1) >> 1;
    sizes_x[0] = 2;
    sizes_y[0] = 4;
    column[0] = 0;
    width_remainder = (width >> 4) - (((width >> 4) + 1) & ~1);
    sizes_x[1] = width_remainder + 2;
    blocks_y = (height_in_mbs + 3) >> 2;
    total = blocks_x * blocks_y;
    sizes_y[1] = height_in_mbs - blocks_y * 4 + 4;
    last_advance = total - 3;
    row[0] = 0;
    columns[0] = 2;
    last_pair = total - 2;
    last = total - 1;
    rows[0] = 4;
    if (total >= 2) {
        column[1] = 0;
        row[1] = 0;
        h264mp_advance_mb(&column[1], &row[1], blocks_x, 1);
        columns[1] = sizes_x[column[1] == blocks_x - 1];
        rows[1] = sizes_y[row[1] == blocks_y - 1];
    }
    fn_808feacc(0, column[0], row[0], columns[0], rows[0], frame, width_in_mbs, area, field_pic_flag, decoder->dma[5]);
    fn_808ff260(0, column[0], row[0], columns[0], rows[0], width, height, map, reference, num_references, (MainConcealBuffers *)area, field_pic_flag, &decoder->dma[9]);
    if (total > 2) {
        h264mp_advance_mb(&column[0], &row[0], blocks_x, 2);
        columns[0] = sizes_x[column[0] == blocks_x - 1];
        rows[0] = sizes_y[row[0] == blocks_y - 1];
    }
    if (total >= 2)
        fn_808feacc(1, column[1], row[1], columns[1], rows[1], frame, width_in_mbs, area, field_pic_flag, decoder->dma[6]);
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

        if (i < last)
            fn_808ff260(next, column[next], row[next], columns[next], rows[next], width, height, map, reference, num_references, (MainConcealBuffers *)area, field_pic_flag, &decoder->dma[9 + next * 8]);
        if (i < last_advance) {
            h264mp_advance_mb(&column[next], &row[next], blocks_x, 2);
            columns[next] = sizes_x[column[next] == blocks_x - 1];
            rows[next] = sizes_y[row[next] == blocks_y - 1];
        }
        decoder_dma_wait(decoder->dma[5 + current]);
        fn_808ff56c(current, done_column[current], done_row[current], done_columns[current], done_rows[current], width, height, map, area, &decoder->dma[9 + current * 8]);
        fn_808fe900(current, done_column[current], done_row[current], done_columns[current], done_rows[current], unknown_b8, frame, width_in_mbs, area, field_pic_flag, decoder->dma[4]);
        if (i < last_pair) {
            h264mp_advance_mb(&done_column[current], &done_row[current], blocks_x, 2);
            done_columns[current] = sizes_x[done_column[current] == blocks_x - 1];
            done_rows[current] = sizes_y[done_row[current] == blocks_y - 1];
            fn_808feacc(current, done_column[current], done_row[current], done_columns[current], done_rows[current], frame, width_in_mbs, area, field_pic_flag, decoder->dma[5 + current]);
        } else {
            decoder->start_dma(decoder->dma[4]);
            decoder_dma_wait(decoder->dma[4]);
        }
        current = 1 - current;
    }
    decoder_dma_wait(decoder->dma[4]);
}

void h264mp_copy_plane(const unsigned char *source, unsigned char *target, unsigned width, unsigned rows, int source_stride, int target_stride)
{
    unsigned i;

    for (i = 0; i < rows; i++) {
        memcpy(target, source, width);
        target += target_stride;
        source += source_stride;
    }
}
