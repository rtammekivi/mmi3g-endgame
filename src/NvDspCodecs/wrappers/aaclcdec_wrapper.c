#include "audio_decoder.h"

extern IAUDDEC_Fxns var_8081c850;
extern IAUDDEC_Params var_8081c80c;

int aaclcdec_setup(Codec *codec);
int aaclcdec_create(Codec *codec);
int aaclcdec_process(Codec *codec, unsigned *consumed);
int aaclcdec_delete(Codec *codec);

int aaclcdec_init(Codec **codec)
{
    AudioDecoder *decoder = 0;

    decoder = nv_mem_calloc(heap_audio, sizeof(AudioDecoder), 4);
    if (decoder == 0)
        return 1;
    decoder->codec.task.handler = codec_message_handler;
    decoder->codec.format = nv_mem_calloc(heap_shared, sizeof(AudioFormat), SHARED_ALIGN);
    if (decoder->codec.format == 0)
        return 1;
    decoder->codec.format_size = sizeof(AudioFormat);
    *codec = &decoder->codec;
    (*codec)->type = 0x1300;
    (*codec)->setup = aaclcdec_setup;
    (*codec)->create = aaclcdec_create;
    (*codec)->process = aaclcdec_process;
    (*codec)->delete = aaclcdec_delete;
    return 0;
}

int aaclcdec_exit(Codec *codec)
{
    nv_mem_free(heap_shared, codec->format, sizeof(AudioFormat));
    nv_mem_free(heap_audio, codec, sizeof(AudioDecoder));
    return 0;
}

int aaclcdec_setup(Codec *codec)
{
    CodecTask *task = &codec->task;
    AudioDecoder *decoder = (AudioDecoder *)codec;

    task->name = "AACLCDEC";
    task->kind = CODEC_KIND_AUDIO;
    task->priority = AUDIO_TASK_PRIORITY;
    codec->output_block_size = AUDIO_OUTPUT_BLOCK_SIZE;
    codec->buffer_size = AUDIO_BUFFER_SIZE;
    codec->host_buffer_size = AUDIO_BUFFER_SIZE;
    codec->host_block_size = AUDIO_BLOCK_SIZE;
    codec->output_buffer_size = 0x3000;
    codec->converted_buffer_size = 0x12000;
    codec->low_water_mark = AUDIO_LOW_WATER_MARK;
    codec->high_water_mark = AUDIO_HIGH_WATER_MARK;
    decoder->first = 1;
    codec_base_init(codec, heap_audio);
    codec_audio_buffers_init(codec, heap_audio);
    codec_event_pool_init(codec, CODEC_EVENTS, heap_audio);
    return 0;
}

int aaclcdec_create(Codec *codec)
{
    IAUDDEC_Params params;
    IAUDDEC_Obj *handle;
    IAUDDEC_DynamicParams dynamic_params;
    IAUDDEC_Status status;
    unsigned short count = 0;
    unsigned short i = 0;
    IALG_MemRec memtab[IALG_MAXMEMRECS] = { 0 };
    int result;
    IAUDDEC_Fxns *fxns = &var_8081c850;
    AudioDecoder *decoder = (AudioDecoder *)codec;
    AudioFormat *format = codec->format;

    codec->output_block_size = AUDIO_OUTPUT_BLOCK_SIZE;
    codec->unknown_456 = codec->converted_buffer;
    codec->unknown_460 = 0;
    nv_cache_inv(format, decoder->codec.format_size);
    params.unknown_0[0] = sizeof(params);
    dynamic_params.size = sizeof(dynamic_params);
    status.size = sizeof(status);
    params = var_8081c80c;
    if (format->unknown_32 == 0)
        params.sample_rate = format->sample_rate;
    count = fxns->algNumAlloc() ? fxns->algNumAlloc() : IALG_DEFMEMRECS;
    count = fxns->algAlloc(&params, 0, memtab);
    if (count <= 0)
        return 1;
    for (i = 0; i < count; i++)
        memtab[i].space = IALG_EXTERNAL;
    result = memtab_alloc(memtab, count, heap_audio);
    if (result)
        return 1;
    handle = memtab[0].base;
    handle->fxns = fxns;
    if (fxns->algInit(handle, memtab, 0, &params) == 0) {
        decoder->handle = handle;
        result = handle->fxns->control(handle, XDM_GETBUFINFO, &dynamic_params, &status);
        decoder->in.bufs = decoder->in_pointers;
        decoder->in.bufSizes = decoder->in_sizes;
        decoder->in.bufSizes[0] = status.bufInfo.minInBufSize[0];
        decoder->in_size = status.bufInfo.minInBufSize[0];
        decoder->in.numBufs = 1;
        decoder->out.bufs = decoder->out_pointers;
        decoder->out.bufSizes = decoder->out_sizes;
        decoder->out.bufSizes[0] = status.bufInfo.minOutBufSize[0];
        decoder->out.numBufs = 1;
        return 0;
    }
    nv_mem_free(heap_audio, codec->rate_converter, RATE_CONVERTER_SIZE);
    nv_mem_free(heap_audio, codec->output_buffer, codec->output_buffer_size);
    nv_mem_free(heap_audio, codec->converted_buffer, codec->converted_buffer_size);
    memtab_free(memtab, count, heap_audio);
    return 1;
}

