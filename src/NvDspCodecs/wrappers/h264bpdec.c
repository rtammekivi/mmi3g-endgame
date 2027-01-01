#line 1 "h264bpdec.c"
#include "video_codec.h"
#include "h264bpdec.h"

#define CODEC_TYPE_H264BP 0x1000
#define VIDEO_CODEC_ID_H264BP 1

#ifdef IMPROVED
#include "../c64avc/avchigh.h"
#define MAX_WIDTH 800
#define MAX_HEIGHT(height) ((height) > 480 ? 576 : 480)
#define NEXT_PICTURE 4
#define PICTURE_PTS decoder->pts
#define FIELD_ORDER 1
#define QUEUE_PICTURE pcipic_queue_picture
#else
#define MAX_WIDTH 720
#define MAX_HEIGHT(height) 480
#define NEXT_PICTURE 0
#define PICTURE_PTS out_args.outputID
#define FIELD_ORDER 0
#define QUEUE_PICTURE video_display_queue_picture
#endif

static VideoFrame *h264bpdec_frame;

int h264bpdec_setup(Codec *codec);
int h264bpdec_create(Codec *codec);
int h264bpdec_delete(Codec *codec);
int h264bpdec_process(Codec *codec, unsigned *consumed);

int h264bpdec_init(Codec **codec)
{
    Codec *decoder = 0;

    decoder = nv_mem_calloc(heap_video, sizeof(H264BpDecoder), 4);
    if (!decoder) {
        return 1;
    }
    decoder->task.handler = codec_message_handler;
    decoder->format = nv_mem_calloc(heap_shared, sizeof(VideoFormat), 128);
    decoder->format_size = sizeof(VideoFormat);
    *codec = decoder;
    (*codec)->type = CODEC_TYPE_H264BP;
    (*codec)->setup = h264bpdec_setup;
    (*codec)->create = h264bpdec_create;
    (*codec)->process = h264bpdec_process;
    (*codec)->delete = h264bpdec_delete;
    return 0;
}

int h264bpdec_exit(Codec *codec)
{
    H264BpDecoder *decoder = (H264BpDecoder *)codec;

    nv_mem_free(heap_shared, decoder->codec.format, decoder->codec.format_size);
    nv_mem_free(heap_video, codec, sizeof(H264BpDecoder));
    return 0;
}

int h264bpdec_setup(Codec *codec)
{
    H264BpDecoder *decoder = (H264BpDecoder *)codec;
    CodecTask *task = (CodecTask *)codec;

    task->name = "H264BPDEC";
    task->kind = CODEC_KIND_VIDEO;
    task->priority = 5;
    task->stack_heap = heap_system;
    task->stack_size = 10240;
    codec->buffer_size = 0x100000;
    codec->host_buffer_size = 0x100000;
    codec->host_block_size = 0x20000;
    codec->created = 0;
    codec->low_water_mark = 0x20000;
    codec->high_water_mark = 0xc0000;
    decoder->unknown_512 = 1;
    decoder->unknown_852 = 1;
    decoder->frame_needed = 1;
    codec_base_init(codec, heap_video);
    codec_event_pool_init(codec, VIDEO_EVENT_COUNT, heap_video);
    return 0;
}

