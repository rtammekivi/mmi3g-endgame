typedef unsigned char u8;

struct SttsSection {
    const char *name;
};

struct SttsConfig {
    void *mgr;
    struct SttsSection *voice;
    struct SttsSection *stts;
    struct TagName *decoders;
};

struct Svox {
    void *engine;
    void *channel;
    void *mutex;
    void *decoder;
    void *decoderMutex;
    int state;
    char *text;
    unsigned int textSize;
    char *item;
    unsigned int itemLen;
    unsigned int itemSize;
    struct DynString *memName;
    struct DynString *name;
    int f52[3];
    int playing;
    int playMutex;
    struct PlayItem *playItem;
    char voiceFile[512];
    char voiceDir[1024];
    int sendInfo;
};

struct GcfMessage {
    int type;
    int priority;
    int f8[3];
    char *address;
};

enum SttsType {
    STTS_TYPE_NONE = -1,
    STTS_TYPE_SVOX = 2
};

struct Stts {
    int f0[6];
    void *mutex;
    int f28;
    int f32;
    char voice[512];
    char lang[8];
    int f556[4];
    char f572[512];
    int bufferSize;
    void *buffer;
    int f1092;
    struct DynString *converted;
    char *ansi;
    int ansiSize;
    void *queue;
    int f1112[4];
    enum SttsType type;
    struct Svox *svox;
};

