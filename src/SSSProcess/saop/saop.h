#ifndef SAOP_H
#define SAOP_H

#include "../saip.h"

struct GCFStruct;
struct SaopDevice;

struct SaopMessage {
    struct GCFStruct *gcf;
    char f4[20];
    void *values;
};

struct SaopAmxChannel {
    int (*stateChanged)(struct SaopAmxChannel *ch, int a, int b, int c, int d);
    char f4[8];
    int (*releaseMsg)(struct SaopAmxChannel *ch, void *msg);
    void *f16;
    int (*receiveMsg)(struct SaopAmxChannel *ch, unsigned int *type, void **msg, unsigned int *size);
    int (*getMsg)(struct SaopAmxChannel *ch, int type, void **msg, int arg);
    int (*sendMsg)(struct SaopAmxChannel *ch, void *msg, int prio);
};

struct SaopSampleSource {
    void *data;
    char f4[8];
    int (*release)();
};

struct SaopFormat {
    int encoding;
    unsigned int channels;
    int layout;
    unsigned int sampleRate;
    unsigned int outRate;
    unsigned int frames;
};

struct SaopChunk {
    struct SaopDevice *dev;
    unsigned int channels;
    unsigned int frames;
    short *samples;
    unsigned int *sizes;
    unsigned int *marks;
    int state;
};

struct SaopChunkMsg {
    unsigned int type;
    struct SaopChunk *chunk;
};

struct SaopChunkQueue {
    int running;
    unsigned int index;
    unsigned int count;
    struct SaopChunk **chunks;
    struct SaopChunkMsg *msgs;
    void *queue;
    void *thread;
};

enum SaopDeviceType {
    SAOP_DEVICE_TYPE_0,
    SAOP_DEVICE_TYPE_1,
    SAOP_DEVICE_TYPE_INVALID
};

struct SaopDevice {
    void *mutex;
    void *sema;
    struct SaopDbgInfo *dbg;
    void *audioOut;
    const char **name;
    struct SaopFormat *format;
    enum SaopDeviceType type;
    int latency;
    int f32;
    int f36;
    int f40;
    int f44;
    unsigned int channels;
    int *ids;
    struct SaopCb **dataCbs;
    struct SaopCb *endCb;
    struct SaopChunkQueue q;
};

struct SaopAudioOutConfig {
    int mode;
    int channels;
    int sampleRate;
    int frames;
    int encoding;
    int bufferSize;
    const char *name;
    int blocking;
};

struct SaopDbgInfo {
    int (*trace)(const char *module, unsigned int size, const char *key, int channel, const char *type, const char *name,
                 const void *data);
    int instId;
    unsigned int modules;
    unsigned int channels;
    int *f16;
    int **channelOn;
    int *dataOn;
};

struct SaopChain {
    void *mutex;
    void *cdispatcher;
    struct SaopDbgInfo *dbg;
    dynstring_t *name;
    int f16;
    int f20;
    struct SaopFormat *format;
    int started;
    int f32;
    unsigned int channels;
    void *paco;
    void *cc;
    void **inputs;
    void **outputs;
    unsigned int deviceCnt;
    struct SaopDevice **devices;
    int endPending;
};

struct SaopConfigData {
    int f0;
    unsigned int nameCnt;
    char *f8;
    char **names;
    unsigned int valueCnt;
    char *f20;
    char **values;
    char *f28;
};

struct SaopConfig {
    int instId;
    dynstring_t *section;
    void *mgr;
    struct SaopConfigData *data;
    struct SaopConfigData *next;
};

struct SaopCore {
    void *mutex;
    void *cdispatcher;
    void *dbg;
    void *matrix;
    int instId;
    char *idleName;
    void *configMgr;
    struct SaopConfig *config;
    int prepared;
    struct SaopChain *current;
    struct SaopChain *next;
};

struct SaopModule {
    const char *name;
    const char *amxName;
    void *modes;
    void *trace;
};

struct SaopSvcComp {
    void *resetSema;
    void *cdispatcher;
    struct SaopModule *module;
    struct SaopDbgInfo *dbg;
    int instId;
    dynstring_t *name;
    dynstring_t *id;
    void *thread;
    struct SaopCore *core;
    void *matrix;
    struct SaopAmxChannel *channel;
    int queueLength;
};

