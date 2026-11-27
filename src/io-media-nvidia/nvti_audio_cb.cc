/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvtiOwner;
struct NvtiOwnerVt {
    void (*d0)(NvtiOwner *o);
    void (*d1)(NvtiOwner *o);
    void (*put)(NvtiOwner *o, void *ref);
    void (*m3)(NvtiOwner *o);
    void (*notify)(NvtiOwner *o);
};
struct NvtiOwner {
    NvtiOwnerVt *vt;
};

struct NvtiCBuffersClient {
    char d[80];
};

struct NvtiAudioCb {
    void *vt;
    int x4;
    NvtiOwner *owner;
    NvtiCBuffersClient bufs;
};

int nvti_cbuffers_client_init(NvtiCBuffersClient *p) __asm__("FUN_081069c0");
int nvti_cbuffers_client_destroy(NvtiCBuffersClient *p) __asm__("FUN_081069e0");

int nvti_audio_cb_init(NvtiAudioCb *p, NvtiOwner *owner, int x4) __asm__("FUN_0817b0c0");
int nvti_audio_cb_init(NvtiAudioCb *p, NvtiOwner *owner, int x4)
{
    int r = nvti_cbuffers_client_init(&p->bufs);
    if (r >= 0) {
        p->owner = owner;
        p->x4 = x4;
        r = 0;
    }
    return r;
}

int nvti_audio_cb_destroy(NvtiAudioCb *p) __asm__("FUN_0817b100");
int nvti_audio_cb_destroy(NvtiAudioCb *p)
{
    nvti_cbuffers_client_destroy(&p->bufs);
    p->owner = 0;
    p->x4 = 0;
    return 0;
}

int nvti_audio_cb_ret0a(NvtiAudioCb *p) __asm__("FUN_0817b140");
int nvti_audio_cb_ret0a(NvtiAudioCb *p)
{
    return 0;
}

int nvti_audio_cb_ret0b(NvtiAudioCb *p) __asm__("FUN_0817b160");
int nvti_audio_cb_ret0b(NvtiAudioCb *p)
{
    return 0;
}

int nvti_audio_cb_notify(NvtiAudioCb *p) __asm__("FUN_0817b180");
int nvti_audio_cb_notify(NvtiAudioCb *p)
{
    p->owner->vt->notify(p->owner);
    return 0;
}
