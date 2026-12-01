/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _Znaj=0x08044fdc atexit=0x08045b1c */
extern const char nv_rc_expr[] __asm__("s_082bee14");
extern const char nv_rc_fmt[] __asm__("s_082bee38");
extern const char nv_rc_file[] __asm__("s_082bee58");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_rc_fmt, nv_rc_file, l, s) && --*(volatile int *)0))

struct INvRefCount {
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned long m_ulRefCount;
    INvRefCountImpl() : m_ulRefCount(1) {}
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, nv_rc_expr, 134); }
};

struct INvDirectory : INvRefCount {
    virtual int d0() = 0;
    virtual int d1() = 0;
    virtual int d2() = 0;
    virtual int d3() = 0;
    virtual int d4() = 0;
    virtual int d5() = 0;
    virtual int d6() = 0;
    virtual int d7() = 0;
    virtual int d8() = 0;
    virtual int d9() = 0;
    virtual int d10() = 0;
    virtual int d11() = 0;
    virtual int d12() = 0;
    virtual int d13() = 0;
    virtual int d14() = 0;
    virtual int d15() = 0;
    virtual int d16() = 0;
    virtual int d17() = 0;
    virtual int d18() = 0;
    virtual int d19() = 0;
    virtual int d20() = 0;
};

struct nd_conn {
    nd_conn(unsigned n, void *sem);
    int pad[15];
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual int Close();
};

struct INvSerializer {
    virtual void s0() = 0;
    virtual ~INvSerializer() {}
};

struct nd_ser : INvSerializer {
    void s0() {}
};

struct nd_str;

struct nd_str_ptr {
    nd_str *p;
    nd_str_ptr();
    ~nd_str_ptr();
};

__asm__(".set _ZN10nd_str_ptrD1Ev, FUN_08229200");
__asm__(".set _ZN10nd_str_ptrC1Ev, FUN_08228f00");
__asm__(".set _ZN7nd_connC1EjPv, FUN_0817eb60");

struct hv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};
extern hv_trace hv_trace_obj __asm__("d_083807ac");
extern char hv_trace_guard __asm__("d_0838079c");
void hv_trace_print(hv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void hv_trace_tcf(void) __asm__("FUN_082449e0");
extern "C" int atexit(void (*f)(void));
extern const char nd_s_cache[] __asm__("s_082bee78");

static inline hv_trace *hv_trace_get(void)
{
    if (hv_trace_guard == 0) {
        hv_trace *t = &hv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = new char[0x2000];
        hv_trace_guard = 1;
        atexit(hv_trace_tcf);
    }
    return &hv_trace_obj;
}

int nd_cache_get(unsigned short key, int arg, INvRefCount **out) __asm__("FUN_08274f00");

struct CNvNetDirectory : virtual INvDirectory, INvRefCountImpl {
    unsigned long AddRef();
    unsigned long Release();
    CNvNetDirectory();
    ~CNvNetDirectory();
    int d0();
    int d1();
    int d2();
    int d3();
    int d4();
    int d5();
    int d6();
    int d7();
    int d8();
    int d9();
    int d10();
    int d11();
    int d12();
    int d13();
    int d14();
    int d15();
    int d16();
    int d17();
    int d18();
    int d19();
    int d20();
    nd_conn *conn;
    int shared;
    nd_ser ser;
    nd_str_ptr str;
    int x18[4];
    INvRefCount *owner;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV6nd_ser, 0x082b7f4c - 8");
__asm__(".set _ZTV12INvDirectory, 0x082bef78 - 8");
__asm__(".set _ZTV15CNvNetDirectory, 0x082bec8c");
__asm__(".set _ZTT15CNvNetDirectory, 0x082bedd8");
__asm__(".global FUN_08231e80\n.set FUN_08231e80, _ZN15CNvNetDirectoryC2Ev");
__asm__(".global FUN_08232120\n.set FUN_08232120, _ZN15CNvNetDirectoryC1Ev");

CNvNetDirectory::CNvNetDirectory()
    : conn(0), shared(0)
{
    x18[0] = 0;
    x18[1] = 0;
    x18[2] = 0;
    x18[3] = 1;
    conn = new nd_conn(0x10000, 0);
    if (__builtin_expect(nd_cache_get(0x9c42, 3000, &owner) < 0, 1))
        hv_trace_print(hv_trace_get(), 1, nd_s_cache);
}
