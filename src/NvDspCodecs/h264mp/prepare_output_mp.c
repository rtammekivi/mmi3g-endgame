#define H264_MAIN
#include "../h264/h264_codec.h"
#include "../h264/h264_dma.h"
#include "../h264/h264_buffer_manager.h"
#include "h264mp_types.h"

typedef struct {
    void *source;
    unsigned size;
    void *target;
} OverlayRecord;

typedef struct {
    void *source;
    void *target;
    unsigned short size;
    short count;
    int unknown_c[2];
} OverlayCopy;

typedef struct {
    unsigned char type;
    unsigned char entropy;
    unsigned char mbaff;
    unsigned char direct;
} OverlayState;

enum { OVERLAY_CABAC, OVERLAY_CAVLC, OVERLAY_DIRECT_SPATIAL, OVERLAY_DIRECT_TEMPORAL, OVERLAY_INTER, OVERLAY_INTRA, OVERLAY_MBAFF, OVERLAY_FRAME };

extern const char h264mp_strings[];

void h264mp_transfer_batch(H264Decoder *decoder)
{
    MainTransfer *transfer = &decoder->transfer;
    void *dma = decoder->dma[4];
    unsigned short chroma_stride = transfer->chroma_stride;
    unsigned short luma_stride = transfer->luma_stride;
    unsigned char *cb = transfer->target[1];
    unsigned char *luma = transfer->target[0];
    unsigned char *cr = transfer->target[2];
    unsigned char mbaff = decoder->slice->mbaff_frame_flag;

    fn_807d9a00(dma, 16 << mbaff);
    fn_807d9a20(dma, luma_stride - decoder->batch_luma_width);
    decoder_dma_start(dma, decoder->batch_luma, luma, decoder->batch_luma_width >> 2);
    fn_807d9a00(dma, 8 << mbaff);
    fn_807d9a20(dma, chroma_stride - decoder->batch_chroma_width[0]);
    decoder_dma_start(dma, decoder->batch_cb, cb, decoder->batch_chroma_width[0] >> 2);
    decoder_dma_start(dma, decoder->batch_cr, cr, decoder->batch_chroma_width[0] >> 2);
    decoder->start_dma(dma);
    decoder_dma_wait(dma);
}

void h264mp_prepare_output(H264Decoder *decoder)
{
    MainSetup *setup = decoder->setup;
    MainDisplayState *display = decoder->display;
    MainFrameState *frame = display->ready_frame;
    unsigned short stride;
    unsigned short width;
    unsigned short height;

    display->output_format = setup->requested_format;
    stride = setup->output.stride;
    width = frame->width;
    if (stride == 0)
        stride = width;
    else
        width = (stride < width) ? stride : width;
    display->output_frame.width = width;
    display->output_frame.height = frame->height;
    display->output_frame.luma_stride = stride;
    display->output_frame.chroma_stride = stride >> 1;
    height = display->output_frame.height;
    display->output_frame.luma_rows = height;
    display->output_frame.chroma_rows = height >> 1;
    display->output_frame.luma = setup->output.planes[0];
    display->output_frame.cb = setup->output.planes[1];
    display->output_frame.cr = setup->output.planes[2];
}

int h264mp_overlay_start(void *dma, OverlayCopy *copy, H264Decoder *decoder)
{
    void *source;
    void *target;
    unsigned short size;

    if (copy->source == copy->target)
        return 0;
    target = copy->target;
    source = copy->source;
    size = copy->size;
    if (size == 0 || (size & 3))
        printf(h264mp_strings);
    decoder_dma_start(dma, source, target, size >> 2);
    decoder->start_dma(dma);
    return 1;
}

