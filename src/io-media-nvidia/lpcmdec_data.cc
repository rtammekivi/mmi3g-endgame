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
void lpcmdec_trace_tcf(void) __asm__("FUN_080d8700");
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
        atexit(lpcmdec_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_css_failed[] __asm__("s_082ac09c");
extern const char s_invalid[] __asm__("s_082ac0bc");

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
    union { NvSink *sink; int sink_raw; };
    NvNotify *notify;
    int id;
    char sub[4];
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

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

int media_c_base_data(NvMedia *m, NvDataReq *r) __asm__("FUN_0818f560");
NvStreamInfo *media_c_stream_info(NvMedia *m) __asm__("FUN_080dfac0");
NvCss *nv_css_get(void) __asm__("FUN_080c6f60");
int nv_lpcm_parse(char *sub, unsigned char *buf, unsigned int *len, unsigned int *off, int *valid, int *t, int n) __asm__("FUN_080dcb00");
int sink_time(NvSink *s, unsigned char *buf, unsigned int len, int valid, int t) __asm__("FUN_08143a60");

extern "C" void iom_dbg(int kind, unsigned int n, unsigned int a, unsigned int b);

int lpcmdec_data(NvMedia *m, NvDataReq *r) __asm__("FUN_080d83a0");
int lpcmdec_data(NvMedia *m, NvDataReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 6);
    int err = media_c_base_data(m, r);
    if (NV_FAILED(err))
        return err;
    int valid = 0;
    int t = 0;
    unsigned int off = 0;
    iom_dbg(0, r->len, 0, 0);
    if (!p->sink) {
        iom_dbg(1, 0, 0, 0);
        return 0;
    }
    if (media_c_stream_info(m)->type == 1) {
        if (NV_FAILED(nv_css_get()->Decrypt(r->buf)))
            nv_trace_print(nv_trace_get(), 1, s_css_failed);
        if (NV_SUCCEEDED(nv_lpcm_parse(m->priv.sub, r->buf, &r->len, &off, &valid, &t, 1))) {
            sink_time(m->priv.sink, r->buf + off, r->len - off, valid, t);
        } else {
            nv_trace_print(nv_trace_get(), 1, s_invalid);
            return 0;
        }
    } else {
        if (r->time != nv_time_invalid) {
            valid = 1;
            t = (int)r->time;
        }
        sink_time(p->sink, r->buf, r->len, valid, t);
    }
    return 0;
}
