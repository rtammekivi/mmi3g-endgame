/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZNSs4_Rep11_S_terminalE=0x08380540 _ZNKSs7compareEPKc=0x080451bc */
#include <string>

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("nv_trace_obj");
extern char nv_trace_guard __asm__("nv_trace_guard");

extern "C" void *_Znaj(unsigned int n);
void h264dec_trace_tcf(void) __asm__("FUN_080d6240");
void media_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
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
        atexit(h264dec_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_codec[] __asm__("nv_h264_vdsp_ctor_h264_tag");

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
    std::string codec;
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
    signed char level;
    char pad[11];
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
    char pad[0x428];
    unsigned char profile;
    char pad429[3];
    int cs0;
    int cs1;
    int cs2;
    int cs3;
    NvFmtSize size;
    char pad450[0x454 - 0x43c - sizeof(NvFmtSize)];
    char fmt[4];
};

static inline bool NV_FAILED(int r) { return r < 0; }

int media_base_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d3ba0");
int media_format(NvMedia *m, char *fmt) __asm__("FUN_080d34a0");
int media_set_codec(NvMedia *m, const char *name) __asm__("FUN_080d5ac0");

int h264dec_configure(NvMedia *m, NvFmtReq *r) __asm__("FUN_080d55a0");
int h264dec_configure(NvMedia *m, NvFmtReq *r)
{
    NvMediaPriv *p = &m->priv;
    p->notify->Notify(p->id, 5);
    int err = media_base_configure(m, r);
    if (NV_FAILED(err))
        return err;
    if (p->sink != 0) {
        {
            unsigned char profile = r->profile;
            if (profile == 66 || profile == 100 || r->cs0) {
                if (profile == 100 ? 0 : r->cs3 ? r->size.level != 11 : (unsigned)r->size.level > 39) {
                    nv_trace_print(nv_trace_get(), 1, "Baseline profile H.264 bitstreams exceeding level 3 are not supported\n");
                    return 0x80000018;
                }
                if (*(std::string *)((char *)m + 0x980) != s_codec) {
                    err = media_set_codec(m, s_codec);
                    if (NV_FAILED(err))
                        return err;
                }
            } else if (profile == 77 || r->cs1) {
                nv_trace_print(nv_trace_get(), 1, "Main profile H.264 bitstreams are not supported\n");
                return 0x80000018;
            } else {
                if (profile == 88)
                    nv_trace_print(nv_trace_get(), 1, "Extended profile H.264 bitstreams are not supported\n");
                else if (profile == 100)
                    nv_trace_print(nv_trace_get(), 1, "High profile H.264 bitstreams are not supported\n");
                else if (profile == 110)
                    nv_trace_print(nv_trace_get(), 1, "High 10 profile H.264 bitstreams are not supported\n");
                else if (profile == 122)
                    nv_trace_print(nv_trace_get(), 1, "High 4:2:2 profile H.264 bitstreams are not supported\n");
                else if (profile == 144)
                    nv_trace_print(nv_trace_get(), 1, "High 4:4:4 profile H.264 bitstreams are not supported\n");
                else
                    nv_trace_print(nv_trace_get(), 1, "Unknown profile H.264 bitstreams are not supported\n");
                return 0x80000018;
            }
            NvMediaInfo info;
            NvMediaInfo *pi = &info;
            NvFmtSize *s = &r->size;
            pi->width = s->u.video.width;
            pi->height = s->u.video.height;
            pi->format = media_format(m, r->fmt);
            media_trace_nop(nv_trace_get(), 3, "Configuring %s, Width = %d, Height = %d\n", m->priv.name.c_str(), pi->width, pi->height);
            err = m->priv.sink->Info(pi, sizeof(info));
        }
    }
    return err;
}
