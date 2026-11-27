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
    NvSink *sink;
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

int media_c_base_data(NvMedia *m, NvTimeReq *r) __asm__("FUN_0818f560");
int sink_time(NvSink *s, int a, int b, int valid, int t) __asm__("FUN_08143a60");

int wmadec_set_time(NvMedia *m, NvTimeReq *r) __asm__("FUN_080d68c0");
int wmadec_set_time(NvMedia *m, NvTimeReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 6);
    int err = media_c_base_data(m, r);
    if (err < 0)
        return err;
    if (p->sink) {
        int valid = 0;
        int t = 0;
        if (r->time != nv_time_invalid) {
            t = (int)r->time;
            valid = 1;
        }
        sink_time(p->sink, r->a, r->b, valid, t);
    }
    return 0;
}