int h264bpdec_create(Codec *codec)
{
    H264BpDecoder *decoder = (H264BpDecoder *)codec;
    int result;
    VideoHandle *handle;
    VideoFunctions *functions = &var_8093e6c0;
    void *dma_functions = var_8093e6f4;
    VideoParams *params;
    IALG_MemRec *records;
    XDM_BufDesc *input = 0;
    XDM_BufDesc *output = 0;
    unsigned record_count;
    int used_count;
    VideoFormat *format = decoder->codec.format;
    unsigned scale = 1;

    nv_cache_inv(format, sizeof(VideoFormat));
    input = &decoder->input;
    input->bufs = decoder->input_buffers;
    input->bufSizes = decoder->input_sizes;
    input->numBufs = 1;
    output = &decoder->output;
    output->bufs = decoder->output_buffers;
    output->bufSizes = decoder->output_sizes;
    output->numBufs = 1;
    params = &decoder->params;
    params->codec_id = VIDEO_CODEC_ID_H264BP;
    params->forceChromaFormat = 2;
    params->maxHeight = MAX_HEIGHT(format->height);
    params->maxWidth = MAX_WIDTH;
    params->unknown_28 = 5;
    params->unknown_245 = 1;
#ifdef IMPROVED
    params->displayDelay = 1;
#endif
    record_count = functions->algNumAlloc();
    records = nv_mem_calloc(heap_video, record_count * sizeof(IALG_MemRec), 4);
    used_count = functions->algAlloc(params, 0, records);
    result = memtab_alloc(records, used_count, heap_video);
    if (result) {
        nv_mem_free(heap_video, records, record_count * sizeof(IALG_MemRec));
        return 1;
    }
    handle = records[0].base;
    handle->functions = functions;
    handle->codec = codec;
    handle->functions->algInit(handle, records, 0, params);
    nv_mem_free(heap_video, records, record_count * sizeof(IALG_MemRec));
    {
        VideoDynamicParams dynamic_params = { sizeof(VideoDynamicParams), 0, 0, MAX_WIDTH, 0, 0 };

        handle->functions->control(handle, XDM_SETPARAMS, &dynamic_params, 0);
        {
            VideoCacheFunction cache_function;

            cache_function.size = sizeof(VideoCacheFunction);
            cache_function.cache_op = codec_cache_op;
            dynamic_params.functions = &cache_function;
            handle->functions->control(handle, VIDEO_SET_CACHE_FUNCTION, &dynamic_params, 0);
        }
        {
            VideoDmaFunctions dma = VIDEO_DMA_FUNCTIONS;

            dynamic_params.functions = &dma;
            handle->functions->control(handle, VIDEO_SET_DMA_FUNCTIONS, &dynamic_params, 0);
        }
    }
    dman_grant_channels(dma_functions, handle, &codec->dma_channels);
    decoder->height = format->height;
    decoder->width = format->width;
    decoder->handle = handle;
    video_display_open(codec, format->frame_rate, format->height, format->width);
    scale = VIDEO_MAX_PIXELS / (format->height * format->width);
    codec->low_water_mark = 0x20000 / scale;
    codec->high_water_mark = 0xc0000 / scale;
    codec->current_low_water_mark = codec->low_water_mark;
    decoder->unknown_852 = 0;
    codec->created = 1;
    return 0;
}

int h264bpdec_delete(Codec *codec)
{
    IALG_MemRec *records;
    unsigned record_count;
    int used_count;
    int result;
    H264BpDecoder *decoder = (H264BpDecoder *)codec;
    VideoHandle *handle = decoder->handle;
    void *dma_functions = var_8093e6f4;

#ifdef IMPROVED
    if (AVCHIGH->remove(codec))
        return 0;
#endif
    codec_event_pool_free(codec, VIDEO_EVENT_COUNT, heap_video);
    codec_base_free(codec, heap_video);
    if (codec->created == 1) {
        video_display_close(codec);
        dman_release_channels(dma_functions, handle, &codec->dma_channels);
        record_count = handle->functions->algNumAlloc();
        records = nv_mem_calloc(heap_video, record_count * sizeof(IALG_MemRec), 4);
        used_count = handle->functions->algFree(handle, records);
        result = memtab_free(records, used_count, heap_video);
        nv_mem_free(heap_video, records, record_count * sizeof(IALG_MemRec));
        if (result) {
            return 1;
        }
        return 0;
    }
    return 0;
}

#ifndef IMPROVED
int h264bpdec_find_start_code(unsigned char *data, unsigned size, unsigned char **start, unsigned *length)
{
    unsigned char *position = data;
    unsigned zeros = 0;
    unsigned remaining = size;
    int result = 1;

    while (remaining) {
        if (*position == 0)
            zeros++;
        else if (*position == 1 && zeros >= 2) {
            position++;
            *start = position;
            *length = zeros + 1;
            result = 0;
            break;
        } else
            zeros = 0;
        position++;
    }
    return result;
}
#endif

