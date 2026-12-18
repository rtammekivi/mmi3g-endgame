struct SAIPDevCBData {
    int type;
    const char *id;
    int flags;
    int frameSize;
    int bufferSize;
    unsigned int channelCnt;
    int sampleRate;
    int sampleSize;
    int captureMode;
    void *f36;
    void *f40;
    void *trace;
    int f48;
    void *srcList;
    short *demuxBuf;
    int f60;
    int f64;
    void *paco;
    int f72;
    int instId;
};

int SAIP_TraceError(void *trace, int level, int instId, const char *msg) __asm__("FUN_08097d58");

struct SaopCb {
    void *owner;
    void (*fn)();
    void *arg;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);

struct SAIPDevData {
    struct SAIPDevCBData *cb;
    void *chan;
    struct SAIPDevData *next;
};

struct SAIPDevDataList {
    struct SAIPDevData *head;
    struct SAIPDevData *tail;
    unsigned int count;
    const char *name;
};

typedef struct {
    char *str;
} dynstring_t;

int dynstring_init(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_deInit(dynstring_t **ds);
void *internStarRec_PAL_malloc(unsigned int size);
void *StarRec_PAL_memset(void *d, int c, unsigned int n);
int StarRec_PAL_strcmp(const char *a, const char *b);

int SAIPDevCBData_GetDevType(struct SAIPDevCBData *d, int *v) __asm__("FUN_080f8fa6");
int SAIPDevCBData_GetDevId(struct SAIPDevCBData *d, const char **v) __asm__("FUN_080f8fc2");
int SAIPDevCBData_Trace(struct SAIPDevCBData *d, const char *msg) __asm__("FUN_080f9248");
int SAIPDevCBData_GetPaCo(struct SAIPDevCBData *d, void **v) __asm__("FUN_080f92da");
int SAIPDevCBData_InitPaCo(struct SAIPDevCBData *d) __asm__("FUN_080f90d0");
int SAIPDevCBData_OpenPAL(struct SAIPDevCBData *d, void *cb, void **out) __asm__("FUN_080f9120");
int SAIPDevCBData_AddAmxChannel(struct SAIPDevCBData *d, void *cb, void **out, void *amx) __asm__("FUN_080f91d8");
