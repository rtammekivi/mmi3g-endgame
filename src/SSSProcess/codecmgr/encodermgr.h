struct EncoderOps {
    int (*init)(void **handle, void *param);
    int (*open)(void *handle, void *a, void *b, void *c);
    void *f8[5];
    int (*getParam)(void *handle, void *a, void *b);
    void *f36;
    int (*deInit)(void **handle);
};

struct Encoder {
    void *handle;
    const char *name;
    int hash;
    const struct EncoderOps *ops;
    struct Encoder *next;
};

struct EncoderMgr {
    void *mutex;
    struct Encoder *encoders;
};

void internStarRec_PAL_free(void *p);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_MutexInit(void **m);
int StarRec_PAL_MutexDeInit(void **m);
int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
