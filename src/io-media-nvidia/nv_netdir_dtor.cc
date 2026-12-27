/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void Close();
};

struct nd_cache {
    virtual void v0();
    virtual int v1(void *dev);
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
    ~nd_str_ptr();
};

__asm__(".set _ZN10nd_str_ptrD1Ev, FUN_08229200");

struct CNvNetDirectory : virtual INvDirectory, INvRefCountImpl {
    unsigned long AddRef();
    unsigned long Release();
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
    void *m_dev;
    nd_ser ser;
    nd_str_ptr str;
    int x18[4];
    nd_cache *m_cache;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV15CNvNetDirectory, 0x082bec8c");
__asm__(".set _ZTT15CNvNetDirectory, 0x082bedd8");
__asm__(".global FUN_082323c0\n.set FUN_082323c0, _ZN15CNvNetDirectoryD2Ev");
__asm__(".global FUN_082325c0\n.set FUN_082325c0, _ZN15CNvNetDirectoryD1Ev");
__asm__(".global FUN_082327c0\n.set FUN_082327c0, _ZN15CNvNetDirectoryD0Ev");

CNvNetDirectory::~CNvNetDirectory()
{
    if (m_dev)
        m_cache->v1(m_dev);
    if (conn)
        conn->Close();
}
