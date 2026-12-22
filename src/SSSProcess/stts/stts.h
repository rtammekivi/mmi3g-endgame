typedef unsigned char u8;

struct SttsSection {
    const char *name;
};

struct SttsConfig {
    void *mgr;
    struct SttsSection *voice;
    struct SttsSection *stts;
};

struct Svox {
    void *engine;
    void *channel;
    void *mutex;
    void *decoder;
    void *decoderMutex;
    int state;
};

struct Stts {
    int f0[6];
    void *mutex;
    int f28;
    int f32[257];
    struct SttsConfig *config;
    int f1064[5];
    int bufferSize;
    void *buffer;
    int f1092[4];
    void *queue;
    int f1112[4];
    int type;
    struct Svox *svox;
};

struct SttsEngine {
    int f0[257];
    int magic;
};

struct SttsWave {
    int f0[3];
    unsigned int size;
    int f16[258];
    int state;
};

struct DynString {
    char *text;
};

struct Chan;

struct ChanOps {
    int (*open)(struct Chan *chan);
    int (*close)(struct ChanOps *ops, void *handle);
    int f8[2];
    int (*send)(struct ChanOps *ops, void *owner, void *port, void *msg);
};

struct ChanPort {
    int f0[4];
    void *handle;
};

struct Chan {
    void *owner;
    struct ChanOps *ops;
    int f8;
    struct ChanPort *port;
    unsigned int state;
    int f20;
    int closed;
    int f28[17];
    void *queue;
};

struct ChanRef {
    int f0[4];
    struct Chan *chan;
};

struct ChanCallback {
    int f0[2];
    void *arg;
    void (*call)(void *data, int size, void *arg);
};

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n);
int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
int ConfigMgr_GetValueIntegerElemDef(void *mgr, const char *section, const char *key, int elem, int min,
    int max, int def, int *value);
