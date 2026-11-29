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

struct NvSink;
struct NvSinkInfo;
struct NvSinkVt {
    void *v[4];
    int (*info)(NvSink *s, NvSinkInfo *i, int n);
};
struct NvSink {
    NvSinkVt *vt;
    int Info(NvSinkInfo *i, int n) { return vt->info(this, i, n); }
};

struct NvSinkInfo {
    NvSinkVt *x0;
    int x4;
    union { int x8; short x8s; };
    short x12;
    union { short x14; char x14c; };
    short x16;
    short pad18;
    int pad[6];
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
    short x20;
    short pad22;
    char pad24[32];
    NvSinkVt *x56;
    char pad60[8];
    short x68;
};

int media_c_base_configure(NvMedia *m, const NvFmtReq *r) __asm__("FUN_0818f520");

int lpcmdec_configure(NvMedia *m, const NvFmtReq *r) __asm__("FUN_080d82e0");
int lpcmdec_configure(NvMedia *m, const NvFmtReq *const r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    int err = media_c_base_configure(m, r);
    if (err >= 0 && p->sink) {
        NvSinkInfo info;
        info.x0 = r->x56;
        info.x8 = r->x16;
        info.x14 = r->x20;
        short *__restrict__ p12 = &info.x12;
        *p12 = r->x12;
        const short *__restrict__ r68 = &r->x68;
        short *__restrict__ p16 = &info.x16;
        *p16 = *r68;
        err = p->sink->Info(&info, sizeof(info));
    }
    return err;
}
