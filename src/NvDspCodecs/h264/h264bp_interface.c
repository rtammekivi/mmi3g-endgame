#include "h264_buffer_manager.h"
#include "h264_codec.h"

int h264bp_register_sections(CodecHandle *handle, SectionRecord *records)
{
    SectionRecord sections[2];
    int i;
    int count = 0;
    SectionRecord *out = records;

    sections[0].run = h264bp_cavlc_run;
    sections[0].load = h264bp_cavlc_load;
    sections[0].size = h264bp_cavlc_size;
    sections[1].run = h264bp_mb_run;
    sections[1].load = h264bp_mb_load;
    sections[1].size = h264bp_mb_size;
    for (i = 0; i < 2; i++) {
        if (sections[i].run != sections[i].load) {
            count++;
            if (NULL != out) {
                *out = sections[i];
                records->valid = 1;
                out++;
                records++;
            }
        }
    }
    return count;
}

int h264bp_split_nal_units(CodecHandle *handle, NalBuffer *in, DecodeResult *result)
{
    result->nal_units = h264bp_nal_unit_length(in->data, 0, in->length, result);
    return 0;
}

int h264bp_free(CodecHandle *handle, void *records)
{
    H264Decoder *decoder;

    if (NULL == handle || NULL == (decoder = handle->decoder))
        return STATUS_NO_DECODER;
    memcpy(records, decoder->memory_records, (h264bp_bufapi_fxns.num_alloc() + 53) * 20);
    return h264bp_bufapi_fxns.num_alloc() + 53;
}

typedef struct {
    DecoderSettings settings;
    DisplayState display;
    int output_format;
} DisplaySettings;

int h264bp_get_frame(CodecHandle *handle, DisplayFrame *out)
{
    H264Decoder *decoder;
    BufferPool *pool;
    DisplaySettings *display;
    BufferStatus status;
    FrameState *frame;
    unsigned char buf_id, pic_struct;

    out->frames_left = 0;
    if (NULL == handle || NULL == (decoder = handle->decoder) || NULL == (pool = decoder->buffers))
        return STATUS_NO_FRAME;
    display = (DisplaySettings *)&decoder->settings;
    if (decoder->display.display_from_pool == 1 || decoder->display.frame_ready) {
        if (!display->display.frame_ready) {
            display->display.ready_frame = NULL;
            return STATUS_NO_FRAME;
        }
        pool->fxns->control(pool, BUFFER_COUNT_QUEUED, &status);
        out->frames_left = pool->state->params->out->queued + 1;
        frame = display->display.ready_frame;
        buf_id = display->display.ready_buf_id;
        display->display.display_from_pool = 0;
        display->display.frame_ready = 0;
        if (display->output_format == FORMAT_COPY) {
            out->format = FORMAT_PLANAR;
            out->planes[0] = display->settings.output.luma;
            out->planes[1] = display->settings.output.cb;
            out->planes[2] = display->settings.output.cr;
            out->chroma_stride = frame->width >> 1;
            out->luma_stride = frame->width;
            out->height = frame->height;
            out->width = frame->width;
        }
        if (display->output_format == FORMAT_COPY_INTERLEAVED) {
            out->format = FORMAT_COPY_INTERLEAVED;
            out->planes[0] = display->settings.output.luma;
            out->planes[1] = display->settings.output.cb;
            out->planes[2] = display->settings.output.cr;
            out->chroma_stride = frame->width >> 1;
            out->luma_stride = (short)frame->width;
            out->height = frame->height;
            out->width = frame->width;
            out->chroma_stride = frame->width >> 1;
            out->luma_stride = frame->width;
            out->height = frame->height;
            out->width = frame->width;
        }
        out->external = 1;
        out->unknown_0 = 0;
        out->display_order = frame->display_order;
        display->display.ready_frame = NULL;
    } else {
        pool->fxns->control(pool, BUFFER_COUNT_QUEUED, &status);
        out->frames_left = pool->state->params->out->queued;
        pool->fxns->control(pool, BUFFER_GET_DISPLAY, &status);
        if (status.extended_error)
            return STATUS_NO_FRAME;
        frame = pool->state->params->out->buffer;
        buf_id = pool->state->params->out->buf_id;
        out->unknown_10 = 0;
        out->format = FORMAT_PLANAR;
        out->unknown_14 = 1;
        out->unknown_8 = 0;
        out->unknown_0 = 0;
        out->display_order = frame->display_order;
        out->planes[0] = frame->luma + frame->luma_offset;
        out->planes[1] = frame->cb + frame->chroma_offset;
        out->planes[2] = frame->cr + frame->chroma_offset;
        out->chroma_stride = frame->chroma_stride;
        out->luma_stride = frame->luma_stride;
        out->height = frame->height;
        out->width = frame->width;
        out->external = 0;
    }
    pic_struct = frame->pic_struct;
    if (pic_struct == 0 || pic_struct >= 7) {
        out->bottom_field = -1;
        out->field = -1;
    } else {
        out->field = pic_struct >= 5;
        out->bottom_field = pic_struct & 1;
    }
    pool->state->params->in->buf_id = buf_id;
    pool->fxns->control(pool, BUFFER_RELEASE_REF, &status);
    return 0;
}

