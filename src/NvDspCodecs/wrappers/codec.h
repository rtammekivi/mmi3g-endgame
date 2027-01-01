#ifndef CODEC_H
#define CODEC_H

#ifdef IMPROVED
#define VIDEO_PITCH 800
#define TOP_FIELD_FIRST(order) 1
#else
#define VIDEO_PITCH 720
#define TOP_FIELD_FIRST(order) (order)
#endif

typedef struct QUE_Elem {
    struct QUE_Elem *next;
    struct QUE_Elem *prev;
} QUE_Elem;

typedef QUE_Elem *QUE_Handle;
typedef void *SEM_Handle;
typedef void *TSK_Handle;

typedef struct {
    int type;
    char *name;
} SEM_Attrs;

typedef struct {
    int priority;
    void *stack;
    unsigned stacksize;
    int stackseg;
    void *environ;
    char *name;
    int exitflag;
} TSK_Attrs;

typedef struct {
    unsigned size;
    unsigned alignment;
    int space;
    int attrs;
    void *base;
} IALG_MemRec;

typedef struct {
    unsigned short type;
    unsigned short sequence;
    unsigned stream;
    unsigned args[2];
    void *cookie;
    unsigned unknown_20[7];
} HostMessage;

typedef struct {
    QUE_Elem link;
    HostMessage message;
} CodecCommand;

typedef struct {
    unsigned index;
    unsigned step;
    unsigned unknown_8;
    unsigned bytes_left;
    unsigned unknown_16[2];
} CodecStatus;

typedef struct {
    int (*handler)();
    TSK_Handle handle;
    void *host_queue;
    SEM_Handle semaphore;
    void *unknown_16;
    unsigned short stream;
    void *cookie;
    unsigned sequence;
    CodecCommand *commands;
    QUE_Handle free_commands;
    QUE_Handle pending_commands;
    char *name;
    unsigned kind;
    int priority;
    int stack_heap;
    unsigned stack_size;
    CodecStatus status;
} CodecTask;

enum { CODEC_KIND_AUDIO, CODEC_KIND_ENCODER, CODEC_KIND_VIDEO };

typedef struct {
    unsigned char unknown_0[232];
    SEM_Handle semaphore;
} TransferChannel;

typedef struct {
    QUE_Elem link;
    unsigned unknown_8[2];
} CodecEvent;

typedef struct {
    QUE_Elem link;
    unsigned size;
} CodecFrameSize;

typedef struct {
    unsigned unknown_0[3];
} DmaChannels;

typedef struct {
    unsigned char unknown_0[96];
    float speed;
} PlaybackState;

typedef struct {
    unsigned char unknown_0[12];
    unsigned char stream[12];
    unsigned short channels;
    unsigned short unknown_26;
    unsigned char unknown_28[20];
    unsigned channel_mask;
    unsigned char unknown_52[4];
    PlaybackState *playback;
} AudioInput;

typedef struct Codec {
    CodecTask task;
    unsigned type;
    unsigned state;
    unsigned format_size;
    void *format;
    unsigned host_buffer_size;
    unsigned host_block_size;
    unsigned char *buffer;
    unsigned buffer_size;
    unsigned char *read_pointer;
    unsigned unknown_124;
    long long unknown_128;
    unsigned inBufRemaining;
    unsigned unknown_140;
    unsigned low_water_mark;
    unsigned high_water_mark;
    unsigned current_low_water_mark;
    int (*setup)(struct Codec *codec);
    int (*create)(struct Codec *codec);
    int (*delete)(struct Codec *codec);
    int (*process)(struct Codec *codec, unsigned *consumed);
    int (*encode)(struct Codec *codec, unsigned *consumed, unsigned *produced);
    int (*needs_data)(struct Codec *codec);
    CodecEvent *events;
    QUE_Handle free_events;
    QUE_Handle pending_events;
    unsigned events_created;
    unsigned unknown_196;
    CodecFrameSize *frame_sizes;
    QUE_Handle free_frame_sizes;
    QUE_Handle pending_frame_sizes;
    unsigned frame_sizes_created;
    unsigned unknown_216;
    TransferChannel *channel;
    unsigned packet_left;
    unsigned unknown_228[30];
    PlaybackState *playback;
    unsigned short flush;
    unsigned short unknown_354;
    unsigned end_of_stream;
    unsigned unknown_360[2];
    DmaChannels dma_channels;
    unsigned created;
    float unknown_384;
    unsigned unknown_388;
    unsigned unknown_392;
    AudioInput *inputs[5];
    unsigned short input_count;
    unsigned output_block_size;
    unsigned convert_rate;
    void *rate_converter;
    void *output_buffer;
    unsigned output_buffer_size;
    void *unknown_440;
    unsigned output_bytes;
    void *converted_buffer;
    unsigned converted_buffer_size;
    void *unknown_456;
    unsigned unknown_460;
    unsigned unknown_464;
    unsigned unknown_468;
    unsigned unknown_472;
    unsigned unknown_476;
    int unknown_480;
    unsigned unknown_484;
    unsigned unknown_488;
    int unknown_492;
    unsigned unknown_496;
} Codec;

extern unsigned heap_system;
extern unsigned heap_audio;
extern unsigned heap_video;
extern unsigned heap_shared;
extern unsigned heap_bitstream;

extern void *nv_mem_calloc(int heap, unsigned size, unsigned align);
extern int nv_mem_free(int heap, void *address, unsigned size);
extern int MEM_free(unsigned segment, void *address, unsigned size);
extern void nv_cache_inv(void *address, unsigned size);
extern void nv_cache_wbinv(void *address, unsigned size);
extern void debug_status_update(CodecStatus *status);

#define codec_status_set(codec, value) \
    { \
        (codec)->task.status.bytes_left = (codec)->inBufRemaining; \
        (codec)->task.status.step = value; \
        debug_status_update(&(codec)->task.status); \
    }

extern int codec_message_handler(CodecTask *task, HostMessage *message);
extern int codec_needs_data_default(Codec *codec);
extern int codec_base_init(Codec *codec, int heap);
extern int codec_audio_buffers_init(Codec *codec, int heap);
extern int codec_event_pool_init(Codec *codec, unsigned count, int heap);
extern int codec_event_pool_free(Codec *codec, unsigned count, int heap);
extern int codec_audio_buffers_free(Codec *codec, int heap);
extern int codec_base_free(Codec *codec, int heap);
extern int codec_post_command(Codec *codec, unsigned type, unsigned arg0, unsigned arg1);
extern int codec_send_reply(Codec *codec, unsigned type, void *arg0, unsigned arg1);
extern int codec_command_queue_create(CodecTask *task, unsigned count, int heap);
extern int codec_command_queue_free(CodecTask *task, unsigned count, int heap);
extern int codec_command_post(CodecTask *task, unsigned type, unsigned arg0, unsigned arg1);
extern int codec_send_to_host(CodecTask *task, unsigned type, void *arg0, unsigned arg1);
extern int codec_command_put(CodecTask *task, unsigned type, unsigned arg0, unsigned arg1);
extern int codec_command_get(CodecTask *task, unsigned *type);
extern int codec_command_get_args(CodecTask *task, unsigned *type, unsigned *arg0, unsigned *arg1);
extern float frame_rate_code_to_float(unsigned code);

#endif
