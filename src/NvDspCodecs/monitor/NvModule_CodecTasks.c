#line 1 "NvModule_CodecTasks.c"
#include <assert.h>
#include "codec.h"
#ifdef IMPROVED
#include "mixer/NvUtils_SRCFunctions.h"
#endif

#define CODEC_COMMAND(codec, number) \
    { \
        (codec)->status.command = (number); \
        debug_status_update(&(codec)->status); \
    }

#ifdef IMPROVED
#define VIDEO_REQUEST_SIZE 32
#else
#define VIDEO_REQUEST_SIZE 0x10000
#endif

#define CODEC_ERROR(event) (debug_event_send((event) | stream_id << 24, stream_id), assert(0))

#ifdef IMPROVED
#define CODEC_PCM 0x100
#define CODEC_AAC 0x1300
#define CODEC_SBC 0x1600
#define AUDIO_STREAM 1
#define START_MS 120
#define DRAIN_POLL_MS 5
#define MIXER_LOW 2
#define MAX_IDLE_CALLS 8

typedef struct {
    U32 dry;
    U32 since;
    U32 idle_calls;
} AudioFeed;

extern int mixer_pending(U32 id);
extern U32 CLK_getltime(void);

static U32 audio_drains(Codec *codec)
{
    return (codec->type == CODEC_PCM || codec->type == CODEC_AAC || codec->type == CODEC_SBC) &&
           codec->mixer->streams == AUDIO_STREAM && codec->mixer->rate == 1.0f;
}

static U32 audio_can_drain(Codec *codec, AudioFeed *feed)
{
    return audio_drains(codec) && codec->bytes_left != 0 && codec->packet_left == 0 && feed->idle_calls < MAX_IDLE_CALLS;
}

static U32 audio_ready(Codec *codec, AudioFeed *feed)
{
    int pending;

    if (codec->bytes_left > codec->threshold)
        return 1;
    if (!audio_can_drain(codec, feed))
        return 0;
    pending = mixer_pending(codec->unknown_388);
    if (pending < 0)
        return 0;
    if (feed->dry)
        return CLK_getltime() - feed->since >= START_MS;
    return pending <= MIXER_LOW;
}

static U32 audio_request_size(Codec *codec, U32 size)
{
    if (!audio_drains(codec))
        return size;
    if (codec->packet_left == 0)
        return PACKET_HEADER_SIZE;
    return codec->packet_type == PACKET_DATA ? 1 : codec->packet_left;
}

static void audio_drop_partial(Codec *codec)
{
    codec->pcm_write = codec->pcm;
    codec->pcm_bytes = 0;
    ((Src *)codec->resampler)->inPos = 0;
    ((Src *)codec->resampler)->outPos = 0;
}

static void audio_queue_partial(Codec *codec)
{
    AudioBuffer *buffer;
    U32 i;

    mixer_hold_streams(codec->outputs, codec->unknown_388, &codec->output_count);
    for (i = 0; i < codec->output_count; i++) {
        mixer_get_writable_buffer(codec->outputs[i], &buffer);
        memset(buffer->data, 0, codec->audio_buffer_size);
        memcpy(buffer->data, codec->pcm, codec->pcm_bytes);
        buffer->last = 0;
        mixer_queue_buffer(codec->outputs[i], buffer);
    }
    audio_drop_partial(codec);
}

static U32 audio_starve(Codec *codec, AudioFeed *feed)
{
    U32 consumed;
    int pending;

    if (!audio_drains(codec))
        return 1000;
    pending = mixer_pending(codec->unknown_388);
    if (pending < 0)
        return 1000;
    if (feed->dry)
        return audio_can_drain(codec, feed) ? DRAIN_POLL_MS : 1000;
    if (pending > (codec->pcm_bytes != 0))
        return DRAIN_POLL_MS;
    if (codec->pcm_bytes != 0)
        audio_queue_partial(codec);
    codec->flush = 1;
    codec->process(codec, &consumed);
    audio_drop_partial(codec);
    feed->dry = 1;
    feed->idle_calls = MAX_IDLE_CALLS;
    return 1000;
}
#endif

