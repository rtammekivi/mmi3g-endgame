#line 1 "NvWrapper_WMVVideoDecoder.c"
#include <assert.h>
#include "video_codec.h"

#define CODEC_TYPE_WMV 0xf00

#define XDM_GETBUFINFO 6

#define WMV_FRAME_SIZE_COUNT 300
#define WMV_NO_FRAME -1

typedef struct {
    int size;
    int maxHeight;
    int maxWidth;
    int maxFrameRate;
    int maxBitRate;
    int dataEndianness;
    int forceChromaFormat;
} WmvParams;

typedef struct {
    int size;
    int decodeHeader;
    int unknown_8;
    int displayWidth;
    int unknown_16;
} WmvDynamicParams;

typedef struct {
    int size;
    int numBytes;
    int inputID;
} WmvInArgs;

typedef struct {
    int size;
    int extendedError;
    int bytesConsumed;
    int decodedFrameType;
    int outputID;
} WmvOutArgs;

struct WmvFunctions;

typedef struct {
    struct WmvFunctions *functions;
} WmvHandle;

typedef struct WmvFunctions {
    void *implementationId;
    void (*algActivate)(WmvHandle *handle);
    int (*algAlloc)(const WmvParams *params, void **parent_functions, IALG_MemRec *records);
    int (*algControl)(WmvHandle *handle, int command, void *status);
    void (*algDeactivate)(WmvHandle *handle);
    int (*algFree)(WmvHandle *handle, IALG_MemRec *records);
    int (*algInit)(WmvHandle *handle, const IALG_MemRec *records, WmvHandle *parent, const WmvParams *params);
    void (*algMoved)(WmvHandle *handle, const IALG_MemRec *records, WmvHandle *parent, const WmvParams *params);
    int (*algNumAlloc)(void);
    int (*process)(WmvHandle *handle, XDM_BufDesc *in, XDM_BufDesc *out, WmvInArgs *in_args, WmvOutArgs *out_args);
    int (*control)(WmvHandle *handle, int command, WmvDynamicParams *params, VideoStatus *status);
} WmvFunctions;

typedef struct {
    Codec codec;
    WmvHandle *handle;
    unsigned unknown_508;
    unsigned short unknown_512;
    unsigned short width;
    unsigned short height;
    WmvParams params;
    void *input_buffers[3];
    int input_sizes[3];
    void *output_buffers[3];
    int output_sizes[3];
    XDM_BufDesc input;
    XDM_BufDesc output;
    unsigned unknown_620[3];
    unsigned header_needed;
    unsigned frame_needed;
    unsigned unknown_640;
    unsigned input_size;
    unsigned seqHdrLength;
    unsigned unknown_652;
} WmvDecoder;

static VideoFrame *wmvdec_frame;

extern WmvFunctions var_8081bcd8;
extern unsigned char var_8081bd08[];

extern void *QUE_get(QUE_Handle queue);
extern void QUE_put(QUE_Handle queue, void *element);
extern int dman_grant_channels_wmv(void *functions, void *handle, DmaChannels *channels);

int wmvdec_setup(Codec *codec);
int wmvdec_create(Codec *codec);
int wmvdec_delete(Codec *codec);
int wmvdec_process(Codec *pCodec, unsigned *consumed);

int wmvdec_init(Codec **codec)
{
    Codec *decoder = 0;

    decoder = nv_mem_calloc(heap_video, sizeof(WmvDecoder), 4);
    if (!decoder) {
        return 1;
    }
    decoder->task.handler = codec_message_handler;
    decoder->format = nv_mem_calloc(heap_shared, sizeof(VideoFormat), 128);
    decoder->format_size = sizeof(VideoFormat);
    *codec = decoder;
    (*codec)->type = CODEC_TYPE_WMV;
    (*codec)->setup = wmvdec_setup;
    (*codec)->create = wmvdec_create;
    (*codec)->process = wmvdec_process;
    (*codec)->delete = wmvdec_delete;
    return 0;
}

int wmvdec_exit(Codec *codec)
{
    nv_mem_free(heap_shared, codec->format, sizeof(VideoFormat));
    nv_mem_free(heap_video, codec, sizeof(WmvDecoder));
    return 0;
}

int wmvdec_setup(Codec *codec)
{
    WmvDecoder *wmvdec = (WmvDecoder *)codec;
    CodecTask *task = (CodecTask *)codec;
    CodecFrameSize *frame_size;
    unsigned i;

    task->name = "WMVDEC";
    task->kind = CODEC_KIND_VIDEO;
    task->priority = 5;
    task->stack_heap = heap_system;
    task->stack_size = 10240;
    codec->buffer_size = 0x100000;
    codec->host_buffer_size = 0x100000;
    codec->host_block_size = 0x20000;
    codec->low_water_mark = 0x20000;
    codec->high_water_mark = 0xc0000;
    codec->process = wmvdec_process;
    codec->created = 0;
    codec_base_init(codec, heap_video);
    codec_event_pool_init(codec, VIDEO_EVENT_COUNT, heap_video);
    frame_size = codec->frame_sizes = nv_mem_calloc(heap_video, WMV_FRAME_SIZE_COUNT * sizeof(CodecFrameSize), 4);
    for (i = 0; i < WMV_FRAME_SIZE_COUNT; frame_size++, i++) {
        QUE_put(codec->free_frame_sizes, frame_size);
    }
    codec->frame_sizes_created = 1;
    wmvdec->unknown_512 = 1;
    wmvdec->header_needed = 1;
    wmvdec->frame_needed = 1;
    return 0;
}