int ConfigMgr_GetNumValueElems(void *mgr, const char *section, const char *key, int *count);
int ConfigMgr_Init(void *mgr);
int ConfigMgr_LoadFile(void *mgr, const char *path, const char *mode);
int dynstring_append(struct DynString *s, const char *text);
int SVOX_PutSynthModifInt(void *engine, void *channel, int id, int value);
int SVOX_SynthFinish(void *engine, void *channel);
int SVOX_SynthString(void *engine, void *channel, const char *text, int size);
int SVOX_CloseChannel(void *engine, void **channel);
int MsgQueue_SendMsg(void *queue, void *msg, int size);
int STTS_Trace(const char *fmt, ...) __asm__("FUN_080dced0");
void STTS_Clamp(int *value, int min, int max) __asm__("FUN_080dd134");
int STTS_CheckHandle(void *handle, struct Stts *stts) __asm__("FUN_080dd196");
int STTS_CheckQueue(void *queue) __asm__("FUN_080df58c");
int SttsQueue_Put(void *queue, void *data, void *size) __asm__("FUN_080dff60");
int SttsConfig_LoadDecoders(struct SttsConfig *config, int a, int b) __asm__("FUN_080e009c");
int Svox_GetSpeed(struct Svox *svox, int *value) __asm__("FUN_080e2c64");
int Svox_GetVolume(struct Svox *svox, int *value) __asm__("FUN_080e2ca0");
int Svox_GetPitch(struct Svox *svox, int *value) __asm__("FUN_080e2cdc");
int Svox_Synth(struct Svox *svox, void *job) __asm__("FUN_080e2d18");
int STTS_SetSpeed(struct Stts *stts, int value) __asm__("FUN_080ddb4c");
int STTS_SetVolume(struct Stts *stts, int value) __asm__("FUN_080ddbc8");
int STTS_SetPitch(struct Stts *stts, int value) __asm__("FUN_080ddc44");
int STTS_SetSpeedInRange(struct Stts *stts, int value, int min, int max) __asm__("FUN_080ddba0");
int STTS_SetVolumeInRange(struct Stts *stts, int value, int min, int max) __asm__("FUN_080ddc1c");
int STTS_SetPitchInRange(struct Stts *stts, int value, int min, int max) __asm__("FUN_080ddc98");
int STTS_GetSpeed(struct Stts *stts, int *value) __asm__("FUN_080ddcc0");
int STTS_GetVolume(struct Stts *stts, int *value) __asm__("FUN_080ddd08");
int STTS_GetPitch(struct Stts *stts, int *value) __asm__("FUN_080ddd50");
int STTS_GetMinMaxSpeed(struct Stts *stts, int *min, int *max) __asm__("FUN_080ddd98");
int STTS_GetMinMaxVolume(struct Stts *stts, int *min, int *max) __asm__("FUN_080dddd8");
int STTS_GetMinMaxPitch(struct Stts *stts, int *min, int *max) __asm__("FUN_080dde18");
int SttsConfig_GetSpeed(struct SttsConfig *config, int *value, int min, int max, int def) __asm__("FUN_080dfb1c");
int SttsConfig_GetVolume(struct SttsConfig *config, int *value, int min, int max, int def) __asm__("FUN_080dfc0c");
int SttsConfig_GetPitch(struct SttsConfig *config, int *value, int min, int max, int def) __asm__("FUN_080dfc58");
int SttsConfig_GetStartupMode(struct SttsConfig *config, int *value, int *source) __asm__("FUN_080dfb68");
int SttsConfig_GetIgnoreStartupMode(struct SttsConfig *config, int *value) __asm__("FUN_080dfca4");
int SttsConfig_GetDecoderBlockSize(struct SttsConfig *config, int *value) __asm__("FUN_080dfcf0");
int SttsConfig_GetPrebufferSize(struct SttsConfig *config, int *value) __asm__("FUN_080dfd48");
int SttsConfig_GetSendInfoUsedAudioFiles(struct SttsConfig *config, int *value) __asm__("FUN_080dfbb8");
int SttsConfig_GetBufferSize(void *mgr, int *value) __asm__("FUN_080e004c");
int SttsConfig_GetNumDecoders(struct SttsConfig *config, int *count) __asm__("FUN_080e0570");
int Tag_SkipSpace(const char **pos) __asm__("FUN_080e06a0");
int Tag_Match(const char *tag, const char **pos) __asm__("FUN_080e06d8");
int Tag_IsQuoteClose(const char *text) __asm__("FUN_080e09a4");
int Tag_IsClose(const char *text) __asm__("FUN_080e0cbc");
int Tag_IsEmptyClose(const char *text) __asm__("FUN_080e0eb4");
int Svox_SetState(struct Svox *svox, int state) __asm__("FUN_080e1404");
int Svox_CloseDecoder(struct Svox *svox) __asm__("FUN_080e14bc");
int SttsWave_SkipToEnd(struct SttsWave *wave) __asm__("FUN_080e1af0");
int Svox_SetSpeed(struct Svox *svox, int value) __asm__("FUN_080e2b20");
int Svox_SetVolume(struct Svox *svox, int value) __asm__("FUN_080e2b8c");
int Svox_SetPitch(struct Svox *svox, int value) __asm__("FUN_080e2bf8");
int Svox_SynthString(struct Svox *svox, const char *text) __asm__("FUN_080e2de0");
void Svox_OutputCallback(void *engine, void *channel, void *data, int count, struct ChanCallback *callback)
    __asm__("FUN_080e3208");
int ExportChannel_Send(struct Chan *chan, void *msg) __asm__("FUN_080e381c");
int ExportChannel_SendMsg(struct ChanRef *ref, void *msg) __asm__("FUN_080e38e8");
int ExportChannel_Close(struct Chan *chan, void **handle) __asm__("FUN_080e3be4");
int STTS_Synth(void *handle, struct Stts *stts) __asm__("FUN_080def78");
int STTS_SetBuffer(void *handle, struct Stts *stts, void *buffer, int size) __asm__("FUN_080df3e8");
int STTS_AppendSlash(struct DynString *path) __asm__("FUN_080df440");
int STTS_LoadConfig(void **mgr, const char *path) __asm__("FUN_080dcd10");
int STTS_CheckEngine(struct SttsEngine *engine) __asm__("FUN_080dcce8");
int STTS_LoadDecoders(struct Stts *stts, int a, int b) __asm__("FUN_080ddf08");
int STTS_PutSamples(struct Stts *stts, void *a, void *data, void *size) __asm__("FUN_080de394");

#define STTS_TYPE_SVOX 2
