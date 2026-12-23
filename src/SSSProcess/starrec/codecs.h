#ifndef STARREC_CODECS_H
#define STARREC_CODECS_H

enum CodecState {
    CODEC_IDLE,
    CODEC_STARTED,
    CODEC_RUNNING,
    CODEC_FINISHING,
    CODEC_ABORTED
};

enum CodecEndianess {
    CODEC_LITTLE_ENDIAN,
    CODEC_BIG_ENDIAN
};

struct CodecRates {
    int f0;
    int input;
    int output;
    int f12;
    int f16;
    int f20;
    int f24;
    short f28;
    void *filter;
};

struct CodecConfig {
    int queueSize;
};

struct WavCodecConfig {
    int rate;
    int f4;
    int queueSize;
    int frameSize;
};

struct EncoderWavConfig {
    int f0;
    int queueSize;
    unsigned int frameSize;
};

struct DecoderWav {
    void *queue;
    void *output;
    int f8[3];
    void *callback;
    void *callbackArg;
    int threaded;
    int readHeader;
    void *header;
    void *thread;
    void *mutex;
    void *sema;
    struct WavCodecConfig *config;
    enum CodecState state;
    unsigned int endianess;
    void *started;
    void *src;
    struct CodecRates *rates;
    short *buffer;
};

struct EncoderWav {
    void *queue;
    void *output;
    int f8;
    void *callback;
    void *callbackArg;
    int threaded;
    int headerWritten;
    int f28;
    void *thread;
    void *mutex;
    void *sema;
    void *started;
    struct EncoderWavConfig *config;
    enum CodecState state;
    enum CodecEndianess endianess;
    void *src;
    struct CodecRates *rates;
    short *buffer;
};

struct DecoderAns {
    void *queue;
    void *output;
    void *callback;
    void *callbackArg;
    int threaded;
    int readHeader;
    void *thread;
    int f28;
    void *mutex;
    void *sema;
    struct CodecConfig *config;
    enum CodecState state;
    void *started;
    void *src;
    struct CodecRates *rates;
    short *buffer;
};

struct EncoderAns {
    void *queue;
    void *output;
    void *callback;
    void *callbackArg;
    int threaded;
    int headerWritten;
    int outputSet;
    void *thread;
    void *encoder;
    void *mutex;
    void *sema;
    struct CodecConfig *config;
    enum CodecState state;
    void *src;
    struct CodecRates *rates;
    void *f60;
};

struct DecoderWbd11 {
    void *queue;
    void *output;
    void *callback;
    void *callbackArg;
    int threaded;
    void *thread;
    void *mutex;
    void *sema;
    struct CodecConfig *config;
    enum CodecState state;
    void *started;
    void *src;
    struct CodecRates *rates;
    short *buffer;
};

struct EncoderWbe11 {
    void *queue;
    void *output;
    void *callback;
    void *callbackArg;
    int threaded;
    void *thread;
    void *mutex;
    void *sema;
    void *started;
    struct CodecConfig *config;
    enum CodecState state;
    void *src;
    struct CodecRates *rates;
    short *buffer;
};

int MsgQueue_SendMsg(void *queue, void *msg, int type);
int MsgQueue_TrySendMsg(void *queue, void *msg, int type);
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
int StarRec_PAL_SemaSignal(void *sema);
void *internStarRec_PAL_calloc(int count, int size);
void internStarRec_PAL_free(void *p);
int StarRec_IoWrite(void *io, const void *data, unsigned int size, unsigned int *written);
int StarRec_ANS_Encoder_GetHeaderSize(void *encoder);