int wmvdec_create(Codec *codec)
{
    WmvDecoder *wmvdec = (WmvDecoder *)codec;
    int result;
    WmvHandle *handle;
    WmvFunctions *functions = &var_8081bcd8;
    void *dma_functions = var_8081bd08;
    VideoStatus status;
    WmvParams *params;
    IALG_MemRec *records;
    XDM_BufDesc *input = 0;
    XDM_BufDesc *output = 0;
    unsigned record_count;
    VideoFormat *format = wmvdec->codec.format;
    unsigned scale = 1;

    nv_cache_inv(format, sizeof(VideoFormat));
    if (0 != (format->height & 1) || 0 != (format->width & 1)) {
        return 1;
    }
    input = &wmvdec->input;
    input->bufs = wmvdec->input_buffers;
    input->bufSizes = wmvdec->input_sizes;
    input->numBufs = 1;
    output = &wmvdec->output;
    output->bufs = wmvdec->output_buffers;
    output->bufSizes = wmvdec->output_sizes;
    output->numBufs = 1;
    params = &wmvdec->params;
    params->size = sizeof(WmvParams);
    params->dataEndianness = 1;
    params->forceChromaFormat = 2;
    params->maxHeight = format->height;
    params->maxWidth = format->width;
    record_count = functions->algNumAlloc();
    records = nv_mem_calloc(heap_video, record_count * sizeof(IALG_MemRec), 4);
    record_count = functions->algAlloc(params, 0, records);
    result = memtab_alloc(records, record_count, heap_video);
    if (result) {
        nv_mem_free(heap_video, records, record_count * sizeof(IALG_MemRec));
        return 1;
    }
    handle = records[0].base;
    handle->functions = functions;
    handle->functions->algInit(handle, records, 0, params);
    nv_mem_free(heap_video, records, record_count * sizeof(IALG_MemRec));
    handle->functions->control(handle, XDM_GETBUFINFO, 0, &status);
    wmvdec->input_size = status.unknown_8[8];
    dman_grant_channels_wmv(dma_functions, handle, &codec->dma_channels);
    wmvdec->height = format->height;
    wmvdec->width = format->width;
    wmvdec->seqHdrLength = format->header_size;
    wmvdec->handle = handle;
    video_display_open(codec, format->frame_rate, format->height, format->width);
    scale = VIDEO_MAX_PIXELS / (wmvdec->height * wmvdec->width);
    codec->low_water_mark = 0x20000 / scale;
    codec->high_water_mark = 0xc0000 / scale;
    codec->current_low_water_mark = codec->low_water_mark;
    wmvdec->header_needed = 1;
    codec->created = 1;
    return 0;
}

int wmvdec_delete(Codec *codec)
{
    IALG_MemRec *records;
    unsigned record_count;
    int result;
    WmvDecoder *wmvdec = (WmvDecoder *)codec;
    WmvHandle *handle = wmvdec->handle;
    void *dma_functions = var_8081bd08;

    codec_event_pool_free(codec, VIDEO_EVENT_COUNT, heap_video);
    codec_base_free(codec, heap_video);
    nv_mem_free(heap_video, codec->frame_sizes, WMV_FRAME_SIZE_COUNT * sizeof(CodecFrameSize));
    if (codec->created == 1) {
        video_display_close(codec);
        dman_release_channels(dma_functions, handle, &codec->dma_channels);
        record_count = handle->functions->algNumAlloc();
        records = nv_mem_calloc(heap_video, record_count * sizeof(IALG_MemRec), 4);
        record_count = handle->functions->algFree(handle, records);
        result = memtab_free(records, record_count, heap_video);
        nv_mem_free(heap_video, records, record_count * sizeof(IALG_MemRec));
        if (result) {
            return 1;
        }
        return 0;
    }
    return 0;
}

