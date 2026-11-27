/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct CNvQueueCallback;

struct CNvQueueCallbackVt {
    void *d1;
    void *d0;
    void (*notify)(CNvQueueCallback *c);
};

struct CNvQueueCallback {
    CNvQueueCallbackVt *vt;
};

struct CBuffersFixed {
    void *vt;
    unsigned esize;
    unsigned count;
    char *buf;
    char q[56];
    int mutex[2];
    CNvQueueCallback *cb;
};

char *cbuffers_callback_owner(char *p) __asm__("FUN_08106c60");
char *cbuffers_callback_owner(char *p)
{
    return p - 56;
}

void cbuffers_fixed_notify(CBuffersFixed *p) __asm__("FUN_08106c80");
void cbuffers_fixed_notify(CBuffersFixed *p)
{
    p->cb->vt->notify(p->cb);
}

void cbuffers_fixed_free(CBuffersFixed *p, void *b) __asm__("FUN_08106ca0");
void cbuffers_fixed_free(CBuffersFixed *p, void *b)
{
}
