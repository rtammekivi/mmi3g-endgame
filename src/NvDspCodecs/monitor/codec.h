#ifndef MONITOR_CODEC_H
#define MONITOR_CODEC_H

#include "bios.h"

typedef unsigned char U8;
typedef unsigned short U16;
typedef unsigned U32;
typedef unsigned long long U64;

typedef struct Codec Codec;
typedef struct AudioChannel AudioChannel;
typedef struct TransferChannel TransferChannel;
typedef struct SampleRateConverter SampleRateConverter;

enum {
    CODEC_STATE_IDLE = 0,
    CODEC_STATE_STARTED = 1,
    CODEC_STATE_RUNNING = 2,
    CODEC_STATE_DRAINING = 3,
    CODEC_STATE_DRAINED = 4,
    CODEC_STATE_FLUSHED = 5
};

enum {
    COMMAND_STOP = 7,
    COMMAND_END = 9,
    COMMAND_DATA = 11,
    COMMAND_START_ENCODER = 22,
    COMMAND_END_OF_STREAM = 31,
    COMMAND_WAKE = 32,
    COMMAND_FLUSH = 36,
    COMMAND_37 = 37,
    COMMAND_DISPLAYED = 39
};

enum {
    REPLY_STOPPED = 0x87,
    REPLY_FINISHED = 0x89
};

enum {
    PACKET_DATA = 1,
    PACKET_TIME = 2,
    PACKET_DIGEST = 6,
    PACKET_END = 9
};

enum {
    STEP_WAIT_COMMAND = 2,
    STEP_COMMAND = 3,
    STEP_WAIT_BUFFER = 4,
    STEP_BUFFER = 5,
    STEP_PROCESS = 12,
    STEP_PROCESSED = 13,
    STEP_FETCH = 18,
    STEP_FETCHED = 19
};

#define EVENT_DIGEST_SIZE 0x20010005
#define EVENT_DIGEST_MISMATCH 0x20010007
#define EVENT_PACKET_TYPE 0x00030006
#define EVENT_OUTPUT_OVERFLOW 0x00030008
#define EVENT_CHANNEL_WRITE 0x00030009

#define PACKET_HEADER_SIZE 8

#define CODEC_STEP(codec, number) \
    { \
        (codec)->status.bytes_left = (codec)->bytes_left; \
        (codec)->status.step = (number); \
        debug_status_update(&(codec)->status); \
    }

typedef struct TimeEvent {
    QUE_Elem link;
    U32 low;
    U32 high;
} TimeEvent;

typedef struct SizeEvent {
    QUE_Elem link;
    U32 size;
} SizeEvent;

typedef struct Md5Context {
    U32 state[4];
    U32 count[2];
    U8 buffer[64];
} Md5Context;

typedef struct AudioBuffer {
    QUE_Elem link;
    void *data;
    U32 unknown_12;
    U32 last;
} AudioBuffer;

typedef struct AvMixer {
    U8 unknown_0[88];
    U32 streams;
    U8 unknown_92[4];
    float rate;
    U8 unknown_100[52];
    U32 unknown_152;
    U8 unknown_156[44];
    SEM_Handle semaphore;
    U8 unknown_204[40];
    U32 audio_flushed;
    U32 video_flushed;
} AvMixer;

typedef struct DebugStatus {
    U32 slot;
    U32 step;
    U32 command;
    U32 bytes_left;
    U32 unknown_16;
    U32 digest_errors;
} DebugStatus;

typedef struct CodecCommand {
    QUE_Elem link;
    U16 id;
    U16 unknown_10;
    U32 unknown_12;
    U32 argument;
    U8 unknown_20[36];
} CodecCommand;

typedef struct CodecBase {
    int (*message_handler)(void *codec, void *message);
    void *task;
    void *host_queue;
    SEM_Handle semaphore;
    U32 unknown_16;
    U16 stream_id;
    U16 unknown_22;
    U32 unknown_24;
    U32 unknown_28;
    CodecCommand *command_pool;
    QUE_Handle free_commands;
    QUE_Handle commands;
    U8 unknown_44[20];
} CodecBase;

struct TransferChannel {
    U8 unknown_0[232];
    SEM_Handle semaphore;
    U8 unknown_236[12];
    U32 digest_errors;
};

