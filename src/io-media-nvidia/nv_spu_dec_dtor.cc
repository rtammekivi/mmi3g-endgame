/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__("_ZTV6gs_Spu = 0x082b9198");
__asm__(".set _ZN6CMediaD2Ev, FUN_080e0c80");
__asm__(".set _ZN8gs_MutexD1Ev, FUN_08165400");

struct gs_Mutex {
    int d[2];
    ~gs_Mutex();
};

struct gs_tracer {
    virtual void m0();
    virtual int Log(int ctx);
};

struct gs_trace {
    char pad0[20];
    gs_tracer *t;
    int ctx;
    void stop()
    {
        if (t && ctx != -1) {
            t->Log(ctx);
            ctx = -1;
        }
    }
};

void gs_release(void *p) __asm__("FUN_0824bb20");

struct CMedia {
    virtual void c0();
    virtual ~CMedia();
    char pad4[60];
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

struct gs_Spu : CMedia, gs_If1, gs_If2 {
    char pad48[0x4ec - 72];
    int a;
    int b;
    int c;
    char pad4f8[0x514 - 0x4f8];
    gs_Mutex mutex;
    char pad51c[0x53c - 0x51c];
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

gs_Spu::~gs_Spu()
{
    gs_release(&a);
    gs_release(&b);
    gs_release(&c);
    trc.stop();
}

__asm__(".global FUN_08192c00\n.set FUN_08192c00, _ZN6gs_SpuD2Ev\n"
        ".global FUN_08192d80\n.set FUN_08192d80, _ZN6gs_SpuD1Ev\n"
        ".global FUN_08192f00\n.set FUN_08192f00, _ZN6gs_SpuD0Ev");
