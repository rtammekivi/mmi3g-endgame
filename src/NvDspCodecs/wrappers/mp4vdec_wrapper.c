#include "video_decoder.h"

VideoFrame *mp4vdec_frame;

int mp4vdec_setup(Codec *codec);
int mp4vdec_create(Codec *codec);
int mp4vdec_process(Codec *codec, unsigned *consumed);
int mp4vdec_delete(Codec *codec);

int mp4vdec_init(Codec **codec)
{
    Mpeg4Decoder *decoder = 0;

    decoder = nv_mem_calloc(heap_video, sizeof(Mpeg4Decoder), 4);
    if (decoder == 0)
        return 1;
    decoder->codec.task.handler = codec_message_handler;
    decoder->codec.format = nv_mem_calloc(heap_shared, sizeof(VideoFormat), SHARED_ALIGN);
    decoder->codec.format_size = sizeof(VideoFormat);
    *codec = &decoder->codec;
    (*codec)->type = 0x500;
    (*codec)->setup = mp4vdec_setup;
    (*codec)->create = mp4vdec_create;
    (*codec)->process = mp4vdec_process;
    (*codec)->delete = mp4vdec_delete;
    return 0;
}

int mp4vdec_exit(Codec *codec)
{
    nv_mem_free(heap_shared, codec->format, sizeof(VideoFormat));
    nv_mem_free(heap_video, codec, sizeof(Mpeg4Decoder));
    return 0;
}

int mp4vdec_setup(Codec *codec)
{
    Mpeg4Decoder *decoder = (Mpeg4Decoder *)codec;
    CodecTask *task = &codec->task;

    task->name = "MP4VDEC";
    task->kind = CODEC_KIND_VIDEO;
    task->priority = VIDEO_TASK_PRIORITY;
    task->stack_heap = heap_system;
    task->stack_size = VIDEO_TASK_STACK;
    codec->buffer_size = VIDEO_BITSTREAM_SIZE;
    codec->host_buffer_size = VIDEO_BITSTREAM_SIZE;
    codec->host_block_size = VIDEO_RING_THRESHOLD;
    codec->low_water_mark = VIDEO_LOW_WATER_MARK;
    codec->high_water_mark = VIDEO_HIGH_WATER_MARK;
    codec->created = 0;
    decoder->unknown_512 = 1;
    decoder->first = 1;
    decoder->need_frame = 1;
    codec_base_init(codec, heap_video);
    codec_event_pool_init(codec, CODEC_EVENTS, heap_video);
    return 0;
}