void h264mp_overlay_start_slice(H264Decoder *decoder, int slice_type, unsigned char *load_entropy, unsigned char *load_mbaff,
                                unsigned char *load_slice, MainPictureParameterSet *pps)
{
    OverlayCopy copy;
    void *dma;
    OverlayState *state;
    MainSliceHeader *slice;
    OverlayRecord *restrict records;
    unsigned char entropy;
    int reload;
    unsigned char previous_type;
    unsigned char mbaff;

    reload = *decoder->unknown_574;
    *load_mbaff = 0;
    records = (OverlayRecord *)((MemoryRecord *)decoder->memory_records)[4].base + 1;
    slice = decoder->slice;
    entropy = pps->entropy_coding_mode_flag;
    state = (OverlayState *)(decoder->unknown_54d);
    *load_slice = 1;
    previous_type = state->type;
    *load_entropy = 0;
    if (reload == 1) {
        *load_slice = 1;
        *load_mbaff = 1;
        *load_entropy = 1;
    }
    if (slice_type != 2 && slice_type != previous_type) {
        *load_slice = 1;
        state->type = slice_type;
    }
    if (state->entropy != entropy) {
        state->entropy = entropy;
        *load_entropy = 1;
    }
    mbaff = slice->mbaff_frame_flag;
    if (mbaff != state->mbaff) {
        *load_mbaff = 1;
        state->mbaff = mbaff;
    }
    copy.count = 1;
    dma = decoder->dma[2];
    if (*load_mbaff) {
        if (slice->mbaff_frame_flag) {
            copy.source = records[OVERLAY_MBAFF].source;
            copy.size = records[OVERLAY_MBAFF].size;
            copy.target = records[OVERLAY_MBAFF].target;
        } else {
            copy.source = records[OVERLAY_FRAME].source;
            copy.size = records[OVERLAY_FRAME].size;
            copy.target = records[OVERLAY_FRAME].target;
        }
        h264mp_overlay_start(dma, &copy, decoder);
    }
    if (*load_entropy) {
        if (entropy) {
            copy.source = records[OVERLAY_CABAC].source;
            copy.size = records[OVERLAY_CABAC].size;
            copy.target = records[OVERLAY_CABAC].target;
        } else {
            copy.source = records[OVERLAY_CAVLC].source;
            copy.size = records[OVERLAY_CAVLC].size;
            copy.target = records[OVERLAY_CAVLC].target;
        }
        h264mp_overlay_start(dma, &copy, decoder);
    }
    if (*load_slice) {
        if (slice_type) {
            copy.source = records[OVERLAY_INTER].source;
            copy.size = records[OVERLAY_INTER].size;
            copy.target = records[OVERLAY_INTER].target;
        } else {
            copy.source = records[OVERLAY_INTRA].source;
            copy.size = records[OVERLAY_INTRA].size;
            copy.target = records[OVERLAY_INTRA].target;
        }
        h264mp_overlay_start(dma, &copy, decoder);
    }
}

int h264mp_overlay_load(void *dma, OverlayCopy *copy, H264Decoder *decoder)
{
    void *source;
    void *target;
    unsigned short size;

    if (copy->source == copy->target)
        return 0;
    target = copy->target;
    source = copy->source;
    size = copy->size;
    if (size == 0 || (size & 3))
        printf(h264mp_strings);
    decoder_dma_start(dma, source, target, size >> 2);
    decoder->start_dma(dma);
    decoder_dma_wait(dma);
    decoder->setup->cache.flush(copy->target, copy->size, 3, decoder->cache_wait);
    return 1;
}

void h264mp_overlay_finish_slice(H264Decoder *decoder, int slice_type, unsigned char load_entropy, unsigned char load_mbaff,
                                 unsigned char load_slice)
{
    OverlayCopy copy;
    unsigned char load_direct = 0;
    unsigned char *state = decoder->unknown_54d;
    unsigned char entropy = decoder->pps->entropy_coding_mode_flag;
    MainSliceHeader *slice = decoder->slice;
    OverlayRecord *records = (OverlayRecord *)((MemoryRecord *)decoder->memory_records)[4].base + 1;
    void (*flush)(void *address, unsigned short size, int mode, int wait);
    void *dma;

    if (*decoder->unknown_574 == 1) {
        *decoder->unknown_574 = 0;
        load_direct = 1;
    }
    if (slice_type == 1 && state[3] != slice->direct_spatial_mv_pred_flag) {
        state[3] = slice->direct_spatial_mv_pred_flag;
        load_direct = 1;
    }
    dma = decoder->dma[2];
    copy.count = 1;
    if (load_direct) {
        if (slice->direct_spatial_mv_pred_flag) {
            void *source = records[OVERLAY_DIRECT_SPATIAL].source;
            void *target = records[OVERLAY_DIRECT_SPATIAL].target;
            unsigned short size = records[OVERLAY_DIRECT_SPATIAL].size;

            copy.source = source;
            copy.target = target;
            copy.size = size;
        } else {
            void *source = records[OVERLAY_DIRECT_TEMPORAL].source;
            void *target = records[OVERLAY_DIRECT_TEMPORAL].target;
            unsigned short size = records[OVERLAY_DIRECT_TEMPORAL].size;

            copy.source = source;
            copy.target = target;
            copy.size = size;
        }
        h264mp_overlay_load(dma, &copy, decoder);
    }
    flush = decoder->setup->cache.flush;
    if (load_entropy) {
        if (entropy)
            flush(records[OVERLAY_CABAC].target, records[OVERLAY_CABAC].size, 3, decoder->cache_wait);
        else
            flush(records[OVERLAY_CAVLC].target, records[OVERLAY_CAVLC].size, 3, decoder->cache_wait);
    }
    if (load_mbaff) {
        if (slice->mbaff_frame_flag)
            flush(records[OVERLAY_MBAFF].target, records[OVERLAY_MBAFF].size, 3, decoder->cache_wait);
        else
            flush(records[OVERLAY_FRAME].target, records[OVERLAY_FRAME].size, 3, decoder->cache_wait);
    }
    if (load_slice) {
        if (slice_type)
            flush(records[OVERLAY_INTER].target, records[OVERLAY_INTER].size, 3, decoder->cache_wait);
        else
            flush(records[OVERLAY_INTRA].target, records[OVERLAY_INTRA].size, 3, decoder->cache_wait);
    }
}
