typedef struct {
    char *str;
} dynstring_t;

struct PrompterParams {
    const char *svcName;
};

struct PrompterMsg {
    unsigned int id;
    int data[8];
};

struct PromptText {
    int id;
    const char *text;
};

struct PromptHandle {
    void *f0;
    void *f4;
    int f8;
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
    int f16[2];
    void *domains;
    void *aoWindowSema;
    void *fragmentSema;
    int f36;
    void *wait4ModeSwitch;
    void *runningMutex;
    int f48;
    void *shutdownMutex;
    int f56;
    void *amxModeMutex;
    int f64[2];
    void *f72;
    int f76[6];
    void *f100;
    int f104[2];
    const char *name;
    int f116;
    const char *runningDomain;
    int f124[3];
    struct PromptText *texts;
    const char **prompts;
    int f144[5];
    dynstring_t *subdir;
    int f168[3];
    void *f180;
    void *f184;
    void *f188;
    int f192[5];
    int msgCount;
    int f216[13];
    int setPending;
    int resetPending;
    int setWaiting;
    int resetWaiting;
    int setFailed;
    int resetFailed;
    int f292[2];
};

struct PromptComp {
    void *cdispatcher;
    void *f4;
    int f8;
    void *f12;
    int f16[2];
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
int MsgQueue_SendMsg(void *q, void *msg, int timeout);
int MsgQueue_ReceiveMsg(void *q, void *msg);
int StarRec_PAL_MutexInit(void **m);
int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
int StarRec_PAL_SemaInit(void **s, int count);
int StarRec_PAL_SemaSignal(void *s);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *arg), void *arg);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
char *StarRec_PAL_strcpy(char *d, const char *s);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
char *StarRec_PAL_strcat(char *d, const char *s);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int StarRec_DynArray_Init(void **a, int n);
int StarRec_DynArray_GetSize(void *a, unsigned int *n);
int StarRec_DynArray_Get(void *a, unsigned int i, void *item);
int StarRec_LL_isEmpty(void *l, int *empty);
int StarRec_LL_getFirst(void *l, void *item);
int StarRec_LL_getNext(void *l, void *item);
int dynstring_init(dynstring_t **ds);
int dynstring_deInit(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...);
