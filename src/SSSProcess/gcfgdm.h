struct GdmEntry {
    const char *name;
    const char *params;
};

struct GdmState {
    void *call;
    void *recv;
    void *send;
    void *timer;
    void *init;
};

struct GdmData {
    void *mutex;
    int handle;
    void *params;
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
    void *f60;
    void *f64;
    void *f68;
    int f72;
};

int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
