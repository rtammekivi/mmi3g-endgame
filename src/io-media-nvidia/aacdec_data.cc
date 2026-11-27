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

extern const long long nv_time_invalid __asm__("d_082a6a18");

int nvdec_base_data(NvMedia *m, NvDataReq *r) __asm__("FUN_0818f560");
int sink_time(NvSink *s, unsigned char *buf, unsigned int len, int valid, int t) __asm__("FUN_08143a60");

int aacdec_data(NvMedia *m, NvDataReq *r) __asm__("FUN_080daca0");
int aacdec_data(NvMedia *m, NvDataReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 6);
    int err = nvdec_base_data(m, r);
    if (err < 0)
        return err;
    int t = 0;
    int valid = 0;
    if (r->time != nv_time_invalid) {
        t = (int)r->time;
        valid = 1;
    }
    if (p->sink)
        sink_time(p->sink, r->buf, r->len, valid, t);
    return 0;
}
