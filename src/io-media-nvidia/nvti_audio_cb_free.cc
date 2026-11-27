/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvtiFreeOwner;
struct NvtiFreeOwnerVt {
    void (*d0)(NvtiFreeOwner *o);
    void (*d1)(NvtiFreeOwner *o);
    void (*put)(NvtiFreeOwner *o, void *ref);
};
struct NvtiFreeOwner {
    NvtiFreeOwnerVt *vt;
};

struct NvtiFreeBuffer {
    char d[44];
    void *ref;
};

struct NvtiFreeCb {
    void *vt;
    int x4;
    NvtiFreeOwner *owner;
};

void nvti_audio_cb_free(NvtiFreeCb *p, NvtiFreeBuffer *b) __asm__("FUN_0817b420");
void nvti_audio_cb_free(NvtiFreeCb *p, NvtiFreeBuffer *b)
{
    if (p->owner)
        p->owner->vt->put(p->owner, b->ref);
}