int mp4vdec_create(Codec *codec)
{
    Mpeg4Decoder *decoder = (Mpeg4Decoder *)codec;
    int status;
    IVIDDEC_Obj *handle;
    IVIDDEC_Fxns *fxns = &var_8093e6c0;
    IDMA2_Fxns *dma = &var_8093e6f4;
    IVIDDEC_Params *params;
    IALG_MemRec *memtab;
    XDM_BufDesc *in = 0;
    XDM_BufDesc *out = 0;
    unsigned records;
    unsigned count;
    VideoFormat *format = decoder->codec.format;
    unsigned scale = 1;

    nv_cache_inv(format, sizeof(VideoFormat));
    in = &decoder->in;
    in->bufs = decoder->in_pointers;
    in->bufSizes = decoder->in_sizes;
    in->numBufs = 1;
    out = &decoder->out;
    out->bufs = decoder->out_pointers;
    out->bufSizes = decoder->out_sizes;
    out->numBufs = 1;
    params = &decoder->params;
    params->codec_id = 4;
    params->forceChromaFormat = 2;
    params->maxHeight = 576;
    params->maxWidth = 720;
    params->unknown_28 = 5;
    records = fxns->algNumAlloc();
    memtab = nv_mem_calloc(heap_video, records * sizeof(IALG_MemRec), 4);
    count = fxns->algAlloc(params, 0, memtab);
    status = memtab_alloc(memtab, count, heap_video);
    if (status) {
        nv_mem_free(heap_video, memtab, records * sizeof(IALG_MemRec));
        return 1;
    }
    handle = memtab[0].base;
    handle->fxns = fxns;
    handle->codec = codec;
    handle->fxns->algInit(handle, memtab, 0, params);
    nv_mem_free(heap_video, memtab, records * sizeof(IALG_MemRec));
    {
        IVIDDEC_DynamicParams dynamic_params = { sizeof(IVIDDEC_DynamicParams), 0, 0, VIDEO_PITCH };

        handle->fxns->control(handle, XDM_SETPARAMS, &dynamic_params, 0);
        {
            CacheFunctions functions;

            functions.size = sizeof(CacheFunctions);
            functions.cache_op = codec_cache_op;
            dynamic_params.functions = &functions;
            handle->fxns->control(handle, CODEC_SET_CACHE_FUNCTIONS, &dynamic_params, 0);
        }
        {
            DmaFunctions functions = {
                sizeof(DmaFunctions),
                {
                    decoder_dma_configure,
                    decoder_dma_start,
                    fn_807d9b44,
                    decoder_dma_wait,
                    fn_807d9b40,
                    decoder_dma_done,
                    fn_807d9b58,
                    fn_807d9a60,
                    fn_807d9a20,
                    fn_807d9a00,
                    fn_807d9b50,
                    fn_807d9b48,
                    fn_807d9b54,
                    fn_807d9b4c,
                },
            };

            dynamic_params.functions = &functions;
            handle->fxns->control(handle, CODEC_SET_DMA_FUNCTIONS, &dynamic_params, 0);
        }
    }
    dman_grant_channels(dma, handle, &codec->dma_channels);
    decoder->height = format->height;
    decoder->width = format->width;
    decoder->handle = handle;
    video_display_open(codec, format->frame_rate, format->height, format->width);
    scale = FRAME_PIXELS / (decoder->height * decoder->width);
    codec->low_water_mark = VIDEO_LOW_WATER_MARK / scale;
    codec->high_water_mark = VIDEO_HIGH_WATER_MARK / scale;
    codec->current_low_water_mark = codec->low_water_mark;
    decoder->first = 0;
    codec->created = 1;
    return 0;
}

int mp4vdec_delete(Codec *codec)
{
    IALG_MemRec *memtab;
    unsigned records;
    unsigned count;
    Mpeg4Decoder *decoder = (Mpeg4Decoder *)codec;
    IVIDDEC_Obj *handle = decoder->handle;
    int status;
    IDMA2_Fxns *dma = &var_8093e6f4;

    codec_event_pool_free(codec, CODEC_EVENTS, heap_video);
    codec_base_free(codec, heap_video);
    if (codec->created == 1) {
        video_display_close(codec);
        dman_release_channels(dma, handle, &codec->dma_channels);
        records = handle->fxns->algNumAlloc();
        memtab = nv_mem_calloc(heap_video, records * sizeof(IALG_MemRec), 4);
        count = handle->fxns->algFree(handle, memtab);
        status = memtab_free(memtab, count, heap_video);
        nv_mem_free(heap_video, memtab, records * sizeof(IALG_MemRec));
        if (status)
            return 1;
        return 0;
    }
    return 0;
}

#ifdef IMPROVED
static unsigned visual_object_header(Codec *codec)
{
    unsigned char *data = codec->read_pointer;
    unsigned i;

    if (data[0] || data[1] || data[2] != 1 || (data[3] != 0xb0 && data[3] != 0xb5))
        return 0;
    for (i = 4; i + 4 < codec->inBufRemaining; i++) {
        if (data[i] == 0 && data[i + 1] == 0 && data[i + 2] == 1)
            return i;
    }
    return 0;
}
#endif

