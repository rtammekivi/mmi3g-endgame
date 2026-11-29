/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZNSs4_Rep11_S_terminalE=0x08380540 _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZN21CNvDspDecoderInstanceC1EPv=0x08143a00 */
#include <string>
#include <new>

struct fp_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fp_trace fp_trace_obj __asm__("d_083807ac");
extern char fp_trace_guard __asm__("d_0838079c");

extern "C" void *_Znaj(unsigned int n);
void fp_dec_trace_tcf(void) __asm__("FUN_0818f6c0");
void fp_trace_print(fp_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

struct FpTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    FpTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

enum fp_trace_tag { fp_trace_init };
inline void *operator new(std::size_t, void *p, fp_trace_tag) { return p; }

static inline fp_trace *fp_trace_get(void)
{
    if (__builtin_expect(fp_trace_guard == 0, 0)) {
        new (&fp_trace_obj, fp_trace_init) FpTraceInit;
        fp_trace_guard = 1;
        atexit(fp_dec_trace_tcf);
    }
    return &fp_trace_obj;
}

static inline bool NV_FAILED(int r) { return r < 0; }

extern const char fp_s_boot[] __asm__("s_082b8df0");
extern const char fp_s_reopen[] __asm__("s_082b8e08");
extern const char fp_s_conf[] __asm__("s_082b8e34");
extern const char fp_s_load[] __asm__("s_082b8e54");
extern const char fp_s_inst[] __asm__("s_082b8e70");

struct FpNotify;
struct FpNotifyVt {
    void *v[4];
    int (*notify)(FpNotify *n, int id, int what);
};
struct FpNotify {
    FpNotifyVt *vt;
    int Notify(int id, int what) { return vt->notify(this, id, what); }
};

struct FpMode {
    int mode;
    int mode2;
    int x8;
    int xc;
};

struct FpSink {
    FpSink(void *dsp);
    virtual ~FpSink();
    virtual int Load(const char *name, int mode, int cfg);
    virtual void Close();
    virtual void f16();
    virtual int Stop();
    virtual int Pause();
    virtual int Start();
    int SetInfo(const FpMode *m) __asm__("FUN_08143a40");
    int x4[11];
};

__asm__(".set _ZN6FpSinkC1EPv, _ZN21CNvDspDecoderInstanceC1EPv");

struct FpPriv {
    char pad[32];
    std::string name;
    std::string open_name;
    void *dsp;
    union { FpSink *sink; int sink_i; };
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

void *fp_dsp_get(void) __asm__("FUN_081433c0");
int fp_dsp_boot(void *dsp) __asm__("FUN_081434c0");
int fp_base_open(FpMedia *m, int cfg) __asm__("FUN_080df5a0");
FpMode *fp_base_mode(FpMedia *m) __asm__("FUN_080dfae0");

int fp_dec_open(FpMedia *m, int cfg) __asm__("FUN_0818ee00");
int fp_dec_open(FpMedia *const m, int cfg)
{
    m->priv.Note(1);
    int err = fp_base_open(m, cfg);
    if (err < 0)
        return err;
    if (m->priv.open_name.empty())
        return 0;
    m->priv.dsp = fp_dsp_get();
    err = fp_dsp_boot(m->priv.dsp);
    if (NV_FAILED(err)) {
        fp_trace_print(fp_trace_get(), 1, fp_s_boot);
        return err;
    }
    if (m->priv.sink) {
        fp_trace_print(fp_trace_get(), 1, fp_s_reopen);
        m->priv.sink->Stop();
        m->priv.sink->Close();
        delete m->priv.sink;
        m->priv.sink = 0;
    }
    m->priv.sink = new (std::nothrow) FpSink(m->priv.dsp);
    if (__builtin_expect(!m->priv.sink, 0)) {
        fp_trace_print(fp_trace_get(), 1, fp_s_inst);
        return 0x80000010;
    }
    err = m->priv.sink->SetInfo(fp_base_mode(m));
    if (NV_FAILED(err)) {
        fp_trace_print(fp_trace_get(), 1, fp_s_conf);
        return err;
    }
    err = m->priv.sink->Load(m->priv.open_name.c_str(), fp_base_mode(m)->xc, cfg);
    if (NV_FAILED(err)) {
        fp_trace_print(fp_trace_get(), 1, fp_s_load);
        return err;
    }
    return 0;
}