int CDispatcher_SendInfo2Router(void *cdispatcher, const char *msg);
int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
int CDispatcher_SendGCFStruct2Router(void *cdispatcher, struct GCFStruct *gcf);
int CDispatcher_GetInstId(void *cdispatcher, int *instId);
int CDispatcher_GetSvcCompHandle(void *cdispatcher, const char *name, void **handle);
int CDispatcher_AddCallMsgListener(void *cdispatcher, const char *svc, const char *name, const char *params, const char *resp, void *fn, void *arg);
int CDispatcher_AddCtrlMsgListener(void *cdispatcher, const char *svc, int type, void *fn, void *arg);
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *name, const char *value);
int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *fv);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);

int ConfigMgr_GetNumValueElems(void *mgr, const char *section, const char *key, unsigned int *count);
int ConfigMgr_GetValueIntegerElemDef(void *mgr, const char *section, const char *key, int elem, int min, int max, int def, int *value);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *arg), void *arg);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_SemaWait(void *sema);
int StarRec_PAL_SemaSignal(void *sema);
int StarRec_PAL_ThreadWait(void *thread, int *result);
int StarRec_PAL_ThreadDeInit(void **thread);
void StarRec_PAL_msleep(int ms);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int StarRec_PAL_AudioOut_Open_Device(void **out, struct SaopAudioOutConfig *config);
int StarRec_PAL_AudioOut_Abort(void *out);
int StarRec_PAL_AudioOut_Close(void **out);
int MsgQueue_SendMsg(void *queue, void *msg, int prio);
int MsgQueue_ReceiveMsg(void *queue, void *msg);
int MsgQueue_GetStatus(void *queue, int *status);
int PaCo_Reset(void *paco, int arg);
int PaCo_ReleaseSamplesForChannel(void *paco, int channel, int count, int flags);
int StarRec_CC_FinalErrorString(void *cc, const char **msg);
int StarRec_CC_Reset(void *cc);
int ConfigMgr_GetValueStringDef(void *mgr, const char *section, const char *key, const char *def, const char **value, unsigned int *len);
int ConfigMgr_GetValueString(void *mgr, const char *section, const char *key, const char **value, unsigned int *len);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
int AmxSvcComp_AddOutputChannel(void *comp, const char *name, int depth, struct SaopAmxChannel **channel) __asm__("FUN_0806fa5c");
int AmxSvcComp_RemoveOutputChannel(void *comp, void *channel) __asm__("FUN_0806fad0");

int SaopDataCb_Create(struct SaopCb **out, void *owner) __asm__("FUN_080f7a14");
int SaopDataCb_Set(struct SaopCb *c, void *fn, void *arg) __asm__("FUN_080f7a9c");
int SaopDataCb_Call(struct SaopCb *c, void *data) __asm__("FUN_080f7ac2");
int SaopEndCb_Set(struct SaopCb *c, void *fn, void *arg) __asm__("FUN_080f7b8c");
int SaopEndCb_Call(struct SaopCb *c) __asm__("FUN_080f7bb2");

void Saop_PreModeSwitchCallBack(struct SaopSvcComp *comp, const char *mode) __asm__("FUN_0808e138");
int SaopSvcComp_SendIdentFVResp(struct SaopSvcComp *comp, struct GCFStruct *msg, const char *name, const char *value) __asm__("FUN_0808e19c");
int SaopSvcComp_AppendVersionInfo(struct SaopSvcComp *comp, struct GCFStruct *resp, const char *name, const char *id, const char *value) __asm__("FUN_0808e258");
int Saop_DbgInf_Handler(void *data, struct SaopMessage *msg) __asm__("FUN_0808e380");
int Saop_GetVersion_Handler(void *data, struct GCFStruct *msg) __asm__("FUN_0808e3fc");
int Saop_Reset_Handler(void *data, void *msg) __asm__("FUN_0808e518");
int SaopSvcComp_Destroy(struct SaopSvcComp **pcomp) __asm__("FUN_0808e5ac");

