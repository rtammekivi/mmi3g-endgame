/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZdaPv=0x08045984 memcpy=0x0804524c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    union { char *buf; int buf_raw; };
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
void wmvdec_trace_tcf(void) __asm__("FUN_080d4920");
int nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_packet_too_large[] __asm__("s_082aad5c");

static inline nv_trace *nv_trace_get()
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(wmvdec_trace_tcf);
    }
    return &nv_trace_obj;
}

struct NvMediaInfo {
    int width;
    int height;
    int format;
    int x12;
    int x16;
};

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
struct NvSinkVt {
    void *v[4];
    int (*info)(NvSink *s, NvMediaInfo *i, int n);
};
struct NvSink {
    NvSinkVt *vt;
    int Info(NvMediaInfo *i, int n) { return vt->info(this, i, n); }
};

struct NvMediaPriv {
    char *name;
    char *codec;
    void *res;
    NvSink *sink;
    NvNotify *notify;
    int id;
    union { char *buf; int buf_raw; };
    unsigned int len;
};

struct NvMedia {
    char pad[0x97c];
    NvMediaPriv priv;
};

struct NvTimeReq {
    char pad[12];
    char *data;
    unsigned int size;
    long long time;
};

struct NvFmtSize {
    char pad[12];
    union {
        struct {
            unsigned short width;
            short pad14;
            unsigned short height;
        } video;
        int raw[2];
    } u;
    int x20;
    char fmt[12];
    char *extra;
    unsigned int extra_len;
};

struct NvFmtReq {
    char pad[0x43c];
    NvFmtSize size;
};

extern const long long nv_time_invalid __asm__("d_082a6a18");

static inline bool NV_FAILED(int r) { return r < 0; }

int media_base_time(NvMedia *m, NvTimeReq *r) __asm__("FUN_080d3c80");
int sink_time(NvSink *s, char *data, unsigned int size, int valid, int t) __asm__("FUN_08143a60");
int media_base_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d3ba0");
int media_format(NvMedia *m, char *fmt) __asm__("FUN_080d34a0");

static inline void wmvdec_free_buf(NvMedia *m)
{
    NvMediaPriv *p = &m->priv;
    if (p->buf)
        _ZdaPv(p->buf);
    p->buf = 0;
}

static inline void wmvdec_set_extra(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    NvFmtSize *s = &r->size;
    if (s->extra && s->extra_len) {
        p->buf = (char *)_Znaj(p->len + 0x13880);
        memcpy(p->buf, s->extra, s->extra_len);
        p->len = s->extra_len;
    }
}

int wmvdec_set_time(NvMedia *m, NvTimeReq *r) __asm__("FUN_080d44e0");
int wmvdec_set_time(NvMedia *m, NvTimeReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 6);
    int err = media_base_time(m, r);
    if (NV_FAILED(err))
        return err;
    int t = 0;
    int valid = 0;
    if (r->time != nv_time_invalid) {
        t = (int)r->time;
        valid = 1;
    }
    if (p->sink) {
        if (p->buf) {
            if (r->size <= 0x13880) {
                memcpy(p->buf + p->len, r->data, r->size);
                sink_time(p->sink, p->buf, p->len + r->size, valid, t);
            } else {
                nv_trace_print(nv_trace_get(), 1, s_packet_too_large);
            }
            wmvdec_free_buf(m);
        } else {
            sink_time(p->sink, r->data, r->size, valid, t);
        }
    }
    return 0;
}

int wmvdec_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d4680");
int wmvdec_configure(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    wmvdec_free_buf(m);
    wmvdec_set_extra(m, r);
    int err = media_base_configure(m, r);
    if (!NV_FAILED(err) && m->priv.sink) {
        NvMediaPriv *q = &m->priv;
        NvMediaInfo info;
        NvFmtSize *s = &r->size;
        info.width = s->u.video.width;
        info.height = s->u.video.height;
        info.format = media_format(m, r->size.fmt);
        info.x16 = q->buf ? q->len : 0;
        err = m->priv.sink->Info(&info, sizeof(info));
    }
    return err;
}
