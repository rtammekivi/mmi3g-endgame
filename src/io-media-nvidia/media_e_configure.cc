/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvNotify;
struct NvNotifyVt {
    void *v[4];
    int (*notify)(NvNotify *n, int id, int what);
};
struct NvNotify {
    NvNotifyVt *vt;
    int Notify(int id, int what) { return vt->notify(this, id, what); }
};

struct NvSinkInfo {
    int x0;
    int x4;
    int x8;
    int pad12[5];
    int x32;
    int pad36[2];
};

struct NvSink;
struct NvSinkVt {
    void *v[4];
    int (*info)(NvSink *s, NvSinkInfo *i, int n);
};
struct NvSink {
    NvSinkVt *vt;
    int Info(NvSinkInfo *i, int n) { return vt->info(this, i, n); }
};

struct NvMediaPriv {
    char pad[44];
    NvSink *sink;
    NvNotify *notify;
    int id;
};

struct NvMedia {
    char pad[0x77c];
    NvMediaPriv priv;
};

struct NvFmtReq {
    char pad[16];
    int x16;
};

static inline bool NV_FAILED(int r) { return r < 0; }

int media_e_base_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_0818f520");

int media_e_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080dad40");
int media_e_configure(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    int err = media_e_base_configure(m, r);
    if (!NV_FAILED(err) && p->sink) {
        NvSinkInfo info;
        info.x8 = r->x16;
        info.x32 = 0;
        err = p->sink->Info(&info, sizeof(info));
    }
    return err;
}