int h264bp_process(CodecHandle *handle, NalBuffer *in, DecodeResult *out)
{
    H264Decoder *decoder;
    volatile int status;
    int result;

    if (NULL == handle || NULL == (decoder = handle->decoder))
        return STATUS_NO_DECODER;
    status = setjmp(decoder->error_env);
    result = 0;
    if (status > 0) {
        result = status;
        out->bytes_consumed = decoder->bits->position >> 3;
    } else {
        status = 1;
        decoder->nal = in;
        h264bp_decode_nal(decoder);
        out->bytes_consumed = decoder->bits->position >> 3;
    }
    return result;
}

int h264bp_control(CodecHandle *handle, NalBuffer *in, DecodeResult *out)
{
    H264Decoder *decoder;
    volatile int status;
    unsigned char mid_frame;
    int result;
    unsigned nal_unit_type;

    if (NULL == handle || NULL == (decoder = handle->decoder))
        return STATUS_NO_DECODER;
    mid_frame = decoder->mid_frame;
    status = setjmp(decoder->error_env);
    if (status > 0) {
        if (!mid_frame)
            out->bytes_consumed = decoder->bits->position >> 3;
        return status;
    } else {
        status = 1;
        decoder->nal = in;
        if (!mid_frame)
            h264bp_decode_nal(decoder);
        else
            fn_80927014(decoder, out);
        nal_unit_type = decoder->nal_unit_type;
        if ((decoder->nal_unit_type == 5 | decoder->nal_unit_type == 1) & decoder->slice->picture_released == 1) {
            int types = decoder->frame->coding_types;

            if (types & 4)
                out->frame_type = 2;
            else if (types & 2)
                out->frame_type = 1;
            else if (!(types & 1))
                out->frame_type = -1;
            else
                out->frame_type = (nal_unit_type == 5) ? 3 : 0;
        } else {
            out->frame_type = -1;
        }
        result = 0;
        if (!mid_frame)
            out->bytes_consumed = decoder->bits->position >> 3;
        return result;
    }
}

int h264bp_alg_control(CodecHandle *handle, unsigned command, PictureStatus *out)
{
    H264Decoder *decoder;
    ControlArgs **args = &handle->args;
    int result;

    if (NULL == handle || NULL == (decoder = handle->decoder))
        return STATUS_NO_DECODER;
    switch (command) {
    case 3:
        h264bp_reset_output(decoder);
        result = 0;
        break;
    case 4:
        *decoder->partial_nal.running = 1;
        result = 0;
        break;
    case 5:
        decoder->settings.setup5 = *(Setup5 *)(*args)->data;
        result = 0;
        break;
    case 6:
        decoder->settings.memory = *(MemoryParams *)(*args)->data;
        decoder->start_dma = decoder->settings.memory.start_dma;
        result = 0;
        break;
    case 7:
        decoder->settings.setup7 = *(Setup7 *)(*args)->data;
        result = 0;
        break;
    case 9:
        decoder->settings.nal_setup = *(NalSetup *)(*args)->data;
        result = 0;
        break;
    case 10:
        decoder->settings.output = *(OutputTarget *)(*args)->data;
        result = 0;
        break;
    case 11: {
        DecoderStatus *status = (*args)->data;

        status->width = decoder->display_width;
        status->height = decoder->display_height;
        status->frame_rate = decoder->frame_rate;
        status->unknown_c[1] = 0;
        result = 0;
        break;
    }
    case 13: {
        int *target = (*args)->data;

        *target = h264bp_count_ready(decoder);
        result = 0;
        break;
    }
    default:
        result = STATUS_UNSUPPORTED;
        break;
    case 12:
        if ((*args)->value < 0 || (*args)->value >= 8)
            return STATUS_NO_DECODER;
        decoder->frame_type = h264bp_map_frame_type((*args)->value);
        result = 0;
        break;
    case 2:
        decoder->display.display_from_pool = 0;
        result = 0;
        if (NULL != decoder->buffers)
            h264bp_flush_output(decoder);
        break;
    case 0:
        *out = decoder->status;
        result = 0;
        break;
    case 1:
        result = 0;
        break;
    }
    return result;
}

#define SET_RECORD(n, bytes, align, where) \
    records[n].size = bytes; \
    records[n].alignment = align; \
    records[n].space = where; \
    records[n].attributes = 1;

typedef struct {
    int height;
    int width;
    int num_frames;
    int unknown_c[4];
    int header_length;
    unsigned *header;
    int unknown_24[36];
} FormatParams;

