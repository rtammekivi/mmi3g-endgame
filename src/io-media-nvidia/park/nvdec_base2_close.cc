/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 atexit=0x08045b1c _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <string>

struct fp2_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fp2_trace fp2_trace_obj __asm__("d_083807ac");
extern char fp2_trace_guard __asm__("d_0838079c");
extern char fp2_mutex_obj __asm__("d_08380ee0");

extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);
void fp2_mutex_destroy(void *m) __asm__("FUN_08165400");
void fp2_trace_tcf(void) __asm__("FUN_081924e0");
void fp2_trace_print(fp2_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void fp2_trace_nop(fp2_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

static inline fp2_trace *fp2_trace_get(void)
{
    if (__builtin_expect(fp2_trace_guard == 0, 0)) {
        fp2_trace *t = &fp2_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        fp2_trace_guard = 1;
        atexit(fp2_trace_tcf);
    }
    return &fp2_trace_obj;
}

extern const char fp2_s_close[] __asm__("s_082b9124");
extern const char fp2_s_assign[] __asm__("s_082b9150");

static inline bool NV_FAILED(int r) { return r < 0; }

struct Fp2Notify;
struct Fp2NotifyVt {
    void *v[4];
    int (*notify)(Fp2Notify *n, int id, int what);
};
struct Fp2Notify {
    Fp2NotifyVt *vt;
    int Notify(int id, int what) { return vt->notify(this, id, what); }
};

struct Fp2Info {
    int x0;
    int x4;
    int pad8[3];
    int x20;
    int pad24[5];
};

struct Fp2Sink {
    virtual ~Fp2Sink();
    virtual void f8();
    virtual void Close();
    virtual int Info(Fp2Info *i, int n);
    virtual void Stop();
    virtual int Pause();
    virtual int Start();
    int Write(int a, int *len, int *out) __asm__("FUN_08225dc0");
};

struct Fp2Buf {
    int x0;
    int x4;
    int x8;
    int x12;
    int x16;
    int x20;
};

struct Fp2Req {
    Fp2Buf *buf;
    int x4;
    int x8;
    int x12;
};

struct Fp2Err {
    virtual void f0();
    virtual void f4();
    virtual void Data(Fp2Buf *b);
    virtual void Error(int err);
    virtual void Underrun();
};

struct Fp2Priv {
    std::string name;
    std::string open_name;
    void *mixer;
    Fp2Sink *sink;
    Fp2Notify *notify;
    int id;
    void Note(int what)
    {
        if (notify && id != -1)
            notify->Notify(id, what);
    }
};

struct Fp2Media {
    char pad[124];
    Fp2Priv priv;
};

void fp2_mixer_release(void *m) __asm__("FUN_08143700");
int fp2_base_close(Fp2Media *m) __asm__("FUN_080e3100");
int fp2_base_start(Fp2Media *m) __asm__("FUN_080e3120");
int fp2_base_pause(Fp2Media *m) __asm__("FUN_080e3140");
int fp2_base_assign(Fp2Media *m, Fp2Req *r) __asm__("FUN_080e3160");
int fp2_base_data(Fp2Media *m, Fp2Req *r) __asm__("FUN_080e3180");
Fp2Err *fp2_base_err(Fp2Media *m) __asm__("FUN_080e3240");
int fp2_sink_write(Fp2Sink *s, int a, int *b, int *c) __asm__("FUN_08225dc0");

int fp2_dec_close(Fp2Media *m) __asm__("FUN_08192080");
int fp2_dec_close(Fp2Media *m)
{
    m->priv.Note(2);
    if (m->priv.sink) {
        m->priv.sink->Stop();
        m->priv.sink->Close();
        delete m->priv.sink;
        m->priv.sink = 0;
    } else if (!m->priv.open_name.empty()) {
        fp2_trace_print(fp2_trace_get(), 1, fp2_s_close);
    }
    if (m->priv.mixer)
        fp2_mixer_release(m->priv.mixer);
    return fp2_base_close(m);
}

int fp2_dec_assign(Fp2Media *m, Fp2Req *r) __asm__("FUN_08192280");
int fp2_dec_assign(Fp2Media *m, Fp2Req *r)
{
    fp2_trace_nop(fp2_trace_get(), 3, fp2_s_assign, m->priv.name.c_str(), r->x12);
    m->priv.Note(5);
    int err = fp2_base_assign(m, r);
    if (err < 0)
        return err;
    if (m->priv.sink) {
        Fp2Info info;
        info.x4 = r->x4;
        info.x20 = r->x8;
        err = m->priv.sink->Info(&info, sizeof(info));
        if (NV_FAILED(err) & 1)
            return err;
    }
    return 0;
}

int fp2_dec_data(Fp2Media *m, Fp2Req *r) __asm__("FUN_081923c0");
int fp2_dec_data(Fp2Media *m, Fp2Req *r)
{
    Fp2Priv *p = &m->priv;
    p->Note(6);
    if (p->sink) {
        int err = fp2_base_data(m, r);
        if (!NV_FAILED(err)) {
            Fp2Buf *b = r->buf;
            b->x16 = b->x8;
            int a = b->x12;
            int *len = &b->x16;
            int *out = &b->x20;
            err = fp2_sink_write(p->sink, a, len, out);
            if (!((unsigned)err >> 31)) {
                if (r->buf->x16) {
                    fp2_base_err(m)->Data(r->buf);
                    return 0;
                }
                fp2_base_err(m)->Underrun();
                return 0x80000013;
            }
        }
        fp2_base_err(m)->Error(err);
        return err;
    }
    fp2_base_err(m)->Error(0x8000001a);
    return 0x8000001a;
}
