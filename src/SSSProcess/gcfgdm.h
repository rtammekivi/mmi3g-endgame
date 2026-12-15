struct GdmEntry {
    const char *name;
    const char *params;
};

struct GdmCall {
    int id;
    const char *name;
    void *handler;
};

struct GdmState {
    void *call;
    void *recv;
    void *send;
    void *timer;
    void *init;
};

struct GdmParams {
    void *f0;
    void *f4;
    void *f8;
    void *f12;
    void *f16;
    void *f20;
    void *f24;
    void *f28;
    char **name;
    int timeout;
};

struct GdmData {
    void *mutex;
    int handle;
    struct GdmParams *params;
    char **name;
    struct GdmEntry *entries;
    struct GdmState *states;
    int mode;
    int state;
    void *queue;
    void *replyQueue;
    void *thread;
    void *f44;
    void *parser;
    void *f52;
    void *f56;
    int f60;
    void *f64;
    void *f68;
    int f72;
    struct GdmCall *calls;
};

int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
