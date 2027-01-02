#include "audio_codec.h"

#define PCM_FRAMES 2048
#ifdef IMPROVED
#define BLOCK_FRAMES frames
#define BLOCK_SIZE size
#else
#define BLOCK_FRAMES PCM_FRAMES
#define BLOCK_SIZE decoder->block_size
#endif
#define PCM_BIG_ENDIAN 2

typedef struct {
    int byte_order;
    int unknown_4;
    int sample_rate;
    unsigned short channels;
    unsigned short bits;
    unsigned short deemphasis;
    unsigned short unknown_18;
    int unknown_20[6];
} PcmStreamFormat;

typedef struct {
    Codec codec;
    int byte_order;
    unsigned short channels;
    unsigned short bits;
    unsigned sample_rate;
    unsigned short unknown_516;
    unsigned short unknown_518;
    unsigned short deemphasis;
    short filter_state[13];
    unsigned block_size;
} PcmDecoder;

extern void av_audio_clock_reset(Codec *codec);
extern void fn_807d0c40(void *in, void *out, unsigned frames, unsigned channels, short *state);

int pcmdec_setup(Codec *codec);
int pcmdec_create(Codec *codec);
int pcmdec_process(Codec *codec, unsigned *consumed);
int pcmdec_delete(Codec *codec);

int pcmdec_init(Codec **codec)
{
    PcmDecoder *decoder = 0;

    decoder = nv_mem_calloc(heap_audio, sizeof(PcmDecoder), 4);
    if (decoder == 0)
        return 1;
    decoder->codec.task.handler = codec_message_handler;
    decoder->codec.format = nv_mem_calloc(heap_shared, sizeof(PcmStreamFormat), SHARED_ALIGN);
    decoder->codec.format_size = sizeof(PcmStreamFormat);
    *codec = &decoder->codec;
    (*codec)->type = 0x100;
    (*codec)->setup = pcmdec_setup;
    (*codec)->create = pcmdec_create;
    (*codec)->process = pcmdec_process;
    (*codec)->delete = pcmdec_delete;
    return 0;
}

int pcmdec_exit(Codec *codec)
{
    nv_mem_free(heap_shared, codec->format, sizeof(PcmStreamFormat));
    nv_mem_free(heap_audio, codec, sizeof(PcmDecoder));
    return 0;
}

int pcmdec_setup(Codec *codec)
{
    PcmDecoder *decoder = (PcmDecoder *)codec;
    CodecTask *task = &codec->task;

    task->name = "PCMDEC";
    task->kind = CODEC_KIND_AUDIO;
    task->priority = AUDIO_TASK_PRIORITY;
    codec->buffer_size = 0x40000;
    codec->host_buffer_size = 0x40000;
    codec->host_block_size = 0x10000;
    codec->output_buffer_size = 0x6000;
    codec->converted_buffer_size = 0x24000;
    codec->low_water_mark = 0x4000;
    codec->high_water_mark = 0x20000;
    decoder->unknown_518 = 1;
    codec->output_block_size = AUDIO_OUTPUT_BLOCK_SIZE;
    codec_base_init(codec, heap_audio);
    codec_event_pool_init(codec, CODEC_EVENTS, heap_audio);
    codec_audio_buffers_init(codec, heap_audio);
    codec->unknown_440 = codec->output_buffer;
    decoder->deemphasis = 0;
    return 0;
}

int pcmdec_create(Codec *codec)
{
    PcmDecoder *decoder = (PcmDecoder *)codec;
    PcmStreamFormat *format = decoder->codec.format;
    PcmFormat in_format;
    PcmFormat out_format;
    void *rate_converter = decoder->codec.rate_converter;

    codec->output_block_size = AUDIO_OUTPUT_BLOCK_SIZE;
    codec->unknown_456 = codec->converted_buffer;
    codec->unknown_460 = 0;
    nv_cache_inv(format, decoder->codec.format_size);
    decoder->byte_order = format->byte_order;
    decoder->sample_rate = format->sample_rate;
    decoder->bits = format->bits;
    decoder->channels = format->channels;
    if (format->deemphasis)
        decoder->deemphasis = 1;
    else
        decoder->deemphasis = 0;
    if (decoder->sample_rate != MIXER_RATE) {
        in_format.unknown_0 = 1;
        in_format.bits = MIXER_BITS;
        in_format.channels = decoder->channels;
        in_format.sample_rate = decoder->sample_rate;
        out_format.unknown_0 = 1;
        out_format.bits = MIXER_BITS;
        out_format.channels = decoder->channels;
        out_format.sample_rate = MIXER_RATE;
        if (0 == src_open(&in_format, &out_format, rate_converter))
            codec->convert_rate = 1;
    }
    decoder->block_size = PCM_FRAMES * decoder->channels * decoder->bits >> 3;
    return 0;
}

