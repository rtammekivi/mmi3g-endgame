#line 1 "mpeg2dec.c"
#include "video_codec.h"

#define CODEC_TYPE_MPEG2 0x600
#define VIDEO_CODEC_ID_MPEG2 3

#define MPEG2_PICTURE_START 0x100
#define MPEG2_SEQUENCE_END 0xb7
#define MPEG2_GOP_START 0x1b8

#define MPEG2_FLAG_SEQUENCE_HEADER 0x40
#define MPEG2_FLAG_REPEAT 0x200

enum { MPEG2_I_PICTURE = 1, MPEG2_P_PICTURE, MPEG2_B_PICTURE };

typedef struct {
    Codec codec;
    VideoHandle *handle;
    unsigned unknown_508;
    unsigned short unknown_512;
    unsigned short width;
    unsigned short height;
    unsigned short searching;
    unsigned short skip_count;
    unsigned short wanted_start_code;
    unsigned short unknown_524;
    unsigned short unknown_526;
    VideoParams params;
    void *input_buffers[3];
    int input_sizes[3];
    void *output_buffers[3];
    int output_sizes[3];
    XDM_BufDesc input;
    XDM_BufDesc output;
    unsigned unknown_848[3];
    unsigned display_closed;
    unsigned frame_needed;
    unsigned skip_mode;
    unsigned unknown_872[2];
} Mpeg2Decoder;

typedef struct {
    unsigned char type;
    unsigned char unknown_1[4];
} Mpeg2PictureHeader;

typedef struct {
    unsigned short closed;
} Mpeg2GopHeader;

static int mpeg2dec_errors;
static VideoFrame *mpeg2dec_frame;

extern int mpeg2_scan_picture(Codec *codec, unsigned *consumed);
extern int mpeg2_needs_data(Codec *codec);
extern int mpeg2_parse_sequence_header(Codec *codec);
extern int mpeg2_parse_picture_header(Codec *codec, Mpeg2PictureHeader *header);
extern int mpeg2_parse_gop_header(Codec *codec, Mpeg2GopHeader *header);

int mpeg2dec_setup(Codec *codec);
int mpeg2dec_create(Codec *codec);
int mpeg2dec_delete(Codec *codec);
int mpeg2dec_process(Codec *codec, unsigned *consumed);

int mpeg2dec_init(Codec **codec)
{
    Codec *decoder = 0;

    decoder = nv_mem_calloc(heap_video, sizeof(Mpeg2Decoder), 4);
    if (!decoder) {
        return 1;
    }
    decoder->task.handler = codec_message_handler;
    decoder->format = nv_mem_calloc(heap_shared, sizeof(VideoFormat), 128);
    decoder->format_size = sizeof(VideoFormat);
    *codec = decoder;
    (*codec)->type = CODEC_TYPE_MPEG2;
    (*codec)->setup = mpeg2dec_setup;
    (*codec)->create = mpeg2dec_create;
    (*codec)->process = mpeg2dec_process;
    (*codec)->delete = mpeg2dec_delete;
    return 0;
}

int mpeg2dec_exit(Codec *codec)
{
    nv_mem_free(heap_shared, codec->format, sizeof(VideoFormat));
    nv_mem_free(heap_video, codec, sizeof(Mpeg2Decoder));
    return 0;
}

int mpeg2dec_setup(Codec *codec)
{
    CodecTask *task = (CodecTask *)codec;
    int result;
    VideoHandle *handle;
    Mpeg2Decoder *decoder = (Mpeg2Decoder *)codec;
    VideoFunctions *functions = &var_8093e6c0;
    void *dma_functions = var_8093e6f4;
    VideoParams *params;
    IALG_MemRec *records;
    XDM_BufDesc *input = 0;
    XDM_BufDesc *output = 0;
    unsigned record_count;
    int used_count;

    task->name = "MP2VDEC";
    task->kind = CODEC_KIND_VIDEO;
    task->priority = 5;
    task->stack_heap = heap_video;
    task->stack_size = 10240;
    codec->buffer_size = 0x100000;
    codec->host_buffer_size = 0x100000;
    codec->host_block_size = 0x20000;
    codec->low_water_mark = 0x80000;
    codec->high_water_mark = 0xc0000;
    codec->created = 0;
    decoder->unknown_512 = 1;
    decoder->display_closed = 1;
    decoder->searching = 1;
    decoder->skip_count = 0;
    decoder->wanted_start_code = MPEG2_GOP_START;
    decoder->frame_needed = 1;
    codec->buffer_size += 4;
    codec_base_init(codec, heap_video);
    codec->needs_data = mpeg2_needs_data;
    codec->buffer_size -= 4;
    codec_event_pool_init(codec, VIDEO_EVENT_COUNT, heap_video);
    input = &decoder->input;
    input->bufs = decoder->input_buffers;
    input->bufSizes = decoder->input_sizes;
    input->numBufs = 1;
    output = &decoder->output;
    output->bufs = decoder->output_buffers;
    output->bufSizes = decoder->output_sizes;
    output->numBufs = 1;
    params = &decoder->params;
    params->codec_id = VIDEO_CODEC_ID_MPEG2;
    params->forceChromaFormat = 2;
    params->maxHeight = 576;
    params->maxWidth = 720;
    params->unknown_28 = 5;
    params->unknown_245 = 0;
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
        VideoDynamicParams dynamic_params = { sizeof(VideoDynamicParams), 0, 0, VIDEO_PITCH, 0, 0 };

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
    decoder->handle = handle;
    return 0;
}