int DecoderWav_Close(struct DecoderWav *codec) __asm__("FUN_0809efd0");
int DecoderWav_Start(struct DecoderWav *codec, void *output, void *callback, void *callbackArg) __asm__("FUN_0809fa7c");
int DecoderWav_Decode(void *handle, void *data) __asm__("FUN_0809fb10");
int DecoderWav_ReadHeader(struct DecoderWav *codec) __asm__("FUN_0809fbc8");
int DecoderWav_SetOutput(struct DecoderWav *codec, void *output) __asm__("FUN_0809fc2c");
int DecoderWav_Abort(struct DecoderWav *codec) __asm__("FUN_0809fce0");
int DecoderWav_Finish(struct DecoderWav *codec) __asm__("FUN_0809fd70");
int EncoderWav_Close(struct EncoderWav *codec) __asm__("FUN_080a007c");
int EncoderWav_Start(struct EncoderWav *codec, void *output, void *callback, void *callbackArg) __asm__("FUN_080a0a68");
int EncoderWav_Encode(void *handle, void *data) __asm__("FUN_080a0afc");
int EncoderWav_WriteHeader(struct EncoderWav *codec) __asm__("FUN_080a0ba8");
int EncoderWav_SetOutput(struct EncoderWav *codec, void *output) __asm__("FUN_080a0c38");
int EncoderWav_Abort(struct EncoderWav *codec) __asm__("FUN_080a0cd8");
int EncoderWav_Finish(struct EncoderWav *codec) __asm__("FUN_080a0d60");
int DecoderAns_Close(struct DecoderAns *codec) __asm__("FUN_080a10c0");
int DecoderAns_Start(struct DecoderAns *codec, void *output, void *callback, void *callbackArg) __asm__("FUN_080a18c8");
int DecoderAns_ReadHeader(struct DecoderAns *codec) __asm__("FUN_080a1b30");
int DecoderAns_SetOutput(struct DecoderAns *codec, void *output) __asm__("FUN_080a1b8c");
int DecoderAns_Abort(struct DecoderAns *codec) __asm__("FUN_080a1c34");
int DecoderAns_Finish(struct DecoderAns *codec) __asm__("FUN_080a1ccc");
int EncoderAns_Close(struct EncoderAns *codec) __asm__("FUN_080a1fc8");
int EncoderAns_Start(struct EncoderAns *codec, void *output, void *callback, void *callbackArg) __asm__("FUN_080a28a8");
int EncoderAns_Encode(struct EncoderAns *codec, void *data) __asm__("FUN_080a2934");
int EncoderAns_WriteHeader(struct EncoderAns *codec) __asm__("FUN_080a29f8");
int EncoderAns_SetOutput(struct EncoderAns *codec, void *output) __asm__("FUN_080a2ad4");
int EncoderAns_Abort(struct EncoderAns *codec) __asm__("FUN_080a2b74");
int EncoderAns_Finish(struct EncoderAns *codec) __asm__("FUN_080a2c00");
int DecoderWbd11_Close(struct DecoderWbd11 *codec) __asm__("FUN_080a2f3c");
int DecoderWbd11_Start(struct DecoderWbd11 *codec, void *output, void *callback, void *callbackArg) __asm__("FUN_080a3708");
int DecoderWbd11_Decode(void *handle, void *data) __asm__("FUN_080a379c");
int DecoderWbd11_SetOutput(struct DecoderWbd11 *codec, void *output) __asm__("FUN_080a3858");
int DecoderWbd11_Abort(struct DecoderWbd11 *codec) __asm__("FUN_080a3900");
int DecoderWbd11_Finish(struct DecoderWbd11 *codec) __asm__("FUN_080a3990");
int EncoderWbe11_Close(struct EncoderWbe11 *codec) __asm__("FUN_080a3c84");
int EncoderWbe11_Start(struct EncoderWbe11 *codec, void *output, void *callback, void *callbackArg) __asm__("FUN_080a4418");
int EncoderWbe11_Encode(void *handle, void *data) __asm__("FUN_080a44ac");
int EncoderWbe11_SetOutput(struct EncoderWbe11 *codec, void *output) __asm__("FUN_080a4568");
int EncoderWbe11_Abort(struct EncoderWbe11 *codec) __asm__("FUN_080a4600");
int EncoderWbe11_Finish(struct EncoderWbe11 *codec) __asm__("FUN_080a4688");

#endif
