/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 atexit=0x08045b1c _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <string>

struct fp_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fp_trace fp_trace_obj __asm__("d_083807ac");
extern char fp_trace_guard __asm__("d_0838079c");
extern char fp_mutex_obj __asm__("d_08380ee0");

extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);
void fp_mutex_destroy(void *m) __asm__("FUN_08165400");
void fp_dec_trace_tcf(void) __asm__("FUN_0818f6c0");
void fp_trace_print(fp_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void fp_trace_nop(fp_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

static inline fp_trace *fp_trace_get(void)
{
    if (__builtin_expect(fp_trace_guard == 0, 0)) {
        fp_trace *t = &fp_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        fp_trace_guard = 1;
        atexit(fp_dec_trace_tcf);
    }
    return &fp_trace_obj;
}

extern const char fp_s_close[] __asm__("s_082b8e9c");
extern const char fp_s_assign[] __asm__("s_082b8ec8");

struct FpNotify;
struct FpNotifyVt {
    void *v[4];
    int (*notify)(FpNotify *n, int id, int what);
};
struct FpNotify {
    FpNotifyVt *vt;
    int Notify(int id, int what) { return vt->notify(this, id, what); }
};

struct FpSink {
    virtual ~FpSink();
    virtual void f8();
    virtual void Close();
    virtual void f16();
    virtual void Stop();
    virtual int Pause();
    virtual int Start();
};

struct FpPriv {
    char pad[32];
    std::string name;
    std::string open_name;
    void *mixer;
    FpSink *sink;
    FpNotify *notify;
    int id;
    void Note(int what)
    {
        if (notify && id != -1)
            notify->Notify(id, what);
    }
};

struct FpMedia {
    char pad[0x77c];
    FpPriv priv;
};

struct FpReq {
    char pad[12];
    int x12;
};

void fp_mixer_release(void *m) __asm__("FUN_08143700");
int fp_base_close(FpMedia *m) __asm__("FUN_080df620");
int fp_base_start(FpMedia *m) __asm__("FUN_080df680");
int fp_base_pause(FpMedia *m) __asm__("FUN_080df6c0");
int fp_base_configure(FpMedia *m, void *r) __asm__("FUN_080df700");
int fp_base_assign(FpMedia *m, FpReq *r) __asm__("FUN_080dfa00");
int fp_base_reset(FpMedia *m, void *r) __asm__("FUN_080e0060");

int fp_dec_close(FpMedia *m) __asm__("FUN_0818f320");
int fp_dec_close(FpMedia *m)
{
    m->priv.Note(2);
    if (m->priv.sink) {
        m->priv.sink->Stop();
        m->priv.sink->Close();
        delete m->priv.sink;
        m->priv.sink = 0;
    } else if (!m->priv.open_name.empty()) {
        fp_trace_print(fp_trace_get(), 1, fp_s_close);
    }
    if (m->priv.mixer)
        fp_mixer_release(m->priv.mixer);
    return fp_base_close(m);
}

int fp_dec_start(FpMedia *m) __asm__("FUN_0818f460");
int fp_dec_start(FpMedia *m)
{
    m->priv.Note(3);
    if (m->priv.sink) {
        int err = m->priv.sink->Start();
        if (err < 0)
            return err;
    }
    return fp_base_start(m);
}

int fp_dec_pause(FpMedia *m) __asm__("FUN_0818f4c0");
int fp_dec_pause(FpMedia *m)
{
    m->priv.Note(4);
    if (m->priv.sink) {
        int err = m->priv.sink->Pause();
        if (err < 0)
            return err;
    }
    return fp_base_pause(m);
}

int fp_dec_configure(FpMedia *m, void *r) __asm__("FUN_0818f520");
int fp_dec_configure(FpMedia *m, void *r)
{
    m->priv.Note(5);
    return fp_base_configure(m, r);
}

int fp_dec_data(FpMedia *m, void *r) __asm__("FUN_0818f560");
int fp_dec_data(FpMedia *m, void *r)
{
    m->priv.Note(6);
    return r ? 0 : 0x8000000e;
}

int fp_dec_assign(FpMedia *m, FpReq *r) __asm__("FUN_0818f5a0");
int fp_dec_assign(FpMedia *m, FpReq *r)
{
    m->priv.Note(7);
    fp_trace_nop(fp_trace_get(), 3, fp_s_assign, m->priv.name.c_str(), r->x12);
    return fp_base_assign(m, r);
}

int fp_dec_reset(FpMedia *m, void *r) __asm__("FUN_0818f680");
int fp_dec_reset(FpMedia *m, void *r)
{
    m->priv.Note(0);
    return fp_base_reset(m, r);
}

void fp_dec_trace_tcf(void)
{
    if (fp_trace_obj.buf)
        _ZdaPv(fp_trace_obj.buf);
}

void fp_dec_mutex_tcf(void)
{
    fp_mutex_destroy(&fp_mutex_obj);
}

void fp_m_dd00(char *p) __asm__("FUN_0818dd00");
void fp_m_e580(char *p) __asm__("FUN_0818e580");
void fp_m_ee00(char *p) __asm__("FUN_0818ee00");

void fp_th_f720(char *p)
{
    fp_m_dd00(p + *(int *)(*(char **)p - 20));
}

void fp_th_f740(char *p)
{
    fp_m_dd00(p - 204);
}

void fp_th_f760(char *p)
{
    fp_m_dd00(p - 200);
}

void fp_th_f780(char *p)
{
    fp_m_dd00(p - 76);
}

void fp_th_f7a0(char *p)
{
    fp_m_dd00(p - 72);
}

void fp_th_f7c0(char *p)
{
    fp_m_dd00(p - 8);
}

void fp_th_f7e0(char *p)
{
    fp_m_e580(p + *(int *)(*(char **)p - 20));
}

void fp_th_f800(char *p)
{
    fp_m_e580(p - 204);
}

void fp_th_f820(char *p)
{
    fp_m_e580(p - 200);
}

void fp_th_f840(char *p)
{
    fp_m_e580(p - 76);
}

void fp_th_f860(char *p)
{
    fp_m_e580(p - 72);
}

void fp_th_f880(char *p)
{
    fp_m_e580(p - 8);
}

void fp_th_f8a0(char *p)
{
    fp_m_ee00(p - 8);
}

void fp_th_f8c0(char *p)
{
    fp_dec_close((FpMedia *)(p - 8));
}

void fp_th_f8e0(char *p)
{
    fp_dec_start((FpMedia *)(p - 8));
}

void fp_th_f900(char *p)
{
    fp_dec_pause((FpMedia *)(p - 8));
}

void fp_th_f920(char *p, void *r)
{
    fp_dec_reset((FpMedia *)(p - 8), r);
}
