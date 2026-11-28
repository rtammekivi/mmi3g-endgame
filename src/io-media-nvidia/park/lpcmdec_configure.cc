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
    short x12;
    short x14;
    short x16;
    short pad18;
    int pad[6];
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
    union { NvSink *sink; int sink_raw; };
    NvNotify *notify;
    int id;
};

struct NvMedia {
    char pad[0x77c];
    NvMediaPriv priv;
};

struct NvFmtReq {
    char pad[8];
    int x8;
    short x12;
    short pad14;
    int x16;
    union { short s; int i; } x20;
    char pad24[32];
    int x56;
    char pad60[8];
    short x68;
};

int media_c_base_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_0818f520");

int lpcmdec_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d82e0");
int lpcmdec_configure(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    int err = media_c_base_configure(m, r);
    if (err >= 0 && p->sink) {
        NvSinkInfo info;
        short d = r->x12;
        int a = r->x16;
        short e = r->x68;
        short c = r->x20.s;
        int b = r->x56;
        info.x8 = a;
        info.x0 = b;
        info.x14 = c;
        info.x12 = d;
        info.x16 = e;
        err = p->sink->Info(&info, sizeof(info));
    }
    return err;
}