int wmvdec_process(Codec *pCodec, unsigned *consumed)
{
    WmvDecoder *wmvdec = (WmvDecoder *)pCodec;
    WmvHandle *handle = wmvdec->handle;
    XDM_BufDesc *input = 0;
    XDM_BufDesc *output = 0;
    WmvInArgs in_args;
    WmvOutArgs out_args;
    WmvDynamicParams dynamic_params;
    VideoStatus status;
    int result;
    unsigned short pts_valid = 0;
    long long pts = 0;
    CodecFrameSize *frame_size;
    unsigned size = 0;

    if (!pCodec->flush) {
        if (wmvdec->header_needed) {
            dynamic_params.decodeHeader = 0;
            dynamic_params.unknown_8 = 1;
            dynamic_params.displayWidth = 0;
            dynamic_params.unknown_16 = 0;
            handle->functions->control(handle, XDM_SETPARAMS, &dynamic_params, &status);
            input = &wmvdec->input;
            output = &wmvdec->output;
            input->bufs[0] = pCodec->read_pointer;
            input->numBufs = 1;
#line 317
            assert(pCodec->inBufRemaining > wmvdec->seqHdrLength);
            input->bufSizes[0] = wmvdec->seqHdrLength;
            in_args.numBytes = wmvdec->seqHdrLength;
            result = handle->functions->process(handle, input, output, &in_args, &out_args);
            if (!result) {
                dynamic_params.decodeHeader = 0;
                dynamic_params.unknown_8 = 0;
                dynamic_params.displayWidth = VIDEO_PITCH;
                dynamic_params.unknown_16 = 0;
                handle->functions->control(handle, XDM_SETPARAMS, &dynamic_params, &status);
            }
            *consumed = wmvdec->seqHdrLength;
            wmvdec->header_needed = 0;
            return 0;
        }
        if (wmvdec->frame_needed) {
            video_display_get_frame(pCodec, &wmvdec_frame);
            wmvdec->frame_needed = 0;
        }
        wmvdec_frame->width = wmvdec->width;
        wmvdec_frame->height = wmvdec->height;
        if (pCodec->pending_frame_sizes->next != pCodec->pending_frame_sizes) {
            frame_size = QUE_get(pCodec->pending_frame_sizes);
            size = frame_size->size;
            QUE_put(pCodec->free_frame_sizes, frame_size);
        } else if (pCodec->inBufRemaining > wmvdec->input_size)
            size = wmvdec->input_size;
        else
            size = pCodec->inBufRemaining;
        av_stream_get_pts(pCodec, size, &pts_valid, &pts);
        in_args.inputID = pts;
        input = &wmvdec->input;
        input->bufs[0] = pCodec->read_pointer;
        input->numBufs = 1;
        input->bufSizes[0] = size;
        output = &wmvdec->output;
        output->numBufs = 3;
        output->bufSizes[0] = wmvdec->width * wmvdec->height;
        output->bufSizes[1] = output->bufSizes[2] = output->bufSizes[0] >> 1;
        output->bufs[0] = wmvdec_frame->y;
        output->bufs[1] = wmvdec_frame->u;
        output->bufs[2] = wmvdec_frame->v;
        in_args.size = sizeof(WmvInArgs);
        in_args.numBytes = size;
        out_args.size = sizeof(WmvOutArgs);
        codec_status_set(pCodec, 14);
        result = handle->functions->process(handle, input, output, &in_args, &out_args);
        codec_status_set(pCodec, 15);
        if (result) {
            *consumed = size;
            return 1;
        }
        *consumed = out_args.bytesConsumed;
        if (out_args.decodedFrameType == WMV_NO_FRAME) {
            return 0;
        }
        wmvdec_frame->width = wmvdec->width;
        wmvdec_frame->height = wmvdec->height;
        wmvdec_frame->unknown_8 = 0;
        wmvdec_frame->scan = 3;
        wmvdec_frame->pts = out_args.outputID;
        wmvdec_frame->pts_valid = wmvdec_frame->pts ? 1 : 0;
        wmvdec_frame->field_order = TOP_FIELD_FIRST(0);
        wmvdec_frame->unknown_14 = 0;
        video_display_queue_picture(pCodec, wmvdec_frame);
        wmvdec->frame_needed = 1;
    } else {
        handle->functions->control(handle, XDM_FLUSH, 0, &status);
        while (1) {
            if (wmvdec->frame_needed) {
                video_display_get_frame(pCodec, &wmvdec_frame);
                wmvdec->frame_needed = 0;
            }
            output = &wmvdec->output;
            output->numBufs = 3;
            output->bufSizes[0] = wmvdec->height * wmvdec->width;
            output->bufSizes[1] = output->bufSizes[2] = output->bufSizes[0] >> 1;
            output->bufs[0] = wmvdec_frame->y;
            output->bufs[1] = wmvdec_frame->u;
            output->bufs[2] = wmvdec_frame->v;
            result = handle->functions->process(handle, 0, output, &in_args, &out_args);
            if (out_args.decodedFrameType == WMV_NO_FRAME) {
                break;
            }
            wmvdec_frame->unknown_8 = 0;
            wmvdec_frame->scan = 3;
            wmvdec_frame->pts = out_args.outputID;
            wmvdec_frame->pts_valid = 0;
            if (wmvdec_frame->pts) {
                wmvdec_frame->pts_valid = 1;
            }
            wmvdec_frame->field_order = TOP_FIELD_FIRST(0);
            wmvdec_frame->unknown_14 = 0;
            video_display_queue_picture(pCodec, wmvdec_frame);
            wmvdec->frame_needed = 1;
        }
        pCodec->flush = 0;
    }
    return 0;
}
