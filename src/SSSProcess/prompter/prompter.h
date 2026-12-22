typedef struct {
    char *str;
    unsigned int len;
} dynstring_t;

struct DecoderName {
    const char *name;
    int f4;
    int f8;
};

struct PrompterParams {
    const char *svcName;
    int f4;
    const char *f8;
    const char *recorderName;
    int f16;
    struct DecoderName *decoders;
};

struct GCFFv {
    struct GCFFv *next;
    char *name;
    int f8[2];
    int type;
    char *value;
};

struct PromptMarker {
    struct GCFStruct *gcf;
    int numPackets;
};

struct PromptChannel {
    int (*setModeSwitchCb)(struct PromptChannel *channel, int a, int b, int c, int remove);
    void *f4;
    int (*getBuffer)(struct PromptChannel *channel, int kind, void *cb, void *cbData, void **buf, unsigned int size);
    int (*releaseBuffer)(struct PromptChannel *channel, void *buf);
    void *f16;
    int (*sendBuffer)(struct PromptChannel *channel, void *buf, unsigned int len, int timeout);
};

struct PrompterMsg {
    unsigned int id;
    int data[8];
};

struct PromptText {
    int id;
    const char *text;
};

enum PromptDataState { PROMPT_DATA_EMPTY, PROMPT_DATA_RESERVED, PROMPT_DATA_PREPARED };

struct PromptHandle {
    enum PromptDataState f0;
    void *f4;
    unsigned int f8;
};

struct PromptDomain {
    char *name;
    char *mode;
    unsigned int count;
    struct PromptHandle *handles;
};

struct PromptInst {
    void *cdispatcher;
    void *thread;
    void *queue;
    struct PrompterParams *params;
    int f16;
    void *markers;
    void *domains;
    void *aoWindowSema;
    void *fragmentSema;
    void *rsetSema;
    void *wait4ModeSwitch;
    void *runningMutex;
    void *userlevelMutex;
    void *shutdownMutex;
    void *markerDelayMutex;
    void *amxModeMutex;
    void *veRules;
    void *recorder;
    void *f72;
    struct PromptChannel *channel;
    struct GCFStruct *gcf;
    struct GCFStruct *waitRespGcf;
    struct GCFStruct *abortRespGcf;
    struct GCFStruct *f92;
    struct GCFFv *otdConfig;
    void *f100;
    void *job;
    void *ttsDecoder;
    const char *name;
    int f116;
    const char *runningDomain;
    int f124;
    struct PromptText *texts128;
    struct PromptText *texts132;
    struct PromptText *texts;
    const char **prompts;
    const char **prompts144;
    const char **prompts148;
    const char **prompts152;
    dynstring_t *f156;
    dynstring_t *f160;
    dynstring_t *subdir;
    void *f168;
    void *f172;
    int f176;
    int f180;
    unsigned int f184;
    unsigned int f188;
    int f192;
    unsigned int f196;
    int modeSwitchCbSet;
    int f204;
    int userlevel;
    int msgCount;
    int f216[4];
    int otdLoaded;
    int running;
    int paused;
    int aborted;
    int shutdownRunning;
    int f252;
    int f256;
    int f260;
    int waitPending;
    int setPending;
    int resetPending;
    int setWaiting;
    int resetWaiting;
    int setFailed;
    int resetFailed;
    int f292;
    int domainPromptRunning;
};

struct PromptComp {
    void *cdispatcher;
    void *f4;
    int f8;
    void *f12;
    void *systemcalls;
    void *decoders;
    void *instances;
    void *f28;
    void *f32;
    void *f36;
    int aoWindows;
    int f44;
    struct PrompterParams *params;
};

enum GcfType { GCF_NONE, GCF_REQ, GCF_RESP };

struct GCFStruct {
    enum GcfType type;
    int f4;
    unsigned int id;
    const char **src;
    const char **dst;
    char *name;
};

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendInfo2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, struct GCFStruct *gcf);
int GCFStruct_Init(struct GCFStruct **gcf);
int GCFStruct_AddGCFAddr(const char ***addr, const char *name);
int GCFStruct_GetIdentifier(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_AppendStringFV(struct GCFStruct *gcf, const char *key, const char *value);
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *key, const char *value);
int GCFStruct_InitFV(void **fv, const char *key);
int GCFStruct_setFVValueIdentifier(void *fv, const char *value);
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *fv);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int MsgQueue_Init(void **q, int size);
int MsgQueue_DeInit(void **q);
int MsgQueue_SendMsg(void *q, void *msg, int timeout);
int MsgQueue_ReceiveMsg(void *q, void *msg);
int StarRec_PAL_MutexInit(void **m);
int StarRec_PAL_MutexDeInit(void **m);
int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
int StarRec_PAL_SemaInit(void **s, int count);
int StarRec_PAL_SemaDeInit(void **s);
int StarRec_PAL_SemaSignal(void *s);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *arg), void *arg);
int StarRec_PAL_ThreadWait(void *thread, void **result);
int StarRec_PAL_ThreadDeInit(void **thread);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
char *StarRec_PAL_strcpy(char *d, const char *s);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
char *StarRec_PAL_strcat(char *d, const char *s);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int StarRec_DynArray_Init(void **a, int n);
int StarRec_DynArray_DeInit(void **a);
int StarRec_DynArray_GetSize(void *a, unsigned int *n);
int StarRec_DynArray_Get(void *a, unsigned int i, void *item);
int StarRec_LL_isEmpty(void *l, int *empty);
int StarRec_LL_getFirst(void *l, void *item);
int StarRec_LL_getNext(void *l, void *item);
int StarRec_LL_deInit(void **l);
int dynstring_init(dynstring_t **ds);
int dynstring_deInit(dynstring_t **ds);
int dynstring_reset(dynstring_t *ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...);
