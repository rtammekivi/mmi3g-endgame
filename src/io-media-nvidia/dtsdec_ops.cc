/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" void *_Znaj(unsigned int n);
void dtsdec_trace_tcf(void) __asm__("FUN_080d92c0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(dtsdec_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_css_failed[] __asm__("s_082ac3fc");
extern const char s_invalid_data[] __asm__("s_082ac414");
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
    int pad[7];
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
    int synced;
    char sub[4];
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
};

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

int nvdec_base_start(NvMedia *m) __asm__("FUN_0818f460");
int nvdec_base_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_0818f520");

int dtsdec_start(NvMedia *m) __asm__("FUN_080d8e20");
int dtsdec_start(NvMedia *m)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 3);
    int err = nvdec_base_start(m);
    if (NV_FAILED(err))
        return err;
    p->synced = 0;
    return 0;
}

int dtsdec_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d8e60");
int dtsdec_configure(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    int err = nvdec_base_configure(m, r);
    if (err >= 0 && p->sink) {
        NvSinkInfo info;
        info.x8 = r->x16;
        info.x14 = r->x20.s;
        info.x12 = r->x12;
        info.x4 = r->x8;
        err = p->sink->Info(&info, sizeof(info));
    }
    return err;
}

struct NvDataReq {
    char pad[12];
    unsigned char *buf;
    unsigned int len;
    long long time;
};

struct NvStreamInfo {
    void *x0;
    int type;
};

struct NvCss;
struct NvCssVt {
    void *v[9];
    int (*decrypt)(NvCss *c, unsigned char *buf);
};
struct NvCss {
    NvCssVt *vt;
    int Decrypt(unsigned char *buf) { return vt->decrypt(this, buf); }
};

extern const long long nv_time_invalid __asm__("d_082a6a18");

int nvdec_base_data(NvMedia *m, NvDataReq *r) __asm__("FUN_0818f560");
NvStreamInfo *nvdec_stream_info(NvMedia *m) __asm__("FUN_080dfac0");
NvCss *nv_css_get(void) __asm__("FUN_080c6f60");
int nv_frame_parse(char *sub, unsigned char *buf, unsigned int *len, unsigned int *off, int *valid, int *t, int n) __asm__("FUN_080dcb00");
int sink_time(NvSink *s, unsigned char *buf, unsigned int len, int valid, int t) __asm__("FUN_08143a60");

int dtsdec_data(NvMedia *m, NvDataReq *r) __asm__("FUN_080d8f00");
int dtsdec_data(NvMedia *m, NvDataReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 6);
    int err = nvdec_base_data(m, r);
    if (NV_FAILED(err))
        return err;
    int valid = 0;
    int t = 0;
    unsigned int off = 0;
    NvSink *sink;
    NvMediaPriv *q;
    if (!p->sink)
        return 0;
    if (nvdec_stream_info(m)->type == 1) {
        if (NV_FAILED(nv_css_get()->Decrypt(r->buf)))
            nv_trace_print(nv_trace_get(), 1, s_css_failed);
        if (!NV_SUCCEEDED(nv_frame_parse(m->priv.sub, r->buf, &r->len, &off, &valid, &t, 2))) {
            nv_trace_print(nv_trace_get(), 1, s_invalid_data);
            return 0;
        }
        sink_time(m->priv.sink, r->buf + off, r->len - off, valid, t);
        goto done;
    }
    if (!p->synced) {
        for (unsigned int i = 0; i < r->len - 3; i++) {
            if (r->buf[i] == 0x7f && r->buf[i + 1] == 0xfe && r->buf[i + 2] == 0x80 && r->buf[i + 3] == 1) {
                m->priv.synced = r->buf[i + 3];
                off = i;
                break;
            }
        }
    }
    q = &m->priv;
    if (!q->synced)
        goto done;
    if (r->time != nv_time_invalid) {
        valid = 1;
        t = (int)r->time;
    }
    sink = q->sink;
    sink_time(sink, r->buf + off, r->len - off, valid, t);
done:
    return 0;
}
