/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__("_ZTV6gs_Spu = 0x082b9198");
__asm__(".set _ZN6CMediaC2EiPKci, FUN_080e0740");
__asm__(".set _ZN6CMediaD2Ev, FUN_080e0c80");
__asm__(".set _ZN8gs_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8gs_MutexD1Ev, FUN_08165400");

extern const char s_cmedia_sp[] __asm__("s_082b9260");
extern const char s_spdec[] __asm__("s_082b9274");
extern const char s_open[] __asm__("s_082b927c");
extern const char s_close[] __asm__("s_082b9284");
extern const char s_abort[] __asm__("s_082b928c");
#define s_end ((const char *)0x082b9294)
extern const char s_decode[] __asm__("s_082b9298");
extern const char s_configure[] __asm__("s_082b92a0");
extern const char s_waitcmd[] __asm__("s_082b92ac");

int NvThreadPriority(int p) throw();
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");
void *gs_sink_get() __asm__("FUN_08162ea0");
void hc_mutex_create(int *m) __asm__("FUN_0824bae0");

struct fq_obj;
int fq_cb_r0a(fq_obj *o) __asm__("FUN_081941e0");
int fq_cb_r0b(fq_obj *o) __asm__("FUN_08194200");
void fq_cb_seek2(fq_obj *o, unsigned idx, unsigned end) __asm__("FUN_08194240");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct gs_Mutex {
    int d[2];
    gs_Mutex();
    ~gs_Mutex();
};

struct gs_trace {
    char pad0[20];
    INvProfiler *t;
    int ctx;
};


struct gs_If1 {
    virtual void i0();
    virtual void i1();
    virtual void i2();
    virtual void i3();
};

struct gs_If2 {
    virtual void j0();
};

struct CNvThreadBase {
    virtual void c0();
    virtual ~CNvThreadBase();
    char pad4[60];
};

struct CMedia : CNvThreadBase, gs_If1, gs_If2 {
    CMedia(int n, const char *name, int prio);
    virtual ~CMedia();
    char pad48[0xbc - 72];
};

struct gs_Ent {
    int a;
    int b;
    int c;
};

struct gs_Spu : CMedia {
    gs_Spu();
    int bc0;
    int bc4;
    void *sink;
    void *pool;
    int (*cb0)(fq_obj *);
    int (*cb1)(fq_obj *);
    void (*cb2)(fq_obj *, unsigned, unsigned);
    gs_Ent ent[87];
    int a;
    int b;
    int c;
    int x4f8;
    int x4fc;
    int x500;
    char pad504[0x514 - 0x504];
    gs_Mutex mutex;
    int x51c;
    int x520;
    int x524;
    int x528;
    int x52c;
    char pad530[0x53c - 0x530];
    gs_trace trc;
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    virtual void k15();
    virtual void k16();
    virtual void k17();
    virtual void k18();
    virtual void k19();
    virtual void k20();
    virtual void k21();
    virtual void k22();
    virtual void k23();
    virtual void k24();
    virtual void k25();
    virtual void k26();
    virtual void k27();
    virtual void k28();
    virtual void k29();
    virtual void k30();
    virtual void k31();
    virtual void k32();
    virtual ~gs_Spu();
};

__asm__(".global FUN_081925c0\n.set FUN_081925c0, _ZN6gs_SpuC2Ev\n"
        ".global FUN_081928e0\n.set FUN_081928e0, _ZN6gs_SpuC1Ev");

gs_Spu::gs_Spu()
    : CMedia(0x100, s_cmedia_sp, NvThreadPriority(3)), bc4(0), sink(gs_sink_get()), x4f8(0), x500(-1), x51c(0),
      x524(0), x528(0), x52c(0)
{
    trc.t = nv_profiler();
    trc.ctx = -1;
    if (trc.t) {
        if (NV_SUCCEEDED(trc.t->Create(s_spdec, &trc.ctx))) {
            trc.t->SetCount(trc.ctx, 7);
            trc.t->SetName(trc.ctx, 0, s_open);
            trc.t->SetName(trc.ctx, 1, s_close);
            trc.t->SetName(trc.ctx, 2, s_abort);
            trc.t->SetName(trc.ctx, 3, s_end);
            trc.t->SetName(trc.ctx, 4, s_decode);
            trc.t->SetName(trc.ctx, 5, s_configure);
            trc.t->SetName(trc.ctx, 6, s_waitcmd);
            trc.t->Enable(trc.ctx, 6);
        }
    }
    hc_mutex_create(&a);
    hc_mutex_create(&b);
    hc_mutex_create(&c);
    cb0 = fq_cb_r0a;
    cb1 = fq_cb_r0b;
    cb2 = fq_cb_seek2;
    for (unsigned i = 0; i < 87; i++) {
        ent[i].a = 0;
        ent[i].b = 0;
        ent[i].c = 0;
    }
}