int mp4vdec_process(Codec *codec, unsigned *consumed)
{
    Mpeg4Decoder *decoder = (Mpeg4Decoder *)codec;
    IVIDDEC_Obj *handle = decoder->handle;
    XDM_BufDesc *in = 0;
    XDM_BufDesc *out = 0;
    IVIDDEC_InArgs in_args;
    IVIDDEC_OutArgs out_args;
    int flags;
    IVIDDEC_Status status;
    int result;
    short pts_valid = 0;
    long long pts;
    int length;
    int offset;

    if (codec->flush == 0) {
#ifdef IMPROVED
        if (decoder->flushed && (offset = visual_object_header(codec)) != 0) {
            *consumed = offset;
            return 0;
        }
#endif
        in = &decoder->in;
        in->bufs[0] = codec->read_pointer;
        in->numBufs = 1;
        in->bufSizes[0] = codec->inBufRemaining;
        in_args.flags = &flags;
        *in_args.flags = 128;
        in_args.numBytes = codec->inBufRemaining;
        out_args.flags = 0;
        out_args.size = 20;
        out_args.unknown_24[0] = 0;
        handle->fxns->process(handle, in, 0, &in_args, &out_args);
        offset = out_args.outputID;
        length = out_args.bytesConsumed;
        in->bufs[0] = codec->read_pointer + offset;
        in->bufSizes[0] = length;
        in_args.numBytes = length;
        in_args.size = 0;
        *in_args.flags = 16;
        if (out_args.flags & 64) {
            *in_args.flags |= 64;
            result = handle->fxns->process(handle, in, out, &in_args, &out_args);
            *consumed = length + offset;
            return 0;
        }
        av_stream_get_pts(codec, out_args.bytesConsumed, &pts_valid, &pts);
        if (decoder->need_frame) {
            video_display_get_frame(codec, &mp4vdec_frame);
            decoder->need_frame = 0;
        }
        mp4vdec_frame->width = decoder->width;
        mp4vdec_frame->height = decoder->height;
        in_args.inputID = pts;
        out = &decoder->out;
        out->numBufs = 3;
        out->bufSizes[0] = decoder->height * decoder->width;
        out->bufSizes[1] = out->bufSizes[2] = out->bufSizes[0] >> 1;
        out->bufs[0] = mp4vdec_frame->y;
        out->bufs[1] = mp4vdec_frame->u;
        out->bufs[2] = mp4vdec_frame->v;
        result = handle->fxns->process(handle, in, out, &in_args, &out_args);
        *consumed = length + offset;
        if (0 == (OUT_FLUSHED & out_args.flags) || out_args.decodedFrameType == 16 ||
            out_args.decodedFrameType == 17 || out_args.decodedFrameType == 18)
            return 0;
        mp4vdec_frame->unknown_8 = 0;
        mp4vdec_frame->scan = SCAN_BY_FIELD_ORDER;
        mp4vdec_frame->pts = out_args.outputID;
#ifdef IMPROVED
        if (decoder->flushed)
            mp4vdec_frame->pts = 0;
        decoder->flushed = 0;
#endif
        mp4vdec_frame->pts_valid = mp4vdec_frame->pts != 0 ? 1 : 0;
        mp4vdec_frame->field_order = TOP_FIELD_FIRST(out_args.field_order);
        mp4vdec_frame->repeat = out_args.repeat;
        video_display_queue_picture(codec, mp4vdec_frame);
        decoder->need_frame = 1;
    } else {
        handle->fxns->control(handle, XDM_FLUSH, 0, &status);
#ifdef IMPROVED
        flags = 32;
        in_args.flags = &flags;
#endif
        for (;;) {
            if (decoder->need_frame) {
                video_display_get_frame(codec, &mp4vdec_frame);
                decoder->need_frame = 0;
            }
            out = &decoder->out;
            out->numBufs = 3;
            out->bufSizes[0] = decoder->width * decoder->height;
            out->bufSizes[1] = out->bufSizes[2] = out->bufSizes[0] >> 1;
            out->bufs[0] = mp4vdec_frame->y;
            out->bufs[1] = mp4vdec_frame->u;
            out->bufs[2] = mp4vdec_frame->v;
            result = handle->fxns->process(handle, 0, out, &in_args, &out_args);
            if (!(out_args.flags & OUT_FLUSHED))
                break;
            mp4vdec_frame->unknown_8 = 0;
            mp4vdec_frame->scan = SCAN_BY_FIELD_ORDER;
            mp4vdec_frame->pts = out_args.outputID;
            mp4vdec_frame->pts_valid = mp4vdec_frame->pts ? 1 : 0;
            mp4vdec_frame->field_order = TOP_FIELD_FIRST(out_args.field_order);
            mp4vdec_frame->repeat = out_args.repeat;
            video_display_queue_picture(codec, mp4vdec_frame);
            decoder->need_frame = 1;
        }
        codec->flush = 0;
#ifdef IMPROVED
        decoder->flushed = 1;
#endif
    }
    return 0;
}