void audio_decoder_task(Codec *codec)
{
    CodecBase *base = (CodecBase *)codec;
    AvMixer *mixer;
    AudioBuffer *buffer;
    U32 ticks = 100;
    U32 size = 2048;
    U32 consumed = 0;
    U32 muted;
    U32 command;
    U32 available;
    U32 i;
#ifdef IMPROVED
    AudioFeed feed;
    U32 wait;
#endif

#ifdef IMPROVED
    feed.dry = 1;
    feed.idle_calls = 0;
#endif
    SEM_pend(base->semaphore, SYS_FOREVER);
    heartbeat_watch(base->stream_id);
    mixer = codec->mixer;
    muted = mixer->unknown_152 == 0 ? 0 : 1;

    while (1) {
        heartbeat_beat(base->stream_id);

        if (QUE_empty(base->commands)) {
#ifdef IMPROVED
            if (!audio_ready(codec, &feed) || mixer->rate == 0.0f) {
                wait = audio_starve(codec, &feed);
#else
            if (codec->bytes_left <= codec->threshold || mixer->rate == 0.0f) {
#endif
                mixer_hold_streams(codec->outputs, codec->unknown_388, &codec->output_count);
                if (mixer->rate == 0.0f)
                    mixer_pause_streams(codec->outputs, codec->unknown_388, &codec->output_count);
                mixer_release_streams(codec->outputs, codec->unknown_388, &codec->output_count);
                CODEC_STEP(codec, STEP_WAIT_COMMAND);
#ifdef IMPROVED
                SEM_pend(base->semaphore, wait);
#else
                SEM_pend(base->semaphore, 1000);
#endif
                CODEC_STEP(codec, STEP_COMMAND);
            }
        }

        while (!QUE_empty(base->commands)) {
            SEM_reset(base->semaphore, 0);
            codec_command_get(base, &command);
            switch (command) {
            case COMMAND_DATA:
                switch (codec->state) {
                case CODEC_STATE_IDLE:
                    codec->state = CODEC_STATE_STARTED;
                case CODEC_STATE_STARTED:
                case CODEC_STATE_RUNNING:
                    CODEC_COMMAND(codec, 1);
                    transfer_channel_bytes_available(codec->channel, &available);
                    CODEC_STEP(codec, STEP_FETCH);
#ifdef IMPROVED
                    if (codec->bytes_left == 0 || feed.idle_calls >= MAX_IDLE_CALLS)
                        feed.since = CLK_getltime();
                    feed.idle_calls = 0;
#endif
                    codec_fetch_bitstream(codec, available);
                    CODEC_STEP(codec, STEP_FETCHED);
                    break;
                case CODEC_STATE_FLUSHED:
                    transfer_channel_flush(codec->channel);
                    break;
                }
                break;
            case COMMAND_END:
                CODEC_COMMAND(codec, 7);
                switch (codec->state) {
                case CODEC_STATE_IDLE:
                case CODEC_STATE_STARTED:
                    codec->state = CODEC_STATE_RUNNING;
                    break;
                case CODEC_STATE_FLUSHED:
                    codec_send_reply(codec, REPLY_FINISHED, 1, 0);
                    CODEC_COMMAND(codec, 8);
                    break;
                }
                break;
            case COMMAND_END_OF_STREAM:
                switch (codec->state) {
                case CODEC_STATE_RUNNING:
                    codec->threshold = 0;
                    codec->end_of_stream = 1;
                    codec->state = CODEC_STATE_DRAINING;
                    break;
                }
                break;
            case COMMAND_FLUSH:
                CODEC_COMMAND(codec, 3);
                switch (codec->state) {
                case CODEC_STATE_RUNNING:
                case CODEC_STATE_DRAINING:
                    codec->threshold = codec->low_water;
                    codec_send_reply(codec, REPLY_FINISHED, 1, 0);
                    CODEC_COMMAND(codec, 8);
                case CODEC_STATE_IDLE:
                case CODEC_STATE_STARTED:
                    codec->flush = 1;
                    codec->process(codec, &consumed);
                    audio_decoder_flush(codec);
                    mixer->audio_flushed = 1;
                    SEM_post(mixer->semaphore);
                    codec->state = CODEC_STATE_FLUSHED;
#ifdef IMPROVED
                    feed.dry = 1;
                    feed.idle_calls = 0;
#endif
                    break;
                }
                CODEC_COMMAND(codec, 4);
                break;
            case COMMAND_STOP:
                CODEC_COMMAND(codec, 5);
                switch (codec->state) {
                case CODEC_STATE_IDLE:
                case CODEC_STATE_STARTED:
                case CODEC_STATE_FLUSHED:
                    audio_decoder_flush(codec);
                    codec_send_reply(codec, REPLY_STOPPED, 0, 0);
                    codec->state = CODEC_STATE_IDLE;
                    break;
                }
                CODEC_COMMAND(codec, 6);
                break;
            case COMMAND_WAKE:
                CODEC_COMMAND(codec, 2);
                break;
            case COMMAND_37:
            case COMMAND_DISPLAYED:
                break;
            }
        }

        if (((mixer->rate > 0.0f && mixer->rate <= 1.0f) || mixer->rate == 2.0f || muted == 0) && mixer->rate != 0.0f) {
#ifdef IMPROVED
            if (audio_ready(codec, &feed) || codec->out_of_time_events == 1) {
#else
            if (codec->bytes_left > codec->threshold || codec->out_of_time_events == 1) {
#endif
                CODEC_STEP(codec, STEP_PROCESS);
                codec->process(codec, &consumed);
                CODEC_STEP(codec, STEP_PROCESSED);
#ifdef IMPROVED
                if (consumed == 0 && codec->end_of_stream == 1 && feed.idle_calls + 1 >= MAX_IDLE_CALLS)
                    consumed = codec->bytes_left;
#endif
                codec->read += consumed;
                codec->bytes_left -= consumed;
                codec->position += consumed;
#ifdef IMPROVED
                feed.idle_calls = consumed == 0 ? feed.idle_calls + 1 : 0;
                if (consumed != 0)
                    feed.dry = 0;
#endif
            }
        }

        if (codec->state == CODEC_STATE_DRAINING && codec->bytes_left == 0) {
            codec->threshold = codec->low_water;
            codec->flush = 0;
            codec->end_of_stream = 0;
            mixer_hold_streams(codec->outputs, codec->unknown_388, &codec->output_count);
            for (i = 0; i < codec->output_count; i++) {
                CODEC_STEP(codec, STEP_WAIT_BUFFER);
                mixer_get_writable_buffer(codec->outputs[i], &buffer);
                CODEC_STEP(codec, STEP_BUFFER);
                memset(buffer->data, 0, codec->audio_buffer_size);
                buffer->last = 1;
                mixer_queue_buffer(codec->outputs[i], buffer);
            }
            codec_stream_reset(codec);
            av_audio_flush(codec);
            codec_send_reply(codec, REPLY_FINISHED, 0, 0);
            CODEC_COMMAND(codec, 8);
            codec->state = CODEC_STATE_IDLE;
        }

        if (codec->buffer + codec->buffer_size - codec->read <= codec->low_water + 16) {
            memcpy(codec->buffer, codec->read, codec->bytes_left);
            codec->read = codec->buffer;
            nv_cache_wbinv(codec->buffer, codec->buffer_size);
        }

        if (codec->bytes_left <= codec->threshold)
#ifdef IMPROVED
            transfer_channel_request(codec->channel, audio_request_size(codec, size), ticks);
#else
            transfer_channel_request(codec->channel, size, ticks);
#endif
    }
}

void codec_fetch_bitstream(Codec *codec, int wanted)
{
    U32 header[2];
    U32 time[2];
    U32 end;
    int type;
    int size;
    TimeEvent *time_event;
    SizeEvent *size_event;
    int total = 0;
    int left;
    int space;
    U8 digest[16];
    U32 stream_id = codec->base.stream_id;

    if (sizeof(header) != PACKET_HEADER_SIZE)
        return;
    space = codec->buffer + codec->buffer_size - (codec->read + codec->bytes_left);
    wanted = space < wanted ? space : wanted;

    while (total < wanted) {
        if (codec->packet_left == 0) {
            size = 8 > wanted - total ? wanted - total : 8;
            if (size < 8)
                break;
            transfer_channel_read(codec->channel, header, size);
            total += size;
            type = header[0];
            left = header[1];
            codec->packet_type = type;
        } else {
            type = codec->packet_type;
            left = codec->packet_left;
        }
        size = wanted - total < left ? wanted - total : left;

        if (type == PACKET_DATA) {
            if (codec->has_size_events == 1) {
                if (codec->packet_left == 0 || codec->out_of_size_events == 1) {
                    if (!QUE_empty(codec->free_size_events)) {
                        size_event = QUE_get(codec->free_size_events);
                        size_event->size = left;
                        QUE_put(codec->size_events, size_event);
                        codec->out_of_size_events = 0;
                    } else {
                        codec->out_of_size_events = 1;
                        codec->packet_left = left;
                        break;
                    }
                }
            }
            transfer_channel_read(codec->channel, codec->read + codec->bytes_left, size);
            if (size == 0) {
            }
            total += size;
            if (codec->packet_left == 0)
                md5_init(&codec->md5);
            md5_update(&codec->md5, codec->read + codec->bytes_left, size);
            codec->bytes_left += size;
        } else if (type == PACKET_TIME) {
            if (size < left) {
                codec->packet_left = left;
                break;
            }
            transfer_channel_read(codec->channel, time, size);
            total += size;
            if (codec->has_time_events == 1) {
                if (!QUE_empty(codec->free_time_events)) {
                    time_event = QUE_get(codec->free_time_events);
                    time_event->high = time[0];
                    time_event->low = time[1];
                    QUE_put(codec->time_events, time_event);
                    codec->out_of_time_events = 0;
                } else {
                    codec->out_of_time_events = 1;
                    codec->packet_left = left - size;
                    break;
                }
            }
        } else if (type == PACKET_END) {
            if (size < left) {
                codec->packet_left = left;
                break;
            }
            transfer_channel_read(codec->channel, &end, size);
            total += size;
            codec_post_command(codec, COMMAND_END_OF_STREAM, end, 0);
        } else if (type == PACKET_DIGEST) {
            if (size > 16 || left > 16) {
                debug_event_send(EVENT_DIGEST_SIZE | stream_id << 24, stream_id);
            } else {
                if (size < left) {
                    codec->packet_left = left;
                    break;
                }
                transfer_channel_read(codec->channel, &codec->digest[codec->digest_received], size);
                total += size;
                codec->digest_received += size;
                if (codec->digest_received == 16) {
                    md5_final(&codec->md5, digest);
                    if (memcmp(codec->digest, digest, 16)) {
                        codec->digest_errors++;
                        codec->status.digest_errors = codec->digest_errors;
                        debug_event_send(EVENT_DIGEST_MISMATCH | stream_id << 24, stream_id);
                    }
                    codec->digest_received = 0;
                    codec->unknown_340 = 0;
                }
            }
        } else {
#line 566
            CODEC_ERROR(EVENT_PACKET_TYPE);
        }
        codec->packet_left = left - size;
    }
}

void fn_80785584(Codec *codec)
{
    codec->unknown_488 = 0;
    codec->unknown_484 = 0;
    codec->unknown_492 = -1;
    codec->data_needed = 0;
}

void codec_stream_reset(Codec *codec)
{
    codec->read += codec->bytes_left;
    codec->bytes_left = 0;
    codec->position = 0;
    codec->packet_left = 0;
    codec->digest_received = 0;
    codec->unknown_340 = 0;
    codec->unknown_476 = 0;
    codec->unknown_468 = 0;
    codec->unknown_472 = 0;
    codec->unknown_480 = -1;
    fn_80785584(codec);
}

void audio_decoder_flush(Codec *codec)
{
    AvMixer *mixer = codec->mixer;

    mixer_hold_streams(codec->outputs, codec->unknown_388, &codec->output_count);
    if (mixer->rate == 0.0f || codec->state == CODEC_STATE_FLUSHED)
        mixer_clear_buffers(codec->outputs, codec->output_count);
    else
        mixer_clear_all_but_first(codec->outputs, codec->output_count);
    transfer_channel_flush(codec->channel);
    codec_stream_reset(codec);
#ifdef IMPROVED
    audio_drop_partial(codec);
#endif
    av_audio_flush(codec);
}

int audio_encoder_collect_input(Codec *codec)
{
    AudioBuffer *buffer;
    U32 more = 1;
    U32 padding = 0;

    if (codec->bytes_left < codec->frame_size && codec->end_of_stream == 0) {
        memcpy(codec->buffer, codec->read, codec->bytes_left);
        codec->read = codec->buffer;
        while (more) {
            if (codec->buffer_size - codec->bytes_left > codec->audio_buffer_size) {
                if (mixer_get_buffer(codec->input, &buffer) == 0) {
                    memcpy(codec->read + codec->bytes_left, buffer->data, codec->audio_buffer_size);
                    codec->bytes_left += codec->audio_buffer_size;
                    if (buffer->last == 1) {
                        codec->end_of_stream = 1;
                        more = 0;
                        mixer_set_running(codec->input, 0);
                    }
                    buffer->last = 0;
                    mixer_put_buffer(codec->input, buffer);
                } else {
                    more = 0;
                }
            } else {
                more = 0;
            }
        }
    }

    if (codec->bytes_left >= codec->frame_size)
        return 0;
    if (codec->end_of_stream == 1 && codec->bytes_left != 0) {
        padding = codec->frame_size - codec->bytes_left % codec->frame_size;
        memset(codec->read, 0, padding);
        codec->bytes_left += padding;
        return 0;
    }
    return 1;
}

void audio_encoder_task(Codec *codec)
{
    CodecBase *base = (CodecBase *)codec;
    U32 consumed = 0;
    U32 produced = 0;
    U32 frames = 0;
    U32 command;
    U32 available;
    U32 size;
    U32 header[2];
    U32 finished = 0;
    U32 time;
    U32 stream_id = codec->base.stream_id;

    if (sizeof(header) != PACKET_HEADER_SIZE)
        return;
    codec->threshold = codec->low_water;
    SEM_pend(base->semaphore, SYS_FOREVER);
    heartbeat_watch(base->stream_id);
    mixer_set_running(codec->input, 1);

    while (1) {
        heartbeat_beat(base->stream_id);

        if (codec->bytes_left < codec->frame_size && QUE_empty(base->commands)) {
            if (!(codec->end_of_stream == 1 && finished == 0))
                SEM_pend(base->semaphore, 1000);
        }

        while (!QUE_empty(base->commands)) {
            codec_command_get(base, &command);
            if (command == COMMAND_START_ENCODER) {
                codec->end_of_stream = 0;
                finished = 0;
                codec->position = 0;
            } else if (command == COMMAND_STOP) {
                codec->end_of_stream = 1;
                codec->bytes_left = 0;
                codec->output_bytes = 0;
                encoder_disconnect(codec->input);
                transfer_channel_flush(codec->channel);
                codec_send_reply(codec, REPLY_STOPPED, 0, 0);
            } else if (command == COMMAND_END) {
                codec->end_of_stream = 1;
                encoder_disconnect(codec->input);
            }
        }

        if (audio_encoder_collect_input(codec) == 0) {
            if (codec->output + codec->output_size >= codec->output_write + codec->threshold) {
                codec->encode(codec, &consumed, &produced);
                codec->bytes_left -= consumed;
                codec->read += consumed;
                codec->position += consumed;
                frames++;
                codec->output_write += produced;
                codec->output_bytes += produced;
            }
        }

        transfer_channel_space_available(codec->channel, &available);
        size = available < codec->output_bytes + 16 ? available : codec->output_bytes + 16;
        if (size > codec->threshold || (codec->end_of_stream == 1 && size > 16)) {
            size -= 16;
            header[0] = PACKET_DATA;
            header[1] = size;
            nv_cache_wbinv(header, PACKET_HEADER_SIZE);
            if (transfer_channel_write(codec->channel, header, PACKET_HEADER_SIZE)) {
#line 866
                CODEC_ERROR(EVENT_CHANNEL_WRITE);
            }
            nv_cache_wbinv(codec->output, codec->output_size);
            if (transfer_channel_write(codec->channel, codec->output, size)) {
#line 873
                CODEC_ERROR(EVENT_CHANNEL_WRITE);
            }
            time = codec->position * codec->time_per_byte;
            header[0] = PACKET_TIME;
            header[1] = time;
            nv_cache_wbinv(header, PACKET_HEADER_SIZE);
            if (transfer_channel_write(codec->channel, header, PACKET_HEADER_SIZE)) {
#line 884
                CODEC_ERROR(EVENT_CHANNEL_WRITE);
            }
            codec->output_bytes -= size;
            if (codec->output_bytes) {
                memmove(codec->output, codec->output + size, codec->output_bytes);
                nv_cache_wbinv(codec->output, codec->output_size);
            }
            codec->output_write = codec->output + codec->output_bytes;
        }

        if (codec->end_of_stream == 1 && codec->bytes_left == 0 && codec->output_bytes == 0) {
            if (!finished) {
                transfer_channel_space_available(codec->channel, &available);
                if (available >= 8) {
                    header[0] = PACKET_END;
                    header[1] = 0;
                    nv_cache_wbinv(header, PACKET_HEADER_SIZE);
                    if (transfer_channel_write(codec->channel, header, PACKET_HEADER_SIZE)) {
#line 915
                        CODEC_ERROR(EVENT_CHANNEL_WRITE);
                    }
                    if (transfer_channel_write(codec->channel, codec->output, 128)) {
#line 920
                        CODEC_ERROR(EVENT_CHANNEL_WRITE);
                    }
                    finished = 1;
                    CODEC_COMMAND(codec, 8);
                }
            }
        }

        transfer_channel_space_available(codec->channel, &available);
        if (available <= codec->threshold)
            transfer_channel_request_space(codec->channel, codec->threshold);
    }
}

static int skip_buffer;

void codec_output_audio(Codec *codec)
{
    AudioBuffer *buffer;
    U8 *pcm;
    SampleRateConverter *resampler = codec->resampler;
    U32 produced;
    U32 muted;
    U16 i = 0;
    U32 j;
    U32 repeat;
    float rate;
    U32 stream_id = codec->base.stream_id;
    float step = 0.3f;

    if (codec->resample) {
        src_process(codec->output, codec->output_bytes, codec->pcm_write, &produced, resampler);
        codec->pcm_write += produced;
        codec->pcm_bytes += produced;
        if (codec->pcm_write > codec->pcm + codec->pcm_size) {
#line 976
            CODEC_ERROR(EVENT_OUTPUT_OVERFLOW);
        }
    } else {
#line 981
        codec->pcm_size - codec->pcm_bytes > codec->output_bytes ? (void)0 : CODEC_ERROR(EVENT_OUTPUT_OVERFLOW);
        memcpy(codec->pcm_write, codec->output, codec->output_bytes);
        codec->pcm_write += codec->output_bytes;
        codec->pcm_bytes += codec->output_bytes;
        codec->output_bytes = 0;
    }

    pcm = codec->pcm;
    muted = codec->mixer->unknown_152 == 0 ? 0 : 1;
    if (codec->pcm_bytes >= codec->audio_buffer_size) {
        while (codec->pcm_bytes >= codec->audio_buffer_size) {
            for (i = 0; i < codec->output_count; i++) {
                rate = codec->mixer->rate;
                if (rate == 1.0f || rate == 0.0f || muted == 0) {
                    CODEC_STEP(codec, STEP_WAIT_BUFFER);
                    mixer_get_writable_buffer(codec->outputs[i], &buffer);
                    CODEC_STEP(codec, STEP_BUFFER);
                    if (rate < 0.0f || rate > 1.0f)
                        mixer_scale_samples(buffer->data, pcm, codec->audio_buffer_size >> 1, step);
                    else
                        memcpy(buffer->data, pcm, codec->audio_buffer_size);
                    buffer->last = 0;
                    mixer_queue_buffer(codec->outputs[i], buffer);
                } else if (rate == 2.0f) {
                    if (skip_buffer == 0) {
                        memset(pcm, 0, codec->audio_buffer_size);
                        CODEC_STEP(codec, STEP_WAIT_BUFFER);
                        mixer_get_writable_buffer(codec->outputs[i], &buffer);
                        CODEC_STEP(codec, STEP_BUFFER);
                        memcpy(buffer->data, pcm, codec->audio_buffer_size);
                        buffer->last = 0;
                        mixer_queue_buffer(codec->outputs[i], buffer);
                    }
                    skip_buffer = 1 - skip_buffer;
                } else if (rate > 0.0f || rate < 1.0f) {
                    repeat = 1.0f / rate;
                    memset(pcm, 0, codec->audio_buffer_size);
                    for (j = 0; j < repeat; j++) {
                        CODEC_STEP(codec, STEP_WAIT_BUFFER);
                        mixer_get_writable_buffer(codec->outputs[i], &buffer);
                        CODEC_STEP(codec, STEP_BUFFER);
                        memcpy(buffer->data, pcm, codec->audio_buffer_size);
                        buffer->last = 0;
                        mixer_queue_buffer(codec->outputs[i], buffer);
                    }
                }
            }
            pcm += codec->audio_buffer_size;
            codec->pcm_bytes -= codec->audio_buffer_size;
        }
        memcpy(codec->pcm, pcm, codec->pcm_bytes);
        codec->pcm_write = codec->pcm + codec->pcm_bytes;
    }
}

void video_decoder_task(Codec *codec)
{
    CodecBase *base = (CodecBase *)codec;
    AvMixer *mixer;
    U32 ticks = 100;
    int size = VIDEO_REQUEST_SIZE;
    U32 consumed = 0;
    U32 frames = 0;
    U32 draining = 0;
    U32 command;
    int available;

    SEM_pend(base->semaphore, SYS_FOREVER);
    heartbeat_watch(base->stream_id);
    mixer = codec->mixer;

    while (1) {
        heartbeat_beat(base->stream_id);

        if (QUE_empty(base->commands)) {
            if ((codec->data_needed == 0 && codec->bytes_left <= codec->threshold) || mixer->rate == 0.0f) {
                if (mixer->rate == 0.0f)
                    video_display_pause();
                CODEC_STEP(codec, STEP_WAIT_COMMAND);
                SEM_pend(base->semaphore, 1000);
                CODEC_STEP(codec, STEP_COMMAND);
            }
        }

        while (!QUE_empty(base->commands)) {
            SEM_reset(base->semaphore, 0);
            codec_command_get(base, &command);
            switch (command) {
            case COMMAND_DATA:
                switch (codec->state) {
                case CODEC_STATE_IDLE:
                    codec->state = CODEC_STATE_STARTED;
                case CODEC_STATE_STARTED:
                case CODEC_STATE_RUNNING:
                    CODEC_COMMAND(codec, 1);
                    transfer_channel_bytes_available(codec->channel, &available);
                    CODEC_STEP(codec, STEP_FETCH);
                    codec_fetch_bitstream(codec, available);
#ifdef IMPROVED
                    codec->threshold = video_low_water(codec);
#else
                    codec->threshold = codec->low_water;
#endif
                    CODEC_STEP(codec, STEP_FETCHED);
                    break;
                case CODEC_STATE_FLUSHED:
                    transfer_channel_flush(codec->channel);
                    break;
                }
                break;
            case COMMAND_END:
                CODEC_COMMAND(codec, 7);
                switch (codec->state) {
                case CODEC_STATE_IDLE:
                case CODEC_STATE_STARTED:
                    codec->state = CODEC_STATE_RUNNING;
                    break;
                case CODEC_STATE_FLUSHED:
                    codec_send_reply(codec, REPLY_FINISHED, 1, 0);
                    CODEC_COMMAND(codec, 8);
                    break;
                }
                break;
            case COMMAND_END_OF_STREAM:
                switch (codec->state) {
                case CODEC_STATE_IDLE:
                case CODEC_STATE_STARTED:
                case CODEC_STATE_RUNNING:
                    codec->threshold = 0;
                    codec->end_of_stream = 1;
                    codec->state = CODEC_STATE_DRAINING;
                    break;
                }
                break;
            case COMMAND_DISPLAYED:
                switch (codec->state) {
                case CODEC_STATE_DRAINED:
                    codec->end_of_stream = 0;
                    fn_807a0940(codec, 1);
                    codec_stream_reset(codec);
                    av_video_flush(codec);
                    codec_send_reply(codec, REPLY_FINISHED, 0, 0);
                    codec->state = CODEC_STATE_IDLE;
                    CODEC_COMMAND(codec, 8);
                    break;
                }
                break;
            case COMMAND_FLUSH:
                CODEC_COMMAND(codec, 3);
                switch (codec->state) {
                case CODEC_STATE_RUNNING:
                case CODEC_STATE_DRAINING:
                case CODEC_STATE_DRAINED:
                    codec->threshold = codec->low_water;
                    codec->end_of_stream = 0;
                    if (consumed) {
                    }
                    fn_807a0940(codec, 1);
                    codec_send_reply(codec, REPLY_FINISHED, 1, 0);
                    CODEC_COMMAND(codec, 8);
                case CODEC_STATE_IDLE:
                case CODEC_STATE_STARTED:
                    if (codec->processed == 1) {
                        if (codec->bytes_left) {
                        }
                        codec->flush = 1;
                        CODEC_STEP(codec, STEP_PROCESS);
                        if (codec->bytes_left == 0) {
                        }
                        codec->process(codec, &consumed);
                        CODEC_STEP(codec, STEP_PROCESSED);
                        codec->processed = 0;
                    }
                    codec->unknown_354 = 1;
                    transfer_channel_flush(codec->channel);
                    codec_stream_reset(codec);
                    av_video_flush(codec);
                    mixer->video_flushed = 1;
                    SEM_post(mixer->semaphore);
                    codec->state = CODEC_STATE_FLUSHED;
                    break;
                }
                CODEC_COMMAND(codec, 4);
                break;
            case COMMAND_STOP:
                CODEC_COMMAND(codec, 5);
                switch (codec->state) {
                case CODEC_STATE_IDLE:
                case CODEC_STATE_STARTED:
                case CODEC_STATE_FLUSHED:
                    transfer_channel_flush(codec->channel);
                    codec_stream_reset(codec);
                    av_video_flush(codec);
                    codec_send_reply(codec, REPLY_STOPPED, 0, 0);
                    codec->state = CODEC_STATE_IDLE;
                    break;
                }
                CODEC_COMMAND(codec, 6);
                break;
            case COMMAND_37:
                video_display_resume();
                break;
            case COMMAND_WAKE:
                CODEC_COMMAND(codec, 2);
                switch (codec->state) {
                case CODEC_STATE_IDLE:
                case CODEC_STATE_STARTED:
                case CODEC_STATE_RUNNING:
                    transfer_channel_bytes_available(codec->channel, &available);
                    if (available) {
                        CODEC_STEP(codec, STEP_FETCH);
                        codec_fetch_bitstream(codec, available);
                        CODEC_STEP(codec, STEP_FETCHED);
                    }
                    codec->data_needed = 0;
                    codec->threshold = 0;
                    codec->request_data = 1;
                    draining = 1;
                    break;
                }
                break;
            }
        }

        if ((codec->data_needed != 0 || codec->bytes_left > codec->threshold || codec->out_of_size_events == 1 ||
             codec->out_of_time_events == 1) && mixer->rate != 0.0f) {
            CODEC_STEP(codec, STEP_PROCESS);
            codec->process(codec, &consumed);
            CODEC_STEP(codec, STEP_PROCESSED);
#ifdef IMPROVED
            if (consumed > codec->bytes_left)
                consumed = codec->bytes_left;
#endif
            frames++;
            codec->read += consumed;
            if (codec->read > codec->buffer + codec->buffer_size) {
            }
            codec->bytes_left -= consumed;
            codec->position += consumed;
            codec->processed = 1;
            fn_80785584(codec);
        }

        if ((codec->state == CODEC_STATE_DRAINING || draining) && codec->bytes_left == 0) {
            draining = 0;
            codec->threshold = codec->low_water;
            if (mixer->rate != 0.0f) {
                if (codec->processed == 1) {
                    codec->flush = 1;
                    CODEC_STEP(codec, STEP_PROCESS);
                    codec->process(codec, &consumed);
                    CODEC_STEP(codec, STEP_PROCESSED);
                    codec->processed = 0;
                }
            }
            if (codec->state == CODEC_STATE_DRAINING) {
                fn_807a08c8(codec, 1);
                codec->state = CODEC_STATE_DRAINED;
            }
        }

#ifdef IMPROVED
        if (codec->buffer + codec->buffer_size - codec->read <= codec->low_water + 16 ||
            (consumed == 0 && codec->read != codec->buffer &&
             codec->read + codec->bytes_left == codec->buffer + codec->buffer_size)) {
#else
        if (codec->buffer + codec->buffer_size - codec->read <= codec->low_water + 16) {
#endif
            memcpy(codec->buffer, codec->read, codec->bytes_left);
            codec->read = codec->buffer;
            if (consumed) {
            }
            nv_cache_wbinv(codec->buffer, codec->buffer_size);
        }

        if (codec->bytes_left <= codec->threshold || codec->request_data == 1) {
            transfer_channel_request(codec->channel, size, ticks);
            codec->request_data = 0;
            transfer_channel_bytes_available(codec->channel, &available);
            codec->data_needed = 0;
            if (codec->bytes_left + available <= codec->threshold)
                codec->data_needed = codec->needs_data(codec);
        }
    }
}
