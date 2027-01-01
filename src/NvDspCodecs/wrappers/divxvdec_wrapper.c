#include "video_decoder.h"

VideoFrame *divxvdec_frame;

int divxvdec_setup(Codec *codec);
int divxvdec_create(Codec *codec);
int divxvdec_process(Codec *codec, unsigned *consumed);
int divxvdec_delete(Codec *codec);

int divxvdec_init(Codec **codec)
{
    VideoDecoder *decoder = 0;

    decoder = nv_mem_calloc(heap_video, sizeof(VideoDecoder), 4);
    if (decoder == 0)
        return 1;
    decoder->codec.task.handler = codec_message_handler;
    decoder->codec.format = nv_mem_calloc(heap_shared, sizeof(VideoFormat), SHARED_ALIGN);
    decoder->codec.format_size = sizeof(VideoFormat);
    *codec = &decoder->codec;
    (*codec)->type = 0xe00;
    (*codec)->setup = divxvdec_setup;
    (*codec)->create = divxvdec_create;
    (*codec)->process = divxvdec_process;
    (*codec)->delete = divxvdec_delete;
    return 0;
}

int divxvdec_exit(Codec *codec)
{
    nv_mem_free(heap_shared, codec->format, sizeof(VideoFormat));
    nv_mem_free(heap_video, codec, sizeof(VideoDecoder));
    return 0;
}

int divxvdec_setup(Codec *codec)
{
    VideoDecoder *decoder = (VideoDecoder *)codec;
    CodecTask *task = &codec->task;

    task->name = "DIVXVDEC";
    task->kind = CODEC_KIND_VIDEO;
    task->priority = VIDEO_TASK_PRIORITY;
    task->stack_heap = heap_system;
    task->stack_size = VIDEO_TASK_STACK;
    codec->buffer_size = VIDEO_BITSTREAM_SIZE;
    codec->host_buffer_size = VIDEO_BITSTREAM_SIZE;
    codec->host_block_size = VIDEO_RING_THRESHOLD;
    codec->created = 0;
    codec->low_water_mark = VIDEO_LOW_WATER_MARK;
    codec->high_water_mark = VIDEO_HIGH_WATER_MARK;
    decoder->unknown_512 = 1;
    decoder->first = 1;
    decoder->need_frame = 1;
    codec_base_init(codec, heap_video);
    codec_event_pool_init(codec, CODEC_EVENTS, heap_video);
    return 0;
}

int divxvdec_create(Codec *codec)
{
    VideoDecoder *decoder = (VideoDecoder *)codec;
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
    unsigned scale;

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
    params->codec_id = 10;
    params->forceChromaFormat = 2;
    params->maxHeight = format->height;
    params->maxWidth = format->width;
    params->unknown_28 = 0;
    params->unknown_245 = 0;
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

int divxvdec_delete(Codec *codec)
{
    IALG_MemRec *memtab;
    unsigned records;
    unsigned count;
    int status;
    VideoDecoder *decoder = (VideoDecoder *)codec;
    IVIDDEC_Obj *handle = decoder->handle;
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

int divxvdec_process(Codec *codec, unsigned *consumed)
{
    VideoDecoder *decoder = (VideoDecoder *)codec;
    IVIDDEC_Obj *handle = decoder->handle;
    XDM_BufDesc *in = 0;
    XDM_BufDesc *out = 0;
    IVIDDEC_InArgs in_args;
    IVIDDEC_OutArgs out_args;
    int flags;
    IVIDDEC_Status status;
    int result;
    short pts_valid = 0;
    long long pts = 0;

    if (codec->flush == 0) {
        if (decoder->need_frame) {
            video_display_get_frame(codec, &divxvdec_frame);
            decoder->need_frame = 0;
        }
        divxvdec_frame->width = decoder->width;
        divxvdec_frame->height = decoder->height;
        av_stream_get_pts(codec, 0, &pts_valid, &pts);
        in_args.inputID = pts;
        in = &decoder->in;
        in->bufs[0] = codec->read_pointer;
        in->numBufs = 1;
        in->bufSizes[0] = codec->inBufRemaining;
        out = &decoder->out;
        out->numBufs = 3;
        out->bufSizes[0] = decoder->height * decoder->width;
        out->bufSizes[1] = out->bufSizes[2] = out->bufSizes[0] >> 1;
        out->bufs[0] = divxvdec_frame->y;
        out->bufs[1] = divxvdec_frame->u;
        out->bufs[2] = divxvdec_frame->v;
        in_args.size = sizeof(in_args);
        in_args.flags = &flags;
        *in_args.flags = 32;
        in_args.numBytes = codec->inBufRemaining;
        out_args.size = sizeof(out_args);
        result = handle->fxns->process(handle, in, out, &in_args, &out_args);
        if (result) {
            *consumed = codec->inBufRemaining;
            return 1;
        }
        *consumed = out_args.bytesConsumed;
        if (0 == (OUT_FLUSHED & out_args.flags))
            return 0;
        divxvdec_frame->unknown_8 = 0;
        divxvdec_frame->scan = SCAN_BY_FIELD_ORDER;
        divxvdec_frame->pts = out_args.outputID;
        divxvdec_frame->pts_valid = divxvdec_frame->pts != 0 ? 1 : 0;
        divxvdec_frame->field_order = TOP_FIELD_FIRST(out_args.field_order);
        divxvdec_frame->repeat = out_args.repeat;
        video_display_queue_picture(codec, divxvdec_frame);
        decoder->need_frame = 1;
    } else {
        handle->fxns->control(handle, XDM_FLUSH, 0, &status);
#ifdef IMPROVED
        flags = 32;
        in_args.flags = &flags;
#endif
        for (;;) {
            if (decoder->need_frame) {
                video_display_get_frame(codec, &divxvdec_frame);
                decoder->need_frame = 0;
            }
            out = &decoder->out;
            out->numBufs = 3;
            out->bufSizes[0] = decoder->width * decoder->height;
            out->bufSizes[1] = out->bufSizes[2] = out->bufSizes[0] >> 1;
            out->bufs[0] = divxvdec_frame->y;
            out->bufs[1] = divxvdec_frame->u;
            out->bufs[2] = divxvdec_frame->v;
            result = handle->fxns->process(handle, 0, out, &in_args, &out_args);
            if (!(out_args.flags & OUT_FLUSHED))
                break;
            divxvdec_frame->unknown_8 = 0;
            divxvdec_frame->scan = SCAN_BY_FIELD_ORDER;
            divxvdec_frame->pts = out_args.outputID;
            divxvdec_frame->pts_valid = divxvdec_frame->pts ? 1 : 0;
            divxvdec_frame->field_order = TOP_FIELD_FIRST(out_args.field_order);
            divxvdec_frame->repeat = out_args.repeat;
            video_display_queue_picture(codec, divxvdec_frame);
            decoder->need_frame = 1;
        }
        codec->flush = 0;
    }
    return 0;
}