int Saop_SvcComp_Init(struct SaopSvcComp **out, void *cdispatcher, void *configMgr, struct SaopModule *module) __asm__("FUN_0808e6a8");
void *SaopWorkerThread(void *arg) __asm__("FUN_0808ea34");
int Saop_ReleaseAmxBufferCallBack(void *buffer, struct SaopSampleSource *source) __asm__("FUN_0808eec4");
int Saop_ReleaseSamplesCallBack(void *buffer, void *channel, void *paco) __asm__("FUN_0808eeec");

int SaopFieldCount(const char *str, int len, unsigned int *count) __asm__("FUN_0808ef1c");
int SaopFieldGet(const char *str, unsigned int len, int index, const char **field, unsigned int *fieldLen) __asm__("FUN_0808ef60");

int SaopChain_CallEndCbs(struct SaopChain *chain) __asm__("FUN_0808f7b0");
int SaopChain_Abort(struct SaopChain *chain) __asm__("FUN_0808f858");
int SaopChain_ParseFormat(struct SaopChain *chain, const char *str, int *type, unsigned int *count, int *layout, unsigned int *frames, unsigned int *rate, unsigned int *size, int *mode, unsigned int *buffers, unsigned int *latency) __asm__("FUN_0808f00c");
int SaopChain_ParseDevice(struct SaopChain *chain, const char *str, int *type, char **name, unsigned int *channels, unsigned int *frames, unsigned int *latency, void **output) __asm__("FUN_0808f29c");
int SaopChain_Free(struct SaopChain **chain) __asm__("FUN_0808f924");
int SaopChain_Create(struct SaopChain **out, void *cdispatcher, void *dbg, void *matrix, struct SaopAmxChannel *channel, const char *section, struct SaopConfigData *data) __asm__("FUN_0808fa64");
int SaopChain_GetName(struct SaopChain *chain, const char **name) __asm__("FUN_08090854");
int SaopChain_ProcessPackage(struct SaopChain *chain, unsigned int type, char *data, unsigned int size) __asm__("FUN_0809096c");
void SaopChain_OutputCallBack(struct SaopDevice *dev, struct SaopChain *chain) __asm__("FUN_0808f500");
int SaopChain_Stop(struct SaopChain *chain) __asm__("FUN_080907e8");
int SaopChain_Switch(struct SaopChain *from, struct SaopChain *to) __asm__("FUN_080908bc");

int SaopCore_GetIdleName(void *configMgr, char **name) __asm__("FUN_08090ca8");
int SaopCore_Destroy(struct SaopCore **core) __asm__("FUN_08090d2c");
int SaopCore_Create(struct SaopCore **out, void *configMgr, void *cdispatcher, void *dbg, void *matrix, int instId) __asm__("FUN_08090dec");
int SaopCore_PrepareModeSwitch(struct SaopCore *core, const char *mode, struct SaopAmxChannel *channel) __asm__("FUN_08090ecc");
int SaopCore_ModeSwitch(struct SaopCore *core) __asm__("FUN_08091028");
int SaopCore_GetActiveCore(struct SaopCore *core, struct SaopChain **chain) __asm__("FUN_080910b0");
int SaopCore_Shutdown(struct SaopCore *core) __asm__("FUN_08091110");

int SaopConfig_FreeData(struct SaopConfig *config) __asm__("FUN_08091194");
int SaopConfig_Load(struct SaopConfig *config, const char *mode, const char *section, struct SaopConfigData **data) __asm__("FUN_08091540");
int SaopConfig_FieldGet(const char *str, unsigned int len, int index, const char **field, unsigned int *fieldLen) __asm__("FUN_08091294");
int SaopConfig_GetString(struct SaopConfig *config, const char *section, const char *key, char **value) __asm__("FUN_08091340");
int SaopConfig_Destroy(struct SaopConfig **config) __asm__("FUN_080913e4");
int SaopConfig_Create(struct SaopConfig **out, void *mgr, int instId) __asm__("FUN_08091468");

