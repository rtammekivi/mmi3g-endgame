/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <string>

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
void media_trace_tcf(void) __asm__("FUN_080d19a0");
void media_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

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
        atexit(media_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_configuring[] __asm__("s_082aa608");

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
    std::string name;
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
};

struct NvFmtReq {
    char pad[0x43c];
    NvFmtSize size;
    char pad450[0x454 - 0x43c - sizeof(NvFmtSize)];
    char fmt[4];
};

static inline bool NV_FAILED(int r) { return r < 0; }

int media_base_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d3ba0");
int media_format(NvMedia *m, char *fmt) __asm__("FUN_080d34a0");

int media_configure_b(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d1720");
int media_configure_b(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    int err = media_base_configure(m, r);
    if (!NV_FAILED(err) && p->sink) {
        NvMediaInfo info;
        NvMediaInfo *pi = &info;
        NvFmtSize *s = &r->size;
        pi->width = s->u.video.width;
        pi->height = s->u.video.height;
        pi->format = media_format(m, r->fmt);
        media_trace_nop(nv_trace_get(), 3, s_configuring, p->name.c_str(), pi->width, pi->height);
        err = p->sink->Info(pi, sizeof(info));
    }
    return err;
}
