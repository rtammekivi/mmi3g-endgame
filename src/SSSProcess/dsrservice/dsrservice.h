typedef unsigned short u16;

struct DynString {
    char *text;
    int f4;
    int size;
};

struct DsrMessage {
    int type;
    int f4[2];
    struct DynString *id;
    struct DynString *name;
};

struct AudioStream {
    int f0[3];
    int (*release)(struct AudioStream *stream, void *msg);
    int (*wait)(struct AudioStream *stream, int *type, void **msg, int *more);
    int (*poll)(struct AudioStream *stream, int *type, void **msg, int *more);
    int (*alloc)(struct AudioStream *stream, int type, void **msg, int size);
    int (*put)(struct AudioStream *stream, void *msg, int timeout);
    int (*control)(struct AudioStream *stream, int command, int arg);
};

struct DsrFrame {
    u16 type;
    u16 f2;
    void *data;
};

struct FrameParams {
    short type;
    short f2;
    int f4[2];
    int size;
    int rate;
};

struct FrameBuffer {
    int f0[4];
    int size;
    int rate;
    int f24[3];
    short f36;
    short type;
    int f40[38];
    void *owner;
};

struct DsrResponse {
    int f0[6];
    void *values;
};

struct DsrComponent {
    const char *name;
    const char *amxName;
    int f8[2];
    const char **channels;
    int f20[2];
    int monitorWrite;
};

struct DsrGrammar {
    const char *name;
    int id;
    int loaded;
    int f12;
};

struct SSDsr {
    void *router;
    int f4;
    int f8;
    int handle;
    int f16[4];
    int eventValue;
    short f36;
    u16 event;
    short f40;
    u16 paramSize;
    int started;
    int resultState;
    struct AudioStream *audio;
    int f56[2];
    void *sema;
    void *resetSema;
    void *lock;
    void *audioLock;
    void *eventLock;
    void *fileLock;
    void *respLock;
    void *sdtLock;
    int f96;
    void *resetLock;
    void *timerLock;
    void *response;
    struct DynString *errorMsg;
    struct DynString *id;
    void *file;
    void *paramFile;
    int f128[5];
    void *vqv;
    void *recording;
    void *timer;
    int timerStarted;
    int f164;
    struct WaveHeader *waveHeader;
    int detected;
    int confirmed;
    int closed;
    int busy;
    int training;
    int f192;
    int audioState;
    int f200[2];
    int monitorWrite;
    struct DsrComponent *params;
    struct DsrGrammar *grammars;
    void *pdb;
};

void internStarRec_PAL_free(void *p);
int StarRec_PAL_SemaSignal(void *sema);
int GCFStruct_GetNextFV4Name(void *values, const char *name, void **fv);
int GCFStruct_SetFV_Value(void *fv, int type, const char *value);
void *internStarRec_PAL_malloc(unsigned int size);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n);
int StarRec_PAL_TimerStart(void *timer, int ms, void *call, void *arg, int *id);
int StarRec_PAL_TimerStop(void *timer, int id);
int ConfigMgr_GetValueString(void *mgr, const char *section, const char *key, const char **value,
    unsigned int *size);
int DsrF_RegisterCallbackEx(int handle, int type, void *call, void *arg) __asm__("FUN_080b026c");
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
int dynstring_init(struct DynString **s);
int dynstring_deInit(struct DynString **s);
int dynstring_reset(struct DynString *s);
int dynstring_append(struct DynString *s, const char *fmt, ...);
int CDispatcher_SendInfo2Router(void *router, const char *text);
int CDispatcher_SendError2Router(void *router, const char *text);
int CDispatcher_SendMsg2Router(void *router, const char *text);
int CDispatcher_SendGCFStruct2Router(void *router, void *msg);
int GCFStruct_CreateRespHeader(struct DsrMessage *msg, void **response);
int GCFStruct_AppendStringFV(void *msg, const char *name, const char *value);
int GCFStruct_FreeGCFStruct(void *msg);
int SSDsr_SetErrorMsg(struct SSDsr *dsr, const char *prefix, const char *msg) __asm__("FUN_080e6480");
int SSDsr_WriteFrame(void *vqv, int type, void *data) __asm__("FUN_080f2750");
int SSDsr_HandleTimeout(struct SSDsr *dsr) __asm__("FUN_080e963c");
int SSDsr_SendEvent2Router(struct SSDsr *dsr, const char *name) __asm__("FUN_080e8954");
int SSDsr_SendClosed(struct SSDsr *dsr) __asm__("FUN_080e8a28");
int SSDsr_SendDetected(struct SSDsr *dsr) __asm__("FUN_080e8b68");
int SSDsr_SendConfirmed(struct SSDsr *dsr) __asm__("FUN_080e8ab4");
int SSDsr_SetId(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080e650c");
int FrameBuffer_SetParams(struct FrameBuffer *buffer, void *owner, struct FrameParams *params)
    __asm__("FUN_080e6580");
void SSDsr_FreeList(void ***list) __asm__("FUN_080e6804");
int SSDsr_StopAudio(struct SSDsr *dsr) __asm__("FUN_080e699c");
int SSDsr_CallWhenIdle(struct SSDsr *dsr, int (*call)(struct SSDsr *dsr), struct SSDsr *arg) __asm__("FUN_080e6790");
void SSDsr_RecogCallback(int handle, int type, struct DsrFrame *frame, struct SSDsr *dsr) __asm__("FUN_080e95bc");
int SSDsr_ResultTimeout(void *timer, struct SSDsr *dsr) __asm__("FUN_080ea668");
int SSDsr_IsRecogResultActive(struct SSDsr *dsr, int *active) __asm__("FUN_080e8898");
int DSR_GetErrorMsg(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ec914");
int SSDsr_RegisterDSRCallbackEventChange(struct SSDsr *dsr, void *call, void *arg) __asm__("FUN_080e65b4");
int SSDSR_GetConfigMMAPDirectory(struct SSDsr *dsr, void *mgr, const char *key, char **out) __asm__("FUN_080e6a1c");
int SSDsr_SetTimer(struct SSDsr *dsr, void *call, void *arg) __asm__("FUN_080e6698");
int DSR_GetRecogResult(struct SSDsr *dsr) __asm__("FUN_080ea25c");
int SetErrorIdentInRespGCFStruct(struct SSDsr *dsr, const char *value) __asm__("FUN_080f1594");

#define DSR_ERROR 3