int h264bpdec_process(Codec *codec, unsigned *consumed)
{
    H264BpDecoder *decoder = (H264BpDecoder *)codec;
    VideoHandle *handle = decoder->handle;
    XDM_BufDesc *input = 0;
    XDM_BufDesc *output = 0;
    VideoInArgs in_args;
    VideoOutArgs out_args;
    unsigned flags;
    VideoStatus status;
    int result;
    unsigned short pts_valid = 0;
    long long pts = 0;

#ifdef IMPROVED
    if (AVCHIGH->process(codec, consumed, &result))
        return result;
#endif
    if (!codec->flush) {
        av_stream_get_pts(codec, NEXT_PICTURE, &pts_valid, &pts);
#ifdef IMPROVED
        if (pts_valid)
            decoder->pts = pts;
#endif
        if (decoder->frame_needed) {
            video_display_get_frame(codec, &h264bpdec_frame);
            decoder->frame_needed = 0;
        }
        h264bpdec_frame->width = decoder->width;
        h264bpdec_frame->height = decoder->height;
        input = &decoder->input;
        input->bufs[0] = codec->read_pointer;
        input->numBufs = 1;
        input->bufSizes[0] = codec->inBufRemaining;
        output = &decoder->output;
        output->numBufs = 3;
        output->bufSizes[0] = decoder->height * decoder->width;
        output->bufSizes[1] = output->bufSizes[2] = output->bufSizes[0] >> 1;
        output->bufs[0] = h264bpdec_frame->y;
        output->bufs[1] = h264bpdec_frame->u;
        output->bufs[2] = h264bpdec_frame->v;
        in_args.size = sizeof(VideoInArgs);
        in_args.inputID = 0;
        in_args.flags = &flags;
        *in_args.flags = 32;
        if (codec->end_of_stream == 1) {
            *in_args.flags |= 1;
        }
        in_args.inputID = pts;
        in_args.numBytes = codec->inBufRemaining;
        out_args.size = sizeof(VideoOutArgs);
        result = handle->functions->process(handle, input, output, &in_args, &out_args);
        if (out_args.bytesConsumed) {
            *consumed = out_args.bytesConsumed;
        } else {
            *consumed = codec->inBufRemaining;
        }
        if (result) {
            return 1;
        }
        while (out_args.display_count) {
            h264bpdec_frame->unknown_8 = 0;
            h264bpdec_frame->scan = 3;
            h264bpdec_frame->pts = PICTURE_PTS;
            h264bpdec_frame->pts_valid = h264bpdec_frame->pts ? 1 : 0;
            h264bpdec_frame->field_order = FIELD_ORDER;
            h264bpdec_frame->unknown_14 = 0;
            QUEUE_PICTURE(codec, h264bpdec_frame);
            decoder->frame_needed = 1;
            out_args.display_count--;
            if (out_args.display_count) {
                video_display_get_frame(codec, &h264bpdec_frame);
                decoder->frame_needed = 0;
                output = &decoder->output;
                output->numBufs = 3;
                output->bufSizes[0] = decoder->height * decoder->width;
                output->bufSizes[1] = output->bufSizes[2] = output->bufSizes[0] >> 1;
                output->bufs[0] = h264bpdec_frame->y;
                output->bufs[1] = h264bpdec_frame->u;
                output->bufs[2] = h264bpdec_frame->v;
                result = handle->functions->process(handle, 0, output, &in_args, &out_args);
            }
        }
        return 0;
    } else {
        handle->functions->control(handle, XDM_FLUSH, 0, &status);
#ifdef IMPROVED
        flags = 32;
        in_args.flags = &flags;
#endif
        while (1) {
            if (decoder->frame_needed) {
                video_display_get_frame(codec, &h264bpdec_frame);
                decoder->frame_needed = 0;
            }
            output = &decoder->output;
            output->numBufs = 3;
            output->bufSizes[0] = decoder->height * decoder->width;
            output->bufSizes[1] = output->bufSizes[2] = output->bufSizes[0] >> 1;
            output->bufs[0] = h264bpdec_frame->y;
            output->bufs[1] = h264bpdec_frame->u;
            output->bufs[2] = h264bpdec_frame->v;
            result = handle->functions->process(handle, 0, output, &in_args, &out_args);
            if (!(out_args.flags & VIDEO_FLAG_FLUSHED)) {
                break;
            }
            h264bpdec_frame->unknown_8 = 0;
            h264bpdec_frame->scan = 3;
            h264bpdec_frame->pts = PICTURE_PTS;
            h264bpdec_frame->pts_valid = h264bpdec_frame->pts ? 1 : 0;
            h264bpdec_frame->field_order = FIELD_ORDER;
            h264bpdec_frame->unknown_14 = 0;
            QUEUE_PICTURE(codec, h264bpdec_frame);
            decoder->frame_needed = 1;
        }
        codec->flush = 0;
#ifdef IMPROVED
        decoder->pts = 0;
#endif
        return 0;
    }
}
