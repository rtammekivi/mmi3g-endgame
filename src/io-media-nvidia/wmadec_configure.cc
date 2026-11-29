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
    union { int x8; };
    short x12;
    short x14;
    int x16;
    int x20;
    int x24;
    int x28;
    int x32;
    int x36;
    int x40;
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
    int x24;
    int x28;
    int x32;
    int x36;
};

struct NvTimeReq {
    char pad[12];
    int a;
    int b;
    long long time;
};

extern const long long nv_time_invalid __asm__("d_082a6a18");

int media_c_base_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_0818f520");
int media_c_base_data(NvMedia *m, NvTimeReq *r) __asm__("FUN_0818f560");
int sink_time(NvSink *s, int a, int b, int valid, int t) __asm__("FUN_08143a60");

int wmadec_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d6800");
int wmadec_configure(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    int err = media_c_base_configure(m, r);
    if (err >= 0 && p->sink) {
        NvSinkInfo info;
        info.x8 = r->x16;
        short *__restrict__ p14 = &info.x14;
        *p14 = r->x20.s;
        short *__restrict__ p12 = &info.x12;
        const short *__restrict__ q12 = &r->x12;
        *p12 = *q12;
        info.x24 = r->x28;
        info.x28 = r->x36;
        info.x4 = r->x8;
        info.x36 = r->x24;
        info.x40 = r->x32;
        err = p->sink->Info(&info, sizeof(info));
    }
    return err;
}