struct SttsEngine {
    char name[1024];
    void *mutex;
    int magic;
    void *buffer;
    int bufferSize;
    int f1040;
    struct DynString *voice;
    struct DynString *text;
    int f1052;
    void *config;
    struct SttsItem *item;
    int type;
    void *svox;
    int f1072;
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

struct SttsItem {
    void *owner;
    struct DynString *name;
    struct DynString *value;
    int id;
};

struct SttsJob {
    void *owner;
    void *queue;
    void *output;
    void *callback;
    void *arg;
    int kind;
    int f24[2];
    void *thread;
    void *mutex;
    void *textMutex;
    void *textSema;
    void *dataMutex;
    void *buffer;
    void *data;
    int f60;
    void *sema;
    int f68;
    unsigned int state;
    int f76;
    int f80;
    void *doneSema;
    int f88;
    void *text;
    void *voice;
    int f100;
    int active;
};

struct SttsEvent {
    void *io;
    void *copy;
};

struct ConfigSet {
    char *name;
    char *section;
    char *value;
    char *key;
};

struct Player {
    void *pool;
    int f4;
    void *mutex;
    void *list;
};

struct PlayItem {
    int f0;
    void *map;
    void *data;
    int f12;
    char file[512];
    char voice[492];
    int f1020[5];
    int refs;
    void *thread;
    int state;
    void *sema;
};

struct TagName {
    const char *name;
    int first;
    int second;
};

struct EscapeMap {
    int count;
    const char **codes;
    const char **formats;
};

struct Input {
    int f0[16];
    int stopped;
    void *mutex;
};

struct Chan;

struct ChanOps {
    int (*getBuffer)(struct ChanOps *ops, int size, void **msg);
    int (*close)(struct ChanOps *ops, void *handle);
    int (*route)(struct ChanOps *ops, void *owner, void *msg, int size);
    int f12;
    int (*send)(struct ChanOps *ops, void *owner, void *port, void *msg);
    int (*sendInfo)(struct ChanOps *ops, void *owner, void *port, const char *msg);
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
    void *mgr;
    int f32;
    char *connect;
    struct ConfigSet config[1];
    int f56;
    void *control;
    int f64;
    void *info;
    void *reply;
    int f76[2];
    void *connection;
    int f88;
    void *parser;
    void *queue;
    int f100;
};

struct SttsOutput {
    void *stts;
    int f4[9];
    void *mutex;
    void *sema;
    int f48;
    char *text;
    void *data;
    int pending;
};

struct ShiftState {
    short f0;
    short samples[701];
    int shift;
};

struct ShiftStream {
    short *in;
    int f4;
    struct ShiftState *state;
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

void *internStarRec_PAL_malloc(unsigned int size);
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_fseek(void *file, int off, int whence);
int StarRec_PAL_ftell(void *file);
int StarRec_PAL_fread(void *buf, unsigned int size, unsigned int n, void *file);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_MutexInit(void **mutex);
int SAIPSrc_Start(int source, int arg) __asm__("FUN_0809e920");
int GCFStruct_Init(struct GcfMessage **msg);
int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_setFVValueIdentifier(void *fv, const char *value);
int GCFStruct_AppendFV(struct GcfMessage *msg, void *fv);
int GCFStruct_FreeGCFStruct(struct GcfMessage *msg);
int GCFCreator_Create(struct GcfMessage *msg, char **text);
int GCFCreator_FreeGCFMsg(char *text);
void *sss_open(const char *name, int flags);
void StarRec_PAL_msleep(int ms);
int StarRec_DecoderMgr_DeInit(void *mgr) __asm__("FUN_0809ea68");
int SttsText_Free(void *text) __asm__("FUN_080dd264");
int Svox_Close(void *engine, struct Svox **svox) __asm__("FUN_080e2374");
int StarRec_PAL_sscanf(const char *s, const char *fmt, ...);
int SttsJob_Finish(struct SttsJob *job) __asm__("FUN_080db31c");
int STTS_CheckName(const char *name) __asm__("FUN_080dd154");
int STTS_SynthesizeText(const char *text, void *handle, struct Stts *stts, void *callback, void *arg)
    __asm__("FUN_080defdc");
int ConfigMgr_DeInit(void **mgr);
int ConfigMgr_GetValueArray(void *mgr, const char *section, const char *key, char ***list);
int ConfigMgr_FreeStringArray(void *mgr, char ***list);
int Svox_Free(struct SttsItem *item, void **svox) __asm__("FUN_080e27e8");
int MsgQueue_GetStatus(void *queue, int *status);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
int MsgQueue_DeInit(void **queue);
extern struct SttsEngine *d_0817f9f0;
int STTS_SetOptions(struct SttsEngine *engine, struct Stts *stts, const char *text) __asm__("FUN_080de6c4");
int STTS_GetOptions(struct SttsEngine *engine, struct Stts *stts, char *text, int size) __asm__("FUN_080ddf2c");
int ShiftStream_Run(struct ShiftStream *stream) __asm__("FUN_08112b10");
int ShiftStream_GetFlags(struct ShiftStream *stream) __asm__("FUN_080db244");
void internStarRec_PAL_free(void *p);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void *StarRec_PAL_memset(void *dst, int value, unsigned int n);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n);
char *StarRec_PAL_strstr(const char *s, const char *sub);
int StarRec_IoMemInit(void **io, void *buf, unsigned int size, unsigned int cap, int mode, int flags);
int StarRec_IoMemClose(void **io);
int StarRec_IoSeek(void *io, int off, int whence);
int StarRec_IoPtrGet(void *io, void **buf);
int StarRec_LL_remove(void *list, void *elem);
int dynstring_init(struct DynString **s);
int dynstring_deInit(struct DynString **s);
int dynstring_reset(struct DynString *s);
int dynstring_nappend(struct DynString *s, const char *text, unsigned int size);
int ConfigMgr_GetValueString(void *mgr, const char *section, const char *key, const char **value,
    unsigned int *size);
int ConfigMgr_GetValueStringElem(void *mgr, const char *section, const char *key, int elem, const char **value,
    unsigned int *size);
int ConfigMgr_GetValueStringDef(void *mgr, const char *section, const char *key, const char *def,
    const char **value, unsigned int *size);
int Input_Start(void *src, void *arg) __asm__("FUN_0809e920");
int StarRec_LL_size(void *list, int *size);
int StarRec_LL_getFirst(void *list, struct PlayItem **item);
int StarRec_LL_getNext(void *list, struct PlayItem **item);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
char *StarRec_PAL_strcpy(char *dst, const char *src);
int StarRec_PAL_sprintf(char *dst, const char *fmt, ...);
int StarRec_PAL_ThreadWait(void *thread, int *status);
int StarRec_PAL_ThreadDeInit(void **thread);
int StarRec_PAL_UnmapFile(void **map, void **data);
int StarRec_PAL_SemaDeInit(void **sema);
int SVOX_Abort(void *engine, void *channel);
int STTS_ConvertText(struct Stts *stts, const char *text, struct DynString *out) __asm__("FUN_080e1040");
int Svox_SynthToBuffer(struct Svox *svox, const char *text, void *buffer, int size) __asm__("FUN_080e2e3c");
int Svox_SynthToFile(struct Svox *svox, const char *text, int size) __asm__("FUN_080e2fe0");
int Svox_Finish(struct Svox *svox) __asm__("FUN_080e2db0");
int STTS_FireCallback(void *callback, struct SttsEvent *event, int type) __asm__("FUN_080db2e4");
int SttsConfig_FindVoice(struct SttsConfig *config, void *voice, int size, const char *lang, const char *gender)
    __asm__("FUN_080e0328");
int STTS_ReadOption(const char *name, char *value, const char *text) __asm__("FUN_080dda18");
int Tag_ReadValue(char *value, const char **pos) __asm__("FUN_080e09e8");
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
int dynstring_append(struct DynString *s, const char *text, ...);
int SVOX_PutSynthModifInt(void *engine, void *channel, int id, int value);
int SVOX_SynthFinish(void *engine, void *channel);
int SVOX_SynthString(void *engine, void *channel, const char *text, int size);
int SVOX_CloseChannel(void *engine, void **channel);
int MsgQueue_TrySendMsg(void *queue, void *msg, int size);
int StarRec_PAL_SemaSignal(void *sema);
int MsgQueue_SendMsg(void *queue, void *msg, int size);
int STTS_Trace(const char *fmt, ...) __asm__("FUN_080dced0");
void STTS_Clamp(int *value, int min, int max) __asm__("FUN_080dd134");
int STTS_CheckHandle(void *handle, struct Stts *stts) __asm__("FUN_080dd196");
int STTS_CheckQueue(void *queue) __asm__("FUN_080df58c");
int SttsConfig_LoadDecoders(struct SttsConfig *config, int a, int b) __asm__("FUN_080e009c");
int Svox_GetSpeed(struct Svox *svox, int *value) __asm__("FUN_080e2c64");
int Svox_GetVolume(struct Svox *svox, int *value) __asm__("FUN_080e2ca0");
int Svox_GetPitch(struct Svox *svox, int *value) __asm__("FUN_080e2cdc");
int STTS_SetSpeed(struct Stts *stts, int value) __asm__("FUN_080ddb4c");
int STTS_SetVolume(struct Stts *stts, int value) __asm__("FUN_080ddbc8");
int STTS_SetPitch(struct Stts *stts, int value) __asm__("FUN_080ddc44");
void STTS_SetSpeedInRange(struct Stts *stts, int value, int min, int max, const char *engine)
    __asm__("FUN_080ddba0");
void STTS_SetVolumeInRange(struct Stts *stts, int value, int min, int max, const char *engine)
    __asm__("FUN_080ddc1c");
void STTS_SetPitchInRange(struct Stts *stts, int value, int min, int max, const char *engine)
    __asm__("FUN_080ddc98");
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
int STTS_Abort(void *handle, struct Stts *stts) __asm__("FUN_080def78");
int STTS_SetBuffer(void *handle, struct Stts *stts, void *buffer, int size) __asm__("FUN_080df3e8");
int STTS_AppendSlash(struct DynString *path) __asm__("FUN_080df440");
int STTS_LoadConfig(void **mgr, const char *path) __asm__("FUN_080dcd10");
int STTS_CheckEngine(struct SttsEngine *engine) __asm__("FUN_080dcce8");
int STTS_LoadDecoders(struct SttsEngine *engine, int a, int b) __asm__("FUN_080ddf08");
int STTS_PutSamples(struct Stts *stts, void *a, void *data, void *size) __asm__("FUN_080de394");
int SttsJob_Stop(struct SttsJob *job) __asm__("FUN_080dc30c");
void STTS_FireText(char *text, void *callback) __asm__("FUN_080dcc70");
int STTS_FindVoiceName(struct SttsEngine *engine, const char **pos, char *voice, int size) __asm__("FUN_080dde8c");
int SttsItem_Free(struct SttsItem **item) __asm__("FUN_080df49c");
int SttsItem_Create(struct SttsItem **item, void *owner, int id) __asm__("FUN_080df504");
int SttsConfig_GetBinFile(struct SttsConfig *config, struct DynString *name, int elem) __asm__("FUN_080df71c");
int SttsConfig_GetDll(struct SttsConfig *config, struct DynString *name) __asm__("FUN_080df97c");
int SttsConfig_GetVoiceDir(struct SttsConfig *config, struct DynString *dir) __asm__("FUN_080dfa0c");
int SttsConfig_GetVoiceFile(struct SttsConfig *config, struct DynString *name) __asm__("FUN_080dfa9c");
int SttsConfig_GetPhonemeMapFile(struct SttsConfig *config, struct DynString *name) __asm__("FUN_080dfd9c");
int SttsConfig_GetLang(struct SttsConfig *config, char *lang) __asm__("FUN_080dfed0");
int Tag_FindSpace(const char *text, int *size) __asm__("FUN_080e0874");
int Tag_FindNameEnd(const char *text, int *size) __asm__("FUN_080e08e2");
int Tag_CopyUntil(const char *end, char *value, const char **pos) __asm__("FUN_080e0940");
int Tag_ReadAttribute(const char *name, char *value, const char **pos) __asm__("FUN_080e0acc");
int Tag_ReadIdAttribute(const char *name, char *value, const char **pos) __asm__("FUN_080e0b5c");
int SttsIo_Free(void *io) __asm__("FUN_080e144c");
int SttsIo_Create(void **buf, void **io, unsigned int size, unsigned int cap, int owned)
    __asm__("FUN_080e165c");
int Player_Release(struct Player *player, struct PlayItem **item) __asm__("FUN_080e22e0");
int Tag_AppendPhoneme(struct DynString *s, const char *alphabet, const char *phonemes, const char *text)
    __asm__("FUN_080e377c");
int ExportChannel_SendInfo2Router(struct Chan *chan, const char *msg) __asm__("FUN_080e3878");
int ExportConfig_Free(struct Chan *chan, struct ConfigSet *config) __asm__("FUN_080e394c");
int SttsConfig_GetDecoder(struct SttsConfig *config, int elem, struct DynString *name, int *first, int *second, const char **code)
    __asm__("FUN_080e05bc");
int Tag_GetAttribute(const char *text, int size, int *id) __asm__("FUN_080e0718");
int Tag_ReadElement(const char *name, const char *attribute, char *value, char *body, const char **pos)
    __asm__("FUN_080e0be8");
int Player_Find(void *list, const char *file, const char *voice, struct PlayItem **found) __asm__("FUN_080e1938");
int Text_Escape(const char *text, char *out, struct EscapeMap *map) __asm__("FUN_080e07c0");
int Player_FreeItem(void *pool, struct PlayItem **item) __asm__("FUN_080e1a20");
int STTS_SynthToBuffer(const char *text, void *handle, struct Stts *stts, void *buffer, int size)
    __asm__("FUN_080df28c");
int SttsConfig_GetSvoxDir(struct SttsConfig *config, struct DynString *dir, int elem) __asm__("FUN_080df65c");
int SttsConfig_GetLicenseDir(struct SttsConfig *config, struct DynString *dir) __asm__("FUN_080df8d4");
int SttsConfig_Translate(struct SttsConfig *config, const char *key, char *out) __asm__("FUN_080dfe1c");
int Svox_Abort(struct Svox *svox, int *aborted) __asm__("FUN_080e2d18");
int ExportChannel_SendMsg2Router(struct Chan *chan, const char *text) __asm__("FUN_080e3b30");
int SttsJob_Send(struct SttsJob *job, void *msg) __asm__("FUN_080dc0ac");
int SttsJob_SetOutput(struct SttsJob *handle, void *output) __asm__("FUN_080dc180");
int SttsJob_Start(struct SttsJob *handle, void *output, void *callback, void *arg) __asm__("FUN_080dc018");
char *Text_LoadFile(const char *path) __asm__("FUN_080dcef0");
int ExportConfig_GetString(void *mgr, const char *section, const char *key, char **out) __asm__("FUN_080e408c");
int SttsOutput_Close(struct SttsOutput *out) __asm__("FUN_080db444");
int ExportChannel_DeInit(struct ChanRef **ref) __asm__("FUN_080e482c");
unsigned int Text_ToAnsi(unsigned int c) __asm__("FUN_080dcfa8");
int ShiftStream_Process(struct ShiftStream *stream) __asm__("FUN_080db258");
int STTS_FreeEngine(struct SttsEngine *engine) __asm__("FUN_080dd5cc");
int SttsConfig_GetSynthesizer(struct SttsConfig *config, struct DynString *name, int *type) __asm__("FUN_080dff60");
int ExportChannel_RegisterLocal(struct Chan *chan) __asm__("FUN_080e4250");
int SttsJob_Abort(struct SttsJob *job) __asm__("FUN_080dc240");
int STTS_SynthesizeFile(const char *path, void *config, void *handle, struct Stts *stts, void *callback, int unused, void *arg)
    __asm__("FUN_080df200");
int STTS_CreateEngine(const char *name, int type, struct SttsEngine **out) __asm__("FUN_080dd6ac");
int STTS_ReadInt(const char *name, int *value, const char **pos) __asm__("FUN_080dd988");
int STTS_StartOutput(struct Stts *stts) __asm__("FUN_080e16ec");
int ExportConfig_Expand(struct Chan *chan, const char *section, const char *key, char **out) __asm__("FUN_080e3f5c");
int STTS_SynthToFile(const char *text, const char *file, void *handle, struct Stts *stts, void *callback, void *arg)
    __asm__("FUN_080df348");
int STTS_Reset(struct SttsEngine *engine, struct Stts *stts) __asm__("FUN_080dd2a4");
int ExportChannel_Connect(struct Chan *chan, unsigned int retries, int delay) __asm__("FUN_080e4348");

