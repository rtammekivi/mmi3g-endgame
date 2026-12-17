struct AmxInChan;
struct AmxOutChan;
struct AmxNode;

struct AmxMatrix {
    void *mutex;
    void *thread;
    int state;
    int f12[2];
    void *queue;
    struct AmxInChan *inputs;
    struct AmxOutChan *outputs;
    struct AmxNode *nodes;
    int f36[5];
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
    int f92[2];
    int f100;
    int f104[4];
    struct AmxInChan *next;
};

struct AmxOutChan {
    void *vtbl[14];
    struct AmxMatrix *matrix;
    char *name;
    void *queue;
    int f68;
    int f72;
    int f76[5];
    struct AmxOutChan *next;
};

struct AmxNode {
    int f0[4];
    struct AmxMatrix *matrix;
    char *name;
    unsigned int mode;
    int f28[2];
    int f36;
    int f40;
    int f44[5];
    struct AmxNode *next;
};

struct AmxMsg {
    int f0[4];
    int state;
    unsigned int len;
    int f24[3];
};

int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
int StarRec_PAL_strcmp(const char *a, const char *b);
int MsgQueue_SendMsg(void *q, void *msg, int type);
