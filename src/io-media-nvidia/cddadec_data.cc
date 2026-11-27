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

struct NvDataReq {
    char pad[12];
    unsigned char *buf;
    unsigned int len;
    long long time;
};

static inline bool NV_FAILED(int r) { return r < 0; }

int nvdec_base_data(NvMedia *m, NvDataReq *r) __asm__("FUN_0818f560");
int sink_time(NvSink *s, unsigned char *buf, unsigned int len, int valid, int t) __asm__("FUN_08143a60");

int cddadec_data(NvMedia *m, NvDataReq *r) __asm__("FUN_080d9960");
int cddadec_data(NvMedia *m, NvDataReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 6);
    int err = nvdec_base_data(m, r);
    if (NV_FAILED(err))
        return err;
    if (p->sink)
        sink_time(p->sink, r->buf, r->len, 0, 0);
    return 0;
}
