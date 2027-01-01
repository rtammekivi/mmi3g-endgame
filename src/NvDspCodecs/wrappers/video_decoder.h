#ifndef VIDEO_DECODER_H
#define VIDEO_DECODER_H

#include "codec.h"
#include "ti_xdm.h"

#define CODEC_EVENTS 300
#define SHARED_ALIGN 128
#define VIDEO_TASK_PRIORITY 5
#define VIDEO_TASK_STACK 0x2800
#define VIDEO_BITSTREAM_SIZE 0x100000
#define VIDEO_RING_THRESHOLD 0x20000
#define VIDEO_LOW_WATER_MARK 0x20000
#define VIDEO_HIGH_WATER_MARK 0xc0000
#define VIDEO_PLANES 3
#define FRAME_PIXELS (720 * 576)
#define OUT_FLUSHED 256
#define SCAN_BY_FIELD_ORDER 3

typedef struct {
    unsigned width;
    unsigned height;
    int frame_rate;
    int unknown_12[2];
} VideoFormat;

typedef struct {
    int unknown_0[2];
    short unknown_8;
    short scan;
    unsigned short field_order;
    unsigned short repeat;
    long long pts;
    int unknown_24[2];
    short pts_valid;
    unsigned short width;
    unsigned short height;
    short unknown_38;
    int unknown_40[3];
    unsigned char *y;
    unsigned char *u;
    unsigned char *v;
} VideoFrame;

typedef struct {
    int size;
    int maxHeight;
    int maxWidth;
    int maxFrameRate;
    int maxBitRate;
    int dataEndianness;
    int forceChromaFormat;
    int unknown_28;
    int unknown_32[52];
    int codec_id;
    char unknown_244;
    char unknown_245;
} IVIDDEC_Params;

typedef struct {
    int size;
    int decodeHeader;
    int displayWidth;
    int frameSkipMode;
    int unknown_16;
    void *functions;
} IVIDDEC_DynamicParams;

typedef struct {
    int size;
    unsigned numBytes;
    int inputID;
    int *flags;
} IVIDDEC_InArgs;

typedef struct {
    int size;
    int extendedError;
    int bytesConsumed;
    int decodedFrameType;
    int outputID;
    int flags;
    int unknown_24[2];
    int field_order;
    int repeat;
    int pictures;
} IVIDDEC_OutArgs;

typedef struct {
    int size;
    int extendedError;
    int outputHeight;
    int outputWidth;
    int frameRate;
    int bitRate;
    int contentType;
    int outputChromaFormat;
    XDM_AlgBufInfo bufInfo;
} IVIDDEC_Status;

struct IVIDDEC_Obj;

typedef struct {
    void *implementationId;
    void (*algActivate)(struct IVIDDEC_Obj *handle);
    int (*algAlloc)(const IVIDDEC_Params *params, void *parent, IALG_MemRec *memtab);
    int (*algControl)(struct IVIDDEC_Obj *handle, int command, void *status);
    void (*algDeactivate)(struct IVIDDEC_Obj *handle);
    int (*algFree)(struct IVIDDEC_Obj *handle, IALG_MemRec *memtab);
    int (*algInit)(struct IVIDDEC_Obj *handle, const IALG_MemRec *memtab, void *parent, const IVIDDEC_Params *params);
    void (*algMoved)(struct IVIDDEC_Obj *handle, const IALG_MemRec *memtab, void *parent, const IVIDDEC_Params *params);
    int (*algNumAlloc)(void);
    int (*process)(struct IVIDDEC_Obj *handle, XDM_BufDesc *in, XDM_BufDesc *out, IVIDDEC_InArgs *in_args,
                   IVIDDEC_OutArgs *out_args);
    int (*control)(struct IVIDDEC_Obj *handle, int command, IVIDDEC_DynamicParams *params, IVIDDEC_Status *status);
} IVIDDEC_Fxns;

typedef struct IVIDDEC_Obj {
    IVIDDEC_Fxns *fxns;
    int unknown_4;
    Codec *codec;
} IVIDDEC_Obj;

typedef struct IDMA2_Fxns IDMA2_Fxns;

typedef struct {
    int size;
    void (*cache_op)(void *address, unsigned length, int op);
} CacheFunctions;

typedef struct {
    int size;
    void (*functions[14])(void);
} DmaFunctions;

typedef struct {
    Codec codec;
    IVIDDEC_Obj *handle;
    int unknown_508;
    short unknown_512;
    unsigned short width;
    unsigned short height;
    IVIDDEC_Params params;
    unsigned char *in_pointers[VIDEO_PLANES];
    int in_sizes[VIDEO_PLANES];
    unsigned char *out_pointers[VIDEO_PLANES];
    int out_sizes[VIDEO_PLANES];
    XDM_BufDesc in;
    XDM_BufDesc out;
    int unknown_840[3];
    int first;
    int need_frame;
} VideoDecoder;

typedef struct {
    Codec codec;
    IVIDDEC_Obj *handle;
    int unknown_508;
    short unknown_512;
    unsigned short width;
    unsigned short height;
    int unknown_520[2];
    IVIDDEC_Params params;
    unsigned char *in_pointers[VIDEO_PLANES];
    int in_sizes[VIDEO_PLANES];
    unsigned char *out_pointers[VIDEO_PLANES];
    int out_sizes[VIDEO_PLANES];
    XDM_BufDesc in;
    XDM_BufDesc out;
    int unknown_840[3];
    int first;
    int need_frame;
#ifdef IMPROVED
    int flushed;
#endif
} Mpeg4Decoder;

#define CODEC_SET_DMA_FUNCTIONS 1026
#define CODEC_SET_CACHE_FUNCTIONS 1027

extern void decoder_dma_configure(void);
extern void decoder_dma_start(void);
extern void fn_807d9b44(void);
extern void decoder_dma_wait(void);
extern void fn_807d9b40(void);
extern void decoder_dma_done(void);
extern void fn_807d9b58(void);
extern void fn_807d9a60(void);
extern void fn_807d9a20(void);
extern void fn_807d9a00(void);
extern void fn_807d9b50(void);
extern void fn_807d9b48(void);
extern void fn_807d9b54(void);
extern void fn_807d9b4c(void);

extern IVIDDEC_Fxns var_8093e6c0;
extern IDMA2_Fxns var_8093e6f4;

extern int memtab_alloc(IALG_MemRec *memtab, unsigned short count, int heap);
extern int memtab_free(IALG_MemRec *memtab, unsigned short count, int heap);
extern void codec_cache_op(void *address, unsigned length, int op);

extern int dman_grant_channels(IDMA2_Fxns *fxns, IVIDDEC_Obj *handle, DmaChannels *channels);
extern int dman_release_channels(IDMA2_Fxns *fxns, IVIDDEC_Obj *handle, DmaChannels *channels);

extern void av_stream_get_pts(Codec *codec, unsigned offset, short *valid, long long *pts);
extern void video_display_open(Codec *codec, int frame_rate, unsigned short height, unsigned short width);
extern void video_display_close(Codec *codec);
extern void video_display_get_frame(Codec *codec, VideoFrame **frame);
extern void video_display_queue_picture(Codec *codec, VideoFrame *frame);

#endif
