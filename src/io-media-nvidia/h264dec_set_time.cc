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
    char *name;
    int x4;
    int x8;
    NvSink *sink;
    NvNotify *notify;
    int id;
};

struct NvMedia {
    char pad[0x97c];
    NvMediaPriv priv;
};

struct NvTimeReq {
    char pad[12];
    int a;
    int b;
    long long time;
};

extern const long long nv_time_invalid __asm__("nv_time_invalid");
extern volatile int nv_raw_video_open;

static inline bool NV_FAILED(int r) { return r < 0; }

int media_base_time(NvMedia *m, NvTimeReq *r) __asm__("FUN_080d3c80");
int sink_time(NvSink *s, int a, int b, int valid, int t) __asm__("FUN_08143a60");

int h264dec_set_time(NvMedia *m, NvTimeReq *r) __asm__("FUN_080d5500");
int h264dec_set_time(NvMedia *m, NvTimeReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 6);
    int err = media_base_time(m, r);
    if (NV_FAILED(err))
        return err;
    int t = 0;
    int valid = 0;
    if (r->time != nv_time_invalid) {
        t = nv_raw_video_open ? 0 : (int)r->time;
        valid = 1;
    }
    if (p->sink)
        sink_time(p->sink, r->a, r->b, valid, t);
    return 0;
}
