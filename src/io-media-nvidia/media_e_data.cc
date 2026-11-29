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
};

static inline bool NV_FAILED(int r) { return r < 0; }

int media_e_base_data(NvMedia *m, NvDataReq *r) __asm__("FUN_0818f560");
int media_e_sink_time(NvSink *s, unsigned char *buf, unsigned int len, int valid, int t) __asm__("FUN_08143a60");

extern "C" void iom_dbg(int kind, unsigned int n, unsigned int a, unsigned int b);

int media_e_data(NvMedia *m, NvDataReq *r) __asm__("FUN_080dc3a0");
int media_e_data(NvMedia *m, NvDataReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 6);
    int err = media_e_base_data(m, r);
    if (NV_FAILED(err))
        return err;
    iom_dbg(0, r->len, 0, 0);
    if (p->sink)
        media_e_sink_time(p->sink, r->buf, r->len, 0, 0);
    else
        iom_dbg(1, 0, 0, 0);
    return 0;
}