int SaopDbgInfo_Destroy(struct SaopDbgInfo **dbg) __asm__("FUN_08091990");
int SaopDbgInfo_Create(struct SaopDbgInfo **out, void *trace, int instId) __asm__("FUN_08091a38");
int SaopDbgInfo_SetValues(struct SaopDbgInfo *dbg, void *values) __asm__("FUN_08091b1c");
int SaopDbgInfo_Trace(struct SaopDbgInfo *dbg, int module, const char *name, unsigned int channel, int size, const void *data) __asm__("FUN_08091d44");

int SaopFormat_Set(struct SaopFormat *f, int encoding, unsigned int channels, int layout, unsigned int sampleRate, unsigned int outRate, unsigned int frames) __asm__("FUN_08091ec0");
int SaopFormat_Destroy(struct SaopFormat **format) __asm__("FUN_08091e88");
int SaopFormat_Get(struct SaopFormat *f, int *encoding, unsigned int *channels, int *layout, unsigned int *sampleRate, unsigned int *outRate, unsigned int *frames) __asm__("FUN_08091f60");

int SaopChunk_PlayedCallBack(struct SaopChunk *chunk, void *buffer) __asm__("FUN_08091fb4");
int SaopDevice_Free(struct SaopDevice **dev) __asm__("FUN_08091fdc");
int SaopDevice_Create(struct SaopDevice **out, struct SaopDbgInfo *dbg, int encoding, const char *name, unsigned int channels, int layout, unsigned int sampleRate, unsigned int outRate, unsigned int frames, int type, unsigned int latency, unsigned int fade) __asm__("FUN_08092200");
int SaopDevice_GetName(struct SaopDevice *dev, int arg, const char **name) __asm__("FUN_08092510");
int SaopDevice_GetFormat(struct SaopDevice *dev, int *encoding, unsigned int *channels, int *layout, unsigned int *sampleRate, unsigned int *outRate, unsigned int *frames, int *latency) __asm__("FUN_08092584");
int SaopDevice_SetChannelId(struct SaopDevice *dev, int id, unsigned int channel) __asm__("FUN_080925cc");
int SaopDevice_SetDataCb(struct SaopDevice *dev, int id, void *fn, void *arg) __asm__("FUN_08092658");
int SaopDevice_SetEndCb(struct SaopDevice *dev, void *fn, void *arg) __asm__("FUN_0809271c");
int SaopDevice_Open(struct SaopDevice *dev) __asm__("FUN_0809275c");
int SaopDevice_Close(struct SaopDevice *dev) __asm__("FUN_0809283c");
int SaopDevice_Start(struct SaopDevice *dev) __asm__("FUN_080928e0");
int SaopDevice_GetBuffers(struct SaopDevice *dev, short **samples, unsigned int **sizes, unsigned int **marks) __asm__("FUN_08092970");
int SaopDevice_WriteChunk(struct SaopDevice *dev) __asm__("FUN_08092a30");
int SaopDevice_SendChunk(struct SaopDevice *dev) __asm__("FUN_08092cf0");
int SaopDevice_Abort(struct SaopDevice *dev) __asm__("FUN_08092db4");
int SaopDevice_CallDataCbs(struct SaopDevice *dev, unsigned int *marks) __asm__("FUN_08092e48");
int SaopDevice_CallEndCb(struct SaopDevice *dev) __asm__("FUN_08092ebc");
void *SaopDevice_ThreadMain(void *arg) __asm__("FUN_08092f20");

int SaopChunk_Destroy(struct SaopChunk **chunk) __asm__("FUN_08093014");
int SaopChunk_Create(struct SaopChunk **out, struct SaopDevice *dev, unsigned int channels, unsigned int frames) __asm__("FUN_08093080");
int SaopChunk_Lock(struct SaopChunk *chunk, short **samples, unsigned int **sizes, unsigned int **marks) __asm__("FUN_08093144");
int SaopChunk_Clear(struct SaopChunk *chunk) __asm__("FUN_080931b4");
int SaopChunk_Queue(struct SaopChunk *chunk, short **samples, unsigned int **sizes) __asm__("FUN_08093214");
int SaopChunk_Done(struct SaopChunk *chunk) __asm__("FUN_08093274");

#endif
