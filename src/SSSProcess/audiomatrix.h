struct AmxStatHdr;
struct AmxMode;
struct AmxInChan;
struct AmxOutChan;
struct AmxExOutChan;

struct AmxModeNode {
    char *in;
    char *out;
    struct AmxModeNode *next;
};

struct AmxMode {
    char *name;
    struct AmxModeNode *nodes;
    int count;
    int f12;
    int f16[3];
    struct AmxMode *next;
};

typedef void (*AmxModeSwitchFn)(void *arg, const char *mode);

struct AmxModeSwitchCb {
    AmxModeSwitchFn fn;
    void *arg;
};

struct AmxLink {
    void *out;
    struct AmxLink *next;
};

typedef int (*AmxInFn)(struct AmxInChan *c, void *arg, int a, int b);

struct AmxMatrix {
    void *mutex;
    void *thread;
    int state;
    int f12;
    void *memmgr;
    void *queue;
    struct AmxInChan *inputs;
    struct AmxOutChan *outputs;
    struct AmxExOutChan *exoutputs;
    struct AmxStatHdr *stathdrs;
    struct AmxMode *modes;
    void *sema44;
    void *sema48;
    void *sema;
    unsigned int traceperiod;
};

struct AmxInChan {
    void *vtbl[14];
    struct AmxMatrix *matrix;
    char *name;
    struct AmxLink *links;
    struct AmxLink *exlinks;
    unsigned int mode;
    unsigned int trace;
    unsigned int tracecnt;
    AmxInFn fn;
    void *arg;
    unsigned int prefix;
    struct AmxStatHdr *stathdr;
    int cbpending;
    struct AmxModeSwitchCb cb[2];
    struct AmxInChan *next;
};

struct AmxOutChan {
    void *vtbl[14];
    struct AmxMatrix *matrix;
    char *name;
    void *queue;
    unsigned int trace;
    unsigned int tracecnt;
    int cbpending;
    struct AmxModeSwitchCb cb[2];
    struct AmxOutChan *next;
};

struct AmxExOutChan {
    int f0[4];
    struct AmxMatrix *matrix;
    char *name;
    unsigned int mode;
    int f28[2];
    unsigned int trace;
    unsigned int tracecnt;
    int cbpending;
    struct AmxModeSwitchCb cb[2];
    struct AmxExOutChan *next;
};

struct AmxStatHdr {
    int mux;
    unsigned short rate;
    unsigned short channels;
    unsigned int framesize;
    int refs;
    struct AmxStatHdr *next;
};

typedef void (*AmxReleaseFn)(void *arg);

struct AmxMsg {
    struct AmxInChan *owner;
    unsigned int release;
    unsigned int arg;
    int type;
    int state;
    unsigned int len;
    unsigned int prefix;
    int f28;
    struct AmxStatHdr *stathdr;
};

extern const char str_amx_file[] __asm__("s_08171f54");
extern const char str_CH[] __asm__("d_08172720");
extern const char str_AMX[] __asm__("s_08172724");

typedef void (*AmxTraceFn)(const char *mod, unsigned int a, const char *tag, unsigned int n, const char *what,
                           const char *name, const void *data);

void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
int StarRec_PAL_strcmp(const char *a, const char *b);
int MsgQueue_SendMsg(void *q, void *msg, int type);
int MsgQueue_TrySendMsg(void *q, void *msg, int type);
int MsgQueue_ReceiveMsg(void *q, char **msg);

struct MsgQueueStatus {
    int count;
    int f4;
    int f8;
};

int MsgQueue_GetStatus(void *q, struct MsgQueueStatus *st);
void *memset(void *p, int c, unsigned int n);