struct Codec {
    CodecBase base;
    DebugStatus status;
    U32 type;
    U32 state;
    U8 unknown_96[16];
    U8 *buffer;
    U32 buffer_size;
    U8 *read;
    U32 unknown_124;
    U64 position;
    U32 bytes_left;
    U32 unknown_140;
    U32 low_water;
    U32 high_water;
    U32 threshold;
    int (*setup)(Codec *codec);
    int (*create)(Codec *codec);
    int (*remove)(Codec *codec);
    int (*process)(Codec *codec, U32 *consumed);
    int (*encode)(Codec *codec, U32 *consumed, U32 *produced);
    int (*needs_data)(Codec *codec);
    TimeEvent *time_event_pool;
    QUE_Handle free_time_events;
    QUE_Handle time_events;
    U32 has_time_events;
    U32 out_of_time_events;
    U32 unknown_200;
    QUE_Handle free_size_events;
    QUE_Handle size_events;
    U32 has_size_events;
    U32 out_of_size_events;
    TransferChannel *channel;
    U32 packet_left;
    U32 packet_type;
    Md5Context md5;
    U8 digest[16];
    U32 digest_received;
    U32 unknown_340;
    U32 digest_errors;
    AvMixer *mixer;
    U16 flush;
    U16 unknown_354;
    U32 end_of_stream;
    U32 processed;
    U32 frame_size;
    U8 unknown_368[16];
    float time_per_byte;
    U32 unknown_388;
    AudioChannel *input;
    AudioChannel *outputs[5];
    U16 output_count;
    U16 unknown_418;
    U32 audio_buffer_size;
    U32 resample;
    SampleRateConverter *resampler;
    U8 *output;
    U32 output_size;
    U8 *output_write;
    U32 output_bytes;
    U8 *pcm;
    U32 pcm_size;
    U8 *pcm_write;
    U32 pcm_bytes;
    U32 request_data;
    U32 unknown_468;
    U32 unknown_472;
    U32 unknown_476;
    int unknown_480;
    U32 unknown_484;
    U32 unknown_488;
    int unknown_492;
    int data_needed;
};

extern void *memcpy(void *to, const void *from, unsigned size);
extern void *memmove(void *to, const void *from, unsigned size);
extern void *memset(void *to, int value, unsigned size);
extern int memcmp(const void *a, const void *b, unsigned size);

extern void nv_cache_wbinv(void *address, U32 size);

extern void md5_init(Md5Context *md5);
extern void md5_update(Md5Context *md5, const void *data, int size);
extern void md5_final(Md5Context *md5, U8 *digest);

extern void heartbeat_watch(U32 stream_id);
extern void heartbeat_beat(U32 stream_id);
extern void debug_status_update(DebugStatus *status);
extern U32 video_low_water(Codec *codec);
extern void debug_event_send(U32 event, U32 stream_id);

extern int transfer_channel_write(TransferChannel *channel, const void *data, U32 size);
extern int transfer_channel_read(TransferChannel *channel, void *data, U32 size);
extern int transfer_channel_bytes_available(TransferChannel *channel, U32 *bytes);
extern int transfer_channel_request(TransferChannel *channel, U32 size, U32 ticks);
extern int transfer_channel_flush(TransferChannel *channel);
extern int transfer_channel_space_available(TransferChannel *channel, U32 *bytes);
extern int transfer_channel_request_untimed(TransferChannel *channel, U32 size);
extern int transfer_channel_request_space(TransferChannel *channel, U32 size);

extern int mixer_set_running(AudioChannel *channel, int enable);
extern void mixer_scale_samples(void *to, const void *from, U32 samples, float step);
extern int mixer_release_streams(AudioChannel **channels, U32 id, U16 *count);
extern int mixer_queue_buffer(AudioChannel *channel, AudioBuffer *buffer);
extern int mixer_put_buffer(AudioChannel *channel, AudioBuffer *buffer);
extern int mixer_pause_streams(AudioChannel **channels, U32 id, U16 *count);
extern int mixer_hold_streams(AudioChannel **channels, U32 id, U16 *count);
extern int mixer_get_writable_buffer(AudioChannel *channel, AudioBuffer **buffer);
extern int mixer_get_buffer(AudioChannel *channel, AudioBuffer **buffer);
extern void mixer_clear_buffers(AudioChannel **channels, U32 count);
extern void mixer_clear_all_but_first(AudioChannel **channels, U32 count);
extern int encoder_disconnect(AudioChannel *channel);
extern void src_process(void *input, U32 size, void *output, U32 *produced, SampleRateConverter *converter);

extern int av_audio_flush(Codec *codec);
extern int av_video_flush(Codec *codec);
extern void fn_807a08c8(Codec *codec, int value);
extern void fn_807a0940(Codec *codec, int value);
extern int video_display_pause(void);
extern int video_display_resume(void);

extern int codec_post_command(Codec *codec, U32 command, U32 argument, U32 value);
extern int codec_send_reply(Codec *codec, U32 reply, U32 status, U32 value);
extern int codec_command_get(CodecBase *base, U32 *command);

extern void audio_decoder_task(Codec *codec);
extern void codec_fetch_bitstream(Codec *codec, int wanted);
extern void fn_80785584(Codec *codec);
extern void codec_stream_reset(Codec *codec);
extern void audio_decoder_flush(Codec *codec);
extern int audio_encoder_collect_input(Codec *codec);
extern void audio_encoder_task(Codec *codec);
extern void codec_output_audio(Codec *codec);
extern void video_decoder_task(Codec *codec);

#endif
