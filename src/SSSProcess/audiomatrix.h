struct AmxStatHdr;
struct AmxInChan;
struct AmxOutChan;
struct AmxExOutChan;

struct AmxModeSwitchCb {
    void *fn;
    void *arg;
};

struct AmxMatrix {
    void *mutex;
    void *thread;
    int state;
    int f12[2];
    void *queue;
    struct AmxInChan *inputs;
    struct AmxOutChan *outputs;
    struct AmxExOutChan *exoutputs;
    struct AmxStatHdr *stathdrs;
    int f40[4];
    unsigned int f56;
};

struct AmxInChan {
    void *vtbl[14];
    struct AmxMatrix *matrix;
    char *name;
    void *queue;
    int f68;
    unsigned int mode;
    int f76;
    int f80;
    void *f84;
    void *f88;
    int f92;
    struct AmxStatHdr *stathdr;
    int f100;
    struct AmxModeSwitchCb cb[2];
    struct AmxInChan *next;
};

struct AmxOutChan {
    void *vtbl[14];
    struct AmxMatrix *matrix;
    char *name;
    void *queue;
    int f68;
    int f72;
    int f76;
    struct AmxModeSwitchCb cb[2];
    struct AmxOutChan *next;
};

struct AmxExOutChan {
    int f0[4];
    struct AmxMatrix *matrix;
    char *name;
    unsigned int mode;
    int f28[2];
    int f36;
    int f40;
    int f44;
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

struct AmxMsg {
    int f0[4];
    int state;
    unsigned int len;
    int f24[2];
    struct AmxStatHdr *stathdr;
};

extern const char str_amx_file[] __asm__("s_08171f54");

void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
int StarRec_PAL_strcmp(const char *a, const char *b);
int MsgQueue_SendMsg(void *q, void *msg, int type);