int aaclcdec_delete(Codec *codec)
{
    unsigned count;
    int result;
    unsigned i;
    IALG_MemRec memtab[IALG_MAXMEMRECS] = { 0 };
    AudioDecoder *decoder = (AudioDecoder *)codec;
    IAUDDEC_Obj *handle = decoder->handle;

    codec_event_pool_free(codec, CODEC_EVENTS, heap_audio);
    codec_audio_buffers_free(codec, heap_audio);
    codec_base_free(codec, heap_audio);
    count = handle->fxns->algNumAlloc() ? handle->fxns->algNumAlloc() : IALG_DEFMEMRECS;
    count = handle->fxns->algFree(handle, memtab);
    if (count == 0)
        return 1;
    for (i = 0; i < count; i++)
        memtab[i].space = IALG_EXTERNAL;
    result = memtab_free(memtab, count, heap_audio);
    if (result)
        return 1;
    return 0;
}

int aaclcdec_process(Codec *codec, unsigned *consumed)
{
    AudioDecoder *decoder = (AudioDecoder *)codec;
    IAUDDEC_Obj *handle = decoder->handle;
    IAUDDEC_Status status;
    int result;
    unsigned short i;
    AudioInput *input;
    PcmFormat in_format;
    PcmFormat out_format;
    IAUDDEC_InArgs in_args;
    IAUDDEC_OutArgs out_args;
    IAUDDEC_DynamicParams dynamic_params;
    void *rate_converter = codec->rate_converter;
    unsigned ticks = 20;

    if (codec->flush == 0) {
        in_args.size = sizeof(in_args);
        out_args.size = sizeof(out_args);
        out_args.extendedError = 0;
        out_args.unknown_20 = 0;
        dynamic_params.size = sizeof(dynamic_params);
        status.size = sizeof(status);
        decoder->in.bufs[0] = codec->read_pointer;
        if (codec->inBufRemaining > decoder->in_size) {
            decoder->in.bufSizes[0] = decoder->in_size;
            in_args.numBytes = decoder->in_size;
        } else {
            decoder->in.bufSizes[0] = codec->inBufRemaining;
            in_args.numBytes = codec->inBufRemaining;
        }
        decoder->out.bufs[0] = codec->output_buffer;
        codec_status_set(codec, 14);
        result = handle->fxns->process(handle, &decoder->in, &decoder->out, &in_args, &out_args);
        result = handle->fxns->control(handle, XDM_GETSTATUS, &dynamic_params, &status);
        codec_status_set(codec, 15);
        if (decoder->first && result == 0 && out_args.unknown_12[0] != 0) {
            if (status.sampleRate != MIXER_RATE) {
                in_format.unknown_0 = 1;
                in_format.bits = status.bitsPerSample;
                in_format.channels = status.numChannels;
                in_format.sample_rate = status.sampleRate;
                out_format.unknown_0 = 1;
                out_format.bits = MIXER_BITS;
                out_format.channels = status.numChannels;
                out_format.sample_rate = MIXER_RATE;
                if (0 == src_open(&in_format, &out_format, rate_converter))
                    codec->convert_rate = 1;
            }
            decoder->first = 0;
        }
        *consumed = out_args.bytesConsumed;
        if (*consumed > codec->inBufRemaining)
            *consumed = codec->inBufRemaining;
        if (out_args.unknown_20 != 0 || out_args.extendedError != 0) {
            if (XDM_ISFATALERROR(out_args.extendedError))
                *consumed = codec->inBufRemaining;
        }
        av_audio_set_start_pts(codec, *consumed);
        if (status.numSamples) {
            mixer_hold_streams(codec->inputs, codec->unknown_388, &codec->input_count);
            if (codec->input_count) {
                for (i = 0; i < codec->input_count; i++) {
                    codec->inputs[i]->playback = codec->playback;
                    input = codec->inputs[i];
                    input->channels = status.numChannels;
                    if (input->channels == 1)
                        input->channel_mask = 2;
                    else if (input->channels == 2)
                        input->channel_mask = 4;
                    else if (input->channels == 6)
                        input->channel_mask = 15;
                    mixer_convert_mode(input->channel_mask, input->unknown_52);
                    mixer_store_atomic(input->stream, 1);
                }
                codec->output_block_size = input->channels << 10;
                codec->output_bytes = status.numSamples * status.numChannels * (status.bitsPerSample >> 3);
                codec_output_audio(codec);
            } else {
                ticks = status.numSamples * 1000 / status.sampleRate;
                SEM_pend(var_8081cd84, ticks);
            }
        }
    } else {
#ifdef IMPROVED
        dynamic_params.size = sizeof(dynamic_params);
        status.size = sizeof(status);
        handle->fxns->control(handle, XDM_RESET, &dynamic_params, &status);
#endif
        *consumed = 0;
        codec->flush = 0;
    }
    return 0;
}
