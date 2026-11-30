/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

__asm__(".set _ZTV9psdc_base, 0x082ba494 - 8");
__asm__(".set _ZTV8psdc_sub, 0x082bb194 - 8");
__asm__(".set _ZTV10psdc_demux, 0x082ba3c0 - 8");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN9CNvThread6CreateEi, FUN_08167fa0");
__asm__(".set _ZN9CNvThread4StopEv, FUN_081680e0");
__asm__(".set _ZN8psdc_subC1Ev, FUN_081e5ec0");
__asm__(".set _ZN9psdc_pageD1Ev, thunk_FUN_081e5b40");
__asm__(".set _ZN9psdc_sub2C1Ev, FUN_081d4fa0");
__asm__(".set _ZN9psdc_sub2D1Ev, FUN_081d4fe0");
__asm__(".set _ZN9psdc_poolC1Ei, FUN_081d47e0");
__asm__(".set _ZN9psdc_poolD1Ev, FUN_081d4960");
__asm__(".set _ZN10psdc_demux5CloseEv, FUN_081cea20");
__asm__(".set _Z12psdc_new_objv, FUN_08258440");

extern const char psdc_name[] __asm__("s_082ba384");

struct CNvThread {
    CNvThread(const char *name, int prio, int x);
    virtual ~CNvThread();
    virtual void Create(int x);
    virtual void Stop();
    char pad[0x3c];
};

struct psdc_base {
    virtual void key();
    virtual ~psdc_base() {}
};

struct psdc_page {
    ~psdc_page();
    int d;
};

struct psdc_sub {
    psdc_sub();
    virtual void key();
    ~psdc_sub() {}
    char pad4[8];
    psdc_page page;
};

struct psdc_sub2 {
    psdc_sub2();
    ~psdc_sub2();
    int d;
};

struct psdc_pool {
    psdc_pool(int n);
    ~psdc_pool();
    int d;
};

struct psdc_obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int Init(void *p);
    virtual void v4();
    virtual void Release();
};

psdc_obj *psdc_new_obj();

struct psdc_item {
    int d[12];
};

struct psdc_ref {
    int x0;
    int x4;
    psdc_obj *obj;
};

struct psdc_state {
    int x0;
    long long t[6];
    std::vector<psdc_item> items;
    psdc_obj *cur;
    int x44;
    int x48;
    int x4c;
    char pad50[0x4ed8 - 0x50];
    int f4ed8[6];
    char pad4ef0[0x4ef8 - 0x4ef0];
    unsigned char *b4f3c;
    char pad4efc[8];
    int started;
    char pad4f08[0x4fb8 - 0x4f08];
    psdc_sub sub;
    char pad4fc8[0x6c28 - 0x4fc8];
    psdc_sub2 sub2;
    char pad6c2c[0x6c94 - 0x6c2c];
    struct psdc_buf *bufs[32];
    struct psdc_ent *ents[256];
    char pad7114[0x7d5c - 0x7114];
    unsigned char *b7da0;
    char pad7d60[0x7d94 - 0x7d60];
    psdc_pool pool;
    char pad7d98[0x7dbc - 0x7d98];
    psdc_ref ref;
    int arg;
    char pad7dcc[8];
    psdc_state() : pool(200) {}
    ~psdc_state() {}
};

struct psdc_demux : psdc_base, CNvThread, psdc_state {
    psdc_demux();
    virtual void key2();
    virtual void v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12(), v13();
    void Close();
    virtual ~psdc_demux();
};

psdc_demux::psdc_demux() : CNvThread(psdc_name, 0, 0)
{
    int i;

    for (i = 0; i < 32; i++) {
        cur = 0;
        bufs[i] = 0;
    }
    for (i = 0; i < 256; i++)
        ents[i] = 0;
    b7da0 = 0;
    started = 0;
    b4f3c = 0;
    f4ed8[0] = 0;
    f4ed8[1] = 0;
    f4ed8[2] = 0;
    f4ed8[3] = 0;
    f4ed8[4] = 0;
    f4ed8[5] = 0;
    x44 = 0;
    x4c = 0;
    t[0] = 0;
    t[1] = 0;
    t[2] = 0;
    t[3] = 0;
    t[4] = 0;
    t[5] = 0;
    ref.obj = psdc_new_obj();
    ref.obj->Init(&arg);
    Create(0);
}

psdc_demux::~psdc_demux()
{
    Stop();
    Close();
    if (ref.obj)
        ref.obj->Release();
    ref.obj = 0;
}

__asm__(".global FUN_081cd4a0\n.set FUN_081cd4a0, _ZN10psdc_demuxC2Ev\n"
        ".global FUN_081cd8c0\n.set FUN_081cd8c0, _ZN10psdc_demuxC1Ev\n"
        ".global FUN_081cdce0\n.set FUN_081cdce0, _ZN10psdc_demuxD2Ev\n"
        ".global FUN_081ce0a0\n.set FUN_081ce0a0, _ZN10psdc_demuxD1Ev\n"
        ".global FUN_081ce460\n.set FUN_081ce460, _ZN10psdc_demuxD0Ev");