int pcmdec_delete(Codec *codec)
{
    codec->output_buffer = codec->unknown_440;
    codec_event_pool_free(codec, CODEC_EVENTS, heap_audio);
    codec_audio_buffers_free(codec, heap_audio);
    codec_base_free(codec, heap_audio);
    return 0;
}

static void pcmdec_convert(Codec *codec)
{
    PcmDecoder *decoder = (PcmDecoder *)codec;
    unsigned char *in = decoder->codec.read_pointer;
    unsigned i;
    unsigned j;
    unsigned char byte;
    unsigned short skip;
    unsigned pairs;
    unsigned samples;
    unsigned frames = PCM_FRAMES;
    unsigned short bits = decoder->bits;
    unsigned short channels = decoder->channels;

    if (bits == 8) {
        short *out = codec->output_buffer;

        for (i = 0; i < frames * channels; i++)
            *out++ = (*in++ - 128) << 8;
    } else {
        unsigned char *out = in;

        pairs = frames >> 1;
        samples = channels * 2;
        if (bits == 24) {
            skip = channels * 2;
        } else if (bits == 20) {
            skip = channels;
        }
        for (i = 0; i < pairs; i++) {
            for (j = 0; j < samples; j++) {
                byte = *in++;
                *out++ = *in++;
                *out++ = byte;
            }
            in += skip;
        }
    }
}

static void pcmdec_swap_bytes(unsigned char *in, unsigned short channels, unsigned frames)
{
    unsigned char *out = in;
    unsigned i;
    unsigned j;
    unsigned char byte;
    unsigned pairs = frames >> 1;
    unsigned samples = channels * 2;

    for (i = 0; i < pairs; i++) {
        for (j = 0; j < samples; j++) {
            byte = *in++;
            *out++ = *in++;
            *out++ = byte;
        }
    }
}

int pcmdec_process(Codec *codec, unsigned *consumed)
{
    PcmDecoder *decoder = (PcmDecoder *)codec;
    AudioInput *input;
    unsigned short i = 0;
    unsigned ticks;
#ifdef IMPROVED
    unsigned frames = PCM_FRAMES;
    unsigned size = decoder->block_size;
#endif

    if (codec->flush == 0) {
#ifdef IMPROVED
        if (codec->inBufRemaining < size && decoder->bits == 16 && codec->inBufRemaining >= decoder->channels * 4) {
            frames = codec->inBufRemaining / (decoder->channels * 2) & ~1;
            size = frames * decoder->channels * 2;
        }
#endif
        if (codec->inBufRemaining >= BLOCK_SIZE) {
            if (decoder->bits != 16)
                pcmdec_convert(codec);
            else if (decoder->byte_order == PCM_BIG_ENDIAN)
                pcmdec_swap_bytes(codec->read_pointer, decoder->channels, BLOCK_FRAMES);
            if (decoder->bits != 8)
                codec->output_buffer = codec->read_pointer;
            codec->output_bytes = decoder->channels * BLOCK_FRAMES * 16 >> 3;
            if (decoder->deemphasis == 1)
                fn_807d0c40(codec->output_buffer, codec->output_buffer, BLOCK_FRAMES, decoder->channels, decoder->filter_state);
            mixer_hold_streams(codec->inputs, codec->unknown_388, &codec->input_count);
            if (codec->input_count) {
                for (i = 0; i < codec->input_count; i++) {
                    codec->inputs[i]->playback = codec->playback;
                    input = codec->inputs[i];
                    input->channels = decoder->channels;
                    if (input->channels == 1)
                        input->channel_mask = 2;
                    else
                        input->channel_mask = 4;
                    mixer_convert_mode(input->channel_mask, input->unknown_52);
                    mixer_store_atomic(input->stream, 1);
                }
                codec->output_block_size = input->channels << 10;
                av_audio_set_start_pts(codec, BLOCK_SIZE);
                codec_output_audio(codec);
            } else {
                ticks = BLOCK_FRAMES * 1000 / decoder->sample_rate;
                SEM_pend(var_8081cd84, ticks);
                av_audio_clock_reset(codec);
            }
            *consumed = BLOCK_SIZE;
        } else {
#ifdef IMPROVED
            *consumed = codec->inBufRemaining > codec->low_water_mark ? codec->inBufRemaining : 0;
#else
            *consumed = codec->inBufRemaining;
#endif
        }
    } else {
        *consumed = 0;
        codec->flush = 0;
    }
    return 0;
}