typedef struct {
    int size;
    FormatParams format;
} AllocParams;

typedef int (*PoolAlloc)(const void *params, void **fxns, MemoryRecord *records);

int h264bp_parse_sps(H264Decoder *decoder, Bitstream *bits, SequenceParameterSet *sps);
int h264bp_max_dpb_frames(const SequenceParameterSet *sps, int *error_env);
int h264bp_conceal_records(MemoryRecord *records, unsigned used);

int h264bp_alloc(const AllocParams *params, void **fxns, MemoryRecord *records)
{
    AllocParams defaults;
    const FormatParams *format = &params->format;
    unsigned short height;
    unsigned short width;
    unsigned short width_in_mbs;
    int height_in_mbs;
    int num_frames;
    int state_bytes;

    if (!params) {
        defaults.format.height = 576;
        defaults.format.width = 720;
        defaults.format.num_frames = 15;
        format = &defaults.format;
    }
    if (format->header_length) {
        Bitstream bits;
        SequenceParameterSet sps = { 0 };

        bits.position = 8;
        bits.size = format->header_length * 8;
        bits.data = format->header;
        bits.decoder = NULL;
        if (!h264bp_parse_sps(NULL, &bits, &sps)) {
            height_in_mbs = sps.height_in_mbs;
            width_in_mbs = sps.width_in_mbs;
            height = height_in_mbs * 16;
            width = width_in_mbs * 16;
            num_frames = h264bp_max_dpb_frames(&sps, NULL) + 3;
        } else {
            height = 576;
            width = 720;
            height_in_mbs = 36;
            width_in_mbs = 45;
            num_frames = 15;
        }
    } else {
        height = format->height;
        width = format->width;
        height_in_mbs = height >> 4;
        width_in_mbs = width >> 4;
        num_frames = format->num_frames + 1;
    }
    SET_RECORD(0, 20, 8, 2)
    SET_RECORD(1, 1508, 8, 2)
    SET_RECORD(2, 12, 128, 17)
    SET_RECORD(3, 0x100000, 128, 17)
    SET_RECORD(4, sizeof(MemoryRecord) * (h264bp_bufapi_fxns.num_alloc() + 53), 128, 17)
    SET_RECORD(5, 4, 128, 17)
    SET_RECORD(6, 52, 128, 17)
    SET_RECORD(7, 428032, 128, 17)
    SET_RECORD(8, 55808, 128, 17)
    SET_RECORD(9, 24, 128, 17)
    SET_RECORD(10, 16, 128, 17)
    SET_RECORD(11, 2472, 128, 17)
    SET_RECORD(12, 520, 128, 17)
    SET_RECORD(13, 16, 8, 2)
    SET_RECORD(14, 500, 8, 2)
    SET_RECORD(15, 384, 8, 2)
    SET_RECORD(16, 188, 8, 2)
    SET_RECORD(17, 1620, 8, 2)
    SET_RECORD(18, (height_in_mbs + 2) * (width_in_mbs * 2 + 4), 128, 17)
    SET_RECORD(19, (width_in_mbs + 2) * (height_in_mbs + 2) * 16 + (width_in_mbs + 2) * (height_in_mbs + 2) * 8, 128, 17)
    SET_RECORD(20, (width_in_mbs + 2) * (height_in_mbs + 2) * 16, 128, 17)
    SET_RECORD(21, 4864, 128, 17)
    SET_RECORD(22, 4864, 128, 17)
    state_bytes = 60584 + width_in_mbs * 32 + width + (width >> 1) * 2;
    SET_RECORD(23, state_bytes, 8, 2)
    SET_RECORD(24, width_in_mbs * 4, 8, 2)
    SET_RECORD(25, width_in_mbs * 4, 8, 2)
    SET_RECORD(26, width_in_mbs * 4 + 32, 8, 2)
    SET_RECORD(27, width_in_mbs * 16 + 32, 8, 2)
    SET_RECORD(28, ((unsigned short)(height_in_mbs * width_in_mbs) + 7) >> 3, 8, 2)
    SET_RECORD(29, 26, 8, 2)
    SET_RECORD(30, width_in_mbs * 2 + 2, 8, 2)
    SET_RECORD(31, width_in_mbs * 4, 8, 2)
    SET_RECORD(32, (width_in_mbs + 2) * (height_in_mbs + 2) * 128, 128, 17)
    SET_RECORD(33, 192, 128, 17)
    SET_RECORD(34, 2508, 128, 17)
    SET_RECORD(35, num_frames * ((height + 40) * (width + 48) + ((width >> 1) + 16) * ((height >> 1) + 16) * 2), 128, 17)
    records[23].size += h264bp_conceal_records(records, state_bytes);
    ((PoolAlloc)h264bp_bufapi_fxns.alloc)(NULL, NULL, &records[53]);
    return h264bp_bufapi_fxns.num_alloc() + 53;
}
