#include "audio_codec.h"
#ifdef IMPROVED
#include <stdint.h>
#include "sbc/sbc.h"
#include "sbc/sbc_priv.h"
#endif

#define SBC_OUTPUT_SIZE 1024

typedef struct {
    unsigned sample_rate;
    int unknown_4;
    int bits;
    int channels;
    int unknown_16[3];
    unsigned bytes_consumed;
    unsigned output_bytes;
} SbcFrameInfo;

typedef struct {
    Codec codec;
    void *handle;
    unsigned char *in;
    unsigned in_size;
    unsigned char *out;
    unsigned out_size;
    unsigned short first;
    unsigned max_in_size;
    int unknown_532[3];
} SbcDecoder;

extern int fn_807c7d60(void);
extern int fn_807c7d68(IALG_MemRec *memtab);
extern int fn_807c7e6c(void *handle, IALG_MemRec *memtab);
extern int fn_807c7f88(void **handle, IALG_MemRec *memtab);
extern int fn_807c8064(void *handle, unsigned char *in, unsigned in_size, unsigned char *out, unsigned out_size, SbcFrameInfo *info);

int sbcdec_setup(Codec *codec);
int sbcdec_process(Codec *codec, unsigned *consumed);
int sbcdec_delete(Codec *codec);

int sbcdec_init(Codec **codec)
{
    SbcDecoder *decoder = 0;

    decoder = nv_mem_calloc(heap_audio, sizeof(SbcDecoder), 4);
    if (decoder == 0)
        return 1;
    decoder->codec.task.handler = codec_message_handler;
    *codec = &decoder->codec;
    (*codec)->type = 0x1600;
    (*codec)->setup = sbcdec_setup;
    (*codec)->process = sbcdec_process;
    (*codec)->delete = sbcdec_delete;
    return 0;
}

int sbcdec_exit(Codec *codec)
{
    nv_mem_free(heap_audio, codec, sizeof(SbcDecoder));
    return 0;
}

int sbcdec_setup(Codec *codec)
{
    SbcDecoder *decoder = (SbcDecoder *)codec;
    CodecTask *task = &codec->task;
    IALG_MemRec memtab[IALG_MAXMEMRECS] = { 0 };
    int result;
    unsigned short count;

    task->name = "SBCDEC";
    task->kind = CODEC_KIND_AUDIO;
    task->priority = AUDIO_TASK_PRIORITY;
    codec->output_block_size = AUDIO_OUTPUT_BLOCK_SIZE;
    count = fn_807c7d60();
    count = fn_807c7d68(memtab);
    if (count <= 0)
        return 1;
    result = memtab_alloc(memtab, count, heap_audio);
    if (result)
        return 1;
    codec->buffer_size = AUDIO_BUFFER_SIZE;
    codec->host_buffer_size = AUDIO_BUFFER_SIZE;
    codec->host_block_size = AUDIO_BLOCK_SIZE;
    codec->low_water_mark = AUDIO_LOW_WATER_MARK;
    codec->high_water_mark = AUDIO_HIGH_WATER_MARK;
    codec->output_buffer_size = SBC_OUTPUT_SIZE;
    codec->converted_buffer_size = 0x1800;
    decoder->max_in_size = 0x8000;
    if (fn_807c7f88(&decoder->handle, memtab) == 0) {
        codec_base_init(codec, heap_audio);
        codec_audio_buffers_init(codec, heap_audio);
        codec_event_pool_init(codec, CODEC_EVENTS, heap_audio);
        return 0;
    }
    memtab_free(memtab, count, heap_audio);
    return 1;
}

int sbcdec_delete(Codec *codec)
{
    SbcDecoder *decoder = (SbcDecoder *)codec;
    int result;
    short count;
    IALG_MemRec memtab[IALG_MAXMEMRECS] = { 0 };

    count = fn_807c7d60();
    count = fn_807c7e6c(decoder->handle, memtab);
    if (count <= 0)
        return 1;
    result = memtab_free(memtab, count, heap_audio);
    if (result)
        return 1;
    codec_event_pool_free(codec, CODEC_EVENTS, heap_audio);
    codec_audio_buffers_free(codec, heap_audio);
    codec_base_free(codec, heap_audio);
    return 0;
}

int sbcdec_process(Codec *codec, unsigned *consumed)
{
    SbcDecoder *decoder = (SbcDecoder *)codec;
    int result;
    unsigned short i;
    AudioInput *input;
    PcmFormat in_format;
    PcmFormat out_format;
    void *rate_converter = decoder->codec.rate_converter;
    unsigned used;
    SbcFrameInfo info;
    unsigned ticks;

    if (codec->flush == 0) {
        decoder->in = codec->read_pointer;
        if (codec->inBufRemaining > decoder->max_in_size) {
            decoder->in_size = decoder->max_in_size;
        } else {
            decoder->in_size = codec->inBufRemaining;
        }
        decoder->out = codec->output_buffer;
        decoder->out_size = SBC_OUTPUT_SIZE;
        used = 0;
        codec_status_set(codec, 14);
        result = fn_807c8064(decoder->handle, decoder->in + used, decoder->in_size - used, decoder->out, decoder->out_size, &info);
        codec_status_set(codec, 15);
        if (result) {
            *consumed = codec->inBufRemaining;
            return 1;
        }
        *consumed = info.bytes_consumed + used;
        if (decoder->first) {
            if (info.sample_rate != MIXER_RATE) {
                in_format.unknown_0 = 1;
                in_format.bits = info.bits;
                in_format.channels = info.channels;
                in_format.sample_rate = info.sample_rate;
                out_format.unknown_0 = 1;
                out_format.bits = MIXER_BITS;
                out_format.channels = info.channels;
                out_format.sample_rate = MIXER_RATE;
                if (0 == src_open(&in_format, &out_format, rate_converter))
                    codec->convert_rate = 1;
            }
            decoder->first = 0;
        }
        av_audio_set_start_pts(codec, *consumed);
        if (info.output_bytes) {
            mixer_hold_streams(codec->inputs, codec->unknown_388, &codec->input_count);
            if (codec->input_count) {
                for (i = 0; i < codec->input_count; i++) {
                    codec->inputs[i]->playback = codec->playback;
                    input = codec->inputs[i];
                    input->channels = info.channels;
                    if (input->channels == 1)
                        input->channel_mask = 2;
                    else
                        input->channel_mask = 4;
                    mixer_convert_mode(input->channel_mask, input->unknown_52);
                    mixer_store_atomic(input->stream, 1);
                }
                codec->output_block_size = input->channels << 10;
                codec->output_bytes = info.output_bytes;
                codec_output_audio(codec);
            } else {
                ticks = info.output_bytes * 1000 / info.sample_rate;
                SEM_pend(var_8081cd84, ticks);
            }
        }
    } else {
#ifdef IMPROVED
        ((struct sbc_priv *)((sbc_t *)decoder->handle)->priv)->init = 0;
#endif
        *consumed = 0;
        codec->flush = 0;
    }
    return 0;
}