int mpeg2dec_create(Codec *codec)
{
    Mpeg2Decoder *decoder = (Mpeg2Decoder *)codec;
    VideoFormat *format = decoder->codec.format;
    unsigned scale = 1;

    nv_cache_inv(format, decoder->codec.format_size);
    decoder->skip_mode = format->skip_mode;
    if (decoder->display_closed) {
        decoder->height = format->height;
        decoder->width = format->width;
        scale = VIDEO_MAX_PIXELS / (decoder->height * decoder->width);
        codec->low_water_mark = 0x80000 / scale;
        codec->high_water_mark = 0xc0000 / scale;
        codec->current_low_water_mark = codec->low_water_mark;
        video_display_open(codec, format->frame_rate, decoder->height, decoder->width);
        decoder->display_closed = 0;
        codec->created = 1;
    }
    return 0;
}

int mpeg2dec_delete(Codec *codec)
{
    IALG_MemRec *records;
    unsigned record_count;
    int used_count;
    Mpeg2Decoder *decoder = (Mpeg2Decoder *)codec;
    VideoHandle *handle = decoder->handle;
    int result;
    void *dma_functions = var_8093e6f4;

    if (codec->created == 1) {
        video_display_close(codec);
    }
    dman_release_channels(dma_functions, handle, &codec->dma_channels);
    codec_event_pool_free(codec, VIDEO_EVENT_COUNT, heap_video);
    codec->buffer_size += 4;
    codec_base_free(codec, heap_video);
    codec->buffer_size -= 4;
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

int mpeg2dec_process(Codec *codec, unsigned *consumed)
{
    Mpeg2Decoder *decoder = (Mpeg2Decoder *)codec;
    VideoHandle *handle = decoder->handle;
    XDM_BufDesc *input = 0;
    XDM_BufDesc *output = 0;
    VideoInArgs in_args;
    VideoOutArgs out_args;
    unsigned flags;
    VideoStatus status;
    int result;
    unsigned short pts_valid = 0;
    long long pts;
    Mpeg2GopHeader gop;
    int remaining;
    int header_size;
    Mpeg2PictureHeader picture;
    float speed;
    unsigned char *end;
    PlaybackState *playback = codec->playback;

    if (!codec->flush) {
        input = &decoder->input;
        input->bufs[0] = codec->read_pointer;
        input->numBufs = 1;
        input->bufSizes[0] = codec->inBufRemaining;
        if (codec->end_of_stream == 1) {
            end = codec->read_pointer + codec->inBufRemaining - 4;
            if (!(end[0] == 0 && end[1] == 0 && end[2] == 1 && end[3] == MPEG2_SEQUENCE_END)) {
                end += 4;
                *end++ = 0;
                *end++ = 0;
                *end++ = 1;
                *end = MPEG2_SEQUENCE_END;
                codec->inBufRemaining += 4;
            }
        }
        in_args.flags = &flags;
        *in_args.flags = 128;
        in_args.numBytes = codec->inBufRemaining;
        out_args.flags = 0;
        out_args.size = sizeof(VideoOutArgs);
        out_args.unknown_24 = 0;
        if (playback->speed == 1.0f) {
            if (0 == codec->current_low_water_mark || 0 != codec->unknown_468) {
                if (mpeg2_scan_picture(codec, consumed) == 1) {
                    return 1;
                }
            }
        }
        result = handle->functions->process(handle, input, 0, &in_args, &out_args);
        header_size = out_args.outputID;
        remaining = out_args.bytesConsumed - header_size;
        if (!remaining) {
            *consumed = codec->inBufRemaining;
            return 1;
        }
        if (result == -1 && (out_args.extendedError & 0xff7f) == 1) {
            *consumed = out_args.bytesConsumed;
            return 1;
        }
        input->bufs[0] = codec->read_pointer + header_size;
        input->bufSizes[0] = remaining;
        *in_args.flags = 32;
        if (out_args.flags & MPEG2_FLAG_SEQUENCE_HEADER) {
            *in_args.flags |= MPEG2_FLAG_SEQUENCE_HEADER;
            mpeg2_parse_sequence_header(codec);
        } else {
            av_stream_get_pts(codec, out_args.bytesConsumed, &pts_valid, &pts);
        }
        in_args.numBytes = remaining;
        in_args.size = 0;
        mpeg2_parse_picture_header(codec, &picture);
        speed = playback->speed;
        if (speed < 0) {
            speed = -speed;
        }
        if (speed > 1.0f || 0 != decoder->skip_mode) {
            if (picture.type == MPEG2_B_PICTURE) {
                *consumed = out_args.bytesConsumed;
                return 0;
            }
            if (speed > 2.0f || decoder->skip_mode == 2) {
                if (picture.type == MPEG2_P_PICTURE) {
                    *consumed = out_args.bytesConsumed;
                    return 0;
                }
            }
        }
        if (codec->unknown_354) {
            if (picture.type != MPEG2_I_PICTURE) {
                *consumed = out_args.bytesConsumed;
                return 1;
            }
            codec->unknown_354 = 0;
            decoder->searching = 1;
            decoder->wanted_start_code = MPEG2_PICTURE_START;
            decoder->skip_count = 2;
        }
        if (decoder->searching == 1) {
            switch (decoder->wanted_start_code) {
            case MPEG2_GOP_START:
                if (!mpeg2_parse_gop_header(codec, &gop)) {
                    if (!gop.closed)
                        decoder->skip_count = 2;
                    else {
                        decoder->searching = 0;
                        break;
                    }
                }
                decoder->wanted_start_code = MPEG2_PICTURE_START;
            case MPEG2_PICTURE_START:
                if (decoder->skip_count) {
                    if (picture.type == MPEG2_B_PICTURE) {
                        *consumed = out_args.bytesConsumed;
                        return 0;
                    }
                    if (!(out_args.flags & MPEG2_FLAG_SEQUENCE_HEADER)) {
                        decoder->skip_count--;
                    }
                    if (!decoder->skip_count) {
                        decoder->searching = 0;
                    }
                }
                break;
            }
        }
        if (decoder->frame_needed) {
            video_display_get_frame(codec, &mpeg2dec_frame);
            decoder->frame_needed = 0;
        }
        mpeg2dec_frame->width = decoder->width;
        mpeg2dec_frame->height = decoder->height;
        in_args.inputID = pts;
        output = &decoder->output;
        output->numBufs = 3;
        output->bufSizes[0] = decoder->width * decoder->height;
        output->bufSizes[1] = output->bufSizes[2] = output->bufSizes[0] >> 1;
        output->bufs[0] = mpeg2dec_frame->y;
        output->bufs[1] = mpeg2dec_frame->u;
        output->bufs[2] = mpeg2dec_frame->v;
        codec_status_set(codec, 14);
        result = handle->functions->process(handle, input, output, &in_args, &out_args);
        codec_status_set(codec, 15);
        *consumed = out_args.bytesConsumed + header_size;
        if (0 != result || 0 == *consumed) {
            if (!*consumed) {
                *consumed = codec->inBufRemaining;
            } else {
                mpeg2dec_errors++;
            }
            return 1;
        }
        if (0 == (out_args.flags & VIDEO_FLAG_FLUSHED)) {
            return 0;
        }
        mpeg2dec_frame->unknown_8 = decoder->unknown_526;
        mpeg2dec_frame->scan = 3;
        mpeg2dec_frame->pts = out_args.outputID;
        mpeg2dec_frame->pts_valid = 0;
        if (mpeg2dec_frame->pts) {
            mpeg2dec_frame->pts_valid = 1;
        }
        if (out_args.flags & MPEG2_FLAG_REPEAT) {
            mpeg2dec_frame->unknown_48 = 1;
        }
        mpeg2dec_frame->field_order = out_args.unknown_32;
        mpeg2dec_frame->unknown_14 = out_args.unknown_36;
        video_display_queue_picture(codec, mpeg2dec_frame);
        decoder->frame_needed = 1;
    } else {
        handle->functions->control(handle, XDM_FLUSH, 0, &status);
#ifdef IMPROVED
        flags = 32;
        in_args.flags = &flags;
#endif
        while (1) {
            if (decoder->frame_needed) {
                video_display_get_frame(codec, &mpeg2dec_frame);
                decoder->frame_needed = 0;
            }
            output = &decoder->output;
            output->numBufs = 3;
            output->bufSizes[0] = decoder->height * decoder->width;
            output->bufSizes[1] = output->bufSizes[2] = output->bufSizes[0] >> 1;
            output->bufs[0] = mpeg2dec_frame->y;
            output->bufs[1] = mpeg2dec_frame->u;
            output->bufs[2] = mpeg2dec_frame->v;
            result = handle->functions->process(handle, 0, output, &in_args, &out_args);
            if (!(out_args.flags & VIDEO_FLAG_FLUSHED)) {
                break;
            }
            mpeg2dec_frame->unknown_8 = decoder->unknown_526;
            mpeg2dec_frame->scan = 3;
            mpeg2dec_frame->pts = out_args.outputID;
            mpeg2dec_frame->pts_valid = 0;
            if (mpeg2dec_frame->pts) {
                mpeg2dec_frame->pts_valid = 1;
            }
            mpeg2dec_frame->field_order = out_args.unknown_32;
            mpeg2dec_frame->unknown_14 = out_args.unknown_36;
            mpeg2dec_frame->unknown_48 = 1;
            video_display_queue_picture(codec, mpeg2dec_frame);
            decoder->frame_needed = 1;
        }
        codec->flush = 0;
    }
    return 0;
}
